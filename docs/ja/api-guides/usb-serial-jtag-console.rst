****************************************
USB Serial/JTAG コントローラのコンソール
****************************************

:link_to_translation:`en:[English]`

一般に ESP チップのシリアルポートは UART で実装され、外付けの USB-UART ブリッジチップを介してホスト PC のシリアルコンソールエミュレータへ接続します。USB Serial/JTAG コントローラを内蔵する ESP チップでは、コントローラの CDC-ACM 部分がシリアルポートを実装し、ホスト PC へ直接つながります。外付けの USB-UART ブリッジは不要です。

{IDF_TARGET_NAME} の USB Serial/JTAG コントローラは、次の機能を提供します。

* 双方向のシリアルコンソール。`IDF Monitor <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-monitor.html>`_ や、ほかのシリアルモニタで使えます。
* ``esptool`` と ``idf.py flash`` による書き込み。
* OpenOCD などのツールによる、シリアル操作と同時の JTAG デバッグ。

.. note::

  USB Serial/JTAG コントローラは、ハードウェアだけで実装された固定機能の USB デバイスです。シリアルポートと JTAG デバッグ以外の機能へ設定し直すことはできません。これは、複数種類の USB デバイスとして設定できる、一部の ESP チップの USB OTG コントローラとは異なります。

ハードウェアの要件
==================

{IDF_TARGET_USB_DP_GPIO:default="Not Updated!",esp32c3="19",esp32s3="20", esp32c6="13", esp32h2="27", esp32p4="25/27", esp32c5="14", esp32c61="13", esp32h4="14", esp32h21="18", esp32s31="34"}
{IDF_TARGET_USB_DM_GPIO:default="Not Updated!",esp32c3="18",esp32s3="19", esp32c6="12", esp32h2="26", esp32p4="24/26", esp32c5="13", esp32c61="12", esp32h4="13", esp32h21="17", esp32s31="33"}

{IDF_TARGET_NAME} を次のように USB ポートへ接続します。

.. list-table::
    :header-rows: 1
    :widths: 40 60
    :align: center

    * - GPIO
      - USB
    * - {IDF_TARGET_USB_DP_GPIO}
      - D+ (緑)
    * - {IDF_TARGET_USB_DM_GPIO}
      - D- (白)
    * - GND
      - GND (黒)
    * - 5V（または外部から供給）
      - +5V (赤)

開発ボードによっては、USB Serial/JTAG コントローラ用の USB コネクタがあります。その場合、追加の配線は不要です。

ソフトウェアの設定
==================

``CONFIG_ESP_CONSOLE_UART`` で ``CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG`` を選ぶと、USB Serial/JTAG コントローラをシリアルポートとして使えます。選んだあとは、通常どおりビルドと書き込みができます。

代わりに ``usb_serial_jtag`` ポートから出力だけを見ることもできます。その場合は ``CONFIG_ESP_CONSOLE_SECONDARY`` で ``CONFIG_ESP_CONSOLE_SECONDARY_USB_SERIAL_JTAG`` を選んでください。

.. warning::

    出力に加えて入力や REPL も使う場合は、``CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG`` を選んでください。

アプリケーションの書き込み
==========================

USB Serial/JTAG コントローラは、{IDF_TARGET_NAME} を自動的にダウンロードモードへ入れられます。通常どおり書き込み、システム上の USB Serial/JTAG コントローラのポートを指定します。``PORT`` はそのポート名です。``idf.py flash -p PORT`` を実行します。

.. only:: esp32s31

    .. note::

        フラッシュが空のとき（たとえば新しいチップ）は、既定の SPI Boot モードでチップが再起動を繰り返し、ホスト上で USB Serial/JTAG ポートが現れたり消えたりすることがあります。最初の書き込みを確実に行うには、チップをリセットするあいだ GPIO61 を Low、GPIO60 を High に保ち、手動で Joint Download Boot モードに入れてください。

.. note::

    USB Serial/JTAG コントローラのシリアルポートは、通常は次の名前で現れます。

    - Linux では ``/dev/ttyACM*``
    - Mac では ``/dev/cu*``
    - Windows のデバイスマネージャーでは ``COM*`` ポート

制限
====

{IDF_TARGET_BOOT_PIN:default = "Not Updated!", esp32c3 = "GPIO9", esp32s3 = "GPIO0", esp32c6 = "GPIO9", esp32s31 = "GPIO61"}

USB Serial/JTAG コンソールにはいくつかの制限があります。影響の大きさは、開発するアプリケーションの種類と開発の流れによります。

USB ピンの再設定
----------------

アプリケーションが誤って USB ペリフェラルのピンを設定し直したり、USB Serial/JTAG コントローラを無効にしたりすると、デバイスはシステムから消えます。アプリケーションを直したあと、{IDF_TARGET_BOOT_PIN} を Low にしてチップをリセットし、{IDF_TARGET_NAME} を手動でダウンロードモードに入れる必要があります。

アプリケーションがディープスリープに入ると、USB Serial/JTAG デバイスはシステムから消えます。

データのバッファリング
----------------------

{IDF_TARGET_NAME} から PC のターミナルへ送るデータ（標準出力やログなど）は、まず小さな内部バッファへ書かれます。このバッファがいっぱいになると（たとえば PC のターミナルが接続されていない場合）、{IDF_TARGET_NAME} は PC のターミナルがデータを要求するまで、一度だけ 50 ms 待ちます。アプリケーションがごく短く止まるように見えることがあります。

PC のターミナルから {IDF_TARGET_NAME} へ送るデータ（コンソールコマンドなど）では、多くの PC ターミナルは {IDF_TARGET_NAME} がバイトを受け取るまで、次のデータを送れません。これは、常にバイトを受け取って（聞いていないかもしれない）{IDF_TARGET_NAME} へ送る USB-シリアル (UART) ブリッジチップとは異なります。

.. note::

    まれに、{IDF_TARGET_NAME} からホストへ送ったデータがホストのメモリに「滞留」することがあります。さらにデータを送ると流れますが、アプリケーションがそれ以上データを送らない場合、ドライバーによってはこのデータを手動でホストへフラッシュする必要があります。ノンブロッキング（既定）のドライバーと VFS の実装は、改行のあと自動的にフラッシュします。ブロッキング（割り込みベース）のドライバーは、送信バッファが空になると自動的にフラッシュします。

スリープモードでの注意
----------------------

USB Serial/JTAG コントローラと、それに対応する USB PHY は、特定のクロック（APB や USB PHY クロックなど）で駆動され、特定の電源ドメイン（デジタル電源ドメインなど）に属します。そのため、別のスリープモードに入るなど、USB Serial/JTAG コントローラに関連するクロックと電源ドメインを変えると、コントローラの動作に影響します。

ディープスリープ
^^^^^^^^^^^^^^^^

ディープスリープに入ると、USB Serial/JTAG コントローラと USB PHY の両方の電源が切れ、USB PHY の D+ ラインはプルアップされなくなります。その結果、次のようになります。

- ディープスリープに入ると、USB ケーブルが物理的につながっていても、USB Serial/JTAG デバイスはホスト PC から切断されたように見えます。
- ディープスリープから出ると、USB Serial/JTAG デバイスはホスト PC へ再接続します。

ライトスリープ
^^^^^^^^^^^^^^

.. only:: not SOC_USB_SERIAL_JTAG_SUPPORT_LIGHT_SLEEP

ライトスリープに入ると、APB と USB PHY のクロックがゲートされます。そのため USB Serial/JTAG コントローラは、接続されたホストからの USB トランザクション（定期的な CDC Data IN トランザクションを含む）を受信したり応答したりできなくなります。その結果、次のようになります。

- ライトスリープに入ると、USB Serial/JTAG デバイスはホスト PC の USB CDC ドライバーに応答しません。USB ケーブルが物理的につながっていても、ホスト PC は USB Serial/JTAG デバイスを切断、または異常と報告することがあります。
- ライトスリープから出るとき、ライトスリープ中も USB PHY の D+ ラインがプルアップされたままなので、ホスト PC が USB Serial/JTAG デバイスを再列挙（再接続）しないことがあります。USB ケーブルを一度抜いて、挿し直す必要がある場合があります。

自動および手動のスリープ突入
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

手動でスリープに入る場合（:cpp:func:`esp_light_sleep_start` または :cpp:func:`esp_deep_sleep_start`）、スリープ中は USB Serial/JTAG コントローラが動かないことに注意してください。USB Serial/JTAG コントローラが接続されていても、ESP-IDF は **スリープへの突入を拒否する安全確認を追加しません**。接続中にスリープへ入った場合は、USB ケーブルを抜き差しすると接続をやり直せます。

自動でスリープに入る場合（:cpp:func:`esp_pm_configure`）、``CONFIG_USJ_NO_AUTO_LS_ON_CONNECTION`` を有効にすると、{IDF_TARGET_NAME} は USB Serial/JTAG コントローラがホストに接続されているかを自動的に検出し、接続が続いている間は自動スリープに入らないようにできます。このオプションは消費電力を増やします。

アプリケーション例
==================

- :example:`peripherals/usb_serial_jtag/usb_serial_jtag_echo` は、USB_SERIAL_JTAG インターフェースで受信したデータをそのまま返す方法を示します。
