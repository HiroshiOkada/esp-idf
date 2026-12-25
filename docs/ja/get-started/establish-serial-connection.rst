{IDF_TARGET_NAME} とのシリアル接続
==================================

:link_to_translation:`en:[English]`

.. only:: not SOC_USB_OTG_SUPPORTED and not SOC_USB_SERIAL_JTAG_SUPPORTED

    {IDF_TARGET_NAME} とのシリアル接続は、USB-UART ブリッジで行えます。

.. only:: SOC_USB_OTG_SUPPORTED or SOC_USB_SERIAL_JTAG_SUPPORTED

    {IDF_TARGET_NAME} とのシリアル接続は、USB-UART ブリッジ、または {IDF_TARGET_NAME} が備える USB 周辺機能で行えます。

一部の開発ボードには USB-UART ブリッジが載っています。載っていない場合は外付けのブリッジを使います。

.. only:: SOC_USB_OTG_SUPPORTED or SOC_USB_SERIAL_JTAG_SUPPORTED

    対応する USB 周辺機能
    ---------------------

    {IDF_TARGET_NAME} は USB 周辺機能に対応しています。この場合、USB-UART ブリッジは不要で、デバイスへ直接書き込めます。

    USB 周辺機能とその USB PHY は、UART コントローラーとは別です。UART コントローラーは GPIO に UART 信号を出すため、UART を USB 経由で PC に接続するには、ボード上または外付けの USB-UART ブリッジが必要です。

    .. blockdiag::
        :scale: 70%
        :caption: USB に対応した SoC
        :align: center

        blockdiag usb_capable_esp {

            node_height = 80;
            span_width = 160;
            span_height = 140;
            default_fontsize = 16

            # labels of diagram nodes
            PC [label="Personal\n Computer"];
            CHIP [label="{IDF_TARGET_NAME}", width=120];
            DUMMY [shape=none, width=1]


                # node connections
                PC  <- DUMMY [label = "USB", fontsize=14];
                DUMMY -> CHIP [fontsize=14];

                group {
                    shape = line;
                    style = dotted;
                    color = "#FF0000";
                    label = "Development Board\n\n\n";
                    CHIP; DUMMY;
                }

        }

    USB 周辺機能に加えて USB-UART ブリッジを載せた開発ボードもあります。

ボード上の USB-UART ブリッジ
----------------------------

USB-UART ブリッジを載せたボードでは、PC とブリッジの間は USB、ブリッジと {IDF_TARGET_NAME} の間は UART です。

.. blockdiag::
    :caption: USB-UART ブリッジを載せた開発ボード
    :align: center

    blockdiag esp_dev_board_with_usb_to_uart_bridge {

        node_height = 80;
        span_width = 160;
        span_height = 140;
        default_fontsize = 16

        # labels of diagram nodes
        PC [label="Personal\nComputer"];
        BRIDGE [label="USB-to-UART\n Bridge"];
        CHIP [label="{IDF_TARGET_NAME}", width=120];

            # node connections
            PC <-> BRIDGE [label = "USB", fontsize=14];
            BRIDGE <-> CHIP [label = "UART", fontsize=14];

            group {
                shape = line;
                style = dotted;
                color = "#FF0000";
                label = "Development Board\n\n\n";
                BRIDGE; CHIP;
            }
    }


外付けの USB-UART ブリッジ
--------------------------

USB-UART ブリッジが外付けのこともあります。小型の開発ボードや製品で、スペースとコストを抑えたい場合によく使われます。

.. blockdiag::
    :caption: 外付けの USB-UART ブリッジ
    :align: center

    blockdiag external_usb_to_uart_bridge_to_esp {

        node_height = 80;
        span_width = 160;
        span_height = 140;
        default_fontsize = 16

        # labels of diagram nodes
        PC [label="Personal\n Computer"];
        BRIDGE [label="USB-to-UART\n Bridge", width=180];
        CHIP [label="{IDF_TARGET_NAME}", width=120];
        DUMMY [shape=none, width=1]


            # node connections
            PC <-> BRIDGE [label = "USB", fontsize=14];
            BRIDGE <- DUMMY [label = "UART", fontsize=14];
            DUMMY -> CHIP [fontsize=14];

            group {
                shape = line;
                style = dotted;
                color = "#FF0000";
                label = "Programmer Board\n\n\n";
                BRIDGE
            }
            group {
                shape = line;
                style = dotted;
                color = "#FF0000";
                label = "Development Board\n\n\n";
                CHIP; DUMMY;
            }
    }


.. only:: SOC_USB_OTG_SUPPORTED or SOC_USB_SERIAL_JTAG_SUPPORTED

    USB で書き込む
    --------------

    {IDF_TARGET_NAME} では USB 周辺機能が使えるため、外付けの USB-UART ブリッジなしでバイナリを書き込めます。

    {IDF_TARGET_USB_PIN_DM:default="Not Updated!", esp32c3="GPIO18", esp32s3="GPIO19", esp32s2="GPIO19", esp32c6="GPIO12", esp32h2="GPIO26", esp32p4="GPIO24/26", esp32c5="GPIO13", esp32c61="GPIO28", esp32s31="GPIO33"}
    {IDF_TARGET_USB_PIN_DP:default="Not Updated!", esp32c3="GPIO19", esp32s3="GPIO20", esp32s2="GPIO20", esp32c6="GPIO13", esp32h2="GPIO27", esp32p4="GPIO25/27", esp32c5="GPIO14", esp32c61="GPIO29", esp32s31="GPIO34"}

    {IDF_TARGET_NAME} の USB は、**D+** に **{IDF_TARGET_USB_PIN_DP}**、**D-** に **{IDF_TARGET_USB_PIN_DM}** を使います。

    .. only:: esp32s31

        .. note::

            {IDF_TARGET_NAME} には、独立した USB インターフェースが 2 つあります。**GPIO33** （D-） と **GPIO34** （D+） は USB Serial/JTAG コントローラに接続され、書き込みとデバッグの既定の USB ポートです。専用の **USB_DP** ピンと **USB_DM** ピンは、別の USB 2.0 High-Speed OTG コントローラに接続されます。アプリケーションが初期化しない限り、SPI Boot モードでは USB ホストはこのコントローラを既定では認識しません。このインターフェース経由の ROM 書き込みには、Joint Download Boot モードが必要です。

    .. only:: SOC_USB_SERIAL_JTAG_SUPPORTED

        .. only:: not SOC_USB_OTG_SUPPORTED

            .. note:: {IDF_TARGET_NAME} が対応するのは *USB CDC と JTAG* だけです。

        初めて書き込むときは、{IDF_TARGET_NAME} を手動でダウンロードモードに入れます。``BOOT`` ボタンを押したまま ``RESET`` ボタンを一度押し、そのあと ``BOOT`` ボタンを離します。

        USB Serial/JTAG の使い方は、英語版の `USB_SERIAL_JTAG コンソール <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/usb-serial-jtag-console.html>`_ を参照してください。

    .. only:: esp32s2

        バイナリの書き込み後に、手動リセットが必要です。

UART で書き込む
---------------

この節では、開発ボード上または外付けの USB-UART ブリッジを使って、{IDF_TARGET_NAME} と PC のシリアル接続を確立する手順を説明します。

.. _connect-target-to-pc:

{IDF_TARGET_NAME} を PC に接続する
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

USB ケーブルで {IDF_TARGET_NAME} ボードを PC に接続します。デバイスドライバーが自動で入らない場合は、ボード（または外付け変換ドングル）の USB-UART ブリッジを特定し、インターネットでドライバーを探してインストールしてください。

Espressif 製の多くの {IDF_TARGET_NAME} ボードに載っている USB シリアル変換チップと、ドライバーへのリンクは次のとおりです。

* CP210x: `CP210x USB to UART Bridge VCP Drivers <https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers>`_
* FTDI: `FTDI Virtual COM Port Drivers <https://ftdichip.com/drivers/vcp-drivers/>`_

使っている USB-UART ブリッジの型番は、ボードのユーザーガイドで確認してください。上のドライバーは主に参照用です。通常、ドライバーは OS に含まれ、ボードを PC に接続すると自動でインストールされます。

USB-UART ブリッジ経由で書き込む場合は、ボーレートを指定する省略可能な引数を含めて次を実行できます。

.. code-block:: bash

    idf.py -p PORT [-b BAUD] flash

``PORT`` は {IDF_TARGET_NAME} ボードのシリアルポートのデバイス名に置き換えます。``-b`` は省略できます。ボーレートを指定しない場合の既定は ``460800`` です。指定する場合は ``BAUD`` を必要なボーレートに置き換えます。

Windows のポート名は `Windows でポートを確認する <check-port-on-windows_>`_ を参照してください。Linux と macOS は `Linux と macOS でポートを確認する <check-port-on-linux-and-macos_>`_ を参照してください。

たとえば Windows でポート名が ``COM3``、ボーレートを ``115200`` にする場合は次のとおりです。

.. code-block:: bash

    idf.py -p COM3 -b 115200 flash

Linux でポート名が ``/dev/ttyUSB0``、ボーレートを ``115200`` にする場合は次のとおりです。

.. code-block:: bash

    idf.py -p /dev/ttyUSB0 -b 115200 flash

macOS でポート名が ``/dev/cu.usbserial-1401``、ボーレートを ``115200`` にする場合は次のとおりです。

.. code-block:: bash

    idf.py -p /dev/cu.usbserial-1401 -b 115200 flash

.. note::

    デバイスが自動ダウンロードモードに対応していない場合は、手動でダウンロードモードに入れます。``BOOT`` ボタンを押したまま ``RESET`` ボタンを一度押し、そのあと ``BOOT`` ボタンを離します。

.. _check-port-on-windows:

Windows でポートを確認する
--------------------------

Windows のデバイスマネージャーで、認識された COM ポートの一覧を確認します。{IDF_TARGET_NAME} を外してから再度接続し、一覧から消えて戻るポートを特定します。

次の図は、ESP32 DevKitC と ESP32 WROVER KIT のシリアルポートです。

.. figure:: ../../_static/esp32-devkitc-in-device-manager.png
    :align: center
    :alt: Windows のデバイスマネージャーに表示された ESP32-DevKitC の USB-UART ブリッジ
    :figclass: align-center

    Windows のデバイスマネージャーに表示された ESP32-DevKitC の USB-UART ブリッジ

.. figure:: ../../_static/esp32-wrover-kit-in-device-manager.png
    :align: center
    :alt: Windows のデバイスマネージャーに表示された ESP-WROVER-KIT の二つの USB シリアルポート
    :figclass: align-center

    Windows のデバイスマネージャーに表示された ESP-WROVER-KIT の二つの USB シリアルポート

.. _check-port-on-linux-and-macos:

Linux と macOS でポートを確認する
---------------------------------

{IDF_TARGET_NAME} ボード（または外付け変換ドングル）のシリアルポート名を調べるには、ボードやドングルを外した状態と接続した状態で、次のコマンドをそれぞれ実行します。二回目に現れたポートが目的のポートです。

Linux ::

    ls /dev/tty*

macOS ::

    ls /dev/cu.*

.. note::

    macOS でシリアルポートが見えない場合は、USB/シリアルのドライバーが入っているか確認してください。ドライバーへのリンクは `{IDF_TARGET_NAME} を PC に接続する`_ にあります。macOS High Sierra（10.13）では、ドライバーの読み込みを明示的に許可する必要がある場合があります。システム環境設定 -> セキュリティとプライバシー -> 一般 を開き、開発元が Silicon Labs または FTDI の "System Software from developer ..." というメッセージが出ていないか確認してください。

.. _linux-dialout-group:

Linux でユーザーを ``dialout`` または ``uucp`` に追加する
---------------------------------------------------------

ログイン中のユーザーは、USB 経由のシリアルポートを読み書きできる必要があります。多くの Linux ディストリビューションでは、次のコマンドでユーザーを ``dialout`` グループに追加します::

    sudo usermod -a -G dialout $USER

Arch Linux では、次のコマンドでユーザーを ``uucp`` グループに追加します::

    sudo usermod -a -G uucp $USER

.. note::

    シリアルポートの読み書き権限を有効にするには、ログインし直してください。

シリアル接続を確認する
----------------------

シリアル接続が使えることを確認します。シリアルターミナルで、{IDF_TARGET_NAME} をリセットしたあとに何か出力されるかを見ます。

.. only:: esp32c2

    ESP32-C2 のコンソールの既定ボーレートは、40 MHz の XTAL では 115200、26 MHz の XTAL では 74880 です。

.. only:: not esp32c2

    {IDF_TARGET_NAME} のコンソールの既定ボーレートは 115200 です。

Windows と Linux
^^^^^^^^^^^^^^^^

この例では、Windows と Linux の両方で使える `PuTTY SSH Client <https://putty.software/>`_ を使います。ほかのシリアルプログラムでも、次の通信パラメーターに設定できます。

ターミナルを起動し、特定したシリアルポートを設定します。ボーレート = 115200（必要なら、使用中のチップの既定ボーレートに変更）、データビット = 8、ストップビット = 1、パリティ = N です。下の図は、Windows と Linux でポートと通信パラメーター（115200-8-1-N）を設定する例です。上の手順で特定したのと同じシリアルポートを選んでください。

.. figure:: ../../_static/putty-settings-windows.png
    :align: center
    :alt: Windows の PuTTY でシリアル通信を設定する
    :figclass: align-center

    Windows の PuTTY でシリアル通信を設定する

.. figure:: ../../_static/putty-settings-linux.png
    :align: center
    :alt: Linux の PuTTY でシリアル通信を設定する
    :figclass: align-center

    Linux の PuTTY でシリアル通信を設定する

ターミナルでシリアルポートを開き、{IDF_TARGET_NAME} がログを出すか確認します。ログの内容は {IDF_TARGET_NAME} に書き込まれたアプリケーションによって異なります。`出力例`_ を参照してください。何も出ない場合は `トラブルシューティング`_ を参照してください。

.. note::

   通信できることを確認したら、シリアルターミナルを閉じてください。セッションを開いたままにすると、あとからファームウェアを書き込むときにシリアルポートを使えません。

macOS
^^^^^

シリアルターミナルを別途入れなくても、macOS には **screen** コマンドがあります。

- `Linux と macOS でポートを確認する`_ で説明したとおり、次を実行します::

    ls /dev/cu.*

- 次のような出力になります::

    /dev/cu.Bluetooth-Incoming-Port /dev/cu.SLAB_USBtoUART      /dev/cu.SLAB_USBtoUART7

- 出力は、PC に接続したボードの種類と数で変わります。ボードのデバイス名を選び、次を実行します（必要なら "115200" を、使用中のチップの既定ボーレートに変更します）::

    screen /dev/cu.device_name 115200

  ``device_name`` は ``ls /dev/cu.*`` で見つかった名前に置き換えます。

- **screen** に何らかのログが表示されれば成功です。ログの内容は {IDF_TARGET_NAME} に書き込まれたアプリケーションによって異なります。`出力例`_ を参照してください。何も出ない場合は `トラブルシューティング`_ を参照してください。**screen** を終了するには ``Ctrl-A + K`` と入力します。

.. note::

   通信できることを確認したら、**開いている screen セッションを終了** してください。終了せずにターミナルウィンドウを閉じると、あとからファームウェアを書き込むときにシリアルポートを使えません。

トラブルシューティング
^^^^^^^^^^^^^^^^^^^^^^

ログが出ない場合は、次を確認します。

- {IDF_TARGET_NAME} に必要な電力が供給されているか
- ターミナルを起動したあとでボードをリセットしたか
- `Windows でポートを確認する`_ と `Linux と macOS でポートを確認する`_ の方法で、選んだシリアルポートが正しいか
- シリアルポートをほかのプログラムが使っていないか
- シリアルターミナルのポート設定が、対応するアプリケーションに合っているか
- アプリケーションがログを出す想定か。``CONFIG_LOG_DEFAULT_LEVEL`` が ``No output`` の場合、ログは出ません
- ログ出力が無効になっていないか（確認には :example:`hello world アプリケーション <get-started/hello_world>` を使います）

出力例
^^^^^^

{IDF_TARGET_STRAP_GPIO:default="[NEEDS TO BE UPDATED]", esp32="GPIO0", esp32s2="GPIO0", esp32s3="GPIO0", esp32c2="GPIO9", esp32c3="GPIO9", esp32c6="GPIO9", esp32h2="GPIO9", esp32p4="GPIO35", esp32c5="GPIO28", esp32c61="GPIO9", esp32s31="GPIO61"}

ログの例を下に示します。何も見えない場合はボードをリセットしてください。

.. highlight:: none

::

    ets Jun  8 2016 00:22:57

    rst:0x5 (DEEPSLEEP_RESET),boot:0x13 (SPI_FAST_FLASH_BOOT)
    ets Jun  8 2016 00:22:57

    rst:0x7 (TG0WDT_SYS_RESET),boot:0x13 (SPI_FAST_FLASH_BOOT)
    configsip: 0, SPIWP:0x00
    clk_drv:0x00,q_drv:0x00,d_drv:0x00,cs0_drv:0x00,hd_drv:0x00,wp_drv:0x00
    mode:DIO, clock div:2
    load:0x3fff0008,len:8
    load:0x3fff0010,len:3464
    load:0x40078000,len:7828
    load:0x40080000,len:252
    entry 0x40080034
    I (44) boot: ESP-IDF v2.0-rc1-401-gf9fba35 2nd stage bootloader
    I (45) boot: compile time 18:48:10
    ...

読めるログが出ていれば、シリアル接続は機能しています。インストールを続け、最後にアプリケーションを {IDF_TARGET_NAME} へ書き込めます。

.. note::

   シリアルポートの配線によっては、{IDF_TARGET_NAME} が起動してシリアル出力を始める前に、ターミナル側で RTS と DTR を無効にする必要があります。これはハードウェア依存で、ほとんどの開発ボード（Espressif のボードすべてを含む）では *この問題は起きません*。RTS と DTR が EN と {IDF_TARGET_STRAP_GPIO} に直接つながっている場合に起きます。詳細は `esptool のドキュメント`_ を参照してください。

{IDF_TARGET_NAME} の開発環境を入れる途中で、:ref:`Windows のデバイス接続 <get-started-connect>` または :ref:`Linux と macOS のデバイス接続 <get-started-connect-linux-macos>` からここに来た場合は、:ref:`Windows のプロジェクト設定 <get-started-configure>` または :ref:`Linux と macOS のプロジェクト設定 <get-started-configure-linux-macos>` に続けてください。

.. _esptool のドキュメント: https://docs.espressif.com/projects/esptool/en/latest/advanced-topics/boot-mode-selection.html#automatic-bootloader
