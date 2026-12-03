.. _app_trace-integrating-a-custom-trace-library:

カスタムトレースライブラリの統合
==================================

:link_to_translation:`en:[English]`

:doc:`esp_trace <index>` コンポーネントにより、サードパーティのトレースレコーダをフレームワークをパッチせずに ESP-IDF に接続できます。SEGGER SystemView などの外部エンコーダがこの経路を使います。高レベル設計は :doc:`architecture` を参照してください。

外部コンポーネントは次を提供します。

- ``ESP_TRACE_REGISTER_ENCODER()`` で登録する **エンコーダアダプター**。トレースデータをレコーダーのプロトコルに整形します。
- レコーダーが必要とする FreeRTOS トレースフックを定義する ``esp_trace_freertos_impl.h`` ヘッダー。

エンコーダはホストリンクから独立しています。登録済みの任意の :doc:`トランスポート <transports>` （JTAG／UART 経由の apptrace、USB Serial JTAG、カスタムトランスポートなど）を使えます。

エンコーダポート
----------------

エンコーダは :cpp:struct:`esp_trace_encoder_vtable_t` を実装します。

- ``init`` と ``write`` が唯一の必須コールバックです。
- ``start`` / ``stop`` / ``flush`` は :cpp:func:`esp_trace_start`、:cpp:func:`esp_trace_stop`、:cpp:func:`esp_trace_flush` からディスパッチされます。
- ``panic_handler`` はパニックパスから呼ばれ、アダプターが通常のロックを取らずにフラッシュできます。
- ``take_lock`` / ``give_lock`` はエンコーダのクロスコア直列化を提供します。コアは独自のロックを追加しません。

エンコーダインスタンス（:cpp:struct:`esp_trace_encoder`）は関数テーブル、アクティブなトレースセッションにバインドされたトランスポート、エンコーダー固有の状態を保持します。正確なフィールドは構造体リファレンスを参照してください。

エンコーダがトランスポート固有の設定を必要とする場合、``init`` から型付き構成キーでバインドされたトランスポートを構成します。例としてトランスポートヘッダーサイズを設定する ``ESP_TRACE_TRANSPORT_CFG_HEADER_SIZE`` など。

リンク時にエンコーダを登録します。コアは構成された名前で検索します。

.. code-block:: c

    ESP_TRACE_REGISTER_ENCODER("sysview", &s_sysview_vt);

トランスポートポート
--------------------

トランスポートは :cpp:struct:`esp_trace_transport_vtable_t` を実装します。

``ESP_TRACE_REGISTER_TRANSPORT("name", &vtable)`` で登録します。多くのプロジェクトはカスタムエンコーダーだけで既存トランスポートで十分です。新しいホストリンクが必要なときだけトランスポートを実装します。apptrace トランスポートは :doc:`transports` を参照してください。

ロックと再入
------------

``write``、``flush`` / ``flush_nolock``、``read``、``take_lock`` / ``give_lock``、``panic_handler`` などの実行時コールバックは FreeRTOS トレースフックから実行されることがあります。その一部は ISR コンテキストからも実行され、エンコーダロック保持中に呼ばれることもあります。

.. warning::

    これらのコールバックから、自身がトレースフックを発する FreeRTOS または IDF API を呼んではいけません。``trace*()`` マクロを発火するものはトレーシングパスへ再入し、エンコーダの非再帰スピンロックでデッドロックしたり、ISR コンテキストからタスク専用 API を呼んだりする可能性があります。

実行時コールバックからは特に次の API を避けてください。

- yield するタスク API（``vTaskDelay``、``vTaskSuspend``、``xTaskNotify*``）
- キュー／セマフォ／ミューテックス API（``xQueueSend`` / ``xQueueReceive``、``xSemaphoreTake`` / ``xSemaphoreGive``）
- ストリームバッファとメッセージバッファ API
- 内部ミューテックスを取る可能性のあるヒープ割り当て

実行時コールバックではロックフリーまたはスピンロックのみのプリミティブ（``esp_trace_lock_*``、``esp_trace_rb_*``）、低レベルレジスタアクセス、アトミック、``esp_rom_*`` ヘルパーを使ってください。FreeRTOS API 呼び出しや割り当てなど重い処理は、トレーシング開始前の ``init()`` でのみ行ってください。

複雑なドライバやネットワークスタックが必要なトランスポートでは、実行時コールバックをプロデューサーのみに保ちます。トレースデータを事前割り当て済みのトレースセーフバッファ（``esp_trace_rb_*`` リングバッファなど）にコピーして素早く戻ります。``init()`` で作成したワーカータスクがそのバッファを消費し、SPI マスター、ソケット、StreamBuffer、その他の FreeRTOS 機能をトレースコールバックパスとエンコーダロックの外で呼びます。コールバックはブロックしたり yield API でタスクを起こしたりできないため、ワーカーはバッファをポーリング（またはトランスポートレベルのイベントで起動）し、バッファが満杯のときはデータを破棄してコールバックへバックプレッシャーをかけないようにします。

FreeRTOS トレースフック
-----------------------

FreeRTOS イベントを捕捉するには、トレースエンコーダを実装する外部コンポーネントが ``esp_trace_freertos_impl.h`` ヘッダーを提供し、必要なトレースマクロ（``traceTASK_SWITCHED_IN()``、``traceISR_ENTER()`` など）を定義するべきです。``esp_trace`` は ``CONFIG_ESP_TRACE_LIB_EXTERNAL`` が有効なときにこのヘッダーをインクルードします。

アプリケーション例
------------------

- :example:`system/tracing/esp_trace_custom_library` は、外部エンコーダの配線、FreeRTOS トレースフックのインクルードチェーン、エンコーダロックによるクロスコア直列化を示す最小テンプレートです。
