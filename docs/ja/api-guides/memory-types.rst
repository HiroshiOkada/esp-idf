.. _memory-layout:

メモリの種類
------------

:link_to_translation:`en:[English]`

{IDF_TARGET_NAME} チップには複数のメモリ種類と柔軟なメモリマッピング機能があります。本節では ESP-IDF が既定でこれらをどう使うかを説明します。

ESP-IDF は命令メモリバス（IRAM、IROM、RTC FAST メモリ）とデータメモリバス（DRAM、DROM）を区別します。命令メモリは実行可能で、4 バイトアラインのワードでのみ読み書きできます。データメモリは実行不可で、バイト単位でアクセスできます。各メモリバスの詳細は *{IDF_TARGET_NAME} Technical Reference Manual* > *System and Memory*  [`PDF <{IDF_TARGET_TRM_EN_URL}#sysmem>`__] を参照してください。

.. _dram:

DRAM（Data RAM）
^^^^^^^^^^^^^^^^

非定数の静的データ（``.data``）とゼロ初期化データ（``.bss``）はリンカにより内部 SRAM のデータメモリへ配置されます。この領域の残りはランタイムヒープに使われます。

.. only:: SOC_SPIRAM_SUPPORTED

   ``EXT_RAM_BSS_ATTR`` マクロを適用すると、ゼロ初期化データを外部 RAM にも配置できます。このマクロを使うには ``CONFIG_SPIRAM_ALLOW_BSS_SEG_EXTERNAL_MEMORY`` を有効にする必要があります。:ref:`external_ram_config_bss` を参照してください。

.. only:: esp32

   Bluetooth スタックを使うと、内部 DRAM 領域の利用可能サイズは 64 KB 減ります（開始アドレスが ``0x3FFC0000`` にシフト）。トレースメモリを使うと領域長も 16 KB または 32 KB 減ります。ROM 起因のメモリ断片化により、利用可能な DRAM をすべて静的割り当てに使えない場合もありますが、残りの DRAM はランタイムではヒープとして利用できます。

   .. note::

    ESP32 には利用可能 SRAM が 520 KB（DRAM 320 KB、IRAM 200 KB）あります。ただし技術的制限により、静的に割り当て可能な DRAM の最大使用量は 160 KB です。残り 160 KB（DRAM 合計 320 KB）はランタイムのヒープとしてのみ割り当て可能です。

.. only:: not esp32

   .. note::

    静的に割り当て可能な DRAM の最大サイズは、コンパイル済みアプリケーションの :ref:`iram` サイズ分だけ減ります。ランタイムで利用可能なヒープは、アプリケーションの静的 IRAM と DRAM 使用量の合計分だけ減ります。

定数データも DRAM に置けます。たとえばフラッシュ非安全な ISR で使う場合（:ref:`how-to-place-code-in-iram` の説明を参照）。


「noinit」DRAM
==============

マクロ ``__NOINIT_ATTR`` を属性として使うと、データを ``.noinit`` セクションへ配置できます。このセクションに置かれた値は起動時に初期化されず、ソフトウェア再起動後も値を保持する必要があります。

.. only:: SOC_SPIRAM_SUPPORTED

    ``EXT_RAM_NOINIT_ATTR`` マクロを適用すると、未初期化値を外部 RAM にも配置できます。そのためには ``CONFIG_SPIRAM_ALLOW_NOINIT_SEG_EXTERNAL_MEMORY`` を有効にします。:ref:`external_ram_config_noinit` を参照してください。``CONFIG_SPIRAM_ALLOW_NOINIT_SEG_EXTERNAL_MEMORY`` が無効な場合、``EXT_RAM_NOINIT_ATTR`` は ``__NOINIT_ATTR`` と同様に動作し、データは内部 RAM の ``.noinit`` セグメントへ配置されます。

Example::

    __NOINIT_ATTR uint32_t noinit_data;


.. _iram:

IRAM（Instruction RAM）
^^^^^^^^^^^^^^^^^^^^^^^

.. only:: esp32

    ESP-IDF は命令 RAM 用に Internal SRAM0 領域の一部を割り当てます。領域は *{IDF_TARGET_NAME} Technical Reference Manual* > *System and Memory* > *Embedded Memory* [`PDF <{IDF_TARGET_TRM_EN_URL}#sysmem>`__] で定義されます。PRO/APP MMU キャッシュ用の最初の 64 KB ブロックを除き、このメモリ範囲の残り（``0x40080000`` から ``0x400A0000``）は RAM から実行する必要があるアプリケーション部分の格納に使われます。

.. only:: esp32s2

    ESP-IDF は命令 RAM 用に Internal SRAM 領域の一部を割り当てます。領域は *{IDF_TARGET_NAME} Technical Reference Manual* > *System and Memory* > *Internal Memory* [`PDF <{IDF_TARGET_TRM_EN_URL}#sysmem>`__] で定義されます。MMU キャッシュ用の最初のブロック（最大 32 KB）を除き、このメモリ範囲の残りは RAM から実行する必要があるアプリケーション部分の格納に使われます。

.. only:: not esp32

    .. note::

        命令 RAM に使われない内部 SRAM はすべて、静的データと動的割り当て（ヒープ）用の :ref:`dram` として利用可能になります。


コードを IRAM に置くタイミング
================================

アプリケーションの一部を IRAM に置くべき状況:

- 割り込みハンドラーを登録するときに ``ESP_INTR_FLAG_IRAM`` を使う場合、ハンドラーを IRAM に置く必要があります。詳細は `IRAM セーフな割り込みハンドラー（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/spi_flash_concurrency.html#iram-safe-interrupt-handlers>`_ を参照してください。

- タイミングクリティカルなコードは、フラッシュからの読み込みペナルティを減らすため IRAM に置くことがあります。{IDF_TARGET_NAME} は MMU キャッシュ経由でフラッシュからコードとデータを読みます。関数を IRAM に置くとキャッシュミスによる遅延が減り、その関数の性能が大きく改善することがあります。


.. _how-to-place-code-in-iram:

コードを IRAM に置く方法
========================

一部のコードはリンカスクリプトで自動的に IRAM 領域へ配置されます。

特定のアプリケーションコードを IRAM に置く必要がある場合、英語版の `リンカスクリプト生成 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/linker-script-generation.html>`_ 機能を使い、コンポーネントにリンカスクリプトフラグメントを追加してソースファイル全体または ``noflash`` 配置の関数を対象にできます。詳細は同ドキュメントを参照してください。

代替として、ソースコードで ``IRAM_ATTR`` マクロで IRAM 配置を指定できます::

    #include "esp_attr.h"

    void IRAM_ATTR gpio_isr_handler(void* arg)
    {
        // ...
    }

IRAM 配置には次のような問題があり、IRAM 安全な割り込みハンドラーで困ることがあります。

* ``IRAM_ATTR`` 関数内の文字列や定数は自動的に RAM に置かれないことがあります。``DRAM_ATTR`` でマークするか、リンカスクリプト方式を使うと正しく配置されます。

  .. code-block:: c

    void IRAM_ATTR gpio_isr_handler(void* arg)
    {
       const static DRAM_ATTR uint8_t INDEX_DATA[] = { 45, 33, 12, 0 };
       const static char *MSG = DRAM_STR("I am a string stored in RAM");
    }

``DRAM_ATTR`` が必要なデータの特定は難しい場合があります。コンパイラは変数や式が定数だと認識し（``const`` でなくても）フラッシュへ最適化することがあり、``DRAM_ATTR`` がないとフラッシュに置かれます。

* GCC のジャンプテーブルや switch/case ルックアップテーブルの自動生成は、テーブルをフラッシュに置きます。IDF は既定ですべてのファイルを ``-fno-jump-tables -fno-tree-switch-conversion`` でビルドし、これを避けます。

IRAM に置く必要のない個別ソースファイルではジャンプテーブル最適化を再有効化できます。個別ソースのコンパイル時に ``-fno-jump-tables -fno-tree-switch-conversion`` を追加する手順は :ref:`component_build_control` を参照してください。


.. _irom:

IROM（フラッシュから実行するコード）
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

関数が明示的に :ref:`iram` または RTC メモリに置かれない場合、フラッシュに配置されます。IRAM は限られるため、アプリケーションのバイナリコードの大半は IROM に置く必要があります。

.. only:: esp32

    フラッシュ MMU でフラッシュからコード実行を可能にする仕組みは、*{IDF_TARGET_NAME} Technical Reference Manual* > *Memory Management and Protection Units (MMU, MPU)* [`PDF <{IDF_TARGET_TRM_EN_URL}#mpummu>`__] に説明があります。

:doc:`起動処理 <startup>` 中、ブートローダー（IRAM から実行）が MMU フラッシュキャッシュを設定し、アプリの命令コード領域を命令空間へマップします。MMU 経由のフラッシュアクセスは内部 SRAM の一部でキャッシュされ、キャッシュされたフラッシュデータへのアクセスは他の内部メモリと同程度に高速です。


.. _drom:

DROM（フラッシュに格納されるデータ）
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. highlight:: c

既定では定数データはリンカにより MMU フラッシュキャッシュへマップされた領域に配置されます。これは :ref:`irom` セクションと同じですが、実行可能コードではなく読み取り専用データ用です。

既定でこのメモリ種類に置かれない定数データは、コンパイラがアプリケーションコードに埋め込むリテラル定数だけです。これらは周辺関数の実行可能命令として配置されます。

``DRAM_ATTR`` 属性で DROM の定数を :ref:`dram` セクションへ強制できます（上記参照）。

.. only:: SOC_RTC_SLOW_MEM_SUPPORTED

    RTC Slow メモリ
    ^^^^^^^^^^^^^^^

    .. only:: ESP_ROM_SUPPORT_DEEP_SLEEP_WAKEUP_STUB

        RTC メモリから実行するコードが使うグローバル変数と静的変数は RTC Slow メモリへ配置する必要があります。たとえば :doc:`ディープスリープスタブ <deep-sleep-stub>` 変数は RTC FAST ではなくここに置けます。または英語版の `ULP <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ulp.html>`_ がアクセスするコードと変数をここに置けます。

    属性マクロ ``RTC_NOINIT_ATTR`` でこの種類のメモリへデータを配置できます。ここに置いた値はディープスリープからの復帰後も保持されます。

    Example::

        RTC_NOINIT_ATTR uint32_t rtc_noinit_data;


.. only:: SOC_RTC_FAST_MEM_SUPPORTED

    RTC FAST メモリ
    ^^^^^^^^^^^^^^^

    .. only:: esp32c6 or esp32h2

        .. note::

            {IDF_TARGET_NAME} では以前 RTC メモリと呼ばれていたものが LP（low power）メモリに改名されました。IDF のコード、ドキュメント、技術リファレンスマニュアルでは両方の用語が混在することがあります。

    .. only:: ESP_ROM_SUPPORT_DEEP_SLEEP_WAKEUP_STUB

        RTC FAST メモリの同じ領域は命令メモリとデータメモリの両方としてアクセスできます。ディープスリープモードからの復帰後に実行するコードは RTC メモリへ配置する必要があります。詳細は :doc:`ディープスリープスタブ <deep-sleep-stub>` を参照してください。

    .. only:: esp32

        シングルコアモード（``CONFIG_FREERTOS_UNICORE``）では、残りの RTC FAST メモリは ``CONFIG_ESP_SYSTEM_ALLOW_RTC_FAST_MEM_AS_HEAP`` を無効にしない限りヒープに追加されます。このメモリは :ref:`dram` と同様に使えますが、アクセスはやや遅く、DMA 非対応です。

        デュアルコアモードではこのオプションは使えません。{IDF_TARGET_NAME} では RTC FAST メモリは PRO CPU だけがアクセスできます。

    .. only:: not esp32

        ``CONFIG_ESP_SYSTEM_ALLOW_RTC_FAST_MEM_AS_HEAP`` を無効にしない限り、残りの RTC FAST メモリはヒープに追加されます。このメモリは :ref:`dram` と同様に使えますが、アクセスはやや遅いです。


.. only:: SOC_MEM_SPM_SUPPORTED

    SPM（Scratchpad Memory）
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    SPM（Scratchpad Memory）はプロセッサコア近くのオンチップ専用メモリで、決定的なアクセスタイミングを提供します。SPM はハードウェアキャッシュ機構に依存せず、アクセスはソフトウェアで明示的に管理され、予測可能で安定したレイテンシを保証します。SPM のアクセスレイテンシは設定依存です。パリティチェック有効時はレイテンシ 4 クロックサイクルでメモリ帯域幅が低下します。無効時はレイテンシ 1 クロックサイクルです。このメモリはアクセスタイミングに敏感な重要なコードとデータの格納に使われ、リアルタイムシステムや厳しい性能・応答時間要件の組み込みアプリケーションに適しています。


DMA 対応要件
^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. highlight:: c

ほとんどのペリフェラル DMA コントローラー（SPI、sdmmc など）は、送受信バッファを DRAM に置き、ワードアラインにする要件があります。DMA バッファはスタックより静的変数に置くことを推奨します。グローバル/ローカル静的変数にはマクロ ``DMA_ATTR`` を使います::

    DMA_ATTR uint8_t buffer[]="I want to send something";

    void app_main()
    {
        // initialization code...
        spi_transaction_t temp = {
            .tx_buffer = buffer,
            .length = 8 * sizeof(buffer),
        };
        spi_device_transmit(spi, &temp);
        // other stuff
    }

または::

    void app_main()
    {
        DMA_ATTR static uint8_t buffer[] = "I want to send something";
        // initialization code...
        spi_transaction_t temp = {
            .tx_buffer = buffer,
            .length = 8 * sizeof(buffer),
        };
        spi_device_transmit(spi, &temp);
        // other stuff
    }

:ref:`MALLOC_CAP_DMA <dma-capable-memory>` 能力フラグで DMA 対応メモリバッファを動的割り当てすることもできます。

スタック上の DMA バッファ
^^^^^^^^^^^^^^^^^^^^^^^^^

スタックに DMA バッファを置くことは可能ですが推奨されません。行う場合は次に注意してください。

.. list::

    :SOC_SPIRAM_SUPPORTED: - スタックが PSRAM 上にある可能性がある場合、DRAM バッファをスタックに置くのは推奨されません。タスクスタックを PSRAM に置く場合は :doc:`外部 RAM <external-ram>` に記載の手順が必要です。
    - 関数内で変数の前にマクロ ``WORD_ALIGNED_ATTR`` を使い、適切な位置に配置します::

        void app_main()
        {
            uint8_t stuff;
            WORD_ALIGNED_ATTR uint8_t buffer[] = "I want to send something";   //or the buffer will be placed right after stuff.
            // initialization code...
            spi_transaction_t temp = {
                .tx_buffer = buffer,
                .length = 8 * sizeof(buffer),
            };
            spi_device_transmit(spi, &temp);
            // other stuff
        }
