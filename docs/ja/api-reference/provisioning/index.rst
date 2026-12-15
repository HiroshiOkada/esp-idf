プロビジョニング API
********************

:link_to_translation:`en:[English]`

この文書では、デバイスを :doc:`Wi-Fi <../network/esp_wifi>` または `Thread（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_openthread.html>`__ のネットワークへ接続する方法を説明します。

.. toctree::
    :maxdepth: 1

    protocomm
    provisioning

上記の API のコード例は、`network_provisioning <https://github.com/espressif/idf-extra-components/tree/master/network_provisioning/examples>`__ コンポーネントにあります。

.. only:: SOC_WIFI_SUPPORTED

    .. toctree::
        :maxdepth: 1

        SmartConfig <../network/esp_smartconfig>

    上記の API のコード例は :example:`wifi/smart_config` にあります。

    .. toctree::
        :maxdepth: 1

        DPP <../network/esp_dpp>

    上記の API のコード例は :example:`wifi/wifi_easy_connect/dpp-enrollee` にあります。
