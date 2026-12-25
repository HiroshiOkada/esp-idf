ツール
==========

:link_to_translation:`en:[English]`

``idf.py create-project`` はビルドシステム v2 のプロジェクトを作成します
------------------------------------------------------------------------

``idf.py create-project`` は、:doc:`CMake ベースのビルドシステム v2 </api-guides/build-system-v2/index>` を使うプロジェクトを作成するようになりました。以前のバージョンでは、作成されるプロジェクトはビルドシステム v1 を使っていました。既存のプロジェクトは影響を受けません。

ビルドシステム v1 では、依存関係を宣言しない ``main`` コンポーネントは、ビルドに含まれるほかのすべてのコンポーネントを必要とします。ビルドシステム v2 には、この規則がありません。作成されるプロジェクトの ``main`` コンポーネントは、依存関係を宣言しません。別のコンポーネントのヘッダーファイルをインクルードするには、``main/CMakeLists.txt`` の ``REQUIRES`` または ``PRIV_REQUIRES`` に、そのコンポーネントを追加してください。

たとえば、``driver/gpio.h`` ヘッダーファイルは ``esp_driver_gpio`` コンポーネントに属します。

.. code-block:: cmake
    :caption: main/CMakeLists.txt

    idf_component_register(SRCS "my_project.c"
                           PRIV_REQUIRES esp_driver_gpio
                           INCLUDE_DIRS ".")

``PRIV_REQUIRES esp_driver_gpio`` がないと、ビルドは ``fatal error: driver/gpio.h: No such file or directory`` で失敗します。そのあと ``idf.py`` は、そのヘッダーファイルを提供するコンポーネント名を含むヒントを表示します。

ビルドシステム v1 と同様に、:ref:`共通コンポーネント <cmakev2-term-common-components>` と、``main/idf_component.yml`` からの依存関係は自動で追加されます。
