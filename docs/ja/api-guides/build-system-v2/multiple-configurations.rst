複数の設定でのビルド
********************

:link_to_translation:`en:[English]`

プロジェクトは、同じアプリケーションを異なる設定で繰り返しビルドし、それぞれを別のビルドディレクトリへ出せます。これは ``idf_project_default`` の、単一設定という既定を超える使い方です。1 つのソースツリーから複数の異なるアプリケーションをビルドする場合は、:doc:`multiple-binaries` を参照してください。

これは CMake のプリセットで行います。各プリセットは独自の ``sdkconfig.defaults`` ファイルと独自のビルドディレクトリを選ぶため、設定どうしは互いに影響せず並んでビルドされます。:example:`multi_config の例 <build_system/cmakev2/features/multi_config>` は、既定（開発用）のプリセットと、2 つの本番用プリセットを定義します。

.. code-block:: json
    :caption: CMakePresets.json

    {
        "version": 3,
        "configurePresets": [
            {
                "name": "default",
                "binaryDir": "build/default",
                "cacheVariables": {
                    "SDKCONFIG": "./build/default/sdkconfig"
                }
            },
            {
                "name": "prod1",
                "binaryDir": "build/prod1",
                "cacheVariables": {
                    "SDKCONFIG_DEFAULTS": "sdkconfig.defaults.prod_common;sdkconfig.defaults.prod1",
                    "SDKCONFIG": "./build/prod1/sdkconfig"
                }
            },
            {
                "name": "prod2",
                "binaryDir": "build/prod2",
                "cacheVariables": {
                    "SDKCONFIG_DEFAULTS": "sdkconfig.defaults.prod_common;sdkconfig.defaults.prod2",
                    "SDKCONFIG": "./build/prod2/sdkconfig"
                }
            }
        ]
    }

設定どうしが干渉しないよう、プロジェクトは各 ``sdkconfig`` をそのビルドディレクトリに置きます。

.. code-block:: cmake
    :caption: CMakeLists.txt

    set(SDKCONFIG "${CMAKE_BINARY_DIR}/sdkconfig")
    include($ENV{IDF_PATH}/tools/cmakev2/idf.cmake)
    project(multi_config C CXX ASM)
    idf_project_default()

特定の設定をビルドするには、そのプリセットを選びます。

.. code-block:: bash

    idf.py --preset prod1 build

各プリセットは、同じアプリケーションのソースから、独自の設定で独自のディレクトリへビルドします。
