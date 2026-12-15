ESP ローカルコントロール
========================

:link_to_translation:`en:[English]`

概要
----

ESP-IDF の ESP ローカルコントロール（**esp_local_ctrl** ）コンポーネントは、HTTPS または Bluetooth® Low Energy 経由で ESP デバイスを制御する機能を提供します。アプリケーション定義の **プロパティ** へ、設定可能なハンドラーの集合を通じて読み書きでアクセスできます。

.. only:: SOC_BT_SUPPORTED

    Bluetooth Low Energy トランスポートでの **esp_local_ctrl** サービスの初期化は、次のとおり行います。

        .. code-block:: c

            esp_local_ctrl_config_t config = {
                .transport = ESP_LOCAL_CTRL_TRANSPORT_BLE,
                .transport_config = {
                    .ble = & (protocomm_ble_config_t) {
                        .device_name  = SERVICE_NAME,
                        .service_uuid = {
                            /* LSB <---------------------------------------
                            * ---------------------------------------> MSB */
                            0x21, 0xd5, 0x3b, 0x8d, 0xbd, 0x75, 0x68, 0x8a,
                            0xb4, 0x42, 0xeb, 0x31, 0x4a, 0x1e, 0x98, 0x3d
                        }
                    }
                },
                .proto_sec = {
                    .version = PROTOCOM_SEC0,
                    .custom_handle = NULL,
                    .sec_params = NULL,
                },
                .handlers = {
                    /* User defined handler functions */
                    .get_prop_values = get_property_values,
                    .set_prop_values = set_property_values,
                    .usr_ctx         = NULL,
                    .usr_ctx_free_fn = NULL
                },
                /* Maximum number of properties that may be set */
                .max_properties = 10
            };

            /* Start esp_local_ctrl service */
            ESP_ERROR_CHECK(esp_local_ctrl_start(&config));


HTTPS トランスポートでの **esp_local_ctrl** サービスの初期化は、次のとおり行います。

    .. code-block:: c

        /* Set the configuration */
        httpd_ssl_config_t https_conf = HTTPD_SSL_CONFIG_DEFAULT();

        /* Load server certificate */
        extern const unsigned char servercert_start[] asm("_binary_servercert_pem_start");
        extern const unsigned char servercert_end[]   asm("_binary_servercert_pem_end");
        https_conf.servercert = servercert_start;
        https_conf.servercert_len = servercert_end - servercert_start;

        /* Load server private key */
        extern const unsigned char prvtkey_pem_start[] asm("_binary_prvtkey_pem_start");
        extern const unsigned char prvtkey_pem_end[]   asm("_binary_prvtkey_pem_end");
        https_conf.prvtkey_pem = prvtkey_pem_start;
        https_conf.prvtkey_len = prvtkey_pem_end - prvtkey_pem_start;

        esp_local_ctrl_config_t config = {
            .transport = ESP_LOCAL_CTRL_TRANSPORT_HTTPD,
            .transport_config = {
                .httpd = &https_conf
            },
            .proto_sec = {
                .version = PROTOCOM_SEC0,
                .custom_handle = NULL,
                .sec_params = NULL,
            },
            .handlers = {
                /* User defined handler functions */
                .get_prop_values = get_property_values,
                .set_prop_values = set_property_values,
                .usr_ctx         = NULL,
                .usr_ctx_free_fn = NULL
            },
            /* Maximum number of properties that may be set */
            .max_properties = 10
        };

        /* Start esp_local_ctrl service */
        ESP_ERROR_CHECK(esp_local_ctrl_start(&config));

ESP ローカルコントロールのトランスポートセキュリティは、次のオプションで設定できます。

1. ``PROTOCOM_SEC2``：SRP6a ベースの鍵交換と、AES-GCM ベースのエンドツーエンド暗号化を指定します。Augmented PAKE プロトコルである SRP6a により堅牢なセキュリティが得られるため、最も推奨されるオプションです。
2. ``PROTOCOM_SEC1``：Curve25519 ベースの鍵交換と、AES-CTR ベースのエンドツーエンド暗号化を指定します。
3. ``PROTOCOM_SEC0``：データを平文（セキュリティなし）で交換することを指定します。
4. ``PROTOCOM_SEC_CUSTOM``：独自のセキュリティ要件を定義できます。この場合、``protocomm_security_t *`` 型の ``custom_handle`` も提供する必要があります。

.. warning::
    本番環境への展開では ``PROTOCOM_SEC2`` の使用を強く推奨します。``PROTOCOM_SEC0`` は暗号化も認証も提供せず、ローカルネットワーク上の任意のクライアントにデバイスのプロパティが露出します。``PROTOCOM_SEC1`` は ``PROTOCOM_SEC2`` より弱いセキュリティであり、新規設計での使用は推奨されません。

.. note::
    各セキュリティスキームは、プロジェクトの設定メニューで有効にする必要があります。詳細は、:doc:`プロトコル通信 </api-reference/provisioning/protocomm>` の :ref:`protocomm セキュリティバージョンを有効にする <enabling-protocomm-security-version>` 節を参照してください。

プロパティの作成
----------------

**esp_local_ctrl** サービスの起動方法が分かったので、プロパティを追加します。各プロパティには、一意の ``name`` （文字列）、``type`` （たとえば enum）、``flags`` （ビットフィールド）、``size`` が必要です。

プロパティ値の長さを可変にしたい場合（文字列やバイトストリームなど）は、``size`` は 0 のままにします。int や float など固定長のプロパティ値を持つデータ型では、``size`` フィールドを正しい値に設定すると、**esp_local_ctrl** が書き込みリクエストで受け取った引数に対して内部チェックを行えます。

``type`` と ``flags`` フィールドの解釈はアプリケーション次第であり、列挙型、ビットフィールド、単純な整数として使っても構いません。``type`` でプロパティを分類し、``flags`` でプロパティの特性を指定する使い方ができます。

次はタイムスタンプとして動作するプロパティの例です。アプリケーションが ``TYPE_TIMESTAMP`` と ``READONLY`` を定義し、ここで ``type`` と ``flags`` フィールドに設定する想定です。

    .. code-block:: c

        /* Create a timestamp property */
        esp_local_ctrl_prop_t timestamp = {
            .name        = "timestamp",
            .type        = TYPE_TIMESTAMP,
            .size        = sizeof(int32_t),
            .flags       = READONLY,
            .ctx         = func_get_time,
            .ctx_free_fn = NULL
        };

        /* Now register the property */
        esp_local_ctrl_add_property(&timestamp);


``ctx`` フィールドがカスタムの `func_get_time()` を指す点にも注目してください。プロパティの get/set ハンドラー内でタイムスタンプ取得に使えます。

次はタイムスタンプ取得用の ``get_prop_values()`` ハンドラーの例です。

    .. code-block:: c

        static esp_err_t get_property_values(size_t props_count,
                                             const esp_local_ctrl_prop_t *props,
                                             esp_local_ctrl_prop_val_t *prop_values,
                                             void *usr_ctx)
        {
            for (uint32_t i = 0; i < props_count; i++) {
                ESP_LOGI(TAG, "Reading %s", props[i].name);
                if (props[i].type == TYPE_TIMESTAMP) {
                    /* Obtain the timer function from ctx */
                    int32_t (*func_get_time)(void) = props[i].ctx;

                    /* Use static variable for saving the value. This is essential because the value has to be valid even after this function returns. Alternative is to use dynamic allocation and set the free_fn field */
                    static int32_t ts = func_get_time();
                    prop_values[i].data = &ts;
                }
            }
            return ESP_OK;
        }


次は ``set_prop_values()`` ハンドラーの例です。読み取り専用プロパティへの書き込みを拒否する方法に注目してください。

    .. code-block:: c

        static esp_err_t set_property_values(size_t props_count,
                                             const esp_local_ctrl_prop_t *props,
                                             const esp_local_ctrl_prop_val_t *prop_values,
                                             void *usr_ctx)
        {
            for (uint32_t i = 0; i < props_count; i++) {
                if (props[i].flags & READONLY) {
                    ESP_LOGE(TAG, "Cannot write to read-only property %s", props[i].name);
                    return ESP_ERR_INVALID_ARG;
                } else {
                    ESP_LOGI(TAG, "Setting %s", props[i].name);

                    /* For keeping it simple, lets only log the incoming data */
                    ESP_LOG_BUFFER_HEX_LEVEL(TAG, prop_values[i].data,
                                             prop_values[i].size, ESP_LOG_INFO);
                }
            }
            return ESP_OK;
        }


完全な例は :example:`protocols/esp_local_ctrl` を参照してください。この例は、ローカルネットワーク上のデバイス制御のために、HTTPS トランスポート上でセキュアな ``esp_local_ctrl`` サービスをセットアップする方法を示します。

クライアント側の実装
--------------------

クライアント側の実装では、まずサポートされるトランスポートモードでデバイスと protocomm セッションを確立し、**esp_local_ctrl** サービスが理解する protobuf メッセージの送受信を行います。サービスはこれらのメッセージをリクエストへ変換し、適切なハンドラー（set/get）を呼び出します。各ハンドラーで生成された応答は再び protobuf メッセージにパックされ、クライアントへ送り返されます。

**esp_local_ctrl** サービスが理解する各種 protobuf メッセージは次のとおりです。

1. ``get_prop_count``：サービスがサポートするプロパティの総数を返します。
2. ``get_prop_values``：インデックスの配列を受け取り、それらのインデックスに対応するプロパティの情報（name、type、flags）と値を返します。
3. ``set_prop_values``：インデックスの配列と新しい値の配列を受け取り、対応するプロパティの値を設定します。

インデックスはセッションをまたいでプロパティごとに同じとは限りません。そのため、クライアントはプロパティを一意に識別するために名前だけを使う必要があります。新しいセッションを確立するたびに、まず ``get_prop_count`` を呼び、続けて ``get_prop_values`` を呼び、すべてのプロパティについてインデックスと名前の対応を作成してください。プロパティの集合に対して ``set_prop_values`` を呼ぶときは、作成した対応を使って名前をインデックスへ変換する必要があります。繰り返しますが、同じデバイスと新しいセッションを確立するたびに、インデックスと名前の対応を更新してください。

**esp_local_ctrl** が提供する protocomm エンドポイントは次のとおりです。

.. list-table:: ESP ローカルコントロールが提供するエンドポイント
   :widths: 10 25 50
   :header-rows: 1

   * - エンドポイント名 （Bluetooth Low Energy + GATT サーバー）
     - URI （HTTPS サーバー + mDNS）
     - 説明
   * - esp_local_ctrl/version
     - https://<mdns-hostname>.local/esp_local_ctrl/version
     - バージョン文字列取得用エンドポイント
   * - esp_local_ctrl/control
     - https://<mdns-hostname>.local/esp_local_ctrl/control
     - 制御メッセージ送受信用エンドポイント


API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/protocols/esp_local_ctrl.html>`_
