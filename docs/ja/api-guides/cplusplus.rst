C++ サポート
============

:link_to_translation:`en:[English]`

.. highlight:: cpp

ESP-IDF は主に C で書かれており、C API を提供します。ただし ESP-IDF は C++ でのアプリケーション開発をサポートします。本ドキュメントでは C++ 開発に関連する各種トピックを扱います。

次の C++ 機能がサポートされています。

- :ref:`cplusplus_exceptions`
- :ref:`cplusplus_multithreading`
- :ref:`cplusplus_rtti`
- :ref:`cplusplus_static_destructors`
- :doc:`スレッドローカルストレージ <thread-local-storage>` （``thread_local`` キーワード）
- :ref:`cplusplus_filesystem`
- :ref:`cplusplus_limitations` を除く GCC が実装するすべての C++ 機能。GCC が実装する機能の詳細は `GCC ドキュメント <https://gcc.gnu.org/projects/cxx-status.html>`_ を参照してください。


``esp-idf-cxx`` コンポーネント
------------------------------

`esp-idf-cxx <https://github.com/espressif/esp-idf-cxx>`_ コンポーネントは、ESP-IDF の一部機能向けに上位レベルの C++ API を提供します。このコンポーネントは `ESP Component Registry <https://components.espressif.com/components/espressif/esp-idf-cxx>`_ から利用できます。


C++ 言語標準
------------

既定では、ESP-IDF はチップターゲット向けに GNU 拡張付き C++26 言語標準（``-std=gnu++26``）で C++ コードをコンパイルします。Linux ターゲットでは、ホストコンパイラがサポートする最も高い C++ 標準を ESP-IDF が選択します。最新の C++ 標準を使うには、それをサポートするバージョンへ Linux ツールチェーンを更新してください。

特定のコンポーネントのソースを別の言語標準でコンパイルするには、コンポーネントの ``CMakeLists.txt`` でコンパイラフラグを設定します。

.. code-block:: cmake

    idf_component_register( ... )
    target_compile_options(${COMPONENT_LIB} PRIVATE -std=gnu++11)

公開ヘッダーファイルも同じ言語標準でコンパイルする必要がある場合は、``PRIVATE`` の代わりに ``PUBLIC`` を使います。


.. _cplusplus_multithreading:

マルチスレッド
--------------

C++ のスレッド、ミューテックス、条件変数がサポートされています。C++ スレッドは pthread の上に構築され、pthread はさらに FreeRTOS タスクをラップします。

C++ でスレッドを作成する例は :example:`cxx/pthread` を参照してください。この例では、ESP-pthread コンポーネントを使って C++ スレッドのスタックサイズ、優先度、名前、コアアフィニティを変更する方法を示します。

.. note::

    `std::jthread <https://en.cppreference.com/w/cpp/thread/jthread>`_ のデストラクタを安全に呼び出せるのは、:ref:`posix_thread_api` または `C++ スレッドライブラリ API <https://en.cppreference.com/w/cpp/thread>`_ で作成されたタスクからだけです。


.. _cplusplus_exceptions:

例外処理
--------

ESP-IDF における C++ 例外のサポートは既定で無効ですが、``CONFIG_COMPILER_CXX_EXCEPTIONS`` オプションで有効にできます。

例外がスローされ ``catch`` ブロックがない場合、プログラムは ``abort`` 関数で終了し、バックトレースが出力されます。バックトレースの詳細は :doc:`致命的なエラー <fatal-errors>` を参照してください。

C++ 例外は **例外的な状況だけ** に使うべきです。つまり予期せず、まれに起きる事象（例: 100 回に 1 回未満の頻度）向けです。**制御フローには使わないでください** （下記のリソース使用の節も参照）。C++ 例外の使い方の詳細は `ISO C++ FAQ <https://isocpp.org/wiki/faq/exceptions>`_ と `CPP Core Guidelines <https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#S-errors>`_ を参照してください。

C++ 例外処理の例は :example:`cxx/exceptions` を参照してください。この例では、{IDF_TARGET_NAME} で C++ 例外を有効化して使う方法を示し、引数が 0 の場合にコンストラクタから例外をスローするクラスを示します。

C++ 例外処理とリソース使用
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

例外処理を有効にすると、通常アプリケーションバイナリサイズが数 KB 増えます。

さらに、例外用緊急メモリプール用に RAM を確保する必要がある場合があります。このプールのメモリは、ヒープから例外オブジェクトを割り当てられない場合に使われます。

緊急プールのメモリ量は ``CONFIG_COMPILER_CXX_EXCEPTIONS_EMG_POOL_SIZE`` 変数で設定できます。

C++ 例外が実際にスローされた場合のみ、追加のスタックメモリ（およそ 200 バイト）も使われます。例外処理を開始するためスタック先頭からいくつかの関数を呼ぶ必要があるためです。

C++ 例外を使うコードの実行時間は、実行時に実際に起きることに依存します。

- 例外がスローされなければ、エラーコード確認が不要なため、やや高速になる傾向があります。
- 例外がスローされると、例外を処理するコードの実行時間はエラーコードを返すコードより桁違いに遅くなります。

例外がスローされると、スタックを巻き戻すコードの実行時間もエラーコードを返すコードより桁違いに遅くなります。実行時間の増加の影響は、アプリケーションの要件とエラー処理の実装（ユーザー入力やクラウドへのメッセージなど）に依存します。したがって、例外をスローするコードはリアルタイム性が重要なコードパスでは使わないでください。


.. _cplusplus_rtti:

ランタイム型情報（RTTI）
------------------------

ESP-IDF における RTTI サポートは既定で無効ですが、``CONFIG_COMPILER_CXX_RTTI`` オプションで有効にできます。

このオプションを有効にすると、すべての C++ ファイルが RTTI サポート付きでコンパイルされ、``dynamic_cast`` 変換と ``typeid`` 演算子が使えます。通常、バイナリサイズは数十 kB 増えます。

ESP-IDF で RTTI を使う例は :example:`cxx/rtti` を参照してください。この例では RTTI を有効にし、コンパイル時 RTTI サポートを示し、オブジェクトと関数のデマングルされた型名の出力方法、および共通基底クラスから派生した 2 クラスのオブジェクトに対する dynamic_cast の挙動を示します。

.. _cplusplus_static_destructors:

静的オブジェクトのデストラクタ
------------------------------

GCC でビルドすると、ESP-IDF は C++ コードを ``-fuse-cxa-atexit`` 付きでコンパイルします。そのため既定では、非自明なデストラクタを持つ静的記憶域期間のオブジェクト（関数ローカルの ``static`` オブジェクトを含む）は、構築時にデストラクタを ``__cxa_atexit()`` へ登録します。newlib では、``exit()`` はこれらのデストラクタを実行してからアボートします。既定の C ライブラリである picolibc では、``exit()`` はそれらを実行せずにアボートします。:cpp:func:`esp_restart` は、それらを実行しません。

``exit()`` によるこれらのデストラクタ実行に依存しないアプリケーションは、``CONFIG_COMPILER_CXX_STATIC_DESTRUCTORS`` を無効にして、登録されないようにできます。これにより、C ライブラリと、ほかに ``atexit()`` を呼ぶものがあるかどうかに応じて、静的 RAM を節約できます。

- picolibc では、ほかに ``atexit()`` や ``on_exit()`` を呼ぶものがなければおよそ 380 バイト（libc の終了ハンドラ表）。そうでなければ節約なし。
- newlib では、ほかに ``atexit()`` を呼ぶものがなければおよそ 420 バイト。そうでなければおよそ 260 バイト。

これには libstdc++ 自身からの呼び出しも含まれます。たとえば、``thread_local`` オブジェクトがデストラクタを持つときや、``iostream`` を使うときです。

このオプションを無効にしても、``thread_local`` オブジェクトのデストラクタは、そのスレッドが終了するときに実行されます。

このオプションは GCC ツールチェーンでのみ使えます。Clang のビルドは ``-fno-use-cxa-atexit`` を使います。

.. _cplusplus_filesystem:

ファイルシステムライブラリ
--------------------------

C++ ファイルシステムライブラリ（``#include <filesystem>``）の機能は ESP-IDF でサポートされていますが、次の例外があります。

- シンボリックリンクとハードリンクは ESP-IDF でサポートされないため、関連関数は実装されていません。
- ``std::filesystem::space`` は実装されていません。
- ``std::filesystem::resize_file`` は実装されていません。
- ``std::filesystem::current_path`` は常に ``/`` を返します。カレントパスの設定はサポートされません。
- ``std::filesystem::permissions`` はファイルパーミッションの設定をサポートしません。

ファイルシステムの選択もファイルシステムライブラリの挙動に影響します。たとえば SPIFFS はディレクトリのサポートが限定的なため、ディレクトリをサポートするファイルシステム上では異なる挙動になることがあります。

C++ での開発
------------

以下では ESP-IDF アプリケーションを C++ で開発する際のヒントを示します。


C と C++ コードの組み合わせ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

C と C++ の両方でアプリケーションを開発する場合、`言語リンケージ <https://en.cppreference.com/w/cpp/language/language_linkage>`_ の概念を理解することが重要です。

C++ 関数を C コードから呼び出すには、**宣言** と **定義** の両方で C リンケージ（``extern "C"``）にする必要があります。

.. code-block:: cpp

    // declaration in the .h file:
    #ifdef __cplusplus
    extern "C" {
    #endif

    void my_cpp_func(void);

    #ifdef __cplusplus
    }
    #endif

    // definition in a .cpp file:
    extern "C" void my_cpp_func(void) {
        // ...
    }


C 関数を C++ から呼び出すには、C リンケージで **宣言** する必要があります。

.. code-block:: c

    // declaration in .h file:
    #ifdef __cplusplus
    extern "C" {
    #endif

    void my_c_func(void);

    #ifdef __cplusplus
    }
    #endif

    // definition in a .c file:
    void my_c_func(void) {
        // ...
    }


C++ で ``app_main`` を定義する
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ESP-IDF はアプリケーションのエントリポイント ``app_main`` が C リンケージで定義されることを期待します。``.cpp`` ソースファイルで ``app_main`` を定義する場合、``extern "C"`` を指定する必要があります。

.. code-block:: cpp

    extern "C" void app_main()
    {
    }


.. _cplusplus_designated_initializers:

指定初期化子
^^^^^^^^^^^^

多くの ESP-IDF コンポーネントは、初期化関数の引数として `設定構造体（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/api-conventions.html#api-reference-config-structures>`_ を使います。C で書かれた ESP-IDF の例は、読みやすく保守しやすい方法でこれらの構造体を埋めるために `指定初期化子 <https://en.cppreference.com/w/c/language/struct_initialization>`_ を日常的に使います。

C と C++ では指定初期化子の規則が異なります。たとえば ESP-IDF の既定である C++26 は、順序外の指定初期化、ネストした指定初期化、指定初期化子と通常の初期化子の混在、配列の指定初期化をサポートしません。したがって ESP-IDF の C の例を C++ に移植する際、構造体初期化子の変更が必要になることがあります。詳細は `C++ の集約初期化リファレンス <https://en.cppreference.com/w/cpp/language/aggregate_initialization>`_ を参照してください。


``iostream``
^^^^^^^^^^^^

``iostream`` 機能は ESP-IDF でサポートされていますが、いくつか注意点があります。

1. 通常、ESP-IDF のビルドプロセスは未使用コードを除去します。ただし iostream の場合、いずれかのソースファイルで ``<iostream>`` ヘッダーをインクルードするだけで、バイナリサイズが約 200 kB 増えることがあります。
2. 既定では ESP-IDF は標準入力ストリーム（``stdin``）に簡易な非ブロッキング実装を使います。``std::cin`` の通常の挙動を得るには、UART ドライバーを初期化し、ブロッキングモードを有効にする必要があります。:example_file:`common_components/protocol_examples_common/stdin_out.c` を参照してください。


.. _cplusplus_limitations:

制限事項
--------

- リンカスクリプトジェネレーターは、C++ リンケージの関数の関数レベル配置をサポートしません。
- Vtable はフラッシュに配置され、フラッシュキャッシュ無効時はアクセスできません。したがって `IRAM セーフな割り込みハンドラー（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/spi_flash_concurrency.html#iram-safe-interrupt-handlers>`_ では仮想関数呼び出しを避けるべきです。Vtable の配置はリンカスクリプトジェネレーターでは調整できません。


避けるべきこと
--------------

C++ では ``setjmp``/``longjmp`` を使わないでください。``longjmp`` はデストラクタを呼ばずにスタックを無条件に遡るため、未定義動作やメモリリークを招きやすくなります。代わりに C++ 例外を使ってください。例外はデストラクタが正しく呼ばれることを保証します。C++ 例外が使えない場合は、単純な戻りコードなどの代替手段を使います（``setjmp``/``longjmp`` 自体は除く）。
