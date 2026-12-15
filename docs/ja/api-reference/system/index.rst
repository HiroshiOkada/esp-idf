************
システム API
************

:link_to_translation:`en:[English]`

FreeRTOS、ヒープ、ログ、スリープ、電力管理、タイマ、ウォッチドッグ、割り込み、乱数、時刻、ULP、LP コア、キャッシュカウンタ、Himem、VDDBAT 保護、eFuse、OTA、チップ情報、コンソール、POSIX スレッド、イベントループのように、アプリケーションからよく呼ぶシステム API を日本語にしています。チップ専用のインクルードファイルは英語版のままです。

.. toctree::
   :maxdepth: 1

   FreeRTOS の概要 <freertos>
   ESP-IDF FreeRTOS <freertos_idf>
   ヒープメモリ <mem_alloc>
   ヒープのデバッグ <heap_debug>
   メモリ管理 <mm>
   メモリ同期 <mm_sync>
   ログ <log>
   スリープモード <sleep_modes>
   電力管理 <power_management>
   タイマ <esp_timer>
   ウォッチドッグ <wdts>
   割り込み割り当て <intr_alloc>
   乱数 <random>
   システム時刻 <system_time>
   エラー <esp_err>
   チップリビジョン <chip_revision>
   eFuse マネージャー <efuse>
   SoC 機能マクロ <soc_caps>
   ULP コプロセッサ <ulp>
   ULP FSM <ulp-fsm>
   ULP RISC-V <ulp-risc-v>
   ULP マクロ <ulp_macros>
   ULP 命令セット <ulp_instruction_set>
   LP コア <ulp-lp-core>
   キャッシュアクセスカウンタ <cache_cnt>
   Himem <himem>
   VDDBAT 低電圧保護 <vddbat_protect>
   FreeRTOS 追加 API <freertos_additions>
   プロセッサ間呼び出し <ipc>
   共有スタック <esp_function_with_shared_stack>
   アプリケーションイメージ <app_image_format>
   ブートローダーイメージ <bootloader_image_format>
   アプリケーショントレース <app_trace>
   ESP トレース <esp_trace>
   パフォーマンスモニタ <perfmon>
   内部 API <internal-unstable>
   OTA <ota>
   HTTPS OTA <esp_https_ota>
   その他のシステム API <misc_system_api>
   コンソール <console>
   POSIX スレッド <pthread>
   イベントループ <esp_event>
   英語版のシステム API <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/index.html>

この API のコード例は、ESP-IDF の :example:`system` ディレクトリにあります。
