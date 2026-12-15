======================================
MCPWM キャプチャ: 入力パルス幅の測定
======================================

:link_to_translation:`en:[English]`

.. contents::
    :local:
    :depth: 2

キャプチャは独立した MCPWM 経路です。キャプチャタイマーがキャプチャチャネル GPIO のエッジにタイムスタンプを付けます。PWM タイマー、オペレーター、コンパレーター、ジェネレーターは不要です。エコーパルス、タコメータ、ホールセンサ、RC 受信機信号に最適です。

チップへ外部タイミングを取り込む MCPWM 経路です。問題が PWM 生成ではなくパルス幅、周期、位相、速度のときに使います。

パルス幅の測定
==============

両エッジを設定し、立ち上がりタイムスタンプを保存し、立ち下がりから引きます。1 MHz キャプチャ分解能なら差分はそのままマイクロ秒です。

.. code-block:: c

    mcpwm_cap_timer_handle_t cap_timer = NULL;
    mcpwm_cap_channel_handle_t cap_channel = NULL;
    ESP_ERROR_CHECK(mcpwm_new_capture_timer(
        &(mcpwm_capture_timer_config_t) {
            .group_id = 0,
            .clk_src = MCPWM_CAPTURE_CLK_SRC_DEFAULT,
            .resolution_hz = 1000000,
        }, &cap_timer));
    ESP_ERROR_CHECK(mcpwm_new_capture_channel(cap_timer,
        &(mcpwm_capture_channel_config_t) {
            .gpio_num = 6,
            .prescale = 1,
            .flags.pos_edge = true,
            .flags.neg_edge = true,
        }, &cap_channel));

割り当てだけでは測定は始まりません。チャネルをアームしキャプチャタイマーを実行します。

.. code-block:: c

    ESP_ERROR_CHECK(mcpwm_capture_channel_enable(cap_channel));
    ESP_ERROR_CHECK(mcpwm_capture_timer_enable(cap_timer));
    ESP_ERROR_CHECK(mcpwm_capture_timer_start(cap_timer));

:cpp:func:`mcpwm_capture_channel_enable()` と :cpp:func:`mcpwm_capture_timer_enable()` はキャプチャに必要なシステムサービスを設定します。どちらもまだ測定は開始しません。:cpp:func:`mcpwm_capture_timer_start()` でようやくカウンタが動き、エッジにタイムスタンプが付き始めます。

キャプチャされたエッジ値は次節のコールバックでアプリケーションに届きます。

.. figure:: /../_static/mcpwm/capture_measurement.svg
    :align: center
    :alt: Capture timestamps the rising and falling edges; subtracting them yields the high-pulse width.

    立ち上がりと立ち下がりエッジをキャプチャしてタイムスタンプし、引き算でハイパルス幅を得ます。

2 つの設定構造体は別々に読む価値があります。

キャプチャタイマー設定
----------------------

.. list::

    - :cpp:member:`group_id <mcpwm_capture_timer_config_t::group_id>` — キャプチャタイマーを割り当てる MCPWM グループです。
    - :cpp:member:`clk_src <mcpwm_capture_timer_config_t::clk_src>` — キャプチャタイマーに供給するクロックです。:c:macro:`MCPWM_CAPTURE_CLK_SRC_DEFAULT` は多くのアプリに適しています。既定がゲートされる可能性があるときは特定源を選んでください。例えば切り替え可能なクロックで止まるとキャプチャタイマーが停止しタイムスタンプが壊れる低電力シナリオです。
    - :cpp:member:`resolution_hz <mcpwm_capture_timer_config_t::resolution_hz>` — キャプチャタイマーのティックレートです。1 ティックは ``1 / resolution_hz`` 秒なので 1 MHz はマイクロ秒分解能です。すべてのキャプチャタイムスタンプの精度を直接決めます。
    - :cpp:member:`allow_pd <mcpwm_capture_timer_config_t::flags::allow_pd>` — スリープ中に MCPWM 電源ドメインをオフにできます。スリープ遷移の前後でキャプチャレジスタをバックアップ／リストアし、RAM を多く使う代わりに消費電力を下げます。

キャプチャチャネル設定
----------------------

.. list::

    - :cpp:member:`gpio_num <mcpwm_capture_channel_config_t::gpio_num>` — 入力信号を載せる GPIO です。ドライバーは入力として設定しますがプルアップ／プルダウンは有効にしません。信号が両レベルを積極駆動しないなら、期待するアイドルレベルになるよう :cpp:func:`gpio_set_pull_mode()` を呼んでください。
    - :cpp:member:`prescale <mcpwm_capture_channel_config_t::prescale>` — 入力プリスケール比です。同一エッジキャプチャ（同じ報告エッジタイプ）はおおよそ ``prescale`` 入力周期間隔です（キャプチャレート ≈ ``input_rate / prescale``）。``0`` または ``1`` はプリスケールなし（バイパス）です。それ以外は偶数である必要があります。フィールドを ``0`` （C 既定）のままにすればバイパスです。測定可能な周期範囲を広げるには上げ、時間分解能の代償です。パイプライン順序とエッジモード動作は :ref:`mcpwm-cap-input-prescale` を参照してください。
    - :cpp:member:`pos_edge <mcpwm_capture_channel_config_t::flags::pos_edge>` と :cpp:member:`neg_edge <mcpwm_capture_channel_config_t::flags::neg_edge>` — キャプチャするエッジです。例は両方をキャプチャし、パルス幅測定に必要です。
    - :cpp:member:`invert_cap_signal <mcpwm_capture_channel_config_t::flags::invert_cap_signal>` — キャプチャ前に入力信号を反転し、ピン上の論理 ``1`` をキャプチャ周辺機器では ``0`` として見せます（逆も同様）。
    - :cpp:member:`intr_priority <mcpwm_capture_channel_config_t::intr_priority>` — キャプチャコールバックの割り込み優先度です。未設定（``0``）ならドライバーが低優先度を選びます。

.. _mcpwm-cap-input-prescale:

入力プリスケール
================

キャプチャチャネルは入力を **固定の直列** 順で処理します。2 段階は入れ替えできません。

1. **まず** GPIO 波形を ``prescale`` で分周（``0`` / ``1`` はバイパス）；
2. **次に** ``pos_edge`` / ``neg_edge`` でプリスケール後のどのイベントをソフトウェアに報告するか決めます。

言い換えると、ハードウェアは「まず設定極性で GPIO エッジを選び、そのエッジを分周する」わけではありません。``prescale > 1`` のとき:

- コールバックの :cpp:member:`cap_edge <mcpwm_capture_event_data_t::cap_edge>` が物理 GPIO エッジと一致しないことがあります；
- 隣接する反対エッジ間隔は **パルス幅ではなく** 、**真のデューティサイクルは復元できません** 。

周期や周波数は常に同じ報告エッジタイプのタイムスタンプから計算してください。モード別タイミングは下図を参照してください。

.. note::

    パルス幅やデューティを測るときは ``prescale = 1`` （バイパス）で両エッジをキャプチャしてください。``prescale`` を上げるのは非常に高速な入力で周波数や周期だけ必要なときに限り、単一エッジタイプのみキャプチャしてください。

下図は立ち上がりのみ、立ち下がりのみ、両エッジモードで ``prescale`` がキャプチャタイミングに与える影響を示します。

.. figure:: /../_static/mcpwm/capture_prescale_rising.svg
    :align: center
    :alt: Rising-edge only capture with prescale bypass and prescale 4.

立ち上がりのみ。``prescale = 1`` （バイパス）ではすべての立ち上がりが ``R`` としてキャプチャされます。``prescale > 1`` では最初のキャプチャは周期 ``prescale / 2 - 1``、以降 ``prescale`` 周期ごとの立ち上がり（図は ``prescale = 4``: 周期 1、5、…）。同一エッジ間隔は ``prescale`` 入力周期です。

.. figure:: /../_static/mcpwm/capture_prescale_falling.svg
    :align: center
    :alt: Falling-edge only capture with prescale bypass and prescale 4.

立ち下がりのみ。``prescale = 1`` （バイパス）ではすべての立ち下がりが ``F`` としてキャプチャされます。``prescale > 1`` では GPIO 立ち下がりはキャプチャを出さず、**イベントは立ち上がりステップに乗ります** 。最初のキャプチャは周期 ``prescale - 1``、以降 ``prescale`` 立ち上がりステップごとで、``cap_edge`` は依然 ``F`` を報告します（図は ``prescale = 4``: 周期 3、7、…）。

.. figure:: /../_static/mcpwm/capture_prescale_both.svg
    :align: center
    :alt: Both-edge capture with prescale bypass and prescale 4.

両エッジ。``prescale = 1`` （バイパス）では ``R`` / ``F`` が物理ピンエッジと一致します。``prescale > 1`` ではキャプチャは立ち上がりピンステップのみで発火（``prescale / 2`` 周期ごと）。最初のキャプチャは立ち上がりのみと同じ（周期 ``prescale / 2 - 1``）で ``R`` を報告し、以降 ``R`` / ``F`` が交互です。隣接 ``R`` / ``F`` 間隔はパルス幅ではありません。同一エッジ間隔はおおよそ ``prescale`` 周期です。周期や周波数は常に同じ報告エッジタイプのタイムスタンプから計算してください。

.. warning::

    ``prescale > 1`` ではエッジ極性が消えることがあります。報告される ``R`` / ``F`` はプリスケール後のイベントタイプを表し、物理 GPIO エッジではありません。特に立ち下がりのみキャプチャは立ち上がりピンステップで発火しながら ``F`` を報告することがあります。``cap_edge`` からピン遷移を推測せず、隣接する反対エッジ間隔をパルス幅として扱わないでください。

キャプチャイベントコールバック
==============================

イベントデータはエッジとラッチされたカウントを示します。実アプリでは下の計算の重い処理はタスクに任せます。

.. code-block:: c

    static uint32_t rise_tick;
    static bool IRAM_ATTR on_capture(mcpwm_cap_channel_handle_t channel,
                                     const mcpwm_capture_event_data_t *edata,
                                     void *user_data)
    {
        if (edata->cap_edge == MCPWM_CAP_EDGE_POS) {
            rise_tick = edata->cap_value;
        } else {
            uint32_t width_ticks = edata->cap_value - rise_tick;
            // Notify a task with width_ticks; do not printf here.
        }
        return false;
    }

    ESP_ERROR_CHECK(mcpwm_capture_channel_register_event_callbacks(cap_channel,
        &(mcpwm_capture_event_callbacks_t) { .on_cap = on_capture }, NULL));

ティックを時間に変換する前に :cpp:func:`mcpwm_capture_timer_get_resolution()` で実分解能を取得してください。キャプチャが MCPWM グループクロックを共有するターゲットでは、要求分解能の一貫した順でキャプチャと PWM タイマーを作成してください。

速度や周期を測るには同じエッジタイプの 2 タイムスタンプを記録し、引き算で周期ティックを得て、実キャプチャ分解能で周波数や RPM に変換してください。

便利な制御
==========

:cpp:func:`mcpwm_capture_channel_trigger_soft_catch()` はソフトウェアキャプチャイベントを生成します。テストでよく使いますが、重要なソフトウェアイベントのタイミングをハードウェアエッジと同じキャプチャ時間基準に載せるのにも便利で、コールバックも呼び出します。:cpp:func:`mcpwm_capture_get_latched_value()` はコールバック登録なしで最新タイムスタンプを読みます。

:cpp:func:`mcpwm_capture_timer_stop()` はカウンタを停止し、:cpp:func:`mcpwm_capture_channel_disable()` は個別入力をゲートし、タイマー停止は測定エンジン全体をゲートします。オブジェクト削除前に :cpp:func:`mcpwm_capture_timer_enable()` が行った設定を戻すには :cpp:func:`mcpwm_capture_timer_disable()` を呼びます。

キャプチャタイマー同期
======================

キャプチャタイマーは既定で自由動作するため、カウントのゼロ点は任意で、タイムスタンプは互いに比較できるだけです。同期は動作中のキャプチャタイマーが同期エッジ到着時に指定カウントをロードし、タイムスタンプを意味のある基準に固定します。

最も一般的な用途はキャプチャタイマーを PWM タイマーと整列することです。各周期ゼロ（TEZ）で PWM タイマーが出す同期を源にし、カウント値を 0 にすると、キャプチャタイマーは毎周期ゼロから再開します。キャプチャタイムスタンプは PWM 周期内の位相を直接表します。ホールセンサ、エンコーダ、電流センスからのフィードバックエッジが PWM 周期の特定位相でのみ意味を持つモータ制御や電力変換で重要です。

同期源は PWM タイマーと共有します（GPIO、ソフトウェア、タイマー — すべて同一 MCPWM グループ内）。受信側は :cpp:func:`mcpwm_capture_timer_set_phase_on_sync()` で設定します。

.. code-block:: c

    ESP_ERROR_CHECK(mcpwm_capture_timer_set_phase_on_sync(cap_timer,
        &(mcpwm_capture_timer_sync_phase_config_t) {
            .sync_src = timer_a_sync,  // created with mcpwm_new_timer_sync_src()
            .count_value = 0,
            .direction = MCPWM_TIMER_DIRECTION_UP,
        }));

.. list::

    - :cpp:member:`sync_src <mcpwm_capture_timer_sync_phase_config_t::sync_src>` — 同期源です。同期を切り離すには ``NULL`` を渡します。
    - :cpp:member:`count_value <mcpwm_capture_timer_sync_phase_config_t::count_value>` — 同期エッジ到着時にロードするカウントです。
    - :cpp:member:`direction <mcpwm_capture_timer_sync_phase_config_t::direction>` — ロード後のカウント方向です。キャプチャタイマーは上向きにしかカウントしないため、常に :cpp:enumerator:`MCPWM_TIMER_DIRECTION_UP` です。

ソフトウェアと GPIO 同期源も、キャプチャタイマーに既知の原点を与えたり外部基準に整列したりできます。同期源の作成方法などは :doc:`同期 <mcpwm_sync>` を参照してください。

API リファレンス
================

MCPWM キャプチャドライバー関数
------------------------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_cap.html>`_
