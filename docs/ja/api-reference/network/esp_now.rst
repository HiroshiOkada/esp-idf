ESP-NOW
=======

:link_to_translation:`en:[English]`

概要
----

ESP-NOW は、Espressif が定義するコネクションレス Wi-Fi 通信プロトコルです。ESP-NOW では、アプリケーションデータはベンダー固有のアクション フレームにカプセル化され、接続なしで Wi-Fi デバイス間で送受信されます。

セキュリティのため、アクションフレームは CTR with CBC-MAC Protocol（CCMP）で保護されます。ESP-NOW はスマートライト、リモートコントロール、センサーなどで広く使われています。

フレーム形式
------------

ESP-NOW はベンダー固有のアクション フレームで ESP-NOW データを送信します。ESP-NOW の既定ビットレートは 1 Mbps です。

現在、ESP-NOW は v1.0 と v2.0 の 2 バージョンをサポートしています。v2.0 デバイスがサポートする最大パケット長は 1470（``ESP_NOW_MAX_DATA_LEN_V2``）バイト、v1.0 デバイスは 250（``ESP_NOW_MAX_DATA_LEN``）バイトです。

v2.0 デバイスは v2.0 および v1.0 の両方からのパケットを受信できます。一方、v1.0 デバイスは他の v1.0 デバイスからのパケットのみ受信できます。

ただし、パケット長が 250（``ESP_NOW_MAX_IE_DATA_LEN``）以下であれば、v1.0 デバイスは v2.0 パケットも受信できます。この長さを超えるパケットは、v1.0 デバイスが先頭 250（``ESP_NOW_MAX_IE_DATA_LEN``）バイトに切り詰めるか、パケット全体を破棄します。

詳細な挙動は、利用する IDF バージョンに対応するドキュメントを参照してください。

ベンダー固有アクション フレームの形式は次のとおりです。

.. highlight:: none

::

    ------------------------------------------------------------------------------------------------------------
    | MAC Header | Category Code | Organization Identifier | Random Values | Vendor Specific Content |   FCS   |
    ------------------------------------------------------------------------------------------------------------
      24 bytes         1 byte              3 bytes               4 bytes             7-x bytes        4 bytes

- Category Code: Category Code フィールドはベンダー固有カテゴリを示す値（127）に設定されます。
- Organization Identifier: Organization Identifier には一意の識別子（0x18fe34）が含まれます。これは Espressif が割り当てた MAC アドレスの先頭 3 バイトです。
- Random Value: Random Value フィールドはリレー攻撃の防止に使われます。
- Vendor Specific Content: Vendor Specific Content には、ベンダー固有要素フィールドが複数（少なくとも 1 つ）含まれます。v2.0 では x = 1512（1470 + 6*7）、v1.0 では x = 257（250 + 7）です。

ベンダー固有要素フレームの形式は次のとおりです。

.. highlight:: none

::

    ESP-NOW v1.0:
    ------------------------------------------------------------------------------------------
    | Element ID | Length | Organization Identifier | Type | Reserved | Version |    Body    |
    ------------------------------------------------------------------------------------------
                                                             7~4 bits | 3~0 bits
        1 byte     1 byte            3 bytes         1 byte        1 byte         0-250 bytes

    ESP-NOW v2.0:
    -----------------------------------------------------------------------------------------------------
    | Element ID | Length | Organization Identifier | Type | Reserved | More data |Version |    Body    |
    -----------------------------------------------------------------------------------------------------
                                                             7~5 bits |   1 bit   |3~0 bits
        1 byte     1 byte            3 bytes         1 byte             1 byte                0-250 bytes

- Element ID: Element ID フィールドはベンダー固有要素を示す値（221）に設定されます。
- Length: Length は Organization Identifier、Type、Version、Body の合計長で、最大値は 255 です。
- Organization Identifier: Organization Identifier には一意の識別子（0x18fe34）が含まれます。これは Espressif が割り当てた MAC アドレスの先頭 3 バイトです。
- Type: Type フィールドは ESP-NOW を示す値（4）に設定されます。
- Version: Version フィールドは ESP-NOW のバージョンに設定されます。
- Body: Body には送受信する実際の ESP-NOW データが含まれます。

ESP-NOW はコネクションレスであるため、MAC ヘッダーは標準フレームとやや異なります。FrameControl フィールドの FromDS および ToDS ビットはともに 0 です。第 1 アドレスフィールドは宛先アドレス、第 2 アドレスフィールドは送信元アドレス、第 3 アドレスフィールドはブロードキャストアドレス（0xff:0xff:0xff:0xff:0xff:0xff）に設定されます。

セキュリティ
------------

ESP-NOW は IEEE Std. 802.11-2012 で述べられる CCMP 方式を使い、ベンダー固有アクション フレームを保護します。Wi-Fi デバイスは Primary Master Key（PMK）と複数の Local Master Key（LMK、ペアになった各デバイスに 1 つ）を保持します。PMK と LMK の長さはともに 16 バイトです。

    * PMK は AES-128 アルゴリズムで LMK を暗号化するために使われます。:cpp:func:`esp_now_set_pmk()` を呼び出して PMK を設定します。PMK を設定しない場合は、既定の PMK が使われます。
    * ペアになったデバイスの LMK は CCMP 方式でベンダー固有アクション フレームを暗号化するために使われます。ペアになったデバイスの LMK が設定されていない場合、ベンダー固有アクション フレームは暗号化されません。

マルチキャストのベンダー固有アクション フレームの暗号化はサポートされていません。

初期化と終了
------------

:cpp:func:`esp_now_init()` で ESP-NOW を初期化し、:cpp:func:`esp_now_deinit()` で終了します。ESP-NOW データは Wi-Fi 開始後に送受信する必要があるため、ESP-NOW の初期化前に Wi-Fi を開始し、終了後に Wi-Fi を停止することを推奨します。

:cpp:func:`esp_now_deinit()` を呼び出すと、ペアになったデバイス情報はすべて削除されます。

ペアデバイスの追加
------------------

このデバイスへデータを送る前に、:cpp:func:`esp_now_add_peer()` でデバイスをペア一覧に追加します。セキュリティが有効な場合は LMK を設定する必要があります。ブロードキャストデータを送る前に、ブロードキャスト MAC アドレスのデバイスを追加する必要があります。

ESP-NOW データはステーションインターフェースと SoftAP インターフェースの両方から送信できます。ESP-NOW データを送る前に、対象インターフェースが有効になっていることを確認してください。

.. only:: esp32 or esp32c2 or esp32s2 or esp32s3 or esp32c3 or esp32c6

    ペアデバイスのチャネル範囲は 0 から 14 です。チャネルが 0 に設定されている場合、データは現在のチャネルで送信されます。それ以外の場合は、ローカルデバイスがいるチャネルと一致するチャネルを設定する必要があります。

.. only:: esp32c5

    2.4 GHz 帯のペアデバイスのチャネル範囲は 1 から 14 です。5 GHz 帯のペアデバイスのチャネル範囲には次のチャネルが含まれます。[36, 40, 44, 48, 52, 56, 60, 64, 100, 112, 116, 120, 124, 128, 132, 136, 140, 144, 149, 153, 157, 161, 165, 169, 173, 177]。

    チャネルが 0 に設定されている場合、データは現在のチャネルで送信されます。それ以外の場合は、ローカルデバイスの現在のチャネルに対応するチャネルを設定する必要があります。

受信側では、:cpp:func:`esp_now_add_peer()` の呼び出しは不要です。ペアデバイスを追加していない場合、ブロードキャストパケットと暗号化されていないユニキャストパケットのみ受信できます。暗号化されたユニキャストパケットを受信するには、ペアデバイスを追加し、同じ LMK を設定する必要があります。

.. only:: esp32c2

    ペアデバイスの最大数は 20 で、暗号化ペアデバイスは最大 4、既定は 2 です。暗号化ペアデバイスの数を変更する場合は、Wi-Fi コンポーネントの設定メニューで ``CONFIG_ESP_WIFI_ESPNOW_MAX_ENCRYPT_NUM`` を設定してください。

.. only:: esp32 or esp32s2 or esp32s3 or esp32c3 or esp32c6 or esp32c5

    ペアデバイスの最大数は 20 で、暗号化ペアデバイスは最大 17、既定は 7 です。暗号化ペアデバイスの数を変更する場合は、Wi-Fi コンポーネントの設定メニューで ``CONFIG_ESP_WIFI_ESPNOW_MAX_ENCRYPT_NUM`` を設定してください。

ESP-NOW データの送信
--------------------

:cpp:func:`esp_now_send()` で ESP-NOW データを送信し、:cpp:func:`esp_now_register_send_cb()` で送信コールバック関数を登録します。MAC 層でデータが正常に受信された場合、送信コールバック関数では `ESP_NOW_SEND_SUCCESS` が返されます。それ以外の場合は `ESP_NOW_SEND_FAIL` が返されます。ESP-NOW の送信失敗にはさまざまな原因があります。例として、宛先デバイスが存在しない、デバイス間でチャネルが一致しない、空中送信時にアクション フレームが失われる、などがあります。アプリケーション層がデータを受信できることは保証されません。必要であれば、ESP-NOW データ受信時に ACK データを返送してください。ACK データの受信がタイムアウトした場合は、ESP-NOW データを再送してください。ESP-NOW データにシーケンス番号を付与し、重複データを破棄することもできます。

送信する ESP-NOW データが多い場合は、:cpp:func:`esp_now_send()` を呼び出すたびに最大パケット長（v1.0 は 250 バイト、v2.0 は 1470 バイト）以下のデータを送ってください。2 回の ESP-NOW 送信の間隔が短すぎると、送信コールバック関数の順序が乱れることがあります。そのため、前回の送信コールバックが戻ってから次の ESP-NOW データを送ることを推奨します。送信コールバック関数は高優先度の Wi-Fi タスクから実行されます。コールバック内で長時間の処理は行わず、必要なデータをキューに渡し、低優先度タスクで処理してください。

ESP-NOW データの受信
--------------------

:cpp:func:`esp_now_register_recv_cb()` で受信コールバック関数を登録します。ESP-NOW 受信時に受信コールバック関数が呼ばれます。受信コールバック関数も Wi-Fi タスクから実行されます。コールバック内で長時間の処理は行わず、必要なデータをキューに渡し、低優先度タスクで処理してください。

ESP-NOW レートの設定
--------------------

:cpp:func:`esp_now_set_peer_rate_config()` で各ピアの ESP-NOW レートを設定します。レートを設定する前にピアが追加されていることを確認してください。この API は :cpp:func:`esp_wifi_start()` および :cpp:func:`esp_now_add_peer()` の後に呼び出す必要があります。

ESP-NOW 省電力パラメータの設定
------------------------------

スリープは、{IDF_TARGET_NAME} をステーションとして構成した場合のみサポートされます。

:cpp:func:`esp_now_set_wake_window()` でスリープ中の ESP-NOW RX 用ウィンドウを設定します。既定値は最大で、常に RX を許可します。

ESP-NOW で省電力が必要な場合は、:cpp:func:`esp_wifi_connectionless_module_set_wake_interval()` で Interval も設定してください。

.. only:: SOC_WIFI_SUPPORTED

    詳細は :ref:`connectionless module power save <connectionless-module-power-save>` を参照してください。

アプリケーション例
------------------

- :example:`wifi/espnow` は、{IDF_TARGET_NAME} の Wi-Fi の ESPNOW 機能の使い方を示します。Wi-Fi の開始、ESP-NOW の初期化、ESP-NOW 送受信コールバックの登録、ESP-NOW ピア情報の追加、2 台のデバイス間での ESP-NOW データの送受信を含みます。

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_now.html>`_
