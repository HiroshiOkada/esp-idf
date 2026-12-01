SDMMC ホストドライバー
======================

:link_to_translation:`en:[English]`

概要
----

{IDF_TARGET_NAME} の SDMMC ホストペリフェラルには、スロットが 2 つあります。各スロットは独立して使え、SD カード、SDIO デバイス、または eMMC チップへ接続できます。

.. only:: esp32

    - スロット 0（:c:macro:`SDMMC_HOST_SLOT_0`）は 8 ビットスロットです。ピン MUX の ``HS1_*`` 信号を使います。
    - スロット 1（:c:macro:`SDMMC_HOST_SLOT_1`）は 4 ビットスロットです。ピン MUX の ``HS2_*`` 信号を使います。

    スロットは IO MUX を使って {IDF_TARGET_NAME} の GPIO へ接続されます。これらのスロットのピン割り当てを下の表に示します。

    .. list-table::
        :header-rows: 1
        :widths: 20 40 40
        :align: center

        * - 信号
          - スロット 0
          - スロット 1
        * - CMD
          - GPIO11
          - GPIO15
        * - CLK
          - GPIO6
          - GPIO14
        * - D0
          - GPIO7
          - GPIO2
        * - D1
          - GPIO8
          - GPIO4
        * - D2
          - GPIO9
          - GPIO12
        * - D3
          - GPIO10
          - GPIO13
        * - D4
          - GPIO16
          -
        * - D5
          - GPIO17
          -
        * - D6
          - GPIO5
          -
        * - D7
          - GPIO18
          -
        * - CD
          - GPIO マトリクス経由の任意の入力
          - GPIO マトリクス経由の任意の入力
        * - WP
          - GPIO マトリクス経由の任意の入力
          - GPIO マトリクス経由の任意の入力

    カード検出（CD）信号と書き込み保護（WP）信号は、GPIO マトリクスを使って任意のピンへ配線できます。ピンを予約するには、:cpp:func:`sdmmc_host_init_slot` を呼ぶ前に、:cpp:class:`sdmmc_slot_config_t` 構造体の ``cd`` メンバと ``wp`` メンバを設定します。SDIO カードを扱うときは CD ピンを指定しないことを推奨します。ESP32 では CD 信号が SDIO スレーブ割り込みのトリガーにもなるためです。

    .. warning::

        スロット 0 が使うピン（``HS1_*``）は、ESP32-WROOM モジュールと ESP32-WROVER モジュールで SPI フラッシュチップの接続にも使われます。これらのピンを SD カードと SPI フラッシュで同時に共有することはできません。スロット 0 を使う必要がある場合は、別のピンで SPI フラッシュへの代替接続を確立し、必要な eFuse をそれに合わせて設定してください。

.. only:: esp32s3

    スロット :c:macro:`SDMMC_HOST_SLOT_0` と :c:macro:`SDMMC_HOST_SLOT_1` は、どちらも 1 線、4 線、および 8 線の SD インターフェースに対応しています。スロットは GPIO マトリクスを使って {IDF_TARGET_NAME} の GPIO へ接続されます。つまり、SD カードの各信号に任意の GPIO を使えます。

.. only:: esp32p4

    - :c:macro:`SDMMC_HOST_SLOT_1` は GPIO マトリクス経由で配線されます。つまり、SD カードの各信号に任意の GPIO を使えます。UHS-I 以外の用途向けです。
    - :c:macro:`SDMMC_HOST_SLOT_0` は UHS-I モード専用です。

    {IDF_TARGET_NAME} では、SDMMC ホストは IO 電圧用の外部電源を必要とします。詳細は :ref:`pwr-ctrl` を参照してください。

.. only:: esp32s31

    - スロット :c:macro:`SDMMC_HOST_SLOT_0` と :c:macro:`SDMMC_HOST_SLOT_1` は、どちらも専用 IO です。
    - :c:macro:`SDMMC_HOST_SLOT_0` は UHS-I モードに対応しています。

対応している速度モード
----------------------

SDMMC ホストドライバーは、次の速度モードに対応しています。

.. list::

  - デフォルトスピード（20 MHz）: SD カードでは 1 線または 4 線、3.3 V の eMMC では 1 線、4 線、または 8 線
  - ハイスピード（40 MHz）: SD カードでは 1 線または 4 線、3.3 V の eMMC では 1 線、4 線、または 8 線
  :SOC_SDMMC_UHS_I_SUPPORTED: - UHS-I 1.8 V、SDR104（200 MHz）: SD カードでは 4 線
  :SOC_SDMMC_UHS_I_SUPPORTED: - UHS-I 1.8 V、SDR50（100 MHz）: SD カードでは 4 線
  :SOC_SDMMC_UHS_I_SUPPORTED: - UHS-I 1.8 V、DDR50（50 MHz）: SD カードでは 4 線
  - ハイスピード DDR（40 MHz）: 3.3 V の eMMC では 4 線

現在対応していない速度モード:

- ハイスピード DDR モード: 8 線の eMMC


SDMMC ホストドライバーを使う
----------------------------

下に挙げる関数のうち、ほとんどのアプリケーションが直接使うのは次の関数だけです。

- :cpp:func:`sdmmc_host_init`
- :cpp:func:`sdmmc_host_init_slot`
- :cpp:func:`sdmmc_host_deinit`

:cpp:class:`sdmmc_host_t` 構造体の関数ポインタ経由で、SD/MMC プロトコル層が呼び出す関数もあります。たとえば次のとおりです。

- :cpp:func:`sdmmc_host_set_bus_width`
- :cpp:func:`sdmmc_host_set_card_clk`
- :cpp:func:`sdmmc_host_do_transaction`


バス幅と周波数を設定する
------------------------

:cpp:class:`sdmmc_host_t` と :cpp:class:`sdmmc_slot_config_t` の既定の初期化子、つまり :c:macro:`SDMMC_HOST_DEFAULT` と :c:macro:`SDMMC_SLOT_CONFIG_DEFAULT` を使うと、SDMMC ホストドライバーはカードが対応する最も広いバス（SD では 4 線、eMMC では 8 線）と、20 MHz の周波数を使おうとします。

40 MHz の周波数で通信できる設計では、:cpp:class:`sdmmc_host_t` の ``max_freq_khz`` フィールドを変更してバス周波数を上げられます。

.. code-block::

    sdmmc_host_t host = SDMMC_HOST_DEFAULT();
    host.max_freq_khz = SDMMC_FREQ_HIGHSPEED;

標準速度以外の特定の周波数が必要な場合は、与えられた SD インターフェース（SDMMC または SDSPI）の適切な範囲内の任意の値を自由に使えます。ただし、実際のクロック周波数は下位のドライバーが計算し、要求した値と異なることがあります。

SDMMC では、``max_freq_khz`` は上限として働くため、最終的な周波数の値は常にそれ以下になります。SDSPI では、最も近い周波数が選ばれて供給されるため、値は ``max_freq_khz`` より大きいことも、等しいことも、小さいこともあります。

バス幅を設定するには、:cpp:class:`sdmmc_slot_config_t` の ``width`` フィールドを設定します。たとえば 1 線モードにするには、次のようにします。

.. code-block::

    sdmmc_slot_config_t slot = SDMMC_SLOT_CONFIG_DEFAULT();
    slot.width = 1;

.. only:: SOC_SDMMC_USE_GPIO_MATRIX

    GPIO を設定する
    ---------------

    {IDF_TARGET_NAME} の SDMMC ホストは、各信号に任意の GPIO を使うよう設定できます。設定は、:cpp:class:`sdmmc_slot_config_t` 構造体のメンバを設定して行います。

    たとえば、CLK、CMD、および D0 から D3 の信号にそれぞれ GPIO 1 から 6 を使うには、次のようにします。

    .. code-block::

        sdmmc_slot_config_t slot = SDMMC_SLOT_CONFIG_DEFAULT();
        slot.clk = GPIO_NUM_1;
        slot.cmd = GPIO_NUM_2;
        slot.d0 = GPIO_NUM_3;
        slot.d1 = GPIO_NUM_4;
        slot.d2 = GPIO_NUM_5;
        slot.d3 = GPIO_NUM_6;

    カード検出ピンと書き込み保護ピンも設定できます。ほかの信号と同様に、同じ構造体の ``cd`` メンバと ``wp`` メンバを設定します。

    .. code-block::

        slot.cd = GPIO_NUM_7;
        slot.wp = GPIO_NUM_8;

    ``SDMMC_SLOT_CONFIG_DEFAULT`` は両方を ``GPIO_NUM_NC`` に設定します。既定では、これらの信号を使わないことを意味します。

    :cpp:class:`sdmmc_slot_config_t` 構造体をこのように初期化したら、:cpp:func:`sdmmc_host_init_slot` を呼ぶとき、またはより上位の関数（:cpp:func:`esp_vfs_fat_sdmmc_mount` など）を呼ぶときに使えます。

.. only:: SOC_SDMMC_IO_POWER_EXTERNAL

    .. _pwr-ctrl:

    電圧レベルを設定する
    --------------------

    {IDF_TARGET_NAME} の SDMMC ホストは、VDDPST_5（SD_VREF）ピン経由で IO 電圧を外部から供給する必要があります。設計がより高速な SD モードを必要としない場合、このピンは単に 3.3 V 電源へ接続できます。

    設計がより高速な SD モード（1.8 V の IO レベルでのみ動作します）を必要とする場合、次の 2 つの選択肢があります。

    - オンチップのプログラマブル LDO を使います。この場合、目的の LDO 出力チャネルを VDDPST_5（SD_VREF）ピンへ接続します。:cpp:func:`sd_pwr_ctrl_new_on_chip_ldo` を呼んで SD 電源制御ドライバーを初期化し、:cpp:member:`sdmmc_host_t::pwr_ctrl_handle` を得られたハンドルに設定します。
    - 外部のプログラマブル LDO を使います。同様に、LDO の出力を VDDPST_5（SD_VREF）ピンへ接続します。次に、その LDO を制御する独自の `sd_pwr_ctrl` ドライバーを実装します。最後に、:cpp:member:`sdmmc_host_t::pwr_ctrl_handle` を、そのドライバーインスタンスのハンドルに割り当てます。


eMMC チップの DDR モード
------------------------

既定では、次の場合に DDR モードが使われます。

- :cpp:class:`sdmmc_host_t` 構造体で SDMMC ホストの周波数が :c:macro:`SDMMC_FREQ_HIGHSPEED` に設定されている
- eMMC チップが CSD レジスタで DDR モードへの対応を報告している

DDR モードでは、信号品質への要求がより高くなります。:c:macro:`SDMMC_FREQ_HIGHSPEED` の周波数を維持したまま DDR モードを無効にするには、:cpp:class:`sdmmc_host_t` の :cpp:member:`sdmmc_host_t::flags` フィールドで :c:macro:`SDMMC_HOST_FLAG_DDR` ビットをクリアします。

.. code-block::

    sdmmc_host_t host = SDMMC_HOST_DEFAULT();
    host.max_freq_khz = SDMMC_FREQ_HIGHSPEED;
    host.flags &= ~SDMMC_HOST_FLAG_DDR;


関連項目
--------

- `SD/SDIO/MMC ドライバー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/sdmmc.html>`_: プロトコル層を実装する、より上位のドライバーを紹介します。
- `SD SPI ホストドライバー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/sdspi_host.html>`_: SPI コントローラーを使い、SD プロトコルの SPI モードに限定される、同様のドライバーを紹介します。
- `SD のプルアップ要件 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/sd_pullup_requirements.html>`_: プルアップのサポートと、モジュールおよび開発キットの互換性を紹介します。


API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/sdmmc_host.html>`_
