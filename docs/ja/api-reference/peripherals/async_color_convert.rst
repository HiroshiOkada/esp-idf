=============================
非同期カラー変換
=============================

:link_to_translation:`en:[English]`

本書は ESP-IDF の非同期カラー変換（Async Color Convert）ドライバーを紹介します。目次は次のとおりです。

.. contents::
    :local:
    :depth: 2

概要
====

{IDF_TARGET_NAME} は、CPU から 2D コピーとカラー変換処理をオフロードできる DMA2D エンジンを備えています。

本ドライバーは、次のようなアプリケーションで有用です。

- 画像をあるピクセル形式から別の形式へ変換する
- より大きな画像の一部ウィンドウだけをコピーする
- CPU で処理せずに複数の変換をキューに入れる
- RGB と UYVY 形式の間で移行しつつ、RGB/YUV 変換規格を選ぶ

非同期カラー変換ドライバーは、DMA2D 要求の準備、キューイング、完了処理を小さな API にまとめ、次の両方をサポートします。

- ISR コールバック付きの非同期投入
- 同じ要求パス上に構築した、より単純なブロッキング API

クイックスタート
================

本ドライバーが初めての場合は、最も単純な流れから始めてください。

1. ドライバーをインストールする
2. 1 つの :cpp:type:`async_color_convert_request_t` を準備する
3. ブロッキング API または非ブロッキング API のいずれかで変換を投入する
4. 変換完了後に変換済み出力バッファを利用する
5. 別の要求を投入するか、終了時にドライバーをアンインストールする

典型的な利用の流れは次のとおりです。

.. mermaid::

    flowchart TD
        install["ドライバーをインストール<br/>esp_async_color_convert_install_dma2d"] --> request["要求を準備<br/>async_color_convert_request_t"]
        request --> blocking["ブロッキング経路<br/>esp_color_convert_blocking"]
        request --> nonBlocking["非ブロッキング経路<br/>esp_async_color_convert"]
        nonBlocking --> callback["コールバックまたはタスク通知を待つ"]
        blocking --> result["変換済みバッファを使用"]
        callback --> result
        result --> request
        result --> uninstall["任意のクリーンアップ<br/>esp_async_color_convert_uninstall"]

シナリオ 1: ブロッキング変換 1 件から始める
==============================================

API を学ぶ最も簡単な方法は、1 枚の画像を変換し、完了するまで待つことです。

次の流れは :example:`peripherals/dma/async_color_convert` 例に沿っています。埋め込み UYVY422 画像 1 枚を BGR24 に変換し、アプリケーションが変換結果を利用します。

.. code:: c

    async_color_convert_handle_t conv_hdl = NULL; // Driver handle returned by the install API
    async_color_convert_config_t config = {
        .backlog = 1,          // One in-flight request is enough for this simple blocking example
        .dma_burst_size = 16,  // Start with the default burst size used by the example
    };
    // Create one Async Color Convert driver instance backed by DMA2D.
    ESP_ERROR_CHECK(esp_async_color_convert_install_dma2d(&config, &conv_hdl));

    async_color_convert_request_t req = {
        .src_buffer = sample_96x64_uyvy_yuv_start, // Source image can be in flash or RAM, as long as DMA can access it
        .src_stride = 96,                          // Source image row stride, in pixels
        .src_height = 64,                          // Source image height, in pixels
        .src_x = 0,                                // Start from the left edge of the source image
        .src_y = 0,
        .dst_buffer = dst_bgr,                    // Destination buffer in DMA-capable RAM
        .dst_stride = 96,                         // Destination image row stride, in pixels
        .dst_height = 64,                         // Destination image height, in pixels
        .dst_x = 0,                               // Write the converted output from the top-left corner
        .dst_y = 0,
        .copy_width = 96,                         // Convert the full image width, in pixels
        .copy_height = 64,                        // Convert the full image height, in pixels
        .src_color_format = ESP_COLOR_FOURCC_UYVY,   // Source pixels are UYVY422
        .dst_color_format = ESP_COLOR_FOURCC_BGR24,  // Destination pixels are BGR24 (used as RGB888 in this driver)
        .color_conv_std = COLOR_CONV_STD_RGB_YUV_BT601, // RGB/YUV standard used for this conversion pair
    };

    // Wait until DMA2D finishes the conversion. -1 means wait forever.
    ESP_ERROR_CHECK(esp_color_convert_blocking(conv_hdl, &req, -1));

    // Release the driver after all conversions are done.
    ESP_ERROR_CHECK(esp_async_color_convert_uninstall(conv_hdl));

この流れで次の要点が分かります。

- :cpp:func:`esp_async_color_convert_install_dma2d` がドライバーインスタンスを作成します
- :cpp:type:`async_color_convert_request_t` がソース画像、宛先画像、変換ウィンドウを記述します
- :cpp:func:`esp_color_convert_blocking` がハードウェアの変換完了を待ちます
- :cpp:func:`esp_async_color_convert_uninstall` がドライバーリソースを解放します

ブロッキング API では、``timeout_ms = -1`` は無期限待ちを意味します。ほかのタイムアウト値は現在未サポートで、``ESP_ERR_INVALID_ARG`` を返します。

``async_color_convert_request_t`` の理解
-----------------------------------------------

多くの問題は要求の組み立てミスに起因するため、構造体を注意深く理解する価値があります。

.. important::

    :cpp:type:`async_color_convert_request_t` では、すべての幾何フィールドはバイトではなく **ピクセル** 単位です。``src_stride``、``src_height``、``src_x``、``src_y``、``dst_stride``、``dst_height``、``dst_x``、``dst_y``、``copy_width``、``copy_height`` を含みます。

    ``src_stride`` と ``dst_stride`` は行ストライドであり、変換幅ではありません。メモリ上の画像 1 行が何ピクセル分広がるかを表し、より大きな画像内のウィンドウだけを変換するときは ``copy_width`` より大きくなり得ます。

この構造体は同時に次の 2 つを記述します。

- メモリ上のソース画像と宛先画像全体
- 変換対象とする矩形ウィンドウ

主なフィールドは次のとおりです。

- :cpp:member:`async_color_convert_request_t::src_buffer`
    ソース画像のベースアドレス
- :cpp:member:`async_color_convert_request_t::src_stride`
    ソース画像の行ストライド（ピクセル）
- :cpp:member:`async_color_convert_request_t::src_height`
    ソース画像の高さ（ピクセル）
- :cpp:member:`async_color_convert_request_t::src_x` および :cpp:member:`async_color_convert_request_t::src_y`
    ソースウィンドウの左上
- :cpp:member:`async_color_convert_request_t::dst_buffer`
    宛先画像のベースアドレス
- :cpp:member:`async_color_convert_request_t::dst_stride`
    宛先画像の行ストライド（ピクセル）
- :cpp:member:`async_color_convert_request_t::dst_height`
    宛先画像の高さ（ピクセル）
- :cpp:member:`async_color_convert_request_t::dst_x` および :cpp:member:`async_color_convert_request_t::dst_y`
    変換ウィンドウの書き込み先左上
- :cpp:member:`async_color_convert_request_t::copy_width` および :cpp:member:`async_color_convert_request_t::copy_height`
    変換する矩形のサイズ
- :cpp:member:`async_color_convert_request_t::src_color_format` および :cpp:member:`async_color_convert_request_t::dst_color_format`
    ソースおよび宛先のピクセル形式
- :cpp:member:`async_color_convert_request_t::color_conv_std`
    RGB と YUV の間の変換で使う RGB/YUV 変換規格

ソースウィンドウと宛先ウィンドウの両方が、対応する画像の範囲内に収まっている必要があります。

サポートされる変換
---------------------

現時点で本ドライバーがサポートする形式の組み合わせは次のとおりです。

.. list-table::
    :header-rows: 1

    * - ソース形式
      - 宛先形式
      - 変換規格
    * - ``ESP_COLOR_FOURCC_RGB16``
      - ``ESP_COLOR_FOURCC_RGB16``
      - N/A
    * - ``ESP_COLOR_FOURCC_BGR24``
      - ``ESP_COLOR_FOURCC_BGR24``
      - N/A
    * - ``ESP_COLOR_FOURCC_RGB24``
      - ``ESP_COLOR_FOURCC_RGB24``
      - N/A
    * - ``ESP_COLOR_FOURCC_UYVY``
      - ``ESP_COLOR_FOURCC_UYVY``
      - N/A
    * - ``ESP_COLOR_FOURCC_BGR24``
      - ``ESP_COLOR_FOURCC_RGB24``
      - N/A
    * - ``ESP_COLOR_FOURCC_RGB24``
      - ``ESP_COLOR_FOURCC_BGR24``
      - N/A
    * - ``ESP_COLOR_FOURCC_RGB16``
      - ``ESP_COLOR_FOURCC_BGR24``
      - N/A
    * - ``ESP_COLOR_FOURCC_BGR24``
      - ``ESP_COLOR_FOURCC_RGB16``
      - N/A
    * - ``ESP_COLOR_FOURCC_RGB24``
      - ``ESP_COLOR_FOURCC_RGB16``
      - N/A
    * - ``ESP_COLOR_FOURCC_BGR24``
      - ``ESP_COLOR_FOURCC_UYVY``
      - BT.601
    * - ``ESP_COLOR_FOURCC_BGR24``
      - ``ESP_COLOR_FOURCC_UYVY``
      - BT.709
    * - ``ESP_COLOR_FOURCC_RGB24``
      - ``ESP_COLOR_FOURCC_UYVY``
      - BT.601
    * - ``ESP_COLOR_FOURCC_RGB24``
      - ``ESP_COLOR_FOURCC_UYVY``
      - BT.709
    * - ``ESP_COLOR_FOURCC_UYVY``
      - ``ESP_COLOR_FOURCC_BGR24``
      - BT.601
    * - ``ESP_COLOR_FOURCC_UYVY``
      - ``ESP_COLOR_FOURCC_BGR24``
      - BT.709

.. note::

    常に :cpp:member:`async_color_convert_request_t::src_color_format` と
    :cpp:member:`async_color_convert_request_t::dst_color_format` を設定してください。
    RGB と YUV の間で変換するときは :cpp:member:`async_color_convert_request_t::color_conv_std` を設定してください。

シナリオ 2: コールバック付き非同期 API を使う
====================================================

ブロッキングの流れが分かったら、次は要求をキューに入れ、完了時にドライバーから割り込みコンテキストで通知を受け取ります。

.. code:: c

    static bool color_conv_done_cb(async_color_convert_handle_t conv_hdl,
                                   async_color_convert_event_data_t *edata,
                                   void *cb_args)
    {
        BaseType_t high_task_wakeup = pdFALSE; // Required by FreeRTOS when an ISR wakes a task
        SemaphoreHandle_t sem = (SemaphoreHandle_t)cb_args; // User context passed at submit time
        // Notify a waiting task that the conversion has finished.
        xSemaphoreGiveFromISR(sem, &high_task_wakeup);
        // Return true when the unblocked task should run immediately after the ISR.
        return high_task_wakeup == pdTRUE;
    }

    async_color_convert_request_t req = {
        .src_buffer = src_buf,   // Source image base address
        .src_stride = src_width, // Source image row stride, in pixels
        .src_height = src_height,
        .src_x = 0,
        .src_y = 0,
        .dst_buffer = dst_buf,   // Destination image base address
        .dst_stride = dst_width, // Destination image row stride, in pixels
        .dst_height = dst_height,
        .dst_x = 0,
        .dst_y = 0,
        .copy_width = copy_width,
        .copy_height = copy_height,
        .src_color_format = ESP_COLOR_FOURCC_RGB16,
        .dst_color_format = ESP_COLOR_FOURCC_BGR24,
    };

    // Queue one asynchronous request. The callback runs later in ISR context.
    ESP_ERROR_CHECK(esp_async_color_convert(conv_hdl, &req, color_conv_done_cb, sem));
    // Wait in task context until the callback gives the semaphore.
    xSemaphoreTake(sem, portMAX_DELAY);

コールバックは ISR コンテキストで実行されるため、短く保ち、``xSemaphoreGiveFromISR`` や ``xQueueSendFromISR`` など ISR 安全な API だけを使ってください。

運用上の注意
=================

ドライバー設定
--------------------

ドライバー設定フィールドは次のとおりです。

- :cpp:member:`async_color_convert_config_t::backlog`
    実行中または保留中の要求の最大数。``0`` はドライバー既定値を使用します。
- :cpp:member:`async_color_convert_config_t::dma_burst_size`
    DMA バーストサイズ（バイト）。``0`` はドライバー既定値を使用します。
- :cpp:member:`async_color_convert_config_t::intr_priority`
    DMA2D 割り込み優先度。``0`` は既定の低/中優先度を使用します。

DMA バーストサイズ
------------------

``dma_burst_size`` は DMA 転送効率に影響します。

- 大きいバーストはスループットを改善する場合があります
- 大きいバーストはバス占有も増やすため、すべてのワークロードで最適とは限りません
- 一般的な開始値は 16、32、64 バイトです

最適値はチップの DMA コントローラ能力と、システム内の他アクティブコンポーネントとのメモリ帯域の共有状況に依存します。

スレッド安全性と ISR 規則
---------------------------

- ドライバーはスレッドセーフです。異なるタスクからの要求は内部キューで直列化されます。
- :cpp:func:`esp_async_color_convert` はタスクから呼び出して要求をエンキューできます。
- コールバック型 :cpp:type:`async_color_convert_isr_cb_t` は ISR コンテキストで実行されます。
- コールバックからブロッキング API を呼び出さないでください。
- :cpp:func:`esp_color_convert_blocking` は ISR コンテキストから呼び出してはいけません。

ドライバーのアンインストール
----------------------------

ドライバーが不要になったとき:

.. code:: c

    // Uninstall only after all queued conversions have completed.
    ESP_ERROR_CHECK(esp_async_color_convert_uninstall(conv_hdl));

要求がまだ保留中の場合、:cpp:func:`esp_async_color_convert_uninstall` は :c:macro:`ESP_ERR_INVALID_STATE` を返します。

アプリケーション例
===================

- :example:`peripherals/dma/async_color_convert` は、初心者向けのブロッキング変換フローを示します。

  - 埋め込み ``.yuv`` 画像をマップ済みフラッシュから直接読み取る
  - DMA2D が UYVY422 から BGR24 へ変換する
  - 変換結果を Base64 エンコードしてコンソールに出力する
  - pytest が画像を PNG アーティファクトとして再構成し、ゴールデン参照画像と比較する

API リファレンス
================

非同期カラー変換ドライバー関数
------------------------------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/async_color_convert.html>`_
