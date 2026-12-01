静電容量式タッチセンサー
========================

:link_to_translation:`en:[English]`

{IDF_TARGET_TOUCH_SENSOR_VERSION:default="NOT_UPDATED", esp32="v1", esp32s2="v2", esp32s3="v2", esp32p4="v3", esp32h4="v3", esp32s31="v3"}

はじめに
--------

タッチセンサーシステムは、保護用の平らな表面の下に電極と関連する配線を載せた基板の上に構成されます。表面に触れると、静電容量の変化から、そのタッチが有効かどうかを判定します。

検出パッドは、マトリクスやスライダーなど、さまざまな組み合わせに配置できるため、より広い面積やより多くの点を検出できます。タッチパッドの検出処理は、ソフトウェアまたは専用のハードウェアタイマーが起動する、ハードウェア実装の有限状態機械（FSM）が制御します。

タッチセンサーの設計、動作、制御レジスタは、**{IDF_TARGET_NAME} テクニカルリファレンスマニュアル** > **On-Chip Sensors and Analog Signal Processing** [`PDF <{IDF_TARGET_TRM_EN_URL}#sensor>`__] を参照してください。

{IDF_TARGET_NAME} のタッチセンサーの詳しい設計と、ファームウェア開発の指針は、`Touch Sensor Application Note <https://github.com/espressif/esp-iot-solution/blob/release/v1.0/documents/touch_pad_solution/touch_sensor_design_en.md>`_ にあります。

静電容量式タッチセンサーの版の概要
----------------------------------

.. list-table::
    :header-rows: 1
    :widths: 18 15 67

    * - ハードウェア版
      - チップ
      - 主な機能
    * - V1
      - ESP32
      - バージョン 1。触れるとチャネルの値が下がります
    * - V2
      - ESP32-S2
      - バージョン 2。触れるとチャネルの値が上がります。ハードウェアフィルタ、ベンチマーク、防水、近接検出、スリープウェイクアップに対応します
    * - V2
      - ESP32-S3
      - バージョン 2。近接測定完了の割り込みに対応します
    * - V3
      - ESP32-P4
      - バージョン 3。周波数ホッピングに対応します
    * - V3
      - ESP32-H4
      - バージョン 3。周波数ホッピングに対応します
    * - V3
      - ESP32-S31
      - バージョン 3。周波数ホッピングに対応します

測定の原理
----------

タッチセンサーは、内部の電流または電圧バイアスでタッチチャネルを充放電します。内部容量と回路の浮遊容量により、タッチピンの信号はのこぎり波になります。指がタッチパッドに近づく、または触れると、タッチチャネルの静電容量が増え、充放電が遅くなって、のこぎり波の周期が長くなります。

.. only:: esp32

    タッチセンサーは、一定時間のあいだタッチチャネルを充放電し、充放電の回数を数えます。そのカウント結果が生データになります。1 回の充放電測定の時間は :cpp:member:`touch_sensor_sample_config_t::charge_times` で指定でき、2 回の測定の間隔は :cpp:member:`touch_sensor_config_t::meas_interval_us` で指定できます。

    .. figure:: ../../../_static/touch_pad-measurement-parameters.jpg
        :align: center
        :alt: タッチパッド - 測定パラメータの関係
        :figclass: align-center

        タッチセンサーの動作原理

.. only:: not esp32

    タッチセンサーは、決まった回数の充放電に費やしたクロックサイクル数を数えます。そのカウント結果が生データになります。1 回の測定での充放電回数は :cpp:member:`touch_sensor_sample_config_t::charge_duration_ms` で指定でき、2 回の測定の間隔は :cpp:member:`touch_sensor_config_t::meas_interval_us` で指定できます。

    .. figure:: ../../../_static/touch_pad-measurement-parameters-version2.png
        :align: center
        :alt: タッチパッド - 測定パラメータの関係
        :figclass: align-center

        タッチセンサーの動作原理

タッチセンサーチャネルの概要
----------------------------

.. include:: cap_touch_sens/{IDF_TARGET_PATH_NAME}.inc
    :start-after: touch-chan-mapping
    :end-before: ---

ドライバーの用語
----------------

- **タッチセンサーコントローラ**: タッチセンサーのコントローラです。タッチセンサーの設定と管理を担当します。
- **タッチセンサーチャネル**: 特定のタッチセンサーサンプリングチャネルです。タッチセンサーモジュールには複数のタッチチャネルがあり、通常はタッチパッドに接続して静電容量の変化を測ります。ドライバーでは、**1 つ** のチャネルのサンプリングを 1 回の ``measurement`` と呼び、登録された **すべて** のチャネルの走査を 1 回の ``scan`` と呼びます。

.. only:: not esp32 and not esp32s2 and not esp32s3

  - **タッチセンサーのサンプリング設定**: サンプリングに関係するハードウェア設定の全体を指します。充電回数、充電周波数、測定間隔などを設定して、タッチチャネルのサンプリング方法を決められます。{IDF_TARGET_NAME} は複数組のサンプル設定に対応しているため、周波数ホッピングに対応します。

.. only:: esp32 or esp32s2 or esp32s3

  - **タッチセンサーのサンプリング設定**: サンプリングに関係するハードウェア設定の全体を指します。充電回数、充電周波数、測定間隔などを設定して、タッチチャネルのサンプリング方法を決められます。{IDF_TARGET_NAME} が対応しているサンプル設定は 1 組だけなので、周波数ホッピングには対応しません。

ファイル構成
------------

.. figure:: ../../../_static/diagrams/cap_touch_sens/touch_file_structure.svg
    :align: center
    :alt: タッチセンサードライバーのファイル構成

    タッチセンサードライバーのファイル構成

有限状態機械
------------

次の図は、タッチセンサードライバーの状態機械です。関数を呼んだあとのドライバーの状態と、状態遷移の制約を示します。

.. figure:: ../../../_static/diagrams/cap_touch_sens/touch_state_machine.svg
    :align: center
    :alt: タッチセンサードライバーの有限状態機械

    タッチセンサードライバーの有限状態機械

上の図はタッチセンサードライバーの有限状態機械であり、異なる API を呼ぶことで状態がどう移るかを示します。図中の ``<other_configurations>`` は、タッチセンサーコントローラやチャネルの再設定、コールバック登録、フィルタなど、その他の任意の設定を表します。

.. note::

    :cpp:func:`touch_channel_read_data` は、チャネルを登録したあと（つまり ``INIT`` 状態以降）であればいつでも呼べます。ただし、データの妥当性には注意してください。

機能の紹介
----------

機能で分類すると、静電容量式タッチセンサーの API は主に次のとおりです。

.. list::

  - :ref:`touch-ctrl`
  - :ref:`touch-chan`
  - :ref:`touch-filter`
  - :ref:`touch-callback`
  - :ref:`touch-enable`
  - :ref:`touch-conti-scan`
  - :ref:`touch-oneshot-scan`
  - :ref:`touch-read`
  :SOC_TOUCH_SUPPORT_BENCHMARK: - :ref:`touch-benchmark`
  :SOC_TOUCH_SUPPORT_WATERPROOF: - :ref:`touch-waterproof`
  :SOC_TOUCH_SUPPORT_PROX_SENSING: - :ref:`touch-prox-sensing`
  :SOC_TOUCH_SUPPORT_SLEEP_WAKEUP: - :ref:`touch-sleep-wakeup`
  :SOC_TOUCH_SUPPORT_DENOISE_CHAN: - :ref:`touch-denoise-chan`

.. _touch-ctrl:

タッチセンサーコントローラの管理
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

タッチセンサーはコントローラハンドル :cpp:type:`touch_sensor_handle_t` で制御します。:cpp:func:`touch_sensor_new_controller` で初期化し、割り当てます。

.. code-block:: c

    // Some target has multiple sets of sample configuration can be set, here take one for example
    #define SAMPLE_NUM 1
    touch_sensor_handle_t sens_handle = NULL;
    // sample configuration
    touch_sensor_sample_config_t sample_cfg[SAMPLE_NUM] = {
        // Specify sample configuration or apply the default sample configuration via `TOUCH_SENSOR_Vn_DEFAULT_SAMPLE_CONFIG`
        // ...
    };
    // Use the default touch controller configuration
    touch_sensor_config_t touch_cfg = TOUCH_SENSOR_DEFAULT_BASIC_CONFIG(SAMPLE_NUM, sample_cfg);
    // Allocate a new touch sensor controller handle
    ESP_ERROR_CHECK(touch_sensor_new_controller(&touch_cfg, &sens_handle));

コントローラハンドルを削除し、ソフトウェアとハードウェアのリソースを解放するには、:cpp:func:`touch_sensor_del_controller` を呼びます。ただし、登録済みのタッチチャネルなど、コントローラを基にしたほかのリソースを先に削除する必要があります。そうしないと、直接は削除できません。

.. code-block:: c

    ESP_ERROR_CHECK(touch_sensor_del_controller(sens_handle));

コントローラを有効にする前であれば、:cpp:func:`touch_sensor_reconfig_controller` で設定を更新することもできます。

.. code-block:: c

    touch_sensor_config_t touch_cfg = {
        // New controller configurations
        // ...
    };
    ESP_ERROR_CHECK(touch_sensor_reconfig_controller(sens_handle, &touch_cfg));

.. _touch-chan:

タッチセンサーチャネルの管理
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

タッチセンサーモジュールには複数のタッチチャネルがあります。タッチセンサーチャネルはチャネルハンドル :cpp:type:`touch_channel_handle_t` で制御します。:cpp:func:`touch_sensor_new_channel` で初期化し、割り当てます。

.. code-block:: c

    // ...
    touch_channel_config_t chan_cfg = {
        // Touch channel configurations
        // ...
    };
    touch_channel_handle_t chan_handle = NULL;
    int chan_id = 0;
    // Allocate a new touch sensor controller handle
    ESP_ERROR_CHECK(touch_sensor_new_channel(sens_handle, chan_id, &chan_cfg, &chan_handle));

タッチチャネルのハンドルを削除し、ソフトウェアとハードウェアのリソースを解放するには、:cpp:func:`touch_sensor_del_channel` を呼びます。

.. code-block:: c

    ESP_ERROR_CHECK(touch_sensor_del_channel(chan_handle));

コントローラを有効にする前であれば、:cpp:func:`touch_sensor_reconfig_channel` で設定を更新することもできます。

.. code-block:: c

    touch_channel_config_t chan_cfg = {
        // New touch channel configurations
        // ...
    };
    ESP_ERROR_CHECK(touch_sensor_reconfig_channel(chan_handle, &chan_cfg));

.. _touch-filter:

フィルタの設定
^^^^^^^^^^^^^^

フィルタは、用途に応じて安定性を高めます。:cpp:func:`touch_sensor_config_filter` を呼び、設定 :cpp:type:`touch_sensor_filter_config_t` を指定すると、フィルタを登録できます。これらの設定は、主にベンチマークと読み取り値をどうフィルタし、どう更新するかを決めます。すべてのタッチチャネルがこのフィルタを共有することに注意してください。

フィルタの登録を解除するには、:cpp:func:`touch_sensor_config_filter` を再び呼び、第 2 引数（:cpp:type:`touch_sensor_filter_config_t` のポインタ）を ``NULL`` にします。

.. only:: esp32

    タッチセンサーのバージョン {IDF_TARGET_TOUCH_SENSOR_VERSION} は、ハードウェアフィルタにはネイティブに対応していません。ただしドライバーは、``esp_timer`` を基に、定期的に起動するソフトウェアフィルタを設定できます。ソフトウェアフィルタの間隔は :cpp:member:`touch_sensor_filter_config_t::interval_ms` で指定できます。さらに :cpp:member:`touch_sensor_filter_config_t::data_filter_fn` では、独自のフィルタ関数を指定できます。特別なフィルタ要件がなければ、このインターフェースを ``NULL`` にして、ドライバーの既定フィルタを使えます。

.. only:: not esp32

    タッチセンサーのバージョン {IDF_TARGET_TOUCH_SENSOR_VERSION} は、ハードウェアフィルタに対応しています。ベンチマークのフィルタと更新の方針は :cpp:member:`touch_sensor_filter_config_t::benchmark` で設定でき、読み取り値のフィルタは :cpp:member:`touch_sensor_filter_config_t::data` で設定できます。

.. code-block:: c

    // ...
    touch_sensor_filter_config_t filter_config = {
        // Filter configurations
        // ...
    };
    // Register the filter
    ESP_ERROR_CHECK(touch_sensor_config_filter(sens_handle, &filter_config));
    // ...
    // Deregister the filter
    ESP_ERROR_CHECK(touch_sensor_config_filter(sens_handle, NULL));

.. _touch-callback:

コールバック
^^^^^^^^^^^^

:cpp:func:`touch_sensor_register_callbacks` を呼ぶと、タッチセンサーのイベントコールバックを登録できます。タッチセンサーのイベント（``on_active`` や ``on_inactive`` など）が発生すると、対応するコールバックが呼ばれ、上位のアプリケーションでイベントを処理できます。

一般的な例では、現在のタッチチャネルの測定データが ``benchmark`` + ``active_threshold`` を超えると、そのチャネルはアクティブになり、ドライバーは ``on_active`` コールバックを呼んでアプリケーション層へ知らせます。同様に、アクティブなチャネルの測定データが ``benchmark`` + ``active_threshold`` より低くなると、そのチャネルは非アクティブになり、``on_inactive`` が呼ばれて、チャネルが放されたことを知らせます。

.. note::

    トリガーと解放を安定させるため、``active_hysteresis`` と ``debounce_cnt`` を設定して、ジッタやノイズによる頻繁なトリガーを避けられます。

対応しているコールバックの詳細は、:cpp:type:`touch_event_callbacks_t` を参照してください。

.. code-block:: c

    touch_event_callbacks_t callbacks = {
        .on_active = example_touch_on_active_cb,
        // Other callbacks
        // ...
    };
    // Register callbacks
    ESP_ERROR_CHECK(touch_sensor_register_callbacks(sens_handle, &callbacks, NULL));

    // To deregister callbacks, set the corresponding callback to NULL
    callbacks.on_active = NULL;
    // Other callbacks to deregister
    // ...
    ESP_ERROR_CHECK(touch_sensor_register_callbacks(sens_handle, &callbacks, NULL));

.. _touch-enable:

有効化と無効化
^^^^^^^^^^^^^^

タッチコントローラとタッチチャネルの設定が終わったら、:cpp:func:`touch_sensor_enable` を呼んでタッチセンサーコントローラを有効にできます。``READY`` 状態に入り、登録されたチャネルの電源が入ります。そのあと、タッチデータの走査とサンプリングを始められます。走査と読み取りができるのは、コントローラが有効なあいだだけです。コントローラやチャネルの設定を更新したい場合は、先に :cpp:func:`touch_sensor_disable` を呼びます。

.. code-block:: c

    // Enable touch sensor
    ESP_ERROR_CHECK(touch_sensor_enable(sens_handle));
    // ...
    // Disable touch sensor
    ESP_ERROR_CHECK(touch_sensor_disable(sens_handle));

.. _touch-conti-scan:

連続スキャン
^^^^^^^^^^^^

タッチコントローラが有効な状態で :cpp:func:`touch_sensor_start_continuous_scanning` を呼ぶと、登録されたすべてのタッチチャネルの連続スキャンを開始できます。これらのタッチチャネルの読み取り値は、スキャンのたびに自動で更新されます。:cpp:func:`touch_sensor_stop_continuous_scanning` を呼ぶと、連続スキャンを停止できます。

.. code-block:: c

    // Start continuous scan
    ESP_ERROR_CHECK(touch_sensor_start_continuous_scanning(sens_handle));
    // ...
    // Stop continuous scan
    ESP_ERROR_CHECK(touch_sensor_stop_continuous_scanning(sens_handle));

.. _touch-oneshot-scan:

ワンショットスキャン
^^^^^^^^^^^^^^^^^^^^

タッチコントローラが有効な状態で :cpp:func:`touch_sensor_trigger_oneshot_scanning` を呼ぶと、登録されたすべてのタッチチャネルに対する 1 回限りのスキャンを起動できます。ワンショットスキャンはブロッキング関数であり、スキャンが終わるまでブロックし、終わってから戻ります。連続スキャンを開始したあとに、ワンショットスキャンを起動することはできません。

.. code-block:: c

    // Trigger an oneshot scan with timeout 1000 ms
    ESP_ERROR_CHECK(touch_sensor_trigger_oneshot_scanning(sens_handle, 1000));

.. _touch-read:

測定データを読む
^^^^^^^^^^^^^^^^

:cpp:func:`touch_channel_read_data` を呼ぶと、種類の異なるデータを読めます。ベンチマークや平滑化データなどです。対応しているデータの種類は :cpp:type:`touch_chan_data_type_t` を参照してください。

.. only:: not esp32 and not esp32s2 and not esp32s3

    {IDF_TARGET_NAME} は、複数組のサンプル設定を構成することで周波数ホッピングに対応します。:cpp:func:`touch_channel_read_data` は、1 回の呼び出しで各サンプル設定のデータを読み出せます。サンプル設定の数は :cpp:member:`touch_sensor_config_t::sample_cfg_num` で決まります。第 3 引数 ``*data`` には、設定数以上の長さの配列を渡します。そのチャネルの測定データはすべて、この配列に格納されます。

.. code-block:: c

    #define SAMPLE_NUM  1  // Take one sample configuration set for example
    uint32_t smooth_data[SAMPLE_NUM] = {};
    // Read the smooth data
    ESP_ERROR_CHECK(touch_channel_read_data(chan_handle, TOUCH_CHAN_DATA_TYPE_SMOOTH, smooth_data));

.. only:: SOC_TOUCH_SUPPORT_BENCHMARK

    .. _touch-benchmark:

    ベンチマークの設定
    ^^^^^^^^^^^^^^^^^^

    通常、ベンチマークを手動で設定する必要はありません。必要なら :cpp:func:`touch_channel_config_benchmark` を呼び、ベンチマークを現在の平滑値へ強制的にリセットできます。

    .. code-block:: c

        touch_chan_benchmark_config_t benchmark_cfg = {
            // Benchmark operations
            // ...
        };
        ESP_ERROR_CHECK(touch_channel_config_benchmark(chan_handle, &benchmark_cfg));

.. only:: SOC_TOUCH_SUPPORT_WATERPROOF

    .. _touch-waterproof:

    防水の設定
    ^^^^^^^^^^

    {IDF_TARGET_NAME} は防水に対応しています。:cpp:func:`touch_sensor_config_waterproof` を呼び、設定 :cpp:type:`touch_waterproof_config_t` を指定すると、防水を登録できます。防水機能には 2 つの部分があります。

    - 浸水（水中）対策: :cpp:member:`touch_waterproof_config_t::guard_chan` を指定して、浸水を検出できます。通常は基板上のリングとして設計し、ほかのすべてのタッチパッドを囲みます。このガードリングチャネルがトリガーされると、タッチパネルが水に浸かっていることを意味し、誤ったトリガーを避けるため、すべてのタッチチャネルが測定を停止します。
    - 水滴対策: :cpp:member:`touch_waterproof_config_t::shield_chan` を指定して、湿気を検出できます。通常は基板上のグリッド配置を使い、タッチパネル全体を覆います。シールドチャネルは、現在のタッチチャネルと同期して充放電します。水滴がシールドチャネルと通常のタッチチャネルの両方を覆っているとき、:cpp:member:`touch_waterproof_config_t::shield_drv` は水滴が引き起こす電気的結合を強め、その外乱に基づいてアクティブしきい値を設定し直し、水滴がもたらす影響を除きます。

    防水機能の登録を解除するには、:cpp:func:`touch_sensor_config_waterproof` を再び呼び、第 2 引数（:cpp:type:`touch_waterproof_config_t` のポインタ）を ``NULL`` にします。

    .. code-block:: c

        touch_waterproof_config_t waterproof_cfg = {
            // Waterproof configurations
            // ...
        };
        // Register waterproof function
        ESP_ERROR_CHECK(touch_sensor_config_waterproof(sens_handle, &waterproof_cfg));
        // ...
        // Deregister waterproof function
        ESP_ERROR_CHECK(touch_sensor_config_waterproof(sens_handle, NULL));

.. only:: SOC_TOUCH_SUPPORT_PROX_SENSING

    .. _touch-prox-sensing:

    近接検出の設定
    ^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} は近接検出に対応しています。:cpp:func:`touch_sensor_config_proximity_sensing` を呼び、設定 :cpp:type:`touch_proximity_config_t` を指定すると、近接検出を登録できます。

    .. only:: not esp32s2 and not esp32s3

        近接検出による静電容量の変化は、物理的な接触による変化よりはるかに小さいため、検出面積を増やす目的で、基板上に広い銅箔を使うことがよくあります。さらに、感度を高めるため、複数回のスキャンが必要で、各スキャンの結果はドライバー内で累積されます。スキャン回数（ラウンド）は :cpp:member:`touch_proximity_config_t::scan_times` で決まり、1 回のスキャンでの近接チャネルの充電回数は :cpp:member:`touch_proximity_config_t::charge_times` で決まります。一般に、スキャン回数と充電回数を増やすほど感度は上がります。ただし感度が高すぎると、読み取り値は不安定になります。アプリケーションに合わせて適切なパラメータを決めてください。

    .. only:: esp32s2 or esp32s3

        近接検出による静電容量の変化は、物理的な接触による変化よりはるかに小さいため、検出面積を増やす目的で、基板上に広い銅箔を使うことがよくあります。さらに、感度を高めるため、複数回のスキャンが必要で、各スキャンの結果はドライバー内で累積されます。スキャン回数（ラウンド）は :cpp:member:`touch_proximity_config_t::scan_times` で決まります。一般に、スキャン回数と充電回数を増やすほど感度は上がります。ただし感度が高すぎると、読み取り値は不安定になります。アプリケーションに合わせて適切なパラメータを決めてください。

    累積された近接データは、データの種類 :cpp:enumerator:`TOUCH_CHAN_DATA_TYPE_PROXIMITY` を指定して :cpp:func:`touch_channel_read_data` で読めます。

    近接検出の登録を解除するには、:cpp:func:`touch_sensor_config_proximity_sensing` を再び呼び、第 2 引数（:cpp:type:`touch_proximity_config_t` のポインタ）を ``NULL`` にします。

    .. code-block:: c

        touch_proximity_config_t prox_cfg = {
            // Proximity sensing configuration
            // ...
        };
        // Register the proximity sensing
        ESP_ERROR_CHECK(touch_sensor_config_proximity_sensing(sens_handle, &prox_cfg));
        // ...
        // Deregister the proximity sensing
        ESP_ERROR_CHECK(touch_sensor_config_proximity_sensing(sens_handle, NULL));


.. only:: SOC_TOUCH_SUPPORT_SLEEP_WAKEUP

    .. _touch-sleep-wakeup:

    スリープウェイクアップの設定
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} は、タッチセンサーをウェイクアップソースにして、ライトスリープまたはディープスリープからチップを起こすことに対応しています。:cpp:func:`touch_sensor_config_sleep_wakeup` を呼び、設定 :cpp:type:`touch_sleep_config_t` を指定すると、ウェイクアップ機能を登録できます。

    タッチセンサーのスリープウェイクアップを登録すると、スリープ後もチップはタッチチャネルのサンプリングを続けるため、スリープ中の消費電力が増えます。スリープ中の消費電力を下げるには、充放電の回数を減らしたり、サンプリング間隔を延ばしたりできます。

    さらに、メインコアがスリープしているあいだのサンプリングやウェイクアップは、すべてハードウェアが行います。このドライバーはメインコアで動くため、スリープ中の読み取りや設定のような機能は提供できません。

    .. only:: SOC_RISCV_COPROC_SUPPORTED

        スリープ中にタッチセンサーを読んだり設定したりするには、`超低消費電力（ULP）コプロセッサ（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ulp.html>`_ を基にしたドライバー ``components/ulp/subproject/components/ulp_riscv/include/ulp_riscv_touch_ulp_core.h`` を使えます。

    .. list::

        - ライトスリープからのウェイクアップ: :cpp:member:`slp_wakeup_lvl` を :cpp:enumerator:`TOUCH_LIGHT_SLEEP_WAKEUP` に設定すると、タッチセンサーによるライトスリープからのウェイクアップを有効にできます。登録されたどのタッチチャネルでも、チップをライトスリープから起こせます。
        :esp32: - ディープスリープからのウェイクアップ: :cpp:member:`slp_wakeup_lvl` を :cpp:enumerator:`TOUCH_DEEP_SLEEP_WAKEUP` に設定すると、タッチセンサーによるディープスリープからのウェイクアップを有効にできます。バージョン {IDF_TARGET_TOUCH_SENSOR_VERSION} では、ディープスリープからのウェイクアップを有効にすると、タッチセンサーの動作を維持するため、ディープスリープ中も RTC ドメインの電源が入り続けます。このとき、登録されたどのタッチセンサーチャネルでもサンプリングを続け、ディープスリープからのウェイクアップに対応します。
        :not esp32: - ディープスリープからのウェイクアップ: :cpp:member:`slp_wakeup_lvl` を :cpp:enumerator:`TOUCH_DEEP_SLEEP_WAKEUP` に設定するだけでなく、:cpp:member:`deep_slp_chan` も追加で指定します。消費電力を下げるため、RTC_PERIPH の電源ドメインがオフのときは、指定したチャネルだけがチップをディープスリープから起こせます。ドライバーは :cpp:member:`deep_slp_sens_cfg` により、ディープスリープ用の別の設定一式も保存できます。この設定はディープスリープ中だけ有効なので、さらに電力を抑えるようにカスタマイズできます。ディープスリープから起きたあとは、以前の設定へ戻ります。:cpp:member:`slp_wakeup_lvl` が :cpp:enumerator:`TOUCH_DEEP_SLEEP_WAKEUP` のときは、ディープスリープからのウェイクアップだけでなく、ライトスリープからのウェイクアップも有効になることに注意してください。

    .. only:: not esp32

        ディープスリープ中に RTC_PERIPH ドメインの電源を落とすかどうかは、:cpp:member:`touch_sleep_config_t::deep_slp_allow_pd` で決められます。許可すると、チップがディープスリープに入ったあと RTC_PERIPH ドメインの電源は落ち、指定した :cpp:member:`touch_sleep_config_t::deep_slp_chan` だけがチップをディープスリープから起こせます。許可しない場合は、有効なすべてのタッチチャネルがチップをディープスリープから起こせます。

    スリープウェイクアップ機能の登録を解除するには、:cpp:func:`touch_sensor_config_sleep_wakeup` を再び呼び、第 2 引数（:cpp:type:`touch_sleep_config_t` のポインタ）を ``NULL`` にします。

    .. code-block:: c

        touch_sleep_config_t light_slp_cfg = TOUCH_SENSOR_DEFAULT_LSLP_CONFIG();
        // Register the light sleep wake-up
        ESP_ERROR_CHECK(touch_sensor_config_sleep_wakeup(sens_handle, &light_slp_cfg));
        // ...
        // Deregister the light sleep wake-up
        ESP_ERROR_CHECK(touch_sensor_config_sleep_wakeup(sens_handle, NULL));
        // Default Deep-sleep wake-up configurations: RTC_PERIPH will keep power on during the Deep-sleep,
        // All enabled touch channel can wake-up the chip from Deep-sleep
        touch_sleep_config_t deep_slp_cfg = TOUCH_SENSOR_DEFAULT_DSLP_CONFIG();
        // Default Deep-sleep wake-up power down configurations: RTC_PERIPH will be powered down during the Deep-sleep,
        // only the specified sleep pad can wake-up the chip from Deep-sleep
        // touch_sleep_config_t deep_slp_cfg = TOUCH_SENSOR_DEFAULT_DSLP_PD_CONFIG(sleep_channel, slp_chan_thresh1, ...);
        // Register the deep sleep wake-up
        ESP_ERROR_CHECK(touch_sensor_config_sleep_wakeup(sens_handle, &deep_slp_cfg));

.. only:: SOC_TOUCH_SUPPORT_DENOISE_CHAN

    .. _touch-denoise-chan:

    ノイズ除去チャネルの設定
    ^^^^^^^^^^^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} は、ノイズ除去チャネルによる内部の背景ノイズ抑制に対応しています。:cpp:func:`touch_sensor_config_denoise_channel` を呼び、設定 :cpp:type:`touch_denoise_chan_config_t` を指定すると、ノイズ除去チャネルを登録できます。

    ノイズ除去チャネルは、外部へ出ていない内部チャネルです。ノイズ除去チャネルを有効にすると、ほかのタッチチャネルのサンプルデータからノイズ除去チャネルのデータが自動で引かれるため、タッチチャネルの最終的な測定結果は元のデータより小さくなります。

    通常のタッチチャネル設定に加え、ノイズ除去チャネルに接続する基準容量は :cpp:member:`touch_denoise_chan_config_t::ref_cap` で設定できます。ノイズ抑制の分解能は :cpp:member:`touch_denoise_chan_config_t::resolution` で設定できます。分解能が高いほど、ノイズ除去チャネルのサンプルデータは大きく、より正確になり、抑制効果も良くなります。同時に、ほかのタッチチャネルのサンプリング値の減衰も大きくなります。

    たとえば、ノイズ除去チャネルの分解能が :cpp:enumerator:`touch_denoise_chan_resolution_t::TOUCH_DENOISE_CHAN_RESOLUTION_BIT8`、つまりサンプルデータの最大値が ``255`` だとします。通常のタッチチャネルの実際のサンプルデータが ``10000``、ノイズ除去チャネルのサンプルデータが ``100`` なら、タッチチャネルの最終的な測定結果は ``10000 - 100 = 9900`` です。分解能を :cpp:enumerator:`touch_denoise_chan_resolution_t::TOUCH_DENOISE_CHAN_RESOLUTION_BIT12`、つまりサンプルデータの最大値 ``4095`` まで上げると、分解能は ``16`` 倍になります。そのためノイズ除去チャネルのサンプルデータは約 ``100 * 16 = 1600`` になり、このタッチチャネルの最終的な測定結果は ``10000 - 1600 = 8400`` です。

    ノイズ除去チャネルの登録を解除するには、:cpp:func:`touch_sensor_config_denoise_channel` を再び呼び、第 2 引数（:cpp:type:`touch_denoise_chan_config_t` のポインタ）を ``NULL`` にします。

    .. code-block:: c

        touch_denoise_chan_config_t denoise_cfg = {
            // Denoise channel configurations
            // ...
        }
        // Register the denoise channel
        ESP_ERROR_CHECK(touch_sensor_config_denoise_channel(sens_handle, &denoise_cfg));
        // ...
        // Deregister the denoise channel
        ESP_ERROR_CHECK(touch_sensor_config_denoise_channel(sens_handle, NULL));

アプリケーション例
------------------

    - :example:`peripherals/touch_sensor/touch_sens_basic` は、タッチチャネルを登録してデータを読む方法を示します。ハードウェア要件とプロジェクトの設定手順も含みます。
    - :example:`peripherals/touch_sensor/touch_sens_sleep` は、タッチセンサーでチップをライトスリープまたはディープスリープから起こす方法を示します。

アプリケーションノート
----------------------

タッチセンサーの消費電力
^^^^^^^^^^^^^^^^^^^^^^^^

タッチセンサーの測定は容量の充放電を行うため、比較的消費電力の大きい周辺機能です。消費電力の要件が厳しいアプリケーションでは、次の方法が消費電力の低減に役立ちます。

.. list::

    - タッチチャネルの数を減らします。シングルプレス、ダブルプレス、長押しなどの複数の機能を同じチャネルにまとめれば、タッチセンサーの数を減らせます。
    - 測定間隔を延ばします。測定間隔 :cpp:member:`touch_sensor_config_t::meas_interval_us` を延ばすと測定頻度が下がり、消費電力が下がります。
    :esp32: - 1 回の測定時間を短くします。1 回の測定時間 :cpp:member:`touch_sensor_sample_config_t::charge_duration_ms` を短くすると、充放電の回数が減り、消費電力が下がります。
    :not esp32: - 1 回の測定の充放電回数を減らします。1 回の測定の充放電回数 :cpp:member:`touch_sensor_sample_config_t::charge_times` を下げると、消費電力が下がります。
    :esp32s2 or esp32s3: - 電流バイアスの種類をセルフバイアスにします。:cpp:member:`touch_sensor_sample_config_t::bias_type` を :cpp:enumerator:`touch_bias_type_t::TOUCH_BIAS_TYPE_SELF` に設定するとセルフバイアスを使えます。省電力ですが、安定性は下がります。
    :esp32 or esp32s2 or esp32s3: - 充放電の振幅を下げます。:cpp:member:`touch_sensor_sample_config_t::charge_volt_lim_l` と :cpp:member:`touch_sensor_sample_config_t::charge_volt_lim_h` は、放電中の下限電圧と充電中の上限電圧を指定します。両方の電圧制限と、両者の電圧差を小さくすることでも、消費電力を下げられます。
    :esp32 or esp32s2 or esp32s3: - 電流バイアスの強さを下げます。:cpp:member:`touch_channel_config_t::charge_speed` （電流バイアスの電流の大きさ）を下げると、消費電力の低減に役立ちます。
    :not esp32 and not esp32s2 and not esp32s3: - LDO の電圧バイアスの強さを下げます。:cpp:member:`touch_channel_config_t::bias_volt` を下げると、消費電力を減らせます。

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/cap_touch_sens.html>`_
