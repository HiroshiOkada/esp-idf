アプリケーションイメージ形式
============================

:link_to_translation:`en:[English]`

.. _app-image-structures:

アプリケーションイメージ構造
----------------------------

アプリケーションイメージは次で構成されます。

1. :cpp:type:`esp_image_header_t` 構造体は、SPI フラッシュのモードとメモリセグメント数を示します。
2. :cpp:type:`esp_image_segment_header_t` 構造体は各セグメント、その長さ、{IDF_TARGET_NAME} メモリ内の位置を示し、続いて長さ ``data_len`` のデータが続きます。イメージ内の各セグメントのデータオフセットは次のように計算されます。

    * セグメント 0 のオフセット = sizeof(:cpp:type:`esp_image_header_t`) + sizeof(:cpp:type:`esp_image_segment_header_t`)
    * セグメント 1 のオフセット = セグメント 0 のオフセット + セグメント 0 の長さ + sizeof(:cpp:type:`esp_image_segment_header_t`)
    * セグメント 2 のオフセット = セグメント 1 のオフセット + セグメント 1 の長さ + sizeof(:cpp:type:`esp_image_segment_header_t`)
    * ...

各セグメントの数は :cpp:type:`esp_image_header_t` に格納される ``segment_count`` フィールドで定義されます。数は :c:macro:`ESP_IMAGE_MAX_SEGMENTS` を超えられません。

イメージセグメントの一覧を取得するには、次のコマンドを実行してください。

.. code-block::

    esptool --chip {IDF_TARGET_PATH_NAME} image-info build/app.bin

.. code-block::

    esptool v5.0.2
    Image size: 137312 bytes

    ESP32 Image Header
    ==================
    Image version: 1
    Entry point: 0x40081214
    Segments: 6
    Flash size: 2MB
    Flash freq: 40m
    Flash mode: DIO

    ESP32 Extended Image Header
    ===========================
    WP pin: 0xee (disabled)
    Flash pins drive settings: clk_drv: 0x0, q_drv: 0x0, d_drv: 0x0, cs0_drv: 0x0, hd_drv: 0x0, wp_drv: 0x0
    Chip ID: 0 (ESP32)
    Minimal chip revision: v0.0, (legacy min_rev = 0)
    Maximal chip revision: v3.99

    Segments Information
    ====================
    Segment   Length   Load addr   File offs  Memory types
    -------  -------  ----------  ----------  ------------
        0  0x0711c  0x3f400020  0x00000018  DROM
        1  0x0241c  0x3ffb0000  0x0000713c  BYTE_ACCESSIBLE, DRAM
        2  0x06ab0  0x40080000  0x00009560  IRAM
        3  0x0b724  0x400d0020  0x00010018  IROM
        4  0x060c0  0x40086ab0  0x0001b744  IRAM
        5  0x00024  0x50000000  0x0002180c  RTC_DATA

    ESP32 Image Footer
    ==================
    Checksum: 0x4b (valid)
    Validation hash: 8808f05a62fe1a6e1e6830414b95229454b012eb2001511ca434d34e9e63c962 (valid)

    Application Information
    =======================
    Project name: hello_world
    App version: qa-test-esp32c61-master-2025070
    Compile time: Aug 12 2025 16:36:40
    ELF file SHA256: 10972f521b52276e988631d7408de388d639437118e8217c366f2bd93b52e1b6
    ESP-IDF: v6.0-dev-1692-g7aad0d47e66-dirt
    Minimal eFuse block revision: 0.0
    Maximal eFuse block revision: 0.99
    MMU page size: 64 KB
    Secure version: 0

アプリケーションの起動時、ESP-IDF のログからもセグメント情報を確認できます。

.. code-block::

    I (443) esp_image: segment 0: paddr=0x00020020 vaddr=0x3f400020 size=0x13ce0 ( 81120) map
    I (489) esp_image: segment 1: paddr=0x00033d08 vaddr=0x3ff80000 size=0x00000 ( 0) load
    I (530) esp_image: segment 2: paddr=0x00033d10 vaddr=0x3ff80000 size=0x00000 ( 0) load
    I (571) esp_image: segment 3: paddr=0x00033d18 vaddr=0x3ffb0000 size=0x028e0 ( 10464) load
    I (612) esp_image: segment 4: paddr=0x00036600 vaddr=0x3ffb28e0 size=0x00000 ( 0) load
    I (654) esp_image: segment 5: paddr=0x00036608 vaddr=0x40080000 size=0x00400 ( 1024) load
    I (695) esp_image: segment 6: paddr=0x00036a10 vaddr=0x40080400 size=0x09600 ( 38400) load
    I (737) esp_image: segment 7: paddr=0x00040018 vaddr=0x400d0018 size=0x62e4c (405068) map
    I (847) esp_image: segment 8: paddr=0x000a2e6c vaddr=0x40089a00 size=0x06cec ( 27884) load
    I (888) esp_image: segment 9: paddr=0x000a9b60 vaddr=0x400c0000 size=0x00000 ( 0) load
    I (929) esp_image: segment 10: paddr=0x000a9b68 vaddr=0x50000000 size=0x00004 ( 4) load
    I (971) esp_image: segment 11: paddr=0x000a9b74 vaddr=0x50000004 size=0x00000 ( 0) load
    I (1012) esp_image: segment 12: paddr=0x000a9b7c vaddr=0x50000004 size=0x00000 ( 0) load

.. only:: esp32

    メモリセグメントの種類とアドレス範囲の詳細は、**{IDF_TARGET_NAME} 技術リファレンスマニュアル** > **System and Memory** > **Embedded Memory** [`PDF <{IDF_TARGET_TRM_EN_URL}#sysmem>`__] を参照してください。

.. only:: not esp32

    メモリセグメントの種類とアドレス範囲の詳細は、**{IDF_TARGET_NAME} 技術リファレンスマニュアル** > **System and Memory** > **Internal Memory** [`PDF <{IDF_TARGET_TRM_EN_URL}#sysmem>`__] を参照してください。

3. イメージには最後のセグメントの後にチェックサム用の 1 バイトがあります。このバイトは 16 バイト境界にパディングされて書き込まれるため、イメージにパディングが必要な場合があります。
4. :cpp:type:`esp_image_header_t` の ``hash_appended`` フィールドが設定されている場合、SHA256 チェックサムが付加されます。SHA256 ハッシュ値は先頭バイトからこのフィールドの直前までの範囲で計算されます。このフィールドの長さは 32 バイトです。
5. ``CONFIG_SECURE_SIGNED_APPS_SCHEME`` オプションが ECDSA に設定されている場合、アプリケーションイメージには ECDSA 署名用の追加 68 バイトがあります。内容は次のとおりです。

    * バージョンワード （4 バイト）
    * 署名データ （64 バイト）

6. ``CONFIG_SECURE_SIGNED_APPS_SCHEME`` オプションが RSA または ECDSA （V2） に設定されている場合、アプリケーションイメージには 4 KB サイズの署名セクターが追加されます。この署名セクターの形式の詳細は、`署名ブロックの形式（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/secure-boot-v2.html#signature-block-format>`_ を参照してください。

.. _app-image-format-application-description:

アプリケーション説明
--------------------

アプリケーションバイナリの ``DROM`` セグメントの先頭は、アプリケーションを説明するフィールドを持つ :cpp:type:`esp_app_desc_t` 構造体です。

* ``magic_word``：:cpp:type:`esp_app_desc_t` 構造体用のマジックワード
* ``secure_version``：:doc:`アンチロールバック </api-reference/system/ota>` を参照
* ``version``：:doc:`アプリバージョン </api-reference/system/misc_system_api>` [#f1]_
* ``project_name``：``PROJECT_NAME`` から設定 [#f1]_
* ``time`` および ``date``：コンパイル日時
* ``idf_ver``：ESP-IDF のバージョン [#f1]_
* ``app_elf_sha256``：アプリケーション ELF ファイルの SHA256 ハッシュ
* ``min_efuse_blk_rev_full``：イメージがサポートする eFuse ブロックリビジョンの最小値。形式は major * 100 + minor
* ``max_efuse_blk_rev_full``：イメージがサポートする eFuse ブロックリビジョンの最大値。形式は major * 100 + minor
* ``mmu_page_size``：MMU ページサイズ （対数底 2）
* ``spi_flash_mode``：OTA 時の互換性チェック用。 ``CONFIG_ESPTOOLPY_FLASHMODE_VAL`` に従う SPI フラッシュモード

.. [#f1] 最大長はヌル終端文字を含めて 32 文字です。例えば ``PROJECT_NAME`` の長さが 31 文字を超えると、超過分は無視されます。

この構造体は、Over-the-Air （OTA） 更新でアップロードされたイメージの識別に有用です。固定オフセットは sizeof(:cpp:type:`esp_image_header_t`) + sizeof(:cpp:type:`esp_image_segment_header_t`) です。デバイスがこの構造体を含む最初のフラグメントを受信すると、更新を続行するかどうかを判断するのに必要な情報をすべて得られます。

現在実行中のアプリケーションの :cpp:type:`esp_app_desc_t` 構造体を取得するには、:cpp:func:`esp_app_get_description` を使います。

別の OTA パーティションの :cpp:type:`esp_app_desc_t` 構造体を取得するには、:cpp:func:`esp_ota_get_partition_description` を使います。


アプリケーションへのカスタム構造体の追加
------------------------------------------

ユーザーは同様に、イメージ先頭からの固定オフセットを持つ構造体を追加することもできます。

イメージにカスタム構造体を追加するには、次のパターンを使えます。

.. code-block:: c

    const __attribute__((section(".rodata_custom_desc"))) esp_custom_app_desc_t custom_app_desc = { ... }

カスタム構造体のオフセットは sizeof(:cpp:type:`esp_image_header_t`) + sizeof(:cpp:type:`esp_image_segment_header_t`) + sizeof(:cpp:type:`esp_app_desc_t`) です。

カスタム構造体が未使用でもイメージ内に必ず配置されるようにするには、``CMakeLists.txt`` に ``target_link_libraries(${COMPONENT_TARGET} "-u custom_app_desc")`` を追加してください。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/app_image_format.html>`_
