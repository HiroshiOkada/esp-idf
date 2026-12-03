ESP トレース
============

:link_to_translation:`en:[English]`

概要
--------

``esp_trace`` コンポーネントは ESP-IDF トレースのエントリポイントです。公開トレース API を提供し、アクティブなトレースセッションを管理し、SEGGER SystemView のような選択されたエンコーダと、apptrace のような選択されたトランスポートを接続します。

概念的な概要、アーキテクチャ、利用ガイドについては、:doc:`/api-guides/tracing/index` を参照してください。

アプリケーション例
--------------------

- :example:`system/tracing/esp_trace_custom_library` は、外部のトレースライブラリ（エンコーダ）を ``esp_trace`` コアに統合する方法を示します。

API リファレンス
-----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_trace.html>`_
