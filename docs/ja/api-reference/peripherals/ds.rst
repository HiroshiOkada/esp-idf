RSA デジタル署名ペリフェラル（RSA_DS）
========================================

:link_to_translation:`en:[English]`

RSA デジタル署名ペリフェラル（RSA_DS）は、RSA に基づくメッセージ署名をハードウェアで加速します。事前に暗号化したパラメータから署名を計算します。パラメータは、鍵導出関数としての HMAC で暗号化されています。その HMAC は eFuse を入力鍵に使います。

.. only:: SOC_KEY_MANAGER_SUPPORTED

    {IDF_TARGET_NAME} では、RSA デジタル署名ペリフェラル（RSA_DS）は eFuse 鍵ブロックの代わりに Key Manager に置いた鍵も使えます。AES 暗号鍵は、種類 :cpp:enumerator:`ESP_KEY_MGR_DS_KEY` で Key Manager に直接配置できます。詳細は :ref:`key-manager` を参照してください。

計算はすべてハードウェアで行われるため、署名の計算中、ソフトウェアは RSA パラメータの復号鍵も HMAC 鍵導出関数の入力鍵も見ることはできません。

署名計算に関わるハードウェアと使うレジスタの詳細は、**{IDF_TARGET_NAME} Technical Reference Manual** > **RSA Digital Signature Peripheral (RSA_DS)** [`PDF <{IDF_TARGET_TRM_EN_URL}#digsig>`__] を参照してください。

秘密鍵パラメータ
----------------

RSA 署名の秘密鍵パラメータはフラッシュに保存します。不正なアクセスを防ぐため、AES で暗号化します。HMAC モジュールを鍵導出関数として使い、秘密鍵パラメータの AES 暗号鍵を計算します。その HMAC モジュールは、読み出し禁止にできる eFuse 鍵ブロックの鍵を使います。

署名計算を始めるとき、ソフトウェアが指定するのは、使う eFuse 鍵、対応する eFuse の key purpose、暗号化した RSA パラメータの場所、そしてメッセージだけです。

鍵の生成
--------

RSA_DS ペリフェラルを使う前に、HMAC 鍵と RSA 秘密鍵の両方を作って保存する必要があります。これは {IDF_TARGET_NAME} 上のソフトウェアで行うか、ホストで行います。このために ESP-IDF は、HMAC 鍵を設定する :cpp:func:`esp_efuse_write_block` と、RSA 秘密鍵パラメータを暗号化する :cpp:func:`esp_hmac_calculate` を提供します。

秘密鍵パラメータの計算と組み立て方は、**{IDF_TARGET_NAME} Technical Reference Manual** > **RSA Digital Signature Peripheral (RSA_DS)** [`PDF <{IDF_TARGET_TRM_EN_URL}#digsig>`__] にあります。

ESP-IDF での署名計算
--------------------

ワークフローと使うレジスタの詳細は、**{IDF_TARGET_NAME} Technical Reference Manual** > **RSA Digital Signature Peripheral (RSA_DS)** [`PDF <{IDF_TARGET_TRM_EN_URL}#digsig>`__] を参照してください。

デジタル署名を計算するには、次の 3 つを用意します。

#. HMAC の鍵として使う eFuse 鍵ブロックの ID
#. 暗号化した秘密鍵パラメータの場所
#. 署名するメッセージ

**低レベル API（平文の RSA）**

署名計算には時間がかかるため、ESP-IDF には 2 種類の API があります。1 つ目の :cpp:func:`esp_ds_sign` は、計算が終わるまで単にブロックします。計算中にソフトウェアがほかの処理をしたいときは、:cpp:func:`esp_ds_start_sign` を呼び、その後 :cpp:func:`esp_ds_is_busy` を定期的に呼んで完了を確認します。計算が終わったら :cpp:func:`esp_ds_finish_sign` を呼んで署名を受け取ります。

:cpp:func:`esp_ds_sign` と :cpp:func:`esp_ds_start_sign` は、RSA_DS ペリフェラルで平文の RSA 署名を計算します。TLS などで使うには、この署名を適切な形式（たとえば PKCS#1 v1.5 や PSS）に変換する必要があります。

.. note::

    これは RSA_DS の基本的な構成要素であり、メッセージ長は固定です。任意長のメッセージに署名するには、通常は実際のメッセージのハッシュを入力にし、必要な長さまでパディングします。

**PSA Crypto ドライバー**

RSA_DS ペリフェラルは **PSA Crypto RSA_DS ドライバー** としても公開されているため、署名（PKCS#1 v1.5 または PSS）と RSA 復号（PKCS#1 v1.5 または OAEP）に標準の PSA API を使えます。``CONFIG_MBEDTLS_HARDWARE_RSA_DS_PERIPHERAL`` を有効にしてください。RSA_DS ペリフェラルを ESP-TLS で使う方法（たとえば TLS クライアント認証）は、ESP-TLS の :ref:`digital-signature-with-esp-tls` を参照してください。

.. _configure-the-ds-peripheral:

TLS 接続のために RSA_DS ペリフェラルを構成する
----------------------------------------------

{IDF_TARGET_NAME} の RSA_DS ペリフェラルは、TLS 接続に使う前に構成する必要があります。構成は次の手順です。

1) ``Initialization Vector`` （IV）と呼ぶ 256 ビットの値を乱数で生成します。
2) ``HMAC_KEY`` と呼ぶ 256 ビットの値を乱数で生成します。
3) クライアントの秘密鍵（RSA）と、上の手順で生成したパラメータから、暗号化した秘密鍵パラメータを計算します。
4) 256 ビットの ``HMAC_KEY`` を eFuse に焼きます。この鍵は RSA_DS ペリフェラルだけが読めます。

詳細は **{IDF_TARGET_NAME} Technical Reference Manual** > **RSA Digital Signature Peripheral (RSA_DS)** [`PDF <{IDF_TARGET_TRM_EN_URL}#digsig>`__] を参照してください。

開発のために RSA_DS ペリフェラルを構成するには、`esp-secure-cert-tool <https://pypi.org/project/esp-secure-cert-tool>`_ を使えます。

構成のあとで得られた暗号化した秘密鍵パラメータは、フラッシュに保存します。アプリケーションはフラッシュから RSA_DS データを読む必要があります（たとえば `esp_secure_cert_mgr <https://github.com/espressif/esp_secure_cert_mgr>`_ コンポーネントの API。詳細は `コンポーネントの README <https://github.com/espressif/esp_secure_cert_mgr#readme>`_ を参照）。RSA_DS ペリフェラルを ESP-TLS で使う方法は :ref:`digital-signature-with-esp-tls` を参照してください。

PSA Crypto で RSA_DS を使う
---------------------------

アプリケーションコード（ESP-TLS の外）で署名や復号に RSA_DS ペリフェラルを使うには、``CONFIG_MBEDTLS_HARDWARE_RSA_DS_PERIPHERAL`` を有効にします。暗号化した鍵データ（:cpp:type:`esp_ds_data_t`）、eFuse 鍵ブロック ID、RSA 鍵長（ビット）を ``esp_ds_data_ctx_t`` に入れます。鍵を作るとき（たとえば :cpp:func:`esp_ds_encrypt_params` や RSA_DS のプロビジョニングツール）に、:cpp:type:`esp_ds_data_t` の ``rsa_length`` フィールドを設定してください。次にコンテキストを ``esp_rsa_ds_opaque_key_t`` で包み、``PSA_KEY_LIFETIME_ESP_RSA_DS_VOLATILE`` を使って PSA の不透明鍵としてインポートし、``psa_sign_hash()`` または ``psa_asymmetric_decrypt()`` を呼びます。

.. code-block:: c

    #include "psa/crypto.h"
    #include "psa_crypto_driver_esp_rsa_ds.h"

    // ds_ctx points to esp_ds_data_ctx_t (e.g. from secure cert or NVS)
    esp_ds_data_ctx_t *ds_ctx = ...;
    esp_rsa_ds_opaque_key_t rsa_ds_opaque_key = {
        .ds_data_ctx = ds_ctx,
    };

    psa_key_attributes_t attrs = PSA_KEY_ATTRIBUTES_INIT;
    psa_set_key_type(&attrs, PSA_KEY_TYPE_RSA_KEY_PAIR);
    psa_set_key_bits(&attrs, ds_ctx->rsa_length_bits);
    psa_set_key_usage_flags(&attrs, PSA_KEY_USAGE_SIGN_HASH);
    psa_set_key_algorithm(&attrs, PSA_ALG_RSA_PKCS1V15_SIGN(PSA_ALG_SHA_256));
    psa_set_key_lifetime(&attrs, PSA_KEY_LIFETIME_ESP_RSA_DS_VOLATILE);

    psa_key_id_t key_id;
    psa_status_t status = psa_import_key(&attrs,
                                         (const uint8_t *)&rsa_ds_opaque_key,
                                         sizeof(rsa_ds_opaque_key),
                                         &key_id);
    psa_reset_key_attributes(&attrs);
    if (status != PSA_SUCCESS) {
        // handle error
    }

    // Sign a hash (e.g. SHA-256 of your message)
    uint8_t hash[32] = { ... };
    uint8_t signature[256];
    size_t sig_len;
    status = psa_sign_hash(key_id, PSA_ALG_RSA_PKCS1V15_SIGN(PSA_ALG_SHA_256),
                           hash, sizeof(hash), signature, sizeof(signature), &sig_len);

    psa_destroy_key(key_id);

永続鍵と揮発性の RSA_DS PSA 鍵
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ドライバーは、RSA_DS 鍵について 2 種類の PSA 鍵ライフタイムに対応します。

- ``PSA_KEY_LIFETIME_ESP_RSA_DS_VOLATILE`` （上の例で使用）は、呼び出し側が渡した ``esp_ds_data_ctx_t`` と Key Manager の回復情報へのポインタだけを PSA 鍵スロットに保存します。参照先のバッファは :cpp:func:`psa_destroy_key` を呼ぶまで有効である必要があります。``esp_secure_cert_mgr`` 経由で mmap されたフラッシュに既にある :cpp:type:`esp_ds_data_t` （チップにより約 1200〜1600 バイト）のような大きなデータを、深くコピーせずに済みます。

- ``PSA_KEY_LIFETIME_ESP_RSA_DS`` （永続）は、:cpp:func:`psa_import_key` のときに暗号化した鍵材料を PSA 鍵スロットへ深くコピーし、残りの鍵属性と一緒に PSA が NVS へ保存します。:cpp:func:`psa_import_key` が戻ったあと、呼び出し側はインポート時のバッファを解放してかまいません。その後の :cpp:func:`psa_sign_hash` や :cpp:func:`psa_asymmetric_decrypt` は、NVS からバイト列を自動的に取り出します。再起動後も鍵を残し、起動のたびに外部ストレージから ``esp_ds_data_ctx_t`` を読み直したくないときに、このライフタイムを使います。

RSA_DS を使う SSL 相互認証の例
------------------------------

以前 ``examples/protocols/mqtt/ssl_ds`` にあった SSL 相互認証の例は、独立した `espressif/mqtt <https://components.espressif.com/components/espressif/mqtt>`__ コンポーネントに同梱されるようになりました。コンポーネントのドキュメントに従い、SSL RSA_DS の例を取得し、ESP-MQTT と一緒にビルドしてください。例は引き続き ``mqtt_client`` （ESP-MQTT が実装）を使い、相互認証 TLS で ``test.mosquitto.org`` に接続します。TLS 部分は ESP-TLS が扱います。

.. only:: SOC_KEY_MANAGER_SUPPORTED

    :cpp:member:`esp_ds_data_ctx_t::efuse_key_id` と :cpp:member:`esp_rsa_ds_opaque_key_t::key_recovery_info` の両方が設定されている場合、ESP-DS の PSA ドライバーは eFuse ベースの DS 鍵より Key Manager ベースの DS 鍵を優先します。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/ds.html>`_
