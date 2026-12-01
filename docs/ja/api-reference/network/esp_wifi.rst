Wi-Fi
=====

:link_to_translation:`en:[English]`

はじめに
--------

Wi-Fi ライブラリは、{IDF_TARGET_NAME} の Wi-Fi ネットワーク機能を設定し、状態を見るための API です。次の設定ができます。

- ステーションモード（STA モード、Wi-Fi クライアントモード）。{IDF_TARGET_NAME} がアクセスポイントへ接続します。
- AP モード（Soft-AP モード、アクセスポイントモード）。ステーションが {IDF_TARGET_NAME} へ接続します。
- ステーションと AP の共存モード（{IDF_TARGET_NAME} がアクセスポイントであると同時に、別のアクセスポイントへ接続したステーションでもあります）。
- 上記モードの各種セキュリティ（WPA、WPA2、WPA3 など）。
- アクセスポイントのスキャン（アクティブスキャンとパッシブスキャン）。
- IEEE 802.11 Wi-Fi パケットを監視するプロミスキャスモード。

使い方の流れは :doc:`Wi-Fi ドライバーの概要 <../../api-guides/wifi-driver/overview>` を参照してください。

応用例
------

Wi-Fi ライブラリの機能を示す応用例は、ESP-IDF リポジトリの :example:`wifi` ディレクトリにあります。詳しくは :example_file:`README <wifi/README.md>` を参照してください。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_wifi.html>`_
