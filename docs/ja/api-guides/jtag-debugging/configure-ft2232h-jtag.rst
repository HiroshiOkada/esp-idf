.. include:: {IDF_TARGET_PATH_NAME}.inc
   :start-after: devkit-defs
   :end-before: ---

|devkit-name| の JTAG インターフェースの設定
==============================================

:link_to_translation:`en:[English]`

|devkit-name| ボードのすべての版には、JTAG 機能が内蔵されています。利用するには、ジャンパや DIP スイッチで JTAG を有効にし、USB ドライバーを設定する必要があります。以下の手順に従ってください。

ハードウェアの設定
^^^^^^^^^^^^^^^^^^

.. include:: {IDF_TARGET_PATH_NAME}.inc
    :start-after: devkit-hw-config
    :end-before: ---

* JTAG 通信に使う {IDF_TARGET_NAME} のピンが、JTAG の動作を妨げるほかのハードウェアにつながっていないことを確認してください。

    .. include:: {IDF_TARGET_PATH_NAME}.inc
        :start-after: jtag-pins
        :end-before: ---

USB ドライバーの設定
^^^^^^^^^^^^^^^^^^^^

OpenOCD が |devkit-name| ボードの JTAG インターフェースと通信でき、またフラッシュへアプリケーションを書き込む UART インターフェースとも通信できるよう、USB ドライバーをインストールして設定します。お使いのオペレーティングシステム向けの手順に従ってください。

.. note:: |devkit-name| は FT2232 アダプタを使います。以下の手順は、FT2232 ベースのほかの JTAG アダプタにも使えます。


Windows
"""""""

1.  標準の USB A／micro USB B ケーブルで |devkit-name| をコンピューターに接続し、|devkit-name| の電源を入れます。

2.  |devkit-name| の USB ポートが Windows に認識され、ドライバーがインストールされるまで待ちます。自動でインストールされない場合は、https://ftdichip.com/drivers/d2xx-drivers/ からダウンロードして手動でインストールしてください。

3. https://github.com/espressif/esp-win-usb-drivers/releases から |devkit-name| 用ドライバーをダウンロードします。ドライバーファイルを展開し、`ドライバーのインストール <https://learn.microsoft.com/en-us/windows-hardware/drivers/ifs/using-an-inf-file-to-install-a-file-system-filter-driver#right-click-install>`_ を行います。これにより Dual RS232-HS（Interface 0）のドライバーが差し替わります。

4. これで |devkit-name| の JTAG インターフェースが OpenOCD から使えるようになります。デバッグ環境のセットアップを続けるには、:ref:`jtag-debugging-run-openocd` の節へ進んでください。

.. note::
    ドライバーのインストールに失敗した場合、または OpenOCD が動作しない場合は、次の手動でのドライバー変更を試してください。問題がなければ、この手順は省略できます。

Windows — 手動でのドライバー変更
""""""""""""""""""""""""""""""""

1.  https://zadig.akeo.ie/ から Zadig ツール（Zadig_X.X.exe）をダウンロードし、実行します。

2.  Zadig の ``Options`` で ``List All Devices`` にチェックを入れます。

3.  デバイス一覧に |devkit-name| 向けの USB エントリが 2 つあることを確認します。``Dual RS232-HS (Interface 0)`` と ``Dual RS232-HS (Interface 1)`` です。ドライバー名は ``FTDIBUS (vxxxx)``、USB ID は 0403 6010 です。

    .. figure:: ../../../_static/jtag-usb-configuration-zadig.jpg
        :align: center
        :alt: Zadig で JTAG 用 USB ドライバーを設定する
        :figclass: align-center

        Zadig で JTAG 用 USB ドライバーを設定する

4.  最初のデバイス（Dual RS232-HS (Interface 0)）は {IDF_TARGET_NAME} の JTAG ポートに接続されています。このデバイスもとの ``FTDIBUS (vxxxx)`` ドライバーを ``WinUSB (v6xxxxx)`` に差し替えます。そのため、「Dual RS232-HS (Interface 0)」を選び、付属ドライバーを「WinUSB (v6xxxxx)」へ再インストールします（上図参照）。

.. note::

    2 つ目のデバイス ``Dual RS232-HS (Interface 1)`` は変更しないでください。これは {IDF_TARGET_NAME} のシリアルポート（UART）に接続され、{IDF_TARGET_NAME} のフラッシュへアプリケーションを書き込むために使われます。


Linux
"""""

1.  標準の USB A／micro USB B ケーブルで |devkit-name| ボードをコンピューターに接続し、ボードの電源を入れます。

.. highlight:: none

2.  ターミナルで ``ls -l /dev/ttyUSB*`` と入力し、ボードの USB ポートが OS に認識されているか確認します。次のような結果を探します。

    ::

        user-name@computer-name:~/esp$ ls -l /dev/ttyUSB*
        crw-rw---- 1 root dialout 188, 0 Jul 10 19:04 /dev/ttyUSB0
        crw-rw---- 1 root dialout 188, 1 Jul 10 19:04 /dev/ttyUSB1


3.  OpenOCD がサポートする USB デバイスへアクセス権を設定するため、`udev ルールファイル <https://github.com/espressif/openocd-esp32/blob/master/contrib/60-openocd.rules>`_ を ``/etc/udev/rules.d`` ディレクトリにコピーします。

4.  ログオフして再ログインし、ボードの電源を入れ直して変更を反映します。ターミナルで再度 ``ls -l /dev/ttyUSB*`` と入力し、グループの所有者が ``dialout`` から ``plugdev`` に変わったか確認します。

    ::

        user-name@computer-name:~/esp$ ls -l /dev/ttyUSB*
        crw-rw-r-- 1 root plugdev 188, 0 Jul 10 19:07 /dev/ttyUSB0
        crw-rw-r-- 1 root plugdev 188, 1 Jul 10 19:07 /dev/ttyUSB1

    同様の結果が出ており、``plugdev`` グループのメンバーであれば、セットアップは完了です。

    番号の小さい ``/dev/ttyUSBn`` インターフェースは JTAG 通信用です。もう一方は {IDF_TARGET_NAME} のシリアルポート（UART）に接続され、{IDF_TARGET_NAME} のフラッシュへアプリケーションを書き込むために使われます。

これで |devkit-name| の JTAG インターフェースが OpenOCD から使えるようになります。デバッグ環境のセットアップを続けるには、:ref:`jtag-debugging-run-openocd` の節へ進んでください。


macOS
"""""

macOS では、FT2232 で JTAG とシリアルポートを同時に使うには、いくつかの追加手順が必要です。OS が FTDI のシリアルポートドライバーを読み込むと、FT2232 チップの両チャネルに対して行います。ただしチャネルのうち一方だけがシリアルポートとして使われ、もう一方は JTAG 用です。JTAG 用チャネルに FTDI シリアルポートドライバーが読み込まれていると、OpenOCD はチップに接続できません。回避方法は次の 2 つです。

1. OpenOCD を起動する前に FTDI シリアルポートドライバーを手動でアンロードし、OpenOCD を起動してからシリアルポートドライバーを再度読み込む。

2. FTDI ドライバーの設定を変更し、JTAG に使う FT2232 のチャネル A に対してドライバーが自動読み込みされないようにする（|devkit-name| ではチャネル A が JTAG 用）。

手動でドライバーをアンロードする
................................

1. `FTDI 公式サイト <https://ftdichip.com/drivers/vcp-drivers/>`_ から FTDI ドライバーをインストールします。

2. USB ケーブルを |devkit-name| に接続します。

3. シリアルポートドライバーをアンロードします。

    ::

        sudo kextunload -b com.FTDI.driver.FTDIUSBSerialDriver

   場合によっては、Apple の FTDI ドライバーもアンロードする必要があります。

   * macOS 10.15 未満::

        sudo kextunload -b com.apple.driver.AppleUSBFTDI

   * macOS 10.15::

        sudo kextunload -b com.apple.DriverKit-AppleUSBFTDI

   .. warning::

      FTDI ドライバーで誤ったチャネル経由のシリアルを使おうとすると、カーネルパニックが起きます。ESP-WROVER-KIT はチャネル A を JTAG、チャネル B をシリアルに使います。

4. OpenOCD を実行します。

   .. include:: {IDF_TARGET_PATH_NAME}.inc
       :start-after: run-openocd
       :end-before: ---

5. 別のターミナルウィンドウで、FTDI シリアルポートドライバーを再度読み込みます。

    ::

        sudo kextload -b com.FTDI.driver.FTDIUSBSerialDriver

.. note::

   OpenOCD を再起動するときは、FTDI ドライバーを再度アンロードする必要はありません。OpenOCD を止めて再起動するだけで足ります。ドライバーのアンロードが必要になるのは、|devkit-name| を再接続したときや電源を切り替えたときだけです。

必要なら、この手順をシェルスクリプトにまとめられます。

FTDI ドライバーの変更
......................

要約すると、この方法では FTDI ドライバーの設定ファイルを変更し、FT2232H のチャネル B に対してドライバーが読み込まれないようにします。

.. note::

    ボードによっては JTAG にチャネル A を使うこともあるため、この方法は慎重に使ってください。

.. warning::

    この方法ではドライバーの署名検証を無効にする必要があるため、すべてのユーザーに適さない場合があります。


1. テキストエディターで FTDI ドライバーの設定ファイルを開きます（``sudo`` が必要です）。

    ::

        sudo nano /Library/Extensions/FTDIUSBSerialDriver.kext/Contents/Info.plist

2. 次の行を見つけて削除します。

    ::

        <key>FT2232H_B</key>
        <dict>
            <key>CFBundleIdentifier</key>
            <string>com.FTDI.driver.FTDIUSBSerialDriver</string>
            <key>IOClass</key>
            <string>FTDIUSBSerialDriver</string>
            <key>IOProviderClass</key>
            <string>IOUSBInterface</string>
            <key>bConfigurationValue</key>
            <integer>1</integer>
            <key>bInterfaceNumber</key>
            <integer>1</integer>
            <key>bcdDevice</key>
            <integer>1792</integer>
            <key>idProduct</key>
            <integer>24592</integer>
            <key>idVendor</key>
            <integer>1027</integer>
        </dict>

3. ファイルを保存して閉じます。

4. ドライバーの署名検証を無効にします。

   1. Apple ロゴメニューを開き、「Restart...」を選びます。

   2. 再起動後のチャイムが鳴ったら、すぐに CMD+R を押します。

   3. リカバリモードが起動したら、ターミナルを開きます。

   4. 次のコマンドを実行します。

       ::

           csrutil enable --without kext

   5. もう一度再起動します。

これらの手順のあと、シリアルポートと JTAG を同時に使えます。

デバッグ環境のセットアップを続けるには、:ref:`jtag-debugging-run-openocd` の節へ進んでください。
