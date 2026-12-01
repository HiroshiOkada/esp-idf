概要
====

:link_to_translation:`en:[English]`

{IDF_TARGET_NAME} の Wi-Fi 機能一覧
------------------------------------

次の機能に対応しています。

.. only:: esp32 or esp32s2 or esp32c3 or esp32s3

    - 4 つの仮想 Wi-Fi インターフェース。STA、AP、Sniffer、予約です
    - ステーションのみ、AP のみ、ステーションと AP の共存
    - IEEE 802.11b、IEEE 802.11g、IEEE 802.11n、およびプロトコルモードを設定する API
    - WPA/WPA2/WPA3/WPA2-Enterprise/WPA3-Enterprise/WAPI/WPS と DPP
    - AMSDU、AMPDU、HT40、QoS、およびその他の主要な機能
    - Modem-sleep
    - Espressif 独自の ESP-NOW プロトコルと、最大 **1 km** のデータ通信に対応する Long Range モード
    - 無線上で最大 20 MBit/s の TCP スループットと 30 MBit/s の UDP スループット
    - スニファ
    - 高速スキャンと全チャネルスキャン
    - 複数アンテナ
    - チャネル状態情報


.. only:: esp32c2

    - 3 virtual Wi-Fi interfaces, which are STA, AP and Sniffer
    - Station-only mode, AP-only mode, station/AP-coexistence mode
    - IEEE 802.11b, IEEE 802.11g, IEEE 802.11n, and APIs to configure the protocol mode
    - WPA/WPA2/WPA3/WPA2-Enterprise/WPA3-Enterprise/WPS and DPP
    - AMPDU, QoS, and other key features
    - Modem-sleep
    - Up to 20 MBit/s TCP throughput and 30 MBit/s UDP throughput over the air
    - Sniffer
    - Both fast scan and all-channel scan
    - Multiple antennas


.. only:: esp32c6

    - 4 virtual Wi-Fi interfaces, which are STA, AP, Sniffer and reserved
    - Station-only mode, AP-only mode, station/AP-coexistence mode
    - IEEE 802.11b, IEEE 802.11g, IEEE 802.11n, IEEE 802.11ax, and APIs to configure the protocol mode
    - WPA/WPA2/WPA3/WPA2-Enterprise/WPA3-Enterprise/WAPI/WPS and DPP
    - AMSDU, AMPDU, HT40, QoS, and other key features
    - Modem-sleep
    - The Espressif-specific ESP-NOW protocol and Long Range mode, which supports up to **1 km** of data traffic
    - Up to 20 MBit/s TCP throughput and 30 MBit/s UDP throughput over the air
    - Sniffer
    - Both fast scan and all-channel scan
    - Multiple antennas
    - Channel state information
    - Individual TWT and Broadcast TWT
    - Downlink MU-MIMO
    - OFDMA
    - BSS Color


.. only:: esp32c5

    - 4 virtual Wi-Fi interfaces, which are STA, AP, Sniffer and reserved
    - Station-only mode, AP-only mode, station/AP-coexistence mode
    - IEEE 802.11b, IEEE 802.11g, IEEE 802.11n, IEEE 802.11a, IEEE 802.11ac, IEEE 802.11ax, and APIs to configure the protocol mode
    - WPA/WPA2/WPA3/WPA2-Enterprise/WPA3-Enterprise/WAPI/WPS and DPP
    - AMSDU, AMPDU, HT40, QoS, and other key features
    - Modem-sleep
    - The Espressif-specific ESP-NOW protocol and Long Range mode (only supported on 2.4 GHz band), which supports up to **1 km** of data traffic
    - Up to 20 MBit/s TCP throughput and 30 MBit/s UDP throughput over the air
    - Sniffer
    - Both fast scan and all-channel scan
    - Multiple antennas
    - Channel state information
    - Individual TWT and Broadcast TWT
    - Downlink MU-MIMO
    - OFDMA
    - BSS Color
.. only:: SOC_WIFI_NAN_SUPPORT

    - Wi-Fi Aware (NAN)


Wi-Fi アプリケーションの書き方
------------------------------

準備
++++

自分の Wi-Fi アプリケーションを始める最も効果的な方法は、近い例を選び、使える部分をプロジェクトへ移すことです。必須ではありませんが、特に堅牢な Wi-Fi アプリケーションを書くなら、先にこの記事を読むことを強く推奨します。

この記事は Wi-Fi API と例の補足です。Wi-Fi API の使い方の原則、現在の実装の制限、よくある落とし穴を説明します。Wi-Fi ドライバーの設計の一部も示します。:example:`例 <wifi>` から選ぶことを推奨します。

- :example:`wifi/getting_started/station` は、ステーション機能で AP に接続する方法を示します。

- :example:`wifi/getting_started/softAP` は、SoftAP 機能で {IDF_TARGET_NAME} を AP として設定する方法を示します。

- :example:`wifi/scan` は、利用できる AP をスキャンし、スキャン設定を行い、結果を表示する方法を示します。

- :example:`wifi/fast_scan` は、近くの AP に対する高速スキャンと全チャネルスキャン、信号強度と認証モードのしきい値、信号強度と認証モードに基づいて最も合う AP へ接続する方法を示します。

- :example:`wifi/wps` は、WPS エンロリー機能で Wi-Fi ルーターへの接続を簡単にする方法を示します。PIN と PBC を選べます。

- :example:`wifi/wps_softap_registrar` は、SoftAP モードの WPS レジストラ機能で、ステーションから Wi-Fi SoftAP への接続を簡単にする方法を示します。

- :example:`wifi/smart_config` は、ESPTOUCH アプリで smartconfig を使い、目的の AP へ接続する方法を示します。

- :example:`wifi/power_save` は、ステーションモードの省電力モードの使い方を示します。

- :example:`wifi/softap_sta` は、{IDF_TARGET_NAME} を AP とステーションの両方として同時に動かし、Wi-Fi NAT ルーターとして使う方法を示します。

- :example:`wifi/iperf` は、iPerf 性能測定ツールが使うプロトコルの実装を示します。2 つのチップの間、または 1 つのチップと iPerf を実行するコンピュータの間で性能を測れます。ステーションと SoftAP の TCP/UDP の RX/TX スループットを測る手順も含みます。

- :example:`wifi/roaming/roaming_app` は、Wi-Fi Roaming App で互換 AP の間を効率よくローミングする方法を示します。

- :example:`wifi/roaming/roaming_11kvr` は、11k と 11v の API でローミングを実装する方法を示します。

.. only:: SOC_WIFI_HE_SUPPORT

    - :example:`wifi/itwt` は、iTWT の使い方を示します。ステーションモードで、異なる省電力モードの下でのみ動きます。セットアップ、終了、一時停止のコマンドがあり、iTWT の有効と無効で消費電流がどう変わるかも示します。

コンパイル時オプションを設定する
++++++++++++++++++++++++++++++++

:ref:`wifi-menuconfig` を参照してください。

Wi-Fi を初期化する
++++++++++++++++++

英語版の `ステーションの一般的なシナリオ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-driver/station-scenarios.html#wifi-station-general-scenario>`_ と `AP の一般的なシナリオ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-driver/wifi-modes.html#wifi-ap-general-scenario>`_ を参照してください。

Wi-Fi を開始し、接続する
++++++++++++++++++++++++

英語版の `ステーションの一般的なシナリオ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-driver/station-scenarios.html#wifi-station-general-scenario>`_ と `AP の一般的なシナリオ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-driver/wifi-modes.html#wifi-ap-general-scenario>`_ を参照してください。

イベントを処理する
++++++++++++++++++

:ref:`wifi-event-sta-start` や :ref:`wifi-event-sta-connected` のような「晴れた日」のシナリオのコードは、一般に書きやすいです。難しいのは、:ref:`wifi-event-sta-disconnected` のような「雨の日」のシナリオの処理です。「雨の日」をうまく扱うことが、堅牢な Wi-Fi アプリケーションの基本です。:ref:`wifi-event-description`、英語版の `ステーションの一般的なシナリオ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-driver/station-scenarios.html#wifi-station-general-scenario>`_、英語版の `AP の一般的なシナリオ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-driver/wifi-modes.html#wifi-ap-general-scenario>`_ を参照してください。ESP-IDF のイベントループライブラリの概要は、英語版の `esp_event <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_event.html>`_ を参照してください。

エラー回復処理を常に正しく書く
++++++++++++++++++++++++++++++

「雨の日」の処理と同じように、よいエラー回復処理も堅牢な Wi-Fi アプリケーションの基本です。:ref:`wifi-api-error-code` を参照してください。


.. _wifi-api-error-code:

{IDF_TARGET_NAME} Wi-Fi API のエラーコード
------------------------------------------

{IDF_TARGET_NAME} の Wi-Fi API はすべて、明確な戻り値、つまりエラーコードを持ちます。エラーコードは次のように分けられます。

 - エラーなし。たとえば :c:macro:`ESP_OK` は、API が成功して戻ったことを意味します。
 - 回復できるエラー。:c:macro:`ESP_ERR_NO_MEM` などです。
 - 回復できない、致命的ではないエラー。
 - 回復できない、致命的なエラー。

エラーが致命的かどうかは API とアプリケーションのシナリオにより、API の利用者が定義します。

**Wi-Fi API で堅牢なアプリケーションを書く第一の原則は、常にエラーコードを確認し、エラー処理のコードを書くことです。** 一般に、エラー処理は次のように使えます。

 - 回復できるエラーでは、回復処理を書けます。たとえば :cpp:func:`esp_wifi_start` が :c:macro:`ESP_ERR_NO_MEM` を返したとき、vTaskDelay を呼んで少し待ち、もう一度試せます。
 - 回復できないが致命的ではないエラーでは、エラーコードを表示するのがよい方法です。
 - 回復できず、かつ致命的なエラーでは、assert がよい方法になることがあります。たとえば :cpp:func:`esp_wifi_set_mode` が ``ESP_ERR_WIFI_NOT_INIT`` を返したら、:cpp:func:`esp_wifi_init` が Wi-Fi ドライバーの初期化に成功していないことを意味します。この種のエラーは、アプリケーション開発の段階で早く見つけられます。

:component_file:`esp_common/include/esp_err.h` の ``ESP_ERROR_CHECK`` は戻り値を確認します。よく使われるエラー処理で、開発段階の既定のエラー処理として使えます。ただし、API の利用者は自分のエラー処理を書くことを強く推奨します。


{IDF_TARGET_NAME} Wi-Fi API のパラメータ初期化
----------------------------------------------

API の構造体パラメータを初期化するときは、次のどちらかに従います。

- パラメータのすべてのフィールドを明示的に設定する。
- get API で現在の設定を先に取得し、そのあとアプリケーション固有のフィールドを設定する。

構造体全体を初期化するか取得することが重要です。多くの場合、値 0 は既定値を使うことを示すからです。将来、構造体にフィールドが追加されても、それらを 0 に初期化しておけば、ESP-IDF を新しいリリースへ更新したあともアプリケーションは正しく動きます。


.. _wifi-programming-model:

{IDF_TARGET_NAME} の Wi-Fi プログラミングモデル
------------------------------------------------

{IDF_TARGET_NAME} の Wi-Fi プログラミングモデルは、次のとおりです。

.. blockdiag::
    :caption: Wi-Fi プログラミングモデル
    :align: center

    blockdiag wifi-programming-model {

        # global attributes
        node_height = 60;
        node_width = 100;
        span_width = 100;
        span_height = 60;
        default_shape = roundedbox;
        default_group_color = none;

        # node labels
        TCP_STACK [label="TCP\n stack", fontsize=12];
        EVNT_TASK [label="Event\n task", fontsize=12];
        APPL_TASK [label="Application\n task", width = 120, fontsize=12];
        WIFI_DRV  [label="Wi-Fi\n Driver", width = 120, fontsize=12];
        KNOT [shape=none];

        # node connections + labels
        TCP_STACK -> EVNT_TASK [label=event];
        EVNT_TASK -> APPL_TASK [label="callback\n or event"];

        # arrange nodes vertically
        group {
           label = "default handler";
           orientation = portrait;
           EVNT_TASK <- WIFI_DRV [label=event];
        }

        # intermediate node
        group {
            label = "user handler";
            orientation = portrait;
            APPL_TASK -- KNOT;
        }
        WIFI_DRV <- KNOT [label="API\n call"];
    }


Wi-Fi ドライバーは、TCP/IP スタック、アプリケーションタスク、イベントタスクのような上位のコードを知らないブラックボックスと考えられます。アプリケーションタスク（コード）は通常、英語版の `Wi-Fi ドライバー API <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_wifi.html>`_ を呼び出して Wi-Fi を初期化し、必要なときに Wi-Fi イベントを処理します。Wi-Fi ドライバーは API 呼び出しを受け、処理し、アプリケーションへイベントを送ります。

Wi-Fi イベントの処理は、英語版の `esp_event ライブラリ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_event.html>`_ に基づきます。イベントは Wi-Fi ドライバーから `既定のイベントループ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_event.html#esp-event-default-loops>`_ へ送られます。アプリケーションは、:cpp:func:`esp_event_handler_register` で登録したコールバックでこれらのイベントを処理できます。Wi-Fi イベントは、既定の振る舞いを提供するため、英語版の `esp_netif コンポーネント <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_netif.html>`_ でも処理されます。たとえば、Wi-Fi ステーションが AP に接続すると、esp_netif は既定で DHCP クライアントを自動的に開始します。


.. _wifi-event-description:

{IDF_TARGET_NAME} の Wi-Fi イベント
------------------------------------

WIFI_EVENT_WIFI_READY
+++++++++++++++++++++

Wi-Fi ドライバーがこのイベントを生成することはありません。そのため、アプリケーションのイベントコールバックは無視して構いません。このイベントは将来のリリースで削除されることがあります。

.. _wifi-event-scan-done:

WIFI_EVENT_SCAN_DONE
++++++++++++++++++++++++++++++++++++

スキャン完了イベントは :cpp:func:`esp_wifi_scan_start` によって起こり、次の場合に発生します。

  - スキャンが完了した。たとえば目的の AP が見つかった、またはすべてのチャネルをスキャンし終えた。
  - :cpp:func:`esp_wifi_scan_stop` でスキャンが止まった。
  - スキャン完了前に :cpp:func:`esp_wifi_scan_start` が呼ばれた。新しいスキャンが現在のスキャンを上書きし、スキャン完了イベントが生成されます。

次の場合、スキャン完了イベントは発生しません。

  - ブロックするスキャンである。
  - スキャンが :cpp:func:`esp_wifi_connect` によって起こった。

このイベントを受け取っても、イベントタスクは何もしません。アプリケーションのイベントコールバックは、:cpp:func:`esp_wifi_scan_get_ap_num` と :cpp:func:`esp_wifi_scan_get_ap_records` を呼んでスキャンした AP の一覧を取得し、スキャン中に確保された内部メモリを Wi-Fi ドライバーに解放させる必要があります。**これを忘れないでください。**
詳しくは、英語版の `スキャン <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-driver/station-scenarios.html#wifi-scan>`_ を参照してください。

.. _wifi-event-sta-start:

WIFI_EVENT_STA_START
++++++++++++++++++++++++++++++++++++

:cpp:func:`esp_wifi_start` が :c:macro:`ESP_OK` を返し、現在の Wi-Fi モードがステーションまたはステーション/AP なら、このイベントが発生します。イベントタスクは、このイベントを受け取ると LwIP のネットワークインターフェース（netif）を初期化します。一般に、アプリケーションのイベントコールバックは :cpp:func:`esp_wifi_connect` を呼んで、設定した AP へ接続する必要があります。

WIFI_EVENT_STA_STOP
++++++++++++++++++++++++++++++++++++

:cpp:func:`esp_wifi_stop` が :c:macro:`ESP_OK` を返し、現在の Wi-Fi モードがステーションまたはステーション/AP なら、このイベントが発生します。イベントタスクは、ステーションの IP アドレスを解放し、DHCP クライアントを止め、TCP/UDP 関連の接続を削除し、LwIP のステーション netif をクリアします。アプリケーションのイベントコールバックは、一般に何もする必要がありません。

.. _wifi-event-sta-connected:

WIFI_EVENT_STA_CONNECTED
++++++++++++++++++++++++++++++++++++

:cpp:func:`esp_wifi_connect` が :c:macro:`ESP_OK` を返し、ステーションが目的の AP への接続に成功すると、接続イベントが発生します。イベントタスクは DHCP クライアントを開始し、IP アドレスを取得する DHCP 処理を始めます。そのあと、Wi-Fi ドライバーはデータの送受信ができます。アプリケーションが LwIP、つまり IP アドレスに依存しないなら、ここでアプリケーションの処理を始めてよい時点です。LwIP ベースなら、*got ip* イベントが来るまで待つ必要があります。

.. _wifi-event-sta-disconnected:

WIFI_EVENT_STA_DISCONNECTED
++++++++++++++++++++++++++++++++++++

このイベントは、次の場合に生成されます。

  - ステーションがすでに AP に接続しているときに、:cpp:func:`esp_wifi_disconnect` または :cpp:func:`esp_wifi_stop` が呼ばれた。
  - :cpp:func:`esp_wifi_connect` が呼ばれたが、スキャンで目的の AP が見つからない、認証がタイムアウトする、などの理由で Wi-Fi ドライバーが接続を確立できなかった。同じ SSID の AP が複数ある場合、見つかったすべての AP への接続に失敗したあとに切断イベントが発生します。
  - 特定の理由で Wi-Fi 接続が途切れた。たとえば、ステーションが N 個のビーコンを連続して失った、AP がステーションを切断した、AP の認証モードが変わった。

このイベントを受け取ったときの、イベントタスクの既定の振る舞いは次のとおりです。

- ステーションの LwIP netif を停止する。
- すべてのソケットが不正な状態になる原因の UDP/TCP 接続をクリアするよう、LwIP タスクへ通知する。ソケットベースのアプリケーションでは、このイベントを受け取ったときに、必要ならすべてのソケットを閉じて作り直せます。

アプリケーションでこのイベントを扱う最も一般的なコードは、:cpp:func:`esp_wifi_connect` を呼んで Wi-Fi を再接続することです。ただし、:cpp:func:`esp_wifi_disconnect` が呼ばれたためにイベントが発生した場合は、再接続のために :cpp:func:`esp_wifi_connect` を呼んではいけません。イベントが :cpp:func:`esp_wifi_disconnect` によるものか、ほかの理由によるものかを区別するのは、アプリケーションの責任です。よりよい再接続戦略が必要なこともあります。英語版の `再接続 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-driver/station-scenarios.html#wifi-reconnect>`_ と `接続中のスキャン <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-driver/station-scenarios.html#scan-when-wifi-is-connecting>`_ を参照してください。

注意すべきもう一つの点は、切断を受け取ると LwIP が既定ですべての TCP ソケット接続を中断することです。多くの場合は問題になりません。ただし、一部の特別なアプリケーションでは、望む動作ではないことがあります。次のシナリオを考えてください。

- アプリケーションが TCP 接続を作り、60 秒ごとにアプリケーションレベルのキープアライブデータを送っている。
- 何らかの理由で Wi-Fi 接続が切れ、`WIFI_EVENT_STA_DISCONNECTED`_ が発生する。現在の実装では、すべての TCP 接続が削除され、キープアライブソケットは不正な状態になります。しかし、アプリケーションの設計者はネットワーク層が Wi-Fi 層のこのエラーを **無視する** べきだと考え、アプリケーションはソケットを閉じません。
- 5 秒後、アプリケーションのイベントコールバックで :cpp:func:`esp_wifi_connect` が呼ばれたため、Wi-Fi 接続が回復する。**さらに、ステーションは同じ AP に接続し、以前と同じ IPV4 アドレスを取得します。**
- 60 秒後、アプリケーションがキープアライブソケットでデータを送ると、ソケットがエラーを返し、アプリケーションは必要に応じてソケットを閉じて作り直します。

上のシナリオでは、Wi-Fi 接続は一時的に失敗してすぐに回復するだけなので、理想的にはアプリケーションのソケットとネットワーク層は影響を受けないべきです。

.. _ip-event-sta-got-ip:

IP_EVENT_STA_GOT_IP
++++++++++++++++++++++++++++++++++++

このイベントは、DHCP クライアントが DHCP サーバーから IPV4 アドレスの取得に成功したとき、または IPV4 アドレスが変わったときに発生します。準備が整い、アプリケーションがソケットの作成などの処理を始められることを意味します。

IPV4 が変わる理由は、次のとおりです。

  - DHCP クライアントが IPV4 アドレスの renew/rebind に失敗し、ステーションの IPV4 が 0 にリセットされた。
  - DHCP クライアントが別のアドレスへ rebind した。
  - 静的に設定した IPV4 アドレスが変わった。

IPV4 アドレスが変わったかどうかは、``ip_event_got_ip_t`` のフィールド ``ip_change`` が示します。

ソケットは IPV4 アドレスに基づきます。IPV4 が変わると、その IPV4 に関係するすべてのソケットは異常になります。このイベントを受け取ったら、IPV4 が有効な値に変わったときに、アプリケーションはすべてのソケットを閉じ、アプリケーションを作り直す必要があります。

IP_EVENT_GOT_IP6
++++++++++++++++++++++++++++++++++++

このイベントは、IPV6 の SLAAC が {IDF_TARGET_NAME} のアドレスを自動設定したとき、またはそのアドレスが変わったときに発生します。準備が整い、アプリケーションがソケットの作成などの処理を始められることを意味します。

IP_EVENT_STA_LOST_IP
++++++++++++++++++++++++++++++++++++

このイベントは、IPV4 アドレスが無効になったときに発生します。

IP_EVENT_STA_LOST_IP は、Wi-Fi が切断された直後には発生しません。代わりに IPV4 アドレス喪失タイマーを開始します（``CONFIG_ESP_NETIF_LOST_IP_TIMER_ENABLE`` と ``CONFIG_ESP_NETIF_IP_LOST_TIMER_INTERVAL`` で設定できます）。タイマーが切れる前に IPV4 アドレスを取得できれば、IP_EVENT_STA_LOST_IP は起こりません。そうでなければ、喪失タイマーが切れたときにイベントが発生します。

一般に、アプリケーションはこのイベントを無視できます。IPV4 アドレスを失ったことを知らせるデバッグ用のイベントだからです。

WIFI_EVENT_AP_START
++++++++++++++++++++++++++++++++++++

`WIFI_EVENT_STA_START`_ と同様です。

WIFI_EVENT_AP_STOP
++++++++++++++++++++++++++++++++++++

`WIFI_EVENT_STA_STOP`_ と同様です。

WIFI_EVENT_AP_STACONNECTED
++++++++++++++++++++++++++++++++++++

ステーションが {IDF_TARGET_NAME} の AP に接続するたびに、`WIFI_EVENT_AP_STACONNECTED`_ が発生します。イベントタスクはこのイベントを受け取っても何もせず、アプリケーションのコールバックも無視できます。接続した STA の情報を取得するなど、何かしたい場合もあります。

WIFI_EVENT_AP_STADISCONNECTED
++++++++++++++++++++++++++++++++++++

このイベントは、次の場合に起こります。

  - アプリケーションが :cpp:func:`esp_wifi_disconnect` または :cpp:func:`esp_wifi_deauth_sta` を呼び、ステーションを手動で切断した。
  - Wi-Fi ドライバーがステーションを切断した。たとえば、過去 5 分間に AP がパケットを受け取っていない。時間は :cpp:func:`esp_wifi_set_inactive_time` で変更できます。
  - ステーションが AP を切断した。

このイベントが起きてもイベントタスクは何もしませんが、アプリケーションのイベントコールバックは、このステーションに関係するソケットを閉じるなど、何かをする必要があります。

WIFI_EVENT_AP_PROBEREQRECVED
++++++++++++++++++++++++++++++++++++

このイベントは既定で無効です。アプリケーションは :cpp:func:`esp_wifi_set_event_mask` で有効にできます。
有効にすると、AP がプローブ要求を受け取るたびに発生します。

.. _wifi-event-sta-beacon-timeout:

WIFI_EVENT_STA_BEACON_TIMEOUT
++++++++++++++++++++++++++++++++++++

ステーションが非アクティブ時間内に、接続中の AP のビーコンを受け取らないと、ビーコンタイムアウトが起こり、:ref:`wifi-event-sta-beacon-timeout` が発生します。非アクティブ時間は :cpp:func:`esp_wifi_set_inactive_time` で設定できます。

.. _wifi-event-connectionless-module-wake-interval-start:

WIFI_EVENT_CONNECTIONLESS_MODULE_WAKE_INTERVAL_START
+++++++++++++++++++++++++++++++++++++++++++++++++++++++++

:ref:`wifi-event-connectionless-module-wake-interval-start` は、コネクションレスモジュールの `Interval` の開始時に発生します。英語版の `コネクションレスモジュールの省電力 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-driver/wifi-performance-and-power-save.html#connectionless-module-power-save>`_ を参照してください。



{IDF_TARGET_MAX_CONN_STA_NUM:default="15", esp32c2="4"}

{IDF_TARGET_SUB_MAX_NUM_FROM_KEYS:default="2", esp32c2="0"}

{IDF_TARGET_SUPPORT_ENCRYPT_NUM:default="17", esp32c2="4"}

.. _wifi-configuration:

{IDF_TARGET_NAME} の Wi-Fi 設定
--------------------------------

Wi-Fi NVS が有効なら、すべての設定はフラッシュへ保存されます。無効なら :ref:`wifi-nvs-flash` を参照してください。

Wi-Fi モード
++++++++++++

:cpp:func:`esp_wifi_set_mode` を呼んで Wi-Fi モードを設定します。

.. list-table::
   :header-rows: 1
   :widths: 15 50

   * - モード
     - 説明
   * - ``WIFI_MODE_NULL``
     - NULL モード。ステーションと AP に内部データ構造は割り当てられず、どちらのインターフェースも Wi-Fi データの RX/TX 用に初期化されません。一般にスニファで使うか、Wi-Fi ドライバー全体をアンロードする :cpp:func:`esp_wifi_deinit` を呼ばずに、ステーションと AP の両方を止めたいときに使います。
   * - ``WIFI_MODE_STA``
     - ステーションモード。:cpp:func:`esp_wifi_start` が内部のステーションデータを初期化し、ステーションのインターフェースは Wi-Fi データの RX と TX ができます。:cpp:func:`esp_wifi_connect` のあと、ステーションは目的の AP へ接続します。
   * - ``WIFI_MODE_AP``
     - AP モード。:cpp:func:`esp_wifi_start` が内部の AP データを初期化し、AP のインターフェースは Wi-Fi データの RX/TX ができます。そのあと Wi-Fi ドライバーはビーコンのブロードキャストを開始し、AP はほかのステーションからの接続を受け付けられます。
   * - ``WIFI_MODE_APSTA``
     - ステーションと AP の共存モード。:cpp:func:`esp_wifi_start` がステーションと AP を同時に初期化します。処理はステーションモードと AP モードの両方で行われます。ESP ステーションが接続する外部 AP のチャネルは、ESP AP のチャネルより優先されます。


.. only:: esp32c5

    Wi-Fi Band Mode Configuration
    ++++++++++++++++++++++++++++++

    The Wi-Fi band mode used by {IDF_TARGET_NAME} can be set via the function :cpp:func:`esp_wifi_set_band_mode()`.

    .. list-table::
        :header-rows: 1
        :widths: 15 50

        * - Mode
          - Description
        * - ``WIFI_BAND_MODE_2G_ONLY``
          - **2.4 GHz band mode**: The device operates only on 2.4 GHz band channels.
        * - ``WIFI_BAND_MODE_5G_ONLY``
          - **5 GHz band mode**: The device operates only on 5 GHz band channels.
        * - ``WIFI_BAND_MODE_AUTO``
          - **2.4 GHz + 5 GHz auto mode**: The device automatically selects either the 2.4 GHz or 5 GHz band based on the connected AP or SoftAP configuration.

    .. note::
        - ``WIFI_BAND_MODE_AUTO`` does not mean simultaneous dual-band support; it only allows automatic band selection.

        When operating in ``WIFI_BAND_MODE_AUTO`` mode, protocols and bandwidth can be configured separately for the 2.4 GHz and 5 GHz bands:

        - Use the function :cpp:func:`esp_wifi_set_protocols()` to set the supported protocol types for each band (e.g., 802.11b/g/n/ac/ax);

        - Use the function :cpp:func:`esp_wifi_set_bandwidths()` to set the bandwidth for each band (e.g., 20 MHz, 40 MHz).

.. only:: esp32c5

    AP Choose
    +++++++++++++++++++++++++

    When the device scans multiple APs with the same SSID, {IDF_TARGET_NAME} selects the most suitable AP to connect to based on signal strength (RSSI) and band information. The default policy usually prefers the AP with higher RSSI; however, in environments where 2.4 GHz and 5 GHz coexist, this can cause the device to favor the 2.4 GHz band, ignoring the performance benefits of the 5 GHz band.

    To address this, ESP-IDF provides the field :cpp:member:`rssi_5g_adjustment` in the :cpp:type:`wifi_scan_threshold_t` structure to optimize the priority of selecting 5 GHz APs.

    .. list-table::
      :header-rows: 1
      :widths: 30 70

      * - Field
        - Description
      * - ``rssi_5g_adjustment``
        - Used to adjust priority between 2.4 GHz and 5 GHz APs with the same SSID. The default value is ``10``, meaning when the 5 GHz AP's RSSI is within 10 dB lower than the 2.4 GHz AP, the 5 GHz AP will be preferred. Properly setting this parameter helps the device prioritize 5 GHz networks that offer better bandwidth and interference resistance when signal strengths are close.

    Example:

    Suppose the device scans the following two APs with the SSID "MyWiFi":

    - 2.4 GHz AP: RSSI = -60 dBm
    - 5 GHz AP: RSSI = -68 dBm

    Since ``rssi_5g_adjustment = 10`` (default) and ``-68 > -60 - 10`` holds true, the device will prioritize connecting to the 5 GHz AP.

    .. note::

        This parameter only takes effect when scanning results contain APs with the same SSID on both 2.4 GHz and 5 GHz bands. Its purpose is to avoid always connecting to a 2.4 GHz network with slightly stronger signal but poorer performance.


.. _station-basic-configuration:

ステーションの基本設定
++++++++++++++++++++++++

API :cpp:func:`esp_wifi_set_config` でステーションを設定できます。設定は NVS に保存されます。下の表はフィールドの詳細です。

.. list-table::
   :header-rows: 1
   :widths: 15 50

   * - フィールド
     - 説明
   * - ssid
     - ステーションが接続したい、目的の AP の SSID です。
   * - password
     - 目的の AP のパスワードです。
   * - scan_method
     - ``WIFI_FAST_SCAN`` では、最初に一致した AP が見つかるとスキャンが終わります。``WIFI_ALL_CHANNEL_SCAN`` では、すべてのチャネルで一致した AP を探します。既定のスキャンは ``WIFI_FAST_SCAN`` です。
   * - bssid_set
     - bssid_set が 0 のとき、ステーションはフィールド ssid と同じ SSID の AP に接続し、フィールド bssid は無視されます。それ以外では、SSID が ssid と同じで、かつ BSSID が bssid と同じ AP に接続します。
   * - bssid
     - bssid_set が 1 のときだけ有効です。フィールド bssid_set を参照してください。
   * - channel
     - channel が 0 のとき、ステーションはチャネル 1 から N をスキャンして目的の AP を探します。それ以外では、channel と同じチャネルからスキャンを始め、そのあとチャネル 1 から N を、そのチャネルを飛ばしてスキャンします。たとえば channel が 3 なら、スキャン順は 3、1、2、4、…、N です。目的の AP がどのチャネルで動いているか分からない場合は、0 に設定します。
   * - sort_method
     - このフィールドは ``WIFI_ALL_CHANNEL_SCAN`` だけのものです。

       sort_method が ``WIFI_CONNECT_AP_BY_SIGNAL`` のとき、一致した AP は信号でソートされ、最もよい信号の AP に先に接続します。たとえば、ステーションが SSID が apxx の AP に接続したいとします。スキャンで SSID が apxx の AP が 2 つ見つかり、1 つ目の信号が -90 dBm、2 つ目が -30 dBm なら、ステーションは先に 2 つ目へ接続し、2 つ目に失敗しない限り 1 つ目には接続しません。

       sort_method が ``WIFI_CONNECT_AP_BY_SECURITY`` のとき、一致した AP はセキュリティでソートされます。たとえば、SSID が apxx の AP が 2 つ見つかり、1 つ目がオープン、2 つ目が WPA2 なら、ステーションは先に 2 つ目へ接続し、2 つ目に失敗しない限り 1 つ目には接続しません。
   * - threshold
     - 見つかった AP を絞り込むしきい値です。RSSI またはセキュリティモードが設定したしきい値より低い AP は捨てられます。

       RSSI を 0 にすると既定のしきい値を使い、既定の RSSI しきい値は -127 dBm です。authmode のしきい値を 0 にすると既定を使い、既定の authmode しきい値は ``WIFI_AUTH_OPEN`` です。


.. attention::

    WEP と TKIP は IEEE 802.11-2016 で非推奨であり、使うべきではありません。ステーションを WPA2 以上の AP にだけ接続させるには、``wifi_config_t.sta.threshold.authmode`` を ``WIFI_AUTH_WPA2_PSK`` に設定します。このしきい値より低い AP（OPEN、WEP、WPA-PSK など）は、接続時の絞り込みで無視されます。

AP の基本設定
++++++++++++++

API :cpp:func:`esp_wifi_set_config` で AP を設定できます。設定は NVS に保存されます。下の表はフィールドの詳細です。

.. list-table::
  :header-rows: 1
  :widths: 15 55

  * - フィールド
    - 説明
  * - ssid
    - AP の SSID。ssid[0] が 0xFF で ssid[1] が 0xFF のとき、AP は SSID を既定の ``ESP_aabbcc`` にします。aabbcc は AP の MAC の末尾 3 バイトです。
  * - password
    - AP のパスワード。認証モードが ``WIFI_AUTH_OPEN`` のとき、このフィールドは無視されます。
  * - ssid_len
    - SSID の長さ。ssid_len が 0 のとき、終端文字まで SSID を確認します。ssid_len が 32 より大きいときは 32 にします。それ以外では、ssid_len に従って SSID の長さを設定します。
  * - channel
    - .. only:: SOC_WIFI_SUPPORT_5G

         AP のチャネル。0 にすると自動選択です（最小チャネルは、通常 2.4G で 1、5G で 36）。ほかの無効な値は ``ESP_ERR_INVALID_ARG`` を返します。チャネルが必要な範囲内であることを確認してください。詳細は `Wi-Fi の国コード`_ を参照してください。

      .. only:: not SOC_WIFI_SUPPORT_5G

         AP のチャネル。0 にすると自動選択です（最小チャネルは、通常 2.4G で 1）。ほかの無効な値は ``ESP_ERR_INVALID_ARG`` を返します。チャネルが必要な範囲内であることを確認してください。詳細は `Wi-Fi の国コード`_ を参照してください。
  * - authmode
    - ESP AP の認証モード。現在、ESP AP は AUTH_WEP に対応していません。authmode が無効な値のとき、AP は既定で ``WIFI_AUTH_OPEN`` にします。
  * - ssid_hidden
    - ssid_hidden が 1 のとき、AP は SSID をブロードキャストしません。それ以外ではブロードキャストします。
  * - max_connection
    - 接続を許可するステーションの最大数。{IDF_TARGET_NAME} は最大 {IDF_TARGET_MAX_CONN_STA_NUM}（``ESP_WIFI_MAX_CONN_NUM``）の Wi-Fi 接続に対応します。SoftAP と ESP-NOW は同じ暗号化ハードウェアキーを共有するため、max_connection パラメータは ``CONFIG_ESP_WIFI_ESPNOW_MAX_ENCRYPT_NUM`` の影響を受けます。暗号化ハードウェアキーの総数は {IDF_TARGET_SUPPORT_ENCRYPT_NUM} です。``CONFIG_ESP_WIFI_ESPNOW_MAX_ENCRYPT_NUM`` <= {IDF_TARGET_SUB_MAX_NUM_FROM_KEYS} なら、max_connection は最大 {IDF_TARGET_MAX_CONN_STA_NUM} まで設定できます。そうでなければ、max_connection は最大（{IDF_TARGET_SUPPORT_ENCRYPT_NUM} - ``CONFIG_ESP_WIFI_ESPNOW_MAX_ENCRYPT_NUM``）まで設定できます。
  * - beacon_interval
    - ビーコン間隔。値は 100 から 60000 ms で、既定は 100 ms です。範囲外のとき、AP は既定の 100 ms にします。


Wi-Fi プロトコルモード
++++++++++++++++++++++

現在、ESP-IDF は次のプロトコルモードに対応しています。

.. only:: esp32 or esp32s2 or esp32c3 or esp32s3

    .. list-table::
      :header-rows: 1
      :widths: 15 55

      * - プロトコルモード
        - 説明
      * - 802.11b
        - ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B)`` を呼び、ステーション/AP を 802.11b のみにします。
      * - 802.11bg
        - ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B|WIFI_PROTOCOL_11G)`` を呼び、ステーション/AP を 802.11bg にします。
      * - 802.11g
        - ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B|WIFI_PROTOCOL_11G)`` と esp_wifi_config_11b_rate(ifx, true) を呼び、ステーション/AP を 802.11g にします。
      * - 802.11bgn
        - ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B| WIFI_PROTOCOL_11G|WIFI_PROTOCOL_11N)`` を呼び、ステーション/AP を BGN にします。
      * - 802.11gn
        - ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B|WIFI_PROTOCOL_11G|WIFI_PROTOCOL_11N)`` と esp_wifi_config_11b_rate(ifx, true) を呼び、ステーション/AP を 802.11gn にします。
      * - 802.11 BGNLR
        - ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B| WIFI_PROTOCOL_11G|WIFI_PROTOCOL_11N|WIFI_PROTOCOL_LR)`` を呼び、ステーション/AP を BGN と LR にします。
      * - 802.11 LR
        - ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_LR)`` を呼び、ステーション/AP を LR のみにします。

          **このモードは Espressif の特許モードで、見通しで 1 km の距離を達成できます。ステーションと AP の両方が ESP デバイスに接続していることを確認してください。**

.. only:: esp32c6

    .. list-table::
      :header-rows: 1
      :widths: 15 55

      * - Protocol Mode
        - Description
      * - 802.11b
        - Call ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B)`` to set the station/AP to 802.11b-only mode.
      * - 802.11bg
        - Call ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B|WIFI_PROTOCOL_11G)`` to set the station/AP to 802.11bg mode.
      * - 802.11g
        - Call ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B|WIFI_PROTOCOL_11G)`` and ``esp_wifi_config_11b_rate(ifx, true)`` to set the station/AP to 802.11g mode.
      * - 802.11bgn
        - Call ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B| WIFI_PROTOCOL_11G|WIFI_PROTOCOL_11N)`` to set the station/ AP to BGN mode.
      * - 802.11gn
        - Call ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B|WIFI_PROTOCOL_11G|WIFI_PROTOCOL_11N)`` and esp_wifi_config_11b_rate(ifx, true) to set the station/AP to 802.11gn mode.
      * - 802.11 BGNLR
        - Call ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B| WIFI_PROTOCOL_11G|WIFI_PROTOCOL_11N|WIFI_PROTOCOL_LR)`` to set the station/AP to BGN and the LR mode.
      * - 802.11bgnax
        - Call ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B| WIFI_PROTOCOL_11G|WIFI_PROTOCOL_11N|WIFI_PROTOCOL_11AX)`` to set the station/ AP to 802.11bgnax mode.
      * - 802.11 BGNAXLR
        - Call ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B| WIFI_PROTOCOL_11G|WIFI_PROTOCOL_11N|WIFI_PROTOCOL_11AX|WIFI_PROTOCOL_LR)`` to set the station/ AP to 802.11bgnax and LR mode.
      * - 802.11 LR
        - Call ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_LR)`` to set the station/AP only to the LR mode.

          **This mode is an Espressif-patented mode which can achieve a one-kilometer line of sight range. Please make sure both the station and the AP are connected to an ESP device.**


.. only:: esp32c5

    - **2.4 GHz band**: Supports 802.11b, 802.11bg, 802.11bgn, 802.11bgnax, and Espressif's proprietary LR mode.
    - **5 GHz band**: Supports 802.11a, 802.11an, 802.11anac, and 802.11anacax.

    {IDF_TARGET_NAME} supports configuring Wi-Fi protocol modes for the 2.4 GHz and 5 GHz bands separately. It is recommended to use :cpp:func:`esp_wifi_set_protocols()` for this purpose. The legacy API :cpp:func:`esp_wifi_set_protocol()` is also supported.

    **Recommended Usage**

    Use the new API :cpp:func:`esp_wifi_set_protocols()` to configure each band independently:

    .. code-block:: c

        // Set 2.4 GHz to use 802.11bgnax, and 5 GHz to use 802.11anacax
        wifi_protocols_t protocols = {
            .ghz_2g = WIFI_PROTOCOL_11B | WIFI_PROTOCOL_11G | WIFI_PROTOCOL_11N | WIFI_PROTOCOL_11AX,
            .ghz_5g = WIFI_PROTOCOL_11A | WIFI_PROTOCOL_11N | WIFI_PROTOCOL_11AC | WIFI_PROTOCOL_11AX,
        };
        esp_wifi_set_protocols(WIFI_IF_STA, &protocols);

    **Legacy Usage**

    Use the legacy API :cpp:func:`esp_wifi_set_protocol()` to configure the protocol mode for 2.4 GHz band or 5 GHz band:

    .. code-block:: c

        // Set band mode to 2.4 GHz band
        esp_wifi_set_band_mode(WIFI_BAND_MODE_2G_ONLY);

        // Set protocol of station to 802.11bgnax
        uint8_t protocol = WIFI_PROTOCOL_11B | WIFI_PROTOCOL_11G | WIFI_PROTOCOL_11N | WIFI_PROTOCOL_11AX;
        esp_wifi_set_protocol(WIFI_IF_STA, protocol);

    .. note::

        - The new API `esp_wifi_set_protocols()` allows configuring both bands simultaneously and is recommended for use on {IDF_TARGET_NAME}.
        - The function ``esp_wifi_set_protocol()`` is suitable for single-band scenarios, such as when ``WIFI_BAND_MODE_2G_ONLY`` or ``WIFI_BAND_MODE_5G_ONLY`` is used. It only takes effect on the currently connected band. For example, if the interface is operating on the 5 GHz band, any configuration for the 2.4 GHz band will be ignored.
        - If the configuration includes unsupported protocol combinations, the function will return an error.
        - To enable Espressif's proprietary LR mode, make sure to include `WIFI_PROTOCOL_LR` in the 2.4 GHz protocol configuration.


.. only:: esp32c2

    .. list-table::
      :header-rows: 1
      :widths: 15 55

      * - Protocol Mode
        - Description
      * - 802.11b
        - Call ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B)`` to set the station/AP to 802.11b-only mode.
      * - 802.11bg
        - Call ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B|WIFI_PROTOCOL_11G)`` to set the station/AP to 802.11bg mode.
      * - 802.11g
        - Call ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B|WIFI_PROTOCOL_11G) and esp_wifi_config_11b_rate(ifx, true)`` to set the station/AP to 802.11g mode.
      * - 802.11bgn
        - Call ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B| WIFI_PROTOCOL_11G|WIFI_PROTOCOL_11N)`` to set the station/ AP to BGN mode.
      * - 802.11gn
        - Call ``esp_wifi_set_protocol(ifx, WIFI_PROTOCOL_11B|WIFI_PROTOCOL_11G|WIFI_PROTOCOL_11N)`` and ``esp_wifi_config_11b_rate(ifx, true)`` to set the station/AP to 802.11gn mode.


Wi-Fi 帯域幅モード
++++++++++++++++++

.. only:: esp32 or esp32s2 or esp32c3 or esp32s3

    {IDF_TARGET_NAME} は現在、20 MHz と 40 MHz の帯域幅モードに対応しています。これらはプロトコルモードと組み合わせて使います。よくある組み合わせは次のとおりです。

    - **HT20**: 帯域幅 20 MHz の 802.11n
    - **HT40**: 帯域幅 40 MHz の 802.11n

    .. note::

        - 40 MHz の帯域幅モードは、802.11n モードでのみ対応しています。

    アプリケーションは :cpp:func:`esp_wifi_set_bandwidth()` API で、現在のインターフェースの帯域幅モードを設定できます。

    例:

    .. code-block:: c

        // Set STA interface protocol to 802.11bgn
        uint8_t protocol = WIFI_PROTOCOL_11B | WIFI_PROTOCOL_11G | WIFI_PROTOCOL_11N;
        esp_wifi_set_protocol(WIFI_IF_STA, protocol);

        // Set STA interface bandwidth to 40 MHz
        esp_wifi_set_bandwidth(WIFI_IF_STA, WIFI_BW40);

.. only:: esp32c6

    {IDF_TARGET_NAME} は現在、20 MHz と 40 MHz の帯域幅モードに対応しています。これらはプロトコルモードと組み合わせて使います。よくある組み合わせは次のとおりです。

    - **HT20**: 帯域幅 20 MHz の 802.11n
    - **HT40**: 帯域幅 40 MHz の 802.11n
    - **HE20**: 帯域幅 20 MHz の 802.11ax

    .. note::

        - 40 MHz の帯域幅モードは、802.11n モードでのみ対応しています。

    アプリケーションは :cpp:func:`esp_wifi_set_bandwidth()` API で、現在のインターフェースの帯域幅モードを設定できます。

    例:

    .. code-block:: c

        // Set protocol of station to 802.11bgn
        uint8_t protocol = WIFI_PROTOCOL_11B | WIFI_PROTOCOL_11G | WIFI_PROTOCOL_11N;
        esp_wifi_set_protocol(WIFI_IF_STA, protocol);

        // Set bandwidth of station to 40 MHz
        esp_wifi_set_bandwidth(WIFI_IF_STA, WIFI_BW40);

.. only:: esp32c5

    {IDF_TARGET_NAME} は現在、20 MHz と 40 MHz の 2 つの帯域幅モードに対応しています。これらはプロトコルモードと組み合わせて使います。よくある組み合わせは次のとおりです。

    - **HT20**: 802.11n/11an、帯域幅 20 MHz
    - **HT40**: 802.11n/11an、帯域幅 40 MHz
    - **HE20**: 802.11ax、帯域幅 20 MHz

    .. note::

        - 40 MHz の帯域幅モードは、802.11n（2.4 GHz）または 802.11an（5 GHz）のモードでのみ対応しています。

    アプリケーションは :cpp:func:`esp_wifi_set_bandwidths()` API で、2.4 GHz 帯と 5 GHz 帯の帯域幅を別々に設定できます。

    例:

    .. code-block:: c

        // Set 2.4 GHz to use 802.11bgnax, and 5 GHz to use 802.11an
        wifi_protocols_t protocols = {
            .ghz_2g = WIFI_PROTOCOL_11B | WIFI_PROTOCOL_11G | WIFI_PROTOCOL_11N | WIFI_PROTOCOL_11AX,
            .ghz_5g = WIFI_PROTOCOL_11A | WIFI_PROTOCOL_11N,
        };
        esp_wifi_set_protocols(WIFI_IF_STA, &protocols);

        // Set bandwidth to 20 MHz for 2.4 GHz band and 40 MHz for 5 GHz band
        wifi_bandwidths_t bw = {
            .ghz_2g = WIFI_BW20,
            .ghz_5g = WIFI_BW40
        };
        esp_wifi_set_bandwidths(WIFI_IF_STA, &bw);

    .. note::

        - `.ghz_2g` を 0 にすると、5 GHz の帯域幅だけが更新され、2.4 GHz の帯域幅は変わりません。
        - `.ghz_5g` を 0 にすると、2.4 GHz の帯域幅だけが更新され、5 GHz の帯域幅は変わりません。

    **従来の使い方**

    従来の API :cpp:func:`esp_wifi_set_bandwidth()` で、2.4 GHz 帯または 5 GHz 帯の帯域幅を設定します。

    .. code-block:: c

          // Set band mode to 5 GHz band
          esp_wifi_set_band_mode(WIFI_BAND_MODE_5G_ONLY);

          // Set protocol of the station interface to 802.11an
          uint8_t protocol = WIFI_PROTOCOL_11A | WIFI_PROTOCOL_11N;
          esp_wifi_set_protocol(WIFI_IF_STA, protocol);

          // Set bandwidth of the station interface to 40 MHz
          esp_wifi_set_bandwidth(WIFI_IF_STA, WIFI_BW40);

    .. note::

        - 新しい API :cpp:func:`esp_wifi_set_bandwidths()` は、2.4 GHz と 5 GHz の帯域幅を同時に設定できます。{IDF_TARGET_NAME} では、この API の使用を推奨します。
        - ``esp_wifi_set_bandwidth()`` は、``WIFI_BAND_MODE_2G_ONLY`` や ``WIFI_BAND_MODE_5G_ONLY`` のような単一帯域の場面に向いています。現在接続している帯域にだけ作用します。たとえば、インターフェースが 5 GHz 帯にあるとき、2.4 GHz の帯域幅設定は無視されます。
        - 設定した帯域幅が現在の帯域で対応していない場合、関数はエラーを返します。

.. only:: esp32c2

    {IDF_TARGET_NAME} は現在、20 MHz の帯域幅モードだけに対応しています。

.. only:: esp32 or esp32s2 or esp32c3 or esp32s3 or esp32c5 or esp32c6

    ロングレンジ（LR）
    ++++++++++++++++++

    ロングレンジ（LR）モードは Espressif の特許モードで、見通しで 1 km の距離を達成できます。従来の 802.11b モードと比べ、受信感度が高く、耐干渉性が強く、伝送距離が長くなります。

    LR の互換性
    ***********

    LR は 2.4 GHz 帯で動作する Espressif 独自の Wi-Fi モードです。LR でのデータ送受信に対応しているのは、ESP32 シリーズのチップ（ESP32-C2 を除く）だけです。互換性を保つため、LR に対応していないデバイスへ接続しているときは、ESP32 デバイスは LR のデータレートを使ってはいけません。適切な Wi-Fi モードを設定することで、これを実現できます。

    - ネゴシエートされたモードが LR に対応している場合、ESP32 デバイスは LR レートでデータを送信できます。
    - それ以外の場合は、従来の Wi-Fi データレートを使う必要があります。

    次の表は、2.4 GHz 帯での Wi-Fi モードのネゴシエーションを示します。

    .. only:: esp32 or esp32s2 or esp32c3 or esp32s3

        +-------+-----+----+---+-------+------+-----+----+
        |AP\STA | BGN | BG | B | BGNLR | BGLR | BLR | LR |
        +=======+=====+====+===+=======+======+=====+====+
        | BGN   | BGN | BG | B | BGN   | BG   | B   | -  |
        +-------+-----+----+---+-------+------+-----+----+
        | BG    | BG  | BG | B | BG    | BG   | B   | -  |
        +-------+-----+----+---+-------+------+-----+----+
        | B     | B   | B  | B | B     | B    | B   | -  |
        +-------+-----+----+---+-------+------+-----+----+
        | BGNLR | -   | -  | - | BGNLR | BGLR | BLR | LR |
        +-------+-----+----+---+-------+------+-----+----+
        | BGLR  | -   | -  | - | BGLR  | BGLR | BLR | LR |
        +-------+-----+----+---+-------+------+-----+----+
        | BLR   | -   | -  | - | BLR   | BLR  | BLR | LR |
        +-------+-----+----+---+-------+------+-----+----+
        | LR    | -   | -  | - | LR    | LR   | LR  | LR |
        +-------+-----+----+---+-------+------+-----+----+

    .. only:: esp32c5 or esp32c6

        +---------+-------+-----+----+---+---------+-------+------+-----+----+
        | AP\STA  | BGNAX | BGN | BG | B | BGNAXLR | BGNLR | BGLR | BLR | LR |
        +=========+=======+=====+====+===+=========+=======+======+=====+====+
        | BGNAX   | BGAX  | BGN | BG | B | BGAX    | BGN   | BG   | B   | -  |
        +---------+-------+-----+----+---+---------+-------+------+-----+----+
        | BGN     | BGN   | BGN | BG | B | BGN     | BGN   | BG   | B   | -  |
        +---------+-------+-----+----+---+---------+-------+------+-----+----+
        | BG      | BG    | BG  | BG | B | BG      | BG    | BG   | B   | -  |
        +---------+-------+-----+----+---+---------+-------+------+-----+----+
        | B       | B     | B   | B  | B | B       | B     | B    | B   | -  |
        +---------+-------+-----+----+---+---------+-------+------+-----+----+
        | BGNAXLR | -     | -   | -  | - | BGAXLR  | BGNLR | BGLR | BLR | LR |
        +---------+-------+-----+----+---+---------+-------+------+-----+----+
        | BGNLR   | -     | -   | -  | - | BGNLR   | BGNLR | BGLR | BLR | LR |
        +---------+-------+-----+----+---+---------+-------+------+-----+----+
        | BGLR    | -     | -   | -  | - | BGLR    | BGLR  | BGLR | BLR | LR |
        +---------+-------+-----+----+---+---------+-------+------+-----+----+
        | BLR     | -     | -   | -  | - | BLR     | BLR   | BLR  | BLR | LR |
        +---------+-------+-----+----+---+---------+-------+------+-----+----+
        | LR      | -     | -   | -  | - | LR      | LR    | LR   | LR  | LR |
        +---------+-------+-----+----+---+---------+-------+------+-----+----+

    上の表では、行が AP の Wi-Fi モード、列がステーションの Wi-Fi モードです。「-」は、AP とステーションの Wi-Fi モードに互換性がないことを示します。

    表から、次のことが分かります。

    - LR を有効にした {IDF_TARGET_NAME} の AP は、ビーコンを LR モードで送るため、従来の 802.11 モードと互換性がありません。
    - モードが LR のみではない、LR を有効にした {IDF_TARGET_NAME} のステーションは、従来の 802.11 モードと互換性があります。
    - ステーションと AP の両方が ESP32 シリーズのチップ（ESP32-C2 を除く）で、両方とも LR モードを有効にしている場合、ネゴシエートされたモードは LR に対応します。

    ネゴシエートされた Wi-Fi モードが従来の 802.11 モードと LR モードの両方に対応している場合、Wi-Fi モードに応じて最適なデータレートを自動的に選ぶのは Wi-Fi ドライバーの役割です。アプリケーションはこれを意識しなくて構いません。

    従来の Wi-Fi デバイスへの LR の影響
    ***********************************

    LR レートでのデータ送信は、次の理由により、従来の Wi-Fi デバイスに影響しません。

    - LR モードの CCA とバックオフの処理は、802.11 の仕様と一致しています。
    - 従来の Wi-Fi デバイスは、CCA で LR 信号を検出し、バックオフできます。

    言い換えると、LR モードでの送信の影響は、802.11b モードの場合と同程度です。

    LR の伝送距離
    *************

    LR の受信感度の利得は、従来の 802.11b モードより約 4 dB 大きくなります。理論上、伝送距離は 11B の約 2 倍から 2.5 倍です。

    LR のスループット
    *****************

    LR レートのスループットは非常に限られます。PHY の生データレートである LR が、1/2 Mbps と 1/4 Mbps だからです。

    LR を使うとき
    *************

    LR を使う一般的な条件は、次のとおりです。

    - AP とステーションの両方が Espressif デバイスです。
    - 長距離の Wi-Fi 接続とデータ送信が必要です。
    - 遠隔デバイスの制御のように、必要なデータスループットが非常に小さいです。


.. only:: esp32c5

    動的周波数選択（DFS）
    +++++++++++++++++++++

    5 GHz の Wi-Fi 帯域では、一部のチャネル（たとえばチャネル 52 から 144）が、気象レーダーなどの重要なシステムとスペクトルを共有しています。これらのシステムへの干渉を避けるため、Wi-Fi デバイスはこれらのチャネルで動作する前に、特定の検出とチャネル切り替えの仕組みを実行する必要があります。これが **動的周波数選択（DFS）** です。

    DFS を有効にすると、デバイスはより多くの 5 GHz チャネルを使えるようになり、ネットワーク容量が増えて干渉が減ります。高密度な配置や、高い帯域幅が必要な用途で、特に有効です。DFS チャネルの範囲は国や地域によって異なることがあります。詳細は :component_file:`esp_wifi/regulatory/esp_wifi_regulatory.txt` を参照してください。

    {IDF_TARGET_NAME} は 5 GHz 帯の DFS チャネルに対応していますが、対応しているのは **パッシブレーダー検出** だけです。

    .. list-table::
      :header-rows: 1
      :widths: 20 60

      * - 種類
        - 説明
      * - パッシブレーダー検出に対応
        - スキャン中、デバイスは DFS チャネルを聴取し、DFS チャネルで動作しているアクセスポイント（AP）を検出して、それらに接続できます。AP がレーダー信号を検出し、チャネル切り替えアナウンス（CSA）で別のチャネルへ切り替えると、{IDF_TARGET_NAME} は AP に従って新しいチャネルへ移ります。
      * - アクティブレーダー検出には未対応
        - {IDF_TARGET_NAME} はアクティブレーダー検出に **対応していません**。そのため、SoftAP モードで DFS AP として動作できません。

    .. note::

        - STA モードでは、スキャン中にそのチャネルが検出されていれば、{IDF_TARGET_NAME} は DFS チャネルで動作している AP に接続できます。
        - SoftAP モードでは、規制要件に従うため、{IDF_TARGET_NAME} が DFS チャネルで動作することは認められていません。
        - STA と SoftAP の共存モードでは、次のとおりです。

          1. STA が DFS チャネル上の AP に接続した場合、SoftAP は CSA（チャネル切り替えアナウンス）を使って、同じ DFS チャネルへ切り替えることができます。
          2. STA が切断すると、SoftAP は規制への適合を保つため、CSA で DFS 以外のチャネルへ戻ります。
          3. SoftAP が DFS チャネルで動作することを完全に防ぐには、:cpp:func:`esp_wifi_set_country()` を呼び、``policy`` を ``WIFI_COUNTRY_POLICY_MANUAL`` に設定し、``wifi_5g_channel_mask`` を現在の国や地域の DFS 以外のチャネルに制限します。``wifi_5g_channel_mask`` が有効になるのは、policy が ``WIFI_COUNTRY_POLICY_MANUAL`` のときだけです。注意: この場合、目的の AP が DFS チャネルで動作していると、STA はその AP に接続できません。各国や地域の DFS チャネルの範囲は、:component_file:`esp_wifi/regulatory/esp_wifi_regulatory.txt` を参照してください。

..

.. _wifi-country-code:
.. _Wi-Fi の国コード:

Wi-Fi の国コード
++++++++++++++++++++++++++++

.. only:: esp32 or esp32c2 or esp32s2 or esp32c3 or esp32s3 or esp32c6

    :cpp:func:`esp_wifi_set_country()` を呼んで、国情報を設定します。次の表は、各フィールドを詳しく説明します。これらのフィールドを設定する前に、現地の 2.4 GHz の RF 運用規制を確認してください。

    .. list-table::
      :header-rows: 1
      :widths: 15 55

      * - フィールド
        - 説明
      * - cc[3]
        - 国コード文字列です。この属性は、ステーションまたは AP が動作している国、あるいは国ではない主体を識別します。国の場合、この文字列の先頭 2 オクテットは、文書 ISO/IEC3166-1 で説明されている 2 文字の国情報です。3 番目のオクテットは、次のいずれかです。

          - ASCII の空白文字。ステーションまたは AP が従う規制が、その国の現在の周波数帯におけるすべての環境を含むことを意味します。
          - ASCII 文字「O」。ステーションまたは AP が従う規制が、屋外環境のみであることを意味します。
          - ASCII 文字「I」。ステーションまたは AP が従う規制が、屋内環境のみであることを意味します。
          - ASCII 文字「X」。ステーションまたは AP が、国ではない主体の下で動作していることを意味します。国ではない主体の先頭 2 オクテットは、2 つの ASCII 文字「XX」です。
          - 現在使用している Operating Class テーブル番号のバイナリ表現です。IEEE Std 802.11-2020 の Annex E を参照してください。

      * - schan
        - 開始チャネルです。ステーションまたは AP が動作できる規制における、最小のチャネル番号です。
      * - nchan
        - 規制で定められたチャネルの総数です。たとえば schan が 1、nchan が 13 なら、ステーションまたは AP はチャネル 1 から 13 でデータを送信できます。
      * - policy
        - 国ポリシーです。設定した国情報が、接続先 AP の国情報と食い違うとき、どの国情報を使うかをこのフィールドが制御します。関連するポリシーの詳細は、次の説明を参照してください。


    既定の国情報は次のとおりです::

        wifi_country_t config = {
            .cc = "01",
            .schan = 1,
            .nchan = 11,
          .policy = WIFI_COUNTRY_POLICY_AUTO,
        };

    Wi-Fi モードがステーションと AP の共存モードのとき、両者は設定された同じ国情報を共有します。ステーションが接続した AP の国情報が、設定した国情報と異なることがあります。たとえば、設定したステーションの国情報は次のとおりです::

        wifi_country_t config = {
            .cc = "JP",
            .schan = 1,
            .nchan = 14,
            .policy = WIFI_COUNTRY_POLICY_AUTO,
        };

    一方、接続した AP の国情報は次のとおりです::

        wifi_country_t config = {
            .cc = "CN",
            .schan = 1,
            .nchan = 13,
        ;

    この場合、接続した AP の国情報が使われます。

    次の表は、Wi-Fi モードと国ポリシーの組み合わせごとに、どの国情報が使われるかを示します。アクティブスキャンへの影響も説明します。

    .. list-table::
      :header-rows: 1
      :widths: 15 15 35

      * - Wi-Fi モード
        - ポリシー
        - 説明
      * - ステーション
        - WIFI_COUNTRY_POLICY_AUTO
        - 接続した AP のビーコンに国 IE がある場合、国情報はビーコン内の国情報と同じになります。それ以外では、既定の国情報を使います。

          スキャンでは、次のとおりです。

            チャネル 1 から 11 はアクティブスキャン、チャネル 12 から 14 はパッシブスキャンを使います。

          次の点に常に注意してください。非表示 SSID の AP があり、ステーションがパッシブスキャンのチャネルに設定されていると、パッシブスキャンではその AP を見つけられません。言い換えると、すべてのチャネルで非表示 SSID の AP を見つけたい場合は、国情報のポリシーを WIFI_COUNTRY_POLICY_MANUAL に設定してください。

      * - ステーション
        - WIFI_COUNTRY_POLICY_MANUAL
        - 常に、設定した国情報を使います。

          スキャンでは、次のとおりです。

            schan から schan+nchan-1 まで、アクティブスキャンを使います。

      * - AP
        - WIFI_COUNTRY_POLICY_AUTO
        - 常に、設定した国情報を使います。

      * - AP
        - WIFI_COUNTRY_POLICY_MANUAL
        - 常に、設定した国情報を使います。

      * - ステーション/AP 共存
        - WIFI_COUNTRY_POLICY_AUTO
        - ステーション: ポリシー WIFI_COUNTRY_POLICY_AUTO のステーションモードと同じです。AP: ステーションが外部 AP に接続していない場合、AP は設定した国情報を使います。ステーションが外部 AP に接続している場合、AP の国情報はステーションと同じになります。

      * - ステーション/AP 共存
        - WIFI_COUNTRY_POLICY_MANUAL
        - ステーション: ポリシー WIFI_COUNTRY_POLICY_MANUAL のステーションモードと同じです。AP: ポリシー WIFI_COUNTRY_POLICY_MANUAL の AP モードと同じです。

.. only:: esp32c5

    :cpp:func:`esp_wifi_set_country()` は、国や地域の情報を設定する関数です。次の表は、各フィールドの意味を示します。これらのフィールドを設定する前に、現地の 2.4 GHz と 5 GHz の RF 規制を参照してください。

    .. list-table::
      :header-rows: 1
      :widths: 15 55

      * - フィールド
        - 説明
      * - cc[3]
        - ステーションまたは AP の国や地域、あるいは国ではない主体を識別する、国や地域のコード文字列です。国や地域の場合、先頭 2 バイトは ISO/IEC 3166-1 の 2 文字の国コード規格に従います。3 番目のバイトの意味は、次のとおりです。

          - 空白文字（ASCII）: その国や地域では、対応する周波数帯をすべての環境で使用できます。
          - 文字 `'O'`: 屋外環境でのみ使用できます。
          - 文字 `'I'`: 屋内環境でのみ使用できます。
          - 文字 `'X'`: 国ではない主体です。この場合、先頭 2 文字は `'XX'` にしてください。
          - バイナリの運用クラス番号です。IEEE Std 802.11-2020 の Appendix E を参照しています。

      * - schan
        - 開始チャネル番号です。設定した国や地域で、2.4 GHz 帯に許可される最小チャネルを示します。
      * - nchan
        - チャネル数です。2.4 GHz 帯で許可されるチャネルの総数を定義します。たとえば `schan = 1` かつ `nchan = 13` なら、チャネル 1 から 13 が許可されます。
      * - policy
        - 国や地域のポリシーです。設定した国や地域が接続先 AP のものと食い違うとき、どの情報を使うかをこのフィールドが決めます。詳細は後述します。
      * - wifi_5g_channel_mask
        - ステーションまたは AP に許可する 5 GHz チャネルを示すビットマスクです。チャネル番号とビットの対応は :cpp:enum:`wifi_5g_channel_bit_t` を参照してください。マスクが 0 のとき、5 GHz チャネルは現地の規制に従って許可されます。設定したマスクが有効になるのは、``policy`` が ``WIFI_COUNTRY_POLICY_MANUAL`` のときだけです。DFS チャネルを無効にするには、マスクを現在の国や地域の DFS 以外のチャネルに制限します。その場合、STA は DFS チャネルで動作している AP に接続できなくなります。

    既定の設定例は次のとおりです::

        wifi_country_t config = {
            .cc = "01",
            .schan = 1,
            .nchan = 11,
            .wifi_5g_channel_mask = 0xfe,
            .policy = WIFI_COUNTRY_POLICY_AUTO,
        };

    Wi-Fi がステーションと AP の共存モードのとき、両方は同じ国や地域の情報を使います。接続した AP の国や地域の情報が、ステーションにあらかじめ設定した情報と異なることがあります。たとえば、次のとおりです。

    ステーションの設定::

        wifi_country_t config = {
            .cc = "JP",
            .schan = 1,
            .nchan = 14,
            .wifi_5g_channel_mask = 0xfe,
            .policy = WIFI_COUNTRY_POLICY_AUTO,
        };

    接続した AP の設定::

        wifi_country_t config = {
            .cc = "CN",
            .schan = 1,
            .nchan = 13,
        };

    この場合、接続した AP の国や地域の情報が使われます。

    次の表は、Wi-Fi モードとポリシーの組み合わせごとに、どの国や地域の情報が使われるかと、スキャンの振る舞いの違いを説明します。

    .. list-table::
      :header-rows: 1
      :widths: 15 15 35

      * - Wi-Fi モード
        - ポリシー
        - 説明
      * - ステーションモード
        - WIFI_COUNTRY_POLICY_AUTO
        - 接続した AP のビーコンに国や地域の情報 IE がある場合、その情報を使います。それ以外では、既定の設定を使います。

          スキャンの振る舞いは、次のとおりです。

            - 2.4 GHz 帯: チャネル 1 から 11 はアクティブスキャン、チャネル 12 から 14 はパッシブスキャン
            - 5 GHz 帯: DFS 以外のチャネルはアクティブスキャン、DFS チャネルはパッシブスキャン

          注意: 非表示 SSID の AP がパッシブスキャンのチャネルにあると、スキャンでその AP を見つけられないことがあります。すべてのチャネルで非表示 SSID を見つけるには、`WIFI_COUNTRY_POLICY_MANUAL` を使ってください。

      * - ステーションモード
        - WIFI_COUNTRY_POLICY_MANUAL
        - 常に、設定した国や地域の情報を使います。

          スキャンの振る舞いは、次のとおりです。

            - 2.4 GHz 帯: `schan` から `schan + nchan - 1` までのチャネルをスキャンします。
            - 5 GHz 帯: `wifi_5g_channel_mask` が示す、対応しているチャネルをスキャンします。

      * - AP モード
        - WIFI_COUNTRY_POLICY_AUTO
        - 常に、設定した国や地域の情報を使います。
      * - AP モード
        - WIFI_COUNTRY_POLICY_MANUAL
        - 常に、設定した国や地域の情報を使います。
      * - ステーション/AP 共存モード
        - WIFI_COUNTRY_POLICY_AUTO
        - `WIFI_COUNTRY_POLICY_AUTO` のステーションモードと同じ振る舞いです。

          ステーションがどの AP にも接続していない場合、AP は設定した国や地域の情報を使います。
          ステーションが外部 AP に接続している場合、AP はステーションが取得した国や地域の情報を使います。

      * - ステーション/AP 共存モード
        - WIFI_COUNTRY_POLICY_MANUAL
        - `WIFI_COUNTRY_POLICY_MANUAL` のステーションモードと同じ振る舞いです。AP は常に、設定した国や地域の情報を使います。


ホームチャネル
**************

AP モードでは、ホームチャネルは AP のチャネルです。ステーションモードでは、ホームチャネルはステーションが接続している AP のチャネルです。ステーションと AP の共存モードでは、AP とステーションのホームチャネルは同じである必要があり、異なる場合は常にステーションのホームチャネルが優先されます。たとえば、AP がチャネル 6 にあり、ステーションがチャネル 9 の AP に接続したとします。ステーションのホームチャネルの方が優先度が高いため、AP はステーションと同じホームチャネルになるよう、チャネルを 6 から 9 へ切り替える必要があります。チャネルの切り替え中、AP モードの {IDF_TARGET_NAME} は、チャネル切り替えアナウンス（CSA）で、接続中のステーションにチャネルの移行を通知します。チャネル切り替えに対応しているステーションは、AP から切断して再接続することなく移行します。


.. _wifi-menuconfig:

Wi-Fi の menuconfig
-------------------

.. _wifi-buffer-configure:

Wi-Fi バッファの設定
++++++++++++++++++++

既定のバッファ数や種類を変更するときは、データパスでバッファがどう割り当てられ、解放されるかの概要も役立ちます。次の図は、TX 方向のこの処理を示します。

.. blockdiag::
    :caption: TX バッファの割り当て
    :align: center

    blockdiag buffer_allocation_tx {

        # global attributes
        node_height = 60;
        node_width = 100;
        span_width = 50;
        span_height = 20;
        default_shape = roundedbox;

        # labels of diagram nodes
        APPL_TASK [label="Application\n task", fontsize=12];
        LwIP_TASK [label="LwIP\n task", fontsize=12];
        WIFI_TASK [label="Wi-Fi\n task", fontsize=12];

        # labels of description nodes
        APPL_DESC [label="1> User data", width=120, height=25, shape=note, color=yellow];
        LwIP_DESC [label="2> Pbuf", width=120, height=25, shape=note, color=yellow];
        WIFI_DESC [label="3> Dynamic (Static)\n TX Buffer", width=150, height=40, shape=note, color=yellow];

        # node connections
        APPL_TASK -> LwIP_TASK -> WIFI_TASK
        APPL_DESC -> LwIP_DESC -> WIFI_DESC [style=none]
    }


説明:

 - アプリケーションは、送り出すデータを割り当てます。
 - アプリケーションは、TCP/IP やソケット関連の API を呼んでユーザーデータを送ります。これらの API は、LwIP で使う PBUF を割り当て、ユーザーデータをコピーします。
 - LwIP が Wi-Fi API を呼んで PBUF を送るとき、Wi-Fi API は「動的 TX バッファ」または「静的 TX バッファ」を割り当て、LwIP の PBUF をコピーして、最後にデータを送ります。

次の図は、RX 方向でバッファがどう割り当てられ、解放されるかを示します。

.. blockdiag::
    :caption: RX バッファの割り当て
    :align: center

    blockdiag buffer_allocation_rx {

        # global attributes
        node_height = 60;
        node_width = 100;
        span_width = 40;
        span_height = 20;
        default_shape = roundedbox;

        # labels of diagram nodes
        APPL_TASK [label="Application\n task", fontsize=12];
        LwIP_TASK [label="LwIP\n task", fontsize=12];
        WIFI_TASK [label="Wi-Fi\n task", fontsize=12];
        WIFI_INTR [label="Wi-Fi\n interrupt", fontsize=12];

        # labels of description nodes
        APPL_DESC [label="4> User\n Data Buffer", height=40, shape=note, color=yellow];
        LwIP_DESC [label="3> Pbuf", height=40, shape=note, color=yellow];
        WIFI_DESC [label="2> Dynamic\n RX Buffer", height=40, shape=note, color=yellow];
        INTR_DESC [label="1> Static\n RX Buffer", height=40, shape=note, color=yellow];

        # node connections
        APPL_TASK <- LwIP_TASK <- WIFI_TASK <- WIFI_INTR
        APPL_DESC <- LwIP_DESC <- WIFI_DESC <- INTR_DESC [style=none]
    }

説明:

 - Wi-Fi ハードウェアは無線でパケットを受信し、パケットの内容を「静的 RX バッファ」へ置きます。これは「RX DMA バッファ」とも呼ばれます。
 - Wi-Fi ドライバーは「動的 RX バッファ」を割り当て、「静的 RX バッファ」をコピーし、「静的 RX バッファ」をハードウェアへ返します。
 - Wi-Fi ドライバーはパケットを上位層（LwIP）へ渡し、「動的 RX バッファ」を保持する PBUF を割り当てます。
 - アプリケーションは LwIP からデータを受け取ります。

次の表は、Wi-Fi 内部バッファの設定を示します。

.. list-table::
   :header-rows: 1
   :widths: 10 10 10 10 25

   * - バッファの種類
     - 割り当ての種類
     - 既定
     - 設定可能
     - 説明
   * - 静的 RX バッファ（ハードウェア RX バッファ）
     - 静的
     - 10 * 1600 Bytes
     - はい
     - DMA メモリの一種です。:cpp:func:`esp_wifi_init()` で初期化され、:cpp:func:`esp_wifi_deinit()` で解放されます。「静的 RX バッファ」は、ハードウェアの受信リストを構成します。無線でフレームを受信すると、ハードウェアはフレームをバッファへ書き込み、CPU に割り込みを発生させます。そのあと、Wi-Fi ドライバーはバッファの内容を読み、バッファをリストへ戻します。

       必要なら、アプリケーションは Wi-Fi が静的に割り当てるメモリを減らせます。この値を 10 から 6 にすると、6400 バイト節約できます。AMPDU 機能を無効にしない限り、6 未満への変更は推奨しません。
   * - 動的 RX バッファ
     - 動的
     - 32
     - はい
     - バッファ長は可変で、受信したフレームの長さによります。Wi-Fi ドライバーが「ハードウェア RX バッファ」からフレームを受け取ると、「動的 RX バッファ」をヒープから割り当てる必要があります。menuconfig で設定する動的 RX バッファの数は、まだ解放されていない動的 RX バッファの総数を制限します。
   * - 動的 TX バッファ
     - 動的
     - 32
     - はい
     - DMA メモリの一種です。ヒープに割り当てられます。上位層（LwIP）が Wi-Fi ドライバーへパケットを送るとき、まず「動的 TX バッファ」を割り当て、上位層のバッファをコピーします。

       動的 TX バッファと静的 TX バッファは、同時には使えません。
   * - 静的 TX バッファ
     - 静的
     - 16 * 1600Bytes
     - はい
     - DMA メモリの一種です。:cpp:func:`esp_wifi_init()` で初期化され、:cpp:func:`esp_wifi_deinit()` で解放されます。上位層（LwIP）が Wi-Fi ドライバーへパケットを送るとき、まず「静的 TX バッファ」を割り当て、上位層のバッファをコピーします。

       動的 TX バッファと静的 TX バッファは、同時には使えません。

       TX バッファは DMA バッファである必要があります。そのため、PSRAM を有効にした場合、TX バッファは静的である必要があります。
   * - 管理用ショートバッファ
     - 動的
     - 8
     - いいえ
     - Wi-Fi ドライバーの内部バッファです。
   * - 管理用ロングバッファ
     - 動的
     - 32
     - いいえ
     - Wi-Fi ドライバーの内部バッファです。
   * - 管理用ロングロングバッファ
     - 動的
     - 32
     - いいえ
     - Wi-Fi ドライバーの内部バッファです。

.. _wifi-nvs-flash:

Wi-Fi の NVS フラッシュ
++++++++++++++++++++++++

Wi-Fi の NVS フラッシュが有効なら、Wi-Fi API で設定したすべての Wi-Fi 設定はフラッシュへ保存され、次に電源投入または再起動したとき、Wi-Fi ドライバーはその設定で起動します。設定を永続メモリに保存する必要がない、独自の永続ストレージがある、デバッグのため、などの理由で、アプリケーションは Wi-Fi の NVS フラッシュを無効にできます。


トラブルシューティング
----------------------

別文書として、英語版の `Wireshark ユーザーガイド <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wireshark-user-guide.html>`_ を参照してください。
