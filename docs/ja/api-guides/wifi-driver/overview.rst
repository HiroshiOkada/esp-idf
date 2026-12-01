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


Wi-Fi Bandwidth Mode
++++++++++++++++++++++

.. only:: esp32 or esp32s2 or esp32c3 or esp32s3

    {IDF_TARGET_NAME} currently supports 20 MHz and 40 MHz bandwidth modes, which are used in combination with protocol modes. Common combinations include:

    - **HT20**: 802.11n with 20 MHz bandwidth
    - **HT40**: 802.11n with 40 MHz bandwidth

    .. note::

        - The 40 MHz bandwidth mode is only supported in 802.11n mode.

    Applications can use the :cpp:func:`esp_wifi_set_bandwidth()` API to set the bandwidth mode of the current interface.

    Example:

    .. code-block:: c

        // Set STA interface protocol to 802.11bgn
        uint8_t protocol = WIFI_PROTOCOL_11B | WIFI_PROTOCOL_11G | WIFI_PROTOCOL_11N;
        esp_wifi_set_protocol(WIFI_IF_STA, protocol);

        // Set STA interface bandwidth to 40 MHz
        esp_wifi_set_bandwidth(WIFI_IF_STA, WIFI_BW40);

.. only:: esp32c6

    {IDF_TARGET_NAME} currently supports 20 MHz and 40 MHz bandwidth modes, which are used in combination with protocol modes. Common combinations include:

    - **HT20**: 802.11n with 20 MHz bandwidth
    - **HT40**: 802.11n with 40 MHz bandwidth
    - **HE20**: 802.11ax with 20 MHz bandwidth

    .. note::

        - The 40 MHz bandwidth mode is only supported in 802.11n mode.

    Applications can use the :cpp:func:`esp_wifi_set_bandwidth()` API to set the bandwidth mode of the current interface.

    Example:

    .. code-block:: c

        // Set protocol of station to 802.11bgn
        uint8_t protocol = WIFI_PROTOCOL_11B | WIFI_PROTOCOL_11G | WIFI_PROTOCOL_11N;
        esp_wifi_set_protocol(WIFI_IF_STA, protocol);

        // Set bandwidth of station to 40 MHz
        esp_wifi_set_bandwidth(WIFI_IF_STA, WIFI_BW40);

.. only:: esp32c5

    {IDF_TARGET_NAME} currently supports two bandwidth modes, 20 MHz and 40 MHz, which are used in combination with protocol modes. Common combinations include:

    - **HT20**: 802.11n/11an, 20 MHz bandwidth
    - **HT40**: 802.11n/11an, 40 MHz bandwidth
    - **HE20**: 802.11ax, 20 MHz bandwidth

    .. note::

        - The 40 MHz bandwidth mode is only supported under 802.11n (2.4 GHz) or 802.11an (5 GHz) modes.

    Applications can use the :cpp:func:`esp_wifi_set_bandwidths()` API to set independent bandwidths for 2.4 GHz and 5 GHz bands.

    Example:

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

        - When `.ghz_2g` is set to 0, only the 5 GHz bandwidth is updated, and the 2.4 GHz bandwidth remains unchanged.
        - When `.ghz_5g` is set to 0, only the 2.4 GHz bandwidth is updated, and the 5 GHz bandwidth remains unchanged.

    **Legacy Usage**

    Use the legacy API :cpp:func:`esp_wifi_set_bandwidth()` to configure the bandwidth of the 2.4 GHz or 5 GHz band:

    .. code-block:: c

          // Set band mode to 5 GHz band
          esp_wifi_set_band_mode(WIFI_BAND_MODE_5G_ONLY);

          // Set protocol of the station interface to 802.11an
          uint8_t protocol = WIFI_PROTOCOL_11A | WIFI_PROTOCOL_11N;
          esp_wifi_set_protocol(WIFI_IF_STA, protocol);

          // Set bandwidth of the station interface to 40 MHz
          esp_wifi_set_bandwidth(WIFI_IF_STA, WIFI_BW40);

    .. note::

        - The new API :cpp:func:`esp_wifi_set_bandwidths()` can configure both 2.4 GHz and 5 GHz bandwidths simultaneously, and is recommended for use on {IDF_TARGET_NAME}.
        - ``esp_wifi_set_bandwidth()`` is suitable for single-band scenarios, such as ``WIFI_BAND_MODE_2G_ONLY`` or ``WIFI_BAND_MODE_5G_ONLY`` modes. It only affects the currently connected band. For example, if the interface is on the 5 GHz band, any 2.4 GHz bandwidth settings will be ignored.
        - If the configured bandwidth is not supported on the current band, the function will return an error.

.. only:: esp32c2

    {IDF_TARGET_NAME} currently supports only 20 MHz bandwidth mode.

.. only:: esp32 or esp32s2 or esp32c3 or esp32s3 or esp32c5 or esp32c6

    Long Range (LR)
    +++++++++++++++++++++++++

    Long Range (LR) mode is an Espressif-patented Wi-Fi mode which can achieve a one-kilometer line of sight range. Compared to the traditional 802.11b mode, it has better reception sensitivity, stronger anti-interference ability, and longer transmission distance.

    LR Compatibility
    *************************

    Since LR is an Espressif-unique Wi-Fi mode operating on the 2.4 GHz band, only ESP32-series chips (excluding the ESP32-C2) support LR data transmission and reception. To ensure compatibility, the ESP32 devices should NOT use LR data rates when connected to non-LR-capable devices. This can be enforced by configuring the appropriate Wi-Fi mode:

    - If the negotiated mode supports LR, ESP32 devices may transmit data at LR rates.
    - Otherwise, they must default to traditional Wi-Fi data rates.

    The following table depicts the Wi-Fi mode negotiation on 2.4 GHz band:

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

    In the above table, the row is the Wi-Fi mode of AP and the column is the Wi-Fi mode of station. The "-" indicates Wi-Fi mode of the AP and station are not compatible.

    According to the table, the following conclusions can be drawn:

    - For LR-enabled AP of {IDF_TARGET_NAME}, it is incompatible with traditional 802.11 mode, because the beacon is sent in LR mode.
    - For LR-enabled station of {IDF_TARGET_NAME} whose mode is NOT LR-only mode, it is compatible with traditional 802.11 mode.
    - If both station and AP are ESP32 series chips devices (except ESP32-C2) and both of them have enabled LR mode, the negotiated mode supports LR.

    If the negotiated Wi-Fi mode supports both traditional 802.11 mode and LR mode, it is the Wi-Fi driver's responsibility to automatically select the best data rate in different Wi-Fi modes and the application can ignore it.

    LR Impacts to Traditional Wi-Fi Device
    ***************************************

    The data transmission in LR rate has no impacts on the traditional Wi-Fi device because:

    - The CCA and backoff process in LR mode are consistent with 802.11 specification.
    - The traditional Wi-Fi device can detect the LR signal via CCA and do backoff.

    In other words, the transmission impact in LR mode is similar to that in 802.11b mode.

    LR Transmission Distance
    *************************

    The reception sensitivity gain of LR is about 4 dB larger than that of the traditional 802.11b mode. Theoretically, the transmission distance is about 2 to 2.5 times the distance of 11B.

    LR Throughput
    *************************

    The LR rate has very limited throughput, because the raw PHY data rate LR is 1/2 Mbps and 1/4 Mbps.

    When to Use LR
    *************************

    The general conditions for using LR are:

    - Both the AP and station are Espressif devices.
    - Long distance Wi-Fi connection and data transmission is required.
    - Data throughput requirements are very small, such as remote device control.


.. only:: esp32c5

    Dynamic Frequency Selection (DFS)
    +++++++++++++++++++++++++++++++++++++++++++++++++++++++

    In the 5 GHz Wi-Fi band, certain channels (e.g., channels 52–144) share spectrum with critical systems such as weather radars. To avoid interference with these systems, Wi-Fi devices must perform specific detection and channel switching mechanisms before operating on these channels—this is known as **Dynamic Frequency Selection (DFS)**.

    Enabling DFS allows devices to access more 5 GHz channels, thereby increasing network capacity and reducing interference. This is especially beneficial in high-density deployments or applications that require high bandwidth. The range of DFS channels may vary by country or region; see :component_file:`esp_wifi/regulatory/esp_wifi_regulatory.txt` for details.

    {IDF_TARGET_NAME} supports DFS channels in the 5 GHz band, but only supports **passive radar detection**.

    .. list-table::
      :header-rows: 1
      :widths: 20 60

      * - Type
        - Description
      * - Passive Radar Detection Supported
        - During scanning, the device can listen to DFS channels, detect access points (APs) operating on DFS channels, and connect to them. If the AP detects radar signals and switches to another channel using Channel Switch Announcement (CSA), {IDF_TARGET_NAME} will follow the AP to the new channel.
      * - Active Radar Detection Not Supported
        - {IDF_TARGET_NAME} **does not support** active radar detection and therefore cannot operate as a DFS AP in SoftAP mode.

    .. note::

        - In STA mode, {IDF_TARGET_NAME} can connect to APs operating on DFS channels, provided those channels are detected during scanning.
        - In SoftAP mode, {IDF_TARGET_NAME} is not allowed to operate on DFS channels to comply with regulatory requirements.
        - In STA+SoftAP coexistence mode:

          1. If the STA connects to an AP on a DFS channel, the SoftAP is allowed to switch to the same DFS channel using CSA (Channel Switch Announcement).
          2. When the STA disconnects, the SoftAP will switch back to a non-DFS channel via CSA to remain compliant with regulations.
          3. To completely prevent the SoftAP from operating on DFS channels, call :cpp:func:`esp_wifi_set_country()` to set ``policy`` to ``WIFI_COUNTRY_POLICY_MANUAL`` and restrict ``wifi_5g_channel_mask`` to the non-DFS channels of the current country/region. ``wifi_5g_channel_mask`` takes effect only when policy is ``WIFI_COUNTRY_POLICY_MANUAL``. Note: in this case, if the target AP operates on a DFS channel, the STA cannot connect to that AP. See :component_file:`esp_wifi/regulatory/esp_wifi_regulatory.txt` for the DFS channel range of each country/region.

..

.. _wifi-country-code:
.. _Wi-Fi の国コード:

Wi-Fi の国コード
++++++++++++++++++++++++++++

.. only:: esp32 or esp32c2 or esp32s2 or esp32c3 or esp32s3 or esp32c6

    Call :cpp:func:`esp_wifi_set_country()` to set the country info. The table below describes the fields in detail. Please consult local 2.4 GHz RF operating regulations before configuring these fields.

    .. list-table::
      :header-rows: 1
      :widths: 15 55

      * - Field
        - Description
      * - cc[3]
        - Country code string. This attribute identifies the country or noncountry entity in which the station/AP is operating. If it is a country, the first two octets of this string is the two-character country info as described in the document ISO/IEC3166-1. The third octet is one of the following:

          - an ASCII space character, which means the regulations under which the station/AP is operating encompass all environments for the current frequency band in the country.
          - an ASCII ‘O’ character, which means the regulations under which the station/AP is operating are for an outdoor environment only.
          - an ASCII ‘I’ character, which means the regulations under which the station/AP is operating are for an indoor environment only.
          - an ASCII ‘X’ character, which means the station/AP is operating under a noncountry entity. The first two octets of the noncountry entity is two ASCII ‘XX’ characters.
          - the binary representation of the Operating Class table number currently in use. Refer to Annex E of IEEE Std 802.11-2020.

      * - schan
        - Start channel. It is the minimum channel number of the regulations under which the station/AP can operate.
      * - nchan
        - Total number of channels as per the regulations. For example, if the schan=1, nchan=13, then the station/AP can send data from channel 1 to 13.
      * - policy
        - Country policy. This field controls which country info will be used if the configured country info is in conflict with the connected AP’s. For more details on related policies, see the following section.


    The default country info is::

        wifi_country_t config = {
            .cc = "01",
            .schan = 1,
            .nchan = 11,
          .policy = WIFI_COUNTRY_POLICY_AUTO,
        };

    If the Wi-Fi Mode is station/AP coexist mode, they share the same configured country info. Sometimes, the country info of AP, to which the station is connected, is different from the country info of configured. For example, the configured station has country info::

        wifi_country_t config = {
            .cc = "JP",
            .schan = 1,
            .nchan = 14,
            .policy = WIFI_COUNTRY_POLICY_AUTO,
        };

    but the connected AP has country info::

        wifi_country_t config = {
            .cc = "CN",
            .schan = 1,
            .nchan = 13,
        ;

    then country info of connected AP's is used.

    The following table depicts which country info is used in different Wi-Fi modes and different country policies, and it also describes the impact on active scan.

    .. list-table::
      :header-rows: 1
      :widths: 15 15 35

      * - Wi-Fi Mode
        - Policy
        - Description
      * - Station
        - WIFI_COUNTRY_POLICY_AUTO
        - If the connected AP has country IE in its beacon, the country info equals to the country info in beacon. Otherwise, use the default country info.

          For scan:

            Use active scan from 1 to 11 and use passive scan from 12 to 14.

          Always keep in mind that if an AP with hidden SSID and station is set to a passive scan channel, the passive scan will not find it. In other words, if the application hopes to find the AP with hidden SSID in every channel, the policy of country info should be configured to WIFI_COUNTRY_POLICY_MANUAL.

      * - Station
        - WIFI_COUNTRY_POLICY_MANUAL
        - Always use the configured country info.

          For scan:

            Use active scan from schan to schan+nchan-1.

      * - AP
        - WIFI_COUNTRY_POLICY_AUTO
        - Always use the configured country info.

      * - AP
        - WIFI_COUNTRY_POLICY_MANUAL
        - Always use the configured country info.

      * - Station/AP-coexistence
        - WIFI_COUNTRY_POLICY_AUTO
        - Station: Same as station mode with policy WIFI_COUNTRY_POLICY_AUTO.
          AP: If the station does not connect to any external AP, the AP uses the configured country info. If the station connects to an external AP, the AP has the same country info as the station.

      * - Station/AP-coexistence
        - WIFI_COUNTRY_POLICY_MANUAL
        - Station: Same as station mode with policy WIFI_COUNTRY_POLICY_MANUAL.
          AP: Same as AP mode with policy WIFI_COUNTRY_POLICY_MANUAL.

.. only:: esp32c5

    The :cpp:func:`esp_wifi_set_country()` function is used to set the country/region information. The table below details the meaning of each field. Before configuring these fields, please refer to local 2.4 GHz and 5 GHz RF regulations.

    .. list-table::
      :header-rows: 1
      :widths: 15 55

      * - Field
        - Description
      * - cc[3]
        - Country/region code string identifying the country or region of the station/AP, or a non-country entity. If it is a country/region, the first two bytes comply with the ISO/IEC 3166-1 two-letter country code standard. The third byte has the following meanings:

          - Space character (ASCII): The country/region allows usage of the respective frequency band in all environments.
          - Character `'O'`: Usage allowed only in outdoor environments.
          - Character `'I'`: Usage allowed only in indoor environments.
          - Character `'X'`: Non-country entity, in which case the first two characters should be `'XX'`.
          - Binary operational class number, referring to IEEE Std 802.11-2020 Appendix E.

      * - schan
        - Start channel number, indicating the minimum channel allowed in the 2.4 GHz band for the configured country/region.
      * - nchan
        - Number of channels. Defines the total number of allowed channels in the 2.4 GHz band. For example, if `schan = 1` and `nchan = 13`, then channels 1 through 13 are allowed.
      * - policy
        - Country/region policy. When the configured country/region conflicts with that of the connected AP, this field determines which information to use. Details are explained below.
      * - wifi_5g_channel_mask
        - Bitmask indicating allowed 5 GHz channels for the station/AP. The mapping between channel numbers and bits can be found in :cpp:enum:`wifi_5g_channel_bit_t`. A mask of 0 means 5 GHz channels are allowed according to local regulatory rules. The configured mask takes effect only when ``policy`` is ``WIFI_COUNTRY_POLICY_MANUAL``. To disable DFS channels, restrict the mask to the non-DFS channels of the current country/region; the STA will then be unable to connect to an AP operating on a DFS channel.

    A default configuration example::

        wifi_country_t config = {
            .cc = "01",
            .schan = 1,
            .nchan = 11,
            .wifi_5g_channel_mask = 0xfe,
            .policy = WIFI_COUNTRY_POLICY_AUTO,
        };

    When Wi-Fi is in station/AP coexistence mode, both use the same country/region information. Sometimes, the connected AP's country/region information may differ from the station's preset. For example:

    Station configuration::

        wifi_country_t config = {
            .cc = "JP",
            .schan = 1,
            .nchan = 14,
            .wifi_5g_channel_mask = 0xfe,
            .policy = WIFI_COUNTRY_POLICY_AUTO,
        };

    Connected AP configuration::

        wifi_country_t config = {
            .cc = "CN",
            .schan = 1,
            .nchan = 13,
        };

    In this case, the connected AP's country/region information will be used.

    The following table explains which country/region information is used under different Wi-Fi modes and policies, as well as differences in scanning behavior:

    .. list-table::
      :header-rows: 1
      :widths: 15 15 35

      * - Wi-Fi Mode
        - Policy
        - Description
      * - Station mode
        - WIFI_COUNTRY_POLICY_AUTO
        - If the connected AP's beacon contains country/region information IE, that information is used; otherwise, the default configuration is used.

          Scanning behavior:

            - 2.4 GHz band: active scanning on channels 1–11, passive scanning on channels 12–14;
            - 5 GHz band: active scanning on non-DFS channels, passive scanning on DFS channels.

          Note: If an AP with a hidden SSID is on a passive scan channel, scanning may not discover that AP. To discover hidden SSIDs on all channels, use `WIFI_COUNTRY_POLICY_MANUAL`.

      * - Station mode
        - WIFI_COUNTRY_POLICY_MANUAL
        - Always use the configured country/region information.

          Scanning behavior:

            - 2.4 GHz band: scan channels from `schan` to `schan + nchan - 1`;
            - 5 GHz band: scan channels supported as indicated by `wifi_5g_channel_mask`.

      * - AP mode
        - WIFI_COUNTRY_POLICY_AUTO
        - Always use the configured country/region information.
      * - AP mode
        - WIFI_COUNTRY_POLICY_MANUAL
        - Always use the configured country/region information.
      * - Station/AP coexistence mode
        - WIFI_COUNTRY_POLICY_AUTO
        - Same behavior as station mode with `WIFI_COUNTRY_POLICY_AUTO`.

          If the station is not connected to any AP, the AP uses the configured country/region information;
          if the station is connected to an external AP, the AP uses the country/region information obtained by the station.

      * - Station/AP coexistence mode
        - WIFI_COUNTRY_POLICY_MANUAL
        - Same behavior as station mode with `WIFI_COUNTRY_POLICY_MANUAL`. The AP always uses the configured country/region information.


Home Channel
*************************

In AP mode, the home channel is defined as the AP channel. In station mode, home channel is defined as the channel of AP which the station is connected to. In station/AP-coexistence mode, the home channel of AP and station must be the same, and if they are different, the station's home channel is always in priority. For example, assume that the AP is on channel 6, and the station connects to an AP whose channel is 9. Since the station's home channel has higher priority, the AP needs to switch its channel from 6 to 9 to make sure that it has the same home channel as the station. While switching channel, the {IDF_TARGET_NAME} in AP mode will notify the connected stations about the channel migration using a Channel Switch Announcement (CSA). Station that supports channel switching will transit without disconnecting and reconnecting to the AP.


.. _wifi-menuconfig:

Wi-Fi Menuconfig
-----------------

.. _wifi-buffer-configure:

Wi-Fi Buffer Configure
+++++++++++++++++++++++

If you are going to modify the default number or type of buffer, it would be helpful to also have an overview of how the buffer is allocated/freed in the data path. The following diagram shows this process in the TX direction:

.. blockdiag::
    :caption: TX Buffer Allocation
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


Description:

 - The application allocates the data which needs to be sent out.
 - The application calls TCPIP-/Socket-related APIs to send the user data. These APIs will allocate a PBUF used in LwIP, and make a copy of the user data.
 - When LwIP calls a Wi-Fi API to send the PBUF, the Wi-Fi API will allocate a "Dynamic Tx Buffer" or "Static Tx Buffer", make a copy of the LwIP PBUF, and finally send the data.

The following diagram shows how buffer is allocated/freed in the RX direction:

.. blockdiag::
    :caption: RX Buffer Allocation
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

Description:

 - The Wi-Fi hardware receives a packet over the air and puts the packet content to the "Static Rx Buffer", which is also called "RX DMA Buffer".
 - The Wi-Fi driver allocates a "Dynamic Rx Buffer", makes a copy of the "Static Rx Buffer", and returns the "Static Rx Buffer" to hardware.
 - The Wi-Fi driver delivers the packet to the upper-layer (LwIP), and allocates a PBUF for holding the "Dynamic Rx Buffer".
 - The application receives data from LwIP.

The diagram shows the configuration of the Wi-Fi internal buffer.

.. list-table::
   :header-rows: 1
   :widths: 10 10 10 10 25

   * - Buffer Type
     - Alloc Type
     - Default
     - Configurable
     - Description
   * - Static RX Buffer (Hardware RX Buffer)
     - Static
     - 10 * 1600 Bytes
     - Yes
     - This is a kind of DMA memory. It is initialized in :cpp:func:`esp_wifi_init()` and freed in :cpp:func:`esp_wifi_deinit()`. The ‘Static Rx Buffer’ forms the hardware receiving list. Upon receiving a frame over the air, hardware writes the frame into the buffer and raises an interrupt to the CPU. Then, the Wi-Fi driver reads the content from the buffer and returns the buffer back to the list.

       If needs be, the application can reduce the memory statically allocated by Wi-Fi. It can reduce this value from 10 to 6 to save 6400 Bytes of memory. It is not recommended to reduce the configuration to a value less than 6 unless the AMPDU feature is disabled.
   * - Dynamic RX Buffer
     - Dynamic
     - 32
     - Yes
     - The buffer length is variable and it depends on the received frames’ length. When the Wi-Fi driver receives a frame from the ‘Hardware Rx Buffer’, the ‘Dynamic Rx Buffer’ needs to be allocated from the heap. The number of the Dynamic Rx Buffer, configured in the menuconfig, is used to limit the total un-freed Dynamic Rx Buffer number.
   * - Dynamic TX Buffer
     - Dynamic
     - 32
     - Yes
     - This is a kind of DMA memory. It is allocated to the heap. When the upper-layer (LwIP) sends packets to the Wi-Fi driver, it firstly allocates a ‘Dynamic TX Buffer’ and makes a copy of the upper-layer buffer.

       The Dynamic and Static TX Buffers are mutually exclusive.
   * - Static TX Buffer
     - Static
     - 16 * 1600Bytes
     - Yes
     - This is a kind of DMA memory. It is initialized in :cpp:func:`esp_wifi_init()` and freed in :cpp:func:`esp_wifi_deinit()`. When the upper-layer (LwIP) sends packets to the Wi-Fi driver, it firstly allocates a ‘Static TX Buffer’ and makes a copy of the upper-layer buffer.

       The Dynamic and Static TX Buffer are mutually exclusive.

       The TX buffer must be a DMA buffer. For this reason, if PSRAM is enabled, the TX buffer must be static.
   * - Management Short Buffer
     - Dynamic
     - 8
     - NO
     - Wi-Fi driver’s internal buffer.
   * - Management Long Buffer
     - Dynamic
     - 32
     - NO
     - Wi-Fi driver’s internal buffer.
   * - Management Long Long Buffer
     - Dynamic
     - 32
     - NO
     - Wi-Fi driver’s internal buffer.

.. _wifi-nvs-flash:

Wi-Fi の NVS フラッシュ
++++++++++++++++++++++++

Wi-Fi の NVS フラッシュが有効なら、Wi-Fi API で設定したすべての Wi-Fi 設定はフラッシュへ保存され、次に電源投入または再起動したとき、Wi-Fi ドライバーはその設定で起動します。設定を永続メモリに保存する必要がない、独自の永続ストレージがある、デバッグのため、などの理由で、アプリケーションは Wi-Fi の NVS フラッシュを無効にできます。


トラブルシューティング
----------------------

別文書として、英語版の `Wireshark ユーザーガイド <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wireshark-user-guide.html>`_ を参照してください。
