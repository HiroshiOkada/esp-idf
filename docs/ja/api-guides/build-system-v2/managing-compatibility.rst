コンポーネントの後方互換性の管理
********************************

:link_to_translation:`en:[English]`

v1 と v2 の両方でビルドする必要があるコンポーネントは、``IDF_BUILD_V2`` 変数を使って、ビルドシステムごとに異なる CMake コードを実行できます。``IDF_BUILD_V2`` は、コンポーネントが v2 で評価されるときに設定されます。既存の v1 コンポーネントの一部を調整したり、v2 用にまったく別の ``CMakeLists.txt`` を読み込んだりできます。この対応が必要になりうる v1 と v2 の具体的な違いは、:doc:`breaking-changes` を参照してください。

以下は、v2 で評価されたときに別の v2 用ファイル ``CMakeLists_v2.txt`` を読み込んで評価するよう、``CMakeLists.txt`` を調整したコンポーネント ``my_component`` です。

.. note::

    ほとんどの v1 コンポーネントは、変更なしで v2 でも動くはずです。これは、``IDF_BUILD_V2`` を使って v1 と v2 で異なる ``CMakeLists.txt`` を評価する方法を示す、単純な例にすぎません。

調整した ``CMakeLists.txt``:

.. code-block:: cmake

    if(IDF_BUILD_V2)
        # Include component CMake code for v2 and return.
        include(CMakeLists_v2.txt)
        return()
    endif()

    # Here follows the original component CMake code for v1.
    idf_component_register(SRCS "my_component.c"
                           PRIV_REQUIRES spi_flash
                           INCLUDE_DIRS "")

v2 用の ``CMakeLists_v2.txt``:

.. code-block:: cmake

    idf_component_include(spi_flash)

    add_library(${COMPONENT_TARGET} STATIC
        "my_component.c"
    )

    target_include_directories(${COMPONENT_TARGET} PUBLIC
        "${CMAKE_CURRENT_LIST_DIR}"
    )

    target_link_libraries(${COMPONENT_TARGET} PRIVATE
        idf::spi_flash
    )

ネイティブの v2 コンポーネントの書き方は、:ref:`cmakev2-component-native` を参照してください。
