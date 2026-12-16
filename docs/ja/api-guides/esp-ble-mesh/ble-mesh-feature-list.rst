機能一覧
========

:link_to_translation:`en:[English]`

サポートしている機能
--------------------

Mesh コア
"""""""""

* プロビジョニング
    * PB-ADV、PB-GATT、PB-Remote
    * OOB 認証
    * 証明書ベースのプロビジョニング
    * リモートプロビジョニング
    * 拡張プロビジョニング認証

* ネットワーキング
    * リレー
    * セグメンテーションとリアセンブリ
    * Key Refresh 手順
    * IV Update 手順
    * フレンド
    * 低消費電力
    * プロキシサーバー
    * プロキシクライアント
    * 指向性転送
    * プライベートビーコン
    * サブネットブリッジ
    * 軽微な拡張
    * デバイスファームウェア更新（プレビュー）

* 複数のクライアントモデルの同時実行
    * 複数のクライアントモデルが、異なるノードへ同時にパケットを送信できます
    * クライアントモデルとサーバーモデルの間で、処理がブロックされることはありません

* NVS への保存
    * ESP-BLE-MESH ノードのプロビジョニング情報と設定情報を保存します

Mesh モデル
"""""""""""

* Foundation モデル
    * Configuration Server model
    * Configuration Client model
    * Health Server model
    * Health Client model
    * Remote Provisioning Server model
    * Remote Provisioning Client model
    * Directed Forwarding Configuration Server model
    * Directed Forwarding Configuration Client model
    * Bridge Configuration Server model
    * Bridge Configuration Client model
    * Mesh Private Beacon Server model
    * Mesh Private Beacon Client model
    * On-Demand Private Proxy Server model
    * On-Demand Private Proxy Client model
    * SAR Configuration Server model
    * SAR Configuration Client model
    * Solicitation PDU RPL Configuration Server model
    * Solicitation PDU RPL Configuration Client model
    * Opcodes Aggregator Server model
    * Opcodes Aggregator Client model
    * Large Composition Data Server model
    * Large Composition Data Client model

* Generic クライアントモデル
    * Generic OnOff Client
    * Generic Level Client
    * Generic Default Transition Time Client
    * Generic Power OnOff Client
    * Generic Power Level Client
    * Generic Battery Client
    * Generic Location Client
    * Generic Property Client

* Sensor クライアントモデル
    * Sensor Client

* Time and Scenes クライアントモデル
    * Time Client
    * Scene Client
    * Scheduler Client

* Lighting クライアントモデル
    * Light Lightness Client
    * Light CTL Client
    * Light HSL Client
    * Light xyL Client
    * Light LC Client

* Generic サーバーモデル
    * Generic OnOff Server
    * Generic Level Server
    * Generic Default Transition Time Server
    * Generic Power OnOff Server
    * Generic Power OnOff Setup Server
    * Generic Power Level Server
    * Generic Power Level Setup Server
    * Generic Battery Server
    * Generic Location Server
    * Generic Location Setup Server
    * Generic User Property Server
    * Generic Admin Property Server
    * Generic Manufacturer Property Server
    * Generic Client Property Server

* Sensor サーバーモデル
    * Sensor Server
    * Sensor Setup Server

* Time and Scenes サーバーモデル
    * Time Server
    * Time Setup Server
    * Scene Server
    * Scene Setup Server
    * Scheduler Server
    * Scheduler Setup Server

* Lighting サーバーモデル
    * Light Lightness Server
    * Light Lightness Setup Server
    * Light CTL Server
    * Light CTL Temperature Server
    * Light CTL Setup Server
    * Light HSL Server
    * Light HSL Hue Server
    * Light HSL Saturation Server
    * Light HSL Setup Server
    * Light xyL Server
    * Light xyL Setup Server
    * Light LC Server
    * Light LC Setup Server

* Device Firmware Update クライアントモデル
    * Firmware Update Client model（プレビュー）
    * Firmware Distribution Client model（プレビュー）

* Device Firmware Update サーバーモデル
    * Firmware Update Server model（プレビュー）
    * Firmware Distribution Server model（プレビュー）

Mesh のサンプル
"""""""""""""""

* ESP-BLE-MESH ノード
    * :example_file:`チュートリアル <bluetooth/esp_ble_mesh/onoff_models/onoff_client/tutorial/BLE_Mesh_Node_OnOff_Client_Example_Walkthrough.md>`
    * :example_file:`チュートリアル <bluetooth/esp_ble_mesh/onoff_models/onoff_server/tutorial/BLE_Mesh_Node_OnOff_Server_Example_Walkthrough.md>`
    * :example:`サンプル <bluetooth/esp_ble_mesh/onoff_models>`
* ESP-BLE-MESH プロビジョナー
    * :example_file:`チュートリアル <bluetooth/esp_ble_mesh/provisioner/tutorial/BLE_Mesh_Provisioner_Example_Walkthrough.md>`
    * :example:`サンプル <bluetooth/esp_ble_mesh/provisioner>`
* ESP-BLE-MESH 高速プロビジョニング
    * :example_file:`Fast Provisioning Client Model のチュートリアル <bluetooth/esp_ble_mesh/fast_provisioning/fast_prov_client/tutorial/BLE_Mesh_Fast_Prov_Client_Example_Walkthrough.md>`
    * :example_file:`Fast Provisioning Server Model のチュートリアル <bluetooth/esp_ble_mesh/fast_provisioning/fast_prov_server/tutorial/BLE_Mesh_Fast_Prov_Server_Example_Walkthrough.md>`
    * :example:`サンプル <bluetooth/esp_ble_mesh/fast_provisioning>`
    * `デモ動画 <https://dl.espressif.com/BLE/public/ESP32_BLE_Mesh_Fast_Provision.mp4>`__
* ESP-BLE-MESH と Wi-Fi の共存
    * :example_file:`チュートリアル <bluetooth/esp_ble_mesh/wifi_coexist/tutorial/BLE_Mesh_WiFi_Coexist_Example_Walkthrough.md>`
    * :example:`サンプル <bluetooth/esp_ble_mesh/wifi_coexist>`
    * `デモ動画 <https://dl.espressif.com/BLE/public/ESP_BLE_MESH_WIFI_Coexistence.mp4>`__
