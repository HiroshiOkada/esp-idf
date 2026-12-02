非同期メモリコピー
==================

:link_to_translation:`en:[English]`

非同期 Memcpy ドライバーは DMA を使ってデータをコピーし、CPU はほかの処理を続けられます。``memcpy`` を待つと有用な処理が遅れるほど十分に大きなバッファ向けです。例として、次フレームの準備や直前のバッファ処理などがあります。

本文はまずブロッキングコピーから説明し、呼び出し元タスクをブロックせずにコピーを投入する方法を示します。

.. contents::
    :local:
    :depth: 2

開始前
======

このドライバーは、非同期メモリコピーに対応するターゲットでのみ利用できます。``esp_async_memcpy.h`` をインクルードする前に、プロジェクトのコンポーネント依存に ``esp_driver_dma`` を追加してください。

DMA は両方のバッファにアクセスできる必要があります。宛先バッファは DMA 対応 RAM に割り当ててください。特定の DMA バックエンドが PSRAM をサポートするかどうかは、ターゲットとバックエンドによります。

.. important::

    コピーが完了するまで、宛先バッファを読み書きしないでください。コピーが完了するまで、ソースバッファも変更しないでください。

クイックスタート
================

典型的な流れは次のとおりです。

.. mermaid::

    flowchart TD
        install["ドライバーをインストール"] --> choose{"タスクの待ち方"}
        choose --> blocking["ブロッキングコピー<br/>esp_memcpy_blocking"]
        choose --> async["非同期コピー<br/>esp_async_memcpy"]
        async --> callback["コールバックでタスクに通知"]
        blocking --> use["宛先バッファを使用"]
        callback --> use
        use --> more{"さらにコピー？"}
        more -->|はい| choose
        more -->|いいえ| uninstall["ドライバーをアンインストール"]

        classDef blocking fill:#E8F1FB,stroke:#3B82C4,color:#1B4F72
        classDef async fill:#F3E8FF,stroke:#8B5CF6,color:#5B2C8A
        classDef result fill:#E8F5E9,stroke:#43A047,color:#1B5E20
        classDef cleanup fill:#F5F5F5,stroke:#757575,color:#424242
        class blocking blocking
        class async,callback async
        class use,result result
        class uninstall cleanup

シナリオ 1: 1 つのバッファをコピーして待つ
==========================================

次の処理ですぐにコピー結果が必要なときは、:cpp:func:`esp_memcpy_blocking` から始めてください。適したバッファでは DMA を使い、コピー完了まで待ちます。小さなバッファでは安全に CPU コピーへフォールバックします。

.. code-block:: c

    #include "esp_async_memcpy.h"

    async_memcpy_handle_t memcpy_hdl = NULL;
    async_memcpy_config_t config = {
        .backlog = 1,
        .weight = 0,
        .dma_burst_size = 16,
    };

    // Explicitly select the AHB GDMA backend.
    ESP_ERROR_CHECK(esp_async_memcpy_install_gdma_ahb(&config, &memcpy_hdl));

    // src and dst are DMA-accessible buffers. The call returns after dst is ready.
    ESP_ERROR_CHECK(esp_memcpy_blocking(memcpy_hdl, dst, src, copy_size, -1));

    // It is now safe to use dst.
    process_data(dst, copy_size);

    ESP_ERROR_CHECK(esp_async_memcpy_uninstall(memcpy_hdl));

``timeout_ms`` は無期限待ちを意味する ``-1`` にしてください。ブロッキング API はタスクコンテキストから呼び出し、ISR からは呼ばないでください。

ドライバーのインストール
------------------------

ドライバーをインストールするときは DMA バックエンドを明示的に選びます。前の例で使った AHB GDMA バックエンドは、AHB GDMA をサポートするターゲットでのみ利用できます。ターゲットで利用でき、アプリケーションが使う予定の DMA エンジンに合うインストール関数を選んでください。

.. list::

    :SOC_CP_DMA_SUPPORTED: - :cpp:func:`esp_async_memcpy_install_cpdma`
    :SOC_AHB_GDMA_SUPPORTED: - :cpp:func:`esp_async_memcpy_install_gdma_ahb`
    :SOC_AXI_GDMA_SUPPORTED: - :cpp:func:`esp_async_memcpy_install_gdma_axi`
    :SOC_LP_AHB_GDMA_SUPPORTED: - :cpp:func:`esp_async_memcpy_install_gdma_lp_ahb`
    :SOC_DW_GDMA_SUPPORTED: - :cpp:func:`esp_async_memcpy_install_dw_gdma`

1 回のブロッキングコピーだけのときは、:cpp:member:`async_memcpy_config_t::backlog` を 1 に設定します。複数のコピーが同時に保留されうるときは値を大きくしてください。

:cpp:member:`async_memcpy_config_t::dma_burst_size` はバーストサイズ（バイト）を制御します。まず 16 から始め、ワークロードを計測したうえで調整してください。``0`` はドライバー既定値（16 バイト）、``1`` はデータバーストを無効にします。

加重仲裁がサポートされ、アプリケーションが平均バス帯域を調整する必要がない限り、:cpp:member:`async_memcpy_config_t::weight` は 0 にしてください。

シナリオ 2: DMA コピー中も処理を続ける
======================================

DMA がバッファを転送しているあいだ、タスクがほかに実行できる処理があるときは :cpp:func:`esp_async_memcpy` を使います。この関数は要求をキューに入れ、コピー完了前に戻ります。コールバックで、宛先バッファを所有するタスクに通知されます。

.. code-block:: c

    #include "freertos/FreeRTOS.h"
    #include "freertos/semphr.h"
    #include "esp_async_memcpy.h"

    static bool copy_done_cb(async_memcpy_handle_t memcpy_hdl,
                             async_memcpy_event_t *event,
                             void *user_ctx)
    {
        BaseType_t high_task_woken = pdFALSE;
        SemaphoreHandle_t done = (SemaphoreHandle_t)user_ctx;

        xSemaphoreGiveFromISR(done, &high_task_woken);
        return high_task_woken == pdTRUE;
    }

    SemaphoreHandle_t done = xSemaphoreCreateBinary();

    ESP_ERROR_CHECK(esp_async_memcpy(memcpy_hdl, dst, src, copy_size,
                                     copy_done_cb, done));

    // DMA is copying. Do work that does not access src or dst here.
    prepare_next_operation();

    xSemaphoreTake(done, portMAX_DELAY);
    // The callback has run and dst is ready.
    process_data(dst, copy_size);

ドライバーはスレッドセーフなので、複数タスクが同じハンドルへ要求を送れます。要求は投入順に処理されます。アプリケーションで同時に保留しうるコピー数の最大に合わせて ``backlog`` を十分大きくしてください。

.. warning::

    コールバックは ISR コンテキストで実行されます。短く保ち、``xSemaphoreGiveFromISR`` や ``xQueueSendFromISR`` など ISR セーフな関数だけを使ってください。コールバック内でブロッキング API を呼んだり、長い処理をしたり、別のコピーを投入したりしないでください。

バッファサイズとアライメント
============================

ドライバーは非アラインのソース／宛先アドレスを扱います。端の非アライン部分は CPU、キャッシュラインに沿った本体は DMA でコピーするため、通常のバッファを手動でアラインする必要はありません。

:cpp:func:`esp_async_memcpy` では、キャッシュ上の宛先バッファは少なくとも 2 キャッシュライン分の長さが必要です。それより小さい要求は :c:macro:`ESP_ERR_INVALID_SIZE` を返します。標準の ``memcpy`` を使ってください。:cpp:func:`esp_memcpy_blocking` はその場合に自動で CPU コピーを使います。

.. note::

    すべての転送で DMA が自動的に速くなるわけではありません。短いコピーでは CPU の ``memcpy`` のほうが DMA セットアップのオーバーヘッドを避けられます。性能が重要な経路を DMA に移す前に、代表的なバッファサイズで計測してください。

終了とドライバーの解放
======================

必要なあいだはドライバーをインストールしたままにしてください。:cpp:func:`esp_async_memcpy_uninstall` を呼ぶ前に、キュー内のコピーをすべて完了させ、どのタスクも新しい要求を送れない状態にしてください。アンインストールが成功したあと、ハンドルとそのリソースは無効です。

ETM イベント
============

.. only:: SOC_ETM_SUPPORTED and SOC_GDMA_SUPPORT_ETM

    コピー完了時に、`ETM <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/etm.html>`_ モジュール向けのイベントを生成できます。:cpp:func:`esp_async_memcpy_new_etm_event` を :cpp:enumerator:`ASYNC_MEMCPY_ETM_EVENT_COPY_DONE` で呼び出してイベントハンドルを取得し、`ETM のドキュメント <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/etm.html>`_ で説明する手順で ETM タスクへ接続してください。

API リファレンス
================

非同期メモリコピードライバー関数
--------------------------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/async_memcpy.html>`_
