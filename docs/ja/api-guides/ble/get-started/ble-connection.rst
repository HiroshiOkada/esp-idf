接続
====

:link_to_translation:`en:[English]`

このドキュメントは、Bluetooth Low Energy （Bluetooth LE）の入門（Getting Started）シリーズの 3 番目のチュートリアルです。接続の手順を短く概観します。そのあと、NimBLE ホスト層スタックに基づく :example:`NimBLE_Connection <bluetooth/ble_get_started/nimble/NimBLE_Connection>` サンプルを使い、ペリフェラルデバイスのコード実装を紹介します。


学習目標
--------

- 接続の基本概念を理解します
- 接続に関するパラメータを学びます
- :example:`NimBLE_Connection <bluetooth/ble_get_started/nimble/NimBLE_Connection>` サンプルのコード構成を調べます


基本概念
--------


接続の開始
^^^^^^^^^^

*Bluetooth Core Specification 5.0 で拡張アドバタイズ機能が導入されたことにより、Legacy ADV と Extended ADV では接続確立の手順にわずかな違いがあります。以下では、Legacy ADV の接続確立手順を例に説明します。*

スキャナーが特定のアドバタイズチャネルでアドバタイズパケットを受信したとき、アドバタイザーがコネクタブルであれば、スキャナーは同じアドバタイズチャネルで接続要求を送れます。アドバタイザーは、*フィルタ受諾リスト* （Filter Accept List）を設定して信頼できないデバイスを除外することも、どのスキャナーからの接続要求でも受け付けることもできます。その後、アドバタイザーはペリフェラルデバイスになり、スキャナーはセントラルデバイスになって、データチャネル上で双方向に通信できます。

:ref:`スキャンリクエストとスキャンレスポンス <scan_request_and_scan_response>` の節で説明したように、アドバタイザーはチャネル上の各アドバタイズ期間のあと、短時間 RX モードに入って、届くかもしれないスキャンリクエストを受信します。実際には、この RX の段階で接続要求も受け付けられます。したがって、スキャナーにとって、接続要求を送れる時間の窓は、スキャンリクエストを送れる時間の窓と似ています。

.. figure:: ../../../../_static/ble/ble-advertiser-rx-connection-request.png
    :align: center
    :scale: 30%
    :alt: 接続の開始

    接続の開始


接続間隔と接続イベント
^^^^^^^^^^^^^^^^^^^^^^

接続中、セントラルデバイスとペリフェラルデバイスは定期的にデータを交換します。このデータ交換の周期を接続間隔（Connection Interval）と呼びます。接続間隔は、最初の接続要求で決まる接続パラメータの 1 つで、その後に変更できます。接続間隔の刻み幅は 1.25 ms で、範囲は 7.5 ms （6 ステップ）から 4.0 s （3200 ステップ）です。

1 回のデータ交換の処理を接続イベント（Connection Event）と呼びます。接続イベントの中では、データパケットの交換が 1 回以上行われることがあります（データ量が多い場合は、分割が必要になることがあります）。データパケットの交換では、まずセントラルデバイスがペリフェラルデバイスへパケットを送り、続いてペリフェラルデバイスがセントラルデバイスへパケットを返します。接続間隔の開始時点で、どちらかがデータを送る必要がなくても、接続を維持するために空のパケットを送らなければなりません。

接続間隔と接続イベントの時間関係は、次の図を参照してください。

.. figure:: ../../../../_static/ble/ble-connection-event-and-connection-interval.png
    :align: center
    :scale: 30%
    :alt: 接続間隔と接続イベント

    接続間隔と接続イベント

接続イベントで大量のデータを送る必要があり、接続イベントの時間が接続間隔を超える場合は、接続イベントを複数のイベントに分割する必要があります。つまり、接続間隔の残り時間で次のパケット交換を完了できない場合、次のパケット交換は次の接続間隔が始まるまで待たなければなりません。

必要なデータ交換の頻度が低い場合は、接続間隔を長めに設定できます。接続間隔のうち、接続イベント以外の時間はデバイスをスリープさせ、消費電力を抑えられます。


接続パラメータ
--------------

先に述べたとおり、接続間隔は接続パラメータであり、初期値は接続要求のなかでセントラルデバイスが指定し、その後の接続で変更できます。接続間隔以外にも、重要な接続パラメータは多数あります。以下では、そのうちの主要なパラメータを説明します。


監視タイムアウト
^^^^^^^^^^^^^^^^

監視タイムアウト（Supervision Timeout）は、成功した 2 つの接続イベントの間に許される最大時間を定義します。成功した接続イベントのあと、監視タイムアウトより長い時間、次の成功した接続イベントがなければ、接続は切断されたとみなされます。このパラメータは、接続状態を維持するうえで重要です。たとえば、一方が突然電源を失ったり、通信範囲の外へ出たりした場合、もう一方はタイムアウトを確認することで、通信リソースを節約するために切断するかどうかを判断できます。


ペリフェラルレイテンシ
^^^^^^^^^^^^^^^^^^^^^^

ペリフェラルレイテンシ（Peripheral Latency）は、送るデータがないときにペリフェラルデバイスがスキップできる接続イベントの最大数を指定します。

このパラメータの目的を理解するため、Bluetooth マウスを例に考えます。ユーザーがキーボードを打っている間、マウスは送るデータを持たないことがあるため、消費電力を抑えるにはデータパケットの送信頻度を下げる方が望ましくなります。逆に、マウスを使っている間は、遅延を最小にするため、できるだけ速くデータを送りたいです。つまり、Bluetooth マウスのデータ送信は、断続的に高頻度になります。接続間隔だけに頼って調整すると、接続間隔を短くすれば消費エネルギーが高くなり、接続間隔を長くすれば遅延が高くなります。

この場面では、ペリフェラルレイテンシの仕組みが適しています。Bluetooth マウスの遅延を下げるには、接続間隔を 10 ms のように小さく設定し、集中して使う間は最大 100 Hz のデータ交換頻度にできます。そのうえでペリフェラルレイテンシを 100 にすると、アイドル時にはデータ交換の頻度を実質的に 1 Hz まで下げられます。この設計では、接続パラメータを調整せずにデータ交換の頻度を変えられ、ユーザー体験を高められます。


最大転送単位
^^^^^^^^^^^^

最大転送単位（Maximum Transmission Unit、MTU）は、1 つの ATT データパケットの最大バイトサイズを指します。MTU パラメータを説明する前に、データチャネルパケットの構造を確認する必要があります。

データチャネルパケットの構造は :ref:`アドバタイズパケット <adv_packet_structure>` と似ていますが、PDU の構造が異なります。データ PDU は、次の 3 つの部分に分けられます。

.. list-table::
    :align: center
    :widths: 10 30 20 40
    :header-rows: 1

    *   -   番号
        -   名前
        -   バイト数
        -   備考
    *   -   1
        -   ヘッダー（Header）
        -   2
        -
    *   -   2
        -   ペイロード（Payload）
        -   0-27 / 0-251
        -   Bluetooth Core Specification 4.2 より前は、最大ペイロードは 27 バイトでした。Bluetooth Core Specification 4.2 では Data Length Extension （DLE）が導入され、最大ペイロードは 251 バイトになりました
    *   -   3
        -   メッセージ完全性検査（Message Integrity Check、MIC）
        -   4
        -   任意

データ PDU のペイロードは、さらに次のように分けられます。

.. list-table::
    :align: center
    :widths: 10 70 20
    :header-rows: 1

    *   -   番号
        -   名前
        -   バイト数
    *   -   1
        -   L2CAP ヘッダー
        -   4
    *   -   2
        -   ATT ヘッダー + ATT データ
        -   0-23 / 0-247

MTU のデフォルト値は 23 バイトです。これは、Bluetooth Core Specification 4.2 より前に、1 つのデータ PDU で運べる ATT データの最大バイトサイズと一致します。

MTU は、140 バイトのように、より大きな値へ設定できます。Bluetooth Core Specification 4.2 より前は、ペイロードで運べる ATT データは最大 23 バイトだったため、完全な ATT データパケットを複数のデータ PDU に分割する必要がありました。Bluetooth Core Specification 4.2 以降は、1 つのデータ PDU で最大 247 バイトの ATT データを運べるため、140 バイトの MTU でも 1 つのデータ PDU に収まります。


実習
----

接続に関する概念を理解したところで、:example:`NimBLE_Connection <bluetooth/ble_get_started/nimble/NimBLE_Connection>` のサンプルコードに進み、NimBLE スタックを使って簡単なペリフェラルデバイスを作る方法を学びましょう。


前提条件
^^^^^^^^

1. {IDF_TARGET_NAME} 開発ボード
2. ESP-IDF の開発環境
3. スマートフォンにインストールした **nRF Connect for Mobile** アプリ

ESP-IDF の開発環境のセットアップがまだ完了していない場合は、:doc:`はじめに <../../../get-started/index>` を参照してください。


実際に試してみましょう
^^^^^^^^^^^^^^^^^^^^^^


ビルドと書き込み
################

このチュートリアルの参照サンプルは :example:`NimBLE_Connection <bluetooth/ble_get_started/nimble/NimBLE_Connection>` です。

次のコマンドで、サンプルのディレクトリへ移動できます。

.. code-block:: shell

    $ cd <ESP-IDF Path>/examples/bluetooth/ble_get_started/nimble/NimBLE_Connection

`<ESP-IDF Path>` は、手元の ESP-IDF フォルダのパスに置き換えてください。その後、VSCode またはお好みの IDE で NimBLE_Connection プロジェクトを開けます。たとえば、コマンドラインでサンプルのディレクトリへ移動したあと、次のコマンドで VSCode からプロジェクトを開けます。

.. code-block:: shell

    $ code .

次に、コマンドラインで ESP-IDF 環境に入り、ターゲットチップを設定します。

.. code-block:: shell

    $ idf.py set-target <chip-name>

次のようなメッセージが表示されます。

.. code-block:: shell

    ...
    -- Configuring done
    -- Generating done
    -- Build files have been written to ...

これらのメッセージは、チップの設定が完了したことを示します。次に、開発ボードをコンピュータに接続し、次のコマンドを実行してファームウェアをビルドし、ボードへ書き込み、{IDF_TARGET_NAME} 開発ボードのシリアル出力を監視します。

.. code-block:: shell

    $ idf.py flash monitor

次のようなメッセージが表示されます。

.. code-block:: shell

    ...
    main_task: Returned from app_main()

表示が終わるまで待ってください。


接続と切断
##########

スマートフォンで **nRF Connect for Mobile** アプリを開き、**SCANNER** タブで下に引いて更新し、下の画像のように NimBLE_CONN デバイスを見つけます。

.. figure:: ../../../../_static/ble/ble-connection-device-list.jpg
    :align: center
    :scale: 30%

    NimBLE_CONN デバイスを見つける

デバイス一覧が長い場合は、キーワード「NimBLE」で絞り込み、NimBLE_CONN デバイスをすばやく見つけることをおすすめします。

:ref:`NimBLE_Beacon <nimble_beacon_details>` と比べると、アドバタイズデータの大半は一致していますが、値が 500 ms の Advertising Interval データが追加されています。**CONNECT** ボタンの下にも、アドバタイズ間隔が約 510 ms と表示されているはずです。

**CONNECT** ボタンをクリックしてデバイスに接続すると、次のようにスマートフォン上で GAP サービスを確認できます。

.. figure:: ../../../../_static/ble/ble-connection-connected.jpg
    :align: center
    :scale: 30%

    NimBLE_CONN デバイスへ接続した状態

このとき、開発ボードの LED も点灯するはずです。**DISCONNECT** をクリックしてデバイスから切断すると、開発ボードの LED は消灯するはずです。

電源インジケータ以外の LED がない開発ボードでは、ログ出力で対応する状態表示を確認できます。


ログ出力の確認
##############

デバイスに接続すると、次のようなログが表示されるはずです。

.. code-block::

    I (36367) NimBLE_Connection: connection established; status=0
    I (36367) NimBLE_Connection: connection handle: 0
    I (36367) NimBLE_Connection: device id address: type=0, value=CE:4E:F7:F9:55:60
    I (36377) NimBLE_Connection: peer id address: type=1, value=7F:BE:AD:66:6F:45
    I (36377) NimBLE_Connection: conn_itvl=36, conn_latency=0, supervision_timeout=500, encrypted=0, authenticated=0, bonded=0

    I (36397) NimBLE: GAP procedure initiated:
    I (36397) NimBLE: connection parameter update; conn_handle=0 itvl_min=36 itvl_max=36 latency=3 supervision_timeout=500 min_ce_len=0 max_ce_len=0
    I (36407) NimBLE:

    I (37007) NimBLE_Connection: connection updated; status=0
    I (37007) NimBLE_Connection: connection handle: 0
    I (37007) NimBLE_Connection: device id address: type=0, value=CE:4E:F7:F9:55:60
    I (37007) NimBLE_Connection: peer id address: type=1, value=7F:BE:AD:66:6F:45
    I (37017) NimBLE_Connection: conn_itvl=36, conn_latency=3, supervision_timeout=500, encrypted=0, authenticated=0, bonded=0

ログの第 1 部は、接続が確立したときにデバイスが出力する接続情報です。接続ハンドル、デバイスとスマートフォンの両方の Bluetooth アドレス、および接続パラメータが含まれます。ここで `conn_itvl` は接続間隔、`conn_latency` はペリフェラルレイテンシ、`supervision_timeout` は接続タイムアウトのパラメータです。その他のパラメータは、ここでは一旦無視して構いません。

第 2 部は、デバイスが接続パラメータの更新を開始し、ペリフェラルレイテンシを 3 に設定するよう要求したことを示します。

ログの第 3 部は、更新後の接続情報です。ペリフェラルレイテンシが 3 に更新され、他の接続パラメータは変わっていないことが分かります。

デバイスが切断すると、次のようなログが表示されるはずです。

.. code-block::

    I (63647) NimBLE_Connection: disconnected from peer; reason=531
    I (63647) NimBLE: GAP procedure initiated: advertise;
    I (63647) NimBLE: disc_mode=2
    I (63647) NimBLE:  adv_channel_map=0 own_addr_type=0 adv_filter_policy=0 adv_itvl_min=800 adv_itvl_max=801
    I (63657) NimBLE:

    I (63657) NimBLE_Connection: advertising started!

接続が終了したときに、デバイスが切断理由を出力し、その後再びアドバタイズを開始していることが分かります。


コードの詳細
------------


プロジェクト構成の概要
^^^^^^^^^^^^^^^^^^^^^^

.. _nimble_connection_project_structure:

:example:`NimBLE_Connection <bluetooth/ble_get_started/nimble/NimBLE_Connection>` のルートディレクトリ構成は、:ref:`NimBLE_Beacon <nimble_beacon_project_structure>` と同じです。ただし、ファームウェアをビルドしたあと、ルートに `managed_components` ディレクトリが追加されていることがあります。ここには、ファームウェアの構築中に自動で取り込まれる依存関係が入ります。この場合は、開発ボードの LED を制御する `led_strip` コンポーネントです。この依存関係は `main/idf_component.yml` ファイルで参照されています。

さらに、`main` フォルダには LED 制御に関するソースコードが追加されています。


プログラムの動作の概要
^^^^^^^^^^^^^^^^^^^^^^

.. _nimble_connection_program_behavior:

このサンプルの動作は、おおむね :ref:`NimBLE_Beacon <nimble_beacon_program_behavior>` と一致しています。主な違いは、アドバタイズモードに入ったあと、スキャナーからのスキャンリクエストを受け付け、接続状態に入れることです。さらに、コールバック関数 `gap_event_handler` を使って接続イベントを処理し、接続が確立したら LED を点灯し、接続が終了したら消灯する、といった応答をします。

エントリ関数
^^^^^^^^^^^^


.. _nimble_connection_entry_point:

このサンプルのエントリ関数は、:ref:`NimBLE_Beacon <nimble_beacon_entry_point>` とほぼ同じです。違いは、NVS Flash を初期化する前に `led_init` 関数を呼び出して LED を初期化する点です。


アドバタイズの開始
^^^^^^^^^^^^^^^^^^

アドバタイズを開始する手順は、おおむね :ref:`NimBLE_Beacon <nimble_beacon_start_advertising>` と似ていますが、注意する点があります。

まず、スキャンレスポンスにアドバタイズ間隔のパラメータを追加しています。アドバタイズ間隔を 500 ms にしたいのですが、アドバタイズ間隔の単位は 0.625 ms なので、`0x320` に設定する必要があります。ただし NimBLE は単位変換マクロ `BLE_GAP_ADV_ITVL_MS` を提供しており、次のように手計算を避けられます。

.. code-block:: C

    static void start_advertising(void) {
        ...

        /* Set advertising interval */
        rsp_fields.adv_itvl = BLE_GAP_ADV_ITVL_MS(500);
        rsp_fields.adv_itvl_is_present = 1;

        ...
    }

次に、デバイスをコネクタブルにしたいので、アドバタイズモードをノンコネクタブルからコネクタブルへ変更する必要があります。また、スキャンレスポンスに設定したアドバタイズ間隔のパラメータは、他のデバイスへ知らせるだけであり、実際のアドバタイズ間隔には影響しません。効果を持たせるには、このパラメータをアドバタイズパラメータ構造体に設定する必要があります。ここでは、アドバタイズ間隔の最小値と最大値を、それぞれ 500 ms と 510 ms に設定します。最後に、コールバック関数 `gap_event_handler` で GAP イベントを処理したいので、アドバタイズを開始する API `ble_gap_adv_start` へこのコールバックを渡します。関連するコードは次のとおりです。

.. code-block:: C

    static void start_advertising(void) {
        ...

        /* Undirected connectable and general discoverable advertising */
        adv_params.conn_mode = BLE_GAP_CONN_MODE_UND;
        adv_params.disc_mode = BLE_GAP_DISC_MODE_GEN;

        /* Set advertising interval */
        adv_params.itvl_min = BLE_GAP_ADV_ITVL_MS(500);
        adv_params.itvl_max = BLE_GAP_ADV_ITVL_MS(510);

        /* Start advertising */
        rc = ble_gap_adv_start(own_addr_type, NULL, BLE_HS_FOREVER, &adv_params,
                            gap_event_handler, NULL);
        if (rc != 0) {
            ESP_LOGE(TAG, "failed to start advertising, error code: %d", rc);
            return;
        }
        ESP_LOGI(TAG, "advertising started!");

        ...
    }

`ble_gap_adv_start` の戻り値が 0 のとき、デバイスはアドバタイズの開始に成功しています。その後、NimBLE プロトコルスタックは、GAP イベントが発生するたびに `gap_event_handler` コールバック関数を呼び出し、対応する GAP イベントを渡します。

GAP イベントの処理
^^^^^^^^^^^^^^^^^^

このサンプルでは、次の 3 種類の GAP イベントを処理します。

- 接続イベント `BLE_GAP_EVENT_CONNECT`
- 切断イベント `BLE_GAP_EVENT_DISCONNECT`
- 接続更新イベント `BLE_GAP_EVENT_CONN_UPDATE`


接続イベントは、接続が正常に確立したとき、または接続の試行が失敗したときに発生します。接続に失敗した場合は、アドバタイズを再開します。接続に成功した場合は、接続情報をログに出力し、LED を点灯し、ペリフェラルレイテンシのパラメータを 3 に設定する接続パラメータ更新を開始します。コードは次のとおりです。

.. code-block:: C

    static int gap_event_handler(struct ble_gap_event *event, void *arg) {
        /* Local variables */
        int rc = 0;
        struct ble_gap_conn_desc desc;

        /* Handle different GAP event */
        switch (event->type) {

        /* Connect event */
        case BLE_GAP_EVENT_CONNECT:
            /* A new connection was established or a connection attempt failed. */
            ESP_LOGI(TAG, "connection %s; status=%d",
                    event->connect.status == 0 ? "established" : "failed",
                    event->connect.status);

            /* Connection succeeded */
            if (event->connect.status == 0) {
                /* Check connection handle */
                rc = ble_gap_conn_find(event->connect.conn_handle, &desc);
                if (rc != 0) {
                    ESP_LOGE(TAG,
                            "failed to find connection by handle, error code: %d",
                            rc);
                    return rc;
                }

                /* Print connection descriptor and turn on the LED */
                print_conn_desc(&desc);
                led_on();

                /* Try to update connection parameters */
                struct ble_gap_upd_params params = {.itvl_min = desc.conn_itvl,
                                                    .itvl_max = desc.conn_itvl,
                                                    .latency = 3,
                                                    .supervision_timeout =
                                                        desc.supervision_timeout};
                rc = ble_gap_update_params(event->connect.conn_handle, &params);
                if (rc != 0) {
                    ESP_LOGE(
                        TAG,
                        "failed to update connection parameters, error code: %d",
                        rc);
                    return rc;
                }
            }
            /* Connection failed, restart advertising */
            else {
                start_advertising();
            }
            return rc;

        ...
        }

        return rc;
    }

切断イベントは、どちらか一方が接続を切断したときに発生します。このとき、切断理由をログに出力し、LED を消灯し、アドバタイズを再開します。コードは次のとおりです。

.. code-block:: C

    static int gap_event_handler(struct ble_gap_event *event, void *arg) {
        ...

        /* Disconnect event */
        case BLE_GAP_EVENT_DISCONNECT:
            /* A connection was terminated, print connection descriptor */
            ESP_LOGI(TAG, "disconnected from peer; reason=%d",
                    event->disconnect.reason);

            /* Turn off the LED */
            led_off();

            /* Restart advertising */
            start_advertising();
            return rc;

        ...
    }

接続更新イベントは、接続パラメータが更新されたときに発生します。このとき、更新後の接続情報をログに出力します。コードは次のとおりです。

.. code-block:: C

    static int gap_event_handler(struct ble_gap_event *event, void *arg) {
        ...

        /* Connection parameters update event */
        case BLE_GAP_EVENT_CONN_UPDATE:
            /* The central has updated the connection parameters. */
            ESP_LOGI(TAG, "connection updated; status=%d",
                    event->conn_update.status);

            /* Print connection descriptor */
            rc = ble_gap_conn_find(event->conn_update.conn_handle, &desc);
            if (rc != 0) {
                ESP_LOGE(TAG, "failed to find connection by handle, error code: %d",
                        rc);
                return rc;
            }
            print_conn_desc(&desc);
            return rc;

        ...
    }


まとめ
------

このチュートリアルでは、接続の基本概念と、:example:`NimBLE_Connection <bluetooth/ble_get_started/nimble/NimBLE_Connection>` サンプルを使って NimBLE ホストスタックで Bluetooth LE のペリフェラルデバイスを作る方法を学びました。

サンプル内のパラメータを変更し、ログ出力の結果を観察してみてください。たとえば、ペリフェラルレイテンシや接続タイムアウトのパラメータを変え、変更によって接続更新イベントが発生するかを確認できます。
