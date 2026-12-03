静的解析
========

:link_to_translation:`en:[English]`

静的解析ツールは、プログラムを実行せずにソースコードのエラーや脆弱性をチェックします。開発者が早期に問題を見つけ、コード品質を向上させるのに役立ちます。

GNU 静的解析
------------

GNU 静的解析は GCC に同梱されます（`GCC ドキュメント <https://gcc.gnu.org/onlinedocs/gcc/Static-Analyzer-Options.html>`_ を参照）。アプリケーションビルド中のコードチェックには ``CONFIG_COMPILER_STATIC_ANALYZER`` を有効にして使用できます。

警告の抑制
^^^^^^^^^^

GNU 静的解析はまだ開発中であり、誤検知の警告が出ることがあります。IDF で不要な警告を抑制する例を以下に示します。

.. code-block:: c

    #include "esp_compiler.h"
    /* .... */
      ESP_COMPILER_DIAGNOSTIC_PUSH_IGNORE("-Wanalyzer-null-dereference")
      *((volatile int *) 0) = 0;
      ESP_COMPILER_DIAGNOSTIC_POP("-Wanalyzer-null-dereference")
    /* .... */


Clang 静的解析
--------------

`IDF Clang-Tidy（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-clang-tidy.html>`_ を参照してください。
