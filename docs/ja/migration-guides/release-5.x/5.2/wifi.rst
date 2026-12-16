Wi-Fi
=======

:link_to_translation:`en:[English]`

Wi-Fi エンタープライズセキュリティ
------------------------------------

`esp_wpa2.h` で定義されている API は非推奨になりました。`esp_eap_client.h` の新しい API を使ってください。

Wi-Fi 切断理由コード
----------------------

イベント WIFI_EVENT_STA_DISCONNECTED では、元の理由コード WIFI_REASON_NO_AP_FOUND が次のように分割されました。

- REASON_NO_AP_FOUND （元の理由コードで、一部の場面では引き続き使われます）
- REASON_NO_AP_FOUND_IN_RSSI_THRESHOLD
- REASON_NO_AP_FOUND_IN_AUTHMODE_THRESHOLD
- REASON_NO_AP_FOUND_W_COMPATIBLE_SECURITY

詳細は、:ref:`esp_wifi_reason_code` を参照してください。

Wi-Fi 複数アンテナ
--------------------

Wi-Fi の複数アンテナ API は非推奨になります。`esp_phy.h` の新しい API を使ってください。
