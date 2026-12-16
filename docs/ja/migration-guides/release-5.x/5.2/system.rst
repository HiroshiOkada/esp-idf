システム
==========

:link_to_translation:`en:[English]`

FreeRTOS
----------

IDF FreeRTOS のアップグレード
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

IDF FreeRTOS カーネル（FreeRTOS のデュアルコア SMP 実装）は、Vanilla FreeRTOS v10.5.1 を基にアップグレードされました。このアップグレードに伴い、IDF FreeRTOS の設計と実装も大きく変更されました。そのため、カーネルの動作と API について、次の変更点に注意してください。

- ``CONFIG_FREERTOS_UNICORE`` オプションでシングルコアモードを有効にすると、カーネルの動作は Vanilla FreeRTOS と同じになります（詳細は :ref:`freertos-idf-single-core` を参照してください）。
- IDF FreeRTOS が追加した SMP 関連の API では、``xCoreID`` 引数の検査がより厳しくなりました。``xCoreID`` 引数に範囲外の値を指定すると、アサートが発生するようになりました。
- 名前の一貫性のため、次の SMP 関連 API は非推奨になり、置き換えられました。

    - ``xTaskGetAffinity()`` は非推奨です。代わりに :cpp:func:`xTaskGetCoreID` を呼び出してください。
    - ``xTaskGetIdleTaskHandleForCPU()`` は非推奨です。代わりに :cpp:func:`xTaskGetIdleTaskHandleForCore` を呼び出してください。
    - ``xTaskGetCurrentTaskHandleForCPU()`` は非推奨です。代わりに :cpp:func:`xTaskGetCurrentTaskHandleForCore` を呼び出してください。

タスクスナップショット
^^^^^^^^^^^^^^^^^^^^^^^^

タスクスナップショット API は、ユーザーコードから実用的に呼び出す方法がないため、非公開になりました（呼び出す前にスケジューラを停止する必要があるためです）。

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

    Xtensa
    --------

    Xtensa ヘッダーのレガシーなインクルードパスが、いくつか非推奨になりました。

    - ``#include "freertos/xtensa_api.h"`` は非推奨です。代わりに ``#include "xtensa_api.h"`` を使ってください。
    - ``#include "freertos/xtensa_context.h"`` は非推奨です。代わりに ``#include "xtensa_context.h"`` を使ってください。
    - ``#include "freertos/xtensa_timer.h"`` は非推奨です。代わりに ``#include "xtensa_timer.h"`` を使ってください。


パニックハンドラーの動作
--------------------------

設定オプション ``CONFIG_ESP_SYSTEM_PANIC`` の選択肢 ``CONFIG_ESP_SYSTEM_PANIC_GDBSTUB`` は、ビルドに ``esp_gdbstub`` コンポーネントが含まれているかどうかに依存するようになりました。``set(COMPONENTS main)`` でビルド対象のコンポーネント一覧を絞り込む場合は、``CONFIG_ESP_SYSTEM_PANIC_GDBSTUB`` オプションを利用できるようにするため、この一覧へ ``esp_gdbstub`` コンポーネントを追加する必要があります。
