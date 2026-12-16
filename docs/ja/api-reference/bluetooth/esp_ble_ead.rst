暗号化アドバタイズデータ (EAD)
========================================

:link_to_translation:`en:[English]`

概要
--------

暗号化アドバタイズデータ (EAD) は、Bluetooth Core Specification 5.4 で導入されました。デバイスは 1 つ以上のアドバタイズ構造を AES-CCM で暗号化でき、対応するセッション鍵と IV を持つピアだけが平文を復元できます。

Bluedroid ホストは、これを ``esp_ble_ead.h`` にある同期 API の組として公開します。暗号化と復号はホスト側で行われ、コントローラの機能ビットは不要です。

これらの API は、``CONFIG_BT_BLE_FEAT_ENC_ADV_DATA`` を有効にするとコンパイルされます。

GAP の Key Material キャラクタリスティック (UUID 0x2B88、``CONFIG_BT_GATTS_KEY_MATERIAL_CHAR``) は、ペリフェラルがセッション鍵と IV を公開する標準的な方法です。このオプションを有効にすると、EAD の API も一緒に選ばれます。:cpp:func:`esp_ble_gap_set_key_material` を呼び出して値を設定すると、ピアは暗号化された GATT 接続経由でその値を読み取り、:cpp:func:`esp_ble_ead_decrypt` で復号できます。

事前共有鍵をすでに持っているセントラルには、``CONFIG_BT_BLE_FEAT_ENC_ADV_DATA`` だけが必要です。

アプリケーション例
--------------------

- :example:`bluetooth/bluedroid/ble/ble_enc_adv_data/enc_adv_data_prph` は、アドバタイズデータを暗号化し、GAP サービスを通じて Key Material を公開する方法を示します。

- :example:`bluetooth/bluedroid/ble/ble_enc_adv_data/enc_adv_data_cent` は、暗号化されたアドバタイズデータをスキャンし、Key Material を読み取るか、それを使った後に復号する方法を示します。

menuconfig では、``Bluedroid Options`` > ``Encrypted Advertising Data (EAD)`` を参照してください。

API リファレンス
--------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp_ble_ead.html>`_
