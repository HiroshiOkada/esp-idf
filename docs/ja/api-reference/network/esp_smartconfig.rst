SmartConfig
===========

:link_to_translation:`en:[English]`

はじめに
--------

SmartConfig\ :sup:`TM` は、TI が開発したプロビジョニング技術で、新しい Wi-Fi デバイスを Wi-Fi ネットワークに接続します。スマートフォンやタブレットのモバイルアプリから、未プロビジョニングの Wi-Fi デバイスへネットワーク認証情報をブロードキャストします。

この技術の利点は、デバイスがアクセスポイント（AP）の SSID やパスワードを直接知る必要がないことです。認証情報はスマートフォン経由で提供されます。ユーザーインターフェースを持たないヘッドレスデバイスやシステムでは特に重要です。

現在、{IDF_TARGET_NAME} は SmartConfig を 3 種類サポートしています。Airkiss、ESPTouch、ESPTouch v2 です。ESPTouch v2 は SmartConfig v3.0 以降でサポートされています（SmartConfig のバージョンは :cpp:func:`esp_smartconfig_get_version()` で取得できます）。ESPTouch とは全く異なるアルゴリズムを用い、セットアップ時間を短縮します。さらに ESPTouch v2 は AES 暗号化とカスタムデータフィールドを導入しています。

SmartConfig v3.0.2 以降、ESPTouch v2 は AES 暗号化におけるランダム IV のサポートを追加しました。アプリケーション側でランダム IV オプションが無効の場合、既定の IV は 0 に設定され、以前のバージョンと整合します。ランダム IV オプションが有効の場合、IV はランダム値になります。ランダム IV で AES 暗号化を有効にすると、IV をプロビジョニングデバイスへ送る必要があるため、プロビジョン時間が延びることに注意してください。プロビジョニングデバイス側では、プロビジョニングパケット内のフラグに基づき、AES のランダム IV が有効かどうかを識別します。

{IDF_TARGET_NAME} デバイスの他のプロビジョニング方法を探している場合は、:doc:`../provisioning/index` を確認してください。


アプリケーション例
------------------

SmartConfig で {IDF_TARGET_NAME} をターゲット AP に接続する例: :example:`wifi/smart_config`。


API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_smartconfig.html>`_
