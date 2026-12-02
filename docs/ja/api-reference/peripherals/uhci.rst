UART DMA（UHCI）
================

:link_to_translation:`en:[English]`

本ドキュメントは ESP-IDF における UART DMA（UHCI）ドライバーの機能を説明します。目次は次のとおりです。

.. contents::
    :local:
    :depth: 2

はじめに
--------

本ドキュメントでは、高ボーレートで大量データを送受信するために UART と DMA を併用する方法を示します。{IDF_TARGET_NAME} の {IDF_TARGET_SOC_UART_HP_NUM} 個の HP UART コントローラーは、ホストコントローラインターフェース（HCI）経由で DMA TX/RX チャネル群を共有します。本ドキュメントでは UART DMA が UHCI エンティティによって制御されることを前提とします。

.. note::

    UART DMA は Bluetooth と HCI ハードウェアを共有するため、別の UART ポートを使う場合でも BT HCI と UART DMA を同時に使わないでください。

クイックスタート
----------------

この節では UHCI ドライバーの使い方を手早く案内します。送受信を含む簡単な例で、UHCI の作成と開始、送受信トランザクションの開始、イベントコールバックの登録方法を示します。一般的な流れは次のとおりです。

UHCI コントローラーの作成と有効化
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

UHCI コントローラーには :cpp:type:`uhci_controller_config_t` で指定する構成が必要です。

:cpp:type:`uhci_controller_config_t` の構成を指定したうえで :cpp:func:`uhci_new_controller` を呼ぶと、UHCI コントローラーを割り当てて初期化できます。正常終了時は UHCI コントローラーハンドルが返ります。UHCI はインストール済みの UART ドライバーと連携して動作する必要があります。参考として次のコードを見てください。

.. code:: c

    #define EX_UART_NUM 1       // Define UART port number

    // For uart port configuration, please refer to UART programming guide.
    // Please double-check as the baud rate might be limited by serial port chips.
    uart_config_t uart_config = {
        .baud_rate = 1 * 1000 * 1000,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    //UART parameter config
    ESP_ERROR_CHECK(uart_param_config(EX_UART_NUM, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(EX_UART_NUM, UART_TX_IO, UART_RX_IO, -1, -1));

    uhci_controller_config_t uhci_cfg = {
        .uart_port = EX_UART_NUM,                 // Connect uart port to UHCI hardware.
        .tx_trans_queue_depth = 30,               // Queue depth of transaction queue.
        .max_receive_internal_mem = 10 * 1024,    // Expected max uhci_receive() buffer size; also sizes the RX DMA descriptor chain. For large transfers, configure it so that at least two descriptors are available for ping-pong operation.
        .max_transmit_size = 10 * 1024,           // Maximum transfer size in one transaction, in bytes (including all buffers).
        .max_transmit_buffer_count = 1,           // Maximum number of buffers in one transmit transaction. 0 or 1 means only single-buffer transmit is used.
        .dma_burst_size = 32,                     // Burst size.
        .rx_eof_flags.idle_eof = 1,               // When to trigger a end of frame event, you can choose `idle_eof`, `rx_brk_eof`, `length_eof`, for more information, please refer to API reference.
    };

    uhci_controller_handle_t uhci_ctrl;

    ESP_ERROR_CHECK(uhci_new_controller(&uhci_cfg, &uhci_ctrl));

イベントコールバックの登録
^^^^^^^^^^^^^^^^^^^^^^^^^^

UHCI コントローラーでイベント（送信完了や受信完了など）が発生すると、割り込み経由で CPU に通知されます。特定イベント発生時に呼び出す関数がある場合は、UHCI の ISR 向けに :cpp:func:`uhci_register_event_callbacks` で TX と RX それぞれのコールバックを登録できます。登録したコールバックは割り込みコンテキストで呼ばれるため、ブロッキングしないようにしてください。例として、コールバック内では ``FromISR`` 接尾辞付きの FreeRTOS API だけを呼ぶようにします。コールバックの戻り値は bool で、コールバックがより高優先度のタスクのブロック解除を行ったかを ISR へ示します。

UHCI イベントコールバックは :cpp:type:`uhci_event_callbacks_t` に列挙されています。

- :cpp:member:`uhci_event_callbacks_t::on_tx_trans_done` は「送信完了」イベントのコールバックを設定します。関数プロトタイプは :cpp:type:`uhci_tx_done_callback_t` で宣言されています。

- :cpp:member:`uhci_event_callbacks_t::on_rx_trans_event` は「受信」イベントのコールバックを設定します。関数プロトタイプは :cpp:type:`uhci_rx_event_callback_t` で宣言されています。

.. note::

    「rx-trans-event」は「受信完了」とは同義ではありません。このコールバックは 1 回の受信トランザクション中に「一部受信」時にも複数回呼ばれることがあり、完了は :cpp:member:`uhci_rx_event_data_t::flags::totally_received` で通知されます。

ユーザーは :cpp:func:`uhci_register_event_callbacks` の ``user_data`` パラメータ経由で独自のコンテキストも渡せます。ユーザーデータは各コールバックへ直接渡されます。

コールバック内では、ドライバーが ``edata`` に入れたイベント固有データを取得できます。``edata`` ポインタはコールバック中**のみ**有効です。このポインタを保存してコールバック外で使わないでください。

TX イベントデータは :cpp:type:`uhci_tx_done_event_data_t` で定義されています。

- :cpp:member:`uhci_tx_done_event_data_t::buffer` は送信完了したバッファを示します。

RX イベントデータは :cpp:type:`uhci_rx_event_data_t` で定義されています。

- :cpp:member:`uhci_rx_event_data_t::data` は受信データを指します。データは :cpp:func:`uhci_receive` の ``buffer`` パラメータで指定したバッファに格納されるため、コールバックが戻る前にその受信バッファを解放しないでください。``edata->data`` が指すデータは通常コールバック中のみ読み取りが保証されます。コールバック後もデータを使う場合は、先に外部バッファへコピーしてください。
- :cpp:member:`uhci_rx_event_data_t::recv_size` は受信データ数を示します。この値は :cpp:func:`uhci_receive` の ``buffer_size`` パラメータを超えません。
- :cpp:member:`uhci_rx_event_data_t::flags::totally_received` は、現在の受信バッファがトランザクション内の最後かどうかを示します。

.. note::

    ``edata->data`` ポインタをコピーせず別タスクへ転送するのは高度なゼロコピー用法です。安全に行うには、下層の循環 DMA バッファのチャンク分割と上書き動作を理解し、上書き前に消費側が処理を終えることを保証する必要があります。

UHCI 送信の開始
^^^^^^^^^^^^^^^

:cpp:func:`uhci_transmit` は非ブロッキング関数で、呼び出し後すぐに戻ります。関連コールバックは :cpp:member:`uhci_event_callbacks_t::on_tx_trans_done` 経由で取得し、トランザクション完了を示せます。:cpp:func:`uhci_wait_all_tx_transaction_done` でスレッドをブロックし、すべてのトランザクション完了まで待てます。

UHCI 経由の送信例は次のとおりです。

.. code:: c

    uint8_t data_wr[DATA_LENGTH];
    for (int i = 0; i < DATA_LENGTH; i++) {
        data_wr[i] = i;
    }
    ESP_ERROR_CHECK(uhci_transmit(uhci_ctrl, data_wr, DATA_LENGTH));
    // Wait all transaction finishes
    ESP_ERROR_CHECK(uhci_wait_all_tx_transaction_done(uhci_ctrl, -1));

送信データが複数の離れたバッファに分かれている場合、:cpp:func:`uhci_multi_buffer_transmit` を使えば、連続バッファへコピーせず 1 トランザクションとして送れます。バッファセグメントは :cpp:type:`uhci_transmit_buffer_info_t` 配列で記述し、指定順に 1 本の UART ストリームとして送られます（内部ではセグメントが 1 つの DMA リンクリストに組み立てられ、最後のセグメントだけがトランザクション終端にマークされます）。この機能を使うには、コントローラー作成時に :cpp:member:`uhci_controller_config_t::max_transmit_buffer_count` を、1 回の呼び出しで送るセグメント数の最大に合わせてください。

次の制約があります。

- ``array_size`` は :cpp:member:`uhci_controller_config_t::max_transmit_buffer_count` を超えてはいけません。
- 全セグメントの合計サイズは :cpp:member:`uhci_controller_config_t::max_transmit_size` を超えてはいけません。
- 各バッファセグメントは :cpp:func:`uhci_transmit` と同様、送信完了まで有効でなければなりません。

.. code:: c

    uint8_t header[8];
    uint8_t payload[DATA_LENGTH];
    // ... fill header and payload ...
    uhci_transmit_buffer_info_t buffer_info[] = {
        { .write_buffer = header,  .buffer_size = sizeof(header) },
        { .write_buffer = payload, .buffer_size = sizeof(payload) },
    };
    ESP_ERROR_CHECK(uhci_multi_buffer_transmit(uhci_ctrl, buffer_info, 2));
    ESP_ERROR_CHECK(uhci_wait_all_tx_transaction_done(uhci_ctrl, -1));

.. note::

    複数セグメントで :cpp:func:`uhci_multi_buffer_transmit` を投入したとき、「送信完了」コールバック内の :cpp:member:`uhci_tx_done_event_data_t::buffer` は最初のセグメントのみを指し、``sent_size`` バイトの連続領域の先頭としてではなく、トランザクション識別用ハンドルとして扱ってください。:cpp:member:`uhci_tx_done_event_data_t::sent_size` は全セグメントサイズの合計です。

UHCI 受信の開始
^^^^^^^^^^^^^^^

:cpp:func:`uhci_receive` は非ブロッキング関数で、呼び出し後すぐに戻ります。関連コールバックは :cpp:member:`uhci_event_callbacks_t::on_rx_trans_event` 経由で受信イベントを示します。トランザクション完了の判断に使えます。

UHCI 経由の受信例は次のとおりです。

.. code:: c

    // global variable: handle of queue.
    QueueHandle_t uhci_queue;

    IRAM_ATTR static bool s_uhci_rx_event_cbs(uhci_controller_handle_t uhci_ctrl, const uhci_rx_event_data_t *edata, void *user_ctx)
    {
        // parameter `user_ctx` is parsed by the third parameter of function `uhci_register_event_callbacks`
        uhci_context_t *ctx = (uhci_context_t *)user_ctx;
        BaseType_t xTaskWoken = 0;
        uhci_event_t evt = 0;
        if (edata->flags.totally_received) {
            evt = UHCI_EVT_EOF;
            ctx->receive_size += edata->recv_size;
            memcpy(ctx->p_receive_data, edata->data, edata->recv_size);
        } else {
            evt = UHCI_EVT_PARTIAL_DATA;
            ctx->receive_size += edata->recv_size;
            memcpy(ctx->p_receive_data, edata->data, edata->recv_size);
            ctx->p_receive_data += edata->recv_size;
        }

        xQueueSendFromISR(uhci_queue, &evt, &xTaskWoken);
        return xTaskWoken;
    }

    // In task
    uhci_event_callbacks_t uhci_cbs = {
        .on_rx_trans_event = s_uhci_rx_event_cbs,
    };

    // Register callback and start reception.
    ESP_ERROR_CHECK(uhci_register_event_callbacks(uhci_ctrl, &uhci_cbs, ctx));
    ESP_ERROR_CHECK(uhci_receive(uhci_ctrl, pdata, 100));

    uhci_event_t evt;
    while (1) {
        // A queue in task for receiving event triggered by UHCI.
        if (xQueueReceive(uhci_queue, &evt, portMAX_DELAY) == pdTRUE) {
            if (evt == UHCI_EVT_EOF) {
                printf("Received size: %d\n", ctx->receive_size);
                break;
            }
        }
    }

:cpp:func:`uhci_receive` では、``read_buffer`` はユーザーが提供するバッファで、``buffer_size`` はそのサイズです。``buffer_size`` は一般に :cpp:member:`uhci_controller_config_t::max_receive_internal_mem` を超えないようにします。

ノードが満たされても受信が完了していないときは、:cpp:member:`uhci_event_callbacks_t::on_rx_trans_event` がトリガーされ、:cpp:member:`uhci_rx_event_data_t::flags::totally_received` は 0 です。すべてのデータを受信し終えると、:cpp:member:`uhci_event_callbacks_t::on_rx_trans_event` が再度トリガーされ、:cpp:member:`uhci_rx_event_data_t::flags::totally_received` は 1 になります。

この仕組みにより、比較的小さなバッファで連続かつ高速な受信ができ、受信データ総量と同じサイズのバッファを割り当てる必要がありません。

.. note::

    受信が終わるまで :cpp:func:`uhci_receive` の ``read_buffer`` パラメータは解放できません。

連続受信
^^^^^^^^

:cpp:func:`uhci_receive` はワンショット API で、1 フレーム後に DMA を停止し、次のフレームのために再アームする必要があります。その再アームの隙間にバイトを失うことがあります。連続ストリーミングには :cpp:func:`uhci_start_receive_continuous` を使ってください。EOF をまたいで GDMA を動かし続けるため、受信がアイドルにならずフレーム間でデータを落としません。

指定した ``read_buffer`` は DMA ノードに分割されリングとして使われます。終了した各フレーム（UART アイドル EOF や長さ EOF など）は :cpp:member:`uhci_event_callbacks_t::on_rx_trans_event` で :cpp:member:`uhci_rx_event_data_t::flags::totally_received` が 1 の状態で届き、満杯だがまだ完了していないノードは 0 で届きます。コールバックはリングバッファ内へのポインタを直接渡す（ゼロコピー）ため、アプリケーションは DMA が折り返して上書きする前にデータを消費する必要があります。バッファサイズは想定スループットと消費側のレイテンシに応じてください。オーバーラン保護は提供されません。

:cpp:func:`uhci_stop_receive` でセッションを終了しコントローラーをアイドルに戻し、その後再アームまたは削除できます。

.. code:: c

    // Register callback and start continuous reception.
    ESP_ERROR_CHECK(uhci_register_event_callbacks(uhci_ctrl, &uhci_cbs, ctx));
    ESP_ERROR_CHECK(uhci_start_receive_continuous(uhci_ctrl, pdata, buffer_size));

    // ... consume the frames delivered through on_rx_trans_event ...

    // Stop the session before freeing pdata or deleting the controller.
    ESP_ERROR_CHECK(uhci_stop_receive(uhci_ctrl));

.. note::

    :cpp:func:`uhci_stop_receive` が戻るまで、:cpp:func:`uhci_start_receive_continuous` の ``read_buffer`` パラメータは有効なままにしてください。

UHCI コントローラーのアンインストール
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

以前インストールした UHCI コントローラーが不要になったら、:cpp:func:`uhci_del_controller` でリソースを回収し、下層ハードウェアを解放することを推奨します。

.. code:: c

    ESP_ERROR_CHECK(uhci_del_controller(uhci_ctrl));

高度な機能
----------

基本用法を説明したので、UHCI ドライバーの高度な機能を見ていきます。

電源管理
^^^^^^^^

電源管理が有効、つまり ``CONFIG_PM_ENABLE`` がオンのとき、システムはスリープ前にクロック源を調整または無効化することがあります。その結果、UHCI 内の FIFO が期待どおり動作しなくなることがあります。

ドライバーは電源管理ロックを作成して上記を防げます。ロック種別はクロック源によります。ドライバーは :cpp:func:`uhci_receive` または :cpp:func:`uhci_transmit` でロックを取得し、トランザクション完了割り込みで解放します。つまり、これらの 2 関数のあいだの UHCI トランザクションは正しく安定して動作することが保証されます。

キャッシュセーフ
^^^^^^^^^^^^^^^^

既定では、メインフラッシュの書き込みや消去などでキャッシュが無効なとき、UHCI が依存する割り込みは遅延されます。そのためトランザクション完了割り込みが間に合わず、リアルタイム用途では許容できません。さらに悪いことに、UHCI トランザクションが**ピンポン**割り込みに依存してバッファを連続エンコード／コピーする場合、割り込み遅延は予測不能な結果を招きます。

Kconfig オプション ``CONFIG_UHCI_ISR_CACHE_SAFE`` には次の機能があります。

1. キャッシュ無効時でも割り込みを処理できるようにする
2. ISR が使うすべての関数を IRAM に配置する [1]_
3. 誤って PSRAM にマップされないよう、ドライバーオブジェクトを DRAM に配置する

このオプションはキャッシュ無効時にも割り込みハンドラーを動かせますが、IRAM 消費が増える代償があります。

リソース消費
^^^^^^^^^^^^

`idf-size <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-size.html>`_ ツールで UHCI ドライバーのコードとデータ消費を確認できます。次は 2 条件でのテスト結果です（ESP32-C3 の例）。

**以下の数値は厳密値ではなく参考です。チップモデルにより異なる場合があります。**

``CONFIG_UHCI_ISR_CACHE_SAFE`` 有効時のリソース消費:

.. list-table:: Resource Consumption
    :widths: 10 10 10 10 10 10 10 10 10
    :header-rows: 1

    * - Component Layer
      - Total Size
      - DIRAM
      - .bss
      - .data
      - .text
      - Flash Code
      - Flash Data
      - .rodata
    * - UHCI
      - 5733
      - 680
      - 8
      - 34
      - 638
      - 4878
      - 175
      - 175

``CONFIG_UHCI_ISR_CACHE_SAFE`` 無効時のリソース消費:

.. list-table:: Resource Consumption
    :widths: 10 10 10 10 10 10 10 10 10 10
    :header-rows: 1

    * - Component Layer
      - Total Size
      - DIRAM
      - .bss
      - .data
      - .text
      - Flash Code
      - .text
      - Flash Data
      - .rodata
    * - UHCI
      - 5479
      - 42
      - 8
      - 34
      - 0
      - 5262
      - 5262
      - 175
      - 175

パフォーマンス
^^^^^^^^^^^^^^

割り込み処理のリアルタイム応答を改善するため、UHCI ドライバーは ``CONFIG_UHCI_ISR_HANDLER_IN_IRAM`` オプションを提供します。有効にすると割り込みハンドラーを内部 RAM に配置し、Flash から命令を読むときのキャッシュミスによるレイテンシを減らします。

.. note::

    ただし割り込みハンドラーから呼ばれるユーザーコールバックとコンテキストデータは Flash にあることもあり、キャッシュミスは残ります。コールバック関数とデータを内部 RAM に配置する必要があります。例として :c:macro:`IRAM_ATTR` と :c:macro:`DRAM_ATTR` を使います。

スレッドセーフ
^^^^^^^^^^^^^^

ファクトリ関数 :cpp:func:`uhci_new_controller`、:cpp:func:`uhci_register_event_callbacks`、:cpp:func:`uhci_del_controller` はドライバーによりスレッドセーフが保証されます。追加ロックなしで異なる RTOS タスクから呼び出せます。

その他の Kconfig オプション
^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ``CONFIG_UHCI_ENABLE_DEBUG_LOG`` は、グローバルログレベルに関係なく UHCI ドライバーのすべてのデバッグログを強制有効にできます。デバッグ時により詳細なログを得られ問題の特定が容易になりますが、ファームウェアバイナリサイズが増えます。

アプリケーション例
------------------

- :example:`peripherals/uart/uart_dma_ota` は、1M ボーレートで UART DMA を使いチップのファームウェアを高速 OTA する方法を示します。

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/uhci.html>`_

.. [1]
   コールバック関数（:cpp:member:`uhci_event_callbacks_t::on_tx_trans_done`、:cpp:member:`uhci_event_callbacks_t::on_rx_trans_event` など）と、それらから呼ばれる関数も IRAM に配置する必要があります。これはユーザーが対応してください。
