lwIP
====

:link_to_translation:`en:[English]`

ESP-IDF は、オープンソースの `lwIP lightweight TCP/IP stack`_ を使用します。ESP-IDF 版の lwIP（`esp-lwip`_）は、上流プロジェクトと比べて一部の変更および追加が加えられています。

.. _lwip-on-linux:

Linux 上で lwIP を実行する
--------------------------

ESP-IDF は、FreeRTOS POSIX/Linux シミュレーター（``linux`` プレビューターゲット）を使って、Linux ホスト上で実際の ``esp-lwip`` スタックをビルドし実行できます。アプリケーションのソケット呼び出しはホスト OS の TCP/IP スタックではなく lwIP を経由します。チップターゲット上と同じスタックに対して、ホスト上でネットワークコードを開発またはデバッグしたい場合に利用します。

これは、Linux 向けにもビルドされるがホストのネイティブソケットを使う例とは異なります。たとえば :example:`protocols/sockets/tcp_client` は ESP-NETIF をスタブ化し、Linux BSD ソケット API を呼び出します。これらのアプリはホストスタック上でアプリケーションロジックを検証しますが、lwIP は実行しません。

Linux 上で実際の lwIP を実行する手順は次のとおりです。

1. ターゲットを設定します。``idf.py --preview set-target linux``
2. Linux 向けに lwIP をリンクする例をビルドして実行します。たとえば :example:`protocols/sockets/udp_client` などです。

:example:`protocols/sockets/udp_client` では、``sdkconfig.defaults.linux`` が ``EXAMPLE_CONNECT_LWIP_TAPIF`` を無効にするため、``example_connect()`` は lwIP をホストネットワークに接続せず、トラフィックはループバックなど lwIP 内部インターフェース上に留まります。このオプションを有効にすると、lwIP をホストの TAP インターフェースに接続できます。オプションを有効にすると ``EXAMPLE_CONNECT_WAIT_FOR_IP`` は既定で有効になり、例は DHCP を待ちます。ホスト側の TAP 設定は、例の README および :idf_file:`examples/common_components/protocol_examples_tapif_io/README.md` に記載されています。

Linux ターゲットの一般的な情報については、`英語版のホストアプリ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/host-apps.html>`__ を参照してください。

サポートされている API
----------------------

ESP-IDF は、次の lwIP TCP/IP スタック機能をサポートしています。

- `BSD Sockets API`_
- `Netconn API`_ は有効ですが、ESP-IDF アプリケーション向けには公式にはサポートされていません

.. _lwip-dns-limitation:

適応された API
^^^^^^^^^^^^^^

    .. warning::

        `BSD Sockets API`_ 以外の lwIP API を使用する場合は、API がスレッドセーフであることを確認してください。指定した API 呼び出しがスレッドセーフかどうかを確認するには、設定オプション ``CONFIG_LWIP_CHECK_THREAD_SAFETY`` を有効にしてアプリケーションを実行します。これにより、lwIP は TCP/IP コア機能へのアクセスが正しいことをアサートします。適切な `lwIP FreeRTOS Task`_ から API にアクセスまたはロックされていない場合、実行は中止されます。一般的には、lwIP とやり取りするために :doc:`/api-reference/network/esp_netif` コンポーネントを使用することを推奨します。

ESP-IDF が間接的にサポートしている一般的な lwIP アプリ API は次のとおりです。

- 動的ホスト設定プロトコル（DHCP）サーバーおよびクライアントは、:doc:`/api-reference/network/esp_netif` 機能を経由して間接的にサポートされています。
- ドメインネームシステム（DNS）は lwIP でサポートされています。DHCP アドレス取得時に DNS サーバーを自動割り当てすることも、:doc:`/api-reference/network/esp_netif` API で手動設定することもできます。

  DNS over HTTPS については :example:`protocols/dns_over_https` を参照してください。

.. note::

    lwIP における DNS サーバー設定はグローバルであり、インターフェースごとではありません。異なる DNS サーバーを持つ複数のネットワークインターフェースを使用する場合は、別のインターフェースから DHCP リースを取得する際に、意図せず一方のインターフェースの DNS 設定が上書きされないよう注意してください。

- 簡易ネットワークタイムプロトコル（SNTP）は、:doc:`/api-reference/network/esp_netif` を経由するか、:component_file:`lwip/include/apps/esp_sntp.h` の関数を直接使ってサポートされています。これらは ``lwip/lwip/src/include/lwip/apps/sntp.h`` の関数へスレッドセーフな API も提供します。`システム時刻の SNTP 同期 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/system_time.html#system-time-sntp-sync>`__ も参照してください。実装の詳細は :example:`protocols/sntp` を参照してください。この例は、LwIP SNTP モジュールを使ってインターネットサーバーから時刻を取得し、同期方法と間隔を設定し、SNTP-over-DHCP モジュールで時刻を取得する方法を示します。
- ICMP Ping は、lwIP ping API の変種を使ってサポートされています。`ICMP Echo <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/protocols/icmp_echo.html>`__ を参照してください。
- ICMPv6 Ping は lwIP の ICMPv6 Echo API によってサポートされ、IPv6 ネットワーク接続をテストするために使われます。詳細は :example:`protocols/sockets/icmpv6_ping` を参照してください。この例は、ネットワークインターフェースを使って IPv6 アドレスを発見し、RAW ICMPv6 ソケットを作成し、宛先 IPv6 アドレスへ ICMPv6 Echo Request を送信し、ターゲットからの Echo Reply を待つ方法を示します。
- NetBIOS ルックアップは標準の lwIP API で利用できます。:example:`protocols/http_server/restful_server` には、NetBIOS を使って LAN 上のホストを検索するオプションがあります。
- mDNS は lwIP 既定の mDNS とは異なる実装を使用します。:doc:`/api-reference/protocols/mdns` を参照してください。ただし ``CONFIG_LWIP_DNS_SUPPORT_MDNS_QUERIES`` を有効にすると、lwIP は ``gethostbyname()`` などの標準 API と ``hostname.local`` 規約を使って mDNS ホストを検索できます。
- lwIP の PPP 実装は、ESP-IDF で PPPoS（シリアル上の PPP）インターフェースを作成するために使えます。:component_file:`esp_netif/include/esp_netif_defaults.h` で定義されている ``ESP_NETIF_DEFAULT_PPP()`` マクロを用いて PPP ネットワークインターフェースを作成・設定する方法は、:doc:`/api-reference/network/esp_netif` コンポーネントのドキュメントを参照してください。追加のランタイム設定は :component_file:`esp_netif/include/esp_netif_ppp.h` から提供されます。PPPoS インターフェースは通常、NBIoT/GSM/LTE モデムとの連携に使われます。よりアプリケーションレベルで扱いやすい API は、内部でこの PPP lwIP モジュールを使用する `esp_modem <https://components.espressif.com/component/espressif/esp_modem>`_ ライブラリでもサポートされています。

DHCP アドレス競合検出
---------------------

通常、DHCP サーバーは割り当てる前に選択した IPv4 アドレスがネットワーク上で一意であることを検証します。ただし ESP-IDF の DHCP サーバーを含む一部のサーバーは、運用を簡素化しアドレス割り当てを速めるため、既定では検証を行いません。

IP アドレスの競合や接続の問題を避けたい場合、ESP-IDF の DHCP クライアントは、バインド前に提供された IPv4 アドレスを検証する複数のオプションを提供します（``CONFIG_LWIP_DHCP_CHECKS_OFFERED_ADDRESS`` を参照）。

- **シンプル ARP チェック、既定のオプション** （``CONFIG_LWIP_DHCP_DOES_ARP_CHECK``）：ARP プローブを 2 回送信し、提供された IP に対する応答がインターフェース MAC とは異なる MAC から来た場合にのみオファーを拒否します。これは高速（約 1〜2 秒）であり、AP が ARP 応答でクライアント MAC をエコーするネットワークでの誤った競合を避けられます。**提供された IP の ARP 応答がインターフェース自身の MAC を示し、DHCP DECLINE がループする場合はこのオプションを使用してください。**
- **アドレス競合検出（ACD）** （``CONFIG_LWIP_DHCP_DOES_ACD_CHECK``）：RFC 5227 に沿った上流 lwIP ACD を使ってアドレスをプローブ／アナウンスします。一部のアクセスポイントは、提供された IP に対する ARP プローブへクライアント自身の MAC で応答します。上流の動作では、PROBING 中に送信元 IP が一致する応答は競合とみなされるため、このようなネットワークでは DHCP DECLINE が繰り返されることがあります。**RFC 5227 に完全準拠する必要があり、特定のアクセスポイントで起こり得る問題を理解している場合にのみこのオプションを使用してください。**
- **競合検出なし** （``CONFIG_LWIP_DHCP_DOES_NOT_CHECK_OFFERED_IP``）：追加チェックなしでアドレスをバインドします。**競合検出が不要な場合は、最大の互換性のためにこのオプションを使用してください。**

.. _BSD Sockets API:

BSD ソケット API
----------------

BSD ソケット API は、UNIX の Berkeley Standard Distribution に由来する一般的なクロスプラットフォーム TCP/IP ソケット API ですが、現在は POSIX 仕様の一部として標準化されています。BSD ソケットは POSIX ソケットまたは Berkeley ソケットと呼ばれることもあります。

ESP-IDF の実装では、lwIP は BSD ソケット API の一般的な用法をすべてサポートしています。ただし、すべての操作が完全にスレッドセーフというわけではなく、複数スレッドからの同時読み書きには追加の同期機構が必要な場合があります。詳細は :ref:`lwip-limitations` を参照してください。

参考資料
^^^^^^^^

BSD ソケットの参考資料は幅広く利用できます。例として次があります。

- `Single UNIX Specification - BSD Sockets page <https://pubs.opengroup.org/onlinepubs/007908799/xnsix.html>`_
- `Berkeley Sockets - Wikipedia page <https://en.wikipedia.org/wiki/Berkeley_sockets>`_

アプリケーション例
^^^^^^^^^^^^^^^^^^

ESP-IDF の複数の例が BSD ソケット API の使い方を示しています。

- :example:`protocols/sockets/non_blocking` は、IPv4 と IPv6 の両方をサポートする非ブロッキング TCP クライアントとサーバーの設定および実行方法を示します。

- :example:`protocols/sockets/tcp_server` は、クライアント接続要求を受け付けデータを受信する TCP サーバーの作成方法を示します。

- :example:`protocols/sockets/tcp_client` は、定義済み IP アドレスとポートを使ってサーバーに接続する TCP クライアントの作成方法を示します。``linux`` ターゲットでは、この例は lwIP ではなくホストのネイティブソケットを使用します（:ref:`lwip-on-linux` を参照）。

- :example:`protocols/sockets/tcp_transport_client` は、``tcp_transport`` コンポーネントで TCP クライアントを作成する方法を示します。SOCKS プロキシのオプションサポートも含みます。

- :example:`protocols/http_request` は、BSD ソケット API を使ったプレーン TCP ソケット上の最小 HTTP リクエストを示します。

- :example:`protocols/sockets/tcp_client_multi_net` は、Ethernet と Wi-Fi インターフェースを併用し、両方に同時接続し、各インターフェース用の TCP クライアントを作成して基本的な HTTP リクエストとレスポンスを送る方法を示します。

- :example:`protocols/sockets/udp_server` は、クライアント接続要求とデータを受信する UDP サーバーの作成方法を示します。

- :example:`protocols/sockets/udp_client` は、定義済み IP アドレスとポートでサーバーに接続する UDP クライアントの作成方法を示します。``linux`` ターゲットでは、この例は実際の lwIP スタックを実行します（ホストへはオプションで TAP 経由でブリッジ）。:ref:`lwip-on-linux` を参照してください。

- :example:`protocols/sockets/udp_multicast` は、BSD スタイルのソケットインターフェース経由で IPv4 および IPv6 UDP マルチキャスト機能を使う方法を示します。

`Ethernet ドライバー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_eth.html>`__ は、EMAC 接続インターフェース上でも同じ BSD ソケットおよび TCP/IP 経路を示します。次の参考アプリケーションを利用してください。

- :example:`ethernet/basic`：ドライバーの起動、``esp_netif``、DHCP、基本的な IP 接続。
- :example:`ethernet/iperf`：Ethernet 上の TCP/UDP スループット測定。
- :example:`ethernet/ptp`：Ethernet 上の IEEE 1588/PTP 時刻同期。

サポートされている関数
^^^^^^^^^^^^^^^^^^^^^^

次の BSD ソケット API 関数がサポートされています。詳細は ``lwip/lwip/src/include/lwip/sockets.h`` を参照してください。

- ``socket()``
- ``bind()``
- ``accept()``
- ``shutdown()``
- ``getpeername()``
- ``getsockopt()`` および ``setsockopt()``：`Socket Options`_ を参照
- ``close()``：`VFS <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/vfs.html>`__ 経由
- ``read()``、``readv()``、``write()``、``writev()``：`VFS <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/vfs.html>`__ 経由
- ``recv()``、``recvmsg()``、``recvfrom()``
- ``send()``、``sendmsg()``、``sendto()``
- ``select()``：`VFS <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/vfs.html>`__ 経由
- ``poll()``：ESP-IDF では ``poll()`` は内部で ``select()`` を呼び出して実装されているため、選択肢がある場合は ``select()`` を直接使うことを推奨します
- ``fcntl()``：`fcntl()`_ を参照

非標準関数：

- ``ioctl()``：`ioctl()`_ を参照

.. note::

  一部の lwIP アプリケーションサンプルコードは、標準の ``socket()`` の代わりに ``lwip_socket()`` など接頭辞付き BSD API を使います。どちらの形式も ESP-IDF で使用できますが、標準名の使用を推奨します。

.. _Socket Error Handling:

ソケットのエラー処理
^^^^^^^^^^^^^^^^^^^^

BSD ソケットのエラー処理は、堅牢なソケットアプリケーションにとって非常に重要です。通常、ソケットのエラー処理には次の側面があります。

- エラーの検出
- エラー理由コードの取得
- 理由コードに応じたエラー処理

lwIP では、ソケットエラーを扱う 2 つのシナリオがあります。

- ソケット API がエラーを返す。詳細は `Socket API Errors`_ を参照してください。
- ``select(int maxfdp1, fd_set *readset, fd_set *writeset, fd_set *exceptset, struct timeval *timeout)`` が例外記述子を持ち、ソケットにエラーがあることを示す。詳細は `select() Errors`_ を参照してください。

.. _Socket API Errors:

ソケット API のエラー
+++++++++++++++++++++

**エラー検出**

  - ソケット API の戻り値から、呼び出しが失敗したことを判断できます。

**エラー理由コードの取得**

  - ソケット API が失敗すると、戻り値に失敗理由は含まれません。アプリケーションは ``errno`` にアクセスしてエラー理由コードを取得できます。値が異なれば意味も異なります。詳細は `Socket Error Reason Code`_ を参照してください。

例：

.. code-block::

        int err;
        int sockfd;

        if (sockfd = socket(AF_INET,SOCK_STREAM,0) < 0) {
            // the error code is obtained from errno
            err = errno;
            return err;
        }

.. _select() Errors:

``select()`` のエラー
+++++++++++++++++++++

**エラー検出**

  - ``select()`` に例外記述子がある場合はソケットエラーです。

**エラー理由コードの取得**

  - ``select()`` がソケット失敗を示す場合、``errno`` ではエラー理由コードを取得できません。代わりに ``getsockopt()`` を呼び出して失敗理由コードを取得する必要があります。``select()`` に例外記述子がある場合、エラーコードは ``errno`` には渡されません。

.. note::

    ``getsockopt()`` 関数のプロトタイプは ``int getsockopt(int s, int level, int optname, void *optval, socklen_t *optlen)`` です。任意の種類・状態のソケットオプションの現在値を取得し、結果を ``optval`` に格納します。たとえばソケットのエラーコードを取得する場合は ``getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &err, &optlen)`` で取得できます。

例：

.. code-block::

        int err;

        if (select(sockfd + 1, NULL, NULL, &exfds, &tval) <= 0) {
            err = errno;
            return err;
        } else {
            if (FD_ISSET(sockfd, &exfds)) {
                // select() exception set using getsockopt()
                int optlen = sizeof(int);
                getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &err, &optlen);
                return err;
            }
        }

.. _Socket Error Reason Code:

ソケットのエラー理由コード
++++++++++++++++++++++++++

以下は一般的なエラーコードの一覧です。標準 POSIX/C エラーコードのより詳細な一覧は、`newlib errno.h <https://github.com/espressif/newlib-esp32/blob/master/newlib/libc/include/sys/errno.h>`_ およびプラットフォーム固有の拡張 :component_file:`esp_libc/platform_include/sys/errno.h` を参照してください。

.. list-table::
    :header-rows: 1
    :widths: 50 50
    :align: center

    * - Error code
      - Description
    * - ECONNREFUSED
      - 接続が拒否されました
    * - EADDRINUSE
      - アドレスは既に使用中です
    * - ECONNABORTED
      - ソフトウェアによる接続中断
    * - ENETUNREACH
      - ネットワークに到達できません
    * - ENETDOWN
      - ネットワークインターフェースが構成されていません
    * - ETIMEDOUT
      - 接続がタイムアウトしました
    * - EHOSTDOWN
      - ホストがダウンしています
    * - EHOSTUNREACH
      - ホストに到達できません
    * - EINPROGRESS
      - 接続は既に進行中です
    * - EALREADY
      - ソケットは既に接続されています
    * - EDESTADDRREQ
      - 宛先アドレスが必要です
    * - EPROTONOSUPPORT
      - 不明なプロトコルです

.. _Socket Options:

ソケットオプション
^^^^^^^^^^^^^^^^^^

``getsockopt()`` と ``setsockopt()`` 関数は、ソケットごとのオプションの取得と設定をそれぞれ行えます。

ESP-IDF の lwIP では、すべての標準ソケットオプションがサポートされているわけではありません。次のソケットオプションがサポートされています。

共通オプション
++++++++++++++

level 引数 ``SOL_SOCKET`` で使用します。

- ``SO_REUSEADDR``：``CONFIG_LWIP_SO_REUSE`` が有効な場合に利用可能。動作は ``CONFIG_LWIP_SO_REUSE_RXTOALL`` の設定でカスタマイズできます
- ``SO_KEEPALIVE``
- ``SO_BROADCAST``
- ``SO_ACCEPTCONN``
- ``SO_RCVBUF``：``CONFIG_LWIP_SO_RCVBUF`` が有効な場合に利用可能
- ``SO_SNDTIMEO`` / ``SO_RCVTIMEO``
- ``SO_ERROR``：``select()`` でのみ使用。`Socket Error Handling`_ を参照
- ``SO_TYPE``
- ``SO_NO_CHECK``：UDP ソケットのみ

IP オプション
+++++++++++++

level 引数 ``IPPROTO_IP`` で使用します。

- ``IP_TOS``
- ``IP_TTL``
- ``IP_PKTINFO``：``CONFIG_LWIP_NETBUF_RECVINFO`` が有効な場合に利用可能

マルチキャスト UDP ソケット向け：

- ``IP_MULTICAST_IF``
- ``IP_MULTICAST_LOOP``
- ``IP_MULTICAST_TTL``
- ``IP_ADD_MEMBERSHIP``
- ``IP_DROP_MEMBERSHIP``

TCP オプション
++++++++++++++

TCP ソケットのみ。level 引数 ``IPPROTO_TCP`` で使用します。

- ``TCP_NODELAY``

TCP キープアライブプローブ関連：

- ``TCP_KEEPALIVE``：int 値。TCP キープアライブ周期（ミリ秒）
- ``TCP_KEEPIDLE``：``TCP_KEEPALIVE`` と同様だが、値は秒
- ``TCP_KEEPINTVL``：int 値。キープアライブプローブの間隔（秒）
- ``TCP_KEEPCNT``：int 値。タイムアウトまでのキープアライブプローブ回数

IPv6 オプション
+++++++++++++++

IPv6 ソケットのみ。level 引数 ``IPPROTO_IPV6`` で使用します。

- ``IPV6_CHECKSUM``
- ``IPV6_V6ONLY``

マルチキャスト IPv6 UDP ソケット向け：

- ``IPV6_JOIN_GROUP`` / ``IPV6_ADD_MEMBERSHIP``
- ``IPV6_LEAVE_GROUP`` / ``IPV6_DROP_MEMBERSHIP``
- ``IPV6_MULTICAST_IF``
- ``IPV6_MULTICAST_HOPS``
- ``IPV6_MULTICAST_LOOP``

``fcntl()``
^^^^^^^^^^^

``fcntl()`` 関数は、ファイル記述子に関連するオプションを操作する標準 API です。ESP-IDF では、`VFS <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/vfs.html>`__ 層でこの関数を実装しています。

ファイル記述子がソケットの場合、次の ``fcntl()`` 値のみサポートされます。

- ``O_NONBLOCK``：非ブロッキング I/O モードの設定または解除。``O_NDELAY`` もサポートされ、``O_NONBLOCK`` と同一です。
- ``O_RDONLY``、``O_WRONLY``、``O_RDWR``：読み書きモード用フラグ。これらは ``F_GETFL`` でのみ読み取れ、``F_SETFL`` では設定できません。TCP ソケットは、接続が一方または両端で閉じているか、まだ両端で開いているかによって異なるモードを返します。UDP ソケットは常に ``O_RDWR`` を返します。

``ioctl()``
^^^^^^^^^^^

``ioctl()`` 関数は、TCP/IP スタックの内部機能にアクセスする半標準的な方法を提供します。ESP-IDF では、`VFS <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/vfs.html>`__ 層でこの関数を実装しています。

ファイル記述子がソケットの場合、次の ``ioctl()`` 値のみサポートされます。

- ``FIONREAD``：ソケットのネットワークバッファに既に受信済みの保留データのバイト数を返します。
- ``FIONBIO`` は、``fcntl(fd, F_SETFL, O_NONBLOCK, ...)`` と同等の、ソケットの非ブロッキング I/O 状態を設定／解除する別手段です。

Netconn API
-----------

lwIP は BSD ソケット API に加えて、Netconn API と Raw API の 2 つの下位 API もサポートしています。

lwIP Raw API はシングルスレッドデバイス向けに設計されており、ESP-IDF ではサポートされていません。

Netconn API は lwIP 内部で BSD ソケット API を実装するために使われ、ESP-IDF アプリから直接呼び出すこともできます。この API は BSD ソケット API よりリソース使用量が少なく、特に内部 lwIP バッファへコピーせずにデータを送受信できます。

.. important::

  Espressif は ESP-IDF で Netconn API をテストしていません。そのためこの機能は **有効ですがサポートされていません**。一部の機能は BSD ソケット API から使った場合にのみ正しく動作する可能性があります。

Netconn API の詳細は、`lwip/lwip/src/include/lwip/api.h <http://www.nongnu.org/lwip/2_0_x/api_8h.html>`_ および `part of the **unofficial** lwIP Application Developers Manual <https://lwip.fandom.com/wiki/Netconn_API>`_ を参照してください。

.. _lwIP FreeRTOS Task:

lwIP FreeRTOS タスク
--------------------

lwIP は、他のタスクからのソケット API 要求を処理する専用の TCP/IP FreeRTOS タスクを作成します。

タスクおよび TCP/IP タスクへ送受信するために使うキュー（メールボックス）を変更できる設定項目が複数あります。

- ``CONFIG_LWIP_TCPIP_RECVMBOX_SIZE``
- ``CONFIG_LWIP_TCPIP_TASK_STACK_SIZE``
- ``CONFIG_LWIP_TCPIP_TASK_AFFINITY``

IPv6 サポート
-------------

IPv4 と IPv6 はデュアルスタック構成で両方サポートされ、既定で有効です。不要であれば IPv6 と IPv4 をそれぞれ個別に無効化できます。:ref:`lwip-ram-usage` を参照してください。

IPv6 サポートは **ステートレス自動構成** に限定されます。**ステートフル構成** は ESP-IDF でも上流 lwIP でもサポートされていません。

IPv6 アドレス構成は次のプロトコルまたはサービスで定義されます。

- **SLAAC** IPv6 Stateless Address Autoconfiguration（RFC-2462）
- **DHCPv6** Dynamic Host Configuration Protocol for IPv6（RFC-8415）

これら 2 種類のアドレス構成はいずれも既定では有効ではないため、デバイスはリンクローカルアドレスまたは静的に定義されたアドレスのみを使用します。

.. _lwip-ivp6-autoconfig:

ステートレス自動構成プロセス
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ルーターアドバタイズメントプロトコルを使ったアドレス自動構成を有効にするには、次を有効にしてください。

- ``CONFIG_LWIP_IPV6_AUTOCONFIG``

この設定オプションはすべてのネットワークインターフェースで IPv6 自動構成を有効にし、上流 lwIP の動作とは異なります。上流では、各 ``netif`` で ``netif->ip6_autoconfig_enabled=1`` を明示的に有効にする必要があります。

.. _lwip-ivp6-dhcp6:

DHCPv6
^^^^^^

lwIP の DHCPv6 は非常にシンプルで、ステートレス構成のみをサポートします。次を有効にすることで有効化できます。

- ``CONFIG_LWIP_IPV6_DHCP6``

DHCPv6 はステートレス構成でのみ動作するため、:ref:`lwip-ivp6-autoconfig` も ``CONFIG_LWIP_IPV6_AUTOCONFIG`` 経由で有効にする必要があります。

さらに、アプリケーションコードから DHCPv6 を明示的に有効にする必要があります。

.. code-block::

    dhcp6_enable_stateless(netif);

IPv6 自動構成における DNS サーバー
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

DNS サーバーを自動構成するには、特に IPv6 のみのネットワークでは次の 2 つのオプションがあります。

- 再帰 DNS（Recursive Domain Name System）：近隣探索プロトコル（NDP）に属し、:ref:`lwip-ivp6-autoconfig` を使用します。

  サーバー数は ``CONFIG_LWIP_IPV6_RDNSS_MAX_DNS_SERVERS`` で設定する必要があります。このオプションは既定で無効（0）です。

- DHCPv6 ステートレス構成は、:ref:`lwip-ivp6-dhcp6` を使って DNS サーバーを構成します。この構成は、IPv6 ルーターアドバタイズメントフラグ（RFC-5175）が次のように設定されていることを前提としています。

    - Managed Address Configuration Flag = 0
    - Other Configuration Flag = 1

ESP-lwIP のカスタム変更
-----------------------

追加機能
^^^^^^^^

上流 lwIP リリースには存在せず、追加されているコードは次のとおりです。

スレッドセーフなソケット
++++++++++++++++++++++++

作成したスレッドとは異なるスレッドから ``close()`` できます。``close()`` 呼び出しは、他のタスクがそのソケットで実行中の関数呼び出しがすべて戻るまでブロックします。

一方、``select()`` または ``poll()`` API で待機中のタスクを削除することはできません。内部構造が破損し、その後の lwIP のクラッシュを招く可能性があるため、これらの API が終了してからタスクを破棄する必要があります。これらの API はスタック上にグローバル参照のコールバックポインタを割り当てるため、スタックを巻き戻す前にタスクが破棄されると、lwIP が削除済みスタックへのポインタを保持し続ける可能性があります。

オンデマンドタイマー
++++++++++++++++++++

lwIP の IGMP と MLD6 の各機能は、特定時刻にタイムアウトイベントを発生させるためにタイマーを初期化します。

既定の lwIP 実装では、アクティブなタイムアウトイベントがなくてもこれらのタイマーは常に有効です。自動 Light-sleep モード使用時に CPU 使用率と消費電力が増加します。``ESP-lwIP`` の既定動作は各タイマーをオンデマンドで設定し、イベントが保留されているときのみ有効にすることです。

常時オンタイマーという既定 lwIP 動作に戻すには、``CONFIG_LWIP_TIMERS_ONDEMAND`` を無効にしてください。

lwIP タイマー API
+++++++++++++++++

Wi-Fi を使用していない場合、消費電力を下げるために API 経由で lwIP タイマーをオフにできます。

次の API 関数がサポートされています。詳細は ``lwip/lwip/src/include/lwip/timeouts.h`` を参照してください。

- ``sys_timeouts_init()``
- ``sys_timeouts_deinit()``

追加のソケットオプション
++++++++++++++++++++++++

- 一部の標準 IPv4 および IPv6 マルチキャストソケットオプションが実装されています。`Socket Options`_ を参照してください。

- ``IPV6_V6ONLY`` ソケットオプションで IPv6 のみの UDP および TCP ソケットを設定可能です。通常の lwIP は TCP のみです。

IP レイヤー機能
+++++++++++++++

- IPv4 ソースベースルーティングの実装が異なります

- IPv4 マップ済み IPv6 アドレスがサポートされています

NAPT とポートフォワーディング
+++++++++++++++++++++++++++++

IPv4 ネットワークアドレスポート変換（NAPT）とポートフォワーディングがサポートされています。ただし NAPT の有効化は単一インターフェースに限定されます。

- 2 つのインターフェース間でパケットを転送するために NAPT を使う場合、ターゲットネットワークに接続するインターフェースで有効にする必要があります。たとえば Wi-Fi インターフェース経由で Ethernet トラフィックにインターネットアクセスを与えるには、Ethernet インターフェースで NAPT を有効にする必要があります。
- NAPT の使用例は :example:`network/vlan_support` にあります。

既定の lwIP フック
++++++++++++++++++

ESP-IDF ポート層は既定のフックファイルを提供し、lwIP ビルドプロセスに含まれます。このファイルは :component_file:`lwip/port/include/lwip_default_hooks.h` にあり、lwIP スタックの既定 ESP-IDF 動作を実装する複数のフックを定義します。次のオプションでさらに変更できます。

- *None*：フックは宣言されません。
- *Default*：既定の IDF 実装が提供されます（多くの場合 ``weak`` として宣言され、上書き可能）。
- *Custom*：フック宣言のみ提供され、アプリケーションが実装する必要があります。

**DHCP 追加オプションフック**

ESP-IDF は、アプリケーションが追加 DHCP オプションを処理するフックを定義できるようにしています。ベンダーオプションの取得など、カスタム DHCP ベースの動作に有用です。この機能を有効にするには、``CONFIG_LWIP_HOOK_DHCP_EXTRA_OPTION`` を **Default** （``weak`` 実装が提供され、カスタム実装で置き換え可能）または **Custom** （フックを実装し lwip へのリンク依存を定義する必要あり）のいずれかに設定してください。

**使用例**

アプリケーションは、特定の DHCP オプション（例：キャプティブポータル URI）を処理するために次の関数を定義できます。

.. code-block::

    #include "esp_netif.h"
    #include "lwip/dhcp.h"

    void lwip_dhcp_on_extra_option(struct dhcp *dhcp, uint8_t state,
                                   uint8_t option, uint8_t len,
                                   struct pbuf* p, uint16_t offset)
    {
        if (option == ESP_NETIF_CAPTIVEPORTAL_URI) {
            char *uri = (char *)p->payload + offset;
            ESP_LOGI(TAG, "Captive Portal URI: %s", uri);
        }
    }

**その他の既定フック**

ESP-IDF は上書き可能な追加の lwIP フックを提供しています。次を含みます。

- TCP ISN フック （``CONFIG_LWIP_HOOK_TCP_ISN``）：TCP 初期シーケンス番号のカスタムランダム化を許可します（ESP-IDF 提供実装が既定。カスタム実装には *Custom*、lwIP 実装には *None*）。
- IPv6 ルートフック （``CONFIG_LWIP_HOOK_IP6_ROUTE``）：IPv6 パケットのカスタムルート選択を有効にします（既定ではフックなし。*Default* または *Custom* で上書き）。
- IPv6 ゲートウェイ取得フック （``CONFIG_LWIP_HOOK_ND6_GET_GW``）：カスタムゲートウェイ選択ロジックの定義を有効にします（既定ではフックなし。*Default* または *Custom* で上書き）。
- IPv6 送信元アドレス選択フック （``CONFIG_LWIP_HOOK_IP6_SELECT_SRC_ADDR``）：送信元アドレス選択のカスタマイズを許可します（既定ではフックなし。*Default* または *Custom* で上書き）。
- Netconn 外部解決フック （``CONFIG_LWIP_HOOK_NETCONN_EXTERNAL_RESOLVE``）：ネットワーク接続の DNS 解決ロジックの上書きを許可します（既定ではフックなし。*Default* または *Custom* で上書き）。
- DNS 外部解決フック （``CONFIG_LWIP_HOOK_DNS_EXTERNAL_RESOLVE``）：コールバック付きカスタム DNS 解決ロジックのフックを提供します（既定ではフックなし。外部コンポーネントがカスタムオプションを優先する場合あり。*Default* または *Custom* で上書き）。
- IPv6 パケット入力フック （``CONFIG_LWIP_HOOK_IP6_INPUT``）：受信 IPv6 パケットのフィルタリングまたは変更を提供します（ESP-IDF 提供 ``weak`` 実装が既定。*Custom* または強い定義で *Default* を上書き。IPv6 パケット入力フィルタリングを無効にするには *None*）。

各フックは menuconfig で既定、カスタム、実装なしから選択できます。

.. _lwip-custom-hooks:

カスタマイズした lwIP フック
++++++++++++++++++++++++++++

元の lwIP は ``LWIP_HOOK_FILENAME`` 経由でカスタムコンパイル時変更を実装することをサポートしています。このファイルは ESP-IDF ポート層で既に使用されていますが、ESP-IDF ユーザーはマクロ ``ESP_IDF_LWIP_HOOK_FILENAME`` で定義されるヘッダーファイル経由で任意のカスタム追加を含め実装できます。プロジェクトの ``main`` フォルダにある ``my_hook.h`` というカスタムフックファイルをビルドに追加する例は次のとおりです。

.. code-block:: cmake

   idf_component_get_property(lwip lwip COMPONENT_LIB)
   target_compile_options(${lwip} PRIVATE "-I${PROJECT_DIR}/main")
   target_compile_definitions(${lwip} PRIVATE "-DESP_IDF_LWIP_HOOK_FILENAME=\"my_hook.h\"")

IPv4/IPv6 出力フック
~~~~~~~~~~~~~~~~~~~~~

ESP-IDF の lwIP ポートは、上流の lwIP にはない ``LWIP_HOOK_IP4_OUTPUT`` と ``LWIP_HOOK_IP6_OUTPUT`` を追加します。IPv4 フックは ``ip4_output_if_src()`` から、IPv6 フックは ``ip6_output_if_src()`` から呼ばれます。呼び出しは、IP ヘッダーが置かれたあと、パケットがループバック、フラグメント、または netif ドライバへ渡される前です。典型的な用途は、送信方向のファイアウォールと接続追跡です。

フックは、``ESP_IDF_LWIP_HOOK_FILENAME`` で指定したアプリケーションのフックヘッダーに定義します。例は次のとおりです。

.. code-block:: c

   err_t my_ip4_output_hook(struct pbuf *p, const ip4_addr_t *src, const ip4_addr_t *dest,
                            u8_t ttl, u8_t tos, u8_t proto, struct netif *netif,
                            void *ip_options, u16_t optlen);
   #define LWIP_HOOK_IP4_OUTPUT my_ip4_output_hook

   err_t my_ip6_output_hook(struct pbuf *p, const ip6_addr_t *src, const ip6_addr_t *dest,
                            u8_t hl, u8_t tc, u8_t nexth, struct netif *netif);
   #define LWIP_HOOK_IP6_OUTPUT my_ip6_output_hook

パケットを許可するには ``ERR_OK`` を返し、破棄するにはそれ以外の ``err_t`` を返します。**フックの中で pbuf を解放しないでください** 。多くの lwIP の呼び出し元は、返されたエラーにかかわらず ``ip*_output_if*()`` のあとで必ず ``pbuf_free()`` を呼ぶため、フックの中で解放すると二重解放になることがあります。

これらのフックで送信パケットを記録し、必要なら破棄する TCP クライアントの全体は、:example:`protocols/sockets/lwip_filtered_host` の例を参照してください。

ESP-IDF ビルドシステムからのカスタム lwIP オプション
++++++++++++++++++++++++++++++++++++++++++++++++++++

最も一般的な lwIP オプションはコンポーネント設定メニューから構成できます。ただし、一部の定義はコマンドラインから注入する必要があります。次の例のように CMake 関数 ``target_compile_definitions()`` でマクロを定義できます。

.. code-block:: cmake

   idf_component_get_property(lwip lwip COMPONENT_LIB)
   target_compile_definitions(${lwip} PRIVATE "-DETHARP_SUPPORT_VLAN=1")

この方法は関数形式のマクロには使えない場合があります。すべてのコンパイラが定義を受け入れる保証はなく、GCC ではサポートされます。この制限に対処するには、``add_definitions()`` でプロジェクト全体にマクロを定義できます。例：``add_definitions("-DFALLBACK_DNS_SERVER_ADDRESS(addr)=\"IP_ADDR4((addr), 8,8,8,8)\"")``。

別の方法として、関数形式マクロを lwIP フックファイルとして事前インクルードされるヘッダーファイルに定義できます。:ref:`lwip-custom-hooks` を参照してください。

ネットワークインターフェースのコールバック
------------------------------------------

- Status Callback （``CONFIG_LWIP_NETIF_STATUS_CALLBACK``）：`netif_set_status_callback()` を有効にし、インターフェースの up/down および IPv4/IPv6 アドレス変更を通知します。
- Link Callback （``CONFIG_LWIP_NETIF_LINK_CALLBACK``）：`netif_set_link_callback()` を有効にし、物理リンクの up/down を通知します。コールバックは、ドライバーまたは仮想インターフェース内の `netif_set_link_up()` / `netif_set_link_down()` 呼び出しでトリガーされます。より豊富なイベント通知には `LWIP_NETIF_EXT_STATUS_CALLBACK` と併用できます。

.. _lwip-limitations:

制限事項
^^^^^^^^

ESP-IDF の lwIP は、特定のシナリオでスレッドセーフをサポートしますが、制限があります。同一ソケットに対して異なるスレッドから read、write、close を同時に実行することは可能です。ただし、同一ソケットに対して複数スレッドから同時に複数の read または複数の write を行うことはサポートされていません。同一ソケットで複数スレッドから同時読み書きが必要なアプリケーションは、ソケット操作のロックなど追加の同期機構を実装する必要があります。

ESP-IDF による lwIP 追加機能も、:ref:`lwip-dns-limitation` で説明しているグローバル DNS 制限の影響を受けます。アプリケーションコードからこの制限に対処するには、``FALLBACK_DNS_SERVER_ADDRESS()`` マクロですべてのインターフェースからアクセスできるグローバル DNS フォールバックサーバーを定義できます。あるいは、インターフェースごとの DNS サーバーを保持し、既定インターフェースが変わるたびに再構成する方法もあります。

``getaddrinfo()`` や ``gethostbyname()`` などのネットワークデータベース API が返す IP アドレス数は、マクロ ``DNS_MAX_HOST_IP`` によって制限されます。既定ではこのマクロの値は 1 です。

``getaddrinfo()`` の実装では正規名は利用できません。したがって、最初に返される ``addrinfo`` 構造体の ``ai_canonname`` フィールドは、常に ``nodename`` 引数または同じ内容の文字列を指します。

ESP-IDF 内 lwIP の ``getaddrinfo()`` システムコールは、``AF_UNSPEC`` 使用時にデュアルスタックモードで IPv4 アドレスのみを返す既定動作があるため制限があります。IPv6 のみのネットワークで問題になることがあります。対処として、``getaddrinfo()`` を 2 回連続で呼び出す回避策があります。1 回目は ``AF_INET`` で IPv4、2 回目は ``AF_INET6`` で IPv6 を問い合わせます。より堅牢な解決策として、``AF_UNSPEC`` 使用時に IPv4 と IPv6 の両方を扱うカスタム ``esp_getaddrinfo()`` 関数が lwIP ポート層に追加されています。IPv4 と IPv6 の両方が有効な場合に利用できる ``CONFIG_LWIP_USE_ESP_GETADDRINFO`` オプションは、``esp_getaddrinfo()`` と ``getaddrinfo()`` のどちらを使うかを制御します。既定では無効です。

UDP ソケットで ``send()`` または ``sendto()`` を繰り返し呼び出すと、最終的に ``errno`` が ``ENOMEM`` となって失敗することがあります。これは下位レイヤーのネットワークインターフェースドライバーのバッファサイズ制限によるものです。ドライバーの送信バッファがすべて満杯だと UDP 送信は失敗します。大量の UDP データグラムを送信し、送信側によるドロップを避けたいアプリケーションは、エラーコードの確認と短い遅延を伴う再送機構の実装を推奨します。

.. only:: esp32

    該当する場合、プロジェクト設定の Wi-Fi （``CONFIG_ESP_WIFI_TX_BUFFER``）または Ethernet （``CONFIG_ETH_DMA_TX_BUFFER_NUM``）の TX バッファ数を増やすことも有効です。

.. only:: not esp32 and SOC_WIFI_SUPPORTED

    プロジェクト設定の Wi-Fi （``CONFIG_ESP_WIFI_TX_BUFFER``）の TX バッファ数を増やすことも有効です。

.. _lwip-performance:

性能の最適化
------------

TCP/IP 性能は複雑な題であり、複数の目標に向けて最適化できます。ESP-IDF の既定設定は、スループット、レイテンシ、中程度のメモリ使用量のバランス向けに調整されています。

最大スループット
^^^^^^^^^^^^^^^^

Espressif は iperf テストアプリケーション https://iperf.fr/ で ESP-IDF の TCP/IP スループットをテストしています。実際のテストと最適化構成の使用については :ref:`improve-network-speed` を参照してください。参考となる iperf 例プロジェクトは :example:`wifi/iperf` および :example:`ethernet/iperf` です。

.. important::

  変更は少数ずつ適用し、特定のアプリケーション負荷で毎回性能を確認することを推奨します。

- システム上で多くのタスクが CPU 時間を競合する場合、lwIP タスクには設定可能な CPU アフィニティ （``CONFIG_LWIP_TCPIP_TASK_AFFINITY``）があり、固定優先度（18、``ESP_TASK_TCPIP_PRIO``）で実行されます。CPU 利用を最適化するには、競合タスクを異なるコアに割り当てるか、優先度を下げることを検討してください。組み込みタスク優先度の詳細は :ref:`built-in-task-priorities` を参照してください。

- ソケット引数のみで ``select()`` 関数を使う場合、``CONFIG_VFS_SUPPORT_SELECT`` を無効にすると ``select()`` 呼び出しが高速になります。

- 十分な空き IRAM がある場合、``CONFIG_LWIP_IRAM_OPTIMIZATION`` および ``CONFIG_LWIP_EXTRA_IRAM_OPTIMIZATION`` を選択すると TX/RX スループットが改善します。

.. only:: SOC_WIFI_SUPPORTED

    Wi-Fi ネットワークインターフェースを使用する場合は、`Wi-Fi のバッファ使用量 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-driver/wifi-performance-and-power-save.html#wifi-buffer-usage>`__ も参照してください。

最小レイテンシ
^^^^^^^^^^^^^^

バッファサイズの増加を除くと、スループットを上げる変更の多くは、lwIP 関数内の CPU 時間を減らすことでレイテンシも下げます。

- TCP ソケットでは、lwIP は Nagle アルゴリズムを無効にする標準の ``TCP_NODELAY`` フラグの設定をサポートしています。

.. _lwip-ram-usage:

最小 RAM 使用量
^^^^^^^^^^^^^^^

lwIP の RAM 使用量の大半はオンデマンドで、必要に応じてヒープから割り当てられます。したがって lwIP 設定を変えて RAM 使用量を減らしても、アイドル時の使用量は変わらない場合がありますが、ピーク時は変わることがあります。

- ``CONFIG_LWIP_MAX_SOCKETS`` を減らすと、システム内の最大ソケット数が減ります。また ``WAIT_CLOSE`` 状態の TCP ソケットが、新しいソケットを開く必要があるときにより早く閉じられ再利用され、ピーク RAM 使用量がさらに減ります。
- ``CONFIG_LWIP_TCPIP_RECVMBOX_SIZE``、``CONFIG_LWIP_TCP_RECVMBOX_SIZE``、``CONFIG_LWIP_UDP_RECVMBOX_SIZE`` を減らすと、使用状況に応じてスループットと引き換えに RAM 使用量が減ります。
- ``CONFIG_LWIP_TCP_ACCEPTMBOX_SIZE`` を減らすと、同時に受け付ける接続数を制限して RAM 使用量が減ります。
- ``CONFIG_LWIP_TCP_MSL`` と ``CONFIG_LWIP_TCP_FIN_WAIT_TIMEOUT`` を減らすと、システム内の最大セグメント生存時間が短くなります。また ``TIME_WAIT`` および ``FIN_WAIT_2`` 状態の TCP ソケットがより早く閉じられ再利用されます。
- ``CONFIG_LWIP_IPV6`` を無効にすると、ファームウェアサイズで約 39 KB、起動時 RAM で約 2 KB、TCP/IP スタック実行時 RAM で約 7 KB 節約できます。IPv6 サポートが不要なら、フラッシュと RAM フットプリント削減のために無効化できます。
- ``CONFIG_LWIP_IPV4`` を無効にすると、ファームウェアサイズで約 26 KB、起動時 RAM で約 600 B、TCP/IP スタック実行時 RAM で約 6 KB 節約できます。ローカルネットワークが IPv6 のみの構成をサポートする場合、IPv4 を無効にしてフラッシュと RAM を節約できます。

.. only:: SOC_WIFI_SUPPORTED

    Wi-Fi を使用する場合は、`Wi-Fi のバッファ使用量 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-driver/wifi-performance-and-power-save.html#wifi-buffer-usage>`__ も参照してください。


ピークバッファ使用量
++++++++++++++++++++

lwIP が消費するヒープのピークは、lwIP ドライバーが消費する**理論上の最大メモリ**です。一般に、lwIP のヒープピークは次に依存します。

 - UDP 接続の作成に必要なメモリ：``lwip_udp_conn``
 - TCP 接続の作成に必要なメモリ：``lwip_tcp_conn``
 - アプリケーションが持つ UDP 接続数：``lwip_udp_con_num``
 - アプリケーションが持つ TCP 接続数：``lwip_tcp_con_num``
 - TCP TX ウィンドウサイズ：``lwip_tcp_tx_win_size``
 - TCP RX ウィンドウサイズ：``lwip_tcp_rx_win_size``

**したがって、lwIP が消費するヒープピークは次の式で計算できます。**
  lwip_dynamic_peek_memory =  (lwip_udp_con_num * lwip_udp_conn)  + (lwip_tcp_con_num * (lwip_tcp_tx_win_size + lwip_tcp_rx_win_size + lwip_tcp_conn))

TCP ベースのアプリケーションの一部は TCP 接続を 1 つだけ必要とします。ただし、エラー（送信失敗など）時に接続を閉じて新しく作り直すことがあります。TCP 状態マシン（RFC793 参照）により接続が閉じるまで時間がかかるため、システム上に複数の TCP 接続が同時に存在することがあります。


.. _lwIP lightweight TCP/IP stack: https://savannah.nongnu.org/projects/lwip/
.. _esp-lwip: https://github.com/espressif/esp-lwip
