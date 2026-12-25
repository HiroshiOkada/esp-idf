汎用非同期送受信機（UART）
==========================

:link_to_translation:`en:[English]`

{IDF_TARGET_UART_EXAMPLE_PORT:default = "UART_NUM_1", esp32 = "UART_NUM_2", esp32s3 = "UART_NUM_2"}

概要
----

UART（Universal Asynchronous Receiver/Transmitter、汎用非同期送受信機）は、RS232、RS422、RS485 のような広く使われている非同期シリアル通信インターフェースを使い、通信（タイミング要件とデータフレーミング）を処理するハードウェア機能です。UART は、機器のあいだで全二重または半二重のデータ交換を実現する、広く普及した低コストの方法です。

{IDF_TARGET_NAME} チップには UART コントローラー（ポートとも呼びます）が {IDF_TARGET_SOC_UART_HP_NUM} 個あります。プログラミングを簡単にし、柔軟性を高めるため、各コントローラーは同じレジスタセットを備えています。

各 UART コントローラーでは、ボーレート、データビット長、ビット順序、ストップビット数、パリティビットなどを個別に設定できます。通常の UART コントローラーは、各社の UART 対応機器と互換性があり、Infrared Data Association（IrDA）プロトコルにも対応できます。

.. only:: SOC_UART_HAS_LP_UART

    さらに、{IDF_TARGET_NAME} チップには低消費電力（LP）UART コントローラーが 1 つあります。通常の UART を縮小した版です。通常、LP UART コントローラーは基本的な UART 機能だけに対応し、RAM サイズははるかに小さく、IrDA や RS485 プロトコルには対応しません。UART と LP UART の違いの一覧は、**{IDF_TARGET_NAME} テクニカルリファレンスマニュアル** > **UART コントローラー（UART）** > **機能** [`PDF <{IDF_TARGET_TRM_EN_URL}#uart>`__] を参照してください。

.. only:: SOC_UHCI_SUPPORTED

    .. toctree::
        :hidden:

        uhci

    {IDF_TARGET_NAME} チップは、UART で DMA を使うことにも対応しています。詳細は `UART DMA（UHCI） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/uhci.html>`_ を参照してください。

機能の概要
----------

この概要では、UART ドライバーの関数とデータ型を使い、{IDF_TARGET_NAME} とほかの UART 機器との通信を確立する方法を説明します。典型的なプログラミングの流れは、次の節に分かれます。

1. :ref:`uart-api-driver-installation` - UART ドライバー用に {IDF_TARGET_NAME} のリソースを割り当てます
2. :ref:`uart-api-setting-communication-parameters` - ボーレート、データビット、ストップビットなどを設定します
3. :ref:`uart-api-setting-communication-pins` - 機器へ接続するピンを割り当てます
4. :ref:`uart-api-running-uart-communication` - データを送受信します
5. :ref:`uart-api-using-interrupts` - 特定の通信イベントで割り込みを発生させます
6. :ref:`uart-api-deleting-driver` - UART 通信が不要になったら、割り当てたリソースを解放します

手順 1 から 3 が設定段階です。手順 4 で UART が動作を始めます。手順 5 と 6 は任意です。

.. only:: SOC_UART_HAS_LP_UART

    LP UART コントローラーを使う場合は、あわせて :ref:`uart-api-lp-uart-driver` に注意してください。

UART ドライバーの関数は、:cpp:type:`uart_port_t` で各 UART コントローラーを識別します。以降の関数呼び出しでは、すべてこの識別が必要です。


.. _uart-api-driver-installation:

ドライバーをインストールする
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

まず、:cpp:func:`uart_driver_install` を呼び、次のパラメータを指定してドライバーをインストールします。

- UART のポート番号
- RX リングバッファのサイズ
- TX リングバッファのサイズ
- イベントキューのサイズ
- イベントキューのハンドルを格納するポインタ
- 割り込みを割り当てるフラグ

.. _driver-code-snippet:

この関数は、UART ドライバーに必要な内部リソースを割り当てます。

.. code-block:: c

    // Setup UART buffered IO with event queue
    const int uart_buffer_size = (1024 * 2);
    QueueHandle_t uart_queue;
    // Install UART driver using an event queue here
    ESP_ERROR_CHECK(uart_driver_install({IDF_TARGET_UART_EXAMPLE_PORT}, uart_buffer_size, uart_buffer_size, 10, &uart_queue, 0));


.. _uart-api-setting-communication-parameters:

通信パラメータを設定する
^^^^^^^^^^^^^^^^^^^^^^^^

次の手順では、UART の通信パラメータを一度にまとめて設定することも、複数の手順で個別に設定することもできます。

一括で設定する
""""""""""""""

:cpp:func:`uart_param_config` を呼び、:cpp:type:`uart_config_t` 構造体を渡します。:cpp:type:`uart_config_t` 構造体には、必要なパラメータをすべて含めます。次の例を参照してください。

.. code-block:: c

    const uart_port_t uart_num = {IDF_TARGET_UART_EXAMPLE_PORT};
    uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_CTS_RTS,
        .rx_flow_ctrl_thresh = 122,
    };
    // Configure UART parameters
    ESP_ERROR_CHECK(uart_param_config(uart_num, &uart_config));

ハードウェアフロー制御のオプションの設定方法は、:example:`peripherals/uart/uart_echo` を参照してください。

.. only:: SOC_UART_SUPPORT_SLEEP_RETENTION

    さらに、:cpp:member:`uart_config_t::allow_pd` を設定すると、スリープに入る前に UART の設定レジスタを退避し、スリープから出たあとにこれらのレジスタを復元できます。これにより、スリープ中に UART モジュールの電源ドメインが完全にオフになっても、ウェイクアップ後に UART が正しく動作を続けられます。このオプションは、消費電力とメモリ使用量の兼ね合いです。消費電力を重視しない場合は、このオプションを無効にしてメモリを節約できます。

RX 信号にグリッチが生じる可能性がある場合は、:cpp:member:`uart_config_t::rx_glitch_filt_thresh` を設定してグリッチを除去し、正しいデータを受信できるようにします（この機能は ESP32 と ESP32-S2 ではサポートされていません）。:cpp:member:`uart_config_t::rx_glitch_filt_thresh` の単位はナノ秒です。既定値は 0 で、フィルタしないことを意味します。

個別に設定する
""""""""""""""

下の表にある専用の関数を呼び、特定のパラメータを個別に設定します。1 つのパラメータを設定し直すときにも、これらの関数が役立ちます。

.. list-table:: 特定のパラメータを個別に設定する関数
   :widths: 30 70
   :header-rows: 1

   * - 設定するパラメータ
     - 関数
   * - ボーレート
     - :cpp:func:`uart_set_baudrate`
   * - 送信ビット数
     - :cpp:type:`uart_word_length_t` から選び、:cpp:func:`uart_set_word_length` で設定します
   * - パリティ制御
     - :cpp:type:`uart_parity_t` から選び、:cpp:func:`uart_set_parity` で設定します
   * - ストップビット数
     - :cpp:type:`uart_stop_bits_t` から選び、:cpp:func:`uart_set_stop_bits` で設定します
   * - ハードウェアフロー制御モード
     - :cpp:type:`uart_hw_flowcontrol_t` から選び、:cpp:func:`uart_set_hw_flow_ctrl` で設定します
   * - 通信モード
     - :cpp:type:`uart_mode_t` から選び、:cpp:func:`uart_set_mode` で設定します

上の各関数には、現在の設定値を確認する ``_get_`` の対になる関数があります。たとえば現在のボーレートを確認するには、:cpp:func:`uart_get_baudrate` を呼びます。


.. _uart-api-setting-communication-pins:

通信ピンを設定する
^^^^^^^^^^^^^^^^^^

通信パラメータを設定したあと、相手の UART 機器を接続する物理 GPIO ピンを設定します。:cpp:func:`uart_set_pin` を呼び、TX、RX、RTS、CTS、DTR、DSR の各信号を配線する GPIO ピン番号を指定します。特定の信号について、現在割り当てられているピン番号を維持したい場合は、マクロ :c:macro:`UART_PIN_NO_CHANGE` を渡します。

使わないピンにも、同じマクロ :c:macro:`UART_PIN_NO_CHANGE` を指定します。

.. code-block:: c

  // Set UART pins(TX: IO4, RX: IO5, RTS: IO18, CTS: IO19, DTR: UNUSED, DSR: UNUSED)
  ESP_ERROR_CHECK(uart_set_pin({IDF_TARGET_UART_EXAMPLE_PORT}, 4, 5, 18, 19, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));

.. note::

    上のピン番号は一例です。多くの開発ボードでは、オンボードの USB-UART ブリッジが UART0 の既定の TX/RX ピンに接続されています。ほかのポートやピンで PC と通信する必要がある場合は、それらのピンに別の USB-UART ブリッジを接続してください。

.. _uart-api-running-uart-communication:

UART 通信を実行する
^^^^^^^^^^^^^^^^^^^

シリアル通信は、各 UART コントローラーの有限状態機械（FSM）が制御します。

データの送信は、次の手順で進みます。

1. TX FIFO バッファへデータを書き込みます
2. FSM がデータをシリアル化します
3. FSM がデータを送信します

データの受信も同様ですが、手順は逆です。

1. FSM が受信したシリアルストリームを処理し、並列化します
2. FSM がデータを RX FIFO バッファへ書き込みます
3. RX FIFO バッファからデータを読み出します

したがってアプリケーションは、:cpp:func:`uart_write_bytes` と :cpp:func:`uart_read_bytes` を使って特定のバッファへ書き込み、そこから読み出すだけです。残りは FSM が処理します。


データを送信する
""""""""""""""""

送信用のデータを準備したら、:cpp:func:`uart_write_bytes` を呼び、データバッファのアドレスとデータ長を渡します。この関数は、データを TX リングバッファへコピーし（すぐに、または十分な空きができるまで待ってから）、戻ります。TX FIFO バッファに空きがあると、割り込みサービスルーチン（ISR）がバックグラウンドで TX リングバッファから TX FIFO バッファへデータを移します。次のコードは、この関数の使い方を示します。

.. code-block:: c

    // Write data to UART.
    char* test_str = "This is a test string.\n";
    uart_write_bytes(uart_num, (const char*)test_str, strlen(test_str));

:cpp:func:`uart_write_bytes_with_break` は :cpp:func:`uart_write_bytes` と似ていますが、送信の最後にシリアルブレーク信号を付加します。「シリアルブレーク信号」とは、TX ラインを 1 データフレームより長い期間 Low に保つことです。

.. code-block:: c

    // Write data to UART, end with a break signal.
    uart_write_bytes_with_break(uart_num, "test break\n",strlen("test break\n"), 100);

TX FIFO バッファへデータを書き込むもう 1 つの関数が :cpp:func:`uart_tx_chars` です。:cpp:func:`uart_write_bytes` とは異なり、この関数は空きができるまでブロックしません。ハードウェアの TX FIFO にすぐに収まるデータだけを書き込み、書き込んだバイト数を返します。

対になる関数 :cpp:func:`uart_wait_tx_done` は、TX FIFO バッファの状態を監視し、空になると戻ります。

.. code-block:: c

    // Wait for packet to be sent
    const uart_port_t uart_num = {IDF_TARGET_UART_EXAMPLE_PORT};
    ESP_ERROR_CHECK(uart_wait_tx_done(uart_num, 100)); // wait timeout is 100 RTOS ticks (TickType_t)


データを受信する
""""""""""""""""

UART がデータを受信して RX FIFO バッファに保存したら、:cpp:func:`uart_read_bytes` で取り出す必要があります。データを読む前に、:cpp:func:`uart_get_buffered_data_len` を呼ぶと、RX FIFO バッファで利用できるバイト数を確認できます。これらの関数の使用例を次に示します。

.. code-block:: c

    // Read data from UART.
    const uart_port_t uart_num = {IDF_TARGET_UART_EXAMPLE_PORT};
    uint8_t data[128];
    int length = 0;
    ESP_ERROR_CHECK(uart_get_buffered_data_len(uart_num, (size_t*)&length));
    length = uart_read_bytes(uart_num, data, length, 100);

RX FIFO バッファのデータが不要になった場合は、:cpp:func:`uart_flush` を呼んでバッファをクリアできます。


ソフトウェアフロー制御
""""""""""""""""""""""

ハードウェアフロー制御が無効な場合は、:cpp:func:`uart_set_rts` と :cpp:func:`uart_set_dtr` で、RTS と DTR の信号レベルを手動で設定できます。


通信モードを選択する
""""""""""""""""""""

UART コントローラーは、いくつかの通信モードに対応しています。:cpp:func:`uart_set_mode` でモードを選べます。特定のモードを選ぶと、UART ドライバーは接続された UART 機器の動作をそれに合わせて処理します。たとえば、RTS ラインで RS485 ドライバチップを制御し、半二重の RS485 通信を行えます。

.. code-block:: bash

    // Setup UART in rs485 half duplex mode
    ESP_ERROR_CHECK(uart_set_mode(uart_num, UART_MODE_RS485_HALF_DUPLEX));


.. _uart-api-using-interrupts:

割り込みを使う
^^^^^^^^^^^^^^

特定の UART 状態や検出したエラーに応じて、多くの割り込みを生成できます。利用できる割り込みの一覧は、*{IDF_TARGET_NAME} テクニカルリファレンスマニュアル* > *UART コントローラー（UART）* > *UART 割り込み* [`PDF <{IDF_TARGET_TRM_EN_URL}#uart>`__] にあります。:cpp:func:`uart_enable_intr_mask` または :cpp:func:`uart_disable_intr_mask` を呼ぶと、特定の割り込みを有効または無効にできます。

UART ドライバーは、特定の割り込みを対応するイベントで包み、扱いやすくしています。:cpp:type:`uart_event_type_t` で定義されたイベントは、FreeRTOS のキュー機能を使ってユーザーアプリケーションへ報告できます。

発生したイベントを受け取るには、:cpp:func:`uart_driver_install` を呼び、関数から返されるイベントキューのハンドルを取得します。例は、上の :ref:`コードスニペット <driver-code-snippet>` を参照してください。

処理されるイベントには、次のものがあります。

- **FIFO オーバーフロー** （:cpp:enumerator:`UART_FIFO_OVF`）: RX FIFO は、FIFO に格納できる量を超えるデータを受信すると、割り込みを発生させられます。

    - （任意）:cpp:type:`uart_intr_config_t` 構造体に FIFO 領域のフルしきい値を入れ、:cpp:func:`uart_intr_config` を呼んで設定します。これにより、RX FIFO に格納されたデータをドライバーが遅れることなく処理し、FIFO のオーバーフローを避けやすくなります。
    - :cpp:func:`uart_enable_rx_intr` で割り込みを有効にします。
    - 対応する関数 :cpp:func:`uart_disable_rx_intr` で、これらの割り込みを無効にします。

  .. code-block:: c

      const uart_port_t uart_num = {IDF_TARGET_UART_EXAMPLE_PORT};
      // Configure a UART interrupt threshold and timeout
      uart_intr_config_t uart_intr = {
          .intr_enable_mask = UART_INTR_RXFIFO_FULL | UART_INTR_RXFIFO_TOUT,
          .rxfifo_full_thresh = 100,
          .rx_timeout_thresh = 10,
      };
      ESP_ERROR_CHECK(uart_intr_config(uart_num, &uart_intr));

      // Enable UART RX FIFO full threshold and timeout interrupts
      ESP_ERROR_CHECK(uart_enable_rx_intr(uart_num));

- **パターン検出** （:cpp:enumerator:`UART_PATTERN_DET`）: 同じ文字が繰り返し受信または送信される「パターン」を検出したときに発生する割り込みです。たとえば、末尾に特定の個数の同一文字（「パターン」）があるコマンド文字列の検出に使えます。次の関数が使えます。

    - :cpp:func:`uart_enable_pattern_det_baud_intr` で、この割り込みを設定して有効にします
    - :cpp:func:`uart_disable_pattern_det_intr` で割り込みを無効にします

  .. code-block:: c

      //Set UART pattern detect function
      uart_enable_pattern_det_baud_intr(EX_UART_NUM, '+', PATTERN_CHR_NUM, 9, 0, 0);

- **その他のイベント**: UART ドライバーは、データ受信（:cpp:enumerator:`UART_DATA`）、リングバッファフル（:cpp:enumerator:`UART_BUFFER_FULL`）、ストップビットのあとの NULL 検出（:cpp:enumerator:`UART_BREAK`）、パリティチェックエラー（:cpp:enumerator:`UART_PARITY_ERR`）、フレームエラー（:cpp:enumerator:`UART_FRAME_ERR`）などのイベントも報告できます。

括弧の中は、対応するイベント名を示します。さまざまな UART イベントの扱い方の例は、:example:`peripherals/uart/uart_events` にあります。

.. _uart-api-deleting-driver:

ドライバーを削除する
^^^^^^^^^^^^^^^^^^^^

:cpp:func:`uart_driver_install` で確立した通信が不要になった場合は、:cpp:func:`uart_driver_delete` を呼ぶと、ドライバーを削除して割り当てたリソースを解放できます。


マクロ
^^^^^^

API では、いくつかのマクロも定義しています。たとえば :c:macro:`UART_HW_FIFO_LEN` はハードウェア FIFO バッファの長さを定義し、:c:macro:`UART_BITRATE_MAX` は UART コントローラーが対応する最大ボーレートを示します。

.. only:: SOC_UART_HAS_LP_UART

    .. _uart-api-lp-uart-driver:

    HP コアで LP UART コントローラーを使う
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    UART ドライバーは、チップがアクティブモードのときに LP UART コントローラーを制御することにも対応しています。LP UART の設定手順は通常の UART コントローラーと同じですが、次の点が異なります。

    .. list::

        - LP UART コントローラーのポート番号は :c:macro:`LP_UART_NUM_0` で定義されています。
        - LP UART コントローラーで使えるクロック源は :cpp:type:`lp_uart_sclk_t` にあります。
        - LP UART コントローラーのハードウェア FIFO のサイズははるかに小さく、:c:macro:`SOC_LP_UART_FIFO_LEN` で定義されています。
        :SOC_LP_GPIO_MATRIX_SUPPORTED: - LP UART コントローラーの GPIO ピンは、LP GPIO ピンからのみ選べます。
        :not SOC_LP_GPIO_MATRIX_SUPPORTED: - ターゲットに LP GPIO マトリクスがないため、LP UART コントローラーの GPIO ピンは変更できません。具体的なピン番号は、**{IDF_TARGET_NAME} テクニカルリファレンスマニュアル** > **IO MUX と GPIO マトリクス（GPIO、IO MUX）** > **LP IO MUX 機能一覧** [`PDF <{IDF_TARGET_TRM_EN_URL}#lp-io-mux-func-list>`__] を参照してください。


RS485 固有の通信オプションの概要
--------------------------------

.. note::

    次の節では、``[UART_REGISTER_NAME].[UART_FIELD_BIT]`` で UART レジスタのフィールドやビットを示します。特定のオプションビットの詳細は、**{IDF_TARGET_NAME} テクニカルリファレンスマニュアル** > **UART コントローラー（UART）** > **レジスタ一覧** [`PDF <{IDF_TARGET_TRM_EN_URL}#uart-reg-summ>`__] を参照してください。レジスタ名からレジスタの説明へ移動し、フィールドやビットを探します。

- ``UART_RS485_CONF_REG.UART_RS485_EN``: このビットをセットすると、RS485 通信モードへの対応が有効になります。
- ``UART_RS485_CONF_REG.UART_RS485TX_RX_EN``: このビットがセットされていると、送信側が送っているあいだも受信側はデータを受け取れます（エコー。衝突検出に使えます）。
- ``UART_RS485_CONF_REG.UART_RS485RXBY_TX_EN``: このビットがセットされていると、受信側がビジーでも送信側はデータを送れます（ハードウェアが衝突を自動的に除去します）。

``UART_RS485TX_RX_EN`` と ``UART_RS485RXBY_TX_EN`` のビットは、``UART_RS485_EN`` がセットされているときだけ効きます。UART が :cpp:enumerator:`UART_MODE_UART` のままのときにこれらを設定しても、効果はありません。

また、RS485 モードが有効なとき、ドライバーは送信モードと受信モードの切り替えのあいだにターンアラウンド遅延を加えません。フレームのあとでバスを解放する追加の時間、またはフレームの前の追加のセットアップ時間が必要なプロトコルは、:cpp:func:`uart_enable_rs485_turnaround_delay` を呼んで、1 ビット分の追加のターンアラウンド遅延を加えられます。

{IDF_TARGET_NAME} の RS485 UART ハードウェアは、データグラムの送信中に信号の衝突を検出し、この割り込みが有効なら割り込み ``UART_RS485_CLASH_INT`` を生成できます。衝突とは、送信したデータグラムが相手側で受信したものと一致しないことを意味します。データの衝突は、通常、バス上にほかのアクティブな機器があることに関連するか、バスエラーによって起きることがあります。

衝突検出機能を使うと、割り込みを有効にして発生したときに衝突を処理できます。割り込み ``UART_RS485_FRM_ERR_INT`` と ``UART_RS485_PARITY_ERR_INT`` は、衝突検出機能と組み合わせて、RS485 モードのフレームエラーとパリティビットエラーをそれぞれ制御できます。この機能は UART ドライバーがサポートしており、:cpp:enumerator:`UART_MODE_RS485_COLLISION_DETECT` モードを選ぶと使えます（関数 :cpp:func:`uart_set_mode` を参照）。

衝突検出機能は、回路 A と回路 C で動作します（`インターフェースの接続方法`_ を参照）。:cpp:func:`uart_get_collision_flag` を使うと、衝突検出フラグが立ったかを確認できます。回路 A または B を使う場合は、DTR または RTS ピンのどちらかをトランシーバモジュールの DE/~RE ピンへ接続すると、半二重通信を実現できます。

RS485 の半二重通信モードは UART ドライバーがサポートしており、:cpp:func:`uart_set_mode` を呼んで :cpp:enumerator:`UART_MODE_RS485_HALF_DUPLEX` モードを選ぶと有効にできます。RS485 半二重モードでは、DTR ラインはハードウェアが直接自動制御し、RTS ラインは UART ドライバーがソフトウェアで制御します。ホストが TX FIFO バッファへデータを書き始めると、UART ドライバーは RTS ピンを自動的にアサートします（論理 1）。データの最後のビットを送信し終えると、ドライバーは RTS ピンをデアサートします（論理 0）。このモードを使うには、ソフトウェアでハードウェアフロー制御機能を無効にする必要があります。切り替えは割り込みハンドラの中で行うため、DTR ラインと比べて RTS ラインにはいくらかの遅延が予想されます。

.. only:: esp32

    .. note::

        {IDF_TARGET_NAME} では、DTR 信号は UART0 だけで使えます。ほかの UART ポートでは、RTS 信号だけをトランシーバモジュールの DE/~RE ピンへ接続できます。


インターフェースの接続方法
^^^^^^^^^^^^^^^^^^^^^^^^^^

この節では、{IDF_TARGET_NAME} の RS485 インターフェース接続の基本を示す回路例を載せます。

.. note::

    - 下の回路図には、必ずしも **必要な要素のすべて** が含まれているわけではありません。

    - ADM483 と ADM2483 は、一般的な RS485 トランシーバの例となる **アナログデバイス** であり、同様のほかのトランシーバに **置き換えられます**。


回路 A: 衝突検出回路
""""""""""""""""""""

.. code-block:: none

         VCC ---------------+
                            |
                    +-------x-------+
         RXD <------| R             |
                    |              B|----------<> B
         TXD ------>| D    ADM483   |
 ESP                |               |     RS485 bus side
         DTR ------>| DE            |
                    |              A|----------<> A
               +----| /RE           |
               |    +-------x-------+
               |            |
              GND          GND

この回路は、衝突を検出でき、同時にかなり単純なため、好ましい回路です。ラインドライバ内のレシーバは常に有効なので、UART は送信中に RS485 バスを監視できます。DTR を DE ピンへ接続し、:cpp:enumerator:`UART_MODE_RS485_COLLISION_DETECT` で :cpp:func:`uart_set_mode` を呼んでください（送信中の受信を許すため、``UART_RS485_CONF_REG.UART_RS485TX_RX_EN`` をセットします）。そのモードでは、UART は送信したデータとバス上のデータを比較し、:cpp:func:`uart_get_collision_flag` で衝突を報告できます。


回路 B: 衝突検出なしで送信側と受信側を手動で切り替える
""""""""""""""""""""""""""""""""""""""""""""""""""""""


.. code-block:: none

         VCC ---------------+
                            |
                    +-------x-------+
         RXD <------| R             |
                    |              B|-----------<> B
         TXD ------>| D    ADM483   |
 ESP                |               |     RS485 bus side
     DTR/RTS --+--->| DE            |
               |    |              A|-----------<> A
               +----| /RE           |
                    +-------x-------+
                            |
                           GND

この回路は衝突を検出できません。DE と /RE がつながっていて、送信中はレシーバが無効になるためです。DTR または RTS を DE/~RE へ接続し、:cpp:enumerator:`UART_MODE_RS485_HALF_DUPLEX` で :cpp:func:`uart_set_mode` を呼んでください（半二重なので ``UART_RS485_CONF_REG.UART_RS485TX_RX_EN`` はクリアします）。ドライバーは送信のあと、残った RX FIFO のデータをフラッシュし、見かけのヌルバイトを抑えます。


回路 C: 送信側と受信側を自動で切り替える
""""""""""""""""""""""""""""""""""""""""

.. code-block:: none

   VCC1 <-------------------+-----------+           +-------------------+----> VCC2
                 10K ____   |           |           |                   |
                +---|____|--+       +---x-----------x---+    10K ____   |
                |                   |                   |   +---|____|--+
  RX <----------+-------------------| RXD               |   |
                     10K ____       |                  A|---+---------------<> A (+)
                +-------|____|------| PV    ADM2483     |   |    ____  120
                |   ____            |                   |   +---|____|---+  RS485 bus side
        VCC1 <--+--|____|--+------->| DE                |                |
                10K        |        |                  B|---+------------+--<> B (-)
                        ---+    +-->| /RE               |   |    ____
           10K          |       |   |                   |   +---|____|---+
          ____       | /-C      +---| TXD               |    10K         |
  TX >---|____|--+_B_|/   NPN   |   |                   |                |
                     |\         |   +---x-----------x---+                |
                     | \-E      |       |           |                    |
                        |       |       |           |                    |
                       GND1    GND1    GND1        GND2                 GND2

この電気的に絶縁された回路は、ソフトウェアアプリケーションやドライバーによる RTS または DTR の制御を必要としません。TX 線からトランシーバの方向を自動的に切り替えるためです。そのため、この回路では :cpp:enumerator:`UART_MODE_UART` を使えます。ラインドライバ内のレシーバは常に有効なので、送信中にエコーを受け取ります。これらのエコーバイトは、アプリケーションで手動でフラッシュする必要があります。代わりに :cpp:enumerator:`UART_MODE_RS485_COLLISION_DETECT` を使うと、UART は送信したデータとバス上のエコーを比較し、:cpp:func:`uart_get_collision_flag` で衝突を自動的に報告します。


アプリケーション例
------------------

* :example:`peripherals/uart/uart_async_rxtxtasks` は、同じ UART インターフェースで通信する 2 つの非同期タスクの使い方を示します。一方のタスクは "Hello world" を定期的に送信し、もう一方のタスクは UART からデータを受信して表示します。
* :example:`peripherals/uart/uart_echo` は、設定した UART で受信したデータをそのままエコーする、UART インターフェースの使い方を示します。
* :example:`peripherals/uart/uart_echo_rs485` は、RS485 半二重送信モードで ESP32 の UART ソフトウェアドライバーを使い、UART ポートで受信したデータを RS485 ネットワーク上の送信元へエコーする方法を示します。バスドライバを外部で接続する必要があります。
* :example:`peripherals/uart/uart_events` は、UART ドライバーで特別な UART イベントを処理し、UART0 からデータを読み、モニタ用コンソールへエコーする方法を示します。
* :example:`peripherals/uart/uart_repl` は、2 つの UART を接続して使う方法を示します。標準出力に使う UART からコマンドを送り、人が介入しなくても、もう一方のコンソール UART から応答を受け取れます。
* :example:`peripherals/uart/uart_select` は、UART インターフェースで同期 I/O 多重化に ``select()`` を使う方法を示します。UART やソケットなど、さまざまなソースに対して非ブロッキングの読み書きができます。準備ができたリソースは、ビジーなリソースにブロックされずに処理できます。
* :example:`peripherals/uart/nmea0183_parser` は、ESP UART Event ドライバーと ESP event loop ライブラリを使い、GPS/BDS/GLONASS モジュールからの NMEA-0183 データストリームを解析し、UTC 時刻、緯度、経度、高度、速度などの一般的な情報を出力する方法を示します。


API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/uart.html>`_


GPIO ルックアップマクロ
^^^^^^^^^^^^^^^^^^^^^^^

一部の UART ポートには、直接接続される専用の IO_MUX ピンがあります。非常に高い UART ボーレートが必要な場合は IO_MUX ピンだけを使うことになるため、これらが役立ちます。それ以外の場合は、GPIO マトリクス経由で信号を配線すれば、任意の GPIO ピンを UART 通信に使えます。UART ポートに専用の IO_MUX ピンがある場合、:c:macro:`UxTXD_GPIO_NUM` と :c:macro:`UxRXD_GPIO_NUM` で対応する IO_MUX ピン番号を調べられます。

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/uart.html>`_
