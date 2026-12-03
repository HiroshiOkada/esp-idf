Wi-Fi 拡張
==========

:link_to_translation:`en:[English]`

.. only:: not SOC_WIFI_SUPPORTED

  {IDF_TARGET_NAME} はネイティブに Wi-Fi 機能をサポートしていませんが、Wi-Fi 拡張を使えば同じ Wi-Fi API と機能を利用できます。

  ESP32-P4 と ESP32-H2 では、ホスト型リモートバックエンドが Wi-Fi を提供します。現在の ``esp_hosted`` リリースでは ``esp_eap_client_remote_set_ttls_phase2_method()`` は実装されており、``esp_eap_client_remote_set_phase2_method()`` は実装されていません。その経路では ``esp_eap_client_set_phase2_method()`` は ``ESP_ERR_NOT_SUPPORTED`` を返します。レガシーセッターは既存の RPC 経由で ``ESP_EAP_TTLS_PHASE2_GTC`` を転送します。その方法で EAP-GTC を選ぶには、新しい値を理解するバックエンドが必要です。リリース済みバックエンドはそれより前のものなので、結果はバックエンド次第です。

.. only:: SOC_WIFI_SUPPORTED

  {IDF_TARGET_NAME} はネイティブに Wi-Fi 機能をサポートしています。:doc:`wifi-driver/index` のドキュメントを参照してください。{IDF_TARGET_NAME} で Wi-Fi がサポートされていても、Wi-Fi 拡張インターフェースの別インスタンスを `esp_wifi_remote <https://components.espressif.com/components/espressif/esp_wifi_remote>`_ コンポーネントで使うことができます。


{IDF_TARGET_NAME} の esp_wifi_remote
------------------------------------

Wi-Fi 拡張の動作原理は、Wi-Fi 対応の別の ESP32 シリーズターゲットを、定義済みの方法で {IDF_TARGET_NAME} に接続することです。プロジェクトでは次のように `esp_wifi_remote <https://components.espressif.com/components/espressif/esp_wifi_remote>`_ コンポーネントを追加できます。

.. code:: bash

  idf.py add-dependency esp_wifi_remote


上記リンクのコンポーネントドキュメントの手順に従ってください。

.. only:: not SOC_WIFI_SUPPORTED

  {IDF_TARGET_NAME} で Wi-Fi 拡張機能を試すには、次のことができます。

  - 組み込みの MQTT over TLS サンプル ``examples/protocols/mqtt`` （または MQTT 5.0 版 ``examples/protocols/mqtt5``）から始め、プロジェクト設定メニューで Wi-Fi 接続を選択する。

.. only:: SOC_WIRELESS_HOST_SUPPORTED

  {IDF_TARGET_NAME} の esp-extconn
  -----------------------------------------

  esp-extconn の動作原理は、サポート対象の別シリーズターゲットを定義済みの方法で {IDF_TARGET_NAME} に接続することです。esp_wifi_remote 方式と比べると、ターゲット側はフラッシュなしで動作でき、ファームウェアはホスト側から配信されます。プロジェクトでは次のように `esp-extconn <https://components.espressif.com/components/espressif/esp-extconn>`_ コンポーネントを追加できます。

  .. code:: bash

    idf.py add-dependency esp-extconn


  手順は `esp-extconn ドキュメント <https://github.com/espressif/esp-extconn/blob/master/README.md>`_ を参照してください。

  {IDF_TARGET_NAME} で esp-extconn を試すには、:idf_file:`examples/wifi/iperf/README.md` から始め、プロジェクト設定メニューで Wi-Fi 接続を選んでください。
