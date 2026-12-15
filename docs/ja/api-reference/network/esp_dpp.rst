Wi-Fi Easy Connect\ :sup:`TM` （DPP）
=====================================

:link_to_translation:`en:[English]`

Wi-Fi Easy Connect\ :sup:`TM` は、Device Provisioning Protocol（DPP）または Easy Connect とも呼ばれ、Wi-Fi Alliance が認証したプロビジョニングプロトコルです。Wi-Fi デバイスを設定するための安全で標準化されたプロビジョニングプロトコルです。Easy Connect を使うと、QR コードをスキャンするだけで新しいデバイスをネットワークに追加できます。これにより複雑さが減り、Smart Home や IoT 製品のように UI のないデバイスをオンボードするときのユーザー体験が向上します。Wi-Fi Protected Setup（WPS）のような旧プロトコルと異なり、Wi-Fi Easy Connect は公開鍵暗号により強固な暗号化を組み込み、新しいデバイス追加時もネットワークの安全性を保ちます。

Easy Connect にはユーザー体験上の利点が多くあります。

  - シンプルで直感的。新しいデバイスのセットアップに長い手順は不要です
  - プロビジョン対象デバイスへパスワードを覚えて入力する必要がありません
  - 電子的または印刷された QR コード、人が読める文字列のいずれにも対応します
  - WPA2 および WPA3 ネットワークの両方をサポートします

詳細は Wi-Fi Alliance の `Easy Connect <https://www.wi-fi.org/discover-wi-fi/wi-fi-easy-connect>`_ 公式ページを参照してください。

{IDF_TARGET_NAME} は、プロビジョニング方式として QR コードを用いる Enrollee モードの Easy Connect をサポートしています。この QR コードを表示するにはディスプレイが必要です。ユーザーは対応デバイスで QR コードをスキャンし、{IDF_TARGET_NAME} を自分の Wi-Fi ネットワークにプロビジョンできます。プロビジョニングデバイスは、Wi-Fi Easy Connect\ :sup:`TM` をサポートしていなくてもよい AP に接続している必要があります。

Easy Connect はまだ進化中のプロトコルです。QR コード方式をサポートすることが分かっているプラットフォームには、Android 10 以降の一部の Android スマートフォンがあります。Easy Connect を使うには、対応スマートフォンに追加のアプリをインストールする必要はありません。

アプリケーション例
------------------

- :example:`wifi/wifi_easy_connect/dpp-enrollee` は、QR コードと Android 10 以降のデバイスを使い、DPP で {IDF_TARGET_NAME} を Enrollee として構成し、ESP デバイスをネットワークに安全にオンボードする方法を示します。

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_dpp.html>`_
