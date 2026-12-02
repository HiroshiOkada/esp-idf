MCPWM タイマー: 周波数の設定
============================

.. contents::
    :local:
    :depth: 2

タイマーは、そのオペレーターに接続されたすべての PWM 出力の時間基準です。:cpp:member:`resolution_hz <mcpwm_timer_config_t::resolution_hz>` でティックをカウントし、:cpp:member:`period_ticks <mcpwm_timer_config_t::period_ticks>` でラップします。まず分解能を選びます。エッジ配置の最小ステップが決まります。次に目標周波数に合わせて周期を選びます。

サーボ、速度ループ、インバーターなどでは、タイマーが最も基本的な 2 点、1 ティックの細かさと 1 PWM 周期の長さに答えます。コンパレーターとジェネレーターはその時間基準の上にエッジを置くだけです。

20 kHz の時間基準を構築する
===========================

アップカウントタイマーでは ``period_ticks = resolution_hz / frequency_hz`` です。次のタイマーは 1 MHz ティック（1 ティック 1 マイクロ秒）と 50 ティック周期で 20 kHz になります。下図はカウンタが 0 から 50 まで上がりリセットする様子です。``TEZ`` （タイマーイベントゼロ）と ``TEP`` （タイマーイベントピーク）マーカーは、ジェネレーターが使う 2 つの境界です。

.. figure:: /../_static/mcpwm/timer_up_count.svg
    :align: center
    :alt: Up-counting timer: the counter forms a sawtooth, rising from 0 to 50, firing TEZ at zero and TEP at peak.

    アップカウントタイマー: カウンタはのこぎり波を形成し、0 から 50 まで上昇し、ゼロで TEZ、ピークで TEP を発火します。

.. code-block:: c

    mcpwm_timer_handle_t timer = NULL;
    mcpwm_timer_config_t timer_config = {
        .group_id = 0,
        .clk_src = MCPWM_TIMER_CLK_SRC_DEFAULT,
        .resolution_hz = 1000000,
        .period_ticks = 50,
        .count_mode = MCPWM_TIMER_COUNT_MODE_UP,
    };
    ESP_ERROR_CHECK(mcpwm_new_timer(&timer_config, &timer));

タイマー設定はフィールドごとに読む価値があります。例に示されていない重要なつまみがいくつかあります。

.. list::

    - :cpp:member:`group_id <mcpwm_timer_config_t::group_id>` — タイマーを割り当てる MCPWM グループです。チップによって複数グループがある場合があります。各グループはクロック分周を共有するタイマー、オペレーター、コンパレーター、ジェネレーターをまとめます。``0`` は最初のグループを選び、多くの設計で十分です。
    - :cpp:member:`clk_src <mcpwm_timer_config_t::clk_src>` — タイマーに供給するクロックです。:c:macro:`MCPWM_TIMER_CLK_SRC_DEFAULT` は PLL クロックを選び、ほぼすべてのアプリケーションに適しています。追加ソースがあるターゲットでは、ライトスリープ中に PLL がオフでもカウントを続けるなど、明示的に選べます。
    - :cpp:member:`resolution_hz <mcpwm_timer_config_t::resolution_hz>` — カウンタのティックレートです。1 ティックは ``1 / resolution_hz`` 秒なので、1 MHz は 1 マイクロ秒／ティックです。コンパレーターが使える最小エッジステップが決まります。
    - :cpp:member:`period_ticks <mcpwm_timer_config_t::period_ticks>` — 1 つの完全な PWM 周期の長さ（ティック数）です。周波数は ``resolution_hz / period_ticks`` です。
    - :cpp:member:`count_mode <mcpwm_timer_config_t::count_mode>` — カウンタが上のみ（エッジ整列 PWM）か上下（中心整列 PWM）か。2 つの波形は :ref:`Counting modes and waveforms <mcpwm-timer-counting-modes>` を参照。ハードウェアはダウンカウントもサポートします。
    - :cpp:member:`intr_priority <mcpwm_timer_config_t::intr_priority>` — タイマーコールバックの割り込み優先度です。未設定（``0``）ならドライバーが低優先度を選びます。モータ制御などタイミングが厳しい場合は上げます。

例は :cpp:member:`flags <mcpwm_timer_config_t::flags>` を触らないため、すべてオフで安全な既定です。知っておくとよい 2 つがあります。

.. list::

    - :cpp:member:`update_period_on_empty <mcpwm_timer_config_t::flags::update_period_on_empty>` と :cpp:member:`update_period_on_sync <mcpwm_timer_config_t::flags::update_period_on_sync>` — 既定はオフで、:cpp:func:`mcpwm_timer_set_period()` は即時反映です。周波数変更を安全な境界まで遅延するにはオンにします。:ref:`Safe frequency updates <mcpwm-timer-safe-update>` を参照してください。
    - :cpp:member:`allow_pd <mcpwm_timer_config_t::flags::allow_pd>` — スリープ中に MCPWM 電源ドメインをオフにできます。ドライバーはスリープ前後でタイマーレジスタをバックアップ／リストアし、RAM を多く使う代わりに消費電力を下げます。

まだタイマーを開始しないでください。先にオペレーター、コンパレーター、ジェネレーターを作成・接続し（後続ページ参照）、その後に有効化して開始します。

.. code-block:: c

    ESP_ERROR_CHECK(mcpwm_timer_enable(timer));
    ESP_ERROR_CHECK(mcpwm_timer_start_stop(timer, MCPWM_TIMER_START_NO_STOP));

:cpp:func:`mcpwm_timer_enable()` はタイマー実行に必要なサービスを有効化します。タイマー割り込みを有効にし、電源管理がオンならグループの電源管理ロックを保持してクロックスケーリングが PWM タイミングを乱さないようにします。:cpp:func:`mcpwm_timer_start_stop()` でカウンタを開始・停止します。:cpp:func:`mcpwm_del_timer()` で解放する前に :cpp:func:`mcpwm_timer_disable()` で有効化を戻します。

:cpp:func:`mcpwm_timer_start_stop()` の第 3 引数で停止動作を選びます。

.. list::

    - :c:macro:`MCPWM_TIMER_START_NO_STOP` — 明示的に停止するまで連続動作します。
    - :c:macro:`MCPWM_TIMER_START_STOP_EMPTY` — 次のカウントがゼロ（TEZ）に達したら自動停止します。単発や同期開始で周期完了後に止めたい場合に使います。
    - :c:macro:`MCPWM_TIMER_START_STOP_FULL` — 次のカウントがピーク（TEP）に達したら自動停止します。周期境界で終わる 1 周期に使います。

.. _mcpwm-timer-counting-modes:

カウントモードと波形
====================

**アップモード** では、カウンタは 0 から :cpp:member:`period_ticks <mcpwm_timer_config_t::period_ticks>` までカウントしリセットします。波形はのこぎり波で、PWM エッジは周期の片側に揃います。これを *エッジ整列* PWM と呼びます。

**アップダウンモード** では、カウンタは ``period_ticks / 2`` まで上がり 0 まで下がります。波形は三角波で、PWM エッジは周期中央付近に揃います。*中心整列* PWM です。モータ制御では高調波歪が小さくなるため中心整列 PWM が好まれます。

.. figure:: /../_static/mcpwm/timer_up_down_count.svg
    :align: center
    :alt: Up-down counting: the counter forms a triangle, rising to 25 (half of 50), then falling back to 0.

    アップダウンカウント: カウンタは三角波を形成し、25（50 の半分）まで上昇し、0 に戻ります。

どちらのモードでも周波数は ``resolution_hz / period_ticks`` です。必要なデューティ精度に足る分解能を選び、その後目標周波数に合わせて周期を選びます。

.. important::

    :cpp:member:`period_ticks <mcpwm_timer_config_t::period_ticks>` は 1 つの完全な PWM 周期の総ティック数です。タイマーピーク値と常に同じとは限りません。

    .. list::

        - ``MCPWM_TIMER_COUNT_MODE_UP`` ではカウンタは ``0 -> period_ticks`` です。
        - ``MCPWM_TIMER_COUNT_MODE_UP_DOWN`` ではハードウェアピークは ``period_ticks / 2`` で、完全な周期は ``0 -> peak -> 0`` です。

    例: :cpp:member:`resolution_hz <mcpwm_timer_config_t::resolution_hz>` = 1 MHz、:cpp:member:`period_ticks <mcpwm_timer_config_t::period_ticks>` = 50 のとき、アップモードは ``0 -> 50``、アップダウンモードは ``0 -> 25 -> 0`` です。どちらも完全周期 50 マイクロ秒なのでどちらも 20 kHz です。変わるのはエッジ位置であり、周期の長さではありません。

.. _mcpwm-timer-safe-update:

安全な周波数更新
================

:cpp:func:`mcpwm_timer_set_period()` は既定で即時反映です。現在の周期が切り詰められ、小さなパルスが出ることがあります。:cpp:member:`update_period_on_empty <mcpwm_timer_config_t::flags::update_period_on_empty>` を設定すると新しい周期はカウンタがゼロに達するまで遅延します。:cpp:member:`update_period_on_sync <mcpwm_timer_config_t::flags::update_period_on_sync>` なら同期イベントまで遅延します。周期を変えるとき、デューティ比を維持するならコンパレータ閾値もスケールしてください。

.. code-block:: c

    // Keep 40 % duty while changing a 50-tick period to 100 ticks.
    ESP_ERROR_CHECK(mcpwm_comparator_set_compare_value(comparator, 40));
    ESP_ERROR_CHECK(mcpwm_timer_set_period(timer, 100));

多くのランタイム調整では、デューティ変更はコンパレーター、PWM 周波数そのものの変更時だけタイマーに触れます。モータ制御や電力変換では、:cpp:member:`update_period_on_empty <mcpwm_timer_config_t::flags::update_period_on_empty>` や同期トリガ更新と組み合わせ、周期途中の変更を避けるのが一般的です。

タイマーイベントコールバック
============================

タイマーはピーク（:cpp:member:`on_full <mcpwm_timer_event_callbacks_t::on_full>`）、ゼロ（:cpp:member:`on_empty <mcpwm_timer_event_callbacks_t::on_empty>`）、停止時（:cpp:member:`on_stop <mcpwm_timer_event_callbacks_t::on_stop>`）にアプリケーションへ通知できます。タイマー有効化前にコールバックを登録します。ISR コンテキストで実行されるため、ブロック、メモリ割り当て、通常の FreeRTOS API は避け、必要なら ``...FromISR`` 系を使います。

.. note::

    タイマーとキャプチャタイマーは同一グループ内のほかのオブジェクトと分周を共有することがあります。1 グループで複数分解能が必要なときは、要求分解能の単調順でオブジェクトを作成し、分周競合を避けてください。完全なルールは `高度なトピック（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_advanced.html>`_ を参照してください。

.. code-block:: c

    static bool IRAM_ATTR on_timer_empty(mcpwm_timer_handle_t timer,
                                         const mcpwm_timer_event_data_t *edata,
                                         void *user_ctx)
    {
        BaseType_t high_task_woken = pdFALSE;
        vTaskNotifyGiveFromISR((TaskHandle_t)user_ctx, &high_task_woken);
        return high_task_woken == pdTRUE;
    }

    mcpwm_timer_event_callbacks_t cbs = { .on_empty = on_timer_empty };
    ESP_ERROR_CHECK(mcpwm_timer_register_event_callbacks(timer, &cbs,
                                                          xTaskGetCurrentTaskHandle()));

`同期（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_sync.html>`_ のページでは、同期エッジでタイマーを選んだ位相にリセットする方法を示します。

API リファレンス
================

MCPWM タイマードライバー関数
----------------------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_timer.html>`_
