パーティション API
==================

:link_to_translation:`en:[English]`

概要
----

``esp_partition`` コンポーネントには、:doc:`/api-guides/partition-tables` で定義されたパーティションを扱う高レベル API 関数があります。これらの API は、:doc:`/api-reference/peripherals/spi_flash/index` が提供する低レベル API を基にしています。

.. _flash-partition-apis:

パーティションテーブル API
--------------------------

ESP-IDF プロジェクトはパーティションテーブルを使い、SPI フラッシュメモリの各領域 （ブートローダー、各種アプリケーションバイナリ、データ、ファイルシステム）に関する情報を保持します。詳細は :doc:`/api-guides/partition-tables` を参照してください。

このコンポーネントは、パーティションテーブルで見つかったパーティションを列挙し、それらに対して操作を行う API 関数を提供します。これらの関数は ``esp_partition.h`` で宣言されています。

- :cpp:func:`esp_partition_find` は、特定のタイプのエントリをパーティションテーブルで検索し、不透明なイテレータを返します。
- :cpp:func:`esp_partition_get` は、指定したイテレータに対応するパーティションを記述する構造体を返します。
- :cpp:func:`esp_partition_next` はイテレータを次に見つかったパーティションへ進めます。
- :cpp:func:`esp_partition_iterator_release` は :cpp:func:`esp_partition_find` が返したイテレータを解放します。
- :cpp:func:`esp_partition_find_first` は、:cpp:func:`esp_partition_find` で最初に見つかったパーティションを記述する構造体を返す便利な関数です。
- :cpp:func:`esp_partition_read`、:cpp:func:`esp_partition_write`、:cpp:func:`esp_partition_erase_range` は、それぞれ :cpp:func:`esp_flash_read`、:cpp:func:`esp_flash_write`、:cpp:func:`esp_flash_erase_region` と同等ですが、パーティションの境界内で動作します。

アプリケーションの例
--------------------

- :example:`storage/partition_api/partition_ops` は、パーティションテーブルに対する読み取り、書き込み、消去操作の方法を示します。

- :example:`storage/parttool` は、パーティションツールを使って、パーティションの読み取り、書き込み、消去、パーティション情報の取得、パーティションテーブル全体のダンプを行う方法を示します。

- :example:`storage/partition_api/partition_find` は、パーティションテーブルを検索し、パーティションのタイプ、サブタイプ、ラベル/名前などの制約に基づいて一致するパーティションを返す方法を示します。

- :example:`storage/partition_api/partition_mmap` は、MMU を設定し、読み取り操作用にパーティションをメモリアドレス空間へマップし、書き込みと読み取りしたデータを検証する方法を示します。

バイナリのパーティションへの書き込み
------------------------------------

``esp_partition_register_target`` 関数により、特定のパーティションへ書き込むバイナリファイルを登録できます。パーティションごとの書き込みターゲット （例: ``idf.py mypart-flash``。ここで ``mypart`` は ``partitions.csv`` 内のパーティション名）を作成し、オプションで ``idf.py flash`` にバイナリを含められます。

この関数は :component_file:`esp_partition/project_include.cmake` で定義されています。

**プロジェクトの CMakeLists.txt での基本的な使い方:**

.. code-block:: cmake

   esp_partition_register_target(my_partition "${CMAKE_BINARY_DIR}/my_data.bin" FLASH_IN_PROJECT)

これにより ``my_partition-flash`` ターゲットが作成され、``idf.py flash`` 実行時にバイナリが含まれます。

**引数:**

- ``partition_name`` — パーティションテーブルで定義されたパーティション名。
- ``binary_path`` — 書き込むバイナリファイルのパス。
- ``FLASH_IN_PROJECT`` （オプション） — ``idf.py flash`` 実行時にもこのバイナリを書き込みます。
- ``ALWAYS_PLAINTEXT`` （オプション） — フラッシュ暗号化が有効でも暗号化せずに書き込みます。暗号化をサポートしないファイルシステム （例: SPIFFS） 向けです。パーティションテーブルで ``encrypted`` とマークされたパーティションでは使わないでください。
- ``DEPENDS <targets>`` （オプション） — 書き込み前にビルドが必要な CMake ターゲット （例: バイナリを生成するカスタムターゲット）。
- ``FLASH_IN_PROJECT_DEPENDENCY_TARGETS <targets>`` （オプション） — ``DEPENDS`` で指定したターゲットに依存すべき追加の書き込みターゲット （例: ``encrypted-flash``）。``FLASH_IN_PROJECT`` が必要です。

**コンポーネント統合の例:**

複数の IDF コンポーネントが内部で ``esp_partition_register_target`` を使います。

- :example:`storage/partition_api/partition_ops` は、事前定義された内容のカスタムパーティションを書き込むためにこれを使います。
- :component_file:`fatfs/project_include.cmake` — ``fatfs_create_spiflash_image`` が FATFS イメージを作成し、``<partition>-flash`` ターゲットを登録します。
- :component_file:`nvs_flash/project_include.cmake` — ``nvs_create_partition_image`` が NVS イメージを作成し、``<partition>-flash`` ターゲットを登録します。
- :component_file:`spiffs/project_include.cmake` — ``spiffs_create_partition_image`` が SPIFFS イメージを作成し、``<partition>-flash`` ターゲットを登録します。

関連項目
--------

- :doc:`../../api-guides/partition-tables`
- :doc:`../system/ota` は、フラッシュに保存されたアプリケーションを更新する高レベル API を提供します。
- :doc:`nvs_flash` は、SPI フラッシュに小さなデータを構造化して保存する API を提供します。


.. _api-reference-partition-table:

API リファレンス - パーティションテーブル
-----------------------------------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/partition.html>`_
