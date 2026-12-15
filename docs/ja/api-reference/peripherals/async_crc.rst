============================
非同期 CRC 計算
============================

:link_to_translation:`en:[English]`

本書は ESP-IDF の非同期 CRC（Async CRC）ドライバーの機能を紹介します。目次は次のとおりです。

.. contents::
    :local:
    :depth: 2

概要
====

Async CRC ドライバーは General DMA ペリフェラルを使ったハードウェア加速 CRC 計算を提供します。AHB-GDMA と AXI-GDMA の両バックエンドをサポートし、多項式、初期値、ビット反転オプション、最終 XOR 処理を設定可能な柔軟な CRC 演算ができます。

主な機能は次のとおりです。

- General DMA によるハードウェア加速 CRC 計算
- 8 ビット、16 ビット、32 ビット CRC アルゴリズムのサポート
- コールバック通知付き非同期 API
- タイムアウト対応のブロッキング API
- 設定可能なバックログサイズによる要求キューイング
- AHB および AXI DMA バックエンドのサポート

アプリケーション例:

- 通信プロトコルのデータ整合性検証
- ファイルおよびファームウェアのチェックサム計算
- ネットワークパケット検証
- ストレージデータ検証

クイックスタート
================

本節では、Async CRC ドライバーの使い方を簡潔に説明します。実例を通じて、ドライバーの初期化、CRC パラメータ設定、非同期およびブロッキング CRC 計算の手順を示します。

async CRC の典型的な利用の流れは次のとおりです。

.. blockdiag::
    :scale: 100%
    :caption: Async CRC ドライバーの一般的な利用の流れ（クリックで拡大）
    :align: center

    blockdiag {
        default_fontsize = 14;
        node_width = 250;
        node_height = 80;
        class emphasis [color = pink, style = dashed];

        install [label="esp_async_crc_install_gdma_*"];
        calc [label="esp_async_crc_calc"];
        wait [label="Wait for callback"];
        process [label="Process result"];
        uninstall [label="esp_async_crc_uninstall"];

        install -> calc -> wait -> process;
        process -> calc [folded];
        calc -> uninstall [folded];
    }

ドライバーの作成とインストール
----------------------------------

まず Async CRC ドライバーをインストールします。ドライバーはチップの能力に応じて AHB-GDMA と AXI-GDMA の両バックエンドをサポートします。

.. code:: c

    async_crc_handle_t crc_hdl = NULL;
    async_crc_config_t config = {
        .backlog = 8,          // Maximum pending requests in queue
        .dma_burst_size = 16,  // DMA burst size in bytes
    };

    // Install with AHB-GDMA backend (if available)
    ESP_ERROR_CHECK(esp_async_crc_install_gdma_ahb(&config, &crc_hdl));

    // Or install with AXI-GDMA backend (if available)
    // ESP_ERROR_CHECK(esp_async_crc_install_gdma_axi(&config, &crc_hdl));

.. note::

    **AHB-GDMA と AXI-GDMA バックエンドの選択**

    バックエンドの選択は、チップの能力と性能要件に依存します。

    - **AHB-GDMA**: ほとんどの ESP チップで利用可能。AHB バスに接続され、汎用 DMA に適しています。次に最適です。

      - 標準的な性能要件
      - ほとんどの ESP チップバリアントでの互換性

    - **AXI-GDMA**: AXI バスをサポートする上位 ESP チップで利用可能。より高い帯域幅と、メモリ集約処理におけるより良い性能を提供します。次に最適です。

      - 高スループットの CRC 計算
      - 大量データの処理
      - 最大性能が必要なアプリケーション
      - 外部メモリ（PSRAM）へのより効率的なアクセス

ドライバーインスタンス作成時に設定する項目:

- **backlog**: キューに入れられる保留 CRC 要求の最大数。値を大きくするとメモリ使用量は増えますが、バースト的なワークロードではスループットが向上します。
- **intr_priority**: DMA 割り込み優先度。``0`` で既定の低/中優先度を使用し、0 以外で特定の割り込み優先度を要求します。
- **dma_burst_size**: DMA 転送バーストサイズ（バイト）。``0`` でドライバー既定値（16 バイト）、``1`` でデータバーストを無効にします。

ドライバーハンドル ``crc_hdl`` は不透明ポインタで、以降のすべての操作に使います。

非同期 CRC 計算の実行
---------------------------------------

非同期 API では、ブロックせずに CRC 計算をキューに入れられます。

.. code:: c

    static bool crc_complete_callback(async_crc_handle_t crc_hdl, async_crc_event_data_t *edata, void *cb_args)
    {
        uint32_t result = edata->crc_result;
        // Further process the CRC result
        // e.g., send to a task via queue, log it, etc.
        return false;
    }

    // Configure CRC parameters for CRC-32
    async_crc_params_t params = {
        .width = 32,
        .polynomial = 0x04C11DB7,
        .init_value = 0xFFFFFFFF,
        .final_xor_value = 0xFFFFFFFF,
        .reverse_input = true,
        .reverse_output = true,
    };

    // Start async CRC calculation
    const char *data = "Hello, World!";
    size_t data_len = strlen(data);

    ESP_ERROR_CHECK(esp_async_crc_calc(crc_hdl, data, data_len, &params, crc_complete_callback, NULL));

コールバック関数は CRC 計算完了時に割り込みコンテキストで呼び出されます。コールバックは次を受け取ります。

- **crc_hdl**: ドライバーハンドル
- **edata**: CRC 結果を含むイベントデータ
- **cb_args**: ``esp_async_crc_calc`` 投入時に渡したユーザー定義引数

ブロッキング CRC 計算の実行
-----------------------------------

より単純な用途や非同期が不要な場合は、ブロッキング API を使います。

.. code:: c

    uint32_t crc_result = 0;
    async_crc_params_t params = {
        .width = 32,
        .polynomial = 0x04C11DB7,
        .init_value = 0xFFFFFFFF,
        .final_xor_value = 0xFFFFFFFF,
        .reverse_input = true,
        .reverse_output = true,
    };

    const char *data = "Hello, World!";
    size_t data_len = strlen(data);

    // Blocking CRC, wait indefinitely
    ESP_ERROR_CHECK(esp_crc_calc_blocking(crc_hdl, data, data_len, &params, -1, &crc_result));

    printf("CRC result: 0x%08X\n", crc_result);

ブロッキング API は ``timeout_ms = -1`` のみサポートし、CRC 計算が完了するまで無期限に待ちます。

ドライバーのアンインストール
----------------------------

ドライバーが不要になったとき:

.. code:: c

    ESP_ERROR_CHECK(esp_async_crc_uninstall(crc_hdl));

保留中の操作がある場合や CRC エンジンがビジーの場合、アンインストール関数は :c:macro:`ESP_ERR_INVALID_STATE` を返します。アンインストール前にすべての操作が完了していることを確認してください。

CRC パラメータ設定
============================

Async CRC ドライバーは :cpp:type:`async_crc_params_t` 構造体により CRC アルゴリズムを柔軟に設定できます。

CRC 幅
---------

:cpp:member:`async_crc_params_t::width` フィールドは CRC ビット幅を指定します。

- **8**: 8 ビット CRC（例: CRC-8、CRC-8/MAXIM）
- **16**: 16 ビット CRC（例: CRC-16/CCITT、CRC-16/IBM）
- **32**: 32 ビット CRC（例: CRC-32、CRC-32/BZIP2）

多項式
----------

:cpp:member:`async_crc_params_t::polynomial` フィールドは CRC 多項式を 16 進で指定します。一般的な多項式は次のとおりです。

- CRC-32: ``0x04C11DB7``
- CRC-16/CCITT: ``0x1021``
- CRC-16/IBM: ``0x8005``
- CRC-8/MAXIM: ``0x31``

初期値
-------------

:cpp:member:`async_crc_params_t::init_value` フィールドは処理前の初期 CRC 値を設定します。一般的な初期値:

- CRC-32 では ``0xFFFFFFFF``
- 多くの CRC-16 変種では ``0x0000``
- 多くの CRC-8 変種では ``0x00``

最終 XOR 値
---------------

:cpp:member:`async_crc_params_t::final_xor_value` フィールドは最終 CRC 結果と XOR する値を指定します。CRC-32 では一般に ``0xFFFFFFFF`` ですが、変種によっては ``0x0000`` です。

ビット反転オプション
--------------------

- :cpp:member:`async_crc_params_t::reverse_input` が true のとき、各入力バイトのビット順を処理前に反転します
- :cpp:member:`async_crc_params_t::reverse_output` が true のとき、最終 XOR 適用前に最終 CRC 結果のビット順を反転します

これらのオプションは、各 CRC アルゴリズムのリフレクション設定に影響します。

一般的な CRC 設定
-------------------------

次の表は一般的な CRC 設定を示します。

.. list-table::
   :header-rows: 1
   :widths: 18 8 14 14 14 12 12

   * - CRC アルゴリズム
     - 幅
     - 多項式
     - 初期値
     - 最終 XOR
     - 入力反転
     - 出力反転
   * - CRC-32
     - 32
     - 0x04C11DB7
     - 0xFFFFFFFF
     - 0xFFFFFFFF
     - true
     - true
   * - CRC-16/CCITT
     - 16
     - 0x1021
     - 0x0000
     - 0x0000
     - false
     - false
   * - CRC-16/IBM
     - 16
     - 0x8005
     - 0x0000
     - 0x0000
     - true
     - true
   * - CRC-8/MAXIM
     - 8
     - 0x31
     - 0x00
     - 0x00
     - true
     - true

スレッド安全性
==============

Async CRC ドライバーはスレッドセーフに設計され、複数タスクから利用できます。ドライバーは **競合のない有限状態機械（FSM）** アーキテクチャにより、スレッド安全性と同時 CRC 要求の適切な処理を保証します。

スレッド安全性の保証
------------------------

- すべての公開 API は異なるタスクから同時に呼び出せます
- ドライバーは内部状態保護のためにアトミック操作とクリティカルセクションを使用します
- 要求キューイングにより、同時呼び出しが適切に直列化されます

ISR コンテキストの制限
------------------------

非同期 API もブロッキング API も割り込みコンテキストから呼び出せません。具体的には:

- :cpp:func:`esp_async_crc_calc`: メモリ割り当て/解放、DMA 準備、ログなど ISR 非安全な処理を含みます
- :cpp:func:`esp_crc_calc_blocking`: ブロックし得る同期プリミティブを使用します

コールバックの制限
---------------------

コールバック関数（:cpp:type:`async_crc_isr_cb_t`）は割り込みコンテキストで実行されます。したがって:

- ブロッキング操作（例: ``vTaskDelay``、タイムアウト付き ``xQueueSend``）を行わないでください
- システムの割り込みレイテンシに影響しないよう、実行時間を最小にしてください
- ``malloc`` などでメモリを割り当てないでください
- ISR 安全な FreeRTOS API（例: ``xQueueSendFromISR``、``xSemaphoreGiveFromISR``）のみを使用してください
- コールバックが高優先度タスクを起こした場合は ``true`` を返してください

キューを使うコールバックの例:

.. code:: c

    static bool crc_callback(async_crc_handle_t crc_hdl, async_crc_event_data_t *edata, void *cb_args)
    {
        QueueHandle_t queue = (QueueHandle_t)cb_args;
        BaseType_t high_task_awoken = pdFALSE;
        // Send result to a task via ISR-safe queue
        xQueueSendFromISR(queue, &edata->crc_result, &high_task_awoken);
        return high_task_awoken == pdTRUE;
    }

バッファ要件
===================

Async CRC ドライバーにはデータバッファに関する要件があります。

メモリ種別
-----------

データバッファは内部メモリ（DRAM/IRAM）または外部メモリ（PSRAM、Flash）に置けます。ドライバーが両方を自動処理します。

.. code:: c

    // Internal RAM
    static char internal_data[] = "Data in internal RAM";
    esp_async_crc_calc(crc_hdl, internal_data, strlen(internal_data), &params, callback, NULL);

    // External Flash
    static const char *flash_data = "Data in external Flash";
    esp_async_crc_calc(crc_hdl, flash_data, strlen(flash_data), &params, callback, NULL);

性能に関する考慮事項
==========================

バックログ設定
---------------------

``backlog`` 設定は性能に影響します。

- **小さいバックログ** （4–8）: メモリ使用量は低いが、高負荷時にバックプレッシャーが発生し得る
- **大きいバックログ** （16+）: バースト的ワークロードではスループットが良いが、メモリ使用量は増える

アプリケーションのメモリ制約とワークロードパターンに応じて選択してください。

DMA バーストサイズ
------------------

``dma_burst_size`` は DMA 転送効率に影響します。

- 大きいバーストはスループットを改善できる
- 典型的な値: 16、32、64 バイト
- ``0`` でドライバー既定値（16 バイト）、``1`` でデータバーストを無効

最適値はチップの DMA コントローラ能力に依存します。

アプリケーション例
====================

- :example:`peripherals/dma/async_crc` は、対話型コンソール CLI 経由で Async CRC ドライバーを使う方法を示します。

API リファレンス
================

Async CRC ドライバー関数
--------------------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/async_crc.html>`_
