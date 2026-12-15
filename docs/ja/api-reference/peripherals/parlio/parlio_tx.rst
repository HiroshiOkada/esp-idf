パラレル IO TX ドライバー
=========================

:link_to_translation:`en:[English]`

{IDF_TARGET_SOC_PARLIO_TX_UNIT_MAX_DATA_WIDTH:default="16"}

このドキュメントでは、ESP-IDF におけるパラレル IO TX ドライバーの機能を説明します。目次は次のとおりです。

.. contents::
    :local:
    :depth: 2

はじめに
--------

パラレル IO TX ユニットは汎用パラレルインターフェースの一部であり、以下では TX ユニットと呼びます。パラレルバス上で GDMA 経由の外部デバイスと内部メモリ間のデータ通信に対応しています。IO データの柔軟性により、TX ユニットは各種周辺機器を接続する汎用インターフェースとして使えます。本ドライバーの主な用途は次のとおりです。

- LCD、LED ディスプレイの駆動
- 他デバイスとの高速パラレル通信
- 周辺機器が不足している場合に、他周辺機器のタイミングをシミュレートすること。

クイックスタート
----------------

この節では、TX ユニットドライバーの基本的な使い方を短く説明します。QPI（Quad Peripheral Interface）伝送タイミングをシミュレートする簡単な例を通じ、TX ユニットの作成・起動、伝送トランザクションの開始、イベントコールバックの登録を示します。一般的な流れは次のとおりです。

TX ユニットの作成と有効化
^^^^^^^^^^^^^^^^^^^^^^^^^

まず TX ユニットインスタンスを作成します。次のコードは QPI をシミュレートする TX ユニットインスタンスの作成例です。

.. code:: c

    parlio_tx_unit_handle_t tx_unit = NULL;
    parlio_tx_unit_config_t config = {
        .clk_src = PARLIO_CLK_SRC_DEFAULT,      // Select the default clock source
        .data_width = 4,                        // Data width is 4 bits
        .clk_in_gpio_num = -1,                  // Do not use an external clock source
        .valid_gpio_num = EXAMPLE_PIN_CS,       // Use the valid signal as chip select
        .clk_out_gpio_num = EXAMPLE_PIN_CLK,
        .data_gpio_nums = {
            EXAMPLE_PIN_DATA0,
            EXAMPLE_PIN_DATA1,
            EXAMPLE_PIN_DATA2,
            EXAMPLE_PIN_DATA3,
        },
        .output_clk_freq_hz = 10 * 1000 * 1000, // Output clock frequency is 10 MHz
        .trans_queue_depth = 32,                // Transaction queue depth is 32
        .max_transfer_size = 256,               // Maximum transfer size is 256 bytes
        .shift_edge = PARLIO_SHIFT_EDGE_NEG,    // Shift data on the falling edge of the clock
        .flags = {
            .invert_valid_out = true, // The valid signal is high by default, inverted to simulate the chip select signal CS in QPI timing
        }
    };
    // Create TX unit instance
    ESP_ERROR_CHECK(parlio_new_tx_unit(&config, &tx_unit));
    // Enable TX unit
    ESP_ERROR_CHECK(parlio_tx_unit_enable(tx_unit));

TX ユニットインスタンス作成時は、:cpp:type:`parlio_tx_unit_config_t` でクロックソース、データ幅、出力クロック周波数などを設定します。続けて :cpp:func:`parlio_new_tx_unit` を呼ぶと新しい TX ユニットインスタンスが作成され、そのハンドルが返されます。インスタンスハンドルは TX ユニットのメモリオブジェクトへのポインタであり、型は :cpp:type:`parlio_tx_unit_handle_t` です。

:cpp:type:`parlio_tx_unit_config_t` 構造体の設定パラメータとその説明は次のとおりです。

.. list::
    -  :cpp:member:`parlio_tx_unit_config_t::clk_src` は TX ユニットのクロックソースを設定します。利用可能なクロックソースは :cpp:type:`parlio_clock_source_t` に列挙され、1 つだけ選択できます。クロックソースごとに分解能、精度、消費電力が異なります。
    -  :cpp:member:`parlio_tx_unit_config_t::clk_in_gpio_num` は外部クロックをクロックソースとして使う場合のクロック入力 GPIO 番号です。使わない場合は -1 にし、ドライバーは内部の :cpp:member:`parlio_tx_unit_config_t::clk_src` をクロックソースとして使います。このオプションは :cpp:member:`parlio_tx_unit_config_t::clk_src` より優先度が高いです。
    -  :cpp:member:`parlio_tx_unit_config_t::input_clk_src_freq_hz` は外部入力クロックソースの周波数で、:cpp:member:`parlio_tx_unit_config_t::clk_in_gpio_num` が -1 でないときのみ有効です。
    -  :cpp:member:`parlio_tx_unit_config_t::output_clk_freq_hz` は出力クロックの周波数を設定します。内部または外部クロックソースから派生します。すべての周波数が実現できるわけではなく、設定周波数を実現できない場合ドライバーは最も近い周波数に自動調整します。
    -  :cpp:member:`parlio_tx_unit_config_t::clk_out_gpio_num` は出力クロック信号の GPIO 番号です。
    -  :cpp:member:`parlio_tx_unit_config_t::data_width` は TX ユニットのデータバス幅で、2 の累乗かつ {IDF_TARGET_SOC_PARLIO_TX_UNIT_MAX_DATA_WIDTH} 以下である必要があります。
    -  :cpp:member:`parlio_tx_unit_config_t::data_gpio_nums` は TX データ用 GPIO 番号で、未使用 GPIO は -1 にします。
    -  :cpp:member:`parlio_tx_unit_config_t::valid_gpio_num` は valid 信号の GPIO 番号で、使わない場合は -1 です。valid 信号は TX ユニットがデータを送信している間ハイレベルを維持します。特定チップで valid 信号を有効にすると MSB データビットを占有し、TX ユニットの最大データ幅が 1 ビット減る場合があります。その場合、設定可能な最大データバス幅は :c:macro:`SOC_PARLIO_TX_UNIT_MAX_DATA_WIDTH` / 2 です。:cpp:func:`parlio_new_tx_unit` の戻り値を確認してください。
    -  :cpp:member:`parlio_tx_unit_config_t::valid_start_delay` は、TX ユニットがデータ送信を開始する前に valid 信号がハイレベルを維持するクロックサイクル数です。この設定は特定ハードウェア機能に依存し、非対応チップで有効化したり無効な値を設定したりすると ``invalid valid delay`` のようなエラーメッセージが表示されます。
    -  :cpp:member:`parlio_tx_unit_config_t::valid_stop_delay` は、TX ユニットがデータ送信を終了した後に valid 信号がハイレベルを維持するクロックサイクル数です。この設定は特定ハードウェア機能に依存し、非対応チップで有効化したり無効な値を設定したりすると ``invalid valid delay`` のようなエラーメッセージが表示されます。
    -  :cpp:member:`parlio_tx_unit_config_t::trans_queue_depth` は内部トランザクションキューの深さです。深いほど保留キューに積めるトランザクションが増えます。
    -  :cpp:member:`parlio_tx_unit_config_t::max_transfer_size` は 1 トランザクションあたりの最大転送サイズ（バイト）です。
    -  :cpp:member:`parlio_tx_unit_config_t::dma_burst_size` は DMA バースト転送サイズ（バイト）で、2 の累乗である必要があります。
    -  :cpp:member:`parlio_tx_unit_config_t::shift_edge` は TX ユニットのデータシフトエッジです。
    -  :cpp:member:`parlio_tx_unit_config_t::bit_pack_order` はバイト内のデータビット順を設定します（データ幅 < 8 のときのみ有効）。
    -  :cpp:member:`parlio_tx_unit_config_t::flags` は通常、ドライバーの挙動を細かく調整するために使い、次のオプションがあります。
    -  :cpp:member:`parlio_tx_unit_config_t::flags::invert_valid_out` は valid 信号を GPIO ピンへ送る前に反転するかどうかを決めます。
    :SOC_PARLIO_TX_CLK_SUPPORT_GATING: -  :cpp:member:`parlio_tx_unit_config_t::flags::clk_gate_en` は TX ユニットのクロックゲーティングを有効にします。出力クロックはデータバスの MSB ビット、つまり :cpp:member:`parlio_tx_unit_config_t::data_gpio_nums` [:c:macro:`SOC_PARLIO_TX_UNIT_MAX_DATA_WIDTH` - 1] へハイレベルを書き込むとクロック出力が有効になり、ローで無効になります。この場合データバス幅は :c:macro:`SOC_PARLIO_TX_UNIT_MAX_DATA_WIDTH` に設定する必要があります。valid 信号出力とクロックゲーティングの両方を有効にした場合、クロックゲーティングは valid 信号から得られる場合があり、データバス幅に制限はありません。（一部チップでは valid 信号が MSB データビットを占有するため、設定可能な最大データバス幅は :c:macro:`SOC_PARLIO_TX_UNIT_MAX_DATA_WIDTH` / 2 です。）
    :SOC_PARLIO_SUPPORT_SLEEP_RETENTION: -  :cpp:member:`parlio_tx_unit_config_t::flags::allow_pd` は、スリープモードでシステムが周辺機器の電源を切ることをドライバーが許可するかどうかを設定します。スリープ前に TX ユニットのレジスタコンテキストがバックアップされ、スリープ復帰時にリストアされます。周辺機器を切るとより省電力になりますが、レジスタコンテキスト保存のためメモリ消費は増えます。消費電力とメモリ使用量のバランスを取る必要があります。この設定は特定ハードウェア機能に依存し、非対応チップで有効にすると ``register back up is not supported`` のようなエラーメッセージが表示されます。

.. note::

    現在のチップ上の TX ユニットがすべて使用中の場合、:cpp:func:`parlio_new_tx_unit` は :c:macro:`ESP_ERR_NOT_FOUND` エラーを返します。

使用前に TX ユニットを有効化する必要があります。有効化関数 :cpp:func:`parlio_tx_unit_enable` はドライバーの内部状態機械をアクティブ状態に切り替え、電源管理ロックの要求などのシステムサービス登録も含みます。無効化は :cpp:func:`parlio_tx_unit_disable` で、すべてのシステムサービスを解放します。

.. note::

    :cpp:func:`parlio_tx_unit_enable` と :cpp:func:`parlio_tx_unit_disable` は対で使う必要があります。つまり :cpp:func:`parlio_tx_unit_enable` または :cpp:func:`parlio_tx_unit_disable` を連続して 2 回呼んではいけません。この対呼び出しの原則により、リソースの管理と解放が正しく行われます。

.. note::

    TX ユニット有効化後、ドライバーは現在のワークキューを確認します。キューに保留中の伝送トランザクションがある場合、直ちに伝送を開始します。

TX 伝送トランザクションの開始
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

TX ユニットを有効化したら、伝送用パラメータを設定し :cpp:func:`parlio_tx_unit_transmit` を呼んで TX トランザクションを開始できます。次のコードは TX ユニット伝送トランザクションの開始例です。

.. code:: c

    #define PAYLOAD_SIZE 128

    // Configure TX unit transmission parameters
    parlio_transmit_config_t transmit_config = {
        .idle_value = 0x00, // All data lines are low in idle state
    };

    // Prepare the data to be sent
    uint8_t payload[PAYLOAD_SIZE] = {0};
    for (int i = 0; i < PAYLOAD_SIZE; i++) {
        payload[i] = i;
    }

    // The first call to parlio_tx_unit_transmit will start the transmission immediately as there is no ongoing transaction
    ESP_ERROR_CHECK(parlio_tx_unit_transmit(tx_unit, payload, PAYLOAD_SIZE * sizeof(uint8_t) * 8, &transmit_config));
    // The second call to parlio_tx_unit_transmit may queue the transaction if the previous one is not completed, and it will be scheduled in the ISR context after the previous transaction is completed
    ESP_ERROR_CHECK(parlio_tx_unit_transmit(tx_unit, payload, PAYLOAD_SIZE * sizeof(uint8_t) * 8, &transmit_config));
    // (Optional) Wait for the TX unit to complete all transactions
    ESP_ERROR_CHECK(parlio_tx_unit_wait_all_done(tx_unit, -1));

TX ユニットはビット単位でデータを送信し、伝送ビット長は対応するバス幅の倍数である必要があります。:cpp:func:`parlio_tx_unit_transmit` の呼び出しで TX トランザクションが開始され、ユニットハンドル、ペイロードバッファ、ペイロードサイズ（**ビット**）などが必要です。伝送固有の設定は :cpp:type:`parlio_transmit_config_t` で渡します。

:cpp:type:`parlio_transmit_config_t` 構造体の設定パラメータとその説明は次のとおりです。

.. list::

    - :cpp:member:`parlio_transmit_config_t::idle_value` は、伝送後 TX ユニットがアイドル状態のときデータラインの値を設定します。この値は :cpp:func:`parlio_tx_unit_disable` で TX ユニットを無効にした後も維持されます。
    :SOC_BITSCRAMBLER_SUPPORTED: - :cpp:member:`parlio_transmit_config_t::bitscrambler_program` は bitscrambler プログラムのバイナリファイルへのポインタです。この伝送で bitscrambler を使わない場合は ``NULL`` に設定します。
    - :cpp:member:`parlio_transmit_config_t::flags` は通常、伝送の挙動を細かく調整するために使い、次のオプションがあります。
    - :cpp:member:`parlio_transmit_config_t::flags::queue_nonblocking` は、伝送キューが満杯のとき関数が待機するかどうかを設定します。``true`` の場合、キュー満杯時は直ちにエラーコード :c:macro:`ESP_ERR_INVALID_STATE` を返します。そうでない場合、キューに空きができるまで現在のスレッドをブロックします。
    :SOC_PARLIO_TX_SUPPORT_LOOP_TRANSMISSION: - :cpp:member:`parlio_transmit_config_t::flags::loop_transmission` を ``true`` にすると無限ループ伝送が有効になります。この場合、手動で :cpp:func:`parlio_tx_unit_disable` を呼ぶまで伝送は止まらず、「trans_done」イベントは発生しません。ループは DMA で制御されるため、TX ユニットは CPU 介入を最小にして周期的なシーケンスを生成できます。

:cpp:func:`parlio_tx_unit_transmit` は内部でトランザクション記述子を組み立て、通常は ISR コンテキストでスケジュールされるワークキューへ送ります。そのため :cpp:func:`parlio_tx_unit_transmit` が戻った時点では、まだトランザクションが開始されていない場合があります。トランザクション終了前にペイロードの内容を解放したり変更したりしないでください。:cpp:func:`parlio_tx_unit_register_event_callbacks` でイベントコールバックを登録すると、トランザクション完了を通知できます。保留中のトランザクションをすべて完了させるには、ブロックする送信として :cpp:func:`parlio_tx_unit_wait_all_done` を呼べます。

簡単な設定で QPI 形式のデータを送信でき、波形は次のとおりです。

.. wavedrom:: /../_static/diagrams/parlio/parlio_tx/sim_qpi_waveform.json

イベントコールバックの登録
^^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`parlio_tx_unit_transmit` は非同期インターフェースであるため、伝送トランザクションの完了タイミングを知りたい場合があります。次のコードは伝送完了イベントコールバックの登録例です。

.. code:: c

    static bool test_parlio_tx_done_callback(parlio_tx_unit_handle_t tx_unit, const parlio_tx_done_event_data_t *edata, void *user_ctx)
    {
        // General process for handling event callbacks:
        // 1. Retrieve user context data from user_ctx (passed in from test_parlio_tx_done_callback)
        // 2. Perform user-defined operations
        // 3. Return whether a high-priority task was woken up during the above operations to notify the scheduler to switch tasks

        BaseType_t high_task_wakeup = pdFalse;
        // Use FreeRTOS task handle as user context
        TaskHandle_t task = (TaskHandle_t)user_ctx;
        // Send task notification to the specified task upon transmission done
        vTaskNotifyGiveFromISR(task, &high_task_wakeup);
        // Return whether a high-priority task was woken up by this function
        return (high_task_wakeup == pdTRUE);
    }

    parlio_tx_event_callbacks_t cbs = {
        // Set test_parlio_tx_done_callback as the event callback function for transmission done
        .on_trans_done = test_parlio_tx_done_callback,
    };
    ESP_ERROR_CHECK(parlio_tx_unit_register_event_callbacks(tx_unit, &cbs, xTaskGetCurrentTaskHandle()));

TX ユニットが伝送完了などのイベントを発生すると、割り込み経由で CPU に通知します。特定イベント時に関数を呼びたい場合は、:cpp:func:`parlio_tx_unit_register_event_callbacks` で TX ユニットドライバーの ISR にコールバックを登録します。コールバックは ISR 内で呼ばれるため、ブロックの可能性がある処理など複雑な操作は避けてください。:cpp:func:`parlio_tx_unit_register_event_callbacks` ではコールバック内でユーザー定義データにアクセスするためのコンテキストポインタも渡せます。

TX ユニットがサポートするイベントコールバックは :cpp:type:`parlio_tx_event_callbacks_t` を参照してください。

- :cpp:member:`parlio_tx_event_callbacks_t::on_trans_done` は「伝送完了」イベントのコールバックを設定します。関数プロトタイプは :cpp:type:`parlio_tx_done_callback_t` として宣言されています。
- :cpp:member:`parlio_tx_event_callbacks_t::on_buffer_switched` は「バッファ切り替え」イベントのコールバックを設定します。関数プロトタイプは :cpp:type:`parlio_tx_buffer_switched_callback_t` として宣言されています。

リソースの解放
^^^^^^^^^^^^^^

TX ユニットが不要になったら、:cpp:func:`parlio_del_tx_unit` でソフトウェアおよびハードウェアリソースを解放します。削除前に TX ユニットが無効であることを確認してください。

.. code:: c

    ESP_ERROR_CHECK(parlio_tx_unit_disable(tx_unit));
    ESP_ERROR_CHECK(parlio_del_tx_unit(tx_unit));

高度な機能
----------

基本用法を理解したら、TX ユニットドライバーのより高度な機能を利用できます。

外部クロックを TX ユニットのクロックソースとして使用
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

TX ユニットは複数のクロックソースから選択でき、その中で外部クロックソースは特別です。:cpp:member:`parlio_tx_unit_config_t::clk_src`、:cpp:member:`parlio_tx_unit_config_t::clk_in_gpio_num`、:cpp:member:`parlio_tx_unit_config_t::input_clk_src_freq_hz` を設定して外部クロック入力を有効にします。

.. code-block:: c
   :emphasize-lines: 3,5,6

    parlio_tx_unit_handle_t tx_unit = NULL;
    parlio_tx_unit_config_t config = {
        .clk_src = PARLIO_CLK_SRC_EXTERNAL,         // Select external clock source
        .data_width = 4,                            // Data width is 4 bits
        .clk_in_gpio_num = EXAMPLE_PIN_CLK_IN,      // Set external clock source input pin
        .input_clk_src_freq_hz = 10 * 1000 * 1000,  // External clock source frequency is 10 MHz
        .valid_gpio_num = -1,                       // Do not use valid signal
        .clk_out_gpio_num = EXAMPLE_PIN_CLK_OUT,
        .data_gpio_nums = {
            EXAMPLE_PIN_DATA0,
            EXAMPLE_PIN_DATA1,
            EXAMPLE_PIN_DATA2,
            EXAMPLE_PIN_DATA3,
        },
        .output_clk_freq_hz = 5 * 1000 * 1000, // Output clock frequency is 5 MHz. Note that it cannot exceed the input clock frequency
        .trans_queue_depth = 32,
        .max_transfer_size = 256,
        .shift_edge = PARLIO_SHIFT_EDGE_NEG,    // Shift data on the falling edge of the clock
    };
    // Create TX unit instance
    ESP_ERROR_CHECK(parlio_new_tx_unit(&config, &tx_unit));
    // Enable TX unit
    ESP_ERROR_CHECK(parlio_tx_unit_enable(tx_unit));

   #define PAYLOAD_SIZE 64

    // Configure TX unit transmission parameters
    parlio_transmit_config_t transmit_config = {
        .idle_value = 0x00, // All data lines are low in idle state
    };

    // Prepare the data to be sent
    uint8_t payload[PAYLOAD_SIZE] = {0};
    for (int i = 0; i < PAYLOAD_SIZE; i++) {
        payload[i] = i;
    }

    // Start transmission transaction
    ESP_ERROR_CHECK(parlio_tx_unit_transmit(tx_unit, payload, PAYLOAD_SIZE * sizeof(uint8_t) * 8, &transmit_config));

外部クロック入力の波形は次のとおりです。

.. wavedrom:: /../_static/diagrams/parlio/parlio_tx/external_clock_input_waveform.json

.. note::
    :cpp:member:`parlio_tx_unit_config_t::input_clk_src_freq_hz` と :cpp:member:`parlio_tx_unit_config_t::output_clk_freq_hz` の比は、TX ユニットの内部分周比を決めます。
    外部クロックの実周波数が :cpp:member:`parlio_tx_unit_config_t::input_clk_src_freq_hz` と異なる場合、TX ユニットが生成する実出力クロック周波数もそれに応じて変わります。

.. only:: SOC_PARLIO_TX_SUPPORT_LOOP_TRANSMISSION

    無限ループ伝送
    ^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} は無限ループ伝送に対応しており、TX ユニットは CPU 介入なしで周期的なシーケンスを生成できます。:cpp:member:`parlio_transmit_config_t::flags::loop_transmission` を設定すると無限ループ伝送を有効にできます。

    .. code-block:: c
       :emphasize-lines: 32

        parlio_tx_unit_handle_t tx_unit = NULL;
        parlio_tx_unit_config_t config = {
            .clk_src = PARLIO_CLK_SRC_DEFAULT,      // Select the default clock source
            .data_width = 4,                        // Data width is 4 bits
            .clk_in_gpio_num = -1,                  // Do not use an external clock source
            .valid_gpio_num = -1,                   // Do not use valid signal
            .clk_out_gpio_num = EXAMPLE_PIN_CLK,
            .data_gpio_nums = {
                EXAMPLE_PIN_DATA0,
                EXAMPLE_PIN_DATA1,
                EXAMPLE_PIN_DATA2,
                EXAMPLE_PIN_DATA3,
            },
            .output_clk_freq_hz = 10 * 1000 * 1000, // Output clock frequency is 10 MHz
            .trans_queue_depth = 32,
            .max_transfer_size = 256,
            .shift_edge = PARLIO_SHIFT_EDGE_NEG,    // Shift data on the falling edge of the clock
            .flags = {
                .invert_valid_out = true,  // The valid signal is high by default, inverted to simulate the chip select signal CS in QPI timing
            }
        };
        // Create TX unit instance
        ESP_ERROR_CHECK(parlio_new_tx_unit(&config, &tx_unit));
        // Enable TX unit
        ESP_ERROR_CHECK(parlio_tx_unit_enable(tx_unit));

        #define PAYLOAD_SIZE 64

        // Configure TX unit transmission parameters
        parlio_transmit_config_t transmit_config = {
            .idle_value = 0x00, // All data lines are low in idle state
            .loop_transmission = true, // Enable infinite loop transmission
        };

        // Prepare the data to be sent
        uint8_t payload[PAYLOAD_SIZE] = {0};
        for (int i = 0; i < PAYLOAD_SIZE; i++) {
            payload[i] = i;
        }

        // Start loop transmission transaction
        ESP_ERROR_CHECK(parlio_tx_unit_transmit(tx_unit, payload, PAYLOAD_SIZE * sizeof(uint8_t) * 8, &transmit_config));

    ループ伝送の波形は次のとおりです。

    .. wavedrom:: /../_static/diagrams/parlio/parlio_tx/loop_transmission_waveform.json

    この場合、手動で :cpp:func:`parlio_tx_unit_disable` を呼ぶまで伝送は止まらず、「trans_done」イベントは発生しません。

    .. note::

        無限ループ伝送を有効にしたあと伝送ペイロードを変更する必要がある場合、:cpp:member:`parlio_transmit_config_t::flags::loop_transmission` を設定し、新しいペイロードバッファで再度 :cpp:func:`parlio_tx_unit_transmit` を呼びます。ドライバーは旧バッファの伝送が完全に終わったあと新バッファへ切り替えます。「バッファ切り替え」イベントのコールバックには :cpp:member:`parlio_tx_event_callbacks_t::on_buffer_switched` を登録でき、旧バッファの早すぎる変更や解放による不整合を避けるため 2 つのバッファを維持する必要があります。

.. only:: SOC_BITSCRAMBLER_SUPPORTED

    .. _parlio-tx-bitscrambler-decorator:

    BitScrambler によるカスタムビットストリーム生成
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    `BitScrambler <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/bitscrambler.html>`_ のアセンブリコードで DMA パス上のデータを制御し、簡単なエンコード処理を実装できます。CPU でエンコードする場合と比べ BitScrambler は高い性能で CPU リソースを消費しませんが、命令メモリが限られるため複雑なエンコードは実装できません。

    BitScrambler プログラムを書いたあと、:cpp:func:`parlio_tx_unit_decorate_bitscrambler` を呼んで有効化できます。:cpp:member:`parlio_transmit_config_t::bitscrambler_program` を BitScrambler プログラムのバイナリファイルを指すよう設定します。伝送トランザクションごとに異なる BitScrambler プログラムを使えます。バイナリは BitScrambler アセンブリ言語仕様に準拠し、実行時に BitScrambler の命令メモリへロードされます。プログラムの作成とコンパイル方法は `BitScrambler プログラミングガイド <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/bitscrambler.html>`_ を参照してください。

    .. only:: esp32p4

        .. note::

            ハードウェア制約により、rev3.0 より前のチップバージョンでは、bitscrambler が生成するビットストリームは元のビットストリームと同じ長さである必要があります。そうでないと伝送のブロックやデータ損失が起きることがあります。

    :cpp:func:`parlio_tx_unit_decorate_bitscrambler` と :cpp:func:`parlio_tx_unit_undecorate_bitscrambler` は対で使う必要があります。TX ユニットを削除する前に :cpp:func:`parlio_tx_unit_undecorate_bitscrambler` を呼び BitScrambler を外してください。

電源管理
^^^^^^^^

電源管理 ``CONFIG_PM_ENABLE`` が有効な場合、スリープ前にシステムがクロックソースを調整または無効にし、TX ユニットの内部時間基準が期待どおり動かないことがあります。

これを防ぐため、TX ユニットドライバーは内部で電源管理ロックを作成します。ロックの種類はクロックソースごとに設定されます。ドライバーは :cpp:func:`parlio_tx_unit_enable` でロックを取得し、:cpp:func:`parlio_tx_unit_disable` で解放します。つまり電源管理ポリシーに関わらず、この 2 関数の間はシステムはスリープに入らず、クロックソースも無効化・調整されないため、TX トランザクションは通常どおり動作します。

.. only:: SOC_PARLIO_SUPPORT_SLEEP_RETENTION

    クロックソースを止める以外に、スリープ時に TX ユニットの電源を切って消費電力をさらに下げることもできます。:cpp:member:`parlio_tx_unit_config_t::flags::allow_pd` を ``true`` に設定します。システムがスリープに入る前に TX ユニットのレジスタコンテキストがメモリにバックアップされ、復帰時にリストアされます。このオプションは消費電力を下げられますが、メモリ使用量は増えます。そのためこの機能を使うときは消費電力とメモリ使用量のバランスを取る必要があります。

スレッドセーフ
^^^^^^^^^^^^^^

ドライバーはクリティカルセクションでレジスタ操作の原子性を保証します。ドライバーハンドル内の主要メンバもクリティカルセクションで保護されます。内部状態機械は原子命令でスレッドセーフを確保し、スレッドセーフな FreeRTOS キューで送信トランザクションを管理します。そのため追加のロックなしでマルチスレッド環境で TX ユニットドライバー API を使えます。

キャッシュセーフ
^^^^^^^^^^^^^^^^

ファイルシステムが Flash の読み書きを行うと、Flash から命令やデータを読み込む際のエラーを避けるため、システムは一時的にキャッシュ機能を無効にします。この間 TX ユニットの割り込みハンドラは応答せず、ユーザーコールバックが適時実行されないことがあります。キャッシュ無効時も割り込みハンドラを通常どおり動かしたい場合は、``CONFIG_PARLIO_TX_ISR_CACHE_SAFE`` オプションを有効にしてください。

.. note::

    このオプションを有効にした場合、すべての割り込みコールバック関数とそのコンテキストデータは**内部メモリに配置する必要があります**。キャッシュ無効時は外部メモリからデータや命令を読み込めません。

.. only:: SOC_SPI_MEM_SUPPORT_AUTO_SUSPEND or SOC_SPIRAM_XIP_SUPPORTED

    .. note::

        次のオプションが有効な場合、Flash 読み書き中にキャッシュは自動では無効になりません。``CONFIG_PARLIO_TX_ISR_CACHE_SAFE`` を有効にする必要はありません。

        .. list::
            :SOC_SPI_MEM_SUPPORT_AUTO_SUSPEND: - ``CONFIG_SPI_FLASH_AUTO_SUSPEND``
            :SOC_SPIRAM_XIP_SUPPORTED: - ``CONFIG_SPIRAM_XIP_FROM_PSRAM``

パフォーマンス
^^^^^^^^^^^^^^

割り込み処理のリアルタイム応答性を高めるため、TX ユニットドライバーは ``CONFIG_PARLIO_TX_ISR_HANDLER_IN_IRAM`` オプションを提供します。有効にすると割り込みハンドラを内部 RAM に配置し、Flash から命令を読む際のキャッシュミスによるレイテンシを減らせます。

.. note::

    ただし、割り込みハンドラから呼ばれるユーザーコールバックとコンテキストデータは Flash に置かれたままの場合があり、キャッシュミスは残ります。:c:macro:`IRAM_ATTR` や :c:macro:`DRAM_ATTR` などでコールバックとデータを内部 RAM に配置してください。

その他の Kconfig オプション
^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ``CONFIG_PARLIO_ENABLE_DEBUG_LOG`` オプションは、グローバルログレベルに関係なく TX ユニットドライバーのすべてのデバッグログを強制的に有効にできます。デバッグ時に詳細なログを得やすくなり、問題の特定と解決が容易になります。このオプションは RX ユニットドライバーと共有されています。

リソース消費
^^^^^^^^^^^^

:doc:`/api-guides/tools/idf-size` ツールで TX ユニットドライバーのコードとデータ消費を確認できます。次はテスト条件です（ESP32-H2 を例）。

- コンパイラ最適化レベルは最小コードサイズのため ``-Os`` に設定しています。
- デフォルトログレベルは ``ESP_LOG_INFO`` で、デバッグ情報と性能のバランスを取っています。
- 次のドライバー最適化オプションは無効です。
    - ``CONFIG_PARLIO_TX_ISR_HANDLER_IN_IRAM`` — 割り込みハンドラは IRAM に配置しません。
    - ``CONFIG_PARLIO_TX_ISR_CACHE_SAFE`` — キャッシュセーフオプションは有効にしません。

**以下のデータは厳密ではなく参考用です。チップモデルや IDF バージョンにより異なる場合があります。**

+-----------------+------------+-------+------+-------+-------+------------+---------+-------+
| Component Layer | Total Size | DIRAM | .bss | .data | .text | Flash Code | .rodata | .text |
+=================+============+=======+======+=======+=======+============+=========+=======+
| soc             | 92         | 0     | 0    | 0     | 0     | 92         | 0       | 92    |
+-----------------+------------+-------+------+-------+-------+------------+---------+-------+
| hal             | 18         | 0     | 0    | 0     | 0     | 18         | 0       | 18    |
+-----------------+------------+-------+------+-------+-------+------------+---------+-------+
| driver          | 6478       | 12    | 12   | 0     | 0     | 6466       | 586     | 5880  |
+-----------------+------------+-------+------+-------+-------+------------+---------+-------+

さらに、各 TX ユニットハンドルはヒープから約 ``800`` バイトを動的に割り当てます（伝送キュー深さ 4）。:cpp:member:`parlio_tx_unit_config_t::flags::allow_pd` オプションが有効な場合、各 TX ユニットはスリープ中にレジスタコンテキスト保存のため追加で約 ``32`` バイトのメモリを消費します。

アプリケーション例
------------------

.. list::

    - :example:`peripherals/parlio/parlio_tx/simple_rgb_led_matrix` は、{IDF_TARGET_NAME} の TX ユニットドライバーで HUB75 インターフェースの RGB LED マトリクスパネルを駆動し、LVGL ライブラリで簡単な UI を表示する方法を示します。
    :SOC_PARLIO_TX_SUPPORT_LOOP_TRANSMISSION: - :example:`peripherals/parlio/parlio_tx/advanced_rgb_led_matrix` は、{IDF_TARGET_NAME} の TX ユニットの無限ループ伝送機能で HUB75 インターフェースの RGB LED マトリクスパネルを駆動する方法を示します。simple_rgb_led_matrix 例と比べ、手動のループスキャンが不要でより柔軟です。
    :SOC_PARLIO_LCD_SUPPORTED: - :example:`peripherals/lcd/parlio_simulate` は、パラレル IO 周辺機能の TX ユニットドライバーで SPI または I80 インターフェースの画面を駆動する方法を示します。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/parlio/parlio_tx.html>`_
