BluFi API
=========

:link_to_translation:`en:[English]`

概要
--------

BluFi は GATT ベースのプロファイルで、ESP32 の Wi-Fi を設定します。AP への接続と切断、SoftAP のセットアップなどができます。

利用するときは、次の点に注意してください。

1. プロファイルから送られるイベントです。イベントが示す内容に従って処理してください。
2. セキュリティに関する参照です。対称暗号の暗号化と復号、チェックサム関数など、独自のセキュリティ関数を書けます。「Key Exchange/Negotiation」の手順を定義することもできます。

アプリケーション例
--------------------

- :example:`bluetooth/blufi` は、{IDF_TARGET_NAME} 上で Bluetooth のチャネル経由の BluFi 機能を使い、AP への Wi-Fi 接続を設定する方法を示します。

API リファレンス
--------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp_blufi.html>`_
