:orphan:

Bluetooth® SDP API
==================

:link_to_translation:`en:[English]`

概要
----

SDP （サービス検出プロトコル） API を使うと、リモートの Bluetooth デバイスが提供するサービスとサービス属性を検出できます。サービスの検索、サービス属性の取得、サービス接続の確立に対応します。

アプリケーション例
------------------

- :example:`bluetooth/bluedroid/classic_bt/bt_l2cap_client` は、SDP API を使ってリモートの Bluetooth デバイス上のサービスを検索する方法を示します。SDP コールバックの登録、SDP の初期化、``esp_sdp_search_record()`` によるサービス検出、検索結果からの L2CAP PSM （プロトコル/サービスマルチプレクサ） 値の取得、およびその値を使った L2CAP 接続の確立を示します。

- :example:`bluetooth/bluedroid/classic_bt/bt_l2cap_server` は、SDP API を使ってサービスレコードを作成し公開する方法を示します。SDP コールバックの登録、SDP の初期化、L2CAP の PSM 情報を含む ``esp_sdp_create_record()`` による SDP レコードの作成を示し、リモートのクライアントからサービスを検出できるようにします。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp_sdp.html>`_
