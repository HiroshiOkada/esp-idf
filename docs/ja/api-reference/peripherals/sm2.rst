SM2 デジタル署名（SM2）
=======================

:link_to_translation:`en:[English]`

SM2 は、中国国家標準 GB/T 32918 で定義された楕円曲線公開鍵アルゴリズムです。{IDF_TARGET_NAME} の ECC アクセラレータは、SM2 の推奨曲線（GB/T 32918.5）に対応します。``esp_sm2`` API はこのハードウェアを使い、公開鍵の導出、署名の生成、署名の検証を行います。

すべての操作は ECC アクセラレータ上で動きます。API はソフトウェアの多倍長整数ライブラリを使いません。秘密鍵やノンスに触れる点のスカラー倍算は、定数時間モードで実行されます。

この API のすべてのバッファは 32 バイト（:c:macro:`ESP_SM2_PARAM_LEN`）で、ビッグエンディアンです。

ダイジェスト入力
----------------

API が署名し検証するのは、メッセージではなく 32 バイトのダイジェストです。GB/T 32918.2 はダイジェストを ``e = SM3(ZA || M)`` と定義します。``M`` はメッセージ、``ZA`` は署名者の識別子と曲線パラメータの SM3 ハッシュです。両方のハッシュの計算には ``esp_sm3`` API を使います。呼び出し側は、この API を呼ぶ前にダイジェストを計算しなければなりません。

鍵ペアを生成する
----------------

秘密鍵は、曲線の位数を ``n`` として、範囲 ``[1, n-2]`` の乱数 32 バイト値 ``d`` です。API が受け入れるまで候補を引きます。

.. code-block:: c

    #include "esp_sm2.h"
    #include "esp_random.h"

    uint8_t priv_key[ESP_SM2_PARAM_LEN];
    uint8_t pub_x[ESP_SM2_PARAM_LEN];
    uint8_t pub_y[ESP_SM2_PARAM_LEN];
    esp_err_t err;

    do {
        esp_fill_random(priv_key, sizeof(priv_key));
        err = esp_sm2_get_pubkey(priv_key, pub_x, pub_y);
    } while (err == ESP_ERR_INVALID_ARG);
    ESP_ERROR_CHECK(err);

秘密鍵の所有者は呼び出し側です。安全な場所に保存し、不要になったコピーはすべて消去してください。

ダイジェストに署名する
----------------------

.. code-block:: c

    uint8_t digest[ESP_SM2_PARAM_LEN];   /* e = SM3(ZA || M), computed by the caller */
    uint8_t sig_r[ESP_SM2_PARAM_LEN];
    uint8_t sig_s[ESP_SM2_PARAM_LEN];

    ESP_ERROR_CHECK(esp_sm2_sign(digest, priv_key, sig_r, sig_s));

:cpp:func:`esp_sm2_sign` は、不正な入力に対して ``ESP_ERR_INVALID_ARG`` を返し、再試行をすべて使い切ると ``ESP_FAIL`` を返します。再試行を使い切れるのは、失敗している乱数生成器だけです。

.. warning::

    署名のノンスは :cpp:func:`esp_fill_random` から来ます。署名する前に、真のエントロピー源が有効であることを確認してください。偏ったノンスがあると、攻撃者は署名から秘密鍵を計算できます。乱数生成器が真の乱数を出す条件は :doc:`../system/random` を参照してください。

署名を検証する
--------------

.. code-block:: c

    esp_err_t res = esp_sm2_verify(digest, pub_x, pub_y, sig_r, sig_s);
    if (res == ESP_OK) {
        /* The signature is valid. */
    }

:cpp:func:`esp_sm2_verify` は、鍵を使う前にハードウェアで公開鍵が曲線上にあることを検証します。有効な署名のときだけ ``ESP_OK`` を返します。不正な入力には ``ESP_ERR_INVALID_ARG``、無効な署名または無効な公開鍵には ``ESP_FAIL`` を返します。

.. only:: SOC_EFUSE_DIS_SM_CRYPT

    利用可否
    --------

    ``DIS_SM_CRYPT`` eFuse は、SM2 と SM3 のハードウェアを恒久的に無効にします。この eFuse が焼かれていると、この API の関数は ``ESP_ERR_NOT_SUPPORTED`` を返します。無効な引数は、これまでどおり ``ESP_ERR_INVALID_ARG`` として報告されます。

アプリケーションの例
--------------------

テストアプリケーション :component_file:`esp_security/test_apps/crypto_drivers/main/test_esp_sm2.c` は、既知解ベクトルに対する鍵導出、署名、改ざん検出、生成したベクトルによる検証という一連の流れを示します。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/sm2.html>`_
