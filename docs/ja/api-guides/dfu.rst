USB 経由のデバイスファームウェアアップグレード
==============================================

:link_to_translation:`en:[English]`

.. only:: not SOC_USB_SERIAL_JTAG_SUPPORTED

    通常、{IDF_TARGET_NAME} のファームウェアはチップのシリアルポート経由で書き込みます。シリアルポート書き込みには USB シリアル変換チップ（CP210x や FTDI など）を {IDF_TARGET_NAME} に接続する必要があります。詳細は :doc:`../get-started/establish-serial-connection` を参照してください。{IDF_TARGET_NAME} には USB OTG ペリフェラルがあり、USB 経由でホストに直接接続できます（USB シリアル変換チップは不要です）。

.. only:: SOC_USB_SERIAL_JTAG_SUPPORTED

    通常、{IDF_TARGET_NAME} のファームウェアはチップのシリアルポートまたは USB_SERIAL_JTAG 経由で書き込みます（詳細は :doc:`../get-started/establish-serial-connection`）。{IDF_TARGET_NAME} には USB OTG ペリフェラルもあり、USB デバイスファームウェアアップグレード経由でホストに直接接続できます。

.. only:: esp32s3

    既定では :doc:`usb-serial-jtag-console` モジュールが {IDF_TARGET_NAME} の内部 USB PHY に接続され、USB OTG ペリフェラルは外部 USB PHY を接続した場合のみ使えます。DFU は USB OTG 経由で提供されるため、この構成では内部 PHY 経由では使えません。

    ただし、``USB_PHY_SEL`` eFuse を焼くことで、内部 USB PHY を USB_SERIAL_JTAG ではなく USB OTG に恒久的に切り替えられます。USB_SERIAL_JTAG と USB OTG の詳細は *{IDF_TARGET_NAME} テクニカルリファレンスマニュアル* [`PDF <{IDF_TARGET_TRM_EN_URL}>`__] を参照してください。

    USB OTG 実装の実例は、USB OTG 向けに設計された `ESP32-S3-USB-OTG <https://documentation.espressif.com/esp-dev-kits/en/latest/esp32s3/esp32-s3-usb-otg/index.html>`_ 開発ボードを参照してください。

デバイスファームウェアアップグレード（DFU）は、ユニバーサルシリアルバス（USB）経由で {IDF_TARGET_NAME} のファームウェアを直接アップグレードする仕組みです。ただし、セキュアブートまたはフラッシュ暗号化を有効にすると ROM 内の USB-OTG USB スタックが無効になり、そのポート上のシリアルエミュレーションまたは DFU による更新はできません。

- DFU のソフトウェア要件は、はじめにガイドの :ref:`get-started-get-prerequisites` で説明しています。
- セクション :ref:`api_guide_dfu_build` では ESP-IDF で DFU 用ファームウェアをビルドする方法を説明します。
- セクション :ref:`api_guide_dfu_flash` ではファームウェアの書き込みを扱います。


USB 接続
--------------

.. only:: esp32p4 or esp32s31

    {IDF_TARGET_NAME} は USB D+ と D- 信号を専用ピンへルーティングします。USB デバイスとして動作させるには、これらのピンを USB バスに接続する必要があります（Micro-B コネクタ、USB-C コネクタ、または標準 A プラグへの直接接続など）。

.. only:: esp32s2 or esp32s3

    {IDF_TARGET_NAME} の内部 USB PHY（トランシーバ）に必要な接続は次の表のとおりです。

    .. list-table::
       :header-rows: 1
       :widths: 25 20

       * - GPIO
         - USB

       * - 20
         - D+（緑）

       * - 19
         - D-（白）

       * - GND
         - GND（黒）

       * - +5V
         - +5V（赤）

.. warning::

    ケーブルによっては色が非標準で、一部ドライバは D+ と D- を入れ替えても動作します。デバイスが検出されない場合は D+ と D- の接続を入れ替えて試してください。

.. note::

    {IDF_TARGET_NAME} チップは DFU デバイスとして検出され書き込む前にブートローダーモードである必要があります。ブートローダーモードへの入り方は `Boot Mode Selection <https://docs.espressif.com/projects/esptool/en/latest/{IDF_TARGET_PATH_NAME}/advanced-topics/boot-mode-selection.html#select-bootloader-mode>`_ を参照してください。


.. _api_guide_dfu_build:

DFU イメージのビルド
--------------------

次のコマンドで、プロジェクトの ``build`` ディレクトリに ``dfu.bin`` という DFU イメージが作成されます。::

    idf.py dfu

.. note::

    ``idf.py dfu`` を実行する前に ``idf.py set-target`` でターゲットチップを設定するのを忘れないでください。そうでなければ別チップ用イメージが作られるか、``unknown target 'dfu'`` のようなエラーになります。


.. _api_guide_dfu_flash:

DFU イメージの書き込み
----------------------

次のコマンドで DFU イメージを {IDF_TARGET_NAME} にダウンロードします。::

    idf.py dfu-flash

このコマンドは `dfu-util <http://dfu-util.sourceforge.net/>`_ に依存します。``dfu-util`` のインストールは :ref:`get-started-get-prerequisites` を参照してください。``dfu-util`` は :ref:`api_guide_dfu_flash_win` 用の追加設定、または :ref:`api_guide_dfu_flash_udev` の設定が必要です。macOS では追加設定なしで ``dfu-util`` を使えるはずです。

同じチップのボードが複数接続されている場合は ``idf.py dfu-list`` で利用可能なデバイスを一覧できます。例::

    Found Runtime: [303a:0002] ver=0723, devnum=4, cfg=1, intf=2, path="1-10", alt=0, name="UNKNOWN", serial="0"
    Found Runtime: [303a:0002] ver=0723, devnum=6, cfg=1, intf=2, path="1-2", alt=0, name="UNKNOWN", serial="0"

そのため、``--path`` 引数で書き込むデバイスを選べます。上記のデバイスは次のコマンドで個別に書き込めます。::

    idf.py dfu-flash --path 1-10
    idf.py dfu-flash --path 1-2

.. note::

    ベンダー ID とプロダクト ID は ``idf.py set-target`` で選んだチップターゲットに基づき設定され、``idf.py dfu-flash`` 呼び出し時に選択できません。

:ref:`api_guide_dfu_flash_errors` とその対処を参照してください。


.. _api_guide_dfu_flash_udev:

Udev ルール（Linux のみ）
-------------------------

Udev は Linux カーネル用のデバイスマネージャです。チップへアクセスするために ``sudo`` なしで ``dfu-util`` （および ``idf.py dfu-flash``）を実行できます。

次の内容でファイル ``/etc/udev/rules.d/40-dfuse.rules`` を作成します。::

    SUBSYSTEMS=="usb", ATTRS{idVendor}=="303a", ATTRS{idProduct}=="00??", GROUP="plugdev", MODE="0666"

.. note::

    コマンド ``groups`` の出力を確認してください。上記で指定した `GROUP` のメンバーである必要があります。目的に応じて既存のグループ（例: 一部システムの `plugdev` の代わりの `uucp`）を使うか、新しいグループを作成できます。

設定を反映するにはコンピュータを再起動するか、``sudo udevadm trigger`` で udev に新しいルールを手動で適用してください。


.. _api_guide_dfu_flash_win:

USB ドライバ（Windows のみ）
----------------------------

``dfu-util`` はデバイスアクセスに `libusb` を使います。Windows では推奨の `WinUSB` ドライバをデバイスにインストールする必要があります。詳細は `libusb wiki <https://github.com/libusb/libusb/wiki/Windows#How_to_use_libusb_on_Windows>`_ を参照してください。

.. only:: esp32s2

    開発ボード用ドライバは https://github.com/espressif/esp-win-usb-drivers/releases からダウンロードできます。ファイルを展開して `インストール <https://learn.microsoft.com/en-us/windows-hardware/drivers/ifs/using-an-inf-file-to-install-a-file-system-filter-driver#right-click-install>`_ してください。デバイスの適切なインターフェースの WinUSB ドライバが変更またはインストールされます。

.. note::

    機能しない場合は手動ドライバ割り当てに進んでください。そうでなければ次のセクションはスキップできます。

USB ドライバ（Windows のみ）— 手動ドライバ割り当て
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

手動割り当ては `Zadig ツール <https://zadig.akeo.ie/>`_ で行えます。ツール実行前にデバイスがダウンロードモードであり、ドライバインストール前に {IDF_TARGET_NAME} が検出されることを確認してください。

Zadig は {IDF_TARGET_NAME} の複数 USB インターフェースを検出する場合があります。ドライバが未インストールのインターフェース（おそらく Interface 2）にのみ `WinUSB` ドライバをインストールし、他のインターフェースのドライバは再インストールしないでください。

.. warning::

    Windows のデバイスマネージャーでの手動ドライバインストールは推奨しません。書き込みが正しく動作しないことがあります。


.. _api_guide_dfu_flash_errors:

よくあるエラーと既知の問題
------------------------------

- ``dfu-util: command not found`` はツールがインストールされていないか、ターミナルから利用できないことを示します。``dfu-util --version`` で確認できます。インストールは :ref:`get-started-get-prerequisites` を参照してください。

- ``No DFU capable USB device available`` の原因は、Windows で USB ドライバが正しくインストールされていない（:ref:`api_guide_dfu_flash_win` 参照）、Linux で udev ルールが未設定（:ref:`api_guide_dfu_flash_udev` 参照）、またはデバイスがブートローダーモードでないことなどです。

- Windows または macOS で ``dfu-util`` による書き込みは、初回 ``Lost device after RESET?`` エラーで失敗することがあります。``idf.py dfu-flash`` は自動で 1 回リトライします。それでも失敗する場合は ``idf.py dfu-flash`` を手動で再実行してください。


.. only:: SOC_SUPPORTS_SECURE_DL_MODE

    セキュアダウンロードモード
    ------------------------------

    セキュアダウンロードモードが有効な場合、DFU は利用できません。詳細は英語版の `フラッシュ暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/flash-encryption.html>`_ ガイドを参照してください。
