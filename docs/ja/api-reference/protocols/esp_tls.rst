ESP-TLS
=======

:link_to_translation:`en:[English]`

概要
----

ESP-TLS コンポーネントは、よく使う TLS の機能へアクセスするための、簡略化した API インターフェースを提供します。CA 証明書の検証、SNI、ALPN のネゴシエーション、非ブロッキング接続など、一般的な場面に対応しています。設定はすべて、``esp_tls_cfg_t`` データ構造体で指定できます。設定が終わると、次の API で TLS 通信を行えます。

    * :cpp:func:`esp_tls_init`: TLS 接続のハンドルを初期化します。
    * :cpp:func:`esp_tls_conn_new_sync`: 新しいブロッキングの TLS 接続を開きます。
    * :cpp:func:`esp_tls_conn_new_async`: 新しい非ブロッキングの TLS 接続を開きます。
    * :cpp:func:`esp_tls_conn_read`: 接続から読み取ります。
    * :cpp:func:`esp_tls_conn_write`: 接続へ書き込みます。
    * :cpp:func:`esp_tls_conn_destroy`: 接続を解放します。

HTTP1 や HTTP2 などのアプリケーション層プロトコルは、この層の上で実行できます。

アプリケーション例
------------------

ESP-TLS を使ってセキュアなソケット接続を確立する、簡単な HTTPS の例です。:example:`protocols/https_request`

ESP-TLS コンポーネントのツリー構造
----------------------------------

.. code-block:: none

    ├── esp_tls.c
    ├── esp_tls.h
    ├── esp_tls_mbedtls.c
    ├── esp_tls_custom_stack.c
    └── private_include
        ├── esp_tls_mbedtls.h
        └── esp_tls_custom_stack.h

ESP-TLS コンポーネントには、公開 API のヘッダーを収めたファイル :component_file:`esp-tls/esp_tls.h` があります。内部では、既定の SSL/TLS ライブラリとして MbedTLS を使うか、:cpp:func:`esp_tls_register_stack` API で登録したカスタム TLS スタックを使って動作します。MbedTLS 固有の API は :component_file:`esp-tls/private_include/esp_tls_mbedtls.h` に、カスタムスタックの登録用 API は :component_file:`esp-tls/esp_tls_custom_stack.h` にあります。

.. _esp_tls_server_verification:

TLS サーバーの検証
------------------

ESP-TLS は、クライアント側で TLS サーバーを検証する、複数の方法を提供します。ESP-TLS クライアントは、相手のサーバー証明書を検証するか、事前共有鍵を使ってサーバーを検証できます。TLS サーバーの検証では、:cpp:type:`esp_tls_cfg_t` 構造体の次のオプションから、1 つだけを選んでください。どれも選ばない場合、クライアントは TLS 接続のセットアップ中に、既定で致命的なエラーを返します。

    *  **cacert_buf** と **cacert_bytes**: CA 証明書は、バッファとして :cpp:type:`esp_tls_cfg_t` 構造体へ渡せます。ESP-TLS は、バッファにある CA 証明書を使ってサーバーを検証します。:cpp:type:`esp_tls_cfg_t` 構造体の、次の変数を設定する必要があります。

        * ``cacert_buf`` - CA 証明書を含むバッファへのポインタです。
        * ``cacert_bytes`` - CA 証明書のサイズです（バイト単位）。
    * **use_global_ca_store**: ``global_ca_store`` は、一度初期化して設定すれば、その後も使えます。それぞれの :cpp:type:`esp_tls_cfg_t` 構造体で ``use_global_ca_store = true`` にした、すべての ESP-TLS 接続のサーバー検証に使えます。``global_ca_store`` の初期化と設定に使う各 API については、下の API リファレンスの節を参照してください。
    * **crt_bundle_attach**: ESP x509 証明書バンドルの API を使うと、TLS サーバーの検証用に、カスタムの x509 ルート証明書のバンドルを簡単に含められます。詳細は `ESP x509 証明書バンドル <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/protocols/esp_crt_bundle.html>`__ を参照してください。
    * **psk_hint_key**: サーバー検証に事前共有鍵を使うには、ESP-TLS の menuconfig で ``CONFIG_ESP_TLS_PSK_VERIFICATION`` を有効にします。そのあと、PSK のヒントと鍵へのポインタを :cpp:type:`esp_tls_cfg_t` 構造体へ渡します。ESP-TLS がサーバー検証に PSK を使うのは、サーバー検証に関する他のオプションが、どれも選ばれていない場合だけです。
    * **サーバー検証の省略**: これは、テスト目的で ESP-TLS が提供する、安全ではないオプションです。ESP-TLS の menuconfig で ``CONFIG_ESP_TLS_INSECURE`` と ``CONFIG_ESP_TLS_SKIP_SERVER_CERT_VERIFY`` を有効にすると、設定できます。このオプションを有効にすると、:cpp:type:`esp_tls_cfg_t` 構造体でサーバー検証の他のオプションがどれも選ばれていない場合、ESP-TLS は既定でサーバー検証を省略します。

      .. warning::

          このオプションを有効にすると、API や ``ca_store`` などの別の仕組みでサーバー証明書を渡さない限り、偽の身元を持つサーバーとの TLS 接続が確立されるおそれがあります。

SNI（Server Name Indication）
-----------------------------

SNI は TLS プロトコルの拡張であり、TLS ハンドシェイクのあいだに、クライアントが接続先のホスト名を指定できます。同じ IP アドレスで複数のドメインをホストするサーバーへ接続するときに必要です。

**SNI を正しく機能させるには、次の点を確認してください。**

* HTTPS 接続で ESP-TLS を使う場合、SNI は既定で有効です。
* SNI のホスト名を明示的に設定するには、:cpp:type:`esp_tls_cfg_t` の ``common_name`` フィールドを使います。これにより、ハンドシェイクのあいだに、正しいホスト名がサーバーへ送られます。
* ``common_name`` の値は、サーバー証明書の CN（Common Name）と一致している必要があります。
* サーバー証明書をホスト名と照合して検証するには、``skip_common_name`` フィールドを ``false`` にします。SNI を正しく機能させるために必要です。

例:

.. code-block:: c

    esp_tls_cfg_t cfg = {
        .cacert_buf = ...,
        .cacert_bytes = ...,
        .common_name = "example.com", // SNI hostname
        .skip_common_name = false,    // Ensure certificate is validated
    };

ESP-TLS のサーバー証明書選択フック
----------------------------------

ESP-TLS コンポーネントは、MbedTLS スタックを使うときに、サーバー証明書の選択フックを設定するオプションを提供します。これにより、サーバーのハンドシェイク中に、証明書を選ぶコールバックを設定して使えます。コールバックは、クライアント hello メッセージで渡された ALPN や SNI などの TLS 拡張に基づいて、クライアントへ提示する証明書を選ぶのに役立ちます。この機能を有効にするには、ESP-TLS の menuconfig で ``CONFIG_ESP_TLS_SERVER_CERT_SELECT_HOOK`` を有効にしてください。

証明書選択のコールバックは、:cpp:type:`esp_tls_cfg_t` 構造体で次のように設定できます。

.. code-block:: c

    int cert_selection_callback(mbedtls_ssl_context *ssl)
    {
        /* Code that the callback should execute */
        return 0;
    }

    esp_tls_cfg_t cfg = {
        cert_select_cb = cert_section_callback,
    };

.. _esp_tls_custom_stack:

カスタム TLS スタックへの対応
-----------------------------

ESP-TLS コンポーネントは、:cpp:func:`esp_tls_register_stack` API による、カスタム TLS スタック実装の登録に対応しています。外部コンポーネントは、:cpp:type:`esp_tls_stack_ops_t` インターフェースを実装することで、独自の TLS スタック実装を提供できます。登録したあとで作られる TLS 接続は、すべてカスタムスタックを使います。

.. note::

    カスタムスタックの実装は ESP-TLS の内部にあるため、カスタムスタックへ切り替えても、プロジェクトの ESP-TLS 固有のコードは変わりません。

ESP-IDF でカスタム TLS スタックを使う方法
-----------------------------------------

プロジェクトでカスタム TLS スタックを使うには、次の手順に従ってください。

1. menuconfig で、カスタムスタックのオプション ``CONFIG_ESP_TLS_CUSTOM_STACK`` （Component config > ESP-TLS > SSL/TLS Library > Custom TLS stack）を有効にします。

2. :cpp:type:`esp_tls_stack_ops_t` 構造体で定義されている、必須の関数をすべて実装します。必須の関数は、次のとおりです。

   * ``create_ssl_handle`` - 新しい接続向けに、TLS/SSL コンテキストを初期化します
   * ``handshake`` - TLS ハンドシェイクを実行します
   * ``read`` - TLS 接続から、復号したデータを読み取ります
   * ``write`` - TLS 接続へデータを書き込み、暗号化します
   * ``conn_delete`` - TLS 接続をクリーンアップし、リソースを解放します
   * ``net_init`` - ネットワークコンテキストを初期化します
   * ``get_ssl_context`` - スタック固有の SSL コンテキストを取得します
   * ``get_bytes_avail`` - 読み取れるバイト数を取得します
   * ``init_global_ca_store`` - グローバル CA ストアを初期化します
   * ``set_global_ca_store`` - CA 証明書をグローバルストアへ読み込みます
   * ``get_global_ca_store`` - グローバル CA ストアを取得します
   * ``free_global_ca_store`` - グローバル CA ストアを解放します
   * ``get_ciphersuites_list`` - 対応している暗号スイートの一覧を取得します

   任意の関数（対応していない場合は NULL にできます）:

   * ``get_client_session`` - クライアントのセッションチケットを取得します（``CONFIG_ESP_TLS_CLIENT_SESSION_TICKETS`` が有効な場合）
   * ``free_client_session`` - クライアントセッションを解放します（``CONFIG_ESP_TLS_CLIENT_SESSION_TICKETS`` が有効な場合）
   * ``server_session_ticket_ctx_init`` - サーバーのセッションチケットコンテキストを初期化します（``CONFIG_ESP_TLS_SERVER_SESSION_TICKETS`` が有効な場合）
   * ``server_session_ticket_ctx_free`` - サーバーのセッションチケットコンテキストを解放します（``CONFIG_ESP_TLS_SERVER_SESSION_TICKETS`` が有効な場合）
   * ``server_session_create`` - サーバーセッションを作成します（サーバー側。``server_session_init`` を用意する場合は NULL にできます）
   * ``server_session_init`` - サーバーセッションを初期化します（サーバー側。``server_session_create`` を用意する場合は NULL にできます）
   * ``server_session_continue_async`` - 非同期のサーバーハンドシェイクを継続します（サーバー側。``server_session_create`` を用意する場合は NULL にできます）
   * ``server_session_delete`` - サーバーセッションを削除します（サーバー側。NULL にでき、その場合は ``conn_delete`` が使われます）
   * ``get_supported_groups_list`` - 対応しているグループの一覧を取得します（NULL にでき、その場合、一覧は利用できないものとして報告されます）

3. 関数の実装を格納する、static またはグローバルな構造体を作成します。

   .. code-block:: c

       #include "esp_tls_custom_stack.h"

       static const esp_tls_stack_ops_t my_tls_ops = {
           .version = ESP_TLS_STACK_OPS_VERSION,
           .create_ssl_handle = my_create_ssl_handle,
           .handshake = my_handshake,
           .read = my_read,
           .write = my_write,
           .conn_delete = my_conn_delete,
           .net_init = my_net_init,
           .get_ssl_context = my_get_ssl_context,
           .get_bytes_avail = my_get_bytes_avail,
           .init_global_ca_store = my_init_global_ca_store,
           .set_global_ca_store = my_set_global_ca_store,
           .get_global_ca_store = my_get_global_ca_store,
           .free_global_ca_store = my_free_global_ca_store,
           .get_ciphersuites_list = my_get_ciphersuites_list,
           // Optional functions can be NULL if not supported
           .get_client_session = NULL,
           .free_client_session = NULL,
           .server_session_ticket_ctx_init = NULL,
           .server_session_ticket_ctx_free = NULL,
           .server_session_create = NULL,
           .server_session_init = NULL,
           .server_session_continue_async = NULL,
           .server_session_delete = NULL,
       };

4. TLS 接続を作る前に、カスタムスタックを登録します。

   .. code-block:: c

       void app_main(void) {
           // The second parameter is user context passed to global callbacks
           // (init_global_ca_store, set_global_ca_store, etc.)
           // Use NULL if not needed, or pass a pointer for C++ implementations
           esp_err_t ret = esp_tls_register_stack(&my_tls_ops, NULL);
           if (ret != ESP_OK) {
               ESP_LOGE("APP", "Failed to register TLS stack: %s", esp_err_to_name(ret));
               return;
           }

           // Now all TLS connections will use your custom stack
           // ... create TLS connections as usual using esp_tls_conn_new(), etc. ...
       }

.. important::

    * カスタムスタックは、TLS 接続を作る **前** に登録する必要があります。TLS 接続を作ったあとに :cpp:func:`esp_tls_register_stack` を呼んでも、既存の接続には影響しません。
    * :cpp:type:`esp_tls_stack_ops_t` 構造体は参照として保存されるため、スタック上ではなく、static またはグローバルな構造体を指す必要があります。
    * 実装では、スタック固有のコンテキストデータを、:cpp:type:`esp_tls_t` 構造体の ``priv_ctx`` フィールドと ``priv_ssl`` フィールドへ格納してください。
    * 必須の関数ポインタは、すべて非 NULL である必要があります。任意の関数は、対応していない場合 NULL にできます。
    * 登録関数を呼べるのは 1 回だけです。それ以降の呼び出しは、``ESP_ERR_INVALID_STATE`` を返します。
    * 関数シグネチャと要件の詳細は、:component_file:`esp-tls/esp_tls_custom_stack.h` を参照してください。


.. _atecc608a-with-esp-tls:

ATECC608A（セキュアエレメント）と ESP-TLS
-----------------------------------------

ESP-TLS は、PSA Crypto の opaque ドライバーインターフェースを通じて、ESP32 シリーズの SoC で ATECC608A cryptoauth チップを使う機能に対応しています。ATECC608A を使えるのは、ESP-TLS の下位 SSL/TLS スタックが MbedTLS である場合だけです。手動で変更しない限り、ESP-TLS は既定で、下位の TLS/SSL スタックとして MbedTLS を使います。

.. note::

    ESP32 シリーズへ接続する ATECC608A チップは、あらかじめ設定されている必要があります。詳細は `esp_cryptoauth_utility <https://github.com/espressif/esp-cryptoauthlib/blob/master/esp_cryptoauth_utility/README.md#esp_cryptoauth_utility>`_ を参照してください。

セキュアエレメントの対応を有効にし、プロジェクトの TLS 接続で使うには、次の手順に従ってください。

1) プロジェクトの依存関係として `esp-cryptoauthlib <https://github.com/espressif/esp-cryptoauthlib>`_ を追加します。詳細は `ESP-IDF で esp-cryptoauthlib を使う方法 <https://github.com/espressif/esp-cryptoauthlib#how-to-use-esp-cryptoauthlib-with-esp-idf>`_ を参照してください。

2) menuconfig のオプション ``CONFIG_MBEDTLS_SECURE_ELEMENT_DRIVER_ENABLED`` を有効にします。

   .. code-block:: none

       menuconfig > Component config > mbedTLS > Enable secure element hardware support

3) ATECC608A チップの種類を選びます。

   .. code-block:: none

       menuconfig > Component config > esp-cryptoauthlib > Choose Type of ATECC608A chip

   ATECC608A チップの種類の違いと、ESP モジュールへ接続された ATECC608A の種類の調べ方は、`ATECC608A チップの種類 <https://github.com/espressif/esp-cryptoauthlib/blob/master/esp_cryptoauth_utility/README.md#find-type-of-atecc608a-chip-connected-to-esp32-wroom32-se>`_ を参照してください。

4) ATECC608A の鍵をインポートし、:cpp:type:`esp_key_config_t` を通じて、ESP-TLS がそれを使うように設定します。

   .. code-block:: c

       #include "psa/crypto.h"
       #include "psa_crypto_driver_secure_element.h"
       #include "psa_crypto_driver_secure_element_contexts.h"
       #include "esp_key_config.h"

       /* Import ATECC608A key reference into PSA */
       psa_key_attributes_t key_attr = PSA_KEY_ATTRIBUTES_INIT;
       psa_set_key_lifetime(&key_attr, PSA_KEY_LIFETIME_SECURE_ELEMENT_VOLATILE);
       psa_set_key_usage_flags(&key_attr, PSA_KEY_USAGE_SIGN_HASH);
       psa_set_key_algorithm(&key_attr, PSA_ALG_ECDSA(PSA_ALG_SHA_256));
       psa_set_key_type(&key_attr, PSA_KEY_TYPE_ECC_KEY_PAIR(PSA_ECC_FAMILY_SECP_R1));
       psa_set_key_bits(&key_attr, 256);

       secure_element_opaque_key_t opaque_key = {
           .slot_id = 0,  /* Private key slot on ATECC608A */
       };

       psa_key_id_t psa_key_id;
       psa_status_t status = psa_import_key(&key_attr, (const uint8_t *)&opaque_key,
                                            sizeof(opaque_key), &psa_key_id);
       if (status != PSA_SUCCESS) {
           /* Handle error - typically means the SE callbacks are not registered
            * or the attributes are invalid. */
           return;
       }

       /* Configure ESP-TLS to use the PSA key */
       esp_key_config_t key_config = {
           .source = ESP_KEY_SOURCE_PSA,
           .psa.key_id = psa_key_id,
       };

       esp_tls_cfg_t cfg = {
           /* other configuration options */
           .client_key = &key_config,
       };

.. only:: SOC_DIG_SIGN_SUPPORTED

    .. _digital-signature-with-esp-tls:

    ESP-TLS でのデジタル署名
    ------------------------

    ESP-TLS は、{IDF_TARGET_NAME} で RSA デジタル署名ペリフェラル（RSA_DS）を使う機能に対応しています。TLS で RSA_DS を使えるのは、ESP-TLS の下位 SSL/TLS スタックが MbedTLS（既定のスタック）である場合だけです。RSA_DS の詳細は、`RSA デジタル署名ペリフェラル（RSA_DS） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/ds.html>`__ を参照してください。秘密鍵パラメータの計算方法などの技術的な詳細は、**{IDF_TARGET_NAME} テクニカルリファレンスマニュアル** > **RSA デジタル署名ペリフェラル（RSA_DS）** [`PDF <{IDF_TARGET_TRM_EN_URL}#digsig>`__] にあります。RSA デジタル署名を実行する前に、RSA_DS ペリフェラルを設定する必要があります。`TLS 接続向けの RSA_DS ペリフェラル設定 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/ds.html#configure-the-ds-peripheral>`__ を参照してください。

    RSA_DS ペリフェラルは、その設定時に得られる、必要な暗号化済み秘密鍵パラメータで初期化する必要があります。必要な DS コンテキスト、つまり DS パラメータが渡されると、ESP-TLS は内部で RSA_DS ペリフェラルを初期化します。DS コンテキストを ESP-TLS のコンテキストへ渡すコードは、次のとおりです。ESP-TLS のコンテキストへ渡した DS コンテキストは、TLS 接続を削除するまで解放しないでください。

    .. code-block:: c

            #include "esp_tls.h"
            esp_ds_data_ctx_t *ds_ctx;
            /* initialize ds_ctx with encrypted private key parameters, which can be read from the nvs or provided through the application code */
            esp_tls_cfg_t cfg = {
                .clientcert_buf = /* the client certification */,
                .clientcert_bytes = /* length of the client certification */,
                /* other configurations options */
                .ds_data = (void *)ds_ctx,
            };

    .. note::

        TLS 接続で RSA_DS を使う場合、他に必要なパラメータに加えて必要になるのは、クライアント証明書（`clientcert_buf`）と DS パラメータ（`ds_data`）だけです。クライアント鍵（`clientkey_buf`）は NULL にできます。

    * RSA_DS ペリフェラルを使う相互認証の例は、スタンドアロンの `espressif/mqtt <https://components.espressif.com/components/espressif/mqtt>`__ コンポーネントに同梱されており、TLS 接続は内部で ESP-TLS に依存しています。その例の取得とビルドは、コンポーネントのドキュメントに従ってください。

.. only:: SOC_ECDSA_SUPPORTED

    .. _ecdsa-peri-with-esp-tls:

    ECDSA デジタル署名ペリフェラル（ECDSA_DS）と ESP-TLS
    ----------------------------------------------------

    ESP-TLS は、{IDF_TARGET_NAME} で ECDSA デジタル署名ペリフェラル（ECDSA_DS）を使う機能に対応しています。ECDSA_DS ペリフェラルを使えるのは、ESP-TLS の下位 SSL/TLS スタックが MbedTLS である場合だけです。ECDSA_DS ペリフェラルを使うには、ECDSA の秘密鍵が eFuse にある必要があります。eFuse への ECDSA 鍵の書き込みは、`ECDSA デジタル署名ペリフェラル（ECDSA_DS） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/ecdsa.html>`__ を参照してください。

    これにより、秘密鍵の操作に ECDSA_DS ペリフェラルを使えます。クライアントの秘密鍵はすでに eFuse にあるため、:cpp:type:`esp_tls_cfg_t` 構造体へ渡す必要はありません。特定の ESP-TLS 接続で ECDSA_DS ペリフェラルを有効にするコードは、次のとおりです。

    .. code-block:: c

        #include "esp_tls.h"
        esp_tls_cfg_t cfg = {
            .use_ecdsa_peripheral = true,
            .ecdsa_key_efuse_blk = 4,     // Low eFuse block for ECDSA key
            .ecdsa_key_efuse_blk_high = 5,   // High eFuse block for ECDSA key (SECP384R1 only)
            .ecdsa_curve = ESP_TLS_ECDSA_CURVE_SECP384R1, // set this to ESP_TLS_ECDSA_CURVE_SECP256R1 for SECP256R1 curve
        };

    .. note::

        TLS で ECDSA_DS ペリフェラルを使う場合、対応している暗号スイートは ``MBEDTLS_TLS_ECDHE_ECDSA_WITH_AES_128_GCM_SHA256`` だけです。TLS v1.3 を使う場合は、暗号スイート ``MBEDTLS_TLS1_3_AES_128_GCM_SHA256`` に対応しています。


.. _esp_tls_client_session_tickets:

クライアントのセッションチケット
--------------------------------

ESP-TLS は、クライアント側のセッション再開に対応しています。同じサーバーへの後続の接続で、完全な TLS ハンドシェイクに費やす時間とリソースを大きく減らせます。この機能は、ESP-TLS が下位の SSL/TLS スタックとして MbedTLS を使うときに利用できます。

セッション再開の仕組みは、TLS のバージョンによって少し異なります。

*   **TLS 1.2**: セッション再開は、セッション ID（TLS スタックが内部で管理します）か、セッションチケット（`RFC 5077 <https://tools.ietf.org/html/rfc5077>`_ に従います）で行えます。ESP-TLS は、アプリケーションが明示的に制御できる、セッションチケットの仕組みに重点を置いています。
*   **TLS 1.3**: セッション再開は、セッションチケットだけで行います。メインのハンドシェイクが完了したあと、サーバーが "NewSessionTicket" メッセージで送ります。TLS 1.2 とは異なり、これらのチケットはハンドシェイクの直後だけでなく、セッション中の任意の時点で送れます。

クライアントのセッションチケットを有効にして使うには、次のようにします。

1. Kconfig オプション ``CONFIG_ESP_TLS_CLIENT_SESSION_TICKETS`` を有効にします。
2. TLS 接続とハンドシェイクが成功したあと、:cpp:func:`esp_tls_get_client_session` でセッションチケットを取得します。

    * **TLS 1.3 の場合**: セッションチケットは、ハンドシェイク後の任意の時点でサーバーから届くことがあります。最新のチケットを確実に保持したいアプリケーションは、:cpp:func:`esp_tls_get_client_session` を定期的に、またはアプリケーションレベルの特定のやり取りのあとに呼ぶ必要があるかもしれません。TLS スタックが受け取って処理した新しいチケットは、そのたびに以前のチケットに取って代わり、以後の再開の試行に使われます。

3. このセッションチケットを、安全に保存します。
4. 同じサーバーへの後続の接続では、保存したセッションチケットを :cpp:member:`esp_tls_cfg_t::client_session` フィールドへ渡します。
5. 不要になったとき、または新しいチケットを取得する前に、:cpp:func:`esp_tls_free_client_session` でクライアントセッションのコンテキストを解放してください。

.. code-block:: c

    #include "esp_tls.h"

    // Global or persistent storage for the client session
    esp_tls_client_session_t *saved_session = NULL;

    void connect_to_server(bool use_saved_session_arg) {
        esp_tls_cfg_t cfg = {0}; // Initialize other config parameters as needed
        // ... set other cfg members like cacert_buf, common_name etc. ...

        if (use_saved_session_arg && saved_session) {
            cfg.client_session = saved_session;
            // ESP_LOGI(TAG, "Attempting connection with saved session ticket.");
        } else {
            // ESP_LOGI(TAG, "Attempting connection without a saved session ticket (full handshake).");
        }

        esp_tls_t *tls = esp_tls_init();
        if (!tls) {
            // ESP_LOGE(TAG, "Failed to initialize ESP-TLS handle.");
            return;
        }

        if (esp_tls_conn_http_new_sync("https://your-server.com", &cfg, tls) == 1) {
            // ESP_LOGI(TAG, "Connection successful.");

            // Always try to get/update the session ticket to have the latest one.
            // This is beneficial whether the connection was a new handshake or a resumption,
            // especially for TLS 1.3 where new tickets can arrive post-handshake.
            if (saved_session) {
                esp_tls_free_client_session(saved_session); // Free previous session if any
                saved_session = NULL;
            }
            saved_session = esp_tls_get_client_session(tls);
            if (saved_session) {
                // ESP_LOGI(TAG, "Successfully retrieved/updated client session ticket.");
            } else {
                // ESP_LOGW(TAG, "Failed to get client session ticket even after a successful connection.");
            }

            // ... do TLS communication ...

        }
        esp_tls_conn_destroy(tls);
    }

.. note::

    - サーバーから取得したセッションチケットは、通常、限られた時間だけ有効です。この有効期間は、サーバーが決めます。
    - 保存したセッションチケットを使って接続しようとしたとき、サーバーがそのチケットを無効と判断した場合（期限切れ、またはその他の理由で拒否された場合など）、ESP-TLS は接続を確立するため、自動的に完全な TLS ハンドシェイクを試みます。この場合に、チケットなしで接続をやり直す別の処理を、アプリケーションが実装する必要はありません。セッションの再開と、それに続く内部での完全なハンドシェイクの両方が失敗したときだけ、接続の失敗が報告されます。
    - :cpp:type:`esp_tls_client_session_t` のコンテキストは、不要になったとき、または新しいセッションを取得して同じポインタへ保存する前に、:cpp:func:`esp_tls_free_client_session` で解放してください。
    - TLS 1.3 では、接続中にサーバーが NewSessionTicket メッセージを複数送ることがある点に注意してください。:cpp:func:`esp_tls_get_client_session` の呼び出しが成功するたびに、下位の TLS スタックが処理した最新チケットのコンテキストが得られます。再開に最新のチケットを使いたい場合、保存しているセッションの管理と更新は、アプリケーションの責任です。

TLS の暗号スイート
------------------

ESP-TLS では、クライアントモードで暗号スイートの一覧を設定できます。TLS の暗号スイート一覧は、TLS スタックの設定にかかわらず、その TLS 接続で対応している暗号スイートをサーバーへ伝えます。サーバーがこの一覧のいずれかの暗号スイートに対応していれば TLS 接続は成功し、対応していなければ失敗します。

クライアント接続のときに、:cpp:type:`esp_tls_cfg_t` 構造体の ``ciphersuites_list`` を次のように設定できます。

.. code-block:: c

    /* ciphersuites_list must end with 0 and must remain valid in memory for the entire TLS connection */
    static const int ciphersuites_list[] = {MBEDTLS_TLS_ECDHE_ECDSA_WITH_AES_256_GCM_SHA384, MBEDTLS_TLS_ECDHE_RSA_WITH_AES_256_GCM_SHA384, 0};
    esp_tls_cfg_t cfg = {
        .ciphersuites_list = ciphersuites_list,
    };

ESP-TLS は、設定された ``ciphersuites_list`` を検証しません。:cpp:func:`esp_tls_get_ciphersuites_list` を呼ぶと、TLS スタックが対応している暗号スイートの一覧を取得できます。指定した一覧と突き合わせて確認してください。

.. note::

    この機能に対応しているのは、MbedTLS スタックだけです。

TLS の対応グループ
------------------

ESP-TLS では、対応グループの一覧を設定できます。グループとは、鍵交換に使う名前付きグループであり、以前は曲線と呼ばれていました。この一覧は、TLS スタックの設定にかかわらず、その TLS 接続で提示するグループを相手へ伝えます。一覧は、クライアントモードとサーバーモードの両方に適用されます。

``groups_list`` は、:cpp:type:`esp_tls_cfg_t` 構造体、または :cpp:type:`esp_tls_cfg_server_t` 構造体で、次のように設定できます。

.. code-block:: c

    /* groups_list must end with 0 and must remain valid in memory for the entire TLS connection */
    static const uint16_t groups_list[] = {MBEDTLS_SSL_IANA_TLS_GROUP_X25519, MBEDTLS_SSL_IANA_TLS_GROUP_SECP256R1, 0};
    esp_tls_cfg_t cfg = {
        .groups_list = groups_list,
    };

ESP-TLS は、設定された ``groups_list`` を検証しません。:cpp:func:`esp_tls_get_supported_groups_list` を呼ぶと、TLS スタックが対応しているグループの一覧を取得できます。指定した一覧と突き合わせて確認してください。

.. note::

    設定した一覧に、相手が最初に選んだグループが含まれていない場合、TLS 1.3 では追加の HelloRetryRequest が必要になります。TLS 1.2 では、ハンドシェイクは失敗します。

.. note::

    この機能に対応しているのは、MbedTLS スタックだけです。

TLS プロトコルのバージョン
--------------------------

ESP-TLS では、個々の TLS 接続について、TLS プロトコルのバージョンを設定できます。バージョンを指定すると、TLS 接続の確立にはそのバージョンだけが使われます。これにより、実行時に、TLS 1.2 や TLS 1.3 のように異なるプロトコルバージョンへ、異なる TLS 接続を振り分けられます。

.. note::

    現時点でこの機能に対応しているのは、ESP-TLS が下位の SSL/TLS スタックとして MbedTLS を使う場合だけです。

ESP-TLS で TLS プロトコルのバージョンを設定するには、:cpp:member:`esp_tls_cfg_t::tls_version` を、:cpp:type:`esp_tls_proto_ver_t` のうち必要なプロトコルバージョンに設定します。プロトコルバージョンのフィールドを設定しない場合、既定では、サーバーの要求に基づいて TLS 接続を許可します。

指定したプロトコルバージョンを使うように、ESP-TLS の接続を次のように設定できます。

.. code-block:: c

    #include "esp_tls.h"
    esp_tls_cfg_t cfg = {
        .tls_version = ESP_TLS_VER_TLS_1_2,
    };

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/protocols/esp_tls.html>`_

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/protocols/esp_tls.html>`_

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/protocols/esp_tls.html>`_
