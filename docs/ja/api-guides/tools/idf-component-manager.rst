******************************
IDF コンポーネントマネージャー
******************************

:link_to_translation:`en:[English]`

IDF コンポーネントマネージャーは、任意の ESP-IDF CMake プロジェクトの依存関係をダウンロードするツールです。ダウンロードは CMake 実行中に自動で行われます。コンポーネントは `ESP Component Registry <https://components.espressif.com>`__ または Git リポジトリから取得できます。

コンポーネント一覧は `<https://components.espressif.com/>`__ で確認できます。

IDF コンポーネントマネージャーの詳細は、`IDF Component Manager and ESP Component Registry Documentation <https://docs.espressif.com/projects/idf-component-manager/en/latest/>`__ を参照してください。

プロジェクトでの使用
====================

プロジェクト内の各コンポーネントの依存関係は、コンポーネントのルートに置く ``idf_component.yml`` という名前の個別マニフェストファイルで定義します。マニフェストのテンプレートは ``idf.py create-manifest`` で作成できます。既定ではメインコンポーネント用のマニフェストが作成されます。``--path`` でマニフェストを置くディレクトリを明示的に指定するか、``--component=my_component`` で ``components`` フォルダ内のコンポーネントを指定できます。``create-manifest`` は次のように実行できます。

- ``idf.py create-manifest`` はメインコンポーネント用のマニフェストを作成します
- ``idf.py create-manifest --component=my_component`` は ``components`` ディレクトリ内のコンポーネント **my_component** 用のマニフェストを作成します
- ``idf.py create-manifest --path="../../my_component"`` は ``my_component`` ディレクトリ内のコンポーネント **my_component** 用のマニフェストを作成します

プロジェクトのいずれかのコンポーネントに新しいマニフェストを追加した場合は、``idf.py reconfigure`` を手動で実行してプロジェクトを再構成する必要があります。その後ビルドは ``idf_component.yml`` マニフェストの変更を追跡し、必要に応じて CMake を自動で起動します。

ESP-IDF プロジェクト内のコンポーネント（例： ``my_component`` ）に依存を追加するには、``idf.py add-dependency DEPENDENCY`` を実行します。``DEPENDENCY`` は IDF コンポーネントマネージャーが管理する追加コンポーネントで、``my_component`` が依存するものです。``namespace/name=1.0.0`` 形式で定義します。``namespace/name`` はコンポーネント名、``=1.0.0`` はバージョン範囲です。`Versioning Documentation <https://docs.espressif.com/projects/idf-component-manager/en/latest/reference/versioning.html>`__ を参照してください。既定では依存はメインコンポーネントに追加されます。``--path`` でマニフェストのディレクトリを明示的に指定するか、``--component=my_component`` で ``components`` フォルダ内のコンポーネントを指定できます。``add-dependency`` は次のように実行できます。

- ``idf.py add-dependency example/cmp`` は ``example/cmp`` の最新版への依存をメインコンポーネントに追加します
- ``idf.py add-dependency --component=my_component example/cmp<=3.3.3`` は ``example/cmp`` のバージョン ``<=3.3.3`` への依存を ``components`` ディレクトリ内のコンポーネント ``my_component`` に追加します
- ``idf.py add-dependency --path="../../my_component" example/cmp^3.3.3`` は ``example/cmp`` のバージョン ``^3.3.3`` への依存を ``my_component`` ディレクトリ内のコンポーネント ``my_component`` に追加します

.. note::

    ``add-dependency`` コマンドは、`ESP Component Registry <https://components.espressif.com/>`__ からプロジェクトに依存を明示的に追加します。

ESP-IDF プロジェクトの依存を更新するには ``idf.py update-dependencies`` を実行します。``--project-dir PATH`` でプロジェクトディレクトリのパスも指定できます。

:example:`build_system/cmake/component_manager` は、IDF コンポーネントマネージャーで ESP Component Registry から依存をダウンロードする方法を示します。

管理対象の依存が不要なコンポーネントには、マニフェストは必須ではありません。

CMake がプロジェクトを構成するとき（例： ``idf.py reconfigure`` ）、コンポーネントマネージャーは次を行います。

- プロジェクト内の全コンポーネントの ``idf_component.yml`` マニフェストを処理し、依存を再帰的に解決します。
- 依存関係の完全なリストを含む ``dependencies.lock`` をプロジェクトルートに作成します。
- すべての依存を ``managed_components`` ディレクトリにダウンロードします。

ロックファイル ``dependencies.lock`` と ``managed_components`` の内容はユーザーが変更する想定ではありません。コンポーネントマネージャー実行時は常に最新であることを保証します。誤って変更した場合は、``idf.py reconfigure`` で CMake を起動し、コンポーネントマネージャーを再実行できます。

トップレベルの CMakeLists.txt でビルドプロパティ ``DEPENDENCIES_LOCK`` を設定し、ロックファイルのパスを指定できます。例えば ``project(PROJECT_NAME)`` の前に ``idf_build_set_property(DEPENDENCIES_LOCK dependencies.lock.${IDF_TARGET})`` を追加すると、ターゲットごとに異なるロックファイルを生成できます。

サンプルからプロジェクトを作成
==================================

ESP Component Registry の一部のコンポーネントにはサンプルプロジェクトが含まれます。サンプルから新規プロジェクトを作成するには ``idf.py create-project-from-example EXAMPLE`` を実行します。``EXAMPLE`` は ``namespace/name=1.0.0:example`` 形式です。``namespace/name`` はコンポーネント名、``=1.0.0`` はバージョン範囲（`Versioning Documentation <https://docs.espressif.com/projects/idf-component-manager/en/latest/reference/versioning.html>`__ 参照）、``example`` はサンプル名です。各コンポーネントのサンプル一覧とプロジェクト開始コマンドは `ESP Component Registry <https://components.espressif.com/>`__ で確認できます。

マニフェストでの依存関係の定義
=====================================

マニフェストファイル ``idf_component.yml`` をテキストエディタで直接編集して依存を定義できます。以下は依存定義の基本的な例です。

ESP Component Registry からの依存は、コンポーネント名とバージョン範囲を指定して定義できます。

.. code-block:: yaml

    dependencies:
      # Define a dependency from the ESP Component Registry (https://components.espressif.com/component/example/cmp)
      example/cmp: ">=1.0.0"

Git リポジトリからの依存は、リポジトリ内のコンポーネントへのパスとリポジトリ URL を指定します。

.. code-block:: yaml

    dependencies:
      # Define a dependency from a Git repository
      test_component:
        path: test_component
        git: ssh://git@gitlab.com/user/components.git

コンポーネント開発中は、相対パスまたは絶対パスでローカルディレクトリのコンポーネントを指定できます。

.. code-block:: yaml

      dependencies:
        # Define local dependency with relative path
        some_local_component:
          path: ../../projects/component

マニフェストファイル形式の詳細は `Manifest File Format Documentation <https://docs.espressif.com/projects/idf-component-manager/en/latest/reference/manifest_file.html>`__ を参照してください。

コンポーネントマネージャーの無効化
==================================

コンポーネントマネージャーは、環境変数 ``IDF_COMPONENT_MANAGER`` を ``0`` に設定することで明示的に無効化できます。
