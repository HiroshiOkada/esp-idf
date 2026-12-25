Mbed TLS
========

:link_to_translation:`en:[English]`

`Mbed TLS <https://github.com/Mbed-TLS/mbedtls>`_ は、暗号プリミティブ、X.509 証明書の操作、SSL/TLS および DTLS プロトコルを実装する C ライブラリです。コードフットプリントが小さいため、組み込みシステムに適しています。

.. note::

    ESP-IDF は Mbed TLS の `フォーク <https://github.com/espressif/mbedtls>`_ を使用しており、バニラ Mbed TLS に対して、``bignum (MPI)`` や ``ECC`` など特定モジュールのハードウェアルーチン関連のパッチがいくつか含まれています。

Mbed TLS は次を提供し、TLS 1.2、TLS 1.3、DTLS 1.2 通信をサポートします。

- TCP/IP 通信関数: listen、connect、accept、read/write。
- SSL/TLS 通信関数: init、handshake、read/write。
- X.509 関数: CRT、CRL、鍵の扱い
- 乱数生成
- ハッシュ
- 暗号化/復号

.. note::

    Mbed TLS v3.x.x シリーズは TLS 1.2 と TLS 1.3 プロトコルのみをサポートします。SSL 3.0、TLS 1.0/1.1、DTLS 1.0 のサポートは削除（非推奨）されています。TLS 1.3 は Mbed TLS v3.6.0 リリースから完全にサポートされます。このリリースより前は一部機能が実験段階でした。詳細は `Mbed TLS ChangeLog <https://github.com/espressif/mbedtls/blob/master/ChangeLog>`_ を参照してください。

Mbed TLS ドキュメント
---------------------

Mbed TLS のドキュメントは、次の（上流の）リンクを参照してください。

- `API Reference`_
- `Knowledge Base`_

ESP-IDF における Mbed TLS サポート
----------------------------------

ESP-IDF の各ブランチで提供される Mbed TLS のバージョンについては、`こちら <https://github.com/espressif/mbedtls/wiki#mbed-tls-support-in-esp-idf>`__ にまとめられています。

.. note::

    Mbed TLS バージョン 2.x から 3.0 以降へ移行するには、`移行ガイド（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/migration-guides/release-5.x/5.0/protocols.html#mbed-tls>`_ を参照してください。

設定プリセット
^^^^^^^^^^^^^^

ESP-IDF は、Mbed TLS のプリセットベース設定システムを提供し、セットアップを簡素化し、用途別に最適化された出発点を与えます。このシステムは既存の手動設定と併用でき、menuconfig や追加の設定ファイルでさらにカスタマイズできるベースライン構成を提供します。

.. list-table::
    :header-rows: 1
    :widths: 15 25 35
    :align: center

    * - プリセット
      - 用途
      - 主な機能
    * - **Default**
      - 汎用アプリケーション
      - • TLS 1.2 と 1.3 のサポート
        • 証明書バンドル有効
        • ハードウェアアクセラレーション
        • 暗号スイートのフルサポート
    * - **Minimal**
      - リソース制約のあるアプリケーション
      - • TLS 1.2 クライアントのみ
        • RSA と PSK 鍵交換
        • AES-128 CBC/CTR モード
        • 基本的な X.509 解析
    * - **Bluetooth (BT)**
      - Bluetooth アプリケーション
      - • Bluetooth LE セキュリティ向けに最適化
        • ECC P-256 曲線のサポート
        • TLS オーバーヘッドの最小化
        • Bluetooth 固有のアルゴリズム

設定プリセットの使用
^^^^^^^^^^^^^^^^^^^^

プリセットは mbedTLS 設定の **出発点** です。そのまま使うことも、標準の ESP-IDF 設定方法でさらにカスタマイズすることもできます。

プリセット設定を使うには、``project()`` 呼び出しの **前に** 、プロジェクトの ``CMakeLists.txt`` に次の行を追加します。

.. code-block:: cmake

    # Include the default preset (recommended for most applications)
    list(APPEND sdkconfig_defaults $ENV{IDF_PATH}/components/mbedtls/config/mbedtls_preset_default.conf)

    # Or for resource-constrained applications
    list(APPEND sdkconfig_defaults $ENV{IDF_PATH}/components/mbedtls/config/mbedtls_preset_minimal.conf)

    # Or for Bluetooth applications
    list(APPEND sdkconfig_defaults $ENV{IDF_PATH}/components/mbedtls/config/mbedtls_preset_bt.conf)

    # Standard ESP-IDF project setup
    include($ENV{IDF_PATH}/tools/cmake/project.cmake)
    project(my_project)

.. note::

    プリセット構成は ``components/mbedtls/config/`` にあり、カスタマイズしたり、独自構成の出発点として使えます。

プリセット構成のカスタマイズ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

プリセットを適用したあと、次のいずれかの方法で設定をさらにカスタマイズできます。

**方法 1: menuconfig の使用（推奨）**

.. code-block:: bash

    # After applying a preset in CMakeLists.txt
    idf.py menuconfig

``Component Config`` > ``mbedTLS`` へ移動し、任意の設定を変更できます。変更はプリセットの既定値を上書きします。

**方法 2: 追加の設定ファイル**

プリセットと独自のカスタム設定を組み合わせるには、追加の設定ファイルを作成します。

.. code-block:: cmake

    # Use the minimal preset as a base, then add custom settings
    list(APPEND SDKCONFIG_DEFAULTS
        $ENV{IDF_PATH}/components/mbedtls/config/mbedtls_preset_minimal.conf
        ${CMAKE_CURRENT_SOURCE_DIR}/my_custom_mbedtls.conf
    )


手動設定からの移行
^^^^^^^^^^^^^^^^^^

プリセットシステムは手動設定を補完します。既に手動で mbedTLS を設定している場合:

**オプション 1: 既存の設定を維持**

現在の手動設定は、変更なしで引き続き動作します。

**オプション 2: プリセット + カスタマイズへ移行**

1. **ベースプリセットを選ぶ** — 現在の構成に最も近いもの。
2. ``CMakeLists.txt`` で **プリセットを適用** する。
3. **menuconfig** で要件に合わせて設定を調整する。
4. 機能が維持されることを **十分にテスト** する。

設定カテゴリ
^^^^^^^^^^^^

新しい mbedTLS 設定システムは、ナビゲーションしやすいよう論理カテゴリに整理されています。

**コア設定**
    メモリ割り当て、スレッド、デバッグオプションなど、mbedTLS の基本設定。

**TLS プロトコル設定**
    TLS/DTLS プロトコルバージョン、モード（クライアント/サーバー）、プロトコル固有の機能。

**対称暗号**
    ブロック暗号（AES、ARIA など）、暗号モード（CBC、GCM など）、対称暗号。

**非対称暗号**
    RSA、ECC、その他の公開鍵暗号アルゴリズム。

**ハッシュ関数**
    メッセージダイジェストアルゴリズム（SHA-256、SHA-512 など）と HMAC。

**ハードウェアアクセラレーション**
    暗号演算向けの ESP チップ固有ハードウェアアクセラレーション。

**証明書サポート**
    X.509 証明書の解析、検証、証明書バンドル管理。


PSA ITS カスタムストレージバックエンド
--------------------------------------

ESP-IDF の PSA Internal Trusted Storage （ITS）実装は、永続的な PSA Crypto 鍵の保存に既定で NVS をバックエンドとして使います。カスタムストレージバックエンド機能により、予約された PSA 鍵 ID 範囲をユーザー提供のストレージ実装へルーティングでき、その他の鍵は引き続き NVS を使います。

次のような場合に有用です。

- 特定の鍵を別のファイルシステム（FATFS、SPIFFS、littlefs）に保存する必要がある
- 鍵にハードウェア保護暗号化が必要（たとえば TEE セキュアストレージ経由）
- 鍵カテゴリごとに異なるストレージパーティションが必要

カスタムバックエンドの有効化
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

``menuconfig`` の ``Component Config`` > ``mbedTLS`` で機能を有効にします。

- ``CONFIG_MBEDTLS_PSA_ITS_CUSTOM_STORAGE_BACKEND``：カスタムストレージバックエンドを有効にします
- ``CONFIG_MBEDTLS_PSA_ITS_CUSTOM_BACKEND_UID_MIN``：カスタム鍵 ID 範囲の開始（既定 ``0x30000000``）
- ``CONFIG_MBEDTLS_PSA_ITS_CUSTOM_BACKEND_UID_MAX``：カスタム鍵 ID 範囲の終了（既定 ``0x3FFFFFFF``）

設定した範囲内の PSA 鍵 ID は登録されたバックエンドへルーティングされます。その他の鍵 ID（乱数シードなどの内部 PSA データを含む）は、引き続き既定の NVS バックエンドを使います。

カスタムバックエンドでは、``nvs_flash`` コンポーネントがビルドに含まれている必要があります。コンポーネント（たとえば ``main``）の ``REQUIRES`` または ``PRIV_REQUIRES`` に追加してください。``nvs_flash`` がないと、ビルドはエラーで失敗します。このオプションは Linux ターゲットでは使えません。

カスタムバックエンドの実装
^^^^^^^^^^^^^^^^^^^^^^^^^^

``esp_psa_its_custom_ops_t`` コールバック構造体を実装し、カスタム範囲の鍵で PSA Crypto を使う前に登録します。

.. code-block:: c

    #include "esp_psa_its.h"

    static psa_status_t my_set(void *ctx, const psa_storage_uid_t uid,
                               const uint32_t data_length, const void *p_data,
                               const psa_storage_create_flags_t create_flags)
    {
        /* Store the blob identified by uid */
    }

    static psa_status_t my_get(void *ctx, const psa_storage_uid_t uid,
                               const uint32_t data_offset, const uint32_t data_length,
                               void *p_data, size_t *p_data_length)
    {
        /* Retrieve the blob identified by uid */
    }

    static psa_status_t my_get_info(void *ctx, const psa_storage_uid_t uid,
                                    struct psa_storage_info_t *p_info)
    {
        /* Return size and flags for the blob identified by uid */
    }

    static psa_status_t my_remove(void *ctx, const psa_storage_uid_t uid)
    {
        /* Delete the blob identified by uid */
    }

    static esp_psa_its_custom_ops_t my_ops = {
        .set      = my_set,
        .get      = my_get,
        .get_info = my_get_info,
        .remove   = my_remove,
        .ctx      = NULL,  /* optional user context */
    };

    /* Register before using PSA keys in the custom range */
    esp_psa_its_register_custom_backend(&my_ops);

コールバックのシグネチャは PSA ITS API と同型です。各コールバックは生の ``psa_storage_uid_t`` （文字列ではない）を受け取り、数値鍵 ID に基づくルーティング判断ができます。``ctx`` ポインタはすべてのコールバックの第 1 引数として渡されます。

.. note::

    永続鍵だけが ITS 層を通ります。PSA では永続鍵に ``psa_set_key_id()`` が必要なため、アプリケーションは常に割り当てる鍵 ID を制御し、したがってどの範囲に入るかも制御できます。

    バックエンド実装は、必要に応じて ``psa_storage_create_flags_t`` の意味を適用する責任があります。

PSA 鍵 BLOB 形式の扱い
^^^^^^^^^^^^^^^^^^^^^^

``psa_its_set()`` / ``psa_its_get()`` を流れるバイトストリームは、Mbed TLS の `storage specification <https://github.com/Mbed-TLS/TF-PSA-Crypto/blob/development/docs/architecture/mbed-crypto-storage-specification.md>`__ に記載の PSA 永続鍵 BLOB 形式です。BLOB をそのまま保存するバックエンドは中身を見る必要はありません。書き込み時にヘッダーを除去する（容量節約）、読み込み時に BLOB を合成する（事前プロビジョニング済みハードウェア鍵を公開するなど）バックエンドは、自分で構築または解析する必要があります。

ESP-IDF は ``esp_psa_key_file.h`` に次の 2 つのヘルパーを提供します。

- :cpp:func:`esp_psa_key_file_pack` — ``psa_key_attributes_t`` 構造体と生の鍵素材バイトから鍵 BLOB を組み立てます。
- :cpp:func:`esp_psa_key_file_unpack` — 鍵 BLOB を属性と鍵素材セクションへのポインタへ解析します。
- :cpp:func:`esp_psa_key_file_size` — 与えられた素材長に対する BLOB 全体のサイズを返します。

これらのヘルパーは文書化されたバイトレイアウトを直接実装し、Mbed TLS の内部関数には依存しません。たとえば、内側の鍵バイトだけを保存するバックエンドは、読み込み時に BLOB を再構築できます。

.. code-block:: c

    #include "esp_psa_key_file.h"

    psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;
    psa_set_key_lifetime(&attr, PSA_KEY_LIFETIME_PERSISTENT);
    psa_set_key_type(&attr, PSA_KEY_TYPE_AES);
    psa_set_key_bits(&attr, key_data_len * 8);
    psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_ENCRYPT | PSA_KEY_USAGE_DECRYPT);
    psa_set_key_algorithm(&attr, PSA_ALG_CBC_NO_PADDING);

    size_t blob_size = esp_psa_key_file_size(key_data_len);
    uint8_t *blob = calloc(1, blob_size);
    size_t written = 0;
    esp_psa_key_file_pack(&attr, key_data, key_data_len, blob, blob_size, &written);
    /* blob now holds the full PSA persistent key file; copy the requested
     * window into p_data per psa_its_get()'s offset/length arguments. */

カスタム NVS 名前空間をカスタムバックエンドとして使う完全な動作例は、:example:`security/psa_its_custom_backend` を参照してください。

アプリケーション例
--------------------

ESP-IDF の例は、一般的な TLS 機能へアクセスする簡略化 API である :doc:`/api-reference/protocols/esp_tls` を使用しています。

詳細は、例 :example:`protocols/https_server/simple` （簡単な HTTPS サーバー）と :example:`protocols/https_request` （HTTPS リクエストの送信）を参照してください。

Mbed TLS API を直接使う場合は、例 :example:`protocols/https_mbedtls` を参照してください。この例は、検証用の証明書バンドルでセキュアソケットをセットアップし、Mbed TLS で HTTPS 接続を確立する方法を示します。

例 :example:`protocols/smtp_client` は、Mbed TLS API で STARTTLS を使い SMTP 経由でメール（添付ファイルを含む）を送信します。


重要な設定オプション
--------------------

Mbed TLS 設定システムはプリセット構成をサポートします。``Component Config`` > ``mbedTLS`` で設定できる主要なオプションを以下に示します。設定オプションの一覧全体は menuconfig の mbedTLS 関連項目を参照してください。一例として ``CONFIG_MBEDTLS_MEM_ALLOC_MODE`` があります。

**コア設定:**

.. list::

    :SOC_SHA_SUPPORTED: - ``CONFIG_MBEDTLS_HARDWARE_SHA``: ハードウェア SHA アクセラレーションのサポート
    :SOC_AES_SUPPORTED: - ``CONFIG_MBEDTLS_HARDWARE_AES``: ハードウェア AES アクセラレーションのサポート
    :SOC_MPI_SUPPORTED: - ``CONFIG_MBEDTLS_HARDWARE_MPI``: ハードウェア MPI （bignum）アクセラレーションのサポート
    :SOC_ECC_SUPPORTED: - ``CONFIG_MBEDTLS_HARDWARE_ECC``: ハードウェア ECC アクセラレーションのサポート
    - ``CONFIG_MBEDTLS_MEM_ALLOC_MODE``: メモリ割り当て戦略（Internal/External/Custom）
    - ``CONFIG_MBEDTLS_ASYMMETRIC_CONTENT_LEN``: メモリ最適化のための非対称 in/out フラグメント長
    - ``CONFIG_MBEDTLS_DYNAMIC_BUFFER``: 動的 TX/RX バッファ割り当てを有効にします
    - ``CONFIG_MBEDTLS_DEBUG``: mbedTLS デバッグを有効にします（デバッグに有用）

**TLS プロトコル設定:**

.. list::

    - ``CONFIG_MBEDTLS_TLS_ENABLED``: TLS プロトコルサポートを有効にします
    - ``CONFIG_MBEDTLS_SSL_PROTO_TLS1_2``: TLS 1.2 のサポート（推奨）
    - ``CONFIG_MBEDTLS_SSL_PROTO_TLS1_3``: TLS 1.3 のサポート（最新標準）
    - ``CONFIG_MBEDTLS_SSL_PROTO_DTLS``: DTLS （UDP ベース TLS）のサポート
    - ``CONFIG_MBEDTLS_CLIENT_SSL_SESSION_TICKETS``: TLS セッション再開（クライアントセッションチケット）のサポート
    - ``CONFIG_MBEDTLS_SERVER_SSL_SESSION_TICKETS``: TLS セッション再開（サーバーセッションチケット）のサポート
    - ``CONFIG_MBEDTLS_SSL_ALPN``: Application Layer Protocol Negotiation のサポート
    - ``CONFIG_MBEDTLS_SSL_SERVER_NAME_INDICATION``: Server Name Indication （SNI）のサポート

**証明書サポート:**

.. list::

    - ``CONFIG_MBEDTLS_CERTIFICATE_BUNDLE``: 信頼済みルート証明書バンドルのサポート（詳細: :doc:`/api-reference/protocols/esp_crt_bundle`）
    - ``CONFIG_MBEDTLS_X509_USE_C``: X.509 証明書サポートを有効にします
    - ``CONFIG_MBEDTLS_PEM_PARSE_C``: PEM 形式証明書の読み取りと解析
    - ``CONFIG_MBEDTLS_PEM_WRITE_C``: PEM 形式証明書の書き込み
    - ``CONFIG_MBEDTLS_X509_CRT_PARSE_C``: X.509 証明書の解析
    - ``CONFIG_MBEDTLS_X509_CRL_PARSE_C``: X.509 証明書失効リストの解析

**暗号アルゴリズム:**

.. list::

    - ``CONFIG_MBEDTLS_AES_C``: AES ブロック暗号のサポート
    - ``CONFIG_MBEDTLS_RSA_C``: RSA 公開鍵暗号
    - ``CONFIG_MBEDTLS_ECP_C``: 楕円曲線暗号のサポート
    - ``CONFIG_MBEDTLS_ECDSA_C``: 楕円曲線デジタル署名アルゴリズム
    - ``CONFIG_MBEDTLS_ECDH_C``: 楕円曲線 Diffie-Hellman 鍵交換
    - ``CONFIG_MBEDTLS_SHA256_C``: SHA-256 ハッシュ関数
    - ``CONFIG_MBEDTLS_SHA512_C``: SHA-512 ハッシュ関数
    - ``CONFIG_MBEDTLS_GCM_C``: 認証付き暗号の Galois/Counter モード

.. note::

    新しい設定構造は、「コア設定」「TLS プロトコル設定」「対称暗号」「非対称暗号」「ハッシュ関数」「ハードウェアアクセラレーション」などのカテゴリで整理され、ナビゲーションと設定管理がしやすくなっています。

mbedTLS のデバッグ
^^^^^^^^^^^^^^^^^^

デバッグを有効にするには、次の設定を追加します。

.. code-block:: kconfig

    CONFIG_MBEDTLS_DEBUG=y
    CONFIG_MBEDTLS_DEBUG_LEVEL=3
    CONFIG_LOG_DEFAULT_LEVEL_DEBUG=y

性能の最適化
^^^^^^^^^^^^

最適な性能のため、利用可能な場合は **ハードウェアアクセラレーションを有効** にしてください。

.. code-block:: kconfig

    CONFIG_MBEDTLS_HARDWARE_AES=y
    CONFIG_MBEDTLS_HARDWARE_SHA=y
    CONFIG_MBEDTLS_HARDWARE_MPI=y
    CONFIG_MBEDTLS_HARDWARE_ECC=y

性能とメモリの調整
------------------

.. _reducing_ram_usage_mbedtls:

ヒープ使用量の削減
^^^^^^^^^^^^^^^^^^

次の表は、:example:`protocols/https_request` の例（サーバー検証有効）を Mbed TLS を SSL/TLS ライブラリとして実行したとき、各種設定での典型的なメモリ使用量を示します。

.. list-table::
    :header-rows: 1
    :widths: 25 60 30
    :align: center

    * - Mbed TLS テスト
      - 関連する設定
      - ヒープ使用量（概算）
    * - Default
      - NA
      - 42196 B
    * - Enable SSL Dynamic Buffer Length
      - ``CONFIG_MBEDTLS_SSL_VARIABLE_BUFFER_LENGTH``
      -  42120 B
    * - Disable Keep Peer Certificate
      - ``CONFIG_MBEDTLS_SSL_KEEP_PEER_CERTIFICATE``
      - 38533 B
    * - Enable Dynamic TX/RX Buffer
      - ``CONFIG_MBEDTLS_DYNAMIC_BUFFER``
        ``CONFIG_MBEDTLS_DYNAMIC_FREE_CONFIG_DATA``
        ``CONFIG_MBEDTLS_DYNAMIC_FREE_CA_CERT``
      - 22013 B

.. note::

    これらの値は、設定オプションや Mbed TLS のバージョン変更に伴い変わることがあります。

.. note::

    ``CONFIG_MBEDTLS_CERTIFICATE_BUNDLE_CROSS_SIGNED_VERIFY`` は既定で有効です。相互署名証明書チェーンが不要な場合、無効にすると TLS ハンドシェイク中のピークヒープ使用量が約 1 KB 減りますが、フラッシュ上の証明書バンドルは大きくなります。詳細は :doc:`/api-reference/protocols/esp_crt_bundle` を参照してください。


バイナリサイズの削減
^^^^^^^^^^^^^^^^^^^^

``Component Config`` > ``mbedTLS`` では、既定で多くの Mbed TLS 機能が有効です。不要であれば無効にしてコードサイズを節約できます。詳細は :ref:`MbedTLS の機能 <minimizing_binary_mbedtls>` のドキュメントを参照してください。


.. _`API Reference`: https://mbed-tls.readthedocs.io/projects/api/en/v4.1.2/
.. _`Knowledge Base`: https://mbed-tls.readthedocs.io/en/latest/kb/
