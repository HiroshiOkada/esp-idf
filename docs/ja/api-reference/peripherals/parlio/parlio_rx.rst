パラレル IO RX ドライバー
=========================

:link_to_translation:`en:[English]`

{IDF_TARGET_SOC_PARLIO_RX_UNIT_MAX_DATA_WIDTH:default="16"}

このドキュメントでは、ESP-IDF におけるパラレル IO RX ドライバーの機能を説明します。目次は次のとおりです。

.. contents::
    :local:
    :depth: 2

はじめに
--------

パラレル IO RX ユニットは汎用パラレルインターフェースの一部であり、以下では RX ユニットと呼びます。パラレルバス上で GDMA 経由の外部デバイスからのデータ受信に対応しています。IO データの柔軟性により、RX ユニットは各種周辺機器を接続する汎用インターフェースとして使えます。本ドライバーの主な用途は次のとおりです。

- カメラやセンサーなどの高速データ取得
- スレーブデバイスとして他ホストとの高速パラレル通信
- ロジックアナライザや信号監視アプリケーション

クイックスタート
----------------

この節では、RX ユニットドライバーの基本的な使い方を短く説明します。ソフトデリミタによるデータ受信の簡単な例を通じ、RX ユニットの作成・起動、受信トランザクションの開始、イベントコールバックの登録を示します。一般的な流れは次のとおりです。

RX ユニットの作成と有効化
^^^^^^^^^^^^^^^^^^^^^^^^^

まず RX ユニットインスタンスを作成します。次のコードは RX ユニットインスタンスの作成例です。

.. code:: c

    parlio_rx_unit_handle_t rx_unit = NULL;
    parlio_rx_unit_config_t config = {
        .clk_src = PARLIO_CLK_SRC_DEFAULT,      // Select the default clock source
        .data_width = 4,                        // Data width is 4 bits
        .clk_in_gpio_num = -1,                  // Do not use an external clock source
        .clk_out_gpio_num = EXAMPLE_PIN_CLK,    // Output clock pin
        .valid_gpio_num = EXAMPLE_PIN_VALID,    // Valid signal pin
        .data_gpio_nums = {
            EXAMPLE_PIN_DATA0,
            EXAMPLE_PIN_DATA1,
            EXAMPLE_PIN_DATA2,
            EXAMPLE_PIN_DATA3,
            [4 ... (PARLIO_RX_UNIT_MAX_DATA_WIDTH - 1)] = -1,
        },
        .exp_clk_freq_hz = 1 * 1000 * 1000,     // Expected clock frequency is 1 MHz
        .trans_queue_depth = 10,                // Transaction queue depth is 10
        .max_recv_size = 1024,                  // Maximum receive size is 1024 bytes
    };
    // Create RX unit instance
    ESP_ERROR_CHECK(parlio_new_rx_unit(&config, &rx_unit));
    // Enable RX unit and reset transaction queue
    ESP_ERROR_CHECK(parlio_rx_unit_enable(rx_unit, true));

RX ユニットインスタンス作成時は、:cpp:type:`parlio_rx_unit_config_t` でクロックソース、データ幅、期待クロック周波数などを設定します。続けて :cpp:func:`parlio_new_rx_unit` を呼ぶと新しい RX ユニットインスタンスが作成され、そのハンドルが返されます。インスタンスハンドルは RX ユニットのメモリオブジェクトへのポインタであり、型は :cpp:type:`parlio_rx_unit_handle_t` です。

:cpp:type:`parlio_rx_unit_config_t` 構造体の設定パラメータとその説明は次のとおりです。

.. list::
    -  :cpp:member:`parlio_rx_unit_config_t::clk_src` は RX ユニットのクロックソースを設定します。利用可能なクロックソースは :cpp:type:`parlio_clock_source_t` に列挙され、1 つだけ選択できます。クロックソースごとに分解能、精度、消費電力が異なります。
    -  :cpp:member:`parlio_rx_unit_config_t::clk_in_gpio_num` は外部クロックをクロックソースとして使う場合のクロック入力 GPIO 番号です。使わない場合は -1 にし、ドライバーは内部の :cpp:member:`parlio_rx_unit_config_t::clk_src` をクロックソースとして使います。
    -  :cpp:member:`parlio_rx_unit_config_t::ext_clk_freq_hz` は外部入力クロックソースの周波数で、:cpp:member:`parlio_rx_unit_config_t::clk_in_gpio_num` が -1 でないときのみ有効です。
    -  :cpp:member:`parlio_rx_unit_config_t::exp_clk_freq_hz` は期待するサンプル／ビットクロック周波数を設定します。クロックソースに応じて内部または外部クロックから分周されます。
    -  :cpp:member:`parlio_rx_unit_config_t::clk_out_gpio_num` は出力クロック信号の GPIO 番号です（対応している場合）。不要なら -1 にします。
    -  :cpp:member:`parlio_rx_unit_config_t::data_width` は RX ユニットのデータバス幅で、2 の累乗かつ {IDF_TARGET_SOC_PARLIO_RX_UNIT_MAX_DATA_WIDTH} 以下である必要があります。
    -  :cpp:member:`parlio_rx_unit_config_t::data_gpio_nums` は RX データ用 GPIO 番号で、未使用 GPIO は -1 にします。
    -  :cpp:member:`parlio_rx_unit_config_t::valid_gpio_num` は valid 信号の GPIO 番号で、使わない場合は -1 です。valid 信号はデータライン上のデータが有効かどうかを示します。
    -  :cpp:member:`parlio_rx_unit_config_t::trans_queue_depth` は内部トランザクションキューの深さです。深いほど保留キューに積めるトランザクションが増えます。
    -  :cpp:member:`parlio_rx_unit_config_t::max_recv_size` は 1 トランザクションあたりの最大受信サイズ（バイト）です。各トランザクションで使う DMA ノード数を決めます。
    -  :cpp:member:`parlio_rx_unit_config_t::flags` は通常、ドライバーの挙動を細かく調整するために使い、次のオプションがあります。
    -  :cpp:member:`parlio_rx_unit_config_t::flags::free_clk` は入力外部クロックがフリーランクロックかどうかです。フリーランクロックは常に動作し続けます（例: I2S の bclk）。非フリーランはデータ転送時に開始し、バスがアイドルで停止します（例: SPI）。
    :SOC_PARLIO_RX_CLK_SUPPORT_GATING: -  :cpp:member:`parlio_rx_unit_config_t::flags::clk_gate_en` は RX クロックゲーティングを有効にし、出力クロックは valid GPIO で制御されます。
    :SOC_PARLIO_SUPPORT_SLEEP_RETENTION: -  :cpp:member:`parlio_rx_unit_config_t::flags::allow_pd` を設定するとパワーダウンを許可します。このフラグを立てると、ドライバーはスリープモードに入る前／復帰後に PARLIO レジスタをバックアップ／リストアします。

.. note::

    現在のチップ上の RX ユニットがすべて使用中の場合、:cpp:func:`parlio_new_rx_unit` は :c:macro:`ESP_ERR_NOT_FOUND` エラーを返します。

使用前に RX ユニットを有効化する必要があります。有効化関数 :cpp:func:`parlio_rx_unit_enable` はドライバーの内部状態機械をアクティブ状態に切り替え、電源管理ロックの要求やトランザクションキューのリセットなどのシステムサービス登録も含みます。無効化は :cpp:func:`parlio_rx_unit_disable` で、すべてのシステムサービスを解放します。

デリミタの作成
^^^^^^^^^^^^^^

受信トランザクションを開始する前に、フレームの開始と終了を定義するデリミタを作成します。RX ユニットは 3 種類のデリミタに対応しています。

**レベルデリミタ**: レベル信号で有効データをフレームに分割します。

.. code:: c

    parlio_rx_delimiter_handle_t level_delimiter = NULL;
    parlio_rx_level_delimiter_config_t level_config = {
        .valid_sig_line_id = 4,                     // Use data line 4 as valid signal input
        .sample_edge = PARLIO_SAMPLE_EDGE_POS,      // Sample on positive edge
        .bit_pack_order = PARLIO_BIT_PACK_ORDER_MSB, // Pack bits from MSB
        .eof_data_len = 256,                        // End of frame interrupt triggers after 256 bytes, if set to 0, the EOF will be triggered when the valid signal is disabled
        .timeout_ticks = 1000,                      // Timeout interrupt triggers after 1000 clock ticks since the valid signal is disabled but no enough data for EOF. If set to 0, the timeout interrupt will not be triggered
        .flags = {
            .active_low_en = false,                 // Active high level
        },
    };
    ESP_ERROR_CHECK(parlio_new_rx_level_delimiter(&level_config, &level_delimiter));

**パルスデリミタ**: パルス信号で有効データをフレームに分割します。

.. code:: c

    parlio_rx_delimiter_handle_t pulse_delimiter = NULL;
    parlio_rx_pulse_delimiter_config_t pulse_config = {
        .valid_sig_line_id = 4,                     // Use data line 4 as valid signal input
        .sample_edge = PARLIO_SAMPLE_EDGE_NEG,      // Sample on negative edge
        .bit_pack_order = PARLIO_BIT_PACK_ORDER_MSB, // Pack bits from MSB
        .eof_data_len = 128,                        // End of frame interrupt triggers after 128 bytes, if set to 0, the EOF will be triggered when the valid signal is disabled
        .timeout_ticks = 500,                       // Timeout interrupt triggers after 500 clock ticks since the valid signal is disabled but no enough data for EOF. If set to 0, the timeout interrupt will not be triggered
        .flags = {
            .start_bit_included = false,            // Start bit not included in data
            .end_bit_included = false,              // End bit not included in data
            .has_end_pulse = true,                  // Has end pulse to terminate
            .pulse_invert = false,                  // Do not invert pulse
        },
    };
    ESP_ERROR_CHECK(parlio_new_rx_pulse_delimiter(&pulse_config, &pulse_delimiter));

**ソフトデリミタ**: ソフトウェア定義のデータ長で有効データをフレームに分割します。

.. code:: c

    parlio_rx_delimiter_handle_t soft_delimiter = NULL;
    parlio_rx_soft_delimiter_config_t soft_config = {
        .sample_edge = PARLIO_SAMPLE_EDGE_POS,      // Sample on positive edge
        .bit_pack_order = PARLIO_BIT_PACK_ORDER_MSB, // Pack bits from MSB
        .eof_data_len = 512,                        // End of frame after 512 bytes, since there is no other end condition, the soft delimiter must set this field
        .timeout_ticks = 0,                         // No timeout
    };
    ESP_ERROR_CHECK(parlio_new_rx_soft_delimiter(&soft_config, &soft_delimiter));

RX 受信トランザクションの開始
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

RX ユニットを有効化しデリミタを作成したら、受信パラメータを設定し :cpp:func:`parlio_rx_unit_receive` を呼んで RX トランザクションを開始できます。次のコードは RX ユニット受信トランザクションの開始例です。

.. code:: c

    #define PAYLOAD_SIZE 512

    // Allocate DMA compatible buffer
    uint8_t *payload = heap_caps_calloc(1, PAYLOAD_SIZE, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT | MALLOC_CAP_DMA);

    // Configure RX unit receive parameters
    parlio_receive_config_t receive_config = {
        .delimiter = soft_delimiter,        // Use the soft delimiter created above
        .flags = {
            .partial_rx_en = false,         // Disable partial receive mode
            .indirect_mount = false,        // Direct mount to user buffer to DMA
        },
    };

    // Start soft delimiter (required for soft delimiter only)
    ESP_ERROR_CHECK(parlio_rx_soft_delimiter_start_stop(rx_unit, soft_delimiter, true));

    // Start receive transaction
    ESP_ERROR_CHECK(parlio_rx_unit_receive(rx_unit, payload, PAYLOAD_SIZE, &receive_config));

    // Wait for receive transaction to complete
    ESP_ERROR_CHECK(parlio_rx_unit_wait_all_done(rx_unit, 5000)); // Wait up to 5 seconds

    // Stop soft delimiter
    ESP_ERROR_CHECK(parlio_rx_soft_delimiter_start_stop(rx_unit, soft_delimiter, false));

RX ユニットはバイト単位でデータを受信し、受信長はデリミタ設定に依存します。:cpp:func:`parlio_rx_unit_receive` の呼び出しで RX トランザクションが開始され、ユニットハンドル、ペイロードバッファ、ペイロードサイズ（**バイト**）などが必要です。受信固有の設定は :cpp:type:`parlio_receive_config_t` で渡します。

:cpp:type:`parlio_receive_config_t` 構造体の設定パラメータとその説明は次のとおりです。

.. list::

    - :cpp:member:`parlio_receive_config_t::delimiter` はこの受信トランザクションで使うデリミタです。
    - :cpp:member:`parlio_receive_config_t::flags` は通常、受信の挙動を細かく調整するために使い、次のオプションがあります。
    - :cpp:member:`parlio_receive_config_t::flags::partial_rx_en` は連続かつ部分的に受信し続ける無限トランザクションかどうかです。
    - :cpp:member:`parlio_receive_config_t::flags::indirect_mount` はこのフラグを有効にすると、ユーザーのペイロードバッファの代わりに内部 DMA バッファを使い、割り込みごとにペイロードへデータがコピーされます。

:cpp:func:`parlio_rx_unit_receive` は内部でトランザクション記述子を組み立て、通常は ISR コンテキストでスケジュールされるワークキューへ送ります。そのため :cpp:func:`parlio_rx_unit_receive` が戻った時点では、まだトランザクションが開始されていない場合があります。トランザクション終了前にペイロードの内容を解放したり変更したりしないでください。:cpp:func:`parlio_rx_unit_register_event_callbacks` でイベントコールバックを登録すると、トランザクション完了を通知できます。保留中のトランザクションをすべて完了させるには、ブロックする受信として :cpp:func:`parlio_rx_unit_wait_all_done` を呼べます。

イベントコールバックの登録
^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`parlio_rx_unit_receive` は非同期インターフェースであるため、受信トランザクションの完了や部分データ受信のタイミングを知りたい場合があります。次のコードはイベントコールバックの登録例です。

.. code:: c

    static bool on_partial_receive_callback(parlio_rx_unit_handle_t rx_unit, const parlio_rx_event_data_t *edata, void *user_ctx)
    {
        // Called when partial data is received (for infinite transactions). You can do simple processing in the callback, such as queueing, task operations, or copying the received data to the user buffer.
        return false; // Return true if high priority task should be woken up
    }

    static bool on_receive_done_callback(parlio_rx_unit_handle_t rx_unit, const parlio_rx_event_data_t *edata, void *user_ctx)
    {
        // Called when receive transaction is complete
        BaseType_t high_task_wakeup = pdFalse;
        TaskHandle_t task = (TaskHandle_t)user_ctx;

        // Notify the waiting task
        vTaskNotifyGiveFromISR(task, &high_task_wakeup);
        return (high_task_wakeup == pdTRUE);
    }

    static bool on_timeout_callback(parlio_rx_unit_handle_t rx_unit, const parlio_rx_event_data_t *edata, void *user_ctx)
    {
        // Called when receive timeout occurs
        return false;
    }

    parlio_rx_event_callbacks_t cbs = {
        .on_partial_receive = on_partial_receive_callback,
        .on_receive_done = on_receive_done_callback,
        .on_timeout = on_timeout_callback,
    };
    ESP_ERROR_CHECK(parlio_rx_unit_register_event_callbacks(rx_unit, &cbs, xTaskGetCurrentTaskHandle()));

RX ユニットが受信完了やタイムアウトなどのイベントを発生すると、割り込み経由で CPU に通知します。特定イベント時に関数を呼びたい場合は、:cpp:func:`parlio_rx_unit_register_event_callbacks` で RX ユニットドライバーの ISR にコールバックを登録します。コールバックは ISR 内で呼ばれるため、ブロックの可能性がある処理など複雑な操作は避け、システムのリアルタイム性への影響を抑えてください。

RX ユニットがサポートするイベントコールバックは :cpp:type:`parlio_rx_event_callbacks_t` を参照してください。

- :cpp:member:`parlio_rx_event_callbacks_t::on_partial_receive` は「部分データ受信」イベントのコールバックを設定します。関数プロトタイプは :cpp:type:`parlio_rx_callback_t` として宣言されています。
- :cpp:member:`parlio_rx_event_callbacks_t::on_receive_done` は「受信完了」イベントのコールバックを設定します。関数プロトタイプは :cpp:type:`parlio_rx_callback_t` として宣言されています。
- :cpp:member:`parlio_rx_event_callbacks_t::on_timeout` は「受信タイムアウト」イベントのコールバックを設定します。関数プロトタイプは :cpp:type:`parlio_rx_callback_t` として宣言されています。タイムアウトのティック数は :cpp:member:`parlio_rx_level_delimiter_config_t::timeout_ticks`、:cpp:member:`parlio_rx_pulse_delimiter_config_t::timeout_ticks`、または :cpp:member:`parlio_rx_soft_delimiter_config_t::timeout_ticks` で決まります。

リソースの解放
^^^^^^^^^^^^^^

RX ユニットが不要になったら、:cpp:func:`parlio_del_rx_unit` でソフトウェアおよびハードウェアリソースを解放します。削除前に RX ユニットが無効であることを確認してください。デリミタの削除も忘れないでください。

.. code:: c

    ESP_ERROR_CHECK(parlio_rx_unit_disable(rx_unit));
    ESP_ERROR_CHECK(parlio_del_rx_unit(rx_unit));
    ESP_ERROR_CHECK(parlio_del_rx_delimiter(soft_delimiter));
    free(payload);

高度な機能
----------

基本用法を理解したら、RX ユニットドライバーのより高度な機能を利用できます。

外部クロックを RX ユニットのクロックソースとして使用
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

RX ユニットは複数のクロックソースから選択でき、その中で外部クロックソースは特別です。:cpp:member:`parlio_rx_unit_config_t::clk_src`、:cpp:member:`parlio_rx_unit_config_t::clk_in_gpio_num`、:cpp:member:`parlio_rx_unit_config_t::ext_clk_freq_hz` を設定して外部クロック入力を有効にします。

.. code-block:: c
   :emphasize-lines: 3,5,6

    parlio_rx_unit_handle_t rx_unit = NULL;
    parlio_rx_unit_config_t config = {
        .clk_src = PARLIO_CLK_SRC_EXTERNAL,         // Select external clock source
        .data_width = 4,                            // Data width is 4 bits
        .clk_in_gpio_num = EXAMPLE_PIN_CLK_IN,      // Set external clock source input pin
        .ext_clk_freq_hz = 10 * 1000 * 1000,       // External clock source frequency is 10 MHz
        .exp_clk_freq_hz = 10 * 1000 * 1000,       // Expected clock frequency matches external
        .valid_gpio_num = EXAMPLE_PIN_VALID,        // Valid signal pin
        .data_gpio_nums = {
            EXAMPLE_PIN_DATA0,
            EXAMPLE_PIN_DATA1,
            EXAMPLE_PIN_DATA2,
            EXAMPLE_PIN_DATA3,
            [4 ... (PARLIO_RX_UNIT_MAX_DATA_WIDTH - 1)] = -1,
        },
        .trans_queue_depth = 10,
        .max_recv_size = 1024,
        .flags = {
            .free_clk = true,                       // External clock is free-running
        },
    };
    // Create RX unit instance
    ESP_ERROR_CHECK(parlio_new_rx_unit(&config, &rx_unit));
    // Enable RX unit
    ESP_ERROR_CHECK(parlio_rx_unit_enable(rx_unit, true));

.. note::
    外部クロックソースを使う場合、:cpp:member:`parlio_rx_unit_config_t::ext_clk_freq_hz` が外部クロックの実周波数と一致していることを確認し、正常動作を保証してください。

無限受信トランザクション
^^^^^^^^^^^^^^^^^^^^^^^^

RX ユニットはデータをストリーミングで連続受信する無限受信トランザクションに対応しています。ロジックアナライザや連続データ監視などに有用です。

.. code:: c

    // Configure infinite receive transaction
    parlio_receive_config_t receive_config = {
        .delimiter = soft_delimiter,
        .flags = {
            .partial_rx_en = true,          // Enable infinite/partial receive mode
            .indirect_mount = true,         // Use internal buffer to avoid data corruption
        },
    };

    // Start soft delimiter
    ESP_ERROR_CHECK(parlio_rx_soft_delimiter_start_stop(rx_unit, soft_delimiter, true));

    // Start infinite receive transaction
    ESP_ERROR_CHECK(parlio_rx_unit_receive(rx_unit, payload, PAYLOAD_SIZE, &receive_config));

    // The transaction will continue indefinitely, with partial receive callbacks being triggered as data is received.
    // Use parlio_rx_soft_delimiter_start_stop to stop the transaction when needed.

    vTaskDelay(pdMS_TO_TICKS(5000)); // Let it run for 5 seconds

    // Stop the infinite transaction
    ESP_ERROR_CHECK(parlio_rx_soft_delimiter_start_stop(rx_unit, soft_delimiter, false));

無限受信モードでは、内部バッファが満たされるたびに :cpp:member:`parlio_rx_event_callbacks_t::on_partial_receive` コールバックがトリガーされ、:cpp:member:`parlio_receive_config_t::flags::indirect_mount` が有効な場合はユーザーバッファへデータがコピーされます。

ISR コンテキストからの受信
^^^^^^^^^^^^^^^^^^^^^^^^^^

非常に低いレイテンシが必要なアプリケーション向けに、RX ユニットドライバーは ISR コンテキスト（イベントコールバック内など）から呼べる :cpp:func:`parlio_rx_unit_receive_from_isr` を提供します。

.. code:: c

    static bool on_receive_done_isr_callback(parlio_rx_unit_handle_t rx_unit, const parlio_rx_event_data_t *edata, void *user_ctx)
    {
        // Queue another receive transaction immediately from ISR context
        parlio_receive_config_t *config = (parlio_receive_config_t *)user_ctx;
        uint8_t *next_buffer = get_next_buffer(); // User-defined function

        bool hp_task_woken = false;
        esp_err_t ret = parlio_rx_unit_receive_from_isr(rx_unit, next_buffer, BUFFER_SIZE, config, &hp_task_woken);
        if (ret != ESP_OK) {
            // Handle error
        }

        return hp_task_woken;
    }

電源管理
^^^^^^^^

電源管理 ``CONFIG_PM_ENABLE`` が有効な場合、スリープ前にシステムがクロックソースを調整または無効にし、RX ユニットの内部時間基準が期待どおり動かないことがあります。

これを防ぐため、RX ユニットドライバーは内部で電源管理ロックを作成します。ロックの種類はクロックソースごとに設定されます。ドライバーは :cpp:func:`parlio_rx_unit_enable` でロックを取得し、:cpp:func:`parlio_rx_unit_disable` で解放します。つまり電源管理ポリシーに関わらず、この 2 関数の間はシステムはスリープに入らず、クロックソースも無効化・調整されないため、RX トランザクションは通常どおり動作します。

.. only:: SOC_PARLIO_SUPPORT_SLEEP_RETENTION

    クロックソースを止める以外に、スリープ時に RX ユニットの電源を切って消費電力をさらに下げることもできます。:cpp:member:`parlio_rx_unit_config_t::flags::allow_pd` を ``true`` に設定します。システムがスリープに入る前に RX ユニットのレジスタコンテキストがメモリにバックアップされ、復帰時にリストアされます。このオプションは消費電力を下げられますが、メモリ使用量は増えます。

スレッドセーフ
^^^^^^^^^^^^^^

ドライバーはクリティカルセクションでレジスタ操作の原子性を保証します。ドライバーハンドル内の主要メンバもクリティカルセクションで保護されます。内部状態機械は原子命令でスレッドセーフを確保し、スレッドセーフな FreeRTOS キューで受信トランザクションを管理します。そのため追加のロックなしでマルチスレッド環境で RX ユニットドライバー API を使えます。

キャッシュセーフ
^^^^^^^^^^^^^^^^

ファイルシステムが Flash の読み書きを行うと、Flash から命令やデータを読み込む際のエラーを避けるため、システムは一時的にキャッシュ機能を無効にします。この間 RX ユニットの割り込みハンドラは応答せず、ユーザーコールバックが適時実行されないことがあります。キャッシュ無効時も割り込みハンドラを通常どおり動かしたい場合は、``CONFIG_PARLIO_RX_ISR_CACHE_SAFE`` オプションを有効にしてください。

.. note::

    このオプションを有効にした場合、すべての割り込みコールバック関数とそのコンテキストデータは**内部メモリに配置する必要があります**。キャッシュ無効時は外部メモリからデータや命令を読み込めません。

.. only:: SOC_SPI_MEM_SUPPORT_AUTO_SUSPEND or SOC_SPIRAM_XIP_SUPPORTED

    .. note::

        次のオプションが有効な場合、Flash 読み書き中にキャッシュは自動では無効になりません。``CONFIG_PARLIO_RX_ISR_CACHE_SAFE`` を有効にする必要はありません。

        .. list::
            :SOC_SPI_MEM_SUPPORT_AUTO_SUSPEND: - ``CONFIG_SPI_FLASH_AUTO_SUSPEND``
            :SOC_SPIRAM_XIP_SUPPORTED: - ``CONFIG_SPIRAM_XIP_FROM_PSRAM``

パフォーマンス
^^^^^^^^^^^^^^

割り込み処理のリアルタイム応答性を高めるため、RX ユニットドライバーは ``CONFIG_PARLIO_RX_ISR_HANDLER_IN_IRAM`` オプションを提供します。有効にすると割り込みハンドラを内部 RAM に配置し、Flash から命令を読む際のキャッシュミスによるレイテンシを減らせます。

.. note::

    ただし、割り込みハンドラから呼ばれるユーザーコールバックとコンテキストデータは Flash に置かれたままの場合があり、キャッシュミスは残ります。:c:macro:`IRAM_ATTR` や :c:macro:`DRAM_ATTR` などでコールバックとデータを内部 RAM に配置してください。

また、:cpp:member:`parlio_receive_config_t::flags::indirect_mount` オプションを有効にすると、ドライバーはユーザーペイロードバッファの代わりに内部 DMA バッファを使い、割り込みごとにペイロードへデータをコピーします。そのためこのオプションを使うとデータスループット効率はわずかに下がります。

その他の Kconfig オプション
^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ``CONFIG_PARLIO_ENABLE_DEBUG_LOG`` オプションは、グローバルログレベルに関係なく RX ユニットドライバーのすべてのデバッグログを強制的に有効にできます。デバッグ時に詳細なログを得やすくなり、問題の特定と解決が容易になります。このオプションは TX ユニットドライバーと共有されています。

リソース消費
^^^^^^^^^^^^

:doc:`/api-guides/tools/idf-size` ツールで RX ユニットドライバーのコードとデータ消費を確認できます。次はテスト条件です（ESP32-H2 を例）。

- コンパイラ最適化レベルは最小コードサイズのため ``-Os`` に設定しています。
- デフォルトログレベルは ``ESP_LOG_INFO`` で、デバッグ情報と性能のバランスを取っています。
- 次のドライバー最適化オプションは無効です。
    - ``CONFIG_PARLIO_RX_ISR_HANDLER_IN_IRAM`` — 割り込みハンドラは IRAM に配置しません。
    - ``CONFIG_PARLIO_RX_ISR_CACHE_SAFE`` — キャッシュセーフオプションは有効にしません。

**以下のデータは厳密ではなく参考用です。チップモデルや IDF バージョンにより異なる場合があります。**

+-----------------+------------+-------+------+-------+-------+------------+---------+-------+
| Component Layer | Total Size | DIRAM | .bss | .data | .text | Flash Code | .rodata | .text |
+=================+============+=======+======+=======+=======+============+=========+=======+
| soc             | 100        | 0     | 0    | 0     | 0     | 100        | 0       | 100   |
+-----------------+------------+-------+------+-------+-------+------------+---------+-------+
| hal             | 18         | 0     | 0    | 0     | 0     | 18         | 0       | 18    |
+-----------------+------------+-------+------+-------+-------+------------+---------+-------+
| driver          | 9666       | 0     | 0    | 0     | 0     | 9666       | 618     | 9048  |
+-----------------+------------+-------+------+-------+-------+------------+---------+-------+

さらに、各 RX ユニットハンドルはヒープから約 ``700`` バイトを動的に割り当てます（トランザクションキュー深さ 10）。:cpp:member:`parlio_rx_unit_config_t::flags::allow_pd` オプションが有効な場合、各 RX ユニットはスリープ中にレジスタコンテキスト保存のため追加で約 ``32`` バイトのメモリを消費します。

アプリケーション例
------------------

* :example:`peripherals/parlio/parlio_rx/logic_analyzer` は、パラレル IO RX 周辺機能でロジックアナライザを実装する方法を示します。このアナライザは複数 GPIO で高周波サンプリングし、内部または外部信号を監視し、生のサンプルデータを Flash に保存するか TCP ストリームで出力できます。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/parlio/parlio_rx.html>`_
