:orphan:

クラシック Bluetooth
========================

:link_to_translation:`en:[English]`

Bluedroid
-------------

    次の Bluedroid API は非推奨となり、削除されました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_bt_device.h`

        - ``esp_err_t esp_bt_dev_set_device_name(const char *name)`` を削除します。

            - デバイス名を設定する API は、``esp_err_t esp_bt_gap_set_device_name(const char *name)`` または ``esp_err_t esp_ble_gap_set_device_name(const char *name)`` に置き換えられました。元の関数は非推奨になりました。

        - ``esp_err_t esp_bt_dev_get_device_name(void)`` を削除します。

            - デバイス名を取得する API は、``esp_err_t esp_bt_gap_get_device_name(void)`` または ``esp_err_t esp_ble_gap_get_device_name(void)`` に置き換えられました。元の関数は非推奨になりました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_spp_api.h`

        - ``esp_err_t esp_spp_init(esp_spp_mode_t mode)`` を削除します。

            - SPP の初期化 API は、``esp_err_t esp_spp_enhanced_init(const esp_spp_cfg_t *cfg)`` に置き換えられました。
            - ``esp_spp_enhanced_init`` のパラメータとして、新しい設定構造体 ``esp_spp_cfg_t`` が導入されました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_hf_ag_api.h`

        - ``esp_err_t esp_hf_ag_devices_status_indchange(...)`` を削除します。

            - HFP クライアントへインジケータレポートを送る API は、``esp_hf_ag_ciev_report(...)`` に置き換えられました。

     - :component_file:`/bt/host/bluedroid/api/include/api/esp_gap_bt_api.h`

        - ``ESP_BT_GAP_RSSI_HIGH_THRLD`` と ``ESP_BT_GAP_RSSI_LOW_THRLD`` を削除します。

            - RSSI の下限および上限のしきい値のマクロは削除されました。

    次の Bluedroid API は変更されました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_sdp_api.h`

        - 構造体 ``esp_bluetooth_sdp_hdr_overlay_t`` のフィールド ``user2_ptr_len`` と ``user2_ptr`` は、SDP レコードの作成や検索では使われないため、削除されました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_a2dp_api.h`

        - 構造体 ``esp_a2d_media_ctrl_t`` のフィールド ``ESP_A2D_MEDIA_CTRL_STOP`` は削除され、``ESP_A2D_MEDIA_CTRL_SUSPEND`` に置き換えられました。

        - 構造体 ``esp_a2d_mcc_t`` のフィールド ``sbc, m12, m24 and atrac`` は削除され、``sbc_info, m12_info, m24_info and atrc_info`` に置き換えられました。

        - マクロ ``ESP_A2D_SBC_CIE_ALLOC_MTHD_SRN`` は ``ESP_A2D_SBC_CIE_ALLOC_MTHD_SNR`` に名前が変更されました。古いマクロは後方互換性のために残されていますが、非推奨であり、コンパイル時に警告を出します。
