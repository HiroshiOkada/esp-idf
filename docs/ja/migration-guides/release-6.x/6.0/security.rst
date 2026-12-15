セキュリティ
================

:link_to_translation:`en:[English]`

Mbed TLS
------------

**ESP-IDF v6.0** 以降、すでに非推奨だった mbedtls のヘッダーファイル（``esp32/aes.h``、``esp32/sha.h``、``esp32s2/aes.h``、``esp32s2/sha.h``、``esp32s2/gcm.h`` など）が削除されました。代わりに ``aes/esp_aes.h``、``sha/sha_core.h``、``aes/esp_aes_gcm.h`` を使ってください。

.. only:: SOC_SHA_SUPPORTED

    SHA モジュールのヘッダー ``sha/sha_dma.h`` と ``sha/sha_block.h`` も非推奨となり、削除されました。代わりに ``sha/sha_core.h`` をインクルードしてください。

PSA Crypto への移行
~~~~~~~~~~~~~~~~~~~~~~~

ESP-IDF v6.0 では、複数の ESP-IDF コンポーネントが、レガシーの Mbed TLS 暗号 API（たとえば ``mbedtls_sha*_*()``、``mbedtls_md*_*()`` など）の使用から、`PSA Crypto API <https://arm-software.github.io/psa-api/>`__ の使用へ移行しました。

この移行により、ESP-IDF は、PSA Crypto を主要な暗号インターフェースとする Mbed TLS v4.x に揃います。また、利用できる場合は PSA ドライバーを通じて、ESP-IDF のハードウェアアクセラレーションを使えるようになります。

Mbed TLS v4.0 への移行
^^^^^^^^^^^^^^^^^^^^^^^^^^

ESP-IDF v6.0 は Mbed TLS v4.0 に更新されます。ここでは **PSA Crypto が主要な暗号インターフェース** です（暗号は TF-PSA-Crypto が提供し、Mbed TLS は TLS と X.509 に焦点を当てます）。これは、Mbed TLS の暗号プリミティブ、TLS 設定、または Mbed TLS の内部／非公開宣言を直接使うアプリケーションに影響することがあります。

- **破壊的変更**: Mbed TLS v4.0 では、**ほとんどのレガシー暗号 API が削除され**、PSA Crypto が主要なインターフェースになりました。アプリケーションがレガシーの ``mbedtls_*`` 暗号プリミティブを直接使っている場合は、PSA Crypto API への移行が必要になることがあります。
- **破壊的変更**: 鍵や証明書の解析、TLS ハンドシェイクの開始などの間接的な操作を含め、あらゆる暗号操作の前に ``psa_crypto_init()`` を呼ぶ必要があります。ESP-IDF は通常の起動中に PSA を初期化します。ただし、通常の起動シーケンスより前に実行されるコードは、``psa_crypto_init()`` を明示的に呼ぶ必要があります。
- **破壊的変更**: ``esp_ecdsa_load_pubkey()``、``esp_ecdsa_privkey_load_mpi()``、``esp_ecdsa_privkey_load_pk_context()``、``esp_ecdsa_set_pk_context()``、``esp_ecdsa_tee_load_pubkey()``、``esp_ecdsa_tee_set_pk_context()`` は非推奨となり、削除されました。レガシーの ``esp_ecdsa_pk_conf_t`` 設定は、ハードウェアに裏付けられた ECDSA の不透明鍵を表す ``esp_ecdsa_opaque_key_t`` に置き換えられました。アプリケーションはこの構造体を埋め、``psa_import_key()`` でインポートできます。これにより、標準の PSA Crypto API を通じてすべての ECDSA 操作が可能になります。
- **破壊的変更**: 以前はアプリケーションが提供する RNG コールバック（``f_rng``、``p_rng``）を必要としていた API は、Mbed TLS v4.0 で代わりに PSA RNG を使うように変更されました。アプリケーションコードを新しいプロトタイプに更新してください（たとえば X.509 書き込み API、SSL cookie の設定、SSL チケットの設定）。
- **破壊的変更**: Mbed TLS v4.0 は、有限体 DHE に基づく鍵交換、前方秘匿性のない RSA 鍵交換、および静的 ECDH のサポートを削除するため、TLS 1.2 / DTLS 1.2 の相互運用性に影響することがあります。相手が削除されたスイートを要求する場合、TLS 接続は失敗することがあります。サーバーとクライアントの暗号スイート設定を、それに合わせて更新してください。
- **破壊的変更**: 250 ビット未満の楕円曲線（たとえば secp192r1/secp224r1）を使う証明書やピアは、証明書と TLS でサポートされなくなりました。
- **注意**:

  - Mbed TLS の非公開宣言（たとえば ``mbedtls/private/`` 以下のヘッダーや、``MBEDTLS_DECLARE_PRIVATE_IDENTIFIERS`` / ``MBEDTLS_ALLOW_PRIVATE_ACCESS`` で有効になる宣言）に依存しないようにしてください。このような非公開インターフェースは、予告なく変更されることがあります。
  - PSA Crypto への移行（TF-PSA-Crypto）は、有効な機能に応じてフラッシュのフットプリントが増えることがあります。参考値は次のとおりです。

    .. list-table::
       :header-rows: 1
       :widths: 30 15 15 15 10

       * - サンプル
         - PSA なしのビルド（バイト）
         - PSA 移行後（バイト）
         - 差分（バイト）
         - 差分（%）
       * - :example:`protocols/esp_http_client`
         - 609041
         - 646293
         - 37252
         - 5.76
       * - :example:`protocols/https_server`
         - 871021
         - 898717
         - 27696
         - 3.08
       * - :example:`protocols/http_server/simple`
         - 785825
         - 826909
         - 41084
         - 4.97

デフォルト設定の変更
^^^^^^^^^^^^^^^^^^^^^^^^

- 注意: ESP-IDF v6.0 のデフォルトの Mbed TLS 設定は、セキュリティとフットプリントのために厳格化されました。

  - ``MBEDTLS_ARIA_C`` はデフォルトで無効です。ARIA に依存するアプリケーションは、``menuconfig`` （Component config -> mbedTLS）で明示的に有効にするか、``components/mbedtls/config/mbedtls_preset_default.conf`` をカスタマイズする必要があります。
  - ``secp192r1`` のサポートはデフォルトで無効です。これは、証明書と TLS における 250 ビット未満の楕円曲線のサポート削除と一致します。アプリケーションが TLS や証明書の外でレガシー曲線のサポートをまだ必要とする場合は、明示的に有効にし（たとえば ``PSA_WANT_ECC_SECP_R1_192=1`` を定義する）、互換性を検証する必要があります。注意: このレガシーサポートは、次の ESP-IDF マイナーリリースで無効になる可能性があります。
- ``MBEDTLS_THREADING_C`` はデフォルトで有効です。これにより、PSA Crypto の鍵管理 API と ``psa_crypto_init()`` にスレッドセーフが提供されます。複数のスレッドから PSA Crypto を使う場合（たとえば、並行する TLS 接続、証明書操作、または異なるスレッドから暗号操作が呼ばれる可能性がある場面）は、この設定を有効のままにすることを推奨します。単一のスレッドからのみ PSA 関数を呼ぶアプリケーションは、この変更の影響を受けません。必要であれば、スレッドサポートを無効にできます。
- ``MBEDTLS_THREADING_PTHREAD`` はデフォルトで有効です。これにより、pthread プリミティブを使う Mbed TLS のスレッドサポートが有効になります。
- ``MBEDTLS_THREADING_ALT`` はデフォルトで無効です。これにより、代替のスレッドプリミティブを使う Mbed TLS のスレッドサポートが無効になります。

参考資料
^^^^^^^^^^^^

- `Mbed TLS 4.0 移行ガイド <https://github.com/Mbed-TLS/mbedtls/blob/mbedtls-4.0.0/docs/4.0-migration-guide.md>`_
- `TF-PSA-Crypto 1.0 移行ガイド <https://github.com/Mbed-TLS/TF-PSA-Crypto/blob/tf-psa-crypto-1.0.0/docs/1.0-migration-guide.md>`_
- `TF-PSA-Crypto の PSA 移行ノート <https://github.com/Mbed-TLS/TF-PSA-Crypto/blob/tf-psa-crypto-1.0.0/docs/psa-transition.md>`_

上流 Mbed TLS の PSA に関する注意
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

アプリケーションが以前アクセスしていた一部のデータ構造や内部実装は、PSA に裏付けられた Mbed TLS のバージョンでは利用できなくなりました。アプリケーションが Mbed TLS の内部状態（たとえば構造体フィールドとしてのエントロピー／DRBG コンテキスト）へ直接アクセスしていた場合は、サポートされる公開 API へ移行してください。

ESP-IDF における PSA 永続ストレージ（ITS）
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ESP-IDF は、NVS をバックエンドとする PSA 内部信頼ストレージ（ITS）の実装を提供します。そのため、ファイルシステムなしで PSA の永続ストレージを使えます。アプリケーションが PSA の永続鍵やストレージを使う場合は、初回使用前に NVS が利用可能で、初期化済みであることを確認してください。

削除された非推奨 API（Mbed TLS / 暗号）
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

次の非推奨関数は削除されました。

- :cpp:func:`esp_aes_encrypt`。代わりに :cpp:func:`esp_internal_aes_encrypt` を使ってください。
- :cpp:func:`esp_aes_decrypt`。代わりに :cpp:func:`esp_internal_aes_decrypt` を使ってください。
- :cpp:func:`esp_crypto_shared_gdma_start`。代わりに :cpp:func:`esp_crypto_shared_gdma_start_axi_ahb` を使ってください。

新しい AES 関数は、古い戻り値のない関数とは異なり、エラー処理を改善するためにエラーコードを返す点に注意してください。

.. only:: SOC_DIG_SIGN_SUPPORTED

    デジタル署名（DS）ペリフェラル
    ----------------------------------

    DS ペリフェラルは、レガシーの Mbed TLS RSA 署名／復号の代替実装ではなく、**PSA Crypto RSA DS ドライバー** を介して使われるようになりました。アプリケーションから見た流れ（セキュア証明書や NVS から DS コンテキストを取得し、ESP-TLS に渡すか、署名や復号に使う）は変わりません。内部実装だけが PSA ドライバーを使います。

    - **破壊的変更**: レガシーの DS 統合は削除され、PSA RSA DS ドライバーに置き換えられました。

    - **移行**:

      * **TLS（ESP-TLS）の場合:** ``CONFIG_ESP_TLS_USE_DS_PERIPHERAL`` を有効にし、:cpp:type:`esp_tls_cfg_t` の ``ds_data`` として ``esp_ds_data_ctx_t`` を渡してください。:doc:`ESP-TLS のドキュメント </api-reference/protocols/esp_tls>` の :ref:`digital-signature-with-esp-tls` を参照してください。
      * **直接使う場合（アプリケーションコードでの署名／復号）:** ``CONFIG_MBEDTLS_HARDWARE_RSA_DS_PERIPHERAL`` を有効にし、``PSA_KEY_LIFETIME_ESP_RSA_DS_VOLATILE`` を使って ``esp_rsa_ds_opaque_key_t`` を ``psa_import_key()`` でインポートしてから、``psa_sign_hash()`` または ``psa_asymmetric_decrypt()`` を使ってください。:doc:`デジタル署名（DS） </api-reference/peripherals/ds>` のドキュメントにある **PSA Crypto で DS を使う** の節を参照してください。

.. only:: SOC_HMAC_SUPPORTED

    HMAC ペリフェラル
    ---------------------

    HMAC ペリフェラルは、レガシーの :cpp:func:`esp_hmac_calculate` API ではなく、**PSA Crypto HMAC ドライバー** を介して使われるようになりました。アプリケーションは :cpp:type:`esp_hmac_opaque_key_t` 構造体を埋め、``PSA_KEY_LIFETIME_ESP_HMAC`` ライフタイム属性を使って :cpp:func:`psa_import_key` API でインポートします。その後、:cpp:func:`psa_mac_compute` API を使って HMAC を計算できます。

BluFi
---------

BluFi（BLE 経由の Wi-Fi プロビジョニング）は、ESP-IDF v6.0 における Mbed TLS v4.x / PSA Crypto への移行の影響を受けます。

- **破壊的変更**: BluFi プロトコルのバージョンが更新されました（``BTC_BluFi_SUB_VER`` が ``0x03`` から ``0x04`` に上がりました）。ESP-IDF の BluFi セキュリティネゴシエーション実装は、PSA Crypto を使うように移行しました（更新された ``examples/bluetooth/blufi`` の例を参照してください）。

- **影響**: 以前の BluFi 暗号／プロトコル実装に対してビルドされた既存の BluFi クライアントアプリケーション（たとえばモバイルアプリ）は、ESP-IDF v6.0 でビルドされたデバイスと相互運用できなくなることがあります。これは通常、プロビジョニング中の BluFi ネゴシエーションまたは接続の失敗として現れます。

- **必要な対応**: 両方を一緒に更新してください。

  - デバイスのファームウェアを ESP-IDF v6.0 に更新します。
  - BluFi クライアントアプリケーションを、ESP-IDF v6.0 が使う更新後の BluFi プロトコルとセキュリティネゴシエーションに互換なバージョンへ更新します。

ブートローダーサポート
--------------------------

**非推奨の API**

次の関数は非推奨になりました。

- :cpp:func:`esp_flash_encryption_enabled`。代わりに :cpp:func:`esp_efuse_is_flash_encryption_enabled` を使ってください。コンポーネントの依存関係は ``bootloader_support`` から ``efuse`` に変更されました。

**セキュアブートの ECDSA 曲線の選択**

- ESP-IDF v6.0 では、セキュアブートの ECDSA は NISTP256/NISTP384 を使う必要があります。
- レガシーの NISTP192 サポートは非推奨であり、``CONFIG_SECURE_BOOT_ECDSA_KEY_LEN_192_BITS`` で明示的に有効にした場合にのみ利用できます。
- レガシーの NISTP192 サポートは次の ESP-IDF リリースで無効になる可能性があるため、NISTP256/NISTP384 への移行を強く推奨します。

**削除された非推奨 API**

次の非推奨関数は削除されました。

- :cpp:func:`esp_secure_boot_verify_signature_block`。代わりに :cpp:func:`esp_secure_boot_verify_ecdsa_signature_block` を使ってください。

.. only:: SOC_HMAC_SUPPORTED

    NVS セキュリティプロバイダー
    --------------------------------

    - HMAC ペリフェラルを持ち、フラッシュ暗号化が有効な SoC で NVS 暗号化を有効にすると、フラッシュ暗号化ベースの方式ではなく、HMAC ベースの NVS 暗号化方式がデフォルトとして選ばれるようになりました。アプリケーションが以前フラッシュ暗号化ベースの方式を使っていた場合は、``menuconfig`` またはプロジェクトの ``sdkconfig`` で、NVS 暗号化方式を HMAC からフラッシュ暗号化へ手動で設定する必要があります（すなわち ``CONFIG_NVS_SEC_KEY_PROTECT_USING_FLASH_ENC=y`` を設定します）。

Mbed TLS v4.1 への移行
--------------------------

ブートローダーサポート
~~~~~~~~~~~~~~~~~~~~~~~~~~

- Mbed TLS 4.1 以降、レガシーの NISTP192 サポートは削除されました。
