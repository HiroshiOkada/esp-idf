Wi-Fi
=======

:link_to_translation:`en:[English]`


Wi-Fi のスキャンと接続
------------------------

    次の型が変更されました。

    - :component_file:`esp_wifi/include/esp_wifi_he_types.h`

        - :cpp:struct:`esp_wifi_htc_omc_t`:

            - ``uph_id``、``ul_pw_headroom``、``min_tx_pw_flag`` は非推奨です。

    - :component_file:`esp_wifi/include/esp_wifi_types_generic.h`

        - :cpp:struct:`wifi_ap_record_t`:

            - ``bandwidth`` の型は、``uint8_t`` から ``wifi_bandwidth_t`` に変更されました。

破壊的変更
~~~~~~~~~~~~

WPA3-Enterprise 向けの Wi-Fi 認証モードの変更
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ESP-IDF v5.4 より前のバージョンでは、WPA3-Enterprise-Only と WPA3-Enterprise-Transition に対応するアクセスポイント（AP）の認証モード（``wifi_auth_mode_t``）は、``WIFI_AUTH_WPA2_ENTERPRISE`` として識別されていました。

v5.4 以降、この動作は次のように更新されました。

- **WPA3-Enterprise-Only** モードに対応する AP を検出すると、``wifi_auth_mode_t`` は ``WIFI_AUTH_WPA3_ENTERPRISE`` になります。
- **WPA3-Enterprise-Transition** モードに対応する AP を検出すると、``wifi_auth_mode_t`` は ``WIFI_AUTH_WPA2_WPA3_ENTERPRISE`` になります。

.. note::

    **アプリケーションへの影響**

    アプリケーションがエンタープライズ AP を見分けるために ``WIFI_AUTH_WPA2_ENTERPRISE`` または ``WIFI_AUTH_ENTERPRISE`` だけを厳密に確認していると、WPA3-Enterprise-Only モードまたは WPA3-Enterprise-Transition モードで動作する AP を認識できません。

    **推奨する対応**

    これらのモードとの互換性を保つには、アプリケーションが確認する認証モードに、新しい ``WIFI_AUTH_WPA3_ENTERPRISE`` と ``WIFI_AUTH_WPA2_WPA3_ENTERPRISE`` を含めてください。

    条件分岐や認証手順を更新し、``WIFI_AUTH_WPA3_ENTERPRISE`` と ``WIFI_AUTH_WPA2_WPA3_ENTERPRISE`` を考慮に入れる必要がある場合があります。
