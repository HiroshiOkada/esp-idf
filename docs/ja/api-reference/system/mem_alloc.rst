ヒープメモリの割り当て
======================

{IDF_TARGET_SIMD_PREFERRED_DATA_ALIGNMENT: default="16", esp32s3="16", esp32p4="16"}

:link_to_translation:`en:[English]`

スタックとヒープ
----------------

ESP-IDF のアプリケーションは、一般的なコンピュータアーキテクチャのパターンである **スタック** （プログラムの制御フローによって割り当てられる動的メモリ）、**ヒープ** （関数呼び出しによって割り当てられる動的メモリ）、**静的メモリ** （コンパイル時に割り当てられるメモリ）を使います。

ESP-IDF はマルチスレッドの RTOS 環境であるため、各 RTOS タスクは独自のスタックを持ちます。既定では、これらのスタックはタスクの作成時にヒープから割り当てられます。スタックを静的に割り当てる方法は、:cpp:func:`xTaskCreateStatic` を参照してください。

{IDF_TARGET_NAME} は複数の種類の RAM を使うため、ケーパビリティの異なる複数のヒープも持っています。ケーパビリティベースのメモリアロケータを使うと、アプリケーションは目的に応じてヒープを割り当てられます。

ほとんどの用途では、C 標準ライブラリの ``malloc()`` と ``free()`` を、特別な考慮なしにヒープの割り当てに使えます。ただし、すべてのメモリの種類とその特性を十分に使うため、ESP-IDF にはケーパビリティベースのヒープメモリアロケータもあります。特定の性質を持つメモリ（たとえば :ref:`dma-capable-memory` や実行可能なメモリ）が必要な場合は、必要なケーパビリティの OR マスクを作り、:cpp:func:`heap_caps_malloc` へ渡すことができます。

.. _memory_capabilities:

メモリケーパビリティ
--------------------

{IDF_TARGET_NAME} には、複数の種類の RAM があります。

- DRAM（データ RAM）は、CPU のデータバスに接続され、データを保持するメモリです。ヒープとしてアクセスされる、もっとも一般的な種類のメモリです。
- IRAM（命令 RAM）は、CPU の命令バスに接続され、通常は実行可能なデータ（つまり命令）だけを保持するメモリです。汎用メモリとしてアクセスする場合、すべてのアクセスを :ref:`32 ビットアクセス可能なメモリ <32-Bit Accessible Memory>` に揃える必要があります。
- D/IRAM は、CPU のデータバスと命令バスの両方に接続された RAM です。命令 RAM としてもデータ RAM としても使えます。

これらの内部メモリの種類の詳細は、英語版の `メモリタイプ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/memory-types.html#memory-layout>`_ を参照してください。

.. only:: SOC_SPIRAM_SUPPORTED

    {IDF_TARGET_NAME} に外部 SPI RAM を接続することもできます。:doc:`外部 RAM </api-guides/external-ram>` は、キャッシュを介して {IDF_TARGET_NAME} のメモリマップに組み込まれ、DRAM と同様にアクセスされます。

すべての DRAM メモリは 1 バイト単位でアクセスできるため、すべての DRAM ヒープは ``MALLOC_CAP_8BIT`` ケーパビリティを持ちます。``heap_caps_get_free_size(MALLOC_CAP_8BIT)`` を呼ぶと、すべての DRAM ヒープの空きサイズを取得できます。

.. only:: esp32

    ``MALLOC_CAP_8BIT`` を使い切った場合は、代わりに ``MALLOC_CAP_IRAM_8BIT`` を使えます。その場合でも、32 ビット境界に揃えた方法でだけアクセスするか、``CONFIG_ESP32_IRAM_AS_8BIT_ACCESSIBLE_MEMORY`` を有効にすれば、IRAM を内部メモリの予備プールとして使えます。

    .. note::

        このオプションは、シングルコアの ESP32 構成（``CONFIG_FREERTOS_UNICORE=y``）でのみ利用できます。``CONFIG_ESP32_IRAM_AS_8BIT_ACCESSIBLE_MEMORY`` には、通常のメモリと比べて大きな欠点があります。``MALLOC_CAP_IRAM_8BIT`` メモリへの 1 バイトアクセス、ハーフワードアクセス、および任意の非整列アクセスは、すべて ``LoadStore`` 例外または ``Alignment`` 例外を引き起こします。これらの例外は、正しい値が読み書きされるようソフトウェアで処理されます。ただしアクセスのたびに約 167 CPU サイクルのオーバーヘッドがかかり、頻繁にアクセスすると性能が大きく低下することがあります。そのため、ISR やタイトなループのように性能が重要なコードでは避けてください。32 ビットに揃えた（ ``uint32_t`` ）アクセスを使うよう、コードの見直しを検討してください。

``malloc()`` を呼ぶと、ESP-IDF の ``malloc()`` は内部で ``heap_caps_malloc_default(size)`` を呼びます。これは、ケーパビリティ ``MALLOC_CAP_DEFAULT`` を持つメモリを割り当てます。このメモリはバイト単位でアドレス指定できます。

``MALLOC_CAP_DEFAULT`` が表すのはメモリケーパビリティであり、正確な割り当て方針ではありません。特に、``heap_caps_malloc(size, MALLOC_CAP_DEFAULT)`` が ``malloc()`` と同じ配置方針に従う必要はありません。

.. only:: SOC_SPIRAM_SUPPORTED

    たとえば :doc:`外部 RAM </api-guides/external-ram>` がケーパビリティアロケータに追加されているとき、``heap_caps_malloc(size, MALLOC_CAP_DEFAULT)`` は外部 RAM を返すことがあります。一方で ``malloc()`` は、設定に応じて、内部 RAM を優先するか、内部 RAM を要求します。

``malloc()`` はケーパビリティベースの割り当てを使うため、:cpp:func:`heap_caps_malloc` で割り当てたメモリは、標準の ``free()`` を呼んで解放できます。

利用可能なヒープ
----------------

.. _dram-definition:

DRAM
^^^^

起動時の DRAM ヒープには、アプリケーションが静的に割り当てていないデータメモリがすべて含まれます。静的に割り当てたバッファを減らすと、利用可能な空きヒープが増えます。

静的に割り当てられたメモリの量は、英語版の `idf.py size <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/performance/size.html#idf-py-size>`_ コマンドで調べられます。

.. only:: esp32

    .. note::

        DRAM の使用上の制限の詳細は、英語版の `メモリタイプの DRAM <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/memory-types.html#dram>`_ を参照してください。

.. note::

    実行時に利用可能な DRAM ヒープは、コンパイル時に計算した量より少なくなることがあります。起動時に、FreeRTOS スケジューラが開始する前に、ヒープから一部のメモリが割り当てられるためです。初期の FreeRTOS タスクのスタック用メモリも含まれます。

IRAM
^^^^

起動時の IRAM ヒープには、アプリケーションの実行可能コードが使っていない命令メモリがすべて含まれます。

アプリケーションが使う IRAM の量は、英語版の `idf.py size <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/performance/size.html#idf-py-size>`_ コマンドで調べられます。

D/IRAM
^^^^^^

{IDF_TARGET_NAME} の一部のメモリは、DRAM としても IRAM としても使えます。D/IRAM 領域からメモリを割り当てると、両方の種類のメモリについて空きヒープサイズが減ります。

ヒープサイズ
^^^^^^^^^^^^

起動時に、すべての ESP-IDF アプリケーションは、すべてのヒープのアドレスとサイズの概要を Info レベルでログに出力します。

.. code-block:: none

    I (252) heap_init: Initializing. RAM available for dynamic allocation:
    I (259) heap_init: At 3FFAE6E0 len 00001920 (6 KiB): DRAM
    I (265) heap_init: At 3FFB2EC8 len 0002D138 (180 KiB): DRAM
    I (272) heap_init: At 3FFE0440 len 00003AE0 (14 KiB): D/IRAM
    I (278) heap_init: At 3FFE4350 len 0001BCB0 (111 KiB): D/IRAM
    I (284) heap_init: At 4008944C len 00016BB4 (90 KiB): IRAM

利用可能なヒープの調べ方
^^^^^^^^^^^^^^^^^^^^^^^^

英語版の `ヒープ情報 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/heap_debug.html#heap-information>`_ を参照してください。

特別なケーパビリティ
--------------------

.. _dma-capable-memory:

DMA 対応メモリ
^^^^^^^^^^^^^^

``MALLOC_CAP_DMA`` フラグを使うと、ハードウェア DMA エンジン（たとえば SPI や I2S）での使用に適したメモリを割り当てられます。このケーパビリティフラグは、外部 PSRAM を除外します。

.. only:: SOC_SPIRAM_SUPPORTED and not esp32

    EDMA ハードウェア機能を使うと、DMA バッファを外部 PSRAM に置けます。ただし、追加のアライメント制約があることがあります。詳細は {IDF_TARGET_NAME} のテクニカルリファレンスマニュアルを参照してください。DMA に対応した外部メモリバッファを割り当てるには、``MALLOC_CAP_SPIRAM | MALLOC_CAP_DMA`` ケーパビリティフラグを使ってください。ヒープアロケータが、キャッシュと DMA サブシステムが課すアライメント要件を処理します。ペリフェラルに追加のアライメント要件がある場合は、必要なアライメントを指定して :cpp:func:`heap_caps_aligned_alloc` を使えます。


.. _32-bit accessible memory:

32 ビットアクセス可能なメモリ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

int の配列やポインタの配列のように、あるメモリ構造を 32 ビット単位でだけアドレス指定する場合は、``MALLOC_CAP_32BIT`` フラグで割り当てると便利です。このフラグを使うと、アロケータは IRAM も渡せます。IRAM は、通常の ``malloc()`` 呼び出しでは使えないことがあります。これにより、{IDF_TARGET_NAME} の利用可能なメモリをすべて使えます。

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA and SOC_CPU_HAS_FPU

    {IDF_TARGET_NAME} シリーズのチップでは、``MALLOC_CAP_32BIT`` を浮動小数点変数の格納に使えません。``MALLOC_CAP_32BIT`` は命令 RAM を返すことがあり、{IDF_TARGET_NAME} の浮動小数点アセンブリ命令は命令 RAM にアクセスできないためです。

``MALLOC_CAP_32BIT`` で割り当てたメモリへアクセスできるのは、32 ビットの読み書き **だけ** です。それ以外のアクセスは、致命的な LoadStoreError 例外を発生させます。

.. only:: SOC_SPIRAM_SUPPORTED

    外部 SPI メモリ
    ^^^^^^^^^^^^^^^

    :doc:`外部 RAM </api-guides/external-ram>` が有効なとき、外部 SPI RAM は設定に応じて、標準の ``malloc`` 呼び出し、または ``heap_caps_malloc(MALLOC_CAP_SPIRAM)`` で割り当てられます。詳細は :ref:`外部 RAM の設定 <external_ram_config>` を参照してください。

    .. only:: esp32

        ESP32 では、この方法で割り当てられる外部 SPI RAM は、サイズが 4 MiB 未満のものだけです。4 MiB の上限を超える領域を使うには、英語版の `himem API <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/himem.html>`_ を使えます。

.. only:: SOC_SIMD_INSTRUCTION_SUPPORTED

    SIMD 命令に対応したメモリ
    ^^^^^^^^^^^^^^^^^^^^^^^^^^

    ``MALLOC_CAP_SIMD`` フラグを使うと、SIMD（Single Instruction Multiple Data）命令からアクセスできるメモリを割り当てられます。このフラグを使うと、性能を上げるため、メモリは SIMD が優先するデータアライメントサイズ（{IDF_TARGET_SIMD_PREFERRED_DATA_ALIGNMENT} バイト）にも揃えられます。

スレッドセーフ
--------------

ヒープ関数はスレッドセーフです。異なるタスクから、制限なしに同時に呼べます。

割り込みハンドラ（ISR）のコンテキストから ``malloc``、``free``、および関連する関数を呼ぶことは、技術的には可能です（:ref:`calling-heap-related-functions-from-isr` を参照）。ただし、これは推奨しません。ヒープ関数の呼び出しが、ほかの割り込みを遅らせることがあるためです。ISR が使うバッファは、ISR の外であらかじめ割り当てるよう、アプリケーションを作り直すことを強く推奨します。ISR からヒープ関数を呼ぶサポートは、将来の更新で削除される可能性があります。

.. _calling-heap-related-functions-from-isr:

ISR からヒープ関連関数を呼ぶ
----------------------------

ヒープコンポーネントの次の関数は、割り込みハンドラ（ISR）から呼べます。

* :cpp:func:`heap_caps_malloc`
* :cpp:func:`heap_caps_malloc_default`
* :cpp:func:`heap_caps_realloc_default`
* :cpp:func:`heap_caps_malloc_prefer`
* :cpp:func:`heap_caps_realloc_prefer`
* :cpp:func:`heap_caps_calloc_prefer`
* :cpp:func:`heap_caps_free`
* :cpp:func:`heap_caps_realloc`
* :cpp:func:`heap_caps_calloc`
* :cpp:func:`heap_caps_aligned_alloc`
* :cpp:func:`heap_caps_aligned_free`

.. note::

    ただし、この使い方は強く非推奨です。

ヒープのトレースとデバッグ
--------------------------

次の機能は、英語版の `ヒープメモリのデバッグ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/heap_debug.html>`_ で説明しています。

- `ヒープ情報 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/heap_debug.html#heap-information>`_ （空き容量など）
- `ヒープの割り当て関数と解放関数のフック <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/heap_debug.html#heap-allocation-free>`_
- `ヒープ破壊の検出 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/heap_debug.html#heap-corruption>`_
- `ヒープトレース <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/heap_debug.html#heap-tracing>`_ （メモリリークの検出や監視など）

実装上の注意
------------

チップ内のメモリ領域に関する情報は、SoC コンポーネントから得られます。このコンポーネントは、チップのメモリレイアウトと、各領域が持つケーパビリティを持っています。各領域のケーパビリティには優先度があります。たとえば、専用の DRAM 領域と IRAM 領域は、より汎用的な D/IRAM 領域より先に割り当てへ使われます。

連続した各メモリ領域は、独自のメモリヒープを持ちます。ヒープは :ref:`multi_heap <multi-heap>` 機能で作成されます。``multi_heap`` を使うと、連続した任意のメモリ領域をヒープとして使えます。

ヒープケーパビリティアロケータは、メモリ領域の情報を使って個々のヒープを初期化します。ヒープケーパビリティ API の割り当て関数は、希望するケーパビリティ、空き容量、各領域の用途の優先度に基づいて、割り当てにもっとも適したヒープを見つけます。そのあと、その領域にあるヒープに対して :cpp:func:`multi_heap_malloc` を呼びます。

``free()`` を呼ぶ処理では、解放するアドレスに対応するヒープを見つけ、その ``multi_heap`` インスタンスに対して :cpp:func:`multi_heap_free` を呼びます。


API リファレンス - ヒープ割り当て
---------------------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/mem_alloc.html>`_


API リファレンス - 初期化
-------------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/mem_alloc.html>`_

.. _multi-heap:

API リファレンス - マルチヒープ API
-----------------------------------

（注: マルチヒープ API は、ヒープケーパビリティアロケータが内部で使います。ほとんどの ESP-IDF プログラムは、この API を直接呼ぶ必要はありません。）

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/mem_alloc.html>`_
