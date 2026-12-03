トレーシングのアーキテクチャ
============================

:link_to_translation:`en:[English]`

本ドキュメントでは、ESP-IDF トレーシングシステムの高レベル設計を説明します。

概要
----

アプリケーションは ``esp_trace`` を使ってターゲットから実行時情報を収集し、分析用にホストツールへ送信します。SEGGER SystemView による FreeRTOS タスクと ISR 分析、Gcov によるソースコードカバレッジ、apptrace 経由のアプリケーション固有データ収集などのユースケースをサポートします。

ESP-IDF は一般的なトレーシング形式とトランスポートを提供し、同じフレームワークをカスタムトレース形式や SPI や UDP 経由のトランスポートなどの新しいものへ拡張できます。

ESP-IDF トレーシングシステムは **Port & Adapter** 設計に従います。アプリケーションは公開 ``esp_trace`` API を呼び出し、トレーシングコアが選択されたエンコーダと選択されたトランスポートを接続します。

この設計は次を提供します。

- アプリケーション向けの安定した API。
- トレース形式とホストリンクの独立した選択。
- アダプター固有の詳細をコアトレーシングコードの外に保持。
- 起動とパニック処理をトレーシングシステムが担当。

.. mermaid::

    flowchart TB
        app["Application<br/>FreeRTOS tasks, ISRs, esp_trace_write(), trace macros"]
        api["Public interface<br/>esp_trace API"]
        core["Core tracing code<br/>esp_trace component<br/>session, multi-core init, adapter coordination"]
        registry["Runtime registry<br/>maps configured names to adapters"]
        host["Host link<br/>OpenOCD over JTAG, UART, or USB Serial JTAG"]

        subgraph PORTS["Ports"]
            direction LR
            enc_port["Encoder port"]
            transport_port["Transport port"]
        end

        subgraph ADAPTERS["Adapters"]
            direction LR
            encoder["Encoder adapter<br/>external component, for example espressif/esp_sysview<br/>formats recorder events"]
            transport["Transport adapter<br/>esp_trace component<br/>apptrace over JTAG/UART, USB Serial JTAG"]
        end

        app --> api --> core
        core --- registry
        core --> enc_port
        core --> transport_port
        enc_port --> encoder
        transport_port --> transport
        encoder -.-> transport
        transport --> host

コンポーネント
--------------

コアトレーシングコード
^^^^^^^^^^^^^^^^^^^^^^

``esp_trace`` コンポーネントは公開 API を含み、アクティブなトレースセッションを維持します。起動時にエンコーダ／トランスポートのペアを作成し、マルチコア初期化を調整し、API 呼び出しを選択されたアダプターへ転送します。

エンコーダポート
^^^^^^^^^^^^^^^^

エンコーダポートインターフェース（:component_file:`esp_trace_port_encoder.h <esp_trace/include/esp_trace_port_encoder.h>`）は、トレースライブラリが ``esp_trace`` に接続する方法を定義します。エンコーダはトレース書き込みまたはトレースフックイベントを受け取り、SystemView プロトコルなどレコーダー固有の形式に変換します。``esp_trace`` はこのインターフェースを定義しますがエンコーダは同梱しません。エンコーダは ``espressif/esp_sysview`` などの外部コンポーネントが提供します。:doc:`custom-trace-library` を参照してください。

トランスポートポート
^^^^^^^^^^^^^^^^^^^^

トランスポートポートインターフェース（:component_file:`esp_trace_port_transport.h <esp_trace/include/esp_trace_port_transport.h>`）は、エンコード済みトレースデータがターゲットから出る方法を定義します。トランスポートはバイトをホスト向けリンクへ書き込み、フラッシュ、ホスト接続確認、パニック時出力などリンク固有の操作を扱います。``esp_trace`` は JTAG／UART 経由の組み込み apptrace と USB Serial JTAG のトランスポートアダプタを提供します。:doc:`transports` を参照してください。

各トレースセッションは 1 つのエンコーダと 1 つのトランスポートをペアにします。エンコーダはセッションで選択されたトランスポートへエンコード済みトレースデータを渡せ、実行時のトレース書き込みはメモリを割り当てません。

初期化
------

``esp_trace`` は、プロジェクト構成で選択されたエンコーダとトランスポートに基づき、システム起動時に自動初期化されます。アプリケーションは通常、公開トレーシング API を使う前に別の初期化関数を呼ぶ必要はありません。アダプター固有の初期化要件は :doc:`custom-trace-library` で説明します。

データフロー
------------

典型的な書き込みは公開 API からエンコーダ、次にトランスポートへ流れます。

.. mermaid::

    flowchart TD
        write["esp_trace_write(handle, data, size, tmo)"]
        validate["Core validates the handle"]
        encode["Encoder writes formatted data<br/>for example SystemView protocol"]
        send["Transport sends encoded bytes<br/>JTAG, UART, or USB Serial JTAG"]
        status["Status returns to the caller"]

        write --> validate --> encode --> send --> status

パニック処理
------------

パニック時は割り込みが無効化され、通常のロックは使えません。コアはアクティブなエンコーダとトランスポートのオプションのパニックコールバックを呼び出します。各アダプターは通常のロックを取らずに自身のバッファをフラッシュできます。パニックフラッシュはブロックしたり通常のロックを使ってはいけないため、データを失う可能性は残ります。

レジストリ
----------

アダプターはリンク時に ``ESP_TRACE_REGISTER_ENCODER()`` および ``ESP_TRACE_REGISTER_TRANSPORT()`` で自身を登録します。初期化時、コアは構成された名前でエンコーダとトランスポートを検索します。アプリケーションにリンクされたアダプターのみが利用可能で、新しいアダプターの追加にコアの変更は不要です。

関連ドキュメント
----------------

- :doc:`custom-trace-library`: アダプター作成者向け契約（エンコーダとトランスポートの関数テーブル、登録、ロックと再入の規則）
- :doc:`transports`: apptrace トランスポートとスタンドアロン apptrace の使い方
- :doc:`sysview`: SEGGER SystemView の使い方
- `ESP Trace API リファレンス（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_trace.html>`_: ESP Trace API リファレンス
