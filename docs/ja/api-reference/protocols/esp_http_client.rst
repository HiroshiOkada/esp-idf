ESP HTTP クライアント
=====================

:link_to_translation:`en:[English]`

概要
----

``esp_http_client`` コンポーネントは、ESP-IDF アプリケーションから HTTP/S リクエストを送るための API 一式を提供します。これらの API を使う手順は、次のとおりです。

    * :cpp:func:`esp_http_client_init`: 指定した :cpp:type:`esp_http_client_config_t` の設定に基づき、:cpp:type:`esp_http_client_handle_t` のインスタンス、つまり HTTP クライアントのハンドルを作成します。この関数は、最初に呼ぶ必要があります。ユーザーが明示していない設定値には、既定値が使われます。
    * :cpp:func:`esp_http_client_perform`: ``esp_http_client`` の処理全体を実行します。接続を開き、データをやり取りし、必要に応じて接続を閉じます。完了するまで、現在のタスクはブロックされます。関連するイベントはすべて、:cpp:type:`esp_http_client_config_t` で指定したイベントハンドラーを通じて呼ばれます。
    * :cpp:func:`esp_http_client_cleanup`: 接続が残っていれば閉じ、HTTP クライアントのインスタンスに割り当てたメモリをすべて解放します。処理が終わったあと、最後に呼ぶ関数です。


アプリケーション例
------------------

- :example:`protocols/esp_http_client` は、ESP HTTP クライアントを使って HTTP/S リクエストを送る方法を示します。
- :example:`protocols/esp_http_client_mutual_auth` は、ESP HTTP クライアントで相互 TLS 認証を設定する方法を示します。


基本的な HTTP リクエスト
------------------------

実装の詳細は、アプリケーション例の関数 ``http_rest_with_url`` と ``http_rest_with_hostname_path`` を参照してください。


持続的接続
----------

持続的接続とは、HTTP クライアントが同じ接続を、複数回のやり取りに再利用できることを指します。サーバーが ``Connection: close`` ヘッダーで接続の切断を要求しなければ、接続は閉じられず、開いたまま以降のリクエストに使われます。

ESP HTTP クライアントで持続的接続を十分に活かすには、同じハンドルのインスタンスで、できるだけ多くのリクエストを送ってください。アプリケーション例の関数 ``http_rest_with_url`` と ``http_rest_with_hostname_path`` を参照してください。この例では、接続を作ったあと、閉じるまでのあいだに ``GET``、``POST``、``PUT`` などの複数のリクエストを送っています。

TLS でセキュアエレメント（ATECC608）を使う
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

セキュアエレメント（ATECC608）は、PSA Crypto の opaque ドライバーインターフェースを通じて、HTTP クライアント接続の下位にある TLS 接続に使えます。PSA 鍵の設定については、:doc:`ESP-TLS のドキュメント </api-reference/protocols/esp_tls>` の **ATECC608A（セキュアエレメント）と ESP-TLS** の節を参照してください。そのあと、:cpp:type:`esp_http_client_config_t` の ``client_key`` フィールドで、HTTP クライアントがセキュアエレメントを使うように設定します。

.. code-block:: c

    esp_key_config_t key_config = {
        .source = ESP_KEY_SOURCE_PSA,
        .psa.key_id = psa_key_id,  /* obtained via psa_import_key() */
    };

    esp_http_client_config_t cfg = {
        /* other configuration options */
        .client_key = &key_config,
    };

.. only:: SOC_ECDSA_SUPPORTED

    TLS で ECDSA デジタル署名ペリフェラル（ECDSA_DS）を使う
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ECDSA デジタル署名ペリフェラル（ECDSA_DS）は、HTTP クライアント接続の下位にある TLS 接続に使えます。詳細は、:doc:`ESP-TLS のドキュメント </api-reference/protocols/esp_tls>` の **ECDSA デジタル署名ペリフェラル（ECDSA_DS）と ESP-TLS** の節を参照してください。HTTP クライアントは、次のように ECDSA_DS ペリフェラルを使うよう設定できます。

    .. code-block:: c

        esp_http_client_config_t cfg = {
            /* other configurations options */
            .use_ecdsa_peripheral = true,
            .ecdsa_key_efuse_blk = 4,    // Low eFuse block for ECDSA key
            .ecdsa_key_efuse_blk_high = 5,   // High eFuse block for ECDSA key (SECP384R1 only)
            .ecdsa_curve = ESP_TLS_ECDSA_CURVE_SECP384R1, // set this to ESP_TLS_ECDSA_CURVE_SECP256R1 for SECP256R1 curve
        };


HTTPS リクエスト
----------------

ESP HTTP クライアントは **mbedTLS** を使った SSL 接続に対応しています。``url`` の設定が ``https`` スキームで始まる場合、または ``transport_type`` が ``HTTP_TRANSPORT_OVER_SSL`` の場合です。HTTPS 対応は ``CONFIG_ESP_HTTP_CLIENT_ENABLE_HTTPS`` で設定できます（既定で有効です）。

.. note::

    HTTPS リクエストでサーバーの検証が必要な場合は、PEM 形式のルート証明書を追加で用意し、``esp_http_client_config_t`` 設定の ``cert_pem`` メンバーへ渡します。``esp_http_client_config_t`` 設定の ``crt_bundle_attach`` メンバーを使えば、``ESP x509 Certificate Bundle`` によるサーバー検証もできます。

上記の注意の実装については、アプリケーション例の関数 ``https_with_url`` と ``https_with_hostname_path`` を参照してください。


HTTP ストリーム
---------------

アプリケーションによっては、接続を開いたうえで、データのやり取りを自分で制御する必要があります（データストリーミング）。その場合、処理の流れは通常のリクエストとは異なります。流れの例は、次のとおりです。

    * :cpp:func:`esp_http_client_init`: HTTP クライアントのハンドルを作成します。
    * ``esp_http_client_set_*`` または ``esp_http_client_delete_*``: HTTP 接続のパラメータを変更します（任意です）。
    * :cpp:func:`esp_http_client_open`: ``write_len`` パラメータ（サーバーへ書き込むコンテンツ長）を指定して、HTTP 接続を開きます。読み取り専用の接続では ``write_len=0``、チャンク転送エンコーディングでは ``write_len=-1`` にします。
    * :cpp:func:`esp_http_client_write`: :cpp:func:`esp_http_client_open` の ``write_len`` を上限として、サーバーへデータを書き込みます。``write_len=0`` のときは、この関数を呼ぶ必要はありません。
    * :cpp:func:`esp_http_client_chunk_write_begin`: チャンク転送エンコーディング（``write_len=-1``）を使うとき、チャンクヘッダー（サイズの行）を送ってチャンクを開始します。
    * :cpp:func:`esp_http_client_chunk_write_end`: チャンク転送エンコーディングを使うとき、チャンクのトレーラーを送ってチャンクを終了します。
    * :cpp:func:`esp_http_client_fetch_headers`: リクエストヘッダーと、サーバー向けのデータ（ある場合）を送ったあと、HTTP サーバーのレスポンスヘッダーを読み取ります。サーバーが返した ``content-length`` を返します。続けて :cpp:func:`esp_http_client_get_status_code` を呼ぶと、接続の HTTP ステータスを取得できます。
    * :cpp:func:`esp_http_client_read`: HTTP ストリームを読み取ります。
    * :cpp:func:`esp_http_client_close`: 接続を閉じます。
    * :cpp:func:`esp_http_client_cleanup`: 割り当てたリソースを解放します。

実装の詳細は、アプリケーション例の関数 ``http_perform_as_stream_reader`` を参照してください。


HTTP 認証
---------

ESP HTTP クライアントは、**Basic** 認証と **Digest** 認証の両方に対応しています。
    * ユーザー名とパスワードは、``url`` に入れるか、``esp_http_client_config_t`` 設定の ``username`` メンバーと ``password`` メンバーで指定できます。``auth_type = HTTP_AUTH_TYPE_BASIC`` の場合、HTTP クライアントは perform を 1 回実行するだけで、認証を通過します。
    * ``auth_type = HTTP_AUTH_TYPE_NONE`` でも、設定に ``username`` と ``password`` がある場合、HTTP クライアントは perform を 2 回実行します。最初の接続の試行で、サーバーから ``401 Unauthorized`` ヘッダーを受け取ります。この情報に基づいて認証方式を選び、2 回目の処理で認証を実行します。
    * 実装の詳細は、アプリケーション例の関数を参照してください。Basic 認証は ``http_auth_basic`` と ``http_auth_basic_redirect``、Digest 認証は ``http_auth_digest`` です。
    * 現在、Digest 認証が対応しているアルゴリズムは、MD5 と SHA-256 だけです。


認証の設定例
^^^^^^^^^^^^

    * URI で認証する

        .. highlight:: c

        ::

            esp_http_client_config_t config = {
                .url = "http://user:passwd@httpbin.org/basic-auth/user/passwd",
                .auth_type = HTTP_AUTH_TYPE_BASIC,
            };


    * ユーザー名とパスワードを指定して認証する

        .. highlight:: c

        ::

            esp_http_client_config_t config = {
                .url = "http://httpbin.org/basic-auth/user/passwd",
                .username = "user",
                .password = "passwd",
                .auth_type = HTTP_AUTH_TYPE_BASIC,
            };

レスポンスヘッダーの保存と取得
------------------------------

ESP HTTP クライアントは、サーバーからの HTTP レスポンスヘッダーを保存し、あとから取り出せます。コンテンツタイプ、キャッシュ制御の指示、サーバー独自のヘッダーなど、レスポンスの情報をアプリケーションが必要とするときに有用です。

設定
^^^^

レスポンスヘッダーの保存を有効にするには、次の Kconfig オプションを設定します。

    * ``CONFIG_ESP_HTTP_CLIENT_SAVE_RESPONSE_HEADERS``: レスポンスヘッダーの保存を有効にします（メモリを節約するため、既定では無効です）。
    * ``CONFIG_ESP_HTTP_CLIENT_MAX_SAVED_RESPONSE_HEADERS``: 保存するレスポンスヘッダーの最大数です（既定値は 10 です）。
    * ``CONFIG_ESP_HTTP_CLIENT_MAX_RESPONSE_HEADER_SIZE``: ヘッダーのキーと値の、それぞれについてバイト単位の最大サイズです（既定値は、それぞれ 128 バイトです）。

使い方
^^^^^^

有効にしたあと、HTTP リクエストを実行し、:cpp:func:`esp_http_client_get_response_header` でレスポンスヘッダーを取得できます。この関数は、指定したキーに対応するヘッダーの値を返します。

例:

.. code-block:: c

    #if CONFIG_ESP_HTTP_CLIENT_SAVE_RESPONSE_HEADERS
    esp_http_client_handle_t client = esp_http_client_init(&config);
    esp_err_t err = esp_http_client_perform(client);

    if (err == ESP_OK) {
        char *content_type = NULL;
        err = esp_http_client_get_response_header(client, "Content-Type", &content_type);
        if (err == ESP_OK && content_type != NULL) {
            ESP_LOGI(TAG, "Content-Type: %s", content_type);
        } else if (err == ESP_ERR_NOT_FOUND) {
            ESP_LOGW(TAG, "Content-Type header not found");
        }

        char *date = NULL;
        err = esp_http_client_get_response_header(client, "Date", &date);
        if (err == ESP_OK && date != NULL) {
            ESP_LOGI(TAG, "Date: %s", date);
        }
    }

    esp_http_client_cleanup(client);
    #endif

重要な制限
^^^^^^^^^^

レスポンスヘッダーを取得するときは、次の制限に注意してください。

    * **保存できるヘッダー数の上限**: 保存されるのは、先頭から ``CONFIG_ESP_HTTP_CLIENT_MAX_SAVED_RESPONSE_HEADERS`` 個のヘッダーだけです。上限を超えたヘッダーは破棄され、警告ログが出ます。
    * **サイズの制約**: キーまたは値のいずれかが ``CONFIG_ESP_HTTP_CLIENT_MAX_RESPONSE_HEADER_SIZE`` バイトを超えるヘッダーは破棄され、実際のサイズを示す警告ログが出ます。
    * **複数の値を持つヘッダー**: レスポンスの中に複数回現れるヘッダー（たとえば ``Set-Cookie``）では、最後の値だけが残ります。
    * **大文字と小文字の区別**: ヘッダーの検索では、大文字と小文字を区別しません。保存するときは、元の大文字と小文字を維持します。
    * **メモリ使用量の増加**: この機能を有効にすると、メモリ使用量が増えます。おおよその使用量は、クライアントのインスタンスごとに ``(CONFIG_ESP_HTTP_CLIENT_MAX_SAVED_RESPONSE_HEADERS * CONFIG_ESP_HTTP_CLIENT_MAX_RESPONSE_HEADER_SIZE * 2)`` バイトです。
    * **ヘッダーの有効期間**: 同じクライアントハンドルで :cpp:func:`esp_http_client_perform` または :cpp:func:`esp_http_client_prepare` により新しいリクエストを始めると、レスポンスヘッダーは消去されます。

.. note::

    返されたヘッダー値のポインタは、HTTP クライアントが内部で管理します。アプリケーションで解放しないでください。ポインタは、クライアントハンドルをクリーンアップするか、新しいリクエストを開始するまで有効です。

イベント処理
------------

ESP HTTP クライアントは、発生したイベントに対応するイベントハンドラーを呼び出して、イベントを処理できます。:cpp:enum:`esp_http_client_event_id_t` には、ESP HTTP クライアントで HTTP リクエストを実行しているあいだに起こり得るイベントが、すべて含まれています。

イベント処理を有効にするには、:cpp:member:`esp_http_client_config_t::event_handler` メンバーにコールバック関数を設定します。

クライアントを初期化したあとでも、:cpp:func:`esp_http_client_set_event_handler` 関数でコールバック関数を設定できます。

ESP HTTP クライアントの診断情報
-------------------------------

診断情報は、問題の状況を把握するのに役立ちます。ESP HTTP クライアントでは、:doc:`イベントループライブラリ <../system/esp_event>` にイベントハンドラーを登録すると、診断情報を収集できます。この機能は、診断情報を収集する `ESP Insights <https://github.com/espressif/esp-insights>`_ フレームワークを念頭に追加されました。ただし、診断が目的であれば、ESP Insights フレームワークに依存せず、この機能だけを使うこともできます。イベントハンドラーは、:cpp:func:`esp_event_handler_register` 関数でイベントループへ登録できます。

イベントループにおいて、HTTP クライアントの各イベントで期待されるデータ型は、次のとおりです。

    - HTTP_EVENT_ERROR              : ``esp_http_client_handle_t``
    - HTTP_EVENT_ON_CONNECTED       : ``esp_http_client_handle_t``
    - HTTP_EVENT_HEADERS_SENT       : ``esp_http_client_handle_t``
    - HTTP_EVENT_ON_HEADER          : ``esp_http_client_handle_t``
    - HTTP_EVENT_ON_HEADERS_COMPLETE: ``esp_http_client_handle_t``
    - HTTP_EVENT_ON_STATUS_CODE     : ``esp_http_client_handle_t``
    - HTTP_EVENT_ON_DATA            : ``esp_http_client_on_data_t``
    - HTTP_EVENT_ON_FINISH          : ``esp_http_client_handle_t``
    - HTTP_EVENT_DISCONNECTED       : ``esp_http_client_handle_t``
    - HTTP_EVENT_REDIRECT           : ``esp_http_client_redirect_event_data_t``

イベントデータとともに渡される :cpp:type:`esp_http_client_handle_t` は、:cpp:enumerator:`HTTP_EVENT_DISCONNECTED <esp_http_client_event_id_t::HTTP_EVENT_DISCONNECTED>` を受け取るまで有効です。このハンドルは、主に異なるクライアント接続を区別するために渡されます。クライアント接続の状態によって変わることがあるため、それ以外の目的には使わないでください。

:cpp:enumerator:`HTTP_EVENT_ERROR <esp_http_client_event_id_t::HTTP_EVENT_ERROR>` では、コールバックのハンドラーが失敗の原因を調べます。失敗した呼び出しが返す ``esp_err_t`` は、ハンドラーが受け取るイベントの :cpp:member:`esp_http_client_event_t::error` にあります。イベントループのペイロードは、クライアントハンドルのままです。TLS の詳細を含む、トランスポート自身が記録した失敗は、:cpp:func:`esp_http_client_get_and_clear_last_tls_error` から取得できます。

TLS プロトコルのバージョン
--------------------------

下位の TLS 接続で使う TLS プロトコルのバージョンは、:cpp:type:`esp_http_client_config_t` で設定できます。詳細は、:doc:`/api-reference/protocols/esp_tls` の **TLS プロトコルのバージョン** の節を参照してください。

HTTP クライアントの TLS プロトコルのバージョンは、次のように設定できます。

.. code-block:: c

    #include "esp_http_client.h"
    esp_http_client_config_t config = {
        .tls_version = ESP_HTTP_CLIENT_TLS_VER_TLS_1_2,
    };

TLS の暗号スイートと対応グループ
--------------------------------

下位の TLS 接続の暗号スイートと対応グループは、:cpp:type:`esp_http_client_config_t` で設定できます。どちらのリストも、このクライアントだけに適用されます。詳細は、:doc:`/api-reference/protocols/esp_tls` の **TLS の暗号スイート** の節と、**TLS の対応グループ** の節を参照してください。

クライアントは、各配列へのポインタを保持します。配列そのものはコピーしません。各配列は 0 で終わり、:cpp:func:`esp_http_client_cleanup` が呼ばれるまで有効なままにしておく必要があります。

.. code-block:: c

    #include "esp_http_client.h"
    static const int ciphersuites_list[] = {MBEDTLS_TLS_ECDHE_RSA_WITH_AES_128_GCM_SHA256, 0};
    static const uint16_t groups_list[] = {MBEDTLS_SSL_IANA_TLS_GROUP_X25519, MBEDTLS_SSL_IANA_TLS_GROUP_SECP256R1, 0};
    esp_http_client_config_t config = {
        .ciphersuites_list = ciphersuites_list,
        .groups_list = groups_list,
    };

:cpp:func:`esp_tls_get_ciphersuites_list` と :cpp:func:`esp_tls_get_supported_groups_list` を呼ぶと、TLS スタックが対応しているリストを取得できます。指定したリストと突き合わせて確認してください。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/protocols/esp_http_client.html>`_
