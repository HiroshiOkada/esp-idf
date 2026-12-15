ESP-WIFI-MESH プログラミングガイド
==================================

:link_to_translation:`en:[English]`

本書は ESP-WIFI-MESH のプログラミングガイドで、API リファレンスとコード例を含みます。次の構成に分かれています。

1. :ref:`mesh-programming-model`

2. :ref:`mesh-writing-mesh-application`

3. :ref:`mesh-self-organized-behavior`

4. :ref:`mesh-application-examples`

5. :ref:`mesh-api-reference`

ESP-WIFI-MESH プロトコルに関するドキュメントは、:doc:`ESP-WIFI-MESH API ガイド <../../api-guides/esp-wifi-mesh>` を参照してください。ESP-WIFI-MESH 開発フレームワークの詳細は、`ESP-WIFI-MESH Development Framework <https://github.com/espressif/esp-mdf>`_ を参照してください。


.. ---------------------- ESP-WIFI-MESH Programming Model --------------------------

.. _mesh-programming-model:

ESP-WIFI-MESH プログラミングモデル
----------------------------------

ソフトウェアスタック
^^^^^^^^^^^^^^^^^^^^

ESP-WIFI-MESH ソフトウェアスタックは Wi-Fi ドライバー/FreeRTOS の上に構築され、場合によっては（ルートノードなど）LwIP スタックを使用します。次の図は ESP-WIFI-MESH ソフトウェアスタックを示します。

.. _mesh-going-to-software-stack:

.. figure:: ../../../_static/mesh-software-stack.png
    :align: center
    :alt: ESP-WIFI-MESH Software Stack
    :figclass: align-center

    ESP-WIFI-MESH ソフトウェアスタック

.. _mesh-events:

システムイベント
^^^^^^^^^^^^^^^^

アプリケーションは **ESP-WIFI-MESH イベント** 経由で ESP-WIFI-MESH とやり取りします。ESP-WIFI-MESH は Wi-Fi スタックの上に構築されているため、**Wi-Fi イベントタスク** 経由で Wi-Fi ドライバーとやり取りすることもできます。次の図は、ESP-WIFI-MESH アプリケーションにおける各種システムイベントのインターフェースを示します。

.. figure:: ../../../_static/mesh-events-delivery.png
    :align: center
    :alt: ESP-WIFI-MESH System Events Delivery
    :figclass: align-center

    ESP-WIFI-MESH システムイベントの配信

:cpp:type:`mesh_event_id_t` は ESP-WIFI-MESH で起こり得るすべてのイベントを定義し、親/子の接続/切断などを示します。ESP-WIFI-MESH イベントを使う前に、アプリケーションは既定のイベントタスクへ :cpp:func:`esp_event_handler_register` で **メッシュイベントハンドラー** を登録する必要があります。登録するメッシュイベントハンドラーには、アプリケーションに関係する各 ESP-WIFI-MESH イベントのハンドラーが含まれます。

メッシュイベントの典型的な用途として、:cpp:enumerator:`MESH_EVENT_PARENT_CONNECTED` や :cpp:enumerator:`MESH_EVENT_CHILD_CONNECTED` を使い、ノードがそれぞれ上流および下流のデータ送信を開始できるタイミングを示します。同様に、:cpp:enumerator:`IP_EVENT_STA_GOT_IP` と :cpp:enumerator:`IP_EVENT_STA_LOST_IP` は、ルートノードが外部 IP ネットワークへデータを送れる/送れないタイミングを示せます。

.. warning::

    自律組織化モードで ESP-WIFI-MESH を使う場合、Wi-Fi API を呼び出さないようにしてください。自律組織化モードは内部で接続/切断/スキャンなどの Wi-Fi API を呼びます。**アプリケーションからの Wi-Fi 呼び出し（Wi-Fi イベントのコールバックやハンドラーからの呼び出しを含む）は、ESP-WIFI-MESH の自律組織化動作と干渉する可能性があります** 。そのため、:cpp:func:`esp_mesh_start` の呼び出し後から :cpp:func:`esp_mesh_stop` の呼び出し前まで、Wi-Fi API を呼び出さないでください。

LwIP と ESP-WIFI-MESH
^^^^^^^^^^^^^^^^^^^^^

アプリケーションは LwIP スタックを経由せずに ESP-WIFI-MESH スタックに直接アクセスできます。LwIP スタックはルートノードが外部 IP ネットワークとデータを送受信するときだけ必要です。ただし、どのノードも（自動ルート選択により）ルートノードになり得るため、各ノードは LwIP スタックを初期化する必要があります。

**ルートになり得る各ノードは** :cpp:func:`esp_netif_init` ** を呼び出して LwIP を初期化する必要があります**。非ルートノードの LwIP へのアクセスを防ぐため、アプリケーションは esp_netif API でネットワークインターフェースを作成または登録しないでください。


    ESP-WIFI-MESH ではルートノードがルーターに接続されている必要があります。ノードがルートになった場合、**対応するハンドラーは DHCP クライアントサービスを開始し、直ちに IP アドレスを取得する必要があります** 。そうすると、他のノードが外部 IP ネットワークとのパケット送受信を開始できます。ただし固定 IP 設定を使う場合は、この手順は不要です。


.. ---------------------- Writing a Mesh Application --------------------------

.. _mesh-writing-mesh-application:

ESP-WIFI-MESH アプリケーションの作成
------------------------------------

ESP-WIFI-MESH を開始する前提条件は、LwIP と Wi-Fi を初期化することです。ESP-WIFI-MESH 自体を初期化する前に必要な手順を、次のコードスニペットで示します。

.. code-block:: c

    ESP_ERROR_CHECK(esp_netif_init());

    /*  event initialization */
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    /*  Wi-Fi initialization */
    wifi_init_config_t config = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&config));
    /*  register IP events handler */
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &ip_event_handler, NULL));
    ESP_ERROR_CHECK(esp_wifi_set_storage(WIFI_STORAGE_FLASH));
    ESP_ERROR_CHECK(esp_wifi_start());

LwIP と Wi-Fi を初期化した後、ESP-WIFI-MESH ネットワークを稼働させる手順は次の 3 段階にまとめられます。

1. :ref:`mesh-initialize-mesh`
2. :ref:`mesh-configuring-mesh`
3. :ref:`mesh-start-mesh`

.. _mesh-initialize-mesh:

メッシュの初期化
^^^^^^^^^^^^^^^^

ESP-WIFI-MESH を初期化するコードスニペットは次のとおりです。

.. code-block:: c

    /*  mesh initialization */
    ESP_ERROR_CHECK(esp_mesh_init());
    /*  register mesh events handler */
    ESP_ERROR_CHECK(esp_event_handler_register(MESH_EVENT, ESP_EVENT_ANY_ID, &mesh_event_handler, NULL));

.. _mesh-configuring-mesh:

ESP-WIFI-MESH ネットワークの構成
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. todo - Add note about unified configuration

ESP-WIFI-MESH は :cpp:func:`esp_mesh_set_config` で構成し、引数は :cpp:type:`mesh_cfg_t` 構造体で渡します。構造体には ESP-WIFI-MESH を構成する次のパラメータが含まれます。


.. list-table::
   :header-rows: 1
   :widths: 15 25

   * - パラメータ
     - 説明

   * - Channel
     - 1 から 14 の範囲

   * - Mesh ID
     - ESP-WIFI-MESH ネットワークの ID。:cpp:type:`mesh_addr_t` を参照

   * - Router
     - ルーター構成。:cpp:type:`mesh_router_t` を参照

   * - Mesh AP
     - メッシュ AP 構成。:cpp:type:`mesh_ap_cfg_t` を参照

   * - Crypto Functions
     - メッシュ IE 用の暗号関数。:cpp:type:`mesh_crypto_funcs_t` を参照


ESP-WIFI-MESH を構成するコードスニペットは次のとおりです。

.. code-block:: c

    /* Enable the Mesh IE encryption by default */
    mesh_cfg_t cfg = MESH_INIT_CONFIG_DEFAULT();
    /* mesh ID */
    memcpy((uint8_t *) &cfg.mesh_id, MESH_ID, 6);
    /* channel (must match the router's channel) */
    cfg.channel = CONFIG_MESH_CHANNEL;
    /* router */
    cfg.router.ssid_len = strlen(CONFIG_MESH_ROUTER_SSID);
    memcpy((uint8_t *) &cfg.router.ssid, CONFIG_MESH_ROUTER_SSID, cfg.router.ssid_len);
    memcpy((uint8_t *) &cfg.router.password, CONFIG_MESH_ROUTER_PASSWD,
           strlen(CONFIG_MESH_ROUTER_PASSWD));
    /* mesh softAP */
    cfg.mesh_ap.max_connection = CONFIG_MESH_AP_CONNECTIONS;
    memcpy((uint8_t *) &cfg.mesh_ap.password, CONFIG_MESH_AP_PASSWD,
           strlen(CONFIG_MESH_AP_PASSWD));
    ESP_ERROR_CHECK(esp_mesh_set_config(&cfg));

.. _mesh-start-mesh:

メッシュの開始
^^^^^^^^^^^^^^

ESP-WIFI-MESH を開始するコードスニペットは次のとおりです。

.. code-block:: c

    /* mesh start */
    ESP_ERROR_CHECK(esp_mesh_start());

ESP-WIFI-MESH 開始後、アプリケーションは ESP-WIFI-MESH イベントを監視し、ネットワークに接続したタイミングを確認する必要があります。接続後は、:cpp:func:`esp_mesh_send` と :cpp:func:`esp_mesh_recv` で ESP-WIFI-MESH ネットワーク上のパケット送受信を開始できます。


.. --------------------- ESP-WIFI-MESH Application Examples ------------------------

.. _mesh-self-organized-behavior:

自律組織化ネットワーク
----------------------

自律組織化ネットワークは、ノードが自律的にスキャン/選択/接続/再接続して他ノードやルーターとつながる ESP-WIFI-MESH の機能です。トポロジや条件が動的に変化してもネットワークが自律的に維持され、高い自律性で動作します。自律組織化が有効なとき、ESP-WIFI-MESH ネットワーク内のノードは次を自律的に実行できます。

- ルートノードの選択または選出（:ref:`mesh-building-a-network` の **Automatic Root Node Selection** を参照）
- 優先親ノードの選択（:ref:`mesh-building-a-network` の **Parent Node Selection** を参照）
- 切断検出時の自動再接続（:ref:`mesh-managing-a-network` の **Intermediate Parent Node Failure** を参照）

自律組織化が有効なとき、ESP-WIFI-MESH スタックは内部で Wi-Fi API を呼び出します。したがって、**自律組織化が有効な間はアプリケーション層から Wi-Fi API を呼び出さないでください。そうすると ESP-WIFI-MESH と干渉する恐れがあります** 。

自律組織化ネットワークの切り替え
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

自律組織化は、:cpp:func:`esp_mesh_set_self_organized` を実行時に有効または無効にできます。この関数には次の 2 つのパラメータがあります。

- ``bool enable`` は自律組織化を有効にするか無効にするかを指定します。

- ``bool select_parent`` は、自律組織化を有効にするときに新しい親ノードを選択するかを指定します。新しい親の選択は、ノード種別と現在の状態によって効果が異なります。自律組織化を無効にするときはこのパラメータは使われません。

自律組織化ネットワークの無効化
""""""""""""""""""""""""""""""

自律組織化を無効にするコードスニペットは次のとおりです。

.. code-block:: c

    //Disable self-organized networking
    esp_mesh_set_self_organized(false, false);

ESP-WIFI-MESH は自律組織化を無効にするとき、ノードの現在の Wi-Fi 状態を維持しようとします。

- 以前に他ノードに接続していた場合、接続は維持されます。
- 以前に切断され親ノードまたはルーターをスキャンしていた場合、スキャンは停止します。
- 以前に親またはルーターへ再接続しようとしていた場合、再接続は停止します。

自律組織化ネットワークの有効化
""""""""""""""""""""""""""""""

ESP-WIFI-MESH は自律組織化を有効にするとき、ノードの現在の Wi-Fi 状態を維持しようとします。ただし、ノード種別や新しい親を選ぶかどうかにより、Wi-Fi 状態は変わることがあります。自律組織化を有効にしたときの効果を次の表に示します。

.. list-table::
   :header-rows: 1
   :widths: 14 14 68

   * - Select Parent
     - Is Root Node
     - 効果

   * - N
     - N
     - | すでに親に接続しているノードは接続を維持します。
       | 以前に親をスキャンしていたノードはスキャンを停止します。:cpp:func:`esp_mesh_connect` を呼び出して再開してください。

   * - N
     - Y
     - | すでにルーターに接続しているルートノードは接続を維持します。
       | ルーターから切断されているルートノードは、:cpp:func:`esp_mesh_connect` で再接続する必要があります。

   * - Y
     - N
     - | 親のないノードは自動的に優先親を選び接続します。
       | すでに親に接続しているノードは切断し、優先親を選び直して接続します。

   * - Y
     - Y
     - ルートノードが親に接続するにはルートの役割を放棄する必要があるため、ルートはルーターとすべての子から切断し、優先親を選んで接続します。


自律組織化を有効にするコードスニペットは次のとおりです。

.. code-block:: c

    //Enable self-organized networking and select a new parent
    esp_mesh_set_self_organized(true, true);

    ...

    //Enable self-organized networking and manually reconnect
    esp_mesh_set_self_organized(true, false);
    esp_mesh_connect();


Wi-Fi API の呼び出し
^^^^^^^^^^^^^^^^^^^^

ESP-WIFI-MESH 利用中にアプリケーションが直接 Wi-Fi API を呼びたい場合があります。例えば近隣 AP を手動スキャンする場合です。ただし、**Wi-Fi API を呼ぶ前に自律組織化を無効にする必要があります** 。そうしないと ESP-WIFI-MESH スタックが Wi-Fi API を呼び、アプリケーションの呼び出しと干渉する可能性があります。

したがって、Wi-Fi API の呼び出しは、自律組織化を無効/有効にする :cpp:func:`esp_mesh_set_self_organized` の呼び出しの間に置いてください。ESP-WIFI-MESH 利用中に :cpp:func:`esp_wifi_scan_start` を安全に呼ぶ例は次のとおりです。

.. code-block:: c

    //Disable self-organized networking
    esp_mesh_set_self_organized(0, 0);

    //Stop any scans already in progress
    esp_wifi_scan_stop();
    //Manually start scan. Will automatically stop when run to completion
    esp_wifi_scan_start();

    //Process scan results

    ...

    //Re-enable self-organized networking if still connected
    esp_mesh_set_self_organized(1, 0);

    ...

    //Re-enable self-organized networking if non-root and disconnected
    esp_mesh_set_self_organized(1, 1);

    ...

    //Re-enable self-organized networking if root and disconnected
    esp_mesh_set_self_organized(1, 0);  //Do not select new parent
    esp_mesh_connect();                 //Manually reconnect to router


.. --------------------- ESP-WIFI-MESH Application Examples ------------------------

.. _mesh-application-examples:

アプリケーション例
------------------

- :example:`mesh/internal_communication` は、メッシュ API でメッシュネットワークを構築・構成・開始し、イベントを処理してネットワーク全体でメッセージを送受信する方法を示します。

- :example:`mesh/ip_internal_network` は、メッシュで IP 対応サブネットワークを作成する方法を示します。すべてのノードが IP と内部メッシュ層を MQTT ブローカーへ公開し、内部通信を使います。

- :example:`mesh/manual_networking` は、ESP-MESH で親候補をスキャンし、適切な親を選び、ネットワーク設定を構成してメッシュネットワークを手動構成する方法を示します。

.. ------------------------- ESP-WIFI-MESH API Reference ---------------------------

.. _mesh-api-reference:

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp-wifi-mesh.html>`_
