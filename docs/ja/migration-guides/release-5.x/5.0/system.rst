システム
==========

:link_to_translation:`en:[English]`

プロセッサ間呼び出し
-----------------------

IPC（プロセッサ間呼び出し）機能は、独立したコンポーネントではなくなり、``esp_system`` コンポーネントに統合されました。

したがって、``CMakeLists.txt`` に ``PRIV_REQUIRES esp_ipc`` または ``REQUIRES esp_ipc`` と書かれているプロジェクトは、これらのオプションを削除するように変更してください。``esp_system`` コンポーネントは既定で含まれます。

ESP クロック
--------------

ESP クロック API（``esp_clk`` で始まる関数、型、マクロ）は、プライベート API になりました。そのため、以前のインクルードパス ``#include "{IDF_TARGET_NAME}/clk.h"`` と ``#include "esp_clk.h"`` は削除されました。ESP クロック API を引き続き使う必要がある場合（推奨しません）は、``#include "esp_private/esp_clk.h"`` からインクルードできます。

.. note::

    プライベート API は安定しておらず、ESP-IDF のバージョニング方式における破壊的変更の規則の対象ではなくなりました。そのため、アプリケーションでプライベート API を呼び続けることは推奨しません。

キャッシュエラー割り込み
--------------------------

キャッシュエラー割り込み API（``esp_cache_err`` で始まる関数、型、マクロ）は、プライベート API になりました。そのため、以前のインクルードパス ``#include "{IDF_TARGET_NAME}/cache_err_int.h"`` は削除されました。キャッシュエラー割り込み API を引き続き使う必要がある場合（推奨しません）は、``#include "esp_private/cache_err_int.h"`` からインクルードできます。

``bootloader_support``
------------------------

* 関数 ``bootloader_common_get_reset_reason()`` は削除されました。ROM コンポーネントの関数 ``esp_rom_get_reset_reason()`` を使ってください。
* 関数 ``esp_secure_boot_verify_sbv2_signature_block()`` と ``esp_secure_boot_verify_rsa_signature_block()`` は、代替なしで削除されました。これらを直接使うことは想定していません。それでも必要な場合は、`GitHub <https://github.com/espressif/esp-idf/issues/new/choose>`_ で機能リクエストを開き、これらの関数が必要な理由を説明してください。

ブラウンアウト
----------------

ブラウンアウト API（``esp_brownout`` で始まる関数、型、マクロ）は、プライベート API になりました。そのため、以前のインクルードパス ``#include "brownout.h"`` は削除されました。ブラウンアウト API を引き続き使う必要がある場合（推奨しません）は、``#include "esp_private/brownout.h"`` からインクルードできます。

Trax
------

Trax API（``trax_`` で始まる関数、型、マクロ）は、プライベート API になりました。そのため、以前のインクルードパス ``#include "trax.h"`` は削除されました。Trax API を引き続き使う必要がある場合（推奨しません）は、``#include "esp_private/trax.h"`` からインクルードできます。

ROM
-----

以前に非推奨となった、``components/esp32/rom/`` にある ROM 関連のヘッダーファイル（以前のインクルードパスは ``rom/*.h``）は移動しました。``components/esp_rom/include/{IDF_TARGET_NAME}/`` にある、新しいターゲット固有のパスを使ってください（新しいインクルードパスは ``{IDF_TARGET_NAME}/rom/*.h`` です）。

``esp_hw_support``
--------------------

- ヘッダーファイル ``soc/cpu.h`` は削除され、非推奨の CPU ユーティリティ関数も削除されました。同等の関数を使うには、ESP-IDF の開発者は代わりに ``esp_cpu.h`` をインクルードしてください。
- ヘッダーファイル ``hal/cpu_ll.h``、``hal/cpu_hal.h``、``hal/soc_ll.h``、``hal/soc_hal.h``、``interrupt_controller_hal.h`` の CPU API 関数は非推奨になりました。同等の関数を使うには、ESP-IDF の開発者は代わりに ``esp_cpu.h`` をインクルードしてください。
- ヘッダーファイル ``compare_set.h`` は削除されました。ESP-IDF の開発者は、代わりに ``esp_cpu.h`` が提供する ``esp_cpu_compare_and_set()`` 関数を使ってください。
- ``esp_cpu_get_ccount()``、``esp_cpu_set_ccount()``、``esp_cpu_in_ocd_debug_mode()`` は ``esp_cpu.h`` から削除されました。ESP-IDF の開発者は、それぞれ ``esp_cpu_get_cycle_count()``、``esp_cpu_set_cycle_count()``、``esp_cpu_dbgr_is_attached()`` を代わりに使ってください。
- ヘッダーファイル ``esp_intr.h`` は削除されました。割り込みの割り当てと操作には、``esp_intr_alloc.h`` をインクルードしてください。
- パニック API（``esp_panic`` で始まる関数、型、マクロ）は、プライベート API になりました。そのため、以前のインクルードパス ``#include "esp_panic.h"`` は削除されました。パニック API を引き続き使う必要がある場合（推奨しません）は、``#include "esp_private/panic_reason.h"`` からインクルードできます。また、バックトレースの出力など、デバッグ関連のヘルパー関数を使うには、代わりに ``esp_debug_helpers.h`` をインクルードしてください。
- ヘッダーファイル ``soc_log.h`` は ``esp_hw_log.h`` に改名され、プライベートになりました。代わりに、``esp_log.h`` が提供するロギング API を使うことを推奨します。
- ヘッダーファイル ``spinlock.h``、``clk_ctrl_os.h``、``rtc_wdt.h`` は、``soc`` プレフィックスなしでインクルードする必要があります。たとえば ``#include "spinlock.h"`` です。
- ``esp_chip_info()`` が返すチップバージョンの形式は、100 * ``major eFuse version`` + ``minor eFuse version`` です。そのため、``esp_chip_info_t`` 構造体の ``revision`` は、新しい形式に合わせて ``uint16_t`` に拡張されました。

PSRAM
^^^^^^^

- ターゲット固有のヘッダーファイル ``spiram.h`` は削除されました。代わりに、新しいコンポーネント ``esp_psram`` が作られました。PSRAM／SPIRAM 関連の関数を使う場合は、``esp_psram.h`` をインクルードし、プロジェクトの ``CMakeLists.txt`` で ``esp_psram`` コンポーネントをコンポーネント要件に設定してください。
- ``esp_spiram_get_chip_size`` と ``esp_spiram_get_size`` は削除されました。代わりに ``esp_psram_get_size`` を使ってください。

eFuse
----------

- 関数 ``esp_secure_boot_read_key_digests()`` のパラメータの型は、``ets_secure_boot_key_digests_t*`` から ``esp_secure_boot_key_digests_t*`` に変わりました。新しい型は古い型と同じですが、``allow_key_revoke`` フラグは削除されています。このフラグは現行のコードでは常に ``true`` に設定されており、追加の情報にはなっていませんでした。
- eFuse のウェハーリビジョンとして、メジャーとマイナーが追加されました。``esp_efuse_get_chip_ver()`` API はこれらの変更と互換性がないため、削除されました。代わりに、次の API を使ってください。``efuse_hal_get_major_chip_version()``、``efuse_hal_get_minor_chip_version()``、または ``efuse_hal_chip_revision()`` です。

``esp_common``
----------------

``EXT_RAM_ATTR`` は非推奨です。``.bss`` を PSRAM に置くには、新しいマクロ ``EXT_RAM_BSS_ATTR`` を使ってください。

``esp_system``
----------------

- ヘッダーファイル ``esp_random.h``、``esp_mac.h``、``esp_chip_info.h`` は、以前はすべてヘッダーファイル ``esp_system.h`` 経由で間接的にインクルードされていました。現在は直接インクルードする必要があります。``esp_system.h`` からのこれらの間接インクルードは削除されました。
- バックトレースパーサー API（``esp_eh_frame_`` で始まる関数、型、マクロ）は、プライベート API になりました。そのため、以前のインクルードパス ``#include "eh_frame_parser.h"`` は削除されました。バックトレースパーサー API を引き続き使う必要がある場合（推奨しません）は、``#include "esp_private/eh_frame_parser.h"`` からインクルードできます。
- 割り込みウォッチドッグ API（``esp_int_wdt_`` で始まる関数、型、マクロ）は、プライベート API になりました。そのため、以前のインクルードパス ``#include "esp_int_wdt.h"`` は削除されました。割り込みウォッチドッグ API を引き続き使う必要がある場合（推奨しません）は、``#include "esp_private/esp_int_wdt.h"`` からインクルードできます。

SoC の依存関係
----------------

- Doxyfile に列挙された公開 API ヘッダーは、``soc/soc.h`` や ``soc/rtc.h`` のような、不安定で不要な SoC ヘッダーファイルを公開しなくなります。これらの「見つからない」ヘッダーファイルがまだ必要な場合は、コードで明示的にインクルードする必要があります。
- Kconfig オプション ``LEGACY_INCLUDE_COMMON_HEADERS`` も削除されました。
- ヘッダーファイル ``soc/soc_memory_types.h`` は非推奨になりました。代わりに ``esp_memory_utils.h`` を使ってください。``soc/soc_memory_types.h`` をインクルードすると、``soc_memory_types.h is deprecated, please migrate to esp_memory_utils.h`` のようなビルド警告が出ます。

アプリトレース
----------------

タイムスタンプソースの 1 つが、レガシーのタイマーグループドライバーから、新しい :doc:`GPTimer <../../../api-reference/peripherals/gptimer>` に変わりました。``APPTRACE_SV_TS_SOURCE_TIMER00`` のような Kconfig の選択肢は、``APPTRACE_SV_TS_SOURCE_GPTIMER`` に変更されました。ユーザーは、グループとタイマー ID を選ぶ必要がなくなりました。

``esp_timer``
---------------

ESP32 で利用できた、FRC2 に基づく ``esp_timer`` のレガシー実装は削除されました。より単純で効率的な、LAC タイマーに基づく実装だけが選択肢になりました。

ESP イメージ
--------------

イメージの SPI 速度を表す列挙の定義は、名前が変更されました。

- 列挙 ``ESP_IMAGE_SPI_SPEED_80M`` は ``ESP_IMAGE_SPI_SPEED_DIV_1`` に改名されました。
- 列挙 ``ESP_IMAGE_SPI_SPEED_40M`` は ``ESP_IMAGE_SPI_SPEED_DIV_2`` に改名されました。
- 列挙 ``ESP_IMAGE_SPI_SPEED_26M`` は ``ESP_IMAGE_SPI_SPEED_DIV_3`` に改名されました。
- 列挙 ``ESP_IMAGE_SPI_SPEED_20M`` は ``ESP_IMAGE_SPI_SPEED_DIV_4`` に改名されました。

タスクウォッチドッグタイマー
------------------------------

- ``esp_task_wdt_init()`` の API は、次のように変わりました。

    - 設定は、設定構造体として渡すようになりました。
    - そのように設定されている場合、この関数がアイドルタスクのサブスクライブを処理します。

- 以前の ``CONFIG_ESP_TASK_WDT`` 設定オプションは ``CONFIG_ESP_TASK_WDT_INIT`` に改名され、新しい ``CONFIG_ESP_TASK_WDT_EN`` オプションが導入されました。

FreeRTOS
----------

レガシー API とデータ型
^^^^^^^^^^^^^^^^^^^^^^^^^

以前は ``configENABLE_BACKWARD_COMPATIBILITY`` オプションが既定で有効だったため、FreeRTOS v8.0.0 より前の関数名とデータ型を使えました。``configENABLE_BACKWARD_COMPATIBILITY`` は既定で無効になったため、レガシーの FreeRTOS の名前と型は、既定ではサポートされなくなりました。ユーザーは、次のいずれかを行ってください。

- レガシーの FreeRTOS の名前と型を使わないよう、コードを更新します。
- レガシーの名前と型の使用を明示的に許可するには、``CONFIG_FREERTOS_ENABLE_BACKWARD_COMPATIBILITY`` を有効にします。

タスクスナップショット
^^^^^^^^^^^^^^^^^^^^^^^^

ヘッダー ``task_snapshot.h`` は ``freertos/task.h`` から削除されました。タスクスナップショット API が必要な場合、ESP-IDF の開発者は ``freertos/task_snapshot.h`` をインクルードしてください。

関数 :cpp:func:`vTaskGetSnapshot` は ``BaseType_t`` を返すようになりました。戻り値は、成功時は ``pdTRUE``、それ以外は ``pdFALSE`` です。

FreeRTOS のアサート
^^^^^^^^^^^^^^^^^^^^^

以前は、FreeRTOS のアサートはシステムの他の部分とは別に、``FREERTOS_ASSERT`` Kconfig オプションで設定していました。このオプションは削除され、設定は ``COMPILER_OPTIMIZATION_ASSERTION_LEVEL`` で行うようになりました。

ポートマクロ API
^^^^^^^^^^^^^^^^^^

非推奨 API の後方互換性を維持するために追加されていたファイル ``portmacro_deprecated.h`` は削除されました。非推奨 API には、次に示す代替を使うことを推奨します。

- ``portENTER_CRITICAL_NESTED()`` は削除されました。代わりに ``portSET_INTERRUPT_MASK_FROM_ISR()`` マクロを使ってください。
- ``portEXIT_CRITICAL_NESTED()`` は削除されました。代わりに ``portCLEAR_INTERRUPT_MASK_FROM_ISR()`` マクロを使ってください。
- ``vPortCPUInitializeMutex()`` は削除されました。代わりに ``spinlock_initialize()`` 関数を使ってください。
- ``vPortCPUAcquireMutex()`` は削除されました。代わりに ``spinlock_acquire()`` 関数を使ってください。
- ``vPortCPUAcquireMutexTimeout()`` は削除されました。代わりに ``spinlock_acquire()`` 関数を使ってください。
- ``vPortCPUReleaseMutex()`` は削除されました。代わりに ``spinlock_release()`` 関数を使ってください。

アプリケーションの更新
------------------------

- 関数 :cpp:func:`esp_ota_get_app_description` と :cpp:func:`esp_ota_get_app_elf_sha256` は非推奨になりました。代わりに、それぞれ :cpp:func:`esp_app_get_description` と :cpp:func:`esp_app_get_elf_sha256` を使ってください。これらの関数は、新しいコンポーネント :component:`esp_app_format` へ移されました。ヘッダーファイル :component_file:`esp_app_desc.h <esp_app_format/include/esp_app_desc.h>` を参照してください。

ブートローダーサポート
------------------------

- 以前 :component_file:`esp_app_format.h <bootloader_support/include/esp_app_format.h>` で宣言されていた :cpp:type:`esp_app_desc_t` 構造体は、現在 :component_file:`esp_app_desc.h <esp_app_format/include/esp_app_desc.h>` で宣言されています。

- 関数 :cpp:func:`bootloader_common_get_partition_description` はプライベートになりました。代わりに :cpp:func:`esp_ota_get_partition_description` を使ってください。この関数の第 1 引数は :cpp:type:`esp_partition_pos_t` ではなく :cpp:type:`esp_partition_t` です。

チップリビジョン
^^^^^^^^^^^^^^^^^^

ブートローダーは、アプリケーションの読み込み開始時にチップリビジョンを確認します。アプリケーションを読み込めるのは、バージョンが ``>=`` ``CONFIG_{IDF_TARGET_CFG_PREFIX}_REV_MIN`` かつ ``<`` ``CONFIG_{IDF_TARGET_CFG_PREFIX}_REV_MAX_FULL`` の場合だけです。

OTA 更新時には、アプリケーションヘッダーにあるバージョン要件とチップリビジョンの互換性を確認します。アプリケーションを更新できるのは、バージョンが ``>=`` ``CONFIG_{IDF_TARGET_CFG_PREFIX}_REV_MIN`` かつ ``<`` ``CONFIG_{IDF_TARGET_CFG_PREFIX}_REV_MAX_FULL`` の場合だけです。
