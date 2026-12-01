SPI マスタードライバー
======================

:link_to_translation:`en:[English]`

SPI マスタードライバーは、{IDF_TARGET_NAME} の汎用 SPI（GP-SPI）ペリフェラルがマスターとして動作するとき、それを制御するプログラムです。

.. only:: esp32

    .. note::

        SPI1 は GP-SPI ではありません。SPI マスタードライバーは SPI1 にも対応しますが、制限がかなりあります。:ref:`spi_master_on_spi1_bus` を参照してください。

GP-SPI ペリフェラルのハードウェアの詳細は、**{IDF_TARGET_NAME} テクニカルリファレンスマニュアル** > **SPI Controller** [`PDF <{IDF_TARGET_TRM_EN_URL}#spi>`__] を参照してください。

用語
----

SPI マスタードライバーに関係する用語を、次の表に示します。

.. list-table::
   :widths: 30 70
   :header-rows: 1

   * - 用語
     - 定義
   * - ホスト
     - {IDF_TARGET_NAME} 内部の SPI コントローラペリフェラルです。バス上の SPI 転送を開始し、SPI マスターとして動作します。
   * - デバイス
     - SPI スレーブデバイスです。1 つの SPI バスには、1 つ以上のデバイスを接続できます。各デバイスは MOSI、MISO、SCLK を共有しますが、ホストがそのデバイス個別の CS 線をアサートしているあいだだけ、バス上で有効になります。
   * - バス
     - 1 つのホストに接続されたすべてのデバイスに共通の信号バスです。一般に、バスには次の信号線があります。MISO、MOSI、SCLK、1 本以上の CS 線、および任意で QUADWP と QUADHD です。したがってデバイスは同じ信号線に接続されますが、各デバイスは自分の CS 線を持ちます。デイジーチェーンで接続する場合は、複数のデバイスが 1 本の CS 線を共有することもできます。
   * - MOSI
     - マスター出力、スレーブ入力。別名 D。ホストからデバイスへのデータ転送です。オクタル / OPI モードでは data0 信号でもあります。
   * - MISO
     - マスター入力、スレーブ出力。別名 Q。デバイスからホストへのデータ転送です。オクタル / OPI モードでは data1 信号でもあります。
   * - SCLK
     - シリアルクロック。ホストが生成する発振信号で、データビットの転送を同期させます。
   * - CS
     - チップセレクト。ホストが、バスに接続された個々のデバイスを選んでデータを送受信できるようにします。
   * - QUADWP
     - ライトプロテクト信号です。4 ビット（qio/qout）のトランザクションで使います。オクタル / OPI モードでは data2 信号でもあります。
   * - QUADHD
     - ホールド信号です。4 ビット（qio/qout）のトランザクションで使います。オクタル / OPI モードでは data3 信号でもあります。
   * - DATA4
     - オクタル / OPI モードの data4 信号です。
   * - DATA5
     - オクタル / OPI モードの data5 信号です。
   * - DATA6
     - オクタル / OPI モードの data6 信号です。
   * - DATA7
     - オクタル / OPI モードの data7 信号です。
   * - アサート
     - 信号線をアクティブにする動作です。
   * - デアサート
     - 信号線を非アクティブ（アイドル）へ戻す動作です。
   * - トランザクション
     - ホストが CS 線をアサートし、デバイスとのあいだでデータを転送し、CS 線をデアサートする、1 回の処理です。トランザクションはアトミックであり、別のトランザクションに割り込まれることはありません。
   * - ローンチエッジ
     - ソースレジスタが信号をラインへ **出力する** クロックエッジです。
   * - ラッチエッジ
     - デスティネーションレジスタが信号を **取り込む** クロックエッジです。


ドライバーの機能
----------------

SPI マスタードライバーは、ホストとデバイスのあいだの通信を制御します。ドライバーは次の機能に対応しています。

- マルチスレッド環境に対応します
- データの読み書き中に、DMA 転送を透過的に処理します
- 同じ信号バス上の別々のデバイスから来るデータを、自動的に時分割多重します。詳細は英語版の `SPI バスロック <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_features.html#spi-bus-lock>`_ を参照してください。

.. warning::

    SPI マスタードライバーでは、同じ SPI バス（1 つの {IDF_TARGET_NAME} SPI ペリフェラルを共有）に複数のデバイスを接続できます。各デバイスへアクセスするタスクが 1 つだけなら、ドライバーはスレッドセーフです。ただし、複数のタスクが同じ SPI デバイスへアクセスしようとすると、ドライバーは **スレッドセーフではありません**。この場合は、次のいずれかを推奨します。

    - 各 SPI ペリフェラルへ同時にアクセスするタスクが 1 つだけになるよう、アプリケーションを組み直します。:cpp:member:`spi_bus_config_t::isr_cpu_id` を使うと、SPI の ISR を、その SPI ペリフェラルを扱うタスクと同じコアへ登録でき、スレッドセーフを確保できます。
    - :c:macro:`xSemaphoreCreateMutex` を使い、共有デバイスの周りにミューテックスロックを追加します。

.. toctree::
   :hidden:

   SPI の機能（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_features.html>

SPI トランザクション
--------------------

SPI バスのトランザクションは、次の表の 5 つのフェーズからなります。これらのフェーズは、どれでも省略できます。

{IDF_TARGET_ADDR_LEN:default="32", esp32="64"}

.. list-table::
   :widths: 30 70
   :header-rows: 1

   * - フェーズ
     - 説明
   * - コマンド
     - このフェーズでは、ホストがコマンド（0 から 16 ビット）をバスへ書き込みます。
   * - アドレス
     - このフェーズでは、ホストがアドレス（0 から {IDF_TARGET_ADDR_LEN} ビット）をバスへ送信します。
   * - ダミー
     - このフェーズは設定でき、タイミング要件を満たすために使います。
   * - 書き込み
     - ホストがデバイスへデータを送ります。このデータは、任意のコマンドフェーズとアドレスフェーズのあとに続きます。電気的には、それらと区別できません。
   * - 読み出し
     - デバイスがホストへデータを送ります。

.. todo::

   パッケージ図を追加します。


トランザクションの属性は、バス設定構造体 :cpp:type:`spi_bus_config_t`、デバイス設定構造体 :cpp:type:`spi_device_interface_config_t`、およびトランザクション設定構造体 :cpp:type:`spi_transaction_t` で決まります。

SPI ホストは全二重トランザクションを送れます。このとき読み出しフェーズと書き込みフェーズは同時に起きます。トランザクション全体の長さは、次のメンバの合計で決まります。

- :cpp:member:`spi_device_interface_config_t::command_bits`
- :cpp:member:`spi_device_interface_config_t::address_bits`
- :cpp:member:`spi_transaction_t::length`

一方、メンバ :cpp:member:`spi_transaction_t::rxlength` が決めるのは、バッファへ受信するデータの長さだけです。

半二重トランザクションでは、読み出しフェーズと書き込みフェーズは同時ではありません（一度に一方向です）。書き込みフェーズと読み出しフェーズの長さは、それぞれ :cpp:member:`spi_transaction_t::length` と :cpp:member:`spi_transaction_t::rxlength` で決まります。

すべての SPI デバイスがコマンドやアドレスを必要とするわけではないため、コマンドフェーズとアドレスフェーズは省略できます。これはデバイスの設定に反映されます。:cpp:member:`spi_device_interface_config_t::command_bits` または :cpp:member:`spi_device_interface_config_t::address_bits` を 0 にすると、対応するフェーズは行われません。

すべてのトランザクションがデータの書き込みと読み出しの両方を必要とするわけではないため、読み出しフェーズと書き込みフェーズも省略できます。:cpp:member:`spi_transaction_t::rx_buffer` が ``NULL`` で、:c:macro:`SPI_TRANS_USE_RXDATA` が設定されていない場合、読み出しフェーズはスキップされます。:cpp:member:`spi_transaction_t::tx_buffer` が ``NULL`` で、:c:macro:`SPI_TRANS_USE_TXDATA` が設定されていない場合、書き込みフェーズはスキップされます。

ドライバーは、割り込みトランザクションとポーリングトランザクションの 2 種類に対応しています。デバイスごとに、別の種類のトランザクションを選べます。デバイスが両方の種類を必要とする場合は、:ref:`mixed_transactions` を参照してください。


.. _interrupt_transactions:

割り込みトランザクション
^^^^^^^^^^^^^^^^^^^^^^^^

割り込みトランザクションでは、トランザクションが完了するまで呼び出し側の処理はブロックされます。そのあいだ、CPU はほかのタスクを実行できます。

アプリケーションタスクは、複数のトランザクションをキューに入れられます。ドライバーは割り込みサービスルーチン（ISR）の中で、それらを 1 つずつ自動的に処理します。すべてのトランザクションが完了するまで、タスクは別の処理へ切り替えられます。


.. _polling_transactions:

ポーリングトランザクション
^^^^^^^^^^^^^^^^^^^^^^^^^^

ポーリングトランザクションは割り込みを使いません。ルーチンは、トランザクションが終わるまで SPI ホストのステータスビットをポーリングし続けます。

割り込みトランザクションを使うタスクは、すべてキューによってブロックされることがあります。その時点では、トランザクションが終わるまでに ISR が 2 回実行されるのを待つ必要があります。ポーリングトランザクションは、キュー処理とコンテキストスイッチに費やす時間を省けるため、トランザクション時間が短くなります。欠点は、これらのトランザクションの実行中、CPU が占有されることです。

:cpp:func:`spi_device_polling_end` ルーチンは、トランザクション完了後にほかのタスクのブロックを解除するため、少なくとも 1 µs のオーバーヘッドを必要とします。このオーバーヘッドを避けるため、一連のポーリングトランザクションを :cpp:func:`spi_device_acquire_bus` と :cpp:func:`spi_device_release_bus` で囲むことを強く推奨します。詳細は :ref:`bus_acquiring` を参照してください。

.. _transaction-line-mode:

トランザクションのラインモード
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

{IDF_TARGET_NAME} が対応するラインモードは次のとおりです。これらのモードを使うには、構造体 :cpp:type:`spi_transaction_t` のメンバ ``flags`` を、「トランザクションフラグ」列のとおりに設定します。対応する IO ピンが設定されているかを確認するには、:cpp:type:`spi_bus_config_t` のメンバ ``flags`` を、「バス IO 設定フラグ」列のとおりに設定します。


.. only:: not SOC_SPI_SUPPORT_OCT

    .. list-table::
       :widths: 30 40 40 40 50 50
       :header-rows: 1

       * - モード名
         - コマンドのライン幅
         - アドレスのライン幅
         - データのライン幅
         - トランザクションフラグ
         - バス IO 設定フラグ
       * - 通常の SPI
         - 1
         - 1
         - 1
         - 0
         - 0
       * - デュアル出力
         - 1
         - 1
         - 2
         - SPI_TRANS_MODE_DIO
         - SPICOMMON_BUSFLAG_DUAL
       * - デュアル I/O
         - 1
         - 2
         - 2
         - SPI_TRANS_MODE_DIO
           SPI_TRANS_MULTILINE_ADDR
         - SPICOMMON_BUSFLAG_DUAL
       * - クアッド出力
         - 1
         - 1
         - 4
         - SPI_TRANS_MODE_QIO
         - SPICOMMON_BUSFLAG_QUAD
       * - クアッド I/O
         - 1
         - 4
         - 4
         - SPI_TRANS_MODE_QIO
           SPI_TRANS_MULTILINE_ADDR
         - SPICOMMON_BUSFLAG_QUAD

.. only:: SOC_SPI_SUPPORT_OCT

    .. list-table::
       :widths: 30 40 40 40 50 50
       :header-rows: 1

       * - モード名
         - コマンドのライン幅
         - アドレスのライン幅
         - データのライン幅
         - トランザクションフラグ
         - バス IO 設定フラグ
       * - 通常の SPI
         - 1
         - 1
         - 1
         - 0
         - 0
       * - デュアル出力
         - 1
         - 1
         - 2
         - SPI_TRANS_MODE_DIO
         - SPICOMMON_BUSFLAG_DUAL
       * - デュアル I/O
         - 1
         - 2
         - 2
         - SPI_TRANS_MODE_DIO
           SPI_TRANS_MULTILINE_ADDR
         - SPICOMMON_BUSFLAG_DUAL
       * - クアッド出力
         - 1
         - 1
         - 4
         - SPI_TRANS_MODE_QIO
         - SPICOMMON_BUSFLAG_QUAD
       * - クアッド I/O
         - 1
         - 4
         - 4
         - SPI_TRANS_MODE_QIO
           SPI_TRANS_MULTILINE_ADDR
         - SPICOMMON_BUSFLAG_QUAD
       * - オクタル出力
         - 1
         - 1
         - 8
         - SPI_TRANS_MODE_OCT
         - SPICOMMON_BUSFLAG_OCTAL
       * - OPI
         - 8
         - 8
         - 8
         - SPI_TRANS_MODE_OCT
           SPI_TRANS_MULTILINE_ADDR
           SPI_TRANS_MULTILINE_CMD
         - SPICOMMON_BUSFLAG_OCTAL

.. only:: SOC_SPI_SUPPORT_DDR_CLOCK

    DDR クロック
    ^^^^^^^^^^^^

    現在のトランザクションでダブルデータレートモードを使うには、:cpp:member:`spi_transaction_t::flags` に :c:macro:`SPI_TRANS_DDRCLK` を設定します。このモードでは、コマンド、アドレス、データの各フェーズが、クロックの立ち上がりと立ち下がりの両方で送信およびサンプリングされます。このフラグを設定しない場合、トランザクションは従来のシングルデータレートモードを使います。DDRCLK モードは、2 / 4 / 8 ラインモードでも使えます。

コマンドフェーズとアドレスフェーズ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

コマンドフェーズとアドレスフェーズでは、メンバ :cpp:member:`spi_transaction_t::cmd` と :cpp:member:`spi_transaction_t::addr` がバスへ送られます。この時点では何も読み出されません。コマンドフェーズとアドレスフェーズの既定の長さは、:cpp:func:`spi_bus_add_device` を呼ぶときに :cpp:type:`spi_device_interface_config_t` で設定します。メンバ :cpp:member:`spi_transaction_t::flags` にフラグ :c:macro:`SPI_TRANS_VARIABLE_CMD` と :c:macro:`SPI_TRANS_VARIABLE_ADDR` が設定されていない場合、ドライバーはデバイスの初期化時に、これらのフェーズの長さを自動的に既定値へ設定します。

コマンドフェーズとアドレスフェーズの長さを可変にする必要がある場合は、構造体 :cpp:type:`spi_transaction_ext_t` を宣言し、メンバ :cpp:member:`spi_transaction_ext_t::base` にフラグ :c:macro:`SPI_TRANS_VARIABLE_CMD` と :c:macro:`SPI_TRANS_VARIABLE_ADDR` の一方または両方を設定し、``base`` の残りの項目は通常どおり設定します。すると各フェーズの長さは、構造体 :cpp:type:`spi_transaction_ext_t` に設定した :cpp:member:`spi_transaction_ext_t::command_bits` と :cpp:member:`spi_transaction_ext_t::address_bits` に等しくなります。

コマンドフェーズとアドレスフェーズで、データフェーズと同じ本数のラインを使う必要がある場合は、構造体 :cpp:type:`spi_transaction_t` のメンバ ``flags`` に ``SPI_TRANS_MULTILINE_CMD`` と ``SPI_TRANS_MULTILINE_ADDR`` の一方または両方を設定します。:ref:`transaction-line-mode` も参照してください。


書き込みフェーズと読み出しフェーズ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

通常、デバイスとのあいだで転送するデータは、メンバ :cpp:member:`spi_transaction_t::rx_buffer` と :cpp:member:`spi_transaction_t::tx_buffer` が指すメモリ領域から読み出されるか、そこへ書き込まれます。転送で DMA を有効にする場合、バッファは次の条件を満たす必要があります。

  1. DMA に対応した内部メモリ（``MALLOC_CAP_DMA``）に割り当てます。英語版の `DMA 対応メモリ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/mem_alloc.html#dma-capable-memory>`_ を参照してください。
  2. 32 ビットアライメントにします（32 ビット境界から始まり、長さが 4 バイトの倍数）。

これらの要件を満たさない場合、一時バッファの割り当てとコピーのため、トランザクションの効率が下がります。

.. note::

    DMA を有効にすると、GP-SPI での 1 回のトランザクションの最大長は、現在 32 KB に制限されません。最大長は :cpp:member:`spi_bus_config_t::max_transfer_sz` で設定します。32 KB を超える転送では、ドライバーがアライメント要件に従って転送を分割し、セグメントのあいだ CS をアクティブに保ちます。SPI クロックは約 3-30 µs のあいだ短く停止します。``spi_device_polling_xxx`` インターフェースは、依然として長い転送に対応していません。

データ線を 2 本以上使って転送する場合は、構造体 :cpp:type:`spi_device_interface_config_t` のメンバ ``flags`` に ``SPI_DEVICE_HALFDUPLEX`` フラグを設定してください。構造体 :cpp:type:`spi_transaction_t` のメンバ ``flags`` は、:ref:`transaction-line-mode` の説明どおりに設定します。

.. only:: esp32

    .. note::

        DMA を使うとき、読み出しフェーズと書き込みフェーズの両方を含む半二重トランザクションには対応していません。詳細と回避策は :ref:`spi_known_issues` を参照してください。

.. only:: not SOC_SPI_HD_BOTH_INOUT_SUPPORTED

    .. note::

        読み出しフェーズと書き込みフェーズの両方を含む半二重トランザクションには対応していません。全二重モードを使ってください。

.. _bus_acquiring:

バスの取得
^^^^^^^^^^

SPI トランザクションを排他的かつ連続して送り、かかる時間をできるだけ短くしたいことがあります。このためにバスの取得を使えます。バスが解放されるまで、ほかのデバイスへのトランザクション（ポーリングと割り込みの両方）を保留します。バスを取得および解放するには、:cpp:func:`spi_device_acquire_bus` と :cpp:func:`spi_device_release_bus` を使います。

.. only:: SOC_SPI_SUPPORT_SLEEP_RETENTION

    スリープ時のコンテキスト保持
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} は、**ライトスリープ** に入る前に SPI レジスタのコンテキストを保持し、ウェイクアップ後に復元できます。そのため、ライトスリープのあとで SPI ドライバーを初期化し直す必要はありません。

    この機能は、フラグ :c:macro:`SPICOMMON_BUSFLAG_SLP_ALLOW_PD` を設定すると有効になります。ライトスリープ中に SPI の電源を落とせるようになり、同時にレジスタコンテキストが保存されます。メモリを余分に使う代わりに、消費電力をさらに減らせます。

ドライバーの使い方
------------------

.. todo::

   ドライバーの使い方を、利用者の一般的な体験に沿った小節へ整理します。たとえば次のとおりです。

   設定

   設定 API、設定のさまざまな選択肢（たとえば割り込みとポーリングのどちらで設定するか）、任意の設定について、ここに説明を追加します。

   トランザクション

   通常のトランザクション（データが 32 ビットより大きい場合）の実行方法を説明します。ビッグエンディアンとリトルエンディアンの切り替え方を説明します。

   - 32 ビット未満を転送するときの最適化について、さらに下の小節を追加します
   - 同じデバイスへ混在したトランザクションを送る方法について、さらに下の小節を追加します


- :cpp:func:`spi_bus_initialize` を呼んで SPI バスを初期化します。構造体 :cpp:type:`spi_bus_config_t` に正しい I/O ピンを設定してください。不要な信号は ``-1`` に設定します。

- :cpp:func:`spi_bus_add_device` を呼び、バスに接続されたデバイスをドライバーへ登録します。デバイスが必要とするタイミング要件は、パラメータ ``dev_config`` で設定してください。この時点で、デバイスのハンドルが得られます。デバイスへトランザクションを送るときに、このハンドルを使います。

- デバイスと通信するには、必要なトランザクションパラメータを 1 つ以上の :cpp:type:`spi_transaction_t` 構造体へ入れます。そのあと、ポーリングトランザクションまたは割り込みトランザクションで構造体を送ります。

    - :ref:`割り込み <interrupt_transactions>`
        :cpp:func:`spi_device_queue_trans` を呼んですべてのトランザクションをキューに入れ、あとから :cpp:func:`spi_device_get_trans_result` で結果を問い合わせるか、:cpp:func:`spi_device_transmit` へ渡してすべての要求を同期的に処理します。

    - :ref:`ポーリング <polling_transactions>`
        :cpp:func:`spi_device_polling_transmit` を呼んでポーリングトランザクションを送ります。あいだに何か挟みたい場合は、:cpp:func:`spi_device_polling_start` と :cpp:func:`spi_device_polling_end` を使ってトランザクションを送ります。

- （任意）デバイスとトランザクションを連続して行うには、トランザクションを送る前に :cpp:func:`spi_device_acquire_bus` を呼び、送り終えたあとに :cpp:func:`spi_device_release_bus` を呼びます。

- （任意）特定のデバイスをバスから外すには、デバイスのハンドルを引数にして :cpp:func:`spi_bus_remove_device` を呼びます。

- （任意）バスからドライバーを外すには、デバイスが 1 つも接続されていないことを確認し、:cpp:func:`spi_bus_free` を呼びます。

SPI マスタードライバーのサンプルコードは、ESP-IDF のサンプル :example:`peripherals/spi_master` ディレクトリにあります。

.. only:: SOC_PSRAM_DMA_CAPABLE

    PSRAM 上のデータを使うトランザクション
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} の GPSPI マスターは、DMA で PSRAM と直接データを転送できます。内部メモリへの余分なコピーが不要になり、メモリを節約できます。トランザクションに :c:macro:`SPI_TRANS_DMA_USE_PSRAM` フラグを追加します。

    この機能は MSPI バスと帯域（バス周波数 × バスのビット幅）を共有します。そのため GPSPI の転送帯域は PSRAM の帯域より小さくしてください。**そうしないと、転送データが失われることがあります。** トランザクション完了後の戻り値、または :c:macro:`SPI_TRANS_DMA_RX_FAIL` と :c:macro:`SPI_TRANS_DMA_TX_FAIL` フラグを確認すると、転送中にエラーが起きたかを調べられます。トランザクションが :c:macro:`ESP_ERR_INVALID_STATE` エラーを返した場合、そのトランザクションは失敗しています。

    .. note::

        暗号化が有効なとき、PSRAM バッファ転送のアライメント要件はより厳しく、通常は 16 バイトアライメントだけに対応します。アライメントされていない転送では、:c:macro:`ESP_ERR_INVALID_ARG` エラーが返ります。内部メモリへ切り替えるか、:c:macro:`SPI_TRANS_DMA_USE_PSRAM` フラグを外してください。

32 ビット以下のデータを使うトランザクション
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

トランザクションのデータサイズが 32 ビット以下のとき、データ用のバッファを割り当てるのは最適ではありません。データはトランザクション構造体へ直接格納できます。送信データでは、:cpp:member:`spi_transaction_t::tx_data` メンバを使い、送信に :c:macro:`SPI_TRANS_USE_TXDATA` フラグを設定します。受信データでは、:cpp:member:`spi_transaction_t::rx_data` を使い、:c:macro:`SPI_TRANS_USE_RXDATA` を設定します。どちらの場合も、:cpp:member:`spi_transaction_t::tx_buffer` と :cpp:member:`spi_transaction_t::rx_buffer` には触れないでください。これらは :cpp:member:`spi_transaction_t::tx_data` および :cpp:member:`spi_transaction_t::rx_data` と同じメモリ位置を使います。


``uint8_t`` 以外の整数を使うトランザクション
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

SPI ホストは、メモリへのデータの読み書きを 1 バイトずつ行います。既定では、データは最上位ビット（MSB）から送られます。最下位ビット（LSB）から送ることはまれです。8 ビット未満の値を送る必要がある場合は、MSB を先にする形でビットをメモリへ書き込んでください。

たとえば ``0b00010`` を送る必要がある場合は、``uint8_t`` 変数へ書き込み、読み出しの長さを 5 ビットに設定します。デバイスは、追加の 3 ビットの「ランダムな」ビットを含めて、依然として 8 ビットを受信します。そのため、読み出しは正しく行う必要があります。

すべてのチップが、任意のビット長のデータ転送に対応しているわけではありません。対応していないビット長を送受信すると、:c:macro:`ESP_ERR_NOT_SUPPORTED` エラーが返ります。対応している長さは次の表のとおりです（**YES** は任意のビット長に対応し、**NO** はバイト（8 ビット）だけです）。

+------+--------+-------+----------+--------------------+---------------------+
|               | ESP32 | ESP32-S2 | ESP32-S3/C2/C3/C6  | ESP32-H2/P4/C5/C61  |
+======+========+=======+==========+====================+=====================+
| TX   | DMA    | YES   | YES      | (bit_len % 8) != 1 | YES                 |
+      +--------+-------+----------+--------------------+---------------------+
|      | NO DMA | YES   | YES      | (bit_len % 8) != 1 | YES                 |
+------+--------+-------+----------+--------------------+---------------------+
| RX   | DMA    | NO    | NO       | YES                | YES                 |
+      +--------+-------+----------+--------------------+---------------------+
|      | NO DMA | YES   | NO       | YES                | YES                 |
+------+--------+-------+----------+--------------------+---------------------+

対応していないビット長をどうしても使う必要がある場合は、次の代替手段を使えます。

1. :cpp:member:`spi_transaction_t::cmd` と :cpp:member:`spi_transaction_t::addr`、およびデータフェーズを組み合わせて使います。欠点は、コマンドフェーズとアドレスフェーズではスレーブデバイスからデータを受信しないことです。
2. 対応している長さの転送を 2 回組み合わせます。たとえば ``2+7`` で ``9 bit`` の転送を実現し、そのあいだ CS 線を有効に保ちます。欠点は、2 回の転送のあいだに最小の時間間隔があること（:ref:`transaction_time_cost` を参照）、および全体の転送速度が下がることです。

さらに、{IDF_TARGET_NAME} はリトルエンディアンのチップです。``uint16_t`` と ``uint32_t`` の変数は、最下位バイトが最も小さいアドレスに格納されます。したがって ``uint16_t`` がメモリに格納されている場合、ビット [7:0] が先に送られ、そのあとビット [15:8] が送られます。

転送するデータのサイズが ``uint8_t`` の配列と異なる場合は、次のマクロを使うと、SPI ドライバーが直接送れる形式へデータを変換できます。

- 送信するデータには :c:macro:`SPI_SWAP_DATA_TX`
- 受信したデータには :c:macro:`SPI_SWAP_DATA_RX`


.. _mixed_transactions:

同じデバイスへ混在したトランザクションを送るときの注意
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

コードの複雑さを減らすため、1 つのデバイスへは 1 種類のトランザクション（割り込みまたはポーリング）だけを送ってください。それでも、割り込みトランザクションとポーリングトランザクションを交互に送ることはできます。その方法を次に説明します。

ポーリングトランザクションは、ポーリングトランザクションと割り込みトランザクションがすべて終わってから開始してください。

終わっていないポーリングトランザクションは、ほかのトランザクションをブロックします。ほかのトランザクションを許可する、またはほかのデバイスがバスを使えるようにするには、:cpp:func:`spi_device_polling_start` のあとで :cpp:func:`spi_device_polling_end` を呼び忘れないでください。ポーリングトランザクションのあいだにほかのタスクへ切り替える必要がなければ、:cpp:func:`spi_device_polling_transmit` でトランザクションを開始できます。この場合は自動的に終了します。

実行中のポーリングトランザクションは、割り込みトランザクションを受け入れるための ISR の動作によって妨げられます。:cpp:func:`spi_device_polling_start` を呼ぶ前に、ISR へ送った割り込みトランザクションがすべて終わっていることを必ず確認してください。確認するには、すべてのトランザクションが返るまで :cpp:func:`spi_device_get_trans_result` を呼び続けます。

関数の呼び出し順をより確実に制御するには、混在したトランザクションを同じデバイスへ送る処理を、1 つのタスクの中だけで行ってください。

.. only:: esp32

    .. _spi_master_on_spi1_bus:

    SPI1 バスで SPI マスタードライバーを使うときの注意
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    .. note::

        英語版の `SPI バスロック <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_features.html#spi-bus-lock>`_ 機能により、SPI1 バスで SPI マスタードライバーを使うことは可能です。ただし依然として扱いが難しく、特別な対処がたくさん必要です。上級者向けの機能です。

    SPI1 バスで SPI マスタードライバーを使うには、2 つの問題に注意する必要があります。

    1. ドライバーが SPI1 バスを操作しているあいだ、コードとデータは内部メモリに置いてください。

       SPI1 バスは、デバイスと、フラッシュ内のデータ（コード）および PSRAM のキャッシュとで共有されます。ほかのドライバーが SPI1 バスを操作しているあいだ、キャッシュは無効にする必要があります。そのため、ドライバーが次の方法で SPI1 バスを取得しているあいだは、フラッシュ内のデータ（コード）と PSRAM をフェッチできません。

       - :cpp:func:`spi_device_acquire_bus` と :cpp:func:`spi_device_release_bus` のあいだの、明示的なバスの取得。
       - :cpp:func:`spi_device_polling_start` と :cpp:func:`spi_device_polling_end` のあいだ（または :cpp:func:`spi_device_polling_transmit` の内部）の、暗黙的なバスの取得。

       上の期間中は、ほかのすべてのタスクと、ほとんどの ISR が無効になります（英語版の `IRAM セーフな割り込みハンドラー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/spi_flash_concurrency.html#iram-safe-interrupt-handlers>`_ を参照）。現在のタスクが使うアプリケーションのコードとデータは、内部メモリ（DRAM または IRAM）に置くか、既に ROM にあるものにしてください。外部メモリ（フラッシュ上のコード、フラッシュ内の const データ、PSRAM 内の静的データやヒープデータ）へアクセスすると、``Cache disabled but cached memory region accessed`` 例外が発生します。IRAM、DRAM、フラッシュキャッシュの違いについては、英語版の `アプリケーションのメモリレイアウト <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/memory-types.html#memory-layout>`_ を参照してください。

       関数を IRAM に置くには、次のいずれかを行います。

       1. 関数に ``IRAM_ATTR`` （ ``esp_attr.h`` をインクルード）を付けます。たとえば次のとおりです。

              IRAM_ATTR void foo(void) { }

          関数がインライン化されると、呼び出し元のセクションに従い、属性は効きません。これを避けるには ``NOLINE_ATTR`` が必要になることがあります。コンパイラがコードの一部を const データのルックアップテーブルへ変換することもあります。そのため ``noflash_text`` は安全ではありません。

       2. ``linker.lf`` で ``noflash`` 配置を使います。詳細は英語版の `リンカスクリプト生成 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/linker-script-generation.html>`_ を参照してください。コンパイラがコードの一部を const データのルックアップテーブルへ変換することもあります。そのため ``noflash_text`` は安全ではありません。

       最適化レベルは、インライン化や、コードの一部を const データのルックアップテーブルへ変換するといった、コンパイラの動作に影響することがあります。注意してください。

       データを DRAM に置くには、次のいずれかを行います。

       1. データの定義に ``DRAM_ATTR`` （ ``esp_attr.h`` をインクルード）を付けます。たとえば次のとおりです。

              DRAM_ATTR int g_foo = 3;

       2. linker.lf で ``noflash`` 配置を使います。詳細は英語版の `リンカスクリプト生成 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/linker-script-generation.html>`_ を参照してください。

    サンプル :example:`peripherals/spi_master/hd_eeprom` も参照してください。


GPIO マトリクスと IO_MUX
^^^^^^^^^^^^^^^^^^^^^^^^

.. note::

    :c:macro:`SPICOMMON_BUSFLAG_DATA_OUT_INV` を有効にすると、専用の IO_MUX ピンを選んでいる場合でも、設定した SPI バス信号はすべて GPIO マトリクスを経由します。GPIO マトリクスと IO_MUX では、ターゲットによってタイミングと周波数の差があるため、SPI クロック周波数を選ぶときは、以下の制限を考慮してください。

.. only:: esp32

    ESP32 のペリフェラル信号の多くは、専用の IO_MUX ピンへ直接接続されています。ただし、より間接的な GPIO マトリクスを使うと、信号をほかの空いているピンへも配線できます。少なくとも 1 つの信号が GPIO マトリクスを経由すると、すべての信号が GPIO マトリクスを経由します。

    GPIO マトリクスを使うと配線の自由度は増しますが、次の欠点もあります。

    - MISO 信号の入力遅延が増え、MISO のセットアップ時間の違反が起きやすくなります。SPI を高速で動作させる必要がある場合は、専用の IO_MUX ピンを使ってください。
    - 信号のクロック周波数は 40 MHz までになります。IO_MUX ピンを使う場合は 80 MHz までです。

    .. note::

        MISO の入力遅延が最大クロック周波数に与える影響の詳細は、:ref:`timing_considerations` を参照してください。

    SPI バスの IO_MUX ピンを次に示します。

    .. list-table::
       :widths: 40 20 20
       :header-rows: 1

       * - ピン名
         - SPI 2（GPIO 番号）
         - SPI 3（GPIO 番号）
       * - CS0 [1]_
         - 15
         - 5
       * - SCLK
         - 14
         - 18
       * - MISO
         - 12
         - 19
       * - MOSI
         - 13
         - 23
       * - QUADWP
         - 2
         - 22
       * - QUADHD
         - 4
         - 21

.. only:: not esp32

    {IDF_TARGET_SPI2_IOMUX_PIN_CS:default="N/A",   esp32s2="10", esp32s3="10", esp32c2="10", esp32c3="10", esp32c6="16", esp32h2="1", esp32p4="7" , esp32c5="10", esp32c61="8", esp32h21="12", esp32h4="20"}
    {IDF_TARGET_SPI2_IOMUX_PIN_CLK:default="N/A",  esp32s2="12", esp32s3="12", esp32c2="6",  esp32c3="6",  esp32c6="6",  esp32h2="4", esp32p4="9" , esp32c5="6",  esp32c61="6", esp32h21="2",  esp32h4="16"}
    {IDF_TARGET_SPI2_IOMUX_PIN_MOSI:default="N/A", esp32s2="11"  esp32s3="11", esp32c2="7"   esp32c3="7",  esp32c6="7",  esp32h2="5", esp32p4="8" , esp32c5="7",  esp32c61="7", esp32h21="3",  esp32h4="17"}
    {IDF_TARGET_SPI2_IOMUX_PIN_MISO:default="N/A", esp32s2="13"  esp32s3="13", esp32c2="2"   esp32c3="2",  esp32c6="2",  esp32h2="0", esp32p4="10", esp32c5="2",  esp32c61="2", esp32h21="4",  esp32h4="15"}
    {IDF_TARGET_SPI2_IOMUX_PIN_HD:default="N/A",   esp32s2="9"   esp32s3="9",  esp32c2="4"   esp32c3="4",  esp32c6="4",  esp32h2="3", esp32p4="6" , esp32c5="4",  esp32c61="3", esp32h21="1",  esp32h4="19"}
    {IDF_TARGET_SPI2_IOMUX_PIN_WP:default="N/A",   esp32s2="14"  esp32s3="14", esp32c2="5"   esp32c3="5",  esp32c6="5",  esp32h2="2", esp32p4="11", esp32c5="5",  esp32c61="4", esp32h21="0",  esp32h4="18"}

    チップのペリフェラル信号の多くは、専用の IO_MUX ピンへ直接接続されています。ただし、より間接的な GPIO マトリクスを使うと、信号をほかの空いているピンへも配線できます。少なくとも 1 つの信号が GPIO マトリクスを経由すると、すべての信号が GPIO マトリクスを経由します。

    SPI ホストを 40 MHz 以下に設定した場合、GPIO マトリクス経由で SPI ピンを配線しても、IO_MUX 経由で配線した場合と同じように動作します。

    SPI バスの IO_MUX ピンを次に示します。

    .. list-table::
       :widths: 40 30
       :header-rows: 1

       * - ピン名
         - GPIO 番号（SPI2）
       * - CS0 [1]_
         - {IDF_TARGET_SPI2_IOMUX_PIN_CS}
       * - SCLK
         - {IDF_TARGET_SPI2_IOMUX_PIN_CLK}
       * - MISO
         - {IDF_TARGET_SPI2_IOMUX_PIN_MISO}
       * - MOSI
         - {IDF_TARGET_SPI2_IOMUX_PIN_MOSI}
       * - QUADWP
         - {IDF_TARGET_SPI2_IOMUX_PIN_WP}
       * - QUADHD
         - {IDF_TARGET_SPI2_IOMUX_PIN_HD}

.. [1] バスに接続された最初のデバイスだけが、CS0 ピンを使えます。

.. _speed_considerations:

転送速度に関する考慮事項
------------------------

転送速度を制限する要因は 3 つあります。

- トランザクション間隔
- SPI クロック周波数
- コールバックを含む SPI 関数のキャッシュミス

大きなトランザクションの転送速度を主に決めるパラメータは、クロック周波数です。小さなトランザクションを多数行う場合、転送速度は主にトランザクション間隔の長さで決まります。

.. _transaction_time_cost:

トランザクションの所要時間
^^^^^^^^^^^^^^^^^^^^^^^^^^

{IDF_TARGET_MAX_TRANS_TIME_INTR_DMA:default="N/A", esp32="28", esp32s2="23", esp32c3="28", esp32s3="26", esp32c2="42", esp32c6="34", esp32h2="58", esp32p4="44", esp32c5="24", esp32c61="32", esp32h21="60", esp32h4="70"}
{IDF_TARGET_MAX_TRANS_TIME_POLL_DMA:default="N/A", esp32="10", esp32s2="9",  esp32c3="10", esp32s3="11", esp32c2="17", esp32c6="17", esp32h2="28", esp32p4="27", esp32c5="15", esp32c61="17", esp32h21="32", esp32h4="35"}
{IDF_TARGET_MAX_TRANS_TIME_INTR_CPU:default="N/A", esp32="25", esp32s2="22", esp32c3="27", esp32s3="24", esp32c2="40", esp32c6="32", esp32h2="54", esp32p4="26", esp32c5="22", esp32c61="29", esp32h21="55", esp32h4="60"}
{IDF_TARGET_MAX_TRANS_TIME_POLL_CPU:default="N/A", esp32="8",  esp32s2="8",  esp32c3="9",  esp32s3="9",  esp32c2="15", esp32c6="15", esp32h2="24", esp32p4="12", esp32c5="12", esp32c61="14", esp32h21="26", esp32h4="25"}

トランザクションの所要時間には、SPI ペリフェラルのレジスタ設定、FIFO へのデータのコピーまたは DMA リンクのセットアップ、および SPI トランザクションそのものの時間が含まれます。

割り込みトランザクションでは、FreeRTOS のキューのコストと、タスクと ISR の切り替えに必要な時間をまかなうため、追加のオーバーヘッドが加わります。

**割り込みトランザクション** では、トランザクションの進行中に CPU をほかのタスクへ切り替えられます。CPU 時間は節約できますが、トランザクションの所要時間は増えます。:ref:`interrupt_transactions` を参照してください。**ポーリングトランザクション** では、タスクはブロックされず、トランザクションの進行中にポーリングできます。詳細は :ref:`polling_transactions` を参照してください。

DMA を有効にすると、リンクリストのセットアップにトランザクションあたり約 2 µs かかります。マスターがデータを転送するとき、リンクリストからデータを自動的に読み出します。DMA が無効な場合、CPU が FIFO から 1 バイトずつ自分で読み書きする必要があります。通常これは 2 µs より速いですが、トランザクション長は書き込みと読み出しのどちらも 64 バイトに制限されます。

1 バイトのデータを転送するときの、典型的なトランザクション時間は次のとおりです。

- DMA 経由の割り込みトランザクション: {IDF_TARGET_MAX_TRANS_TIME_INTR_DMA} µs。
- CPU 経由の割り込みトランザクション: {IDF_TARGET_MAX_TRANS_TIME_INTR_CPU} µs。
- DMA 経由のポーリングトランザクション: {IDF_TARGET_MAX_TRANS_TIME_POLL_DMA} µs。
- CPU 経由のポーリングトランザクション: {IDF_TARGET_MAX_TRANS_TIME_POLL_CPU} µs。

これらのデータは、``CONFIG_SPI_MASTER_ISR_IN_IRAM`` を有効にして測定しています。SPI トランザクション関連のコードは内部メモリに置かれます。このオプションを無効にすると（たとえば内部メモリの最適化のため）、トランザクション時間に影響することがあります。

SPI クロック周波数
^^^^^^^^^^^^^^^^^^

GPSPI ペリフェラルのクロック源は、:cpp:member:`spi_device_interface_config_t::clock_source` を設定して選べます。対応しているクロック源は :cpp:type:`spi_clock_source_t` を参照してください。

既定では、ドライバーはクロック源を ``SPI_CLK_SRC_DEFAULT`` に設定します。これは通常、GPSPI が対応するクロック源のうち最高の周波数を表します。値はチップによって異なります。

デバイスの実際のクロック周波数は、設定した数値と正確には一致しないことがあります。ドライバーが、選択したクロック源の周波数を超えない範囲で、ハードウェアが実現できる最も近い値へ計算し直します。ドライバーが計算した実際の周波数は、:cpp:func:`spi_device_get_actual_freq` を呼んで確認できます。

転送中にデバイスのクロック周波数を変えるには、:cpp:member:`spi_transaction_t::override_freq_hz` を設定します。この操作は、そのデバイスの今回以降の転送に新しいクロック周波数を使います。期待するクロック周波数を実現できない場合、ドライバーは警告を出力し、以前のクロック周波数のまま転送を続けます。

書き込みフェーズまたは読み出しフェーズの理論上の最大転送速度は、次の表から計算できます。

.. only:: not SOC_SPI_SUPPORT_OCT

    .. list-table::
       :widths: 40 30
       :header-rows: 1

       * - 書き込み/読み出しフェーズのライン幅
         - 速度（Bps）
       * - 1 ライン
         - *SPI 周波数 / 8*
       * - 2 ライン
         - *SPI 周波数 / 4*
       * - 4 ライン
         - *SPI 周波数 / 2*

.. only:: SOC_SPI_SUPPORT_OCT

    .. list-table::
       :widths: 40 30
       :header-rows: 1

       * - 書き込み/読み出しフェーズのライン幅
         - 速度（Bps）
       * - 1 ライン
         - *SPI 周波数 / 8*
       * - 2 ライン
         - *SPI 周波数 / 4*
       * - 4 ライン
         - *SPI 周波数 / 2*
       * - 8 ライン
         - *SPI 周波数*

ほかのフェーズ（コマンド、アドレス、ダミー）の転送速度も、同様に計算できます。

.. only:: esp32

    クロック周波数が高すぎると、一部の機能の使用が制限されることがあります。:ref:`timing_considerations` を参照してください。

キャッシュミス
^^^^^^^^^^^^^^

既定の設定では、ISR だけが IRAM に置かれます。ドライバー本体やコールバックを含む、ほかの SPI 関連関数は、キャッシュミスが起き、コードがフラッシュから読み出されるまで待つことがあります。SPI ドライバー全体を IRAM に置くには、``CONFIG_SPI_MASTER_IN_IRAM`` を選んでください。キャッシュミスを防ぐには、コールバック全体と、そこから呼ばれる関数も IRAM に置いてください。

.. note::

    SPI ドライバーの実装は FreeRTOS の API に基づいています。``CONFIG_SPI_MASTER_IN_IRAM`` を使うには、``CONFIG_FREERTOS_IN_IRAM`` を有効にしてください。

割り込みトランザクションでは、1 回のトランザクションで n バイトを転送するときの全体のコストは **20+8n/Fspi[MHz]** [µs] です。したがって転送速度は **n/(20+8n/Fspi)** です。クロック速度 8 MHz での転送速度の例を、次の表に示します。

.. list-table::
   :widths: 30 45 40 30 30
   :header-rows: 1

   * - 周波数（MHz）
     - トランザクション間隔（µs）
     - トランザクション長（バイト）
     - 合計時間（µs）
     - 合計速度（KBps）
   * - 8
     - 25
     - 1
     - 26
     - 38.5
   * - 8
     - 25
     - 8
     - 33
     - 242.4
   * - 8
     - 25
     - 16
     - 41
     - 490.2
   * - 8
     - 25
     - 64
     - 89
     - 719.1
   * - 8
     - 25
     - 128
     - 153
     - 836.6

トランザクション長が短いと、トランザクション間隔のコストが大きくなります。可能であれば、短いトランザクションをいくつか 1 つにまとめると、転送速度を上げられます。

既定では、フラッシュ操作のあいだ ISR は無効になります。フラッシュ操作中もトランザクションを送り続けるには、``CONFIG_SPI_MASTER_ISR_IN_IRAM`` を有効にし、メンバ :cpp:member:`spi_bus_config_t::intr_flags` に :c:macro:`ESP_INTR_FLAG_IRAM` を設定します。この場合、フラッシュ操作を始める前にキューへ入っていたトランザクションは、すべて ISR によって並行して処理されます。各デバイスのコールバックと、その ``callee`` 関数も IRAM に置いてください。置かないと、キャッシュミスでコールバックがクラッシュします。詳細は、英語版の `IRAM セーフな割り込みハンドラー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/spi_flash_concurrency.html#iram-safe-interrupt-handlers>`_ を参照してください。

.. only:: esp32h2

    タイミングの調整
    ----------------

    .. only:: esp32h2

        この機能に対応しているのは、チップリビジョン v1.2 以降だけです。

    異なるスレーブデバイスのタイミング要件に合わせ、信号の安定性を高めるため、GP-SPI コントローラはデータを受信するとき、サンプルフェーズ 0 とサンプルフェーズ 1 の 2 つのサンプリングモードに対応しています。:cpp:member:`spi_device_interface_config_t::sample_point` で設定できます。

    サンプルフェーズ 0（SPI モード 0）:

    .. wavedrom:: /../_static/diagrams/spi/spi_mode0_delay.json

    サンプルフェーズ 1（SPI モード 0）:

    .. wavedrom:: /../_static/diagrams/spi/spi_mode0_std.json

    既定では、ドライバーはサンプルフェーズ 0 を使います。スレーブデバイスが標準の SPI タイミング仕様に従っている場合、サンプルフェーズ 0 の方が、高いクロック周波数でデータをより安定して受信できます。

.. only:: esp32

    .. _timing_considerations:

    タイミングに関する考慮事項
    --------------------------

    下の図のように、SCLK のローンチエッジのあと、内部レジスタが信号をラッチするまでのあいだに、MISO 線には遅延があります。その結果、MISO ピンのセットアップ時間が、SPI クロック速度の制限要因になります。遅延が長すぎるとセットアップスラックが 0 未満になります。これはセットアップ時間の要件を満たさず、読み出しが誤る可能性があることを意味します。

    .. image:: /../_static/spi_miso.png
        :scale: 40 %
        :align: center

    .. wavedrom:: /../_static/diagrams/spi/miso_timing_waveform.json

    許容される最大周波数は、次に依存します。

    - :cpp:member:`spi_device_interface_config_t::input_delay_ns`。SCLK 上でクロック周期が始まったあと、MISO バス上でデータが有効である最大時間です
    - IO_MUX ピンと GPIO マトリクスのどちらを使うか

    GPIO マトリクスを使うと、許容される最大周波数は、既存の **入力遅延** と比べて約 33〜77% まで下がります。より高い周波数を保つには、IO_MUX ピンを使うか、**ダミービットの回避策** を使う必要があります。マスターの読み出しの最大周波数は、関数 :cpp:func:`spi_get_freq_limit` で得られます。

    .. _dummy_bit_workaround:

    **ダミービットの回避策**: ホストがデータを読み出さないダミークロックを、読み出しフェーズが始まる前に挿入できます。デバイスはダミークロックをそのまま見てデータを送り出しますが、ホストは読み出しフェーズになるまで読み出しません。これにより、ホストが必要とする MISO のセットアップ時間の不足を補い、ホストはより高い周波数で読み出せるようになります。

    理想的な場合、デバイスが十分に速く、入力遅延が APB クロック周期の 12.5 ns より短いとき、条件ごとにホストが読み出せる（または読み書きできる）最大周波数は次のとおりです。

    .. list-table::
       :widths: 30 45 40 30
       :header-rows: 1

       * - 周波数の上限（MHz）
         - 周波数の上限（MHz）
         - ドライバーが使うダミービット
         - コメント
       * - GPIO マトリクス
         - IO_MUX ピン
         -
         -
       * - 26.6
         - 80
         - なし
         -
       * - 40
         - --
         - あり
         - 半二重。DMA は使えません

    ホストがデータの書き込みだけを行う場合は、メンバ :cpp:member:`spi_device_interface_config_t::flags` のビット ``SPI_DEVICE_NO_DUMMY`` を設定すると、**ダミービットの回避策** と周波数の検査を無効にできます。無効にすると、GPIO マトリクスを使っていても、出力周波数は 80 MHz にできます。

    :cpp:member:`spi_device_interface_config_t::flags`

    構造体 :cpp:type:`spi_device_interface_config_t` の :cpp:member:`spi_device_interface_config_t::input_delay_ns` を 0 にしても、SPI マスタードライバーは動作します。ただし、正確な値を設定すると、次のことに役立ちます。

    - 全二重トランザクションの周波数の上限を計算する
    - 半二重トランザクションで、ダミービットによりタイミングを正しく補正する

    デバイスの仕様にある AC 特性の章の統計を確認するか、オシロスコープまたはロジックアナライザで時間を測定すると、SPI クロックのローンチエッジ後にデータが有効である最大時間を概算できます。

    実際の PCB レイアウトや過大な負荷により、入力遅延が増えることがあります。配線が最適でない場合や、バスに負荷容量がある場合、入力遅延は、デバイスの仕様に書かれた値や、バスがフローティングの状態で測定した値を超える可能性が高くなります。

    典型的な遅延の値を次の表に示します。これらのデータは、スレーブデバイスが別の物理チップ上にあるときに取得したものです。

    .. list-table::
       :widths: 40 20
       :header-rows: 1

       * - デバイス
         - 入力遅延（ns）
       * - 理想的なデバイス
         - 0
       * - IO_MUX を使う ESP32 スレーブ
         - 50
       * - GPIO_MATRIX を使う ESP32 スレーブ
         - 75

    MISO 経路の遅延（有効時間）は、スレーブの **入力遅延** にマスターの **GPIO マトリクスの遅延** を加えたものです。この遅延が、上の全二重転送の周波数の上限を決めます。上限を超えると、全二重転送は、ダミービットを使う半二重トランザクションほどうまく動作しません。周波数の上限は次のとおりです。

        *周波数の上限 [MHz] = 80 / (floor(MISO 遅延 [ns] / 12.5) + 1)*

    下の図は、周波数の上限と入力遅延の関係を示します。マスターが GPIO マトリクスを使う場合は、MISO の遅延に APB クロック周期 2 つ分を加えてください。

    .. image:: /../_static/spi_master_freq_tv.png

    **入力遅延** の時間が異なるデバイスについて、対応する周波数の上限を次の表に示します。

    マスターが IO_MUX の場合（0 ns）:

    .. list-table::
       :widths: 20 40 40
       :header-rows: 1

       * - 入力遅延（ns）
         - MISO 経路の遅延（ns）
         - 周波数の上限（MHz）
       * - 0
         - 0
         - 80
       * - 50
         - 50
         - 16
       * - 75
         - 75
         - 11.43

    マスターが GPIO_MATRIX の場合（25 ns）:

    .. list-table::
       :widths: 20 40 40
       :header-rows: 1

       * - 入力遅延（ns）
         - MISO 経路の遅延（ns）
         - 周波数の上限（MHz）
       * - 0
         - 25
         - 26.67
       * - 50
         - 75
         - 11.43
       * - 75
         - 100
         - 8.89


    .. _spi_known_issues:

    既知の問題
    ----------

    1. 書き込みフェーズと読み出しフェーズの両方を使う半二重トランザクションは、DMA と併用できません。

        このようなトランザクションが必要な場合は、次のいずれかの代替手段を使ってください。

        1. 代わりに全二重トランザクションを使います。
        2. バス初期化関数の最後のパラメータを 0 に設定して、DMA を無効にします。次のとおりです。
            ``ret=spi_bus_initialize(SPI3_HOST, &buscfg, 0);``

        これにより、64 バイトより長いデータの送受信はできなくなります。
        3. コマンドフィールドとアドレスフィールドを使い、書き込みフェーズの代わりにします。

    2. 全二重トランザクションは **ダミービットの回避策** と併用できません。そのため周波数は制限されます。:ref:`ダミービットによる高速化の回避策 <dummy_bit_workaround>` を参照してください。

    3. SPI の読み出しフェーズと書き込みフェーズが両方とも有効なとき（全二重か半二重かは問いません）、:cpp:type:`spi_device_interface_config_t` と :cpp:type:`spi_transaction_ext_t` の ``dummy_bits`` は使えません。

    4. ``cs_ena_pretrans`` は、全二重トランザクションのコマンドフェーズおよびアドレスフェーズと併用できません。

    .. only:: esp32

        5. DMA が有効な場合、RX バッファはワードアライメントされている必要があります（32 ビット境界から始まり、長さが 4 バイトの倍数）。そうでないと、DMA がアライメントされていない部分のデータを上書きすることがあります。


アプリケーション例
------------------

- :example:`peripherals/spi_master/hd_eeprom` は、{IDF_TARGET_NAME} 上で SPI マスターの半二重モードを使い、AT93C46D EEPROM（8 ビットモード）を読み書きする方法を示します。

- :example:`peripherals/spi_master/lcd` は、SPI マスタードライバーを使って LCD にアニメーションを表示する方法を示します。DMA を使うと、描画とフラッシュを並行して行えます。この例は、SPI トランザクションのフック関数を使って D/C 信号のレベルを駆動する方法も示します。


API リファレンス - SPI 共通
---------------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_master.html>`_

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_master.html>`_


API リファレンス - SPI マスター
-------------------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_master.html>`_
