****************
ネットワーク API
****************

:link_to_translation:`en:[English]`

.. only:: SOC_WIFI_SUPPORTED

   Wi-Fi
   =====

   {IDF_TARGET_NAME} の Wi-Fi API です。接続と設定の流れは :doc:`Wi-Fi ドライバーの概要 <../../api-guides/wifi-driver/overview>` を参照してください。ESP-NOW、SmartConfig、DPP などの個別ページは英語版です。

   .. toctree::
      :maxdepth: 1

      Wi-Fi <esp_wifi>
      ESP-NOW（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_now.html>
      ESP-WIFI-MESH（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp-wifi-mesh.html>
      SmartConfig（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_smartconfig.html>
      DPP（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_dpp.html>

   Wi-Fi API のコード例は、ESP-IDF の :example:`wifi` ディレクトリにあります。

ESP-NETIF
=========

:doc:`ESP-NETIF <esp_netif>` は、アプリケーションから TCP/IP スタックを扱う抽象層です。ドライバー向けのインターフェースと、詳しい使い方も日本語です。

.. toctree::
   :maxdepth: 1

   ESP-NETIF <esp_netif>
   ESP-NETIF ドライバー <esp_netif_driver>
   ESP-NETIF プログラミング <esp_netif_programming>

アプリケーション層プロトコルは :doc:`../protocols/index` です。Ethernet と Thread は英語版です。

- `Ethernet <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_eth.html>`_
- `Thread <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_openthread.html>`_
