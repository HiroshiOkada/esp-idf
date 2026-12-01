SPI スレーブドライバー
======================

:link_to_translation:`en:[English]`

SPI スレーブドライバーは、{IDF_TARGET_NAME} の汎用 SPI（GP-SPI）ペリフェラルがスレーブとして動作するとき、それを制御するプログラムです。

GP-SPI ペリフェラルのハードウェアの詳細は、**{IDF_TARGET_NAME} テクニカルリファレンスマニュアル** > **SPI Controller** [`PDF <{IDF_TARGET_TRM_EN_URL}#spi>`__] を参照してください。

用語
----

SPI スレーブドライバーに関係する用語を、次の表に示します。

.. list-table::
   :widths: 30 70
   :header-rows: 1

   * - 用語
     - 定義
   * - ホスト
     - {IDF_TARGET_NAME} の外部にある SPI コントローラペリフェラルです。バス上の SPI 転送を開始し、SPI マスターとして動作します。
   * - デバイス
     - SPI スレーブデバイス（汎用 SPI コントローラ）です。各デバイスは MOSI、MISO、SCLK を共有しますが、ホストがそのデバイス個別の CS 線をアサートしているあいだだけ、バス上で有効になります。
   * - バス
     - 1 つのホストに接続されたすべてのデバイスに共通の信号バスです。一般に、バスには次の信号線があります。MISO、MOSI、SCLK、1 本以上の CS 線、および任意で QUADWP と QUADHD です。したがってデバイスは同じ信号線に接続されますが、各デバイスは自分の CS 線を持ちます。デイジーチェーンで接続する場合は、複数のデバイスが 1 本の CS 線を共有することもできます。
   * - MISO
     - マスター入力、スレーブ出力。別名 Q。デバイスからホストへのデータ転送です。
   * - MOSI
     - マスター出力、スレーブ入力。別名 D。ホストからデバイスへのデータ転送です。
   * - SCLK
     - シリアルクロック。ホストが生成する発振信号で、データビットの転送を同期させます。
   * - CS
     - チップセレクト。ホストが、バスに接続された個々のデバイスを選んでデータを送受信できるようにします。
   * - QUADWP
     - ライトプロテクト信号。4 ビット（qio/qout）のトランザクションだけで使います。
   * - QUADHD
     - ホールド信号。4 ビット（qio/qout）のトランザクションだけで使います。
   * - アサート
     - 信号線をアクティブにする動作です。信号線を非アクティブ（アイドル）へ戻す逆の動作を、**デアサート** と呼びます。
   * - トランザクション
     - ホストが CS 線をアサートし、デバイスとのあいだでデータを転送し、CS 線をデアサートする、1 回の処理です。トランザクションはアトミックであり、別のトランザクションに割り込まれることはありません。
   * - ローンチエッジ
     - ソースレジスタが信号をラインへ **出力する** クロックエッジです。
   * - ラッチエッジ
     - デスティネーションレジスタが信号を **取り込む** クロックエッジです。


ドライバーの機能
----------------

{IDF_TARGET_MAX_DATA_BUF:default="64", esp32s2="72"}

SPI スレーブドライバーを使うと、SPI ペリフェラルを全二重のデバイスとして使えます。ドライバーは、長さが最大 {IDF_TARGET_MAX_DATA_BUF} バイトのトランザクションを送受信できます。DMA を使えば、より長いトランザクションも送受信できます。ただし、DMA には :ref:`既知の問題 <spi_dma_known_issues>` がいくつかあります。

SPI スレーブドライバーは、SPI の ISR を特定の CPU コアへ登録できます。複数のタスクが同じ SPI デバイスへ同時にアクセスしようとする場合は、各 SPI ペリフェラルへ同時にアクセスするタスクが 1 つだけになるよう、アプリケーションを組み直すことを推奨します。:cpp:member:`spi_bus_config_t::isr_cpu_id` を使い、SPI の ISR を、その SPI ペリフェラルを扱うタスクと同じコアへ登録して、スレッドセーフを確保してください。

.. only:: SOC_SPI_SUPPORT_SLEEP_RETENTION

    スリープ時のコンテキスト保持
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} は、**ライトスリープ** に入る前に SPI レジスタのコンテキストを保持し、ウェイクアップ後に復元できます。そのため、ライトスリープのあとで SPI ドライバーを初期化し直す必要はありません。

    この機能は、フラグ :c:macro:`SPICOMMON_BUSFLAG_SLP_ALLOW_PD` を設定すると有効になります。ライトスリープ中に SPI の電源を落とせるようになり、同時にレジスタコンテキストが保存されます。メモリを余分に使う代わりに、消費電力をさらに減らせます。

    GPSPI がスレーブとして動作しているとき、トランザクション（TX と RX のどちらも含む）が終わっていない状態では、スリープへ入ることは**できません**。

SPI トランザクション
--------------------

全二重の SPI トランザクションは、ホストが CS 線をアサートし、SCLK 線へクロックパルスを出し始めたときに始まります。クロックパルスのたびに、データビットが MOSI 線でホストからデバイスへシフトされ、同時に MISO 線でデバイスからホストへ戻ります。トランザクションの終わりに、ホストは CS 線をデアサートします。

トランザクションの属性は、スレーブデバイスとして動作する SPI ペリフェラルの設定構造体 :cpp:type:`spi_slave_interface_config_t` と、トランザクション設定構造体 :cpp:type:`spi_slave_transaction_t` で決まります。

すべてのトランザクションがデータの書き込みと読み出しの両方を必要とするわけではないため、:cpp:type:`spi_transaction_t` 構造体を、TX のみ、RX のみ、または TX と RX のトランザクション向けに設定できます。:cpp:member:`spi_slave_transaction_t::rx_buffer` を ``NULL`` にすると、読み出しフェーズはスキップされます。同様に、:cpp:member:`spi_slave_transaction_t::tx_buffer` を ``NULL`` にすると、書き込みフェーズはスキップされます。

.. note::

    デバイスがデータを受信できる状態になる前に、ホストはトランザクションを始めるべきではありません。デバイスの同期には、ハンドシェイク信号用の別の GPIO ピンを使うことを推奨します。詳細は :ref:`transaction_interval` を参照してください。

.. only:: SOC_PSRAM_DMA_CAPABLE

    DMA 転送での PSRAM の使用
    ^^^^^^^^^^^^^^^^^^^^^^^^^

    SPI スレーブドライバーは、DMA 転送に PSRAM を使えます。PSRAM のアドレスを、:cpp:member:`spi_slave_transaction_t::tx_buffer` または :cpp:member:`spi_slave_transaction_t::rx_buffer` として直接渡せます。``rx_buffer`` にはアライメント要件があります。:cpp:func:`heap_caps_malloc` でメモリを割り当てると、アライメント要件は自動的に処理されます。自分で制御できないバッファについては、:c:macro:`SPI_SLAVE_TRANS_DMA_BUFFER_ALIGN_AUTO` フラグを使い、ドライバーが PSRAM 上のバッファを自動的にアライメントするようにもできます。

    この機能は MSPI バスの帯域（バス周波数 × バス幅）を共有します。そのため、ホストからこのデバイスへの転送帯域は PSRAM の帯域より小さくしてください。そうしないと **データが失われることがあり**、``spi_slave_transmit`` 関数は :c:macro:`ESP_ERR_INVALID_STATE` エラーを返します。

    .. note::

        暗号化が有効なとき、PSRAM バッファ転送のアライメント要件はより厳しく、通常は 16 バイトアライメントだけに対応します。アライメントされていない転送では、:c:macro:`ESP_ERR_INVALID_ARG` エラーが返ります。

ドライバーの使い方
------------------

- :cpp:func:`spi_slave_initialize` を呼び、SPI ペリフェラルをデバイスとして初期化します。構造体 ``bus_config`` に正しい I/O ピンを設定してください。使わない信号は ``-1`` に設定します。

.. only:: esp32

    トランザクションが 32 バイトより長くなる見込みなら、パラメータ ``dma_chan`` を ``1`` または ``2`` に設定し、それぞれ DMA チャネル 1 または 2 を使えるようにします。それ以外の場合は ``dma_chan`` を ``0`` に設定します。

.. only:: esp32s2

    トランザクションが 32 バイトより長くなる場合は、パラメータ ``dma_chan`` をホストデバイスの値に設定して DMA チャネルを使えるようにします。それ以外の場合は ``dma_chan`` を ``0`` に設定します。

- トランザクションを始める前に、必要なトランザクションパラメータを 1 つ以上の :cpp:type:`spi_slave_transaction_t` 構造体へ入れます。:cpp:func:`spi_slave_queue_trans` を呼んですべてのトランザクションをキューに入れ、あとから :cpp:func:`spi_slave_get_trans_result` で結果を問い合わせるか、:cpp:func:`spi_slave_transmit` へ 1 件ずつ渡して個別に処理します。あとの 2 つの関数は、ホストがトランザクションを開始して完了し、キューに入ったデータが送受信されるまで、または ``ticks_to_wait`` が期限切れになるまでブロックします。

- （任意）ドライバー機能の有効化と無効化: スレーブドライバーは、初期化したあと :cpp:func:`spi_slave_disable` と :cpp:func:`spi_slave_enable` を呼んで、ドライバーを無効または有効にできます。クロックや電源の設定を変えたり、消費電力を抑えるためにスリープしたりするためです。既定では、初期化後のドライバーの状態は有効です。

- （任意）SPI スレーブドライバーを解放するには、:cpp:func:`spi_slave_free` を呼びます。


転送データとマスター/スレーブの長さの不一致
-------------------------------------------

通常、デバイスとのあいだで転送するデータは、:cpp:member:`spi_slave_transaction_t::rx_buffer` と :cpp:member:`spi_slave_transaction_t::tx_buffer` が指すメモリ領域から読み出されるか、そこへ書き込まれます。SPI ドライバーは、転送に DMA を使うよう設定できます。その場合、これらのバッファは ``pvPortMallocCaps(size, MALLOC_CAP_DMA)`` を使って、DMA に対応したメモリに割り当てる必要があります。

ドライバーがバッファから読み出せる、またはバッファへ書き込めるデータ量は、:cpp:member:`spi_slave_transaction_t::length` によって制限されます。ただし、このメンバは SPI トランザクションの実際の長さを定義しません。トランザクションの長さは、ホストが駆動するクロック線と CS 線で決まります。実際の転送長は、トランザクションが終わったあとでだけ、メンバ :cpp:member:`spi_slave_transaction_t::trans_len` から読み取れます。

転送長がバッファ長より大きい場合、:cpp:member:`spi_slave_transaction_t::length` メンバで指定した先頭のビット数だけが送受信されます。この場合、:cpp:member:`spi_slave_transaction_t::trans_len` には、実際のトランザクション長ではなく :cpp:member:`spi_slave_transaction_t::length` が設定されます。実際のトランザクション長の要件を満たすには、:cpp:member:`spi_slave_transaction_t::length` を、想定される :cpp:member:`spi_slave_transaction_t::trans_len` の最大値より大きい値に設定します。転送長がバッファ長より短い場合は、バッファの長さと同じデータだけが転送されます。

1 つのトランザクションで TX と RX に別々の長さを指定する必要がある場合は、:cpp:member:`spi_slave_transaction_t::tx_length` と :cpp:member:`spi_slave_transaction_t::rx_length` で、それぞれ TX と RX の長さを指定できます。この設定は :cpp:member:`spi_slave_transaction_t::length` と同時には使えません。

GPIO マトリクスと IO_MUX
^^^^^^^^^^^^^^^^^^^^^^^^

.. only:: esp32

    {IDF_TARGET_NAME} のペリフェラル信号の多くは、専用の IO_MUX ピンへ直接接続されています。ただし、より間接的な GPIO マトリクスを使うと、信号をほかの空いているピンへも配線できます。

    少なくとも 1 つの信号が GPIO マトリクスを経由すると、すべての信号が GPIO マトリクスを経由します。すべての SPI 信号が専用の IO_MUX ピンへ配線されるか、まったく接続されないようにドライバーを設定すると、GPIO マトリクスはバイパスされます。

    GPIO マトリクスを使うと配線の自由度は増しますが、MISO 信号の入力遅延も増えます。MISO のセットアップ時間の違反が起きやすくなります。SPI を高速で動作させる必要がある場合は、専用の IO_MUX ピンを使ってください。

    .. note::

        MISO の入力遅延が最大クロック周波数に与える影響の詳細は、英語版の `タイミングに関する考慮事項 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_master.html#timing-considerations>`_ を参照してください。

    SPI バスの IO_MUX ピンを次に示します。

    .. list-table::
       :widths: 40 30 30
       :header-rows: 1

       * - ピン名
         - GPIO 番号（SPI2）
         - GPIO 番号（SPI3）
       * - CS0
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

    {IDF_TARGET_SPI2_IOMUX_PIN_CS:default="N/A",   esp32s2="10", esp32s3="10", esp32c2="10", esp32c3="10", esp32c6="16", esp32h2="1", esp32p4="7" , esp32c5="10", esp32c61="8", esp32h21="12"}
    {IDF_TARGET_SPI2_IOMUX_PIN_CLK:default="N/A",  esp32s2="12", esp32s3="12", esp32c2="6",  esp32c3="6",  esp32c6="6",  esp32h2="4", esp32p4="9" , esp32c5="6",  esp32c61="6", esp32h21="2"}
    {IDF_TARGET_SPI2_IOMUX_PIN_MOSI:default="N/A", esp32s2="11"  esp32s3="11", esp32c2="7"   esp32c3="7",  esp32c6="7",  esp32h2="5", esp32p4="8" , esp32c5="7",  esp32c61="7", esp32h21="3"}
    {IDF_TARGET_SPI2_IOMUX_PIN_MISO:default="N/A", esp32s2="13"  esp32s3="13", esp32c2="2"   esp32c3="2",  esp32c6="2",  esp32h2="0", esp32p4="10", esp32c5="2",  esp32c61="2", esp32h21="4"}
    {IDF_TARGET_SPI2_IOMUX_PIN_HD:default="N/A",   esp32s2="9"   esp32s3="9",  esp32c2="4"   esp32c3="4",  esp32c6="4",  esp32h2="3", esp32p4="6" , esp32c5="4",  esp32c61="3", esp32h21="1"}
    {IDF_TARGET_SPI2_IOMUX_PIN_WP:default="N/A",   esp32s2="14"  esp32s3="14", esp32c2="5"   esp32c3="5",  esp32c6="5",  esp32h2="2", esp32p4="11", esp32c5="5",  esp32c61="4", esp32h21="0"}

    チップのペリフェラル信号の多くは、専用の IO_MUX ピンへ直接接続されています。ただし、より間接的な GPIO マトリクスを使うと、信号をほかの空いているピンへも配線できます。少なくとも 1 つの信号が GPIO マトリクスを経由すると、すべての信号が GPIO マトリクスを経由します。

    40 MHz 以下のクロック周波数で SPI スレーブとデータを転送する場合、GPIO マトリクス経由で SPI ピンを配線しても、IO_MUX 経由で配線した場合と同じように動作します。

    SPI バスの IO_MUX ピンを次に示します。

    .. list-table::
       :widths: 40 30
       :header-rows: 1

       * - ピン名
         - GPIO 番号（SPI2）
       * - CS0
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


速度とタイミングに関する考慮事項
--------------------------------

.. _transaction_interval:

トランザクション間隔
^^^^^^^^^^^^^^^^^^^^

{IDF_TARGET_NAME} の SPI スレーブペリフェラルは、CPU が制御する汎用デバイスとして設計されています。専用スレーブとは異なり、CPU ベースの SPI デバイスが持つ定義済みレジスタの数は限られています。すべてのトランザクションを CPU が処理する必要があるため、転送と応答はリアルタイムではなく、目立つ遅延が生じることがあります。

対策として、:cpp:func:`spi_slave_transmit` の代わりに :cpp:func:`spi_slave_queue_trans` を呼び、そのあと :cpp:func:`spi_slave_get_trans_result` を使うと、デバイスの応答速度を 2 倍にできます。

デバイスが新しいトランザクションの準備ができたことをホストへ知らせる GPIO ピンも設定できます。このコード例は :example:`peripherals/spi_slave` にあります。


SCLK の周波数要件
^^^^^^^^^^^^^^^^^

{IDF_TARGET_MAX_FREQ:default="60", esp32="10", esp32s2="40", esp32c6="40", esp32h2="32", esp32c5="40", esp32c61="40", esp32h21="32"}

SPI スレーブは、最大 {IDF_TARGET_MAX_FREQ} MHz で動作するよう設計されています。クロックが速すぎる場合や、デューティ比が 50% でない場合、データを正しく認識または受信できません。

.. only:: esp32

    これに加えて、タイミング制約を満たすために、データには次の追加要件があります。

    - 読み出し（MOSI）:
        デバイスがデータを正しく読み出せるのは、ローンチエッジの時点でデータが既に確定している場合だけです。ほとんどのマスターでは、通常このようになっています。

    - 書き込み（MISO）:
        次のラッチエッジより前に MISO 線が安定するよう、MISO 信号の出力遅延はクロック周期の半分より短くする必要があります。クロックのデューティ比が等しいとすると、場合ごとの出力遅延と周波数の制限は次のとおりです。

        .. list-table::
           :widths: 30 40 40
           :header-rows: 1

           * - /
             - MISO の出力遅延（ns）
             - 周波数の上限（MHz）
           * - IO_MUX
             - 43.75
             - < 11.4
           * - GPIO マトリクス
             - 68.75
             - < 7.2

        注:
        1. 周波数が上限に達すると、ランダムなエラーが起きることがあります。
        2. ホストとデバイスのあいだのクロックの不確かさ（12.5 ns）を含みます。
        3. 出力遅延は理想的な条件（無負荷）で測定しています。MISO ピンの負荷が大きいと出力遅延は長くなり、許容される最大周波数は下がります。

        例外: マスターが MISO のセットアップ時間に、より大きな余裕を持つ場合は、周波数をさらに高くできます。たとえば、次のエッジでデータをラッチする場合や、ラッチ時刻を設定できる場合です。


.. _spi_dma_known_issues:

制限と既知の問題
----------------

1. DMA が有効な場合、rx バッファはワードアライメントされている必要があります（32 ビット境界から始まり、長さが 4 バイトの倍数）。そうでないと、DMA が誤って書き込む、または境界に揃わない書き込みをすることがあります。この条件を満たさない場合、ドライバーはエラーを報告します。

   また、ホストは 4 バイトの倍数の長さを書き込む必要があります。適切でない長さのデータは破棄されます。

.. only:: esp32

    2. さらに、DMA には SPI モード 1 と 3 が必要です。SPI モード 0 と 2 では、タイミングを満たすため、MISO 信号をクロック周期の半分だけ早く出力する必要があります。新しいタイミングは次のとおりです。

    .. wavedrom:: /../_static/diagrams/spi/spi_slave_miso_dma.json

    DMA が有効な場合、デバイスのローンチエッジは通常より SPI クロック周期の半分だけ前になり、マスターの実際のラッチエッジへずれます。この場合、GPIO マトリクスをバイパスすると、データサンプリングのホールド時間は 68.75 ns になり、SPI クロック周期の半分ではなくなります。GPIO マトリクスを使うと、ホールド時間は 93.75 ns まで増えます。ホストはラッチエッジですぐにデータをサンプリングするか、SPI モード 1 または 3 で通信してください。ホストがこれらのタイミング要件を満たせない場合は、DMA なしでデバイスを初期化してください。

    3. ESP32 の SPI スレーブは、CS 線がアサートされていないときでも、MISO ピンにレベル 0 または 1 を **出力し続けます**。バス上のほかのデバイスが誤ったデータを出力する原因になります。対処は次のとおりです。

      1) ESP32 の SPI スレーブには別のバスを使い、ほかのデバイスと共有しない。
      2) ESP32 の SPI の MISO ピンとバスのあいだに、74HC125 などのバッファ IC を入れる。

アプリケーション例
------------------

デバイスとホストの通信のコード例は、ESP-IDF のサンプル :example:`peripherals/spi_slave` ディレクトリにあります。

- :example:`peripherals/spi_slave/receiver` は、SPI スレーブを設定して SPI マスターからデータを受信し、ハンドシェイクでデータ転送の準備を管理する方法を示します。

- :example:`peripherals/spi_slave/sender` は、SPI マスターを設定して SPI スレーブへデータを送り、ハンドシェイクでデータ送信のタイミングを合わせる方法を示します。


API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_slave.html>`_
