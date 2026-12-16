:orphan:

セキュアストレージ
==================

:link_to_translation:`en:[English]`

概要
----

TEE セキュアストレージサービスは、暗号鍵、クラウドの資格情報、その他の汎用情報などの機密データを安全に保存するための永続ストレージを提供します。タイプ ``data``、サブタイプ ``nvs`` の専用フラッシュパーティションを使います。TEE は、保存されたデータの機密性と完全性の両方を保証します。

.. only:: SOC_HMAC_SUPPORTED

    TEE セキュアストレージは :doc:`../../api-reference/storage/nvs_flash` のパーティション形式を採用し、:ref:`こちら <nvs_encr_hmac_scheme>` で詳しく説明する、HMAC ペリフェラルベースの XTS-AES 暗号化方式を使います。AES の暗号化鍵は、用途 :cpp:enumerator:`esp_efuse_purpose_t::ESP_EFUSE_KEY_PURPOSE_HMAC_UP` で eFuse にプログラムされた HMAC 鍵から導出されます。TEE セキュアストレージは、:ref:`NVS のフラッシュ暗号化ベースの方式 <nvs_encr_flash_enc_scheme>` には対応していない点に注意してください。

.. only:: not SOC_HMAC_SUPPORTED

    TEE セキュアストレージは :doc:`../../api-reference/storage/nvs_flash` のパーティション形式を採用し、HMAC ベースの XTS-AES 暗号化方式を使います。ただし、HMAC の処理方法には重要な違いがあります。{IDF_TARGET_NAME} にはハードウェアの HMAC ペリフェラルがないため、HMAC の計算は SHA ペリフェラルの補助を受けてソフトウェアで行います。AES の暗号化鍵は、用途 :cpp:enumerator:`esp_efuse_purpose_t::ESP_EFUSE_KEY_PURPOSE_USER` の eFuse 鍵から導出されます。TEE セキュアストレージは、:ref:`NVS のフラッシュ暗号化ベースの方式 <nvs_encr_flash_enc_scheme>` には対応していない点に注意してください。

.. important::

    - NVS の暗号化鍵を導出するための HMAC 鍵を格納するには、eFuse ブロックが 1 つ必要です。この鍵は TEE 専用であり、REE はいかなる目的にも **使えません**。
    - TEE セキュアストレージはデバイス上での鍵生成に対応していないため、必要な鍵はファームウェアの実行前に eFuse へプログラムする必要があります。設定された eFuse ブロックに、必要な用途を持つ有効な鍵が見つからない場合、実行時にエラーが発生します。

さらに、セキュアストレージは、安全に保存された鍵素材を使い、TEE から次の暗号サービスを実行するためのインターフェースを提供します。

#. ``aes256_gcm`` アルゴリズムによる認証付き暗号化と復号
#. 次の曲線を使う ECDSA によるメッセージ署名と公開鍵の取得

   .. list::
      - ``ecdsa_secp256r1``
      :SOC_ECDSA_SUPPORT_CURVE_P384: - ``ecdsa_secp384r1``

.. note::

    現在の実装では、TEE セキュアストレージのパーティションのラベルは ``secure_storage`` でなければなりません。

.. only:: SOC_HMAC_SUPPORTED

    TEE セキュアストレージは、eFuse にプログラムされた HMAC 鍵と、ユーザーが指定するソルトを使い、PBKDF2 （Password-Based Key Derivation Function 2、パスワードベースの鍵導出関数 2） で導出した鍵による ECDSA 署名にも対応します。この仕組みにより、実際の秘密鍵を保存しなくても、P-256 曲線で ECDSA 署名ができます。PBKDF2 の操作に使う eFuse の HMAC 鍵 ID は、``CONFIG_SECURE_TEE_PBKDF2_EFUSE_HMAC_KEY_ID`` で指定します。

    .. important::

        - PBKDF2 ベースの署名に使う eFuse の HMAC 鍵 ID は、TEE セキュアストレージの暗号化鍵の導出に使う ID （つまり ``CONFIG_SECURE_TEE_SEC_STG_EFUSE_HMAC_KEY_ID`` ） と **同じにはできません**。
        - この eFuse ID も TEE 専用であり、REE はいかなる目的にも **使えません**。

内部の仕組み
------------

型、関連するメタデータフラグ （たとえば ``WRITE_ONCE`` ）、および実際のペイロードからなる各データオブジェクトは、構造化された形式に包まれ、セキュアストレージのパーティションに可変長の NVS blob として保存されます。

.. note::

    現在の実装では、TEE セキュアストレージ内のすべてのデータオブジェクトは、``tee_sec_stg_ns`` 名前空間に保存されます。

現在、TEE セキュアストレージは次の暗号鍵の保存に対応しています。

#. 鍵と初期化ベクトル （IV） を含む ``aes256`` 鍵
#. 次の曲線の ECDSA 鍵ペア。公開鍵と秘密鍵の両方の成分を含みます

   .. list::
      - ``ecdsa_secp256r1``
      :SOC_ECDSA_SUPPORT_CURVE_P384: - ``ecdsa_secp384r1``

TEE セキュアストレージに関連するすべての資産は APM ペリフェラルによって保護され、REE アプリケーションからはアクセスできません。直接アクセスを試みると、システムフォルトになります。今後の更新では、追加の鍵の種類と汎用データストレージへの対応が予定されています。

TEE セキュアストレージ機能は、NVS の暗号化鍵の導出方法を決める 2 つのモードに対応しています （ ``CONFIG_SECURE_TEE_SEC_STG_MODE`` を参照）。

  - **開発モード**: 暗号化鍵は ESP-TEE ファームウェアに埋め込まれます （すべてのインスタンスで定数です）。
  - **リリースモード**: 暗号化鍵は、``CONFIG_SECURE_TEE_SEC_STG_EFUSE_HMAC_KEY_ID`` で指定された eFuse 内の鍵を使い、HMAC ペリフェラル （またはソフトウェア実装の HMAC） 経由で導出されます。

.. only:: SOC_HMAC_SUPPORTED

    .. note::

        - ``CONFIG_SECURE_TEE_SEC_STG_EFUSE_HMAC_KEY_ID`` の有効な範囲は、``0`` （:cpp:enumerator:`hmac_key_id_t::HMAC_KEY0` ） から ``5`` （:cpp:enumerator:`hmac_key_id_t::HMAC_KEY5` ） までです。既定ではこの設定は ``-1`` であり、TEE アプリケーションをビルドする前に設定する必要があります。

        - 次のコマンドで、HMAC 鍵を生成し、必要な eFuse ブロックへプログラムできます。

          ::

              # Generate a random 32-byte HMAC key
              openssl rand -out hmac_key_file.bin 32

              # Program the HMAC key into the eFuse block
              espefuse -p PORT burn-key <BLOCK_KEY0-5> hmac_key_file.bin HMAC_UP

.. only:: not SOC_HMAC_SUPPORTED

    .. note::

        - ``CONFIG_SECURE_TEE_SEC_STG_EFUSE_HMAC_KEY_ID`` の有効な範囲は、``0`` （:cpp:enumerator:`esp_efuse_block_t::EFUSE_BLK_KEY0` ） から ``5`` （:cpp:enumerator:`esp_efuse_block_t::EFUSE_BLK_KEY5` ） までです。既定ではこの設定は ``-1`` であり、TEE アプリケーションをビルドする前に設定する必要があります。

        - 次のコマンドで、USER 用途の鍵を生成し、必要な eFuse ブロックへプログラムできます。

          ::

              # Generate a random 32-byte key
              openssl rand -out hmac_key_file.bin 32

              # Program the USER purpose key into the eFuse block
              espefuse -p PORT burn-key --no-read-protect <BLOCK_KEY0-5> hmac_key_file.bin USER

    .. warning::

        - 鍵を eFuse へプログラムするときは、読み出し保護と印付け **しない** ようにしてください （ ``--no-read-protect`` フラグを使います）。鍵が読み出し保護されていると、TEE は鍵にアクセスできません。
        - ただし、これによってセキュリティが弱まることはありません。APM ペリフェラルがすでにソフトウェアからの鍵アクセスをブロックしており、REE からの不正な読み出しや書き込みはフォルトを引き起こします。

ツール
------

:doc:`../../api-reference/storage/nvs_partition_gen` ツールを使うと、TEE セキュアストレージで使う NVS 形式と互換性のあるバイナリイメージを生成できます。TEE セキュアストレージは独自の構造化形式でデータオブジェクトを保存するため、イメージの生成と暗号化の前に、入力データをこの形式へ変換する追加の手順が必要です。

この処理を支援するため、対応する各種暗号アルゴリズム向けのセキュアな鍵 blob を生成する :component_file:`esp_tee_sec_stg_keygen.py<esp_tee/scripts/esp_tee_sec_stg_keygen/esp_tee_sec_stg_keygen.py>` スクリプトが用意されています。これらの鍵 blob は入力 CSV ファイル （形式は :ref:`こちら <nvs-csv-file-format>` ） で参照され、NVS パーティション生成ユーティリティへ渡されて、TEE セキュアストレージに適した暗号化イメージが生成されます。

TEE セキュアストレージ向けの鍵 blob と、暗号化された NVS パーティションイメージの生成手順の詳細は、:component_file:`こちら<esp_tee/scripts/esp_tee_sec_stg_keygen/README.md>` を参照してください。

アプリケーション例
------------------

:example:`tee_secure_storage <security/tee/tee_secure_storage>` の例は、TEE セキュアストレージ内で ECDSA 鍵ペアと AES-256 鍵を生成し、メッセージの署名とデータの暗号化および復号に使う方法を示します。

API リファレンス
----------------

.. note::

    プロジェクトで TEE セキュアストレージの API を使うには、:component:`tee_sec_storage <esp_tee/subproject/components/tee_sec_storage>` コンポーネントが、コンポーネントマネージャーのマニフェストファイル `idf_component.yml <https://docs.espressif.com/projects/idf-component-manager/en/latest/reference/manifest_file.html>`_ にローカル依存関係として記載されていることを確認してください。手順は :example:`tee_secure_storage <security/tee/tee_secure_storage>` の例を参照してください。

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは、ESP-TEE に対応するチップの英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/security/tee/tee-sec-storage.html>`_
