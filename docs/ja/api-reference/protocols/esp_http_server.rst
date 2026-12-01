HTTP サーバー
=============

:link_to_translation:`en:[English]`

概要
----

HTTP サーバーコンポーネントは、{IDF_TARGET_NAME} 上で軽量な Web サーバーを実行する機能を提供します。HTTP サーバーが公開する API を使う手順は、次のとおりです。

    * :cpp:func:`httpd_start`: HTTP サーバーのインスタンスを作成し、指定した設定に応じてメモリとリソースを割り当て、サーバーインスタンスへのハンドルを出力します。サーバーは、HTTP トラフィック用の待ち受けソケット（TCP）と、制御信号用の制御ソケット（UDP）の両方を持ちます。サーバータスクのループでは、これらをラウンドロビンで選択します。タスクの優先度とスタックサイズは、``httpd_config_t`` 構造体を ``httpd_start()`` へ渡すことで、サーバーインスタンスの作成時に設定できます。TCP トラフィックは HTTP リクエストとして解析され、要求された URI に応じて、ユーザーが登録したハンドラーが呼ばれます。ハンドラーは、HTTP レスポンスのパケットを返す想定です。
    * :cpp:func:`httpd_stop`: 指定したハンドルのサーバーを停止し、関連するメモリとリソースを解放します。これはブロッキング関数です。まずサーバータスクへ停止を通知し、そのあとタスクの終了を待ちます。停止のあいだ、タスクは開いている接続をすべて閉じ、登録された URI ハンドラーを削除し、セッションのコンテキストデータをすべて空に戻します。
    * :cpp:func:`httpd_register_uri_handler`: URI ハンドラーは、``httpd_uri_t`` 型の構造体オブジェクトを渡して登録します。メンバーには、``uri`` の名前、``method`` の種類（たとえば ``HTTP_GET/HTTP_POST/HTTP_PUT/HTTP_QUERY`` など）、``esp_err_t *handler (httpd_req_t *req)`` 型の関数ポインタ、ユーザーコンテキストデータへの ``user_ctx`` ポインタがあります。RFC 10008 の ``HTTP_QUERY`` は安全で冪等であり、リクエストボディを持てます。``.method = HTTP_QUERY`` として登録してください。

.. note::

    HTTP サーバーの API は、スレッドセーフではありません。スレッドセーフが必要な場合、複数のタスクのあいだで適切に同期を取るのは、アプリケーション層の責任です。

アプリケーション例
------------------

- :example:`protocols/http_server/simple` は、任意のコンテンツ長の扱い、リクエストヘッダーと URL クエリパラメータの読み取り、レスポンスヘッダーの設定を示します。

- :example:`protocols/http_server/advanced_tests` は、高度なテストに HTTP サーバーを使う方法を示します。

インターフェースのバインド
--------------------------

既定では、サーバーは利用できるすべてのインターフェース（``INADDR_ANY``）で待ち受けます。これは、``httpd_config_t.if_name`` が ``NULL`` のときの動作です。

HTTP サーバーを特定のネットワークインターフェースへバインドするには、``ifr_name`` を設定した ``struct ifreq`` を指すように、``httpd_config_t.if_name`` を設定します。たとえば、プラットフォームに応じて ``"eth0"``、``"en0"``、``"lo"`` です。

.. code-block:: c

    #include <net/if.h>

    httpd_handle_t server = NULL;
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();

    struct ifreq ifr = {0};
    strncpy(ifr.ifr_name, "eth0", sizeof(ifr.ifr_name) - 1);
    ifr.ifr_name[sizeof(ifr.ifr_name) - 1] = '\0';

    config.if_name = &ifr;
    config.server_port = 80;

    ESP_ERROR_CHECK(httpd_start(&server, &config));

注意:

- ``if_name`` が使われるのは、``httpd_start()`` の実行中だけです。``ifreq`` オブジェクトは、その呼び出しのあいだ有効であれば十分です。

持続的接続
----------

HTTP サーバーは持続的接続に対応しており、同じ接続（セッション）を複数回の転送に再利用できます。そのあいだ、セッション固有のコンテキストデータは維持されます。コンテキストデータをハンドラーが動的に割り当てる場合は、接続またはセッションを閉じるときにそのデータを解放する、カスタム関数を指定する必要があります。

持続的接続の例
^^^^^^^^^^^^^^

.. code-block:: c

    /* Custom function to free context */
    void free_ctx_func(void *ctx)
    {
        /* Could be something other than free */
        free(ctx);
    }

    esp_err_t adder_post_handler(httpd_req_t *req)
    {
        /* Create session's context if not already available */
        if (! req->sess_ctx) {
            req->sess_ctx = malloc(sizeof(ANY_DATA_TYPE));  /*!< Pointer to context data */
            req->free_ctx = free_ctx_func;                  /*!< Function to free context data */
        }

        /* Access context data */
        ANY_DATA_TYPE *ctx_data = (ANY_DATA_TYPE *)req->sess_ctx;

        /* Respond */
        ...............
        ...............
        ...............

        return ESP_OK;
    }


:example:`protocols/http_server/persistent_sockets` の例を確認してください。この例は、持続的ソケットを使った HTTP サーバーの準備と使い方を示します。クライアントごとに、独立したセッションまたはコンテキストを持てます。


WebSocket サーバー
------------------

HTTP サーバーコンポーネントは、WebSocket に対応しています。WebSocket 機能は、menuconfig の ``CONFIG_HTTPD_WS_SUPPORT`` オプションで有効にできます。

:example:`protocols/http_server/ws_echo_server` は、HTTP サーバーを使って WebSocket のエコーサーバーを作る方法を示します。ローカルネットワーク上で起動し、やり取りには WebSocket クライアントが必要です。受け取った WebSocket フレームを、そのまま返します。


WebSocket のハンドシェイク前コールバック
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

HTTP サーバーコンポーネントは、WebSocket のエンドポイント向けに、ハンドシェイク前のコールバックを提供します。このコールバックは、WebSocket のハンドシェイクを処理する前に呼ばれます。この時点では接続はまだ HTTP 接続であり、WebSocket へはアップグレードされていません。

ハンドシェイク前のコールバックは、認証、認可、その他の確認に使えます。コールバックが :c:macro:`ESP_OK` を返すと、WebSocket のハンドシェイクは続行します。それ以外の値を返すと、ハンドシェイクは中止され、接続は閉じられます。

WebSocket のハンドシェイク前コールバックを使うには、プロジェクトの設定で ``CONFIG_HTTPD_WS_PRE_HANDSHAKE_CB_SUPPORT`` を有効にする必要があります。

WebSocket のハンドシェイク後コールバック
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ハンドシェイク前のコールバックと同様に、HTTP サーバーコンポーネントは、WebSocket のエンドポイント向けにハンドシェイク後のコールバックも提供します。このコールバックは、WebSocket のハンドシェイクを処理したあとに呼ばれます。

この時点で接続は WebSocket へアップグレードされており、サーバーは WebSocket のハンドシェイク応答を返しています。ハンドシェイク後のコールバックは、ログの記録、最初のメッセージの送信、その他の準備に使えます。

WebSocket のハンドシェイク後コールバックを使うには、プロジェクトの設定で ``CONFIG_HTTPD_WS_POST_HANDSHAKE_CB_SUPPORT`` を有効にする必要があります。

.. code-block:: c

    static esp_err_t ws_auth_handler(httpd_req_t *req)
    {
        // Your authentication logic here
        // return ESP_OK to allow the handshake, or another value to reject.
        return ESP_OK;
    }

    // Registering a WebSocket URI handler with pre-handshake authentication
    static const httpd_uri_t ws = {
        .uri        = "/ws",
        .method     = HTTP_GET,
        .handler    = handler,           // Your WebSocket data handler
        .user_ctx   = NULL,
        .is_websocket = true,
        .ws_pre_handshake_cb = ws_auth_handler // Set the pre-handshake callback
    };

    // Register the handler after starting the server:
    httpd_register_uri_handler(server, &ws);


WebSocket メッセージの分割
^^^^^^^^^^^^^^^^^^^^^^^^^^

サーバーは、`RFC 6455 の 5.4 節 <https://tools.ietf.org/html/rfc6455#section-5.4>`_ が定義する、分割された WebSocket メッセージには対応していません。フラグメントを受け取ったり送ったりする必要があるアプリケーションは、次の規則を自分で適用する必要があります。

受信時、サーバーは各フレームを個別にハンドラーへ渡します。1 つのメッセージのフラグメントを結合することはありません。3 つのフラグメントに分かれた TEXT メッセージを受け取ったハンドラーには、3 つの別々のフレームが見えます。フラグメントかどうかは、:cpp:type:`httpd_ws_frame_t` の ``final`` フィールドと ``fragmented`` フィールドで判定し、ペイロードの結合はアプリケーションで行います。

サーバーは、フラグメントの順序を検証しません。どのメッセージの続きでもない CONTINUE フレームも受け入れます。分割されたメッセージがまだ終わっていないあいだに届く、新しい TEXT フレームや BINARY フレームも受け入れます。RFC 6455 は、どちらの場合もステータスコード 1002 で接続を閉じることを要求しています。

``CONFIG_HTTPD_WS_STRICTER_RFC6455`` が検証するのは、分割されていない完全な TEXT フレームの UTF-8 だけです。フラグメントに分かれて届く TEXT メッセージは検証しません。そのようなメッセージについて `RFC 6455 の 8.1 節 <https://tools.ietf.org/html/rfc6455#section-8.1>`_ を満たすには、フラグメントを結合し、その結果に対して :cpp:func:`httpd_ws_validate_utf8` を呼んでください。

送信時、サーバーはメッセージを自動では分割しません。フラグメントを送るには ``fragmented`` オプションを設定し、最後のフラグメントには ``final`` オプションを付けます。


WebSocket の制御フレームハンドラー
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

既定では、サーバーは WebSocket の制御フレームへ自動で応答します。PING フレームには PONG を、CLOSE フレームには CLOSE を返します。アプリケーションは関与しません。

:cpp:type:`httpd_uri_t` の ``handle_ws_control_frames`` を true にすると、自動応答は無効になります。制御フレームはデータハンドラーへ渡されます。そのハンドラーは各フレームを受け取り、プロトコル上の応答を自分で送る必要があります。

``ws_control_handler`` コールバックを使うと、制御フレームをデータハンドラーの外へ出せます。``handle_ws_control_frames`` と一緒に設定してください。制御フレーム（PING、PONG、CLOSE）はこの専用ハンドラーへ渡り、データハンドラーが見るのはデータフレームだけになります。

サーバーは、ハンドラー向けにフレーム本体を受け取っているため、メモリの割り当てや :cpp:func:`httpd_ws_recv_frame` の呼び出しは不要です。サーバーは応答しません。プロトコル上の応答は、ハンドラーが担当します。PING には、ペイロードをそのまま返す PONG で応答します。CLOSE には CLOSE で応答します。PONG への応答は不要です。応答を送るには ``frame->type`` を書き換え、そのフレームを :cpp:func:`httpd_ws_send_frame` へ渡します。

フレームとそのペイロードの所有者は、サーバーです。どちらも、この呼び出しのあいだだけ有効です。ハンドラーは、これらを解放したり、呼び出しのあとまで保持したりしてはいけません。ペイロードのバッファが保持するのは制御フレームだけなので、ハンドラーは ``frame->len`` を、受信した長さより大きくしてはいけません。ハンドラーがエラーを返すと、サーバーは応答を送らず、接続を閉じます。

.. code-block:: c

    static esp_err_t ws_control_frame_handler(httpd_req_t *req, httpd_ws_frame_t *frame)
    {
        switch (frame->type) {
        case HTTPD_WS_TYPE_PING:
            frame->type = HTTPD_WS_TYPE_PONG;   // reuse the frame for the reply
            return httpd_ws_send_frame(req, frame);
        case HTTPD_WS_TYPE_CLOSE:
            frame->len = 0;                     // an empty CLOSE is a valid reply
            frame->payload = NULL;
            return httpd_ws_send_frame(req, frame);
        default:
            return ESP_OK;                      // a PONG needs no reply
        }
    }

    // Registering a WebSocket URI handler with a dedicated control-frame handler
    static const httpd_uri_t ws = {
        .uri        = "/ws",
        .method     = HTTP_GET,
        .handler    = handler,           // Your WebSocket data handler
        .user_ctx   = NULL,
        .is_websocket = true,
        .handle_ws_control_frames = true,
        .ws_control_handler = ws_control_frame_handler
    };


イベント処理
------------

ESP HTTP サーバーには複数のイベントがあり、そのイベントが起きたときに、:doc:`イベントループライブラリ <../system/esp_event>` からハンドラーを呼び出せます。ハンドラーは、:cpp:func:`esp_event_handler_register` で登録する必要があります。これにより、ESP HTTP サーバーのイベントを処理できます。

:cpp:enum:`esp_http_server_event_id_t` には、ESP HTTP サーバーで起こり得るイベントがすべて含まれています。

イベントループにおいて、ESP HTTP サーバーの各イベントで期待されるデータ型は、次のとおりです。

    - HTTP_SERVER_EVENT_ERROR           :   ``httpd_err_code_t``
    - HTTP_SERVER_EVENT_START           :   ``NULL``
    - HTTP_SERVER_EVENT_ON_CONNECTED    :   ``int``
    - HTTP_SERVER_EVENT_ON_HEADER       :   ``int``
    - HTTP_SERVER_EVENT_HEADERS_SENT    :   ``int``
    - HTTP_SERVER_EVENT_ON_DATA         :   ``esp_http_server_event_data``
    - HTTP_SERVER_EVENT_SENT_DATA       :   ``esp_http_server_event_data``
    - HTTP_SERVER_EVENT_DISCONNECTED    :   ``int``
    - HTTP_SERVER_EVENT_STOP            :   ``NULL``

ファイルの配信
--------------

:example:`protocols/http_server/file_serving` は、アップロードとダウンロードの両方に対応した、簡単な HTTP ファイルサーバーの作り方を示します。

キャプティブポータル
--------------------

:example:`protocols/http_server/captive_portal` は、キャプティブポータルを作る 2 つの方法を示します。閲覧の前にユーザーを認証ページへ誘導するもので、DNS クエリと HTTP リクエストのリダイレクトを使う方法と、DHCP offer のフィールドを使う新しい方法があります。

非同期ハンドラー
----------------

:example:`protocols/http_server/async_handlers` は、HTTP サーバーの中で、時間のかかるリクエストを同時に複数処理する方法を示します。非同期リクエスト、短いリクエスト、インデックスページに、それぞれ異なる URI を使います。

RESTful API
-----------

:example:`protocols/http_server/restful_server` は、RESTful API サーバーと Web サーバーの実装を示します。現代的なフロントエンド UI を備え、リソースを取得する API をいくつか定義し、mDNS でドメイン名を解決し、Web ページを SPI フラッシュへ配置します。

URI ハンドラー
--------------

HTTP サーバーでは、異なる HTTP リクエストを処理するために URI ハンドラーを登録できます。各 URI ハンドラーは、特定の URI と HTTP メソッド（GET、POST など）に関連付けられます。URI とメソッドが一致するリクエストを受け取ると、ハンドラー関数が呼ばれます。

ハンドラー関数は、:cpp:type:`esp_err_t` の値を返す必要があります。

.. code-block:: c

    esp_err_t my_uri_handler(httpd_req_t *req)
    {
        // Handle the request
        // ...

        // Return ESP_OK if the request was handled successfully
        return ESP_OK;

        // Return an error code to close the connection
        // return ESP_FAIL;
    }

    void register_uri_handlers(httpd_handle_t server)
    {
        httpd_uri_t my_uri = {
            .uri       = "/my_uri",
            .method    = HTTP_GET,
            .handler   = my_uri_handler,
            .user_ctx  = NULL
        };

        httpd_register_uri_handler(server, &my_uri);
    }

この例では、`my_uri_handler` 関数が `/my_uri` へのリクエストを処理します。ハンドラーが :c:macro:`ESP_OK` を返すと、接続は開いたままです。それ以外の値を返すと、接続は閉じられます。この動作により、アプリケーションは特定のイベントや条件に基づいて、接続を閉じられます。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/protocols/esp_http_server.html>`_
