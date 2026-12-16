Bluetooth\ :sup:`®` API
*****************************

:link_to_translation:`en:[English]`

この節では、ESP-IDF がサポートする Bluetooth コンポーネントの API リファレンスを説明します。ESP-IDF は、**Bluedroid** と **NimBLE** の 2 つのホストスタックをサポートします。

.. only:: SOC_BT_CLASSIC_SUPPORTED

    - **Bluedroid** （デフォルトのスタック）: Bluetooth Classic と Bluetooth LE の両方をサポートします。両方の技術が必要なアプリケーションに推奨します。

.. only:: not SOC_BT_CLASSIC_SUPPORTED

    - **Bluedroid** （デフォルトのスタック）: {IDF_TARGET_NAME} では、Bluetooth LE のみをサポートします。

- **NimBLE**: Bluetooth LE 専用の軽量スタックです。コードサイズとメモリ使用量が小さいため、リソースの制約が厳しいアプリケーションに適しています。

下のナビゲーションから、API 文書とアプリケーション例を参照してください。

----

**コントローラインターフェース API**

Bluetooth ホストスタックとコントローラの間の、低レベルのインターフェースです。

.. toctree::
    :maxdepth: 1

    controller_vhci


**Bluedroid スタック API**

ESP-IDF のデフォルトのホストスタックです。

.. toctree::
    :maxdepth: 1

    bt_common
    :SOC_BT_CLASSIC_SUPPORTED: classic_bt
    bt_le

アーキテクチャと機能の概要は、API ガイドの次の文書を参照してください。

.. only:: SOC_BT_CLASSIC_SUPPORTED

    :doc:`Bluetooth のアーキテクチャ <../../api-guides/bt-architecture/index>`、:doc:`Bluetooth Classic <../../api-guides/classic-bt/index>`、:doc:`Bluetooth LE <../../api-guides/ble/index>`

.. only:: not SOC_BT_CLASSIC_SUPPORTED

    :doc:`Bluetooth のアーキテクチャ <../../api-guides/bt-architecture/index>`、:doc:`Bluetooth LE <../../api-guides/ble/index>`

**NimBLE スタック API**

Bluetooth LE 向けの軽量なホストスタックです。

.. toctree::
    :maxdepth: 1

    nimble/index

上流の文書にある詳細と API リファレンスは、`Apache Mynewt NimBLE ユーザーガイド <https://mynewt.apache.org/latest/network/index.html>`_ を参照してください。

.. only:: SOC_BLE_MESH_SUPPORTED

    **ESP-BLE-MESH API**

    Bluetooth LE Mesh のネットワークを実装します。

    .. toctree::
        :maxdepth: 1

        esp-ble-mesh

.. only:: SOC_BLE_ISO_SUPPORTED

    **ESP-BLE-ISO API**

    LE Audio と時刻同期ストリーミングのための、Bluetooth LE アイソクロナスチャネル (CIS/BIS) です。

    .. toctree::
        :maxdepth: 1

        esp-ble-iso

.. only:: SOC_BLE_AUDIO_SUPPORTED

    **ESP-BLE-AUDIO API**

    Bluetooth LE Audio のプロファイルとサービス (BAP、PACS、VCP、HAS、CSIP など) です。

    .. toctree::
        :maxdepth: 1

        esp-ble-audio

----

例とチュートリアル
----------------------

ESP-IDF の examples ディレクトリにある例とチュートリアルを参照してください。

- **Bluedroid**: :example:`bluetooth/bluedroid`
- **NimBLE**: :example:`bluetooth/nimble`
- **BLE UART Service** (NimBLE または Bluedroid 上でそのまま使える Bluetooth LE シリアル通信のペリフェラルで、BLE UART Service の GATT 構成を公開します): :example:`bluetooth/ble_uart_service`

Bluedroid スタックで開発するための、手順を追ったチュートリアル:

* :example_file:`GATT クライアントの例の解説 <bluetooth/bluedroid/ble/gatt_client/tutorial/Gatt_Client_Example_Walkthrough.md>`
* :example_file:`GATT サーバー サービス テーブルの例の解説 <bluetooth/bluedroid/ble/gatt_server_service_table/tutorial/Gatt_Server_Service_Table_Example_Walkthrough.md>`
* :example_file:`GATT サーバーの例の解説 <bluetooth/bluedroid/ble/gatt_server/tutorial/Gatt_Server_Example_Walkthrough.md>`
* :example_file:`GATT セキュリティ クライアントの例の解説 <bluetooth/bluedroid/ble/gatt_security_client/tutorial/Gatt_Security_Client_Example_Walkthrough.md>`
* :example_file:`GATT セキュリティ サーバーの例の解説 <bluetooth/bluedroid/ble/gatt_security_server/tutorial/Gatt_Security_Server_Example_Walkthrough.md>`
* :example_file:`GATT クライアント複数接続の例の解説 <bluetooth/bluedroid/ble/gattc_multi_connect/tutorial/Gatt_Client_Multi_Connection_Example_Walkthrough.md>`

NimBLE スタックで開発するための、手順を追ったチュートリアル:

* :example_file:`Bluetooth LE セントラルの例の解説 <bluetooth/nimble/blecent/tutorial/blecent_walkthrough.md>`
* :example_file:`Bluetooth LE 心拍数の例の解説 <bluetooth/nimble/blehr/tutorial/blehr_walkthrough.md>`
* :example_file:`Bluetooth LE ペリフェラルの例の解説 <bluetooth/nimble/bleprph/tutorial/bleprph_walkthrough.md>`
