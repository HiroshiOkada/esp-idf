******************
USB OTG コンソール
******************

:link_to_translation:`en:[English]`

USB ペリフェラルを内蔵するチップでは、外付けの USB-UART ブリッジと UART の代わりに、USB Communication Device Class (CDC) でシリアルコンソールを使えます。{IDF_TARGET_NAME} の ROM コードには USB CDC の実装があり、アプリケーションが USB スタックを組み込まなくても、基本的な機能を使えます。

* 双方向のシリアルコンソール。`IDF Monitor <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-monitor.html>`_ や、ほかのシリアルモニタで使えます。
* ``esptool`` と ``idf.py flash`` による書き込み。
* ``dfu-util`` と ``idf.py dfu`` で書き込む `デバイスファームウェア更新 (DFU) <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/dfu.html>`_ インターフェース。

.. note::

    現時点では、この「USB コンソール」は TinyUSB スタックと同時には使えません。TinyUSB を使う場合は、TinyUSB 自身の CDC 実装を使います。

ハードウェアの要件
==================

{IDF_TARGET_NAME} を次のように USB ポートへ接続します。

.. list-table::
    :header-rows: 1
    :widths: 50 50
    :align: center

    * - GPIO
      - USB
    * - 20
      - D+ (緑)
    * - 19
      - D- (白)
    * - GND
      - GND (黒)
    * -
      - +5V (赤)

開発ボードによっては、内蔵 USB ペリフェラル用の USB コネクタがあります。その場合、追加の配線は不要です。

.. only:: esp32s3

    既定では、:doc:`USB_SERIAL_JTAG <usb-serial-jtag-console>` モジュールが ESP32-S3 の内蔵 PHY に接続されています。USB OTG ペリフェラルは、外付けの USB PHY を接続したときだけ使えます。CDC コンソールは USB OTG ペリフェラル経由なので、この構成では内蔵 PHY からは使えません。

    ``USB_PHY_SEL`` eFuse を焼くと、内蔵 USB PHY を USB_SERIAL_JTAG ではなく USB OTG ペリフェラルに恒久的に切り替えられます。USB_SERIAL_JTAG と USB OTG の詳細は、ESP32-S3 テクニカルリファレンスマニュアルを参照してください。

    USB_SERIAL_JTAG にも CDC コンソールがあります。CDC コンソールを有効にすることだけを理由に、USB_SERIAL_JTAG から USB CDC へ切り替える必要はありません。

ソフトウェアの設定
==================

USB コンソールは、menuconfig の ``CONFIG_ESP_CONSOLE_USB_CDC`` で有効にします（``CONFIG_ESP_CONSOLE_UART`` を参照）。

有効にしたあとは、通常どおりプロジェクトをビルドします。

アプリケーションの書き込み
==========================

.. _usb_console_initial_upload:

最初の書き込み
--------------

USB コンソールを有効にするプログラムが {IDF_TARGET_NAME} にまだ書き込まれていない場合は、最初の書き込みが必要です。方法は次の 3 つです。

最初の書き込みが終わるとアプリケーションが起動し、システムに USB CDC ポートが現れます。

.. note::

    最初の書き込みのあと、ポート名が変わることがあります。``idf.py monitor`` を実行する前に、ポート一覧を確認し直してください。


ROM ダウンロードモードで、USB CDC 経由の最初の書き込み
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* {IDF_TARGET_NAME} をダウンロードモードにします。リセットをトグルする間、GPIO0 を Low に保ちます。多くの開発ボードでは "Boot" ボタンが GPIO0 につながっているので、"Boot" を押したまま "Reset" を押します。
* システムにシリアルポートが現れます。ほとんどの OS（Windows 8 以降、Linux、macOS）ではドライバーのインストールは不要です。Windows ではデバイスマネージャー、Linux では ``/dev/ttyACM*``、macOS では ``/dev/cu*`` でポート名を探します。
* 前の手順で決めた ``PORT`` を使い、``idf.py flash -p PORT`` でアプリケーションを書き込みます。

ROM ダウンロードモードで、USB DFU 経由の最初の書き込み
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* {IDF_TARGET_NAME} をダウンロードモードにします。リセットをトグルする間、GPIO0 を Low に保ちます。多くの開発ボードでは "Boot" ボタンが GPIO0 につながっているので、"Boot" を押したまま "Reset" を押します。
* ``idf.py dfu-flash`` を実行します。

DFU 書き込みの詳細は、英語版の `DFU による書き込み <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/dfu.html#api-guide-dfu-flash>`_ を参照してください。

UART による最初の書き込み
^^^^^^^^^^^^^^^^^^^^^^^^^

USB-UART ブリッジを備えた開発ボードでは、UART 経由で書き込みます。``PORT`` は USB-UART ブリッジが提供するシリアルポート名です。``idf.py flash -p PORT`` を実行します。

2 回目以降
----------

一度アプリケーションを書き込んだあとは、通常どおり ``idf.py flash`` と ``idf.py monitor`` を使えます。

制限
====

USB コンソールにはいくつかの制限があります。開発するアプリケーションの種類と開発の流れによって、影響の大きさは変わります。制限の多くは、USB CDC がソフトウェアで実装されているためです。USB CDC 上のコンソールは、UART 上のコンソールより壊れやすく、複雑です。

1. アプリケーションがクラッシュしたとき、パニックハンドラの出力が USB CDC に送られないことがあります。CDC ドライバーが使うメモリが壊れている場合や、ほかのシステムレベルの問題がある場合、USB 経由でパニックハンドラのメッセージを送れないことがあります。多くの状況では動きますが、UART 出力ほど確実であるとは限りません。同様に、USB CDC ドライバーが起動する前にアプリケーションがブートループに入ると、コンソール出力はありません。

2. アプリケーションが誤って USB ペリフェラルのピンを設定し直したり、USB ペリフェラルを無効にしたりすると、USB CDC デバイスはシステムから消えます。アプリケーションを直したあと、:ref:`usb_console_initial_upload` の手順でもう一度書き込む必要があります。

3. アプリケーションがライトスリープ（自動ライトスリープを含む）またはディープスリープに入ると、USB CDC デバイスはシステムから消えます。

4. USB CDC ドライバーはいくらかの RAM を予約し、アプリケーションのコードサイズを増やします。メモリ使用量を最適化するときは、この点を考慮してください。

5. 既定では、USB CDC を使うと低レベルの ``esp_rom_printf`` と ``ESP_EARLY_LOG`` は無効です。``CONFIG_ESP_CONSOLE_USB_CDC_SUPPORT_ETS_PRINTF`` で有効にできます。有効にすると ``esp_rom_printf`` を使えますが、IRAM の使用量が増えます。USB CDC 上の ``esp_rom_printf`` と ``ESP_EARLY_LOG`` のコストは、UART 上よりかなり大きくなります。特に割り込みハンドラでの printf デバッグには向きません。

6. TinyUSB スタックで USB ペリフェラルを使うアプリケーションを開発する場合、この USB コンソールは使えません。主な理由は次のとおりです。

   * この機能は、{IDF_TARGET_NAME} の ROM にある別の USB CDC ソフトウェアスタックに依存します。
   * ROM の CDC スタックが使う USB ディスクリプタは、TinyUSB が使うディスクリプタと異なることがあります。
   * USB ペリフェラルを使うアプリケーションの開発中は、USB 機能が一時的に動かない、または完全には動かないことがよくあります。USB ディスクリプタの設定ミス、USB スタックの使い方の誤り、その他の理由です。この場合、書き込みとモニタには UART コンソールを使う方が開発しやすいです。

7. JTAG でアプリケーションをデバッグしているとき、CPU がブレークポイントで止まると USB CDC が動かなくなることがあります。USB CDC の動作は、USB ペリフェラルからの割り込みが定期的に処理されることに依存します。ホストコンピュータが一定時間、USB デバイスから有効な応答を受け取れないと、デバイスを切断することがあります。実際の時間は OS とドライバーに依存し、数百ミリ秒から数秒です。
