:orphan:

Bluetooth LE Audio 規格
=======================

:link_to_translation:`en:[English]`

このドキュメントは、Bluetooth LE Audio の仕様を紹介します。プロファイル、サービス、それらが定義する役割、およびそれらの間の依存関係です。:doc:`ESP-BLE-AUDIO API リファレンス <../../api-reference/bluetooth/esp-ble-audio>` を扱う前に、アプリケーションに適したプロファイルの組み合わせを選ぶための概念的な参考資料として使えます。

.. note::

   このドキュメントは、Bluetooth LE Audio の **仕様** を扱います。プロファイル、サービス、役割、依存関係です。**ESP-IDF の実装** のアーキテクチャ （ESP-BLE-ISO と ESP-BLE-AUDIO のコンポーネント、タスクとロックのモデル、ホストごとのアダプタ） については、:doc:`ESP-IDF の Bluetooth LE Audio アーキテクチャ <ble-audio-architecture-overview>` を参照してください。


概要
----

Bluetooth LE Audio は、Bluetooth Core Specification 5.2 で導入されました。標準への次の主要な追加により、Bluetooth LE 上で高品質かつ低消費電力のオーディオを実現します。

- **LE アイソクロナスチャネル (ISO)** — 時刻同期した低遅延のデータストリーム向けの、コントローラ層の新しいトランスポートです。接続型 (CIS) と非接続型 (BIS) の両方のモードに対応します。
- **LC3 コーデック** — Low Complexity Communication Codec です。SBC と比べて、より低いビットレートでより良い音質を提供します。
- **Generic Audio Framework (GAF)** — オーディオストリームの設定、音量制御、メディア制御、通話制御、デバイスの協調を標準化する、階層化されたプロファイルとサービスの集合です。

Bluetooth LE Audio は、次の 2 つの基本的なオーディオのシナリオに対応します。

- **ユニキャストオーディオ** — Connected Isochronous Stream (CIS) を使い、接続した 2 台のデバイス間で双方向または一方向のオーディオを伝送します。典型的な用途: TWS イヤホン、補聴器、ヘッドセット、電話。
- **ブロードキャストオーディオ (Auracast™)** — Broadcast Isochronous Stream (BIS) を使い、1 台のブロードキャスタから任意の数の受信機へ一方向のオーディオを伝送します。典型的な用途: 公共施設のオーディオ、アクセシビリティ向けの補助聴取、グループでのテレビ視聴。


仕様の概要
----------

Bluetooth LE Audio の仕様は、次の 3 層に整理されています。

1. **トランスポート** — 基盤となる Bluetooth LE のトランスポートです。LE アイソクロナスチャネル (CIS/BIS) がオーディオデータを運び、ACL 接続が GATT/ATT のプロファイル制御を運び、周期アドバタイジングがブロードキャストのアナウンスを運びます。LE Audio で新たに加わったのは、アイソクロナスチャネルだけです （詳細は後述）。
2. **Generic Audio Framework (GAF)** — 中核となる仕様群です。ストリーム制御、コンテンツ制御、レンダリング/キャプチャ制御、遷移/協調制御の 4 つの機能層に整理されています。
3. **用途別プロファイル** — 対象の用途向けに特定の GAF コンポーネントを選択して構成する、より上位のプロファイル （HAP、TMAP、GMAP、PBP） です。

.. figure:: ../../../_static/ble/ble-audio-gaf-en.png
   :align: center
   :width: 90%
   :alt: Bluetooth LE Audio specification stack

   Bluetooth LE Audio のスタック: 用途別プロファイルは Generic Audio Framework (GAF) の上に構築されます。プロファイル制御は ACL 接続上の GATT/ATT を通り、オーディオデータは LE アイソクロナスチャネル (CIS/BIS) を通り、ブロードキャストのアナウンスは周期アドバタイジングを通ります。

各 GAF 層は、その下の層だけに依存します。用途別プロファイルは GAF 層の部分集合を選び、その上に役割固有の制約を加えます。以下の節で、各コンポーネントを詳しく説明します。


LE アイソクロナスチャネル
-------------------------

LE アイソクロナスチャネルは、Bluetooth Core Specification で定義された Bluetooth コントローラの機能です。Bluetooth LE Audio が依拠する、時刻同期した低遅延のデータトランスポートを提供します。

.. list-table::
    :header-rows: 1
    :widths: 15 15 70

    * - 種類
      - 略称
      - 説明
    * - Connected Isochronous Stream
      - CIS
      - 2 台のデバイス間の双方向アイソクロナスリンクです。事前の ACL 接続が必要です。複数の CIS インスタンスを Connected Isochronous Group (CIG) にまとめて、同期再生できます （例: 左右のイヤホン）。
    * - Broadcast Isochronous Stream
      - BIS
      - Broadcaster から任意の数の Synchronized Receiver への一方向アイソクロナスストリームです。事前の接続は不要です。複数の BIS インスタンスは Broadcast Isochronous Group (BIG) に属します。

ESP-IDF は、:doc:`ESP-BLE-ISO API <../../api-reference/bluetooth/esp-ble-iso>` を通じて CIS と BIS への直接アクセスを提供します。Bluetooth LE Audio のプロファイル （BAP 以上） を使う場合、ISO 層はプロファイルスタックが自動的に管理します。


Generic Audio Framework
-----------------------

Generic Audio Framework (GAF) は、Bluetooth LE Audio の中核です。4 つの機能層を定義しており、以下では下から順に説明します。


ストリーム制御層
^^^^^^^^^^^^^^^^

ストリーム制御層は、オーディオ能力の発見、オーディオストリームの設定 （コーデック構成と QoS）、および CIS と BIS の接続のライフサイクル管理を担当します。

**Basic Audio Profile (BAP)**

BAP は、すべての Bluetooth LE Audio ストリーミングの基盤となるプロファイルです。次の役割を定義します。

- **Unicast Client** — リモートの Unicast Server 上の ASE を発見し、コーデック構成、QoS 交渉、ストリーム制御 （enable、connect、start、disable、release） を開始します。
- **Unicast Server** — ASCS を通じてオーディオエンドポイント (ASE) を公開し、クライアントが開始したストリーム制御手順に応答します。
- **Broadcast Source** — BIG を作成し、BIS ストリームを構成し、オーディオデータを送信します。
- **Broadcast Sink** — Broadcast Source をスキャンして同期し、BIS のオーディオデータを受信します。
- **Broadcast Assistant** — 低消費電力の Scan Delegator に代わって Broadcast Source をスキャンし、結果を Delegator 上の BASS へ書き込みます。
- **Scan Delegator** — BASS を公開し、BIS のスキャンを Broadcast Assistant に委任します。

BAP は、次の 3 つの GATT サービスに依存します。

.. list-table::
    :header-rows: 1
    :widths: 35 65

    * - サービス
      - 役割
    * - Published Audio Capabilities Service (PACS)
      - デバイスが対応するコーデック、コーデック構成、利用可能なオーディオコンテキストを公開します。Unicast Server と Broadcast Sink の両方に存在します。
    * - Audio Stream Control Service (ASCS)
      - 1 つ以上の Audio Stream Endpoint (ASE) を公開します。各 ASE は、シンクまたはソースのデータパスを表します。Unicast Server にのみ存在します。
    * - Broadcast Audio Scan Service (BASS)
      - Scan Delegator が受信状態を公開するために使います。Broadcast Assistant が Broadcast Source の情報を書き込みます。Scan Delegator にのみ存在します。


コンテンツ制御層
^^^^^^^^^^^^^^^^

コンテンツ制御層は、オーディオストリームがレンダリングしているメディアコンテンツと電話の活動に対する、標準化された制御を提供します。

**Media Control Profile (MCP) と Media Control Service (MCS)**

MCP は、**Media Control Server** （MCS を通じてメディアプレーヤーを公開する） と **Media Control Client** （プレーヤーを発見して制御する） を定義します。MCS は、メディアの状態 （再生中/一時停止/停止）、再生位置、トラックのメタデータ、および制御点の操作 （再生、一時停止、次のトラック、シークなど） を公開します。

MCS には 2 つの形態があります。

- **MCS** — 複数のメディアプレーヤーを同時に持つデバイス向けの、プレーヤーごとのインスタンスです。
- **Generic MCS (GMCS)** — 現在アクティブなプレーヤーへのアクセスを提供する、必須の単一インスタンスです。プレーヤーごとの粒度を必要としないクライアントが使います。

デバイスが対応している場合、MCP はメディアオブジェクト （トラック名、アイコン、オブジェクトのメタデータ） の転送のために、任意で **Object Transfer Profile (OTP)** と **Object Transfer Service (OTS)** に依存できます。

**Call Control Profile (CCP) と Telephone Bearer Service (TBS)**

CCP は、**Call Control Server** （TBS を通じて 1 つ以上の電話ベアラを公開する） と **Call Control Client** （通話を発見して制御する） を定義します。TBS は、通話状態、通話 URI スキーム、着信/発信の制御、信号強度、事業者名を公開します。

TBS には 2 つの形態があります。

- **TBS** — 複数の電話ベアラを持つデバイス向けの、ベアラごとのインスタンスです （例: 別々の SIM カードや VoIP アプリケーション）。
- **Generic TBS (GTBS)** — すべてのベアラの統合されたビューを提供する、必須の単一インスタンスです。


レンダリングおよびキャプチャ制御層
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

レンダリングおよびキャプチャ制御層は、再生中のコンテンツとは独立に、デバイスのオーディオ出力レベルとオーディオ入力ゲインに対する標準化された制御を提供します。

**Volume Control Profile (VCP)**

VCP は、**Volume Renderer** （音量状態を公開し、リモート制御を受け付ける） と **Volume Controller** （レンダラを発見して制御する） を定義します。VCP は、次の GATT サービスに依存します。

.. list-table::
    :header-rows: 1
    :widths: 35 15 50

    * - サービス
      - 必須
      - 説明
    * - Volume Control Service (VCS)
      - 必須
      - 音量設定 (0–255)、ミュート状態、および絶対または相対の音量変更のための音量制御点を公開します。
    * - Volume Offset Control Service (VOCS)
      - 任意
      - 出力ごとの音量オフセット調整を可能にします （例: 左右チャネル出力で異なるオフセット）。VCS は 1 つ以上の VOCS インスタンスを含められます。
    * - Audio Input Control Service (AICS)
      - 任意
      - 1 つのオーディオ入力 （例: マイク） の入力ゲインとミュート状態の制御を可能にします。VCS は 1 つ以上の AICS インスタンスを含められます。

**Microphone Control Profile (MICP)**

MICP は、**Microphone Device** （マイクの状態を公開する） と **Microphone Controller** （それを発見し、ミュート/ミュート解除する） を定義します。MICP は、次の GATT サービスに依存します。

.. list-table::
    :header-rows: 1
    :widths: 35 15 50

    * - サービス
      - 必須
      - 説明
    * - Microphone Control Service (MICS)
      - 必須
      - マイクのミュート状態とミュート制御点を公開します。Microphone Device に存在します。
    * - Audio Input Control Service (AICS)
      - 任意
      - 特定の入力のオーディオ入力ゲインの制御を可能にします。MICS は 1 つ以上の AICS インスタンスを含められます。

.. note::

    AICS は共有サービスです。VCS （VCP の一部） と MICS （MICP の一部） の両方に含められ、それぞれ独立したインスタンスとして別々のハンドルを持ちます。


遷移および協調制御層
^^^^^^^^^^^^^^^^^^^^

遷移および協調制御層は、GAF の最上位です。グループとして動作する複数のデバイス （例: TWS イヤホンのペア、または部屋のスピーカー群） にわたって、オーディオ手順を協調させます。

**Common Audio Profile (CAP)**

CAP は、単一の開始側デバイスが、1 台以上の対象デバイスにわたってオーディオ操作 （ストリーム設定、音量制御、マイク制御） を協調させる方法を定義する、最上位のプロファイルです。次の 3 つの役割を定義します。

- **CAP Acceptor** — CAP Initiator または Commander から、オーディオストリームと音量/マイク制御を受け入れるデバイスです。CAP Acceptor は、BAP Unicast Server または BAP Broadcast Sink （またはその両方） と、VCP Volume Renderer に対応しなければなりません。MICP Microphone Device は任意です。
- **CAP Initiator** — CAP Acceptor を発見し、1 台以上の Acceptor に対して同時に、BAP、VCP、MICP を使ってユニキャストまたはブロードキャストのオーディオ手順を開始するデバイスです。
- **CAP Commander** — オーディオストリームを直接管理せずに、1 台以上の CAP Acceptor へ協調した音量制御とマイク制御のコマンドを発行するデバイスです。

CAP は、すべての CAP Acceptor 上の必須 GATT サービスである **Common Audio Service (CAS)** に依存します。CAS は協調セットのメンバー通知に使われ、CAP Initiator/Commander にとって安定した発見のアンカーを提供します。

CAP はまた、協調セットのメンバーをグループとして識別し、アドレス指定するために **CSIP** （後述） を使います。

**Coordinated Set Identification Profile (CSIP)**

CSIP は、デバイスのグループ （「協調セット」） を、互いに属するものとして発見し識別する方法を定義します。よくある例は左右のイヤホンのペアです。各イヤホンは **CSIP Set Member** であり、電話やソースデバイスは **CSIP Set Coordinator** です。

CSIP は、次を公開する **Coordinated Set Identification Service (CSIS)** に依存します。

- **Set Identity Resolving Key (SIRK)** — Set Coordinator が、再アドバタイジングをまたいでも同じセットに属するデバイスを照合するために使います。
- **Set Size** — セット内のメンバー数です。
- **Member Rank** — セット内でのこのデバイスの順位です （順序付き操作に使います）。


用途別プロファイル
------------------

用途別プロファイルは、GAF の上に位置します。各プロファイルは GAF プロファイルの特定の部分集合を選び、役割固有の構成制約 （例: コーデックパラメータ、QoS 設定） を定義し、役割の広告のために独自の小さな GATT サービスを追加することがあります。

**Hearing Access Profile (HAP)**

HAP は補聴器デバイスを対象とします。ユーザーが選択できる名前付きのオーディオ構成 （例: 「Outdoor」、「Restaurant」） である **補聴器プリセット** の概念を追加します。HAP は次を定義します。

- **Hearing Aid** — オーディオ受信、音量制御、および （両耳の補聴器ペアの場合） 協調セットのメンバーシップに必要な、すべての GAF 役割を実装します。
- **Hearing Aid Unicast Client** — 補聴器を発見し、プリセットを制御し、ユニキャストのオーディオストリームを管理します。

HAP は、プリセットの読み書き操作のために **Hearing Access Service (HAS)** に依存し、GAF の BAP、PACS、VCP、MICP、CSIP にも依存します。

**Telephony and Media Audio Profile (TMAP)**

TMAP は、電話とメディアの用途向けの相互運用構成を定義します。次の 6 つの役割を定義します。

.. list-table::
    :header-rows: 1
    :widths: 20 20 60

    * - 役割
      - 略称
      - 説明
    * - Call Gateway
      - CG
      - CCP/TBS を使ってリモートの CT 上の通話を制御します。CIS 上で双方向オーディオを送受信します。
    * - Call Terminal
      - CT
      - TBS を通じて通話を公開します。CIS 上で双方向オーディオを受信および送信します。
    * - Unicast Media Sender
      - UMS
      - CIS 上で 1 台以上の UMR へ一方向のメディアオーディオを送ります。BAP Unicast Client および MCP サーバーとして動作します。
    * - Unicast Media Receiver
      - UMR
      - CIS 上で UMS からメディアオーディオを受け取ります。BAP Unicast Server および VCP Volume Renderer として動作します。
    * - Broadcast Media Sender
      - BMS
      - BIS 上で任意の数の BMR へメディアオーディオを送ります。BAP Broadcast Source として動作します。
    * - Broadcast Media Receiver
      - BMR
      - BIS 上で BMS からメディアオーディオを受け取ります。BAP Broadcast Sink として動作します。

TMAP は、単一の TMAP Role キャラクタリスティックを含む小さな GATT サービスである **Telephony and Media Audio Service (TMAS)** を通じて、その役割を広告します。これにより、リモートデバイスは接続を確立する前に、ローカルデバイスが対応する TMAP 役割を発見できます。TMAP 自体は新しいオーディオトランスポート機構を定義しません。ストリーム設定は BAP、音量は VCP、UMS/UMR でのメディア制御は MCP/MCS、CG/CT での通話制御は CCP/TBS に、すべて委任します。

**Gaming Audio Profile (GMAP)**

GMAP は、より低いトランスポート遅延とより少ない再送向けに調整したパラメータを持つ、ゲームオーディオ製品を対象とします。次の 4 つの役割を定義します。

.. list-table::
    :header-rows: 1
    :widths: 20 20 60

    * - 役割
      - 略称
      - 説明
    * - Unicast Game Gateway
      - UGG
      - UGT へゲームオーディオを送り、任意で音声オーディオを受け取ります。BAP Unicast Client として動作します。
    * - Unicast Game Terminal
      - UGT
      - UGG からゲームオーディオを受け取り、任意で音声オーディオを返します。BAP Unicast Server として動作します。
    * - Broadcast Game Sender
      - BGS
      - BIS 上でゲームオーディオを送ります。BAP Broadcast Source として動作します。
    * - Broadcast Game Receiver
      - BGR
      - BIS 上でゲームオーディオを受け取ります。BAP Broadcast Sink として動作します。

GMAP は **Gaming Audio Service (GMAS)** を通じて役割を広告し、ストリーム設定は BAP、音量制御は VCP に依存します。

**Public Broadcast Profile (PBP)**

PBP は、公開ブロードキャストソースが使うメタデータ形式を標準化し、互換性のある任意の受信機が事前のペアリングなしで発見して同期できるようにします。次を定義します。

- **Public Broadcast Source** — Broadcast Audio Announcement と Public Broadcast Announcement を含む標準化された拡張アドバタイジングデータで、Auracast™ のオーディオストリームを広告します。BIS の設定は BAP Broadcast Source に委任します。
- **Public Broadcast Sink** — PBP ソースをスキャンし、アナウンスのメタデータを読んで音質とコンテンツを判断し、BIG に同期します。BAP Broadcast Sink に委任します。

PBP は、基盤となるブロードキャストトランスポートをすべて BAP に依存します。新しい GATT サービスは定義しません。


プロファイルとサービスの依存関係
--------------------------------

下の図は、各略称を正式名称に展開し、階層化された依存関係を示します。実線の矢印は依存関係、点線の矢印は任意で含まれるサブサービスです。続く表は、プロファイルごとの正確な依存関係を示します。

.. mermaid::

   %%{init: {'flowchart': {'nodeSpacing': 35, 'rankSpacing': 65}}}%%
   flowchart LR
       HAP["HAP<br/>(Hearing Access Profile)"]
       TMAP["TMAP<br/>(Telephony and Media Audio Profile)"]
       GMAP["GMAP<br/>(Gaming Audio Profile)"]
       PBP["PBP<br/>(Public Broadcast Profile)"]
       CAP["CAP<br/>(Common Audio Profile)"]
       VCP["VCP<br/>(Volume Control Profile)"]
       MICP["MICP<br/>(Microphone Control Profile)"]
       CSIP["CSIP<br/>(Coordinated Set Identification Profile)"]
       MCP["MCP<br/>(Media Control Profile)"]
       CCP["CCP<br/>(Call Control Profile)"]
       BAP["BAP<br/>(Basic Audio Profile)"]
       HAS["HAS<br/>(Hearing Access Service)"]
       TMAS["TMAS<br/>(Telephony and Media Audio Service)"]
       GMAS["GMAS<br/>(Gaming Audio Service)"]
       CAS["CAS<br/>(Common Audio Service)"]
       PACS["PACS<br/>(Published Audio Capabilities Service)"]
       ASCS["ASCS<br/>(Audio Stream Control Service)"]
       BASS["BASS<br/>(Broadcast Audio Scan Service)"]
       CSIS["CSIS<br/>(Coordinated Set Identification Service)"]
       VCS["VCS<br/>(Volume Control Service)"]
       MICS["MICS<br/>(Microphone Control Service)"]
       MCS["MCS / GMCS<br/>(Media Control Service)"]
       TBS["TBS / GTBS<br/>(Telephone Bearer Service)"]
       VOCS["VOCS<br/>(Volume Offset Control Service)"]
       AICS["AICS<br/>(Audio Input Control Service)"]
       OTS["OTS<br/>(Object Transfer Service)"]
       HAP --> CAP
       TMAP --> CAP & MCP & CCP
       GMAP --> CAP
       PBP --> BAP
       CAP --> BAP & VCP & MICP & CSIP
       CAP --> CAS
       HAP --> HAS
       TMAP --> TMAS
       GMAP --> GMAS
       BAP --> PACS & ASCS & BASS
       VCP --> VCS
       MICP --> MICS
       CSIP --> CSIS
       MCP --> MCS
       CCP --> TBS
       VCS -.-> VOCS & AICS
       MICS -.-> AICS
       MCS -.-> OTS
       CAP ~~~ MCP
       CAP ~~~ CCP
       classDef uc fill:#dbe8ff,stroke:#5b8def,color:#173;
       classDef coord fill:#ffe6c7,stroke:#e0922f;
       classDef ctrl fill:#e3f6da,stroke:#5aa84f;
       classDef svc fill:#efe3ff,stroke:#9a6fd6;
       classDef opt fill:#f0f0f0,stroke:#9e9e9e,color:#555;
       class HAP,TMAP,GMAP,PBP uc;
       class CAP,BAP coord;
       class VCP,MICP,CSIP,MCP,CCP ctrl;
       class HAS,TMAS,GMAS,CAS,PACS,ASCS,BASS,CSIS,VCS,MICS,MCS,TBS svc;
       class VOCS,AICS,OTS opt;


プロファイルからサービスへの依存関係
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. list-table::
    :header-rows: 1
    :widths: 22 20 58

    * - プロファイル
      - 依存先 （サービス）
      - 備考
    * - BAP
      - PACS、ASCS、BASS
      - PACS は Unicast Server と Broadcast Sink 上。ASCS は Unicast Server のみ。BASS は Scan Delegator のみ。
    * - VCP
      - VCS （必須）、VOCS （任意）、AICS （任意）
      - VOCS と AICS は VCS 内にサブインクルードされるサービスです。それぞれ複数のインスタンスを持てます。
    * - MICP
      - MICS （必須）、AICS （任意）
      - AICS は MICS 内にサブインクルードされるサービスです。
    * - CAP
      - CAS （必須）
      - CAS はすべての CAP Acceptor 上に存在する必要があります。CAP は BAP、VCP、MICP、CSIP の手順も使います。
    * - CSIP
      - CSIS （必須）
      - CSIS は Set Member デバイス上にあります。
    * - MCP
      - MCS / GMCS （必須）、OTS （任意）
      - GMCS は必須の単一の汎用インスタンスです。プレーヤーごとの MCS インスタンスは任意です。OTS はメディアオブジェクトが利用可能なときに使います。
    * - CCP
      - TBS / GTBS （必須）
      - GTBS は必須の単一の汎用インスタンスです。ベアラごとの TBS インスタンスは任意です。
    * - HAP
      - HAS （必須）
      - HAS はプリセット制御に使います。HAP は BAP、PACS、VCP、MICP、および （両耳セット向けの） CSIP も必須とします。
    * - TMAP
      - TMAS （必須）
      - TMAS には TMAP Role キャラクタリスティックだけが含まれます。TMAP はストリームと制御の操作を BAP、VCP、MCP、CCP に委任します。
    * - GMAP
      - GMAS （必須）
      - GMAS には GMAP Role キャラクタリスティックだけが含まれます。GMAP は BAP と VCP に委任します。
    * - PBP
      - なし （専用サービスなし）
      - PBP は BAP Broadcast Source/Sink と、標準化された拡張アドバタイジングのメタデータだけを使います。


プロファイルからプロファイルへの依存関係
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. list-table::
    :header-rows: 1
    :widths: 22 22 56

    * - プロファイル
      - 依存先 （プロファイル）
      - 備考
    * - CAP Initiator / Commander
      - BAP、VCP、MICP、CSIP
      - ストリーム設定に BAP、レンダリング/キャプチャ制御に VCP と MICP、協調した Acceptor のセットへのアドレス指定に CSIP を使います。
    * - HAP
      - BAP、VCP、MICP、CSIP、CAP
      - Hearing Aid デバイスでは CAP Acceptor 役割が必須です。両耳の補聴器ペアには CSIP が必要です。
    * - TMAP CG / CT
      - BAP （ユニキャスト）、VCP、CCP
      - 一部の実装では、CG は MCP サーバー （メディアプロキシ） としても動作します。
    * - TMAP UMS / UMR
      - BAP （ユニキャスト）、VCP、MCP
      - —
    * - TMAP BMS / BMR
      - BAP （ブロードキャスト）、VCP
      - —
    * - GMAP UGG / UGT
      - BAP （ユニキャスト）、VCP
      - —
    * - GMAP BGS / BGR
      - BAP （ブロードキャスト）、VCP
      - —
    * - PBP Source / Sink
      - BAP （ブロードキャスト）
      - —


典型的な用途のプロファイル
^^^^^^^^^^^^^^^^^^^^^^^^^^

下の表は、一般的な製品タイプと、それらが必要とするプロファイルを対応付けます。

.. list-table::
    :header-rows: 1
    :widths: 30 70

    * - 製品タイプ
      - 必要なプロファイル / 役割
    * - TWS イヤホン （受信側）
      - CAP Acceptor、BAP Unicast Server、VCP Volume Renderer、CSIP Set Member、MICP Microphone Device （マイクがある場合）
    * - 電話 / オーディオソース
      - CAP Initiator、BAP Unicast Client、VCP Volume Controller、CSIP Set Coordinator
    * - 補聴器
      - HAP Hearing Aid、CAP Acceptor、BAP Unicast Server、VCP Volume Renderer、CSIP Set Member （両耳ペアの場合）
    * - テレビ / ブロードキャストソース
      - BAP Broadcast Source、PBP Public Broadcast Source （Auracast™ 向け）
    * - ヒアリングループ受信機
      - BAP Broadcast Sink、PBP Public Broadcast Sink
    * - 電話用ヘッドセット
      - TMAP CT + UMR （ゲートウェイ側は CG + UMS）、VCP、CCP
    * - ゲーム用ヘッドセット
      - GMAP UGT （受信側）、BAP Unicast Server、VCP Volume Renderer
    * - メディア送信機 （サウンドバー）
      - TMAP UMS （ブロードキャストの場合は BMS）、BAP、MCP/MCS サーバー、VCP
