Wi-Fi MAC プロトコル
====================

:link_to_translation:`en:[English]`

Wi-Fi HT20/40
-------------

.. only:: esp32 or esp32s2 or esp32c3 or esp32s3 or esp32c5 or esp32c6

    {IDF_TARGET_NAME} は Wi-Fi 帯域幅 HT20 または HT40 をサポートし、HT20/40 共存はサポートしません。:cpp:func:`esp_wifi_set_bandwidth()` で、ステーションまたは AP の既定帯域幅を変更できます。{IDF_TARGET_NAME} のステーションおよび AP の既定帯域幅は HT40 です。

    ステーションモードでは、実際の帯域幅はまず Wi-Fi 接続時にネゴシエーションされます。ステーションと接続先 AP の両方が HT40 をサポートする場合にのみ HT40 となり、それ以外は HT20 です。接続先 AP の帯域幅が変わった場合、Wi-Fi を切断せずに実際の帯域幅が再度ネゴシエーションされます。

    同様に AP モードでは、AP と接続するステーションの間で実際の帯域幅がネゴシエーションされます。AP と接続ステーションのいずれか一方が HT40 をサポートしていれば HT40、それ以外は HT20 です。

    ステーション / AP 共存モードでは、ステーションと AP がそれぞれ個別に HT20/40 を構成できます。ステーションと AP の両方が HT40 にネゴシエーションされた場合、{IDF_TARGET_NAME} ではステーションは常に AP より優先度が高いため、HT40 チャネルはステーションのチャネルである必要があります。たとえば AP の構成帯域幅が HT40 で、プライマリチャネルが 6、セカンダリチャネルが 10 の場合、ステーションがプライマリ 6・セカンダリ 2 のルータに接続していれば、AP の実際のチャネルは自動的にプライマリ 6・セカンダリ 2 に変更されます。

    理論上、HT40 の最大生 PHY データレートは 150 Mbps で HT20 は 72 Mbps のため、HT40 の方がスループットが良くなります。しかし、{IDF_TARGET_NAME} デバイスの周囲に他の Wi-Fi デバイスが多すぎるなど、特殊な環境で使用する場合は HT40 の性能が低下することがあります。アプリケーションで同様のシナリオをサポートする必要がある場合は、帯域幅を常に HT20 に構成することを推奨します。

.. only:: esp32c5

    .. note::

        2.4 GHz + 5 GHz バンドモード（``WIFI_BAND_MODE_AUTO``）で動作する場合は、:cpp:func:`esp_wifi_set_bandwidths()` で 2.4 GHz バンドと 5 GHz バンドの帯域幅をそれぞれ個別に構成できます。


.. only:: esp32c2

    {IDF_TARGET_NAME} は Wi-Fi 帯域幅 HT20 をサポートし、HT40 または HT20/40 共存はサポートしません。

Wi-Fi QoS
---------

{IDF_TARGET_NAME} は、WFA Wi-Fi QoS 認定に必要なすべての必須機能をサポートしています。

Wi-Fi 仕様では 4 つの AC（Access Category）が定義され、各 AC は Wi-Fi チャネルへアクセスする優先度を持ちます。また、802.11D や TCP/IP プリシーデンスなど、他プロトコルの QoS 優先度を Wi-Fi AC へマップするルールも定義されています。

下の表は、{IDF_TARGET_NAME} において IP プリシーデンスが Wi-Fi AC へどのようにマップされるかを示します。各 AC で AMPDU がサポートされるかも示しています。表は優先度の高い順です。つまり AC_VO が最も高い優先度です。

+------------------+------------------------+-----------------+
| IP Precedence    | Wi-Fi AC               |  Support AMPDU? |
+==================+========================+=================+
| 6, 7             | AC_VO (Voice)          |  No             |
+------------------+------------------------+-----------------+
| 4, 5             | AC_VI (Video)          |  Yes            |
+------------------+------------------------+-----------------+
| 3, 0             | AC_BE (Best Effort)    |  Yes            |
+------------------+------------------------+-----------------+
| 1, 2             | AC_BK (Background)     |  Yes            |
+------------------+------------------------+-----------------+

アプリケーションは、ソケットオプション IP_TOS で IP プリシーデンスを構成することで QoS 機能を利用できます。ソケットを VI キューで使う例を次に示します。::

    const int ip_precedence_vi = 4;
    const int ip_precedence_offset = 5;
    int priority = (ip_precedence_vi << ip_precedence_offset);
    setsockopt(socket_id, IPPROTO_IP, IP_TOS, &priority, sizeof(priority));

理論上、優先度の高い AC は低い AC より性能が良くなりますが、常にそうとは限りません。Wi-Fi QoS の使い方についての提案は次のとおりです。

 - 本当に重要なアプリケーションのトラフィックは AC_VO キューに置けます。ただし、AC_VO キューで大量トラフィックを使うのは避けてください。同じキューを使う管理フレームへ影響を与える可能性があります。なお AC_VO キューは AMPDU をサポートせず、大量トラフィックでは他キューより性能が良くなるとは限りません。
 - 異なる AMPDU 対応プリシーデンスを 2 つ以上同時に使うのは避けてください。たとえばソケット A がプリシーデンス 0、ソケット B が 1、ソケット C が 2 の場合、メモリを多く消費する不良な設計になり得ます。具体的には、Wi-Fi ドライバーはプリシーデンスごとに Block Ack セッションを生成する可能性があり、Block Ack セッションのセットアップにはより多くのメモリが必要です。


Wi-Fi Aggregate MAC Protocol Data Unit (AMPDU)
----------------------------------------------

{IDF_TARGET_NAME} は AMPDU の受信と送信の両方をサポートしており、AMPDU は Wi-Fi スループットを大きく向上させます。

一般に AMPDU は有効にすべきです。AMPDU を無効にするのは通常デバッグ目的です。


Wi-Fi AMSDU
-----------

.. only:: not SOC_SPIRAM_SUPPORTED

    {IDF_TARGET_NAME} は AMSDU の受信をサポートしています。

.. only:: SOC_SPIRAM_SUPPORTED

    {IDF_TARGET_NAME} は AMSDU の受信と送信をサポートしています。AMSDU 送信の有効化にはより多くのメモリが必要なため、AMSDU 送信は既定では無効です。WiFi AMSDU TX （``CONFIG_ESP_WIFI_AMSDU_TX_ENABLED``）を選択して AMSDU 送信機能を有効にしてください。これは SPI RAM （``CONFIG_SPIRAM``） に依存します。

Wi-Fi Fragment
--------------

.. only:: not SOC_WIFI_TXOP_SUPPORT

    {IDF_TARGET_NAME} は Wi-Fi フラグメントの受信をサポートしますが、送信はサポートしません。

.. only:: SOC_WIFI_TXOP_SUPPORT

    {IDF_TARGET_NAME} は Wi-Fi フラグメントの受信と送信の両方をサポートしています。
