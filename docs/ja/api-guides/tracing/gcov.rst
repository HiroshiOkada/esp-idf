.. _app_trace-gcov-source-code-coverage:

Gcov（ソースコードカバレッジ）
==============================

:link_to_translation:`en:[English]`

Gcov はソースコードカバレッジ分析ツールです。ESP-IDF では、ターゲットで生成されたカバレッジデータを apptrace（JTAG または UART）経由でホストにダンプし、標準の ``.gcda`` ファイルに変換して通常のホスト側ツールで処理します。

レポート生成には、``--coverage`` でコンパイルした各ソースについてビルド時にコンパイラが生成する ``.gcno`` ノートファイルも必要です。ホスト側ツールは実行時の ``.gcda`` カウントと ``.gcno`` ファイルおよび元ソースを組み合わせてカバレッジレポートを生成します。

Gcov はホストへのデータ転送にトレーシング基盤を使いますが、まだ :doc:`esp_trace <index>` のエンコーダ／トランスポートモデルに完全には従っていません。特に apptrace トランスポート（JTAG または UART）に結び付いており、カスタムトランスポートの選択はサポートしていません。

カバレッジサポートはマネージドコンポーネント `espressif/esp_gcov <https://components.espressif.com/components/espressif/esp_gcov>`_ が提供します。プロジェクトの ``idf_component.yml`` に追加してください。

.. code-block:: yaml

    dependencies:
      espressif/esp_gcov: ^1

カバレッジデータは、アプリケーション内のハードコードされた地点（JTAG または UART 経由の apptrace）でダンプするか、ホストから OpenOCD の ``esp gcov`` コマンド（JTAG のみ）でオンデマンド取得できます。完全なセットアップ、構成オプション、コマンドの使い方は、上記リンクのコンポーネント README を参照してください。

アプリケーション例
------------------

- :example:`system/tracing/gcov` はプロジェクトへのコードカバレッジ追加と JTAG 経由のカバレッジデータ収集を示します。
