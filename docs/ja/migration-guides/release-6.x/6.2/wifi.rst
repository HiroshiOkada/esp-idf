Wi-Fi
=========

:link_to_translation:`en:[English]`

Wi-Fi エンタープライズ
--------------------------

フェーズ 2 認証
~~~~~~~~~~~~~~~~~~~

``esp_eap_client_set_phase2_method()`` は、EAP-TTLS と EAP-PEAP の両方について、フェーズ 2 の方式を設定します。トンネル内の EAP-GTC （``ESP_EAP_PHASE2_GTC``） も含みます。

``type`` が ``esp_eap_phase2_types`` の値でないとき、``esp_eap_client_set_phase2_method()`` は ``ESP_ERR_INVALID_ARG`` を返します。オンチップの Wi-Fi を持つ機器では、``esp_eap_client_set_ttls_phase2_method()`` はその関数へ転送し、同じエラーを返します。以前は、範囲外の値は ``auth=MSCHAPV2`` として保存され、呼び出しは ``ESP_OK`` を返していました。

削除された関数
~~~~~~~~~~~~~~~~~~

``esp_wpa2.h`` は、すでに削除されています。``esp_wpa2_api_port.c`` のラッパー実装も削除されたため、これらのシンボルは ``libwpa_supplicant.a`` に含まれなくなりました。プロトタイプを自ら宣言していたコードは、リンク時に失敗します。``esp_eap_client.h`` の代替を呼んでください。

- ``esp_wifi_sta_wpa2_ent_enable()``: ``esp_wifi_sta_enterprise_enable()`` を使ってください
- ``esp_wifi_sta_wpa2_ent_disable()``: ``esp_wifi_sta_enterprise_disable()`` を使ってください
- ``esp_wifi_sta_wpa2_ent_set_identity()`` / ``esp_wifi_sta_wpa2_ent_clear_identity()``: ``esp_eap_client_set_identity()`` / ``esp_eap_client_clear_identity()`` を使ってください
- ``esp_wifi_sta_wpa2_ent_set_username()`` / ``esp_wifi_sta_wpa2_ent_clear_username()``: ``esp_eap_client_set_username()`` / ``esp_eap_client_clear_username()`` を使ってください
- ``esp_wifi_sta_wpa2_ent_set_password()`` / ``esp_wifi_sta_wpa2_ent_clear_password()``: ``esp_eap_client_set_password()`` / ``esp_eap_client_clear_password()`` を使ってください
- ``esp_wifi_sta_wpa2_ent_set_new_password()`` / ``esp_wifi_sta_wpa2_ent_clear_new_password()``: ``esp_eap_client_set_new_password()`` / ``esp_eap_client_clear_new_password()`` を使ってください
- ``esp_wifi_sta_wpa2_ent_set_ca_cert()`` / ``esp_wifi_sta_wpa2_ent_clear_ca_cert()``: ``esp_eap_client_set_ca_cert()`` / ``esp_eap_client_clear_ca_cert()`` を使ってください
- ``esp_wifi_sta_wpa2_ent_set_cert_key()`` / ``esp_wifi_sta_wpa2_ent_clear_cert_key()``: ``esp_eap_client_set_certificate_and_key()`` / ``esp_eap_client_clear_certificate_and_key()`` を使ってください
- ``esp_wifi_sta_wpa2_ent_set_disable_time_check()`` / ``esp_wifi_sta_wpa2_ent_get_disable_time_check()``: ``esp_eap_client_set_disable_time_check()`` / ``esp_eap_client_get_disable_time_check()`` を使ってください
- ``esp_wifi_sta_wpa2_ent_set_ttls_phase2_method()``: ``esp_eap_client_set_phase2_method()`` を使ってください
- ``esp_wifi_sta_wpa2_set_suiteb_192bit_certification()``: ``esp_eap_client_set_suiteb_192bit_certification()`` を使ってください
- ``esp_wifi_sta_wpa2_ent_set_pac_file()``: ``esp_eap_client_set_pac_file()`` を使ってください
- ``esp_wifi_sta_wpa2_ent_set_fast_phase1_params()``: ``esp_eap_client_set_fast_params()`` を使ってください
- ``esp_wifi_sta_wpa2_use_default_cert_bundle()``: ``esp_eap_client_use_default_cert_bundle()`` を使ってください

Fine Timing Measurement（FTM）
-------------------------------

FTM の Initiator と Responder は、IEEE 802.1AS-2020 で定義された PTP 互換のバースト拡張（``wifi_ftm_initiator_cfg_t::ptp_compatible`` と ``log_sync_intvl``）に対応するようになりました。これは FTM 上で時刻同期を運ぶために使います。Responder の要求判定コールバック（``wifi_ftm_req_cb_t``）は、カムバック時間付きで ``WIFI_FTM_RESP_RETRY_LATER`` を返し、IEEE 802.11-2024 の Status Indication "Request failed"（IEEE 802.11-2024 §9.4.2.166、Table 9-321）に対応します。:example:`ftm <wifi/ftm>` の例は、PTP 互換バーストを示します。
