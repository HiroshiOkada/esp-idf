:orphan:

クラシック Bluetooth
======================

:link_to_translation:`en:[English]`

Bluedroid
-----------

- 以前は、SDP API の使用が ``CONFIG_BT_L2CAP_ENABLED`` の設定の影響を受けていましたが、両者に関係はありませんでした。共通の SDP 操作をクラシック Bluetooth の L2CAP 機能から分離するため、新しい Kconfig オプション ``CONFIG_BT_SDP_COMMON_ENABLED`` が導入されました。SDP 関連の API を呼び出す前に、このオプションを有効にする必要があります。
- 次の Bluedroid API が変更されました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_sdp_api.h`

        - 構造体 ``esp_bluetooth_sdp_hdr_overlay_t`` のフィールド ``user2_ptr_len`` と ``user2_ptr`` は、SDP レコードの作成や検索では使われないため、非推奨です。
