サードパーティライブラリの組み込み
**********************************

:link_to_translation:`en:[English]`

プロジェクトは、ESP-IDF のコンポーネントではないライブラリを 3 つの方法で使えます。コンパイル済みのスタティックライブラリを取り込む、ソースからライブラリをビルドしてコンポーネントとして包む、外部の CMake ライブラリを直接リンクする、のいずれかです。それぞれの方法を以下に示し、完全な例があります。

ビルド済みライブラリの取り込み
==============================

コンパイル済みのスタティックライブラリ（``.a`` ）とそのヘッダーがすでにある場合は、``add_prebuilt_library`` で取り込み、コンポーネントへリンクします。:example:`import_prebuilt の例 <build_system/cmakev2/features/import_prebuilt>` は ``libprebuilt.a`` を取り込みます。

.. code-block:: cmake
    :caption: main/CMakeLists.txt

    idf_component_register(SRCS "main.c"
                           INCLUDE_DIRS ".")

    # Import the prebuilt library and declare the components it depends on.
    add_prebuilt_library(prebuilt "libprebuilt.a"
                         PRIV_REQUIRES spi_flash app_update log)

    # main calls a function from the library, so link it.
    target_link_libraries(${COMPONENT_LIB} PRIVATE prebuilt)

``add_prebuilt_library`` は、``.a`` ファイルからインポート済みライブラリのターゲットを作ります。``REQUIRES`` と ``PRIV_REQUIRES`` は、ライブラリ自身が依存する ESP-IDF コンポーネントを宣言します。ライブラリを使うコードがそのヘッダーを見つけられるよう、``target_include_directories`` でライブラリのインクルードディレクトリを追加します。

ソースからライブラリをビルドしてコンポーネントにする
====================================================

サードパーティライブラリが独自の CMake ビルドを持つ場合は、CMake の ``ExternalProject_Add`` でビルドし、コンポーネントで包みます。包む側のコンポーネントが ``PRIV_REQUIRES cxx`` で ESP-IDF の C++ ランタイムへの依存を宣言できるため、C++ ライブラリではこの方法を推奨します。:example:`import_lib の例 <build_system/cmakev2/features/import_lib>` は ``tinyxml2`` をダウンロードしてビルドします。

.. code-block:: cmake
    :caption: components/tinyxml2/CMakeLists.txt

    idf_component_register()

    include(ExternalProject)
    externalproject_add(tinyxml2_proj
        URL https://github.com/leethomason/tinyxml2/archive/refs/tags/9.0.0.zip
        # Use the same toolchain as the project.
        CMAKE_ARGS -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
                   -DCMAKE_INSTALL_PREFIX=<INSTALL_DIR>
        INSTALL_DIR ${CMAKE_CURRENT_BINARY_DIR}/tinyxml2_install
        BUILD_BYPRODUCTS "${CMAKE_CURRENT_BINARY_DIR}/tinyxml2_install/lib/libtinyxml2.a")

    # Consume the built library: import it, add its headers, and link it.
    add_prebuilt_library(tinyxml2_lib "${CMAKE_CURRENT_BINARY_DIR}/tinyxml2_install/lib/libtinyxml2.a"
                         PRIV_REQUIRES cxx)
    target_include_directories(tinyxml2_lib INTERFACE "${CMAKE_CURRENT_BINARY_DIR}/tinyxml2_install/include")
    add_dependencies(tinyxml2_lib tinyxml2_proj)

    target_link_libraries(${COMPONENT_LIB} INTERFACE tinyxml2_lib)

``ExternalProject_Add`` は、プロジェクトと同じツールチェーンを使い、ビルド時にライブラリをダウンロード、設定、ビルド、インストールします。できた ``.a`` は、ビルド済みライブラリと同じように ``add_prebuilt_library`` で使います。コメント付きの完全な版は例を参照してください。

外部の CMake ライブラリを直接リンクする
=======================================

自己完結したライブラリ、典型的には純粋な C ライブラリなら、別のラッパーコンポーネントなしで直接取得してリンクできます。v2 のコンポーネントはネイティブの CMake コードなので、コンポーネントは CMake の ``FetchContent`` を使い、取得したターゲットをリンクできます。:example:`import_lib_direct の例 <build_system/cmakev2/features/import_lib_direct>` は ``lwjson`` を取得し、``main`` へリンクします。

.. code-block:: cmake
    :caption: main/CMakeLists.txt

    include(FetchContent)
    fetchcontent_declare(lwjson
        GIT_REPOSITORY https://github.com/MaJerle/lwjson.git
        GIT_TAG        v1.8.1)
    fetchcontent_makeavailable(lwjson)

    idf_component_register(SRCS "main.c"
                           INCLUDE_DIRS ".")

    target_link_libraries(${COMPONENT_LIB} PUBLIC lwjson)

``FetchContent`` はライブラリの CMake ターゲットを使えるようにし、それを ``target_link_libraries`` でコンポーネントへリンクします。ライブラリが特別なランタイム要件のない素の CMake プロジェクトなら、これが最も単純な方法です。
