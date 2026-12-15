SD/SDIO/MMC ドライバ
====================

:link_to_translation:`en:[English]`

概要
----

SD/SDIO/MMC ドライバは、SD メモリ、SDIO カード、eMMC チップをサポートします。これはプロトコル層ドライバ （:component_file:`sdmmc/include/sdmmc_cmd.h`） で、次と連携して動作できます。

.. list::
    :SOC_SDMMC_HOST_SUPPORTED: - SDMMC ホストドライバ （:component_file:`esp_driver_sdmmc/legacy/include/driver/sdmmc_host.h`）。詳細は :doc:`SDMMC ホスト API <../peripherals/sdmmc_host>` を参照してください。
    :SOC_GPSPI_SUPPORTED: - SDSPI ホストドライバ （:component_file:`esp_driver_sdspi/include/driver/sdspi_host.h`）。詳細は :doc:`SD SPI ホスト API <../peripherals/sdspi_host>` を参照してください。

プロトコル層とホスト層
^^^^^^^^^^^^^^^^^^^^^^

本ドキュメントで説明する SDMMC プロトコル層は、カード初期化フローや各種データ転送コマンドフローなど、SD プロトコル固有の処理を担当します。プロトコル層は :cpp:class:`sdmmc_host_t` 構造体経由でホストと連携します。この構造体には、ホストの各種関数へのポインタが含まれます。

ホスト層ドライバは、次の機能を実装することでプロトコル層ドライバを支えます。

- スレーブデバイスへのコマンド送信
- データの送受信
- バス上のエラー条件の処理

.. blockdiag:: /../_static/diagrams/sd/sd_arch.diag
    :scale: 100%
    :caption: SD ホスト側コンポーネント構成
    :align: center


アプリケーションの例
--------------------

.. list::

    :SOC_SDMMC_HOST_SUPPORTED: - :example:`storage/sd_card/sdmmc` は、SDMMC インターフェース経由で FatFS ファイルシステムでフォーマットした SD カードを操作する方法を示します。

    :SOC_SDMMC_HOST_SUPPORTED: - :example:`storage/emmc` は、SDMMC インターフェース経由で FatFS ファイルシステムでフォーマットした eMMC チップを操作する方法を示します。

    :SOC_GPSPI_SUPPORTED: - :example:`storage/sd_card/sdspi` は、SPI インターフェース経由で FatFS ファイルシステムでフォーマットした SD カードを操作する方法を示します。

プロトコル層 API
----------------

プロトコル層には :cpp:class:`sdmmc_host_t` 構造体が渡されます。この構造体は SD/MMC ホストドライバを記述し、能力を列挙し、実装ドライバ用の関数ポインタを提供します。プロトコル層は、カード固有情報を :cpp:class:`sdmmc_card_t` 構造体に保存します。SD/MMC ホストドライバへコマンドを送るとき、プロトコル層は :cpp:class:`sdmmc_command_t` 構造体でコマンド、引数、期待される戻り値、転送するデータ （ある場合） を記述します。

API を SD メモリカードで使う
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. list::
    :SOC_SDMMC_HOST_SUPPORTED: - SDMMC ホストを初期化するには、ホストドライバ関数 （例: :cpp:func:`sdmmc_host_init`、:cpp:func:`sdmmc_host_init_slot`） を呼び出します。
    :SOC_GPSPI_SUPPORTED: - SDSPI ホストを初期化するには、ホストドライバ関数 （例: :cpp:func:`sdspi_host_init`、:cpp:func:`sdspi_host_init_slot`） を呼び出します。
    - カードを初期化するには :cpp:func:`sdmmc_card_init` を呼び出し、パラメータ ``host`` （ホストドライバ情報） と ``card`` （関数完了時にカード情報が入る :cpp:class:`sdmmc_card_t` 構造体へのポインタ） を渡します。
    - カードのセクタを読み書きするには、それぞれ :cpp:func:`sdmmc_read_sectors` と :cpp:func:`sdmmc_write_sectors` を使い、パラメータ ``card`` （カード情報構造体へのポインタ） を渡します。
    - カードを使わなくなったら :cpp:func:`sdmmc_card_deinit` を呼び出し、:cpp:func:`sdmmc_card_init` が割り当てたリソースを解放します。
    - 次にホストドライバ関数を呼び出してホストペリフェラルを無効化し、ホストドライバが割り当てたリソースを解放します （SDMMC は ``sdmmc_host_deinit``、SDSPI は ``sdspi_host_deinit``）。アプリケーションが :cpp:class:`sdmmc_card_t` 構造体を割り当てた場合は、カードとホストの終了処理後に解放してください。

:cpp:func:`sdmmc_card_deinit` は、:c:macro:`SDMMC_HOST_FLAG_ALLOC_ALIGNED_BUF` が設定されているときだけ :cpp:member:`sdmmc_host_t::dma_aligned_buffer` を解放します。このフラグを設定せずに事前割り当てバッファをアプリケーションが提供した場合、バッファの所有権はアプリケーションにあり、:cpp:func:`sdmmc_card_deinit` の後にアプリケーションが解放する必要があります。

非整列バッファのパフォーマンス
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`sdmmc_read_sectors` または :cpp:func:`sdmmc_write_sectors` に渡すバッファが DMA 対応でない場合 （例: PSRAM に割り当て）、ドライバは一時的な DMA 対応バッファ経由でデータをコピーします。既定では、シングルブロック転送コマンドを使い 1 ブロックずつ行います。

この状況でスループットを改善するには、:cpp:member:`sdmmc_host_t::unaligned_multi_block_rw_max_chunk_size` フィールドを 1 より大きい値に設定します。これによりマルチブロック転送コマンド （CMD18/CMD25） が有効になり、転送オーバーヘッドを大きく減らせます。トレードオフとしてヒープ使用量が増えます （バッファサイズ = N × ブロックサイズ。N は設定値で、ブロックサイズは通常 512 バイト）。このフィールドが 0 （既定）のとき、ドライバはシングルブロック転送に戻ります （1 と同等）。1 より大きい値は、ブロックサイズの倍数 （例: 2、4、8、16、32） にすると最適なパフォーマンスが得やすいです。

.. note::

    カードまたは構成がマルチブロック読み書きコマンド （CMD18 および CMD25） をサポートしない場合は、この値を 0 または 1 のままにしてください。

別手段として、:cpp:member:`sdmmc_host_t::dma_aligned_buffer` フィールド経由で事前割り当てした DMA 対応バッファを渡せます。転送ごとのヒープ割り当てを避け、ドライバが転送間で同じバッファを再利用できます。バッファは少なくとも 1 セクタ分 （通常 512 バイト） で、できるだけセクタサイズの倍数にしてください。

.. only:: not SOC_SDMMC_HOST_SUPPORTED

    eMMC サポート
    ^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} には SDMMC ホストコントローラがなく、カードとの通信には SPI プロトコルのみ使えます。ただし、eMMC チップは SPI では使えないため、{IDF_TARGET_NAME} で eMMC チップを使うことはできません。

.. only:: SOC_SDMMC_HOST_SUPPORTED

    API を eMMC チップで使う
    ^^^^^^^^^^^^^^^^^^^^^^^^

    プロトコル層の観点では、eMMC メモリチップは SD メモリカードとまったく同様に動作します。eMMC はチップでありカード形状ではありませんが、プロトコルの類似性により SD カード向けの用語を eMMC にも当てはめられます （`sdmmc_card_t`、`sdmmc_card_init`）。eMMC チップは SPI では使えず、SD SPI ホストドライバとは非互換であることに注意してください。

    eMMC メモリを初期化し読み書きするには、前節の SD カード向け手順に従ってください。


    API を SDIO カードで使う
    ^^^^^^^^^^^^^^^^^^^^^^^^

    初期化とプローブ処理は SD メモリカードと同じです。違いは SDIO モードでのデータ転送コマンドだけです。

    :cpp:func:`sdmmc_card_init` で行われるカード初期化とプローブでは、ドライバは IO カードの次のレジスタだけを設定します。

    1. I/O Abort （0x06） レジスタの RES ビットを設定して、カードの IO 部分をリセットします。
    2. ホストとスロット構成で 4 ライン・モードが有効な場合、ドライバは Bus Interface Control （0x07） レジスタの Bus width フィールドを設定しようとします。設定に成功しスレーブが 4 ライン・モードをサポートする場合、ホストも 4 ライン・モードに切り替わります。
    3. ホスト構成でハイスピード・モードが有効な場合、High Speed （0x13） レジスタの SHS ビットを設定します。

    特に、ドライバは （1） I/O Enable および Int Enable レジスタ、（2） I/O ブロックサイズなどのビットは設定しません。アプリケーションは :cpp:func:`sdmmc_io_write_byte` を呼び出して設定できます。

    カード構成とデータ転送には、下表の用途に応じた関数ペアを選んでください。

    .. list-table::
       :widths: 55 25 20
       :header-rows: 1

       * - 操作
         - 読み取り関数
         - 書き込み関数
       * - IO_RW_DIRECT （CMD52） で 1 バイトの読み書き
         - :cpp:func:`sdmmc_io_read_byte`
         - :cpp:func:`sdmmc_io_write_byte`
       * - バイト・モードの IO_RW_EXTENDED （CMD53） で複数バイトの読み書き
         - :cpp:func:`sdmmc_io_read_bytes`
         - :cpp:func:`sdmmc_io_write_bytes`
       * - ブロック・モードの IO_RW_EXTENDED （CMD53） でデータブロックの読み書き
         - :cpp:func:`sdmmc_io_read_blocks`
         - :cpp:func:`sdmmc_io_write_blocks`

    SDIO 割り込みは、アプリケーションが :cpp:func:`sdmmc_io_enable_int` を使って有効にできます。1 ライン・モードで SDIO を使う場合、SDIO 割り込みを使うには D1 ラインも接続する必要があります。

    アプリケーションで SDIO 割り込み発生まで待つ場合は :cpp:func:`sdmmc_io_wait_int` を使います。

    .. only:: SOC_SDMMC_HOST_SUPPORTED and SOC_SDIO_SLAVE_SUPPORTED

        ESP32 SDIO スレーブと通信する場合は、コンポーネント `ESSL <https://components.espressif.com/components/espressif/esp_serial_slave_link>`_ （ESP Serial Slave Link） の利用を検討してください。例は :example:`peripherals/sdio/basic/host` を参照してください。

    コンボ （メモリ + IO） カード
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ドライバは SD コンボカードをサポートしません。コンボカードは IO カードとして扱われます。


スレッドセーフ
^^^^^^^^^^^^^^

多くのアプリケーションでは、プロトコル層を 1 つのタスクだけで使います。このため、プロトコル層は :cpp:class:`sdmmc_card_t` 構造体や SDMMC/SD SPI ホストドライバへアクセスする際にロックを実装しません。そのようなロックは通常、ファイルシステムドライバーなど上位の層で実装されます。


API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/sdmmc.html>`_
