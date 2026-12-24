新しいコンポーネントの作成
**************************

:link_to_translation:`en:[English]`

コンポーネントは、ビルドシステムがライブラリへコンパイルし、それを使うアプリケーションへリンクする、再利用可能な単位です。書き方は 2 つあります。

- **後方互換**。``idf_component_register`` 関数を使います。これが推奨の方法で、ほとんどのコンポーネントが使います。この方法で書いたコンポーネントは、v1 も対応する機能の範囲に収まっている限り、v1 と v2 の両方でビルドできます。設定に応じた依存関係のような v2 だけの動作に頼ると、v1 で壊れることがあります。:doc:`managing-compatibility` を参照してください。
- **ネイティブ CMake**。素の CMake スタティックライブラリとして書きます。ネイティブの CMake をすべて使えますが、そのままではコンポーネントは v2 でしかビルドできません。v1 でも動くようにできます。:doc:`managing-compatibility` を参照してください。

``idf_component_register`` を優先してください。``idf_component_register`` が公開していない CMake 機能が必要なときだけ、ネイティブ CMake コンポーネントを選びます。

コンポーネントの配置
====================

コンポーネントは、``CMakeLists.txt`` ファイル、ソースファイル、公開ヘッダーファイルのディレクトリを含むディレクトリです。たとえば次のようになります。

.. code-block:: text

    my_component
    ├── CMakeLists.txt
    ├── my_component.c
    └── include
        └── my_component.h

コンポーネントの名前は、そのディレクトリの名前です。ビルドシステムは、プロジェクトの ``components`` ディレクトリ、``EXTRA_COMPONENT_DIRS`` に列挙されたディレクトリ、および ESP-IDF に同梱されたコンポーネントからコンポーネントを見つけます。コンポーネントの探索方法は :doc:`design` で説明します。配置はどちらの種類のコンポーネントでも同じで、違うのは ``CMakeLists.txt`` の内容だけです。以下の節で説明します。

.. _cmakev2-component-compatible:

後方互換コンポーネント
======================

``idf_component_register`` 関数は、コンポーネントのソース、インクルードディレクトリ、依存関係を宣言します。コンポーネントを書く推奨の方法で、v1 と v2 で同じように動くため、この方法で書いたコンポーネントはどちらのビルドシステムでもビルドできます。実行できる完全な例は、hello_world プロジェクトの ``main`` コンポーネントを参照してください。:example_file:`main/CMakeLists.txt <build_system/cmakev2/get-started/hello_world/main/CMakeLists.txt>` 。

コンポーネントの登録
--------------------

コンポーネントの ``CMakeLists.txt`` は、``idf_component_register`` を呼んで、ソースファイル、インクルードディレクトリ、依存関係を宣言します。

.. code-block:: cmake
    :caption: my_component/CMakeLists.txt

    idf_component_register(SRCS "my_component.c"
                           INCLUDE_DIRS "include"
                           REQUIRES mbedtls)

よく使う引数は次のとおりです。

``SRCS``
    コンポーネントのソースファイルです。コンポーネントのライブラリへコンパイルされます。

``INCLUDE_DIRS``
    公開インクルードディレクトリです。このコンポーネントと、それに依存するすべてのコンポーネントのインクルードパスへ追加されます。

``PRIV_INCLUDE_DIRS``
    非公開インクルードディレクトリです。このコンポーネント自身のインクルードパスにだけ追加されます。

``REQUIRES``
    公開のコンポーネント依存関係です。そのヘッダーとライブラリはこのコンポーネントから使え、このコンポーネントに依存するコンポーネントへも伝わります。

``PRIV_REQUIRES``
    非公開のコンポーネント依存関係です。このコンポーネントだけが使え、依存する側へは伝わりません。

自分のソースファイルを持たないコンポーネント、たとえば設定だけのコンポーネントやヘッダーだけのコンポーネントは、``INCLUDE_DIRS`` だけ、または引数なしで ``idf_component_register`` を呼べます。

``idf_component_register`` はさらに引数を受け取ります。ディレクトリでソースを選ぶ ``SRC_DIRS`` と ``EXCLUDE_SRCS`` 、リンカフラグメント用の ``LDFRAGMENTS`` 、バイナリデータを埋め込む ``EMBED_FILES`` と ``EMBED_TXTFILES`` 、コンポーネントを特定のチップに限る ``REQUIRED_IDF_TARGETS`` 、そして ``WHOLE_ARCHIVE`` です。これらは v1 と同じように動きます。引数の完全な一覧は、英語版の `API リファレンス <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/build-system-v2/api.html>`_ を参照してください。

依存関係の宣言
--------------

コンポーネントは、自分が使うほかのコンポーネントを ``REQUIRES`` （公開）と ``PRIV_REQUIRES`` （非公開）で宣言します。たとえば、ほかの 2 つのコンポーネントを非公開で使うアプリケーションの ``main`` コンポーネントは次のようになります。

.. code-block:: cmake
    :caption: main/CMakeLists.txt

    idf_component_register(SRCS "app_main.c"
                           PRIV_REQUIRES component1 component2)

v1 と同様に、共通コンポーネント（``freertos`` 、``log`` など）は自動で追加されます。それ以外でコンポーネントが使うコンポーネントは、すべて ``REQUIRES`` または ``PRIV_REQUIRES`` に列挙する必要があります。

コンポーネントを v1 と後方互換に保つには、依存関係を設定オプションで条件付きにできません。v1 はそれをサポートしないためです。ほかの v2 だけの機能も同様です。1 つのコンポーネントで v1 と v2 の違いを扱う方法は、:doc:`managing-compatibility` で説明します。

v1 との違い
-----------

``idf_component_register`` は、1 つの例外を除き、v1 と v2 で同じように動きます。v2 版は、標準の ``Kconfig`` と ``Kconfig.projbuild`` の命名に従わない Kconfig ファイル向けの ``KCONFIG`` と ``KCONFIG_PROJBUILD`` 引数をサポートしません。:ref:`cmakev2-kconfig-file-names` を参照してください。

v1 コンポーネントに変更が必要になりうる違いの完全な一覧は、:doc:`breaking-changes` を参照してください。1 つのコンポーネントを v1 と v2 の両方でビルドし続ける方法は、:doc:`managing-compatibility` を参照してください。

.. _cmakev2-component-native:

ネイティブ CMake コンポーネント
===============================

ネイティブ CMake コンポーネントは、``idf_component_register`` を呼ぶ代わりに、``add_library`` でライブラリターゲットを直接作ります。これによりネイティブの CMake をすべて使え、``idf_component_register`` では制御が足りないときに役立ちます。そのままでは、そのようなコンポーネントは v2 でしかビルドできません。v1 でも動かし続ける方法は :doc:`managing-compatibility` を参照してください。

この節では、完全な例のコンポーネント ``esp_target_info`` を段階的に作り、ネイティブコンポーネントが使える主な機能を試します。コンポーネントターゲットの作成、ほかのコンポーネントへの依存、依存関係の条件付きの表現、リンカフラグメントやリンカスクリプトなどのコンポーネントプロパティの設定です。設定に基づくネイティブコンポーネントは、:example:`conditional_component の例 <build_system/cmakev2/features/conditional_component>` としても用意されています。

例のコンポーネント
------------------

``esp_target_info`` コンポーネントは、関数 ``print_esp_target_info`` を 1 つ提供します。この関数は、ターゲットの基本情報、つまり名前、CPU コア数、空きヒープサイズ、フラッシュサイズを表示します。ディレクトリの配置は次のとおりです。

.. code-block:: text

    esp_target_info
    ├── include
    │   └── esp_target_info.h
    ├── srcs
    │   └── esp_target_info.c
    ├── CMakeLists.txt
    ├── esp_target_info.ld
    └── linker.lf

``esp_target_info.h`` ヘッダーは、公開関数を 1 つ宣言します。

.. code-block:: c
    :caption: include/esp_target_info.h

    #ifndef _ESP_TARGET_INFO_
    #define _ESP_TARGET_INFO_
    void print_esp_target_info(void);
    #endif

``esp_target_info.c`` ソースがそれを定義します。ターゲット名は設定オプション ``CONFIG_IDF_TARGET`` から、CPU コア数は ``esp_hw_support`` コンポーネントから、空きヒープサイズは ``esp_system`` から、フラッシュサイズは ``spi_flash`` から読みます。

.. code-block:: c
    :caption: srcs/esp_target_info.c

    #include <stdio.h>
    #include <inttypes.h>
    #include "esp_chip_info.h"
    #include "esp_flash.h"
    #include "esp_system.h"

    void esp_target_chip_info(esp_chip_info_t*);

    void print_esp_target_info(void)
    {
        esp_chip_info_t chip_info;
        uint32_t flash_size = 0;

        esp_target_chip_info(&chip_info);
        esp_flash_get_size(NULL, &flash_size);

        printf("target: %s\n", CONFIG_IDF_TARGET);
        printf("cpu cores: %d\n", chip_info.cores);
        printf("free heap size: %" PRIu32 "\n", esp_get_minimum_free_heap_size());
        printf("flash size: %" PRIu32 "B\n", flash_size);
    }

``esp_target_info.ld`` リンカスクリプトは、シンボル ``esp_target_chip_info`` を ``esp_chip_info`` の別名として定義します。ソースは ``esp_chip_info`` を直接呼ばず、この別名を呼びます。動くリンカスクリプトを示す以外に、実際の目的はありません。

.. code-block:: text
    :caption: esp_target_info.ld

    esp_target_chip_info = esp_chip_info;

``linker.lf`` リンカフラグメントは、これも実演のためだけに、``print_esp_target_info`` をフラッシュではなく IRAM に置きます。リンカフラグメントの形式は :doc:`/api-guides/linker-script-generation` を参照してください。

.. code-block:: text
    :caption: linker.lf

    [mapping:esp_target_info]
    archive: libesp_target_info.a
    entries:
        print_esp_target_info (noflash)

この節の残りでは、これらのファイルを結びつけるコンポーネントの ``CMakeLists.txt`` を、1 段階ずつ作ります。

コンポーネントターゲット
------------------------

ビルドシステムがコンポーネントを評価するとき、``COMPONENT_TARGET`` 変数を、そのコンポーネントが作らなければならないライブラリターゲットの名前に設定します。コンポーネントはこのターゲットを、通常は ``add_library`` で作り、ビルドシステムはそれをコンポーネントのインターフェースターゲットへリンクします。ほかのコンポーネントがそれに依存できるようにするためです。ほかのコンポーネントは、``COMPONENT_TARGET`` を直接使わず、インターフェースの別名 ``idf::<name>`` を通してこのコンポーネントを参照します。

最初の段階では、コンポーネントのソースからスタティックライブラリを作り、公開ヘッダーを公開します（強調した行）。

.. code-block:: cmake
    :caption: CMakeLists.txt
    :linenos:
    :emphasize-lines: 1-7

    add_library(${COMPONENT_TARGET} STATIC
        "srcs/esp_target_info.c"
    )

    target_include_directories(${COMPONENT_TARGET} PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/include
    )

    idf_component_include(esp_hw_support)
    idf_component_include(spi_flash)
    idf_component_include(esp_system)

    target_link_libraries(${COMPONENT_TARGET} PRIVATE
        idf::esp_hw_support
        idf::spi_flash
        idf::esp_system
    )

    idf_component_set_property(${COMPONENT_TARGET} WHOLE_ARCHIVE TRUE)
    idf_component_set_property(${COMPONENT_TARGET} LDFRAGMENTS linker.lf APPEND)
    idf_component_set_property(${COMPONENT_TARGET} LINKER_SCRIPTS esp_target_info.ld APPEND)

    target_link_options(${COMPONENT_TARGET} INTERFACE "SHELL:-u esp_chip_info")

``target_include_directories(... PUBLIC ...)`` は、``include`` ディレクトリを、このコンポーネントと、それをリンクするすべてのコンポーネントのインクルードパスに含めます。これは ``idf_component_register`` の ``INCLUDE_DIRS`` 引数に相当するネイティブの書き方です。依存する側から見えてはいけないインクルードディレクトリには ``PRIVATE`` を使います。

ほかのコンポーネントへの依存
----------------------------

``esp_target_info`` は ``esp_hw_support`` 、``esp_system`` 、``spi_flash`` の機能を使うため、それらへの依存を宣言する必要があります。ネイティブコンポーネントはこれを 2 段階で行います。各コンポーネントを ``idf_component_include`` で取り込み、そのコンポーネントの ``idf::<name>`` インターフェースターゲットをリンクします。強調した行が、これらの依存関係を追加します。

.. code-block:: cmake
    :caption: CMakeLists.txt
    :linenos:
    :emphasize-lines: 9-17

    add_library(${COMPONENT_TARGET} STATIC
        "srcs/esp_target_info.c"
    )

    target_include_directories(${COMPONENT_TARGET} PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/include
    )

    idf_component_include(esp_hw_support)
    idf_component_include(spi_flash)
    idf_component_include(esp_system)

    target_link_libraries(${COMPONENT_TARGET} PRIVATE
        idf::esp_hw_support
        idf::spi_flash
        idf::esp_system
    )

    idf_component_set_property(${COMPONENT_TARGET} WHOLE_ARCHIVE TRUE)
    idf_component_set_property(${COMPONENT_TARGET} LDFRAGMENTS linker.lf APPEND)
    idf_component_set_property(${COMPONENT_TARGET} LINKER_SCRIPTS esp_target_info.ld APPEND)

    target_link_options(${COMPONENT_TARGET} INTERFACE "SHELL:-u esp_chip_info")

.. note::

    v1 と違い、v2 は依存関係を自動では追加しません。v1 では、依存関係を宣言していない ``main`` コンポーネントは、ビルド内のすべてのコンポーネントを依存関係として受け取り、コンポーネントマネージャー向けに ``idf_component.yml`` で宣言した依存関係も自動で追加されます。v2 では、コンポーネントが使う依存関係をすべて明示的に宣言する必要があります。

``idf_component_include`` は、指定したコンポーネントをちょうど 1 回評価します。そのコンポーネントに対して CMake の ``add_subdirectory`` を呼び、作られた ``COMPONENT_TARGET`` をインターフェースターゲットへリンクします。ほかのコンポーネントは、上の ``target_link_libraries`` 呼び出しのように、``idf::<name>`` の別名を通してそのインターフェースターゲットを参照します。非公開の依存関係ならインターフェースを ``PRIVATE`` でリンクし、依存する側へ伝えるべきものなら ``PUBLIC`` でリンクします。

``idf_component_include`` は、``INTERFACE`` オプションでインターフェースターゲット名を変数へ格納することもできます。ターゲットをほかの CMake コマンドへ渡す、リストへ入れる、プログラムから参照する、といった場合に便利です。

.. code-block:: cmake

    idf_component_include(spi_flash INTERFACE spi_flash_iface)
    target_link_libraries(${COMPONENT_TARGET} PRIVATE ${spi_flash_iface})

コンポーネントの評価中に、探索済みのすべてのコンポーネントの設定が使えるため、依存関係を ``CONFIG_*`` オプションで条件付きにできます。それでも、リンクする前にコンポーネントを取り込む必要があります。

.. code-block:: cmake

    if(CONFIG_VFS_SUPPORT_IO)
        idf_component_include(vfs)
        target_link_libraries(${COMPONENT_TARGET} PRIVATE idf::vfs)
    endif()

.. important::

    コンポーネントは、使う前に必ず取り込んでください。v2 では探索済みのすべてのコンポーネントの設定が見えるため、``CONFIG_*`` オプションが設定されていても、それを定義するコンポーネントがビルドに含まれるとは限りません。設定に基づく依存関係は、:doc:`component-dependencies` で詳しく扱います。

コンポーネントプロパティの設定
------------------------------

ネイティブコンポーネントは、``idf_component_set_property`` で設定するコンポーネントプロパティを通して、ビルドの動作を設定します。強調した行は、``esp_target_info`` のプロパティを設定し、シンボルを残すよう強制します。

.. code-block:: cmake
    :caption: CMakeLists.txt
    :linenos:
    :emphasize-lines: 19-23

    add_library(${COMPONENT_TARGET} STATIC
        "srcs/esp_target_info.c"
    )

    target_include_directories(${COMPONENT_TARGET} PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/include
    )

    idf_component_include(esp_hw_support)
    idf_component_include(spi_flash)
    idf_component_include(esp_system)

    target_link_libraries(${COMPONENT_TARGET} PRIVATE
        idf::esp_hw_support
        idf::spi_flash
        idf::esp_system
    )

    idf_component_set_property(${COMPONENT_TARGET} WHOLE_ARCHIVE TRUE)
    idf_component_set_property(${COMPONENT_TARGET} LDFRAGMENTS linker.lf APPEND)
    idf_component_set_property(${COMPONENT_TARGET} LINKER_SCRIPTS esp_target_info.ld APPEND)

    target_link_options(${COMPONENT_TARGET} INTERFACE "SHELL:-u esp_chip_info")

``WHOLE_ARCHIVE``
    どのシンボルからも参照されなくても、コンポーネントのライブラリのすべてのオブジェクトファイルを最終バイナリに残します。コンストラクタやリンカセクションの項目を通してオブジェクトが自分を登録する、リンク時登録に使います。:example:`plugins の例 <build_system/cmakev2/features/plugins>` はこれに頼っています。

``LDFRAGMENTS``
    コンポーネントのリンカフラグメントファイルです。リンカスクリプト生成器が処理します。ここでは ``linker.lf`` を追加します。:doc:`/api-guides/linker-script-generation` を参照してください。

``LINKER_SCRIPTS``
    コンポーネントのリンクコマンドへ追加するリンカスクリプトファイルです。ここでは ``esp_target_info.ld`` を追加します。

最後の行は、セクションのガベージコレクション（``--gc-sections`` ）が有効でも、リンカが ``esp_chip_info`` をバイナリに残すよう強制します。``esp_target_info.ld`` が ``esp_target_chip_info`` を ``esp_chip_info`` の別名として定義しているため、これが必要です。参照を強制しないと、元の ``esp_chip_info`` 関数が未使用として捨てられる可能性があります。``target_link_options(... INTERFACE "SHELL:-u esp_chip_info")`` は、このコンポーネントをリンクするすべてのターゲットへ、未定義シンボル参照 ``-u esp_chip_info`` を追加します。

コンポーネントプロパティの完全な一覧は、:ref:`API リファレンス <cmakev2_component_properties>` にあります。リンク済みの実行ファイルへの処理など、ビルドのある時点で独自の処理を行うには、コンポーネントがビルドイベントコールバックを登録できます。:doc:`build-event-callbacks` を参照してください。

コンポーネントのビルド方法
--------------------------

コンポーネントは、ビルドされるコンポーネントから直接または推移的に必要とされる場合にだけ、コンパイルされてリンクされます。``idf_project_default`` は ``main`` コンポーネントからアプリケーションをビルドするため、ネイティブコンポーネントは、``main`` またはその依存関係のどれかがそれを取り込んだときにアプリケーションの一部になります。``main`` は ``idf_project_default`` の慣習であり、ビルドシステムの要件ではありません。低レベル API でビルドを進めるプロジェクトは、任意のコンポーネントからアプリケーションをビルドできます（:doc:`multiple-binaries` と :doc:`idf-as-library` を参照）。コンポーネントを探索することと取り込むことの違いは、:doc:`design` で説明します。

一部のコンポーネントは、プロジェクト設定だけで有効になり、ほかのコンポーネントからの依存関係ではなく、リンカセクションへの登録を通して動作を加えます。そのようなコンポーネントは、``project_include.cmake`` ファイルから、``idf_project_default`` が作る実行ファイルへ自分を追加できます。

.. code-block:: cmake

    if(CONFIG_MY_FEATURE_ENABLE)
        idf_project_add_default_build_component(my_component)
    endif()

これは、設定が有効なときは必ずコンポーネントをリンクする必要がある一方、通常のコンポーネント依存関係ではその要件を表せない場合にだけ使います。たとえば ``espcoredump`` は起動ハンドラーとパニックハンドラーを登録し、``esp_gdbstub`` はパニックハンドラーを登録します。どちらも、それぞれの設定オプションで選ばれます。
