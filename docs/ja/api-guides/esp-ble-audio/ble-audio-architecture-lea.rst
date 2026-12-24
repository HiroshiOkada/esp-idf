:orphan:

.. _arch-audio:

ESP-BLE-AUDIO
=============

:link_to_translation:`en:[English]`

.. |br| raw:: html

   <br/>

.. contents:: 目次

ESP-BLE-AUDIO は ESP-BLE-ISO の直上に位置し、Bluetooth LE Audio のプロファイルとサービスを実装します。ESP-IDF の Bluetooth LE Audio アプリケーションが実際にプログラムする層であり、``esp_ble_audio_*`` API を通じてアクセスします。

コンポーネントの構成
--------------------

このコンポーネントには 2 種類の異なるコードがあり、その区別はこのドキュメントにとって重要です。

- **オープンソース。ここで扱います。** 公開 API ヘッダー （``api/include/esp_ble_audio_*_api.h`` ）、``host/adapter/bluedroid/profiles`` と ``host/adapter/nimble/profiles`` 配下の GATT *サービス* アダプタ、``host/services/ots`` 配下の Object Transfer Service、および ``host/common/init.c`` の初期化オーケストレーションです。
- **プリビルト。対象外です。** ESP-IDF の Bluetooth LE Audio のプロファイルとコントローラの *ロジック* -- ユニキャストとブロードキャストのクライアント、音量、マイク、メディア、通話の制御、セットの協調、および最上位プロファイル -- は、ターゲットごとのプリビルトライブラリとして出荷されます （``lib/lib/<target>/libble_audio.a`` 、``add_prebuilt_library`` でリンク）。このドキュメントはその内部を説明しません。その周りの公開契約と、重要な箇所では登録したコールバックが動作するタスクを説明します。

階層
----

.. mermaid::

   %%{init: {'flowchart': {'nodeSpacing': 40, 'rankSpacing': 40, 'subGraphTitleMargin': {'top': 6, 'bottom': 14}}}}%%
   flowchart TB
       APP["Application"]
       API["ESP-BLE-AUDIO public API<br/>(esp_ble_audio_*)"]
       subgraph AUDIO["ESP-BLE-AUDIO"]
         direction LR
         LIB["Prebuilt profile and<br/>controller library"]
         SVC["GATT service adapters<br/>(per host)"]
         OTS["Object Transfer Service"]
         LIB ~~~ SVC
         LIB ~~~ OTS
       end
       ISO["ESP-BLE-ISO transport<br/>(GATT, GAP, ISO, L2CAP, ISO task)"]
       APP --> API --> AUDIO --> ISO

.. _arch-audio-svc-ctrl:

サービスとコントローラ
----------------------

Bluetooth LE Audio の機能は 2 種類の構成要素に分かれ、コンポーネントはその分割を反映します。

- **GATT サービス** は、ピアが読み取り、書き込み、購読する属性テーブルです。オープンなホストごとのアダプタ （``host/adapter/*/profiles`` ）に、サービスごとに 1 つのソースファイルとして、ESP-BLE-ISO の GATT サーバー層の上に実装されています。Bluetooth LE Audio の仕様と同様にプロファイルでグループ化すると、集合は PACS、ASCS、BASS (BAP)、MCS (MCP)、TBS (CCP)、CSIS (CSIP)、MICS (MICP)、VCS (VCP)、CAS (CAP)、TMAS (TMAP)、HAS (HAP) です。
- **プロファイルのクライアントとコントローラ** は、それらのサービスを駆動し、ストリームをオーケストレーションする状態機械です。Basic Audio と Common Audio のプロファイル、音量、マイク、メディア、通話の制御、協調セットの識別、および最上位の Telephony-and-Media、Gaming、Public-Broadcast のプロファイルです。このロジックはプリビルトライブラリにあり、アプリケーションは対応する ``esp_ble_audio_*_api.h`` ヘッダーを通じて到達します。

GATT サービスは :ref:`GATT サービス <arch-audio-services>` で、クライアントとコントローラは :ref:`クライアントとコントローラ <arch-audio-profiles>` で詳しく説明します。

プロファイルコールバックが動作する場所
--------------------------------------

登録した ESP-IDF Bluetooth LE Audio のコールバックは、基盤となるトランスポートイベントを届けたタスク上で動作するため、:ref:`コールバックの実行コンテキスト <arch-callback-context>` の規則がそのまま引き継がれます。

- **通知** によって駆動されるコールバック -- たとえば GATT 通知として届く ASCS または音量状態の変更 -- は、両方のホストで ISO タスク上で動作します。
- **GATT クライアントの読み取りまたは書き込みの完了** によって駆動されるコールバック -- たとえばピアの PAC レコードの読み取り -- は、Bluedroid では ISO タスク上で動作しますが、NimBLE では **NimBLE ホストタスク** 上で動作します。
- **ローカルサービスへの受信属性書き込み** によって駆動されるコールバック -- たとえばクライアントが ASE を構成する -- は、Bluedroid では ISO タスク上で動作しますが、NimBLE では **NimBLE ホストタスク** 上で動作します。

その帰結は、スタック全体を貫くものです。ISO タスク上では、コールバックは 4 KB スタックを共有し、イベントループをブロックしてはなりません。一方 NimBLE ホストタスク上では、ホストの属性経路の内側で実行されます。いずれの場合もグローバル ISO ロックが保持されるため、コールバックがどのタスク上で動作するかにかかわらず、プロファイル状態は一貫したままです。

.. _arch-audio-services:

GATT サービス
-------------

Bluetooth LE Audio は、固定の GATT サービス集合を通じて、その能力と状態を公開します。これらはプロファイルの *サーバー* 側 -- ピアが読み取り、書き込み、購読する属性テーブル -- であり、:ref:`サービスとコントローラ <arch-audio-svc-ctrl>` で確立したように、ESP-BLE-AUDIO のオープンな部分です。``host/adapter/bluedroid/profiles`` と ``host/adapter/nimble/profiles`` 配下に、サービスごとに 1 つのソースファイルがあります。各サービスの背後の状態と、その制御点のコマンド処理はプリビルトライブラリにあります。この節はサービスとそのアダプタを扱い、そのロジックは扱いません。

.. _arch-audio-adapter:

サービスアダプタのパターン
~~~~~~~~~~~~~~~~~~~~~~~~~~

すべてのサービスは同じ方法で実現されます。プリビルトライブラリは、サービスの属性テーブルの正規でホスト非依存の定義 （``bt_gatt_service`` ）を所有します。オープンなアダプタはそのテーブルをアクティブなホストの GATT サーバーへ登録し、その後ホストが割り当てたハンドルをライブラリの定義へ照合し直すため、ライブラリは notify または indicate するときに自身の属性をアドレス指定できます。2 つのホストは、登録の方法が異なります。

- **NimBLE** アダプタは、サービスを NimBLE のネイティブ形式 （``ble_gatt_svc_def`` ）でもう一度宣言し、``ble_gatts_add_svcs`` で登録し、そのキャラクタリスティックがライブラリの定義と一致することを確認し、``*_attr_handle_set`` の手順で割り当てられたハンドルを戻して写します。登録は同期的で単一段階です。
- **Bluedroid** アダプタは、ライブラリの ``bt_gatt_service`` を、BTA GATTS を駆動する共有の ``bt_le_bluedroid_svc_init`` ヘルパーへ渡します。BTA はサービスを 2 つの非同期段階で登録するため、すべての Bluedroid サービスアダプタは対応する ``*_init`` と ``*_start`` の対を公開し、GATT サーバー層のサーバーセマフォで完了を協調します。

サービスが登録されると、その属性へのピアアクセスは、:ref:`コールバックの実行コンテキスト <arch-callback-context>` のホストごとの属性アクセス経路に従います。NimBLE ホストタスク上で同期的に完了するか、Bluedroid では ISO タスクへポストされます。

.. _arch-audio-deferred-add:

**サービスが追加されるとき （遅延登録）**

**機構。** サービスはすべてが ``esp_ble_audio_common_init`` の間に GATT テーブルへ追加されるわけではありません。ビルドは既定で ``BLE_AUDIO_SVC_DEFERRED_ADD`` を定義し、アプリケーションが対応する役割を ``esp_ble_audio_<profile>_register`` 呼び出しで登録するまで -- プリビルトライブラリはその呼び出しをサービスの ``bt_le_<service>_init`` 登録へ変換します -- サービスを保留し、初期化中には追加しません。

**理由。** ファームウェアイメージには通常、1 つのアプリケーションが使うより多くの Bluetooth LE Audio 能力がコンパイルされています。サービスの Kconfig 役割オプションを有効にするとそのコードがビルドされますが、アプリケーションはその役割を取らないことがあります。コンパイルされたすべてのサービスが初期化時に追加されると、接続するピアは、背後にまだ状態がないサービスの属性を発見し、アクセスできてしまいます -- アプリケーションがそれを登録していないため、プリビルトライブラリは意味のある応答ができません。

**アプリケーションへの影響。** 追加を遅らせると、使われていないがコンパイルされている能力は、アプリケーションがそれを選択するまで GATT テーブルの外に保たれるため、ピアは完全に裏付けられたサービスだけを発見します。

サービスリファレンス
~~~~~~~~~~~~~~~~~~~~

.. list-table:: Bluetooth LE Audio の GATT サービス
   :header-rows: 1
   :widths: 10 24 38 11 17

   * - サービス
     - 正式名称
     - 主要なキャラクタリスティック
     - アダプタ
     - プロファイル
   * - PACS
     - Published Audio Capabilities Service
     - Sink と Source の PAC レコード、オーディオ位置、利用可能および対応するオーディオコンテキスト。
     - ``pacs.c``
     - BAP
   * - ASCS
     - Audio Stream Control Service
     - Sink と Source の Audio Stream Endpoint (ASE) と、ASE 制御点。
     - ``ascs.c``
     - BAP
   * - BASS
     - Broadcast Audio Scan Service
     - Broadcast Receive State と、ブロードキャストオーディオスキャン制御点。
     - ``bass.c``
     - BAP
   * - MCS
     - Media Control Service
     - メディアプレーヤー名とトラック情報、メディア制御点と関連する状態。
     - ``mcs.c``
     - MCP
   * - TBS
     - Telephone Bearer Service
     - ベアラ情報、通話状態、通話制御点。
     - ``tbs.c``
     - CCP
   * - CSIS
     - Coordinated Set Identification Service
     - Set Identity Resolving Key (SIRK)、セットサイズ、セットメンバーのロックと順位。
     - ``csis.c``
     - CSIP
   * - MICS
     - Microphone Control Service
     - マイクのミュート。AICS を含みます。
     - ``mics.c``
     - MICP
   * - VCS
     - Volume Control Service
     - 音量状態、音量制御点、音量フラグ。VOCS と AICS を含みます。
     - ``vcs.c``
     - VCP
   * - CAS
     - Common Audio Service
     - Common Audio デバイスを識別します。CSIS を含めることがあります。
     - ``cas.c``
     - CAP
   * - TMAS
     - Telephony and Media Audio Service
     - デバイスの TMAP 役割。
     - ``tmas.c``
     - TMAP
   * - HAS
     - Hearing Access Service
     - 補聴器の機能、プリセット制御点、アクティブなプリセットインデックス。
     - ``has.c``
     - HAP

各サービスは、そのプロファイルの ``esp_ble_audio_*_api.h`` ヘッダーを通じてアプリケーションが構成します （たとえば VCS は ``esp_ble_audio_vcp_api.h`` 、PACS は ``esp_ble_audio_pacs_api.h`` ）。それらの API は、続くクライアントとコントローラのリファレンスの一部です。

インクルードサービスと制御点
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

いくつかのサービスは単独ではなく、別のサービスに *インクルード* されます。

- **CAS** は、デバイスが協調セットのメンバーであるとき **CSIS** をインクルードするため、ピアは Common Audio デバイスを通じてセットメンバーシップを発見します。
- **VCS** は、0 個以上の **VOCS** (Volume Offset Control Service) と **AICS** (Audio Input Control Service) のインスタンスをインクルードします -- 独立してオフセットされる出力ごとに 1 つの VOCS、オーディオ入力ごとに 1 つの AICS です。
- **MICS** は、0 個以上の **AICS** インスタンスをインクルードします。オーディオ入力ごとに 1 つです。

したがって AICS と VOCS には公開 API ヘッダー （``esp_ble_audio_aics_api.h`` と ``esp_ble_audio_vocs_api.h`` ）がありますが、単独のアダプタファイルはありません。インクルードするサービスが、自身の属性テーブルの一部としてそれらを登録します。

いくつかのサービス -- ASCS、BASS、MCS、TBS、CSIS、VCS、HAS -- は *制御点* を公開します。コマンドを運ぶ書き込み可能なキャラクタリスティックであり、影響を受けた状態キャラクタリスティックを notify することで応答します。コマンド処理はプリビルトライブラリにあります。アダプタは、:ref:`コールバックの実行コンテキスト <arch-callback-context>` で説明したタスク上で、書き込みを内側へ、結果の通知を外側へ運ぶだけです。

.. _arch-audio-profiles:

クライアントとコントローラ
--------------------------

プロファイルと、そのクライアントおよびコントローラの役割は、プリビルトライブラリに出荷される ESP-BLE-AUDIO の部分です。この節は、このドキュメントが扱えるレベルでそれらを説明します。役割、アプリケーションがそれらを駆動する公開 API、およびコールバックが動作するタスクです。内部の状態機械は対象外です。

*クライアント* または *コントローラ* の役割は、接続を通じてリモートデバイスに作用します -- たとえば音量コントローラがレンダラの音量を変える -- 一方、*レンダラ* 、*デバイス* 、*メンバー* 、または *サーバー* の役割はローカルに応答し、前節の GATT サービスの 1 つによって裏付けられます。単一のアプリケーションは、同時に複数の役割を持てます。

プロファイルの関係
~~~~~~~~~~~~~~~~~~

Bluetooth LE Audio のプロファイルは、互いの上に構築されます。**Basic Audio Profile (BAP)** が基盤です。ユニキャスト （Connected Isochronous Stream 上） とブロードキャスト （Broadcast Isochronous Stream 上） の両方で、オーディオストリームを確立して運びます。**制御プロファイル** -- 音量、マイク、協調セット、メディア、通話の制御 -- は機能を管理し、それぞれ GATT サービスによって裏付けられます。**Common Audio Profile (CAP)** は他を協調させ、操作がセットのすべてのメンバーにわたって一貫して適用されるようにします。**最上位プロファイル** -- Telephony and Media Audio (TMAP)、Gaming Audio (GMAP)、Public Broadcast (PBP)、Hearing Access (HAP) -- は、下の層の定義された組み合わせです。

.. mermaid::

   flowchart TB
       TOP["Top-level profiles — TMAP, GMAP, PBP, HAP"]
       CAP["CAP — coordinated control across a set"]
       CTRL["Control profiles — VCP, MICP, CSIP, MCP, CCP"]
       BAP["BAP — unicast (CIS) and broadcast (BIS) streams"]
       SVC["Bluetooth LE Audio GATT services"]
       ISO["ESP-BLE-ISO transport"]
       TOP --> CAP
       CAP --> BAP
       CAP --> CTRL
       TOP --> CTRL
       CTRL --> SVC
       BAP --> ISO

プロファイルリファレンス
~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table:: Bluetooth LE Audio のプロファイル
   :header-rows: 1
   :widths: 10 27 45 18

   * - プロファイル
     - 正式名称
     - 役割
     - API ヘッダー
   * - BAP
     - Basic Audio Profile
     - Unicast client と server、broadcast source と sink、broadcast assistant、scan delegator。
     - ``bap_api.h``
   * - CAP
     - Common Audio Profile
     - Initiator、commander、および協調セットにわたる handover。
     - ``cap_api.h``
   * - VCP
     - Volume Control Profile
     - Volume controller （client） と volume renderer （server）。
     - ``vcp_api.h``
   * - MICP
     - Microphone Control Profile
     - Microphone controller （client） と microphone device （server）。
     - ``micp_api.h``
   * - CSIP
     - Coordinated Set Identification Profile
     - Set coordinator （client） と set member （server）。
     - ``csip_api.h``
   * - MCP
     - Media Control Profile
     - Media Control Client （client） と media proxy （server）。
     - ``mcc_api.h`` 、``media_proxy_api.h``
   * - CCP
     - Call Control Profile
     - Call Control Client （サーバー側は Telephone Bearer Service）。
     - ``ccp_api.h``
   * - TMAP
     - Telephony and Media Audio Profile
     - CAP、BAP、制御プロファイルを組み合わせた役割構成。
     - ``tmap_api.h``
   * - GMAP
     - Gaming Audio Profile
     - 低遅延のゲームオーディオ向けの役割構成。
     - ``gmap_api.h``
   * - PBP
     - Public Broadcast Profile
     - BAP ブロードキャスト上の公開ブロードキャストアナウンスのヘルパー。
     - ``pbp_api.h``

API の形と役割
~~~~~~~~~~~~~~

各プロファイルは、``esp_ble_audio_<profile>_api.h`` ヘッダーに小さく一様な API を公開します。アプリケーションは取る役割のコールバック構造体を登録し、操作を開始する関数 -- ピアの発見、ストリームの構成、音量の設定、通話の発信 -- を呼び出します。結果と状態の変化は、その後そのコールバックを通じて非同期に届きます。動作するタスクは :ref:`コールバックの実行コンテキスト <arch-callback-context>` で説明したものです -- ほとんどの場合は ISO タスク、GATT の読み取りと書き込みの完了およびローカルサービスへの受信書き込みでは NimBLE ホストタスクです。

登録とディスパッチがプロファイル間で一様であるため、アプリケーションへ役割を追加する形は常に同じです。役割の Kconfig オプションを有効にし、そのコールバック構造体を登録し、その関数を通じて駆動します。役割オプションは、下の初期化の流れが示すように、どの GATT サービスがコンパイルされるかも決めます。

オブジェクト転送 （ドラフト）
-----------------------------

.. warning::

   Object Transfer は **初期ドラフトであり、まだ公式には対応していません** 。ドラフトの L2CAP チャネル （:ref:`L2CAP <arch-l2cap>` ）の上に構築されるため、NimBLE 上でのみ動作し、**Bluedroid では動作しません** 。API と動作は暫定であり、変わることがあります。本番では依存しないでください。

Object Transfer Service (OTS) は、通常の GATT 読み取りが運べるより大きなバルクオブジェクトを、:ref:`L2CAP <arch-l2cap>` のクレジットベース L2CAP チャネル上で移動します。Bluetooth LE Audio では Media Control が使います。メディアプレーヤーは、現在のトラックの分割やグループ構造などのオブジェクトを公開し、クライアントはメディア API （``esp_ble_audio_mcs_get_ots`` と Media Control Client） を通じて到達する OTS でそれらを転送します。

プロファイルとは異なり、OTS はオープンソースで、``host/services/ots`` 配下にあります。その部分は次のとおりです。

- **サーバー** （``ots.c`` ）と **クライアント** （``ots_client.c`` ）。
- **Object Action Control Point** （``ots_oacp.c`` ）。読み取り、書き込み、作成などのオブジェクト操作を運びます。
- **Object List Control Point** （``ots_olcp.c`` ）。オブジェクトのリストをナビゲートします。
- **オブジェクトマネージャ** （``ots_obj_manager.c`` ）と **ディレクトリ一覧** オブジェクト （``ots_dir_list.c`` ）。
- クレジットベースのチャネル上でオブジェクトデータを運ぶ **L2CAP トランスポート** （``ots_l2cap.c`` ）。

.. _arch-init-flow:

初期化の流れ
------------

ESP-IDF の Bluetooth LE Audio アプリケーションは、トランスポートを写す 2 つの呼び出しでスタックを起動します。``esp_ble_audio_common_init`` のあと ``esp_ble_audio_common_start`` です。

``esp_ble_audio_common_init`` は ``init.c`` の ``bt_le_audio_init`` を実行します。これはまずプリビルトライブラリとの境界を確立します -- 共有構造体の ABI が一致することを確認し、アクティブな Kconfig 値をライブラリへ押し込みます -- その後ホスト固有の ``bt_le_{host}_audio_init`` を呼び出します。ホストの初期化子は標準の GAP と GATT のサービスを起動し、その後有効な各 Bluetooth LE Audio サービスをそのアダプタを通じて固定の順序で登録します。PACS、ASCS、BASS、TMAS、GTBS、HAS、CSIS、CAS、その後メディア、音量、マイクのサービスです。各サービスは、その Kconfig 役割オプションが設定されているときにだけコンパイルされるため、ビルドにはその役割が必要とするサービスがちょうど含まれます。その固定順序は、サービスが登録される順序です。それらのほとんどが実際に GATT テーブルへ入る *タイミング* は別の問題です -- 既定では、追加はここでの初期化時ではなく、アプリケーションの役割ごとの ``esp_ble_audio_<profile>_register`` 呼び出しまで遅延されます （:ref:`遅延登録 <arch-audio-deferred-add>` を参照）。

``esp_ble_audio_common_start`` は ``bt_le_audio_start`` を実行し、ホスト固有の start へディスパッチします。これはまず ``start_info`` から協調セットのサービス （CSIS と CAS） を登録し、その後 GATT サーバーをコミットします。Bluedroid では、コミットは初期化中に登録した BTA サービスを実際に開始する第 2 段階です -- :ref:`サービスアダプタのパターン <arch-audio-adapter>` の ``*_init`` と ``*_start`` の対です。NimBLE では ``ble_gatts_start`` を呼び出し、その後割り当てられた属性ハンドルをライブラリへ照合し直します。

.. mermaid::

   %%{init: {'sequence': {'noteAlign': 'left'}}}%%
   sequenceDiagram
       participant APP as Application
       participant CMN as ESP-BLE-AUDIO (init.c)
       participant LIB as Prebuilt library
       participant AD as Host adapter
       APP->>CMN: esp_ble_audio_common_init (gap_cb, gatt_cb)
       CMN->>LIB: check ABI, push configuration
       CMN->>AD: bt_le_{host}_audio_init
       Note over AD: bring up GAP/GATT, then register<br/>enabled services in fixed order
       APP->>CMN: esp_ble_audio_common_start
       CMN->>AD: bt_le_{host}_audio_start
       Note over AD: register CSIS/CAS from start_info, then commit the GATT server<br/>Bluedroid: phase-2 start of the registered BTA services<br/>NimBLE: ble_gatts_start, then reconcile attr handles

.. _arch-audio-mtu:

ATT MTU
~~~~~~~

Bluetooth LE Audio は、その制御 PDU を運べる十分な大きさの ATT MTU に依存します。

**仕様の下限。** Basic Audio Profile (BAP) が要求する最小 ATT MTU はわずか 64 オクテットです （公開の ``ESP_BLE_AUDIO_ATT_MTU_MIN`` ）。

**なぜ 128 か。** 64 オクテットでは 4 つの ASE を同時に操作するのに足りないため、ESP-IDF は既定を 128 オクテット （``BLE_AUDIO_ATT_MTU_MIN`` ）へ上げ、Bluetooth LE Audio が依拠する ASCS と PACS の制御 PDU のための余裕を残します。両方のホストは、初期化中 （``bt_le_{host}_audio_init`` ）にデバイスの希望 ATT MTU をこの値に設定します。Bluedroid では ``BTA_GATT_SetLocalMTU`` 、NimBLE では ``ble_att_set_preferred_mtu`` を通じてです。

**交渉の規則。** これは、デバイスがクライアントとして提示し、サーバーとして受け入れる値であるため、最終的に有効になる MTU は、2 つのピアの希望値のうち小さい方です。

交換自体は、:ref:`MTU 交換 <arch-iso-mtu>` で説明した GATT 手順です。クライアントが要求を送り、サーバーが応答し、1 回の交渉が接続全体を支配します。一般的な Bluetooth LE Audio のトポロジ -- 電話が central、ESP デバイスが peripheral -- では、GATT 役割は GAP 役割とは独立であるため、各デバイスは GATT クライアントと GATT サーバーの **両方** を動かします。それでも、単一の MTU 交換が接続全体をカバーします。電話のクライアントがそれを開始し、ESP のサーバーが応答し、その後 1 つの交渉値が両者間のすべての ATT トラフィックを支配します -- ある瞬間にどちら側がクライアントまたはサーバーとして動作しているかにかかわらずです。

.. mermaid::

   sequenceDiagram
       box transparent Phone (GAP central)
       participant PS as GATT server
       participant PC as GATT client
       end
       box transparent ESP (GAP peripheral)
       participant ES as GATT server
       participant EC as GATT client
       end
       PC->>ES: ATT Exchange MTU Request
       ES-->>PC: ATT Exchange MTU Response
       Note over ES: server responds, never initiates
       Note over PS,EC: the one negotiated MTU (min of both sides)<br/>governs all ATT traffic, both directions
       PC->>ES: service discovery
       PC->>ES: subscribe (CCCD), then PACS / ASCS reads, writes
       EC->>PS: service discovery (peripheral as client, reuses the same MTU)

残りの 2 つの役割 -- 電話の GATT サーバーと ESP の GATT クライアント -- は同じ接続上に存在します。ESP のクライアントは電話のサーバーに対して独自のサービス発見を実行できますが、どちらの役割も 2 回目の MTU 交換は実行しません。どちらも、電話のクライアントがすでに交渉した値を再利用します。ESP の peripheral は応答するだけで MTU 交換を開始しないため、その 1 回の交渉は peripheral のホストスタックではなく central によってペースが決まります。

エンドツーエンドの流れ
----------------------

下の 4 つの流れは、2 つのユニキャスト役割と 2 つのブロードキャスト役割について、層を結びつけます。意図的に高レベルであり -- 各矢印は複数の交換を表すことがあります -- 各手順をどのコンポーネントが所有するかを示します。

ユニキャスト Initiator
~~~~~~~~~~~~~~~~~~~~~~

ユニキャスト initiator は acceptor に接続し、そのオーディオストリームエンドポイントを構成し、Connected Isochronous Stream を確立し、オーディオの送信を開始します。

.. mermaid::

   sequenceDiagram
       participant APP as Application (initiator)
       participant AUD as ESP-BLE-AUDIO
       participant ISO as ESP-BLE-ISO
       participant CTRL as Controller
       APP->>ISO: scan and connect (GAP)
       APP->>ISO: start GATT discovery
       AUD->>ISO: discover PACS and ASCS, subscribe to ASEs
       AUD->>ISO: configure ASEs (write the ASE control point)
       AUD->>ISO: create CIG and connect CIS
       ISO->>CTRL: LE Set CIG Parameters, Create CIS
       CTRL->>ISO: CIS Established event
       AUD->>ISO: set up the ISO data path (input)
       APP->>CTRL: send ISO SDUs
       CTRL->>ISO: ISO transmit complete
       Note over APP,CTRL: subsequent SDUs repeat the send / transmit-complete cycle

ストリームの設定 -- PACS と ASCS の発見、ASE の構成、CIG の作成、CIS の接続、データパスの設定 -- は、アプリケーションが直接ではなく、ESP-BLE-ISO の GATT と ISO の層の上で ESP-BLE-AUDIO のプロファイルライブラリが駆動します。アプリケーションは ``esp_ble_audio_*`` API を通じて高レベルの流れ -- 接続、発見の開始、ストリームの開始、オーディオの送信 -- だけを駆動し、ESP-BLE-AUDIO がその代わりに基盤となる ESP-BLE-ISO の操作を実行します。

ユニキャスト Acceptor
~~~~~~~~~~~~~~~~~~~~~

ユニキャスト acceptor は広告し、initiator からの接続を受け入れ、オーディオを受信する前に initiator がそのオーディオストリームエンドポイントを構成できるようにします。

.. mermaid::

   sequenceDiagram
       participant APP as Application (acceptor)
       participant AUD as ESP-BLE-AUDIO
       participant ISO as ESP-BLE-ISO
       participant CTRL as Controller
       APP->>ISO: advertise (GAP, audio announcement)
       CTRL->>ISO: ACL connection established (peripheral)
       CTRL->>ISO: remote initiator writes the ASE control point
       ISO->>AUD: ASCS server applies config / QoS / enable
       AUD->>APP: config / QoS / enable callbacks
       APP->>AUD: response (accept / reject + QoS preferences)
       AUD->>ISO: notify ASE state and control-point result
       ISO->>CTRL: send to the remote initiator
       CTRL->>ISO: CIS Established event
       AUD->>ISO: set up the ISO data path (output)
       CTRL->>ISO: ISO SDUs
       ISO->>APP: recv callback on the ISO task
       Note over APP,CTRL: subsequent ISO SDUs repeat the receive / recv-callback cycle

initiator とは異なり、acceptor は受動的です。リモートの initiator が ASE 制御点を書き込むことで ASCS 状態機械を駆動し、acceptor の ESP-BLE-AUDIO ASCS サーバーは各手順 -- config、QoS、enable -- をコールバックとしてアプリケーションへ表面化します。各コールバックはアプリケーションの応答 -- 受け入れまたは拒否、およびコーデック構成時の QoS の希望 -- を返し、ASCS サーバーはそれを更新された ASE 状態と制御点の結果として initiator へ notify します。Connected Isochronous Stream は initiator が確立します （acceptor は peripheral です）。ESP-BLE-AUDIO は ISO データパスを設定し、受信した SDU を ISO タスク上の recv コールバックを通じてアプリケーションへ届けます。initiator と同様に、アプリケーションは ESP-BLE-ISO の ISO API を直接呼び出しません。

ブロードキャスト Source
~~~~~~~~~~~~~~~~~~~~~~~

ブロードキャスト source はオーディオを構成し、BASE を運ぶ周期アドバタイジングのトレインを開始し、接続なしで Broadcast Isochronous Group へオーディオを送信します。

.. mermaid::

   sequenceDiagram
       participant APP as Application (broadcast source)
       participant AUD as ESP-BLE-AUDIO
       participant ISO as ESP-BLE-ISO
       participant CTRL as Controller
       APP->>AUD: create broadcast source (codec, QoS, BASE)
       APP->>ISO: start extended and periodic advertising (GAP, carries the BASE)
       APP->>AUD: start the broadcast source
       AUD->>ISO: create BIG
       ISO->>CTRL: LE Create BIG
       CTRL->>ISO: BIG Complete event
       AUD->>ISO: set up the ISO data path (input)
       AUD->>APP: stream started callback
       APP->>CTRL: send ISO SDUs
       CTRL->>ISO: ISO transmit complete
       Note over APP,CTRL: subsequent SDUs repeat the send / transmit-complete cycle

アプリケーションは ``esp_ble_audio_*`` API を通じて高レベルの流れ -- ブロードキャスト source の作成、アドバタイジングの開始、source の開始、オーディオの送信 -- を駆動し、ESP-BLE-AUDIO は BASE を構築し、ESP-BLE-ISO の ISO サブシステムの上で BIG を作成し、データパスを設定します。ユニキャスト initiator と同様に、基盤となる ESP-BLE-ISO の操作はアプリケーションではなく ESP-BLE-AUDIO が実行します。ブロードキャスト source には接続も GATT もありません。広告して送信するだけです。

ブロードキャスト Sink
~~~~~~~~~~~~~~~~~~~~~

ブロードキャスト sink は、ブロードキャスタの周期トレインに同期し、その Broadcast Isochronous Group に参加し、オーディオを受信します。

.. mermaid::

   sequenceDiagram
       participant APP as Application (broadcast sink)
       participant AUD as ESP-BLE-AUDIO
       participant ISO as ESP-BLE-ISO
       participant CTRL as Controller
       APP->>ISO: scan and synchronize to periodic advertising
       CTRL->>ISO: BIGInfo report
       AUD->>ISO: BIG sync (with broadcast code if encrypted)
       ISO->>CTRL: LE BIG Create Sync
       CTRL->>ISO: BIG Sync Established event
       AUD->>ISO: set up the ISO data path (output)
       CTRL->>ISO: ISO SDUs
       ISO->>APP: recv callback on the ISO task
       Note over APP,CTRL: subsequent ISO SDUs repeat the receive / recv-callback cycle

アプリケーションは高レベル -- 周期アドバタイジングの同期 （GAP 経由） とブロードキャスト sink の開始 -- を駆動し、ESP-BLE-AUDIO のブロードキャスト sink プロファイルが BIG 同期とデータパスを実行します。どちらも ESP-BLE-ISO に依拠します。PA 同期と BIGInfo レポートにはそのスキャン層、BIG 同期とデータパスにはその ISO サブシステムです。グループが暗号化されておりブロードキャストコードが誤っている場合、コントローラはそれでも同期しますが、ストリームはその直後にメッセージ完全性チェックに失敗するため、アプリケーションは同期後の早い失敗を、コードが誤っている可能性が高いものとして扱うべきです。

.. _arch-audio-api:

公開 API
--------

アプリケーションは、``esp_ble_audio_*`` API を通じて ESP-IDF の Bluetooth LE Audio 実装を駆動します。表面は 2 つあります。起動と横断的なエントリポイントのための 1 つの共通ヘッダー ``api/include/esp_ble_audio_common_api.h`` と、役割固有の操作のためのプロファイルおよびサービスごとの 1 つの ``<profile>_api.h`` ヘッダーです -- API の大部分であり、:ref:`クライアントとコントローラ <arch-audio-profiles>` にカタログされています。

形と規約
~~~~~~~~

共通 API は、ESP-BLE-ISO の :ref:`トランスポート <arch-iso-transport>` とプリビルトのプロファイルライブラリの上にあり、トランスポートの公開 API と同じ規約に従います。

- **2 回の呼び出しによる起動。** ``esp_ble_audio_common_init`` は ``esp_ble_audio_init_info_t`` を取ります -- GAP コールバックと GATT コールバックであり、:ref:`アプリケーションイベントインターフェース <arch-app-event>` の単一のアプリケーションシンクです。``esp_ble_audio_common_start`` は、開始する協調セット (CSIS) サービスインスタンスを運ぶ ``esp_ble_audio_start_info_t`` を取ります。2 つの呼び出しが内部で行うことは、:ref:`初期化の流れ <arch-init-flow>` の主題です。プリビルトライブラリとのハンドシェイク -- 共有構造体の ABI (Application Binary Interface) チェックと Kconfig 構成の押し込み -- のあと、サービスごとの登録が続きます。
- **不透明で、トランスポートにエイリアスされた型。** アプリケーションが扱うイベント型 -- ``esp_ble_audio_gap_app_event_t`` と ``esp_ble_audio_gatt_app_event_t`` -- は、トランスポートの ``bt_le_gap_app_event`` / ``bt_le_gatt_app_event`` の typedef であり、``ESP_BLE_AUDIO_GAP_EVENT_*`` / ``ESP_BLE_AUDIO_GATT_EVENT_*`` のコードはトランスポートのものをエイリアスするため、オーディオ層と ISO 層は 1 つのイベントモデルを提示します。
- **エラーコード。** すべての関数は ``esp_err_t`` を返します。
- **役割ごとの登録。** プロファイルの役割は、:ref:`クライアントとコントローラ <arch-audio-profiles>` の一様な形に従います。役割の Kconfig オプションを有効にし、役割の ``<profile>_api.h`` を通じてそのコールバック構造体を登録し、そのヘッダーの関数を通じて駆動します。役割を登録することが、その GATT サービスをテーブルへ追加することでもあります （:ref:`遅延登録 <arch-audio-deferred-add>` を参照）。

機能グループ
~~~~~~~~~~~~

.. list-table:: 目的別の ESP-BLE-AUDIO 公開 API
   :header-rows: 1
   :widths: 24 42 34

   * - グループ
     - 代表的な関数
     - 目的
   * - 初期化
     - ``esp_ble_audio_common_init``
     - GAP と GATT のコールバックを登録し、プリビルトライブラリ、GAP、GATT を起動します。
   * - 開始
     - ``esp_ble_audio_common_start``
     - ``start_info`` から協調セットのサービス （CSIS、CAS） を登録し、GATT サーバーを開始します （Bluedroid では第 2 の BTA 段階）。
   * - GATT 発見
     - ``esp_ble_audio_gattc_disc_start``
     - 接続上でピアのサービスの GATT 発見を開始します。
   * - イベント転送
     - ``esp_ble_audio_gap_app_post_event``,\ |br|\ ``esp_ble_audio_gatt_app_post_event``
     - ホストの GAP と GATT のイベントをエンジンへ転送します （NimBLE のみ -- 下記を参照）。
   * - LTV ヘルパー
     - ``esp_ble_audio_data_parse``,\ |br|\ ``esp_ble_audio_data_get_val``
     - Bluetooth LE Audio が全体で使う length-type-value のメタデータを解析します。
   * - プロファイルごとの役割
     - ``<profile>_api.h`` の register 関数と操作関数
     - プロファイルの役割を取り、駆動します -- API の大部分です （:ref:`クライアントとコントローラ <arch-audio-profiles>` を参照）。

ホストごとの統合の違い
~~~~~~~~~~~~~~~~~~~~~~

ESP-BLE-ISO と同様に、ホストによって異なるエントリポイントはイベント転送関数だけであり、同じ理由で存在します -- アプリケーションが駆動する接続の GAP と GATT のイベントをエンジンが見られるようにするためです。

- ``esp_ble_audio_gap_app_post_event`` と ``esp_ble_audio_gatt_app_post_event`` は **NimBLE 上でのみ必要** です。ホストはアプリケーションが登録したコールバックへ GAP と GATT のイベントを届け、アプリケーションはこれらで内側へ転送します。Bluedroid では、アダプタが独自の BTA/BTM コールバックをインストールしてイベントを直接捕捉するため、転送は不要です -- ``esp_ble_audio_gatt_app_post_event`` は Bluedroid ビルドからは隠されているため、そこで呼び出すとコンパイル時エラーになります。
