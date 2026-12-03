.. _concurrency-constraints-flash:

SPI0/1 バス上のフラッシュの同時実行制約
=======================================

:link_to_translation:`en:[English]`

SPI0/1 バスはキャッシュと SPI1 ペリフェラル（この SPI フラッシュドライバーを含むドライバーが制御）で共有されています。SPI1 への操作はキャッシュに大きな影響を与え、結果としてシステム全体に影響することがあります。ほかの SPI バスに接続されたフラッシュチップにはこのような制約や影響はなく、本ドキュメントの対象外です。

SPI0/1 バス上で起こりうる活動は次の 3 種類です。

- フラッシュ書き込み操作（SPI1 経由）。例: 消去、ページプログラミング、ステータスレジスタ書き込みコマンド（``SE``、``PP``、``WRSR`` など）。これらのコマンド中、フラッシュは読み取り不能状態になります。CPU とキャッシュは書き込みコマンドが完了するまで待機する必要があります。次の API で書き込みコマンドをトリガーできます。

    - 非暗号化 SPI フラッシュ書き込み API の呼び出し（:cpp:func:`esp_flash_write`、:cpp:func:`esp_flash_erase_region` など）
    - :cpp:func:`esp_flash_write_encrypted` の呼び出し

- 短い操作（SPI1 経由、非書き込みフラッシュコマンドを含む）。次の API で短い操作をトリガーできます。

    .. list::

        - 非暗号化 SPI フラッシュ読み取り API の呼び出し（:cpp:func:`esp_flash_read` など）
        :esp32: - または SPI1 バス上のユーザー定義 SPI 操作のためのほかのドライバー（実験的機能 ``CONFIG_SPI_FLASH_SHARE_SPI1_BUS`` を有効にする）

- キャッシュ読み取り（SPI0 経由）。次の API と操作でキャッシュ読み取りをトリガーできます。

    - SPI フラッシュまたは PSRAM からのコード実行
    - SPI フラッシュまたは PSRAM からの .data/.rodata/.bss セグメントの静的データのフェッチ
    - ヒープまたは ``esp_himem`` 経由の PSRAM へのその他すべての読み書き操作
    - SPI フラッシュにマップされた領域からの読み取り。次を含みます。

        - mmap 系関数: :cpp:func:`spi_flash_mmap`、:cpp:func:`spi_flash_mmap_pages`、:cpp:func:`esp_mmu_map`、:cpp:func:`bootloader_mmap`、:cpp:func:`esp_partition_mmap`
        - :cpp:func:`spi_flash_mmap` に依存する関数: :cpp:func:`esp_partition_find`、:cpp:func:`esp_partition_register_external`
        - 暗号化フラッシュ読み書き API :cpp:func:`esp_flash_read_encrypted` および :cpp:func:`esp_flash_write_encrypted` （esp32 上、またはデータ検証用）

.. only:: esp32

    SPI1 操作の間はキャッシュが無効になります。ほとんどのタスクが停止し、フラッシュ／PSRAM へのアクセスは禁止されます。詳細は :ref:`cache_disabled` を参照してください。

.. only:: not esp32

    すべての SPI フラッシュ API は、ドライバーが提供する内部ミューテックスにより相互に排他的です。

    すべての SPI1 操作（読み書き）では、既定でこれらの操作中にキャッシュが無効になります。ほとんどのタスクが停止し、フラッシュ／PSRAM へのアクセスは禁止されます。詳細は :ref:`cache_disabled` を参照してください。


.. only:: SOC_SPI_MEM_SUPPORT_AUTO_SUSPEND or SOC_SPIRAM_XIP_SUPPORTED

    キャッシュ無効化の影響を減らすオプションがあります。書き込み操作の影響はモードによって異なります。

    .. only:: SOC_SPIRAM_XIP_SUPPORTED

        - **PSRAM からの XIP**: このモードでは、以前フラッシュから実行されていたすべてのセグメントが PSRAM にロードされ、PSRAM から実行されます。その結果、フラッシュの消去や書き込み中もキャッシュを有効のままにでき、多くの場合で書き込み操作がコード実行に影響しません。詳細は :ref:`xip_from_psram` を参照してください。

    .. only:: SOC_SPI_MEM_SUPPORT_AUTO_SUSPEND

        - **自動サスペンド**: このモードでは、フラッシュ消去／書き込み中にフラッシュへのキャッシュアクセスがミスすると、いくらかのレイテンシを伴ってフラッシュ書き込みをサスペンドし、透過的に読み取ることが許可されます。その結果、キャッシュは有効のままで、書き込み操作中もコード実行への影響が小さくなります。

            これは特殊な SPI フラッシュモデルに依存するオプション機能のため、既定では無効です。詳細は :doc:`spi_flash_optional_feature` および :ref:`auto-suspend` を参照してください。


ソフトウェア実装の詳細については、:ref:`esp_flash_os_func` および :ref:`spi_bus_lock` を参照してください。


.. _cache_disabled:

キャッシュ無効（既定）
------------------------

.. only:: esp32

    SPI1 操作中はキャッシュが無効になります。すべての SPI1 操作が自動的かつ透過的にキャッシュを無効にします。

.. only:: not esp32

    既定では、SPI1 操作（読み書き）中にキャッシュが無効になります。すべての SPI1 操作が自動的かつ透過的にキャッシュを無効にします。

.. only:: SOC_HP_CPU_HAS_MULTIPLE_CORES

    キャッシュが無効になると、IRAM セーフでないすべての割り込みが無効になり、その他すべてのタスクがサスペンドされます。もう一方のコアはビジーループでポーリングします。IRAM セーフな割り込みハンドラーのみが実行されます。フラッシュ操作が完了すると復元されます。

.. only:: not SOC_HP_CPU_HAS_MULTIPLE_CORES

    キャッシュが無効になると、IRAM セーフでないすべての割り込みが無効になり、その他すべてのタスクがサスペンドされます。IRAM セーフな割り込みハンドラーのみが実行されます。フラッシュ操作が完了すると復元されます。

キャッシュが無効のときに割り込みハンドラーが無効にならないようにする方法は、:ref:`iram-safe-interrupt-handlers` を参照してください。

キャッシュが無効のとき、すべての CPU は内部 RAM からのみコードを実行し、データにアクセスする必要があります。内部 RAM（IRAM、DRAM など）とフラッシュキャッシュの違いについては、:ref:`application memory layout <memory-layout>` のドキュメントを参照してください。


.. _iram-safe-interrupt-handlers:

IRAM セーフな割り込みハンドラー
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

キャッシュが無効のときにも実行する必要がある割り込みハンドラー（例: 低レイテンシ操作）では、:doc:`割り込みハンドラーを登録 </api-reference/system/intr_alloc>` するときに ``ESP_INTR_FLAG_IRAM`` フラグを設定してください。

これらの割り込みハンドラーがアクセスするすべてのデータと関数（ハンドラーが呼ぶものを含む）が IRAM または DRAM に配置されていることを確認する必要があります。:ref:`how-to-place-code-in-iram` を参照してください。

関数やシンボルが IRAM/DRAM に正しく配置されず、割り込みハンドラーがフラッシュ操作中にフラッシュキャッシュから読み取るとクラッシュします。これは不正命令例外（IRAM にあるべきコード）や、ゴミデータの読み取り（DRAM にあるべき定数データ）による可能性があります。

.. note::

    ISR で文字列を扱う場合、``printf`` やその他の出力関数の使用は推奨されません。デバッグ目的では、ISR からログ出力するときは :cpp:func:`ESP_DRAM_LOGE` などのマクロを使用してください。その場合 ``TAG`` とフォーマット文字列の両方を ``DRAM`` に配置してください。

IRAM セーフでない割り込みハンドラー
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

登録時に ``ESP_INTR_FLAG_IRAM`` フラグを設定しないと、キャッシュが無効のとき割り込みハンドラーは実行されません。キャッシュが復元されると、IRAM セーフでない割り込みが再び有効になります。その後、割り込みハンドラーは再び通常どおり実行されます。つまり、キャッシュが無効のあいだは、対応するハードウェアイベントは発生しません。

.. only:: SOC_DMA_CAN_ACCESS_FLASH

    DMA がフラッシュからデータを読み取る場合
    -----------------------------------------

    消去／プログラム中の領域でなくても、フラッシュデバイスは消去／プログラム中の読み取りを許可しません。

    フラッシュの消去／プログラミング中、DMA が読み取るフラッシュデータは予測不能です。消去や書き込みの前に DMA のフラッシュアクセスを停止することを推奨します。DMA を停止できない場合（例: LCD がフラッシュに格納された画像データを連続更新する必要がある）、そのようなデータを PSRAM または内部 SRAM にコピーすることを推奨します。

.. only:: SOC_SPI_MEM_SUPPORT_AUTO_SUSPEND

   .. include:: auto_suspend.inc

.. only:: SOC_SPIRAM_XIP_SUPPORTED

   .. include:: xip_from_psram.inc
