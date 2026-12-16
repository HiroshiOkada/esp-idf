導入
====

:link_to_translation:`en:[English]`

このドキュメントは、Bluetooth Low Energy （Bluetooth LE）の入門（Getting Started）シリーズの最初のチュートリアルです。Bluetooth LE の基本概念を紹介し、Bluetooth LE のサンプルを {IDF_TARGET_NAME} 開発ボードへ書き込む手順を案内します。あわせて、**nRF Connect for Mobile** アプリを使って LED を制御し、ボードから心拍数データを読み取る方法も説明します。手を動かしながら Bluetooth LE を理解し、Bluetooth LE アプリケーション向けの ESP-IDF を使えるようにするためのチュートリアルです。


学習目標
--------

- Bluetooth LE の階層アーキテクチャを理解します
- Bluetooth LE の各層が担う基本的な機能を学びます
- GAP 層と GATT/ATT 層の機能を理解します
- {IDF_TARGET_NAME} 開発ボードへ Bluetooth LE のサンプルを書き込み、スマートフォンから操作する方法を身につけます


はじめに
--------

多くの人は、日常生活のなかで Bluetooth 技術に触れています。今まさに Bluetooth ヘッドホンを付けて、スマートフォンやパソコンの音声を聴いている方もいるでしょう。ただし、音声の伝送は Bluetooth Classic の典型的な用途です。Bluetooth LE は Bluetooth Classic と互換性のない Bluetooth プロトコルで、Bluetooth 4.0 で導入されました。その名のとおり、Bluetooth LE は低消費電力の Bluetooth プロトコルで、Bluetooth Classic と比べてデータ転送速度は低めです。このチュートリアルの例のように、スマートスイッチやセンサーなど、モノのインターネット（IoT）のデータ通信でよく使われます。サンプルプロジェクトに入る前に、まずは Bluetooth LE の基本概念を確認し、スムーズに始められるようにしましょう。


Bluetooth LE の階層アーキテクチャ
---------------------------------

Bluetooth LE プロトコルは、上から順に次の 3 層のソフトウェアアーキテクチャを定義しています。

- アプリケーション層
- ホスト層
- コントローラー層

アプリケーション層は、下位の通信技術として Bluetooth LE を使い、アプリケーションを構築する層です。ホスト層が提供する API インターフェースに依存します。

ホスト層は、L2CAP、GATT/ATT、SMP、GAP などの下位 Bluetooth プロトコルを実装します。上位のアプリケーション層へ API インターフェースを提供し、下位のコントローラー層とは Host Controller Interface （HCI）を介して通信します。

コントローラー層は、物理層（PHY）とリンク層（LL）からなります。下位のハードウェアと直接やり取りし、上位のホスト層とは HCI を介して通信します。

Bluetooth Core Specification では、ホスト層とコントローラー層を物理的に分離できます。その場合、HCI は SDIO、USB、UART などの物理インターフェースとして実現されます。一方、統合度を高めるため、ホスト層とコントローラー層を同じチップ上に共存させることもできます。この場合の HCI は、Virtual Host Controller Interface （VHCI）と呼ばれます。一般に、ホスト層とコントローラー層を合わせて Bluetooth LE スタックと呼びます。

次の図は、Bluetooth LE の階層構造です。

.. figure:: ../../../../_static/ble/ble-architecture.png
    :align: center
    :scale: 50%
    :alt: Bluetooth LE の階層アーキテクチャ

    Bluetooth LE の階層アーキテクチャ

アプリケーション開発者は、開発の過程で主にホスト層が提供する API を使います。そのため、ホスト層に含まれる Bluetooth プロトコルをある程度理解しておく必要があります。次に、接続とデータ交換という 2 つの観点から、GAP 層と GATT/ATT 層の基本概念を説明します。


接続を定義する GAP 層
^^^^^^^^^^^^^^^^^^^^^

GAP （Generic Access Profile）層は、Bluetooth LE デバイス間の接続の振る舞いと、接続のなかでデバイスが担うロールを定義します。


GAP の状態とロール
##################

GAP 層は、3 つの接続状態と 5 つのデバイスロールを、次のように定義します。

- アイドル
    - この状態では、デバイスはいずれのロールも持たず、スタンバイしています。
- デバイス検出
    - アドバタイザー
    - スキャナー
    - イニシエーター
- 接続
    - ペリフェラル
    - セントラル

アドバタイズデータにはデバイスアドレスなどの情報が含まれ、外部のデバイスに対してアドバタイザーの存在と、接続できるかどうかを知らせます。スキャナーは、周囲のアドバタイズパケットを継続的に受信します。スキャナーが接続可能なアドバタイザーを見つけ、接続を確立したい場合は、ロールをイニシエーターへ切り替えられます。イニシエーターは、同じアドバタイザーから次のアドバタイズデータを受信すると、直ちに Connection Request を送ります。アドバタイザーがフィルタ受諾リスト（Filter Accept List、ホワイトリストとも呼ばれます）を有効にしていない場合、またはイニシエーターがアドバタイザーのフィルタ受諾リストに含まれている場合、接続は確立されます。

接続が確立すると、元のアドバタイザーはペリフェラルデバイス（以前はスレーブデバイスと呼ばれていました）になり、元のスキャナーまたは接続のイニシエーターはセントラルデバイス（以前はマスターデバイスと呼ばれていました）になります。

次の図は、GAP ロールの関係です。

.. figure:: ../../../../_static/ble/ble-gap-state-diagram.png
    :align: center
    :scale: 50%
    :alt: GAP ロールの関係

    GAP ロールの関係


Bluetooth LE のネットワークトポロジ
###################################

Bluetooth LE デバイスは、複数の Bluetooth LE デバイスへ同時に接続できます。複数のペリフェラルロールまたはセントラルロールを担うことも、ペリフェラルとセントラルの両方を同時に担うこともできます。たとえば Bluetooth LE ゲートウェイは、セントラルデバイスとしてスマートスイッチなどのペリフェラルデバイスに接続しつつ、ペリフェラルデバイスとしてスマートフォンなどのセントラルデバイスにも接続し、データの中継役を担えます。

Bluetooth LE ネットワークで、すべてのデバイスが少なくとも 1 台の他のデバイスに接続し、それぞれが 1 種類のロールだけを担う場合、これをコネクテッドトポロジ（Connected Topology）と呼びます。少なくとも 1 台のデバイスがペリフェラルとセントラルの両方のロールを同時に担う場合、そのネットワークはマルチロールトポロジ（Multi-role Topology）と呼びます。

Bluetooth LE は、接続を伴わないネットワークトポロジであるブロードキャストトポロジ（Broadcast Topology）にも対応しています。このネットワークには 2 つのロールがあります。データを送るデバイスをブロードキャスター（Broadcaster）、データを受信するデバイスをオブザーバー（Observer）と呼びます。ブロードキャスターはデータを送るだけで接続は受け付けず、オブザーバーはアドバタイズデータを受信するだけで接続は開始しません。たとえば、センサーのデータを複数のデバイスで共有するネットワークでは、複数の接続を維持するコストが大きいため、ネットワーク内のすべてのデバイスへセンサーデータをアドバタイズする方が適しています。


さらに学ぶ
##########

デバイス検出と接続についてさらに学ぶ場合は、:doc:`デバイス検出 <./ble-device-discovery>` と :doc:`接続 <./ble-connection>` を参照してください。


データの表現と交換を定義する GATT/ATT 層
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. _gatt_att_introduction:

GATT/ATT 層は、デバイスが接続したあとのデータ交換の方法を定義します。データの表現方法と、データを交換する手順が含まれます。


ATT 層
######

ATT は Attribute Protocol （ATT）の略です。**属性** （Attribute）と呼ばれる基本的なデータ構造と、サーバー／クライアント構成に基づくデータアクセスの方法を定義します。

簡単に言うと、データはサーバー上に属性として保存され、クライアントからのアクセスを待ちます。たとえばスマートスイッチでは、スイッチの状態が、スマートスイッチの Bluetooth チップ（サーバー）に属性形式のデータとして保存されます。ユーザーはスマートフォン（クライアント）から、スマートスイッチの Bluetooth チップ（サーバー）に保存されたスイッチ状態の属性へアクセスし、現在の状態を読み取る（読み取りアクセス）ことも、スイッチを開閉する（書き込みアクセス）こともできます。

属性のデータ構造は、通常、次の 3 つの部分から構成されます。

- ハンドル
- タイプ
- 値
- アクセス許可

プロトコルスタックの実装では、属性は一般に **属性テーブル** （Attribute Table）と呼ばれる、配列に似た構造で管理されます。このテーブルにおける属性のインデックスがハンドルで、通常は符号なし整数です。

属性のタイプは UUID で表され、16 ビット、32 ビット、128 ビットの 3 種類に分かれます。16 ビット UUID は Bluetooth Special Interest Group （Bluetooth SIG）が共通に定義しており、公開されている `Assigned Numbers <https://www.bluetooth.com/specifications/assigned-numbers/>`__ 文書で確認できます。残りの 2 種類の長さの UUID はベンダー定義の属性タイプに使われ、そのうち 128 ビット UUID が最も一般的です。


GATT 層
#######

GATT は Generic Attribute Profile （GATT）の略です。ATT を基盤として、次の 3 つの概念を定義します。

- キャラクタリスティック
- サービス
- プロファイル

これら 3 つの概念の階層関係を、次の図に示します。

.. figure:: ../../../../_static/ble/ble-gatt-architecture.png
    :align: center
    :scale: 30%
    :alt: GATT の階層アーキテクチャ

    GATT の階層アーキテクチャ

.. _characteristic_structure:

キャラクタリスティックとサービスは、どちらも属性を組み合わせたデータ構造です。キャラクタリスティックは、多くの場合、次を含む 2 つ以上の属性で表されます。

- キャラクタリスティック宣言属性
- キャラクタリスティック値属性

さらに、キャラクタリスティックには、任意のキャラクタリスティックディスクリプタ属性が複数含まれることがあります。

サービス自体も、サービス宣言属性と呼ばれる属性で表されます。サービスには 1 つ以上のキャラクタリスティックを含めることができ、両者には依存関係があります。さらに、サービスは `Include` の仕組みを使って別のサービスを参照し、そのキャラクタリスティック定義を再利用できます。これにより、デバイス名や製造者情報のような共通のキャラクタリスティックを、重複して定義せずに済みます。

プロファイルは、あらかじめ定義されたサービスの集合です。プロファイルで定義されたすべてのサービスを実装したデバイスは、そのプロファイルに準拠していると言います。たとえば Heart Rate Profile には Heart Rate Service と Device Information Service が含まれます。したがって、Heart Rate Service と Device Information Service の両方を実装したデバイスは、Heart Rate Profile に準拠しているとみなされます。

広い意味では、キャラクタリスティックを保存して管理するデバイスを GATT サーバーと呼び、GATT サーバーにアクセスしてキャラクタリスティックを取得するデバイスを GATT クライアントと呼びます。


さらに学ぶ
##########

データの表現と交換についてさらに学ぶ場合は、:doc:`データ交換 <./ble-data-exchange>` を参照してください。


実習
----

Bluetooth LE の基本概念を学んだところで、簡単な Bluetooth LE のサンプルを {IDF_TARGET_NAME} 開発ボードに読み込み、LED 制御と心拍数データの読み取りを体験して、Bluetooth LE 技術を直感的に理解しましょう。


前提条件
^^^^^^^^

1. {IDF_TARGET_NAME} 開発ボード
2. ESP-IDF の開発環境
3. スマートフォンにインストールした **nRF Connect for Mobile** アプリ

ESP-IDF の開発環境をまだセットアップしていない場合は、:doc:`はじめに <../../../get-started/index>` を参照してください。


実際に試してみましょう
^^^^^^^^^^^^^^^^^^^^^^

.. _nimble_gatt_server_practice:

ビルドと書き込み
################

このチュートリアルの参照サンプルは :example:`NimBLE_GATT_Server <bluetooth/ble_get_started/nimble/NimBLE_GATT_Server>` です。

次のコマンドで、サンプルのディレクトリへ移動できます。

.. code-block:: shell

    $ cd <ESP-IDF Path>/examples/bluetooth/ble_get_started/nimble/NimBLE_GATT_Server

`<ESP-IDF Path>` は、手元の ESP-IDF フォルダのパスに置き換えてください。その後、VSCode またはお好みの IDE で NimBLE_GATT_Server プロジェクトを開けます。たとえば、コマンドラインでサンプルのディレクトリへ移動したあと、次のコマンドで VSCode からプロジェクトを開けます。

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
    NimBLE_GATT_Server: Heart rate updated to 70

心拍数データは約 1 Hz の頻度で更新され、60 から 80 の間で変動します。


開発ボードへの接続
##################

これで開発ボードの準備は完了です。次に、スマートフォンで **nRF Connect for Mobile** アプリを開き、**SCANNER** タブを更新して、下の画像のように NimBLE_GATT デバイスを見つけます。

.. figure:: ../../../../_static/ble/ble-get-started-connect-brief.jpg
    :align: center
    :scale: 20%
    :alt: デバイススキャン

    デバイススキャン

デバイス一覧が長い場合は、デバイス名のフィルタにキーワード NimBLE を使い、NimBLE_GATT デバイスをすばやく見つけることをおすすめします。

**NimBLE_GATT** の項目をクリックして展開し、アドバタイズデータの詳細を確認します。

.. figure:: ../../../../_static/ble/ble-get-started-connect-details.jpg
    :align: center
    :scale: 20%
    :alt: アドバタイズデータの詳細

    アドバタイズデータの詳細

右側の **CONNECT** ボタンをクリックします。スマートフォンが接続している間、開発ボードのシリアル出力には、接続に関するログが多数表示されます。その後、スマートフォンに NimBLE_GATT タブが表示され、左上に **CONNECTED** の状態が出ていれば、スマートフォンは Bluetooth LE プロトコルで開発ボードへの接続に成功しています。CLIENT サブページでは、図のように 4 つの GATT サービスを確認できます。

.. figure:: ../../../../_static/ble/ble-get-started-gatt-services-list.jpg
    :align: center
    :scale: 20%
    :alt: GATT サービスの一覧

    GATT サービスの一覧

最初の 2 つのサービスは GAP サービスと GATT サービスで、Bluetooth LE アプリケーションの基盤となるサービスです。残りの 2 つは Heart Rate Service と Automation IO Service で、どちらも Bluetooth SIG が定義しています。それぞれ、心拍数データの読み取りと LED 制御の機能を提供します。

サービス名の下には、対応する UUID と、プライマリサービスかセカンダリサービスかの区別が表示されます。たとえば Heart Rate Service の UUID は `0x180D` で、これはプライマリサービスです。サービス名は UUID から導出される点に注意してください。**nRF Connect for Mobile** で GATT クライアントを実装するとき、開発者は Bluetooth SIG が定義するサービスや、その他のカスタムサービスをデータベースへ事前に読み込みます。GATT サービスの UUID に基づいて、サービスの情報が解析されます。そのため、サービスの UUID がデータベースにない場合、その情報は解析できず、サービス名は Unknown Service と表示されます。


LED を点灯してみましょう
########################

それでは、このサンプルの機能を試してみましょう。まず **Automation IO Service** をクリックすると、このサービスの下に LED キャラクタリスティックが表示されます。

.. figure:: ../../../../_static/ble/ble-get-started-automation-io-service-details.jpg
    :align: center
    :scale: 20%
    :alt: Automation IO Service

    Automation IO Service

図のとおり、この LED キャラクタリスティックの UUID は、128 ビットのベンダー固有 UUID です。右側の **UPLOAD** ボタンをクリックすると、図のようにこのキャラクタリスティックに書き込めます。

.. figure:: ../../../../_static/ble/ble-get-started-led-write.jpg
    :align: center
    :scale: 20%
    :alt: LED キャラクタリスティックデータへの書き込み

    LED キャラクタリスティックデータへの書き込み

**ON** を選んで送信すると、開発ボードの LED が点灯します。**OFF** を選んで送信すると、開発ボードの LED が再び消灯します。

電源インジケータ以外の LED がない開発ボードでは、ログ出力で対応する状態表示を確認できます。


心拍数データを受信します
########################

次に **Heart Rate Service** をクリックします。このサービスの下に、Heart Rate Measurement キャラクタリスティックが表示されます。

.. figure:: ../../../../_static/ble/ble-get-started-heart-rate-service-details.jpg
    :align: center
    :scale: 20%
    :alt: Heart Rate Service

    Heart Rate Service

Heart Rate Measurement キャラクタリスティックの UUID は `0x2A37` で、Bluetooth SIG が定義したキャラクタリスティックです。右側のダウンロードボタンをクリックすると、心拍数キャラクタリスティックを読み取れます。図のように、キャラクタリスティックデータ欄の `Value` フィールドに、最新の心拍数測定データが表示されます。

.. figure:: ../../../../_static/ble/ble-get-started-heart-rate-read.jpg
    :align: center
    :scale: 20%
    :alt: 心拍数キャラクタリスティックデータの読み取り

    心拍数キャラクタリスティックデータの読み取り

アプリケーションでは、測定値が更新されたら、心拍数データを直ちに GATT クライアントへ同期できると便利です。そのために、右端の **SUBSCRIPTION** ボタンをクリックし、心拍数キャラクタリスティックのインディケーションを要求します。この時点で、図のように心拍数の測定データが継続して更新される様子を確認できます。

.. figure:: ../../../../_static/ble/ble-get-started-heart-rate-indicate.jpg
    :align: center
    :scale: 20%
    :alt: 心拍数キャラクタリスティックデータをサブスクライブします

    心拍数キャラクタリスティックデータのサブスクライブ

心拍数キャラクタリスティックの下に、*Client Characteristic Configuration* （CCCD と略されることが多い）という名前のディスクリプタがあり、UUID は `0x2902` です。サブスクライブボタンをクリックすると、このディスクリプタの値が変わり、キャラクタリスティックのインディケーションが有効になったことを示します。このディスクリプタは、キャラクタリスティックデータの通知またはインディケーションの状態を示すために使われます。サブスクライブを解除すると、ディスクリプタの値は、通知とインディケーションが無効であることを示す値に変わります。


まとめ
------

このチュートリアルでは、Bluetooth LE の階層アーキテクチャ、Bluetooth LE プロトコルスタックにおけるホスト層とコントローラー層の基本的な機能、および GAP 層と GATT/ATT 層の役割を学びました。さらに、:example:`NimBLE_GATT_Server <bluetooth/ble_get_started/nimble/NimBLE_GATT_Server>` サンプルを使い、ESP-IDF で Bluetooth LE アプリケーションをビルドして書き込む方法、**nRF Connect for Mobile** を使ってスマートフォン上でアプリケーションをデバッグする方法、開発ボードの LED を遠隔から制御する方法、ランダムに生成された心拍数データを受信する方法を身につけました。Bluetooth LE 開発者への第一歩です。おめでとうございます。
