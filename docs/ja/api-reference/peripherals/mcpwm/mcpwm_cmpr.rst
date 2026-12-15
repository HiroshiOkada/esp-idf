============================================
MCPWM コンパレーター: 比率をエッジに変換
============================================

:link_to_translation:`en:[English]`

.. contents::
    :local:
    :depth: 2

コンパレーターは、タイマーカウントが ``cmp_ticks`` に達したときにイベントを発行します。ジェネレーターがそのイベントを GPIO 遷移に変換します。一般的なアップカウント PWM では、コンパレーター値はティック単位のハイ時間です。

実務では、コンパレーターは「エッジを早く、遅く、狭く、広くしたい」をハードウェアタイミングに変える手段です。ランタイムのデューティ制御は、通常コンパレータ閾値を変えるだけです。

30% デューティサイクルの設定
============================

既存オペレーターからコンパレーターを作成し、閾値を設定します。:doc:`タイマーページ <mcpwm_timer>` の 50 ティックタイマーでは、15 が 30% デューティです。下の波形はティック 15 でのコンペアイベントを示します。ジェネレーターはこれでハイパルスを終えられます。

.. figure:: /../_static/mcpwm/compare_event.svg
    :align: center
    :alt: Timer counts up; the comparator fires at tick 15. The generator turns this into a falling edge.

    タイマーは上向きにカウントし、コンパレーターはティック 15 で発火します。ジェネレーターはこれを立ち下がりエッジに変換します。

.. code-block:: c

    mcpwm_cmpr_handle_t comparator = NULL;
    mcpwm_comparator_config_t comparator_config = {
        .flags.update_cmp_on_tez = true, // Change duty only at cycle boundary
    };
    ESP_ERROR_CHECK(mcpwm_new_comparator(oper, &comparator_config, &comparator));
    ESP_ERROR_CHECK(mcpwm_comparator_set_compare_value(comparator, 15));

コンパレーター設定で flags 以外のフィールドは 1 つだけです。

.. list::

    - :cpp:member:`intr_priority <mcpwm_comparator_config_t::intr_priority>` — :cpp:member:`on_reach <mcpwm_comparator_event_callbacks_t::on_reach>` コールバックの割り込み優先度です。未設定（``0``）ならドライバーが低優先度を選びます。コールバックが他 ISR より優先される必要があるときは上げます。
    - :cpp:member:`flags <mcpwm_comparator_config_t::flags>` — 下記の更新点です。例は :cpp:member:`update_cmp_on_tez <mcpwm_comparator_config_t::flags::update_cmp_on_tez>` を有効にしており、周期境界でデューティを変える一般的な選択です。

ランタイムでパーセント指定のデューティ要求なら、``period_ticks * percent / 100`` を計算します。結果をタイマー周期内に収めてください。

デューティ更新は通常ジェネレーター動作ではなくコンパレーターを変える理由は、動作が波形ルールを記述し、コンパレーターがランタイムのエッジ位置であるためです。

更新をバッファする理由
======================

コンパレーターを即時更新すると、アクティブ周期の途中でエッジが動くことがあります。:cpp:member:`update_cmp_on_tez <mcpwm_comparator_config_t::flags::update_cmp_on_tez>` はカウンタがゼロに達するまで、:cpp:member:`update_cmp_on_tep <mcpwm_comparator_config_t::flags::update_cmp_on_tep>` はピークに達するまで、:cpp:member:`update_cmp_on_sync <mcpwm_comparator_config_t::flags::update_cmp_on_sync>` は同期イベントまでバッファします。アップカウントまたはダウンカウントモードではピークが周期境界と一致するため、``tez`` と ``tep`` はほぼ同じ更新点です。アップダウンモードだけピークが周期中央にあり、``tez`` と ``tep`` は別の更新点になります。バッファ付きがモータや電力変換では通常正しい選択です。

パルス配置のための 2 コンパレーター
====================================

1 コンパレーターは 1 周期に 1 エッジです。同一オペレーターに 2 コンパレーターがあれば、周期内の任意位置にパルスを置けます。一方がパルスを開き、もう一方が閉じます。サンプリング窓、トリガ信号、非対称デッドタイム補正に有用です。

モータ制御などでよく使われます。例えば ADC サンプル窓をスイッチングノイズから離したいとき、または PWM 境界に結び付かないタイミングパルスが外部機器に必要なときです。

.. code-block:: c

    mcpwm_cmpr_handle_t cmp_a, cmp_b;
    mcpwm_new_comparator(oper, &comparator_config, &cmp_a);
    mcpwm_new_comparator(oper, &comparator_config, &cmp_b);
    mcpwm_comparator_set_compare_value(cmp_a, 10);
    mcpwm_comparator_set_compare_value(cmp_b, 30);

コンペアイベントをタイミングマーカーとして使う
==============================================

:cpp:member:`on_reach <mcpwm_comparator_event_callbacks_t::on_reach>` コールバックはコンペア値に達したときに発火します。ソフトウェアが PWM 周期の正確な点を観測する必要があるときに有用です。時間が厳しい処理を始める前に登録します。コールバックは ISR コンテキストで実行されるため、短く保ってください。

.. code-block:: c

    static bool IRAM_ATTR on_compare(mcpwm_cmpr_handle_t cmpr,
                                     const mcpwm_compare_event_data_t *edata,
                                     void *user_ctx)
    {
        // Signal a task or trigger only ISR-safe work.
        return false;
    }

    mcpwm_comparator_event_callbacks_t callbacks = { .on_reach = on_compare };
    ESP_ERROR_CHECK(mcpwm_comparator_register_event_callbacks(comparator,
                                                              &callbacks, NULL));

コンパレーターの種類
====================

:cpp:func:`mcpwm_new_comparator()` で作成する **オペレーターコンパレーター** はジェネレーターを駆動し、PWM 出力を形成します。

.. only:: SOC_MCPWM_SUPPORT_EVENT_COMPARATOR

    :cpp:func:`mcpwm_new_event_comparator()` で作成する **イベントコンパレーター** です。そのコンペアイベントは `ETM（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/etm.html>`_ 経由でのみ他周辺機器に届き、ジェネレーターは駆動せず PWM 出力に影響しません。

    .. note::

        名前が罠です。オペレーターコンパレーターも ETM イベントを出せるため、イベントコンパレーターだけが MCPWM と ETM を結ぶ手段ではありません。イベントコンパレーターはオペレーターコンパレーターを *補完* するためのもので、置き換えではありません。イベントコンパレーターはオペレーターコンパレータースロットを消費せず PWM エッジを動かさないため、純粋なタイミングマーカーとして余分なコンペア点が欲しいとき（例: PWM 波形を乱さない ADC トリガ用サンプリング窓）に柔軟な選択です。

    両タイプは同じコンペア値と ETM イベント設定を受け付けます。

    .. code-block:: c

        mcpwm_event_comparator_config_t evt_cmp_cfg = {};
        mcpwm_cmpr_handle_t evt_cmpr = NULL;
        ESP_ERROR_CHECK(mcpwm_new_event_comparator(oper, &evt_cmp_cfg, &evt_cmpr));
        ESP_ERROR_CHECK(mcpwm_comparator_set_compare_value(evt_cmpr, 25));

        esp_etm_event_handle_t evt = NULL;
        ESP_ERROR_CHECK(mcpwm_comparator_new_etm_event(evt_cmpr,
            &(mcpwm_cmpr_etm_event_config_t){ .event_type = MCPWM_CMPR_ETM_EVENT_EQUAL },
            &evt));

API リファレンス
================

MCPWM コンパレータードライバー関数
----------------------------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_cmpr.html>`_
