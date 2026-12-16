低消費電力 Bluetooth
======================

:link_to_translation:`en:[English]`

Bluedroid
-----------

    次の Bluedroid のマクロ、型、および関数が改名されました。

    - :component_file:`bt/host/bluedroid/api/include/api/esp_gap_ble_api.h`

        - :cpp:enum:`esp_gap_ble_cb_event_t` 内:

            - ``ESP_GAP_BLE_SET_PREFERED_DEFAULT_PHY_COMPLETE_EVT`` は ``ESP_GAP_BLE_SET_PREFERRED_DEFAULT_PHY_COMPLETE_EVT`` に改名されました。
            - ``ESP_GAP_BLE_SET_PREFERED_PHY_COMPLETE_EVT`` は ``ESP_GAP_BLE_SET_PREFERRED_PHY_COMPLETE_EVT`` に改名されました。
            - ``ESP_GAP_BLE_CHANNEL_SELETE_ALGORITHM_EVT`` は ``ESP_GAP_BLE_CHANNEL_SELECT_ALGORITHM_EVT`` に改名されました。

        - ``esp_ble_wl_opration_t`` は :cpp:enum:`esp_ble_wl_operation_t` に改名されました。
        - ``esp_ble_gap_cb_param_t.pkt_data_lenth_cmpl`` は ``pkt_data_length_cmpl`` に改名されました。
        - ``esp_ble_gap_cb_param_t.update_whitelist_cmpl.wl_opration`` は ``wl_operation`` に改名されました。
        - ``esp_ble_gap_set_prefered_default_phy`` は :cpp:func:`esp_ble_gap_set_preferred_default_phy` に改名されました。
        - ``esp_ble_gap_set_prefered_phy`` は :cpp:func:`esp_ble_gap_set_preferred_phy` に改名されました。

    - :component_file:`bt/host/bluedroid/api/include/api/esp_gatt_defs.h`

        - :cpp:enum:`esp_gatt_status_t` 内:

            - ``ESP_GATT_ENCRYPED_MITM`` は ``ESP_GATT_ENCRYPTED_MITM`` に改名されました。
            - ``ESP_GATT_ENCRYPED_NO_MITM`` は ``ESP_GATT_ENCRYPTED_NO_MITM`` に改名されました。

Nimble
--------

    次の Nimble の API が削除されました。

    - :component_file:`bt/host/nimble/esp-hci/include/esp_nimble_hci.h`

        - ``esp_err_t esp_nimble_hci_and_controller_init(void)`` は削除されました。

            - コントローラーの初期化、有効化、および HCI の初期化の呼び出しは、`nimble_port_init` へ移動しました。この関数は直接削除できます。

        - ``esp_err_t esp_nimble_hci_and_controller_deinit(void)`` は削除されました。

            - コントローラーの初期化解除、無効化、および HCI の初期化解除の呼び出しは、`nimble_port_deinit` へ移動しました。この関数は直接削除できます。

ESP-BLE-MESH
--------------

    次の ESP-BLE-MESH のマクロが改名されました。

    - :component_file:`bt/esp_ble_mesh/api/esp_ble_mesh_defs.h`

        - :cpp:enum:`esp_ble_mesh_prov_cb_event_t` 内:

            - ``ESP_BLE_MESH_PROVISIONER_DRIECT_ERASE_SETTINGS_COMP_EVT`` は ``ESP_BLE_MESH_PROVISIONER_DIRECT_ERASE_SETTINGS_COMP_EVT`` に改名されました。
