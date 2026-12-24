コンポーネント依存関係の設定
****************************

:link_to_translation:`en:[English]`

コンポーネントは、自分が使うほかのコンポーネントを宣言します。v2 では、その宣言をプロジェクトの設定に依存させられます。依存関係を Kconfig オプションで表し、プロジェクトに組み込むコンポーネントの集合を設定に合わせることが、v2 の主な新しい機能です。このページでは、依存関係の宣言方法と、特に設定に応じて条件付きにする方法を扱います。

.. important::

    設定に応じた依存関係は v2 だけの機能です。依存関係を ``CONFIG_*`` オプションで条件付きにするコンポーネントは、v1 では期待どおりに動きません。そのようなコンポーネントを v1 と v2 の両方で動かし続ける方法は、:doc:`managing-compatibility` を参照してください。

依存関係の宣言方法
==================

コンポーネントは、別のコンポーネントをビルドへ取り込み、リンクします。``idf_component_register`` では、これが ``REQUIRES`` と ``PRIV_REQUIRES`` 引数です（:ref:`cmakev2-component-compatible` を参照）。ネイティブ CMake コンポーネントは、``idf_component_include`` を呼び、依存先の ``idf::<name>`` インターフェースターゲットをリンクすることで、明示的に行います（:ref:`cmakev2-component-native` を参照）。

.. code-block:: cmake

    idf_component_include(log)
    target_link_libraries(${COMPONENT_TARGET} PRIVATE idf::log)

``idf_component_register`` では、:ref:`共通コンポーネント <cmakev2-term-common-components>` （``freertos`` 、``log`` など）が v1 と同様に自動で追加されます。ネイティブ CMake コンポーネントは何も自動では受け取らないため、共通コンポーネントも含め、使うコンポーネントをすべて ``idf_component_include`` で取り込む必要があります。

設定に基づく依存関係
====================

依存関係は、次の 2 つのいずれかで宣言します（`依存関係の宣言方法`_ を参照）。``idf_component_register`` の ``REQUIRES`` または ``PRIV_REQUIRES`` 引数か、ネイティブ CMake コンポーネントでの ``idf_component_include`` です。コンポーネントの評価中に、探索済みのすべてのコンポーネントの設定が使えるため、どちらの形も ``CONFIG_*`` オプションで条件付きにできます。

依存関係を左右するオプションは、Kconfig ファイルで宣言します（:doc:`/api-guides/kconfig/index` を参照）。

.. code-block:: kconfig
    :caption: main/Kconfig.projbuild

    config EXAMPLE_ENABLE_LOGGING
        bool "Enable Logging Utility Component"
        default y

``idf_component_register`` を使う場合
-------------------------------------

``idf_component_register`` を使うコンポーネントは、``PRIV_REQUIRES`` のリスト（公開の依存関係なら ``REQUIRES`` ）を条件付きで組み立て、呼び出しへ渡します。v1 から来たコンポーネントでは、通常これが最も自然な形です。

.. code-block:: cmake

    set(reqs)
    if(CONFIG_EXAMPLE_ENABLE_LOGGING)
        list(APPEND reqs logging_util)
    endif()

    idf_component_register(SRCS main.c PRIV_REQUIRES ${reqs})

例の ``set(reqs)`` のように、使う前にすべての変数を初期化してください。:ref:`cmakev2-component-scope` を参照してください。

``idf_component_include`` を使う場合
------------------------------------

ネイティブ CMake コンポーネントは、同じ条件を ``idf_component_include`` の呼び出しと ``target_link_libraries`` の周りに書きます。:example:`conditional_component の例 <build_system/cmakev2/features/conditional_component>` はこの書き方です。その ``main`` コンポーネントは、対応するオプションが有効なときだけ ``logging_util`` と ``math_util`` コンポーネントに依存します。

.. code-block:: cmake
    :caption: main/CMakeLists.txt

    add_library(${COMPONENT_TARGET} STATIC main.c)

    if(CONFIG_EXAMPLE_ENABLE_LOGGING)
        idf_component_include(logging_util)
        target_link_libraries(${COMPONENT_TARGET} PRIVATE idf::logging_util)
    endif()

どちらの形でも、コンポーネントのソースコードは同じオプションを使い、依存するコードを条件付きでコンパイルします。

.. code-block:: c

    #ifdef CONFIG_EXAMPLE_ENABLE_LOGGING
    #include "logging_util.h"
    #endif

.. important::

    依存関係は、使う前に ``idf_component_include`` で取り込む必要があります。v2 では探索済みのすべてのコンポーネントの設定が見えるため、``CONFIG_*`` オプションが設定されていても、それを定義するコンポーネントがビルドに含まれるとは限りません。設定オプションが設定されているというだけで、コンポーネントが使えるとみなさないでください。明示的に取り込んでください。v1 からのこの可視性の変化は、:ref:`cmakev2-config-visibility` で詳しく説明します。

任意の依存関係
==============

コンポーネントは、``idf_component_optional_requires`` で任意の依存関係を宣言できます。これは、相手のコンポーネントがすでにビルドに含まれている場合にだけリンクします。この関数は主に v1 との後方互換のためにあり、v2 では一般に避けるべきです。上で説明したように、依存関係を設定オプションで条件付きにする方法を優先してください。使う場合、v2 はプロジェクトのビルド方法に応じて、IMMEDIATE または DEFERRED のいずれかのモードで依存関係を解決します。モードとその制約は :ref:`cmakev2-optional-requires` で説明します。
