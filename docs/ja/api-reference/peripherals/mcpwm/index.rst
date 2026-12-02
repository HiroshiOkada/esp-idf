=================================
モータ制御パルス幅変調器（MCPWM）
=================================

:link_to_translation:`en:[English]`

ここから始める
==============

MCPWM はカウンタを正確なタイミングの出力エッジへ変換します。LEDC 方式の PWM では足りなくなったときに向いています。モーターブリッジは相補出力とデッドタイム、インバーターは位相同期、センサーはパルス幅計測を要します。

最小の有用な MCPWM 設計は 4 オブジェクトです。:doc:`タイマー <mcpwm_timer>` が時間を供給し、`オペレーター（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_operator.html>`_ が波形リソースを保持し、`コンパレーター（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_cmpr.html>`_ がエッジ位置を選び、`ジェネレーター（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_gen.html>`_ が GPIO を駆動します。ほかのモジュールは基盤を変えずに設計を拡張します。

PWM 出力を構築する
==================

最初の PWM 出力では、次のフローで左から右へオブジェクトを作成します。メインパスの各段階は役割で色分けされています。時間基準（青）、オペレーターコア（紫）、波形設定（シアン）、開始と出力（緑）。琥珀色は任意の追加、赤は安全ブレーキです。出力動作をすべて設定してからタイマーを開始します。

.. mermaid::

    flowchart LR
        T1["1. タイマー作成<br/>mcpwm_new_timer"]:::time
        O1["2. オペレーター作成<br/>mcpwm_new_operator"]:::core
        LINK["3. 時間基準を接続<br/>mcpwm_operator_connect_timer"]:::core
        C1["4. コンパレーター作成<br/>mcpwm_new_comparator"]:::wave
        G1["5. ジェネレーター作成<br/>mcpwm_new_generator"]:::wave
        A1["6. エッジ動作を記述<br/>mcpwm_generator_set_action_on_*_event"]:::wave
        RUN["7. 有効化して開始<br/>mcpwm_timer_enable<br/>mcpwm_timer_start_stop"]:::run
        PIN["GPIO 上の PWM"]:::output

        T1 --> O1 --> LINK --> C1 --> G1 --> A1 --> RUN --> PIN

        DT["デッドタイム<br/>mcpwm_generator_set_dead_time"]:::optional
        BR["フォルトとブレーキ<br/>mcpwm_new_*_fault<br/>mcpwm_operator_set_brake_on_fault"]:::safety
        SY["位相同期<br/>mcpwm_new_*_sync_src<br/>mcpwm_timer_set_phase_on_sync"]:::optional
        CA["キャリア変調<br/>mcpwm_operator_apply_carrier"]:::optional

        A1 -. extend .-> DT
        O1 -. protect .-> BR
        T1 -. align .-> SY
        O1 -. modulate .-> CA

        classDef time fill:#dbeafe,stroke:#2563eb,color:#172554
        classDef core fill:#ede9fe,stroke:#7c3aed,color:#2e1065
        classDef wave fill:#cffafe,stroke:#0891b2,color:#164e63
        classDef run fill:#dcfce7,stroke:#16a34a,color:#14532d
        classDef output fill:#bbf7d0,stroke:#15803d,color:#14532d
        classDef optional fill:#fef3c7,stroke:#d97706,color:#78350f
        classDef safety fill:#fee2e2,stroke:#dc2626,color:#7f1d1d

次のコードはデューティ 30% の 20 kHz PWM 出力を 1 つ作成します。個別ページの前に読み、初めての利用者がオブジェクトチェーン全体を一度に見られるようにしています。ランタイムで最も一般的な調整、波形を組み直さずコンパレーターを動かすことも示します。

.. code-block:: c

    mcpwm_timer_handle_t timer = NULL;
    mcpwm_oper_handle_t oper = NULL;
    mcpwm_cmpr_handle_t comparator = NULL;
    mcpwm_gen_handle_t generator = NULL;

    // 1 MHz → 1 tick = 1 µs
    // 50 ticks → 50 µs period → 20 kHz
    ESP_ERROR_CHECK(mcpwm_new_timer(
        &(mcpwm_timer_config_t) {
            .group_id = 0,
            .clk_src = MCPWM_TIMER_CLK_SRC_DEFAULT,
            .resolution_hz = 1000000,
            .period_ticks = 50,
            .count_mode = MCPWM_TIMER_COUNT_MODE_UP,
        },
        &timer));

    ESP_ERROR_CHECK(mcpwm_new_operator(
        &(mcpwm_operator_config_t) {
            .group_id = 0,
        },
        &oper));
    ESP_ERROR_CHECK(mcpwm_operator_connect_timer(oper, timer));

    ESP_ERROR_CHECK(mcpwm_new_comparator(
        oper,
        &(mcpwm_comparator_config_t) {
            .flags.update_cmp_on_tez = true,
        },
        &comparator));
    // 15 / 50 = 30% duty cycle
    ESP_ERROR_CHECK(mcpwm_comparator_set_compare_value(comparator, 15));

    ESP_ERROR_CHECK(mcpwm_new_generator(
        oper,
        &(mcpwm_generator_config_t) {
            .gen_gpio_num = 18,
        },
        &generator));

    // timer empty → output HIGH; compare match → output LOW
    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_timer_event(
        generator,
        MCPWM_GEN_TIMER_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_UP,
            MCPWM_TIMER_EVENT_EMPTY,
            MCPWM_GEN_ACTION_HIGH)));
    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(
        generator,
        MCPWM_GEN_COMPARE_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_UP,
            comparator,
            MCPWM_GEN_ACTION_LOW)));

    ESP_ERROR_CHECK(mcpwm_timer_enable(timer));
    ESP_ERROR_CHECK(mcpwm_timer_start_stop(timer, MCPWM_TIMER_START_NO_STOP));

    // Change duty at run time by moving the edge.
    // 25 / 50 = 50% duty
    ESP_ERROR_CHECK(mcpwm_comparator_set_compare_value(comparator, 25));

タイマーの ``resolution_hz`` と ``period_ticks`` がタイムスケールを決めます。コンパレーターの ``compare_value`` がそのスケール上のエッジを選び、ジェネレーター動作 API がタイマー境界またはコンパレータクロス時の出力レベルを決めます。チューニングでは周波数はタイマー、デューティやエッジ位置はコンパレーター、極性や波形形状はジェネレーター動作を変えると整理しやすいです。

波形設定後は :cpp:func:`mcpwm_timer_enable()` と :cpp:func:`mcpwm_timer_start_stop()` を呼びます。ランタイムではジェネレーター動作を組み直すより :cpp:func:`mcpwm_comparator_set_compare_value()` でコンパレーターを更新します。半橋ならデッドタイム、安全経路ならフォルトとブレーキ、位相合わせなら同期、絶縁駆動ならキャリアなど、必要なときだけ該当する任意ブランチを使います。

機能マップ
==========

.. list-table::
    :header-rows: 1
    :widths: 18 38 34 24

    * - 目的
      - 最初に読む
      - 主要 API
      - 典型的な用途
    * - 1 系統の PWM 出力
      - :doc:`タイマー <mcpwm_timer>` -> `オペレーター（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_operator.html>`_ -> `コンパレーター（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_cmpr.html>`_

        `ジェネレーター（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_gen.html>`_
      - :cpp:func:`mcpwm_new_timer`

        :cpp:func:`mcpwm_new_comparator`

        ``mcpwm_generator_set_action_on_*_event``
      - サーボ、調光、基本制御
    * - 相補ハーフブリッジ PWM
      - `ジェネレーター（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_gen.html>`_ のデッドタイム節 + `フォルト（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_fault.html>`_
      - :cpp:func:`mcpwm_generator_set_dead_time`

        :cpp:func:`mcpwm_operator_set_brake_on_fault`
      - ハーフブリッジ、インバーターレグ
    * - 整列または位相ずれ出力
      - `同期（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_sync.html>`_
      - :cpp:func:`mcpwm_timer_set_phase_on_sync`

        :cpp:func:`mcpwm_new_timer_sync_src`
      - 多相モータ、並列コンバータ
    * - パルス幅または周期計測
      - `キャプチャ（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_cap.html>`_
      - :cpp:func:`mcpwm_new_capture_timer`

        :cpp:func:`mcpwm_capture_channel_register_event_callbacks`
      - HC-SR04、タコメータ、RC 入力
    * - ハードウェア周辺リンク
      - `ETM（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_etm.html>`_
      - :cpp:func:`mcpwm_timer_new_etm_event`

        :cpp:func:`mcpwm_new_event_comparator`
      - ADC トリガ、タイミングチェーン

このガイドの各ページは 1 つの MCPWM モジュールを扱います。

.. toctree::
    :maxdepth: 1

    mcpwm_timer
    オペレーター（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_operator.html>
    コンパレーター（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_cmpr.html>
    ジェネレーター（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_gen.html>
    フォルト（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_fault.html>
    同期（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_sync.html>
    キャプチャ（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_cap.html>
    ETM（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_etm.html>
    高度なトピック（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_advanced.html>

リソースとライフタイムのルール
==============================

すべてのオブジェクトは MCPWM グループに属します。タイマーと接続オペレーターは同じグループ内である必要があります。GPIO フォルトと GPIO 同期ソースも同じグループ内でのみ使えます。ハードウェアリソースには上限があるため、作成時に :c:macro:`ESP_ERR_NOT_FOUND` が返ることがあります。

各オブジェクトは ``mcpwm_new_*()`` ファクトリで不透明ハンドルを返し、対応する ``mcpwm_del_*()`` で解放します（例: :cpp:func:`mcpwm_new_timer()` と :cpp:func:`mcpwm_del_timer()`）。親を子より先に作成し、逆順に破棄します。ジェネレーター／コンパレーター、次にオペレーター、最後にタイマーです。タイマーは削除前に無効化が必要です。キャプチャチャネルはキャプチャタイマーより先に削除します。

グループクロック分周はタイマーと、一部ターゲットではキャプチャタイマーで共有されます。要求分解能の単調順（高から低、または低から高）でオブジェクトを割り当て、分周競合を避けてください。分解能の詳細ルールは `高度なトピック（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_advanced.html>`_ を参照してください。

用語集
======

.. list::

    - **TEZ:** Timer equals zero。タイマカウントがゼロに達したとき。
    - **TEP:** Timer equals peak。タイマカウントがピークに達したとき。
    - **Timer:** PWM 周波数とティック粒度を定義する時間基準。
    - **Operator:** タイマーと出力の間のコンテナ。コンパレーター、ジェネレーター、ブレーキ、デッドタイム、キャリアを管理します。
    - **Comparator:** カウントが閾値に達したときイベントを発行。エッジ配置やデューティ定義によく使います。
    - **Generator:** タイマー、コンパレーター、フォルト、同期イベントに応じて GPIO レベルを駆動します。
    - **Dead time:** ハーフブリッジ遷移間の非重複区間。スルースルーを避けます。
    - **Fault:** GPIO またはソフトウェア由来の異常状態ソース。
    - **Brake:** フォルト後に適用する出力の安全ポリシー。
    - **CBC:** Cycle-by-cycle braking。フォルト解除後、周期境界で自動復帰するブレーキ。
    - **OST:** One-shot braking。ソフトウェアが回復するまでラッチするブレーキ。
    - **Sync:** 同期エッジでタイマーを選んだカウントと方向にロードする。
    - **Capture:** 外部入力エッジをタイムスタンプし、パルス幅、周期、速度を計測する。

アプリケーション例
==================

.. list::

    - :example:`peripherals/mcpwm/mcpwm_servo_control` — RC サーボ向け 1 系統 PWM。
    - :example:`peripherals/mcpwm/mcpwm_bdc_speed_control` — ブラシ付き DC モータと速度フィードバック。
    - :example:`peripherals/mcpwm/mcpwm_bldc_hall_control` — Hall センサフィードバックによる BLDC コミュテーション。
    - :example:`peripherals/mcpwm/mcpwm_capture_hc_sr04` — HC-SR04 のパルス幅計測。
    - :example:`peripherals/mcpwm/mcpwm_sync` — GPIO、タイマー、ソフトウェア同期。
    - :example:`peripherals/mcpwm/mcpwm_foc_open_loop` — ローター整列と周波数ランプアップ付きオープンループ FOC。

API リファレンス
================

共通型
------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/index.html>`_
