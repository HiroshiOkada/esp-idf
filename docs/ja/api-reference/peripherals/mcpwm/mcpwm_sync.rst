========================================
MCPWM 同期: PWM 位相の整列
========================================

:link_to_translation:`en:[English]`

.. contents::
    :local:
    :depth: 2

同期が必要な理由
================

各 MCPWM タイマーは独立したハードウェアカウンタです。2 つのタイマーで :cpp:func:`mcpwm_timer_start()` を呼ぶと、CPU が 2 回の書き込みを順に発行します。2 番目のタイマーは 1 番目より数十 CPU サイクル遅れて開始します。両方とも同じ周期でも、カウンタは周期に対する位置が異なり、PWM 出力間の位相関係は予測できません。

同期は、同期エッジ到着時に選んだカウントと方向を **動作中** のタイマーにロードして解決します。タイマーは既に動作している必要があります。同期は開始や停止はしません。ランタイムの位相補正機構です。

同期エッジが毎周期到来する場合（例: TEZ のタイマー同期源）、補正が毎周期繰り返され、位相は無期限にロックされます。これが典型的な用途です。1 タイマーが基準となり、他タイマーが毎周期そこに再整列します。

MCPWM は 3 種類の同期源を提供します。すべて :cpp:type:`mcpwm_sync_handle_t` 型のハンドルを生成し、任意の源が同一グループ内の任意のタイマーに供給できます。

GPIO 同期源
===========

GPIO 同期源は外部ピンのエッジに反応します。外部コントローラ、センサ、エンコーダが周期基準を出すときに有用です。

.. code-block:: c

    mcpwm_sync_handle_t sync = NULL;
    ESP_ERROR_CHECK(mcpwm_new_gpio_sync_src(
        &(mcpwm_gpio_sync_src_config_t) {
            .group_id = 0,
            .gpio_num = 5,
            .flags.active_neg = false,
        }, &sync));

GPIO 同期源の設定は小さいです。

.. list::

    - :cpp:member:`group_id <mcpwm_gpio_sync_src_config_t::group_id>` — 源が属する MCPWM グループです。この同期を受けるすべてのタイマーと同じグループである必要があります。
    - :cpp:member:`gpio_num <mcpwm_gpio_sync_src_config_t::gpio_num>` — 同期信号を載せる GPIO です。
    - :cpp:member:`active_neg <mcpwm_gpio_sync_src_config_t::flags::active_neg>` — 既定では立ち上がりエッジがアクティブです。立ち下がりをアクティブにするには設定します。

ソフトウェア同期源
==================

ソフトウェア同期源はアプリケーションコードの要求で同期エッジを生成します。設定フィールドはありません。作成し、必要なときにアクティベートします。

.. code-block:: c

    mcpwm_sync_handle_t soft_sync = NULL;
    ESP_ERROR_CHECK(mcpwm_new_soft_sync_src(NULL, &soft_sync));

    // later, when the application decides to synchronize:
    ESP_ERROR_CHECK(mcpwm_soft_sync_activate(soft_sync));

.. note::

    :cpp:func:`mcpwm_timer_set_phase_on_sync()` または :cpp:func:`mcpwm_capture_timer_set_phase_on_sync()` でタイマーにバインドした後にのみソフト同期をアクティベートしてください。ドライバーは作成時にタイマーを割り当てません。バインド前に :cpp:func:`mcpwm_soft_sync_activate()` を呼ぶのは未定義動作です。

タイマーが既に動作しており、1 回だけ位相補正が必要なときに有用です。例えばフォルト復帰後、または新しい制御周期の開始前です。同期はワンショットのため、以降同期エッジが来なければ位相関係は時間とともにずれます。持続的な位相ロックには周期源（GPIO またはタイマー同期）を使ってください。

タイマー同期源
==============

タイマー同期源は、タイマーが選んだイベントに達したときに同期エッジを出します。例えばタイマーがゼロ（TEZ）に達するたびです。1 タイマーが他タイマーの周期基準となり、毎周期位相をロックできます。

.. code-block:: c

    mcpwm_sync_handle_t timer_sync = NULL;
    ESP_ERROR_CHECK(mcpwm_new_timer_sync_src(
        timer_a,
        &(mcpwm_timer_sync_src_config_t) {
            .timer_event = MCPWM_TIMER_EVENT_EMPTY,
        },
        &timer_sync));

.. list::

    - :cpp:member:`timer_event <mcpwm_timer_sync_src_config_t::timer_event>` — 同期出力をトリガーするタイマーイベントです。よく使うのは各周期の開始の :cpp:enumerator:`MCPWM_TIMER_EVENT_EMPTY` （ゼロ）か、ピーク値の :cpp:enumerator:`MCPWM_TIMER_EVENT_PEAK` です。アップカウントモードではピークが周期境界です。アップダウンモードではピークが周期中央です。
    - :cpp:member:`propagate_input_sync <mcpwm_timer_sync_src_config_t::flags::propagate_input_sync>` — 設定すると、タイマーは受信した入力同期を同期出力へ転送し、余分な GPIO 配線なしでタイマーをチェーンできます。このモードではハードウェアが入力同期を出力源に選ぶため、:cpp:member:`timer_event` フィールドは無視されます。

タイマーは同期源を高々 1 つ作成できます。複数タイマーが同じ同期源を受信できます。

タイマー同期源は毎周期発火するため、受信タイマーは毎周期補正されます。複数 PWM チャネル間で安定した位相関係を保つ最も一般的な方法です。

受信位相の設定
==============

どの源タイプでも、受信タイマーは同じ API を使います。同期エッジ到着時の動作は :cpp:func:`mcpwm_timer_set_phase_on_sync()` で設定します。同期が効くにはタイマーが既に動作している必要があります。

.. code-block:: c

    ESP_ERROR_CHECK(mcpwm_timer_set_phase_on_sync(timer,
        &(mcpwm_timer_sync_phase_config_t) {
            .sync_src = sync,
            .count_value = 25,
            .direction = MCPWM_TIMER_DIRECTION_UP,
        }));

.. list::

    - :cpp:member:`sync_src <mcpwm_timer_sync_phase_config_t::sync_src>` — 源オブジェクトです。同期を切り離すには ``NULL`` にします。
    - :cpp:member:`count_value <mcpwm_timer_sync_phase_config_t::count_value>` — 同期イベント到着時にロードするカウントです。タイマー周期内に収めてください。
    - :cpp:member:`direction <mcpwm_timer_sync_phase_config_t::direction>` — ロード後のカウント方向です。

90 度位相ずれの 2 出力
======================

3 種類の源と受信位相の設定が分かったので、完全な例です。タイマー同期源を使います。``timer_a`` はゼロ到達のたびに同期を出し、``timer_b`` はそれを受信して ``count_value = 25`` をロードし、90 度の位相遅れを作ります。同期が毎周期繰り返されるため、2 チャネル間の位相関係は無期限に維持されます。

.. code-block:: c

    mcpwm_timer_handle_t timer_a = NULL;
    mcpwm_timer_handle_t timer_b = NULL;
    mcpwm_sync_handle_t timer_a_sync = NULL;

    // timer_a and timer_b already exist, both with period_ticks = 100

    ESP_ERROR_CHECK(mcpwm_new_timer_sync_src(
        timer_a,
        &(mcpwm_timer_sync_src_config_t) {
            .timer_event = MCPWM_TIMER_EVENT_EMPTY,
        },
        &timer_a_sync));

    ESP_ERROR_CHECK(mcpwm_timer_set_phase_on_sync(timer_b,
        &(mcpwm_timer_sync_phase_config_t) {
            .sync_src = timer_a_sync,
            .count_value = 25,
            .direction = MCPWM_TIMER_DIRECTION_UP,
        }));

    // timer_a emits sync at TEZ; timer_b receives it and continues from tick 25.

進みと遅れの理解
----------------

下のスケッチでは、``PWM_A`` が先に周期を始め、``PWM_B`` は 1/4 周期遅れて現れます。つまり ``PWM_B`` は ``PWM_A`` より 90 度遅れ、同値に ``PWM_A`` は ``PWM_B`` より 90 度進みます。

.. figure:: /../_static/mcpwm/phase_shift.svg
    :align: center
    :alt: PWM phase shift 90 degree lag

    90 度位相ずれの PWM_A と PWM_B: PWM_B は PWM_A より 25 ティック遅れて開始します。

その他の考慮事項
================

キャプチャタイマーは :cpp:func:`mcpwm_capture_timer_set_phase_on_sync()` で同じ源を使えます。キャプチャは常にアップカウントです。受信側と源は同一グループに留めてください。源を使うすべてのオブジェクトを切り離すか削除した後にのみ源を削除してください。

API リファレンス
================

MCPWM 同期ドライバー関数
------------------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_sync.html>`_
