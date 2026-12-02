C サポート
==========

:link_to_translation:`en:[English]`

ESP-IDF は主に C で書かれており、C API を提供します。ESP-IDF は次のいずれかの C 標準ライブラリ実装を使えます。

- `Picolibc <https://keithp.com/picolibc/>`_ （既定）
- `Newlib <https://sourceware.org/newlib/>`_ （``CONFIG_LIBC_NEWLIB`` Kconfig オプションで有効化）

Picolibc のバージョンは :component_file:`esp_libc/sbom_picolibc.yml` に、Newlib のバージョンは :component_file:`esp_libc/sbom_newlibc.yml` に記載されています。

一般に、コンパイラ（現在は GCC）がサポートする C の機能は、下記 :ref:`unsupported_c_features` に別途記載がない限り、ESP-IDF で使えます。

.. _c_version:

C バージョン
------------

**GNU 拡張付き ISO C23** （``--std=gnu23``）が、ESP-IDF の現在の既定 C バージョンです。

特定のコンポーネントのソースコードを別の言語標準でコンパイルするには、コンポーネントの ``CMakeLists.txt`` でコンパイラフラグを設定します。

.. code-block:: cmake

    idf_component_register( ... )
    target_compile_options(${COMPONENT_LIB} PRIVATE -std=gnu11)

コンポーネントの公開ヘッダーファイルも同じ言語標準でコンパイルする必要がある場合は、フラグ ``PRIVATE`` を ``PUBLIC`` に置き換えます。

.. _unsupported_c_features:

サポート外の C 機能
-------------------

次の機能は ESP-IDF ではサポートされていません。

ネストした関数ポインタ
^^^^^^^^^^^^^^^^^^^^^^

**GNU 拡張付き ISO C23** は `ネストした関数 <https://gcc.gnu.org/onlinedocs/gcc/Nested-Functions.html>`_ をサポートします。ただし、ESP-IDF はネストした関数をポインタとして参照することをサポートしません。ネストした関数へのポインタを参照すると、GCC は `トランポリン <https://gcc.gnu.org/onlinedocs/gccint/Trampolines.html>`_ （実行可能な小さなコード片）をスタック上に生成するためです。ESP-IDF はスタックからのコード実行を許可しないため、ネストした関数へのポインタは使えません。
