アプリケーションレベルトレース
================================

:link_to_translation:`en:[English]`

概要
--------

ESP-IDF には、アプリケーションの動作解析に役立つ **アプリケーションレベルトレース** という機能があります。この機能は menuconfig で有効にでき、プログラム実行へのオーバーヘッドを最小限に抑えながら、JTAG インターフェース経由でホストと {IDF_TARGET_NAME} の間で任意のデータを送受信できます。

開発者はこのライブラリを使い、実行時のアプリケーション固有の状態をホストへ送信したり、その逆方向でコマンドやほかの種類の情報を受信したりできます。このライブラリの主な用途は次のとおりです。

1. アプリケーション固有のデータの収集。:ref:`app_trace-application-specific-tracing` を参照してください。
2. ホストへの軽量ログ出力。:ref:`app_trace-logging-to-host` を参照してください。
3. システム動作の解析。:ref:`app_trace-system-behaviour-analysis-with-segger-systemview` を参照してください。

アプリケーション例
--------------------

- :example:`system/tracing/app_trace_to_plot` は、アプリケーションレベルトレースライブラリを使い、JTAG 経由でホストへダミーのセンサーデータを送ってプロットする方法を示します。UART 経由のログより高速な代替手段を提供します。

- :example:`system/tracing/app_trace_basic` は、アプリケーションレベルトレースライブラリを使い、JTAG 経由でホストへメッセージをログ出力する方法を示します。UART ログより高速な代替手段を提供します。

API リファレンス
-----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/app_trace.html>`_
