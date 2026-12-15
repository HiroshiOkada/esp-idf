NVS ブートローダー
==================

:link_to_translation:`en:[English]`

概要
----

本ガイドでは、カスタムブートローダーコード向けの NVS （不揮発性ストレージ）機能の概要と、その制限について説明します。

ブートローダーの実行環境の制約により、カスタムブートローダーコードから NVS API 全体を直接使うことはできません。代わりに、NVS は NVS データへの読み取り専用アクセスを提供する簡略化された API を用意しています。

この API は blob を除くすべての NVS データ型の読み取りをサポートします。1 回の API 呼び出しで複数の NVS エントリを読み取れます。同一の NVS パーティション内の異なる名前空間から値を読み取れます。入出力構造体の配列は、NVS から読み取ったデータの格納先であり、固定サイズは最大 8 バイトです。

文字列エントリを読み取るには、ブートローダーでのヒープメモリ割り当ての制限があるため、呼び出し側がバッファとそのサイズを提供する必要があります。

暗号化された NVS パーティションの読み取り
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

NVS パーティションが :doc:`nvs_encryption` ガイドに記載のいずれかの方式で暗号化されている場合、この API は NVS データの復号もサポートします。

アプリケーションは、:cpp:func:`nvs_bootloader_read` API で NVS パーティションの復号を有効にするには、次の手順に従う必要があります。

    1. 選択した NVS 暗号化方式に応じて、NVS セキュリティ設定構造体 :cpp:type:`nvs_sec_cfg_t` を設定します （詳細は :doc:`nvs_encryption` を参照してください）。
    2. :cpp:func:`nvs_bootloader_read_security_cfg` API を使い、指定したセキュリティ方式で設定された NVS セキュリティ設定を読み取ります。
    3. :cpp:func:`nvs_bootloader_secure_init` API を使い、上記で読み取ったセキュリティ設定で NVS フラッシュパーティションを初期化します。
    4. :cpp:func:`nvs_bootloader_read` API を使って NVS の読み取り操作を実行します。
    5. :cpp:func:`nvs_bootloader_secure_deinit` API を使い、NVS フラッシュパーティションのセキュリティ設定を解放し、クリアします。

.. only:: SOC_HMAC_SUPPORTED

    .. note::

        HMAC ベースの方式を使う場合、上記のワークフローは、既定およびカスタムの NVS パーティションを :cpp:func:`nvs_flash_secure_init` API で暗号化するために、NVS 暗号化用の設定オプション （``CONFIG_NVS_ENCRYPTION``、``CONFIG_NVS_SEC_KEY_PROTECTION_SCHEME`` -> ``CONFIG_NVS_SEC_KEY_PROTECT_USING_HMAC``、``CONFIG_NVS_SEC_HMAC_EFUSE_KEY_ID``）をいずれも有効にしなくても使えます。


アプリケーションの例
--------------------

コード例は :example:`storage/nvs/nvs_bootloader` （ESP-IDF の例の :example:`storage/nvs` ディレクトリ内）にあります。

本節では、さまざまなデータ型、名前空間、キーに対して入出力構造体を準備する方法を示します。NVS から文字列データを読み取る例も含まれます。

この例では、読み取り操作が成功したか、データに不整合があったか、特定の値が NVS に見つからなかったかを確認する方法も示します。API が返した値 （またはエラーコード）をコンソールに出力します。

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/nvs_bootloader.html>`_
