:orphan:

クラシック Bluetooth
======================

:link_to_translation:`en:[English]`

Bluedroid
-----------

- 次の Bluedroid API が変更されました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_bt_main.h`

        - 関数 ``esp_bluedroid_init`` は非推奨になり、``esp_bluedroid_init_with_cfg`` に置き換えられました。
        - ``esp_bluedroid_init_with_cfg`` の引数として、新しい設定構造体 ``esp_bluedroid_config_t`` が導入されました。この構造体のフィールド ``ssp_en`` が、ペアリングモードを決めます。

- ペアリングモードを実行時に設定できるようになったため、設定 ``CONFIG_BT_SSP_ENABLED`` は削除されました。
