アーキテクチャ
==============

:link_to_translation:`en:[English]`

この文書では、ESP-BLE-MESH のアーキテクチャ概要、ESP-BLE-MESH のアーキテクチャ実装、および ESP-BLE-MESH の補助ルーチンを紹介します。

- ESP-BLE-MESH のアーキテクチャ概要

  - ESP-BLE-MESH アーキテクチャの 5 つの主要な部分と、各部分の機能を説明します。

- ESP-BLE-MESH のアーキテクチャ実装

  - ESP-BLE-MESH のファイルの基本機能、ファイルと ESP-BLE-MESH アーキテクチャの対応、およびファイル間の呼び出しインターフェースを説明します。

- ESP-BLE-MESH の補助ルーチン

  - メッシュネットワーク管理やメッシュの機能など、ESP-BLE-MESH の補助ルーチンを説明します。

1. ESP-BLE-MESH アーキテクチャの概要
------------------------------------

現在の ESP-BLE-MESH は、Mesh Profile の機能の大部分と、Mesh Model 仕様で定義されたすべての Client Model を実装しています。未実装の機能やモデルは開発中であり、まもなく提供されます。ESP-BLE-MESH のアーキテクチャは、Bluetooth の公式 `認証 <https://launchstudio.bluetooth.com/ListingDetails/76255>`__ を取得しています。

.. figure:: ../../../_static/esp-ble-mesh-architecture.png
  :align: center

  図 1.1 ESP-BLE-MESH のアーキテクチャ図

ESP-BLE-MESH のアーキテクチャには、5 つの主要な部分があります。

- ``Mesh Protocol Stack``

  - ``Mesh Networking`` は、ESP-BLE-MESH ノードのメッセージ処理を担当します。
  - ``Mesh Provisioning`` は、ESP-BLE-MESH デバイスのプロビジョニング手順を担当します。
  - ``Mesh Models`` は、SIG が定義したモデルの実装を担当します。

- ``Network Management``

  - ノードの削除手順や IV Index の回復手順など、複数のネットワーク管理手順を実装します。

- ``Features``

  - Low Power 機能、Friend 機能、Relay 機能など、複数の ESP-BLE-MESH 機能を含みます。

- ``Mesh Bearer Layer``

  - ``Advertising Bearer`` と ``GATT Bearer`` を含みます。ベアラ層は、Bluetooth Low Energy 技術の上に構築される ESP-BLE-MESH プロトコルスタックにとって重要です。プロトコルスタックは、BLE のアドバタイジングチャネルと接続チャネルでデータを伝送するために、ベアラ層を使う必要があるためです。

- ``Applications``

  - ESP-BLE-MESH プロトコルスタックと ``Mesh Models`` に基づきます。
  - ``Applications`` は、API の呼び出しと Event の処理によって、ESP-BLE-MESH プロトコルスタック内の ``Mesh Networking`` および ``Mesh Provisioning``、ならびに ``Mesh Models`` が提供する一連のモデルとやり取りします。


1.1 Mesh プロトコルスタック
---------------------------

1.1.1 メッシュネットワーキング
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

プロトコルスタックのアーキテクチャにおける ``Mesh Networking`` は、次の機能を実装します。

- メッシュネットワーク内のノード間通信です。
- メッシュネットワーク内のメッセージの暗号化と復号です。
- メッシュネットワークのリソース（Network Key、IV Index など）の管理です。
- メッシュネットワークのメッセージのセグメンテーションとリアセンブリです。
- 異なるモデル間でのメッセージのモデルマッピングです。
- その他の機能については、:doc:`ble-mesh-feature-list` を参照してください。

``Mesh Networking`` の機能は、階層構造に基づいて実装されています。各層の機能を表 1.1 に示します。

.. list-table:: 表 1.1 メッシュネットワーキングのアーキテクチャの説明
  :widths: 40 150
  :header-rows: 1

  * - レイヤー
    - 機能
  * - Access Layer
    - Access Layer は、アプリケーションデータの形式を定義するだけでなく、Upper Transport Layer が行うデータパケットの暗号化と復号を定義し、制御します。
  * - Upper Transport Layer
    - Upper Transport Layer は、アクセス層との間でやり取りするアプリケーションデータを暗号化、復号、および認証します。また、「トランスポート制御メッセージ」と呼ばれる特別なメッセージも処理します。これには、「フレンドシップ」に関連するメッセージとハートビートメッセージが含まれます。
  * - Lower Transport Layer
    - Lower Transport Layer は、PDU のセグメンテーションとリアセンブリを処理します。
  * - Network Layer
    - Network Layer は、ネットワークメッセージのアドレスタイプと形式を定義し、デバイスのリレー機能を実装します。

1.1.2 メッシュプロビジョニング
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

プロトコルスタックのアーキテクチャにおける ``Mesh Provisioning`` は、次の機能を実装します。

- 未プロビジョニングデバイスのプロビジョニングです。
- メッシュネットワークのリソース（ユニキャストアドレス、IV Index、NetKey など）の割り当てです。
- プロビジョニング中の 4 つの認証方法への対応です。
- その他の機能については、:doc:`ble-mesh-feature-list` を参照してください。

``Mesh Provisioning`` の機能は、階層構造に基づいて実装されています。各層の機能を表 1.2 に示します。

.. list-table:: 表 1.2 メッシュプロビジョニングのアーキテクチャの説明
  :widths: 40 150
  :header-rows: 1

  * - レイヤー
    - 機能
  * - Provisioning PDUs
    - 異なる層からの Provisioning PDU は、プロビジョニングプロトコルを使って処理されます。
  * - Generic Provisioning PDU/Proxy PDU
    - Provisioning PDU は、Generic Provisioning 層または Proxy プロトコル層を使って、未プロビジョニングデバイスへ伝送されます。
  * - PB-ADV/PB-GATT
    - これらの層は、Provisioning PDU を、セグメント化とリアセンブリが可能なトランザクションとしてどのように伝送するかを定義します。
  * - Advertising/Provisioning Service
    - プロビジョニングベアラは、Generic Provisioning 層からのトランザクションを単一のデバイスへ届けられるように、セッションをどのように確立するかを定義します。

1.1.3 Mesh モデル
^^^^^^^^^^^^^^^^^

プロトコルスタックのアーキテクチャにおける ``Mesh Models`` は、次の機能を実装します。

- Configuration Client/Server Models
- Health Client/Server Models
- Generic Client/Server Models
- Sensor Client/Server Models
- Time and Scenes Client/Server Models
- Lighting Client/Server Models

各層の機能を表 1.3 に示します。

.. list-table:: 表 1.3 Mesh モデルのアーキテクチャの説明
  :widths: 40 150
  :header-rows: 1

  * - レイヤー
    - 機能
  * - Model Layer
    - Model Layer は、典型的な利用シナリオの動作を標準化するために使われるモデルを実装します。これには、Generic Client/Server Models、Sensor Client/Server Models、Time and Scenes Client/Server Models、Lighting Client/Server Models、および複数のベンダーモデルが含まれます。
  * - Foundation Model Layer
    - Foundation Model Layer は、ESP-BLE-MESH の設定、管理、自己診断などに関連するモデルを実装します。

1.2 メッシュネットワーク管理
----------------------------

``Network Management`` は、次の機能を実装します。

- ノードの削除手順は、ノードをネットワークから削除するために使います。
- IV Index の回復手順は、ノードの IV Index を回復するために使います。
- IV Update 手順は、ノードの IV Index を更新するために使います。
- Key Refresh 手順は、ノードの NetKey や AppKey などを更新するために使います。
- ネットワークの作成手順は、メッシュネットワークを作成するために使います。
- NVS ストレージは、ノードのネットワーク情報を保存するために使います。

1.3 メッシュの機能
------------------

``Features`` には、次の選択肢が含まれます。

- Low Power 機能は、ノードの消費電力を下げるために使います。
- Friend 機能は、低消費電力ノード向けのメッセージを保存するために使います。
- Relay 機能は、ノードがアドバタイジングベアラ上で受信した Network PDU を中継、つまり転送するために使います。
- Proxy Server と Proxy Client は、プロキシプロトコルにおける 2 つのノードの役割です。これにより、ノードはコネクション指向ベアラ上で Network PDU、メッシュビーコン、プロキシ設定メッセージ、Provisioning PDU を送受信できます。

1.4 メッシュベアラ層
--------------------

プロトコルスタックのアーキテクチャにおける ``Bearers`` は、ESP-BLE-MESH プロトコルスタックと Bluetooth Low Energy Core の間でデータを受け渡します。

``Bearers`` は、Bluetooth Low Energy Core に基づく搬送層とみなせます。ESP-BLE-MESH プロトコルスタックのために、データの受信と送信を実装します。

.. list-table:: 表 1.3 メッシュベアラの説明
  :widths: 40 150
  :header-rows: 1

  * - レイヤー
    - 機能
  * - GATT Bearer
    - GATT Bearer は、Proxy プロトコルを使って、GATT 接続上の 2 つのデバイス間で ``Proxy PDUs`` を送受信します。
  * - Advertising Bearer
    - Advertising Bearer を使う場合、メッシュパケットは、Mesh Message AD Type を使って ``Bluetooth Low Energy advertising PDU`` の Advertising Data の中で送信されます。

1.5 メッシュアプリケーション
----------------------------

プロトコルスタックのアーキテクチャにおける ``Applications`` は、ESP-BLE-MESH プロトコルスタックが提供する API を呼び出し、プロトコルスタックが報告する Event を処理することで、対応する機能を実装します。ゲートウェイや照明など、一般的なアプリケーションがいくつかあります。

アプリケーション層（``Applications``）と ``API/Event`` のやり取り

- アプリケーション層が API を呼び出します

  - プロビジョニングのために、プロビジョニング関連の API を呼び出します。
  - メッセージを送るために、モデル関連の API を呼び出します。
  - デバイスのローカル情報を取得するために、デバイス属性関連の API を呼び出します。

- アプリケーション層が Event を処理します

  アプリケーション層はイベントに基づいて設計されており、イベントはアプリケーション層へパラメーターを渡します。イベントは主に 2 種類に分かれます。

    - API の呼び出しによって完了するイベントです。
        - たとえば、ノードがメッセージを送る場合です。
    - プロトコルスタックがアプリケーション層へ能動的に報告するイベントです。
        - プロトコルスタックが能動的に報告する Event です。
        - Model が能動的に報告する Event です。

- イベントは、アプリケーション層が登録したコールバック関数によって報告されます。コールバック関数には、そのイベントに対応する処理も含まれます。

``API / Event`` と ESP-BLE-MESH プロトコルスタックのやり取り

- 利用者が使う API は、主に ``Mesh Networking``、``Mesh Provisioning``、``Mesh Models`` が提供する関数を呼び出します。

- ``API / Event`` とプロトコルスタックのやり取りは、プロトコルスタックの階層をまたいで動作しません。たとえば、API は ``Network Layer`` に関連する関数を呼び出しません。

2. ESP-BLE-MESH アーキテクチャの実装
------------------------------------

ESP-BLE-MESH アーキテクチャの設計と実装は、層とモジュールに基づいています。具体的には、節 2.1（メッシュネットワーキングの実装）、節 2.2（メッシュプロビジョニングの実装）、節 2.3（メッシュベアラの実装）は層に基づき、節 2.4（Mesh モデルの実装）はモジュールに基づきます。

- **層に基づく方法**: 層に基づく方法では、アーキテクチャを Mesh Profile 仕様で定められた層に従って設計します。各層には、その層の API などを含む固有のファイルがあります。具体的な設計を図 2.1 に示します。

- **モジュールに基づく方法**: 各ファイルは、他のプログラムから呼び出せる独立した機能を実装します。

.. figure:: ../../../_static/esp-ble-mesh-interface.png
  :align: center

  図 2.1 ESP-BLE-MESH のアーキテクチャ実装図

ESP-BLE-MESH アーキテクチャの設計では、層に基づく方法を使います。データパケットが処理される層の順序は固定であり、パケットの処理は ``message flow`` を形成します。したがって、図 2.1 のプロトコルスタックインターフェース図から、メッセージの流れを確認できます。

2.1 Mesh プロトコルスタックの実装
---------------------------------

2.1.1 メッシュネットワーキングの実装
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

``Mesh Networking`` の各ファイルと、そのファイルが実装する機能の一覧を表 2.1 に示します。

.. list-table:: 表 2.1 メッシュネットワーキングのファイルの説明
   :widths: 40 150
   :header-rows: 1

  * - ファイル
    - 機能
  * - :component_file:`access.c <bt/esp_ble_mesh/core/access.c>`
    - ESP-BLE-MESH の Access Layer
  * - :component_file:`transport.c <bt/esp_ble_mesh/core/transport.c>`
    - ESP-BLE-MESH の Lower/Upper Transport Layer
  * - :component_file:`net.c <bt/esp_ble_mesh/core/net.c>`
    - ESP-BLE-MESH の Network Layer
  * - :component_file:`adv.c <bt/esp_ble_mesh/core/adv.c>`
    - ESP-BLE-MESH のアドバタイジングパケットを送るタスク、受信したアドバタイジングパケットを処理するコールバック、および adv バッファーを割り当てる API

2.1.2 メッシュプロビジョニングの実装
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Mesh プロビジョニングの実装は、Node と Provisioner の共存のため、2 つの部分に分かれています。

Node のプロビジョニング実装を提供するファイルを表 2.2 に示します。

.. list-table:: 表 2.2 メッシュプロビジョニング（Node）のファイルの説明
  :widths: 40 150
  :header-rows: 1

  * - ファイル
    - 機能
  * - :component_file:`prov_node.c <bt/esp_ble_mesh/core/prov_node.c>`
    - ESP-BLE-MESH Node のプロビジョニング（PB-ADV と PB-GATT）
  * - :component_file:`proxy_server.c <bt/esp_ble_mesh/core/proxy_server.c>`
    - ESP-BLE-MESH Proxy Server に関連する機能
  * - :component_file:`beacon.c <bt/esp_ble_mesh/core/beacon.c>`
    - ESP-BLE-MESH Beacon を処理する API

Provisioner の機能を実装するファイルを表 2.3 に示します。

.. list-table:: 表 2.3 メッシュプロビジョニング（Provisioner）のファイルの説明
  :widths: 40 150
  :header-rows: 1

  * - ファイル
    - 機能
  * - :component_file:`prov_pvnr.c <bt/esp_ble_mesh/core/prov_pvnr.c>`
    - ESP-BLE-MESH Provisioner のプロビジョニング（PB-ADV と PB-GATT）
  * - :component_file:`proxy_client.c <bt/esp_ble_mesh/core/proxy_client.c>`
    - ESP-BLE-MESH Proxy Client に関連する機能
  * - :component_file:`pvnr_mgmt.c <bt/esp_ble_mesh/core/pvnr_mgmt.c>`
    - ESP-BLE-MESH Provisioner のネットワーキングに関連する機能

2.1.3 Mesh モデルの実装
^^^^^^^^^^^^^^^^^^^^^^^

Mesh モデルは、ノード内のモデルの具体的な機能を実装するために使います。サーバーモデルはノードの状態を維持するために使います。クライアントモデルはノードの状態を取得し、変更するために使います。

.. list-table:: 表 2.4 Mesh モデルのファイルの説明
  :widths: 40 150
  :header-rows: 1

  * - ファイル
    - 機能
  * - :component_file:`cfg_cli.c <bt/esp_ble_mesh/core/cfg_cli.c>`
    - Configuration Client のメッセージを送り、対応する応答メッセージを受信します
  * - :component_file:`cfg_srv.c <bt/esp_ble_mesh/core/cfg_srv.c>`
    - Configuration Client のメッセージを受信し、適切な応答メッセージを送ります
  * - :component_file:`health_cli.c <bt/esp_ble_mesh/core/health_cli.c>`
    - Health Client のメッセージを送り、対応する応答メッセージを受信します
  * - :component_file:`health_srv.c <bt/esp_ble_mesh/core/health_srv.c>`
    - Health Client のメッセージを受信し、適切な応答メッセージを送ります
  * - :component_file:`client_common.c <bt/esp_ble_mesh/models/client/client_common.c>`
    - ESP-BLE-MESH のモデルに関連する操作
  * - :component_file:`generic_client.c <bt/esp_ble_mesh/models/client/generic_client.c>`
    - ESP-BLE-MESH Generic Client のメッセージを送り、対応する応答メッセージを受信します
  * - :component_file:`lighting_client.c <bt/esp_ble_mesh/models/client/lighting_client.c>`
    - ESP-BLE-MESH Lighting Client のメッセージを送り、対応する応答メッセージを受信します
  * - :component_file:`sensor_client.c <bt/esp_ble_mesh/models/client/sensor_client.c>`
    - ESP-BLE-MESH Sensor Client のメッセージを送り、対応する応答メッセージを受信します
  * - :component_file:`time_scene_client.c <bt/esp_ble_mesh/models/client/time_scene_client.c>`
    - ESP-BLE-MESH Time Scene Client のメッセージを送り、対応する応答メッセージを受信します
  * - :component_file:`generic_server.c <bt/esp_ble_mesh/models/server/generic_server.c>`
    - ESP-BLE-MESH Generic Client のメッセージを受信し、対応する応答メッセージを送ります
  * - :component_file:`lighting_server.c <bt/esp_ble_mesh/models/server/lighting_server.c>`
    - ESP-BLE-MESH Lighting Client のメッセージを受信し、対応する応答メッセージを送ります
  * - :component_file:`sensor_server.c <bt/esp_ble_mesh/models/server/sensor_server.c>`
    - ESP-BLE-MESH Sensor Client のメッセージを受信し、対応する応答メッセージを送ります
  * - :component_file:`time_scene_server.c <bt/esp_ble_mesh/models/server/time_scene_server.c>`
    - ESP-BLE-MESH Time Scene Client のメッセージを受信し、対応する応答メッセージを送ります

2.2 メッシュベアラの実装
^^^^^^^^^^^^^^^^^^^^^^^^

メッシュベアラの実装では、移植性を十分に考慮しています。ESP-BLE-MESH プロトコルスタックを他のプラットフォームへ移植するとき、利用者は :component_file:`adapter.c <bt/esp_ble_mesh/core/bluedroid_host/adapter.c>` （:component_file:`NimBLE 版 <bt/esp_ble_mesh/core/nimble_host/adapter.c>` の例）だけを変更すれば済みます。

.. list-table:: 表 2.5 メッシュベアラのファイルの説明
  :widths: 40 150
  :header-rows: 1

  * - ファイル
    - 機能
  * - :component_file:`adapter.c <bt/esp_ble_mesh/core/bluedroid_host/adapter.c>`
    - ESP-BLE-MESH Bearer Layer のアダプターです。このファイルは、ESP-BLE-MESH の ADV および GATT に関連するパケットを受信および送信するためのインターフェースを提供します。

.. note::

  :component_file:`adapter.c <bt/esp_ble_mesh/core/bluedroid_host/adapter.c>` は、Mesh Networking フレームワークにおける ``Advertising Bearer`` と ``GATT Bearer`` の実装です。

2.3 メッシュアプリケーションの実装
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

顧客の開発向けに一連のアプリケーションサンプルを提供しています。利用者は :ref:`esp-ble-mesh-examples` に基づいて製品を開発できます。

3. 補助ルーチン
---------------

補助ルーチンとは、ESP-BLE-MESH プロトコルスタック内の任意の機能を指します。補助ルーチンの設計では、通常 ``CONFIG_BLE_MESH`` によって、対応するコードをビルドから切り分けます。

3.1 機能
^^^^^^^^

- 低消費電力
- フレンド
- リレー
- プロキシクライアント／プロキシサーバー

3.2 ネットワーク管理
^^^^^^^^^^^^^^^^^^^^

- ノードの削除手順
- IV Index の回復手順
- IV Update 手順
- Key Refresh 手順
- ネットワークの作成手順
- NVS ストレージ

3.3 補助ルーチンの実装
^^^^^^^^^^^^^^^^^^^^^^

独立したモジュールとして設計するときは、主に次の 2 点を考慮する必要があります。

- そのモジュールは階層的に実装できず、完全に独立できます。つまり、他のモジュールの実装に依存しません。
- モジュール内の機能は繰り返し使われるため、モジュールとして設計するのが妥当です。独立したモジュールを表 3.1 に示します。

.. list-table:: 表 3.1 モジュールのファイルの説明
  :widths: 40 150
  :header-rows: 1

  * - ファイル
    - 機能
  * - :component_file:`lpn.c <bt/esp_ble_mesh/core/lpn.c>`
    - ESP-BLE-MESH の低消費電力機能
  * - :component_file:`friend.c <bt/esp_ble_mesh/core/friend.c>`
    - ESP-BLE-MESH のフレンド機能
  * - :component_file:`net.c <bt/esp_ble_mesh/core/net.c>`
    - ESP-BLE-MESH のリレー機能、ネットワークの作成、IV Update 手順、IV Index の回復手順、Key Refresh 手順に関連する機能
  * - :component_file:`proxy_server.c <bt/esp_ble_mesh/core/proxy_server.c>`
    - ESP-BLE-MESH Proxy Server に関連する機能
  * - :component_file:`proxy_client.c <bt/esp_ble_mesh/core/proxy_client.c>`
    - ESP-BLE-MESH Proxy Client に関連する機能
  * - :component_file:`settings.c <bt/esp_ble_mesh/core/storage/settings.c>`
    - ESP-BLE-MESH の NVS ストレージ機能
  * - :component_file:`main.c <bt/esp_ble_mesh/core/main.c>`
    - ESP-BLE-MESH スタックの初期化、スタックの有効化、ノードの削除に関連する機能
