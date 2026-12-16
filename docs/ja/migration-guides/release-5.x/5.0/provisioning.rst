プロビジョニング
==================

:link_to_translation:`en:[English]`

Protocomm
-----------

:cpp:func:`protocomm_set_security` API の ``pop`` フィールドは、非推奨になりました。``pop`` の代わりに ``sec_params`` フィールドを使ってください。このパラメータには、使用するプロトコルバージョンが要求する構造体 （セキュリティパラメータを含む） を格納する必要があります。

たとえば、セキュリティバージョン 2 を使う場合、``sec_params`` パラメータには、:cpp:type:`protocomm_security2_params_t` 型の構造体へのポインタを格納する必要があります。

Wi-Fi プロビジョニング
------------------------

.. list::
    * :cpp:func:`wifi_prov_mgr_start_provisioning` API の ``pop`` フィールドは、非推奨になりました。後方互換性のため、セキュリティバージョン 1 では、``pop`` を文字列として引き続き渡せます。ただし、セキュリティバージョン 2 では、``pop`` の代わりに ``wifi_prov_sec_params`` 引数を渡す必要があります。このパラメータには、使用するプロトコルバージョンが要求する構造体 （セキュリティパラメータを含む） を格納する必要があります。たとえば、セキュリティバージョン 2 を使う場合、``wifi_prov_sec_params`` パラメータには、:cpp:type:`wifi_prov_security2_params_t` 型の構造体へのポインタを格納する必要があります。セキュリティバージョン 1 では、API の動作と使い方は変わりません。

    * API :cpp:func:`wifi_prov_mgr_is_provisioned` は、:c:macro:`ESP_ERR_INVALID_STATE` エラーを返さなくなりました。この API は、プロビジョニングマネージャーの初期化状態に依存せずに動作するようになりました。

ESP ローカルコントロール
--------------------------

:cpp:type:`esp_local_ctrl_proto_sec_cfg_t` API の ``pop`` フィールドは、非推奨になりました。``pop`` の代わりに ``sec_params`` フィールドを使ってください。このフィールドには、使用するプロトコルバージョンが要求する構造体 （セキュリティパラメータを含む） を格納する必要があります。

たとえば、セキュリティバージョン 2 を使う場合、``sec_params`` フィールドには、:cpp:type:`esp_local_ctrl_security2_params_t` 型の構造体へのポインタを格納する必要があります。
