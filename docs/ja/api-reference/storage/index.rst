**************
ストレージ API
**************

:link_to_translation:`en:[English]`

この節では、高レベルのストレージ API を説明します。これらは、SPI フラッシュや SD/MMC などの低レベルドライバーを基盤にしています。

- `パーティション API <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/partition.html>`__ は、:doc:`パーティションテーブル <../../api-guides/partition-tables>` に従い、SPI フラッシュへブロック単位でアクセスできます。
- :doc:`不揮発性ストレージライブラリ（NVS） <nvs_flash>` は、SPI NOR フラッシュ上に、障害に強くウェアレベリングされたキーバリューストレージを実装します。
- `仮想ファイルシステム（VFS） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/vfs.html>`__ ライブラリは、ファイルシステムドライバーを登録するためのインターフェースを提供します。SPIFFS、FAT、およびその他のファイルシステムライブラリは、VFS を基盤にしています。
- `ブロックデバイス層 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/blockdev.html>`__ は、共通のブロックデバイス抽象を定義します。ストレージドライバー、ミドルウェア、ファイルシステムは、専用のアダプタなしで連携できます。
- `SPIFFS <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/spiffs.html>`__ は、SPI NOR フラッシュ向けに最適化された、ウェアレベリング対応のファイルシステムです。小さなパーティションと低いスループットに向いています。
- :doc:`FAT <fatfs>` は、SPI フラッシュや SD/MMC カードで使える標準のファイルシステムです。
- :doc:`ウェアレベリング <wear-levelling>` ライブラリは、SPI NOR フラッシュに適したフラッシュ変換層（FTL）を実装します。フラッシュ上の FAT パーティションのコンテナとして使います。

ストレージのセキュリティについては、`ストレージセキュリティ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/storage-security.html>`__ を参照してください。

.. note::

    SPI NOR フラッシュへアクセスするときは、低レベルのドライバー API ではなく、高レベルの API（``esp_partition`` またはファイルシステム）を使うことを推奨します。

    NOR フラッシュと ESP のハードウェア上の制約により、メインフラッシュへのアクセスはシステム全体の性能に影響します。制限の詳細は、`SPI フラッシュ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/index.html>`__ を参照してください。

.. toctree::
    :maxdepth: 1

    不揮発性ストレージ（NVS） <nvs_flash>
    FAT ファイルシステム <fatfs>
    ウェアレベリング <wear-levelling>
    その他のストレージ API（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/index.html>

例
--

.. list-table:: NVS API の例
    :widths: 25 75
    :header-rows: 0

    * - **コード例**
      - **説明**
    * - :example:`nvs_rw_blob <storage/nvs/nvs_rw_blob>`
      - C 言語スタイルの API を使い、NVS フラッシュの BLOB 型を読み書きする例です。
    * - :example:`nvs_rw_value <storage/nvs/nvs_rw_value>`
      - C 言語スタイルの API を使い、NVS フラッシュの整数型を読み書きする例です。
    * - :example:`nvs_rw_value_cxx <storage/nvs/nvs_rw_value_cxx>`
      - C++ スタイルの API を使い、NVS フラッシュの整数型を読み書きする例です。
    * - :example:`nvs_statistics <storage/nvs/nvs_statistics>`
      - C 言語スタイルの API を使い、NVS の使用状況を取得する例です。空き、使用中、利用可能、エントリの総数、および指定した NVS パーティション内の名前空間の数を示します。
    * - :example:`nvs_iteration <storage/nvs/nvs_iteration>`
      - C 言語スタイルの API を使い、特定の（または任意の）NVS データ型のエントリを走査し、その情報を取得する方法を示す例です。
    * - :example:`nvs_bootloader <storage/nvs/nvs_bootloader>`
      - ブートローダーのコードから使える API で、NVS のデータを読む例です。
    * - :example:`nvsgen <storage/nvs/nvsgen>`
      - Python ベースの NVS イメージ生成ツールを使い、CSV ファイルの内容から NVS パーティションイメージを作る方法を示す例です。
    * - :example:`nvs_console <storage/nvs/nvs_console>`
      - 対話型コンソールから NVS を使う方法を示す例です。

.. list-table:: 共通ファイルシステム API
    :widths: 25 75
    :header-rows: 0

    * - **コード例**
      - **説明**
    * - :example:`fatfs/getting_started <storage/fatfs/getting_started>`
      - FATFS を使い、内部フラッシュ上で基本的な共通ファイル API（``stdio.h``）を使う例です。
    * - :example:`fatfs/fs_operations <storage/fatfs/fs_operations>`
      - ファイルの移動、削除、名前変更など、ファイルシステムを操作する POSIX API の例です。

.. list-table:: FATFS API の例
    :widths: 25 75
    :header-rows: 0

    * - **コード例**
      - **説明**
    * - :example:`fatfsgen <storage/fatfs/fatfsgen>`
      - ホストコンピュータで使える、FATFS イメージ向け Python ツールの機能を示す例です。
    * - :example:`ext_flash_fatfs <storage/fatfs/ext_flash>`
      - 外部フラッシュ上で、ウェアレベリング越しに FATFS を使う例です。
    * - :example:`bdl_wl <storage/fatfs/bdl_wl>`
      - 内部フラッシュ上で、BDL のウェアレベリングスタック越しに FATFS を使う例です。
    * - :example:`wear_leveling <storage/wear_levelling>`
      - 内部フラッシュ上で、ウェアレベリング越しに FATFS を使う例です。
