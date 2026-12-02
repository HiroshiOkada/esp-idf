Wi-Fi の性能と省電力
====================

:link_to_translation:`en:[English]`

.. _wifi-buffer-usage:

Wi-Fi バッファの使用状況
----------------------------

本節では、動的バッファの設定のみを扱います。

バッファ設定が重要な理由
+++++++++++++++++++++++++++++++++++++++

高性能なシステムを得るには、次の理由からメモリの使用と設定を慎重に検討してください。

 - {IDF_TARGET_NAME} で利用できるメモリは限られています。
 - 現在、LwIP と Wi-Fi ドライバの既定のバッファ種別は「動的」であり、**LwIP と Wi-Fi はどちらもアプリケーションとメモリを共有します**。開発者は常にこれを意識してください。そうでないと、「ヒープメモリの枯渇」などのメモリ問題に直面します。
 - ヒープメモリが枯渇すると非常に危険であり、{IDF_TARGET_NAME} で「未定義の動作」が起きます。そのため、アプリケーション用に十分なヒープメモリを確保し、枯渇しないようにしてください。
 - Wi-Fi のスループットは、TCP ウィンドウサイズや Wi-Fi RX/TX の動的バッファ数など、メモリ関連の設定に大きく依存します。
 - {IDF_TARGET_NAME} の LwIP/Wi-Fi が消費しうるヒープメモリのピークは、アプリケーションが持ちうる最大 TCP/UDP 接続数など、さまざまな要因に依存します。
 - メモリ設定を検討する際、アプリケーションが必要とするメモリ总量も重要な要素です。

これらの理由から、すべてのアプリケーションに通用する設定はありません。アプリケーションごとにメモリ設定を別々に検討することをおすすめします。

動的バッファと静的バッファ
++++++++++++++++++++++++++++++

Wi-Fi ドライバの既定のバッファ種別は「動的」です。多くの場合、動的バッファはメモリを大幅に節約できます。ただし、アプリケーション側で Wi-Fi のメモリ使用を考慮する必要があるため、プログラミングはやや難しくなります。

lwIP も TCP/IP 層でバッファを割り当てており、この割り当ても動的です。詳細は、英語版の `メモリ使用と性能 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/lwip.html#lwip-performance>`_ を参照してください。

Wi-Fi 動的バッファのピーク
++++++++++++++++++++++++++++++

Wi-Fi ドライバは複数種類のバッファをサポートしています（:ref:`Wi-Fi バッファの設定 <wifi-buffer-configure>` を参照）。ただし本節では、動的 Wi-Fi バッファの使用のみを扱います。

Wi-Fi が消費するヒープメモリのピークは、Wi-Fi ドライバが **理論上消費しうる最大メモリ** です。一般にピークメモリは次に依存します。

- :math:`b_{rx}` 設定した動的 RX バッファの数
- :math:`b_{tx}` 設定した動的 TX バッファの数
- :math:`m_{rx}` Wi-Fi ドライバが受信できる最大パケットサイズ
- :math:`m_{tx}` Wi-Fi ドライバが送信できる最大パケットサイズ

したがって、Wi-Fi ドライバが消費するピークメモリ（:math:`p`）は次の式で計算できます。

.. math::

    p = (b_{rx} * m_{rx}) + (b_{tx} * m_{tx})

一般に、動的 TX long バッファと動的 TX long long バッファは管理フレームでありシステムへの影響が小さいため、無視して構いません。


{IDF_TARGET_NAME} の Wi-Fi スループット
---------------------------------------

下の表は、Espressif のラボおよびシールドボックスで得られた最良のスループット結果を示します。

.. only:: esp32

    .. list-table::
       :header-rows: 1
       :widths: 10 10 10 10 25

       * - Type/Throughput
         - ラボ内（空中）
         - シールドボックス
         - テストツール
         - IDF バージョン (commit ID)
       * - Raw 802.11 パケット RX
         - N/A
         - **130 MBit/s**
         - 社内ツール
         - NA
       * - Raw 802.11 パケット TX
         - N/A
         - **130 MBit/s**
         - 社内ツール
         - NA
       * - UDP RX
         - 30 MBit/s
         - 85 MBit/s
         - iperf example
         - 15575346
       * - UDP TX
         - 30 MBit/s
         - 75 MBit/s
         - iperf example
         - 15575346
       * - TCP RX
         - 20 MBit/s
         - 65 MBit/s
         - iperf example
         - 15575346
       * - TCP TX
         - 20 MBit/s
         - 75 MBit/s
         - iperf example
         - 15575346

    iperf サンプルでスループットを測定した場合の sdkconfig は :idf_file:`examples/wifi/iperf/sdkconfig.defaults.esp32` です。

.. only:: esp32s2

    .. list-table::
       :header-rows: 1
       :widths: 10 10 10 10 25

       * - Type/Throughput
         - ラボ内（空中）
         - シールドボックス
         - テストツール
         - IDF バージョン (commit ID)
       * - Raw 802.11 パケット RX
         - N/A
         - **130 MBit/s**
         - 社内ツール
         - NA
       * - Raw 802.11 パケット TX
         - N/A
         - **130 MBit/s**
         - 社内ツール
         - NA
       * - UDP RX
         - 30 MBit/s
         - 70 MBit/s
         - iperf example
         - 15575346
       * - UDP TX
         - 30 MBit/s
         - 50 MBit/s
         - iperf example
         - 15575346
       * - TCP RX
         - 20 MBit/s
         - 32 MBit/s
         - iperf example
         - 15575346
       * - TCP TX
         - 20 MBit/s
         - 37 MBit/s
         - iperf example
         - 15575346

    iperf サンプルでスループットを測定した場合の sdkconfig は :idf_file:`examples/wifi/iperf/sdkconfig.defaults.esp32s2` です。

.. only:: esp32c3

     .. list-table::
        :header-rows: 1
        :widths: 10 10 10 15 20

        * - 種類/スループット
          - ラボ内（空中）
          - シールドボックス
          - テストツール
          - IDF バージョン (commit ID)
        * - Raw 802.11 パケット RX
          - N/A
          - **130 MBit/s**
          - 社内ツール
          - NA
        * - Raw 802.11 パケット TX
          - N/A
          - **130 MBit/s**
          - 社内ツール
          - NA
        * - UDP RX
          - 30 MBit/s
          - 50 MBit/s
          - iperf example
          - 15575346
        * - UDP TX
          - 30 MBit/s
          - 40 MBit/s
          - iperf example
          - 15575346
        * - TCP RX
          - 20 MBit/s
          - 35 MBit/s
          - iperf example
          - 15575346
        * - TCP TX
          - 20 MBit/s
          - 37 MBit/s
          - iperf example
          - 15575346

    iperf サンプルでスループットを測定した場合の sdkconfig は :idf_file:`examples/wifi/iperf/sdkconfig.defaults.esp32c3` です。

.. only:: esp32c5

    - 2.4 GHz 帯

     .. list-table::
        :header-rows: 1
        :widths: 10 10 10 15 20

        * - 種類/スループット
          - ラボ内（空中）
          - シールドボックス
          - テストツール
          - IDF バージョン (commit ID)
        * - Raw 802.11 パケット RX
          - N/A
          - **130 MBit/s**
          - 社内ツール
          - NA
        * - Raw 802.11 パケット TX
          - N/A
          - **130 MBit/s**
          - 社内ツール
          - NA
        * - UDP RX
          - 30 MBit/s
          - 68 MBit/s
          - iperf example
          - 7ff0a07d
        * - UDP TX
          - 30 MBit/s
          - 63 MBit/s
          - iperf example
          - 7ff0a07d
        * - TCP RX
          - 20 MBit/s
          - 59 MBit/s
          - iperf example
          - 7ff0a07d
        * - TCP TX
          - 20 MBit/s
          - 49 MBit/s
          - iperf example
          - 7ff0a07d

    - 5 GHz 帯

     .. list-table::
        :header-rows: 1
        :widths: 10 10 10 15 20

        * - 種類/スループット
          - ラボ内（空中）
          - シールドボックス
          - テストツール
          - IDF バージョン (commit ID)
        * - Raw 802.11 パケット RX
          - N/A
          - **130 MBit/s**
          - 社内ツール
          - NA
        * - Raw 802.11 パケット TX
          - N/A
          - **130 MBit/s**
          - 社内ツール
          - NA
        * - UDP RX
          - 30 MBit/s
          - 71 MBit/s
          - iperf example
          - 7ff0a07d
        * - UDP TX
          - 30 MBit/s
          - 64 MBit/s
          - iperf example
          - 7ff0a07d
        * - TCP RX
          - 20 MBit/s
          - 61 MBit/s
          - iperf example
          - 7ff0a07d
        * - TCP TX
          - 20 MBit/s
          - 50 MBit/s
          - iperf example
          - 7ff0a07d

    iperf サンプルでスループットを測定した場合の sdkconfig は :idf_file:`examples/wifi/iperf/sdkconfig.defaults.esp32c5` です。

.. only:: esp32c6

     .. list-table::
        :header-rows: 1
        :widths: 10 10 10 15 20

        * - 種類/スループット
          - ラボ内（空中）
          - シールドボックス
          - テストツール
          - IDF バージョン (commit ID)
        * - Raw 802.11 パケット RX
          - N/A
          - **130 MBit/s**
          - 社内ツール
          - NA
        * - Raw 802.11 パケット TX
          - N/A
          - **130 MBit/s**
          - 社内ツール
          - NA
        * - UDP RX
          - 30 MBit/s
          - 63 MBit/s
          - iperf example
          - 7ff0a07d
        * - UDP TX
          - 30 MBit/s
          - 51 MBit/s
          - iperf example
          - 7ff0a07d
        * - TCP RX
          - 20 MBit/s
          - 46 MBit/s
          - iperf example
          - 7ff0a07d
        * - TCP TX
          - 20 MBit/s
          - 43 MBit/s
          - iperf example
          - 7ff0a07d

    iperf サンプルでスループットを測定した場合の sdkconfig は :idf_file:`examples/wifi/iperf/sdkconfig.defaults.esp32c6` です。

.. only:: esp32c61

     .. list-table::
        :header-rows: 1
        :widths: 10 10 10 15 20

        * - 種類/スループット
          - ラボ内（空中）
          - シールドボックス
          - テストツール
          - IDF バージョン (commit ID)
        * - Raw 802.11 パケット RX
          - N/A
          - **130 MBit/s**
          - 社内ツール
          - NA
        * - Raw 802.11 パケット TX
          - N/A
          - **130 MBit/s**
          - 社内ツール
          - NA
        * - UDP RX
          - 30 MBit/s
          - 68 MBit/s
          - iperf example
          - 7ff0a07d
        * - UDP TX
          - 30 MBit/s
          - 53 MBit/s
          - iperf example
          - 7ff0a07d
        * - TCP RX
          - 20 MBit/s
          - 45 MBit/s
          - iperf example
          - 7ff0a07d
        * - TCP TX
          - 20 MBit/s
          - 37 MBit/s
          - iperf example
          - 7ff0a07d

    iperf サンプルでスループットを測定した場合の sdkconfig は :idf_file:`examples/wifi/iperf/sdkconfig.defaults.esp32c61` です。

.. only:: esp32s3

     .. list-table::
        :header-rows: 1
        :widths: 10 10 10 15 20

        * - 種類/スループット
          - ラボ内（空中）
          - シールドボックス
          - テストツール
          - IDF バージョン (commit ID)
        * - Raw 802.11 パケット RX
          - N/A
          - **130 MBit/s**
          - 社内ツール
          - NA
        * - Raw 802.11 パケット TX
          - N/A
          - **130 MBit/s**
          - 社内ツール
          - NA
        * - UDP RX
          - 30 MBit/s
          - 88 MBit/s
          - iperf example
          - 15575346
        * - UDP TX
          - 30 MBit/s
          - 98 MBit/s
          - iperf example
          - 15575346
        * - TCP RX
          - 20 MBit/s
          - 73 MBit/s
          - iperf example
          - 15575346
        * - TCP TX
          - 20 MBit/s
          - 83 MBit/s
          - iperf example
          - 15575346

    iperf サンプルでスループットを測定した場合の sdkconfig は :idf_file:`examples/wifi/iperf/sdkconfig.defaults.esp32s3` です。


.. _How-to-improve-Wi-Fi-performance:

Wi-Fi の性能を改善する方法
--------------------------------

{IDF_TARGET_NAME} の Wi-Fi 性能は多くのパラメータの影響を受け、各パラメータには相互の制約があります。適切な設定は性能を高めるだけでなく、アプリケーションで使えるメモリを増やし、安定性も向上させます。

本節では、Wi-Fi/LwIP プロトコルスタックの動作モードと各パラメータの役割を簡単に説明します。また、用途に応じた設定ランクの選び方として、いくつかの推奨ランクを示します。

プロトコルスタックの動作モード
++++++++++++++++++++++++++++++++++

.. figure:: ../../../_static/api-guides-WiFi-driver-how-to-improve-WiFi-performance.png
    :align: center

    {IDF_TARGET_NAME} のデータパス

{IDF_TARGET_NAME} のプロトコルスタックは、Application、LwIP、Wi-Fi、Hardware の 4 層に分かれます。

 - 受信時、ハードウェアは受信パケットを DMA バッファに入れ、続けて Wi-Fi の RX バッファ、LwIP の RX バッファへと順に渡してプロトコル処理を行い、最終的にアプリケーション層へ届けます。Wi-Fi の RX バッファと LwIP の RX バッファは既定で同じバッファを共有します。つまり、Wi-Fi は既定では参照渡しでパケットを LwIP に転送します。

 - 送信時、アプリケーションは送信メッセージを LwIP 層の TX バッファにコピーして TCP/IP カプセル化を行います。続いて Wi-Fi 層の TX バッファへ渡して MAC カプセル化を行い、送信を待ちます。

パラメータ
++++++++++++++

上記バッファのサイズや数を適切に増やすと Wi-Fi 性能は向上しますが、アプリケーションで使えるメモリは減ります。以下は、ユーザーが設定する必要があるパラメータの説明です。

**RX 方向：**

 - ハードウェア層の静的 RX バッファ数 （``CONFIG_ESP_WIFI_STATIC_RX_BUFFER_NUM``）
    このパラメータは、ハードウェア層の DMA バッファ数を示します。この値を増やすと、送信側の一括受信スループットが上がり、バーストトラフィックへの対応力が高まります。

 - Wi-Fi 層の動的 RX バッファ数 （``CONFIG_ESP_WIFI_DYNAMIC_RX_BUFFER_NUM``）
    このパラメータは Wi-Fi 層の RX バッファ数を示します。値を増やすと受信性能が向上します。LwIP 層の RX バッファサイズと整合させる必要があります。

 - 受信側 AMPDU BA ウィンドウサイズ （``CONFIG_ESP_WIFI_RX_BA_WIN``）
    このパラメータは受信側 AMPDU BA ウィンドウのサイズを示します。 ``CONFIG_ESP_WIFI_STATIC_RX_BUFFER_NUM`` の 2 倍と ``CONFIG_ESP_WIFI_DYNAMIC_RX_BUFFER_NUM`` の小さい方の 2 倍とのうち、小さい方に設定してください。

 - 各 TCP ストリームの LwIP RX バッファサイズ （``CONFIG_LWIP_TCP_WND_DEFAULT``）
    このパラメータは、各 TCP ストリーム用の LwIP 層 RX バッファサイズを示します。高く安定した性能のため、WIFI_DYNAMIC_RX_BUFFER_NUM（KB）と同じ値に設定してください。複数ストリームの場合は比例して減らしてください。

**TX 方向：**

 - TX バッファの種別 （``CONFIG_ESP_WIFI_TX_BUFFER``）
    このパラメータは TX バッファの種別を示します。動的バッファへの設定を推奨します。メモリを有効活用できます。

 - Wi-Fi 層の動的 TX バッファ数 （``CONFIG_ESP_WIFI_DYNAMIC_TX_BUFFER_NUM``）
    このパラメータは Wi-Fi 層の TX バッファ数を示します。値を増やすと送信性能が向上します。LwIP 層の TX バッファサイズと整合させる必要があります。

 - 各 TCP ストリームの LwIP TX バッファサイズ （``CONFIG_LWIP_TCP_SND_BUF_DEFAULT``）
    このパラメータは、各 TCP ストリーム用の LwIP 層 TX バッファサイズを示します。高く安定した性能のため、WIFI_DYNAMIC_TX_BUFFER_NUM（KB）と同じ値に設定してください。複数ストリームの場合は比例して減らしてください。

**コードを IRAM に配置してスループットを最適化：**

.. only:: esp32 or esp32s2

    - Wi-Fi IRAM 最適化 （``CONFIG_ESP_WIFI_IRAM_OPT``）
        このオプションを有効にすると、一部の Wi-Fi 機能が IRAM に移され、スループットが向上します。IRAM 使用量が 15 kB 増えます。

    - Wi-Fi RX IRAM 最適化 （``CONFIG_ESP_WIFI_RX_IRAM_OPT``）
        このオプションを有効にすると、一部の Wi-Fi RX 機能が IRAM に移され、スループットが向上します。IRAM 使用量が 16 kB 増えます。

 - LwIP IRAM 最適化 （``CONFIG_LWIP_IRAM_OPTIMIZATION``）
    このオプションを有効にすると、一部の LwIP 機能が IRAM に移され、スループットが向上します。IRAM 使用量が 13 kB 増えます。

.. only:: esp32c6

    - Wi-Fi IRAM 最適化 （``CONFIG_ESP_WIFI_IRAM_OPT``）
        このオプションを有効にすると、一部の Wi-Fi 機能が IRAM に移され、スループットが向上します。IRAM 使用量が 13 kB 増えます。

    - Wi-Fi RX IRAM 最適化 （``CONFIG_ESP_WIFI_RX_IRAM_OPT``）
        このオプションを有効にすると、一部の Wi-Fi RX 機能が IRAM に移され、スループットが向上します。IRAM 使用量が 7 kB 増えます。

    - LwIP IRAM 最適化 （``CONFIG_LWIP_IRAM_OPTIMIZATION``）
        このオプションを有効にすると、一部の LwIP 機能が IRAM に移され、スループットが向上します。IRAM 使用量が 14 kB 増えます。

.. only:: esp32s2

    **キャッシュ：**

     - 命令キャッシュのサイズ （``CONFIG_ESP32S2_INSTRUCTION_CACHE_SIZE``）
        命令キャッシュのサイズを設定します。

     - 命令キャッシュバスの幅 （``CONFIG_ESP32S2_INSTRUCTION_CACHE_LINE_SIZE``）
        命令キャッシュバスの幅を設定します。

.. only:: esp32s3

    **キャッシュ：**

     - 命令キャッシュのサイズ （``CONFIG_ESP32S3_INSTRUCTION_CACHE_SIZE``）
        命令キャッシュのサイズを設定します。

     - 命令キャッシュバスのサイズ （``CONFIG_ESP32S3_INSTRUCTION_CACHE_LINE_SIZE``）
        命令キャッシュバスのサイズを設定します。

     - 命令キャッシュの関連ウェイ数 （``CONFIG_ESP32S3_ICACHE_ASSOCIATED_WAYS``）
        命令キャッシュの関連ウェイ数を設定します。

     - データキャッシュのサイズ （``CONFIG_ESP32S3_DATA_CACHE_SIZE``）
        データキャッシュのサイズを設定します。

     - データキャッシュのラインサイズ （``CONFIG_ESP32S3_DATA_CACHE_LINE_SIZE``）
        データキャッシュのラインサイズを設定します。

     - データキャッシュの関連ウェイ数 （``CONFIG_ESP32S3_DCACHE_ASSOCIATED_WAYS``）
        データキャッシュの関連ウェイ数を設定します。

.. note::
    上記のバッファサイズは 1.6 KB に固定されています。

パラメータの設定方法
++++++++++++++++++++++++++++

{IDF_TARGET_NAME} のメモリは、プロトコルスタックとアプリケーションで共有されます。

ここではいくつかの設定ランクを示します。多くの場合、アプリケーションが占有するメモリ量に応じて、適切なランクを選んでパラメータを設定してください。

次の表に記載のないパラメータは、既定値に設定してください。

.. only:: esp32

     .. list-table::
        :header-rows: 1
        :widths: 10 5 5 10 5 5 10 5

        * - ランク
          - Iperf
          - TX 優先
          - 高性能
          - RX 優先
          - 既定
          - メモリ節約
          - 最小
        * - 使用可能メモリ (KB)
          - 37.1
          - 113.8
          - 123.3
          - 145.5
          - 144.5
          - 170.2
          - 185.2
        * - WIFI_STATIC_RX_BUFFER_NUM
          - 16
          - 6
          - 6
          - 6
          - 6
          - 6
          - 4
        * - WIFI_DYNAMIC_RX_BUFFER_NUM
          - 64
          - 16
          - 24
          - 34
          - 20
          - 12
          - 8
        * - WIFI_DYNAMIC_TX_BUFFER_NUM
          - 64
          - 28
          - 24
          - 18
          - 20
          - 12
          - 8
        * - WIFI_RX_BA_WIN
          - 32
          - 8
          - 12
          - 12
          - 10
          - 6
          - 無効
        * - TCP_SND_BUF_DEFAULT (KB)
          - 65
          - 28
          - 24
          - 18
          - 20
          - 12
          - 8
        * - TCP_WND_DEFAULT (KB)
          - 65
          - 16
          - 24
          - 34
          - 20
          - 12
          - 8
        * - WIFI_IRAM_OPT
          - ENABLE
          - ENABLE
          - ENABLE
          - ENABLE
          - ENABLE
          - ENABLE
          - ENABLE
        * - WIFI_RX_IRAM_OPT
          - ENABLE
          - ENABLE
          - ENABLE
          - ENABLE
          - ENABLE
          - ENABLE
          - ENABLE
        * - LWIP_IRAM_OPTIMIZATION
          - ENABLE
          - ENABLE
          - ENABLE
          - ENABLE
          - ENABLE
          - ENABLE
          - ENABLE
        * - TCP TX スループット (Mbit/s)
          - 74.6
          - 50.8
          - 46.5
          - 39.9
          - 44.2
          - 33.8
          - 25.6
        * - TCP RX スループット (Mbit/s)
          - 63.6
          - 35.5
          - 42.3
          - 48.5
          - 40.5
          - 30.1
          - 27.8
        * - UDP TX スループット (Mbit/s)
          - 76.2
          - 75.1
          - 74.1
          - 72.4
          - 69.6
          - 64.1
          - 36.5
        * - UDP RX スループット (Mbit/s)
          - 83.1
          - 66.3
          - 75.1
          - 75.6
          - 73.1
          - 65.3
          - 54.7


.. only:: esp32s2

     .. list-table::
        :header-rows: 1
        :widths: 10 10 10 10 10 10

        * - ランク
          - Iperf
          - 高性能
          - 既定
          - メモリ節約
          - 最小
        * - 使用可能メモリ (KB)
          - 4.1
          - 24.2
          - 78.4
          - 86.5
          - 116.4
        * - WIFI_STATIC_RX_BUFFER_NUM
          - 8
          - 6
          - 6
          - 4
          - 3
        * - WIFI_DYNAMIC_RX_BUFFER_NUM
          - 24
          - 18
          - 12
          - 8
          - 6
        * - WIFI_DYNAMIC_TX_BUFFER_NUM
          - 24
          - 18
          - 12
          - 8
          - 6
        * - WIFI_RX_BA_WIN
          - 12
          - 9
          - 6
          - 4
          - 3
        * - TCP_SND_BUF_DEFAULT (KB)
          - 24
          - 18
          - 12
          - 8
          - 6
        * - TCP_WND_DEFAULT (KB)
          - 24
          - 18
          - 12
          - 8
          - 6
        * - WIFI_IRAM_OPT
          - ENABLE
          - ENABLE
          - ENABLE
          - ENABLE
          - DISABLE
        * - WIFI_RX_IRAM_OPT
          - ENABLE
          - ENABLE
          - ENABLE
          - DISABLE
          - DISABLE
        * - LWIP_IRAM_OPTIMIZATION
          - ENABLE
          - ENABLE
          - DISABLE
          - DISABLE
          - DISABLE
        * - INSTRUCTION_CACHE
          - 16
          - 16
          - 16
          - 16
          - 8
        * - INSTRUCTION_CACHE_LINE
          - 16
          - 16
          - 16
          - 16
          - 16
        * - TCP TX スループット (Mbit/s)
          - 37.6
          - 33.1
          - 22.5
          - 12.2
          - 5.5
        * - TCP RX スループット (Mbit/s)
          - 31.5
          - 28.1
          - 20.1
          - 13.1
          - 7.2
        * - UDP TX スループット (Mbit/s)
          - 58.1
          - 57.3
          - 28.1
          - 22.6
          - 8.7
        * - UDP RX スループット (Mbit/s)
          - 78.1
          - 66.7
          - 65.3
          - 53.8
          - 28.5

.. only:: esp32c3

     .. list-table::
        :header-rows: 1
        :widths: 10 10 10 15

        * - ランク
          - Iperf
          - 既定
          - 最小
        * - 使用可能メモリ (KB)
          - 59
          - 160
          - 180
        * - WIFI_STATIC_RX_BUFFER_NUM
          - 20
          - 8
          - 3
        * - WIFI_DYNAMIC_RX_BUFFER_NUM
          - 40
          - 16
          - 6
        * - WIFI_DYNAMIC_TX_BUFFER_NUM
          - 40
          - 16
          - 6
        * - WIFI_RX_BA_WIN
          - 32
          - 16
          - 6
        * - TCP_SND_BUF_DEFAULT (KB)
          - 40
          - 16
          - 6
        * - TCP_WND_DEFAULT (KB)
          - 40
          - 16
          - 6
        * - LWIP_IRAM_OPTIMIZATION
          - ENABLE
          - ENABLE
          - DISABLE
        * - TCP TX スループット (Mbit/s)
          - 38.1
          - 27.2
          - 20.4
        * - TCP RX スループット (Mbit/s)
          - 35.3
          - 24.2
          - 17.4
        * - UDP TX スループット (Mbit/s)
          - 40.6
          - 38.9
          - 34.1
        * - UDP RX スループット (Mbit/s)
          - 52.4
          - 44.5
          - 44.2

.. only:: esp32c6

     .. list-table::
        :header-rows: 1
        :widths: 10 10 10 15

        * - ランク
          - Iperf
          - 既定
          - 最小
        * - 使用可能メモリ (KB)
          - 223
          - 276
          - 299
        * - WIFI_STATIC_RX_BUFFER_NUM
          - 20
          - 8
          - 3
        * - WIFI_DYNAMIC_RX_BUFFER_NUM
          - 40
          - 16
          - 6
        * - WIFI_DYNAMIC_TX_BUFFER_NUM
          - 40
          - 16
          - 6
        * - WIFI_RX_BA_WIN
          - 32
          - 16
          - 6
        * - TCP_SND_BUF_DEFAULT (KB)
          - 40
          - 16
          - 6
        * - TCP_WND_DEFAULT (KB)
          - 40
          - 16
          - 6
        * - LWIP_IRAM_OPTIMIZATION
          - ENABLE
          - ENABLE
          - DISABLE
        * - TCP TX スループット (Mbit/s)
          - 30.5
          - 25.9
          - 16.4
        * - TCP RX スループット (Mbit/s)
          - 27.8
          - 21.6
          - 14.3
        * - UDP TX スループット (Mbit/s)
          - 37.8
          - 36.1
          - 34.6
        * - UDP RX スループット (Mbit/s)
          - 41.5
          - 36.8
          - 36.7

.. only:: esp32c2

     .. list-table::
        :header-rows: 1
        :widths: 10 10 10 15

        * - ランク
          - Iperf
          - 既定
          - 最小
        * - 使用可能メモリ (KB)
          - 37
          - 56
          - 84
        * - WIFI_STATIC_RX_BUFFER_NUM
          - 14
          - 7
          - 3
        * - WIFI_DYNAMIC_RX_BUFFER_NUM
          - 18
          - 14
          - 6
        * - WIFI_DYNAMIC_TX_BUFFER_NUM
          - 18
          - 14
          - 6
        * - WIFI_RX_BA_WIN
          - 16
          - 12
          - 6
        * - TCP_SND_BUF_DEFAULT (KB)
          - 18
          - 14
          - 6
        * - TCP_WND_DEFAULT (KB)
          - 18
          - 14
          - 6
        * - LWIP_IRAM_OPTIMIZATION
          - ENABLE
          - ENABLE
          - DISABLE
        * - TCP TX スループット (Mbit/s)
          - 21.6
          - 21.4
          - 14.3
        * - TCP RX スループット (Mbit/s)
          - 19.1
          - 17.9
          - 12.4
        * - UDP TX スループット (Mbit/s)
          - 26.4
          - 26.3
          - 25.0
        * - UDP RX スループット (Mbit/s)
          - 32.3
          - 31.5
          - 27.7

.. only:: esp32s3

     .. list-table::
        :header-rows: 1
        :widths: 25 20 25 25

        * - ランク
          - Iperf
          - 既定
          - 最小
        * - 使用可能メモリ (KB)
          - 133.9
          - 183.9
          - 273.6
        * - WIFI_STATIC_RX_BUFFER_NUM
          - 24
          - 8
          - 3
        * - WIFI_DYNAMIC_RX_BUFFER_NUM
          - 64
          - 32
          - 6
        * - WIFI_DYNAMIC_TX_BUFFER_NUM
          - 64
          - 32
          - 6
        * - WIFI_RX_BA_WIN
          - 32
          - 16
          - 6
        * - TCP_SND_BUF_DEFAULT (KB)
          - 64
          - 32
          - 6
        * - TCP_WND_DEFAULT (KB)
          - 64
          - 32
          - 6
        * - WIFI_IRAM_OPT
          - ENABLE
          - ENABLE
          - ENABLE
        * - WIFI_RX_IRAM_OPT
          - ENABLE
          - ENABLE
          - ENABLE
        * - LWIP_IRAM_OPTIMIZATION
          - ENABLE
          - ENABLE
          - DISABLE
        * - INSTRUCTION_CACHE
          - 32
          - 32
          - 16
        * - INSTRUCTION_CACHE_LINE
          - 32
          - 32
          - 32
        * - INSTRUCTION_CACHE_WAYS
          - 8
          - 8
          - 4
        * - TCP TX スループット (Mbit/s)
          - 83.93
          - 64.28
          - 23.17
        * - TCP RX スループット (Mbit/s)
          - 73.98
          - 60.39
          - 18.11
        * - UDP TX スループット (Mbit/s)
          - 98.69
          - 96.28
          - 48.78
        * - UDP RX スループット (Mbit/s)
          - 88.58
          - 86.57
          - 59.45

.. only:: esp32 or esp32s3

    .. note::
        上記は、ASUS RT-N66U ルータを使用し、シールドボックス内で単一ストリームとして測定した結果です。
        {IDF_TARGET_NAME} の CPU はデュアルコア 240 MHz です。フラッシュは QIO モード 80 MHz です。

.. only:: esp32s2

    .. note::
        上記は、ASUS RT-N66U ルータを使用し、シールドボックス内で単一ストリームとして測定した結果です。
        {IDF_TARGET_NAME} の CPU はシングルコア 240 MHz です。フラッシュは QIO モード 80 MHz です。

.. only:: esp32c3

    .. note::
        上記は、ASUS RT-N66U ルータを使用し、シールドボックス内で単一ストリームとして測定した結果です。
        {IDF_TARGET_NAME} の CPU はシングルコア 160 MHz です。フラッシュは QIO モード 80 MHz です。

.. only:: esp32c6

    .. note::
        上記は、XIAOMI AX-6000 ルータを使用し、シールドボックス内で単一ストリームとして測定した結果です。
        {IDF_TARGET_NAME} の CPU はシングルコア 160 MHz です。フラッシュは QIO モード 80 MHz です。

.. only:: esp32c2

    .. note::
        上記は、Redmi RM2100 ルータを使用し、シールドボックス内で単一ストリームとして測定した結果です。
        {IDF_TARGET_NAME} の CPU はシングルコア 120 MHz です。フラッシュは QIO モード 60 MHz です。

.. only:: esp32

    **ランク：**

     - **Iperf ランク**
        極限性能を測定するための {IDF_TARGET_NAME} 極限性能ランクです。

     - **高性能ランク**
        アプリケーションのメモリ占有が少なく高性能が必要な用途向けの {IDF_TARGET_NAME} 高性能設定ランクです。このランクでは用途に応じて RX 優先ランクまたは TX 優先ランクを選べます。

     - **既定ランク**
        使用可能メモリと性能のバランスが取れた {IDF_TARGET_NAME} の既定設定ランクです。

     - **メモリ節約ランク**
        アプリケーションが大量のメモリを必要とする用途向けです。このランクでは送受信性能が低下します。

     - **最小ランク**
        {IDF_TARGET_NAME} の最小設定ランクです。プロトコルスタックは動作に必要なメモリのみを使用します。性能要件がなくアプリケーションに広いメモリが必要な用途に適します。

.. only:: esp32s2

    **ランク：**

     - **Iperf ランク**
        極限性能を測定するための {IDF_TARGET_NAME} 極限性能ランクです。

     - **高性能ランク**
        アプリケーションのメモリ占有が少なく高性能が必要な用途向けの {IDF_TARGET_NAME} 高性能設定ランクです。

     - **既定ランク**
        使用可能メモリと性能のバランスが取れた {IDF_TARGET_NAME} の既定設定ランクです。

     - **メモリ節約ランク**
        アプリケーションが大量のメモリを必要とする用途向けです。このランクでは送受信性能が低下します。

     - **最小ランク**
        {IDF_TARGET_NAME} の最小設定ランクです。プロトコルスタックは動作に必要なメモリのみを使用します。性能要件がなくアプリケーションに広いメモリが必要な用途に適します。

.. only:: esp32c3 or esp32s3 or esp32c6

    **ランク：**

     - **Iperf ランク**
        極限性能を測定するための {IDF_TARGET_NAME} 極限性能ランクです。

     - **既定ランク**
        使用可能メモリと性能のバランスが取れた {IDF_TARGET_NAME} の既定設定ランクです。

     - **最小ランク**
        {IDF_TARGET_NAME} の最小設定ランクです。プロトコルスタックは動作に必要なメモリのみを使用します。性能要件がなくアプリケーションに広いメモリが必要な用途に適します。

.. only:: SOC_SPIRAM_SUPPORTED

    PSRAM の使用
    ++++++++++++++++++++++++++++

    PSRAM は通常、アプリケーションが多くのメモリを使用する場合に使います。このモードでは、TX バッファの種別 （``CONFIG_ESP_WIFI_TX_BUFFER``） は静的に固定されます。ハードウェア層の静的 TX バッファ数 （``CONFIG_ESP_WIFI_STATIC_TX_BUFFER_NUM``） は DMA バッファ数を示し、値を増やすと性能が向上します。
    PSRAM 使用時の推奨ランクは次のとおりです。

    .. only:: esp32

        .. list-table::
             :header-rows: 1
             :widths: 15 10 10 15 10

             * - ランク
               - Iperf
               - Default
               - Memory saving
               - Minimum
             * - 使用可能メモリ (KB)
               - 113.8
               - 152.4
               - 181.2
               - 202.6
             * - WIFI_STATIC_RX_BUFFER_NUM
               - 16
               - 8
               - 4
               - 2
             * - WIFI_DYNAMIC_RX_BUFFER_NUM
               - 128
               - 128
               - 128
               - 128
             * - WIFI_STATIC_TX_BUFFER_NUM
               - 16
               - 8
               - 4
               - 2
             * - WIFI_RX_BA_WIN
               - 16
               - 16
               - 8
               - Disable
             * - TCP_SND_BUF_DEFAULT (KB)
               - 65
               - 65
               - 65
               - 65
             * - TCP_WND_DEFAULT (KB)
               - 65
               - 65
               - 65
               - 65
             * - WIFI_IRAM_OPT
               - ENABLE
               - ENABLE
               - ENABLE
               - DISABLE
             * - WIFI_RX_IRAM_OPT
               - ENABLE
               - ENABLE
               - DISABLE
               - DISABLE
             * - LWIP_IRAM_OPTIMIZATION
               - ENABLE
               - DISABLE
               - DISABLE
               - DISABLE
             * - TCP TX スループット (Mbit/s)
               - 37.5
               - 31.7
               - 21.7
               - 14.6
             * - TCP RX スループット (Mbit/s)
               - 31.5
               - 29.8
               - 26.5
               - 21.1
             * - UDP TX スループット (Mbit/s)
               - 69.1
               - 31.5
               - 27.1
               - 24.1
             * - UDP RX スループット (Mbit/s)
               - 40.1
               - 38.5
               - 37.5
               - 36.9

    .. only:: esp32s2

        .. list-table::
             :header-rows: 1
             :widths: 10 10 10 10 15

             * - ランク
               - Iperf
               - Default
               - Memory saving
               - Minimum
             * - 使用可能メモリ (KB)
               - 70.6
               - 96.4
               - 118.8
               - 148.2
             * - WIFI_STATIC_RX_BUFFER_NUM
               - 8
               - 8
               - 6
               - 4
             * - WIFI_DYNAMIC_RX_BUFFER_NUM
               - 64
               - 64
               - 64
               - 64
             * - WIFI_STATIC_TX_BUFFER_NUM
               - 16
               - 8
               - 6
               - 4
             * - WIFI_RX_BA_WIN
               - 16
               - 6
               - 6
               - Disable
             * - TCP_SND_BUF_DEFAULT (KB)
               - 32
               - 32
               - 32
               - 32
             * - TCP_WND_DEFAULT (KB)
               - 32
               - 32
               - 32
               - 32
             * - WIFI_IRAM_OPT
               - ENABLE
               - ENABLE
               - ENABLE
               - DISABLE
             * - WIFI_RX_IRAM_OPT
               - ENABLE
               - ENABLE
               - DISABLE
               - DISABLE
             * - LWIP_IRAM_OPTIMIZATION
               - ENABLE
               - DISABLE
               - DISABLE
               - DISABLE
             * - INSTRUCTION_CACHE
               - 16
               - 16
               - 16
               - 8
             * - INSTRUCTION_CACHE_LINE
               - 16
               - 16
               - 16
               - 16
             * - DATA_CACHE
               - 8
               - 8
               - 8
               - 8
             * - DATA_CACHE_LINE
               - 32
               - 32
               - 32
               - 32
             * - TCP TX スループット (Mbit/s)
               - 40.1
               - 29.2
               - 20.1
               - 8.9
             * - TCP RX スループット (Mbit/s)
               - 21.9
               - 16.8
               - 14.8
               - 9.6
             * - UDP TX スループット (Mbit/s)
               - 50.1
               - 25.7
               - 22.4
               - 10.2
             * - UDP RX スループット (Mbit/s)
               - 45.3
               - 43.1
               - 28.5
               - 15.1

        .. note::
            ピーク性能に達するとタスクウォッチドッグが発生することがあります。CPU が低優先度タスクに時間を割けない場合に起こる正常な現象です。

    .. only:: esp32s3

        **4 ライン PSRAM：**

          .. list-table::
             :header-rows: 1
             :widths: 25 20 25 25 25

             * - ランク
               - Iperf
               - Default
               - Memory saving
               - Minimum
             * - 使用可能メモリ (KB)
               - 50.3
               - 158.7
               - 198.2
               - 228.9
             * - WIFI_STATIC_RX_BUFFER_NUM
               - 24
               - 8
               - 6
               - 4
             * - WIFI_DYNAMIC_RX_BUFFER_NUM
               - 85
               - 64
               - 32
               - 32
             * - WIFI_STATIC_TX_BUFFER_NUM
               - 32
               - 32
               - 6
               - 4
             * - WIFI_RX_BA_WIN
               - 32
               - 16
               - 12
               - Disable
             * - TCP_SND_BUF_DEFAULT (KB)
               - 85
               - 32
               - 32
               - 32
             * - TCP_WND_DEFAULT (KB)
               - 85
               - 32
               - 32
               - 32
             * - WIFI_IRAM_OPT
               - ENABLE
               - ENABLE
               - ENABLE
               - DISABLE
             * - WIFI_RX_IRAM_OPT
               - ENABLE
               - ENABLE
               - DISABLE
               - DISABLE
             * - LWIP_IRAM_OPTIMIZATION
               - ENABLE
               - DISABLE
               - DISABLE
               - DISABLE
             * - LWIP_UDP_RECVMBOX_SIZE
               - 16
               - 16
               - 16
               - 16
             * - INSTRUCTION_CACHE
               - 32
               - 16
               - 16
               - 16
             * - INSTRUCTION_CACHE_LINE
               - 32
               - 16
               - 16
               - 16
             * - INSTRUCTION_CACHE_WAYS
               - 8
               - 8
               - 8
               - 8
             * - DATA_CACHE
               - 64
               - 16
               - 16
               - 16
             * - DATA_CACHE_LINE
               - 32
               - 32
               - 32
               - 32
             * - DATA_CACHE_WAYS
               - 8
               - 8
               - 8
               - 8
             * - TCP TX スループット (Mbit/s)
               - 93.1
               - 62.5
               - 41.3
               - 42.7
             * - TCP RX スループット (Mbit/s)
               - 88.9
               - 46.5
               - 46.2
               - 37.9
             * - UDP TX スループット (Mbit/s)
               - 106.4
               - 106.2
               - 60.7
               - 50
             * - UDP RX スループット (Mbit/s)
               - 99.8
               - 92.6
               - 94.3
               - 53.3

        **8 ライン PSRAM：**

          .. list-table::
             :header-rows: 1
             :widths: 25 20 25 25 25

             * - ランク
               - Iperf
               - Default
               - Memory saving
               - Minimum
             * - 使用可能メモリ (KB)
               - 49.1
               - 151.3
               - 215.3
               - 243.6
             * - WIFI_STATIC_RX_BUFFER_NUM
               - 24
               - 8
               - 6
               - 4
             * - WIFI_DYNAMIC_RX_BUFFER_NUM
               - 85
               - 64
               - 32
               - 32
             * - WIFI_STATIC_TX_BUFFER_NUM
               - 32
               - 32
               - 6
               - 4
             * - WIFI_RX_BA_WIN
               - 32
               - 16
               - 12
               - Disable
             * - TCP_SND_BUF_DEFAULT (KB)
               - 85
               - 32
               - 32
               - 32
             * - TCP_WND_DEFAULT (KB)
               - 85
               - 32
               - 32
               - 32
             * - WIFI_IRAM_OPT
               - ENABLE
               - ENABLE
               - ENABLE
               - DISABLE
             * - WIFI_RX_IRAM_OPT
               - ENABLE
               - ENABLE
               - DISABLE
               - DISABLE
             * - LWIP_IRAM_OPTIMIZATION
               - ENABLE
               - DISABLE
               - DISABLE
               - DISABLE
             * - LWIP_UDP_RECVMBOX_SIZE
               - 16
               - 16
               - 16
               - 16
             * - INSTRUCTION_CACHE
               - 32
               - 16
               - 16
               - 16
             * - INSTRUCTION_CACHE_LINE
               - 32
               - 16
               - 16
               - 16
             * - INSTRUCTION_CACHE_WAYS
               - 8
               - 8
               - 8
               - 8
             * - DATA_CACHE
               - 64
               - 16
               - 16
               - 16
             * - DATA_CACHE_LINE
               - 32
               - 32
               - 32
               - 32
             * - DATA_CACHE_WAYS
               - 8
               - 8
               - 8
               - 8
             * - TCP TX スループット (Mbit/s)
               - 93.3
               - 58.4
               - 37.1
               - 35.6
             * - TCP RX スループット (Mbit/s)
               - 86.1
               - 43.6
               - 42.5
               - 35
             * - UDP TX スループット (Mbit/s)
               - 104.7
               - 82.2
               - 60.4
               - 47.9
             * - UDP RX スループット (Mbit/s)
               - 104.6
               - 104.8
               - 104
               - 55.7


{IDF_TARGET_NAME} の Wi-Fi 省電力モード
-----------------------------------------

本小節では Wi-Fi 省電力モードの概念と使い方を簡単に紹介します。詳細は :doc:`低消費電力モード利用ガイド <../../api-guides/low-power-mode/index>` を参照してください。

ステーションのスリープ
++++++++++++++++++++++

現在、{IDF_TARGET_NAME} の Wi-Fi は IEEE 802.11 で定義される従来型省電力モードである Modem-sleep モードをサポートしています。Modem-sleep はステーション専用モードで動作し、先に AP に接続している必要があります。有効にすると、ステーションは定期的にアクティブ状態とスリープ状態を切り替えます。スリープ中は RF、PHY、BB をオフにして消費電力を下げます。Modem-sleep でも AP との接続は維持できます。

Modem-sleep には最小・最大の省電力モードがあります。最小省電力モードでは、各 DTIM でビーコン受信のためウェイクアップします。ブロードキャストは DTIM 後に送信されるため失われません。ただし DTIM 間隔は AP が決めるため、短いと省電力効果は限られます。

最大省電力モードでは、各 listen interval でビーコン受信のためウェイクアップします。listen interval は AP の DTIM 周期より長く設定できます。DTIM 時にスリープしているとブロードキャストが失われることがあります。listen interval が長いほど省電力効果は大きいですが、ブロードキャスト損失のリスクも高まります。AP 接続前に :cpp:func:`esp_wifi_set_config()` で listen interval を設定できます。

:cpp:func:`esp_wifi_init()` の後、``esp_wifi_set_ps(WIFI_PS_MIN_MODEM)`` で Modem-sleep 最小省電力モードを、``esp_wifi_set_ps(WIFI_PS_MAX_MODEM)`` で Modem-sleep 最大省電力モードを有効にできます。AP に接続すると Modem-sleep が開始し、切断すると停止します。

``esp_wifi_set_ps(WIFI_PS_NONE)`` で Modem-sleep を完全に無効化できます。無効化すると消費電力は増えますが、Wi-Fi データのリアルタイム受信遅延は最小になります。Modem-sleep 有効時、受信遅延は DTIM 周期（最小省電力）または listen interval（最大省電力）と同程度になることがあります。

.. only:: SOC_SUPPORT_COEXISTENCE

    共存モードでは、``esp_wifi_set_ps(WIFI_PS_NONE)`` を呼んでも Wi-Fi は Wi-Fi タイムスライスの間のみアクティブで、それ以外はスリープします。英語版の `共存ポリシー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/coexist.html#coexist-policy>`_ を参照してください。

Modem-sleep の既定は WIFI_PS_MIN_MODEM です。

AP のスリープ
+++++++++++++++++++++++++++++++

現在、{IDF_TARGET_NAME} の AP は Wi-Fi 仕様の省電力機能をすべてはサポートしていません。具体的には、この AP に接続したステーション向けユニキャストのみキャッシュし、マルチキャストはキャッシュしません。{IDF_TARGET_NAME} AP に接続したステーションが省電力を有効にしていると、マルチキャストパケットが失われることがあります。

将来的には {IDF_TARGET_NAME} AP でもすべての省電力機能をサポートする予定です。

未接続状態のスリープ
+++++++++++++++++++++++++++++++

未接続状態とは、:cpp:func:`esp_wifi_start` から :cpp:func:`esp_wifi_stop` までの間、Wi-Fi 接続がない期間です。

現在、{IDF_TARGET_NAME} Wi-Fi はステーションモードで動作中、未接続状態でもスリープできます。この機能は、未接続時のステーション省電力 （``CONFIG_ESP_WIFI_STA_DISCONNECTED_PM_ENABLE``） で設定します。

未接続時のステーション省電力 （``CONFIG_ESP_WIFI_STA_DISCONNECTED_PM_ENABLE``） を有効にすると、未接続でアイドル時に RF、PHY、BB がオフになります。電流は Modem-sleep 時と同程度です。

未接続時のステーション省電力 （``CONFIG_ESP_WIFI_STA_DISCONNECTED_PM_ENABLE``） は既定で有効です。共存モードでは menuconfig で強制的に有効になります。

.. _connectionless-module-power-save:

コネクションレスモジュールの省電力
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

コネクションレスモジュールは、Wi-Fi 接続に依存しない Wi-Fi モジュールです。例として ESP-NOW、DPP、FTM があります。:cpp:func:`esp_wifi_start` から :cpp:func:`esp_wifi_stop` まで動作します。

現在、ESP-NOW がステーションモードで動作する場合、接続時・未接続時の両方でスリープをサポートしています。

コネクションレスモジュールの TX
*******************************

各コネクションレスモジュールは、追加設定なしでスリープ中の任意のタイミングで TX できます。

また、スリープ中も :cpp:func:`esp_wifi_80211_tx` を使用できます。

コネクションレスモジュールの RX
*******************************

スリープ中に RX するには、各コネクションレスモジュールで `Window` と `Interval` の 2 パラメータを設定する必要があります。

`Interval` の開始時に RF、PHY、BB をオンにし、`Window` の間維持します。この期間にコネクションレスモジュールは RX できます。

**Interval**

 - `Interval` は 1 つだけです。:cpp:func:`esp_wifi_set_connectionless_interval` で設定します。単位はミリ秒です。

 - `Interval` の既定値は `ESP_WIFI_CONNECTIONLESS_INTERVAL_DEFAULT_MODE` です。

 - `Interval` 開始時にイベント :ref:`wifi-event-connectionless-module-wake-interval-start` が送出されます。`Window` も同時に始まるため、そのイベント内で TX することを推奨します。

 - 接続状態では `Interval` の開始は TBTT に揃います。受信成功率を上げるには、送受信を同一 AP に接続し、イベント :ref:`wifi-event-connectionless-module-wake-interval-start` 内でパケットを送ると、コネクションレスモジュールの送信ウィンドウを揃えやすくなります。

 .. only:: esp32

    ESP32 では TBTT タイミングは DFS（Dynamic Frequency Scaling）の影響を受けます。ESP32 で TBTT により送信ウィンドウを揃えるには DFS を無効にしてください。

**Window**

 - 各コネクションレスモジュールは起動後に独自の `Window` を持ちます。省電力はそれらの最大値で動作します。

 - `Window` は :cpp:func:`module_name_set_wake_window` で設定します。単位はミリ秒です。

 - `Window` の既定値は最大値です。

.. list-table:: 状況別の RF、PHY、BB の使用
    :header-rows: 1

    * - Window
      - Interval が既定
      - Interval が 1 から最大
    * - 0
      - 使用しない
      - 使用しない
    * - 1 から最大
      - 既定モード
      - Window が Interval より小さいときは周期的に使用し、以上のときは常時使用

既定モード
*******************************

`Interval` が ``ESP_WIFI_CONNECTIONLESS_INTERVAL_DEFAULT_MODE`` で、ゼロでない `Window` がある場合、コネクションレスモジュールの省電力は既定モードで動作します。

既定モードでは、非 Wi-Fi プロトコルと共存しない場合、RF、PHY、BB は常時オンです。

共存時は、共存モジュールが時間分割で RF、PHY、BB を Wi-Fi コネクションレスモジュールと非 Wi-Fi モジュールに割り当てます。既定モードでは、安定した性能で周期的に RF、BB、PHY を使用できます。

Wi-Fi コネクションレスモジュールと非 Wi-Fi モジュールが共存する場合は、コネクションレスモジュールの省電力を既定モードに設定することを推奨します。
