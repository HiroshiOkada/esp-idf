新しいプロジェクトの作成
************************

:link_to_translation:`en:[English]`

このページでは、ビルドシステム v2 を使う新しい ESP-IDF プロジェクトの作り方を示します。v2 プロジェクトの配置は v1 プロジェクトと同じで、違うのは最上位の ``CMakeLists.txt`` だけです。既存の v1 プロジェクトを v2 へ移す手順は :doc:`updating-project` を参照してください。

プロジェクトの構成
==================

プロジェクトは、最上位の ``CMakeLists.txt`` 、``main`` コンポーネント、および任意で追加コンポーネントを置く ``components`` ディレクトリを含むディレクトリです。最小の ``hello_world`` プロジェクトは次のようになります。

.. code-block:: text

    hello_world
    ├── CMakeLists.txt
    └── main
        ├── CMakeLists.txt
        └── hello_world_main.c

最上位の ``CMakeLists.txt`` はビルドシステムを設定し、アプリケーションを定義します。``main`` コンポーネントはアプリケーションのエントリポイントを持ち、自動的にビルドされてリンクされます。プロジェクト全体は :example:`get-started/hello_world <build_system/cmakev2/get-started/hello_world>` として用意されています。

この構成は ``idf.py create-project <name>`` でも生成できます。詳細は :doc:`/api-guides/tools/idf-py` を参照してください。生成されるプロジェクトの ``app_main`` は空で、``main`` コンポーネントに依存関係は宣言されていません。

プロジェクトの CMakeLists.txt
=============================

ほとんどのプロジェクトでは、次の最小の最上位 ``CMakeLists.txt`` で足ります。

.. code-block:: cmake

    cmake_minimum_required(VERSION 3.22)
    include($ENV{IDF_PATH}/tools/cmakev2/idf.cmake)
    project(hello_world C CXX ASM)
    idf_project_default()

これらのコマンドの順序は重要です。

#. ``cmake_minimum_required`` は、必要な CMake の最小バージョンを設定します。最初に置く必要があります。
#. ``include($ENV{IDF_PATH}/tools/cmakev2/idf.cmake)`` はビルドシステムを読み込みます。CMake の ``project()`` コマンドより前に済ませる必要がある、ビルドシステムの初期化とツールチェーンの設定を行います。この行が v2 を選びます。v1 プロジェクトは代わりに ``tools/cmake/project.cmake`` を読み込みます。
#. ``project(<name> C CXX ASM)`` は CMake のプロジェクト設定を実行します。プロジェクト関連の変数を設定し、列挙した言語のツールチェーンを初期化します。ESP-IDF のソースは C、C++、アセンブリを使うため、3 つすべてを列挙する必要があります。``ASM`` がないと、ビルドはエラーで止まります。``CXX`` がないと、CMake は C++ のソースファイルを無視し、ビルドはそのコードを何のメッセージもなくバイナリから外します。プロジェクト名は、アプリケーション名とバイナリイメージ名になります。
#. ``idf_project_default`` は、``main`` コンポーネントとその推移的な依存関係から既定のアプリケーションをビルドし、バイナリイメージを生成し、``flash`` や ``menuconfig`` などの通常のターゲットを追加します。

たとえば複数のバイナリを作るなど、何をビルドするかをより細かく制御するには、``idf_project_default`` の代わりに低レベルの関数を呼びます。:doc:`multiple-binaries` と :doc:`idf-as-library` を参照してください。ビルド全体の流れは :doc:`design` で説明します。

main コンポーネント
===================

アプリケーションのエントリポイントは ``main`` コンポーネントにあります。``idf_project_default`` は ``main`` とその依存関係からアプリケーションをビルドするため、``idf_project_default`` を使うプロジェクトには ``main`` コンポーネントがあります。ビルドシステム自体は ``main`` という名前のコンポーネントを要求しません。これは ``idf_project_default`` の慣習であり、低レベル API でビルドを進めるプロジェクトは、任意のコンポーネントからアプリケーションをビルドできます（:doc:`multiple-binaries` と :doc:`idf-as-library` を参照）。``hello_world`` では、``main`` がソースファイルを 1 つと、非公開の依存関係を登録します。

.. code-block:: cmake
    :caption: main/CMakeLists.txt

    idf_component_register(SRCS "hello_world_main.c"
                           PRIV_REQUIRES spi_flash
                           INCLUDE_DIRS "")

これがコンポーネントを宣言する推奨の方法で、v1 と v2 の両方で動きます。コンポーネントの書き方の詳細は :doc:`creating-component` を参照してください。

ビルドと書き込み
================

v2 プロジェクトは、v1 プロジェクトとまったく同じように ``idf.py`` でビルドします。

.. code-block:: bash

    idf.py set-target <target>
    idf.py build
    idf.py flash monitor

使える操作（``build`` 、``flash`` 、``monitor`` 、``menuconfig`` 、``size`` など）は v1 と同じで、:doc:`/api-guides/tools/idf-py` で説明しています。
