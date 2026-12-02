ブートローダーイメージ形式
==========================

:link_to_translation:`en:[English]`

ブートローダーイメージはアプリケーションイメージと同じ構造で構成されます。詳細は :ref:`アプリケーションイメージ構造 <app-image-structures>` を参照してください。違いは :ref:`image-format-bootloader-description` 構造体のみです。

ブートローダーイメージの情報を取得するには、次のコマンドを実行してください。

.. code-block::

    esptool --chip {IDF_TARGET_PATH_NAME} image-info ./build/bootloader/bootloader.bin

出力は次のような形式になります。

.. code-block::

    esptool v5.0.2
    Image size: 26352 bytes

    ESP32 Image Header
    ==================
    Image version: 1
    Entry point: 0x40080644
    Segments: 3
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
        0  0x018e8  0x3fff0030  0x00000018  BYTE_ACCESSIBLE, DRAM, DIRAM_DRAM
        1  0x03e58  0x40078000  0x00001908  CACHE_APP
        2  0x00f5c  0x40080400  0x00005768  IRAM

    ESP32 Image Footer
    ==================
    Checksum: 0x6b (valid)
    Validation hash: 09fdc81d436a927b5018e19073a787cd37ffce655f505ad92675edd784419034 (valid)

    Bootloader Information
    ======================
    Bootloader version: 1
    ESP-IDF: v6.0-dev-1620-g15d7e41a848-dirt
    Compile time: Aug  8 2025 16:22:1


.. _image-format-bootloader-description:

ブートローダー説明
------------------

ブートローダーバイナリの ``DRAM0`` セグメントの先頭は、ブートローダーを説明するフィールドを持つ :cpp:type:`esp_bootloader_desc_t` 構造体です。この構造体は固定オフセット、すなわち sizeof(:cpp:type:`esp_image_header_t`) + sizeof(:cpp:type:`esp_image_segment_header_t`) の位置にあります。

 * ``magic_byte``：esp_bootloader_desc 構造体用のマジックバイト
 * ``reserved``：将来の IDF 利用用に予約
 * ``secure_version``：ブートローダーのアンチロールバック機能で使うセキュアバージョン。 ``CONFIG_BOOTLOADER_ANTI_ROLLBACK_ENABLE`` を参照してください。
 * ``version``：ブートローダーバージョン。 ``CONFIG_BOOTLOADER_PROJECT_VER`` を参照してください。
 * ``idf_ver``：ESP-IDF のバージョン。 [#f1]_
 * ``date`` および ``time``：コンパイル日時
 * ``reserved2``：将来の IDF 利用用に予約

.. [#f1] 最大長はヌル終端文字を含めて 32 文字です。

実行中のブートローダーから :cpp:type:`esp_bootloader_desc_t` 構造体を取得するには、:cpp:func:`esp_bootloader_get_description` を使います。

実行中のアプリケーションから :cpp:type:`esp_bootloader_desc_t` 構造体を取得するには、:cpp:func:`esp_ota_get_bootloader_description` を使います。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/bootloader_image_format.html>`_
