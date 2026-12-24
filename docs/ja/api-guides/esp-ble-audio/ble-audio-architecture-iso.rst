:orphan:

.. _arch-iso-transport:

ESP-BLE-ISO
===========

:link_to_translation:`en:[English]`

.. |br| raw:: html

   <br/>

.. contents:: 目次
   :local:
   :depth: 2

ESP-BLE-ISO は、上位層プロファイルが必要とするすべての BLE トランスポートプリミティブを提供します。ACL 接続状態、アドバタイジングとスキャン、周期アドバタイジングの同期、HCI コマンド経路、ISO (CIS と BIS)、GATT、GAP、L2CAP、および :ref:`並行処理とスレッド安全性 <arch-concurrency>` で説明する ISO タスクのイベントループとグローバルロックです。いずれもオーディオ専用ではありません。ESP-IDF の Bluetooth LE Audio は、現在その上に位置するプロファイル層にすぎません。この章では、コンポーネント全体を順に扱います。接続管理、アドバタイジングとスキャン、HCI コマンド経路、ISO サブシステム、GAP、GATT、L2CAP、および公開 API です。

コンポーネント全体で繰り返し現れる 2 つの規約があり、ここで一度述べておく価値があります。

- **``_safe`` 接尾辞。** ほとんどの内部操作は対として存在します。グローバル ISO ロックがすでに保持されていると仮定するコア関数と、ロックを取得し、コア関数を呼び出し、解放する、同じ名前に ``_safe`` 接尾辞を付けたラッパーです。公開エントリポイントと ISO タスク外からの呼び出し側は ``_safe`` 版を使います。すでにロック下で動作しているコード （ISO タスクのハンドラ、または別のコア関数） は、裸の版を直接呼び出します。これが、:ref:`共有状態の保護 <arch-host-lock>` の単一グローバルロックを、誤って再入せずに一様に適用する方法です -- ミューテックスは再帰的ですが、この分割により、すべての呼び出し箇所でロック境界が明示されます。
- **``bt_le_*`` / ``bt_*`` の命名。** ``bt_`` で始まるシンボルは、``host/common`` で定義されたホスト非依存のインターフェースです。``bt_le_bluedroid_`` または ``bt_le_nimble_`` で始まるシンボルは、ちょうど 1 つのビルドがコンパイルするアダプタ実装です。

  - 1 つの系統は例外です。``host/common`` の ``hci_le_*`` ISO イベントハンドラ （たとえば ``hci_le_biginfo_adv_report`` ）は、``bt_`` インターフェースではなく、デコードする HCI イベントにちなんで命名されており、公開表面の一部ではなく内部ハンドラです。

.. _arch-concurrency:

並行処理とスレッド安全性
------------------------

ホストスタックより上のすべての ESP-IDF Bluetooth LE Audio 処理は、単一のタスク -- **ISO タスク** (``iso_task``) -- 上で動作し、共有状態へのすべてのアクセスは、単一のグローバル再帰ミューテックスである **ISO ロック** (``bt_le_host_lock``) によって直列化されます。これら 2 つの機構が合わさって、スタックをスレッドセーフにします。順序と競合を考える鍵は、これらを理解することです。

ISO タスクのイベントループ
~~~~~~~~~~~~~~~~~~~~~~~~~~

ISO タスク （``host/common/task.c`` ）は、``bt_le_iso_task_post()`` でスタックの残りがポストする作業を排出し続ける、単一の FreeRTOS タスクです。各項目はイベント種別タグを持ち、タスクはそれをそのカテゴリのハンドラ -- タイマー、GAP、GATT、ISO HCI、ISO 送信完了、または ISO 受信データ -- へディスパッチします。

ポストされた作業は 1 つのキューではなく、**3 つの優先度層** です。それぞれ別の FreeRTOS キューであり、タスクがブロックする 1 つのキューセットに結合されています。起床のたびに、タスクは層を **優先度どおり厳密に** 処理します -- まず critical、次に normal、次に floodable -- ループごとに 1 項目を処理し、次の回では再び critical 層を先に確認します。

.. list-table:: ISO タスクの優先度層
   :header-rows: 1
   :widths: 16 12 22 50

   * - 層
     - 深さ
     - オーバーフロー時
     - イベント
   * - **Critical**
     - 32
     - 最新を破棄
     - ISO 受信データと送信完了 -- 遅延が重要なデータパス。コントローラタスクからノンブロッキングでポストされます。
   * - **Normal**
     - 64
     - ブロックする （破棄しない）
     - タイマー、GAP ライフサイクル、GATT、ISO HCI イベント -- 信頼性あり。プロデューサは空きができるまでブロックします。
   * - **Floodable**
     - 32
     - 最新を破棄
     - 大量のベストエフォート GAP レポート -- 拡張アドバタイジング、周期アドバタイジング、BIGInfo のレポート -- ノンブロッキングでポストされます。

この分割があるのは、GAP レポートのバーストが ISO データを遅らせないようにするためです。critical 層は常に先に排出され、2 つのノンブロッキング層は、満杯のときにプロデューサを停滞させるのではなく、最新の項目を破棄します。イベントがどの層に入るかは、それを実行するハンドラとは独立です -- floodable 層のアドバタイジングと周期アドバタイジングのレポートは、normal 層の GAP イベントと同じ ``bt_le_gap_handle_event`` によってディスパッチされ、floodable の BIGInfo レポートは、通常の ISO HCI イベントと同じ ``bt_le_iso_handle_hci_event`` によってディスパッチされます。

.. note::

   単一のタスクが 3 つの層すべてを排出するため、どのタスクが生成したかにかかわらず、イベントは依然として **一度に 1 つずつ処理され、重なりません** -- スタックの残りが依拠する直列化の保証は変わりません。層が変えるのは **順序** です。イベントはポストされた順ではなく優先度順にディスパッチされるため、より高い優先度の ISO データイベントが、より早くポストされた GAP レポートより先に処理されることがあります。直列化の保証に依拠するコードは正しさを保ちます。イベントカテゴリをまたいで厳密な先入れ先出しの順序を仮定したコードは、そうではありません。

タスクのいくつかの性質を覚えておく価値があります。

- **4 KB のスタック** 上で動作します。アプリケーションとプロファイルのコールバックを含むすべての上位層がこのスタック上で実行されるため、深い呼び出し連鎖と大きなスタック割り当てバッファ （たとえば構成値からサイズを決める配列） は避けなければなりません。
- キューに入った各項目は、イベント種別タグとヒープ割り当てペイロードを持ちます。プロデューサがペイロードを割り当て、ハンドラが処理後に解放します -- ただし、満杯のノンブロッキング層で破棄された項目は、代わりにプロデューサが解放します。
- CPU コアと優先度は、:ref:`デュアルホスト設計 <arch-dual-host>` で説明するように、アクティブなホストスタックに合わせます。

任意の **ディスパッチモニタ** （``CONFIG_BT_ISO_DISPATCH_MONITOR`` 、既定ではオフ） は、タスクがディスパッチするすべてのコールバックの時間を計測し、イベント種別ごとの統計 -- 回数、最大継続時間、および ``CONFIG_BT_ISO_DISPATCH_THRESHOLD_US`` （既定 2000 us。7.5--10 ms の SDU 間隔の約 4 分の 1） を超えるコールバックの遅延回数 -- を保持します。テーブルは定期的に （``CONFIG_BT_ISO_DISPATCH_DUMP_PERIOD_S`` 、既定 10 s） および deinit 時にログ出力され、ISO データパスを遅らせるほど長く動作するコールバックを表面化します。ディスパッチごとの計測オーバーヘッドが加わり、壁時計時間を測るため、プロファイリング専用です。

.. _arch-host-lock:

共有状態の保護
~~~~~~~~~~~~~~

共有状態 -- 接続テーブル、周期アドバタイジング同期テーブル、GATT 購読リスト、GATT サーバー構成、ISO の帳簿 -- は、複数のタスクから到達できます。スタックは、構造体ごとの細粒度ロックを **使いません** 。代わりに、スレッド安全性は 1 つの粗粒度 **グローバル再帰ミューテックス** -- **ISO ロック** 、``bt_le_host_lock`` / ``bt_le_host_unlock`` （``host/common/host.c`` で Zephyr の ``k_mutex`` の上に実装） -- に依拠します。

規則は単純で、どこにでも当てはまります。**共有状態に触れるすべてのコードパスは、まずこの 1 つのミューテックスを取得します。** 実際には次を意味します。

- **公開 API 関数** は、アプリケーションタスクから呼び出され、入口でロックを取り、戻る前に解放します。
- **ISO タスクのイベントハンドラ** は、各ハンドラのうち共有状態を読み取るまたは変更する部分の周りでロックを取ります。
- **NimBLE の同期コールバック** （購読の変更、受信した通知、GATT サーバーの属性アクセス経路） は、共有状態に触れる前にロックを取ります。
- **タイマーコールバック** もロックを取ります。

ある変数のすべての読み手と書き手が同じロックを保持するため、2 つのタスクがその変数に同時に触れることはありません。ミューテックスは **再帰的** なので、すでにロックを保持しているハンドラは、デッドロックせずにそれを再取得するヘルパー関数を呼び出せます。

短い有界時間内にロックを取得できない場合、``bt_le_host_lock`` は続行せず ``abort()`` を呼び出します。それほど長く保持されるロックは、スタックが楔止めされていること （デッドロックまたは停滞したコールバック） を意味し、回復すべき実行時条件ではなくプログラミングエラーです。``assert()`` の代わりに意図的に ``abort()`` を使います。``assert()`` は ``NDEBUG`` ビルドでは no-op になり、呼び出し側がロックを保持せずにクリティカルセクションへ入り、競合を再導入してしまうためです。unlock 経路はさらに、呼び出しタスクが現在の保持者であることを検証し、対応の取れていない unlock を捕捉します。

.. important::

   2 つの異なる直列化機構が働いており、それぞれ異なる経路をカバーします。

   #. 3 つの優先度キューの背後にある **単一コンシューマ** は、ISO タスクへ *ポストされた* すべて （ホストスタックから生じる GAP、GATT、ISO、タイマーのイベント） を直列化します。ポストされたイベントは一度に 1 つずつ処理され、重なりません。ただし層をまたぐと、ポスト順ではなく優先度順にディスパッチされます。
   #. **グローバル ISO ロック** は、*その他* のコンテキスト -- アプリケーションからの直接 API 呼び出しと NimBLE の同期コールバック -- を、ISO タスクのハンドラに対して直列化します。

   2 つのポストされたイベントが同時に動作すると仮定するバグ報告は、ほぼ常に偽陽性です。単一コンシューマがそれを排除します。

.. _arch-callback-context:

コールバックの実行コンテキスト
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

アプリケーションが登録するコールバック （GAP イベントハンドラ、GATT 属性ハンドラ、プロファイルイベントコールバック） は、常に同じタスク上で動作するとは限らず、1 つの重要なケースではタスクが **2 つのホストで異なります** 。コンテキストを知ることは重要です。ISO タスク上で動作するコールバックは、その 4 KB スタックを共有し、それをブロックしてはなりません。一方、ホストタスク上で動作するコールバックは、ホストの属性アクセス経路の内側で同期的に実行されます。

.. list-table:: 登録したコールバックが動作するタスク
   :header-rows: 1
   :widths: 44 28 28

   * - コールバックのカテゴリ
     - Bluedroid
     - NimBLE
   * - GAP イベント （接続、切断、セキュリティ変更、PA 同期）
     - ISO タスク
     - ISO タスク
   * - GATT クライアントの通知と発見結果
     - ISO タスク
     - ISO タスク
   * - GATT クライアントの読み取りと書き込みの完了
     - ISO タスク
     - **NimBLE ホストタスク**
   * - ISO イベント （接続、データ、送信完了）
     - ISO タスク
     - ISO タスク
   * - タイマーコールバック
     - ISO タスク
     - ISO タスク
   * - GATT サーバーの属性読み書きと CCC 購読、および受信書き込みによって同期的に駆動される任意のプロファイルコールバック
     - ISO タスク
     - **NimBLE ホストタスク**

2 つの行は、コールバックを ISO タスクではなく NimBLE ホストタスク上に置きます。GATT クライアントの読み取りと書き込みの完了がそこに来るのは、NimBLE が手順の結果をホストタスク上の完了コールバックで報告し、アダプタがそれを再ポストせずに ISO ロック下でアプリケーションコールバックをインラインに呼び出すためです -- 一方 Bluedroid は、すべての BTA GATT イベントを ISO タスクへポストします。GATT サーバーの属性アクセスの行には、より鋭い原因があります。2 つのホストは、アクセスを反対の方法で完了します。Bluedroid では要求が ISO タスクへポストされ、登録したコールバックがそこで動作し、応答は後から **非同期に** 送られます。以下に示します。

.. mermaid::

   sequenceDiagram
       participant P as Peer
       participant BTU as BTU task
       participant T as ISO task
       participant CB as attr read/write callback
       P->>BTU: ATT read / write request
       BTU->>T: post GATTS event
       T->>CB: invoke callback (under ISO lock)
       CB-->>T: value / status
       T->>BTU: BTA_GATTS_SendRsp (async)
       BTU-->>P: ATT response

対照的に NimBLE では、ホストが値を **同期的に** 返すことを要求するため、コールバックはホストタスク上でインラインに動作し、値をそのまま返します。

.. mermaid::

   sequenceDiagram
       participant P as Peer
       participant N as NimBLE host task
       participant CB as attr read/write callback
       P->>N: ATT read / write request
       N->>CB: invoke callback inline (under ISO lock)
       CB-->>N: value / status
       N-->>P: send response synchronously

.. _arch-event-flow:

層をまたぐイベントの流れ
~~~~~~~~~~~~~~~~~~~~~~~~

下の図は、典型的な受信イベント -- コントローラが上げる GAP、GATT クライアント、または ISO のイベント -- を、コントローラからアプリケーションコールバックまで追跡し、2 つのホストが異なる箇所を示します。

.. mermaid::

   %%{init: {'sequence': {'noteAlign': 'left'}}}%%
   sequenceDiagram
       participant C as BLE controller
       participant H as Host stack task
       participant A as ESP-BLE-ISO adapter
       participant T as ISO task
       participant CB as App/Profile callbacks
       C->>H: HCI event
       Note over H: Bluedroid: received on the HCI host task, callback runs on BTU<br/>NimBLE: one host task does both
       H->>A: host callback
       Note over A: Bluedroid: BTA callback<br/>NimBLE: *_cb_safe (takes ISO lock)
       A->>A: build event payload on the heap
       A->>T: bt_le_iso_task_post() — enqueue
       T->>T: dequeue, take ISO lock
       T->>CB: invoke callback in ISO task context
       Note over C,T: ISO data / tx-complete is the exception — the controller calls a registered callback directly, bypassing the Host stack
       C-->>T: bt_le_iso_task_post() — enqueue (direct callback, on the controller task)
       T->>T: dequeue, take ISO lock
       T->>CB: channel callback in ISO task context

アプリケーションとプロファイルのコールバックがどこで動作するかは、この流れから導かれ、ホストによって異なります。

- **Bluedroid** では、**すべての上位層コールバックが ISO タスクのコンテキストで動作します** 。何がそれを起動したかにかかわらず -- GAP、GATT クライアント （通知、発見、読み取りまたは書き込みの完了）、GATT サーバー、ISO、またはタイマー -- です。アダプタはすべての BTA イベントをキューへポストするため、例外はありません。これらのコールバックは、ISO ロックを保持したままタスクの 4 KB スタック上で動作し、そこからブロッキングなトランスポート API を呼び出すと、イベントループ全体が停滞します。
- **NimBLE** でも同じことが当てはまりますが、2 つのカテゴリは例外で、ISO タスクではなく **NimBLE ホストタスク上でインラインに** 動作します。**GATT サーバーの属性アクセス** （値を同期的に返す必要がある） と、**GATT クライアントの読み取りと書き込みの完了** （NimBLE は結果を、アダプタが直接呼び出すホストタスクの完了コールバックで報告する） です。したがって、いずれかによって駆動されるプロファイルコールバック -- たとえばサーバー側の制御点書き込みハンドラ、またはクライアントの読み取りまたは書き込みの完了 -- は、ISO タスクではなくホストタスク上で動作し、キューを通りません。これらは :ref:`コールバックの実行コンテキスト <arch-callback-context>` で印を付けた 2 つの行です。

層とファイルのマップ
--------------------

コンポーネントは、ホスト非依存の ``host/common`` 層、2 つの ``host/adapter`` 層、``host/iso`` 配下の独立した ISO エンジン、および ``host/utils`` 配下の共有ヘルパーに整理されています。ホスト非依存のファイルは次のとおりです。

.. list-table:: ``host/common`` -- ホスト非依存のトランスポート
   :header-rows: 1
   :widths: 24 76

   * - ファイル
     - 役割
   * - ``host.c``
     - 初期化と終了のオーケストレーション。グローバル再帰ロック （``bt_le_host_lock`` / ``bt_le_host_unlock`` ）。
   * - ``task.c``
     - ISO タスクのイベントループ、その 3 つの優先度キューとキューセット、および ``bt_le_iso_task_post()`` 。
   * - ``conn.c``
     - ACL 接続テーブルと、接続イベントリスナのファンアウト。
   * - ``adv.c``
     - 拡張アドバタイジングセットの帳簿。
   * - ``scan.c``
     - スキャン、周期アドバタイジングの同期、および BIGInfo レポート。
   * - ``hci.c``
     - HCI コマンドバッファを構築し、アクティブなアダプタへディスパッチします。
   * - ``iso.c``
     - ISO HCI メタイベントをデコードし、ISO データパスをエンジンへ橋渡しします。
   * - ``gatt.c``
     - ホスト非依存の GATT 状態 （購読、属性データベースキャッシュ）。
   * - ``l2cap.c``
     - 汎用の L2CAP チャネルとサーバーのディスパッチ。
   * - ``app/gap.c``
     - アプリケーション向けの GAP エントリポイント。
   * - ``app/gatt.c``
     - アプリケーション向けの GATT エントリポイント。

ISO 状態機械は、共通層の残りとは別に ``host/iso/iso.c`` にあります。CIG、BIG、ISO チャネルのロジックと、それらを支える静的で構成サイズのプールを所有します。``host/iso`` 配下の唯一のファイルであり、下の :ref:`ISO サブシステム <arch-iso>` で詳しく説明します。

各アダプタディレクトリは、そのホスト向けに共通インターフェースを写します。``host/adapter/bluedroid`` と ``host/adapter/nimble`` はそれぞれ ``gap.c`` 、``gatt`` 、``iso.c`` とホスト固有のヘッダーを提供し、``host/utils`` は、どちらの層も再実装する必要のないアドレス、UUID、CRC、暗号、タイマー、バッファのヘルパーを保持します。

.. note::

   ``iso.c`` という名前のファイルが 2 つあり、役割が異なります。``host/iso/iso.c`` はエンジン -- CIS と BIG の状態機械および公開 ISO チャネル API -- です。``host/common/iso.c`` はグルー -- 生の HCI ISO メタイベントをエンジンのハンドラへデコードし、ISO データの送受信経路を運びます。アダプタの ``iso.c`` ファイルは、エンジンのコマンドをホストネイティブの呼び出しへ変換します。

接続管理
--------

``conn.c`` は、接続ハンドルをキーとする ``bt_conn`` オブジェクトの配列である ACL 接続テーブルと、接続イベントリスナの登録リストを所有します。接続のライフサイクルは、すべてホストアダプタから駆動されます。コントローラが接続イベントを報告すると、アダプタはリスナのエントリポイントの 1 つを呼び出し、それがテーブルを更新し、上位層が ``bt_conn_cb_register`` で登録したすべての ``bt_conn_cb`` へイベントをファンアウトします。

リスナのエントリポイントは、ホスト非依存の継ぎ目を形成します。

- ``bt_le_acl_conn_connected_listener`` と ``bt_le_acl_conn_disconnected_listener`` は、テーブルエントリを追加および削除します。
- ``bt_le_acl_conn_security_changed_listener`` 、``..._identity_resolved_listener`` 、``..._pairing_completed_listener`` 、``..._bond_deleted_listener`` は、セキュリティとボンディングのイベントを運びます。

アダプタはこれらを ISO タスク経由でポストするため （:ref:`デュアルホスト設計 <arch-dual-host>` を参照）、登録した ``bt_conn_cb`` コールバックは、両方のホストで ISO タスクのコンテキストで動作します -- :ref:`コールバックの実行コンテキスト <arch-callback-context>` の GAP イベントの行です。生きている接続に作用する操作 （``bt_conn_set_security`` 、``bt_conn_disconnect`` 、``bt_conn_get_info`` ）と検索ヘルパー （``bt_conn_lookup_handle`` 、``bt_le_acl_conn_find`` 、``bt_conn_foreach`` ）は、ISO ロック下で同じテーブルから読み取ります。これらのイベントのホスト固有の *取得元* -- アダプタがリスナを呼び出すときにどのホストタスク上にいるか、およびネイティブのイベント構造をどう写すか -- は、下の :ref:`アプリケーションイベントインターフェース <arch-app-event>` で扱います。

アドバタイジングとスキャン
--------------------------

``adv.c`` は意図的に小さく、拡張アドバタイジングの *セット* をハンドルで追跡します （``bt_le_ext_adv_find`` / ``bt_le_ext_adv_new_safe`` / ``bt_le_ext_adv_delete_safe`` ）。アドバタイジングセットは、ブロードキャスト ISO グループが接続するアンカーであるため、このテーブルは ISO サブシステムの BIG ブロードキャスタの流れの前提条件です。

``scan.c`` は、関連する 3 つの責務をカバーします。

- **スキャン。** ``bt_le_scan_cb`` レジストリ。アドバタイジングレポートは ``bt_le_scan_recv_listener`` に届き、アプリケーションへ届けられます。
- **周期アドバタイジングの同期。** 同期テーブル （``bt_le_per_adv_sync_new`` / ``..._delete`` / ``..._lookup_addr`` ）とそのリスナ -- ``..._establish_listener`` 、``..._lost_listener`` 、``..._report_recv_listener`` -- が、ブロードキャスタの周期トレインへの同期を追跡します。
- **BIGInfo レポート。** ``hci_le_biginfo_adv_report`` は、周期アドバタイジングのトレインに乗る BIGInfo を表面化します。BIGInfo は、受信機が Broadcast Isochronous Group に同期するために必要なパラメータを運ぶため、このハンドラはスキャンから BIG 受信機の流れへの橋です。

したがって、周期アドバタイジングの同期は、ブロードキャストオーディオを *受信する* ための入口です。スキャンし、周期トレインに同期し、BIGInfo を読み、その後 ISO サブシステムに BIG への同期を依頼します。

HCI コマンド経路
----------------

ISO エンジンは、ホストスタックと直接対話しません。``bt_hci_cmd_create(opcode, len)`` で標準の HCI コマンドバッファを構築し、``bt_hci_cmd_send_sync(opcode, buf, rsp)`` で提出します （どちらも ``host/common/hci.c`` ）。``bt_hci_cmd_send_sync`` は、アクティブなアダプタの ISO コマンドエントリポイントへの 1 行のディスパッチャであり、ここで 2 つのホストが大きく分かれます。

.. list-table:: ホストごとの HCI コマンド変換
   :header-rows: 1
   :widths: 20 40 40

   * - 観点
     - Bluedroid
     - NimBLE
   * - エントリポイント
     - ``bt_le_bluedroid_iso_cmd_send_sync``
     - ``bt_le_nimble_iso_cmd_send_sync``
   * - 変換
     - opcode の switch。各コマンドは、プライベートな *direct-HCI* 経路上で生の HCI コマンドとして転送されます。
     - opcode の switch。各コマンドは、NimBLE の型付き ``ble_hs_hci_*`` ISO ヘルパーへ展開されます。
   * - 同期
     - ``adapter/bluedroid/hci.c`` のプライベートな完了セマフォ。完了コールバックは HCI 層のタスク上で動作します。
     - ``ble_hs_hci_*`` 呼び出しの内部で処理されます。

Bluedroid が独自のコマンド経路を持つ理由は、並行処理です。Bluedroid の BTU タスクは、同期コマンドとその完了を照合するために単一のグローバルスロットを使います。ISO タスクから同じスロットを通じて ISO コマンドを発行すると、BTU タスクと競合します。``adapter/bluedroid/hci.c`` の direct-HCI 経路は、これを完全に回避します。各コマンドは独自の完了コールバックを持ち、呼び出し側は専用のセマフォで待つため、共有の BTU スロットには触れません。コールバックは HCI 層のタスク上で動作し、最小限に保たれます -- 応答を静的なシンクへコピーし、セマフォをシグナルし、ロックは取りません。NimBLE はこれを必要としません。その ``ble_hs_hci_*`` ヘルパーが、すでに自己完結した同期コマンドインターフェースを提供しているためです。

.. mermaid::

   sequenceDiagram
       participant CORE as ISO engine (host/iso/iso.c)
       participant HCI as bt_hci_cmd_send_sync (common/hci.c)
       participant AD as Active adapter
       participant CTRL as Controller
       CORE->>HCI: build command buffer (opcode + params)
       HCI->>AD: *_iso_cmd_send_sync(opcode)
       Note over AD: Bluedroid: direct-HCI (private sem)<br/>NimBLE: ble_hs_hci_* typed helper
       AD->>CTRL: HCI command
       alt Command Complete (e.g. Set CIG Parameters)
           CTRL-->>AD: Command Complete
           AD-->>CORE: status + return parameters
       else Command Status (e.g. Create CIS)
           CTRL-->>AD: Command Status
           AD-->>CORE: status (no return parameters)
           Note over CORE,CTRL: real outcome arrives later as an LE meta-event<br/>(e.g. CIS Established),<br/>handled in the ISO Subsystem below
       end

.. _arch-iso:

ISO サブシステム
----------------

ISO サブシステムは 3 箇所に分かれます。エンジン （``host/iso/iso.c`` ）、メタイベントとデータのグルー （``host/common/iso.c`` ）、およびアダプタ （``host/adapter/*/iso.c`` ）です。エンジンは、3 つの静的で構成サイズのプールを所有します -- ISO チャネル用 （``CONFIG_BT_ISO_MAX_CHAN`` ）、Connected Isochronous Group 用 （``CONFIG_BT_ISO_MAX_CIG`` ）、Broadcast Isochronous Group 用 （``CONFIG_BT_ISO_MAX_BIG`` ）です。すべての公開エンジン操作は、この節の冒頭の ``_safe`` 規約に従います。

受信 ISO メタイベントは、両方のホストで同じ形に従います。アダプタはホストネイティブの ISO イベントコールバックを登録し、イベントをパッケージし、``ISO_HCI_EVENT`` 項目を ISO タスクへポストします。その後 ``host/common/iso.c`` が LE サブイベントをデコードし、エンジンへディスパッチします。1 つのワイヤ形式の違いはここで吸収されます。NimBLE のメタイベント構造はすでにサブイベントコードを含みますが、Bluedroid アダプタはそれを前置するため、``host/common/iso.c`` のデコーダはホストにかかわらず一様なレイアウトを見ます。

.. mermaid::

   %%{init: {'sequence': {'noteAlign': 'left'}}}%%
   sequenceDiagram
       participant CTRL as Controller
       participant AD as Active adapter
       participant T as ISO task
       participant CORE as ISO engine
       participant APP as App callback
       CTRL->>AD: ISO meta-event (HCI)
       Note over AD: Bluedroid: BTM ISO callback (BTU task)<br/>NimBLE: ISO callback (host task)
       AD->>T: post ISO_HCI_EVENT
       CTRL-->>T: ISO data, post ISO_RX_DATA
       T->>CORE: handle in common/iso.c, then engine handler
       CORE->>APP: channel callback (under ISO lock)

接続型 ISO (CIS)
~~~~~~~~~~~~~~~~

Connected Isochronous Stream はポイントツーポイントで、ACL 接続に乗ります。2 つの役割は、異なるエントリポイントを通じてエンジンを駆動します。

.. list-table:: CIS の役割
   :header-rows: 1
   :widths: 16 44 40

   * - 役割
     - 流れ
     - 主要なシンボル
   * - Central
     - グループを構成し、その後ピアへ 1 つ以上のストリームを確立します。コントローラは、各ストリームが立ち上がるたびに確認します。
     - ``bt_iso_cig_create``,\ |br|\ ``bt_iso_cig_reconfigure``,\ |br|\ ``bt_iso_cig_terminate``,\ |br|\ ``bt_iso_chan_connect`` / ``hci_le_cis_established``
   * - Peripheral
     - 受信ストリームを受け入れるかどうかを決めるサーバーを登録します。その後、各ピア要求は受け入れまたは拒否され、受け入れられた場合は確認されます。
     - ``bt_iso_server_register`` /\ |br|\ ``hci_le_cis_req`` / ``hci_le_cis_established``

ブロードキャスト ISO (BIG)
~~~~~~~~~~~~~~~~~~~~~~~~~~

Broadcast Isochronous Group は非接続で、ACL 接続ではなく周期アドバタイジングのトレインに乗ります。

.. list-table:: BIG の役割
   :header-rows: 1
   :widths: 16 44 40

   * - 役割
     - 流れ
     - 主要なシンボル
   * - Broadcaster
     - 周期トレインを運ぶ拡張アドバタイジングセットに BIG を接続します。コントローラがグループを確認したあと、ストリームへデータを送れます。
     - ``bt_iso_big_create`` / ``hci_le_big_complete``,\ |br|\ ``bt_iso_big_terminate`` / ``hci_le_big_terminate``
   * - Receiver
     - 周期トレインに同期し、その BIGInfo を読み、その後グループに同期します。同期の喪失は報告されます。
     - ``bt_iso_big_sync`` / ``hci_le_big_sync_established``,\ |br|\ ``hci_le_big_sync_lost``

受信機の流れは ``scan.c`` で始まります。確立した周期アドバタイジング同期上で ``hci_le_biginfo_adv_report`` が届ける BIGInfo が、``bt_iso_big_sync`` がグループへ参加するために消費するものです。

データパスとデータの流れ
~~~~~~~~~~~~~~~~~~~~~~~~

CIS または BIS を確立するだけでは、オーディオを動かすのに十分ではありません。各ストリームは、コントローラの ISO データパスに束縛されなければなりません。``bt_iso_setup_data_path`` は方向 （送信は input、受信は output） を束縛し、``bt_iso_remove_data_path`` はそれを解放します。接続されているがデータパスが設定されていないストリームは、SDU を運びません。ストリームの確立とそのデータパスの束縛は別の手順であるため、上位層が明示的にパスを設定するまでオーディオは流れません。

データパスが設定されると、SDU は ``host/common/iso.c`` を流れます。

- **送信。** アプリケーションは ``bt_iso_chan_send`` （またはタイムスタンプ付きの ``bt_iso_chan_send_ts`` ）で SDU を提出します。エンジンはそれを ``bt_le_iso_tx`` へ渡します。コントローラに空きバッファがあり、先にキューされたものがない場合、SDU はコントローラへ直接送られます。そうでない場合は、ホスト側の TX キューに保持されます。コントローラの送信完了信号は、ISO タスクへポストされる ``ISO_TX_COMP`` イベントとして戻り、そこで ``bt_le_iso_handle_tx_comp`` が、コントローラが今持っている空きバッファの数だけキューされた SDU を送り、その後アプリケーションの送信完了コールバックを呼び出します。
- **受信。** 到着した SDU はアダプタによって届けられ、パッケージされ、``ISO_RX_DATA`` イベントとしてポストされます。``bt_le_iso_handle_rx_data`` はそれをエンジンの ``bt_iso_recv`` へ渡し、エンジンがチャネルの受信コールバックを呼び出します。

両方向とも ISO タスクに収束します。送信完了と受信の届けは通常のキューイベントであるため、アプリケーションの ISO コールバックは、:ref:`層をまたぐイベントの流れ <arch-event-flow>` の他のすべてのキューイベントと同じく、ISO ロック下で、その 4 KB スタック上の ISO タスクのコンテキストで動作します。

残りの ESP-BLE-ISO トランスポートプリミティブは、GATT、GAP、L2CAP です。コンポーネントの残りと同様に、ホスト非依存の API （``bt_gatt_*`` 、``bt_l2cap_*`` 、および GAP ヘルパー） は ``host/common`` にあり、コンパイルされたアダプタへディスパッチします。

GATT
----

GATT は、**クライアント** 側 （このデバイスがピア上で発見、読み取り、書き込み、購読する）、**サーバー** 側 （このデバイスがピアがアクセスする属性を公開する）、および両方を制限する ATT **MTU 交換** にまたがります。3 つとも、アクティブなアダプタの上で ``host/common/gatt.c`` に実装されています。

クライアント
~~~~~~~~~~~~

``host/common/gatt.c`` のホスト非依存クライアント API -- ``bt_gatt_discover`` 、``bt_gatt_read`` 、``bt_gatt_write`` 、``bt_gatt_write_without_response_cb`` 、``bt_gatt_subscribe`` 、``bt_gatt_unsubscribe`` -- は、アクティブなアダプタの ``bt_le_*_gattc_*`` 実装へディスパッチします。2 つのアダプタは、同じ API を非常に異なる機構で支えます。

.. list-table:: ホストごとの GATT クライアントの実装
   :header-rows: 1
   :widths: 22 39 39

   * - 観点
     - Bluedroid
     - NimBLE
   * - 発見
     - BTA GATTC の手順。BTA が発見した属性キャッシュを所有します。
     - ``gatt.db.c`` にキャッシュされる、1 回限りの完全な属性テーブル走査。
   * - 手順の直列化
     - BTA GATTC 自身の接続ごとのキュー。
     - ``gatt.nrp.c`` の NRP キュー。挿入時にパラメータとデータはディープコピーされます。
   * - 結果の届け
     - すべての BTA GATT イベントが ISO タスクへポストされます。
     - 通知と ``bt_gatt_discover`` の結果は ISO タスクへポストされます。ピアの属性テーブル走査と、読み取りおよび書き込みの完了は、ホストタスク上でインラインに動作します。

発見
^^^^

クライアントの発見には、異なるタスク上で動作する 2 つの異なる流れがあります。この分割があるのは、ホストが属性キャッシュを保持するかどうかが異なるためです。Bluedroid の BTA GATTC はピアの属性テーブルを発見して自動的にキャッシュしますが、NimBLE はそうしません -- そのためポートは ``gatt.db.c`` でそのキャッシュを追加します。

**ピアの属性テーブルの走査 （キャッシュの構築）。** 上位層が ``bt_gattc_disc_start`` を呼び出すと、NimBLE アダプタ （``bt_le_nimble_gattc_db_auto_disc`` ）は、NimBLE の ``ble_gattc_disc_*`` 手順でピアに対して実際の ATT 発見を行い、テーブル全体を 1 回走査します -- すべてのプライマリサービス、インクルードサービス、キャラクタリスティック、ディスクリプタ、各 CCCD を含みます。これらの手順コールバックは **NimBLE ホストタスク** 上で動作し、接続ごとのキャッシュデータベースを埋めます。上位層は、走査が完了したときにだけ ISO タスク上で通知されます。Bluedroid ではこの手順は暗黙です。``bt_le_bluedroid_gattc_disc_start`` が BTA GATTC を駆動し、BTA GATTC が ATT 手順を実行して独自のキャッシュを維持します。

**発見要求への応答。** 上位層 -- たとえばオーディオプロファイル -- が特定の属性について ``bt_gatt_discover`` を呼び出すと、NimBLE アダプタは発見イベントを **ISO タスク** へポストし、そこでキャッシュされた階層が追加の ATT トラフィックなしで要求にローカルに答え、呼び出し側のコールバックが呼び出されます。Bluedroid では、同等の結果が BTA のキャッシュから ISO タスク上の発見イベントとして表面化します。

購読のライフサイクル
^^^^^^^^^^^^^^^^^^^^

購読はホスト非依存で追跡されます。``bt_gatt_subscribe`` は各 ``bt_gatt_subscribe_params`` を接続ごとのリスト （``gattc_sub`` ）に記録し、同等の購読がすでに存在しない限り、アダプタを通じて CCC を書き込みます。注目すべき 2 つの動作があります。

- 購読は、CCC 書き込みが完了する *前に* リストへ追加されます。一部のピアは、CCC 書き込みへの応答より先に最初の通知を送るためです。
- ``subscribe`` コールバックは **同期的に** 呼び出され、CCC 書き込み応答のあとではなく、呼び出し側のコンテキストで手順を完了します。NimBLE では、これはキャッシュデータベースと対になります。CCCD ハンドルはすでに分かっているため、発見の往復は不要で、購読経路はブロックしません。

切断時、``bt_le_acl_conn_disconnected_gatt_listener`` は固定の順序でクリーンアップします。上位層の切断コールバックが先に動作し、その後 ``gattc_sub_clear`` が購読リストを走査し、各エントリのハンドルと値をクリアし、リストを再初期化します。したがって上位層は、切断コールバックの内側で独自の subscribe パラメータを **ゼロにしてはなりません** -- その時点ではパラメータはまだリストにリンクされており、共通層がその直後にクリアします。

手順の直列化
^^^^^^^^^^^^

**背景。** ``gatt.nrp.c`` が存在する理由は ``gatt.db.c`` と同じです。BTA GATTC がネイティブに提供するが NimBLE は提供しないサービスを供給します。ATT は、接続ごとに同時に未完了の要求を 1 つだけ許可します。BTA GATTC はそれを独自の接続ごとの手順キューの背後に隠しますが、NimBLE は呼び出し側にそれを守らせます。

**NRP がすること。** ``gatt.nrp.c`` の NRP （need-response PDU） キューは、NimBLE 側の同等物です。応答を伴うすべての PDU -- クライアントの読み取り、書き込み、購読、およびサーバーのインディケーション （下のサーバー節で説明） -- にまたがる、接続ごとの単一キューであり、同時に進行中なのは 1 つだけで、残りは順番を待ちます。

**キュー投入の規則。** 橋渡しするクライアント手順については、上位層が期待するコールバック付きパラメータのモデルに合わせます。``bt_le_nimble_gatt_nrp_insert`` は読み取り、書き込み、または購読をキューに入れます -- キューが空いていれば直ちにディスパッチし、そうでなければ進行中の手順が完了するまで保持します。``bt_le_nimble_gatt_nrp_remove`` は先頭エントリを完了し、次を開始します。``bt_le_nimble_gatt_nrp_clear`` は切断時に保留中のエントリを破棄します。読み取りには 3 つの形態があります -- UUID 指定、ロング （断片化）、および単一 -- それぞれ結果ごとに 1 つのイベントを届け、明示的な手順終了の処理を持ちます。

**ディープコピー。** ``bt_le_nimble_gatt_nrp_insert`` はパラメータと任意のデータをディープコピーするため、呼び出し側はスタックバッファを渡し、戻り時に解放できます。

**EATT に関する注記。** 進行中 1 つの規則は、接続ごとに未完了要求が 1 つの単一ベアラという ATT のモデルに従います。EATT は接続ごとに複数の同時ベアラを導入するため、対応するには、単一の進行中手順ではなくベアラごとの並行を許すよう NRP キューを見直す必要があります。

コールバックのコンテキストは、これから導かれます。NimBLE は読み取りまたは書き込みの完了をホストタスク上で届け、NRP ハンドラはそこで ISO ロック下でアプリケーションコールバックを呼び出します -- GATT サーバーの属性アクセスと同じホストタスクのコンテキストです。Bluedroid は代わりに、すべての BTA GATT 完了を ISO タスクへポストするため、対応するコールバックはそこで動作します。これは :ref:`コールバックの実行コンテキスト <arch-callback-context>` の読み取りおよび書き込み完了の行です。

サーバー
~~~~~~~~

``host/common/gatt.c`` のサーバー側は、サービスを登録し （``bt_gatt_service_register`` ）、標準の属性読み取りヘルパー （``bt_gatt_attr_read`` と、サービス、インクルードサービス、キャラクタリスティック、CCC の各版）、CCC 書き込み経路 （``bt_gatt_attr_write_ccc`` 、``bt_gatts_sub_changed`` ）、および送信の notify と indicate の API （``bt_gatt_notify_cb`` 、``bt_gatt_indicate`` ）を提供します。ホスト間で最も異なる動作は、受信属性アクセスの完了方法であり、:ref:`コールバックの実行コンテキスト <arch-callback-context>` で最初に説明した例外です。

- Bluedroid は読み取りまたは書き込みを ISO タスクへポストします。登録した属性コールバックがそこで動作し、応答は GATT サーバー層の専用サーバーセマフォと協調して、BTA を通じてピアへ非同期に返されます。
- NimBLE は属性コールバックをホストタスク上でインラインに実行します。そのアクセスコールバックが値を同期的に返さなければならないためです。

送信転送もホストのモデルに従います。NimBLE では、通知は同期的なバッファコピーとディスパッチですが、インディケーション -- ピアの確認を待たなければならない -- は NRP を通じてキューされ、確認が届いたときに完了します。Bluedroid では、どちらも BTA を通ります。いずれの場合も、notify または indicate に渡したペイロードは呼び出しが戻る前にコピーされるため、呼び出し側はバッファを直ちに再利用できます。

.. _arch-iso-mtu:

MTU 交換
~~~~~~~~

ATT MTU 交換により、2 つのピアは ATT MTU を既定の 23 オクテットより上げ、1 つの PDU がより大きな属性値を運べるようにできます。これは GATT 手順です。**クライアント** が ATT Exchange MTU Request を送り、**サーバー** が応答し、2 つのピアの希望値のうち小さい方が有効な MTU になります。これらの GATT 役割は GAP の central/peripheral 役割とは独立です -- デバイスは通常、どちら側が接続を開いたかにかかわらず、クライアントとサーバーの両方を動かします -- そのため、動作は GATT 役割ごとに読むのが最善です。

**GATT サーバーとして。** 両方のホストは、常にピアの ATT Exchange MTU Request に応答し、交渉した値を受け入れます。これにはアプリケーションからの何も必要とせず、GAP 役割とは独立です。

**GATT クライアントとして。** デバイスが自ら MTU を上げるかどうかは、ホストスタックと、Bluedroid では GAP 役割に依存します。

- Bluedroid では自動です。GATTC アダプタは、GATT クライアント接続が開いたときに交換を発行します （``handle_gattc_open_event`` が ``BTA_GATTC_ConfigureMTU`` を呼び出し、``BTA_GATTC_Enh_Open`` 経路の内側）。実際にはこれは **central** で発火します。**peripheral** では、GATT クライアントのオープンは発見開始経路の内側で起こり、その経路自体が MTU 更新イベントの背後でゲートされているため -- 循環依存があり、開始できません。
- NimBLE では、コンポーネントは何も開始しないため、アプリケーションが ``ble_gattc_exchange_mtu()`` で起動します -- 通常はセキュリティ変更イベントの直後です。Bluedroid では、同じ呼び出しは MTU について no-op です。アダプタがすでに交換しているためです。

GATT サーバーは応答するだけなので、単一の交換 -- 先にクライアントとして動作する側が開始 -- が接続全体の MTU を決めます。その接続上でクライアントでもあるピアは、2 回目の交換を実行せず、交渉した値を再利用します。デバイスが提示する希望値と、プロファイルが ATT の既定より上げる理由は、トランスポートより上の層が設定します。Bluetooth LE Audio については :ref:`ATT MTU <arch-audio-mtu>` を参照してください。

.. _arch-l2cap:

L2CAP （ドラフト）
------------------

.. warning::

   L2CAP 接続指向チャネルは **初期ドラフトであり、まだ公式には対応していません** 。実装は不完全です -- NimBLE 上にのみ存在し （``host/adapter/nimble/l2cap.c`` ）、**Bluedroid の対応はありません** -- API と動作は暫定であり、変わることがあります。本番ではこの層に依存しないでください。

``host/common/l2cap.c`` は、クレジットベースの L2CAP 接続指向チャネルを提供します。サーバーレジストリ （``bt_l2cap_server_register`` ）、送信チャネル操作 （``bt_l2cap_chan_connect`` 、``bt_l2cap_chan_disconnect`` 、``bt_l2cap_chan_send`` ）、およびチャネルが受け入れ、接続、切断、またはデータを受信したときにホストが呼び出す受信イベントハンドラ （``bt_le_l2cap_accept`` 、``bt_le_l2cap_connected`` 、``bt_le_l2cap_disconnected`` 、``bt_le_l2cap_received`` ）です。スタック内の唯一の利用側は Object Transfer Service であり、クレジットベースのチャネル上でバルクオブジェクトを移動します。オブジェクト転送を使わないプロファイルは、チャネルを開きません。

.. _arch-app-event:

アプリケーションイベントインターフェース
----------------------------------------

GAP と GATT のイベントは、アダプタからアプリケーションへ直接届きません。``host/common/app/gap.c`` と ``host/common/app/gatt.c`` の薄いアプリケーションイベントインターフェースを通ります -- GAP と GATT のイベントがアプリケーションを出入りする単一の地点です。以下の段落は、受信イベントをアダプタからアプリケーションコールバックまで追い、その後逆方向の注入経路を追います。

**登録。** アプリケーションは、``bt_le_gap_app_cb_register`` と ``bt_le_gatt_app_cb_register`` を通じて、カテゴリごとにちょうど 1 つのコールバックを登録します。各カテゴリは単一のコールバックポインタを保持するため、すべての GAP イベントに対して 1 つのアプリケーションシンクがあり、すべての GATT イベントに対して 1 つあります。

**取得 -- アダプタから ISO タスクへ。** インターフェースがイベントを届けられる前に、アダプタはホストからそれを取得し、ISO タスクのキューへポストします。GAP については、Bluedroid アダプタが ``bt_le_bluedroid_gap_init`` で BTA/BTM GAP コールバックを登録します。コールバックは BTU タスク上で動作し、イベントを構築し、``bt_le_bluedroid_gap_post_event`` でキューに入れます。NimBLE アダプタは ``ble_gap_event`` コールバックを提供し、その ``*_cb_safe`` ラッパーが ISO ロックを取り、イベントをポストします。GATT イベントは、上の GATT で詳しく説明したように、GATT アダプタが同じ方法で取得します。GAP はこれを超える独自のエンジンを持ちません -- 他のモジュールが所有する状態の上の *イベント表面* にすぎません。``conn.c`` の ACL 接続テーブル （ACL の接続と切断、セキュリティとアイデンティティの変更、ボンド削除） と、``scan.c`` のスキャンおよび周期アドバタイジング同期の状態 （拡張スキャンレポート、PA 同期の確立、喪失とレポート、BIGInfo） です。

**届け -- ISO タスクからアプリケーションへ。** ISO タスクが GAP または GATT のイベントをデキューすると、``bt_le_gap_handle_event`` または ``bt_le_gatt_handle_event`` （``task.c`` から） を呼び出します。これらはイベント種別に応じてディスパッチし、型付きの ``bt_le_gap_app_event`` または ``bt_le_gatt_app_event`` を構築し、登録したコールバックを呼び出し、キューされたペイロードを解放します。これは ISO タスクの内側で動作するため、アプリケーションコールバックは ISO ロック下の ISO タスクのコンテキストで実行されます -- :ref:`コールバックの実行コンテキスト <arch-callback-context>` で説明したコンテキストです。届けられる GAP イベントには、ACL の接続と切断、セキュリティとアイデンティティの変更、ボンド削除、拡張スキャンレポート、周期アドバタイジング同期の状態、BIGInfo が含まれます。届けられる GATT イベントには、ATT MTU の変更、GATT クライアントの発見完了、GATT サーバーの購読変更が含まれます。

**注入 -- アプリケーションから ISO タスクへ。** 逆方向では、アプリケーションが ``bt_le_gap_app_post_event`` （公開では ``esp_ble_iso_gap_app_post_event`` として公開） を通じて、ISO タスクへイベントをポストできます。これはホストによって異なります。Bluedroid では ``bt_le_bluedroid_gap_post_event`` へ転送し、NimBLE では ``bt_le_nimble_gap_post_event`` へ転送します。これらのコンポーネントが出荷する構成では、注入経路は NimBLE 上でのみ使われます。

.. mermaid::

   flowchart TB
       ADP["Adapter<br/>(host events)"]
       T["ISO task queue"]
       AIF["app/ interface<br/>(gap.c, gatt.c)"]
       APP["Application<br/>(one GAP and<br/>one GATT callback)"]
       ADP -->|post raw event| T
       T -->|dequeue and dispatch| AIF
       AIF -->|typed app event| APP
       APP -->|app_post_event| AIF
       AIF -->|inject into queue| T

**インターフェースがこの形である理由。** この設計を駆動する目標は 3 つです。

- **ホストにかかわらず 1 つのイベントモデル。** アダプタは、すべてのネイティブイベント -- Bluedroid では BTA/BTM コールバック、NimBLE では ``ble_gap_event`` -- を、アプリケーションへ届く前に同じ型付きの ``bt_le_gap_app_event`` / ``bt_le_gatt_app_event`` へ正規化します。したがって上位層 -- サンプルとオーディオプロファイル -- は同一のイベント集合を扱い、ホストスタックで分岐しません。これはインターフェースの最も重要な性質です。アプリケーションを 2 つのホスト間で移すのに、イベント処理の変更は不要です。
- **内部の利用側もイベントを受け取ります。** いくつかのイベントはアプリケーション専用ではありません。``host/iso/iso.c`` の ISO エンジンとプリビルトのオーディオライブラリもそれらを消費します -- 周期アドバタイジング同期とその BIGInfo が BIG 同期を駆動し、接続、切断、セキュリティの変更がプロファイルを駆動します。したがってインターフェースは、コピーが ISO タスクへ届くことを保証し、そこでその内部作業が ISO ロック下で動作します。Bluedroid では BTU タスクのコールバックが直接ポストします。NimBLE では、アプリケーションが受け取ったイベントを ``esp_ble_iso_gap_app_post_event`` で ISO タスクへ転送します （:ref:`ホストごとの統合の違い <arch-iso-host-diff>` を参照）。
- **通常の BLE アプリケーションとの共存。** ISO タスクへコピーをポストしても、イベントは消費されません。Bluedroid では、同じコールバックがネイティブイベントを Bluedroid のアプリケーションコールバック層 (BTC) へ転送し続けるため、``esp_ble_gap_register_callback`` でも登録したアプリケーションは、自身の非オーディオ BLE 作業のためにそれを受け取り続けます。NimBLE では、アプリケーションはすでに自身の ``ble_gap_event`` コールバックの内側にあり、そこで必要な他の処理を続けられます。ESP-IDF の Bluetooth LE Audio アプリケーションと従来の BLE アプリケーションは、1 台のデバイス上で並んで動作できます。

.. important::

   これらのアプリケーションとプロファイルのコールバックは **ISO タスク上で** 動作するため （:ref:`コールバックの実行コンテキスト <arch-callback-context>` を参照）、コールバックは速やかに戻らなければなりません。その中でブロック、スリープ、I/O 待ち、または長い計算を行うと、他のすべての GAP、GATT、および -- 最も重要な -- ISO データイベントが依存する単一のイベントループが停滞し、遅延または欠落したオーディオとして直接表面化します。長い作業は別のタスクへ渡してください。

.. _arch-iso-api:

公開 API
--------

これまでに説明したことはすべて内部です。アプリケーションが見る公開ヘッダーは 1 つだけで、``api/include/esp_ble_iso_common_api.h`` です。これは、ISO のみの用途 -- Bluetooth LE Audio プロファイルなしの CIS または BIS -- 向けに、トランスポートを小さな ``esp_ble_iso_*`` API として公開します。

形と規約
~~~~~~~~

公開 API は、:ref:`トランスポート層 <arch-iso-transport>` の ISO エンジンの上の薄いファサードです。

- **不透明型。** ``esp_ble_iso_chan_t`` 、``esp_ble_iso_cig_t`` 、``esp_ble_iso_big_t`` などの公開型は、内部の ``bt_iso_*`` 構造体の typedef であり、``esp_ble_conn_t`` は ``bt_conn`` の typedef です。アプリケーションはそれらを不透明なハンドルとして保持します。
- **エラーコード。** すべての関数は、エンジンが内部で使う負の ``errno`` 値ではなく、``esp_err_t`` を返します。
- **入口でのロック。** 各呼び出しは ``_safe`` ラッパーを通じてエンジンへ入るため、公開 API はグローバル ISO ロックが取られる最も外側の地点です。アプリケーションはロック自体を管理しません。
- **1 回の初期化。** ``esp_ble_iso_common_init`` は、唯一のフィールドがアプリケーションの GAP コールバックである ``esp_ble_iso_init_info_t`` を取ります。その後 ISO イベントは、そのコールバックまたはチャネルごとの操作を通じて届けられます。

機能グループ
~~~~~~~~~~~~

.. list-table:: 目的別の ESP-BLE-ISO 公開 API
   :header-rows: 1
   :widths: 24 42 34

   * - グループ
     - 代表的な関数
     - 目的
   * - 初期化
     - ``esp_ble_iso_common_init``
     - GAP コールバックを登録し、トランスポートを起動します。
   * - CIS -- central
     - ``esp_ble_iso_cig_create``,\ |br|\ ``esp_ble_iso_cig_reconfigure``,\ |br|\ ``esp_ble_iso_cig_terminate``,\ |br|\ ``esp_ble_iso_chan_connect``
     - Connected Isochronous Group を構成し、そのストリームを確立します。
   * - CIS -- peripheral
     - ``esp_ble_iso_server_register``,\ |br|\ ``esp_ble_iso_server_unregister``
     - 受信する Connected Isochronous Stream を受け入れます。
   * - BIG -- broadcaster
     - ``esp_ble_iso_big_ext_adv_add``,\ |br|\ ``esp_ble_iso_big_create``,\ |br|\ ``esp_ble_iso_big_terminate``,\ |br|\ ``esp_ble_iso_big_register_cb``
     - アドバタイジングセット上で Isochronous Group をブロードキャストします。
   * - BIG -- receiver
     - ``esp_ble_iso_big_sync``
     - ブロードキャスト Isochronous Group に同期します。
   * - データパス
     - ``esp_ble_iso_setup_data_path``,\ |br|\ ``esp_ble_iso_remove_data_path``,\ |br|\ ``esp_ble_iso_chan_send``,\ |br|\ ``esp_ble_iso_chan_send_ts``
     - ストリームをコントローラの ISO データパスに束縛し、SDU を移動します。
   * - 情報
     - ``esp_ble_iso_chan_get_info``,\ |br|\ ``esp_ble_iso_chan_get_tx_sync``
     - チャネルと送信タイミングの情報を問い合わせます。
   * - ヘルパー
     - ``esp_ble_iso_data_parse``
     - length-type-value (LTV) でエンコードされたデータを解析します。

これらは :ref:`ISO サブシステム <arch-iso>` のエンジン操作と 1 対 1 に対応します。公開層が追加するのは、ロック、エラー変換、不透明な typedef だけです。

.. _arch-iso-host-diff:

ホストごとの統合の違い
~~~~~~~~~~~~~~~~~~~~~~

公開 API の 2 つの部分は、ホストが接続イベントと GAP イベントを異なる方法でルーティングするために、特に存在します。どちらも同じ問題 -- アプリケーションが開始した接続のイベントをエンジンが見られるようにする -- を、各ホストが必要とする方法で解決します。

- ``esp_ble_iso_gap_app_post_event`` は **NimBLE 上でのみ必要** です。アプリケーションが NimBLE 上で接続またはスキャンを開始すると、ホストはアプリケーションが登録したコールバックへ GAP イベントを届けます。アプリケーションはこの関数でそれらをエンジンへ転送します。Bluedroid では、エンジンが独自の BTM GAP コールバックをインストールしてイベントを直接捕捉するため、転送は不要です。
- ``esp_ble_iso_bluedroid_get_gattc_if`` は **Bluedroid のみ** です。エンジンの内部 BTA GATTC インターフェースを返し、アプリケーションは接続を開始するときにそれを ``esp_ble_gattc_open`` へ渡し、結果の ACL イベントがエンジンへ戻るようルーティングして、2 回目の BTA GATTC 登録を避けます。NimBLE 側の対応物は、上のイベント転送です。
