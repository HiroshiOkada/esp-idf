用語
====

:link_to_translation:`en:[English]`

.. _ble-mesh-terminology-role:

.. list-table:: 表 1 ESP-BLE-MESH の用語 - 役割
  :widths: 10 40 60
  :header-rows: 1

  * - 用語
    - 公式の定義
    - 詳しい説明
  * - Unprovisioned Device
    - メッシュネットワークのメンバーではないデバイスを、未プロビジョニングデバイスと呼びます。
    - 例: 照明デバイス、温度制御デバイス、製造装置、電動ドアなどです。
  * - Node
    - ノードは、プロビジョニング済みのデバイスです。
    - 未プロビジョニングデバイスは、ESP-BLE-MESH ネットワークへプロビジョニングされると、役割がノードに変わります。ノード（照明デバイス、温度制御デバイス、製造装置、電動ドアなど）は、ESP-BLE-MESH ネットワーク内でメッセージを送信、受信、または中継できるデバイスであり、1 つ以上のサブネットに任意で対応できます。
  * - Relay Node
    - Relay 機能に対応し、Relay 機能が有効なノードを、リレーノードと呼びます。
    - リレーノードは ESP-BLE-MESH のメッセージを受信して再送できるため、メッセージをより遠くまで届けられます。利用者は、ノードの状態に応じて転送機能を有効にするかどうかを決められます。メッセージは複数回中継でき、各中継は「ホップ」とみなされます。メッセージは最大 126 回ホップでき、広い範囲への伝送には十分です。
  * - Proxy Node
    - Proxy 機能に対応し、Proxy 機能が有効なノードを、プロキシノードと呼びます。
    - プロキシノードは、あるベアラ（一般にアドバタイジングベアラと GATT ベアラを含みます）からメッセージを受信し、別のベアラから再送します。目的は、GATT ベアラだけに対応する通信機器を ESP-BLE-MESH ネットワークへ接続することです。一般に、モバイルアプリがメッシュネットワークへアクセスするにはプロキシノードが必要です。プロキシノードがないと、モバイルアプリはメッシュネットワークのメンバーと通信できません。
  * - Friend Node
    - Friend 機能に対応し、Friend 機能が有効で、Low Power 機能に対応するノードとフレンドシップを結んでいるノードを、フレンドノードと呼びます。
    - フレンドノードは低消費電力ノード（LPN）のバックアップのように、低消費電力ノード宛てのメッセージとセキュリティ更新を保存できます。保存した情報は、低消費電力ノードが必要としたときに転送されます。低消費電力ノードは、受信機のデューティサイクルを下げて消費電力を減らすため、Friend 機能に対応する別のノードと「フレンドシップ」を確立する必要があります。低消費電力ノードは、フレンドシップを結ぶフレンドノードを見つける必要があります。この処理を「フレンドシップの確立」と呼びます。低消費電力ノードとフレンドノードが連携すると、低消費電力ノードは無線の使用をスケジューリングでき、常時受信しなくても、適切な頻度、またはより低い頻度でメッセージを受信できます。低消費電力ノードは、新しいメッセージがあるかをフレンドノードへポーリングします。
  * - Low Power Node
    - Low Power 機能に対応し、Friend 機能に対応するノードとフレンドシップを結んでいるノードを、低消費電力ノードと呼びます。
    - 低消費電力ノードは、ポーリングによってメッセージやセキュリティ更新などの情報をフレンドノードから取得します。
  * - Provisioner
    - デバイスをメッシュネットワークへ追加できるノードです。
    - 未プロビジョニングデバイスをプロビジョニングできるデバイスを、プロビジョナーと呼びます。この処理は通常、製品メーカーが提供するアプリを通じて実装され、ゲートウェイ、スマートフォン、タブレット、その他の端末で使えます。


.. _ble-mesh-terminology-composition:

.. list-table:: 表 2 ESP-BLE-MESH の用語 - 構成
  :widths: 10 40 60
  :header-rows: 1

  * - 用語
    - 公式の定義
    - 詳しい説明
  * - State
    - ノードのエレメントが公開する、エレメントの状態を表す値です。
    - ESP-BLE-MESH ネットワーク内の各ノードは、照明デバイスの明るさや色のように、デバイスの特定の状態を示す独立した状態値の組を持ちます。状態値が変わると、デバイスの物理的な状態も変わります。たとえば、デバイスのオン／オフ状態を変えることは、実際にデバイスをオン／オフすることです。
  * - Model
    - モデルは、ノードの基本機能を定義します。
    - ノードは複数のモデルを含められます。各モデルは、ノードが必要とする状態、状態を制御するメッセージ、メッセージ処理の結果として生じる動作など、ノードの基本機能を定義します。ノードの機能はモデルに基づいて実装されます。モデルは SIG モデルとベンダーモデルに分けられます。前者は SIG が定義し、後者は利用者が定義します。
  * - Element
    - デバイス内の、アドレスを指定できる実体です。
    - ノードは 1 つ以上のエレメントを含められます。各エレメントはユニキャストアドレスと 1 つ以上のモデルを持ち、同じエレメントに含まれるモデルは同一であってはなりません。
  * - Composition Data State
    - Composition Data の状態には、ノード、ノードが含むエレメント、および対応しているモデルに関する情報が含まれます。
    - Composition Data の状態の値を読むと、エレメントの数や各エレメント内のモデルなど、ノードの基本情報を把握できます。プロビジョナーはこの情報を取得して、ノードのサブスクリプションアドレスやパブリッシュアドレスの設定など、デバイスのさらなるプロビジョニングを進めます。


.. _ble-mesh-terminology-features:

.. list-table:: 表 3 ESP-BLE-MESH の用語 - 機能
  :widths: 10 40 60
  :header-rows: 1

  * - 用語
    - 公式の定義
    - 詳しい説明
  * - Low Power Feature
    - Friend 機能に対応するノードと組み合わせた場合に限り、受信機のデューティサイクルを大幅に下げてメッシュネットワーク内で動作できる能力です。
    - 低消費電力機能は、ノードの消費電力を減らします。低消費電力ノードがフレンドノードを探していて、近くに複数のフレンドノードがある場合、アルゴリズムによって最も適したフレンドノードを選びます。
  * - Friend Feature
    - Low Power 機能に対応するノード宛てのメッセージを保存し、そのノードの動作を助ける能力です。
    - フレンド機能を有効にすると、ノードは低消費電力ノード向けの情報の保存を助けられます。フレンド機能を有効にしたノードは、電力とメモリの消費が増えることがあります。
  * - Relay Feature
    - より大きなネットワークを実現するため、アドバタイジングベアラ上でメッシュメッセージを受信し再送する能力です。
    - リレー機能により、ESP-BLE-MESH のメッセージはノード間を複数回ホップでき、伝送距離は 2 つのノード間の直接の無線伝送範囲を超えて、ネットワーク全体をカバーできます。リレー機能を有効にしてメッセージを中継するノードは、自身のサブネットのメッセージだけを中継し、他のサブネットのメッセージは中継しません。リレー機能を有効にしたノードがセグメント化されたメッセージを中継するとき、データの完全性は考慮されません。ノードは、完全なメッセージが揃うのを待たず、セグメント化されたメッセージを 1 つ受信するたびに中継します。
  * - Proxy Feature
    - GATT とアドバタイジングベアラの間でメッシュメッセージを受信し再送する能力です。
    - プロキシ機能の目的は、アドバタイジングベアラを持たないノードが ESP-BLE-MESH ネットワークへアクセスできるようにすることです。プロキシ機能は、通常、モバイルアプリへの接続が必要なノードで使われます。


.. _ble-mesh-terminology-provisioning:

.. list-table:: 表 4 ESP-BLE-MESH の用語 - プロビジョニング
  :widths: 10 40 60
  :header-rows: 1

  * - 用語
    - 公式の定義
    - 詳しい説明
  * - PB-ADV
    - PB-ADV は、アドバタイジングチャネル上の Generic Provisioning PDU を使ってデバイスをプロビジョニングするプロビジョニングベアラです。
    - PB-ADV は、プロビジョニング処理中に生成されたパケットをアドバタイジングチャネル上で転送します。この方法は、プロビジョナーと未プロビジョニングデバイスの両方が PB-ADV に対応している場合にのみ、プロビジョニングに使えます。
  * - PB-GATT
    - PB-GATT は、Mesh Provisioning Service の中で Provisioning PDU をカプセル化する Proxy PDU を使って、デバイスをプロビジョニングするプロビジョニングベアラです。
    - PB-GATT は、プロビジョニング処理中に生成されたパケットを接続チャネルで転送します。未プロビジョニングデバイスをこの方法でプロビジョニングするには、関連する Mesh Provisioning Service を実装する必要があります。このサービスを実装していない未プロビジョニングデバイスは、PB-GATT ベアラではメッシュネットワークへプロビジョニングできません。
  * - PB-Remote
    - PB-Remote プロビジョニングベアラは、既存のメッシュネットワークを使い、プロビジョナーの直接の無線範囲内にない未プロビジョニングデバイスをプロビジョニングします。
    - PB-Remote は、未プロビジョニングデバイスへの最後のホップに、PB-ADV ベアラまたは PB-GATT ベアラを使います。
  * - Provisioning
    - プロビジョニングは、プロビジョナーが管理し、未プロビジョニングデバイスをメッシュネットワークへ追加する処理です。
    - プロビジョニングにより、「未プロビジョニングデバイス」は「ノード」になり、ESP-BLE-MESH ネットワークのメンバーになります。
  * - Authentication Method
    - 認証は、ノードのプロビジョニング中の手順の 1 つです。
    - 未プロビジョニングデバイスの認証方法は、Output OOB、Input OOB、Static OOB、No OOB の 4 つです。
  * - Input OOB
    - 帯域外入力（Input Out-of-Band）です。
    - たとえば、プロビジョナーが乱数を生成して表示し、利用者にその乱数を未プロビジョニングデバイスへ入力する操作を促します。照明スイッチを例にすると、利用者は一定時間内にボタンを数回押して、プロビジョナーに表示された乱数を入力できます。Input OOB の認証方法は Output OOB と似ていますが、デバイスの役割が逆です。
  * - Output OOB
    - 帯域外出力（Output Out-of-Band）です。
    - たとえば、未プロビジョニングデバイスは乱数を選び、自身の機能に合った方法でその数値を出力します。未プロビジョニングデバイスが電球であれば、指定回数だけ点滅できます。LCD 画面があれば、乱数を複数桁の値として表示できます。プロビジョニングを開始した利用者は、観察した数値を入力して未プロビジョニングデバイスを認証します。
  * - Static OOB
    - 静的な帯域外情報（Static Out-of-Band）です。
    - Static OOB の認証方法では、Static OOB 情報を使います。OOB 情報が不要な場合は、Static OOB 情報として 0 を使います。OOB 情報が必要な場合は、Static OOB 情報を使って、プロビジョニング中のデバイスを認証します。
  * - No OOB
    - 帯域外情報なし（No Out-of-Band）です。
    - No OOB の認証方法では、Static OOB フィールドの値を 0 に設定します。この方法は、未プロビジョニングデバイスを認証しないのと同じです。
  * - Certificate-based Provisioning
    - 証明書ベースの帯域外認証（Certificate-based Out-of-Band）です。
    - 証明書ベースのプロビジョニング機能は、公開鍵基盤を使って、未プロビジョニングデバイスの公開鍵と UUID 情報を認証します。


.. _ble-mesh-terminology-address:

.. list-table:: 表 5 ESP-BLE-MESH の用語 - アドレス
  :widths: 10 40 60
  :header-rows: 1

  * - 用語
    - 公式の定義
    - 詳しい説明
  * - Unassigned Address
    - これは値が 0x0000 の特別なアドレスタイプです。エレメントがまだ設定されていないこと、またはユニキャストアドレスがまだ割り当てられていないことを示します。
    - まだ設定されていない、またはアドレスが割り当てられていないエレメントが持つアドレスは、未割り当てアドレスです。これらのエレメントは固定アドレスを持たないため、メッセージ転送には使われません。利用者のコードでアドレスを設定する前に、アドレスの値として未割り当てアドレスを設定することが推奨されます。
  * - Unicast Address
    - ユニキャストアドレスは、各エレメントに割り当てられる一意のアドレスです。
    - プロビジョニング中、プロビジョナーは、ネットワーク内でのノードのライフサイクルにわたって、ノードの各エレメントにユニキャストアドレスを割り当てます。ユニキャストアドレスは、メッセージの送信元アドレスまたは宛先アドレスのフィールドに現れることがあります。ユニキャストアドレスへ送られたメッセージは、そのユニキャストアドレスを持つエレメントだけが処理できます。
  * - Virtual Address
    - 仮想アドレスは、宛先アドレスの集合を表します。各仮想アドレスは論理的に Label UUID を表し、Label UUID は中央で管理する必要のない 128 ビットの値です。
    - 仮想アドレスは特定の UUID ラベルに関連付けられ、モデルのパブリッシュアドレスまたはサブスクリプションアドレスとして使えます。UUID ラベルは、1 つ以上のノードのエレメントに関連付けられた 128 ビットの値です。仮想アドレスでは、15 ビット目と 14 ビット目がそれぞれ 1 と 0 に設定され、13 ビット目から 0 ビット目はハッシュ値になります（16384 種類のハッシュ値を提供します）。ハッシュは Label UUID から導出されます。購読するエレメントが 128 ビットの UUID 全体を検査するのは非常に非効率ですが、ハッシュ値を使うと、メッセージが最終的にどのエレメントへ送られるかをより効率的に判定できます。
  * - Group Address
    - グループアドレスは、0 個以上のエレメントへプログラムされるアドレスです。
    - グループアドレスは、ESP-BLE-MESH ネットワークにおける別種のマルチキャストアドレスであり、通常はノードのグループ化に使います。all-proxies アドレスへ送られたメッセージは、プロキシ機能が有効なすべてのノードのプライマリエレメントが処理します。all-friends アドレスへ送られたメッセージは、フレンド機能が有効なすべてのノードのプライマリエレメントが処理します。all-relays アドレスへ送られたメッセージは、リレー機能が有効なすべてのノードのプライマリエレメントが処理します。all-nodes アドレスへ送られたメッセージは、すべてのノードのプライマリエレメントが処理します。


.. _ble-mesh-terminology-security:

.. list-table:: 表 6 ESP-BLE-MESH の用語 - セキュリティ
  :widths: 10 40 60
  :header-rows: 1

  * - 用語
    - 公式の定義
    - 詳しい説明
  * - Device Key (DevKey)
    - デバイスキーもあります。これは各ノードに固有の特別なアプリケーションキーであり、そのノードと Configuration Client だけが知り、ノードと Configuration Client の間の通信を保護するために使います。
    - デバイスキーにより、デバイスのプロビジョニングとノードの設定ができます。デバイスキーは設定メッセージ、つまりデバイスの設定時にプロビジョナーとノードの間で転送されるメッセージの暗号化に使います。
  * - Application Key (AppKey)
    - アプリケーションキーは、上位トランスポート層の通信を保護するために使います。
    - アプリケーションキーは、アプリケーションデータをアプリケーション層へ渡す前の復号と、アプリケーション層から渡すときの暗号化に使います。ネットワーク内の一部のノードには特定の目的があり、アプリケーションの必要性に応じて、機密になり得るデータへのアクセスを制限できます。特定のアプリケーションキーにより、これらのノードは特定のアプリケーションに関連付けられます。一般に、異なるアプリケーションキーを使う分野には、セキュリティ（建物、機械室、CEO 室の入退室管理）、照明（工場、建物の外装、歩道）、HVAC システムがあります。アプリケーションキーはネットワークキーにバインドされます。つまり、アプリケーションキーは、バインド先のネットワークキーのコンテキストでのみ使われます。アプリケーションキーは、単一のネットワークキーにのみバインドされなければなりません。
  * - Flooding Security Material
    - フラッディング用セキュリティマテリアルはネットワークキー（NetKey）から導出され、同じネットワーク内の他のノードが使えます。フラッディング用セキュリティマテリアルで暗号化されたメッセージは、同じネットワーク内のどのノードでも復号できます。
    - フレンドシップ用セキュリティマテリアルで暗号化される、対応するフレンドシップメッセージは次のとおりです。1. Friend Poll、2. Friend Update、3. Friend Subscription List の追加、削除、確認、4. フレンドノードが低消費電力ノードへ送る Stored Messages。フラッディング用セキュリティマテリアルで暗号化される、対応するフレンドシップメッセージは次のとおりです。1. Friend Clear、2. Friend Clear Confirm。アプリケーションの設定に基づき、低消費電力ノードからフレンドノードへ送られるメッセージは、フレンドシップ用セキュリティマテリアルまたはフラッディング用セキュリティマテリアルで暗号化されます。前者は低消費電力ノードとフレンドノードの間で伝送されるメッセージに使われ、後者はその他のネットワークメッセージに使われます。
  * - Directed Security Material
    - 指向性セキュリティマテリアルはネットワークキー（NetKey）から導出され、指向性転送の経路上にある他のノードが使えます。
    - 指向性転送の経路を通じて転送する必要があるメッセージは、指向性セキュリティマテリアルで暗号化する必要があります。指向性セキュリティマテリアルで暗号化されたメッセージは、同じ指向性転送の経路上にあるどのノードでも復号できます。

.. _ble-mesh-terminology-message:

.. list-table:: 表 7 ESP-BLE-MESH の用語 - メッセージ
  :widths: 10 40 60
  :header-rows: 1

  * - 用語
    - 公式の定義
    - 詳しい説明
  * - Reassembly/Segmentation
    - セグメンテーションとリアセンブリ（SAR）は、パケットを送信する前に小さな単位へ分割し、通信の受信側で正しい順序に再構成する通信ネットワークの方式です。
    - 下位トランスポート層は、サイズが大きすぎるメッセージを自動的にセグメント化します。受信側は応答メッセージを返し、送信側はその応答メッセージに従って、受信側が受け取らなかったデータパケットを再送します。これは下位トランスポート層が自動的に行います。セグメント化されていないメッセージは最大 15 バイトで、そのうち 4 バイトが transMIC であるため、残りは 11 バイトです。セグメント化する場合、最初のいくつかのパケットには有効データが 12 バイトあり、最後のパケットには 8 バイトがあります。特別な場合として、より短いパケットでも下位トランスポート層で強制的にセグメント化する必要があり、その場合の有効バイト数は 8 バイトです。
  * - Unacknowledged/Acknowledged
    - メッセージには、Unacknowledged と Acknowledged の 2 種類があります。
    - 受信側が応答メッセージを送る必要があるかどうかに基づき、送信されるメッセージは 2 種類に分かれます。送信側は、再送回数の上限を設定する必要があります。


.. _ble-mesh-terminology-foundation-models:

.. list-table:: 表 8 ESP-BLE-MESH の用語 - Foundation モデル
  :widths: 10 40 60
  :header-rows: 1

  * - 用語
    - 公式の定義
    - 詳しい説明
  * - Configuration Server Model
    - このモデルは、デバイスのメッシュネットワーク設定を表すために使います。
    - ノードは Configuration Server Model を含まなければなりません。このモデルは、設定に関連する状態の維持を担当します。Configuration Server Model が維持する状態には、NetKey List、AppKey List、Model to AppKey List、Node Identity、Key Refresh Phase、Heartbeat Publish、Heartbeat Subscription、Network Transmit、Relay Retransmit などがあります。
  * - Configuration Client Model
    - このモデルは、ノードの設定を制御および監視できるエレメントを表すために使います。
    - Configuration Client Model は、メッセージを使って Configuration Server Model が維持する状態を制御します。プロビジョナーは Configuration Client Model を含まなければなりません。これにより、Configuration Composition Data Get などの設定メッセージを送れます。
  * - Health Server Model
    - このモデルは、デバイスのメッシュネットワーク診断を表すために使います。
    - Health Server Model は、主にデバイスが自身の状態を確認し、エラーがあるかを調べるために使います。Health Server Model が維持する状態には、Current Fault、Registered Fault、Health Period、Attention Timer があります。
  * - Health Client Model
    - このモデルは、ノードの健全性を制御および監視できるエレメントを表すために使います。
    - Health Client Model は、メッセージを使って Health Server Model が維持する状態を制御します。このモデルは、Health Fault Get メッセージによって他のノードの自己テスト情報を取得できます。
  * - Remote Provisioning Server model
    - このモデルは、メッシュネットワーク経由でリモートのデバイスをプロビジョニングする機能と、Node Provisioning Protocol Interface の手順を実行する機能に対応するために使います。
    - Remote Provisioning Server model は root model であり、他のどのモデルも拡張しない main model です。
  * - Remote Provisioning Client model
    - このモデルは、Remote Provisioning Server model に対応するメッシュノードとやり取りして、デバイスをメッシュネットワークへプロビジョニングする機能に対応するために使います。
    - Remote Provisioning Client は root model であり、他のどのモデルも拡張しない main model です。Remote Provisioning Client は、Remote Provisioning メッセージを使って、Remote Provisioning Server model が定義する状態を操作できます。
  * - Directed Forwarding Configuration Server model
    - このモデルは、ノードの指向性転送機能の設定に対応するために使います。
    - Directed Forwarding Configuration Server model は、Configuration Server model を拡張する main model です。
  * - Directed Forwarding Configuration Client model
    - このモデルは、別のノードの指向性転送機能を設定できるノードの機能に対応するために使います。
    - Directed Forwarding Configuration Client model は root model であり、他のどのモデルも拡張しない main model です。Directed Forwarding Configuration Client model は、Directed Forwarding Configuration メッセージを使って、Directed Forwarding Configuration Server model が定義する状態を操作できます。
  * - Bridge Configuration Server model
    - このモデルは、ノードのサブネットブリッジ機能の設定に対応するために使います。
    - Bridge Configuration Server model は、Configuration Server model を拡張する main model です。
  * - Bridge Configuration Client model
    - このモデルは、別のノードのサブネットブリッジ機能を設定できるノードの機能に対応するために使います。
    - Bridge Configuration Client model は root model であり、他のどのモデルも拡張しない main model です。Bridge Configuration Client model は、Bridge メッセージを使って、Bridge Configuration Server model が定義する状態を操作できます。
  * - Mesh Private Beacon Server model
    - このモデルは、ノードの Mesh Private Beacon 機能の設定に対応するために使います。
    - Mesh Private Beacon Server model は、Configuration Server model を拡張する main model です。
  * - Mesh Private Beacon Client model
    - このモデルは、別のノードの Mesh Private Beacon 機能を設定できるノードの機能に対応するために使います。
    - Mesh Private Beacon Client model は root model であり、他のどのモデルも拡張しない main model です。Mesh Private Beacon Client model は、Mesh Private Beacon メッセージを使って、Mesh Private Beacon Server model が定義する状態を操作できます。
  * - On-Demand Private Proxy Server model
    - このモデルは、Private Network Identity タイプでアドバタイズするノードの機能の設定に対応するために使います。
    - On-Demand Private Proxy Server model は、Mesh Private Beacon Server model を拡張する main model であり、Solicitation PDU RPL Configuration Server model に対応します。
  * - On-Demand Private Proxy Client model
    - このモデルは、別のノードが Private Network Identity タイプでアドバタイズする機能を設定できるノードの機能に対応するために使います。
    - On-Demand Private Proxy Client model は root model であり、他のどのモデルも拡張しない main model です。On-Demand Private Proxy Client model は、On-Demand Private Proxy メッセージを使って、On-Demand Private Proxy Server model が定義する状態を操作できます。
  * - SAR Configuration Server model
    - このモデルは、ノードのセグメンテーションとリアセンブリの動作の設定に対応するために使います。
    - SAR Configuration Server model は root model であり、他のどのモデルも拡張しない main model です。
  * - SAR Configuration Client model
    - SAR Configuration Client model は、SAR Configuration Server model に対応するノードについて、下位トランスポート層の動作を設定する機能に対応するために使います。
    - SAR Configuration Client model は root model であり、他のどのモデルも拡張しない main model です。SAR Configuration Client model は、SAR Configuration メッセージを使って、SAR Configuration Server model が定義する状態を操作できます。
  * - Solicitation PDU RPL Configuration Server model
    - Solicitation PDU RPL Configuration Server model は、ノードの solicitation replay protection list から項目を削除する機能に対応するために使います。
    - Solicitation PDU RPL Configuration Server model は、On-Demand Private Proxy Server model に対応します。
  * - Solicitation PDU RPL Configuration Client model
    - このモデルは、Solicitation PDU RPL Configuration Server model に対応するノードの solicitation replay protection list からアドレスを削除する機能に対応するために使います。
    - Solicitation PDU RPL Configuration Client model は root model であり、他のどのモデルも拡張しない main model です。Solicitation PDU RPL Configuration Client model は、Solicitation PDU RPL Configuration メッセージを使って、ピアノードの solicitation replay protection list から項目を削除できます。
  * - Opcodes Aggregator Server model
    - このモデルは、アクセス層メッセージの列を処理する機能に対応するために使います。
    - Opcodes Aggregator Server model は、他のどのモデルも拡張しない root model です。
  * - Opcodes Aggregator Client model
    - このモデルは、Opcodes Aggregator Server model に対応するノードへ、アクセス層メッセージの列を送出する機能に対応するために使います。
    - Opcodes Aggregator Client model は root model であり、他のどのモデルも拡張しない main model です。
  * - Large Composition Data Server model
    - このモデルは、Config Composition Data Status メッセージに収まらない Composition Data のページを公開し、モデルインスタンスのメタデータを公開する機能に対応するために使います。
    - Large Composition Data Server は、Configuration Server model を拡張する main model です。
  * - Large Composition Data Client model
    - このモデルは、Config Composition Data Status メッセージに収まらない Composition Data のページを読み出し、モデルインスタンスのメタデータを読み出す機能に対応するために使います。
    - Large Composition Data Client model は、他のどのモデルも拡張しない root model です。Large Composition Data Client model は、Large Composition Data メッセージを使って、Large Composition Data Server model が定義する状態を操作できます。


.. _ble-mesh-terminology-network-management:

.. list-table:: 表 9 ESP-BLE-MESH の用語 - ネットワーク管理
  :widths: 10 40 60
  :header-rows: 1

  * - 用語
    - 公式の定義
    - 詳しい説明
  * - Key Refresh procedure
    - この手順は、1 つ以上のネットワークキー、または 1 つ以上のアプリケーションキーの安全性が損なわれた、あるいは損なわれる可能性がある場合に使います。
    - Key Refresh 手順は、ESP-BLE-MESH ネットワークのネットワークキーとアプリケーションキーを更新するために使います。Key Refresh 手順は、1 つ以上のネットワークキー、または 1 つ以上のアプリケーションキーの安全性が脅かされている、あるいは脅かされる可能性がある場合に使います。キーは通常、ネットワーク内の一部のノードを削除したあとに更新されます。
  * - IV (Initialization Vector) Update Procedure
    - ノードは、IV Index を更新していることをピアノードへ知らせるために、IV Update 手順を使うこともできます。
    - IV Update 手順は、ESP-BLE-MESH ネットワークの IV Index の値を更新するために使います。この値は、メッセージ暗号化に必要な乱数に関係します。乱数の値が繰り返されないように、この値は定期的に増加します。IV Index は 32 ビットの値であり、共有されるネットワークリソースです。たとえば、メッシュネットワーク内のすべてのノードは同じ IV Index の値を共有します。0x00000000 から始まり、IV Index は IV Update 手順の間に増加し、特定の処理によって維持されるため、メッシュネットワーク内で共有される IV Index は同一になります。これは、ノードが自身のシーケンス番号を使い果たすおそれがあると判断したとき、または別のノードがシーケンス番号をほぼ使い果たしていると判断したときに行えます。注: 更新間隔は 96 時間未満にしてはいけません。セキュアネットワークビーコンを受信したとき、またはノードが自身のシーケンス番号が一定の値より大きいと判断したときに、更新を開始できます。

詳しい用語については、`ESP-BLE-MESH の用語集 <https://www.bluetooth.com/learn-about-bluetooth/recent-enhancements/mesh/mesh-glossary/>`_ を参照してください。
