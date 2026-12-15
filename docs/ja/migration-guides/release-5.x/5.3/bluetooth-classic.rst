:orphan:

クラシック Bluetooth
======================

:link_to_translation:`en:[English]`

Bluedroid
-----------

    以下の Bluedroid API は非推奨になりました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_bt_device.h`

        - ``esp_err_t esp_bt_dev_set_device_name(const char *name)`` は非推奨になりました。

            - デバイス名を設定する API は、``esp_err_t esp_bt_gap_set_device_name(const char *name)`` または ``esp_err_t esp_ble_gap_set_device_name(const char *name)`` に置き換えられました。元の関数は非推奨になりました。

        - ``esp_err_t esp_bt_dev_get_device_name(void)`` は非推奨になりました。

            - デバイス名を取得する API は、``esp_err_t esp_bt_gap_get_device_name(void)`` または ``esp_err_t esp_ble_gap_get_device_name(void)`` に置き換えられました。元の関数は非推奨になりました。
