システム
============

:link_to_translation:`en:[English]`

デフォルトの LibC が Newlib から PicolibC に変更されました
--------------------------------------------------------------

ESP-IDF v6.0 以降、ビルドで使うデフォルトの LibC は PicolibC 実装に切り替わりました。

.. note::

    PicolibC は Newlib のフォークであり、メモリ使用量を減らすことを目的に stdio 実装を書き直したものです。

ほとんどの場合、バイナリサイズの削減と I/O 操作でのスタック消費の減少を除き、アプリケーションの動作に変化はない見込みです。

.. warning::

    **破壊的変更:** Newlib で可能だったように、特定のタスク向けに stdin、stdout、stderr を再定義することはできません。これらのストリームはグローバルであり、すべてのタスク間で共有されます。これは POSIX で標準化された動作です。

デフォルトで有効な ``CONFIG_LIBC_PICOLIBC_NEWLIB_COMPATIBILITY`` は、``global stdin``、``stdout``、``stderr`` のスレッドローカルなコピーと ``getreent()`` の実装を提供することで、Newlib との限定的な互換性を提供します。Newlib のヘッダーでビルドされたライブラリが "struct reent" の「内部」フィールドを操作すると、タスクのスタックが破損することがあります。``struct reent`` フィールドの操作は、Newlib ライブラリ自身だけが行うことを想定している点に注意してください。

Newlib のヘッダーに対してビルドされた外部ライブラリをリンクしない場合は、``CONFIG_LIBC_PICOLIBC_NEWLIB_COMPATIBILITY`` を無効にして、わずかなメモリを節約できます。

Newlib は ESP-IDF のツールチェーンで引き続き保守されています。Newlib を使うように切り替えるには、menuconfig の ``CONFIG_LIBC`` で LIBC_NEWLIB オプションを選択してください。

Newlib と Picolibc の比較
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Picolibc へ切り替える動機を示す小さな例があります。

.. code-block:: c

    FILE *f = fopen("/dev/console", "w");
    for (int i = 0; i < 10; i++)
    {
        fprintf(f, "hello world %s\n", "🤖");
        fprintf(f, "%.1000f\n", 3.141592653589793);
        fprintf(f, "%1000d\n", 42);
    }

このテストコードは Newlib と Picolibc の両方でコンパイルされ、ESP32-C3 上で結果が比較されました。

.. list-table:: Newlib と Picolibc の比較
   :header-rows: 1
   :widths: 30 20 20 20

   * - 指標
     - Newlib
     - Picolibc
     - 差分
   * - バイナリサイズ（バイト）
     - 280,128
     - 224,656
     - 19.80%
   * - スタック使用量（バイト）
     - 1,748
     - 802
     - 54.12%
   * - ヒープ使用量（バイト）
     - 1,652
     - 376
     - 77.24%
   * - 性能（CPU サイクル）
     - 278,232,026
     - 279,823,800
     - 0.59%

.. note::

    浮動小数点の書式化を無効にする ``CONFIG_LIBC_NEWLIB_NANO_FORMAT`` を有効にしても、Picolibc を使うアプリケーションは依然として 6% 小さくなります（224,592 バイト対 239,888 バイト）。

Xtensa
----------

Xtensa の特殊レジスタヘッダーファイルは、新しい命名規則を使うように更新されました。古い ``specreg.h`` ヘッダーファイルは非推奨となり、将来のリリースで削除されます。

レジスタ名は ``XT_REG_`` プレフィックスを使うように更新されました。代わりに新しい ``xt_specreg.h`` ファイルを使ってください。

電力管理
------------

以前のバージョンの ESP-IDF では、チップがスリープから復帰したあとのウェイクアップ原因を取得するために、API :cpp:func:`esp_sleep_get_wakeup_cause` を使っていました。ただし、この関数は複数のソースが同時にトリガーされてもウェイクアップソースを 1 つしか返さないため、ほかの有効なウェイクアップイベントを見落とすことがあります。

ESP-IDF v6.0 以降、新しい API :cpp:func:`esp_sleep_get_wakeup_causes` が追加されました。この関数は、チップをスリープから復帰させたすべてのウェイクアップソースを表すビットマップを返します。各ビットは :cpp:type:`esp_sleep_wakeup_cause_t` 列挙型の値（たとえば ESP_SLEEP_WAKEUP_TIMER、ESP_SLEEP_WAKEUP_EXT1 など）に対応します。ビット演算を使って、各ウェイクアップソースを確認できます。

元の :cpp:func:`esp_sleep_get_wakeup_cause()` 関数は非推奨になりました。新しいインターフェースへの移行を推奨します。このレガシー API は、将来のバージョンで削除される可能性があります。移行は次の例のように行えます。

旧バージョン:

.. code-block:: c

    esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();
    if (cause == ESP_SLEEP_WAKEUP_EXT1) {
        handle_ext1_wakeup();
    }

更新後:

.. code-block:: c

    uint32_t causes = esp_sleep_get_wakeup_causes();
    if (causes & BIT(ESP_SLEEP_WAKEUP_EXT1)) {
        handle_ext1_wakeup();
    }
    if (causes & BIT(ESP_SLEEP_WAKEUP_TIMER)) {
        handle_timer_wakeup();
    }

.. _gpio_wakeup_api_changes:

GPIO ウェイクアップ API の変更
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

次の API と型は削除され、ディープスリープとライトスリープの両方（周辺機能のパワードメインがパワーダウンしている場合）をサポートする新しい API と型に置き換えられました。

**削除された API:**

- :func:`esp_deep_sleep_enable_gpio_wakeup`。代わりに :func:`esp_sleep_enable_gpio_wakeup_on_hp_periph_powerdown` を使ってください
- :func:`gpio_deep_sleep_wakeup_enable`。代わりに :func:`gpio_wakeup_enable_on_hp_periph_powerdown_sleep` を使ってください
- :func:`gpio_deep_sleep_wakeup_disable`。代わりに :func:`gpio_wakeup_disable_on_hp_periph_powerdown_sleep` を使ってください

**削除された型:**

- :cpp:type:`esp_deepsleep_gpio_wake_up_mode_t`。代わりに :cpp:type:`esp_sleep_gpio_wake_up_mode_t` を使ってください

**削除されたマクロ:**

- ``GPIO_IS_DEEP_SLEEP_WAKEUP_VALID_GPIO()``。代わりに ``GPIO_IS_HP_PERIPH_PD_WAKEUP_VALID_IO()`` を使ってください

**移行例:**

旧コード:

.. code-block:: c

    #include "esp_sleep.h"
    #include "driver/gpio.h"

    // Enable GPIO wakeup for deep sleep
    esp_deep_sleep_enable_gpio_wakeup(BIT(GPIO_NUM_0), ESP_GPIO_WAKEUP_GPIO_LOW);

    // Or using GPIO driver API
    gpio_deep_sleep_wakeup_enable(GPIO_NUM_0, GPIO_INTR_LOW_LEVEL);

    // Check if GPIO is valid for deep sleep wakeup
    if (GPIO_IS_DEEP_SLEEP_WAKEUP_VALID_GPIO(GPIO_NUM_0)) {
        // ...
    }

新コード:

.. code-block:: c

    #include "esp_sleep.h"
    #include "driver/gpio.h"

    // Enable GPIO wakeup for deep sleep or light sleep (when peripheral power domain is powered down)
    esp_sleep_enable_gpio_wakeup_on_hp_periph_powerdown(BIT(GPIO_NUM_0), ESP_GPIO_WAKEUP_GPIO_LOW);

    // Or using GPIO driver API
    gpio_wakeup_enable_on_hp_periph_powerdown_sleep(GPIO_NUM_0, GPIO_INTR_LOW_LEVEL);

    // Check if GPIO is valid for wakeup on peripheral powerdown sleep
    if (GPIO_IS_HP_PERIPH_PD_WAKEUP_VALID_IO(GPIO_NUM_0)) {
        // ...
    }

**注意:** 新しい API は、周辺機能のパワードメインがパワーダウンしている場合（menuconfig で ``PM_POWER_DOWN_PERIPHERAL_IN_LIGHT_SLEEP`` が有効な場合）のディープスリープとライトスリープの両方で動作します。

ブートローダー
------------------

最適化なし（-O0、`CONFIG_BOOTLOADER_COMPILER_OPTIMIZATION_NONE`）でブートローダーをコンパイルするオプションは削除されました。ほとんどのターゲットでは、IRAM セクションがオーバーフローするため、-O0 でブートローダーをコンパイルできなくなっていました。デバッグ目的では、代わりに -Og（``CONFIG_BOOTLOADER_COMPILER_OPTIMIZATION_DEBUG``）の最適化レベルを使うことを推奨します。これは、最適化とデバッグしやすさのバランスが取れています。

時刻
--------

- 非推奨の ``{IDF_TARGET_NAME}/rtc.h`` ヘッダーファイルは削除されました。代わりに置き換え先の ``esp_rtc_time.h`` をインクルードしてください。
- 非推奨の ``RTC_CLK_SRC_INT_RC32K`` menuconfig オプションは削除されました。内部 RC32K クロックは極端な温度で不安定なため、このクロックを RTC スロークロックソースとして使わないでください。

ハードウェアサポート
------------------------

非推奨の ``soc_memory_types.h`` ヘッダーファイルは削除されました。代わりに置き換え先の ``esp_memory_utils.h`` をインクルードしてください。

非推奨の ``intr_types.h`` ヘッダーファイルは削除されました。代わりに置き換え先の ``esp_intr_types.h`` をインクルードしてください。

非推奨の ``esp_private/interrupt_deprecated.h`` ヘッダーファイルは、以前は ``riscv/interrupt.h`` ヘッダーからアクセスできましたが、削除されました。非推奨の関数は利用できなくなりました。代わりに、非推奨ではないバージョンを使ってください。

``esp_fault.h`` ヘッダーファイルは、``esp_hw_support`` コンポーネントから ``esp_common`` コンポーネントへ移動しました。この変更後にビルドエラーが発生する場合は、コンポーネントの ``CMakeLists.txt`` にある ``REQUIRES`` または ``PRIV_REQUIRES`` のリストに ``esp_common`` を追加してください。

ROM ヘッダー
----------------

非推奨の ``STATUS`` 型は、``ets_sys.h`` の ROM ヘッダーファイルから削除されました。代わりに ``ETS_STATUS`` を使ってください。

アプリケーショントレース
----------------------------

設定の変更
^^^^^^^^^^^^^^

アプリケーショントレースの設定メニューが移動しました。以前は ``Component config`` > ``Application Level Tracing`` にありましたが、現在は ``Component config`` > ``ESP Trace Configuration`` の下にあります。

以前は、宛先を設定するとアプリケーショントレースが自動的に有効になりました。現在は、宛先を設定する前にトレーストランスポートを選択して、アプリケーショントレースを明示的に有効にする必要があります。

アプリケーショントレースを有効にするには、``CONFIG_ESP_TRACE_TRANSPORT`` を ``ESP-IDF apptrace`` に設定してください。関連するアプリケーションレベルのトレースオプションが利用できるようになります。

ライブラリなしで apptrace を使う場合（たとえば SEGGER SystemView が無効な場合）のスタンドアロンモードでは、sdkconfig ファイルに次の設定が必要です。

.. code-block:: none

    CONFIG_ESP_TRACE_ENABLE=y
    CONFIG_ESP_TRACE_LIB_NONE=y
    CONFIG_ESP_TRACE_TRANSPORT_APPTRACE=y

これらは、上で説明したとおり menuconfig からも設定できます。

追加のデータバッファリングオプションは削除されました。``CONFIG_APPTRACE_PENDING_DATA_SIZE_MAX`` はサポートされなくなりました。

非推奨の ``ESP_APPTRACE_DEST_TRAX`` 列挙値は削除されました。代わりに ``ESP_APPTRACE_DEST_JTAG`` を使ってください。

コンポーネント依存関係の変更
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

アプリケーションは、``app_trace`` の代わりに ``esp_trace`` コンポーネントを必要とするようになりました。この変更を反映するよう、コンポーネントの ``CMakeLists.txt`` ファイルを更新してください。

``app_trace`` コンポーネントは ``esp_trace`` のサブコンポーネントになり、必要なときに自動的に含まれます。

初期化フローの変更
^^^^^^^^^^^^^^^^^^^^^^

実行時の設定の上書きには、新しいコールバックシステムを利用できます。``esp_apptrace_get_user_params()`` と ``esp_trace_get_user_params()`` の詳細は、:doc:`アプリケーショントレースのドキュメント <../../../api-guides/tracing/transports>` を参照してください。

API の変更
^^^^^^^^^^^^^^

すべての apptrace API から、宛先パラメータが削除されました。

デフォルトの宛先は ``CONFIG_APPTRACE_DESTINATION`` で設定するようになり、カスタムのトレース設定を持つコールバックを提供することで、実行時に変更できます。

UART 宛先の設定は簡素化されました。

- 削除: ``CONFIG_APPTRACE_DEST_UARTx=y`` による個別の UART 選択
- 追加: ``CONFIG_APPTRACE_DEST_UART_NUM`` による単一の UART ポート選択

移行するには、sdkconfig を更新してください。

旧設定:

.. code-block:: none

    CONFIG_APPTRACE_DEST_UART0=y
    # or
    CONFIG_APPTRACE_DEST_UART1=y

新設定:

.. code-block:: none

    CONFIG_APPTRACE_DEST_UART=y
    CONFIG_APPTRACE_DEST_UART_NUM=0  # or 1, 2 depending on target

SEGGER SystemView
^^^^^^^^^^^^^^^^^^^^^

SystemView コンポーネントは別リポジトリへ移動しました。`esp_sysview <https://components.espressif.com/components/espressif/esp_sysview>`_ はマネージドコンポーネントになりました。

設定
^^^^^^^^

SystemView の設定は、menuconfig 内の新しい場所へ移動しました。プロジェクトが ``idf_component.yml`` に ``esp_sysview`` コンポーネントの依存を追加し、menuconfig で外部ライブラリを選択した場合にのみ表示されます。

コンポーネントマニフェストに依存を追加してください。

.. code-block:: yaml

    dependencies:
      espressif/esp_sysview: ^1

その後、``CONFIG_ESP_TRACE_LIB_EXTERNAL`` を有効にしてください。

そのあと、SystemView の設定オプションが利用できるようになります。

SystemView は、独自の宛先設定を持たなくなりました。アプリケーショントレースのトランスポート（JTAG または UART）と設定を共有します。

FreeRTOS
------------

削除された関数
^^^^^^^^^^^^^^^^^^

次の非推奨 FreeRTOS 関数は、ESP-IDF v6.0 で削除されました。

- :cpp:func:`xTaskGetAffinity`。代わりに :cpp:func:`xTaskGetCoreID` を使ってください。
- :cpp:func:`xTaskGetIdleTaskHandleForCPU`。代わりに :cpp:func:`xTaskGetIdleTaskHandleForCore` を使ってください。
- :cpp:func:`xTaskGetCurrentTaskHandleForCPU`。代わりに :cpp:func:`xTaskGetCurrentTaskHandleForCore` を使ってください。

次の互換関数は、ESP-IDF v6.0 で削除されました。これらの関数は、FreeRTOS でマクロまたは別関数に変更されたものについて、以前の ESP-IDF バージョンとの後方互換のために維持されていました。この互換性は削除されました。

- :cpp:func:`xQueueGenericReceive`。用途に応じて、代わりに :cpp:func:`xQueueReceive`、:cpp:func:`xQueuePeek`、または :cpp:func:`xQueueSemaphoreTake` を使ってください。
- :cpp:func:`vTaskDelayUntil`。代わりに :cpp:func:`xTaskDelayUntil` を使ってください。
- :cpp:func:`ulTaskNotifyTake`。代わりにマクロ ``ulTaskNotifyTake`` を使ってください。
- :cpp:func:`xTaskNotifyWait`。代わりにマクロ ``xTaskNotifyWait`` を使ってください。

非推奨の関数
^^^^^^^^^^^^^^^^

関数 :cpp:func:`pxTaskGetStackStart` は非推奨になりました。型安全性を高めるため、代わりに :cpp:func:`xTaskGetStackStart` を使ってください。

追加された API
^^^^^^^^^^^^^^^^^^

ESP Insights のような外部フレームワークをサポートするため、タスクスナップショット API が公開されました。これらの API は、非推奨の ``freertos/task_snapshot.h`` ではなく、``freertos/freertos_debug.h`` から提供されます。

スケジューラの実行中に安全に使うには、スナップショット関数を呼ぶ前に ``vTaskSuspendAll()`` を使い、その後に ``xTaskResumeAll()`` を使ってください。

メモリ配置
^^^^^^^^^^^^^^

- IRAM の使用量を減らすため、ほとんどの FreeRTOS 関数のデフォルト配置が IRAM からフラッシュに変更されました。これに伴い、``CONFIG_FREERTOS_PLACE_FUNCTIONS_INTO_FLASH`` オプションは削除されました。この変更は IRAM を大幅に節約しますが、性能にわずかな影響がある可能性があります。性能が重要なアプリケーションでは、新しい ``CONFIG_FREERTOS_IN_IRAM`` オプションを有効にすることで、以前の動作に戻せます。
- ``CONFIG_FREERTOS_IN_IRAM`` を有効にする前に、具体的なユースケースへの実際の影響を測る性能テストを実行することを推奨します。フラッシュと IRAM の設定による性能差は、フラッシュキャッシュの効率、API の使用パターン、システム負荷などの要因に依存します。
- 基準となる性能テストが ``components/freertos/test_apps/freertos/performance/test_freertos_api_performance.c`` に用意されています。このテストは、よく使われる FreeRTOS API の実行時間を測定し、対象ハードウェアとアプリケーション要件に対するメモリ配置の影響を評価するのに役立ちます。
- ``CONFIG_ESP_PANIC_HANDLER_IRAM`` が有効な場合、タスクスナップショット関数は自動的に IRAM に配置され、パニック処理中もアクセスできることが保証されます。
- ``vTaskGetSnapshot`` はタスクウォッチドッグの割り込みハンドラーで使われるため、``CONFIG_FREERTOS_PLACE_ISR_FUNCTIONS_INTO_FLASH`` が有効でない限り IRAM に置かれます。

削除された設定オプション
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

次の隠し設定オプション（常に真）は削除されました。

- ``CONFIG_FREERTOS_ENABLE_TASK_SNAPSHOT``
- ``CONFIG_FREERTOS_PLACE_SNAPSHOT_FUNS_INTO_FLASH``

リングバッファ
------------------

メモリ配置
^^^^^^^^^^^^^^

IRAM の使用量を減らすため、`esp_ringbuf` 関数のデフォルト配置が IRAM からフラッシュに変更されました。これに伴い、``CONFIG_RINGBUF_PLACE_FUNCTIONS_INTO_FLASH`` オプションは削除されました。この変更は IRAM を大幅に節約しますが、性能にわずかな影響がある可能性があります。性能が重要なアプリケーションでは、新しい ``CONFIG_RINGBUF_IN_IRAM`` オプションを有効にすることで、以前の動作に戻せます。

ログ
--------

削除された関数
^^^^^^^^^^^^^^^^^^

次の非推奨のログ関数は、ESP-IDF v6.0 で削除されました。

- :cpp:func:`esp_log_buffer_hex`。代わりに :cpp:func:`ESP_LOG_BUFFER_HEX` を使ってください。
- :cpp:func:`esp_log_buffer_char`。代わりに :cpp:func:`ESP_LOG_BUFFER_CHAR` を使ってください。

削除されたヘッダー
^^^^^^^^^^^^^^^^^^^^^^

- ``esp_log_internal.h``。代わりに ``esp_log_buffer.h`` を使ってください。

ESP-Event
-------------

``esp_event.h`` から不要な FreeRTOS ヘッダーが削除されました。これまでこれらの暗黙のインクルードに依存していたコードは、ファイルに ``#include "freertos/queue.h"`` と ``#include "freertos/semphr.h"`` を明示的にインクルードする必要があります。

コアダンプ
--------------

バイナリデータ形式は廃止されました。`CONFIG_ESP_COREDUMP_DATA_FORMAT_BIN` はサポートされなくなりました。ELF がデフォルトのデータ形式になりました。

CRC によるデータ整合性チェックは廃止されました。`ESP_COREDUMP_CHECKSUM_CRC32` はサポートされなくなりました。SHA256 がデフォルトのチェックサムアルゴリズムになりました。

関数 :cpp:func:`esp_core_dump_partition_and_size_get()` は、空（消去済み）のパーティションに対して `ESP_ERR_INVALID_SIZE` ではなく `ESP_ERR_NOT_FOUND` を返すようになりました。

OTA アップデート
--------------------

ESP HTTPS OTA の部分ダウンロード機能は、部分ダウンロードを使わない場合のメモリフットプリントを減らすため、設定オプションの下へ移動しました。

OTA アプリケーションで部分ダウンロード機能を使うには、``CONFIG_ESP_HTTPS_OTA_ENABLE_PARTIAL_DOWNLOAD`` を有効にしてください。

削除された非推奨 API
^^^^^^^^^^^^^^^^^^^^^^^^

次の非推奨関数は、``app_update`` コンポーネントから削除されました。

- :cpp:func:`esp_ota_get_app_description`。代わりに :cpp:func:`esp_app_get_description` を使ってください。
- :cpp:func:`esp_ota_get_app_elf_sha256`。代わりに :cpp:func:`esp_app_get_elf_sha256` を使ってください。

これらの関数は ``esp_app_format`` コンポーネントへ移動しました。インクルードを ``esp_ota_ops.h`` から ``esp_app_desc.h`` に更新し、必要に応じてコンポーネントの依存関係に ``esp_app_format`` を追加してください。

Gcov
--------

gcov コンポーネントは別リポジトリへ移動しました。`esp_gcov <https://components.espressif.com/components/espressif/esp_gcov>`_ はマネージドコンポーネントになりました。

コンポーネントの依存関係
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

gcov 機能を使うプロジェクトは、``idf_component.yml`` マニフェストファイルに esp_gcov コンポーネントを依存として追加する必要があります。

.. code-block:: yaml

    dependencies:
      espressif/esp_gcov: ^1

設定の変更
^^^^^^^^^^^^^^

gcov の設定オプションは、アプリケーションレベルトレースのメニューから、専用の ``GNU Code Coverage`` メニューセクションへ移動しました。

``CONFIG_APPTRACE_GCOV_ENABLE`` オプションは ``CONFIG_ESP_GCOV_ENABLE`` に改名されました。

ヘッダーファイルの変更
^^^^^^^^^^^^^^^^^^^^^^^^^^

gcov 機能では、``esp_app_trace.h`` の代わりに ``esp_gcov.h`` ヘッダーファイルをインクルードしてください。

システムコンソール（STDIO）
-------------------------------

``esp_vfs_cdcacm.h`` は新しいコンポーネント ``esp_usb_cdc_romconsole`` へ移動しました。このヘッダーの関数を使う場合は、``esp_usb_cdc_rom_console`` への明示的な ``REQUIRES`` を追加する必要があります。

LibC
--------

``CONFIG_COMPILER_ASSERT_NDEBUG_EVALUATE`` のデフォルト値は `n` に変更されました。これにより、``NDEBUG`` が設定されているとき、アサートはアサート内の式を評価しなくなります。デフォルトの動作は、C 標準に沿うように戻ります。

ULP
-------

LP コアは、ディープスリープ中に例外が発生するとメイン CPU をウェイクアップするようになりました。この機能はデフォルトで有効ですが、この動作が不要な場合は ``CONFIG_ULP_TRAP_WAKEUP`` Kconfig オプションで無効にできます。

ヒープ
----------

以前のバージョンの ESP-IDF では、メモリ保護の設定状態に関係なく ``MALLOC_CAP_EXEC`` 機能が利用できました。そのため、``CONFIG_ESP_SYSTEM_MEMPROT_FEATURE`` または ``CONFIG_ESP_SYSTEM_PMP_IDRAM_SPLIT`` が有効なときに ``MALLOC_CAP_EXEC`` を指定して :cpp:func:`heap_caps_malloc` などを呼ぶと、NULL が返っていました。

ESP-IDF v6.0 以降、``MALLOC_CAP_EXEC`` の定義は条件付きになりました。CONFIG_ESP_SYSTEM_MEMPROT が有効な場合、``MALLOC_CAP_EXEC`` は定義されません。したがって、これを使うとコンパイル時エラーになります。

``esp_common``
------------------

- ``EXT_RAM_ATTR`` は v5.0 から非推奨でしたが、削除されました。``.bss`` を PSRAM に置くには、マクロ ``EXT_RAM_BSS_ATTR`` を使ってください。
- RTC 関連のメモリアトリビュート（``RTC_x_ATTR``）は、RTC メモリを持たないチップでは削除されました。
