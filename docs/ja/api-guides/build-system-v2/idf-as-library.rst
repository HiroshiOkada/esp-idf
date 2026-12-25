ESP-IDF をライブラリとして使う
******************************

:link_to_translation:`en:[English]`

通常のプロジェクトでは、``idf_project_default`` がすべてを設定し、``main`` コンポーネントからアプリケーションをビルドします。標準の CMake プロジェクトは、代わりに低レベル API で ESP-IDF のビルド自体を進められます。ビルドシステムを初期化し、必要な ESP-IDF コンポーネントを ``idf_build_library`` で 1 つのライブラリにまとめ、そのライブラリを自分の実行ファイルへリンクします。これは、既存の CMake プロジェクトへ ESP-IDF を組み込む場合や、同じソースからホスト用とターゲット用のバイナリをビルドする場合に役立ちます。:example:`idf_as_lib の例 <build_system/cmakev2/features/idf_as_lib>` が、このパターン全体を示します。

ビルドを進める
==============

プロジェクトの ``CMakeLists.txt`` は ``idf.cmake`` を読み込み、``project()`` を実行し、自分の実行ファイルを作ります。そのあと、低レベル API で ESP-IDF をそこへ接続します。

.. code-block:: cmake
    :caption: CMakeLists.txt

    cmake_minimum_required(VERSION 3.22)
    include($ENV{IDF_PATH}/tools/cmakev2/idf.cmake)
    project(my_app C CXX ASM)

    add_executable(my_app.elf main.c)

    # Initialize the build system and bundle the needed components.
    idf_project_init()
    idf_build_library(idf_components COMPONENTS spi_flash esp_system)

    # Apply the include paths, definitions, and options that ESP-IDF
    # normally adds, then link the bundled library.
    idf_build_get_property(include_directories INCLUDE_DIRECTORIES GENERATOR_EXPRESSION)
    target_include_directories(my_app.elf PRIVATE "${include_directories}")
    idf_build_get_property(compile_definitions COMPILE_DEFINITIONS GENERATOR_EXPRESSION)
    target_compile_definitions(my_app.elf PRIVATE "${compile_definitions}")
    idf_build_get_compile_options(compile_options)
    target_compile_options(my_app.elf PRIVATE "${compile_options}")

    target_link_libraries(my_app.elf PRIVATE idf_components)

主な関数は次のとおりです。

``idf_project_init``
    ``project()`` のあとでビルドシステムを初期化します。コンポーネントを探索し、設定を生成し、コンパイルとリンクのオプションを用意します。以下の関数より前に呼ぶ必要があります。

``idf_build_library``
    列挙したコンポーネントとその推移的な依存関係を、ここでは ``idf_components`` という名前の 1 つのインターフェースライブラリにまとめます。このライブラリを実行ファイルへリンクすると、コンポーネントのコード、インクルードパス、リンカオプションが入ります。

``idf_build_get_property`` と ``idf_build_get_compile_options``
    ESP-IDF が自分のコンポーネントへ適用する、グローバルなインクルードディレクトリ、コンパイル定義、コンパイルオプションを読みます。同じ設定を、プロジェクト自身の実行ファイルへ適用できます。

バイナリとフラッシュターゲットの生成
====================================

書き込み可能なイメージと通常のターゲットを作るには、リンクのあとでそれらを明示的に追加します。

.. code-block:: cmake

    idf_build_binary(my_app.elf
                     OUTPUT_FILE "${CMAKE_BINARY_DIR}/my_app.bin"
                     TARGET my_app_binary)
    idf_flash_binary(my_app_binary TARGET app-flash NAME "app" FLASH)
    idf_check_binary_size(my_app_binary)
    idf_build_generate_metadata(BINARY my_app_binary)
    idf_build_generate_flasher_args()
    add_custom_target(app ALL DEPENDS my_app_binary)

``idf_build_binary`` は ELF からバイナリイメージを生成し、``idf_flash_binary`` はフラッシュターゲットを追加し、``idf_build_generate_metadata`` はツール向けに ``project_description.json`` を書き出します。これらは ``idf_project_default`` が自動で行う手順です。

ホストとターゲット向けのビルド
==============================

ESP-IDF の部分が明示されているため、同じプロジェクトで素のホスト用実行ファイルもビルドできます。``idf.py`` は ``ESP_PLATFORM`` 変数を設定するので、ESP-IDF 固有のコードをそれで囲めます。

.. code-block:: cmake

    if(ESP_PLATFORM)
        include($ENV{IDF_PATH}/tools/cmakev2/idf.cmake)
    endif()

    project(my_app C CXX ASM)
    add_executable(my_app.elf main.c)

    if(ESP_PLATFORM)
        # idf_project_init(), idf_build_library(), and the rest go here.
    endif()

``ESP_PLATFORM`` がなければ、同じ ``CMakeLists.txt`` は ESP-IDF に依存しない通常のホスト用実行ファイルをビルドします。ソース内の ESP-IDF API 呼び出しも、``#ifdef ESP_PLATFORM`` で囲んでください。:example:`idf_as_lib の例 <build_system/cmakev2/features/idf_as_lib>` は、1 つの ``main.c`` から両方の方法でビルドします。

.. note::

    この方法でライブラリを 1 つだけビルドするプロジェクトは、既定で IMMEDIATE の任意依存モードを使います。``idf_project_default`` と同じ、最小で v1 に近いコンポーネント集合にするには、``idf_project_init`` のあとでモードを DEFERRED に設定します。:ref:`cmakev2-optional-requires` を参照してください。

別のビルドシステムから ESP-IDF を使う
=====================================

別のビルドシステム、または ESP-IDF を読み込まない CMake プロジェクトは、エクスポートを通じて ESP-IDF のライブラリを使えます。``idf_export_library`` は、``idf_build_library`` で作ったライブラリのコンパイルフラグとリンク行を GCC のレスポンスファイルとして書き出し、pkg-config ファイル、CMake パッケージ、Meson の machine ファイルも書き出します。``STANDALONE`` を付けると、ヘッダーファイル、アーカイブ、リンカスクリプトもコピーするので、エクスポートを移動して ESP-IDF なしで使えます。:example:`idf_export の例 <build_system/cmakev2/features/idf_export>` は、:example:`app <build_system/cmakev2/features/idf_export/app>` のアプリケーションを GNU Make、CMake、Meson でビルドします。
