.. _app_trace-function-tracing:

コンパイラ計測による関数トレーシング
====================================

:link_to_translation:`en:[English]`

関数トレーシングは、手動のトレースポイントなしで、すべての関数の出入りを自動記録します。ソースファイルを GCC フラグ ``-finstrument-functions`` でビルドすると、コンパイラが各関数の開始と終了に呼び出しを挿入します。これらの呼び出しは :doc:`esp_trace <index>` コンポーネントが提供するフックへ行き、イベントをアクティブなトレースエンコーダ（例: SystemView）へ転送します。イベントは生の関数アドレスと呼び出しサイトアドレスを運びます。SystemView は生アドレスとして記録し、アドレスから関数名への解決は ELF ファイルに対して別途行います（``addr2line`` やカスタムツールなど）。

関数トレーシングの有効化
------------------------

``CONFIG_ESP_TRACE_FUNCTION_TRACE`` を有効にします。次のオプションが関数トレーシングを制御します。

- ``CONFIG_ESP_TRACE_FUNCTION_TRACE`` — 関数トレースフックとランタイムをビルドします。
- ``CONFIG_ESP_TRACE_FUNCTION_TRACE_AUTO_START`` — 有効時（既定）、記録はエンコーダの状態に従い、ホストがセッションを開始するとすぐに始まります。無効時は、アプリケーションが :cpp:func:`esp_trace_function_trace_start` を呼ぶまでイベントは発行されません。ホストセッションがアクティブなだけでは不十分です。

このオプションを有効にするとフックとランタイムがビルドに含まれますが、コードに ``-finstrument-functions`` は追加されないため、それ単体ではイベントは発生しません。コンポーネントやファイルをトレースするには、トレースしたいソース向けにその ``CMakeLists.txt`` からフラグを追加します。

.. code-block:: cmake

    if(CONFIG_ESP_TRACE_FUNCTION_TRACE)
        target_compile_options(${COMPONENT_LIB} PRIVATE -finstrument-functions)
    endif()

GCC の ``-finstrument-functions-exclude-file-list`` と ``-finstrument-functions-exclude-function-list`` で特定のファイルや関数をスキップできます。計測範囲は自身のコンポーネントに限定し、フラッシュキャッシュが無効な状態で動作するコード（IRAM ISR、SPI フラッシュ操作など）は計測しないでください。

関数トレースイベントのデコード
------------------------------

SystemView キャプチャを収集した後（:doc:`sysview` を参照）、処理スクリプトで関数トレースイベントをデコードします。

.. code-block:: bash

    $IDF_PATH/tools/esp_app_trace/sysviewtrace_proc.py -i func -b </path/to/program.elf> -t {IDF_TARGET_TOOLCHAIN_PREFIX}- file:///path/to/trace.svdat

``-i func`` オプションは関数トレースイベントストリームを選択します。スクリプトは ELF とツールチェーンプレフィックスでアドレスを解決し、各トレース関数についてアドレス、出入り回数、ソース位置を一覧するレポートを出力します。

アプリケーション例
------------------

- :example:`system/tracing/function_tracing` はコンパイラ計測による関数出入りトレーシングと、どのコードを計測するかの制御方法を示します。
