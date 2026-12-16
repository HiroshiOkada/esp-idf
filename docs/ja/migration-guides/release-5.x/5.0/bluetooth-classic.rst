:orphan:

クラシック Bluetooth
======================

:link_to_translation:`en:[English]`

Bluedroid
-----------

    - :component_file:`bt/host/bluedroid/api/include/api/esp_hf_defs.h`

        - :cpp:enum:`esp_hf_cme_err_t` 内

            - ``ESP_HF_CME_MEMEORY_FULL`` は ``ESP_HF_CME_MEMORY_FULL`` に改名されました。
            - ``ESP_HF_CME_MEMEORY_FAILURE`` は ``ESP_HF_CME_MEMORY_FAILURE`` に改名されました。

    - :component_file:`bt/host/bluedroid/api/include/api/esp_hf_ag_api.h`

        - ``esp_bt_hf_init(esp_bd_addr_t remote_addr)`` は ``esp_hf_ag_init(void)`` に変更されました。

        - ``esp_bt_hf_deinit(esp_bd_addr_t remote_addr)`` は ``esp_hf_ag_deinit(void)`` に変更されました。

            この変更に伴い、`bt_bdaddr_t init` と `bt_bdaddr_t deinit` は `union btc_arg_t` から削除されました。

        - ``esp_bt_hf_register_callback`` は ``esp_hf_ag_register_callback`` に変更されました。

        - ``esp_bt_hf_connect`` は ``esp_hf_ag_slc_connect`` に変更されました。

        - ``esp_bt_hf_disconnect`` は ``esp_hf_ag_slc_disconnect`` に変更されました。

        - ``esp_bt_hf_connect_audio`` は ``esp_hf_ag_audio_connect`` に変更されました。

        - ``esp_bt_hf_disconnect_audio`` は ``esp_hf_ag_audio_disconnect`` に変更されました。

        - ``esp_bt_hf_vra`` は ``esp_hf_ag_vra_control`` に変更されました。

        - ``esp_bt_hf_volume_control`` は ``esp_hf_ag_volume_control`` に変更されました。

        - ``esp_hf_unat_response`` は ``esp_hf_ag_unknown_at_send`` に変更されました。

        - ``esp_bt_hf_cmee_response`` は ``esp_hf_ag_cmee_send`` に変更されました。

        - ``esp_bt_hf_indchange_notification`` は ``esp_hf_ag_devices_status_indchange`` に変更されました。

        - ``esp_bt_hf_cind_response`` は ``esp_hf_ag_cind_response`` に変更されました。

        - ``esp_bt_hf_cops_response`` は ``esp_hf_ag_cops_response`` に変更されました。

        - ``esp_bt_hf_clcc_response`` は ``esp_hf_ag_clcc_response`` に変更されました。

        - ``esp_bt_hf_cnum_response`` は ``esp_hf_ag_cnum_response`` に変更されました。

        - ``esp_bt_hf_bsir`` は ``esp_hf_ag_bsir`` に変更されました。

        - ``esp_bt_hf_answer_call`` は ``esp_hf_ag_answer_call`` に変更されました。

        - ``esp_bt_hf_reject_call`` は ``esp_hf_ag_reject_call`` に変更されました。

        - ``esp_bt_hf_out_call`` は ``esp_hf_ag_out_call`` に変更されました。

        - ``esp_bt_hf_end_call`` は ``esp_hf_ag_end_call`` に変更されました。

        - ``esp_bt_hf_register_data_callback`` は ``esp_hf_ag_register_data_callback`` に変更されました。

        - ``esp_hf_outgoing_data_ready`` は ``esp_hf_ag_outgoing_data_ready`` に変更されました。
