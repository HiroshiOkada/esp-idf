ICMP エコー
===========

:link_to_translation:`en:[English]`

概要
----

ICMP （Internet Control Message Protocol）は、診断や制御の目的、または IP 操作のエラーに応じて生成されるメッセージに使われます。一般的なネットワークユーティリティ ``ping`` は、タイプフィールドの値が 0 の ICMP パケット、いわゆる ``Echo Reply`` に基づいて実装されています。

ping セッションでは、送信元ホストがまず ICMP エコーリクエストパケットを送り、指定回数まで ICMP エコーリプライを待ちます。このようにして、メッセージの往復時間も測定します。有効な ICMP エコーリプライを受信すると、送信元ホストは IP リンク層に関する統計（パケット損失、経過時間など）を算出します。

IoT デバイスでは、リモートサーバーが生きているかどうかを確認する必要があることがよくあります。オフラインになったときは、ユーザーへ警告を示す必要があります。ping セッションを作成し、ICMP エコーパケットを定期的に送受信または解析することで実現できます。

この内部処理をユーザー向けに簡単にするため、ESP-IDF はいくつかの組み込み API を提供します。

新しい ping セッションの作成
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ping セッションを作成するには、まず ``esp_ping_config_t`` 設定構造体に、ターゲット IP アドレス、間隔などを指定します。必要に応じて、``esp_ping_callbacks_t`` 構造体でコールバック関数も登録できます。

新しい ping セッションの作成とコールバック登録の例:

.. code-block:: c

    static void test_on_ping_success(esp_ping_handle_t hdl, void *args)
    {
        // optionally, get callback arguments
        // const char* str = (const char*) args;
        // printf("%s\r\n", str); // "foo"
        uint8_t ttl;
        uint16_t seqno;
        uint32_t elapsed_time, recv_len;
        ip_addr_t target_addr;
        esp_ping_get_profile(hdl, ESP_PING_PROF_SEQNO, &seqno, sizeof(seqno));
        esp_ping_get_profile(hdl, ESP_PING_PROF_TTL, &ttl, sizeof(ttl));
        esp_ping_get_profile(hdl, ESP_PING_PROF_IPADDR, &target_addr, sizeof(target_addr));
        esp_ping_get_profile(hdl, ESP_PING_PROF_SIZE, &recv_len, sizeof(recv_len));
        esp_ping_get_profile(hdl, ESP_PING_PROF_TIMEGAP, &elapsed_time, sizeof(elapsed_time));
        printf("%d bytes from %s icmp_seq=%d ttl=%d time=%d ms\n",
               recv_len, inet_ntoa(target_addr.u_addr.ip4), seqno, ttl, elapsed_time);
    }

    static void test_on_ping_timeout(esp_ping_handle_t hdl, void *args)
    {
        uint16_t seqno;
        ip_addr_t target_addr;
        esp_ping_get_profile(hdl, ESP_PING_PROF_SEQNO, &seqno, sizeof(seqno));
        esp_ping_get_profile(hdl, ESP_PING_PROF_IPADDR, &target_addr, sizeof(target_addr));
        printf("From %s icmp_seq=%d timeout\n", inet_ntoa(target_addr.u_addr.ip4), seqno);
    }

    static void test_on_ping_end(esp_ping_handle_t hdl, void *args)
    {
        uint32_t transmitted;
        uint32_t received;
        uint32_t total_time_ms;

        esp_ping_get_profile(hdl, ESP_PING_PROF_REQUEST, &transmitted, sizeof(transmitted));
        esp_ping_get_profile(hdl, ESP_PING_PROF_REPLY, &received, sizeof(received));
        esp_ping_get_profile(hdl, ESP_PING_PROF_DURATION, &total_time_ms, sizeof(total_time_ms));
        printf("%d packets transmitted, %d received, time %dms\n", transmitted, received, total_time_ms);
    }

    void initialize_ping()
    {
        /* convert URL to IP address */
        ip_addr_t target_addr;
        struct addrinfo hint;
        struct addrinfo *res = NULL;
        memset(&hint, 0, sizeof(hint));
        memset(&target_addr, 0, sizeof(target_addr));
        getaddrinfo("www.espressif.com", NULL, &hint, &res);
        struct in_addr addr4 = ((struct sockaddr_in *) (res->ai_addr))->sin_addr;
        inet_addr_to_ip4addr(ip_2_ip4(&target_addr), &addr4);
        freeaddrinfo(res);

        esp_ping_config_t ping_config = ESP_PING_DEFAULT_CONFIG();
        ping_config.target_addr = target_addr;          // target IP address
        ping_config.count = ESP_PING_COUNT_INFINITE;    // ping in infinite mode, esp_ping_stop can stop it

        /* set callback functions */
        esp_ping_callbacks_t cbs;
        cbs.on_ping_success = test_on_ping_success;
        cbs.on_ping_timeout = test_on_ping_timeout;
        cbs.on_ping_end = test_on_ping_end;
        cbs.cb_args = "foo";  // arguments that feeds to all callback functions, can be NULL
        cbs.cb_args = eth_event_group;

        esp_ping_handle_t ping;
        esp_ping_new_session(&ping_config, &cbs, &ping);
    }

ping セッションの開始と停止
^^^^^^^^^^^^^^^^^^^^^^^^^^^

``esp_ping_new_session`` が返すハンドルで、ping セッションを開始および停止できます。作成直後に ping セッションが自動で開始されるわけではない点に注意してください。ping セッションを停止して再開した場合、ICMP パケットのシーケンス番号は再びゼロから数え直されます。

ping セッションの削除
^^^^^^^^^^^^^^^^^^^^^

ping セッションをこれ以上使わない場合は、``esp_ping_delete_session`` で削除できます。この関数を呼ぶときは、ping セッションが停止状態であること（あらかじめ ``esp_ping_stop`` を呼んだか、ping セッションがすべての処理を終えたか）を確認してください。

実行時統計の取得
^^^^^^^^^^^^^^^^

上記の例のように、コールバック関数内で ``esp_ping_get_profile`` を呼び、ping セッションのさまざまな実行時統計を取得できます。

アプリケーション例
------------------

- :example:`protocols/icmp_echo` は、ICMP エコーリクエストパケットを使い、IP ネットワーク上でリモートホストへ到達できるかを試す、簡単な ping コマンドラインユーティリティの実装方法を示します。

- :example:`protocols/icmp/pmtu_probe` は、ICMP エコーリクエストでパス MTU をプローブし、結果を :cpp:func:`esp_netif_set_mtu` を使ってアクティブなインターフェースへ適用する方法を示します。

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/protocols/icmp_echo.html>`_
