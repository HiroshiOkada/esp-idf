HMAC
====

:link_to_translation:`en:[English]`

ハッシュベースのメッセージ認証符号（HMAC）は、事前共有鍵でメッセージの真正性と完全性を確かめる認証方式です。このモジュールは、eFuse ブロックに焼かれた鍵を使い、SHA256-HMAC の生成をハードウェアで加速します。

アプリケーションの流れと HMAC の計算手順の詳細は、**{IDF_TARGET_NAME} Technical Reference Manual** > **HMAC Accelerator (HMAC)** [`PDF <{IDF_TARGET_TRM_EN_URL}#hmac>`__] を参照してください。

一般的な使い方
--------------

当事者 A と B が、互いに送るメッセージの真正性と完全性を確かめたいとします。メッセージを送り始める前に、安全な経路で秘密鍵を交換する必要があります。

A のメッセージを確かめるとき、B は次のようにします。

- A は送りたいメッセージの HMAC を計算します。
- A はメッセージと HMAC を B に送ります。
- B は受け取ったメッセージの HMAC を自分で計算します。
- B は受け取った HMAC と計算した HMAC が一致するかを確認します。

一致すれば、そのメッセージは真正です。

ただし HMAC の用途はこれに限りません。HMAC に対応したチャレンジレスポンスプロトコルや、後述するほかのセキュリティモジュールへの鍵入力にも使えます。

{IDF_TARGET_NAME} の HMAC
-------------------------

{IDF_TARGET_NAME} では、HMAC モジュールは eFuse に焼かれた秘密鍵で動作します。

.. only:: SOC_KEY_MANAGER_SUPPORTED

    {IDF_TARGET_NAME} では、HMAC モジュールは Key Manager に秘密鍵を置くこともできます。詳細は :ref:`key-manager` を参照してください。

この鍵は、暗号モジュール以外のリソースからまったく読めないようにでき、鍵の漏えいを避けられます。

.. only:: SOC_DIG_SIGN_SUPPORTED

    さらに {IDF_TARGET_NAME} の HMAC モジュールには、3 つの使い方があります。

    #. ソフトウェアが使う HMAC を生成する
    #. RSA デジタル署名ペリフェラル（RSA_DS）の鍵として HMAC を使う
    #. ソフト無効化された JTAG インターフェースを有効にするために HMAC を使う

    1 つ目を **Upstream** モード、後の 2 つを **Downstream** モードと呼びます。

.. only:: not SOC_DIG_SIGN_SUPPORTED

    さらに {IDF_TARGET_NAME} の HMAC モジュールには、2 つの使い方があります。

    #. ソフトウェアが使う HMAC を生成する
    #. ソフト無効化された JTAG インターフェースを有効にするために HMAC を使う

    1 つ目を **Upstream** モード、2 つ目を **Downstream** モードと呼びます。

HMAC 用の eFuse 鍵
^^^^^^^^^^^^^^^^^^^

HMAC モジュールの鍵には、物理 eFuse ブロック 4 から 9 の 6 つを使えます。API の列挙 :cpp:enum:`hmac_key_id_t` は、これらを ``HMAC_KEY0`` から ``HMAC_KEY5`` に対応付けます。

各鍵には **key purpose** という eFuse パラメータがあり、その鍵をどの HMAC の使い方（後述）に使えるかが決まります。

.. only:: SOC_DIG_SIGN_SUPPORTED

    .. list-table::
       :widths: 15 70
       :header-rows: 1

       * - Key Purpose
         - 用途
       * - 8
         - ソフトウェアが使う HMAC を生成する
       * - 7
         - RSA デジタル署名ペリフェラル（RSA_DS）の鍵として HMAC を使う
       * - 6
         - ソフト無効化された JTAG インターフェースを有効にするために HMAC を使う
       * - 5
         - RSA_DS モジュールの鍵としても、JTAG の有効化としても HMAC を使う

.. only:: not SOC_DIG_SIGN_SUPPORTED

    .. list-table::
       :widths: 15 70
       :header-rows: 1

       * - Key Purpose
         - 用途
       * - 8
         - ソフトウェアが使う HMAC を生成する
       * - 5, 6
         - ソフト無効化された JTAG インターフェースを有効にするために HMAC を使う（HMAC Downstream モード）

これは、鍵が当初の意図と違う機能に使われるのを防ぐためです。

HMAC を計算するには、ソフトウェアが秘密鍵の入った鍵ブロックの ID と **key purpose** を渡します（**{IDF_TARGET_NAME} Technical Reference Manual** > **eFuse Controller (eFuse)** [`PDF <{IDF_TARGET_TRM_EN_URL}#efuse>`__] を参照）。

HMAC 鍵の計算の前に、HMAC モジュールは渡された鍵ブロックの purpose を調べます。ID で指定した鍵ブロックの eFuse に保存された purpose と、渡した purpose が一致するときだけ計算が進みます。

ソフトウェア向けの HMAC 生成
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

key purpose の値: 8

この場合、HMAC はソフトウェアに渡されます。たとえばメッセージの認証に使います。

HMAC を計算する API は :cpp:func:`psa_mac_compute` です。秘密が入った eFuse 鍵ブロックを参照し、purpose が Upstream モードである不透明な PSA 鍵を渡します。

.. only:: SOC_DIG_SIGN_SUPPORTED

    RSA デジタル署名向けの HMAC
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    key purpose の値: 7, 5

    HMAC は、RSA デジタル署名モジュールが使う秘密鍵パラメータを復号するための鍵導出関数として使えます。この場合、ハードウェアは決まったメッセージを使います。HMAC 側では eFuse 鍵ブロックと purpose を渡すだけでよく、RSA デジタル署名コンポーネントには別のパラメータが必要です。

    鍵も実際の HMAC も、HMAC モジュールと RSA_DS コンポーネントの外には出ません。HMAC の計算と RSA_DS コンポーネントへの引き渡しは内部で行われます。

    詳細は **{IDF_TARGET_NAME} Technical Reference Manual** > **RSA Digital Signature Peripheral (RSA_DS)** [`PDF <{IDF_TARGET_TRM_EN_URL}#digsig>`__] を参照してください。

.. _hmac_for_enabling_jtag:

JTAG を有効にするための HMAC
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

key purpose の値: 6, 5

3 つ目の使い方は、以前にソフト無効化された JTAG を有効にするための鍵として HMAC を使うことです。

JTAG を再び有効にする手順は次のとおりです。

**段階 1: 準備**

1. JTAG の再有効化に使う 256 ビットの HMAC 秘密鍵を生成します。
2. key purpose を HMAC_DOWN_ALL (5) または HMAC_DOWN_JTAG (6) にして、その鍵を eFuse ブロックへ書きます。ファームウェアの ``esp_efuse_write_key()`` か、ホストの ``idf.py efuse-burn-key`` を使えます。
3. ``esp_efuse_set_read_protect()`` で eFuse 鍵ブロックを読み出し禁止にし、ソフトウェアが値を読み戻せないようにします。
4. {IDF_TARGET_NAME} の ``soft JTAG disable`` ビットを焼きます。正しい鍵の値をソフトウェアが渡さない限り、JTAG は恒久的に無効になります。

.. only:: esp32s2

    .. note::

        {IDF_TARGET_NAME} の ``soft JTAG disable`` ビットを焼くには、API **esp_efuse_write_field_bit(ESP_EFUSE_SOFT_DIS_JTAG)** を使えます。

.. only:: not esp32s2

    .. note::

        {IDF_TARGET_NAME} の ``soft JTAG disable`` ビットを焼くには、API **esp_efuse_write_field_cnt(ESP_EFUSE_SOFT_DIS_JTAG, ESP_EFUSE_SOFT_DIS_JTAG[0]->bit_count)** を使えます。

.. only:: esp32s2 or esp32s3

    .. note::

        ``HARD_DIS_JTAG`` eFuse がセットされていると、JTAG は恒久的に無効なため ``SOFT_DIS_JTAG`` は働きません。

.. only:: not esp32s2 and not esp32s3

    .. note::

        ``DIS_PAD_JTAG`` eFuse がセットされていると、JTAG は恒久的に無効なため ``SOFT_DIS_JTAG`` は働きません。

JTAG を有効にする

1. JTAG を再び有効にする鍵は、eFuse の秘密鍵と、メッセージとしての 32 バイトの ``0x00`` を入力にした HMAC-SHA256 の出力です。
2. ファームウェアから :cpp:func:`esp_hmac_jtag_enable` を呼ぶとき、この鍵の値を渡します。
3. ファームウェアで JTAG を再び無効にするには、システムをリセットするか :cpp:func:`esp_hmac_jtag_disable` を呼びます。

ソフト無効化と再有効化の一連の流れは :example:`security/hmac_soft_jtag` を参照してください。この例は、HMAC 鍵の生成、eFuse への焼き込み、鍵からのトークンデータ作成を含め、ソフト無効化された JTAG インターフェースを HMAC で再び有効にする方法を示します。

詳細は **{IDF_TARGET_NAME} Technical Reference Manual** > **HMAC Accelerator (HMAC)** [`PDF <{IDF_TARGET_TRM_EN_URL}#hmac>`__] を参照してください。

アプリケーションの概略
----------------------

次のコードは、eFuse 鍵を設定し、ソフトウェア用途の HMAC を計算する流れの概略です。

eFuse に HMAC 鍵を保存する:

``esp_efuse_write_key`` で、eFuse の物理鍵ブロック 4 を purpose と一緒に HMAC モジュール用に設定します。``ESP_EFUSE_KEY_PURPOSE_HMAC_UP`` (8) は、この鍵をソフトウェア用途の HMAC 生成にだけ使えることを意味します。

.. code-block:: c

    #include "esp_efuse.h"

    const uint8_t key_data[32] = { ... };

    esp_err_t status = esp_efuse_write_key(EFUSE_BLK_KEY4,
                        ESP_EFUSE_KEY_PURPOSE_HMAC_UP,
                        key_data, sizeof(key_data));

    if (status == ESP_OK) {
        // written key
    } else {
        // writing key failed, maybe written already
    }

保存した鍵で、PSA Crypto API からソフトウェア用途の HMAC を計算できます。

eFuse ベースの HMAC 鍵を使う:

.. code-block:: c

    #include "psa/crypto.h"
    #include "psa_crypto_driver_esp_hmac_opaque.h"

    uint8_t hmac[32];
    size_t hmac_length = 0;

    const char *message = "Hello, HMAC!";
    const size_t msg_len = 12;

    // Setup key attributes for ESP-HMAC opaque driver
    psa_key_attributes_t attributes = PSA_KEY_ATTRIBUTES_INIT;
    psa_set_key_usage_flags(&attributes, PSA_KEY_USAGE_SIGN_MESSAGE);
    psa_set_key_algorithm(&attributes, PSA_ALG_HMAC(PSA_ALG_SHA_256));
    psa_set_key_type(&attributes, PSA_KEY_TYPE_HMAC);
    psa_set_key_bits(&attributes, 256);
    psa_set_key_lifetime(&attributes, PSA_KEY_LIFETIME_ESP_HMAC_VOLATILE);

    // Create opaque key reference for eFuse-based key
    esp_hmac_opaque_key_t opaque_key = {
        .efuse_key_id = HMAC_KEY4,
    };

    // Import the opaque key
    psa_key_id_t key_id = 0;
    psa_status_t status = psa_import_key(&attributes, (uint8_t *)&opaque_key,
                                         sizeof(opaque_key), &key_id);
    if (status != PSA_SUCCESS) {
        // Failed to import key
        psa_reset_key_attributes(&attributes);
        return;
    }

    // Compute HMAC
    status = psa_mac_compute(key_id, PSA_ALG_HMAC(PSA_ALG_SHA_256),
                             (uint8_t *)message, msg_len,
                             hmac, sizeof(hmac), &hmac_length);

    // Clean up
    psa_destroy_key(key_id);
    psa_reset_key_attributes(&attributes);

    if (status == PSA_SUCCESS) {
        // HMAC written to hmac now
    } else {
        // failure calculating HMAC
    }

.. note::

    ESP-HMAC の不透明 PSA ドライバーは、ワンショットのハードウェア HMAC ペリフェラルに支えられています。メッセージ全体の MAC を 1 回の操作で計算し、呼び出しのあいだに中間状態を保存したり復元したりはできません。したがってマルチパートのストリーミングには対応しません。上の例のように :cpp:func:`psa_mac_compute` の 1 回の呼び出しでメッセージ全体を渡すか、マルチパートの update を 1 回だけにしてください。同じ操作で 2 回目の空でない update を行うと ``PSA_ERROR_BAD_STATE`` が返り、操作は失敗して閉じ、メッセージの一部だけから計算した MAC は出しません。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/hmac.html>`_
