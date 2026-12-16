=========================================
BLE ログデバッグツール（BLE Log Console）
=========================================

:link_to_translation:`en:[English]`

BLE Log Console は、Espressif の PC 用ツールです。UART （UHCI に対応するターゲット）または SPI Bridge を通じて、内部の BLE ログをリアルタイムに受信して表示し、生データを ``.bin`` ファイルへ保存します。BLE の動作が異常なとき、通常のコンソールログでは診断に足りないとき、または Espressif のテクニカルサポートからデバッグログの提出を求められたときに使います。

ログを取得する前に、対象デバイスのファームウェアで BLE Log を有効にし、以下のようにトランスポートを選びます。ファームウェアをビルドして書き込み、ハードウェアを接続してから、BLE Log Console を起動してログを受信します。

ダウンロード
============

最新の安定版は、`BLE Log Console のリリースページ <https://github.com/espressif/esp-ble-tools/releases/tag/ble_log_console_stable>`__ からダウンロードします。

.. only:: SOC_UHCI_SUPPORTED

    UART 経由でログを取得する
    =========================

    UART モードでは、シリアルポートから BLE Log を直接取得します。Bridge デバイスは不要です。

    ファームウェアの設定
    --------------------

    プロジェクト設定で、帯域を抑えたログを有効にし、ログのトランスポートとして UART DMA を選びます。主な設定は次のとおりです。

    .. code-block:: none

        CONFIG_BT_LOG_CRITICAL_ONLY=y
        CONFIG_BLE_LOG_PRPH_UART_DMA=y
        CONFIG_BLE_LOG_PRPH_UART_DMA_PORT=0
        CONFIG_BLE_LOG_PRPH_UART_DMA_BAUD_RATE=3000000
        CONFIG_BLE_LOG_PRPH_UART_DMA_TX_IO_NUM=<GPIO>

    ``CONFIG_BT_LOG_CRITICAL_ONLY`` は BLE Log も有効にし、転送の帯域を抑えるため、重要なログだけを取得します。UART のポートと TX の GPIO は、ボードの実際の配線に合わせてください。外付けのシリアルアダプタを使う場合は、UART の TX をアダプタの RX へ接続し、両方の GND を接続します。

    .. note::

        BLE Log Console で選ぶボーレートは、``CONFIG_BLE_LOG_PRPH_UART_DMA_BAUD_RATE`` と一致している必要があります。コンソールログの出力だけに使う UART は、そのまま使えます。アプリケーションの通信も載せている場合は、空いている別の UART を選んでください。

SPI Bridge 経由でログを取得する
===============================

.. important::

    SPI Bridge モードには、専用の Bridge デバイスが必要です。現時点では、必要な Bridge ファームウェアを動作させた ESP32-P4 開発ボードを使います。Bridge と、BLE Log を生成する対象デバイスは、別のデバイスである必要があります。

SPI Bridge は、対象デバイスの SPI ログを PC へ転送します。ログの量が多い場合に適しています。

接続は次のとおりです。

.. code-block:: text

    Target ESP device -> SPI Bridge -> PC

ファームウェアの設定
--------------------

BLE Log を生成する対象デバイスで BLE Log を有効にし、トランスポートとして SPI Master DMA を選びます。

.. code-block:: none

    CONFIG_BLE_LOG_ENABLED=y
    CONFIG_BLE_LOG_PRPH_SPI_MASTER_DMA=y
    CONFIG_BLE_LOG_PRPH_SPI_MASTER_DMA_MOSI_IO_NUM=<GPIO>
    CONFIG_BLE_LOG_PRPH_SPI_MASTER_DMA_SCLK_IO_NUM=<GPIO>
    CONFIG_BLE_LOG_PRPH_SPI_MASTER_DMA_CS_IO_NUM=<GPIO>

設定した GPIO に合わせて、対象デバイスの MOSI、SCLK、CS を SPI Bridge の対応するピンへ接続し、両方の GND を接続します。SPI Bridge ファームウェアの入手と書き込み、ピン接続の詳細は、`BLE Log Console ユーザーガイド <https://github.com/espressif/esp-ble-tools/blob/main/components/ble_log_console/docs/Console-User-Guide-EN.md>`__ を参照してください。

ログ取得を開始する
==================

ファームウェアの設定と書き込み、およびハードウェアの接続が終わったら、次の手順に進みます。

#. BLE Log Console を起動します。
#. 上で説明したトランスポートと、対応するポートを選びます。

   .. only:: SOC_UHCI_SUPPORTED

       UART モードでは、そのポートを使っているシリアルモニタを閉じ、接続する前に、ファームウェア設定と一致するボーレートを選んでください。

#. ログの保存先ディレクトリを設定し、デバイスを接続します。

接続に成功すると、ツールは解析した BLE Log をリアルタイムに表示し、生ログを ``.bin`` ファイルへ保存します。受信データ数とフレーム数が増え続け、転送レートが 0 でなければ、ログの取得はおおむね正常です。記録を終えるには、``Stop & Review`` を選ぶか、``q`` / ``Ctrl+C`` を押します。ツールはバッファしたデータを書き出してから、品質レポートを表示します。

.. figure:: ../../../_static/ble/ble-log-console-recording.png
   :align: center
   :width: 90%
   :alt: Stop & Review ボタンがある BLE Log Console の記録画面

   BLE Log Console の記録画面

サポート情報
============

対応する OS、UI と CLI の操作、記録ファイル、トラブルシューティングについては、`BLE Log Console ユーザーガイド <https://github.com/espressif/esp-ble-tools/blob/main/components/ble_log_console/docs/Console-User-Guide-EN.md>`__ を参照してください。

このページの例がプロジェクトに合わない場合、またはトランスポートと配線を判断できない場合は、`BLE Log 設定ガイド <https://github.com/espressif/esp-ble-tools/blob/main/components/ble_log_console/docs/Config-Guide-EN.md>`__ を参照してください。それでも支援が必要なときは、対象チップ、ESP-IDF のバージョン、関連する設定を添えて、Espressif のテクニカルサポートへ連絡してください。
