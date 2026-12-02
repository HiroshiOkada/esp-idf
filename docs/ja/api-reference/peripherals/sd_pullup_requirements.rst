SD プルアップ要件
=================

:link_to_translation:`en:[English]`

Espressif のハードウェア製品は複数の用途向けに設計されており、ピンのプル状態を用途ごとに変える必要がある場合があります。そのため、特定製品の特定ピンでは、SD バスに必要なプルアップを提供するようプル状態を調整する必要があります。

SD プルアップ要件は、{IDF_TARGET_NAME} が SPI または SDMMC コントローラーで SD カードと通信する場合に適用されます。SD カードが SPI モードまたは 1 ビット SD モードで動作するとき、SD バスの CMD ラインと DATA（DAT0～DAT3）ラインは 10 kΩ 抵抗でプルアップする必要があります。SD カードと SDIO デバイスも、上記ライン（ホストに接続されているかどうかにかかわらず）すべてにプルアップを置き、誤った状態に入らないようにする必要があります。

.. only:: esp32

    既定では、フラッシュ電圧が 3.3 V の場合、MTDI ブートストラップピンは DAT2 ラインのプルアップと両立しません。詳細は下記の :ref:`mtdi_strapping_pin` を参照してください。

.. todo::

   Add a diagram of the bus lines and pullups

この文書の構成は次のとおりです。

- Espressif 製品の既定プル状態と SD バス要件との :ref:`compatibility_overview_espressif_hw_sdio` 互換性の概要
- :ref:`sdio_solutions` — 互換性問題の解決案
- :ref:`related_info_sdio` — その他の関連情報


.. _compatibility_overview_espressif_hw_sdio:

互換性の概要
------------

この節では、SDIO（Secure Digital Input Output）利用時に起こりうる互換性問題の概要を示します。SD バスはプルアップ接続が必要なため、ホスト（マスター）かスレーブ（デバイス）かに関わらず解決すべき問題です。各問題には対応する解決策へのリンクがあります。ホストとデバイスで解決策が異なる場合があります。


.. only:: esp32

    システムオンチップ（SoC）
    ^^^^^^^^^^^^^^^^^^^^^^^^

    - ESP32（D2WD 版を除く。`ESP32 データシート <https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf>`_ 参照）:

        - :ref:`sd_pull-up_no_pull-ups`
        - 3.3 V フラッシュチップモデルでは :ref:`strapping_conflicts_dat2`

    - ESP32-D2WD:

        - :ref:`sd_pull-up_no_pull-ups`
        - :ref:`no_pull-up_on_gpio12`

.. only:: SOC_SDMMC_USE_GPIO_MATRIX

    システムオンチップ（SoC）
    ^^^^^^^^^^^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} の SDMMC ホストコントローラーでは、SD インタフェース信号に任意の GPIO を使えます。ただし、ストラップ GPIO、内部弱プルダウン付き GPIO、ほかの用途でよく使う GPIO の使用は避け、競合を防ぐことを推奨します。

    .. only:: esp32s3

        - GPIO0（ストラップピン）
        - GPIO45、GPIO46（ストラップピン、内部弱プルダウン）
        - GPIO26～GPIO32（SPI フラッシュおよび PSRAM でよく使用）
        - GPIO33～GPIO37（オクタル SPI フラッシュまたはオクタル PSRAM 搭載チップ・モジュール使用時）
        - GPIO43、GPIO44（既定で UART0 に使用）
        - GPIO19、GPIO20（既定で USB に使用）


.. only:: esp32

    システムインパッケージ（SiP）
    ^^^^^^^^^^^^^^^^^^^^^^^^^

    - ESP32-PICO-D4:

        - :ref:`sd_pull-up_no_pull-ups`
        - :ref:`strapping_conflicts_dat2`


    モジュール
    ^^^^^^^

    - ESP32-WROOM-32 シリーズ（ESP32-WROOM-32、ESP32-WROOM-32D、ESP32-WROOM-32U、ESP32-SOLO-1 を含む）

        - :ref:`sd_pull-up_no_pull-ups`
        - :ref:`strapping_conflicts_dat2`

    - ESP32-WROVER シリーズ（ESP32-WROVER、ESP32-WROVER-I を含む）

        - :ref:`sd_pull-up_no_pull-ups`

    - ESP32-WROVER-B シリーズ（ESP32-WROVER-B、ESP32-WROVER-IB を含む）

        - :ref:`sd_pull-up_no_pull-ups`
        - :ref:`strapping_conflicts_dat2`

    - ESP32-WROVER-E シリーズ（ESP32-WROVER-E、ESP32-WROVER-IE を含む）

        - :ref:`sd_pull-up_no_pull-ups`
        - :ref:`strapping_conflicts_dat2`


.. only:: esp32

    .. _sdio_dev_kits:

    開発ボード
    ^^^^^^^^^^

    - ESP32-PICO-KIT（PICO-KIT v4.1、v4.0、v3 を含む）

        - :ref:`sd_pull-up_no_pull-ups`
        - :ref:`strapping_conflicts_dat2`
        - :ref:`gpio2_strapping_pin`

    - ESP32-DevKitC（ESP32-DevKitC v4、v2 を含む）

        - :ref:`sd_pull-up_no_pull-ups`
        - :ref:`strapping_conflicts_dat2`
        - :ref:`gpio2_strapping_pin`

    - ESP-WROVER-KIT

        - 必要なプルアップは実装済み
        - :ref:`pull-up_conflicts_on_gpio13` （v4.1、v3、v2、v1）
        - :ref:`strapping_conflicts_dat2` （v4.1、v2、v1）
        - :ref:`gpio2_strapping_pin` （v2、v1）

        ESP-WROVER-KIT のバージョンは、搭載モジュールで判断できます。

        - v4.1 は ESP32-WROVER-B
        - v3 は ESP32-WROVER
        - v1 と v2 は ESP32-WROOM-32

    - ESP32-LyraTD-MSC

        - 必要なプルアップは実装済み
        - :ref:`strapping_conflicts_dat2`

    - ESP32-LyraT

        - 必要なプルアップは実装済み
        - :ref:`pull-up_conflicts_on_gpio13`

.. only:: esp32s3

    .. _sdio_dev_kits:

    開発ボード
    ^^^^^^^^^^

    - ESP32-S3-DevKitC-1

        - :ref:`sd_pull-up_no_pull-ups`

    - ESP32-S3-USB-OTG

        - 1 ライン／4 ライン SD モードまたは SPI モードで使用可能です。
        - GPIO33～38 に必要なプルアップが実装されています。

    - ESP32-S3-EYE

        - 1 ライン SD モードに限定されています。
        - GPIO38～40 に必要なプルアップが実装されています。

.. only:: SOC_SDIO_SLAVE_SUPPORTED

    非 Espressif ホスト
    ^^^^^^^^^^^^^^^^^^^

    SDIO ホストが SD バス信号すべてに必要なプルアップを提供していることを確認してください。


.. _sdio_solutions:

解決策
------

.. _sd_pull-up_no_pull-ups:

プルアップなし
^^^^^^^^^^^^^^

.. only:: esp32 or esp32s3

    プルアップのない開発ボードを使う場合:

    - ホストとスレーブが別ボードの場合、プルアップ付きボードに片方を替えます。Espressif 製でプルアップ付きの開発ボード一覧は :ref:`sdio_dev_kits` を参照してください。
    - プルアップが必要な各ピンを VDD へ 10 kΩ 抵抗経由で接続し、外部プルアップを追加します。

.. only:: not esp32 and not esp32s3

    プルアップのない開発ボードを使う場合:

    - ホストとスレーブが別ボードの場合、プルアップ付きボードに片方を替えます。
    - プルアップが必要な各ピンを VDD へ 10 kΩ 抵抗経由で接続し、外部プルアップを追加します。

.. only:: esp32

    .. _pull-up_conflicts_on_gpio13:

    GPIO13 のプルアップ競合
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^

    デバイスの DAT3 が正しくプルアップされていない場合、次の選択肢があります。

    - 1 ビット SD モードを使い、デバイスの DAT3 を VDD に接続する
    - SPI モードを使う
    - GPIO13 ピンに次のいずれかを行う:

        - プルダウン抵抗を外す
        - 5 kΩ 未満（2 kΩ 推奨）のプルアップ抵抗を追加する
        - 1 ビット SD モードではホストでプルアップするか、VDD の 3.3 V で HIGH にする


    .. _strapping_conflicts_dat2:

    ブートストラップと SDIO の DAT2 競合
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ESP32 のブートストラップ要件と SDIO プロトコルには競合があります。詳細は :ref:`mtdi_strapping_pin` を参照してください。

    競合を解消するには次の選択肢があります。

    1. （推奨）フラッシュ電圧選択 eFuse を焼く。内部レギュレータ出力を 3.3 V に恒久的に設定し、GPIO12 はブートストラップピンとして使われません。その後 GPIO12 にプルアップ抵抗を接続します。

    .. warning::

        eFuse の焼き込みは元に戻せません。上の一覧は古くなっている可能性があるため、焼き込むモジュールが 3.3 V フラッシュチップであることを https://www.espressif.com/ の情報で必ず確認してください。1.8 V フラッシュチップのモジュールで 3.3 V 用 eFuse を焼くと、モジュールは動作しなくなります。

    焼き込みが必要な場合は、ESP-IDF ディレクトリで ``espefuse`` ツールを使い次を実行します。

    .. code-block:: bash

        espefuse set-flash-voltage 3.3V

    このコマンドは ``XPD_SDIO_TIEH``、``XPD_SDIO_FORCE``、``XPD_SDIO_REG`` の eFuse を焼きます。3 つとも値 1 になると、内部 VDD_SDIO フラッシュ電圧レギュレータは恒久的に 3.3 V に設定されます。成功すると次のログが表示されます。

    .. code-block:: bash

        espefuse v5.0.2
        Connecting....

        === Run "set-flash-voltage" command ===
        Enable internal flash voltage regulator (VDD_SDIO) to 3.3V.
        The following eFuses are burned: XPD_SDIO_FORCE, XPD_SDIO_REG, XPD_SDIO_TIEH.
        VDD_SDIO setting complete.

        Check all blocks for burn...
        idx, BLOCK_NAME,          Conclusion
        [00] BLOCK0               is not empty
                (written ): 0x0000000400182226000004320000a8b0002bc8f09e47e69800000000
                (to write): 0x00000000000000000001c00000000000000000000000000000000000
                (coding scheme = NONE)
        .
        This is an irreversible operation!
        Type 'BURN' (all capitals) to continue.
        BURN
        BURN BLOCK0  - OK (write block == read block)
        Reading updated eFuses...
        Successful.

    eFuse の状態を確認するには次を実行します。

    .. code-block:: none

        idf.py efuse-summary

    自動フラッシュスクリプトから実行する場合は、スタンドアロンの eFuse ツール ``espefuse`` の利用を推奨します。確認なしで焼く ``--do-not-confirm`` オプションもあります。

    詳細は **{IDF_TARGET_NAME} テクニカルリファレンスマニュアル** [`PDF <{IDF_TARGET_TRM_EN_URL}#efuse>`__] を参照してください。

    2. **1 ビット SD モードまたは SPI モードを使う場合**、DAT2 ピンを切断し HIGH にプルアップされていることを確認します。次の方法があります。

    - ホストの DAT2 を浮かせ、スレーブの DAT2 を VDD に直接接続する。
    - スレーブ側で ``SDIO_SLAVE_FLAG_DAT2_DISABLED`` オプション付きファームウェアをビルドし、デバイスを再フラッシュする。このオプションは DAT2 ライン上のスレーブ検出を避けます。4 ビット SD モードは標準 CCCR ではサポートされなくなりますが、ホストはそれを知りません。ホスト側で 4 ビット SD モードの使用を無効にする必要があります。


    .. _no_pull-up_on_gpio12:

    GPIO12 にプルアップがない
    ^^^^^^^^^^^^^^^^^^^^^^^^^^

    モジュールは SDIO プロトコルと互換性があります。GPIO12 を 10 kΩ 抵抗経由で VDD に接続するだけです。


    .. _gpio2_strapping_pin:

    ダウンロードモードが動作しない（軽微な問題）
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    SD プルアップ要件どおり GPIO2 が HIGH にプルアップされていると、GPIO2 はブートストラップピンのため LOW である必要があり、ダウンロードモードに入れません。

    次の解決策があります。

    - GPIO0 と GPIO2 をジャンパで短絡するボードでは、ジャンパをセットし、オートリセット回路がダウンロードモード入り前に GPIO0 とともに GPIO2 を LOW にします。
    - GPIO2 に部品（プルダウン抵抗や LED など）が接続されているボードでは、開発ボードの回路図で GPIO2 への接続を確認してください。

        - **LED** は多くの場合動作に影響しません。
        - **プルダウン抵抗** は DAT0 信号の妨げになり得るため、外す必要があります。

    上記で解決しない場合、ホストかスレーブのどちらの GPIO2 プルアップが影響しているか特定し、該当プルアップを外してください。


.. only:: esp32

    .. _related_info_sdio:

    関連情報
    --------

    .. _mtdi_strapping_pin:

    MTDI ストラップピン
    ^^^^^^^^^^^^^^^^^^^

    MTDI（GPIO12）はブートストラップピンとして、内部レギュレータ（VDD_SDIO）の出力電圧を選択します。このピンには内部プルダウンがあり、未接続だと起動時に LOW と読み取られ、既定の 3.3 V 動作が選ばれます。

    1.8 V フラッシュを使う ESP32 モジュール（ESP32-WROVER、ESP32-WROVER-I など）では GPIO12 にプルアップがあります。3.3 V フラッシュのモジュールには GPIO12 のプルアップがなく、ピンは内部でわずかにプルダウンされます。

    SD カード動作用に GPIO12 にプルアップを追加する際は次を考慮してください。

    - 内部レギュレータ（VDD_SDIO）でフラッシュを給電しないボードでは、GPIO12 を HIGH にプルアップできます。
    - 1.8 V フラッシュチップのボードでは、リセット時に GPIO12 を HIGH にする必要があります。これは SD カード動作と完全に両立します。
    - 内部レギュレータと 3.3 V フラッシュチップを使うボードでは、リセット時に GPIO12 を LOW にする必要があります。これは SD カード動作と両立しません。Espressif ボードと SD カード動作の互換性の参考情報は :ref:`compatibility_overview_espressif_hw_sdio` を参照してください。


    内部プルアップとストラップ要件
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    外部抵抗の使用が常に望ましいです。ただし Espressif 製品には内部の弱プルアップ／プルダウンがあり、外部の代わりに有効化して使えます。この方法では SDIO 通信の信頼性は保証できない点に注意してください。

    それでも、内部プルアップとストラップ要件の情報は有用です。Espressif ハードウェア製品では、CMD および DATA ピンに異なる弱内部プルアップ／プルダウンが接続されています。下表は CMD および DATA ピンの既定のプルアップ／プルダウン状態を示します。

    表の略語:

    - **WPU**: SoC 内部の弱プルアップ
    - **WPD**: SoC 内部の弱プルダウン
    - **PU**: Espressif モジュール内（SoC 外）のプルアップ

    .. list-table:: CMD および DATA ピンの既定プルアップ／プルダウン状態
       :widths: 25 25 25 25
       :header-rows: 1

       * - GPIO 番号
         - ピン名
         - 起動時状態
         - ストラップ要件
       * - **15**
         - CMD
         - WPU
         -
       * - **2**
         - DAT0
         - WPD
         - ダウンロードモード用 LOW
       * - **4**
         - DAT1
         - WPD
         -
       * - **12**
         - DAT2
         - 1.8 V フラッシュは PU、3.3 V フラッシュは WPD
         - 1.8 V フラッシュは HIGH、3.3 V フラッシュは LOW
       * - **13**
         - DAT3
         - WPU
         -

.. only:: not esp32

    .. _related_info_sdio:

    関連情報
    --------

    内部プルアップとストラップ要件
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    外部抵抗の使用が常に望ましいです。ただし Espressif 製品には内部の弱プルアップ／プルダウンがあり、外部の代わりに有効化して使えます。この方法では SDIO 通信の信頼性は保証できない点に注意してください。

    一般に、ストラップピンを SDIO 用途に流用することは推奨されません。SD とストラップのプルアップ／プルダウン要件が衝突する可能性があります。{IDF_TARGET} のストラップピンはデータシートを参照してください。
