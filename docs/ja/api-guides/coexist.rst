RF 共存
==================

:link_to_translation:`en:[English]`

概要
---------------

ESP チップは最大 3 つの無線モジュールをサポートします。Bluetooth（BT と BLE）、IEEE 802.15.4（Thread / Zigbee）、Wi-Fi です。各チップにはこれら 2 つまたは 3 つで共有される RF パスが 1 本だけあります。異なるモジュールが同時に RF パスで送受信することはできません。そのため、これらのモジュール間のパケット送受信は時間分割多重で管理します。

.. only:: esp32c5

    この共有 RF パスは、Wi-Fi が 2.4 GHz でも 5 GHz でも使われます。


{IDF_TARGET_NAME} でサポートされる共存シナリオ
---------------------------------------------------------------------

.. only:: SOC_WIFI_SUPPORTED and SOC_BLE_SUPPORTED

  .. table:: Wi-Fi と BLE 共存でサポートされる機能

      +-------+--------+-----------+-----+------------+----------+
      |                            |BLE                          |
      +                            +-----+------------+----------+
      |                            |Scan |Advertising |Connected |
      +-------+--------+-----------+-----+------------+----------+
      | Wi-Fi |STA     |Scan       |Y    |Y           |Y         |
      +       +        +-----------+-----+------------+----------+
      |       |        |Connecting |Y    |Y           |Y         |
      +       +        +-----------+-----+------------+----------+
      |       |        |Connected  |Y    |Y           |Y         |
      +       +--------+-----------+-----+------------+----------+
      |       |SOFTAP  |TX Beacon  |Y    |Y           |Y         |
      +       +        +-----------+-----+------------+----------+
      |       |        |Connecting |C1   |C1          |C1        |
      +       +        +-----------+-----+------------+----------+
      |       |        |Connected  |C1   |C1          |C1        |
      +       +--------+-----------+-----+------------+----------+
      |       |Sniffer |RX         |C1   |C1          |C1        |
      +       +--------+-----------+-----+------------+----------+
      |       |ESP-NOW |RX         |S    |S           |S         |
      +       +        +-----------+-----+------------+----------+
      |       |        |TX         |Y    |Y           |Y         |
      +-------+--------+-----------+-----+------------+----------+


.. only:: SOC_WIFI_SUPPORTED and SOC_BT_CLASSIC_SUPPORTED

  .. table:: Wi-Fi とクラシック Bluetooth（BT）共存でサポートされる機能

      +-------+--------+-----------+--------+-------------+-----+----------+-----------+
      |                            |BR/EDR                                             |
      +                            +--------+-------------+-----+----------+-----------+
      |                            |Inquiry |Inquiry scan |Page |Page scan | Connected |
      +-------+--------+-----------+--------+-------------+-----+----------+-----------+
      | Wi-Fi |STA     |Scan       |Y       |Y            |Y    |Y         |Y          |
      +       +        +-----------+--------+-------------+-----+----------+-----------+
      |       |        |Connecting |Y       |Y            |Y    |Y         |Y          |
      +       +        +-----------+--------+-------------+-----+----------+-----------+
      |       |        |Connected  |Y       |Y            |Y    |Y         |Y          |
      +       +--------+-----------+--------+-------------+-----+----------+-----------+
      |       |SOFTAP  |TX Beacon  |Y       |Y            |Y    |Y         |Y          |
      +       +        +-----------+--------+-------------+-----+----------+-----------+
      |       |        |Connecting |C1      |C1           |C1   |C1        |C1         |
      +       +        +-----------+--------+-------------+-----+----------+-----------+
      |       |        |Connected  |C1      |C1           |C1   |C1        |C1         |
      +       +--------+-----------+--------+-------------+-----+----------+-----------+
      |       |Sniffer |RX         |C1      |C1           |C1   |C1        |C1         |
      +       +--------+-----------+--------+-------------+-----+----------+-----------+
      |       |ESP-NOW |RX         |S       |S            |S    |S         |S          |
      +       +        +-----------+--------+-------------+-----+----------+-----------+
      |       |        |TX         |Y       |Y            |Y    |Y         |Y          |
      +-------+--------+-----------+--------+-------------+-----+----------+-----------+

.. only:: SOC_WIFI_SUPPORTED and SOC_IEEE802154_SUPPORTED

  .. table:: Wi-Fi と IEEE 802.15.4（Thread / Zigbee）共存でサポートされる機能

      +-------+--------+-----------+--------+---------+-----------+
      |                            |Thread / Zigbee               |
      +                            +--------+---------+-----------+
      |                            |Scan    |Router   |End Device |
      +-------+--------+-----------+--------+---------+-----------+
      | Wi-Fi |STA     |Scan       |C1      |C1       |Y          |
      +       +        +-----------+--------+---------+-----------+
      |       |        |Connecting |C1      |C1       |Y          |
      +       +        +-----------+--------+---------+-----------+
      |       |        |Connected  |C1      |C1       |Y          |
      +       +--------+-----------+--------+---------+-----------+
      |       |SOFTAP  |TX Beacon  |Y       |X        |Y          |
      +       +        +-----------+--------+---------+-----------+
      |       |        |Connecting |C1      |X        |C1         |
      +       +        +-----------+--------+---------+-----------+
      |       |        |Connected  |C1      |X        |C1         |
      +       +--------+-----------+--------+---------+-----------+
      |       |Sniffer |RX         |C1      |X        |C1         |
      +-------+--------+-----------+--------+---------+-----------+

.. only:: SOC_BLE_SUPPORTED and SOC_IEEE802154_SUPPORTED

  .. table:: IEEE 802.15.4（Thread / Zigbee）と BLE 共存でサポートされる機能

      +-----------------+-------------+-----+------------+----------+
      |                               |BLE                          |
      +                               +-----+------------+----------+
      |                               |Scan |Advertising |Connected |
      +-----------------+-------------+-----+------------+----------+
      | Thread / Zigbee |Scan         |X    |Y           |Y         |
      +                 +-------------+-----+------------+----------+
      |                 |Router       |X    |Y           |Y         |
      +                 +-------------+-----+------------+----------+
      |                 |End Device   |C1   |Y           |Y         |
      +-----------------+-------------+-----+------------+----------+

.. note::

  .. list::

    - Y: サポートされ、性能は安定
    - C1: サポートされるが性能は不安定
    - X: 非サポート
    :SOC_WIFI_SUPPORTED: - S: STA モードではサポートされ性能は安定、それ以外は非サポート

.. only:: SOC_IEEE802154_SUPPORTED

  .. note::

    Thread と Zigbee のルータは近隣と非同期リンクを維持し、継続的な信号受信が必要です。RF パスが 1 本だけのため、Wi-Fi や BLE トラフィックが増えると Thread および Zigbee のパケット損失率が上がることがあります。

    Wi-Fi ベースの Thread Border Router や Zigbee Gateway を構築する場合は、別アンテナのデュアル SoC（例: ESP32-S3 + ESP32-H2）を推奨します。Wi-Fi と 802.15.4 信号を同時受信でき、最適な性能が得られます。


共存メカニズムとポリシー
------------------------------------------------

共存メカニズム
^^^^^^^^^^^^^^^^^^^^^^^^^^^

RF リソース割り当ては優先度に基づきます。Wi-Fi、Bluetooth、802.15.4 モジュールが共存モジュールに RF リソースを要求し、共存モジュールが優先度に基づき誰が RF を使うか決めます。

.. blockdiag::
    :scale: 100%
    :caption: 共存メカニズム
    :align: center

    blockdiag {

      # global attributes
      node_height = 60;
      node_width = 120;
      span_width = 100;
      span_height = 60;
      default_shape = roundedbox;
      default_group_color = none;

      # node labels
       Wi-Fi [shape = box];
       Bluetooth [shape = box];
       802.15.4 [shape = box];
       Coexistence [shape = box, label = 'Coexistence module'];
       RF [shape = box, label = 'RF module'];

      # node connections
       Wi-Fi -> Coexistence;
       Bluetooth  -> Coexistence;
       802.15.4  -> Coexistence;
       Coexistence -> RF;
    }


.. _coexist_policy:

共存ポリシー
^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. only:: SOC_WIFI_SUPPORTED and SOC_BT_SUPPORTED

  共存期間とタイムスライス
  """"""""""""""""""""""""""""""""""""""""

  .. only:: SOC_BLE_SUPPORTED and SOC_BT_CLASSIC_SUPPORTED

    Wi-Fi、BT、BLE は RF を使う固定タイムスライスを持ちます。共存期間は Wi-Fi、BT、BLE の順で 3 スライスに分かれます。Wi-Fi スライスでは Wi-Fi の共存仲裁への要求がより高い優先度になります。同様に BT/BLE は各スライスで高い優先度を得られます。共存期間の長さと各スライスの比率は Wi-Fi 状態に応じて 4 類に分かれます。


  .. only:: not SOC_BT_CLASSIC_SUPPORTED

    Wi-Fi と BLE は RF を使う固定タイムスライスを持ちます。Wi-Fi スライスでは Wi-Fi が共存仲裁モジュールへより高い優先度の要求を送ります。同様に BLE は自スライスで高い優先度を得られます。共存期間の長さと各スライスの比率は Wi-Fi 状態に応じて 4 類に分かれます。

  .. list::

    :SOC_BLE_SUPPORTED and SOC_BT_CLASSIC_SUPPORTED: 1) IDLE 状態: BT と BLE の共存は Bluetooth モジュールが制御。
    :not SOC_BT_CLASSIC_SUPPORTED: 1) IDLE 状態: RF モジュールは Bluetooth モジュールが制御。
    #) CONNECTED 状態: 共存期間は TBTT（Target Beacon Transmission Time）から始まり 100 ms 以上。
    #) SCAN 状態: Wi-Fi スライスと共存期間は CONNECTED より長い。Bluetooth 性能のため Bluetooth タイムスライスも調整される。
    #) CONNECTING 状態: Wi-Fi スライスは CONNECTED より長い。Bluetooth 性能のため Bluetooth タイムスライスも調整される。


  Wi-Fi と Bluetooth の利用シナリオに応じて異なる共存期間とタイムスライス戦略が選ばれます。特定シナリオに対応する共存ポリシーを「共存スキーム」と呼びます。例として Wi-Fi CONNECTED と BLE CONNECTED には対応する共存スキームがあり、そのスキームでは共存期間内の Wi-Fi と BLE のタイムスライスがそれぞれ 50% です。時間配分は次の図のとおりです。

  .. figure:: ../../_static/coexist_wifi_connected_and_ble_connected_time_slice.png
      :align: center
      :alt: Time Slice Under the Status of Wi-Fi CONNECTED and BLE CONNECTED
      :figclass: align-center

      Wi-Fi CONNECTED かつ BLE CONNECTED 時のタイムスライス

.. only:: SOC_IEEE802154_SUPPORTED

    IEEE 802.15.4 モジュールは事前割り当て優先度に基づき RF リソースを要求します。通常の受信は最低優先度で、Wi-Fi と BLE が必要なときはいつでも RF を奪い、802.15.4 は残り時間のみ受信できます。ACK の送受信や指定時刻の送受信など他の操作はより高い優先度ですが、RF へのアクセスはその瞬間の Wi-Fi と BLE の優先度に依存します。

.. only:: SOC_WIFI_SUPPORTED and SOC_BT_SUPPORTED

    動的優先度
    """"""""""""""""""""""""""""

    共存モジュールは各モジュールの状態ごとに異なる優先度を割り当て、これらは動的です。例として N 回の BLE アドバタイズイベントごとに 1 回は高優先度のイベントがあります。Wi-Fi スライス内で高優先度の BLE アドバタイズが起きると、RF 使用権が BLE に先取りされることがあります。

.. only:: SOC_WIFI_SUPPORTED

    コネクションレスモジュールの共存
    """"""""""""""""""""""""""""""""""""""""""""""""""""""""

    ある程度、コネクションレス省電力パラメータ ``Window`` と ``Interval`` の組み合わせにより、Wi-Fi タイムスライス外で追加の Wi-Fi 優先度要求が発生します。カスタムパラメータ向けに共存で RF リソースを得るためのものですが、Bluetooth 性能への影響を招くことがあります。

    コネクションレス省電力パラメータを既定値に設定すれば、共存モジュールは安定モードで動作し、上記の挙動は起きません。カスタムパラメータ向けに十分な共存性能試験を行わない限り、既定値以外の設定は避けてください。

    詳細は :ref:`connectionless module power save <connectionless-module-power-save>` を参照してください。


共存機能の使い方
--------------------------------------

共存 API
^^^^^^^^^^^^^^^^^^^^^^^^^^^

多くの共存ケースでは、API を呼ばなくても {IDF_TARGET_NAME} が自動で共存状態を切り替えます。ただし {IDF_TARGET_NAME} は BLE MESH と Wi-Fi の共存向けに 2 つの API を提供します。BLE MESH の状態が変わったときは、まず :code:`esp_coex_status_bit_clear` で以前の状態をクリアし、続けて :code:`esp_coex_status_bit_set` で現在の状態を設定します。


BLE MESH 共存状態
""""""""""""""""""""""""""""""""""

Wi-Fi と Bluetooth のファームウェアは上位アプリの現在シナリオを知らないため、一部の共存スキームはアプリが共存 API を呼んで初めて有効になります。アプリ層は BLE MESH の動作状態を共存モジュールに渡し、共存スキームを選ばせる必要があります。

  - ESP_COEX_BLE_ST_MESH_CONFIG: ネットワークプロビジョニング中
  - ESP_COEX_BLE_ST_MESH_TRAFFIC: データ送信中
  - ESP_COEX_BLE_ST_MESH_STANDBY: 大きなデータやり取りのないアイドル


共存 API エラーコード
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

すべての共存 API には独自の戻り値、つまりエラーコードがあります。分類は次のとおりです。

  - エラーなし。例として戻り値 ESP_OK は API が正常終了したことを示します。
  - 回復可能なエラー。例として戻り値 ESP_ERR_INVALID_ARG は API パラメータエラーを示します。


共存のコンパイル時オプション設定
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. list::

  - 共存プログラム作成後、上記の共存機能を使うには menuconfig で共存のソフトウェア設定（``CONFIG_ESP_COEX_SW_COEXIST_ENABLE``）をオンにする必要があります。
  :esp32: - 共存時により良い Wi-Fi と Bluetooth の通信性能のため、Wi-Fi プロトコルスタックのタスクと Bluetooth コントローラおよび Host プロトコルスタックのタスクを別 CPU で実行してください。Bluetooth コントローラとホストプロトコルスタックのタスクを同じ CPU に置くには Bluetooth コントローラのコア固定（``CONFIG_BTDM_CTRL_PINNED_TO_CORE_CHOICE``）と Bluedroid のコア固定（``CONFIG_BT_BLUEDROID_PINNED_TO_CORE_CHOICE``）（または NimBLE のコア固定（``CONFIG_BT_NIMBLE_PINNED_TO_CORE_CHOICE``））を使い、Wi-Fi プロトコルスタックのタスクは Wi-Fi タスクのコア ID（``CONFIG_ESP_WIFI_TASK_CORE_ID``）で別 CPU に配置できます。
  :esp32s3: - 共存時により良い Wi-Fi と Bluetooth の通信性能のため、Wi-Fi プロトコルスタックのタスクと Bluetooth コントローラおよび Host プロトコルスタックのタスクを別 CPU で実行してください。Bluetooth コントローラとホストプロトコルスタックのタスクを同じ CPU に置くには Bluetooth コントローラのコア固定（``CONFIG_BT_CTRL_PINNED_TO_CORE_CHOICE``）と Bluedroid のコア固定（``CONFIG_BT_BLUEDROID_PINNED_TO_CORE_CHOICE``）（または NimBLE のコア固定（``CONFIG_BT_NIMBLE_PINNED_TO_CORE_CHOICE``））を使い、Wi-Fi プロトコルスタックのタスクは Wi-Fi タスクのコア ID（``CONFIG_ESP_WIFI_TASK_CORE_ID``）で別 CPU に配置できます。
  :esp32: - 共存時、BLE SCAN は Wi-Fi に中断され、Wi-Fi は現在の BLE スキャンウィンドウ終了前に RF を解放することがあります。現在のウィンドウ内で BLE が再び RF を得られるようにするには、Bluetooth コントローラのフルスキャン対応（``CONFIG_BTDM_CTRL_FULL_SCAN_SUPPORTED``）を有効にできます。
  :esp32c3 or esp32s3: - BLE 接続中に LE Coded PHY を使う場合、Bluetooth パケットが長時間になることで Wi-Fi 性能に影響しないよう、``CONFIG_BT_CTRL_COEX_PHY_CODED_TX_RX_TLIM`` のサブオプションで ``BT_CTRL_COEX_PHY_CODED_TX_RX_TLIM_EN`` を選び TX/RX の最大時間を制限できます。
  :esp32c2 or esp32c6: - BLE 接続中に LE Coded PHY を使う場合、Bluetooth パケットが長時間になることで Wi-Fi 性能に影響しないよう、``CONFIG_BT_LE_COEX_PHY_CODED_TX_RX_TLIM`` のサブオプションで ``BT_LE_COEX_PHY_CODED_TX_RX_TLIM_EN`` を選び TX/RX の最大時間を制限できます。
  :SOC_BT_SUPPORTED or SOC_WIFI_SUPPORTED: - menuconfig で次のオプションを設定してメモリ消費を減らせます。

    .. only:: SOC_BT_SUPPORTED

      - Bluetooth プロトコルスタックの動的メモリ（``CONFIG_BT_BLE_DYNAMIC_ENV_MEMORY``）: Bluetooth プロトコルスタックの動的メモリ設定を有効にします。

    .. only:: SOC_WIFI_SUPPORTED

      - Wi-Fi 静的 RX バッファ数（``CONFIG_ESP_WIFI_STATIC_RX_BUFFER_NUM``）: Wi-Fi 静的 RX バッファ数を減らします。
      - Wi-Fi 動的 RX バッファ数（``CONFIG_ESP_WIFI_DYNAMIC_RX_BUFFER_NUM``）: Wi-Fi 動的 RX バッファ数を減らします。
      - Wi-Fi TX バッファ（``CONFIG_ESP_WIFI_TX_BUFFER``）: TX バッファの動的割り当て設定を有効にします。
      - Wi-Fi 動的 TX バッファ数（``CONFIG_ESP_WIFI_DYNAMIC_TX_BUFFER_NUM``）: Wi-Fi 動的 TX バッファ数を減らします。
      - Wi-Fi Block Ack TX ウィンドウ（``CONFIG_ESP_WIFI_TX_BA_WIN``）: Wi-Fi Block Ack TX ウィンドウ数を減らします。
      - Wi-Fi Block Ack RX ウィンドウ（``CONFIG_ESP_WIFI_RX_BA_WIN``）: Wi-Fi Block Ack RX ウィンドウ数を減らします。
      - Wi-Fi 管理用ショートバッファ数（``CONFIG_ESP_WIFI_MGMT_SBUF_NUM``）: Wi-Fi 管理用ショートバッファ数を減らします。
      - Wi-Fi の RX IRAM 最適化（``CONFIG_ESP_WIFI_RX_IRAM_OPT``）: このオプションをオフにすると IRAM メモリが約 17 KB 減ります。
      - TCP ソケット既定送信バッファ（``CONFIG_LWIP_TCP_SND_BUF_DEFAULT``）: TCP ソケットの既定 TX バッファサイズを減らします。
      - TCP 既定受信ウィンドウ（``CONFIG_LWIP_TCP_WND_DEFAULT``）: TCP ソケットの既定 RX ウィンドウサイズを減らします。
      - TCP 受信メールボックスサイズ（``CONFIG_LWIP_TCP_RECVMBOX_SIZE``）: TCP 受信メールボックスサイズを減らします。受信メールボックスはアクティブ接続内のデータをバッファし、接続中のデータフローを処理します。
      - TCP アクセプトメールボックスサイズ（``CONFIG_LWIP_TCP_ACCEPTMBOX_SIZE``）: TCP アクセプトメールボックスサイズを減らします。アクセプトメールボックスは着信接続要求をキューに入れ、新規接続の開始を管理します。
      - UDP 受信メールボックスサイズ（``CONFIG_LWIP_UDP_RECVMBOX_SIZE``）: UDP 受信メールボックスサイズを減らします。
      - TCPIP タスク受信メールボックスサイズ（``CONFIG_LWIP_TCPIP_RECVMBOX_SIZE``）: TCPIP タスク受信メールボックスサイズを減らします。


.. note::

    共存設定オプションは 2 つの有効モジュールの存在に依存するため、共存機能を設定する前に両方のモジュールが有効であることを確認してください。
