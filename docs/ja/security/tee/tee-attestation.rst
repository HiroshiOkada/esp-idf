:orphan:

アテステーション
================

:link_to_translation:`en:[English]`

概要
----

アテステーション （構成証明） は、暗号学的に保護されたトークンを通じて、デバイスに関する情報を外部の相手へ安全に提供する処理です。これにより IoT デバイス、特にユーザーインターフェースを持たないデバイスや遠隔地にあるデバイスは、アテステーション情報を提示することで、ネットワークや IoT プラットフォームに対して安全に自らを示せます。

そのため、デバイスはアテステーションサービスを使い、資格情報と動作状態に関する証拠を遠隔のリライングパーティー （Relying Party） へ伝えます。収集された情報は、エンティティアテステーショントークン （Entity Attestation Token、EAT） 形式にまとめられます。

安全性を確保するため、EAT は暗号学的に保護されます。遠隔のリライングパーティーは EAT の真正性を検証し、その内容に基づいてデバイスとやり取りするかどうかを判断できます。

.. note::

    - アテステーションへの対応は、``CONFIG_SECURE_TEE_ATTESTATION`` で切り替えられます （既定で有効です）。

    - アテステーションの署名鍵 （ ``CONFIG_SECURE_TEE_ATT_KEY_STR_ID`` で識別されます） は、TEE が排他的に所有します。TEE がこの鍵を生成すると、``SEC_STORAGE_FLAG_TEE_ONLY`` フラグが付けられ、セキュアサービスのインターフェースを通じた REE からのアクセスはすべて拒否されます。REE はこの鍵を署名に使えず、再生成も消去もできません。これにより、アテステーションの証拠に署名できるのは、常に TEE の内部だけになります。

    - さらに、予約された鍵 ID は、鍵がまだ存在しない段階から TEE の所有として扱われます。これにより、TEE がプロビジョニングする前に、REE が自分の鍵でその ID を先に占有することを防ぎます。鍵を NVS イメージの一部として事前にプロビジョニングする場合 （:doc:`セキュアストレージ <tee-sec-storage>` を参照）、:component_file:`esp_tee_sec_stg_keygen.py<esp_tee/scripts/esp_tee_sec_stg_keygen/esp_tee_sec_stg_keygen.py>` ツールの ``--tee-only`` フラグを付けて生成することが **必須** です。

アテステーションのフロー
------------------------

.. seqdiag::
    :caption: ESP-TEE のアテステーションフロー
    :align: center

    seqdiag tee_attestation {
        activation = none;
        node_width = 125;
        node_height = 60;
        edge_length = 275;
        default_shape = roundedbox;
        default_fontsize = 13;

        ET  [label = "エンティティ"];
        RP  [label = "リライングパーティー"];
        AS  [label = "アテステーションサービス"];

        === アテステーション ===
        RP -> ET [label = "アテステーション要求"];
        ET -> ET [label = "EAT の生成と\n署名", rightnote = "アテスター"];
        ET -> RP [label = "アテステーションの証拠"];
        RP -> AS [label = "アテステーションの証拠"];
        AS -> AS [label = "証拠の\n検証", rightnote = "検証者"];
        AS -> RP [label = "アテステーション結果"];
        RP -> ET [label = "リライングパーティーの判断"];
    }

#. リライングパーティーは、何らかのチャレンジまたはノンス （通常は乱数） を添えて、アテステーション要求 （AR） をデバイスの REE へ送ります。
#. デバイスの REE は、セキュアサービスコールのインターフェースを通じて、要求をデバイスの TEE アテステーションサービスへ転送します。
#. TEE は、EAT のクレーム表に示された関連するクレーム情報をすべて集め、アテステーションの証拠であるエンティティアテステーショントークン （EAT） を組み立てます。その後、クレームデータに対する署名を生成し、トークンへ付加します。
#. 証拠は、デバイスの REE とリライングパーティーを経由して、遠隔のアテステーションサービス （検証者） へ送り返されます。場合によっては、リライングパーティー自身がアテステーションサービスを兼ねることがあります。
#. アテステーションサービスは受け取った証拠を評価し、検証に成功すると、EAT のクレームデータを利用可能な参照値と比較します。
#. リライングパーティーは、アテステーションの結果とあらかじめ定めたポリシーに基づいて、デバイスの信頼性を判断します。その後、この判断をデバイスへ伝えます。

エンティティアテステーショントークン（EAT）
-------------------------------------------

エンティティアテステーショントークン （EAT） は、クレームを含み、暗号学的に署名された小さなデータの塊です。暗号学的な署名がトークンを保護するため、トークンを運ぶ手段自体がセキュリティを提供する必要はありません。

アテステーション要求がデバイスへ送られると、デバイスは次に示す既定の JSON 形式で EAT を生成します。トークンには、デバイス上のハードウェアとソフトウェアのエンティティに関する必要な情報がすべて含まれます。ここでは、アテステーション要求で示されたスロット ID を使い、TEE セキュアストレージの ECDSA 鍵ペアで EAT に署名します。EAT には、**圧縮された** ECDSA 公開鍵と、署名の ``R`` および ``S`` 成分が含まれます。

    .. figure:: ../../../_static/esp_tee/tee_attestation_evidence.png
        :align: center
        :scale: 75%
        :alt: ESP-TEE のアテステーションの証拠
        :figclass: align-center

        ESP-TEE: アテステーションの証拠

EAT: ヘッダー
^^^^^^^^^^^^^

.. list-table::
    :header-rows: 1
    :widths: 25 65 65
    :align: center

    * - **クレーム**
      - **説明**
      - **コメント**
    * - マジック
      - EAT の開始を示します
      -
    * - 暗号化アルゴリズム
      - EAT が暗号化されている場合に、暗号化アルゴリズムの詳細を示します
      -
    * - 署名アルゴリズム
      - EAT が署名されている場合に、署名アルゴリズムの詳細を示します
      - 現在は ``ecdsa_secp256r1_sha256`` のみ対応しています
    * - 鍵 ID
      - 暗号化と署名にデバイスが使う鍵を識別します
      - TEE セキュアストレージの鍵 ID （文字列）

EAT: クレーム表
^^^^^^^^^^^^^^^

.. list-table::
    :header-rows: 1
    :widths: 25 65 65
    :align: center

    * - **クレーム**
      - **説明**
      - **コメント**
    * - 認証チャレンジ
      - 呼び出し元がリプレイ攻撃を防ぐために渡すチャレンジデータです。通常は暗号学的なノンス （乱数）、またはノンスを含むデータのハッシュです。データのハッシュを使う場合、呼び出し元はハッシュ対象のデータにノンスを含め、リプレイ対策を保証する必要があります。
      -
    * - クライアント ID
      - リライングパーティーの識別情報
      -
    * - チップ ID
      - SoC のチップ識別子
      -
    * - UEID
      - 汎用エンティティ識別子 （Universal Entity Identifier）。工場で eFuse に焼き込まれます
      - デバイスの MAC アドレスと、eFuse の Optional Unique ID
    * - デバイス ID
      - デバイスの識別情報 （一意である必要があります）
      - デバイスの MAC アドレスの SHA256 ダイジェスト
    * - デバイスバージョン
      - eFuse から取得した SoC のハードウェアリビジョン
      -
    * - インスタンス ID
      - インスタンスの識別情報
      - アクティブなセッションについて、現在のセキュアストレージスロットから得た公開鍵のハッシュ （SHA256）
    * - 認証リファレンス
      - PSA 認証 ID
      -
    * - デバイス状態
      - 開発モード／量産モード
      -
    * - ソフトウェア測定
      - 動作中のファームウェアコンポーネントの詳細です。たとえばアプリのバージョン、ESP-IDF のバージョン、ダイジェストです。デバイス上のファームウェアごとに、この種類のエントリが EAT に 1 つ含まれます。
      -

EAT: ソフトウェア測定
^^^^^^^^^^^^^^^^^^^^^

.. list-table::
    :header-rows: 1
    :widths: 30 60 60
    :align: center

    * - **キー**
      - **説明**
      - **コメント**
    * - バージョン
      - エンティティのイメージバージョン
      - ブートローダーには適用されません
    * - ESP-IDF のバージョン
      -
      - ブートローダーには適用されません
    * - セキュアバージョン
      - ファームウェアのアンチロールバック用
      - REE アプリケーションにのみ適用されます
    * - ダイジェスト: 種類
      -
      - 現在は ``SHA256`` のみ対応しています
    * - ダイジェスト: 計算値
      -
      -
    * - ダイジェスト: 検証
      - 計算したダイジェストが、ファームウェアイメージに埋め込まれた値と一致するか
      -
    * - セキュアブートの署名検証状態
      -
      -
    * - セキュアパディングの状態
      -
      - 詳細は :ref:`セキュアパディング <secure_padding>` を参照してください。
    * - ダイジェスト: コードハッシュ
      - パッケージングのメタデータ （イメージヘッダー、アプリ記述子、チェックサム、付加されたダイジェスト） を除き、イメージのセグメントだけを対象にした SHA256
      - TEE にのみ適用されます。ホスト側ツール :component_file:`esp_tee/scripts/esp_tee_code_hash/esp_tee_code_hash.py` と一致します
    * - ダイジェスト: コードハッシュのバージョン
      - コードハッシュに使う定義のバージョン
      - TEE にのみ適用されます。``0`` はクレームが存在しないことを意味します

JSON 形式の EAT の例
^^^^^^^^^^^^^^^^^^^^

.. code-block:: JSON

  {
    "header": {
      "magic": "44fef7cc",
      "encr_alg": "",
      "sign_alg": "ecdsa_secp256r1_sha256",
      "key_id": "tee_att_key0"
    },
    "eat": {
      "auth_challenge":"dcb9b53143ad6b081dad1a05c7ebda4e314d388762215799cf24ed52e9387678",
      "client_id": 262974944,
      "chip_id": 13,
      "device_ver": 1,
      "ueid": {
        "mac": "d885ac67c978",
        "optional_id": "94fa4d7e305682714d48e7bbd710c961"
      },
      "device_id": "e8cddb2a7f9a5a7c61735d6dda26e4bd153c6d772a9be6f26bd321dfe25e0ac8",
      "instance_id": "1adba85e0df997fd961f25a9e312430cef162b5c69466cd5b172f1e65ac7360c",
      "psa_cert_ref": "0716053550477-10100",
      "device_status": 255,
      "sw_claims": {
        "tee": {
          "type": 1,
          "ver": "1.4.0~v6.3.0",
          "idf_ver": "v6.2-dev-3162-g9aa4f93857d",
          "secure_ver": 0,
          "secure_ver_efuse": 0,
          "part_chip_rev": {
            "min": 0,
            "max": 99
          },
          "part_digest": {
            "type": 0,
            "calc_digest": "f732e7f285b7de7ac3167a867711eddbf17a2a05513d35e41cd1ebf2e0958b2e",
            "digest_validated": true,
            "sign_verified": true,
            "secure_padding": true,
            "calc_code_hash": "33e9d223e4f861e9f7a9f5209ee27cd4f69894bcfcd76bd96bb90c98795a24cd",
            "code_hash_ver": 1
          }
        },
        "app": {
          "type": 2,
          "ver": "v0.1.0",
          "idf_ver": "v6.2-dev-3162-g9aa4f93857d",
          "secure_ver": 0,
          "secure_ver_efuse": 0,
          "part_chip_rev": {
            "min": 0,
            "max": 99
          },
          "part_digest": {
            "type": 0,
            "calc_digest": "21e114fd30b9234c501525990dfab71d00348c531bb64224feff9deb32e66f9f",
            "digest_validated": true,
            "sign_verified": true,
            "secure_padding": true
          }
        },
        "bootloader": {
          "type": 0,
          "ver": "",
          "idf_ver": "",
          "secure_ver": -1,
          "secure_ver_efuse": -1,
          "part_chip_rev": {
            "min": 0,
            "max": 99
          },
          "part_digest": {
            "type": 0,
            "calc_digest": "516148649a7f670b894391ded9d64a0e8604c5cec9a1eeb0014d2549cdaa4725",
            "digest_validated": true,
            "sign_verified": true
          }
        }
      }
    },
    "public_key": {
      "compressed": "02a45c6c94c4be7722bd2513f4ccbc4daa369747e6e96e0f9f7a2eba055dee6d46"
    },
    "sign": {
      "r": "37bcc8ed9c15a4712c18fe20b257992e5d9ec273b6261675f247667b4575495b",
      "s": "28ce15da73880f7d5ee303948769b197077208f1f242aaee448e9ed23f9085fa"
    }
  }

アプリケーション例
------------------

:example:`tee_attestation <security/tee/tee_attestation>` の例は、動作中のすべてのファームウェアコンポーネント （ブートローダー、TEE、REE アプリ） の検証詳細を含むエンティティアテステーショントークンを生成する方法を示します。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは、ESP-TEE に対応するチップの英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/security/tee/tee-attestation.html>`_
