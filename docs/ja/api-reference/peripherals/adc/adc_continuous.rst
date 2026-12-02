アナログ・デジタルコンバータ（ADC）連続モードドライバー
========================================================

:link_to_translation:`en:[English]`

はじめに
--------

この文書は、{IDF_TARGET_NAME} の ADC 連続モードドライバーを説明します。

連続モードでは、ADC は 1 つ以上のアナログ入力チャネルに対して自動的に高速サンプリングを行い、結果を DMA 経由で効率的にメモリへ転送します。周期的または高頻度のデータ取得が必要なアプリケーションに適しています。

単発のオンデマンド ADC 変換を行うには、:doc:`ADC ワンショットモードドライバー <adc_oneshot>` を参照してください。

ドライバーの概念
----------------

ADC 連続モードでは、データは複数の変換結果からなる変換フレームに整理されます。

- 変換フレーム: 1 フレームに複数の変換結果が含まれます。変換フレームサイズは :cpp:func:`adc_continuous_new_handle` でバイト単位に設定します。
- 変換結果: 結果は :c:macro:`SOC_ADC_DIGI_RESULT_BYTES` で定義される複数バイトからなります。構造は :cpp:type:`adc_digi_output_data_t` で、ADC ユニット、ADC チャネル、生データを含みます。

.. image:: /../_static/diagrams/adc/adc_conversion_frame.png
    :scale: 100 %
    :align: center

機能の概要
----------

この文書の次の節では、ADC 連続モードドライバーのインストールと、複数 ADC チャネルから連続して変換結果を読み取る典型的な手順を説明します。

- :ref:`adc-continuous-resource-allocation`: ADC 連続モードドライバーを初期化するパラメータと、終了（deinit）方法を説明します。
- :ref:`adc-continuous-adc-configurations`: 連続モードで動作させる ADC の設定方法を説明します。
- :ref:`adc-continuous-adc-control`: ADC 制御関数を説明します。
- :ref:`adc-continuous-register-event-callbacks`: ユーザー固有コードを ADC 連続モードイベントコールバックに接続する方法を説明します。
- :ref:`adc-continuous-read-conversion-result`: ADC 変換結果の取得方法を説明します。
- :ref:`adc-continuous-hardware-limitations`: ADC 関連のハードウェア制限を説明します。
- :ref:`adc-continuous-power-management`: 電源管理に関する情報を説明します。
- :ref:`adc-continuous-iram-safe`: IRAM セーフな挙動を説明します。
- :ref:`adc-continuous-thread-safety`: ドライバーがスレッドセーフであることを保証する API を列挙します。


.. _adc-continuous-resource-allocation:

リソースの割り当て
^^^^^^^^^^^^^^^^^^

ADC 連続モードドライバーは {IDF_TARGET_NAME} の SAR ADC モジュールを基に実装されています。ESP ターゲットによって独立 ADC の数は異なることがあります。

ADC 連続モードドライバーハンドルを作成するには、必要な設定構造体 :cpp:type:`adc_continuous_handle_cfg_t` を用意します。

- :cpp:member:`adc_continuous_handle_cfg_t::max_store_buf_size`: プールの最大サイズ（バイト）を設定し、ドライバーは ADC 変換結果をプールに保存します。
- :cpp:member:`adc_continuous_handle_cfg_t::conv_frame_size`: ADC 変換フレームのサイズ（バイト）を設定します。
- :cpp:member:`adc_continuous_handle_cfg_t::flags`: ドライバー動作を変えるフラグを設定します。

  - ``flush_pool``: プールが満杯のとき、バッファプール内の古いデータを自動的にフラッシュし、新しいデータを書き込みます。そうでない場合、プール満杯時は新しい変換結果が失われます。


上記の ADC 設定のあと、用意した :cpp:type:`adc_continuous_handle_cfg_t` を渡して :cpp:func:`adc_continuous_new_handle` を呼びます。不正な引数、メモリ不足など様々な理由で失敗することがあります。

.. only:: esp32

    特に :c:macro:`ESP_ERR_NOT_FOUND` が返る場合、I2S0 周辺機能が使用中です。詳細は :ref:`adc-continuous-hardware-limitations` を参照してください。

.. only:: esp32s2

    特に :c:macro:`ESP_ERR_NOT_FOUND` が返る場合、SPI3 周辺機能が使用中です。詳細は :ref:`adc-continuous-hardware-limitations` を参照してください。

.. only:: SOC_GDMA_SUPPORTED

    特に :c:macro:`ESP_ERR_NOT_FOUND` が返る場合、空き GDMA チャネルがありません。

ADC 連続モードドライバーが不要になったら、:cpp:func:`adc_continuous_deinit` を呼んで終了してください。


.. only:: SOC_ADC_DIG_IIR_FILTER_SUPPORTED

    IIR フィルタ
    ~~~~~~~~~~~~

    ADC が連続モードで動作するとき、2 つの IIR フィルタが利用できます。ADC IIR フィルタを作成するには :cpp:type:`adc_continuous_iir_filter_config_t` を設定し、:cpp:func:`adc_new_continuous_iir_filter` を呼びます。

    - :cpp:member:`adc_digi_filter_config_t::unit`: ADC ユニットです。
    - :cpp:member:`adc_digi_filter_config_t::channel`: フィルタ対象の ADC チャネルです。
    - :cpp:member:`adc_digi_filter_config_t::coeff`: フィルタ係数です。

    .. only:: SOC_ADC_DIG_IIR_FILTER_UNIT_BINDED

            {IDF_TARGET_NAME} ではフィルタは ADC ユニット単位です。フィルタを有効にすると、その ADC ユニット内の有効なすべてのチャネルがフィルタされます。フィルタ機能使用時はユニットあたり 1 チャネルのみ有効にすることを推奨します。フィルタ結果は直前の結果に依存するため、複数チャネルを有効にすると結果が混ざるのを避けられません。

    フィルタを解放するには :cpp:func:`adc_del_continuous_iir_filter` を呼びます。

    .. only:: not SOC_ADC_DIG_IIR_FILTER_UNIT_BINDED

        .. note::

            同じ ADC チャネルで両方のフィルタを使うと、最初の 1 つだけが有効になります。

.. only:: SOC_ADC_MONITOR_SUPPORTED

    モニタ
    ~~~~~~

    ADC が連続モードで動作するとき、{IDF_TARGET_SOC_ADC_DIGI_MONITOR_NUM} 個のモニタが利用できます。動作中の ADC チャネルにモニタのしきい値を 1 つまたは 2 つ設定でき、変換結果がしきい値外なら各サンプルループで割り込みが発生します。ADC モニタを作成するには :cpp:type:`adc_monitor_config_t` を設定し、:cpp:func:`adc_new_continuous_monitor` を呼びます。

    - :cpp:member:`adc_monitor_config_t::adc_unit`: 監視するチャネルが属する ADC ユニットを設定します。
    - :cpp:member:`adc_monitor_config_t::channel`: 監視するチャネルです。
    - :cpp:member:`adc_monitor_config_t::h_threshold`: 高しきい値。この値より大きい変換結果で割り込み。使わない場合は -1。
    - :cpp:member:`adc_monitor_config_t::l_threshold`: 低しきい値。この値より小さい変換結果で割り込み。使わない場合は -1。

    モニタ作成後、次の API でアプリケーションを構築できます。

    - :cpp:func:`adc_continuous_monitor_enable`: モニタを有効にします。
    - :cpp:func:`adc_continuous_monitor_disable`: モニタを無効にします。
    - :cpp:func:`adc_continuous_monitor_register_event_callbacks`: ADC 値がしきい値を超えたときに動作するユーザーコールバックを登録します。
    - :cpp:func:`adc_del_continuous_monitor`: 作成したモニタを削除しリソースを解放します。

    .. only:: esp32s2

        .. NOTE::

            {IDF_TARGET_NAME} には次のハードウェア制限があります。
            1. 1 モニタあたりしきい値は 1 つだけです。
            2. 1 ADC ユニットあたりモニタは 1 つだけです。
            3. ADC 連続モードドライバーで特定 ADC ユニットの有効チャネルはすべて監視されます。:cpp:member:`adc_monitor_config_t::channel` は使われません。

    モニタ機能はゼロクロス検出の実装に使えます。ADC は負の入力を直接扱えないため、測定前に元信号へ追加の **DC バイアス** を加える必要があります。

    まず回路で DC バイアスを加え、負信号を ADC の測定範囲へ「シフト」します。測定範囲は `TRM <{IDF_TARGET_TRM_EN_URL}>`__ の On-Chip Sensor and Analog Signal Processing を参照してください。例として 1 V バイアスを加えると -1 V～+1 V の信号は 0 V～2 V になります。適切な高低しきい値を設定すれば、入力がゼロ付近に来たことを検出し、位相変化を識別できます。詳細は下の例を参照してください。

    .. code:: c

        // Initialize the ADC monitor handle
        adc_monitor_handle_t adc_monitor_handle = NULL;

        // Configure the ADC monitor
        adc_monitor_config_t zero_crossing_config = {
            .adc_unit = EXAMPLE_ADC_UNIT_1,      // Specify the ADC unit to monitor
            .channel = EXAMPLE_ADC_CHANNEL_0,    // Specify the ADC channel to monitor
            .h_threshold = 1100,                 // Set the high threshold close to the DC bias and adjust it as needed
            .l_threshold = 900,                 // Set the low threshold close to the DC bias and adjust it as needed
        };

        // Create the ADC monitor
        ESP_ERROR_CHECK(adc_new_continuous_monitor(&zero_crossing_config, &adc_monitor_handle));

        // Register the callback function
        adc_monitor_evt_cbs_t zero_crossing_cbs = {
            .on_over_high_thresh = example_on_exceed_high_thresh,
            .on_below_low_thresh = example_on_below_low_thresh,
        };

        ESP_ERROR_CHECK(adc_continuous_monitor_register_event_callbacks(adc_monitor_handle, &zero_crossing_cbs, NULL));

        // Enable the ADC monitor
        ESP_ERROR_CHECK(adc_continuous_monitor_enable(adc_monitor_handle));

        // Disable and delete the ADC monitor
        ESP_ERROR_CHECK(adc_continuous_monitor_disable(adc_monitor_handle));
        ESP_ERROR_CHECK(adc_del_continuous_monitor(adc_monitor_handle));

ADC 連続モードドライバーの初期化
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code:: c

    adc_continuous_handle_t handle = NULL;
    adc_continuous_handle_cfg_t adc_config = {
        .max_store_buf_size = 1024,
        .conv_frame_size = 256,
    };
    ESP_ERROR_CHECK(adc_continuous_new_handle(&adc_config, &handle));


ADC ユニットの解放
~~~~~~~~~~~~~~~~~~

.. code:: c

    ESP_ERROR_CHECK(adc_continuous_deinit(handle));


.. _adc-continuous-adc-configurations:

ADC の設定
^^^^^^^^^^

ADC 連続モードドライバー初期化後、:cpp:type:`adc_continuous_config_t` を設定してアナログ信号を測る ADC IO を構成します。

- :cpp:member:`adc_continuous_config_t::pattern_num`: 使用する ADC チャネル数です。
- :cpp:member:`adc_continuous_config_t::adc_pattern`: 使用する各チャネルの設定リストです（下記参照）。
- :cpp:member:`adc_continuous_config_t::sample_freq_hz`: 期待する ADC サンプリング周波数（Hz）です。
- :cpp:member:`adc_continuous_config_t::conv_mode`: 連続変換モードです。
- :cpp:member:`adc_continuous_config_t::format`: 変換出力フォーマットです。

:cpp:type:`adc_digi_pattern_config_t` は次の手順で設定します。

- :cpp:member:`adc_digi_pattern_config_t::atten`: ADC 減衰です。`TRM <{IDF_TARGET_TRM_EN_URL}>`__ の On-Chip Sensor and Analog Signal Processing を参照してください。
- :cpp:member:`adc_digi_pattern_config_t::channel`: IO に対応する ADC チャネル番号です（下の注記参照）。
- :cpp:member:`adc_digi_pattern_config_t::unit`: その IO が属する ADC です。
- :cpp:member:`adc_digi_pattern_config_t::bit_width`: 生変換結果のビット幅です。

.. note::

    IO に対応する ADC チャネル番号は `TRM <{IDF_TARGET_TRM_EN_URL}#sensor>`__ で ADC IO を確認してください。また :cpp:func:`adc_continuous_io_to_channel` と :cpp:func:`adc_continuous_channel_to_io` でチャネルと IO を取得できます。

設定を有効にするには、上記構造体を渡して :cpp:func:`adc_continuous_config` を呼びます。:c:macro:`ESP_ERR_INVALID_ARG` などで失敗することがあります。:c:macro:`ESP_ERR_INVALID_STATE` のときはドライバーが開始済みのため、この API は呼べません。

設定コードは ADC 連続モードの例 :example:`peripherals/adc/continuous_read` を参照してください。


.. only:: SOC_ADC_DIG_IIR_FILTER_SUPPORTED

    ADC IIR フィルタの有効／無効は :cpp:func:`adc_continuous_iir_filter_enable` / :cpp:func:`adc_continuous_iir_filter_disable` を呼びます。

.. only:: SOC_ADC_MONITOR_SUPPORTED

    ADC モニタの有効／無効は :cpp:func:`adc_continuous_monitor_enable` / :cpp:func:`adc_continuous_monitor_disable` を呼びます。

.. _adc-continuous-adc-control:

ADC 制御
^^^^^^^^

開始と停止
~~~~~~~~~~

:cpp:func:`adc_continuous_start` を呼ぶと、設定済みチャネルのアナログ信号の測定と変換結果の生成が始まります。

逆に :cpp:func:`adc_continuous_stop` を呼ぶと ADC 変換が止まります。

.. code::c

    ESP_ERROR_CHECK(adc_continuous_start(handle));

.. code:: c

    ESP_ERROR_CHECK(adc_continuous_stop(handle));


.. _adc-continuous-register-event-callbacks:

イベントコールバックの登録
^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`adc_continuous_register_event_callbacks` を呼ぶと、独自関数をドライバー ISR に接続できます。対応イベントは :cpp:type:`adc_continuous_evt_cbs_t` に列挙されています。

- :cpp:member:`adc_continuous_evt_cbs_t::on_conv_done`: 1 変換フレーム完了時に呼ばれます。
- :cpp:member:`adc_continuous_evt_cbs_t::on_pool_ovf`: 内部プール満杯時に呼ばれます。新しい変換結果は破棄されます。

上記コールバックは ISR コンテキストで呼ばれるため、ISR に適した実装にしてください。ブロックする処理は入れないでください。プロトタイプは :cpp:type:`adc_continuous_callback_t` で宣言されています。

:cpp:func:`adc_continuous_register_event_callbacks` の ``user_data`` で独自コンテキストも登録でき、コールバックへ直接渡されます。

:c:macro:`ESP_ERR_INVALID_ARG` などで失敗することがあります。特に ``CONFIG_ADC_CONTINUOUS_ISR_IRAM_SAFE`` が有効なとき、このエラーはコールバックが内部 RAM にない可能性を示します。エラーログを確認してください。:c:macro:`ESP_ERR_INVALID_STATE` のときはドライバーが開始済みのため、この時点でコールバックを追加できません。


変換完了イベント
~~~~~~~~~~~~~~~~

ドライバーが変換を完了すると :cpp:member:`adc_continuous_evt_cbs_t::on_conv_done` が発火し、イベントデータが埋められます。データには変換フレームバッファへのポインタとサイズが含まれます。構造は :cpp:type:`adc_continuous_evt_data_t` を参照してください。

.. note::

    データバッファ :cpp:member:`adc_continuous_evt_data_t::conv_frame_buffer` はドライバーが管理します。このメモリを解放しないでください。

.. note::

    Kconfig オプション ``CONFIG_ADC_CONTINUOUS_ISR_IRAM_SAFE`` が有効なとき、登録コールバックとそこから呼ぶ関数は IRAM に置き、関連変数も内部 RAM に置く必要があります。

プールオーバーフローイベント
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ADC 連続モードドライバーは変換結果用の内部プールを持ちます。満杯になるとプールオーバーフローイベントが発生します。このときドライバーはイベントデータを埋めません。多くは :cpp:func:`adc_continuous_read` による読み出しが ADC 変換速度より遅い場合に起こります。


.. _adc-continuous-read-conversion-result:

変換結果の読み取り
^^^^^^^^^^^^^^^^^^

:cpp:func:`adc_continuous_start` の後、ADC 連続変換が始まります。:cpp:func:`adc_continuous_read` で各チャネルの変換結果を取得します。生結果用のバッファが必要です。

:cpp:func:`adc_continuous_read` は呼び出しごとに指定長の変換結果の読み取りを試みます。

- 指定長の読み取りを要求できますが、実際に利用可能な結果が短い場合でも内部プールから提供バッファへデータは移されます。実際に移された数は ``out_length`` を確認してください。
- 内部プールに結果がないとき、少なくとも 1 件生成されるまで ``timeout_ms`` ブロックします。それでもなければ :c:macro:`ESP_ERR_TIMEOUT` を返します。
- 生成結果がプールを満たすと新しい結果は失われます。次回 :cpp:func:`adc_continuous_read` は :c:macro:`ESP_ERR_INVALID_STATE` でこの状況を示します。

この API は連続変換結果をすべて読む機会を与えます。

上記関数の結果は生データです。キャリブレーション API で mV に変換してください。:doc:`adc_calibration` を参照してください。

.. only:: esp32s31

    {IDF_TARGET_NAME} では各サンプルの生データは 17 ビットコンパレータベクトルです。:cpp:func:`adc_continuous_parse_data` でバッファを解析し、:cpp:func:`adc_cali_chan_raw_to_voltage` を呼びます。偶数チャネルは N 側、奇数は P 側です。

.. only:: not esp32s31

    :cpp:func:`adc_cali_raw_to_voltage` を呼びます。スキームがチャネルを要する場合は :cpp:func:`adc_cali_chan_raw_to_voltage` を使います。

ADC 生データの解析
~~~~~~~~~~~~~~~~~~

連続モードで読んだ生データは、利用可能な変換結果にするためさらに解析が必要です。:cpp:func:`adc_continuous_parse_data` が構造化 ADC データへの解析を提供します。

.. note::

    入力バッファ要件:

    - **長さの整合**: `raw_data_size` は :c:macro:`SOC_ADC_DIGI_RESULT_BYTES` の倍数である必要があります。
    - **バッファサイズ**: `raw_data` バッファが `raw_data_size` バイトを保持できるサイズであることを確認してください。

.. code:: c

    // Read raw data
    uint32_t ret_num = 0;
    esp_err_t ret = adc_continuous_read(handle, result, EXAMPLE_READ_LEN, &ret_num, 0);
    if (ret == ESP_OK) {
        // Parse raw data
        adc_continuous_data_t parsed_data[ret_num / SOC_ADC_DIGI_RESULT_BYTES];
        uint32_t num_parsed_samples = 0;

        esp_err_t parse_ret = adc_continuous_parse_data(handle, result, ret_num, parsed_data, &num_parsed_samples);
        if (parse_ret == ESP_OK) {
            for (int i = 0; i < num_parsed_samples; i++) {
                if (parsed_data[i].valid) {
                    ESP_LOGI(TAG, "ADC%d, Channel: %d, Value: %"PRIu32,
                             parsed_data[i].unit + 1,
                             parsed_data[i].channel,
                             parsed_data[i].raw_data);
                }
            }
        }
    }

解析データ構造 :cpp:type:`adc_continuous_data_t` は次の情報を含みます。

- :cpp:member:`adc_continuous_data_t::unit`：ADC ユニット（ADC_UNIT_1 または ADC_UNIT_2）
- :cpp:member:`adc_continuous_data_t::channel`：ADC チャネル番号（0-9）
- :cpp:member:`adc_continuous_data_t::raw_data`：ADC 生データ値
- :cpp:member:`adc_continuous_data_t::valid`：データが有効かどうか

ADC データの読み取りと解析
~~~~~~~~~~~~~~~~~~~~~~~~~~

利用フローを簡略化するため、読み取りと解析を 1 回の呼び出しにまとめた :cpp:func:`adc_continuous_read_parse` があります。

.. code:: c

    // Using the read and parse function
    adc_continuous_data_t parsed_data[64];  // User specifies maximum number of samples
    uint32_t num_samples = 0;

    esp_err_t ret = adc_continuous_read_parse(handle, parsed_data, 64, &num_samples, 1000);
    if (ret == ESP_OK) {
        for (int i = 0; i < num_samples; i++) {
            if (parsed_data[i].valid) {
                ESP_LOGI(TAG, "ADC%d, Channel: %d, Value: %"PRIu32,
                         parsed_data[i].unit + 1,
                         parsed_data[i].channel,
                         parsed_data[i].raw_data);
            }
        }
    }

.. _adc-continuous-hardware-limitations:

.. _hardware_limitations_adc_continuous:

ハードウェアの制限
^^^^^^^^^^^^^^^^^^

.. list::

    - 特定の ADC ユニットは同時に連続モードかワンショットモードの一方でのみ動作できます。:cpp:func:`adc_continuous_start` が保護を提供します。
    :not esp32s31: - 乱数生成器（RNG）は ADC を入力源に使います。ADC 連続モードドライバー動作中、RNG の乱数性は低下します。
    :esp32 or esp32s2: - ADC2 は Wi-Fi でも使われます。:cpp:func:`adc_continuous_start` が Wi-Fi ドライバーとの保護を提供します。
    :esp32: - 連続モードドライバーは I2S0 をハードウェア DMA FIFO に使います。I2S0 が使用中なら :cpp:func:`adc_continuous_new_handle` は :c:macro:`ESP_ERR_NOT_FOUND` を返します。
    :esp32: - ESP32-DevKitC: 外部自動書き込み回路のため GPIO 0 は使えません。
    :esp32: - ESP-WROVER-KIT: 外部接続のため GPIO 0、2、4、15 は使えません。
    :esp32s2: - 連続モードドライバーは SPI3 をハードウェア DMA FIFO に使います。SPI3 が使用中なら :cpp:func:`adc_continuous_new_handle` は :c:macro:`ESP_ERR_NOT_FOUND` を返します。
    :esp32c3: - ハードウェア制限で ADC2 の DMA による結果取得はサポートされません（結果不安定）。`ESP32C3 Errata <https://www.espressif.com/sites/default/files/documentation/esp32-c3_errata_en.pdf>`_ を参照。互換のため ``CONFIG_ADC_CONTINUOUS_FORCE_USE_ADC2_ON_C3_S3`` を有効にすると ADC2 を強制使用できます。
    :esp32s3: - ハードウェア制限で ADC2 の DMA による結果取得はサポートされません（結果不安定）。`ESP32S3 Errata <https://www.espressif.com/sites/default/files/documentation/esp32-s3_errata_en.pdf>`_ を参照。互換のため ``CONFIG_ADC_CONTINUOUS_FORCE_USE_ADC2_ON_C3_S3`` を有効にすると ADC2 を強制使用できます。

.. _adc-continuous-power-management:

電源管理
^^^^^^^^

電源管理が有効、つまり ``CONFIG_PM_ENABLE`` がオンのとき、アイドル状態で APB クロック周波数が変わり、ADC 連続変換の挙動が変わる可能性があります。

連続モードドライバーは :cpp:enumerator:`ESP_PM_APB_FREQ_MAX` 型の電源管理ロックでこれを防げます。:cpp:func:`adc_continuous_start` で変換開始後にロックを取得し、:cpp:func:`adc_continuous_stop` で解放します。したがって start と stop は対で呼び、さもないと電源管理が正しく動きません。


.. _adc-continuous-iram-safe:

IRAM セーフ
^^^^^^^^^^^

ADC 連続モードドライバーの API はすべて IRAM セーフではありません。キャッシュ無効時には実行しない想定です。Kconfig オプション ``CONFIG_ADC_CONTINUOUS_ISR_IRAM_SAFE`` を有効にすると、ドライバー内部 ISR ハンドラーは IRAM セーフになり、キャッシュ無効時も変換結果を内部プールへ保存します。


.. _adc-continuous-thread-safety:

スレッドセーフ
^^^^^^^^^^^^^^

ADC 連続モードドライバー API はスレッドセーフ保証がありません。ただしドライバーが共有ハードウェアの相互排他を提供します。詳細は :ref:`adc-continuous-hardware-limitations` を参照してください。


アプリケーション例
--------------------

* :example:`peripherals/adc/continuous_read` は、{IDF_TARGET_NAME} 開発ボードで ADC 連続読み取りモード（DMA モード）を使い、オンチップ ADC 経由で GPIO ピンから読み取る方法を示します。


API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/adc/adc_continuous.html>`_
