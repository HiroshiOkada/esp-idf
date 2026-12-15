Wi-Fi
=========

:link_to_translation:`en:[English]`

この文書では、リリース v6.0 における Wi-Fi 関連の破壊的変更の概要を説明します。

削除された関数と型
----------------------

次の関数と型が削除されました。

- **DPP:**
    - DPP のイベントコールバック ``esp_supp_dpp_event_cb_t`` とイベント列挙型 ``esp_supp_dpp_event_t`` は削除されました。Wi-Fi イベントを直接使ってください （例: ``WIFI_EVENT_DPP_URI_READY``、``WIFI_EVENT_DPP_CFG_RECVD``、``WIFI_EVENT_DPP_FAILED``）。

- **RRM:** 関数 ``esp_rrm_send_neighbor_rep_request`` は削除されました。代わりに ``esp_rrm_send_neighbor_report_request`` を使ってください。

- **アンテナ設定:**
    - 関数 ``esp_wifi_set_ant_gpio``、``esp_wifi_get_ant_gpio``、``esp_wifi_set_ant``、``esp_wifi_get_ant`` は削除されました。``esp_phy`` コンポーネントの同等の関数である ``esp_phy_set_ant_gpio``、``esp_phy_get_ant_gpio``、``esp_phy_set_ant``、``esp_phy_get_ant`` を使ってください。

- **ESP-NOW:** 関数 ``esp_wifi_config_espnow_rate`` は削除されました。代わりに ``esp_now_set_peer_rate_config`` を使ってください。

削除された変数、マクロ、列挙値
----------------------------------

- **認証モード:** 認証モード ``WIFI_AUTH_WPA3_EXT_PSK`` と ``WIFI_AUTH_WPA3_EXT_PSK_MIXED_MODE`` は削除されました。代わりに ``WIFI_AUTH_WPA3_PSK`` を使ってください。

- **ネイバーレポートイベント:** 構造体 ``wifi_event_neighbor_report_t`` の ``report`` フィールドは削除されました。フレキシブル配列メンバである ``n_report`` フィールドを代わりに使ってください。

- **Wi-Fi インターフェース:** ヘッダーファイル ``components/esp_wifi/include/esp_interface.h`` は削除されました。列挙型 ``wifi_interface_t`` は、:project_file:`components/esp_wifi/include/esp_wifi_types_generic.h` で定義されるようになりました。列挙値 （例: ``WIFI_IF_STA``、``WIFI_IF_AP``） は、``ESP_IF_WIFI_STA`` や ``ESP_IF_WIFI_AP`` などに基づいて定義されなくなりました。

- **Wi-Fi インターフェースマクロ:** マクロ ``ESP_IF_WIFI_STA`` と ``ESP_IF_WIFI_AP`` は削除されました。列挙値 ``WIFI_IF_STA`` と ``WIFI_IF_AP`` を直接使ってください。

- **Wi-Fi 切断理由:** 切断理由コード ``WIFI_REASON_ASSOC_EXPIRE``、``WIFI_REASON_NOT_AUTHED``、``WIFI_REASON_NOT_ASSOCED`` は削除されました。それぞれ ``WIFI_REASON_AUTH_EXPIRE``、``WIFI_REASON_CLASS2_FRAME_FROM_NONAUTH_STA``、``WIFI_REASON_CLASS3_FRAME_FROM_NONASSOC_STA`` を使ってください。

- **NAN:**
    - 構造体 ``wifi_nan_publish_cfg_t``、``wifi_nan_subscribe_cfg_t``、``wifi_nan_followup_params_t``、``wifi_event_ndp_indication_t``、``wifi_event_ndp_confirm_t`` のフィールド ``svc_info`` は削除されました。同等のフィールド ``ssi`` と ``ssi_len`` を代わりに使ってください。
    - 構造体 ``wifi_event_nan_receive_t`` のフィールド ``peer_svc_info`` は削除されました。同等のフィールド ``ssi`` と ``ssi_len`` を代わりに使ってください。

- **FTM:** 構造体 ``wifi_ftm_initiator_cfg_t`` のフィールド ``use_get_report_api`` と、構造体 ``wifi_event_ftm_report_t`` のフィールド ``ftm_report_data`` は削除されました。生の FTM レポートデータを取得するには、代わりに ``esp_wifi_ftm_get_report`` を使ってください。

- **Wi-Fi 帯域幅:** 列挙値 ``WIFI_BW_HT20`` と ``WIFI_BW_HT40`` は削除されました。列挙値 ``WIFI_BW20`` と ``WIFI_BW40`` を直接使ってください。

変更された関数と型
----------------------

次の Wi-Fi 関数が変更されました。

- **DPP:** 関数 ``esp_supp_dpp_init`` はコールバックを受け取らなくなりました。``esp_supp_dpp_init(void)`` として呼び出してください。

- **WPS:** 関数 ``esp_wifi_wps_start`` は引数 ``timeout_ms`` を受け取らなくなりました。``esp_wifi_wps_start(void)`` として呼び出してください。

- **NAN:**
    - NAN の API は、NAN 同期 （NAN-Sync） と NAN 非同期サービスディスカバリ （NAN-USD） という、2 つの独立した動作モード （ロール） の間で共有できるよう変更されました。
        - ``esp_wifi_nan_sync_start`` と ``esp_wifi_nan_sync_stop`` が、以前の ``esp_wifi_nan_start`` / ``esp_wifi_nan_stop`` の組に代わります。
        - 接頭辞 ``esp_wifi_nan_*`` で始まる関数は、NAN-Sync と NAN-USD の両方のモードで共有されます （例: ``esp_wifi_nan_publish_service`` と ``esp_wifi_nan_subscribe_service``）。
        - 同期された NAN の設定を初期化するときは、以前のマクロ ``WIFI_NAN_CONFIG_DEFAULT()`` の代わりに ``WIFI_NAN_SYNC_CONFIG_DEFAULT()`` を使ってください。
        - 構造体 ``wifi_nan_config_t`` は ``wifi_nan_sync_config_t`` に名前が変更されました。``wifi_config_t.nan`` などの宣言は、新しい型を使うよう更新してください。
        - NAN データパスの API と、それに関連する構造体は、NAN 同期 （NAN-Sync） のクラスタに対してのみ有効です。
    - Wi-Fi イベント ``WIFI_EVENT_NAN_STARTED`` / ``WIFI_EVENT_NAN_STOPPED`` は、``WIFI_EVENT_NAN_SYNC_STARTED`` / ``WIFI_EVENT_NAN_SYNC_STOPPED`` に名前が変更されました。
    - 関数 ``esp_wifi_nan_publish_service`` の引数 ``ndp_resp_needed`` は、構造体 ``wifi_nan_publish_cfg_t`` へ移されました。
    - 構造体 ``wifi_nan_wfa_ssi_t`` の ``proto`` フィールドは ``uint8_t`` として宣言されるようになりました （以前は ``wifi_nan_svc_proto_t``）。このフィールドへのポインタを保存するコードや、そのサイズに依存するコードは、単一のオクテットとして扱うよう更新してください。
    - 構造体 ``wifi_nan_publish_cfg_t`` と ``wifi_nan_subscribe_cfg_t`` には、``usd_discovery_flag`` ビットフィールドと、対応する ``wifi_nan_usd_config_t`` メンバが追加されました。これらの構造体を初期化するときは、フィールドが意図せずずれるのを避けるため、これらのフィールドに指示初期化子を付けてください。

- **オフチャネル操作:**
    - 構造体 :cpp:struct:`wifi_action_tx_req_t` に ``bssid`` フィールドが追加されました。このフィールドは、送信するアクションフレームの Address3 に置かれます。このフィールドは明示的に初期化してください。すべて 0 のままにすると、Wi-Fi ドライバーがブロードキャストアドレスを挿入する以前の動作が保たれるため、フレームが意図しない BSSID の値を運ぶことはありません。
    - 構造体 :cpp:struct:`wifi_roc_req_t` に ``allow_broadcast`` フラグが追加されました。このフラグは、チャネル滞在 （remain-on-channel） の操作中に、ブロードキャストおよびマルチキャストのアクションフレームを ``rx_cb`` コールバックへ渡すかどうかを制御します。既存のアプリケーションでは、既定値の ``false`` を見直し、ブロードキャストピアの発見が必要な場合は有効にしてください。Address3/BSSID がすでにブロードキャストであるフレームは、``allow_broadcast`` が ``false`` のままでも、引き続きコールバックに届きます。

- **Wi-Fi の初期化:** 関数 ``esp_wifi_init`` によって Wi-Fi ドライバーがすでに初期化されている場合、関数 ``esp_wifi_init`` を再度呼び出してもドライバーは再初期化されず、``ESP_OK`` ではなく ``ESP_ERR_INVALID_STATE`` が返されます。
