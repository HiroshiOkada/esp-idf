****************
ネットワーク API
****************

:link_to_translation:`en:[English]`

.. only:: SOC_WIFI_SUPPORTED

   Wi-Fi
   =====

   {IDF_TARGET_NAME} の Wi-Fi API です。接続と設定の流れは :doc:`Wi-Fi ドライバーの概要 <../../api-guides/wifi-driver/overview>` を参照してください。

   .. toctree::
      :maxdepth: 1

      Wi-Fi <esp_wifi>
      ESP-NOW <esp_now>
      ESP-WIFI-MESH <esp-wifi-mesh>
      SmartConfig <esp_smartconfig>
      DPP <esp_dpp>

   Wi-Fi API のコード例は、ESP-IDF の :example:`wifi` ディレクトリにあります。

ESP-NETIF
=========

:doc:`ESP-NETIF <esp_netif>` は、アプリケーションから TCP/IP スタックを扱う抽象層です。ドライバー向けのインターフェースと、詳しい使い方も日本語です。

.. toctree::
   :maxdepth: 1

   ESP-NETIF <esp_netif>
   ESP-NETIF ドライバー <esp_netif_driver>
   ESP-NETIF プログラミング <esp_netif_programming>

アプリケーション層プロトコルは :doc:`../protocols/index` です。ESP32-S3 には内蔵 Ethernet MAC がないため、Ethernet のページは SPI Ethernet モジュール向けです。Thread は英語版です。

.. toctree::
   :maxdepth: 1

   Ethernet <esp_eth>

- `Thread（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_openthread.html>`_
