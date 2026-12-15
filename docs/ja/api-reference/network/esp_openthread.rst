Thread
======

:link_to_translation:`en:[English]`

導入
----

`Thread <https://www.threadgroup.org>`_ は、IP ベースのメッシュネットワークプロトコルです。物理層と MAC 層は 802.15.4 に基づきます。

アプリケーションの例
--------------------

- :example:`openthread/ot_br` は、{IDF_TARGET_NAME} 上で Thread ボーダールーターを構成し、双方向の IPv6 接続やサービス発見などの機能を有効にする方法を示します。

- :example:`openthread/ot_cli` は、TCP、UDP、Iperf などの追加機能とともに OpenThread コマンドラインインターフェースを使う方法を示します。IEEE 802.15.4 モジュールを備えたボードが必要です。少なくとも 2 枚の 802.15.4 ボードでネットワークを構成する手順があります。

- :example:`openthread/ot_rcp` は、ホストプロセッサと協調して Thread ボーダールーターとして動作し、Thread スニファとしても機能する方法を示します。IEEE 802.15.4 モジュールを備えたボードを使います。

- :example:`openthread/ot_trel` は、Thread Radio Encapsulation Link（TREL）機能を示します。Wi-Fi モジュールを備えたボードが必要です。

- :example:`openthread/ot_sleepy_device/deep_sleep` は、Thread の Deep-sleep 機能を示します。

- :example:`openthread/ot_sleepy_device/light_sleep` は、Thread の Light-sleep 機能を示します。

- :example:`openthread/ot_zb_multipan` は、ホスト上で OpenThread と Zigbee を並べて動かし、マルチパン経由で 1 つの 802.15.4 RCP を共有する方法を示します。

API リファレンス
----------------

Thread ネットワークを操作するには、OpenThread API を使います。OpenThread API の文書は `OpenThread API docs <https://openthread.io/reference>`_ にあります。

ESP-IDF は、OpenThread スタックの起動と管理、ネットワークインターフェースへのバインド、ボーダールーティングのための追加 API を提供します。

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_openthread.html>`_
