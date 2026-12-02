ESP-NETIF プログラマーマニュアル
================================

.. _esp_netif_set_ip:

IP、ゲートウェイ、DNS の構成
----------------------------

通常、ゲートウェイ、ネットマスク、DNS サーバーを含む IP アドレスは、DHCP サーバーまたはルーターアドバタイズメントサービスから自動取得されます。IP アドレス割り当てに関する通知は ``IP_EVENT`` 経由で受け取り、関連する IP アドレス情報が提供されます。現在のアドレス詳細は :cpp:func:`esp_netif_get_ip_info()` でも取得できます。この関数は、ネットワークインターフェースの IPv4 アドレスとネットマスク、ゲートウェイアドレスを含む :cpp:type:`esp_netif_ip_info_t` 構造体を返します。同様に、インターフェースに関連するすべての IPv6 アドレスの取得には :cpp:func:`esp_netif_get_all_ip6()` を使えます。

固定 IP アドレスと DNS サーバーを構成するには、DHCP クライアントを無効化または停止する必要があります（既定の Ethernet や既定の Wi-Fi ステーションなど一部のネットワークインターフェースでは既定で有効です）。詳細は例 :example:`/protocols/static_ip` を参照してください。

IPv4 アドレスの設定には :cpp:func:`esp_netif_set_ip_info()` を使えます。IPv6 では、アドレスの追加または削除に :cpp:func:`esp_netif_add_ip6_address()` と :cpp:func:`esp_netif_remove_ip6_address()` を使えます。
DNS サーバーの構成には :cpp:func:`esp_netif_set_dns_info()` API を使ってください。

カスタム Got/Lost IP イベント
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ユーザー定義インターフェースでは、インターフェースが IP アドレスを取得または喪失したときにどの IP イベントを投稿するかを選択できます。この目的のために 2 つの汎用イベント ID が提供されています。

- ``IP_EVENT_CUSTOM_GOT_IP``
- ``IP_EVENT_CUSTOM_LOST_IP``

インターフェース作成時に :cpp:member:`esp_netif_inherent_config_t::get_ip_event` と :cpp:member:`esp_netif_inherent_config_t::lost_ip_event` を設定して構成します。

.. code-block:: c

    esp_netif_inherent_config_t base = ESP_NETIF_INHERENT_DEFAULT_WIFI_STA();
    base.get_ip_event = IP_EVENT_CUSTOM_GOT_IP;
    base.lost_ip_event = IP_EVENT_CUSTOM_LOST_IP;
    esp_netif_config_t cfg = { .base = &base, .stack = ESP_NETIF_NETSTACK_DEFAULT_WIFI_STA };
    esp_netif_t *netif = esp_netif_new(&cfg);

これらのイベントのイベントデータは標準のものと同じです。「got IP」には :cpp:type:`ip_event_got_ip_t` が投稿され、更新には :cpp:type:`ip_event_got_ip_t` が :cpp:member:`ip_event_got_ip_t::ip_changed` を適切に設定した状態で投稿されます。IP 喪失では、:cpp:member:`ip_event_got_ip_t::esp_netif` のみが設定された空の :cpp:type:`ip_event_got_ip_t` が投稿されます。

.. _esp_netif_set_dhcp:

DHCP オプションの構成
---------------------

一部のネットワークインターフェースは、DHCP クライアント（Ethernet インターフェースで一般的）または DHCP サーバー（Wi-Fi ソフトウェアアクセスポイントで典型的）のいずれかを使うよう事前構成されています。カスタムネットワークインターフェースを手動作成する場合、:cpp:type:`esp_netif_flags_t` 構成フラグでインターフェースの動作を指定します。:cpp:enumerator:`ESP_NETIF_DHCP_CLIENT` または :cpp:enumerator:`ESP_NETIF_DHCP_SERVER` を追加すると、それぞれ DHCP クライアントまたはサーバーが有効になります。

これら 2 つのオプションは相互に排他的であり、実行時に変更できません。作成時に DHCP クライアントとして構成されたインターフェースは、後から DHCP サーバーとして使えません。選択肢は既存のネットワークインターフェースを破棄し、望む構成で新しいものを作成することだけです。

特定の DHCP オプションの設定または取得には、DHCP サーバーとクライアントの両方で共通の型 :cpp:type:`esp_netif_dhcp_option_id_t` を使います。ただし、すべてのオプションが両方でサポートされるわけではありません。DHCP クライアントで利用可能なオプションの詳細は、:cpp:func:`esp_netif_dhcpc_option()` の API ドキュメントを参照してください。同様に、DHCP サーバーで利用可能なオプションは :cpp:func:`esp_netif_dhcps_option()` の API ドキュメントを参照してください。

.. _esp_netif-sntp-api:

SNTP サービス
-------------

SNTP の概要、初期化コード、および基本的なモードの簡単な説明は、英語版の `システム時刻 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/system_time.html#system-time-sntp-sync>`__ にあります。

本節では、固定構成サーバー、DHCP 提供サーバー、または両方の使用など、SNTP サービスの具体的なユースケースについて詳しく説明します。ワークフローは通常単純です。

1. :cpp:func:`esp_netif_sntp_init()` でサービスを初期化・構成します。:cpp:func:`esp_netif_sntp_deinit()` で SNTP サービスを破棄しない限り、この関数は 1 回しか呼べません。
2. :cpp:func:`esp_netif_sntp_start()` でサービスを開始します。前の手順で自動開始された場合（既定の動作）、この手順は不要です。ただし、DHCP 提供の NTP サーバーを使う場合、接続後にサービスを明示的に開始するのに有用です。このオプションは接続前に有効にする必要がありますが、SNTP サービスはその後にだけ開始してください。
3. 必要なら :cpp:func:`esp_netif_sntp_sync_wait()` でシステム時刻の同期を待ちます。
4. :cpp:func:`esp_netif_sntp_deinit()` でサービスを停止・破棄します。

イベント
^^^^^^^^

SNTP ラッパーは、システム時刻が同期されたときにイベントを投稿します。

- イベントベース: ``NETIF_SNTP_EVENT``
- イベント ID: ``NETIF_SNTP_TIME_SYNC``
- イベントデータ: 同期された ``timeval`` を含む :cpp:type:`esp_netif_sntp_time_sync_t` へのポインタ

既定のイベントループ作成後にハンドラーを登録します。

.. code-block:: c

    static void sntp_evt_handler(void *arg, esp_event_base_t base, int32_t id, void *data)
    {
        const esp_netif_sntp_time_sync_t *evt = (const esp_netif_sntp_time_sync_t *)data;
        if (evt) {
            ESP_LOGI("sntp", "time synchronized: %ld.%06ld", (long)evt->tv.tv_sec, (long)evt->tv.tv_usec);
            // Optionally convert to human-readable time using localtime_r() or gmtime_r()
        }
    }

    ESP_ERROR_CHECK(esp_event_loop_create_default());
    ESP_ERROR_CHECK(esp_event_handler_register(NETIF_SNTP_EVENT, NETIF_SNTP_TIME_SYNC, &sntp_evt_handler, NULL));


固定定義サーバーを使う基本モード
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ネットワーク接続後、既定構成でモジュールを初期化します。構成構造体で複数の NTP サーバーを指定できます。

.. code-block:: c

    esp_sntp_config_t config = ESP_NETIF_SNTP_DEFAULT_CONFIG_MULTIPLE(2,
                               ESP_SNTP_SERVER_LIST("time.windows.com", "pool.ntp.org" ) );
    esp_netif_sntp_init(&config);

.. note::

    複数の SNTP サーバーを構成する場合は、lwIP 構成オプション ``CONFIG_LWIP_SNTP_MAX_SERVERS`` を更新してください。


DHCP 取得 SNTP サーバーを使う
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

まず、lwIP 構成オプション ``CONFIG_LWIP_DHCP_GET_NTP_SRV`` を有効にする必要があります。次に、NTP サーバーを指定せず、DHCP オプション付きで SNTP モジュールを初期化します。

.. code-block:: c

    esp_sntp_config_t config = ESP_NETIF_SNTP_DEFAULT_CONFIG_MULTIPLE(0, {} );
    config.start = false;                       // start the SNTP service explicitly
    config.server_from_dhcp = true;             // accept the NTP offer from the DHCP server
    esp_netif_sntp_init(&config);

接続後、次を使ってサービスを開始できます。

.. code-block:: c

    esp_netif_sntp_start();

.. note::

    初期化時にサービスを開始することも可能です（既定の ``config.start=true``）。ただし、まだ接続されていないため初回 SNTP リクエストが失敗し、以降のリクエストでバックオフ期間になることがあります。


固定サーバーと動的サーバーの両方を使う
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このシナリオは DHCP 提供 SNTP サーバーを使う場合と似ています。ただしこの構成では、DHCP 経由で NTP サーバーを取得するときに固定サーバー構成が更新されるようにする必要があります。下位の lwIP コードは、DHCP 提供情報を受け入れると既存の NTP サーバーリストを削除します。したがって、ESP-NETIF SNTP モジュールは固定構成サーバーを保持し、DHCP リース取得後にリストへ追加します。

典型的な構成は以下のとおりです。構成を更新する特定の ``IP_EVENT`` と、再構成する最初のサーバーのインデックスを指定します（例えば ``config.index_of_first_server=1`` とすると、インデックス 0 の DHCP 提供サーバーを保持し、インデックス 1 に固定構成サーバーを残します）。

.. code-block:: c

    esp_sntp_config_t config = ESP_NETIF_SNTP_DEFAULT_CONFIG("pool.ntp.org");
    config.start = false;                       // start the SNTP service explicitly (after connecting)
    config.server_from_dhcp = true;             // accept the NTP offers from DHCP server
    config.renew_servers_after_new_IP = true;   // let esp-netif update the configured SNTP server(s) after receiving the DHCP lease
    config.index_of_first_server = 1;           // updates from server num 1, leaving server 0 (from DHCP) intact
    config.ip_event_to_renew = IP_EVENT_STA_GOT_IP;  // IP event on which you refresh your configuration

その後、通常どおり :cpp:func:`esp_netif_sntp_start()` でサービスを開始します。


.. _esp_netif_l2tap:

L2 TAP インターフェースの使用
-----------------------------

ESP-NETIF L2 TAP インターフェースはデータリンク層へアクセスするために使われます。L2 TAP が ESP-NETIF とアプリケーションとどう相互作用するかは :ref:`esp-netif structure` の図を参照してください。

ユーザー視点では、ESP-NETIF L2 TAP インターフェースは VFS のファイルディスクリプタでアクセスします。ファイルのようなインターフェース（``open()``、``read()``、``write()`` などの関数を使用）を提供します。詳細は `仮想ファイルシステム（VFS） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/vfs.html>`__ を参照してください。

利用できる ESP-NETIF L2 TAP インターフェースデバイス（パス名）は 1 つだけですが、そこから複数のファイルディスクリプタを開け、それぞれ独自の構成を持たせられます。ESP-NETIF L2 TAP インターフェースはレイヤ 2 ネットワークインフラへの汎用ゲートウェイと考えてください。重要な点は、各ファイルディスクリプタを個別に構成できることです。例えば、ファイルディスクリプタを if_key（ETH_DEF など）で識別される特定のネットワークインターフェースへアクセスするよう設定し、特定種類のフレーム（IEEE 802.3 フレームの Ethernet type によるフィルタなど）をフィルタできます。

このフィルタは必須です。ESP-NETIF L2 TAP は IP スタックと併用されるため、IP 関連トラフィック（IP、ARP など）をアプリケーションへ直接送ってはなりません。このオプションは可能ですが、標準的なユースケースでは推奨されません。フィルタの利点は、アプリケーションが関心のあるフレーム種別のみを受け取れ、他のトラフィックは別の L2 TAP ファイルディスクリプタへルーティングされるか IP スタックで処理されることです。


初期化
^^^^^^
ESP-NETIF L2 TAP インターフェースを使うには、まず Kconfig で ``CONFIG_ESP_NETIF_L2_TAP`` を有効にし、VFS 関数を使う前に :cpp:func:`esp_vfs_l2tap_intf_register()` で登録する必要があります。

``open()``
^^^^^^^^^^
ESP-NETIF L2 TAP を登録したら、パス名 "/dev/net/tap" で開けます。同じパス名を ``CONFIG_ESP_NETIF_L2_TAP_MAX_FDS`` まで複数回開け、異なる構成の複数ファイルディスクリプタがデータリンク層フレームにアクセスできます。

ESP-NETIF L2 TAP は ``O_NONBLOCK`` ファイルステータスフラグ付きで開け、``read()`` がブロックしないようにできます。現在の実装では、ネットワークインターフェースは複数の ESP-NETIF L2 TAP ファイルディスクリプタと IP スタックで共有リソースであり、現状キューイング機構がないため、``write()`` はブロックする場合があることに注意してください。ファイルステータスフラグは ``fcntl()`` で取得・変更できます。

成功時、``open()`` は新しいファイルディスクリプタ（非負の整数）を返します。エラー時は -1 が返り、``errno`` がエラーを示します。

``ioctl()``
^^^^^^^^^^^
新しく開いた ESP-NETIF L2 TAP ファイルディスクリプタは、特定のネットワークインターフェースに結び付けられておらずフレーム種別フィルタも構成されていないため、使用前に構成する必要があります。次の構成オプションが利用できます。

  * ``L2TAP_S_INTF_DEVICE`` — ファイルディスクリプタを ``if_key`` で識別される特定のネットワークインターフェースに結び付けます。ESP-NETIF ネットワークインターフェースの ``if_key`` は第 3 引数として ``ioctl()`` に渡します。ESP-IDF で使われる既定ネットワークインターフェースの ``if_key`` は :component_file:`esp_netif/include/esp_netif_defaults.h` にあります。
  * ``L2TAP_S_DEVICE_DRV_HNDL`` — ファイルディスクリプタを特定のネットワークインターフェースに結び付ける別の方法です。この場合、ネットワークインターフェースは I/O ドライバーハンドルで直接識別します（Ethernet の場合は :cpp:type:`esp_eth_handle_t` など）。I/O ドライバーハンドルは第 3 引数として ``ioctl()`` に渡します。
  * ``L2TAP_S_RCV_FILTER`` — ファイルディスクリプタへ渡すフレーム種別のフィルタを設定します。Ethernet フレームの場合、Length フィールドと Ethernet type フィールドに基づいてフィルタします。フィルタ値が 0x05DC 以下の場合、Ethernet type フィールドは IEEE802.3 Length フィールドとみなされ、そのフィールドが区間 <0, 0x05DC> にあるすべてのフレームがファイルディスクリプタへ渡されます。IEEE802.2 論理リンク制御（LLC）の解決はユーザーアプリケーションが行う想定です。フィルタ値が 0x05DC より大きい場合、Ethernet type フィールドはプロトコル識別とみなされ、設定値と等しいフレームのみがファイルディスクリプタへ渡されます。
  * ``L2TAP_S_TIMESTAMP_EN`` — ファイルディスクリプタ内のハードウェアタイムスタンプ処理を有効にします。タイムスタンプは、``read()`` および ``write()`` でファイルディスクリプタにアクセスするとき、:ref:`Extended Buffer <esp_netif_l2tap_ext_buff>` 機構でユーザースペースへ取得します。ハードウェアタイムスタンプはターゲットでサポートされ、I/O ドライバーで有効にする必要があり、このオプションが期待どおり動作します。

上記の構成オプションには、``L2TAP_S_TIMESTAMP_EN`` を除き、現在の設定を読む getter 対応オプションがあります。

.. warning::
    ``L2TAP_S_RCV_FILTER`` オプションを利用可能にするには、まず ``L2TAP_S_INTF_DEVICE`` または ``L2TAP_S_DEVICE_DRV_HNDL`` でファイルディスクリプタを特定のネットワークインターフェースに結び付ける必要があります。

.. note::
    VLAN タグ付きフレームは現在認識されません。VLAN タグ付きフレームを処理する必要がある場合、フィルタを VLAN タグ（0x8100 または 0x88A8）に等しく設定し、ユーザーアプリケーションで VLAN タグ付きフレームを処理してください。

.. note::
    ``L2TAP_S_DEVICE_DRV_HNDL`` は、ユーザアプリケーションが IP スタックを必要とせず ESP-NETIF も初期化不要な場合に特に有用です。その結果、ネットワークインターフェースは ``if_key`` で識別できず、I/O ドライバーハンドルで直接識別する必要があります。

| 成功時、``ioctl()`` は 0 を返します。エラー時は -1 が返り、``errno`` がエラーを示します。
| * EBADF - not a valid file descriptor.
| * EACCES - options change is denied in this state (e.g., file descriptor has not been bounded to Network interface yet).
| * EINVAL - invalid configuration argument. Ethernet type filter is already used by other file descriptors on that same Network interface.
| * ENODEV - no such Network Interface which is tried to be assigned to the file descriptor exists.
| * ENOSYS - unsupported operation, passed configuration option does not exist.

``fcntl()``
^^^^^^^^^^^
``fcntl()`` は、開いた ESP-NETIF L2 TAP ファイルディスクリプタのプロパティを操作するために使います。

次のコマンドは、ファイルディスクリプタに関連付けられたステータスフラグを操作します。

  * ``F_GETFD`` — 関数はファイルディスクリプタフラグを返し、第 3 引数は無視されます。
  * ``F_SETFD`` — 第 3 引数で指定した値にファイルディスクリプタフラグを設定します。0 が返ります。

| 成功時、``fcntl()`` は 0 を返します。エラー時は -1 が返り、``errno`` がエラーを示します。
| * EBADF - not a valid file descriptor.
| * ENOSYS - unsupported command.

``read()``
^^^^^^^^^^
開いて構成した ESP-NETIF L2 TAP ファイルディスクリプタは ``read()`` でインバウンドフレームを取得できます。読み取りは、``O_NONBLOCK`` ファイルステータスフラグの実際の状態に応じてブロックまたは非ブロックです。フラグがブロッキングの場合、フレームを受信するまで読み取りが待機し、コンテキストは他のタスクへ切り替わります。非ブロッキングの場合、読み取りは即座に戻ります。すでにキューに入っていたフレームが返るか、キューが空であることを関数が示します。1 つのファイルディスクリプタに関連付けられたキュー内フレーム数は Kconfig オプション ``CONFIG_ESP_NETIF_L2_TAP_RX_QUEUE_SIZE`` で制限されます。キュー内フレーム数が構成されたしきい値に達すると、キューに十分な空きができるまで新規到着フレームはドロップされます（Tail Drop キュー管理）。

| 成功時、``read()`` は読み取ったバイト数を返します。宛先バッファサイズが 0 のときは 0 を返します。エラー時は -1 が返り、``errno`` がエラーを示します。
| * EBADF - not a valid file descriptor.
| * EAGAIN - the file descriptor has been marked non-blocking (``O_NONBLOCK``), and the read would block.

.. note::
    ESP-NETIF L2 TAP の ``read()`` 実装は標準を拡張し、受信フレームに関する追加情報を取得する Extended Buffer 機構を提供します。詳細は :ref:`Extended Buffer <esp_netif_l2tap_ext_buff>` 節を参照してください。

``write()``
^^^^^^^^^^^
生のデータリンク層フレームは、開いて構成した ESP-NETIF L2 TAP ファイルディスクリプタ経由でネットワークインターフェースへ送信できます。物理インターフェースデバイスが自動追加するフィールドを除き、フレーム全体の構築はユーザーのアプリケーションの責任です。Ethernet リンクの場合、ユーザーのアプリケーションが構築する必要があるフィールドは次のとおりです。送信元/宛先 MAC アドレス、Ethernet type、実際のプロトコルヘッダー、ユーザーデータ。これらのフィールド長は次のとおりです。

.. packetdiag::

   packetdiag {
     colwidth = 16;
     node_width = 38;
     0-5: Destination MAC (6B) [color = "#ffcccc"];
     6-11: Source MAC Port (6B) [color = "#ffcccc"];
     12-13: Type/Length (2B) [color = "#ccccff"];
     14-15: [color = "#ffffcc"];
     16-31: Payload (protocol header/data - 1486B) [color = "#ffffcc", colheight = 3];
   }

言い換えると、ESP-NETIF L2 TAP インターフェースによる追加のフレーム処理は行われません。ファイルディスクリプタで構成したフィルタと同じ Ethernet type かどうかだけを確認します。Ethernet type が異なるとエラーが返り、フレームは送信されません。現在の実装では、ネットワークインターフェースは複数の ESP-NETIF L2 TAP ファイルディスクリプタと IP スタックで共有リソースであり、現状キューイング機構がないため、``write()`` はブロックする場合があることに注意してください。

| 成功時、``write()`` は書き込んだバイト数を返します。入力バッファサイズが 0 のときは 0 を返します。エラー時は -1 が返り、``errno`` がエラーを示します。
| * EBADF - not a valid file descriptor.
| * EBADMSG - The Ethernet type of the frame is different from the file descriptor configured filter.
| * EIO - Network interface not available or busy.

.. note::
    ESP-NETIF L2 TAP の ``write()`` 実装は標準を拡張し、送信フレームに関する追加情報を取得する Extended Buffer 機構を提供します。詳細は :ref:`Extended Buffer <esp_netif_l2tap_ext_buff>` 節を参照してください。

``close()``
^^^^^^^^^^^
開いた ESP-NETIF L2 TAP ファイルディスクリプタは ``close()`` で閉じ、割り当てリソースを解放できます。ESP-NETIF L2 TAP の ``close()`` 実装はブロックする場合があります。一方でスレッドセーフであり、ファイルディスクリプタを実際に使っているタスクとは別のタスクから呼び出せます。そのような状況で 1 つのタスクが I/O 操作でブロックし、別のタスクがファイルディスクリプタを閉じようとすると、最初のタスクのブロックが解除されます。最初のタスクの ``read`` 操作は、読み取りバイト数 `0` を返して終了します。

| 成功時、``close()`` はゼロを返します。エラー時は -1 が返り、``errno`` がエラーを示します。
| * EBADF - not a valid file descriptor.

``select()``
^^^^^^^^^^^^
select は標準的な方法で使います。``select()`` 関数を利用可能にするには ``CONFIG_VFS_SUPPORT_SELECT`` を有効にする必要があります。

.. _esp_netif_l2tap_ext_buff:

Extended Buffer
^^^^^^^^^^^^^^^

Extended Buffer は、``write()`` または ``read()`` 経由で送受信 I/O フレームに関する追加情報を取得する ESP-NETIF L2 TAP の機構です。Extended Buffer は、ファイルディスクリプタで特定の機能（``L2TAP_S_TIMESTAMP_EN`` など）が有効で、追加データ（タイムスタンプなど）へアクセスしたりフレーム処理を制御したい場合にだけ使ってください。

**Extended Buffer** は、ESP-NETIF L2 TAP ファイルディスクリプタの下位機能を駆動する引数として機能するフィールドを持つ構造体です。構造体は次のとおり定義されます。

.. code-block:: c

    typedef struct {
        size_t info_recs_len;       /*!< Length of Information Records buffer */
        void *info_recs_buff;       /*!< Buffer holding extended information (IRECs) related to IO frames */
        size_t buff_len;            /*!< Length of the actual IO Frame buffer */
        void *buff;                 /*!< Pointer to the IO Frame buffer */
    } l2tap_extended_buff_t;

1 つの Extended buffer は複数の **Information Records** （IREC）を保持できます。これらは可変データ型（サイズ）のレコードで、I/O フレームに関連する任意型の追加情報を保持できます。IREC 構造体は次のとおり定義されます。

.. code-block:: c

    typedef struct
    {
        size_t len;                         /*!< Length of the record including header and data*/
        l2tap_irec_type_t type;             /*!< Type of the record */
        alignas(long long) uint8_t data[];  /*!< Records Data aligned to double word */
    } l2tap_irec_hdr_t;

現在実装され使用されている IREC データ型は :cpp:type:`l2tap_irec_type_t` で定義されています。

データ保持に柔軟配列を使うため、レコードバッファ内の複数 IREC の適切なメモリアライメントが必要です。不適切なアライメントは、ミスアライン read/write によりメモリアクセスが遅くなるか、最悪の場合は特定アーキテクチャで未定義動作を引き起こします。したがって、IREC を操作するときは以下のマクロを使うことを強く推奨します。

* ``L2TAP_IREC_SPACE()`` — IREC に必要なスペースを決定し、適切にアライメントされます。
* ``L2TAP_IREC_LEN()`` — ヘッダーとデータ部分を含む 1 つの IREC の合計長を計算します。
* ``L2TAP_IREC_FIRST()`` — Extended Buffer の :cpp:member:`l2tap_extended_buff_t::info_recs_buff` プールから最初の IREC を取得します。:cpp:member:`l2tap_extended_buff_t::info_recs_len` がレコードヘッダーサイズより小さい場合は NULL を返します。
* ``L2TAP_IREC_NEXT()`` — 現在のレコードの後の Extended Buffer 内の次の IREC を取得します。現在のレコードが NULL の場合は最初のレコードを返します。

Extended Buffer の使用
""""""""""""""""""""""

Extended Buffer I/O 操作（``write()`` または ``read()``）の前に、Extended Buffer とその IREC フィールドを完全に設定する必要があります。例えばタイムスタンプを取得する場合、IREC の型を :cpp:enumerator:`L2TAP_IREC_TIME_STAMP` に設定し、適切な長さを構成します。型を正しく設定しないと、フレームは依然として送受信されますが、取得すべき情報は失われます。同様に、IREC 長が期待長より短いと、フレームは依然として送受信されますが、影響を受けた IREC の型は ESP-NETIF L2 TAP により :cpp:enumerator:`L2TAP_IREC_INVALID` とマークされ、取得すべき情報は失われます。

Extended Buffer を使ってファイルディスクリプタにアクセスする場合、``write()`` または ``read()`` 関数の ``size`` パラメータは ``0`` に等しく設定する必要があります。そうしない場合（``size`` をデータ長に設定して標準的にアクセスするなど）は、-1 エラーとなり ``errno`` は EINVAL になります。

.. code-block:: c

    // wrap "Info Records Buffer" into union to ensure proper alignment of data (this is typically needed when
    // accessing double word variables or structs containing double word variables)
    union {
        uint8_t info_recs_buff[L2TAP_IREC_SPACE(sizeof(struct timespec))];
        l2tap_irec_hdr_t align;
    } u;

    l2tap_extended_buff_t ptp_msg_ext_buff;

    ptp_msg_ext_buff.info_recs_len = sizeof(u.info_recs_buff);
    ptp_msg_ext_buff.info_recs_buff = u.info_recs_buff;
    ptp_msg_ext_buff.buff = eth_frame;
    ptp_msg_ext_buff.buff_len = sizeof(eth_frame);

    l2tap_irec_hdr_t *ts_info = L2TAP_IREC_FIRST(&ptp_msg_ext_buff);
    ts_info->len = L2TAP_IREC_LEN(sizeof(struct timespec));
    ts_info->type = L2TAP_IREC_TIME_STAMP;

    int ret = write(state->ptp_socket, &ptp_msg_ext_buff, 0);

    // check if write was successful and ts_info is valid
    if (ret > 0 && ts_info->type == L2TAP_IREC_TIME_STAMP) {
        *ts = *(struct timespec *)ts_info->data;
    }

.. _esp_netif_other_events:

IP イベント: 送受信パケット
---------------------------

このイベント ``IP_EVENT_TX_RX`` は、送受信される IP パケットごとにトリガーされます。パケットの送受信、データ長、``esp_netif`` ハンドルに関する情報を提供します。

イベントの有効化
^^^^^^^^^^^^^^^^

**コンパイル時:**

この機能は、kconfig のフラグ ``CONFIG_ESP_NETIF_REPORT_DATA_TRAFFIC`` を使ってコンパイル時に完全に無効にできます。

**実行時:**

実行時には、:cpp:func:`esp_netif_tx_rx_event_enable()` と :cpp:func:`esp_netif_tx_rx_event_disable()` でこのイベントを有効または無効にできます。

イベント登録
^^^^^^^^^^^^

このイベントを処理するには、次の構文でハンドラーを登録する必要があります。

.. code-block:: c

    static void
    tx_rx_event_handler(void *arg, esp_event_base_t event_base,
                                    int32_t event_id, void *event_data)
    {
        ip_event_tx_rx_t *event = (ip_event_tx_rx_t *)event_data;

        if (event->dir == ESP_NETIF_TX) {
            ESP_LOGI(TAG, "Got TX event: Interface \"%s\" data len: %d", esp_netif_get_desc(event->esp_netif), event->len);
        } else if (event->dir == ESP_NETIF_RX) {
            ESP_LOGI(TAG, "Got RX event: Interface \"%s\" data len: %d", esp_netif_get_desc(event->esp_netif), event->len);
        } else {
            ESP_LOGI(TAG, "Got Unknown event: Interface \"%s\"", esp_netif_get_desc(event->esp_netif));
        }
    }

    esp_event_handler_register(IP_EVENT, IP_EVENT_TX_RX, &tx_rx_event_handler, NULL);

ここで ``tx_rx_event_handler`` はイベントを処理する関数の名前です。

イベントデータ構造
^^^^^^^^^^^^^^^^^^

イベントデータ構造 :cpp:class:`ip_event_tx_rx_t` には次のフィールドがあります。

- :cpp:member:`ip_event_tx_rx_t::dir`: パケットが送信（``ESP_NETIF_TX``）されたか受信（``ESP_NETIF_RX``）されたかを示します。
- :cpp:member:`ip_event_tx_rx_t::len`: データフレームの長さ。
- :cpp:member:`ip_event_tx_rx_t::esp_netif`: パケットが送受信されたネットワークインターフェース。

IP イベント: Netif ステータス（統合）
-------------------------------------

ESP-NETIF は、インターフェースが L3 トラフィックに使用可能になったとき、またはダウンしたときに統合ステータスイベントを発行します。これらは lwIP 拡張 netif コールバックから派生し、``IP_EVENT`` で投稿されます。

- ``IP_EVENT_NETIF_UP`` / ``IP_EVENT_NETIF_DOWN``

ESP-IDF はリンク状態と管理状態の変化をこれら 2 イベントに正規化します（PPP を含む）。次のように購読します。

.. code-block:: c

    static void netif_status_handler(void *arg, esp_event_base_t base, int32_t id, void *data)
    {
        const ip_event_netif_status_t *evt = (const ip_event_netif_status_t *)data;
        ESP_LOGI("netif", "status %s on %s", (id == IP_EVENT_NETIF_UP) ? "UP" : "DOWN", esp_netif_get_desc(evt->esp_netif));
    }

    esp_event_handler_register(IP_EVENT, IP_EVENT_NETIF_UP, &netif_status_handler, NULL);
    esp_event_handler_register(IP_EVENT, IP_EVENT_NETIF_DOWN, &netif_status_handler, NULL);

イベントデータ構造
^^^^^^^^^^^^^^^^^^

イベントデータ構造は :cpp:type:`ip_event_netif_status_t` で、状態が変化したインターフェースの ``esp_netif`` ハンドルを含みます。


.. _esp_netif_api_reference:

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_netif_programming.html>`_

.. only:: SOC_WIFI_SUPPORTED

    Wi-Fi 既定 API リファレンス
    ----------------------------

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_netif_programming.html>`_
