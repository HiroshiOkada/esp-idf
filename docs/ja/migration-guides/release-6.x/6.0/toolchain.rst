ツールチェーン
================

:link_to_translation:`en:[English]`

GCC バージョン
----------------

以前の GCC バージョン 14.2.0 は、すべてのチップターゲットで 15.1.0 にアップグレードされました。ESP-IDF v6.0 へアップグレードするには、コードを GCC 15.1.0 へ移植する必要があります。公式ガイド `GCC 15 への移植 <https://gcc.gnu.org/gcc-15/porting_to.html>`_ を参照してください。

警告
------

GCC 15.1.0 へのアップグレードにより、新しい警告が追加され、既存の警告も強化されました。GCC の警告の詳細は `GCC の警告オプション <https://gcc.gnu.org/onlinedocs/gcc-15.1.0/gcc/Warning-Options.html>`_ を参照してください。コードを入念に確認し、可能であれば警告を修正することを推奨します。ただし、警告の種類やコードの複雑さによっては誤検出となり、容易には修正できないものもあります。その場合は、いくつかの方法で警告を抑制できます。この節では、遭遇しやすい一般的な警告と、その対処方法を説明します。

新しい警告をすべて抑制するには、設定オプション ``CONFIG_COMPILER_DISABLE_GCC15_WARNINGS`` を有効にしてください。

``-Wno-unterminated-string-initialization``
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

文字列リテラルで文字配列を初期化するとき、終端されていない文字シーケンスになると警告します。初期化される宣言に ``nonstring`` 属性がある場合を除きます。

.. code-block:: c

    #include "esp_attr.h"

    char arr[3] = "foo"; /* Warning.  */
    NONSTRING_ATTR char arr2[3] = "bar"; /* No warning.  */

``-Wno-header-guard``
^^^^^^^^^^^^^^^^^^^^^^^

ヘッダーファイルのインクルードガードに誤りがあると警告します。#ifndef と #define が異なる名前を使っているときに、この警告が出ます。

.. code-block:: c

    #ifndef WHEADER_GUARD_2
    #define WHEADERGUARD2 /* Warning. Must be changed to WHEADER_GUARD_2.  */
    /* ... */
    #endif

``-Wno-self-move`` （C++ のみ）
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

`std::move` で値を自分自身へムーブすると警告します。このような `std::move` は、通常は効果がありません。

.. code-block:: cpp

    struct T {
      /* ... */
    };
    void fn()
    {
      T t;
      /* ... */
      t = std::move (t); /* Warning. The line can be removed.  */
    }

``-Wno-template-body`` （C++ のみ）
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

テンプレートを解析するときにはエラーを診断せず、テンプレートをインスタンス化したときにだけエラーを出します。

.. code-block:: cpp

    template<class T>
    void f() {
      const int n = 42;
      ++n; /* read-only variable 'n' */
    }

``-Wno-dangling-reference`` （C++ のみ）
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

寿命が終了した一時オブジェクトに参照が束縛されると警告します。

.. code-block:: cpp

    int n = 1;
    const int& r = std::max(n - 1, n + 1); /* r is dangling.  */

``-Wno-defaulted-function-deleted`` （C++ のみ）
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

明示的に ``default`` 指定された関数が、コンパイラによって削除されると警告します。宣言された関数の型が、暗黙に宣言される関数の型と一致しないときに起こります。

.. code-block:: cpp

    template<typename>
    struct C {
       C();
       C(const C&&) = default; /* Implicitly deleted.  */
    };

``sys/dirent.h`` は関数プロトタイプを含まなくなりました
---------------------------------------------------------

問題
^^^^^^

以前のツールチェーンでは問題なくコンパイルできていたコードで、コンパイルエラーが発生することがあります。例えば、次のとおりです。

.. code-block:: c

    #include <sys/dirent.h>
    /* .... */
    DIR* dir = opendir("test_dir");
    /* .... */
    /**
     * Compile error:
     * test.c: In function 'test_opendir':
     * test.c:100:16: error: implicit declaration of function 'opendir' [-Werror=implicit-function-declaration]
     *   100 |     DIR* dir = opendir(path);
     *       |                ^~~~~~~
     */

解決方法
^^^^^^^^^^

この問題を解決するには、正しいヘッダーをインクルードする必要があります。次のようにコードを書き換えてください。

.. code-block:: c

    #include <dirent.h>
    /* .... */
    DIR* dir = opendir("test_dir");

Picolibc
----------

``CONFIG_LIBC_PICOLIBC`` を有効にしてビルドする場合は、次の対応が必要です。

``sys/signal.h`` ヘッダーの削除
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Picolibc ではヘッダー ``<sys/signal.h>`` を利用できなくなりました。libc 実装のあいだで互換性を保ち、移植性を高めるため、標準 C ヘッダー ``<signal.h>`` に置き換えてください。

.. code-block:: c

    #include <sys/signal.h> /* fatal error: sys/signal.h: No such file or directory */
    #include <signal.h>     /* Ok: standard and portable */

.. only:: CONFIG_ESP_ROM_HAS_SUBOPTIMAL_NEWLIB_ON_MISALIGNED_MEMORY

    RISC-V チップと LibC 関数における非整列メモリアクセス
    -------------------------------------------------------

    Espressif の RISC-V チップは、非整列メモリアクセスを実行でき、整列アクセスと比べた性能の低下はわずかです。

    以前は、ワード境界に揃っていないポインタが渡された場合、メモリを操作する LibC 関数（コピーや比較の関数など）は 1 バイトずつの操作で実装されていました。現在は、これらの関数は可能な限りワード（4 バイト）のロード/ストア操作を使うため、性能が大きく向上します。最適化されたこれらの実装は ``CONFIG_LIBC_OPTIMIZED_MISALIGNED_ACCESS`` によって既定で有効になり、アプリケーションのメモリ予算（IRAM）が約 800〜1000 バイト減ります。

    次の表は、ESP32-C3 チップで 4096 バイトのバッファを使ったベンチマーク結果です。

    .. list-table:: ベンチマーク結果
       :header-rows: 1
       :widths: 20 20 20 20

       * - 関数
         - 変更前（CPU サイクル）
         - 最適化後（CPU サイクル）
         - 改善率（%）
       * - memcpy
         - 32873
         - 4200
         - 87.2
       * - memcmp
         - 57436
         - 14722
         - 74.4
       * - memmove
         - 49336
         - 9237
         - 81.3
       * - strcpy
         - 28678
         - 16659
         - 41.9
       * - strcmp
         - 36867
         - 11146
         - 69.8

    .. note::

        上記の結果は、非整列のメモリ操作に当てはまります。整列したメモリ操作の性能は変わりません。

    性能が向上した関数
    ^^^^^^^^^^^^^^^^^^^^

    - ``memcpy``
    - ``memcmp``
    - ``memmove``
    - ``strcpy``
    - ``strncpy``
    - ``strcmp``
    - ``strncmp``
