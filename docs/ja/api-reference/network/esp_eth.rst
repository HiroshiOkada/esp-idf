イーサネット
============

{IDF_TARGET_SOC_DMA_DESC_SIZE:default="", esp32="32 bytes", esp32p4=" 32 bytes (64 bytes in fact due to the need for proper memory alignment)", esp32s31="32 bytes"}
{IDF_TARGET_SOC_REF_CLK_IN_GPIO:default="", esp32="GPIO0", esp32p4="GPIO32, GPIO44 or GPIO50", esp32s31="GPIO13 or GPIO43"}
{IDF_TARGET_SOC_REF_CLK_OUT_GPIO:default="", esp32="GPIO0, GPIO16 or GPIO17", esp32p4="", esp32s31="GPIO13 or GPIO43"}
{IDF_TARGET_SOC_INTERNAL_CLK_OUT_SRC:default="", esp32s31="MPLL, CPLL or APLL"}
{IDF_TARGET_SOC_RMII_TX_EN:default="", esp32="GPIO21", esp32p4="GPIO33, GPIO40 or GPIO49", esp32s31="GPIO12 or GPIO37"}
{IDF_TARGET_SOC_RMII_TXD0:default="", esp32="GPIO19", esp32p4="GPIO34 or GPIO41", esp32s31="GPIO8 or GPIO44"}
{IDF_TARGET_SOC_RMII_TXD1:default="", esp32="GPIO22", esp32p4="GPIO35 or GPIO42", esp32s31="GPIO9 or GPIO45"}
{IDF_TARGET_SOC_RMII_CRS_DV:default="", esp32="GPIO27", esp32p4="GPIO28, GPIO45 or GPIO51", esp32s31="GPIO15 or GPIO36"}
{IDF_TARGET_SOC_RMII_RXD0:default="", esp32="GPIO25", esp32p4="GPIO29, GPIO46 or GPIO52", esp32s31="GPIO19"}
{IDF_TARGET_SOC_RMII_RXD1:default="", esp32="GPIO26", esp32p4="GPIO30, GPIO47 or GPIO53", esp32s31="GPIO18 or GPIO40"}
{IDF_TARGET_SOC_RGMII_TX_CLK:default="", esp32s31="GPIO13 or GPIO43"}
{IDF_TARGET_SOC_RGMII_TX_CTL:default="", esp32s31="GPIO12 or GPIO37"}
{IDF_TARGET_SOC_RGMII_TXD0:default="", esp32s31="GPIO8 or GPIO44"}
{IDF_TARGET_SOC_RGMII_TXD1:default="", esp32s31="GPIO9 or GPIO45"}
{IDF_TARGET_SOC_RGMII_TXD2:default="", esp32s31="GPIO10 or GPIO46"}
{IDF_TARGET_SOC_RGMII_TXD3:default="", esp32s31="GPIO11 or GPIO47"}
{IDF_TARGET_SOC_RGMII_RX_CLK:default="", esp32s31="GPIO14 or GPIO42"}
{IDF_TARGET_SOC_RGMII_RX_CTL:default="", esp32s31="GPIO15 or GPIO36"}
{IDF_TARGET_SOC_RGMII_RXD0:default="", esp32s31="GPIO19"}
{IDF_TARGET_SOC_RGMII_RXD1:default="", esp32s31="GPIO18 or GPIO40"}
{IDF_TARGET_SOC_RGMII_RXD2:default="", esp32s31="GPIO17 or GPIO39"}
{IDF_TARGET_SOC_RGMII_RXD3:default="", esp32s31="GPIO16 or GPIO38"}
{IDF_TARGET_SOC_PHY_REF_CLK_GPIO:default="", esp32p4="GPIO23 or GPIO39", esp32s31="GPIO35"}
{IDF_TARGET_SOC_PHY_REF_CLK_SRC:default="", esp32p4="MPLL", esp32s31="CPLL or MPLL"}
{IDF_TARGET_SOC_CNNT_GPIO_RANGE:default="", esp32s31="GPIO13 to GPIO19"}


:link_to_translation:`en:[English]`

.. -------------------------------- Overview -----------------------------------

概要
----

.. only:: SOC_EMAC_SUPPORTED

    ESP-IDF は、内蔵イーサネット MAC（EMAC）コントローラーと外部 SPI-Ethernet モジュールの両方をサポートする、一貫した柔軟な API セットを提供します。

.. only:: not SOC_EMAC_SUPPORTED

    ESP-IDF は、外部 SPI-Ethernet モジュールをサポートする、一貫した柔軟な API セットを提供します。

本プログラミングガイドは次の章に分かれています。

    1. :ref:`basic-ethernet-concepts`
    2. :ref:`driver-configuration-and-installation`
    3. :ref:`connect-driver-to-stack`
    4. :ref:`misc-operation-of-driver`

.. --------------------------- Basic Ethernet Concepts ------------------------------

.. _basic-ethernet-concepts:

イーサネットの基本概念
----------------------

イーサネットは、非同期のキャリアセンス多重アクセス／衝突検出（CSMA/CD）プロトコル／インターフェースです。一般に低消費電力アプリケーションには適しません。しかし普及した配備、インターネット接続、高いデータレート、無制限に近いレンジ拡張により、ほぼすべての有線通信をイーサネットで扱えます。

通常の IEEE 802.3 準拠イーサネットフレームは 64 から 1518 バイトです。5 または 6 つのフィールドで構成されます。宛先 MAC アドレス（DA）、送信元 MAC アドレス（SA）、タイプ/長フィールド、データペイロード、任意のパディングフィールド、循環冗長検査（CRC）です。さらにイーサネット媒体へ送信するとき、7 バイトのプリアンブルと Start-of-Frame（SOF）デリミタがパケット先頭に付加されます。

したがってツイストペアケーブル上のトラフィックは次のように見えます。

.. rackdiag:: ../../../_static/diagrams/ethernet/data_frame_format.diag
    :caption: Ethernet Data Frame Format
    :align: center

プリアンブルと Start-of-Frame デリミタ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

プリアンブルは 7 バイトの ``55H`` を含みます。実際のフレームが到着する前に受信側がデータストリームに同期できるようにします。

Start-of-Frame Delimiter（SFD）は物理媒体上では二進列 ``10101011`` です。プリアンブルの一部とみなすこともあります。

送受信時、プリアンブルと SFD バイトは自動的に生成されるか、パケットから取り除かれます。

宛先アドレス
^^^^^^^^^^^^

宛先アドレスフィールドは、パケットの宛先デバイスの 6 バイト MAC アドレスを含みます。MAC アドレスの第 1 バイトの最下位ビットが 1 ならマルチキャスト宛先です。例えば 01-00-00-00-F0-00 と 33-45-67-89-AB-CD はマルチキャスト、00-00-00-00-F0-00 と 32-45-67-89-AB-CD はマルチキャストではありません。

マルチキャスト宛先のパケットは、選択されたイーサネットノード群へ届き、重要とされます。宛先が予約マルチキャストアドレス FF-FF-FF-FF-FF-FF ならブロードキャストで、ネットワーク上の全員が対象です。最下位ビットが 0 ならユニキャストで、宛先ノードだけが使用します。

通常 EMAC コントローラーには受信フィルタがあり、マルチキャスト、ブロードキャスト、ユニキャスト宛先のパケットを破棄または受け入れられます。送信時はホストコントローラーが送信バッファへ宛先アドレスを書き込みます。

送信元アドレス
^^^^^^^^^^^^^^

送信元アドレスフィールドは、イーサネットパケットを作成したノードの 6 バイト MAC アドレスを含みます。イーサネット利用者は、使用する各コントローラーに一意の MAC アドレスを生成する必要があります。MAC アドレスは 2 部構成です。先頭 3 バイトは組織固有識別子（OUI）で、IEEE が配布します。末尾 3 バイトは OUI を購入した企業が任意に割り当てます。ESP-IDF で使う MAC アドレスの詳細は :ref:`MAC Address Allocation <MAC-Address-Allocation>` を参照してください。

送信時は、割り当てられた送信元 MAC アドレスをホストコントローラーが送信バッファへ書き込む必要があります。

タイプ/長
^^^^^^^^^

タイプ/長フィールドは 2 バイトです。値が 1500（10 進）以下なら長フィールドとみなし、データフィールドに続く非パディングデータ量を示します。1536 以上なら、後続パケットデータが属するプロトコルを表します。よく使われるタイプ値は次のとおりです。

  * IPv4 = 0800H
  * IPv6 = 86DDH
  * ARP = 0806H

独自ネットワーク実装ではこのフィールドを長として扱えます。インターネットプロトコル（IP）や Address Resolution Protocol（ARP）などのプロトコルを実装するアプリケーションは、送信時にプロトコル仕様で定義された適切なタイプを設定してください。

ペイロード
^^^^^^^^^^

ペイロードは可変長で 0 から 1500 バイトです。それより大きいデータパケットはイーサネット標準に反し、多くのノードで破棄されます。

このフィールドには IP データグラムなどのクライアントデータが含まれます。

パディングと FCS
^^^^^^^^^^^^^^^^

パディングは可変長で、小さなデータペイロードを使うとき IEEE 802.3 の要件を満たすために追加されます。

イーサネットパケットの DA、SA、タイプ、ペイロード、パディングの合計は少なくとも 60 バイト必要です。4 バイトの FCS を加えると少なくとも 64 バイト必要です。ペイロードが 46 バイト未満ならパディングが必要です。

FCS は 4 バイトで、DA、SA、タイプ、ペイロード、パディングから計算した業界標準の 32 ビット CRC を含みます。CRC 計算は複雑なため、通常ハードウェアが有効な CRC を自動生成して送信します。そうでなければホストが CRC を生成して送信バッファへ置く必要があります。

通常、ホストはパディングと CRC を気にする必要はなく、EMAC ハードウェアが送信時に生成し受信時に検証します。ただし受信時にパディングと CRC は受信バッファへ書き込まれるため、必要ならホストが評価できます。

.. note::
    上記の基本データフレームのほか、10/100 Mbps イーサネットには制御フレームと VLAN タグ付きフレームがよくありますが、ESP-IDF ではサポートしていません。

.. ------------------------------ Driver Operation --------------------------------

.. _driver-configuration-and-installation:

MAC と PHY の構成
-----------------

イーサネットドライバーは MAC と PHY の 2 部分で構成されます。

.. only:: SOC_EMAC_SUPPORTED

    MAC と PHY の通信には **MII** （Media Independent Interface）、**RMII** （Reduced Media Independent Interface）など複数の選択肢があります。

    .. figure:: ../../../_static/rmii-interface.png
        :scale: 80 %
        :alt: Ethernet RMII Interface
        :figclass: align-center

        イーサネット RMII インターフェース

    MII と RMII の明らかな違いの一つは信号数です。MII は最大 18 信号を要しますが、RMII は 9 まで減らせます。

    .. only:: not SOC_EMAC_SUPPORT_1000M

        .. note::
            ESP-IDF がサポートするのは RMII インターフェースのみです。常に :cpp:member:`eth_esp32_emac_config_t::interface` を :cpp:enumerator:`eth_data_interface_t::EMAC_DATA_INTERFACE_RMII` に設定してください。

    .. only:: SOC_EMAC_SUPPORT_1000M

        {IDF_TARGET_NAME} は **RGMII** （Reduced Gigabit Media Independent Interface）もサポートし、1000 Mbps 動作に必要です。ボード設計に応じて :cpp:member:`eth_esp32_emac_config_t::interface` を :cpp:enumerator:`eth_data_interface_t::EMAC_DATA_INTERFACE_RMII` または :cpp:enumerator:`eth_data_interface_t::EMAC_DATA_INTERFACE_RGMII` に設定してください。RGMII 固有の構成は :ref:`rgmii-interface` を参照してください。

        .. note::
            MII インターフェースは ESP-IDF ではサポートされていません。

    .. only:: esp32s31

        .. note::
            {IDF_TARGET_SOC_CNNT_GPIO_RANGE} は CNNT 電源ドメインに属し、グループ全体の IO MUX 処理が必要です。この範囲の GPIO のいずれかが RMII または RGMII 信号に選ばれると、明示的に選ばれていない GPIO を含め範囲内のすべての GPIO が EMAC にルーティングされます。この範囲の残りの GPIO を EMAC 以外の機能に割り当てないでください。

    .. _rmii-interface:

    RMII インターフェース
    ^^^^^^^^^^^^^^^^^^^^^

    RMII モードでは受信側・送信側信号とも ``REF_CLK`` を基準にします。``REF_CLK`` は **PHY および MAC へアクセスするあいだ常に安定している必要があります** 。一般に、設計中の PHY デバイスに応じて ``REF_CLK`` を生成する方法は 3 つあります。

    * 一部の PHY チップは外部 25 MHz 水晶発振器から ``REF_CLK`` を派生できます（図の選択肢 **a** ）。この場合、:cpp:member:`eth_esp32_emac_config_t::clock_config` の :cpp:member:`eth_mac_clock_config_t::clock_mode` を :cpp:enumerator:`emac_rmii_clock_mode_t::EMAC_CLK_EXT_IN` に設定してください。

    * 一部の PHY は外部 50 MHz 水晶発振器などを使い、MAC 側の ``REF_CLK`` としても使えます（図の選択肢 **b** ）。この場合も、:cpp:member:`eth_esp32_emac_config_t::clock_config` の :cpp:member:`eth_mac_clock_config_t::clock_mode` を :cpp:enumerator:`emac_rmii_clock_mode_t::EMAC_CLK_EXT_IN` に設定してください。

    * 一部の EMAC コントローラーは内部高精度 PLL で ``REF_CLK`` を生成できます（図の選択肢 **c** ）。この場合、:cpp:member:`eth_esp32_emac_config_t::clock_config` の :cpp:member:`eth_mac_clock_config_t::clock_mode` を :cpp:enumerator:`emac_rmii_clock_mode_t::EMAC_CLK_OUT` に設定してください。

    .. only:: esp32

        .. warning::
            RMII クロックモードが :cpp:enumerator:`emac_rmii_clock_mode_t::EMAC_CLK_OUT` の場合、50 MHz クロック源に内部 Audio PLL を使います。I2S バス構成と衝突しないようにしてください。

            内部クロック選択時は ``GPIO0`` で ``REF_CLK`` を出力できます。ただしこの場合クロックは GPIO へ直接出力され、EMAC ペリフェラルと直接関係しません。PHY チップと相性が悪いことがあります。設計で PSRAM を使わない場合、GPIO16 または GPIO17 でも参照クロックを出力できます。クロック源は同じ（APLL）ですが、信号は EMAC ペリフェラルからルーティングされます。

            RMII クロックモードが :cpp:enumerator:`emac_rmii_clock_mode_t::EMAC_CLK_EXT_IN` の場合、``REF_CLK`` 入力には ``GPIO0`` のみ使えます。``GPIO0`` は ESP32 の重要なストラッピング GPIO でもあります。起動時に GPIO0 が Low をサンプルすると ESP32 はダウンロードモードに入り、手動リセットまで停止します。対策として、起動段階でストラッピングピンへ干渉しないようハードウェアで既定 ``REF_CLK`` を無効にし、イーサネットドライバーインストール段階で ``REF_CLK`` を再有効化してください。

            ``REF_CLK`` 信号を無効にする方法は次のとおりです。

            * 水晶発振器を無効化または電源オフ（図のケース **b** ）。

            * PHY をリセット状態に強制（図のケース **a** ）。**一部 PHY では失敗することがあります** （リセット中も GPIO0 へ信号を出力するなど）。

            PHY の ``REF_CLK`` が ``GPIO0`` に接続されているとき、ESP32 では :cpp:member:`eth_phy_config_t::hold_reset_gpio` を有効にしないでください。パッドホールドは CPU リセット（Guru Meditation リブート含む）後も残り、次の起動まで PHY はリセット解除のまま ``GPIO0`` へクロックを出し続けます。

        .. warning::

            **イーサネットを Wi-Fi または Bluetooth と併用する** 場合、``REF_CLK`` 源に ESP32 を選ばないでください。``REF_CLK`` が不安定になります。Wi-Fi を無効にするか、PHY または外部発振器を ``REF_CLK`` 源にしてください。

    .. only:: not esp32

        .. note::
            RMII クロックモードが :cpp:enumerator:`emac_rmii_clock_mode_t::EMAC_CLK_OUT` の場合、IO_MUX 経由で ``REF_CLK`` 出力ピンに {IDF_TARGET_SOC_PHY_REF_CLK_GPIO} を選べます。クロックは EMAC と直接関連しない PLL（{IDF_TARGET_SOC_PHY_REF_CLK_SRC}）から派生します。

            RMII クロックモードが :cpp:enumerator:`emac_rmii_clock_mode_t::EMAC_CLK_EXT_IN` の場合、IO_MUX 経由で ``REF_CLK`` 入力ピンに {IDF_TARGET_SOC_REF_CLK_IN_GPIO} を選べます。

            .. only:: SOC_EMAC_SUPPORT_1000M

                1000 Mbps 対応デバイスでは代替として、IO_MUX 経由で ``REF_CLK`` 出力に {IDF_TARGET_SOC_REF_CLK_OUT_GPIO} を選べます。クロックは EMAC と直接関連する PLL（{IDF_TARGET_SOC_INTERNAL_CLK_OUT_SRC}）から派生し、``REF_CLK`` は EMAC 内部でも利用できます（外部ループバック不要）。この内部クロック経路はリンク速度依存の RGMII ``TX_CLK`` 生成に必要ですが、RMII モードでもここで利用できます。

    .. only:: not SOC_EMAC_RMII_CLK_OUT_INTERNAL_LOOPBACK

        .. warning::
            RMII クロックモードが :cpp:enumerator:`emac_rmii_clock_mode_t::EMAC_CLK_OUT` で {IDF_TARGET_SOC_PHY_REF_CLK_GPIO} を選んだ場合、``REF_CLK`` 出力は外部で EMAC へループバックする必要があります。:cpp:member:`eth_esp32_emac_config_t::clock_config_out_in` の :cpp:member:`eth_mac_clock_config_t::clock_mode` を :cpp:enumerator:`emac_rmii_clock_mode_t::EMAC_CLK_EXT_IN` に設定し、``REF_CLK`` 入力 GPIO（{IDF_TARGET_SOC_REF_CLK_IN_GPIO}）に対応する GPIO 番号を選んでください。


            .. figure:: ../../../_static/rmii_ref_clk.png
                :scale: 95 %
                :alt: RMII REF_CLK Output Loopback
                :figclass: align-center

                RMII REF_CLK 出力ループバック

    .. only:: not esp32

        .. warning::
            RMII クロックモードが :cpp:enumerator:`emac_rmii_clock_mode_t::EMAC_CLK_OUT` の場合、EMAC は内部 PLL を整数分周して 50 MHz RMII 参照クロックを生成します。この PLL は他ペリフェラルと共有でき、その構成が周波数を制約することがあります。利用可能なクロック源と共有構成はチップターゲットにより異なります。

            共有 PLL が固定周波数で、要求 ±50 ppm 以内に 50 MHz へ分周できない場合、EMAC 初期化は失敗します。例: PSRAM 構成で共有 MPLL が 320 MHz に固定されると、320 MHz の整数分周で 50 MHz を許容内に作れません（最接近は 320 / 6 ≈ 53.33 MHz）。

            可能なら PLL を共有するペリフェラルを互換クロック周波数に構成してください。そうでなければ外部（PHY または発振器）から ``REF_CLK`` を供給し、:cpp:enumerator:`emac_rmii_clock_mode_t::EMAC_CLK_EXT_IN` を設定してください。

    **どの RMII クロックモードでも、ハードウェア設計で REF_CLK の信号整合性に十分注意してください。** 配線は可能な限り短くし、RF デバイスやインダクタから離してください。

    .. only:: not SOC_EMAC_USE_MULTI_IO_MUX

        .. note::
            データプレーンの信号は IO_MUX で特定 GPIO に固定され、他 GPIO へ変更できません。コントロールプレーンの信号は Matrix で空き GPIO へルーティングできます。ハードウェア設計例は `ESP32-Ethernet-Kit <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-ethernet-kit/index.html>`_ を参照してください。

    .. only:: SOC_EMAC_USE_MULTI_IO_MUX

        データプレーンの信号は RMII 用に IO_MUX で定義済み GPIO セットへ構成できます（下表参照）。データプレーング GPIO 構成は :cpp:member:`eth_esp32_emac_config_t::emac_dataif_gpio` の内容に基づきドライバーが行います。コントロールプレーンの信号は GPIO Matrix で空き GPIO へルーティングできます。

        .. list-table:: {IDF_TARGET_NAME} RMII Data Plane GPIO
            :header-rows: 1
            :widths: 50 50
            :align: center

            * - ピン名
              - GPIO 番号

            * - TX_EN
              - {IDF_TARGET_SOC_RMII_TX_EN}

            * - TXD0
              - {IDF_TARGET_SOC_RMII_TXD0}

            * - TXD1
              - {IDF_TARGET_SOC_RMII_TXD1}

            * - CRS_DV
              - {IDF_TARGET_SOC_RMII_CRS_DV}

            * - RXD0
              - {IDF_TARGET_SOC_RMII_RXD0}

            * - RXD1
              - {IDF_TARGET_SOC_RMII_RXD1}

    .. only:: SOC_EMAC_SUPPORT_1000M

        .. _rgmii-interface:

        RGMII インターフェース
        ^^^^^^^^^^^^^^^^^^^^^^

        1000 Mbps では RGMII は 4 ビット幅データパスを両方向 125 MHz でクロックし、両エッジでデータを転送します。100 Mbps と 10 Mbps ではそれぞれ 25 MHz と 2.5 MHz です。RMII と比べ RGMII は ``TXD2``、``TXD3``、``RXD2``、``RXD3`` を追加し、``TX_EN``/``CRS_DV`` を ``TX_CTL``/``RX_CTL`` に置き換えます。

        RMII と異なり、2 つのクロックは共有されません。

        * ``RX_CLK`` は常に PHY が供給し、{IDF_TARGET_NAME} EMAC への入力です。接続 GPIO は :cpp:member:`eth_esp32_emac_config_t::clock_config` の :cpp:member:`eth_mac_clock_config_t::clock_rx_gpio` で構成してください。

        * ``TX_CLK`` は EMAC が内部生成し PHY へ出力します。:cpp:member:`eth_mac_clock_config_t::clock_tx_gpio` で GPIO を構成してください。ドライバーは PLL（{IDF_TARGET_SOC_INTERNAL_CLK_OUT_SRC}）から派生し、リンク速度変更ごとに分周を再構成して 1000 Mbps で 125 MHz、100 Mbps で 25 MHz、10 Mbps で 2.5 MHz を出力します。PLL 源は ``CONFIG_ETH_EMAC_INTERNAL_OUT_CLK_SRC`` で選び、既定はドライバーに任せます。

        任意で EMAC は 50 MHz ``PHY_REF_CLK`` を出力し、PHY 独自の水晶を不要にできます。:cpp:member:`eth_mac_clock_config_t::clock_phy_ref_gpio` を {IDF_TARGET_SOC_PHY_REF_CLK_GPIO} に設定して有効化、``-1`` で無効のままにできます。PLL 源（{IDF_TARGET_SOC_PHY_REF_CLK_SRC}）は ``CONFIG_ETH_EMAC_PHY_REF_CLK_SRC`` で選択します。

        RGMII データプレーンとクロック信号は IO_MUX で次の GPIO に割り当てできます。データ/制御信号は :cpp:member:`eth_esp32_emac_config_t::emac_dataif_gpio` で、``TX_CLK``、``RX_CLK``、``PHY_REF_CLK`` は上記どおり :cpp:member:`eth_esp32_emac_config_t::clock_config` で構成してください。

        .. list-table:: {IDF_TARGET_NAME} RGMII Data Plane and Clock GPIO
            :header-rows: 1
            :widths: 50 50
            :align: center

            * - ピン名
              - GPIO 番号

            * - TX_CLK
              - {IDF_TARGET_SOC_RGMII_TX_CLK}

            * - TX_CTL
              - {IDF_TARGET_SOC_RGMII_TX_CTL}

            * - TXD0
              - {IDF_TARGET_SOC_RGMII_TXD0}

            * - TXD1
              - {IDF_TARGET_SOC_RGMII_TXD1}

            * - TXD2
              - {IDF_TARGET_SOC_RGMII_TXD2}

            * - TXD3
              - {IDF_TARGET_SOC_RGMII_TXD3}

            * - RX_CLK
              - {IDF_TARGET_SOC_RGMII_RX_CLK}

            * - RX_CTL
              - {IDF_TARGET_SOC_RGMII_RX_CTL}

            * - RXD0
              - {IDF_TARGET_SOC_RGMII_RXD0}

            * - RXD1
              - {IDF_TARGET_SOC_RGMII_RXD1}

            * - RXD2
              - {IDF_TARGET_SOC_RGMII_RXD2}

            * - RXD3
              - {IDF_TARGET_SOC_RGMII_RXD3}

            * - PHY_REF_CLK
              - {IDF_TARGET_SOC_PHY_REF_CLK_GPIO}

構成パラメータ
--------------

イーサネットボード設計に基づき、MAC と PHY それぞれに必要なパラメータを設定し、2 つを組み合わせてドライバーインストールを完了してください。

MAC 構成
^^^^^^^^

    MAC 層の基本的な共通構成は :cpp:class:`eth_mac_config_t` に記述されています。内容は次のとおりです。

    .. list::

        * :cpp:member:`eth_mac_config_t::sw_reset_timeout_ms`: ソフトウェアリセットのタイムアウト（ミリ秒）。通常、MAC リセットは 100 ms 以内に完了します。

        * :cpp:member:`eth_mac_config_t::rx_task_stack_size` と :cpp:member:`eth_mac_config_t::rx_task_prio`: MAC ドライバーは受信パケット処理用の専用タスクを作成します。この 2 パラメータでタスクのスタックサイズと優先度を設定します。

        * :cpp:member:`eth_mac_config_t::flags`: MAC ドライバーに持たせる追加機能を指定します。特殊な状況で有用です。このフィールドは ``ETH_MAC_FLAG_`` プレフィックスのマクロと OR できます。例えばキャッシュ無効時にも動作させる場合は :c:macro:`ETH_MAC_FLAG_WORK_WITH_CACHE_DISABLE` を設定してください。

    .. only:: SOC_EMAC_SUPPORTED

        **内蔵 MAC モジュール** 固有の構成は :cpp:class:`eth_esp32_emac_config_t` に記述されています。内容は次のとおりです。

        .. list::

            * :cpp:member:`eth_esp32_emac_config_t::smi_mdc_gpio_num` と :cpp:member:`eth_esp32_emac_config_t::smi_mdio_gpio_num`: SMI 信号接続に使う GPIO 番号。

            :not SOC_EMAC_SUPPORT_1000M: * :cpp:member:`eth_esp32_emac_config_t::interface`: PHY への MAC データインターフェース構成（MII/RMII）。
            :SOC_EMAC_SUPPORT_1000M: * :cpp:member:`eth_esp32_emac_config_t::interface`: PHY への MAC データインターフェース構成（RMII/RGMII）。

            :not SOC_EMAC_SUPPORT_1000M: * :cpp:member:`eth_esp32_emac_config_t::clock_config`: EMAC インターフェースクロック構成（RMII 時の ``REF_CLK`` モードと GPIO 番号）。
            :SOC_EMAC_SUPPORT_1000M: * :cpp:member:`eth_esp32_emac_config_t::clock_config`: EMAC インターフェースクロック構成（RMII 時の ``REF_CLK`` モードと GPIO、RGMII 時の ``RX_CLK``、``TX_CLK``、任意の ``PHY_REF_CLK`` GPIO 番号）。

            * :cpp:member:`eth_esp32_emac_config_t::intr_priority`: MAC 割り込み優先度を設定します。``0`` または負の値ならドライバーが既定優先度の割り込みを割り当てます。それ以外は指定優先度を使います。*Low* および *Medium* 割り込み優先度（1〜3）は C で処理できるため設定可能です。

            :SOC_EMAC_USE_MULTI_IO_MUX and not SOC_EMAC_SUPPORT_1000M: * :cpp:member:`eth_esp32_emac_config_t::emac_dataif_gpio`: configuration of EMAC MII/RMII data plane GPIO numbers.
            :SOC_EMAC_USE_MULTI_IO_MUX and SOC_EMAC_SUPPORT_1000M: * :cpp:member:`eth_esp32_emac_config_t::emac_dataif_gpio`: configuration of EMAC RMII/RGMII data plane GPIO numbers.

            :not SOC_EMAC_RMII_CLK_OUT_INTERNAL_LOOPBACK: * :cpp:member:`eth_esp32_emac_config_t::clock_config_out_in`: ESP チップが内部生成した ``REF_CLK`` を外部で EMAC へループバックする場合の EMAC 入力インターフェースクロック構成。モードは常に :cpp:enumerator:`emac_rmii_clock_mode_t::EMAC_CLK_EXT_IN` に設定してください。:cpp:member:`eth_esp32_emac_config_t::clock_config` が :cpp:enumerator:`emac_rmii_clock_mode_t::EMAC_CLK_OUT` で、EMAC と直接関連しない内部クロックと GPIO を使う場合のみ有効です。RMII クロック構成とハード要件は :ref:`rmii-interface` を参照してください。

        内蔵 MAC 使用時のメモリに関する注意
        ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

        内蔵 MAC サブシステムは、記述子の連結リストで DMA により CPU ドメインとデータを送受信します。記述子には Transmit と Receive の 2 種類があります。種類に応じて、受信/送信フレームの状態情報を保持するか送信制御を提供します。各記述子には現在のデータバッファと次の記述子へのポインタも含まれます。したがって 1 つの EMAC DMA 記述子のサイズは DMA 対応メモリ上で {IDF_TARGET_SOC_DMA_DESC_SIZE} です。

        既定構成で多くのユースケースをカバーできます。ただし用途に応じてイーサネット DMA メモリ利用を調整する必要がある場合があります。典型的な問題は次の状況で起き得ます。

        .. list::

            * **短く頻繁なフレームがトラフィックの大半**: 非常に短いフレームが頻繁に送受信されると、期待より低いスループット（定格 100 Mbps にもかかわらず）や受信漏れが起きることがあります。送信時、ソケット send API が ``errno`` ``ENOMEM`` を返し（デバッグログ有効時）、`insufficient TX buffer size` メッセージが出ることがあります。既定メモリ構成は大きめフレーム向けで、``CONFIG_ETH_DMA_BUFFER_SIZE`` は既定 512 バイトです。*data buffer* と *descriptor* のオーバーヘッド比を改善するためです。``CONFIG_ETH_DMA_RX_BUFFER_NUM`` または ``CONFIG_ETH_DMA_TX_BUFFER_NUM`` を増やしてください。さらに ``CONFIG_ETH_DMA_BUFFER_SIZE`` をネットワークの典型フレームサイズに合わせて減らし、ドライバーのメモリ使用量を妥当に保つことも検討してください。

            * **高スループットによるバッファ枯渇**: ソケット send API が断続的に ``errno`` ``ENOMEM`` と `insufficient TX buffer size`（デバッグログ有効時）を返し、スループットが定格 100 Mbps に近い場合、ハードウェア限界に近い可能性があります。ハードウェアが送信要求に追いつきません。``CONFIG_ETH_DMA_TX_BUFFER_NUM`` を増やしてより多くのフレームをバッファし、一時的な送信ピークを緩和してください。ただし要求トラフィックが常に定格を超える場合は効果がありません。その場合はアプリケーション層でソフトウェア的に帯域を制限するしかありません。

PHY 構成
^^^^^^^^
    PHY の構成は :cpp:class:`eth_phy_config_t` に記述されています。内容は次のとおりです。

    .. list::

        * :cpp:member:`eth_phy_config_t::phy_addr`: 複数の PHY が同一 SMI バスを共有できるため、各 PHY には一意のアドレスが必要です。通常このアドレスは、ハードウェア設計時に PHY のストラッピングピンのプルアップ/ダウンで設定します。イーサネットボードに応じて ``0`` から ``15`` を設定できます。特に SMI バスを 1 つの PHY だけが使う場合、この値を ``-1`` にするとドライバーが PHY アドレスを自動検出できます。

        * :cpp:member:`eth_phy_config_t::reset_timeout_ms`: リセットのタイムアウト（ミリ秒）。通常、PHY リセットは 100 ms 以内に完了します。

        * :cpp:member:`eth_phy_config_t::autonego_timeout_ms`: オートネゴシエーションのタイムアウト（ミリ秒）。イーサネットドライバーは対向ノードと自動的にネゴシエーションし、デュプレックスと速度モードを決定します。この値はボード上の PHY の能力に依存することが多いです。

        * :cpp:member:`eth_phy_config_t::reset_gpio_num`: ボードで PHY リセットピンを GPIO に接続している場合はここに設定します。接続していない場合は ``-1`` にします。

        * :cpp:member:`eth_phy_config_t::hw_reset_assert_time_us`: PHY リセットピンをアサートする時間（μs）。``0`` にするとチップ固有の既定タイミングを使います。

        * :cpp:member:`eth_phy_config_t::post_hw_reset_delay_ms`: PHY ハードウェアリセット完了後に待機する時間（ms）。``0`` でチップ固有の既定、``-1`` でリセット後に待機しません。

    * :cpp:member:`eth_phy_config_t::hold_reset_gpio`: Light-sleep で GPIO 電源が落ちても PHY リセットピンをデアサートしたままにするには ``true`` を設定します。既定は ``false`` です。リセット GPIO をホールドできない場合、PHY 作成は失敗します。

      .. warning::
          ホールドはパニックなどの CPU リセット後も残ります。PHY リセットピンは次の起動までデアサートされたままのため、起動中に PHY がリセット状態であることに依存する信号（ストラッピングピン上のクロックなど）が意図せず駆動されることがあります。

ESP-IDF はマクロ :c:macro:`ETH_MAC_DEFAULT_CONFIG` と :c:macro:`ETH_PHY_DEFAULT_CONFIG` で MAC と PHY の既定構成を提供します。


MAC と PHY インスタンスの作成
-----------------------------

イーサネットドライバーはオブジェクト指向スタイルで実装されています。MAC と PHY に対する操作は、それぞれのインスタンスに基づいて行ってください。

.. only:: SOC_EMAC_SUPPORTED

    内蔵 EMAC + 外部 PHY
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    .. highlight:: c

    ::

        eth_mac_config_t mac_config = ETH_MAC_DEFAULT_CONFIG();                      // apply default common MAC configuration
        eth_esp32_emac_config_t esp32_emac_config = ETH_ESP32_EMAC_DEFAULT_CONFIG(); // apply default vendor-specific MAC configuration
        esp32_emac_config.smi_gpio.mdc_num = CONFIG_ETHERNET_MDC_GPIO;               // alter the GPIO used for MDC signal
        esp32_emac_config.smi_gpio.mdio_num = CONFIG_ETHERNET_MDIO_GPIO;             // alter the GPIO used for MDIO signal
        esp_eth_mac_t *mac = esp_eth_mac_new_esp32(&esp32_emac_config, &mac_config); // create MAC instance

        eth_phy_config_t phy_config = ETH_PHY_DEFAULT_CONFIG();      // apply default PHY configuration
        phy_config.phy_addr = CONFIG_ETHERNET_PHY_ADDR;              // alter the PHY address according to your board design
        phy_config.reset_gpio_num = CONFIG_ETHERNET_PHY_RST_GPIO;    // alter the GPIO used for PHY reset
        esp_eth_phy_t *phy = esp_eth_phy_new_generic(&phy_config);   // create generic PHY instance

    .. note::
        :cpp:func:`esp_eth_phy_new_generic` で新しい PHY インスタンスを作るとき、IEEE 802.3 準拠の Ethernet PHY チップなら使用できます。ただし基本機能は動作しても、IEEE 802.3 準拠でも特定機能は制限されることがあります。典型例はループバックで、PHY によっては特定速度モードの設定が必要です。チップ向けに最適化された PHY ドライバーが必要な場合は、ESP-IDF が公式サポートする PHY ドライバーを使うか、:ref:`Custom PHY Driver <custom-phy-driver>` でカスタムドライバーを作成してください。

    .. tip::
        Espressif は `esp-eth-drivers <https://github.com/espressif/esp-eth-drivers>`_ リポジトリで複数の特定 Ethernet PHY チップ向けドライバーを提供しています。コンポーネントとして配布され、`ESP Component Registry <https://components.espressif.com/>`_ から利用できます。

    実行時 MAC クロック構成
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    EMAC の ``REF_CLK`` はユーザーアプリケーションコードから構成します。

    .. only:: esp32

        .. code-block:: c

            eth_esp32_emac_config_t esp32_emac_config = ETH_ESP32_EMAC_DEFAULT_CONFIG();
            esp32_emac_config.interface = EMAC_DATA_INTERFACE_RMII;
            esp32_emac_config.clock_config.rmii.clock_mode = EMAC_CLK_OUT;
            esp32_emac_config.clock_config.rmii.clock_gpio = 17;
            esp_eth_mac_t *mac = esp_eth_mac_new_esp32(&esp32_emac_config, &mac_config);

    .. only:: esp32p4

        ESP32-P4 では、内部生成クロック出力を外部で RMII クロック入力へループバックする必要があります。

        .. code-block:: c

            eth_esp32_emac_config_t esp32_emac_config = ETH_ESP32_EMAC_DEFAULT_CONFIG();
            esp32_emac_config.interface = EMAC_DATA_INTERFACE_RMII;
            esp32_emac_config.clock_config.rmii.clock_mode = EMAC_CLK_OUT;
            esp32_emac_config.clock_config.rmii.clock_gpio = 23;
            esp32_emac_config.clock_config_out_in.rmii.clock_mode = EMAC_CLK_EXT_IN;
            esp32_emac_config.clock_config_out_in.rmii.clock_gpio = 32;
            esp_eth_mac_t *mac = esp_eth_mac_new_esp32(&esp32_emac_config, &mac_config);

    .. only:: esp32s31

        .. code-block:: c

            eth_esp32_emac_config_t esp32_emac_config = ETH_ESP32_EMAC_DEFAULT_CONFIG();
            esp32_emac_config.interface = EMAC_DATA_INTERFACE_RMII;
            esp32_emac_config.clock_config.rmii.clock_mode = EMAC_CLK_OUT;
            esp32_emac_config.clock_config.rmii.clock_gpio = 13;
            esp_eth_mac_t *mac = esp_eth_mac_new_esp32(&esp32_emac_config, &mac_config);


SPI-Ethernet モジュール
^^^^^^^^^^^^^^^^^^^^^^^

.. highlight:: c

::

    eth_mac_config_t mac_config = ETH_MAC_DEFAULT_CONFIG();      // apply default common MAC configuration
    eth_phy_config_t phy_config = ETH_PHY_DEFAULT_CONFIG();      // apply default PHY configuration
    phy_config.phy_addr = CONFIG_ETHERNET_PHY_ADDR;              // alter the PHY address according to your board design
    phy_config.reset_gpio_num = CONFIG_ETHERNET_PHY_RST_GPIO;    // alter the GPIO used for PHY reset
    // Install GPIO interrupt service (as the SPI-Ethernet module is interrupt-driven)
    gpio_install_isr_service(0);
    // SPI bus configuration
    spi_device_handle_t spi_handle = NULL;
    spi_bus_config_t buscfg = {
        .miso_io_num = CONFIG_ETHERNET_SPI_MISO_GPIO,
        .mosi_io_num = CONFIG_ETHERNET_SPI_MOSI_GPIO,
        .sclk_io_num = CONFIG_ETHERNET_SPI_SCLK_GPIO,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
    };
    ESP_ERROR_CHECK(spi_bus_initialize(CONFIG_ETHERNET_SPI_HOST, &buscfg, 1));
    // Configure SPI device
    spi_device_interface_config_t spi_devcfg = {
        .mode = 0,
        .clock_speed_hz = CONFIG_ETHERNET_SPI_CLOCK_MHZ * 1000 * 1000,
        .spics_io_num = CONFIG_ETHERNET_SPI_CS_GPIO,
        .queue_size = 20
    };
    /* dm9051 ethernet driver is based on spi driver */
    eth_dm9051_config_t dm9051_config = ETH_DM9051_DEFAULT_CONFIG(CONFIG_ETHERNET_SPI_HOST, &spi_devcfg);
    dm9051_config.int_gpio_num = CONFIG_ETHERNET_SPI_INT_GPIO;
    esp_eth_mac_t *mac = esp_eth_mac_new_dm9051(&dm9051_config, &mac_config);
    esp_eth_phy_t *phy = esp_eth_phy_new_dm9051(&phy_config);


.. note::
    * SPI-Ethernet モジュール（例: DM9051）の MAC と PHY インスタンスを作成するとき、コンストラクタ関数は同じサフィックスである必要があります（例: `esp_eth_mac_new_dm9051` と `esp_eth_phy_new_dm9051`）。統合 PHY しか選べないためです。

    * SPI デバイス構成（`spi_device_interface_config_t`）は、他のイーサネットモジュールや特定 PCB の SPI タイミングに合わせて多少異なる場合があります。モジュールの仕様と ESP-IDF の例を確認してください。

.. tip::
    Espressif は、`esp-eth-drivers <https://github.com/espressif/esp-eth-drivers>`_ リポジトリで各種 SPI-Ethernet モジュール向けドライバーを提供しています。ドライバーはコンポーネントとして配布され、`ESP Component Registry <https://components.espressif.com/>`_ から利用できます。

ドライバーのインストール
------------------------

イーサネットドライバーをインストールするには、MAC と PHY のインスタンスを組み合わせ、:cpp:class:`esp_eth_config_t` に MAC/PHY 固有でない高レベル設定を行います。

* :cpp:member:`esp_eth_config_t::mac`: MAC 生成関数で作成したインスタンス（例: :cpp:func:`esp_eth_mac_new_esp32`）。

* :cpp:member:`esp_eth_config_t::phy`: PHY 生成関数で作成したインスタンス（例: :cpp:func:`esp_eth_phy_new_generic`）。

* :cpp:member:`esp_eth_config_t::check_link_period_ms`: イーサネットドライバーは OS タイマーでリンク状態を定期確認します。このフィールドで間隔（ミリ秒）を設定します。

* :cpp:member:`esp_eth_config_t::stack_input` または :cpp:member:`esp_eth_config_t::stack_input_info`: 多くの Ethernet IoT アプリケーションでは、ドライバーが受信したイーサネットフレームを上位層（TCP/IP スタックなど）へ渡します。このフィールドは受信フレーム処理関数を設定します。ドライバーインストール後、:cpp:func:`esp_eth_update_input_path` で実行時に更新できます。

* :cpp:member:`esp_eth_config_t::on_lowlevel_init_done` と :cpp:member:`esp_eth_config_t::on_lowlevel_deinit_done`: 低レベルハードウェアの初期化/終了時に呼ばれるフックを指定します。

ESP-IDF はマクロ :c:macro:`ETH_DEFAULT_CONFIG` でドライバーインストールの既定構成を提供します。

.. highlight:: c

::

    esp_eth_config_t config = ETH_DEFAULT_CONFIG(mac, phy); // apply default driver configuration
    esp_eth_handle_t eth_handle = NULL; // after the driver is installed, we will get the handle of the driver
    esp_eth_driver_install(&config, &eth_handle); // install driver

イーサネットドライバーにはイベント駆動モデルがあり、有用なイベントをユーザースペースへ送ります。イーサネットドライバーをインストールする前にイベントループを初期化してください。イベント駆動プログラミングの詳細は :doc:`ESP Event <../system/esp_event>` を参照してください。

.. highlight:: c

::

    /** Event handler for Ethernet events */
    static void eth_event_handler(void *arg, esp_event_base_t event_base,
                                  int32_t event_id, void *event_data)
    {
        uint8_t mac_addr[6] = {0};
        /* we can get the ethernet driver handle from event data */
        esp_eth_handle_t eth_handle = *(esp_eth_handle_t *)event_data;

        switch (event_id) {
        case ETHERNET_EVENT_CONNECTED:
            esp_eth_ioctl(eth_handle, ETH_CMD_G_MAC_ADDR, mac_addr);
            ESP_LOGI(TAG, "Ethernet Link Up");
            ESP_LOGI(TAG, "Ethernet HW Addr %02x:%02x:%02x:%02x:%02x:%02x",
                        mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);
            break;
        case ETHERNET_EVENT_DISCONNECTED:
            ESP_LOGI(TAG, "Ethernet Link Down");
            break;
        case ETHERNET_EVENT_START:
            ESP_LOGI(TAG, "Ethernet Started");
            break;
        case ETHERNET_EVENT_STOP:
            ESP_LOGI(TAG, "Ethernet Stopped");
            break;
        default:
            break;
        }
    }

    esp_event_loop_create_default(); // create a default event loop that runs in the background
    esp_event_handler_register(ETH_EVENT, ESP_EVENT_ANY_ID, &eth_event_handler, NULL); // register Ethernet event handler (to deal with user-specific stuff when events like link up/down happened)

イーサネットドライバーの開始
----------------------------

ドライバーインストール後、すぐにイーサネットを開始できます。

.. highlight:: c

::

    esp_eth_start(eth_handle); // start Ethernet driver state machine

.. _connect-driver-to-stack:

TCP/IP スタックへのドライバー接続
---------------------------------

ここまででイーサネットドライバーをインストールしました。OSI（Open System Interconnection）の観点では、まだレイヤー 2（データリンク層）にいます。リンク up/down の検出やユーザースペースでの MAC アドレス取得はできますが、IP アドレスの取得や HTTP リクエスト送信はできません。ESP-IDF で使う TCP/IP スタックは LwIP です。詳細は :doc:`LwIP <../../api-guides/lwip>` を参照してください。

イーサネットドライバーを TCP/IP スタックに接続する手順は次の 3 ステップです。

1. イーサネットドライバー用のネットワークインターフェースを作成する
2. ネットワークインターフェースをイーサネットドライバーにアタッチする
3. IP イベントハンドラーを登録する

ネットワークインターフェースの詳細は :doc:`Network Interface <esp_netif>` を参照してください。

.. highlight:: c

::

    /** Event handler for IP_EVENT_ETH_GOT_IP */
    static void got_ip_event_handler(void *arg, esp_event_base_t event_base,
                                     int32_t event_id, void *event_data)
    {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *) event_data;
        const esp_netif_ip_info_t *ip_info = &event->ip_info;

        ESP_LOGI(TAG, "Ethernet Got IP Address");
        ESP_LOGI(TAG, "~~~~~~~~~~~");
        ESP_LOGI(TAG, "ETHIP:" IPSTR, IP2STR(&ip_info->ip));
        ESP_LOGI(TAG, "ETHMASK:" IPSTR, IP2STR(&ip_info->netmask));
        ESP_LOGI(TAG, "ETHGW:" IPSTR, IP2STR(&ip_info->gw));
        ESP_LOGI(TAG, "~~~~~~~~~~~");
    }

    esp_netif_init()); // Initialize TCP/IP network interface (should be called only once in application)
    esp_netif_config_t cfg = ESP_NETIF_DEFAULT_ETH(); // apply default network interface configuration for Ethernet
    esp_netif_t *eth_netif = esp_netif_new(&cfg); // create network interface for Ethernet driver

    esp_netif_attach(eth_netif, esp_eth_new_netif_glue(eth_handle)); // attach Ethernet driver to TCP/IP stack
    esp_event_handler_register(IP_EVENT, IP_EVENT_ETH_GOT_IP, &got_ip_event_handler, NULL); // register user defined IP event handlers
    esp_eth_start(eth_handle); // start Ethernet driver state machine

.. warning::
    ユーザーの Ethernet/IP イベントハンドラーを登録する前に、イーサネットドライバーとネットワークインターフェースを完全に初期化することを推奨します。つまり、イーサネットドライバー開始の直前にイベントハンドラーを登録してください。この方法により、Ethernet/IP イベントがドライバーまたはネットワークインターフェースで先に処理され、ユーザーハンドラー実行時にシステムが期待どおりの状態になります。

.. _misc-operation-of-driver:

イーサネットドライバーのその他制御
----------------------------------

次の関数は、イーサネットドライバーインストール後にのみ呼び出してください。

* イーサネットドライバーの停止: :cpp:func:`esp_eth_stop`
* イーサネットデータ入力パスの更新: :cpp:func:`esp_eth_update_input_path`
* イーサネットドライバー属性の各種 get/set: :cpp:func:`esp_eth_ioctl`

.. highlight:: c

::

    /* get MAC address */
    uint8_t mac_addr[6];
    memset(mac_addr, 0, sizeof(mac_addr));
    esp_eth_ioctl(eth_handle, ETH_CMD_G_MAC_ADDR, mac_addr);
    ESP_LOGI(TAG, "Ethernet MAC Address: %02x:%02x:%02x:%02x:%02x:%02x",
             mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);

    /* get PHY address */
    int phy_addr = -1;
    esp_eth_ioctl(eth_handle, ETH_CMD_G_PHY_ADDR, &phy_addr);
    ESP_LOGI(TAG, "Ethernet PHY Address: %d", phy_addr);

.. _time-stamping:

.. only:: SOC_EMAC_IEEE1588V2_SUPPORTED

    EMAC ハードウェアタイムスタンプ
    -------------------------------

    EMAC のタイムスタンプにより、イーサネットフレームの送受信時刻を精密に追跡できます。ハードウェアタイムスタンプは Precision Time Protocol（PTP）などで重要で、ソフトウェアタイムスタンプのジッターや誤差を抑えます。ハードウェアに埋め込まれたタイムスタンプはソフトウェア層や処理オーバーヘッドによる遅延を避け、ナノ秒級精度を実現します。

    .. warning::

        タイムスタンプ関連 API は現在 **「試験的機能」** 状態です。将来のリリースで変更される可能性があります。

    EMAC でタイムスタンプを有効化し、時刻を取得・設定する基本手順を以下に示します。

    .. highlight:: c

    ::

        esp_eth_mac_t *mac;
        esp_eth_get_mac_instance(eth_hndl, &mac);

        // Enable hardware time stamping
        eth_mac_ptp_config_t ptp_cfg = ETH_MAC_ESP_PTP_DEFAULT_CONFIG();
        esp_eth_mac_ptp_enable(mac, &ptp_cfg);

        // Get current EMAC time
        eth_mac_time_t ptp_time;
        esp_eth_mac_get_ptp_time(mac, &ptp_time);

        // Set EMAC time
        ptp_time = {
            .seconds = 42,
            .nanoseconds = 0
        };
        esp_eth_mac_set_ptp_time(mac, &ptp_time);

    PTP モジュールは次のように構成できます。

    .. list::
        * :cpp:member:`eth_mac_ptp_config_t::clk_src`: PTP のクロック源。:cpp:type:`soc_periph_emac_ptp_clk_src_t` 列挙で提供されるクロック源のいずれかを選択します。

        * :cpp:member:`eth_mac_ptp_config_t::clk_src_period_ns`: PTP クロック源の周期（ナノ秒）。例: クロック源 40MHz なら周期は 25ns。

        * :cpp:member:`eth_mac_ptp_config_t::required_accuracy_ns`: PTP の要求精度（ナノ秒）。要求精度は PTP クロック源より粗くする必要があります。例: クロック源 40MHz（25ns 周期）なら要求精度 40ns。

        * :cpp:member:`eth_mac_ptp_config_t::roll_type`: サブ秒レジスタのロールオーバーモード（デジタルまたはバイナリ）。より精密な時刻同期のためバイナリロールオーバーを推奨します。

    送受信フレームのタイムスタンプは、受信パスでは登録した :cpp:member:`esp_eth_config_t::stack_input_info` の最終引数、送信パスでは :cpp:func:`esp_eth_transmit_ctrl_bufs` の ``ctrl`` 引数から取得できます。ユーザースペースでより扱いやすく得るには、L2 TAP の :ref:`Extended Buffer <esp_netif_l2tap_ext_buff>` 機構を使う方法があります。

    コールバックを登録し、発火させたい目標時刻を設定することで、精密な時刻にイベントをスケジュールできます。コールバックは ISR コンテキストから呼ばれるため、できるだけ短くしてください。

    .. highlight:: c

    ::

        // Register the callback function
        esp_eth_mac_set_target_time_cb(mac, ts_callback);

        // Set time when event is triggered
        eth_mac_time_t mac_target_time = {
            .seconds = 42,
            .nanoseconds = 0
        };
        esp_eth_mac_set_target_time(mac, &mac_target_time);

    また、PTP 同期時刻は GPIO の PPS（Pulse-Per-Second）信号で公開できます。外部デバイス同期、独立クロックドメインの整合、ESP32 シリーズ外の時間クリティカル処理に使える精密なハードウェア時刻基準です。名前のとおり PPS は既定で 1 秒に 1 回のパルスですが、:cpp:func:`esp_eth_mac_set_pps_out_freq` で PPS0 出力周波数を変えられます。コマンドは 0〜16384 の整数で、0 = 1PPS（狭パルス）、他は方形クロックです。クロック周波数は 2 の累乗で 16384 Hz 以下である必要があります。デジタルロールオーバーではビットの非線形トグルにより実効周波数は平均値になり（1 秒周期でデューティ比 50% でない）、バイナリロールオーバーでは当てはまりません。バイナリロールオーバーを推奨します。PPS は :cpp:func:`esp_eth_mac_set_pps_out_gpio` で GPIO 出力に構成できます。

    .. only:: esp32p4

        .. note::
            GPIO ピンへの PPS 信号出力は ESP32-P4 シリコンリビジョン 3 以降で利用できます。

.. _flow-control:

フロー制御
----------

MCU 上のイーサネットは RAM 容量の制約から、輻輳時に処理できるフレーム数に限界があります。送信側が受信側の処理能力を超える速度で送ることがあります。イーサネットのフロー制御は、受信ノードが送信側へ送信停止を要求し、受信側が追いつくまで待てるようにする仕組みです。その核心は IEEE 802.3x で定義されたポーズフレームです。

ポーズフレームはポーズコマンドを運ぶ特殊なイーサネットフレームで、EtherType は ``0x8808``、Control opcode は ``0x0001`` です。フルデュプレックスで動作するステーションのみがポーズフレームを送信できます。リンクの対端を一時停止したいときは、予約マルチキャストアドレス ``01-80-C2-00-00-01`` （48 ビット）へポーズフレームを送ります。ポーズフレームには要求するポーズ時間（2 バイト整数、``0`` から ``65535``）も含まれます。

イーサネットドライバーインストール後、フロー制御は既定で無効です。次のように有効化できます。

.. highlight:: c

::

    bool flow_ctrl_enable = true;
    esp_eth_ioctl(eth_handle, ETH_CMD_S_FLOW_CTRL, &flow_ctrl_enable);

ポーズフレーム能力は PHY がオートネゴシエーションで対向へ通知することを覚えておいてください。イーサネットドライバーはリンク両端がサポートするときだけポーズフレームを送信します。

.. -------------------------------- Examples -----------------------------------

アプリケーション例
------------------

  * :example:`ethernet/basic` はイーサネットドライバーの使い方を示します。ドライバーインストール、`esp_netif` へのアタッチ、DHCP リクエスト、ping 可能な IP アドレスの取得を含みます。

  * :example:`ethernet/iperf` は iPerf でスループット/帯域を測定するイーサネット機能の使い方を示します。

  * :example:`ethernet/ptp` はイーサネット上で Precision Time Protocol（PTP）による時刻同期の使い方を示します。

  * :example:`network/vlan_support` は VLAN あり/なしを含む、イーサネット上の仮想ネットワークインターフェースの作成方法を示します。

  * :example:`network/sta2eth` は Wi-Fi ステーションとイーサネットや USB などの有線インターフェースで 1 対 1 ブリッジを作成する方法を示します。

  * :example:`network/simple_sniffer` は Wi-Fi とイーサネットをスニファーモードで使い、パケットを PCAP 形式で保存する方法を示します。

  * :example:`network/eth2ap` はイーサネットポートと Wi-Fi AP インターフェース間でパケットを転送するブリッジの実装方法を示します。TCP/IP スタックを初期化せず、{IDF_TARGET_NAME} でイーサネットと Wi-Fi の 1 対多接続を作成します。

  * :example:`network/bridge` は LwIP IEEE 802.1D ブリッジで MAC アドレスに基づき複数ネットワークセグメント間でイーサネットフレームを転送する方法を示します。

  * 多くのプロトコル例はイーサネットでも動作します: :example:`protocols`。

.. ------------------------------ Advanced Topics -------------------------------

.. _advanced-topics:

高度なトピック
--------------

.. _internal-emac-light-sleep-policy:

.. only:: SOC_EMAC_SUPPORT_SLEEP_RETENTION

    内蔵 EMAC の Light-sleep ポリシー
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    :cpp:func:`esp_eth_mac_new_esp32` を呼ぶ前に :cpp:member:`eth_esp32_emac_config_t::sleep_mode` で内蔵 MAC の Light-sleep 動作を選択します。チップが Light-sleep に入ったときの挙動を記述します。自動 Light-sleep を有効にはしません。

    .. list::

        * :cpp:enumerator:`EMAC_SLEEP_MODE_NO_SLEEP` は EMAC レジスタをバックアップせず、リテンションメモリも割り当てません。接続電源ドメインを分離したターゲットでは、MAC オブジェクトが存在する間 ``ESP_PD_DOMAIN_CNNT`` へ電源を供給し続けるため、EMAC は Light-sleep をまたいで状態を保持できますが、スリープ電流は高くなります。
        * :cpp:enumerator:`EMAC_SLEEP_MODE_ALLOW_PD` は Light-sleep のために EMAC を停止し、レジスタをバックアップしてウェイクアップ時に復元します。ウェイクアップ時、レジスタ復元前に **すべてのクロックが稼働した状態で** ソフトウェアリセットを完了する必要があります。このモードでは、リテンション復元シーケンス中も利用可能な外部参照クロック (:cpp:enumerator:`EMAC_CLK_EXT_IN`) を伴う RMII が必要です。RMII クロック入力以外では :cpp:func:`esp_eth_mac_new_esp32` はこのモードを拒否します。``CONFIG_PM_POWER_DOWN_PERIPHERAL_IN_LIGHT_SLEEP`` も必要です。
        :SOC_PM_SUPPORT_EMAC_WAKEUP: * :cpp:enumerator:`EMAC_SLEEP_MODE_MAC_WAKE_ON_LAN` keeps ``ESP_PD_DOMAIN_CNNT`` powered and in active mode for as long as the MAC object exists, and enables EMAC as a Light-sleep wakeup source. On Light-sleep entry the retention sequence stops the transmit path, enables magic-packet detection, and places EMAC in power-down mode so the MAC can decode a magic packet and wake the chip. On wakeup it leaves power-down. The receive clock must keep running during Light-sleep. Since light-sleep powers down the PLLs, high speed clocks generated by the {IDF_TARGET_NAME} stops. Therefore use RMII with an external reference clock (:cpp:enumerator:`EMAC_CLK_EXT_IN`), or MII/RGMII where the PHY supplies the receive clock from its own reference. :cpp:func:`esp_eth_mac_new_esp32` rejects RMII clock output for this mode. ``CONFIG_PM_POWER_DOWN_PERIPHERAL_IN_LIGHT_SLEEP`` is also required.
        :not SOC_PM_SUPPORT_EMAC_WAKEUP: * :cpp:enumerator:`EMAC_SLEEP_MODE_MAC_WAKE_ON_LAN` is not supported on {IDF_TARGET_NAME}. Selecting this mode results in an error and :cpp:func:`esp_eth_mac_new_esp32` returns ``NULL``.

    .. only:: esp32s31

        .. note::
            :cpp:enumerator:`EMAC_SLEEP_MODE_MAC_WAKE_ON_LAN` can receive the magic packet only on {IDF_TARGET_SOC_CNNT_GPIO_RANGE}. Light-sleep powers down the TOP domain, so the alternate IO MUX pins for the receive path are not operational. Assign the receive signals to this range: RMII ``REF_CLK``, ``CRS_DV``, ``RXD0`` and ``RXD1``, or RGMII ``RX_CLK``, ``RX_CTL`` and ``RXD0`` to ``RXD3``.

    :c:macro:`ETH_ESP32_EMAC_DEFAULT_CONFIG` selects ``NO_SLEEP`` by default. Applications can explicitly select another supported mode::

        eth_esp32_emac_config_t emac_config = ETH_ESP32_EMAC_DEFAULT_CONFIG();
        emac_config.sleep_mode = EMAC_SLEEP_MODE_ALLOW_PD;

    ``CONFIG_PM_ENABLE`` 時、MAC 開始中はすべてのスリープモードが同じ ``ESP_PM_APB_FREQ_MAX`` ロックを保持します。CSR/DMA バスクロックをサポートされる DFS ノードに保ち、インターフェース稼働中の自動 Light-sleep をブロックします。MAC 停止（フォールバックとして deinit）でロック解放します。:cpp:func:`esp_light_sleep_start` はこのロックでゲートされません。:cpp:member:`eth_esp32_emac_config_t::sleep_mode` でそのスリープをまたぐ EMAC 保持方法を選びます。

    これらのポリシーは Light-sleep に適用されます。Deep-sleep をまたいでイーサネットドライバーインスタンスは保持しません。外部 PHY の電源ポリシーは別途扱ってください。

    Light-sleep で GPIO/IOMUX ドメインも電源オフされる場合、PHY リセットピンのグリッチを防ぐため :cpp:member:`eth_phy_config_t::hold_reset_gpio` を有効にしてください。ホールドはパニックリセット後も残ります。PHY 構成の warning を参照してください。

    .. note::
        EMAC が :cpp:enumerator:`EMAC_SLEEP_MODE_NO_SLEEP` で CNNT 電源ドメインが Light-sleep 中も上がっていても、GPIO/IOMUX ドメインが電源オフされる場合は PHY リセットピンをホールドする必要があります。

.. _custom-phy-driver:

カスタム PHY ドライバー
^^^^^^^^^^^^^^^^^^^^^^^

PHY メーカーは多数あり、豊富なチップラインナップがあります。ESP-IDF は ``Generic PHY`` およびいくつかの特定 PHY をサポートしますが、価格・機能・在庫などの理由で要件を満たさない場合もあります。

幸い、EMAC と PHY 間の管理インターフェースは IEEE 802.3 第 22.2.4 節 Management Functions で標準化されています。いわゆる「MII Management Interface」で PHY を制御し状態を取得する規定があります。管理レジスタ群でチップ動作、リンク属性、オートネゴシエーション構成などを制御します。この基本管理機能は ESP-IDF の :component_file:`esp_eth/src/phy/esp_eth_phy_802_3.c` が担うため、新しいカスタム PHY チップドライバーの作成は比較的容易です。

.. note::
    PHY データシートは必ず確認してください。IEEE 802.3 第 22.2.4 に準拠しない PHY もあります。カスタム PHY ドライバーは作れますが、手間は増えます。PHY 管理関数をすべて定義する必要があります。

ESP-IDF イーサネットドライバーが必要とする PHY 管理機能の大半は :component_file:`esp_eth/src/phy/esp_eth_phy_802_3.c` でカバーされます。ただし次はチップ固有の管理関数が必要になることがあります。

    * リンク状態（ほぼ常にチップ固有）
    * チップ初期化（必須ではないが、想定チップを使っていることを確認するためカスタマイズを推奨）
    * チップ固有機能の構成

**カスタム PHY ドライバー作成の手順:**

1. PHY データシートに基づきベンダー固有のレジスタレイアウトを定義する
2. 派生 PHY 管理オブジェクト情報構造体を用意する

    * 少なくとも親 IEEE 802.3 の :cpp:class:`phy_802_3_t` オブジェクトを含める
    * 必要に応じて非 IEEE 802.3 やカスタム機能用の追加変数を含める

3. チップ固有の管理コールバック関数を定義する
4. 親 IEEE 802.3 オブジェクトを初期化し、チップ固有コールバックを再割り当てする

カスタム PHY ドライバー実装が完了したら、`ESP Component Registry <https://components.espressif.com/>`_ で他ユーザーと共有することを検討してください。

.. _ethernet-sublayer:

イーサネットサブレイヤー
^^^^^^^^^^^^^^^^^^^^^^^^

イーサネットサブレイヤーは、1 つの物理イーサネットドライバー（``esp_eth_handle_t``）と 1 つ以上の ``esp_netif`` インスタンスの間に置けるオプションの層です。ドライバー RX 入力パスを所有し、Ethernet イベントをアタッチされたインターフェースへ配布し、802.1Q VLAN のマルチプレックス/デマルチプレックスなど途中のフレーム処理を行えます。

.. note::
    イーサネットサブレイヤーは **試験的** 機能です。利用するには ``CONFIG_IDF_EXPERIMENTAL_FEATURES`` と ``CONFIG_ETH_SUBLAYER_SUPPORT`` を有効にしてください。API は活発に開発中で、将来の ESP-IDF リリースで非推奨期間なしに変更される可能性があります。

アーキテクチャの詳細、構成、使用ガイダンスは :component_file:`esp_eth/src/sublayer/README.md` を参照してください。

動作デモは :example:`ethernet/sublayer` にあり、タグなし ``esp_netif`` とタグ付き VLAN ``esp_netif`` で 1 つのイーサネットドライバーを共有します。

.. ---------------------------- API リファレンス ----------------------------------

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_eth.html>`_

