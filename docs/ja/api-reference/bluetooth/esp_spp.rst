:orphan:

Bluetooth® SPP API
==================

:link_to_translation:`en:[English]`

概要
----

SPP （シリアルポートプロファイル） は、Bluetooth デバイス間のシリアル通信を可能にし、仮想シリアルリンク経由でデータを交換できるようにします。SPP API は、SPP イニシエータ （クライアント） とアクセプタ （サーバー） の両方を作成する機能を提供し、異なるセキュリティ要件の下で動作できます。

アプリケーション例
------------------

- :example:`bluetooth/bluedroid/classic_bt/bt_spp_acceptor` は、Bluetooth の機能を使ってサーバーとして動作するシリアルポートプロトコル （SPP） のアクセプタを作成し、セキュアシンプルペアリング （SSP） を組み込む方法を示します。この例には、クライアントとして動作する SPP イニシエータと通信するデモも含まれます。

- :example:`bluetooth/bluedroid/classic_bt/bt_spp_initiator` は、Bluetooth の機能を使ってクライアントとして動作する SPP イニシエータを作成し、SSP を組み込む方法を示します。この例には、サーバーとして動作する SPP アクセプタと通信するデモも含まれます。

- :example:`bluetooth/bluedroid/classic_bt/bt_spp_vfs_initiator` は、SPP API を使ってクライアントとして動作する SPP イニシエータを作成し、SPP アクセプタと通信する方法を示します。データの送受信には仮想ファイルシステム （VFS） インターフェースを使います。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp_spp.html>`_
