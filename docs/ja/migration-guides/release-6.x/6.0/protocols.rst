プロトコル
============

:link_to_translation:`en:[English]`

JSON
------

組み込み JSON コンポーネントの削除
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ESP-IDF から組み込みの ``json`` コンポーネントが削除されました。`IDF コンポーネントマネージャー <https://components.espressif.com/>`_ の ``espressif/cjson`` コンポーネントへ移行してください。

移行手順
^^^^^^^^^^

1. **CMakeLists.txt から json を削除します**

   コンポーネントの ``CMakeLists.txt`` で、``REQUIRES`` または ``PRIV_REQUIRES`` のリストから ``json`` を削除します。

   .. code-block:: cmake

       # Before
       idf_component_register(SRCS "main.c"
                              PRIV_REQUIRES json esp_http_server)

       # After
       idf_component_register(SRCS "main.c"
                              PRIV_REQUIRES esp_http_server)

2. **idf_component.yml に espressif/cjson を追加します**

   コンポーネントの ``idf_component.yml`` に ``espressif/cjson`` の依存関係を追加します。このファイルがない場合は、コンポーネントのディレクトリに作成します（例: ``main/idf_component.yml``）。

   .. code-block:: yaml

       dependencies:
         espressif/cjson: "^1.7.19"

3. **コードの変更は不要です**

   API は変わりません。cJSON の関数を使っている既存のコードは、変更しなくても動作し続けます。

   .. code-block:: c

       #include "cJSON.h"

       // Existing code works unchanged
       cJSON *root = cJSON_Parse(json_string);
       cJSON *item = cJSON_GetObjectItem(root, "key");
       cJSON_Delete(root);

詳細は次を参照してください。

- `espressif/cjson コンポーネント <https://components.espressif.com/components/espressif/cjson>`_
- `GitHub 上の cJSON <https://github.com/espressif/idf-extra-components/tree/master/cjson>`_

ESP-TLS
---------

wolfSSL サポートの削除
~~~~~~~~~~~~~~~~~~~~~~~~

ESP-TLS から、組み込みの wolfSSL TLS スタックのサポートが削除されました。wolfSSL を使っていた場合は、次のいずれかに移行してください。

1. **mbedTLS（推奨）**: ESP-IDF に完全に統合され、ESP-IDF 内で保守されている既定の TLS スタックです。
2. **カスタム TLS スタック**: 新しいカスタムスタック API を使って、独自の TLS 実装を登録します（下記の選択肢 B を参照）。

**削除された Kconfig オプション**

次の Kconfig オプションが削除されました。

- ``CONFIG_ESP_TLS_USING_WOLFSSL`` - 代わりに ``CONFIG_ESP_TLS_USING_MBEDTLS`` または ``CONFIG_ESP_TLS_CUSTOM_STACK`` を使います。
- ``CONFIG_ESP_DEBUG_WOLFSSL`` - mbedTLS のデバッグには ``CONFIG_MBEDTLS_DEBUG`` を使います。
- ``CONFIG_ESP_TLS_OCSP_CHECKALL`` - OCSP の機能は、選択した TLS スタックで処理します。

**wolfSSL を使う場合の移行手順**

プロジェクトが ESP-TLS 経由で wolfSSL を使っていた場合は、次の手順に従ってください。

1. **選択肢 A - mbedTLS へ切り替えます**

   - sdkconfig から ``CONFIG_ESP_TLS_USING_WOLFSSL=y`` を削除します。
   - 既定の ``CONFIG_ESP_TLS_USING_MBEDTLS`` が自動的に使われます。
   - 標準的な TLS 操作では、コードの変更は不要です。

2. **選択肢 B - カスタムスタック API を使います**

   wolfSSL または別の TLS ライブラリを引き続き使う必要がある場合は、カスタムスタックとして登録できます。

   - menuconfig で ``CONFIG_ESP_TLS_CUSTOM_STACK`` を有効にします。
   - 使用する TLS ライブラリ向けに :cpp:type:`esp_tls_stack_ops_t` インターフェースを実装します。
   - TLS 接続を作る前に :cpp:func:`esp_tls_register_stack` を呼び出します。

   カスタム TLS スタックの実装については、:ref:`esp_tls_custom_stack` を参照してください。

削除された非推奨 API
~~~~~~~~~~~~~~~~~~~~~~

非推奨の関数 :cpp:func:`esp_tls_conn_http_new` は削除されました。次のいずれかを使ってください。

- ブロッキング接続には :cpp:func:`esp_tls_conn_http_new_sync` を使います。
- 非ブロッキング接続には :cpp:func:`esp_tls_conn_http_new_async` を使います。

新しい API では、:cpp:func:`esp_tls_init` で :cpp:type:`esp_tls_t` 構造体を作成する必要があり、接続処理をより細かく制御できます。

統一された秘密鍵インターフェース
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

:cpp:type:`esp_tls_cfg`、:cpp:type:`esp_tls_cfg_server`、:cpp:type:`httpd_ssl_config` の ``use_secure_element`` フィールドは非推奨となり、機能しなくなりました。``true`` に設定すると、接続（またはサーバーの起動）は ``ESP_ERR_NOT_SUPPORTED`` で失敗します。このフィールドはソース互換性のためだけに残されており、次のメジャーリリースで削除されます。ATECC608A セキュアエレメントと、それ以外のハードウェアベースの鍵ソース（DS ペリフェラル、ECDSA ペリフェラル、Key Manager）は、PSA Crypto の鍵 ID を通じた統一インターフェース :cpp:type:`esp_key_config_t` で利用するようになりました。

**移行手順**

1. ``use_secure_element = true`` を、``ESP_KEY_SOURCE_PSA`` と ``psa_import_key()`` で取得した PSA の鍵 ID を使う新しい :cpp:type:`esp_key_config_t` に置き換えます。

2. ``atcab_init()`` の呼び出しは、ESP-TLS の内部では行われなくなりました。ATECC608A を使うアプリケーションは、使用前にアプリケーション側でセキュアエレメントを初期化する必要があります。詳細は `esp-cryptoauthlib のドキュメント <https://github.com/espressif/esp-cryptoauthlib>`_ を参照してください。

3. ``tcp_transport`` の関数 ``esp_transport_ssl_use_secure_element()`` は非推奨となり、機能しなくなりました（接続は ``ESP_ERR_NOT_SUPPORTED`` で失敗します）。代わりに ``esp_transport_ssl_set_client_key_config()`` を使ってください。

4. セキュアエレメントドライバーの Kconfig オプションは、``CONFIG_MBEDTLS_ATCA_HW_ECDSA_SIGN`` / ``CONFIG_MBEDTLS_ATCA_HW_ECDSA_VERIFY`` から、単一の ``CONFIG_MBEDTLS_SECURE_ELEMENT_DRIVER_ENABLED`` に統合されました。旧名称は ``sdkconfig.rename`` によって自動的に対応付けられます。

詳しい使用例は、:ref:`atecc608a-with-esp-tls` を参照してください。

ESP HTTP サーバー
-------------------

ハンドシェイク中は WebSocket ハンドラーが呼ばれなくなりました
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

v6.0.1 以降、WebSocket エンドポイント向けに登録した URI ハンドラーは、WebSocket のハンドシェイク中には **呼ばれなくなりました**。

この変更より前は、ハンドシェイクが完了した直後に ``req->method == HTTP_GET`` でハンドラーが呼ばれ、アプリケーションはこれを接続時の初期化に使っていました。

.. code-block:: c

    /* Pre-v6.0.1 pattern — no longer works from v6.0.1 onwards */
    static esp_err_t ws_handler(httpd_req_t *req)
    {
        if (req->method == HTTP_GET) {
            ESP_LOGI(TAG, "New WebSocket connection established");
            return ESP_OK;
        }
        /* Handle WebSocket frames ... */
    }

v6.0.1 以降、ハンドラーが呼ばれるのは後続の WebSocket データフレームだけなので、フレームハンドラーで ``HTTP_GET`` を確認する必要はなくなりました。

移行の選択肢
^^^^^^^^^^^^^^

**選択肢 1（推奨）** — 接続時の処理を、専用のハンドシェイク後コールバックへ移します。

1. menuconfig で ``CONFIG_HTTPD_WS_POST_HANDSHAKE_CB_SUPPORT`` を有効にします。
2. ``httpd_uri_t`` 構造体に ``ws_post_handshake_cb`` を登録します。フレームハンドラーは ``HTTP_GET`` の確認を含まず、簡潔なままです。

.. code-block:: c

    static esp_err_t ws_on_connect(httpd_req_t *req)
    {
        ESP_LOGI(TAG, "New WebSocket connection established");
        return ESP_OK;
    }

    static esp_err_t ws_handler(httpd_req_t *req)
    {
        /* Handle WebSocket frames only */
    }

    static const httpd_uri_t ws_uri = {
        .uri                  = "/ws",
        .method               = HTTP_GET,
        .handler              = ws_handler,
        .is_websocket         = true,
        .ws_post_handshake_cb = ws_on_connect,
    };

**選択肢 2（最小限の変更）** — ``.ws_post_handshake_cb`` を ``.handler`` と同じ関数に設定します。

1. menuconfig で ``CONFIG_HTTPD_WS_POST_HANDSHAKE_CB_SUPPORT`` を有効にします。
2. URI の登録で ``.ws_post_handshake_cb = ws_handler`` を設定します。ハンドラー内の既存の ``if (req->method == HTTP_GET)`` による確認は、これ以上コードを変えなくても動作し続けます。

.. code-block:: c

    static const httpd_uri_t ws_uri = {
        .uri                  = "/ws",
        .method               = HTTP_GET,
        .handler              = ws_handler,
        .is_websocket         = true,
        .ws_post_handshake_cb = ws_handler,   /* same function restores old behavior */
    };

ESP-Modbus
------------

Espressif の ESP-Modbus ライブラリ（esp-modbus）は、RS485、Wi-Fi、イーサネットのインターフェースを基盤とするネットワークで Modbus 通信をサポートします。

現在サポートされているコンポーネントのバージョンは ``esp-modbus v2 (v2.x.x)`` です。

* `GitHub 上の ESP-Modbus コンポーネント <https://github.com/espressif/esp-modbus/tree/main>`__

ドキュメント
~~~~~~~~~~~~~~

* `ESP-MODBUS 安定版ドキュメント v2.x.x <https://docs.espressif.com/projects/esp-modbus/en/stable>`__
* `レガシーバージョン v1.x.x のドキュメント <https://docs.espressif.com/projects/esp-modbus/en/v1>`__

アプリケーション例
~~~~~~~~~~~~~~~~~~~~

ESP-IDF v6.0 以降、廃止されたコンポーネント ``esp-modbus v1`` のサンプルは ESP-IDF から削除されました。

- `レガシー版 esp-modbus v1.x.x のサンプル（esp-idf v5.5） <https://github.com/espressif/esp-idf/tree/release/v5.5/examples/protocols/modbus>`__

以下のサンプルは、シリアルポートと TCP ポートの ESP-Modbus ライブラリについて、スレーブ実装とマスター実装をそれぞれ示します。

- `mb_serial_slave <https://github.com/espressif/esp-modbus/tree/main/examples/serial/mb_serial_slave>`__ - {IDF_TARGET_NAME} を、esp-modbus スタックを使った Modbus シリアルのスレーブデバイスとして使う方法を示します。外部の Modbus ホストが、Modbus プロトコルでデバイスのパラメータを読み書きできます。

- `mb_serial_master <https://github.com/espressif/esp-modbus/tree/main/examples/serial/mb_serial_master>`__ - {IDF_TARGET_NAME} 上の esp-modbus スタックのポートを、Modbus シリアルのマスターデバイスとして使う方法を示します。Modbus セグメント内のスレーブデバイスの値を読み書きできます。

- `mb_tcp_slave <https://github.com/espressif/esp-modbus/tree/main/examples/tcp/mb_tcp_slave>`__ - esp-modbus の TCP スレーブスタックのポートを示します。外部の Modbus ホストが、Modbus プロトコル経由でデバイスのパラメータを読み書きできます。

- `mb_tcp_master <https://github.com/espressif/esp-modbus/tree/main/examples/tcp/mb_tcp_master>`__ - {IDF_TARGET_NAME} 上の esp-modbus スタックのポートを、Modbus TCP のマスターデバイスとして使う方法を示します。Modbus ネットワーク内のスレーブデバイスの値を読み書きできます。

詳細は、各サンプルの ``README.md`` を参照してください。

ディスカッション
~~~~~~~~~~~~~~~~~~

* `バージョン v2 のディスカッション <https://github.com/espressif/esp-modbus/discussions>`__

ESP-MQTT
----------

破壊的変更: ESP-MQTT は管理コンポーネントへ移り、サンプル一式が更新されました。

- ESP-MQTT コンポーネントは ESP-IDF から削除され、管理コンポーネント ``espressif/mqtt`` になりました。

  - アプリケーションにコンポーネントを追加するには、``idf.py add-dependency espressif/mqtt`` を実行します。
  - インクルードするヘッダーと API は同じままです（``mqtt_client.h``）が、コンポーネントはコンポーネントマネージャー経由で取得します。

- ESP-IDF のサンプルの変更:

  - ``examples/protocols/mqtt/ssl*`` 配下にあった従来の MQTT TLS サンプルは削除されました。
  - 新しいリファレンスサンプルを利用できます。

    - :example:`protocols/mqtt`: TLS 経由の MQTT。
    - :example:`protocols/mqtt5`: TLS 経由の MQTT v5.0。
