:orphan:

Bluetooth® PAN API
==================

:link_to_translation:`en:[English]`

概要
----

PAN （パーソナルエリアネットワーキング） は、BNEP （Bluetooth ネットワークカプセル化プロトコル） を使って、クラシック Bluetooth 上で IP ネットワーキングを実現します。デバイスは PAN ユーザー （PANU）、グループネットワーク （GN） のハブ、またはネットワークアクセスポイント （NAP） として動作でき、ピアはイーサネットフレームを交換してネットワークにアクセスできます。

アプリケーション例
------------------

- :example:`bluetooth/bluedroid/classic_bt/bt_pan_nap` は、PAN のネットワークアクセスポイント （NAP） ロールの使い方を示します。PANU のピアは、ESP デバイスの Wi-Fi STA アップリンクを経由してインターネットに到達できます。

- :example:`bluetooth/bluedroid/classic_bt/bt_pan_panu` は、PAN ユーザー （PANU） ロールを使って NAP （たとえば ``bt_pan_nap`` や、Bluetooth テザリングを有効にした電話） へ接続し、IP 接続を確認する方法を示します。

- :example:`bluetooth/bluedroid/classic_bt/bt_pan_gn` は、PAN のグループネットワーク （GN） ロールを、複数の PANU クライアントをブリッジするハブとして使う方法を示します。クライアントは同じサブネット上で通信できます。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp_pan.html>`_
