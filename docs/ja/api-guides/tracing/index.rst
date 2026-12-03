トレーシング
============

:link_to_translation:`en:[English]`

概要
----

ESP-IDF はプログラムの動作分析とデバッグのためのトレーシングシステムを提供します。{IDF_TARGET_NAME} から実行時データを収集し、オーバーヘッドを最小限に抑えてホストコンピュータへ送信できます。

システムは **esp_trace** コンポーネントを中心としています。公開トレース API を提供し、アクティブなトレースセッションを管理し、トレースエンコーダとトレーストランスポートを接続します。SEGGER SystemView、Gcov、apptrace トランスポートなどの他のトレース機能もこのモデルに組み込まれます。

``esp_trace`` コンポーネントは一般的なトレース形式とトランスポートをサポートし、拡張可能に設計されています。新しいトレース形式とトランスポートを ESP-IDF を変更せずに追加できます。設計の詳細は :doc:`architecture` を参照してください。

- **トレース形式**: 業界標準の FreeRTOS 分析用 SEGGER SystemView（:doc:`sysview` を参照）、または独自レコーダー（:doc:`custom-trace-library` を参照）。
- **トランスポート**:

  .. list::

      - JTAG または UART 経由の :doc:`apptrace トランスポート <transports>` （``app_trace`` コンポーネント）
      :SOC_USB_SERIAL_JTAG_SUPPORTED: - USB Serial JTAG トランスポート

パスの選び方
------------

.. list-table::
    :header-rows: 1
    :widths: 40 60

    * - 目的
      - 参照先
    * - FreeRTOS タスク／ISR の動作を分析する
      - :doc:`SEGGER SystemView <sysview>`
    * - 任意のアプリケーションデータを送受信する、またはホストへログ出力する
      - :doc:`Application Level Tracing トランスポート <transports>`
    * - ソースコードカバレッジを収集する
      - :doc:`Gcov <gcov>`
    * - すべての関数の出入りを自動でトレースする
      - :doc:`関数トレーシング <function-tracing>`
    * - サードパーティのトレースレコーダを統合する
      - :doc:`カスタムトレースライブラリ <custom-trace-library>`

トランスポートの選び方
----------------------

トレース形式とトランスポートは独立して選択します。利用可能なハードウェアに基づいてホストリンクを選びます。

.. list::

    - **JTAG 経由の apptrace**: 最高スループットとホスト起点の制御（開始、停止、ダンプ）。ホストに JTAG アダプタと OpenOCD が必要です。SystemView とオンデマンドの Gcov ダンプに最適です。
    - **UART 経由の apptrace**: デバッグプローブの代わりに未使用 UART を使用しますが、スループットは JTAG より低くなります。コンソールに使っていない UART を選んでください。
    :SOC_USB_SERIAL_JTAG_SUPPORTED: - **USB Serial JTAG**: チップ内蔵の USB ペリフェラルを単一の USB ケーブルで使用し、外部アダプタは不要です。トレースデータはペリフェラルの JTAG ではなくシリアル（CDC）インターフェース経由で流れます。USB Serial JTAG がコンソールに使われていない場合に利用できます。

主な機能
--------

- **自動初期化**: 起動時にトレーシングが自動構成されます
- **マルチコア対応**: シングルコアとデュアルコアチップで動作します
- **拡張可能**: カスタムトレース形式またはトランスポートを追加できます。:doc:`architecture` を参照

クイックスタート: SystemView トレーシング
------------------------------------------

FreeRTOS システム分析用に SEGGER SystemView トレーシングを有効にするには:

1. プロジェクトの ``idf_component.yml`` に ``espressif/esp_sysview`` 依存を追加します。

2. 外部トレースライブラリ（``CONFIG_ESP_TRACE_LIB_EXTERNAL``）を有効にして選択します。

3. apptrace トランスポート（``CONFIG_ESP_TRACE_TRANSPORT_APPTRACE``）を有効にして選択します。

4. データ送信先を JTAG（``CONFIG_APPTRACE_DEST_JTAG``）に設定して有効にします。

5. アプリケーションをビルドしてフラッシュします。

   .. code-block:: bash

       idf.py build flash

SystemView の詳細な使い方、OpenOCD のセットアップ、ホスト側の可視化は :doc:`sysview` を参照してください。

詳細ガイド
----------

.. toctree::
    :maxdepth: 1

    architecture
    transports
    sysview
    gcov
    function-tracing
    custom-trace-library

関連ドキュメント
----------------

- `ESP Trace API リファレンス（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_trace.html>`_: ESP Trace API リファレンス
- `Application Level Tracing API リファレンス（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/app_trace.html>`_: Application Level Tracing（トランスポート）API リファレンス
- :doc:`/api-guides/jtag-debugging/index`: JTAG デバッグのセットアップとハードウェア構成
- `SEGGER SystemView <https://www.segger.com/products/development-tools/systemview/>`_: 公式 SystemView ツールとドキュメント
- `OpenOCD <https://openocd.org/>`_: Open On-Chip Debugger

サンプル
--------

- :example:`system/tracing/app_trace_basic`: 基本的なアプリケーショントレーシング
- :example:`system/tracing/sysview_tracing`: SystemView トレーシング例
- :example:`system/tracing/sysview_tracing_heap_log`: SystemView によるヒープトレーシング
- :example:`system/tracing/gcov`: JTAG 経由のソースコードカバレッジ
- :example:`system/tracing/function_tracing`: コンパイラ計測による関数出入りトレーシング
- :example:`system/tracing/esp_trace_custom_library`: 外部トレースライブラリ統合テンプレート
