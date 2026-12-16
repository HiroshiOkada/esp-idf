OpenThread
==============

:link_to_translation:`en:[English]`

`OpenThread <https://github.com/openthread/openthread>`_ は、802.15.4 の MAC 層上で動作する IP スタックです。メッシュネットワークと低消費電力を特徴とします。

OpenThread スタックの動作モード
-----------------------------------

Espressif のチップでは、OpenThread を次のモードで動作させることができます。

スタンドアロンノード
++++++++++++++++++++++++

OpenThread スタック全体とアプリケーション層が、同じチップ上で動作します。このモードは、ESP32-H2、ESP32-C6、ESP32-C5 など、802.15.4 無線を備えたチップで利用できます。

無線コプロセッサ（RCP）
+++++++++++++++++++++++++++

チップは、OpenThread の IP スタックを実行する別のホストに接続されます。ホストに代わって 802.15.4 パケットを送受信します。このモードは、ESP32-H2 や ESP32-C6 など、802.15.4 無線を備えたチップで利用できます。チップとホストをつなぐトランスポートには、SPI または UART を使えます。遅延を抑えるため、トランスポートには SPI を使うことを推奨します。

OpenThread ホスト
+++++++++++++++++++++

802.15.4 無線を持たないチップは、RCP に接続し、ホストモードで OpenThread を動作させることができます。このモードでは、ESP32、ESP32-S2、ESP32-S3、ESP32-C3 などの Wi-Fi チップで OpenThread を利用できます。次の図は、それぞれのモードでデバイスがどのように動作するかを示します。

.. blockdiag::
    :caption: OpenThread のデバイスモード
    :align: center

    blockdiag openthread-device-modes {

        # global attributes
        node_height = 90;
        node_width = 220;
        span_width = 100
        default_shape = roundedbox;
        default_group_color = none;

        # node labels
        HOST_NODE [label="OpenThread \nhost\n(ESP32)", fontsize=14];
        RCP [label="Radio \nCo-Processor\n(ESP32-H2)", fontsize=14];
        STANDALONE [label="Standalone \nnode\n (ESP32-H2)", fontsize=14];

        # node connections + labels
        RCP -> STANDALONE [label="15.4 radio", dir=both, style=dashed];

        # arrange nodes vertically
        group {
           orientation = portrait;
           HOST_NODE -> RCP [label="SPI", dir=both];
        }
    }

OpenThread アプリケーションの書き方
---------------------------------------

OpenThread の例 :example:`openthread/ot_cli` は、アプリケーションを書き始める際のよい出発点です。OpenThread の基本的な初期化と、ソケットを使った単純なサーバーおよびクライアントを示します。

OpenThread を初期化する前
+++++++++++++++++++++++++++++

- s1.1: メインタスクは :cpp:func:`esp_vfs_eventfd_register` を呼び出して、eventfd 仮想ファイルシステムを初期化します。eventfd ファイルシステムは、OpenThread ドライバーでのタスク通知に使われます。

- s1.2: メインタスクは :cpp:func:`nvs_flash_init` を呼び出して、Thread のネットワークデータを保存する NVS を初期化します。

- s1.3: **任意**。メインタスクは、Thread 用のネットワークインターフェースを作成する場合にのみ :cpp:func:`esp_netif_init` を呼び出します。

- s1.4: メインタスクは :cpp:func:`esp_event_loop_create` を呼び出して、システムイベントタスクを作成し、アプリケーションイベントのコールバック関数を初期化します。

OpenThread スタックの初期化
+++++++++++++++++++++++++++++++

- s2.1: :cpp:func:`esp_openthread_init` を呼び出して、OpenThread スタックを初期化します。

OpenThread ネットワークインターフェースの初期化
+++++++++++++++++++++++++++++++++++++++++++++++++++

この段階全体は **任意** であり、アプリケーションが Thread 用のネットワークインターフェースを作成する場合にのみ必要です。

- s3.1: ``ESP_NETIF_DEFAULT_OPENTHREAD`` を指定して :cpp:func:`esp_netif_new` を呼び出し、インターフェースを作成します。
- s3.2: :cpp:func:`esp_openthread_netif_glue_init` を呼び出して、OpenThread インターフェースのハンドラを作成します。
- s3.3: :cpp:func:`esp_netif_attach` を呼び出して、ハンドラをインターフェースにアタッチします。

OpenThread のメインループ
+++++++++++++++++++++++++++++

- s4.3: :cpp:func:`esp_openthread_launch_mainloop` を呼び出して、OpenThread のメインループを起動します。なお、これはビジーループであり、OpenThread スタックが終了するまで戻りません。

OpenThread API の呼び出し
+++++++++++++++++++++++++++++

OpenThread の API はスレッドセーフではありません。他のタスクから OpenThread の API を呼び出すときは、:cpp:func:`esp_openthread_lock_acquire` でロックを取得し、その後 :cpp:func:`esp_openthread_lock_release` でロックを解放してください。

終了処理
++++++++++++

OpenThread スタックを終了処理するには、次の手順が必要です。

- ネットワークインターフェースを作成している場合は、:cpp:func:`esp_netif_destroy` と :cpp:func:`esp_openthread_netif_glue_deinit` を呼び出して、OpenThread のネットワークインターフェースを終了処理します。
- :cpp:func:`esp_openthread_deinit` を呼び出して、OpenThread スタックを終了処理します。


OpenThread のマクロ定義
---------------------------

OpenThread プロトコルスタックでは、機能を有効にしたりパラメータを設定したりするために、マクロを定義するのが一般的です。ユーザーはマクロの値を定義することで、特定の機能を有効または無効にしたり、パラメータを調整したりできます。ESP は、OpenThread のマクロを定義するために次の方法を提供します。

- 設定メニュー ``menuconfig`` を使う場合: 一部のマクロは Kconfig ファイルに対応付けられており、``idf.py menuconfig → Component config → OpenThread`` から設定できます。機能の有効化や無効化、および関連するパラメータの設定ができます。
- ユーザー定義のヘッダーファイルを使う場合: ユーザーはカスタムヘッダーファイルを作成し、``idf.py menuconfig → Component config → OpenThread → Thread Extended Features → Use a header file defined by customer`` で有効にできます。カスタムヘッダーファイルの優先度は、``menuconfig`` に次ぐものです。
- ``openthread-core-esp32x-xxx-config.h`` で設定する場合: 一部のマクロは、OpenThread のプライベートヘッダーファイルでデフォルト値が設定されています。これらは現在 ``menuconfig`` からは変更できませんが、ユーザー定義のヘッダーファイルからは変更できます。
- OpenThread スタックのデフォルト設定を使う場合: その他のマクロは、OpenThread スタックで定義されるときにデフォルト値が割り当てられます。

.. note::

    上記の設定方法の優先度は、高いものから順に次のとおりです。設定メニュー → ユーザー定義のヘッダーファイル → openthread-core-esp32x-xxx-config.h → OpenThread スタックのデフォルト設定

OpenThread ボーダールーター
-------------------------------

OpenThread ボーダールーターは、Thread ネットワークを他の IP ネットワークと接続します。IPv6 接続、サービス登録、コミッショニングの機能を提供します。

ESP チップで OpenThread ボーダールーターを起動するには、RCP を ESP32 などの Wi-Fi 対応チップに接続する必要があります。

初期化の際に :cpp:func:`esp_openthread_border_router_init` を呼び出すと、ボーダールーティングの機能がすべて起動します。

ボーダールーターの詳細は、:example:`openthread/ot_br` の例と README を参照してください。

Thread 認証
---------------

継承による Thread 認証については、:doc:`Thread 認証 <ot-certification>` を参照してください。

.. toctree::
    :maxdepth: 1

    ot-certification
