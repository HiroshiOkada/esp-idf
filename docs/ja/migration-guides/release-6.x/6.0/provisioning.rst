プロビジョニング
====================

:link_to_translation:`en:[English]`

破壊的変更
--------------

ESP-IDF のコンポーネント ``wifi_provisioning`` は ESP-IDF から削除され、独立したコンポーネントとしてサポートされます。名前は ``network_provisioning`` に変更され、新しいコンポーネントには Thread ネットワークのプロビジョニングのサポートが追加されました。``network_provisioning`` コンポーネントの追加情報は、ESP コンポーネントレジストリにあります。

* `network_provisioning コンポーネント <https://components.espressif.com/component/espressif/network_provisioning>`__

新しいアプリケーションの ``main`` コンポーネントフォルダには、次の例のように、コンポーネントマネージャのマニフェストファイル ``idf_component.yml`` を含める必要があります。

.. code-block:: text

  dependencies:
    espressif/network_provisioning:
      version: "^1.1.0"

ESP-IDF の v5.x リリースを対象とし、新しい ``network_provisioning`` コンポーネントを使う必要があるアプリケーションでは、コンポーネントマネージャのマニフェストファイル ``idf_component.yml`` を追加すれば、新しいコンポーネントを取り込めます。ただし、レガシーの ``wifi_provisioning`` コンポーネントもビルドから除外してください。これは、プロジェクトの ``CMakeLists.txt`` に次の文を記述することで行えます。

.. code-block:: cmake

  set(EXCLUDE_COMPONENTS wifi_provisioning)

新しいコンポーネントへの移行に伴い、API 名が更新されました。変更の大半は、API 名を ``wifi_prov_xx`` から ``network_prov_xx`` へ改名するものです。次の表は、旧 API と、対応する新しい API との残りの違いをまとめたものです。

.. csv-table::
   :header: "以前の API", "現在の API"

   "wifi_prov_mgr_is_provisioned", "network_prov_mgr_is_wifi_provisioned"
   "wifi_prov_mgr_configure_sta", "network_prov_mgr_configure_wifi_sta"
   "wifi_prov_mgr_reset_provisioning", "network_prov_mgr_reset_wifi_provisioning"
   "wifi_prov_mgr_reset_sm_state_on_failure", "network_prov_mgr_reset_wifi_sm_state_on_failure"
   "wifi_prov_mgr_reset_sm_state_for_reprovision", "network_prov_mgr_reset_wifi_sm_state_for_reprovision"

設定の変更
--------------

Protocomm のセキュリティ設定
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

既定のセキュリティを高めるため、protocomm のセキュリティ設定オプションの既定値が変更されました。

- ``CONFIG_ESP_PROTOCOMM_SUPPORT_SECURITY_VERSION_0`` の既定値は ``n`` になりました （以前は ``y``）
- ``CONFIG_ESP_PROTOCOMM_SUPPORT_SECURITY_VERSION_1`` の既定値は ``n`` になりました （以前は ``y``）

protocomm のセキュリティバージョン 0 または 1 に依存するプロジェクトは、設定でこれらのオプションを明示的に有効にする必要があります。アプリケーションが protocomm のセキュリティバージョン 0 （セキュリティなし） またはバージョン 1 （Curve25519 + AES-CTR） を使う場合は、プロジェクトの ``sdkconfig``、または ``menuconfig`` で、対応する設定オプションを明示的に有効にしてください。

- セキュリティバージョン 0 の場合: ``CONFIG_ESP_PROTOCOMM_SUPPORT_SECURITY_VERSION_0`` を有効にしてください
- セキュリティバージョン 1 の場合: ``CONFIG_ESP_PROTOCOMM_SUPPORT_SECURITY_VERSION_1`` を有効にしてください

この変更は、既定のコードサイズを減らし、より安全な protocomm の実装の利用を促すために行われました。
