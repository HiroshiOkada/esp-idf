ESP-NETIF
*********

:link_to_translation:`en:[English]`

ESP-NETIF ライブラリの目的は次の 2 点です。

- TCP/IP スタックの上にアプリケーション向けの抽象化層を提供することです。これにより、将来アプリケーションが IP スタックを選べるようになります。
- 提供する API はスレッドセーフです。下位の TCP/IP スタック API がスレッドセーフでなくても同様です。

ESP-IDF は現在、lwIP TCP/IP スタック向けの ESP-NETIF のみを実装しています。ただし、アダプター自体は TCP/IP 実装に依存せず、異なる実装を許容します。

ESP-NETIF API 関数の一部はアプリケーションコードから呼び出すことを想定しています。例として、インターフェース IP アドレスの取得・設定や DHCP の構成があります。他の関数はネットワークドライバー層による ESP-IDF 内部用途を想定しています。多くの場合、アプリケーションは ESP-NETIF API を直接呼ぶ必要はありません。既定のネットワークイベントハンドラーが代わりに呼び出します。

既定設定の最も一般的なネットワークインターフェースだけを使う場合は、:ref:`esp_netif_user` を読み、既定インターフェースの初期化とイベントハンドラーの登録方法を確認してください。

ライブラリが他コンポーネントとどう連携するか詳しく知りたい場合は、:ref:`esp-netif structure` を参照してください。

アプリケーションでネットワークインターフェースを別の方法で構成する必要がある場合、例えば固定 IP の設定や実行時の構成更新などは、:ref:`esp_netif_programmer` を読んでください。

独自のネットワークドライバーを開発する、新しい TCP/IP スタックのサポートを実装する、または ESP-NETIF を別の方法でカスタマイズする場合は、:ref:`esp_netif_developer` を参照してください。

.. _esp_netif_user:

ESP-NETIF ユーザーマニュアル
============================

起動後に既定のネットワークインターフェースを作成し、終了時に破棄するだけで十分なことが多いです（:ref:`esp_netif_init` を参照）。新しい IP アドレスが割り当てられたときや失ったときに通知を受け取ることも有用です（:ref:`esp-netif-ip-events` を参照）。


.. _esp_netif_init:

初期化
------

ESP-NETIF コンポーネントはシステムイベントを使用するため、典型的なネットワーク起動コードは次のとおりです（わかりやすくするためエラー処理は省略しています。完全な起動コードは :example_file:`ethernet/basic/main/ethernet_example_main.c` を参照してください）。

.. code-block:: c

    // 1) Initialize the TCP/IP stack and the event loop
    esp_netif_init();
    esp_event_loop_create_default();

    // 2) Create the network interface handle
    esp_netif = esp_netif_new(&config);

    // 3) Create the network interface driver (e.g., Ethernet) and it's network layer glue
    // and register the ESP-NETIF event (e.g., to bring the interface up upon link-up event)
    esp_netif_glue_t glue = driver_glue(driver);

    // 4) Attach the driver's glue layer to the network interface handle
    esp_netif_attach(esp_netif, glue);

    // 5) Register user-side event handlers
    esp_event_handler_register(DRIVER_EVENT, ...);  // to observe driver states, e.g., link-up
    esp_event_handler_register(IP_EVENT, ...);      // to observe ESP-NETIF states, e.g., get an IP


.. note::

    これらの手順は上記の順序どおりに実行する必要があります。ネットワークインターフェースドライバーはシステムイベントを登録するときに既定のイベントループを使用するためです。

        - インターフェースドライバーを初期化する**前に**、既定のイベントループを作成する必要があります。ドライバーは通常、システムイベントハンドラーを登録する必要があるためです。
        - アプリケーションのイベントハンドラーの登録は、:cpp:func:`esp_netif_attach` の呼び出し**後**に行う必要があります。イベントハンドラーは登録順に呼び出されるためです。システムハンドラーが先に呼ばれるようにするには、アプリケーションハンドラーを後から登録してください。

    手順 ``2)``、``3)``、``4)`` は多くの一般的なユースケースではかなり複雑なため、ESP-NETIF は事前構成済みインターフェースと便利関数を提供し、最も一般的な構成で最も一般的なネットワークインターフェースを作成できます。

.. note::

    各ネットワークインターフェースは個別に初期化する必要があります。複数のインターフェースを使う場合は、すべてのインターフェースについて手順 ``2)`` から ``5)`` を実行します。手順 ``1)`` は 1 回だけ実行してください。


インターフェースの作成・構成およびネットワークインターフェースドライバーの接続（手順 ``2)``、``3)``、``4)``）については :ref:`create_esp_netif` を参照してください。

ESP-NETIF イベントハンドラーの使用（手順 ``5)``）については :ref:`esp-netif-ip-events` を参照してください。


.. _create_esp_netif:

一般的なネットワークインターフェース
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ネットワークインターフェースの初期化は複雑になり得るため、ESP-NETIF は Wi-Fi や Ethernet など最も一般的なものを作成する便利な方法を提供しています。

既定インターフェースの初期化手順を理解するには、次の例を参照してください。

.. list::

    :SOC_WIFI_SUPPORTED: - :example:`wifi/getting_started/station` は、ステーション機能を使って {IDF_TARGET_NAME} を AP に接続する方法を示します。

    :CONFIG_ESP_WIFI_SOFTAP_SUPPORT: - :example:`wifi/getting_started/softAP` は、SoftAP 機能を使って {IDF_TARGET_NAME} を AP として構成する方法を示します。

    - :example:`ethernet/basic` は、Ethernet ドライバーの使い方、`esp_netif` への接続、ping 可能な IP アドレスの取得方法を示します。

    - :example:`protocols/l2tap` は、ESP-NETIF L2 TAP インターフェースを使ってデータリンク層にアクセスし、フレームの送受信、非 IP プロトコルの実装、特定の EthType の Ethernet フレームのエコーを行う方法を示します。

    - :example:`protocols/static_ip` は、Wi-Fi をステーションとして構成する方法を示します。固定 IP、ネットマスク、ゲートウェイ、DNS サーバーの設定を含みます。

.. only:: SOC_WIFI_SUPPORTED

Wi-Fi 既定の初期化
^^^^^^^^^^^^^^^^^^

既定インターフェース（softAP やステーションなど）向けの初期化コードとイベントハンドラーの登録は、多くのアプリケーション向けに簡潔な起動コードとするため、別の API で提供されています。

* :cpp:func:`esp_netif_create_default_wifi_sta()`

.. only:: CONFIG_ESP_WIFI_SOFTAP_SUPPORT

    * :cpp:func:`esp_netif_create_default_wifi_ap()`

.. only:: SOC_WIFI_SUPPORTED

    これらの関数は ``esp_netif`` ハンドル、すなわち既定設定で割り当て・構成されたネットワークインターフェースオブジェクトへのポインタを返すことに注意してください。つまり次のとおりです。

    * 作成したオブジェクトは、アプリケーションがネットワークの終了処理を提供する場合、:cpp:func:`esp_netif_destroy_default_wifi()` を使って破棄する必要があります。

    * 作成したハンドルを :cpp:func:`esp_netif_destroy_default_wifi()` で削除しない限り、これらの*既定*インターフェースを複数回作成してはなりません。


.. only:: CONFIG_ESP_WIFI_SOFTAP_SUPPORT

    * Wi-Fi を ``AP+STA`` モードで使う場合、両方のインターフェースを作成する必要があります。例 :example_file:`wifi/softap_sta/main/softap_sta.c` を参照してください。

.. _esp-netif-ip-events:

IP イベント
-----------

:ref:`esp_netif_init` コードの最終セクション（手順 ``5)``）では、2 組のイベントハンドラーを登録します。

* **ネットワークインターフェースドライバーイベント**: これらのイベントは、Wi-Fi ステーションが AP に参加したり切断されたりするなど、ドライバーのライフサイクル状態を通知します。これらのイベントの処理は ESP-NETIF コンポーネントの範囲外です。同じイベントは ESP-NETIF がネットワークインターフェースを望ましい状態に設定するためにも使われることに注意してください。したがって、アプリケーションがドライバーのイベントを使ってネットワークインターフェースの特定の状態を判断する場合、これらのハンドラーはシステムハンドラー（通常はドライバーをインターフェースに接続するとき）の登録**後**に登録する必要があります。そのため、ハンドラー登録は :ref:`esp_netif_init` コードの最終手順で行われます。

* **IP イベント**: これらのイベントは、新しいアドレスが割り当てられたり有効なアドレスが失われたりするなど、IP アドレスの変更を通知します。これらのイベントの具体的な種類は :cpp:type:`ip_event_t` にリストされています。各一般的なインターフェースには、関連する ``GOT_IP`` と ``LOST_IP`` イベントのペアがあります。

ハンドラー登録は、ネットワーク状態の変化が予測不能に起こり得る非同期性のため重要です。イベントハンドラーを登録することで、アプリケーションはこれらの変化に迅速に応答し、ネットワークイベントに適切なアクションを取れます。

.. note::

    IP 喪失イベントはタイマーによってトリガーされます。タイマーは ``CONFIG_ESP_NETIF_LOST_IP_TIMER_ENABLE`` で有効または無効にでき、遅延は ``CONFIG_ESP_NETIF_IP_LOST_TIMER_INTERVAL`` で構成します。タイマーは IP アドレスを失ったときに開始され、構成された間隔後（既定は 120 秒）にイベントが発生します。
    後方互換性のため、間隔を 0 に設定するとタイマーも無効になります。

.. _esp-netif structure:

ESP-NETIF アーキテクチャ
------------------------

.. code-block:: text


                         |          (A) USER CODE                 |
                         |                   Apps                 |
        .................| init            settings        events |
        .                +----------------------------------------+
        .                   .                  |              *
        .                   .                  |              *
    --------+            +================================+   *     +-----------------------+
            |            | new/config      get/set/apps   |   *     | init                  |
            |            |                                |...*.....| Apps (DHCP, SNTP)     |
            |            |--------------------------------|   *     |                       |
      init  |            |                                |****     |                       |
      start |************|  event handler                 |*********|  DHCP                 |
      stop  |            |                                |         |                       |
            |            |--------------------------------|         |                       |
            |            |                                |         |    NETIF              |
      +-----|            |                                |         +-----------------+     |
      | glue|---<----|---|  esp_netif_transmit            |--<------| netif_output    |     |
      |     |        |   |                                |         |                 |     |
      |     |--->----|---|  esp_netif_receive             |-->------| netif_input     |     |
      |     |        |   |                                |         + ----------------+     |
      |     |...<....|...|  esp_netif_free_rx_buffer      |...<.....| packet buffer         |
      +-----|     |  |   |                                |         |                       |
            |     |  |   |                                |         |         (D)           |
      (B)   |     |  |   |              (C)               |         +-----------------------+
    --------+     |  |   +================================+               NETWORK STACK
  NETWORK         |  |           ESP-NETIF
  INTERFACE       |  |
  DRIVER          |  |   +--------------------------------+         +------------------+
                  |  |   |                                |.........| open/close       |
                  |  |   |                                |         |                  |
                  |  -<--| l2tap_write                    |-----<---|  write           |
                  |      |                                |         |                  |
                  ---->--| esp_vfs_l2tap_eth_filter_frame |----->---|  read            |
                         |                                |         |        (A)       |
                         |              (E)               |         +------------------+
                         +--------------------------------+              USER CODE
                                 ESP-NETIF L2 TAP


図におけるデータとイベントの流れ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* ``........``     ユーザーコードから ESP-NETIF およびネットワークインターフェースドライバーへの初期化線

* ``--<--->--``    通信メディアから TCP/IP スタックへ、および逆方向へのデータパケット

* ``********``     ESP-NETIF に集約されたイベントがドライバー、ユーザーコード、ネットワークスタックへ伝播

* ``|``            ユーザー設定と実行時構成

ESP-NETIF の相互作用
^^^^^^^^^^^^^^^^^^^^

A) ユーザーコード、ボイラープレート
'''''''''''''''''''''''''''''''''''

通信メディア用の特定 I/O ドライバー（ネットワークインターフェースドライバー）および構成された TCP/IP ネットワークスタックとのアプリケーション全体の相互作用は、ESP-NETIF API で抽象化され、以下のとおりです。

A) 初期化コード

    1) I/O ドライバーを初期化する
    2) ESP-NETIF の新しいインスタンスを作成し、次で構成する

        * ESP-NETIF 固有のオプション（フラグ、動作、名前）
        * ネットワークスタックのオプション（netif init 関数と input 関数、公開 API ではない）
        * I/O ドライバー固有のオプション（transmit、free rx buffer 関数、I/O ドライバーハンドル）

    3) 上記の手順で作成した ESP-NETIF インスタンスへ I/O ドライバーハンドルを接続する
    4) イベントハンドラーを構成する

        * I/O ドライバーで定義された一般的なインターフェースには既定ハンドラーを使う、またはカスタム動作や新しいインターフェース向けに専用ハンドラーを定義する
        * アプリ関連イベント（IP 喪失や取得など）のハンドラーを登録する

B) ESP-NETIF API を使ったネットワークインターフェースとの相互作用

    1) TCP/IP 関連パラメータ（DHCP、IP など）の取得と設定
    2) IP イベント（接続または切断）の受信
    3) アプリケーションライフサイクルの制御（インターフェースの up または down の設定）


B) ネットワークインターフェースドライバー
'''''''''''''''''''''''''''''''''''''''''

ネットワークインターフェースドライバー（I/O ドライバーまたはメディアドライバーとも呼ばれる）は、ESP-NETIF に関連して次の 2 つの重要な役割を担います。

1) イベントハンドラー: ESP-NETIF との相互作用の動作パターンを定義する（例: Ethernet リンクアップ -> netif を on にする）

2) グルー I/O 層: 入出力関数を ESP-NETIF の transmit、receive、free receive buffer を使うよう適合させる

    * ネットワークスタックからの送信パケットが I/O ドライバーへ渡されるよう、適切な ESP-NETIF オブジェクトへ driver_transmit をインストールする
    * 受信データをネットワークスタックへ渡すために :cpp:func:`esp_netif_receive()` を呼び出す


C) ESP-NETIF
''''''''''''

ESP-NETIF は I/O ドライバーとネットワークスタックの仲介として、両者の間のパケットデータパスを接続します。実行時にドライバーを ESP-NETIF オブジェクトへ接続するインターフェースの一式と、コンパイル時のネットワークスタック構成を提供します。さらに、ネットワークインターフェースのライフサイクルと TCP/IP プロパティを制御する API の一式も提供します。概要として、ESP-NETIF の公開インターフェースは 6 つのグループに分けられます。

1) 初期化 API（ESP-NETIF インスタンスの作成と構成）
2) 入出力 API（I/O ドライバーとネットワークスタック間のデータ受け渡し）
3) イベントまたはアクション API

    * ネットワークインターフェースのライフサイクル管理に使用
    * ESP-NETIF はイベントハンドラー設計の構成要素を提供

4) 基本的なネットワークインターフェースプロパティの setter と getter API
5) ネットワークスタック抽象化 API: TCP/IP スタックとのユーザー相互作用を可能にする

    * インターフェースの up または down の設定
    * DHCP サーバーとクライアント API
    * DNS API
    * :ref:`esp_netif-sntp-api`

6) ドライバー変換ユーティリティ API


D) ネットワークスタック
''''''''''''''''''''''''

ネットワークスタックは公開インターフェースに関してアプリケーションコードと公開的なやり取りをせず、ESP-NETIF API によって完全に抽象化されます。


E) ESP-NETIF L2 TAP インターフェース
''''''''''''''''''''''''''''''''''''

ESP-NETIF L2 TAP インターフェースは、ユーザーアプリケーションからフレームの送受信のためにデータリンク層（OSI/ISO における L2）へアクセスする ESP-IDF の仕組みです。組み込み分野での典型的な用途は、非 IP 関連プロトコル（PTP、Wake on LAN など）の実装です。現在サポートされているのは Ethernet（IEEE 802.3）のみです。L2 TAP の詳細は :ref:`esp_netif_l2tap` を参照してください。

.. _esp_netif_programmer:

ESP-NETIF プログラマーマニュアル
================================

場合によっては、既定どおりにネットワークインターフェースを初期化して使い始め、ローカルネットワークに接続するだけでは不十分です。その場合はプログラミングガイド :doc:`/api-reference/network/esp_netif_programming` を参照してください。

次のユースケースでは、特定の ESP-NETIF API 群を使うことが一般的です。

* :ref:`esp_netif_set_ip`
* :ref:`esp_netif_set_dhcp`
* :ref:`esp_netif-sntp-api`
* :ref:`esp_netif_l2tap`
* :ref:`esp_netif_other_events`
* :ref:`esp_netif_api_reference`

.. _esp_netif_developer:

ESP-NETIF 開発者マニュアル
==========================

場合によっては、アプリケーションが ESP-NETIF のカスタマイズ、カスタムドライバーの登録、さらにはカスタム TCP/IP スタックの使用を必要とします。その場合は :doc:`/api-reference/network/esp_netif_driver` を参照してください。
