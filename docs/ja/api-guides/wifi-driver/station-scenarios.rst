ステーションのシナリオ
======================

:link_to_translation:`en:[English]`

.. _wifi-station-general-scenario:

{IDF_TARGET_NAME} Wi-Fi ステーションの一般的なシナリオ
------------------------------------------------------

以下は、ステーションモードにおける複数の小シナリオを含む「大きなシナリオ」です。

.. seqdiag::
    :caption: ステーションモードにおける Wi-Fi イベントシナリオの例
    :align: center

    seqdiag sample-scenarios-station-mode {
        activation = none;
        node_width = 80;
        node_height = 60;
        edge_length = 140;
        span_height = 5;
        default_shape = roundedbox;
        default_fontsize = 12;

        MAIN_TASK  [label = "Main\ntask"];
        APP_TASK   [label = "App\ntask"];
        EVENT_TASK [label = "Event\ntask"];
        LwIP_TASK  [label = "LwIP\ntask"];
        WIFI_TASK  [label = "Wi-Fi\ntask"];

        === 1. 初期化フェーズ ===
        MAIN_TASK  ->  LwIP_TASK   [label="1.1> LwIP の作成／初期化"];
        MAIN_TASK  ->  EVENT_TASK  [label="1.2> イベントの作成／初期化"];
        MAIN_TASK  ->  WIFI_TASK   [label="1.3> Wi-Fi の作成／初期化"];
        MAIN_TASK  ->  APP_TASK    [label="1.4> アプリタスクの作成"];
        === 2. 設定フェーズ ===
        MAIN_TASK  ->  WIFI_TASK   [label="2> Wi-Fi の設定"];
        === 3. 起動フェーズ ===
        MAIN_TASK  ->  WIFI_TASK   [label="3.1> Wi-Fi の起動"];
        EVENT_TASK <-  WIFI_TASK   [label="3.2> WIFI_EVENT_STA_START"];
        APP_TASK   <-  EVENT_TASK  [label="3.3> WIFI_EVENT_STA_START"];
        === 4. 接続フェーズ ===
        APP_TASK   ->  WIFI_TASK   [label="4.1> Wi-Fi への接続"];
        EVENT_TASK <-  WIFI_TASK   [label="4.2> WIFI_EVENT_STA_CONNECTED"];
        APP_TASK   <- EVENT_TASK   [label="4.3> WIFI_EVENT_STA_CONNECTED"];
        === 5. IP 取得フェーズ ===
        EVENT_TASK ->  LwIP_TASK   [label="5.1> DHCP クライアントの起動"];
        EVENT_TASK <-  LwIP_TASK   [label="5.2> IP_EVENT_STA_GOT_IP"];
        APP_TASK   <-  EVENT_TASK  [label="5.3> IP_EVENT_STA_GOT_IP"];
        APP_TASK   ->  APP_TASK    [label="5.4> ソケット関連の初期化"];
        === 6. 切断フェーズ ===
        EVENT_TASK <-  WIFI_TASK   [label="6.1> WIFI_EVENT_STA_DISCONNECTED"];
        APP_TASK   <-  EVENT_TASK  [label="6.2> WIFI_EVENT_STA_DISCONNECTED"];
        APP_TASK   ->  APP_TASK    [label="6.3> 切断時の処理"];
        === 7. IP 変更フェーズ ===
        EVENT_TASK <-  LwIP_TASK   [label="7.1> IP_EVENT_STA_GOT_IP"];
        APP_TASK   <-  EVENT_TASK  [label="7.2> IP_EVENT_STA_GOT_IP"];
        APP_TASK   ->  APP_TASK    [label="7.3> ソケットエラー処理"];
        === 8. 終了フェーズ ===
        APP_TASK   ->  WIFI_TASK   [label="8.1> Wi-Fi の切断"];
        APP_TASK   ->  WIFI_TASK   [label="8.2> Wi-Fi の停止"];
        APP_TASK   ->  WIFI_TASK   [label="8.3> Wi-Fi の終了"];
    }


1. Wi-Fi / LwIP 初期化フェーズ
++++++++++++++++++++++++++++++

 - s1.1: メインタスクは :cpp:func:`esp_netif_init()` を呼び出し、LwIP コアタスクを作成して LwIP 関連の処理を初期化します。

 - s1.2: メインタスクは :cpp:func:`esp_event_loop_create()` を呼び出し、システムのイベントタスクを作成して、アプリケーションイベントのコールバック関数を初期化します。上記シナリオでは、アプリケーションイベントのコールバックはイベントをアプリケーションタスクへ中継するだけです。

 - s1.3: メインタスクは :cpp:func:`esp_netif_create_default_wifi_ap()` または :cpp:func:`esp_netif_create_default_wifi_sta()` を呼び出し、ステーションまたは AP を TCP/IP スタックに紐づけたデフォルトのネットワークインターフェースインスタンスを作成します。

 - s1.4: メインタスクは :cpp:func:`esp_wifi_init()` を呼び出し、Wi-Fi ドライバータスクを作成して Wi-Fi ドライバーを初期化します。

 - s1.5: メインタスクは OS API を呼び出してアプリケーションタスクを作成します。

ステップ 1.1 ～ 1.5 は、Wi-Fi / LwIP ベースのアプリケーションを初期化する推奨手順です。ただし、これは **必須** の順序ではありません。ステップ 1.1 でアプリケーションタスクを作成し、そのタスク内ですべての初期化を行ってもかまいません。また、アプリケーションタスクがソケットに依存する場合は、初期化フェーズでアプリケーションタスクを作らない方がよいことがあります。その場合は、IP を取得するまでタスク作成を遅らせられます。

2. Wi-Fi 設定フェーズ
+++++++++++++++++++++

Wi-Fi ドライバーの初期化が終わると、設定を開始できます。このシナリオではモードはステーションです。:cpp:func:`esp_wifi_set_mode` （ ``WIFI_MODE_STA`` ）で Wi-Fi モードをステーションに設定する必要がある場合があります。プロトコルモード、国コード、帯域幅などは、ほかの ``esp_wifi_set_xxx`` API で設定できます。:ref:`wifi-configuration` を参照してください。

一般に、Wi-Fi 接続を確立する前に Wi-Fi ドライバーを設定しますが、**必須** ではありません。Wi-Fi ドライバーが正常に初期化されていれば、いつでも設定できます。ただし、接続確立後に設定を変える必要がないなら、このフェーズで設定しておくことをおすすめします。:cpp:func:`esp_wifi_set_protocol()` などの設定 API は Wi-Fi の再接続を引き起こすため、望ましくない場合があります。

menuconfig で Wi-Fi NVS フラッシュが有効な場合、このフェーズ以降の Wi-Fi 設定はすべてフラッシュに保存されます。ボードの電源投入や再起動時に、最初から Wi-Fi ドライバーを設定し直す必要はありません。``esp_wifi_get_xxx`` API を呼び出して、以前フラッシュに保存した設定を取得するだけで足ります。以前の設定を使いたくない場合は、改めて設定することもできます。

3. Wi-Fi 起動フェーズ
+++++++++++++++++++++

 - s3.1: :cpp:func:`esp_wifi_start()` を呼び出して Wi-Fi ドライバーを起動します。
 - s3.2: Wi-Fi ドライバーは :ref:`wifi-event-sta-start` をイベントタスクへ投稿します。イベントタスクは共通処理を行い、アプリケーションのイベントコールバックを呼び出します。
 - s3.3: アプリケーションのイベントコールバックは :ref:`wifi-event-sta-start` をアプリケーションタスクへ中継します。:cpp:func:`esp_wifi_connect()` の呼び出しを推奨しますが、:ref:`wifi-event-sta-start` 発生後の別のタイミングで呼び出してもかまいません。

4. Wi-Fi 接続フェーズ
+++++++++++++++++++++

 - s4.1: :cpp:func:`esp_wifi_connect()` が呼び出されると、Wi-Fi ドライバーは内部のスキャン／接続処理を開始します。

 - s4.2: 内部のスキャン／接続が成功すると、:ref:`wifi-event-sta-connected` が生成されます。イベントタスクでは DHCP クライアントを起動し、最終的に DHCP 処理が始まります。

 - s4.3: 上記シナリオでは、アプリケーションのイベントコールバックがイベントをアプリケーションタスクへ中継します。一般にアプリケーション側の処理は不要で、ログ出力など任意の処理を行えます。

ステップ 4.2 では、パスワード誤りや AP 未検出などの理由で Wi-Fi 接続が失敗することがあります。その場合 :ref:`wifi-event-sta-disconnected` が発生し、失敗理由が示されます。Wi-Fi 接続を妨げるイベントの扱いはフェーズ 6 を参照してください。

5. Wi-Fi の IP 取得フェーズ
+++++++++++++++++++++++++++

 - s5.1: ステップ 4.2 で DHCP クライアントが初期化されると、*IP 取得* フェーズが始まります。
 - s5.2: DHCP サーバーから IP アドレスを正常に受信できた場合、:ref:`ip-event-sta-got-ip` が発生し、イベントタスクが共通処理を行います。
 - s5.3: アプリケーションのイベントコールバックでは、:ref:`ip-event-sta-got-ip` がアプリケーションタスクへ中継されます。LwIP ベースのアプリケーションでは、このイベントは特別で、TCP/UDP ソケットの作成など、アプリケーションが本処理を始められる状態になったことを意味します。:ref:`ip-event-sta-got-ip` を受信する前にソケットを初期化するのはよくある誤りです。**IP を受信する前にソケット関連の処理を開始しないでください。**

6. Wi-Fi 切断フェーズ
+++++++++++++++++++++

 - s6.1: AP の電源断や RSSI の低下などで Wi-Fi 接続が途切れると、:ref:`wifi-event-sta-disconnected` が発生します。このイベントはフェーズ 3 でも発生し得ます。ここではイベントタスクが LwIP タスクへ通知し、すべての UDP/TCP 接続をクリア／削除します。その結果、すべてのアプリケーションソケットが不正な状態になります。つまり、このイベント発生中はどのソケットも正常に動作しません。
 - s6.2: 上記シナリオでは、アプリケーションのイベントコールバックが :ref:`wifi-event-sta-disconnected` をアプリケーションタスクへ中継します。推奨は次のとおりです。1) :cpp:func:`esp_wifi_connect()` で Wi-Fi を再接続する、2) すべてのソケットを閉じる、3) 必要なら作り直す。詳細は :ref:`wifi-event-sta-disconnected` を参照してください。

7. Wi-Fi の IP 変更フェーズ
+++++++++++++++++++++++++++

 - s7.1: IP アドレスが変更されると、"ip_change" が true に設定された :ref:`ip-event-sta-got-ip` が発生します。
 - s7.2: **このイベントはアプリケーションにとって重要です。発生時は、作成済みのソケットをすべて閉じて作り直すのに適したタイミングです。**


8. Wi-Fi 終了フェーズ
+++++++++++++++++++++

 - s8.1: :cpp:func:`esp_wifi_disconnect()` を呼び出して Wi-Fi 接続を切断します。
 - s8.2: :cpp:func:`esp_wifi_stop()` を呼び出して Wi-Fi ドライバーを停止します。
 - s8.3: :cpp:func:`esp_wifi_deinit()` を呼び出して Wi-Fi ドライバーを終了します。


.. _wifi-scan:

{IDF_TARGET_NAME} Wi-Fi スキャン
--------------------------------

現在、:cpp:func:`esp_wifi_scan_start()` API はステーションモード、またはステーション／AP 共存モードでのみサポートされています。

スキャン種別
++++++++++++

.. list-table::
   :header-rows: 1
   :widths: 15 50

   * - モード
     - 説明
   * - アクティブスキャン
     - プローブ要求を送信してスキャンします。デフォルトはアクティブスキャンです。
   * - パッシブスキャン
     - プローブ要求は送信しません。指定チャネルに切り替えてビーコンを待ちます。アプリケーションは :cpp:type:`wifi_scan_config_t` の ``scan_type`` フィールドで有効化できます。
   * - フォアグラウンドスキャン
     - ステーションモードで Wi-Fi 未接続のときに行えます。フォアグラウンド／バックグラウンドの切り替えは Wi-Fi ドライバーが制御し、アプリケーションでは設定できません。
   * - バックグラウンドスキャン
     - ステーションモードまたはステーション／AP 共存モードで Wi-Fi 接続中に行えます。フォアグラウンドかバックグラウンドかは Wi-Fi ドライバー次第で、アプリケーションでは設定できません。
   * - 全チャネルスキャン
     - すべてのチャネルをスキャンします。:cpp:type:`wifi_scan_config_t` の ``channel`` が 0 のときは全チャネルスキャンです。
   * - 特定チャネルスキャン
     - 特定のチャネルのみをスキャンします。:cpp:type:`wifi_scan_config_t` の ``channel`` が 1～14 のときは特定チャネルスキャンです。

上表のスキャンモードは任意に組み合わせられるため、合計 8 種類のスキャンがあります。

 - 全チャネル・バックグラウンド・アクティブスキャン
 - 全チャネル・バックグラウンド・パッシブスキャン
 - 全チャネル・フォアグラウンド・アクティブスキャン
 - 全チャネル・フォアグラウンド・パッシブスキャン
 - 特定チャネル・バックグラウンド・アクティブスキャン
 - 特定チャネル・バックグラウンド・パッシブスキャン
 - 特定チャネル・フォアグラウンド・アクティブスキャン
 - 特定チャネル・フォアグラウンド・パッシブスキャン

スキャン設定
++++++++++++

スキャン種別およびその他のスキャン属性は :cpp:func:`esp_wifi_scan_start()` で設定します。下表は :cpp:type:`wifi_scan_config_t` の詳細です。

.. list-table::
   :header-rows: 1
   :widths: 15 50

   * - フィールド
     - 説明
   * - ssid
     - SSID が NULL でなければ、同じ SSID の AP のみスキャンされます。
   * - bssid
     - BSSID が NULL でなければ、同じ BSSID の AP のみスキャンされます。
   * - channel
     - ``channel`` が 0 なら全チャネルスキャン、それ以外は特定チャネルスキャンです。
   * - show_hidden
     - ``show_hidden`` が 0 なら、非表示 SSID の AP は無視されます。それ以外は非表示 AP も通常の AP として扱います。
   * - scan_type
     - ``scan_type`` が ``WIFI_SCAN_TYPE_ACTIVE`` ならアクティブスキャン、それ以外はパッシブスキャンです。
   * - scan_time
     - 各チャネルにどのくらい留まるかを制御します。

       パッシブスキャンでは、``scan_time.passive`` が各チャネルの滞留時間です。

       アクティブスキャンでは、各チャネルの滞留時間は下表のとおりです。min は ``scan_time.active.min``、max は ``scan_time.active.max`` の略です。

       - min=0, max=0: 各チャネルに 120 ms 滞在します。
       - min>0, max=0: 各チャネルに 120 ms 滞在します。
       - min=0, max>0: 各チャネルに ``max`` ms 滞在します。
       - min>0, max>0: 各チャネルへの最短滞留時間は ``min`` ms です。この時間内に AP が見つからなければ次のチャネルへ移ります。見つかった場合は ``max`` ms 滞在します。

       スキャン性能を上げたい場合は、これら 2 つのパラメータを調整してみてください。


:cpp:func:`esp_wifi_set_config()` で設定するグローバルなスキャン属性もあります。:ref:`Station Basic Configuration <station-basic-configuration>` を参照してください。

全チャネルですべての AP をスキャンする（フォアグラウンド）
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

シナリオ:

.. seqdiag::
    :caption: すべての Wi-Fi チャネルのフォアグラウンドスキャン
    :align: center

    seqdiag foreground-scan-all-channels {
        activation = none;
        node_width = 80;
        node_height = 60;
        edge_length = 160;
        span_height = 5;
        default_shape = roundedbox;
        default_fontsize = 12;

        APP_TASK   [label = "App\ntask"];
        EVENT_TASK [label = "Event\ntask"];
        WIFI_TASK  [label = "Wi-Fi\ntask"];

        APP_TASK   ->  WIFI_TASK  [label="1.1 > 国コードの設定"];
        APP_TASK   ->  WIFI_TASK  [label="1.2 > スキャン設定"];
        WIFI_TASK  ->  WIFI_TASK  [label="2.1 > チャネル 1 をスキャン"];
        WIFI_TASK  ->  WIFI_TASK  [label="2.2 > チャネル 2 をスキャン"];
        WIFI_TASK  ->  WIFI_TASK  [label="..."];
        WIFI_TASK  ->  WIFI_TASK  [label="2.x > チャネル N をスキャン"];
        EVENT_TASK <-  WIFI_TASK  [label="3.1 > WIFI_EVENT_SCAN_DONE"];
        APP_TASK   <-  EVENT_TASK [label="3.2 > WIFI_EVENT_SCAN_DONE"];
    }


上記は全チャネルのフォアグラウンドスキャンです。フォアグラウンドスキャンは、ステーションがどの AP にも接続していないステーションモードでのみ行えます。フォアグラウンドかバックグラウンドかは Wi-Fi ドライバーが決定し、アプリケーションでは設定できません。

詳細:

スキャン設定フェーズ
********************

 - s1.1: デフォルトの国情報が望みと異なる場合は、:cpp:func:`esp_wifi_set_country()` で国情報を設定します。:ref:`Wi-Fi Country Code <wifi-country-code>` を参照してください。
 - s1.2: :cpp:func:`esp_wifi_scan_start()` でスキャンを設定します。`スキャン設定`_ を参照できます。全チャネルスキャンなので、SSID/BSSID/channel を 0 に設定します。


Wi-Fi ドライバーの内部スキャンフェーズ
***************************************

 - s2.1: Wi-Fi ドライバーはチャネル 1 に切り替えます。このときスキャン種別は ``WIFI_SCAN_TYPE_ACTIVE`` で、プローブ要求をブロードキャストします。それ以外の場合は AP のビーコンを待ちます。Wi-Fi ドライバーはチャネル 1 に一定時間留まります。滞留時間は min/max で設定され、デフォルトは 120 ms です。
 - s2.2: Wi-Fi ドライバーはチャネル 2 に切り替え、ステップ 2.1 と同じ処理を行います。
 - s2.3: Wi-Fi ドライバーは最後のチャネル N をスキャンします。N はステップ 1.1 で設定した国コードで決まります。

スキャン完了イベント処理フェーズ
********************************

 - s3.1: すべてのチャネルのスキャンが終わると、:ref:`wifi-event-scan-done` が発生します。
 - s3.2: アプリケーションのイベントコールバックがアプリケーションタスクへ :ref:`wifi-event-scan-done` の受信を通知します。:cpp:func:`esp_wifi_scan_get_ap_num()` で今回のスキャンで見つかった AP 数を取得し、十分なエントリを確保して :cpp:func:`esp_wifi_scan_get_ap_records()` で AP レコードを取得します。:cpp:func:`esp_wifi_scan_get_ap_records()` を呼ぶと Wi-Fi ドライバー内の AP レコードは解放されます。1 回のスキャン完了イベントに対して :cpp:func:`esp_wifi_scan_get_ap_records()` を 2 回呼ばないでください。スキャン完了時に :cpp:func:`esp_wifi_scan_get_ap_records()` を呼ばないと、Wi-Fi ドライバーが割り当てた AP レコードは解放されません。必ず 1 回だけ :cpp:func:`esp_wifi_scan_get_ap_records()` を呼び出してください。

全チャネルですべての AP をスキャンする（バックグラウンド）
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

シナリオ:

.. seqdiag::
    :caption: すべての Wi-Fi チャネルのバックグラウンドスキャン
    :align: center

    seqdiag background-scan-all-channels {
        activation = none;
        node_width = 80;
        node_height = 60;
        edge_length = 160;
        span_height = 5;
        default_shape = roundedbox;
        default_fontsize = 12;

        APP_TASK   [label = "App\ntask"];
        EVENT_TASK [label = "Event\ntask"];
        WIFI_TASK  [label = "Wi-Fi\ntask"];

        APP_TASK   ->  WIFI_TASK  [label="1.1 > 国コードの設定"];
        APP_TASK   ->  WIFI_TASK  [label="1.2 > スキャン設定"];
        WIFI_TASK  ->  WIFI_TASK  [label="2.1 > チャネル 1 をスキャン"];
        WIFI_TASK  ->  WIFI_TASK  [label="2.2 > ホームチャネル H に戻る"];
        WIFI_TASK  ->  WIFI_TASK  [label="2.3 > チャネル 2 をスキャン"];
        WIFI_TASK  ->  WIFI_TASK  [label="2.4 > ホームチャネル H に戻る"];
        WIFI_TASK  ->  WIFI_TASK  [label="..."];
        WIFI_TASK  ->  WIFI_TASK  [label="2.x-1 > チャネル N をスキャン"];
        WIFI_TASK  ->  WIFI_TASK  [label="2.x > ホームチャネル H に戻る"];
        EVENT_TASK <-  WIFI_TASK  [label="3.1 > WIFI_EVENT_SCAN_DONE"];
        APP_TASK   <-  EVENT_TASK [label="3.2 > WIFI_EVENT_SCAN_DONE"];
    }

上記は全チャネルのバックグラウンドスキャンです。`全チャネルですべての AP をスキャンする（フォアグラウンド）`_ と比べると、次チャネルへ移る前にホームチャネルへ 30 ms 戻り、Wi-Fi 接続が送受信する時間を確保する点が異なります。

全チャネルで特定の AP をスキャンする
++++++++++++++++++++++++++++++++++++

シナリオ:

.. seqdiag::
    :caption: 特定の Wi-Fi チャネルのスキャン
    :align: center

    seqdiag scan-specific-channels {
        activation = none;
        node_width = 80;
        node_height = 60;
        edge_length = 160;
        span_height = 5;
        default_shape = roundedbox;
        default_fontsize = 12;

        APP_TASK   [label = "App\ntask"];
        EVENT_TASK [label = "Event\ntask"];
        WIFI_TASK  [label = "Wi-Fi\ntask"];

        APP_TASK   ->  WIFI_TASK  [label="1.1 > 国コードの設定"];
        APP_TASK   ->  WIFI_TASK  [label="1.2 > スキャン設定"];
        WIFI_TASK  ->  WIFI_TASK  [label="2.1 > チャネル C1 をスキャン"];
        WIFI_TASK  ->  WIFI_TASK  [label="2.2 > チャネル C2 をスキャン"];
        WIFI_TASK  ->  WIFI_TASK  [label="..."];
        WIFI_TASK  ->  WIFI_TASK  [label="2.x > チャネル CN をスキャン、または AP を検出"];
        EVENT_TASK <-  WIFI_TASK  [label="3.1 > WIFI_EVENT_SCAN_DONE"];
        APP_TASK   <-  EVENT_TASK [label="3.2 > WIFI_EVENT_SCAN_DONE"];
    }

このスキャンは `全チャネルですべての AP をスキャンする（フォアグラウンド）`_ に似ています。相違点は次のとおりです。

 - s1.1: ステップ 1.2 で、対象 AP を SSID/BSSID に設定します。
 - s2.1 ～ s2.N: Wi-Fi ドライバーが AP をスキャンするたびに、対象 AP かどうかを確認します。スキャンが ``WIFI_FAST_SCAN`` で対象 AP が見つかった場合、スキャン完了イベントが発生してスキャンが終了します。それ以外はスキャンを続けます。最初にスキャンするチャネルが 1 とは限りません。Wi-Fi ドライバーがスキャン順序を最適化するためです。

対象 AP 情報に一致する AP が複数あることもあります（例: SSID が "ap" の AP が 2 つ見つかる）。``WIFI_FAST_SCAN`` なら最初にスキャンした "ap" だけが見つかります。``WIFI_ALL_CHANNEL_SCAN`` なら両方見つかり、設定された方針に従ってステーションが接続します。:ref:`Station Basic Configuration <station-basic-configuration>` を参照してください。

任意のチャネルで特定の AP だけ、またはそのチャネルのすべての AP をスキャンできます。これら 2 つのシナリオは非常に似ています。

.. _scan-in-wifi-connect:

Wi-Fi 接続時のスキャン
++++++++++++++++++++++

:cpp:func:`esp_wifi_connect()` が呼び出されると、Wi-Fi ドライバーはまず設定された AP をスキャンしようとします。"Wi-Fi Connect" 内のスキャンは `全チャネルで特定の AP をスキャンする`_ と同じですが、スキャン完了時にスキャン完了イベントは生成されません。対象 AP が見つかれば Wi-Fi 接続を開始し、見つからなければ :ref:`wifi-event-sta-disconnected` が生成されます。`全チャネルで特定の AP をスキャンする`_ を参照してください。

ブロックモードでのスキャン
++++++++++++++++++++++++++

:cpp:func:`esp_wifi_scan_start()` の ``block`` パラメータが true のとき、スキャンはブロックされ、アプリケーションタスクはスキャンが終わるまでブロックされます。ブロックスキャンは非ブロックと似ていますが、完了時にスキャン完了イベントは発生しません。

並列スキャン
++++++++++++

2 つのアプリケーションタスクが同時に :cpp:func:`esp_wifi_scan_start()` を呼ぶことや、同じタスクがスキャン完了イベントを受け取る前に再度呼ぶこともあり得ます。**ただし、Wi-Fi ドライバーは複数の同時スキャンを十分にはサポートしていません。同時スキャンは避けてください。** {IDF_TARGET_NAME} の Wi-Fi 機能の改善に伴い、将来のリリースで同時スキャンのサポートが強化される予定です。

.. _scan-when-wifi-is-connecting:

Wi-Fi 接続中のスキャン
++++++++++++++++++++++

Wi-Fi が接続処理中のとき :cpp:func:`esp_wifi_scan_start()` は直ちに失敗します。接続はスキャンより優先度が高いためです。接続中を理由にスキャンが失敗した場合は、しばらく遅延してから再試行するのが推奨されます。接続が完了すればスキャンは成功します。

ただし、再試行／遅延だけでは常にうまくいくとは限りません。次のような場合があります。

- ステーションが存在しない AP に接続しようとする、または誤ったパスワードで既存 AP に接続しようとして、常に :ref:`wifi-event-sta-disconnected` が発生する。
- アプリケーションは切断イベント受信時に :cpp:func:`esp_wifi_connect()` で再接続する。
- 別のアプリケーションタスク（例: コンソールタスク）が :cpp:func:`esp_wifi_scan_start()` でスキャンすると、ステーションが接続を続けるためスキャンは常に直ちに失敗する。
- スキャン失敗時、アプリケーションはしばらく待ってからスキャンを再試行する。

このような場合、接続処理が続く限りスキャンは成功しません。同様のシナリオに対応するなら、よりよい再接続方針が必要です。例:

- 連続再接続回数の上限を設け、上限に達したら再接続を止める。
- 最初の N 回の連続再接続は即座に行い、その後は遅延を入れて再接続する。

アプリケーションはスキャンが飢餓状態に陥らないよう、独自の再接続方針を定義できます。:ref:`wifi-reconnect` を参照してください。

.. _wifi-station-connecting-scenario:

{IDF_TARGET_NAME} Wi-Fi ステーション接続シナリオ
------------------------------------------------

このシナリオは、スキャンフェーズで対象 AP が 1 つだけ見つかった場合を示します。同じ SSID の AP が複数見つかる場合は、:ref:`wifi-station-connecting-when-multiple-aps-are-found` を参照してください。

一般に、アプリケーションは接続処理を意識する必要はありません。詳細に知りたい方向けに、処理の概要を示します。

シナリオ:

.. seqdiag::
    :caption: Wi-Fi ステーション接続プロセス
    :align: center

    seqdiag station-connecting-process {
        activation = none;
        node_width = 80;
        node_height = 60;
        edge_length = 160;
        span_height = 5;
        default_shape = roundedbox;
        default_fontsize = 12;

        EVENT_TASK  [label = "Event\ntask"];
        WIFI_TASK   [label = "Wi-Fi\ntask"];
        AP          [label = "AP"];

        === 1. スキャンフェーズ ===
        WIFI_TASK  ->  WIFI_TASK [label="1.1 > スキャン"];
        EVENT_TASK <-  WIFI_TASK [label="1.2 > WIFI_EVENT_STA_DISCONNECTED"];
        === 2. 認証フェーズ ===
        WIFI_TASK  ->  AP        [label="2.1 > 認証要求"];
        EVENT_TASK <-  WIFI_TASK [label="2.2 > WIFI_EVENT_STA_DISCONNECTED"];
        WIFI_TASK  <-  AP        [label="2.3 > 認証応答"];
        EVENT_TASK <-  WIFI_TASK [label="2.4 > WIFI_EVENT_STA_DISCONNECTED"];
        === 3. アソシエーションフェーズ ===
        WIFI_TASK  ->  AP        [label="3.1 > アソシエーション要求"];
        EVENT_TASK <-  WIFI_TASK [label="3.2 > WIFI_EVENT_STA_DISCONNECTED"];
        WIFI_TASK  <-  AP        [label="3.3 > アソシエーション応答"];
        EVENT_TASK <-  WIFI_TASK [label="3.4 > WIFI_EVENT_STA_DISCONNECTED"];
        === 4. 4 ウェイハンドシェイクフェーズ ===
        EVENT_TASK <-  WIFI_TASK [label="4.1 > WIFI_EVENT_STA_DISCONNECTED"];
        WIFI_TASK  <-  AP        [label="4.2 > 1/4 EAPOL"];
        WIFI_TASK  ->  AP        [label="4.3 > 2/4 EAPOL"];
        EVENT_TASK <-  WIFI_TASK [label="4.4 > WIFI_EVENT_STA_DISCONNECTED"];
        WIFI_TASK  <-  AP        [label="4.5 > 3/4 EAPOL"];
        WIFI_TASK  ->  AP        [label="4.6 > 4/4 EAPOL"];
        EVENT_TASK <-  WIFI_TASK [label="4.7 > WIFI_EVENT_STA_CONNECTED"];
    }


スキャンフェーズ
++++++++++++++++

 - s1.1: Wi-Fi ドライバーは "Wi-Fi Connect" でスキャンを開始します。詳細は :ref:`scan-in-wifi-connect` を参照してください。
 - s1.2: スキャンで対象 AP が見つからない場合、:ref:`wifi-event-sta-disconnected` が発生します。理由コードはステーション設定により ``WIFI_REASON_NO_AP_FOUND``、``WIFI_REASON_NO_AP_FOUND_W_COMPATIBLE_SECURITY``、``WIFI_REASON_NO_AP_FOUND_IN_AUTHMODE_THRESHOLD``、``WIFI_REASON_NO_AP_FOUND_IN_RSSI_THRESHOLD`` のいずれかになり得ます。`Wi-Fi 理由コード`_ を参照してください。

認証フェーズ
++++++++++++

 - s2.1: 認証要求パケットを送信し、認証タイマーを有効にします。
 - s2.2: 認証タイマーが切れる前に認証応答パケットを受信しない場合、:ref:`wifi-event-sta-disconnected` が発生し、理由コードは ``WIFI_REASON_AUTH_EXPIRE`` です。`Wi-Fi 理由コード`_ を参照してください。
 - s2.3: 認証応答パケットを受信し、認証タイマーを停止します。
 - s2.4: AP が応答で認証を拒否すると :ref:`wifi-event-sta-disconnected` が発生し、理由コードは ``WIFI_REASON_AUTH_FAIL`` または AP が指定した理由です。`Wi-Fi 理由コード`_ を参照してください。

アソシエーションフェーズ
++++++++++++++++++++++++

 - s3.1: アソシエーション要求を送信し、アソシエーションタイマーを有効にします。
 - s3.2: アソシエーションタイマーが切れる前にアソシエーション応答を受信しない場合、:ref:`wifi-event-sta-disconnected` が発生し、理由コードは ``WIFI_REASON_DISASSOC_DUE_TO_INACTIVITY`` です。`Wi-Fi 理由コード`_ を参照してください。
 - s3.3: アソシエーション応答を受信し、アソシエーションタイマーを停止します。
 - s3.4: AP が応答でアソシエーションを拒否すると :ref:`wifi-event-sta-disconnected` が発生し、理由コードはアソシエーション応答で指定されたものです。`Wi-Fi 理由コード`_ を参照してください。


4 ウェイハンドシェイクフェーズ
++++++++++++++++++++++++++++++

 - s4.1: ハンドシェイクタイマーを有効にし、タイマー満了前に 1/4 EAPOL を受信しない場合、:ref:`wifi-event-sta-disconnected` が発生し、理由コードは ``WIFI_REASON_HANDSHAKE_TIMEOUT`` です。`Wi-Fi 理由コード`_ を参照してください。
 - s4.2: 1/4 EAPOL を受信します。
 - s4.3: ステーションは 2/4 EAPOL を返信します。
 - s4.4: ハンドシェイクタイマー満了前に 3/4 EAPOL を受信しない場合、:ref:`wifi-event-sta-disconnected` が発生し、理由コードは ``WIFI_REASON_HANDSHAKE_TIMEOUT`` です。`Wi-Fi 理由コード`_ を参照してください。
 - s4.5: 3/4 EAPOL を受信します。
 - s4.6: ステーションは 4/4 EAPOL を返信します。
 - s4.7: ステーションは :ref:`wifi-event-sta-connected` を発生させます。


.. _esp_wifi_reason_code:

Wi-Fi 理由コード
++++++++++++++++

下表は {IDF_TARGET_NAME} で定義される理由コードです。第 1 列は :component_file:`esp_wifi/include/esp_wifi_types.h` で定義されるマクロ名です。共通プレフィックス ``WIFI_REASON`` は省略しています。つまり ``UNSPECIFIED`` は実際には ``WIFI_REASON_UNSPECIFIED`` を意味します。第 2 列は理由の値で、IEEE 802.11-2020 の 9.4.1.7 節と同じです。（詳細は当該規格を参照してください。）最終列は理由の説明です。200 から始まる理由コードは Espressif 独自で、IEEE 802.11-2020 の一部ではありません。\

REASON_NO_AP_FOUND_XXX コードは重要度の昇順です。1 つの AP が上記の複数の理由で失敗する場合、より重要な方が報告されます。また、識別条件を満たす複数の AP への接続がそれぞれ異なる理由で失敗した場合、報告される理由コードは、接続に最も近かった AP のうち、最も重要度の低い理由によるものです。\

表をページ幅に収めるため、次の理由コードは短い名前にリネームされています。

- TRANSMISSION_LINK_ESTABLISHMENT_FAILED : TX_LINK_EST_FAILED
- NO_AP_FOUND_W_COMPATIBLE_SECURITY : NO_AP_FOUND_SECURITY
- NO_AP_FOUND_IN_AUTHMODE_THRESHOLD : NO_AP_FOUND_AUTHMODE
- NO_AP_FOUND_IN_RSSI_THRESHOLD : NO_AP_FOUND_RSSI

.. list-table::
   :header-rows: 1
   :widths: 41 10 49
   :class: longtable

   * - 理由コード
     - 値
     - 説明
   * - UNSPECIFIED
     - 1
     - 一般に内部障害を意味します（例: メモリ不足、内部 TX 失敗、リモート側から理由を受信した場合など）。
   * - AUTH_EXPIRE
     - 2
     - 以前の認証が無効になりました。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - 認証がタイムアウトした。
       - AP から受信した。

       ESP AP では、次の場合にこの理由が報告されます。

       - AP は過去 5 分間、ステーションからパケットを受信していない。
       - :cpp:func:`esp_wifi_stop()` の呼び出しにより AP が停止した。
       - :cpp:func:`esp_wifi_deauth_sta()` の呼び出しによりステーションの認証が解除された。
   * - AUTH_LEAVE
     - 3
     - 送信ステーションが離脱する（または離脱した）ため、認証が解除されました。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。
   * - DISASSOC_DUE_TO_INACTIVITY
     - 4
     - 非アクティブのためディスアソシエーションされました。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - アソシエーションがタイムアウトした。
       - AP から受信した。

   * - ASSOC_TOOMANY
     - 5
     - AP が現在関連付けられているすべての STA を同時に扱えないため、ディスアソシエーションされました。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。

       ESP AP では、次の場合にこの理由が報告されます。

       - AP に関連付けられたステーション数が AP の上限に達した。
   * - CLASS2_FRAME_FROM_NONAUTH_STA
     - 6
     - 未認証ステーションから Class-2 フレームを受信した。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。

       ESP AP では、次の場合にこの理由が報告されます。

       - AP が未認証ステーションからデータパケットを受信した。
   * - CLASS3_FRAME_FROM_NONASSOC_STA
     - 7
     - 未関連ステーションから Class-3 フレームを受信した。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。

       ESP AP では、次の場合にこの理由が報告されます。

       - AP が未関連ステーションからデータパケットを受信した。
   * - ASSOC_LEAVE
     - 8
     - 送信ステーションが BSS を離脱する（または離脱した）ため、ディスアソシエーションされました。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。
       - :cpp:func:`esp_wifi_disconnect()` などの API によりステーションが切断された。
   * - ASSOC_NOT_AUTHED
     - 9
     - (再)アソシエーションを要求したステーションが、応答ステーションにより認証されていない。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。

       ESP AP では、次の場合にこの理由が報告されます。

       - AP が関連付け済みだが未認証のステーションからデータパケットを受信した。
   * - DISASSOC_PWRCAP_BAD
     - 10
     - Power Capability 要素の情報が受け入れられないため、ディスアソシエーションされました。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。
   * - DISASSOC_SUPCHAN_BAD
     - 11
     - Supported Channels 要素の情報が受け入れられないため、ディスアソシエーションされました。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。
   * - BSS_TRANSITION_DISASSOC
     - 12
     - AP は BTM 手順の一部として別 AP への移動を求めます。ステーションが BTM 要求を送って別 AP に移る場合は、このコードではなく ROAMING が報告されることに注意してください。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。
   * - IE_INVALID
     - 13
     - 無効な要素です。内容が規格のフレーム形式条項を満たさない要素です。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。

       ESP AP では、次の場合にこの理由が報告されます。

       - AP が誤った WPA または RSN IE を解析した。
   * - MIC_FAILURE
     - 14
     - メッセージ整合性コード (MIC) の失敗。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。
   * - 4WAY_HANDSHAKE_TIMEOUT
     - 15
     - 4 ウェイハンドシェイクがタイムアウトしました。歴史的な理由により、ESP では ``WIFI_REASON_HANDSHAKE_TIMEOUT`` に置き換えられます。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - ハンドシェイクがタイムアウトした。
       - AP から受信した。
   * - GROUP_KEY_UPDATE_TIMEOUT
     - 16
     - グループ鍵ハンドシェイクがタイムアウトしました。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。
   * - IE_IN_4WAY_DIFFERS
     - 17
     - 4 ウェイハンドシェイクの要素が、 (Re)Association Request/Probe および Response/Beacon フレームの要素と異なります。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。
       - ステーションが 4 ウェイハンドシェイクの IE と (Re)Association Request/Probe および Response/Beacon フレームの IE が異なることを検出した。
   * - GROUP_CIPHER_INVALID
     - 18
     - 無効なグループ暗号。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。
   * - PAIRWISE_CIPHER_INVALID
     - 19
     - 無効なペアワイズ暗号。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。
   * - AKMP_INVALID
     - 20
     - 無効な AKMP。

       ESP ステーションでは、次の場合にこの理由が報告されます。
       - AP から受信した。
   * - UNSUPP_RSN_IE_VERSION
     - 21
     - サポートされていない RSNE バージョン。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。
   * - INVALID_RSN_IE_CAP
     - 22
     - 無効な RSNE 機能。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。
   * - 802_1X_AUTH_FAILED
     - 23
     - IEEE 802.1X 認証に失敗しました。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。

       ESP AP では、次の場合にこの理由が報告されます。

       - IEEE 802.1X 認証に失敗しました。
   * - CIPHER_SUITE_REJECTED
     - 24
     - セキュリティポリシーにより暗号スイートが拒否されました。

       ESP ステーションでは、次の場合にこの理由が報告されます。

       - AP から受信した。
   * - TDLS_PEER_UNREACHABLE
     - 25
     - TDLS ダイレクトリンク経由で TDLS ピア STA に到達できず、TDLS ダイレクトリンクが切断されました。
   * - TDLS_UNSPECIFIED
     - 26
     - 理由不明の TDLS ダイレクトリンク切断。
   * - SSP_REQUESTED_DISASSOC
     - 27
     - SSP 要求によりセッションが終了したため、ディスアソシエーションされました。
   * - NO_SSP_ROAMING_AGREEMENT
     - 28
     - SSP ローミング合意がないため、ディスアソシエーションされました。
   * - BAD_CIPHER_OR_AKM
     - 29
     - SSP 暗号スイートまたは AKM 要件のため、要求されたサービスが拒否されました。
   * - NOT_AUTHORIZED_THIS_LO CATION
     - 30
     - この場所では要求されたサービスが許可されていません。
   * - SERVICE_CHANGE_PRECLUDES_TS
     - 31
     - BSS サービス特性または動作モードの変更などにより QoS AP の帯域が不足し、TS が削除されました（例: HT BSS が 40 MHz から 20 MHz に変更）。
   * - UNSPECIFIED_QOS
     - 32
     - QoS 関連の不明な理由によりディスアソシエーションされました。
   * - NOT_ENOUGH_BANDWIDTH
     - 33
     - この QoS STA に十分な帯域がないため、ディスアソシエーションされました。
   * - MISSING_ACKS
     - 34
     - 確認が必要なフレームが多すぎ、AP 送信や不良なチャネル条件により確認されなかったため、ディスアソシエーションされました。
   * - EXCEEDED_TXOP
     - 35
     - STA が TXOP の制限を超えて送信したため、ディスアソシエーションされました。
   * - STA_LEAVING
     - 36
     - 要求 STA が BSS を離脱またはリセットしました。
   * - END_BA
     - 37
     - 要求 STA がストリームまたはセッションを使用しなくなりました。
   * - UNKNOWN_BA
     - 38
     - 要求 STA が、セットアップ未完了の機構でフレームを受信しました。
   * - TIMEOUT
     - 39
     - ピア STA からのタイムアウト要求。
   * - Reserved
     - 40 ~ 45
     - IEEE 802.11-2020 により予約されています。
   * - PEER_INITIATED
     - 46
     - Disassociation フレーム内: 許可されたアクセス上限に達しました。
   * - AP_INITIATED
     - 47
     - Disassociation フレーム内: 外部サービス要件により。
   * - INVALID_FT_ACTION_FRAME_COUNT
     - 48
     - 無効な FT Action フレームカウント。
   * - INVALID_PMKID
     - 49
     - 無効な PMKID（ペアワイズマスターキー識別子）。
   * - INVALID_MDE
     - 50
     - 無効な MDE。
   * - INVALID_FTE
     - 51
     - 無効な FTE。
   * - TX_LINK_EST_FAILED
     - 67
     - 代替チャネルでの伝送リンク確立に失敗しました。
   * - ALTERATIVE_CHANNEL_OCCUPIED
     - 68
     - 代替チャネルが使用中です。
   * - BEACON_TIMEOUT
     - 200
     - Espressif 独自の Wi-Fi 理由コード: ステーションが N 個のビーコンを連続で失うと、接続が切断され、このコードが報告されます。
   * - NO_AP_FOUND
     - 201
     - Espressif 独自の Wi-Fi 理由コード: ステーションが対象 AP をスキャンできないときに報告されます。セキュリティ不一致やステーション設定不一致の場合は NO_AP_FOUND_XXX が報告されます。
   * - AUTH_FAIL
     - 202
     - Espressif 独自の Wi-Fi 理由コード: 認証に失敗しましたが、タイムアウトが原因ではありません。
   * - ASSOC_FAIL
     - 203
     - Espressif 独自の Wi-Fi 理由コード: アソシエーションに失敗しましたが、DISASSOC_DUE_TO_INACTIVITY や ASSOC_TOOMANY が原因ではありません。
   * - HANDSHAKE_TIMEOUT
     - 204
     - Espressif 独自の Wi-Fi 理由コード: ハンドシェイクに失敗しました。WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT と同じ理由です。
   * - CONNECTION_FAIL
     - 205
     - Espressif 独自の Wi-Fi 理由コード: AP への接続に失敗しました。
   * - AP_TSF_RESET
     - 206
     - Espressif 独自の Wi-Fi 理由コード: AP の TSF リセットにより切断されました。
   * - ROAMING
     - 207
     - Espressif 独自の Wi-Fi 理由コード: ステーションが別 AP へローミングしています。情報用のコードで、自動的に別 AP へ移ります。
   * - ASSOC_COMEBACK_TIME_TOO_LONG
     - 208
     - Espressif 独自の Wi-Fi 理由コード: アソシエーション応答の Assoc comeback 時間が長すぎるときに報告されます。
   * - SA_QUERY_TIMEOUT
     - 209
     - Espressif 独自の Wi-Fi 理由コード: ESP ステーションが送った SA クエリに AP が応答しないときに報告されます。
   * - NO_AP_FOUND_SECURITY
     - 210
     - Espressif 独自の Wi-Fi 理由コード: 識別条件（例: SSID）に合う AP が見つかったが、セキュリティ設定が非互換で接続が拒否された場合に NO_AP_FOUND_W_COMPATIBLE_SECURITY が報告されます。例:

        - AP が WEP を提供しているが、ステーションのパスワードが WEP に適合しない。
        - ステーションがオープンモードだが、AP はセキュアモードでビーコンしている。
        - AP がエンタープライズセキュリティを使うが、対応するエンタープライズ設定がない（またはその逆）。
        - ステーション設定で SAE-PK だが、AP が SAE-PK 非対応。
        - ステーション設定で SAE-H2E だが、AP は WPA3-PSK または WPA3-WPA2-PSK のみ。
        - ステーションがセキュアモード（パスワードまたはエンタープライズ）だが、スキャンで見つかった AP がオープン。
        - ステーション設定で SAE HnP だが、AP は H2E のみ。
        - ステーションで H2E が無効だが、AP は H2E が必要な WPA3-EXT-PSK。
        - AP が PMF を要求するが、ステーションが PMF 対応／必須でない。
        - ステーション設定が PMF を要求するが、AP が PMF 対応／必須でない。
        - AP がサポート外のグループ管理／ペアワイズ暗号を使用している。
        - ステーションで OWE が無効だが、見つかった AP は OWE のみ。
        - AP がビーコンで無効な RSNXE を送信している。
        - AP が Independent BSS モードである。

   * - NO_AP_FOUND_AUTHMODE
     - 211
     - Espressif 独自の Wi-Fi 理由コード: 識別条件（例: SSID）に合う AP が見つかったが、``wifi_config_t`` の authmode しきい値を満たさない場合に NO_AP_FOUND_IN_AUTHMODE_THRESHOLD が報告されます。
   * - NO_AP_FOUND_RSSI
     - 212
     - Espressif 独自の Wi-Fi 理由コード: 識別条件（例: SSID）に合う AP が見つかったが、``wifi_config_t`` の RSSI しきい値を満たさない場合に NO_AP_FOUND_IN_RSSI_THRESHOLD が報告されます。

パスワード誤りに関連する Wi-Fi 理由コード
+++++++++++++++++++++++++++++++++++++++++

下表は、パスワード誤りに関連しうる Wi-Fi 理由コードです。

.. list-table::
   :header-rows: 1
   :widths: 5 10 40

   * - 理由コード
     - 値
     - 説明
   * - 4WAY_HANDSHAKE_TIMEOUT
     - 15
     - 4 ウェイハンドシェイクがタイムアウトしました。暗号化 AP に接続する STA で誤ったパスワードを設定した場合など。
   * - NO_AP_FOUND
     - 201
     - 次の 2 つのシナリオでパスワード誤りに関連しうます。

       - 暗号化されていない AP に接続する STA でパスワードを設定した。
       - 暗号化 AP に接続する STA でパスワードを設定しなかった。
   * - HANDSHAKE_TIMEOUT
     - 204
     - 4 ウェイハンドシェイクに失敗しました。

低 RSSI に関連する Wi-Fi 理由コード
+++++++++++++++++++++++++++++++++++

下表は、低 RSSI に関連しうる Wi-Fi 理由コードです。

.. list-table::
   :header-rows: 1
   :widths: 5 10 40

   * - 理由コード
     - 値
     - 説明
   * - NO_AP_FOUND_IN_RSSI_THRESHOLD
     - 212
     - 低 RSSI のため、ステーションが対象 AP をスキャンできませんでした。
   * - HANDSHAKE_TIMEOUT
     - 204
     - 4 ウェイハンドシェイクに失敗しました。

.. _wifi-station-connecting-when-multiple-aps-are-found:

{IDF_TARGET_NAME} Wi-Fi ステーションが複数の AP を検出したときの接続
--------------------------------------------------------------------

このシナリオは :ref:`wifi-station-connecting-scenario` と似ています。見つかったすべての AP への接続に失敗しない限り、:ref:`wifi-event-sta-disconnected` は発生しない点が異なります。

.. _wifi-reconnect:

Wi-Fi 再接続
------------

ステーションは、接続中 AP の再起動など、さまざまな理由で切断されることがあります。再接続はアプリケーションの責務です。推奨は、:ref:`wifi-event-sta-disconnected` 受信時に :cpp:func:`esp_wifi_connect()` を呼び出すことです。

より複雑な再接続方針が必要な場合もあります。

- :cpp:func:`esp_wifi_disconnect()` の呼び出しによる切断イベントの場合、再接続しない選択もあります。
- いつでも :cpp:func:`esp_wifi_scan_start()` が呼ばれうる場合は、よりよい再接続方針が必要です。:ref:`scan-when-wifi-is-connecting` を参照してください。

同じ SSID の AP が複数あると、再接続先が以前と同じ AP にならないことにも注意してください。再接続は常に現時点で最良の AP を選びます。

Wi-Fi ビーコンタイムアウト
--------------------------

{IDF_TARGET_NAME} ステーションはビーコンタイムアウト機構で AP が生存しているかを検出します。非アクティブ時間内に接続 AP のビーコンを受信しないと、ビーコンタイムアウトが発生します。非アクティブ時間は :cpp:func:`esp_wifi_set_inactive_time()` で設定できます。

ビーコンタイムアウト後、ステーションは AP に 5 回プローブ要求を送ります。それでもプローブ応答やビーコンが来なければ、AP から切断し :ref:`wifi-event-sta-disconnected` を発生させます。

ビーコンタイムアウト用タイマーはスキャン中にリセットされることに注意してください。つまり、スキャンは :ref:`wifi-event-sta-beacon-timeout` の発生タイミングに影響します。
