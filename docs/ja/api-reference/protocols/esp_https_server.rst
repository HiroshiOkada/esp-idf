HTTPS サーバー
==============

:link_to_translation:`en:[English]`

概要
----

このコンポーネントは、:doc:`esp_http_server` の上に構築されています。HTTPS サーバーは、通常の HTTP サーバーのフック登録機能を利用し、SSL セッション用のコールバック関数を提供します。

:doc:`esp_http_server` のドキュメントは、この方法で作成するサーバーにもそのまま適用されます。

使用する API
------------

:doc:`esp_https_server` と併用してはいけない :doc:`esp_http_server` の API は次のとおりです。これらは、セキュアセッションの処理と内部状態の維持に内部で使われます。

* 「send」「receive」「pending」コールバックの登録関数 — セキュアソケットの処理

  * :cpp:func:`httpd_sess_set_send_override`
  * :cpp:func:`httpd_sess_set_recv_override`
  * :cpp:func:`httpd_sess_set_pending_override`

* 「トランスポートコンテキスト」— グローバルとセッションの両方

  * :cpp:func:`httpd_sess_get_transport_ctx` — セッションで使われている SSL を返します
  * :cpp:func:`httpd_sess_set_transport_ctx`
  * :cpp:func:`httpd_get_global_transport_ctx` — 共有 SSL コンテキストを返します
  * :cpp:member:`httpd_config::global_transport_ctx`
  * :cpp:member:`httpd_config::global_transport_ctx_free_fn`
  * :cpp:member:`httpd_config::open_fn` — セキュアソケットのセットアップに使われます

上記以外は、制限なく使用できます。

.. note:: HTTPS サーバーの API はスレッドセーフではありません。スレッドセーフが必要な場合、複数のタスク間で適切に同期を取るのは、アプリケーション層の責任です。

使い方
------

セキュアサーバーのセットアップ方法は、例 :example:`protocols/https_server` を参照してください。

基本的には、証明書を生成してファームウェアへ埋め込み、初期化構造体で証明書のアドレスと長さを正しく設定したうえで、その構造体を開始関数へ渡すだけです。

初期化構造体のフラグ、:cpp:member:`httpd_ssl_config::transport_mode` を変えると、SSL あり／なしでサーバーを起動できます。たとえばテスト時や、速度をセキュリティより優先する信頼できる環境で使えます。

性能
----

初回のセッション確立には約 2 秒かかることがあります。クロックが遅い場合やログ出力が多い場合は、さらに時間がかかることもあります。開いたセキュアソケット経由の後続リクエストははるかに速く（100 ms 未満まで）なります。

イベント処理
------------

ESP HTTPS サーバーにはさまざまなイベントがあり、特定のイベントが発生すると :doc:`../system/esp_event` のイベントループからハンドラーが呼び出されます。ハンドラーは :cpp:func:`esp_event_handler_register` で登録する必要があります。これにより、ESP HTTPS サーバーのイベント処理が行えます。

:cpp:enum:`esp_https_server_event_id_t` には、ESP HTTPS サーバーで起こり得るすべてのイベントが含まれます。

イベントループにおける ESP HTTPS サーバー各イベントの想定データ型:

    - HTTPS_SERVER_EVENT_ERROR          :   ``esp_https_server_last_error_t``
    - HTTPS_SERVER_EVENT_START          :   ``NULL``
    - HTTPS_SERVER_EVENT_ON_CONNECTED   :   ``NULL``
    - HTTPS_SERVER_EVENT_ON_DATA        :   ``int``
    - HTTPS_SERVER_EVENT_SENT_DATA      :   ``NULL``
    - HTTPS_SERVER_EVENT_DISCONNECTED   :   ``NULL``
    - HTTPS_SERVER_EVENT_STOP           :   ``NULL``

アプリケーション例
------------------

- :example:`protocols/https_server/simple` は、HTTPS サーバーを作成し、アクセスされると簡単な HTML ページを返す方法を示します。

- :example:`protocols/https_server/wss_server` は、複数クライアントの扱い、PING-PONG メカニズム、全クライアントへの非同期メッセージ送信をサポートする、簡単な WebSocket リクエストハンドラー付き SSL サーバーの作成方法を示します。

HTTPS サーバー証明書選択フック
------------------------------

ESP HTTPS サーバーコンポーネントは、サーバー証明書選択フックを設定するオプションを提供します。この機能により、サーバーハンドシェイク中に証明書選択コールバックを構成して使用できます。コールバックは、ALPN や SNI など、クライアントの ClientHello メッセージに含まれる TLS 拡張に基づき、クライアントへ提示する証明書を選ぶのに役立ちます。

この機能を有効にするには、ESP HTTPS サーバーの menuconfig で ``CONFIG_ESP_HTTPS_SERVER_CERT_SELECT_HOOK`` を有効にしてください。ESP-TLS のこのオプションは、ESP-TLS の TLS スタックとして MbedTLS を使う場合（既定の動作）にのみ利用できます。

有効にしたら、:cpp:type:`httpd_ssl_config_t` 構造体のメンバー :cpp:member:`httpd_ssl_config::cert_select_cb` で証明書選択コールバックを設定できます。

.. code-block:: c

  int cert_selection_callback(mbedtls_ssl_context *ssl)
    {
        /* Code that the callback should execute */
        return 0;
    }

    httpd_ssl_config_t cfg = {
        .cert_select_cb = cert_selection_callback,
    };


TLS の暗号スイートと対応グループ
--------------------------------

サーバーの暗号スイートと対応グループは、:cpp:type:`httpd_ssl_config_t` で設定できます。どちらのリストもこのサーバーインスタンスにのみ適用されます。詳細は、:doc:`/api-reference/protocols/esp_tls` の **TLS の暗号スイート** の節と **TLS の対応グループ** の節を参照してください。

サーバーは各配列へのポインタを保持し、配列そのものはコピーしません。各配列は 0 で終わり、サーバーの存続期間中有効なままにしてください。

.. code-block:: c

    static const int ciphersuites_list[] = {MBEDTLS_TLS_ECDHE_RSA_WITH_AES_128_GCM_SHA256, 0};
    static const uint16_t groups_list[] = {MBEDTLS_SSL_IANA_TLS_GROUP_X25519, MBEDTLS_SSL_IANA_TLS_GROUP_SECP256R1, 0};

    httpd_ssl_config_t cfg = HTTPD_SSL_CONFIG_DEFAULT();
    cfg.ciphersuites_list = ciphersuites_list;
    cfg.groups_list = groups_list;

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/protocols/esp_https_server.html>`_
