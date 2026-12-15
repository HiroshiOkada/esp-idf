ECDSA デジタル署名ペリフェラル（ECDSA_DS）
==========================================

:link_to_translation:`en:[English]`

ECDSA Digital Signature Peripheral（ECDSA_DS）は、楕円曲線暗号を用いる Digital Signature Algorithm（DSA）の一種である Elliptic Curve Digital Signature Algorithm（ECDSA）を実装します。

{IDF_TARGET_NAME} の ECDSA_DS ペリフェラルは ECDSA 署名計算のための安全で効率的な環境を提供します。高速な計算と、情報漏えいを防ぐ署名プロセスの機密性を確保します。署名に使う ECDSA 秘密鍵はハードウェアペリフェラルからのみアクセス可能で、ソフトウェアからは読み取れません。

ECDSA_DS ペリフェラルは、TLS 相互認証などの用途で **Secure Device Identity** を確立するのに役立ちます。

サポート機能
------------

.. list::

    - ECDSA デジタル署名の生成と検証
    :SOC_ECDSA_SUPPORT_CURVE_P384: - 3 種類の楕円曲線 P-192、P-256、P-384（FIPS 186-3 仕様）
    :not SOC_ECDSA_SUPPORT_CURVE_P384: - 2 種類の楕円曲線 P-192、P-256（FIPS 186-3 仕様）
    :SOC_ECDSA_SUPPORT_CURVE_P384: - ECDSA 演算のメッセージハッシュ用ハッシュアルゴリズム SHA-224、SHA-256、SHA-384（FIPS PUB 180-4 仕様）
    :not SOC_ECDSA_SUPPORT_CURVE_P384: - ECDSA 演算のメッセージハッシュ用ハッシュアルゴリズム SHA-224、SHA-256（FIPS PUB 180-4 仕様）


{IDF_TARGET_NAME} 上の ECDSA_DS
-------------------------------

{IDF_TARGET_NAME} では、ECDSA_DS モジュールは eFuse ブロックに焼かれた秘密鍵と連携します。

.. only:: SOC_KEY_MANAGER_SUPPORTED

    {IDF_TARGET_NAME} では、ECDSA_DS モジュールは Key Manager に秘密鍵を保存することもサポートします。詳細は :ref:`key-manager` を参照してください。

この鍵は（既定モードでは）暗号モジュール以外のリソースから完全にアクセス不可となり、鍵漏えいを防ぎます。


ECDSA 鍵の格納
^^^^^^^^^^^^^^

.. only:: SOC_ECDSA_SUPPORT_CURVE_P384

    ECDSA 秘密鍵は eFuse 鍵ブロックに格納されます。必要な鍵ブロック数は曲線サイズに依存します。

    - ** P-256 曲線**: eFuse 鍵ブロック 1 つ（256 ビット）
    - **P-384 曲線**: eFuse 鍵ブロック 2 つ（合計 512 ビット）

    2 つの鍵ブロックが必要な曲線（P-384 など）では、次のフィールドを設定します。

    - :cpp:member:`esp_tls_cfg_t::ecdsa_key_efuse_blk` を下位ブロック番号に設定
    - :cpp:member:`esp_tls_cfg_t::ecdsa_key_efuse_blk_high` を上位ブロック番号に設定

    単一ブロック曲線（P-256 など）では :cpp:member:`esp_tls_cfg_t::ecdsa_key_efuse_blk` のみ設定し、:cpp:member:`esp_tls_cfg_t::ecdsa_key_efuse_blk_high` は 0 または未割り当てのままにします。

.. only:: not SOC_ECDSA_SUPPORT_CURVE_P384

    ECDSA 秘密鍵は eFuse 鍵ブロックに格納されます。P-256 曲線には eFuse 鍵ブロック 1 つ（256 ビット）が必要です。

    次のフィールドを設定します。

    - :cpp:member:`esp_tls_cfg_t::ecdsa_key_efuse_blk` をブロック番号に設定し、:cpp:member:`esp_tls_cfg_t::ecdsa_key_efuse_blk_high` は 0 または未割り当てのままにします。

ECDSA 鍵は ``idf.py`` スクリプトで外部からプログラムできます。例は次のとおりです。

eFuse に ECDSA 鍵を格納する場合:

.. code:: bash

   idf.py efuse-burn-key <BLOCK_NUM> </path/to/ecdsa_private_key.pem> ECDSA_KEY

.. only:: SOC_EFUSE_BLOCK9_KEY_PURPOSE_QUIRK

    .. note::

        ECDSA_DS モジュールの鍵に使える物理 eFuse ブロックは 5 つです: ブロック 4 〜 ブロック 8。例えばブロック 4（最初の鍵ブロック）では、引数は ``BLOCK_KEY0`` にします。

.. only:: not SOC_EFUSE_BLOCK9_KEY_PURPOSE_QUIRK

    .. note::

        ECDSA_DS モジュールの鍵に使える物理 eFuse ブロックは 6 つです: ブロック 4 〜 ブロック 9。例えばブロック 4（最初の鍵ブロック）では、引数は ``BLOCK_KEY0`` にします。

.. only:: SOC_KEY_MANAGER_SUPPORTED

    Key Manager に ECDSA 鍵を格納する場合:

    ECDSA 秘密鍵は Key Manager に格納できます。詳細は :ref:`key-manager` を参照してください。

    ECDSA 鍵を Key Manager にデプロイし、永続鍵用に生成された鍵復元情報をフラッシュメモリに保存します。

また、ターゲット上で動作するアプリケーションから ECDSA 鍵をプログラムすることもできます。

eFuse に ECDSA 鍵を格納する場合:

次のコードスニペットは :cpp:func:`esp_efuse_write_key` を使い、鍵用途 :cpp:enumerator:`esp_efuse_purpose_t::ESP_EFUSE_KEY_PURPOSE_ECDSA_KEY` で eFuse の物理鍵ブロック 0 を設定します。

.. code-block:: c

    #include "esp_efuse.h"

    const uint8_t key_data[32] = { ... };

    esp_err_t status = esp_efuse_write_key(EFUSE_BLK_KEY0,
                        ESP_EFUSE_KEY_PURPOSE_ECDSA_KEY,
                        key_data, sizeof(key_data));

    if (status == ESP_OK) {
        // written key
    } else {
        // writing key failed, maybe written already
    }


.. only:: SOC_ECDSA_P192_CURVE_DEFAULT_DISABLED

    ECDSA 曲線の設定
    ----------------

    .. only:: esp32h2

        ESP32-H2 の ECDSA_DS ペリフェラルは ECDSA-P192 と ECDSA-P256 の両方をサポートします。ただし ESP32-H2 リビジョン 1.2 以降は既定で ECDSA-P256 のみ有効です。次の設定オプションで ECDSA-P192 を有効にできます。

    .. only:: not esp32h2

        {IDF_TARGET_NAME} の ECDSA_DS ペリフェラルは ECDSA-P192 と ECDSA-P256 の両方をサポートしますが、既定で有効なのは ECDSA-P256 のみです。次の設定オプションで ECDSA-P192 を有効にできます。

    - ``CONFIG_ESP_ECDSA_ENABLE_P192_CURVE`` は ECDSA-P192 曲線演算のサポートを有効にし、192 ビットと 256 ビットの両方で ECDSA 演算が可能になります。ただし eFuse 書き込み保護で ECDSA-P192 がすでに恒久的に無効化されている場合、このオプションを有効にしても ECDSA-P192 は再び有効になりません。

    - :cpp:func:`esp_efuse_enable_ecdsa_p192_curve_mode()` は eFuse に適切な値を書き込みプログラムで ECDSA-P192 曲線演算を有効にし、P-192 と P-256 の両方で演算できます。eFuse がすでに書き込み保護されているとこの API は失敗します。

.. only:: SOC_ECDSA_SUPPORT_DETERMINISTIC_MODE

    決定論的署名生成
    ----------------

    {IDF_TARGET_NAME} の ECDSA_DS ペリフェラルは、`RFC 6979 <https://tools.ietf.org/html/rfc6979>`_ セクション 3.2 で規定されるパラメータ K の決定論的導出を用いた決定論的署名生成もサポートします。

非決定論的署名生成
------------------

TRNG への依存
^^^^^^^^^^^^^

ECDSA_DS ペリフェラルは、非決定論的署名生成の内部エントロピー要件にハードウェア True Random Number Generator（TRNG）に依存します。ECDSA 署名作成時、アルゴリズムは `RFC 6090 <https://tools.ietf.org/html/rfc6090>`_ セクション 5.3.2 で規定されるランダム整数の生成を必要とします。

アプリケーションで ECDSA 計算（主に署名）を開始する前に、ハードウェア :doc:`RNG <../system/random>` が有効であることを確認してください。

アプリケーションの流れ
----------------------

相互認証 TLS 接続で ECDSA_DS ペリフェラルを使う方法は、`英語版の ESP-TLS ガイド <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/protocols/esp_tls.html#ecdsa-peri-with-esp-tls>`_ を参照してください。

Mbed TLS スタックにおける ECDSA_DS ペリフェラルは、ECDSA 署名・検証 API をオーバーライドして統合されています。ECDSA_DS ペリフェラルはすべての曲線やハッシュアルゴリズムをサポートするわけではなく、ハードウェア要件を満たさない場合はソフトウェア実装にフォールバックします。

特定の TLS コンテキスト向けに、ハードウェアへのルーティングを分けるため一部フィールド（例: 秘密鍵 ctx）を設定する追加 API が提供されています。ESP-TLS 層が内部でこれら API を統合するため、アプリケーション層での追加作業は不要です。カスタム用途では以下の API 詳細を参照してください。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/ecdsa.html>`_
