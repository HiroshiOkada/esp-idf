統一プロビジョニング
^^^^^^^^^^^^^^^^^^^^

:link_to_translation:`en:[English]`

概要
>>>>

ESP-IDF の統一プロビジョニングは、さまざまなトランスポートとセキュリティスキームを使い、Wi-Fi の認証情報やその他の独自設定をデバイスへ設定するための、拡張できる仕組みを開発者に提供します。用途に応じて、Wi-Fi ネットワークのプロビジョニングにそのまま使える一式の手段を提供し、iOS と Android のサンプルアプリケーションも付属します。開発者は、追加の設定データを送る要件に合わせて、デバイス側とスマートフォンアプリ側の実装を拡張できます。この実装の主な機能は、次のとおりです。

1. **拡張できるプロトコル**

プロトコルは柔軟で、開発者はプロビジョニングの過程で独自の設定を送れます。データの表現も、アプリケーションが決められます。

2. **トランスポートの柔軟性**

このプロトコルは、トランスポートとして Wi-Fi（SoftAP + HTTP サーバー）または Bluetooth LE 上で動作します。コマンドと応答のやりとりに対応するトランスポートであれば、ほかのトランスポートへの対応も容易に追加できます。

3. **セキュリティスキームの柔軟性**

プロビジョニングの過程でやり取りするデータを保護するには、用途ごとに異なるセキュリティスキームが必要になることがあります。WPA2 で保護した SoftAP や、「Just Works」セキュリティの Bluetooth LE で足りるアプリケーションもあります。トランスポートを安全でないとみなし、アプリケーションレベルのセキュリティを必要とするアプリケーションもあります。統一プロビジョニングのフレームワークでは、アプリケーションが適切と判断したセキュリティを選べます。

4. **コンパクトなデータ表現**

このプロトコルは、セッションの確立とネットワークのプロビジョニングのデータ表現に `Google Protobufs <https://developers.google.com/protocol-buffers/>`__ を使います。Protobufs はコンパクトなデータ表現を提供し、複数のプログラミング言語で、ネイティブな形式のままデータを解析できます。このデータ表現は、アプリケーション固有のデータには強制されません。開発者は、任意の表現を選べます。

典型的なプロビジョニングの手順
>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

.. seqdiag::
    :caption: 典型的なプロビジョニングの手順
    :align: center

    seqdiag typical-prov-process {
        activation = none;
        node_width = 80;
        node_height = 60;
        edge_length = 360;
        span_height = 5;
        default_shape = roundedbox;
        default_fontsize = 12;

        CLIENT  [label = "クライアント"];
        DEVICE  [label = "デバイス"];

        === 1. トランスポート固有の検出と接続 ===
        DEVICE -> CLIENT [label="何らかの形式のビーコン送信"];
        CLIENT -> DEVICE [label="クライアントが接続"];
        === 2. セッションの確立 ====
        CLIENT -> DEVICE [label="バージョン取得のリクエスト"];
        DEVICE -> CLIENT [label="バージョン取得のレスポンス"];
        CLIENT -> DEVICE [label="セッション確立のリクエスト"];
        DEVICE -> CLIENT [label="セッション確立のレスポンス"];
        CLIENT --> DEVICE;
        ... プロトコルに応じた、1 つまたは複数の手順 ...
        DEVICE --> CLIENT
        === 3. 設定 ===
        CLIENT --> DEVICE [label="アプリ固有の Set Config（任意）"];
        DEVICE --> CLIENT [label="Set Config の応答（任意）"];
        CLIENT -> DEVICE [label="Wi-Fi/Thread の SetConfig（SSID、Passphrase.../ThreadDataset）"];
        DEVICE -> CLIENT [label="Wi-Fi/Thread の SetConfig 応答"];
        CLIENT -> DEVICE [label="Wi-Fi/Thread の ApplyConfig コマンド"];
        DEVICE -> CLIENT [label="Wi-Fi/Thread の ApplyConfig 応答"];
        CLIENT -> DEVICE [label="Wi-Fi/Thread の GetStatus コマンド（繰り返し）"];
        DEVICE -> CLIENT [label="Wi-Fi/Thread の GetStatus 応答（繰り返し）"];
        === 4. 接続を閉じる ===
        DEVICE -> CLIENT [label="接続を閉じる"];
    }

トランスポートの選択
>>>>>>>>>>>>>>>>>>>>

統一プロビジョニングのサブシステムは、Wi-Fi（SoftAP + HTTP サーバー）と Bluetooth LE（GATT ベース）のトランスポート方式に対応しています。プロビジョニングに最適なトランスポートを選ぶときは、次の点を考慮してください。

1. Bluetooth LE ベースのトランスポートには、プロビジョニング中もデバイスとクライアントの通信チャネルを保ったままにできる利点があります。そのため、プロビジョニングの状況を確実にフィードバックできます。
2. Bluetooth LE ベースのプロビジョニングは、スマートフォンアプリでの使い勝手を良くします。Android と iOS のどちらでも、ユーザーがアプリの外へ出ることなく、アプリからデバイスを見つけて接続できます。
3. その一方で、Bluetooth LE トランスポートは実行時に約 110 KB のメモリを使います。プロビジョニングの完了後に Bluetooth LE や Bluetooth を使わない製品では、そのメモリのほとんどを回収してヒープへ戻せます。
4. SoftAP ベースのトランスポートは、相互運用性が高いです。ただし、次の点に注意してください。

    - デバイスは、SoftAP のホストと、設定済みの AP への接続に、同じ無線を使います。SoftAP と接続先の AP が別のチャネルになることがあり、その場合、スマートフォンは接続状態の更新を確実に受け取れないことがあります。

    - スマートフォン（クライアント）は、SoftAP へ接続するために、現在接続している AP から切断する必要があります。元のネットワークへ戻るのは、プロビジョニングが完了し、SoftAP を停止したあとです。

5. SoftAP トランスポートは、Wi-Fi の用途では、追加のメモリをあまり必要としません。
6. SoftAP ベースのプロビジョニングでは、iOS の場合、スマートフォンアプリのユーザーが ``設定`` を開き、デバイスがホストする Wi-Fi ネットワークへ接続する必要があります。検出（スキャン）と接続の API は、iOS アプリケーションからは使えません。

セキュリティの選択
>>>>>>>>>>>>>>>>>>

アプリケーションの開発者は、トランスポートや、その他の制約に応じて、セキュリティスキームを選ぶ必要があります。プロビジョニングのセキュリティでは、次の点を考慮してください。

1. クライアントからデバイスへ送る設定データと、その応答は、保護する必要があります。
2. クライアントは、接続先のデバイスを認証する必要があります。
3. デバイスの製造者は、セキュリティ対策として所持証明（PoP）を選べます。PoP はデバイスごとに異なる秘密で、プロビジョニングを行うクライアントに入力します。これにより、そのデバイスを所持するユーザーだけがプロビジョニングできます。

セキュリティスキームには 2 つの層があります。開発者は、要件に応じて、どちらか一方、または両方の組み合わせを選べます。

1. **トランスポートのセキュリティ**

SoftAP のプロビジョニングでは、デバイスごとに異なるパスフレーズで WPA2 保護を選べます。デバイスごとに異なるパスフレーズは、所持証明としても使えます。Bluetooth LE では、提供されるセキュリティの水準を評価したうえで、「Just Works」セキュリティをトランスポートレベルのセキュリティとして使えます。

2. **アプリケーションのセキュリティ**

統一プロビジョニングのサブシステムは、アプリケーションレベルのセキュリティ（`Security 1 スキーム`_）を提供します。アプリケーションがトランスポートレベルのセキュリティを使わない場合や、トランスポートレベルのセキュリティが用途に足りない場合に、PoP によってデータを保護し、認証します。

デバイスの検出
>>>>>>>>>>>>>>

アドバタイズとデバイスの検出は、アプリケーションに任されています。選んだプロトコルに応じて、スマートフォンアプリとデバイスのファームウェアは、適切なアドバタイズと検出の方法を選べます。

SoftAP + HTTP トランスポートでは、通常、デバイスがホストする AP の SSID（ネットワーク名）で検出できます。

Bluetooth LE トランスポートでは、デバイス名、アドバタイズに含めるプライマリサービス、またはその両方で検出できます。

アーキテクチャ
>>>>>>>>>>>>>>

次の図は、統一プロビジョニングのアーキテクチャです。

.. figure:: ../../../_static/unified_provisioning.png
    :align: center
    :alt: 統一プロビジョニングのアーキテクチャ

    統一プロビジョニングのアーキテクチャ

統一プロビジョニングは、セキュリティスキームとトランスポートの枠組みを提供する基盤の層、`protocomm <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/provisioning/protocomm.html>`__ （protocomm）に依存します。ネットワークプロビジョニング層は protocomm を使い、設定の適用とネットワーク状態の取得について、アプリケーションへ簡単なコールバックを提供します。これらのコールバックの実装は、アプリケーションが制御します。加えて、アプリケーションは protocomm を直接使い、独自のハンドラーを登録できます。

アプリケーションは protocomm のインスタンスを作り、特定のトランスポートと特定のセキュリティスキームへ対応付けます。protocomm の各トランスポートには「エンドポイント」という概念があります。これは、特定の種類の情報をやり取りする論理チャネルです。たとえば、セキュリティのハンドシェイクは、ネットワーク設定のエンドポイントとは別のエンドポイントで行います。各エンドポイントは文字列で識別します。トランスポートによって、エンドポイントの内部表現は変わります。SoftAP + HTTP トランスポートでは、エンドポイントは URI に対応します。Bluetooth LE では、エンドポイントは特定の UUID を持つ GATT キャラクタリスティックに対応します。開発者は独自のエンドポイントを作り、同じエンドポイントで送受信するデータのハンドラーを実装できます。

.. _provisioning_security_schemes:

セキュリティスキーム
>>>>>>>>>>>>>>>>>>>>

現在、統一プロビジョニングは次のセキュリティスキームに対応しています。

1. Security 0

セキュリティなし（暗号化なし）です。

2. Security 1

Curve25519 による鍵交換、共有鍵の導出、および AES256-CTR モードによるデータの暗号化です。次の 2 つのモードに対応します。

    a. 認可あり - 所持証明（PoP）の文字列を使い、セッションを認可し、共有鍵を導出します。

    b. 認可なし（PoP なし）- 鍵交換だけで共有鍵を導出します。

3. Security 2

SRP6a による共有鍵の導出と、AES256-GCM モードによるデータの暗号化です。

.. note::

    各セキュリティスキームは、プロジェクトの設定メニューで有効にする必要があります。詳細は、英語版の `Protocomm のセキュリティバージョンを有効にする <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/provisioning/protocomm.html#enabling-protocomm-security-version>`__ を参照してください。

Security 1 スキーム
>>>>>>>>>>>>>>>>>>>

Security 1 スキームの詳細は、次のシーケンス図のとおりです。

.. seqdiag::
    :caption: Security 1
    :align: center

    seqdiag security1 {
        activation = none;
        node_width = 80;
        node_height = 60;
        edge_length = 480;
        span_height = 5;
        default_shape = roundedbox;
        default_fontsize = 12;

        CLIENT  [label = "クライアント"];
        DEVICE  [label = "デバイス"];

        === Security 1 ===
        CLIENT -> CLIENT [label = "鍵ペアの\n生成", rightnote = "{cli_privkey, cli_pubkey} = curve25519_keygen()"];
        CLIENT -> DEVICE [label = "SessionCmd0(cli_pubkey)"];
        DEVICE -> DEVICE [label = "鍵ペアの\n生成", leftnote = "{dev_privkey, dev_pubkey} = curve25519_keygen()"];
        DEVICE -> DEVICE [label = "初期化\nベクトル", leftnote = "dev_rand = gen_16byte_random()"];
        DEVICE -> DEVICE [label = "共有鍵", leftnote = "shared_key(No PoP) = curve25519(dev_privkey, cli_pubkey) \nshared_key(with PoP) = curve25519(dev_privkey, cli_pubkey) ^ SHA256(pop)"];
        DEVICE -> CLIENT [label = "SessionResp0(dev_pubkey, dev_rand)"];
        CLIENT -> CLIENT [label = "共有鍵", rightnote = "shared_key(No PoP) = curve25519(cli_privkey, dev_pubkey)\nshared_key(with PoP) = curve25519(cli_privkey, dev_pubkey) ^ SHA256(pop)"];
        CLIENT -> CLIENT [label = "検証\nトークン", rightnote = "cli_verify = aes_ctr_enc(key=shared_key, data=dev_pubkey, nonce=dev_rand)"];
        CLIENT -> DEVICE [label = "SessionCmd1(cli_verify)"];
        DEVICE -> DEVICE [label = "クライアントの検証", leftnote = "check (dev_pubkey == aes_ctr_dec(cli_verify...)"];
        DEVICE -> DEVICE [label = "検証\nトークン", leftnote = "dev_verify = aes_ctr_enc(key=shared_key, data=cli_pubkey, nonce=(prev-context))"];
        DEVICE -> CLIENT [label = "SessionResp1(dev_verify)"];
        CLIENT -> CLIENT [label = "デバイスの検証", rightnote = "check (cli_pubkey == aes_ctr_dec(dev_verify...)"];
    }


Security 2 スキーム
>>>>>>>>>>>>>>>>>>>

Security 2 スキームは、Secure Remote Password（SRP6a）プロトコルに基づきます。`RFC 5054 <https://datatracker.ietf.org/doc/html/rfc5054>`__ を参照してください。

このプロトコルでは、識別用のユーザー名 ``I`` と平文のパスワード ``p`` を使って、ソルトとベリファイアをあらかじめ生成する必要があります。生成したソルトとベリファイアは、{IDF_TARGET_NAME} に保存します。

- パスワード ``p`` とユーザー名 ``I`` は、QR コードのシールなど、適切な方法で、スマートフォンアプリ（プロビジョニングを行う側）へ渡します。

Security 2 スキームの詳細は、次のシーケンス図のとおりです。

.. seqdiag::
    :caption: Security 2
    :align: center

    seqdiag security2 {
        activation = none;
        node_width = 80;
        node_height = 60;
        edge_length = 550;
        span_height = 5;
        default_shape = roundedbox;
        default_fontsize = 12;

        CLIENT  [label = "クライアント\n（スマートフォンアプリ）"];
        DEVICE  [label = "デバイス\n（ESP）"];

        === Security 2 ===
        CLIENT -> CLIENT [label = "鍵ペアの\n生成", rightnote = "a (cli_privkey) = 256 ビットの乱数,
        A (cli_pubkey) = g^a.
        g - 生成元、N - 大きな安全素数,
        すべての算術演算は法 N の整数環で行います。
        したがって、y^z のような表記はすべて、N を法とする y^z と読みます。"];
                CLIENT -> DEVICE [label = "SessionCmd0(cli_pubkey A, username I)"];
                DEVICE -> DEVICE [label = "ソルトと\nベリファイアの取得", leftnote = "ESP に保存されたソルトとベリファイアを取得します
        ソルト s = 256 ビットの乱数,
        ベリファイア v = g^x（x = H(s | I | p)）"];
                DEVICE -> DEVICE [label = "鍵ペアの\n生成", leftnote = "b (dev_privkey) = 256 ビットの乱数
        B(dev_pubkey) = k*v + g^b（k = H(N, g)）"];
                DEVICE -> DEVICE [label = "共有鍵", leftnote = "共有鍵 K = H(S)。ここで
        S = (A * v^u) ^ b
        u = H(A, B)"];
                DEVICE -> CLIENT [label = "SessionResp0(dev_pubkey B, dev_rand)"];
                CLIENT -> CLIENT [label = "共有鍵", rightnote = "shared_key(K) = H(S)。ここで
        S = (B - k*v) ^ (a + ux),
        u = H(A, B),
        k = H(N, g),
        v = g^x,
        x = H(s | I | p).

        "];
                CLIENT -> CLIENT [label = "検証\nトークン", rightnote = "client_proof M =  H[H(N) XOR H(g) | H(I) | s | A | B | K]"];
                CLIENT -> DEVICE [label = "SessionCmd1(client_proof M1)"];
                DEVICE -> DEVICE [label = "クライアントの検証", leftnote = "デバイスは M1 =  H[H(N) XOR H(g) | H(I) | s | A | B | K] を生成します
        デバイスは、この M1 をクライアントから受け取った M1 と照合します"];
                DEVICE -> DEVICE [label = "検証\nトークン", leftnote = "
        デバイスは device_proof M2 = H(A, M, K) を生成します"];
                DEVICE -> DEVICE [label = "初期化\nベクトル", leftnote = "dev_rand = gen_12byte_iv()
        この乱数は session_id（8 バイト）と counter（4 バイト）から作ります
        共有秘密を使い、データの暗号化と復号の AES-GCM 演算に使います"];
                DEVICE -> CLIENT [label = "SessionResp1(device_proof M2, dev_rand)"];
                CLIENT -> CLIENT [label = "デバイスの検証", rightnote = "クライアントはデバイス証明 M2 を M2 = H(A, M, K) として計算します
        クライアントは、この M2 をデバイスから受け取った M2 と照合します"];
    }


Security 2 の AES-GCM IV の扱い
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Security 2 スキームは、データの暗号化と復号に AES-GCM を使います。初期化ベクトル（IV）は、8 バイトのセッション ID と 4 バイトのカウンタからなり、合計 12 バイトです。カウンタは 1 から始まり、デバイスとクライアントの両方で、暗号化または復号を行うたびに加算します。

.. seqdiag::
    :caption: Security 2 の AES-GCM IV の扱い
    :align: center

    seqdiag security2_gcm {
        activation = none;
        node_width = 80;
        node_height = 60;
        edge_length = 550;
        span_height = 5;
        default_shape = roundedbox;
        default_fontsize = 12;

        CLIENT  [label = "クライアント\n（スマートフォンアプリ）"];
        DEVICE  [label = "デバイス\n（ESP）"];

        === Security 2 の AES-GCM IV の扱い ===
        DEVICE -> DEVICE [label = "IV の\n初期化", leftnote = "初期 IV = session_id（8 バイト）|| counter（4 バイト）
        session_id = 8 バイトの乱数
        counter = 0x1（ビッグエンディアンで格納）"];
        DEVICE -> CLIENT [label = "12 バイトの IV をクライアントへ送る（session_id || counter）"];
        CLIENT -> CLIENT [label = "IV の\n初期化", rightnote = "デバイスから受け取った値で初期 IV を設定します:
        - session_id（デバイスからの 8 バイト）
        - counter = 0x1"];
        CLIENT -> DEVICE [label = "初期 IV を使った最初の暗号化コマンド"];
        CLIENT -> CLIENT [label = "カウンタの\n加算", rightnote = "最初のコマンドのあと:
        - カウンタを 0x2 に加算します
        - 新しい IV = session_id || counter"];
        DEVICE -> DEVICE [label = "カウンタの\n加算", leftnote = "最初の応答の前:
        - カウンタを 0x2 に加算します
        - 新しい IV = session_id || counter"];
        DEVICE -> CLIENT [label = "更新した IV を使った暗号化応答"];
    }


サンプルコード
>>>>>>>>>>>>>>

API の説明と使用例のコードは、英語版の `protocomm <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/provisioning/protocomm.html>`__ と `network_provisioning <https://github.com/espressif/idf-extra-components/tree/master/network_provisioning>`__ を参照してください。

アプリケーションの実装例は、`プロビジョニングの例 <https://github.com/espressif/idf-extra-components/tree/master/network_provisioning/examples>`__ にあります。

プロビジョニングツール
>>>>>>>>>>>>>>>>>>>>>>

プロビジョニング用のアプリケーションは、ソースコードとともに、次のプラットフォーム向けに提供しています。

* Android:
    * `Play ストアの Bluetooth LE プロビジョニングアプリ <https://play.google.com/store/apps/details?id=com.espressif.provble>`__
    * `Play ストアの SoftAP プロビジョニングアプリ <https://play.google.com/store/apps/details?id=com.espressif.provsoftap>`__
    * GitHub 上のソースコード: `esp-idf-provisioning-android <https://github.com/espressif/esp-idf-provisioning-android>`__
* iOS:
    * `App Store の Bluetooth LE プロビジョニングアプリ <https://apps.apple.com/in/app/esp-ble-provisioning/id1473590141>`__
    * `App Store の SoftAP プロビジョニングアプリ <https://apps.apple.com/in/app/esp-softap-provisioning/id1474040630>`__
    * GitHub 上のソースコード: `esp-idf-provisioning-ios <https://github.com/espressif/esp-idf-provisioning-ios>`__
* Linux/macOS/Windows: プロビジョニング用の Python 製コマンドラインツール `esp_prov <https://github.com/espressif/idf-extra-components/tree/master/network_provisioning/tool/esp_prov>`__

スマートフォンアプリは単純な UI で、利用者向けです。コマンドラインのアプリケーションは、開発者のデバッグツールとして役立ちます。
