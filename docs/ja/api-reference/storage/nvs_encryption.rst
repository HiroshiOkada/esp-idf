NVS 暗号化
==========

:link_to_translation:`en:[English]`

概要
----

本ガイドでは NVS 暗号化機能の概要を説明します。NVS 暗号化は、デバイスのフラッシュメモリ上で安全なストレージを実現するのに役立ちます。

NVS パーティションに保存するデータは、ディスク暗号化規格 IEEE P1619 で述べられる方式に近い形で XTS-AES を使って暗号化できます。暗号化の目的で、各エントリは 1 つの ``sector`` として扱われ、エントリの相対アドレス （パーティション先頭基準） が ``sector-number`` として暗号化アルゴリズムに渡されます。

.. only:: SOC_HMAC_SUPPORTED

    NVS 暗号化は、``CONFIG_NVS_ENCRYPTION`` と ``CONFIG_NVS_SEC_KEY_PROTECTION_SCHEME`` > ``CONFIG_NVS_SEC_KEY_PROTECT_USING_FLASH_ENC`` または ``CONFIG_NVS_SEC_KEY_PROTECT_USING_HMAC`` を有効にし、使う方式に応じて設定することで利用できます。

.. _nvs_encr_flash_enc_scheme:

NVS 暗号化: フラッシュ暗号化ベースの方式
----------------------------------------

この方式では、NVS 暗号化に必要な鍵は別のパーティションに保存され、そのパーティションは `フラッシュ暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/flash-encryption.html>`__ で保護されます。したがって、ここで NVS 暗号化を使うには `フラッシュ暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/flash-encryption.html>`__ の有効化が前提になります。

.. only:: SOC_HMAC_SUPPORTED

    Wi-Fi ドライバーは既定の NVS パーティションに資格情報 （SSID やパスフレーズなど） を保存するため、`フラッシュ暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/flash-encryption.html>`__ が有効なときは NVS 暗号化も有効にすべきです。プラットフォームレベルの暗号化がすでに有効なら、これらを暗号化することが重要です。

.. only:: not SOC_HMAC_SUPPORTED

    `フラッシュ暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/flash-encryption.html>`__ が有効なとき、NVS 暗号化は既定で有効になります。Wi-Fi ドライバーは既定の NVS パーティションに資格情報 （SSID やパスフレーズなど） を保存するため、プラットフォームレベルの暗号化がすでに有効なら、既定の選択として暗号化することが重要だからです。

この方式で NVS 暗号化を使うには、パーティションテーブルに :ref:`nvs_encr_key_partition` を含める必要があります。:ref:`nvs_encr_key_partition` を含む 2 つのパーティションテーブルが、パーティションテーブルオプション （``menuconfig`` > ``Partition Table``） 配下で NVS 暗号化用に提供されています。プロジェクト設定メニュー （``idf.py menuconfig``） で選択できます。NVS 暗号化機能の設定と使い方は、例 :example:`security/flash_encryption` を参照してください。

.. _nvs_encr_key_partition:

NVS キーパーティション
^^^^^^^^^^^^^^^^^^^^^^

NVS 暗号化サポートが必要なアプリケーション （フラッシュ暗号化ベースの方式） は、タイプ ``data``、サブタイプ ``nvs_keys`` のキーパーティションを含めてビルドする必要があります。このパーティションは ``encrypted`` とマークし、サイズは最小パーティションサイズ （4 KB） にしてください。詳細は :doc:`../../api-guides/partition-tables` を参照してください。:ref:`nvs_encr_key_partition` を含む追加のパーティションテーブルが 2 つ、パーティションテーブルオプション （``menuconfig`` > ``Partition Table``） 配下にあり、NVS 暗号化にそのまま使えます。これらのパーティション構造は下図のとおりです。

.. highlight:: none

::

    +-----------+--------------+-------------+----+
    |              XTS encryption key (32)        |
    +---------------------------------------------+
    |              XTS tweak key (32)             |
    +---------------------------------------------+
    |                  CRC32 (4)                  |
    +---------------------------------------------+

:ref:`nvs_encr_key_partition` 内の XTS 暗号化鍵は、次の 2 つの方法のいずれかで生成できます。

**{IDF_TARGET_NAME} チップ上で鍵を生成する**

    * NVS 暗号化が有効なとき、:cpp:func:`nvs_flash_init` API 関数で暗号化された既定 NVS パーティションを初期化できます。この API 関数は内部で ESP チップ上に XTS 暗号化鍵を生成します。この API 関数は最初の :ref:`nvs_encr_key_partition` を探します。

    * 次に API 関数は :component_file:`nvs_flash/include/nvs_flash.h` が提供する :cpp:func:`nvs_flash_generate_keys` API 関数を使い、そのパーティションに自動的に NVS 鍵を生成して保存します。対応するキーパーティションが空のときだけ新しい鍵が生成・保存されます。同じキーパーティションを使い、:cpp:func:`nvs_flash_secure_init_partition` の助けを借りてカスタム暗号化 NVS パーティション初期化用のセキュリティ設定を読み取れます。

    * API 関数 :cpp:func:`nvs_flash_secure_init` と :cpp:func:`nvs_flash_secure_init_partition` は内部で鍵を生成しません。暗号化 NVS パーティションの初期化にこれらを使う場合、起動後に ``nvs_flash.h`` が提供する :cpp:func:`nvs_flash_generate_keys` API 関数で鍵を生成できます。API 関数はその鍵を暗号化形式でキーパーティションに書き込みます。

    .. note::

        この方法でアプリケーションを開始する前に、``nvs_keys`` パーティションを完全に消去してください。そうしないと、``nvs_keys`` パーティションが空でなく不正なデータを含むとみなし、アプリケーションが :c:macro:`ESP_ERR_NVS_CORRUPT_KEY_PART` エラーコードを生成する可能性があります。次のコマンドを使えます。
        ::

            parttool.py --port PORT --partition-table-file=PARTITION_TABLE_FILE --partition-table-offset PARTITION_TABLE_OFFSET erase_partition --partition-type=data --partition-subtype=nvs_keys

            # If Flash Encryption or Secure Boot are enabled then add "--esptool-erase-args=force" to suppress the error:
            # "Active security features detected, erasing flash is disabled as a safety measure.  Use --force to override ..."
            parttool.py --port PORT --esptool-erase-args=force --partition-table-file=PARTITION_TABLE_FILE --partition-table-offset PARTITION_TABLE_OFFSET erase_partition --partition-type=data --partition-subtype=nvs_keys

**事前生成した NVS キーパーティションを使う**

    :ref:`nvs_encr_key_partition` 内の鍵をアプリケーションが生成しない場合にユーザーが必要とするオプションです。XTS 暗号化鍵を含む :ref:`nvs_encr_key_partition` は、`NVS パーティション生成ユーティリティ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/nvs_partition_gen.html>`__ の助けを借りて生成できます。次にユーザーは次の 2 つのコマンドで事前生成したキーパーティションをフラッシュに保存できます。

    1. パーティションテーブルをビルドして書き込む
    ::

        idf.py partition-table partition-table-flash

    2. :component_file:`parttool.py <partition_table/parttool.py>` の助けを借りて :ref:`nvs_encr_key_partition` （フラッシュ上） に鍵を保存する （詳細は :doc:`partition-tables </api-guides/partition-tables>` の Partition Tool 節を参照）
    ::

        parttool.py --port PORT --partition-table-offset PARTITION_TABLE_OFFSET write_partition --partition-name="name of nvs_key partition" --input NVS_KEY_PARTITION_FILE

        # If Flash Encryption or Secure Boot are enabled then add "--esptool-erase-args=force" to suppress the error:
        # "Active security features detected, erasing flash is disabled as a safety measure.  Use --force to override ..."
        parttool.py --port PORT --esptool-erase-args=force --partition-table-offset PARTITION_TABLE_OFFSET write_partition --partition-name="name of nvs_key partition" --input NVS_KEY_PARTITION_FILE

    .. note::
        デバイスがフラッシュ暗号化開発モードで暗号化されており NVS キーパーティションを更新したい場合、:component_file:`parttool.py<partition_table/parttool.py>` に NVS キーパーティションの暗号化を指示し、ビルドディレクトリ内の平文パーティションテーブル （build/partition_table） へのポインタも渡す必要があります。デバイス上のパーティションテーブルも暗号化されているためです。次のコマンドを使えます。
        ::

            parttool.py --esptool-write-args encrypt --port PORT --partition-table-file=PARTITION_TABLE_FILE --partition-table-offset PARTITION_TABLE_OFFSET write_partition --partition-name="name of nvs_key partition" --input NVS_KEY_PARTITION_FILE

            # If Flash Encryption or Secure Boot are enabled then add "--esptool-erase-args=force" to suppress the error:
            # "Active security features detected, erasing flash is disabled as a safety measure.  Use --force to override ..."
            parttool.py --esptool-erase-args=force --esptool-write-args encrypt --port PORT --partition-table-file=PARTITION_TABLE_FILE --partition-table-offset PARTITION_TABLE_OFFSET write_partition --partition-name="name of nvs_key partition" --input NVS_KEY_PARTITION_FILE

キーパーティションは ``encrypted`` とマークされ、`フラッシュ暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/flash-encryption.html>`__ が有効なため、初回起動時にブートローダーがフラッシュ暗号化鍵でこのパーティションを暗号化します。

アプリケーションは異なる NVS パーティションに異なる鍵を使い、複数のキーパーティションを持てます。ただし、暗号化または復号に正しいキーパーティションと鍵を提供する責任はアプリケーションにあります。

.. only:: SOC_HMAC_SUPPORTED

    .. _nvs_encr_hmac_scheme:

    NVS 暗号化: HMAC ペリフェラルベースの方式
    -----------------------------------------

    この方式では、NVS 暗号化に必要な XTS 鍵は、目的 :cpp:enumerator:`esp_efuse_purpose_t::ESP_EFUSE_KEY_PURPOSE_HMAC_UP` で eFuse に書き込まれた HMAC 鍵から導出されます。暗号化鍵は実行時に導出されるため、フラッシュのどこにも保存されません。したがって、この機能は別の :ref:`nvs_encr_key_partition` を必要としません。

    .. note::

        この方式により、フラッシュ暗号化を有効にせずに **{IDF_TARGET_NAME} 上で安全なストレージ** を実現できます。

    .. important::

        この方式は、暗号化鍵導出に必要な HMAC 鍵を保存するために eFuse ブロックを 1 つ使うことに注意してください。

    - NVS 暗号化が有効なとき、:cpp:func:`nvs_flash_init` API 関数で暗号化された既定 NVS パーティションを初期化できます。API 関数はまず ``CONFIG_NVS_SEC_HMAC_EFUSE_KEY_ID`` に HMAC 鍵があるか確認します。

    .. note::

        設定 ``CONFIG_NVS_SEC_HMAC_EFUSE_KEY_ID`` の有効範囲は ``0`` （:cpp:enumerator:`hmac_key_id_t::HMAC_KEY0`） から ``5`` （:cpp:enumerator:`hmac_key_id_t::HMAC_KEY5`） です。既定では ``-1`` に設定されており、ユーザーアプリケーションをビルドする前に設定する必要があります。

    - 鍵が見つからない場合、内部で鍵を生成し ``CONFIG_NVS_SEC_HMAC_EFUSE_KEY_ID`` で指定された eFuse ブロックに保存します。
    - 目的 :cpp:enumerator:`esp_efuse_purpose_t::ESP_EFUSE_KEY_PURPOSE_HMAC_UP` の鍵が見つかった場合、同じ鍵を XTS 暗号化鍵の導出に使います。
    - 指定 eFuse ブロックが :cpp:enumerator:`esp_efuse_purpose_t::ESP_EFUSE_KEY_PURPOSE_HMAC_UP` 以外の目的の鍵で占有されている場合、エラーがスローされます。

    - その後 API :cpp:func:`nvs_flash_init` は :component_file:`nvs_flash/include/nvs_flash.h` が提供する :cpp:func:`nvs_flash_generate_keys_v2` API 関数を使い、必要に応じて自動的に NVS 鍵を生成します。同じ鍵でセキュリティ設定を読み取り （:cpp:func:`nvs_flash_read_security_cfg_v2` を参照）、:cpp:func:`nvs_flash_secure_init_partition` の助けを借りてカスタム暗号化 NVS パーティションを初期化できます。

    - API 関数 :cpp:func:`nvs_flash_secure_init` と :cpp:func:`nvs_flash_secure_init_partition` は内部で鍵を生成しません。暗号化 NVS パーティションの初期化にこれらを使う場合、起動後に :cpp:func:`nvs_flash_generate_keys_v2` API 関数で鍵を生成するか、:cpp:func:`nvs_flash_read_security_cfg_v2` で NVS セキュリティ設定構造体 :cpp:type:`nvs_sec_cfg_t` を取得して設定し、上記 API に渡せます。

    .. note:: ユーザーは次のコマンドを使って、事前に eFuse ブロックへ独自の HMAC 鍵を書き込めます。
        ::

            idf.py -p PORT efuse-burn-key <BLOCK_KEYN> <hmac_key_file.bin> HMAC_UP

暗号化読み取り/書き込み
-----------------------

暗号化 NVS パーティションの読み書きにも、同じ NVS API 関数 ``nvs_get_*`` または ``nvs_set_*`` を使えます。

**既定 NVS パーティションの暗号化**

- 既定 NVS パーティションの暗号化を有効にする追加手順は不要です。``CONFIG_NVS_ENCRYPTION`` が有効なとき、:cpp:func:`nvs_flash_init` API 関数は内部で、使われる方式 （``CONFIG_NVS_SEC_KEY_PROTECTION_SCHEME`` で設定） に応じた追加手順を行い、既定 NVS パーティションの暗号化を有効にします。

- フラッシュ暗号化ベースの方式では、見つかった最初の :ref:`nvs_encr_key_partition` が暗号化鍵生成に使われます。

.. only:: SOC_HMAC_SUPPORTED

    HMAC ベースの方式では、``CONFIG_NVS_SEC_HMAC_EFUSE_KEY_ID`` の eFuse に焼かれた HMAC 鍵を使って鍵が生成されます （詳細は API ドキュメントを参照）。

別手段として、:cpp:func:`nvs_flash_secure_init` API 関数で既定 NVS パーティションの暗号化を有効にできます。

**カスタム NVS パーティションの暗号化**

- カスタム NVS パーティションの暗号化には、:cpp:func:`nvs_flash_init_partition` の代わりに :cpp:func:`nvs_flash_secure_init_partition` API 関数を使います。

- 初期化済みのパーティションが暗号化されているかを調べるには、:cpp:func:`nvs_flash_partition_is_encrypted` を使います。

- :cpp:func:`nvs_flash_secure_init` と :cpp:func:`nvs_flash_secure_init_partition` API 関数を使うとき、アプリケーションは暗号化有効で NVS 読み書きを行うために次の手順に従う必要があります。

    1. NVS セキュリティ設定構造体 :cpp:type:`nvs_sec_cfg_t` を設定する

        * フラッシュ暗号化ベースの方式の場合

            - ``esp_partition_find*`` API 関数でキーパーティションと NVS データパーティションを探す。
            - :cpp:func:`nvs_flash_read_security_cfg` または :cpp:func:`nvs_flash_generate_keys` API 関数で :cpp:type:`nvs_sec_cfg_t` 構造体を設定する。

        .. only:: SOC_HMAC_SUPPORTED

            * HMAC ベースの方式の場合

                - :cpp:type:`nvs_sec_config_hmac_t` で方式固有の設定データを設定し、API :cpp:func:`nvs_sec_provider_register_hmac` で HMAC ベース方式を登録する （方式固有ハンドルも設定される。:cpp:type:`nvs_sec_scheme_t` を参照）。
                - :cpp:func:`nvs_flash_read_security_cfg_v2` または :cpp:func:`nvs_flash_generate_keys_v2` API 関数で :cpp:type:`nvs_sec_cfg_t` 構造体を設定する。

            .. code-block:: c

                    nvs_sec_cfg_t cfg = {};
                    nvs_sec_scheme_t *sec_scheme_handle = NULL;

                    nvs_sec_config_hmac_t sec_scheme_cfg = {};
                    hmac_key_id_t hmac_key = HMAC_KEY0;
                    sec_scheme_cfg.hmac_key_id = hmac_key;

                    ret = nvs_sec_provider_register_hmac(&sec_scheme_cfg, &sec_scheme_handle);
                    if (ret != ESP_OK) {
                        return ret;
                    }

                    ret = nvs_flash_read_security_cfg_v2(sec_scheme_handle, &cfg);
                    if (ret != ESP_OK) {
                        if (ret == ESP_ERR_NVS_SEC_HMAC_KEY_NOT_FOUND) {
                            ret = nvs_flash_generate_keys_v2(&sec_scheme_handle, &cfg);
                            if (ret != ESP_OK) {
                                ESP_LOGE(TAG, "Failed to generate NVS encr-keys!");
                                return ret;
                            }
                        }
                        ESP_LOGE(TAG, "Failed to read NVS security cfg!");
                        return ret;
                    }

    2. :cpp:func:`nvs_flash_secure_init` または :cpp:func:`nvs_flash_secure_init_partition` API 関数で NVS フラッシュパーティションを初期化する。
    3. :cpp:func:`nvs_open` または :cpp:func:`nvs_open_from_partition` API 関数で名前空間を開く。
    4. ``nvs_get_*`` または ``nvs_set_*`` で NVS 読み書きを行う。
    5. :cpp:func:`nvs_flash_deinit` で NVS パーティションを終了処理する。

.. only:: SOC_HMAC_SUPPORTED

    .. note::
        HMAC ベースの方式を使う場合、上記のワークフローは、既定およびカスタム NVS パーティションを :cpp:func:`nvs_flash_secure_init` API で暗号化するために、NVS 暗号化用の設定オプション （``CONFIG_NVS_ENCRYPTION``、``CONFIG_NVS_SEC_KEY_PROTECTION_SCHEME`` -> ``CONFIG_NVS_SEC_KEY_PROTECT_USING_HMAC``、``CONFIG_NVS_SEC_HMAC_EFUSE_KEY_ID``）をいずれも有効にしなくても使えます。


NVS セキュリティプロバイダ
--------------------------

コンポーネント :component:`nvs_sec_provider` は、NVS 暗号化方式向けの実装固有コードをすべて保持し、将来の方式にも対応します。このコンポーネントは、暗号化鍵の扱いについて :component:`nvs_flash` コンポーネントへのインターフェースとして動作します。:component:`nvs_sec_provider` は独自の設定メニューを持ち、選択したセキュリティ方式と対応する設定が :component:`nvs_flash` コンポーネント向けに登録されます。

.. only:: SOC_HMAC_SUPPORTED

    このコンポーネントは、暗号化鍵の生成・読み取り API を意識せずに特定のセキュリティ方式を登録できるファクトリ関数を提供します （例: :cpp:func:`nvs_sec_provider_register_hmac`）。API の使い方は例 :example:`security/nvs_encryption_hmac` を参照してください。

.. note::

    NVS 暗号化鍵の導出または保護に （:component:`nvs_sec_provider` が提供するものではなく） カスタム実装を使う場合は、``CONFIG_NVS_SEC_KEY_PROTECTION_SCHEME`` -> ``CONFIG_NVS_SEC_KEY_PROTECT_NONE`` 設定オプションを選択してください。

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/nvs_encryption.html>`_
