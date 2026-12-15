Bluetooth 共通
================

:link_to_translation:`en:[English]`

次の Bluetooth 共通ヘッダーの宣言が移動しました。

.. only:: esp32

    - :component_file:`/bt/include/esp32/include/esp_bt.h`

        - ``esp_wifi_bt_power_domain_on`` と ``esp_wifi_bt_power_domain_off`` の宣言は、``esp_bt.h`` から ``esp_phy_init.h`` へ移動しました。これらはコンポーネント ``esp_phy`` に属し、お客様が使うことは想定されていないためです。

.. only:: esp32c3 or esp32s3

    - :component_file:`/bt/include/esp32c3/include/esp_bt.h`

        - ``esp_wifi_bt_power_domain_on`` と ``esp_wifi_bt_power_domain_off`` の宣言は、``esp_bt.h`` から ``esp_phy_init.h`` へ移動しました。これらはコンポーネント ``esp_phy`` に属し、お客様が使うことは想定されていないためです。
