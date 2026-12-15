====================
アナログコンパレータ
====================

:link_to_translation:`en:[English]`

.. contents::
    :local:
    :depth: 2

概要
========

アナログコンパレータは、ソース信号が基準信号より上か下かを示します。基準は内部ジェネレータまたは外部入力のいずれかから得られます。

これにより、アナログコンパレータは次のような用途に適しています。

- 波形が固定しきい値を横切るかどうかの検出
- 正弦波を選んだ基準レベル周りのデジタル方形波へ変換
- あるアナログ信号を別のアナログ信号と比較
- 比較結果の変化時に割り込みや ETM イベントを生成
- CPU を常時関与させずに簡単なハードウェア信号処理パイプラインを構築

.. note::

    アナログコンパレータペリフェラルは、ディスクリートのアナログコンパレータ IC やオペアンプを使ったアナログフロントエンドと同じ意味での連続時間コンパレータではありません。ソースクロックで駆動されるため、比較結果はハードウェア時間でサンプリングされます。実際には、クロック源、スキャンタイミング、デバウンス、ETM 設定がすべて、実信号で観測される内容に影響します。

クイックスタート
================

本ペリフェラルが初めての場合は、最も単純な流れから始めてください。

1. コンパレータユニットを作成する
2. ソース信号と基準源を選択する
3. 内部基準または外部基準入力を設定する
4. 必要に応じてデバウンスを設定する
5. コールバックを登録するか、ETM 接続を作成する
6. コンパレータを有効化する

次の例は、内部基準と割り込みコールバックを使い、ソース信号が 50% VDD を横切るタイミングを検出します。

.. code:: c

    ana_cmpr_handle_t cmpr = NULL;
    ana_cmpr_config_t config = {
        .unit = 0,                            // Pick a comparator unit that is available on your target
        .clk_src = ANA_CMPR_CLK_SRC_DEFAULT,  // Most applications can use the default clock source
        .ref_src = ANA_CMPR_REF_SRC_INTERNAL, // Use the internal reference for a simple fixed threshold
        .cross_type = ANA_CMPR_CROSS_ANY,     // Trigger on both positive and negative crossings
        .src_chan0_gpio = 0,                  // Replace with the analog comparator source GPIO wired on your board
    };
    ESP_ERROR_CHECK(ana_cmpr_new_unit(&config, &cmpr));

    ana_cmpr_internal_ref_config_t ref_cfg = {
        .ref_volt = ANA_CMPR_REF_VOLT_50_PCT_VDD, // Set the internal reference voltage to 50% of VDD, i.e., compare whether the source signal is above or below half of the supply voltage
    };
    ESP_ERROR_CHECK(ana_cmpr_set_internal_reference(cmpr, &ref_cfg));

    ana_cmpr_debounce_config_t dbc_cfg = {
        .wait_us = 10, // Set a debounce time of 10 microseconds to suppress duplicate interrupts from noisy signals around the threshold
    };
    ESP_ERROR_CHECK(ana_cmpr_set_debounce(cmpr, &dbc_cfg));

    ana_cmpr_event_callbacks_t cbs = {
        .on_cross = example_ana_cmpr_on_cross_callback, // Register a callback to be called when a crossing event occurs; this callback should be defined elsewhere in your code
    };
    ESP_ERROR_CHECK(ana_cmpr_register_event_callbacks(cmpr, &cbs, NULL));

    ESP_ERROR_CHECK(ana_cmpr_enable(cmpr));

この流れで最も重要な考え方が分かります。

- :cpp:func:`ana_cmpr_new_unit` がコンパレータインスタンスを作成し、ソース GPIO と基準源を選択します。
- :cpp:func:`ana_cmpr_set_internal_reference` が内部基準使用時のしきい値を選びます。
- :cpp:func:`ana_cmpr_set_debounce` がノイズや遅い信号による重複横断割り込みを抑制できます。
- :cpp:func:`ana_cmpr_register_event_callbacks` が比較結果の変化にアプリケーションが反応できるようにします。
- :cpp:func:`ana_cmpr_enable` が設定完了後にハードウェアを開始します。

本書の残りは、この流れを典型的な利用シナリオへ展開します。

ライフサイクルと有効な API 状態
-------------------------------

次の図は、アナログコンパレータのライフサイクルと、各 API が想定される状態を示します。

.. mermaid::

    flowchart TD
        NC([未作成]) -->|ana_cmpr_new_unit| INIT[初期化 / 無効]
        INIT -->|ana_cmpr_enable| EN[有効]
        EN -->|ana_cmpr_disable| INIT
        INIT -->|ana_cmpr_del_unit| NC

        subgraph INIT_APIS [初期化状態 API]
            SCAN[ana_cmpr_set_scan_config]
            ADD[ana_cmpr_add_src_chan<br/>ana_cmpr_remove_src_chan]
            CB[ana_cmpr_register_event_callbacks]
        end

        subgraph BOTH_APIS [両状態で使用可能な API]
            IR[ana_cmpr_set_internal_reference]
            DBC[ana_cmpr_set_debounce]
        end

        subgraph EN_APIS [有効時のみの API]
            TRIG[ana_cmpr_trigger_scan]
        end

        INIT -. can call .-> SCAN
        INIT -. can call .-> ADD
        INIT -. can call .-> CB
        INIT -. can call .-> IR
        INIT -. can call .-> DBC
        EN -. can call .-> IR
        EN -. can call .-> DBC
        EN -. can call .-> TRIG

        classDef stateNeutral fill:#f8fafc,stroke:#64748b,stroke-width:1.5px,color:#111827;
        classDef stateInit fill:#eff6ff,stroke:#2563eb,stroke-width:1.5px,color:#111827;
        classDef stateEnabled fill:#fdf2f8,stroke:#db2777,stroke-width:1.5px,color:#111827;
        classDef initApi fill:#eff6ff,stroke:#60a5fa,color:#111827;
        classDef bothApi fill:#ecfdf5,stroke:#10b981,color:#111827;
        classDef enabledApi fill:#fdf2f8,stroke:#f472b6,color:#111827;

        class NC stateNeutral;
        class INIT stateInit;
        class EN stateEnabled;
        class SCAN,ADD,CB initApi;
        class IR,DBC bothApi;
        class TRIG enabledApi;

覚えておく主な制約は次のとおりです。

- :cpp:func:`ana_cmpr_register_event_callbacks`、:cpp:func:`ana_cmpr_add_src_chan`、:cpp:func:`ana_cmpr_remove_src_chan`、:cpp:func:`ana_cmpr_set_scan_config` は、コンパレータが初期化状態のうちに使う想定です。
- :cpp:func:`ana_cmpr_trigger_scan` は :cpp:func:`ana_cmpr_enable` の後でのみ動作します。
- :cpp:func:`ana_cmpr_del_unit` には、先にコンパレータを無効化する必要があります。

シナリオ 1: 信号が固定しきい値を横切るタイミングの検出
==========================================================

アナログ入力が 1 つで、しきい値より上か下かだけが重要なときに使います。

典型的な例:

- センサ出力が上限を超えたかどうかの検出
- 正弦波を固定しきい値周りのデジタル波形へ変換
- 中間電源付近で信号の極性が変わったときにソフトウェアを起動

最も簡単な構成は、ソース信号を内部基準と比較することです。

例: コールバック付き内部基準
-----------------------------------------

.. code:: c

    static bool IRAM_ATTR example_ana_cmpr_on_cross_callback(ana_cmpr_handle_t cmpr,
                                                             const ana_cmpr_cross_event_data_t *edata,
                                                             void *user_ctx)
    {
        if (edata->cross_type == ANA_CMPR_CROSS_POS) {
            gpio_set_level(EXAMPLE_MONITOR_GPIO_NUM, 1);
        } else if (edata->cross_type == ANA_CMPR_CROSS_NEG) {
            gpio_set_level(EXAMPLE_MONITOR_GPIO_NUM, 0);
        }
        return false;
    }

    ana_cmpr_handle_t cmpr = NULL;
    ana_cmpr_config_t config = {
        .unit = 0,                            // Use a valid unit index for the selected target
        .clk_src = ANA_CMPR_CLK_SRC_DEFAULT,  // Start with default unless you need specific timing
        .ref_src = ANA_CMPR_REF_SRC_INTERNAL, // Compare source against internal threshold
        .cross_type = ANA_CMPR_CROSS_ANY,     // Report both positive and negative crossings
        .src_chan0_gpio = 0,                  // Replace with the source channel GPIO connected on your board
    };
    ESP_ERROR_CHECK(ana_cmpr_new_unit(&config, &cmpr));

    ana_cmpr_internal_ref_config_t ref_cfg = {
        .ref_volt = ANA_CMPR_REF_VOLT_50_PCT_VDD,
    };
    ESP_ERROR_CHECK(ana_cmpr_set_internal_reference(cmpr, &ref_cfg));

    ana_cmpr_debounce_config_t dbc_cfg = {
        .wait_us = 10,
    };
    ESP_ERROR_CHECK(ana_cmpr_set_debounce(cmpr, &dbc_cfg));

    ana_cmpr_event_callbacks_t cbs = {
        .on_cross = example_ana_cmpr_on_cross_callback,
    };
    ESP_ERROR_CHECK(ana_cmpr_register_event_callbacks(cmpr, &cbs, NULL));

    ESP_ERROR_CHECK(ana_cmpr_enable(cmpr));

設定の読み方
-----------------------------

:cpp:type:`ana_cmpr_config_t` 構造体は、コンパレータインスタンスの基本形を記述します。

- :cpp:member:`ana_cmpr_config_t::unit` は使用するコンパレータユニットを選択します。
- :cpp:member:`ana_cmpr_config_t::clk_src` はコンパレータのソースクロックを選択します。多くの用途では :cpp:enumerator:`ANA_CMPR_CLK_SRC_DEFAULT` が適切な出発点です。
- :cpp:member:`ana_cmpr_config_t::ref_src` は、基準が内部しきい値ジェネレータか外部アナログ入力かを選択します。
- :cpp:member:`ana_cmpr_config_t::cross_type` は、どの横断で割り込みコールバックを起動するか（正、負、または両方）を選択します。
- :cpp:member:`ana_cmpr_config_t::src_chan0_gpio` は、アナログコンパレータパッドが設定可能なターゲットでソース GPIO を選択します。
- :cpp:member:`ana_cmpr_config_t::resample_limit` は、チャンネル状態更新を受け付ける前に必要な連続一致サンプル数をユニット全体で設定します。

内部基準使用時、:cpp:func:`ana_cmpr_set_internal_reference` が :cpp:member:`ana_cmpr_internal_ref_config_t::ref_volt` でしきい値を設定します。利用可能な値は VDD に対する固定パーセンテージです。例えば :cpp:enumerator:`ANA_CMPR_REF_VOLT_50_PCT_VDD` は、ソース信号が供給電圧の半分より上か下かを報告することを意味します。

デバウンスと信号の安定性
-----------------------------

実際のアナログ信号はしきい値付近でしばしばノイズを含みます。デバウンスがないと、しきい値をゆっくり横切る、または付近で揺れる信号は短時間に複数の横断割り込みを起こし得ます。

:cpp:func:`ana_cmpr_set_debounce` でこれらの重複横断を抑制します。

- :cpp:member:`ana_cmpr_debounce_config_t::wait_us` は、1 回の横断報告後に新たな横断割り込みを一時的に無視する時間窓です。

目安として:

- 信号にノイズがあり割り込みが多すぎる場合は ``wait_us`` を増やします。
- 信号が速く変化し実横断を取りこぼす場合は ``wait_us`` を減らします。

コールバックの動作
------------------

ユニットを有効化する前に :cpp:func:`ana_cmpr_register_event_callbacks` でコールバックを登録します。

現在、コンパレータが提供するコールバックグループメンバーは次の 1 つです。

- :cpp:member:`ana_cmpr_event_callbacks_t::on_cross`

コールバックは :cpp:type:`ana_cmpr_cross_event_data_t` を受け取り、次を示します。

- :cpp:member:`ana_cmpr_cross_event_data_t::cross_type` — ソースが上向きか下向きに横断したか
- :cpp:member:`ana_cmpr_cross_event_data_t::src_chan_id` — 複数ソースチャンネルをサポートするターゲットでイベントを起こしたソースチャンネル

正負を独立に割り込み報告できないターゲットでは、:cpp:member:`ana_cmpr_cross_event_data_t::cross_type` は常に :cpp:enumerator:`ANA_CMPR_CROSS_ANY` として報告され得ます。

コールバックは割り込みコンテキストで実行されるため、短く非ブロッキングに保ってください。

.. note::

    ``CONFIG_ANA_CMPR_ISR_CACHE_SAFE`` を有効にした場合、コールバックとアクセスするデータは内部 RAM に配置してください。

シナリオ 2: 信号を外部基準と比較
==========================================================

基準レベルが VDD の固定パーセンテージではないときに使います。

典型的な例:

- センサ信号を分圧出力と比較
- ある波形を別の波形と比較
- ソースと基準の両方がアナログフロントエンド回路から来るペアからデジタル結果を得る

この場合もコンパレータのソースは入力信号ですが、基準は別のアナログ入力から来ます。

例: 外部基準入力
---------------------------------

.. code:: c

    ana_cmpr_handle_t cmpr = NULL;
    ana_cmpr_config_t config = {
        .unit = 0,                             // Use a valid unit index for the selected target
        .clk_src = ANA_CMPR_CLK_SRC_DEFAULT,   // Default clock is usually enough
        .ref_src = ANA_CMPR_REF_SRC_EXTERNAL,  // Select external reference mode
        .cross_type = ANA_CMPR_CROSS_ANY,      // Report both crossing directions
        .src_chan0_gpio = 0,                   // Source signal GPIO from your board design
        .ext_ref_gpio = 1,                     // Reference signal GPIO from your board design
    };
    ESP_ERROR_CHECK(ana_cmpr_new_unit(&config, &cmpr));

    ana_cmpr_debounce_config_t dbc_cfg = {
        .wait_us = 10,
    };
    ESP_ERROR_CHECK(ana_cmpr_set_debounce(cmpr, &dbc_cfg));

    ana_cmpr_event_callbacks_t cbs = {
        .on_cross = example_ana_cmpr_on_cross_callback,
    };
    ESP_ERROR_CHECK(ana_cmpr_register_event_callbacks(cmpr, &cbs, NULL));

    ESP_ERROR_CHECK(ana_cmpr_enable(cmpr));

シナリオ 1 との違い
-------------------------------------

主な違いは :cpp:member:`ana_cmpr_config_t::ref_src` です。

- :cpp:enumerator:`ANA_CMPR_REF_SRC_INTERNAL` は基準がコンパレータブロック内で生成されることを意味します。
- :cpp:enumerator:`ANA_CMPR_REF_SRC_EXTERNAL` は基準が専用アナログ入力から来ることを意味します。

外部基準使用時:

- 設定可能なアナログコンパレータパッドを持つターゲットでは :cpp:member:`ana_cmpr_config_t::ext_ref_gpio` が意味を持ちます。
- :cpp:func:`ana_cmpr_set_internal_reference` は使用しません。

:cpp:func:`ana_cmpr_get_channel_gpio` で実際に使用中の GPIO を問い合わせられます。

.. code:: c

    gpio_num_t src_gpio = -1;
    gpio_num_t ext_ref_gpio = -1;
    // Read back actual channel mapping after initialization.
    ESP_ERROR_CHECK(ana_cmpr_get_channel_gpio(cmpr, ANA_CMPR_SOURCE_CHAN, 0, &src_gpio));
    ESP_ERROR_CHECK(ana_cmpr_get_channel_gpio(cmpr, ANA_CMPR_EXT_REF_CHAN, 0, &ext_ref_gpio));

.. only:: SOC_ANA_CMPR_SUPPORT_ETM_SCAN

    シナリオ 3: ETM で CPU 負荷の低いハードウェア信号経路を構築
    ===========================================================

    すべてのイベントを CPU 経由にせず、ハードウェアが横断に直接反応させたいときに使います。

    典型的な例:

    - サンプルしたアナログ入力を CPU 負荷を極小にして GPIO 波形へ変換
    - タイマーでコンパレータスキャンを周期的にスケジュール
    - コンパレータの横断を ETM 経由で他ペリフェラルへ接続

    例: ETM 付き GPTimer 周期スキャン
    ---------------------------------------

    :example:`peripherals/analog_comparator/etm_periodic_scan` 例は次のハードウェアチェーンを構築します。

    - GPTimer アラームイベント -> GPTimer enable-alarm タスク
    - GPTimer アラームイベント -> アナログコンパレータ start タスク
    - アナログコンパレータ正方向横断イベント -> GPIO set タスク
    - アナログコンパレータ負方向横断イベント -> GPIO clear タスク

    つまり、タイマーがスキャンをスケジュールし、コンパレータがソース信号をサンプルし、横断結果が ETM 経由でモニタ GPIO を直接駆動します。

    コンパレータ側の主な設定は次のとおりです。

    .. code:: c

        ana_cmpr_handle_t cmpr = NULL;
        ana_cmpr_config_t config = {
            .unit = 0,                             // Use a valid unit index for your target
            .clk_src = ANA_CMPR_CLK_SRC_DEFAULT,   // Keep default unless ETM timing requires otherwise
            .ref_src = ANA_CMPR_REF_SRC_INTERNAL,  // Use internal reference for threshold
            .cross_type = ANA_CMPR_CROSS_ANY,      // Keep both edge directions for ETM output waveform
            .src_chan0_gpio = 0,                   // Set according to your board's source signal wiring
            .resample_limit = 3,                   // Improve noise immunity before reporting channel state
        };
        ESP_ERROR_CHECK(ana_cmpr_new_unit(&config, &cmpr));

        ana_cmpr_internal_ref_config_t ref_cfg = {
            .ref_volt = ANA_CMPR_REF_VOLT_50_PCT_VDD,
        };
        ESP_ERROR_CHECK(ana_cmpr_set_internal_reference(cmpr, &ref_cfg));

        ana_cmpr_scan_config_t scan_cfg = {
            .scan_mode = ANA_CMPR_SCAN_MODE_FULL,  // Scan all configured channels each cycle
            .poll_period_us = 2,                   // Tune this for update rate vs. timing margin
        };
        ESP_ERROR_CHECK(ana_cmpr_set_scan_config(cmpr, &scan_cfg));

        ana_cmpr_etm_task_config_t cmpr_task_cfg = {
            .task_type = ANA_CMPR_TASK_START,
        };
        ESP_ERROR_CHECK(ana_cmpr_new_etm_task(cmpr, &cmpr_task_cfg, &cmpr_start_task));

        ana_cmpr_etm_event_config_t pos_evt_cfg = {
            .event_type = ANA_CMPR_EVENT_POS_CROSS, // Rising crossing event
            .src_chan_id = 0,                       // Monitor source channel 0 in this example
        };
        ESP_ERROR_CHECK(ana_cmpr_new_etm_event(cmpr, &pos_evt_cfg, &cmpr_pos_evt));

        ana_cmpr_etm_event_config_t neg_evt_cfg = {
            .event_type = ANA_CMPR_EVENT_NEG_CROSS, // Falling crossing event
            .src_chan_id = 0,                       // Same source channel as positive crossing
        };
        ESP_ERROR_CHECK(ana_cmpr_new_etm_event(cmpr, &neg_evt_cfg, &cmpr_neg_evt));

    スキャン設定の理解
    --------------------------------

    ターゲットがソースチャンネルスキャンをサポートする場合、:cpp:func:`ana_cmpr_set_scan_config` がソースチャンネルをどう走査するかを制御します。

    - :cpp:member:`ana_cmpr_scan_config_t::scan_mode` はスキャン動作を選択します。
    - :cpp:member:`ana_cmpr_scan_config_t::poll_period_us` はチャンネル比較間の待ち時間を設定します。

    これらのフィールドが特に重要になるのは次の場合です。

    - 複数のソースチャンネルを使う
    - ソース信号にノイズがある
    - すべてのハードウェアエッジで割り込むのではなく周期的サンプリングにしたい

    実際には:

    - ``poll_period_us`` を短くするとスキャン応答は速くなりますが、タイミング余裕は厳しくなります。

    ETM イベントとタスクハンドル
    ----------------------------

    アナログコンパレータは 2 つの API で ETM ハンドルを提供します。

    - :cpp:func:`ana_cmpr_new_etm_event` がコンパレータ横断からイベントハンドルを作成します。
    - :cpp:func:`ana_cmpr_new_etm_task` が別の ETM イベントで起動できるタスクハンドルを作成します。

    現在のアナログコンパレータドライバーでは:

    - ETM イベント型は :cpp:member:`ana_cmpr_etm_event_config_t::event_type` で選択
    - ソースチャンネルは :cpp:member:`ana_cmpr_etm_event_config_t::src_chan_id` で選択
    - 任意のイベント遅延は :cpp:member:`ana_cmpr_etm_event_config_t::event_delay` で設定
    - タスク型は :cpp:member:`ana_cmpr_etm_task_config_t::task_type` で選択

    コンパレータのイベントとタスクを ETM チャンネルへ接続する方法は、`ETM <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/etm.html>`_ を参照してください。

複数ソースチャンネルの利用
=====================================

一部のターゲットはコンパレータユニットあたり複数のソースチャンネルをサポートします。同じ基準に対して複数のアナログ入力をサンプルする必要がある場合、コンパレータが初期化状態のうちに追加ソースチャンネルを設定できます。

関連 API:

- :cpp:func:`ana_cmpr_add_src_chan`
- :cpp:func:`ana_cmpr_remove_src_chan`
- :cpp:func:`ana_cmpr_set_src_chan_cross_type`

例:

.. code:: c

    ana_cmpr_src_chan_config_t src_cfg = {
        .gpio_num = EXAMPLE_SRC_CHAN1_GPIO,
        .cross_type = ANA_CMPR_CROSS_ANY,
    };
    ESP_ERROR_CHECK(ana_cmpr_add_src_chan(cmpr, 1, &src_cfg));

複数ソースチャンネル使用時:

- チャンネルの追加・削除は :cpp:func:`ana_cmpr_enable` の前のみ行ってください。
- 設定済みソースチャンネルをすべて削除すると、:cpp:func:`ana_cmpr_enable` は ``ESP_ERR_INVALID_STATE`` で失敗します。
- :cpp:func:`ana_cmpr_set_src_chan_cross_type` が実行時に設定可能なのは ESP32-H2 のみです。

実行時観測とタイミング補助
======================================

次の API は汎用の実行時補助であり、マルチソース設定に限定されません。

- :cpp:func:`ana_cmpr_trigger_scan` がソフトウェアトリガのスキャンシーケンスを 1 回強制実行します（ソフトウェアトリガスキャンをサポートするターゲット）。
- :cpp:func:`ana_cmpr_get_output_level` がソースチャンネルの最新サンプル済みコンパレータ出力を読み取ります（出力レベル報告をサポートするターゲット）。
- :cpp:func:`ana_cmpr_get_clock_resolution_hz` が PAD_COMP_CLK の分解能（Hz）を返します。
- :cpp:func:`ana_cmpr_get_capture_timestamps` が現在/前回の横断タイムスタンプを読み取ります（キャプチャ対応ターゲット）。

ソフトウェアから現在のデジタル比較状態が必要なときは :cpp:func:`ana_cmpr_get_output_level` を使います。PAD_COMP_CLK ティック（キャプチャタイムスタンプなど）を時間単位へ変換するときは :cpp:func:`ana_cmpr_get_clock_resolution_hz` を使います。確定的なソフトウェア制御の更新タイミングが必要なときは :cpp:func:`ana_cmpr_trigger_scan` を使います。これには :cpp:func:`ana_cmpr_enable` が必要で、初期化状態では ``ESP_ERR_INVALID_STATE`` を返します。

意味のあるキャプチャタイムスタンプを得るには、ユニット作成時にキャプチャタイマーを有効にしてください。

.. code:: c

    ana_cmpr_config_t config = {
        .unit = 0,                            // Use a valid unit index for your target
        .clk_src = ANA_CMPR_CLK_SRC_DEFAULT,  // PAD_COMP_CLK source
        .ref_src = ANA_CMPR_REF_SRC_INTERNAL, // Reference mode used by your capture scenario
        .cross_type = ANA_CMPR_CROSS_ANY,     // Keep both crossing directions by default
        .src_chan0_gpio = 0,                  // Must match your board's source signal wiring
        .en_capture_timer = true,             // Required for capture timestamp APIs
    };

ティックを時間へ変換する例:

.. code:: c

    uint32_t resolution_hz = 0;
    uint32_t current_ticks = 0;
    ESP_ERROR_CHECK(ana_cmpr_get_clock_resolution_hz(cmpr, &resolution_hz));
    ESP_ERROR_CHECK(ana_cmpr_get_capture_timestamps(cmpr, 0, &current_ticks, NULL));
    uint32_t time_us = (uint32_t)(((uint64_t)current_ticks * 1000000U) / resolution_hz);

実用的な設定上の注意
=============================

クロック源の選択
-------------------------

コンパレータクロックはサンプリング動作に影響します。特別なクロック要件がない限り、多くの用途では :cpp:enumerator:`ANA_CMPR_CLK_SRC_DEFAULT` を使ってください。

一部のターゲットでは、アナログコンパレータのクロック源は他の GPIO 拡張系ペリフェラルと共有され得ます。異なるペリフェラルが互換性のないクロック源を要求すると、初期化が失敗することがあります。

内部基準レベルの選択
-------------------------------------

内部基準は任意の電圧（ボルト）ではなく、VDD に対するパーセンテージとして定義されます。

次の場合に便利です。

- 入力信号が供給範囲に自然に追従する
- 中間電源や供給相対の単純なしきい値が欲しい

次の場合には向きません。

- VDD 変動に依存しない精密しきい値が必要
- しきい値を粗い段階ではなく連続的に変える必要がある

デバウンスの調整
----------------

デバウンスは実機で最初に調整するパラメータの 1 つです。

- デバウンス不足: しきい値付近での重複割り込みや不安定なイベント動作
- デバウンス過多: 速く変化する信号での横断取りこぼし

すべてのアプリケーションに当てはまる単一の値はありません。小さめから始め、観測した信号動作に基づいて調整してください。

スキャンタイミングの調整
------------------------

スキャン対応ターゲットでは、スキャンタイミングと再サンプリングを併せて選んでください。

- より速い更新が必要なときは ``poll_period_us`` を短くする
- ノイズ除去を強めたいときは :cpp:member:`ana_cmpr_config_t::resample_limit` を大きくする
- 検出したい実効入力ダイナミクスよりはるかに遅いスキャン率は避ける

運用上の注意
=================

有効化・無効化のライフサイクル
------------------------------

コンパレータは次の単純なライフサイクルに従います。

1. 作成して設定する
2. 有効化する
3. アプリケーションを実行する
4. 削除前に無効化する

:cpp:func:`ana_cmpr_enable` と :cpp:func:`ana_cmpr_disable` はペアで使います。

有効中に調整する想定の実行時制御関数は限定的です。ソースチャンネル管理やスキャン設定などの設定関数は、有効化前に行う必要があります。

電源管理
----------------

``CONFIG_PM_ENABLE`` を有効にしていると、スリープやクロック変更がコンパレータに影響し得ます。ドライバーは必要に応じて内部で電源管理ロックを使うため、コンパレータ有効中はユニットがアクティブなあいだライトスリープを妨げることがあります。

消費電力が重要な場合は、必要なときだけコンパレータを有効にするようアプリケーションを構成してください。

IRAM 安全
---------

キャッシュ無効時もコンパレータ割り込みを動かし続ける必要がある場合は、``CONFIG_ANA_CMPR_ISR_CACHE_SAFE`` を有効にしてください。

その状況でも実行時制御関数を呼び続ける必要がある場合は、``CONFIG_ANA_CMPR_CTRL_FUNC_IN_IRAM`` を有効にしてください。

次の制御 API は IRAM に配置できます。

- :cpp:func:`ana_cmpr_set_internal_reference`
- :cpp:func:`ana_cmpr_set_debounce`
- :cpp:func:`ana_cmpr_set_src_chan_cross_type`
- :cpp:func:`ana_cmpr_trigger_scan`

スレッド安全性
--------------

ドライバーは、同じ :cpp:type:`ana_cmpr_handle_t` への並行 API 呼び出しに対してスレッドセーフになるよう設計されています。次を組み合わせます。

- ハンドルごとの FSM（INIT/ENABLE/WAIT）とアトミックな状態遷移による非互換操作の直列化
- 共有ソフトウェア状態とハードウェアレジスタをアトミックに更新する短いクリティカルセクション
- 作成/削除ウィンドウ向けのスロットライフサイクル保護

主なライフサイクル契約は変わりません。:cpp:func:`ana_cmpr_del_unit` の前に :cpp:func:`ana_cmpr_disable` を呼び、ユニット削除時にアクティブな依存オブジェクト（例: ETM ハンドル）が残っていないことを確認してください。

Kconfig オプション
------------------

最も関連の高い Kconfig オプションは次のとおりです。

- ``CONFIG_ANA_CMPR_ISR_CACHE_SAFE``
    キャッシュ無効時も既定の ISR パスを利用可能にします。キャッシュオフの時間帯でもコンパレータ割り込みが必要なら有効にしてください。
- ``CONFIG_ANA_CMPR_CTRL_FUNC_IN_IRAM``
    ISR から呼べる実行時制御 API を IRAM に配置し、キャッシュ無効時も呼び出せるようにします。
- ``CONFIG_ANA_CMPR_ENABLE_DEBUG_LOG``
    トラブルシュートと立ち上げ向けにドライバーのデバッグログを有効にします。バイナリサイズとログ詳細度が増えます。

例
========

.. list::

    :SOC_ANA_CMPR_SUPPORT_AUTO_SCAN: - :example:`peripherals/analog_comparator/auto_scan` は自動スキャンベースのしきい値検出を示します。コンパレータ有効後、ハードウェアが連続スキャンし出力をリアルタイム更新し、モニタ GPIO はターゲット能力に応じて割り込みまたは ETM 経由で駆動されます。
    :SOC_ANA_CMPR_SUPPORT_ETM_SCAN: - :example:`peripherals/analog_comparator/etm_periodic_scan` は GPTimer と ETM で周期コンパレータスキャンをトリガし、コンパレータ横断イベントからモニタ GPIO を駆動する方法を示します。

API リファレンス
================

ドライバー API
--------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/ana_cmpr.html>`_

ドライバー型
------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/ana_cmpr.html>`_
