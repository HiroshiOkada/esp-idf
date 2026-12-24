既存プロジェクトの更新
**********************

:link_to_translation:`en:[English]`

既存の v1 プロジェクトを v2 へ移すには、通常、最上位の ``CMakeLists.txt`` を変えるだけで足ります。プロジェクトの配置、コンポーネント、アプリケーションのコードはそのままです。v2 プロジェクトの構成は :doc:`creating-project` で説明します。

プロジェクトを v2 へ切り替える
==============================

プロジェクトの ``CMakeLists.txt`` を、v1 の形から次のように変えます。

.. code-block:: cmake

    cmake_minimum_required(VERSION 3.22)
    include($ENV{IDF_PATH}/tools/cmake/project.cmake)
    project(my_project)

v2 の形は次のとおりです。

.. code-block:: cmake

    cmake_minimum_required(VERSION 3.22)
    include($ENV{IDF_PATH}/tools/cmakev2/idf.cmake)
    project(my_project C CXX ASM)
    idf_project_default()

変わるのは、読み込むファイルが ``tools/cmake/project.cmake`` ではなく ``tools/cmakev2/idf.cmake`` になること、プロジェクトの言語を明示すること、そして ``idf_project_default`` を呼ぶことです。各行の意味は :doc:`creating-project` で説明します。

ほとんどのプロジェクトではこれで足ります。コンポーネントが v2 でビルドできない場合は、変更が必要になりうる違いを :doc:`breaking-changes` で確認し、v1 と v2 の両方でコンポーネントを動かし続ける方法は :doc:`managing-compatibility` を参照してください。
