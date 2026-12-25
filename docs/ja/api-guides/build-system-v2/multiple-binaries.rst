複数バイナリのビルド
********************

:link_to_translation:`en:[English]`

プロジェクトは、アプリケーションを 1 つだけ作る必要はありません。1 つのソースツリーから、互いに独立した複数のバイナリをビルドでき、``idf_project_default`` の単一アプリケーションという既定を超えられます。これは、共通のコンポーネント基盤と同じ設定を共有しつつ、含めるコンポーネントが異なる関連アプリケーションの組、たとえば同じファームウェアの機能違いや製品違いに向いています。1 つのプロジェクトからビルドすると、共有コンポーネントは 1 回だけコンパイルされ、バイナリ間で一貫します。それぞれ独自の設定が必要なアプリケーションは、別々のプロジェクトにすべきです。1 つのアプリケーションを複数の設定でビルドする場合は、:doc:`multiple-configurations` を参照してください。

プロジェクトから複数の実行ファイルをビルドするには、``idf_project_init`` を 1 回呼び、そのあと各バイナリについて ``idf_build_executable`` を呼び、それぞれに独自のコンポーネント集合を与えます。コンポーネントのターゲットはプロジェクト全体で共有されるため、複数の実行ファイルが使うコンポーネントは 1 回だけビルドされます。:example:`multi_binary の例 <build_system/cmakev2/features/multi_binary>` は、共有コンポーネントと個別のコンポーネントから、``app1`` と ``app2`` の 2 つのアプリケーションをビルドします。

.. code-block:: cmake
    :caption: CMakeLists.txt

    include($ENV{IDF_PATH}/tools/cmakev2/idf.cmake)
    project(multi_binary C CXX ASM)
    idf_project_init()

    idf_build_executable(app1.elf COMPONENTS app1_main component1 component2)
    idf_build_executable(app2.elf COMPONENTS app2_main component1 component2 component3)

そのあと、各実行ファイルは、衝突しない名前の、自分用のバイナリ、フラッシュ、設定ターゲットを持ちます。

.. code-block:: cmake

    idf_build_binary(app1.elf OUTPUT_FILE "${CMAKE_BINARY_DIR}/app1.bin" TARGET app1_binary)
    idf_flash_binary(app1_binary TARGET app1-flash NAME "app1" FLASH)
    idf_create_menuconfig(app1.elf TARGET app1-menuconfig)

    idf_build_binary(app2.elf OUTPUT_FILE "${CMAKE_BINARY_DIR}/app2.bin" TARGET app2_binary)
    idf_flash_binary(app2_binary TARGET app2-flash NAME "app2")

    add_custom_target(app ALL DEPENDS app1.bin app2.bin)

1 回のビルドで ``app1.bin`` と ``app2.bin`` の両方ができ、それぞれに ``appN-flash`` と ``appN-menuconfig`` ターゲットがあります。

``idf.py menuconfig`` で設定を開くには、どれか 1 つの実行ファイルについて ``menuconfig`` ターゲットを作ります。たとえば ``idf_create_menuconfig(app1.elf TARGET menuconfig)`` です。

``idf.py gdb`` などのツールが使う ``project_description.json`` と gdbinit ファイルを出すには、各実行ファイルについて ``idf_build_generate_metadata`` を呼びます。これらの出力はプロジェクト全体の既定パスへ書かれるため、2 つ目以降の実行ファイルには、メタデータと gdbinit ファイルがほかを上書きしないよう、別々の ``OUTPUT_FILE`` と ``GDBINIT_DIR`` を与える必要があります。

.. code-block:: cmake

    idf_build_generate_metadata(BINARY app1_binary)
    idf_build_generate_metadata(BINARY app2_binary
                                OUTPUT_FILE "${CMAKE_BINARY_DIR}/project_description_app2.json"
                                GDBINIT_DIR "${CMAKE_BINARY_DIR}/gdbinit/app2")

各実行ファイルの ``project_description.json`` は、自分の ELF を参照し、``gdbinit_files`` を自分のディレクトリへ向けます。そのため、デバッガは起動された実行ファイルのシンボルを読み込みます。

ツールは、書き込むイメージを ``flasher_args.json`` から読みます。このファイルを生成するには、``idf_build_generate_flasher_args`` を呼びます。引数なしでは、ファイルはグローバルな ``flash`` ターゲットを記述します。この例では、``FLASH`` によって ``app1`` だけがグローバルな ``flash`` ターゲットへ追加されます。両方のアプリケーションは同じフラッシュオフセットを使い、グローバルな ``flash`` ターゲットは 1 つのオフセットにイメージを 1 つしか持てません。``app2`` については、そのバイナリを ``BINARY`` で渡し、ビルドディレクトリ内の別の ``OUTPUT_FILE`` を指定します。

.. code-block:: cmake

    idf_build_generate_flasher_args()
    idf_build_generate_flasher_args(BINARY app2_binary
                                    OUTPUT_FILE "${CMAKE_BINARY_DIR}/flasher_args_app2.json")

すると ``flasher_args_app2.json`` には ``flasher_args.json`` のイメージが入り、``app1.bin`` の代わりに ``app2.bin`` が入ります。

ビルドシステムは、ビルドディレクトリへ ``project_index.json`` も書き出します。このファイルは、各実行ファイルターゲットについて、上で生成したプロジェクト記述ファイルと flasher args ファイルを列挙します。ツールはこれを使って、各アプリケーションのファイルを見つけられます。

.. code-block:: json

    {
        "version": 1,
        "apps": {
            "app1.elf": {
                "project_description": ["project_description.json"],
                "flasher_args": ["flasher_args.json"]
            },
            "app2.elf": {
                "project_description": ["project_description_app2.json"],
                "flasher_args": ["flasher_args_app2.json"]
            }
        }
    }

形式は ``idf_project_init`` で説明されています。

.. note::

    複数バイナリのプロジェクトは、プロジェクト全体で ``sdkconfig`` を 1 つ持ちます。実行ファイル間で共有されるコンポーネントは、1 つの設定を持つ 1 つの実体です。そのため、すべての ``appN-menuconfig`` ターゲットは同じ ``sdkconfig`` を編集します。どれか 1 つで共有コンポーネントのオプションを変えると、そのコンポーネントを使うすべての実行ファイルに影響します。同じアプリケーションを本当に独立した設定でビルドするには、代わりに :doc:`multiple-configurations` を使います。

.. important::

    複数バイナリのプロジェクトはライブラリを複数ビルドするため、既定である **IMMEDIATE** の任意依存モードを使う必要があります。複数のライブラリをビルドするときに ``IDF_COMPONENT_OPTIONAL_REQUIRES_MODE`` を ``DEFERRED`` に設定しないでください。ビルドはエラーで失敗します。:ref:`cmakev2-optional-requires` を参照してください。
