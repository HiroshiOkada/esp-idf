=========================================
MCPWM オペレーター: 出力段の組み立て
=========================================

:link_to_translation:`en:[English]`

.. contents::
    :local:
    :depth: 2

オペレーターは、タイマーとそのジェネレーターの間にあるコンテナです。コンパレーター、ジェネレーター動作、ブレーキ処理、デッドタイム経路、キャリア変調を保持します。1 つのタイマーは同一グループ内の複数オペレーターを駆動でき、オペレーターはちょうど 1 つのタイマーに接続します。

タイマーがクロック源なら、オペレーターは出力段のコンテナです。複数出力が 1 つの時間基準を共有しつつ、保護、デッドタイム、キャリア機能を属するパワー段とまとめて扱えます。

構成ブロックの接続
==================

タイマーと同じグループでオペレーターを作成し、:cpp:func:`mcpwm_operator_connect_timer()` で接続します。ジェネレーターがタイマーイベントを使う前に接続が必要です。

.. code-block:: c

    mcpwm_oper_handle_t oper = NULL;
    mcpwm_operator_config_t oper_config = {
        .group_id = 0,
        .flags.update_gen_action_on_tez = true,
        .flags.update_dead_time_on_tez = true,
    };
    ESP_ERROR_CHECK(mcpwm_new_operator(&oper_config, &oper));
    ESP_ERROR_CHECK(mcpwm_operator_connect_timer(oper, timer));

オペレーター設定は小さいですが、例に出てこないフィールドがいくつかあります。

.. list::

    - :cpp:member:`group_id <mcpwm_operator_config_t::group_id>` — オペレーターを割り当てる MCPWM グループです。タイマーと同じグループである必要があります。オペレーターは同一グループ内のタイマーにのみ接続できます。
    - :cpp:member:`intr_priority <mcpwm_operator_config_t::intr_priority>` — ブレーキイベントコールバックの割り込み優先度です。未設定（``0``）ならドライバーが低優先度を選びます。ブレーキ通知が他 ISR より優先される必要があるときは上げます。

``flags`` は、新しいジェネレーター動作とデッドタイム設定がいつ有効になるかを選びます。既定はすべてオフで、変更は即時反映です。PWM 周期の途中になることもあります。

.. list::

    - :cpp:member:`update_gen_action_on_tez <mcpwm_operator_config_t::flags::update_gen_action_on_tez>`、:cpp:member:`update_gen_action_on_tep <mcpwm_operator_config_t::flags::update_gen_action_on_tep>`、:cpp:member:`update_gen_action_on_sync <mcpwm_operator_config_t::flags::update_gen_action_on_sync>` — カウンタがゼロ、ピーク、または同期イベントに達するまでジェネレーター動作の変更をバッファします。
    - :cpp:member:`update_dead_time_on_tez <mcpwm_operator_config_t::flags::update_dead_time_on_tez>`、:cpp:member:`update_dead_time_on_tep <mcpwm_operator_config_t::flags::update_dead_time_on_tep>`、:cpp:member:`update_dead_time_on_sync <mcpwm_operator_config_t::flags::update_dead_time_on_sync>` — デッドタイム変更も同様にバッファします。更新点のルールは :ref:`dead time <mcpwm-dead-time>` を参照してください。

動作中のパワー段では、ゼロ（``tez``）、ピーク（``tep``）、または同期の更新点を使い、周期途中の変更を避けてください。

1 タイマー、複数オペレーター
============================

同じタイマーが複数オペレーターを駆動し、それぞれ異なる波形を出せます。多相インバーターや、同じ周波数でデューティが独立した複数モーターに有用です。

逆も重要です。1 オペレーターはちょうど 1 タイマーに接続するため、そのオペレーター内のコンパレーターとジェネレーターは同じ時間基準を共有します。同相、補完、ペア出力を組み立てやすい理由です。

.. code-block:: c

    mcpwm_oper_handle_t oper_b = NULL;
    mcpwm_operator_config_t oper_config_b = {
        .group_id = 0,
        .flags.update_gen_action_on_tez = true,
    };
    ESP_ERROR_CHECK(mcpwm_new_operator(&oper_config_b, &oper_b));
    ESP_ERROR_CHECK(mcpwm_operator_connect_timer(oper_b, timer));
    // Create separate comparators and generators under oper_b.

.. _mcpwm-brake:

ブレーキと安全な出力状態
========================

オペレーターは :doc:`フォルト <mcpwm_fault>` をブレーキ動作に変換します。PWM 開始前にブレーキ動作を整えてください。反応は完全にハードウェア駆動とし、フォルト経路のソフトウェア遅延を避けます。

リカバリポリシー
----------------

.. list::

    - **CBC （cycle by cycle）:** フォルトがアクティブな間ブレーキし、設定したタイマーゼロまたはピークで復帰します。過渡電流制限に向きます。
    - **OST （one shot）:** フォルトが消えてもブレーキしたままです。ソフトウェアが明示的に復帰する必要があります。インターロックや深刻な過電流に使います。

CBC では、クリアされたフォルトが出力を解放する境界を :cpp:member:`cbc_recover_on_tez <mcpwm_brake_config_t::flags::cbc_recover_on_tez>` または :cpp:member:`cbc_recover_on_tep <mcpwm_brake_config_t::flags::cbc_recover_on_tep>` で選びます。境界で復帰すると、PWM 周期の途中でスイッチを戻すことを避けられます。

.. warning::

    ``cbc_recover_on_tez`` と ``cbc_recover_on_tep`` を同時に有効にしないでください。波形とゲートドライバのタイミングに合う境界を選んでください。

.. _mcpwm-brake-fault-connection:

フォルト接続
------------

フォルトをオペレーターに接続し、そのブレーキモード中の各ジェネレーターの状態を指定します。この例は、OST ブレーキで両タイマー方向の生ジェネレーターをローに駆動します。

.. code-block:: c

    ESP_ERROR_CHECK(mcpwm_operator_set_brake_on_fault(oper,
        &(mcpwm_brake_config_t) {
            .fault = fault,
            .brake_mode = MCPWM_OPER_BRAKE_MODE_OST,
        }));

    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_brake_event(
        generator, MCPWM_GEN_BRAKE_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_UP, MCPWM_OPER_BRAKE_MODE_OST,
            MCPWM_GEN_ACTION_LOW)));
    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_brake_event(
        generator, MCPWM_GEN_BRAKE_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_DOWN, MCPWM_OPER_BRAKE_MODE_OST,
            MCPWM_GEN_ACTION_LOW)));

ブリッジでは両ジェネレーターを同じブレーキ動作で設定します。ゲートドライバでの電気的な安全状態を確認してください。論理ローはデッドタイム、GPIO マトリクス、外部回路で反転することがあります。

ジェネレーターフォルト動作との違いは重要です。ジェネレーターフォルト動作は局所的な即時エッジ応答に適し、オペレーターブレーキは出力段全体の安全状態、ラッチ動作、リカバリポリシーを定義します。主な保護経路は通常オペレーターブレークを使います。

OST フォルトリカバリ
--------------------

CBC はフォルトが非アクティブになった後、設定した境界で復帰します。OST では、まず根本原因を取り除いて検証し、次を呼び出します。

.. code-block:: c

    ESP_ERROR_CHECK(mcpwm_operator_recover_from_fault(oper, fault));

ソースがまだアクティブな間は呼び出しは失敗します。

.. figure:: /../_static/mcpwm/brake_cbc_ost.svg
    :align: center
    :alt: A fault asserts while PWM runs. CBC holds the output at the brake level while the fault is active and resumes at the next cycle boundary; OST stays latched until software recovery.

    CBC はフォルトがアクティブな間だけブレーキし、次の周期境界で復帰します。OST はソフトウェア復帰までラッチしたままです。

ブレーキイベントコールバック
----------------------------

オペレーターは :cpp:member:`on_brake_cbc <mcpwm_operator_event_callbacks_t::on_brake_cbc>` と :cpp:member:`on_brake_ost <mcpwm_operator_event_callbacks_t::on_brake_ost>` コールバックでブレーキイベントを報告できます。ISR コンテキストで実行されます。通知に使い、ブロックする復帰処理には使わないでください。

.. code-block:: c

    mcpwm_operator_event_callbacks_t cbs = {
        .on_brake_cbc = my_brake_cbc_cb,
        .on_brake_ost = my_brake_ost_cb,
    };
    ESP_ERROR_CHECK(mcpwm_operator_register_event_callbacks(oper, &cbs, NULL));

.. _mcpwm-carrier:

キャリア変調
============

キャリア変調は、オペレーターの PWM 出力に高周波キャリアを重畳します。トランス分離ゲート駆動でよく使われます。たとえベース PWM が 100% デューティでも、分離バリアを越える遷移を含められます。先にベース PWM を設定してください。キャリア設定はオペレーター内の全ジェネレーターに影響します。

キャリア設定
------------

.. code-block:: c

    mcpwm_carrier_config_t carrier = {
        .clk_src = MCPWM_CARRIER_CLK_SRC_DEFAULT,
        .frequency_hz = 100000,
        .duty_cycle = 0.5f,
        .first_pulse_duration_us = 20,
    };
    ESP_ERROR_CHECK(mcpwm_operator_apply_carrier(oper, &carrier));

.. figure:: /../_static/mcpwm/carrier_modulation.svg
    :align: center
    :alt: Carrier modulation of a 50% duty base PWM

    100 kHz キャリアが 50% デューティのベース PWM をゲートします。最初のパルスは 20 μs（キャリア 2 周期分）に伸ばされ、ベース PWM がローの間はチョッピングしません。

キャリアパラメータ
------------------

.. list::

    - :cpp:member:`clk_src <mcpwm_carrier_config_t::clk_src>` はキャリアクロック源を選びます。既定は内部 PLL クロック（例: PLL_F160M）です。一部チップは RC_FAST や XTAL も選べます。源ごとに分解能と消費電力が異なります。多くのアプリでは既定で十分です。特定クロックのノイズ回避、PLL 精度不足、消費電力が問題のときだけ別源を選んでください。
    - :cpp:member:`frequency_hz <mcpwm_carrier_config_t::frequency_hz>` はキャリア周波数です。分離トランス、ゲートドライバ、スイッチング損失、目標クロック分解能と両立する値を選んでください。
    - :cpp:member:`duty_cycle <mcpwm_carrier_config_t::duty_cycle>` は任意比ではなく、ハードウェアステップ 0.125、0.25、0.375、0.5、0.625、0.75、0.875 を受け付けます。
    - :cpp:member:`first_pulse_duration_us <mcpwm_carrier_config_t::first_pulse_duration_us>` は変調開始後の最初のパルスを制御します。ゼロでなく、少なくとも 1 キャリア周期必要です。長い最初のパルスは誘導性分離経路で電流を立ち上げる助けになりますが、ゲート駆動系の限界内に収めてください。
    - 生 PWM の極性変更には :cpp:member:`invert_before_modulate <mcpwm_carrier_config_t::flags::invert_before_modulate>`、変調後出力の極性変更には :cpp:member:`invert_after_modulate <mcpwm_carrier_config_t::flags::invert_after_modulate>` を使います。

キャリア変調が不要なときは、設定に ``NULL`` を渡して :cpp:func:`mcpwm_operator_apply_carrier` を呼びます。

API リファレンス
================

MCPWM オペレータードライバー関数
--------------------------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_operator.html>`_
