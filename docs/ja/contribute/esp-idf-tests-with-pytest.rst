========================================
ESP-IDF の Pytest によるテストガイド
========================================

:link_to_translation:`en:[English]`

ESP-IDF は、対象の ESP チップ上で直接実行するさまざまなテスト機構を提供します （**ターゲットテスト** と呼びます）。これらのターゲットテストは、通常、テスト目的で特別に設計された ESP-IDF プロジェクト （**テストアプリ** として知られます） に組み込まれます。標準の ESP-IDF プロジェクトと同様に、テストアプリも同じビルド、書き込み、モニタの手順に従います。

ターゲットテストでは、特定のテストケースを起動し、テストデータを提供し、テスト結果を評価するために、通常は接続されたホスト （たとえば PC） が必要です。

ホスト側では、ESP-IDF は pytest フレームワーク （および一部の pytest プラグイン） を使ってターゲットテストを自動化します。このガイドでは、ESP-IDF における pytest を扱い、次の点を説明します。

1. ESP-IDF のターゲットテストにおける共通の概念。
2. ターゲットテストの自動化のために、Python スクリプトで pytest フレームワークを使うこと。
3. ESP-IDF の継続的インテグレーション （CI） におけるターゲットテストのワークフロー。
4. pytest を使ってターゲットテストをローカルで実行すること。
5. pytest のヒントとコツ。

.. note::

    ESP-IDF では、既定で次の pytest プラグインを使います。

    - `pytest-embedded <https://github.com/espressif/pytest-embedded>`__ （既定のサービスは ``esp,idf`` ）
    - `pytest-rerunfailures <https://github.com/pytest-dev/pytest-rerunfailures>`__
    - `pytest-ignore-test-results <https://github.com/espressif/pytest-ignore-test-results>`__

    このガイドで紹介する概念と使い方は、すべてこれらのプラグインの既定の振る舞いに基づいているため、素の pytest では利用できないことがあります。

.. important::

    このガイドは、特に ESP-IDF の貢献者を対象としています。カスタムマーカーのような一部の概念は、ESP-IDF SDK を使う個人プロジェクトには直接当てはまらないことがあります。個人プロジェクトで pytest-embedded を実行するには、`pytest-embedded のドキュメント <https://docs.espressif.com/projects/pytest-embedded>`__ を参照し、`提供されている例 <https://github.com/espressif/pytest-embedded/tree/main/examples/esp-idf>`__ を確認してください。

インストール
============

基本的な依存関係はすべて、ESP-IDF のインストールスクリプトを ``--enable-ci`` 引数付きで実行することでインストールできます。

.. code-block:: bash

    $ install.sh --enable-ci

テストスクリプト固有の追加の依存関係は、ESP-IDF のインストールスクリプトを ``--enable-test-specific`` 引数付きで実行することで、別にインストールできます。

.. code-block:: bash

    $ install.sh --enable-test-specific

インストール処理が成功するよう、いくつかの仕組みが実装されています。インストール中に問題が起きた場合は、`GitHub の issue トラッカー <https://github.com/espressif/esp-idf/issues>`__ へ issue を提出してください。

共通の概念
==========

**テストアプリ** は、プロジェクトの特定の機能をテストするために使う IDF プロジェクトからビルドされるバイナリの集まりです。テストアプリは通常、``${IDF_PATH}/examples`` 、``${IDF_PATH}/tools/test_apps`` 、および ``${IDF_PATH}/components/<COMPONENT_NAME>/test_apps`` の下にあります。

**テスト対象デバイス (DUT)** は、ホスト （たとえば PC） に接続する ESP チップの集まりです。ホストは、DUT へのアプリの書き込み、テストケースの起動、テスト結果の検査を担当します。

pytest スクリプトを含む典型的な ESP-IDF プロジェクトは、次の構造を持ちます。

.. code-block:: text

    .
    └── my_app/
        ├── main/
        │   └── ...
        ├── CMakeLists.txt
        └── pytest_foo.py

複数 DUT のテストでは、1 つのテストケースに複数のテストアプリが必要になることがあります。この場合、テストアプリのフォルダ構造は次のようになります。

.. code-block:: text

    .
    ├── my_app_foo/
    │   ├── main/
    │   │   └── ...
    │   └── CMakeLists.txt
    ├── my_app_bar/
    │   ├── main/
    │   │   └── ...
    │   └── CMakeLists.txt
    └── pytest_foo_bar.py

ESP-IDF における pytest
=======================

単一 DUT のテストケース
-----------------------

はじめに
^^^^^^^^

.. code-block:: python

    @idf_parametrize('target', ['esp32', 'esp32s2'], indirect=['target'])
    @pytest.mark.generic
    def test_hello_world(dut) -> None:
        dut.expect('Hello world!')

これは、ESP-IDF の getting-started サンプル :example:`get-started/hello_world` とともに実行できる単純なテストスクリプトです。

``idf_parametrize`` は ``pytest.mark.parametrize`` のラッパーで、文字列ベースのテストパラメータ化を単純化し、拡張します。より大きな柔軟性を提供し、パラメータ化されたテストの保守性を高めます。

このテストスクリプトでは、``idf_parametrize`` デコレータを使ってテストケースをパラメータ化しています。``target`` パラメータは、ターゲットボードの種類を示す特別なパラメータです。``indirect=['target']`` 引数は、このパラメータがほかの fixture より前に事前計算されることを示します。

この例では、ターゲットは ``esp32`` と ``esp32s2`` に設定されているため、テストは ESP32 と ESP32-S2 の両方で実行されます。

.. note::

    テストケースが ESP-IDF で公式にサポートされているすべてのターゲットで実行できる場合 （詳細は ``idf.py --list-targets`` を実行してください）、特別なパラメータ ``supported_targets`` を使って、それらすべてを 1 行で適用できます。特別な値として ``preview_targets`` と ``all`` もサポートしています （プレビューターゲットを含むターゲットの完全な一覧は ``idf.py --list-targets --preview`` を実行してください）。たとえば ``@idf_parametrize('target', ['supported_targets'], indirect=['target'])`` です。

.. note::

    ターゲットを ``soc_caps`` で指定すべき場合は、``soc_filtered_targets`` を使って絞り込めます。たとえば ``@idf_parametrize('target', soc_filtered_targets('SOC_ULP_SUPPORTED != 1'), indirect=['target'])`` です。

次は環境マーカーです。``@pytest.mark.generic`` マーカーは、このテストケースが generic ボード種別で実行されるべきことを示します。

.. note::

    環境マーカーの詳しい説明は、:idf_file:`env_markers の定義 <pytest.ini>` を参照してください。

最後にテスト関数があります。``dut`` fixture を使います。単一 DUT のテストケースでは、``dut`` fixture は ``IdfDut`` クラスのインスタンスです。複数 DUT のテストケースでは、``IdfDut`` インスタンスのタプルです。``IdfDut`` クラスの詳細は、`pytest-embedded の IdfDut API リファレンス <https://docs.espressif.com/projects/pytest-embedded/en/latest/api.html#pytest_embedded_idf.dut.IdfDut>`__ を参照してください。

Linux でテストを実行する
^^^^^^^^^^^^^^^^^^^^^^^^

Linux ホストで pytest ケースを実行するには、``target`` を ``linux`` に設定します。

.. code-block:: python

    @idf_parametrize('target', ['linux'], indirect=['target'])
    def test_hello_world_linux(dut) -> None:
        dut.expect('Hello world!')

これは、物理ハードウェアではなく Linux ホストで同じテストフローを実行する最も単純な方法です。

単純な Linux 専用テストでは、``target`` を ``linux`` に設定すれば十分で、``idf`` の embedded services が自動的に選ばれます。``pytest.mark.host_test`` マーカーは不要です。

混在する環境マトリクスでは、各ケースについて ``embedded_services`` を手動で指定してください。より複雑な例は :ref:`異なる実行環境で同じアプリを使う <pytest-same-app-different-running-environments>` を参照してください。

.. only:: TARGET_SUPPORT_QEMU

    QEMU でテストを実行する
    ^^^^^^^^^^^^^^^^^^^^^^^

    QEMU で pytest ケースを実行するには、テスト関数に ``@pytest.mark.qemu`` マーカーを追加します。

    .. code-block:: python

        @pytest.mark.qemu
        @idf_parametrize('target', ['esp32', 'esp32c3'], indirect=['target'])
        def test_hello_world_qemu(dut) -> None:
            dut.expect('Hello world!')

    これは、物理ハードウェアではなく QEMU で同じテストフローを実行する最も単純な方法です。

    単純な QEMU 専用テストでは、``pytest.mark.qemu`` を追加すれば十分で、``idf,qemu`` の embedded services が自動的に選ばれます。

    混在する環境マトリクスでは、各ケースについて ``embedded_services`` を手動で指定してください。より複雑な例は、このガイドの後の節を参照してください。

    QEMU のインストールとセットアップについては、:doc:`/api-guides/tools/qemu` のページを参照してください。

``pytest.mark.host_test`` の非推奨化
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

``pytest.mark.host_test`` はもう必要なく、新しいテストケースには追加すべきではありません。

Linux ターゲットのテストケースと QEMU のテストケースでは、必要な振る舞いはテストフレームワークによって動的に処理されます。特に、単純な Linux 専用および QEMU 専用のケースでは、embedded services が自動的に選ばれます。

異なる sdkconfig ファイルで同じアプリを使う
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

一部のテストケースでは、異なる sdkconfig ファイルで同じアプリを実行する必要があるかもしれません。sdkconfig 関連の概念の詳しいドキュメントは、`idf-build-apps のドキュメント <https://docs.espressif.com/projects/idf-build-apps/en/latest/explanations/find.html>`__ を参照してください。

異なる sdkconfig ファイルで同じアプリを実行する方法を示す単純な例です。次のフォルダ構造があると仮定します。

.. code-block:: text

    .
    └── my_app/
        ├── main/
        │   └── ...
        ├── CMakeLists.txt
        ├── sdkconfig.ci.foo
        ├── sdkconfig.ci.bar
        └── pytest_foo.py

テストケースが、これら 2 つの sdkconfig ファイルですべてのサポート対象ターゲットを実行する必要がある場合は、次のコードを使えます。

.. code-block:: python

    @idf_parametrize('target', [
        'esp32',                      # <-- esp32 ターゲットで実行
        'esp32s2'                     # <-- esp32s2 ターゲットで実行
    ], indirect=['target'])
    @pytest.mark.parametrize('config', [    # <-- このマーカーで sdkconfig ファイルを指定する。使わない場合は ``default`` を使う （``sdkconfig.ci`` または ``sdkconfig.ci.default`` からビルド）。使う場合は、指定した ``sdkconfig.ci.<config>`` を使う （例: ``sdkconfig.ci.foo`` 、``sdkconfig.ci.bar`` ）
        'foo',                              # <-- sdkconfig.ci.foo で実行
        'bar',                              # <-- sdkconfig.ci.bar で実行
    ], indirect=True)                       # <-- `indirect=True` が必要。このパラメータがほかの fixture より前に事前計算されることを示す
    def test_foo_bar(dut, config) -> None:
        if config == 'foo':
          dut.expect('This is from sdkconfig.ci.foo')
        elif config == 'bar':
          dut.expect('This is from sdkconfig.ci.bar')

すべてのマーカーは、テストケースに同時に影響します。全体として、このテスト関数は 4 つのテストケースに複製されます。

- ``test_foo_bar`` 。esp32 ターゲット、sdkconfig ファイルとして ``sdkconfig.ci.foo``
- ``test_foo_bar`` 。esp32 ターゲット、sdkconfig ファイルとして ``sdkconfig.ci.bar``
- ``test_foo_bar`` 。esp32s2 ターゲット、sdkconfig ファイルとして ``sdkconfig.ci.foo``
- ``test_foo_bar`` 。esp32s2 ターゲット、sdkconfig ファイルとして ``sdkconfig.ci.bar``

テストスクリプトやログファイルでは、次の形式を見ることがあります。

- ``esp32.foo.test_foo_bar``
- ``esp32.bar.test_foo_bar``
- ``esp32s2.foo.test_foo_bar``
- ``esp32s2.bar.test_foo_bar``

この形式を **テストケース ID** と呼びます。テストケース ID は、テストケースの一意な識別子と考えるべきです。次の部分から構成されます。

- ``esp32``: ターゲット名
- ``foo``: 設定名
- ``test_foo_bar``: テスト関数名

テストケース ID は、JUnit レポートでテストケースを識別するために使われます。

.. note::

    pytest-embedded のほぼすべての CLI オプションはパラメータ化をサポートしています。サポートされているすべての CLI オプションを見るには、``pytest --help`` を実行し、素の pytest-embedded のものについては ``embedded-...`` の節を、ESP-IDF 固有のものについては ``idf`` の節を確認してください。

異なる sdkconfig ファイル、異なるターゲットで同じアプリを使う
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

一部のテストケースでは、異なる sdkconfig ファイルで同じアプリを実行する必要があるかもしれません。これらの sdkconfig ファイルは異なるターゲットをサポートします。これを実現するには ``idf_parametrize`` を使えます。上と同じフォルダ構造を使います。

.. code-block:: python

    @idf_parametrize(
        'target, config',
        [
            ('esp32', 'foo'),
            ('esp32s2', 'bar')
        ],
        indirect=['target', 'config']
    )

この場合、このテスト関数は 2 つのテストケースに複製されます （テストケース ID として表します）。

* ``esp32.foo.test_foo_bar``
* ``esp32s2.bar.test_foo_bar``

.. _pytest-same-app-different-running-environments:

異なる実行環境で同じアプリを使う
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

同じアプリを異なる実行環境で検証すべきことがあります。たとえば、Linux ターゲットのホスト上、実ハードウェア上、または QEMU 上です。単一の ``@pytest.mark.qemu`` テストだけでは足りない場合は、1 つの ``idf_parametrize`` デコレータで ``target`` 、``config`` 、``embedded_services`` を組み合わせ、各ケースに必要なマーカーを付けてください。

次の例は :idf_file:`components/console/test_apps/console/pytest_console.py` から適応したものです。

.. code-block:: python

    @idf_parametrize(
        'target,config,embedded_services,markers',
        [
            ('linux', 'defaults', 'idf', ()),
            ('esp32', 'defaults', 'esp,idf', (pytest.mark.generic,)),
            ('esp32c3', 'defaults', 'esp,idf', (pytest.mark.generic,)),
            ('esp32', 'defaults', 'idf,qemu', (pytest.mark.qemu,)),
        ],
        indirect=['target', 'config', 'embedded_services'],
    )
    def test_console_repl(dut) -> None:
        dut.expect_exact('Press ENTER to see the list of tests')

これにより、同じアプリに対して 4 つのテストケースが作られます。

* ``idf`` サービスによる Linux ホストでの実行
* ``esp,idf`` サービスによる ESP32 ハードウェアでの実行
* ``esp,idf`` サービスによる ESP32-C3 ハードウェアでの実行
* ``idf,qemu`` サービスによる QEMU での ESP32 実行

ローカルで実行するときは、必要な環境だけを選べます。

.. code-block:: shell

    $ pytest --target linux
    $ pytest -m qemu
    $ pytest -m qemu --target esp32

``pytest --target linux`` は Linux ターゲットのケースだけを選びます。``pytest -m qemu`` は QEMU マーカー付きのすべてのケースを選びます。``pytest -m qemu --target esp32`` は、選択を ESP32 ターゲットの QEMU ケースにさらに限定します。

テストロジックは同じで、実行環境だけが変わるときにこのパターンを使ってください。

シリアル出力のテスト （expect）
-------------------------------

ターゲット上でテストが成功したことを確認するため、テストスクリプトは ``dut.expect()`` 関数を使ってターゲットのシリアル出力をテストできます。たとえば次のとおりです。

.. code-block:: python

    def test_hello_world(dut) -> None:
        dut.expect('\d+')  # <-- `expect`ing from a regex
        dut.expect_exact('Hello world!')  # <-- `expect_exact`ly the string

``dut.expect(...)`` は、まず期待する文字列を正規表現へコンパイルし、そのあとシリアル出力を走査して、コンパイルした正規表現が一致するか、タイムアウトが起きるまで使います。

期待する文字列に正規表現のキーワード文字 （たとえば括弧、角括弧） が含まれる場合は、特に注意してください。あるいは、文字列を正規表現へ変換せずに一致を試みる ``dut.expect_exact(...)`` を使えます。

さまざまな種類の ``expect`` 関数の詳細は、`pytest-embedded の Expecting ドキュメント <https://docs.espressif.com/projects/pytest-embedded/en/latest/expecting.html>`__ を参照してください。

複数 DUT のテストケース
-----------------------

同じアプリによる複数ターゲットのテスト
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

場合によっては、複数のターゲットが同じテストアプリを実行するテストがあります。テストしたい DUT の数へ ``count`` をパラメータ化してください。

.. code-block:: python

    @pytest.mark.parametrize('count', [
        2,
    ], indirect=True)
    @pytest.mark.parametrize('target', [
      'esp32|esp32s2',
      'esp32s3',
    ], indirect=True)
    def test_hello_world(dut) -> None:
        dut[0].expect('Hello world!')
        dut[1].expect('Hello world!')

パラメータ化されたすべての項目の ``|`` 記号は、各 DUT の設定を区切るために使われます。この例では、テストケースは次の組み合わせでテストされます。

* esp32, esp32s2
* esp32s3, esp32s3

パラメータ ``count`` を 2 に設定すると、すべての fixture がタプルに変わります。

.. important::

    複数 DUT のテストでは ``count`` が必須です。

.. note::

    複数 DUT のパラメータ化の詳しいドキュメントは、`pytest-embedded の Multi-DUT ドキュメント <https://docs.espressif.com/projects/pytest-embedded/en/latest/key_concepts.html#multi-duts>`__ を参照してください。

異なるアプリによる複数ターゲットのテスト
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

場合によっては、複数のターゲットが異なるテストアプリを実行するテストがあります （たとえば、マスターとスレーブとして動作する別々のターゲット）。通常、ESP-IDF ではフォルダ構造は次のようになります。

.. code-block:: text

    .
    ├── master/
    │   ├── main/
    │   │   └── ...
    │   └── CMakeLists.txt
    ├── slave/
    │   ├── main/
    │   │   └── ...
    │   └── CMakeLists.txt
    └── pytest_master_slave.py

この場合、テストしたいテストアプリのパスへ ``app_path`` をパラメータ化できます。

.. code-block:: python

      @pytest.mark.multi_dut_generic
      @pytest.mark.parametrize('count', [
          2,
      ], indirect=True)
      @pytest.mark.parametrize('app_path, target', [
          (f'{os.path.join(os.path.dirname(__file__), "master")}|{os.path.join(os.path.dirname(__file__), "slave")}', 'esp32|esp32s2'),
          (f'{os.path.join(os.path.dirname(__file__), "master")}|{os.path.join(os.path.dirname(__file__), "slave")}', 'esp32s2|esp32'),
      ], indirect=True)
      def test_master_slave(dut) -> None:
          master = dut[0]
          slave = dut[1]

          master.write('Hello world!')
          slave.expect_exact('Hello world!')

.. note::

    ここでの ``app_path, target`` のように 2 つの項目をパラメータ化するときは、``parametrize`` デコレータへタプルのリストを渡していることを確認してください。各タプルには、各項目の値が含まれているべきです。

ここでのテストケースは、2 つのテストケースに複製されます。

* dut-0 は ESP32 でアプリ ``master`` を実行し、dut-1 は ESP32-S2 でアプリ ``slave`` を実行する
* dut-0 は ESP32-S2 でアプリ ``master`` を実行し、dut-1 は ESP32 でアプリ ``slave`` を実行する

Unity テストフレームワークを使うテストケース
--------------------------------------------

ユニットテストでは `Unity テストフレームワーク <https://github.com/ThrowTheSwitch/Unity>`__ を使います。全体として、テストケースには 3 種類あります （`Unity テストフレームワーク <https://github.com/ThrowTheSwitch/Unity>`__）。

* 通常のテストケース （単一 DUT）
* 複数段階のテストケース （単一 DUT）
* 複数デバイスのテストケース （複数 DUT）

すべての単一 DUT のテストケース （通常のテストケースと複数段階のテストケースを含む） は、次のコマンドで実行できます。

.. code-block:: python

    def test_unity_single_dut(dut: IdfDut):
        dut.run_all_single_board_cases()

このコマンドを使うと、``[ignore]`` タグを含むすべてのテストケースがスキップされます。

テストケースのグループを実行する必要がある場合は、次を実行できます。

.. code-block:: python

    def test_unity_single_dut(dut: IdfDut):
        dut.run_all_single_board_cases(group='psram')

``[psram]`` タグを持つすべてのテストケースが起動されます。

特定のグループを除くすべてのテストケースを実行する必要がある場合は、次を実行できます。

.. code-block:: python

    def test_unity_single_dut(dut: IdfDut):
        dut.run_all_single_board_cases(group='!psram')

このコードは、[psram] タグを持つものを除くすべてのテストケースを起動します。

特定の属性で絞り込んだテストケースのグループを実行する必要がある場合は、次を実行できます。

.. code-block:: python

  def test_rtc_xtal32k(dut: Dut) -> None:
      dut.run_all_single_board_cases(attributes={'test_env': 'xtal32k'})

このコマンドは、属性 ``test_env`` が ``xtal32k`` に等しいすべてのテストを起動します。

特定の名前でテストを実行する必要がある場合は、次を実行できます。

.. code-block:: python

  def test_dut_run_all_single_board_cases(dut):
      dut.run_all_single_board_cases(name=["normal_case1", "multiple_stages_test"])

このコマンドは ``normal_case1`` と ``multiple_stages_test`` を起動します。

あらゆる種類のテストケースをより簡単に起動するための fixture ``case_tester`` も提供しています。たとえば次のとおりです。

.. code-block:: python

    def test_unity_single_dut(case_tester):
        case_tester.run_all_normal_cases()       # すべての通常テストケースを実行する
        case_tester.run_all_multi_dev_cases()    # すべての複数デバイステストケースを実行する
        case_tester.run_all_multi_stage_cases()  # すべての複数段階テストケースを実行する

利用できる関数の完全な一覧は、`pytest-embedded の case_tester API リファレンス <https://docs.espressif.com/projects/pytest-embedded/en/latest/api.html#pytest_embedded_idf.unity_tester.CaseTester>`__ を参照してください。

CI でターゲットテストを実行する
===============================

CI のワークフローは次のとおりです。

.. blockdiag::
    :caption: ターゲットテストの子パイプラインのワークフロー
    :align: center

    blockdiag child-pipeline-workflow {
        default_group_color = lightgray;

        group {
            label = "build"

            build_test_related_apps; build_non_test_related_apps;
        }

        group {
            label = "assign_test"

            build_job_report; generate_pytest_child_pipeline;
        }

        group {
            label = "target_test"

            "Specific Target Test Jobs";
        }

        group {
            label = ".post"

            target_test_report;
        }

        build_test_related_apps, build_non_test_related_apps -> generate_pytest_child_pipeline, build_job_report -> "Specific Target Test Jobs" -> target_test_report;
    }

すべてのビルドジョブとターゲットテストジョブは、CI スクリプト :project:`tools/ci/dynamic_pipelines` によって自動生成されます。

ビルドジョブ
------------

CI では、``components`` 、``examples`` 、``tools/test_apps`` 以下のすべての ESP-IDF プロジェクトが、すべてのサポート対象ターゲットと sdkconfig ファイルでビルドされます。バイナリは ``build_<target>_<config>`` の下にビルドされます。たとえば次のとおりです。

.. code-block:: text

    .
    ├── build_esp32_history/
    │   └── ...
    ├── build_esp32_nohistory/
    │   └── ...
    ├── build_esp32s2_history/
    │   └── ...
    ├── ...
    ├── main/
    ├── CMakeLists.txt
    ├── sdkconfig.ci.history
    ├── sdkconfig.ci.nohistory
    └── ...

ビルドジョブには、``build_test_related_apps`` と ``build_non_test_related_apps`` の 2 種類があります。

``build_test_related_apps`` では、ビルドされたすべてのバイナリが内部の MinIO サーバーへアップロードされます。ダウンロードリンクは、内部 MR に投稿されるビルドレポートで見つけられます。

``build_non_test_related_apps`` では、ビルドジョブが終わったあと、ビルドされたすべてのバイナリが削除されます。ビルドログファイルだけが内部の MinIO サーバーへアップロードされます。ダウンロードリンクは、内部 MR に投稿されるビルドレポートでも見つけられます。

依存関係駆動のビルド
^^^^^^^^^^^^^^^^^^^^

CI のビルド時間を最適化するため、idf-build-apps の依存関係駆動ビルド機能を使います。これにより、変更されたコンポーネントの影響を受けるアプリだけをビルドできます。

依存関係駆動ビルドの規則は、フォルダごとのマニフェストファイル （``.build-test-rules.yml`` ） で定義され、各アプリは ``depends_components`` を定義できます。

.. code-block:: yaml

    examples/foo/bar:
      depends_components:
        - esp_eth
        - esp_netif

共通コンポーネントの集合もあります （:idf_file:`.idf_build_apps.toml` で ``common_components`` として定義）。``common_components`` は、多くのアプリが使う基準 （コア） コンポーネントのリストです。一般に、これらのコンポーネントの 1 つが変わった場合は、それに依存するアプリを再ビルドして再テストしたくなります。

アプリのメンテナーは、そのアプリにとって重要なコンポーネントを決めるべきです。アプリが ``common_components`` に依存すべき場合は、それを ``depends_components`` に追加してください。そうでない場合は、重要なコンポーネントだけを指定してください。

``depends_components`` が指定されていない場合は、計算されたコンポーネント （``project_description.json`` ） を使い、アプリが変更されたコンポーネントの影響を受けるかどうかを確認します。

非推奨 （代わりに ``depends_components`` と ``common_components`` を使うことを推奨）: ``deactivate_dependency_driven_build_by_components`` は、特定のコンポーネントが変わったときに依存関係駆動のチェックを無効にします。

ターゲットテストジョブ
----------------------

CI では、生成されるすべてのターゲットテストジョブは "<targets> - <env_markers>" というパターンに従って名付けられます。たとえば、単一 DUT のテストジョブ ``esp32 - generic`` 、または複数 DUT のテストジョブ ``esp32,esp32 - multi_dut_generic`` です。

ターゲットテストジョブのバイナリは、内部の MinIO サーバーからダウンロードされます。ほとんどのテストケースでは、書き込みに必要なファイル （.bin ファイル、flash_args ファイルなど） だけがダウンロードされます。JTAG テストケースのような一部のテストケースでは、.elf ファイルもダウンロードされます。

.. _run_the_tests_locally:

テストをローカルで実行する
==========================

インストール
------------

まず、追加の Python 要件とともに ESP-IDF をインストールする必要があります。

.. code-block:: shell

    $ cd $IDF_PATH
    $ bash install.sh --enable-ci
    $ . ./export.sh

ビルドディレクトリ
------------------

既定では、各テストケースは必要なバイナリファイルを次のディレクトリで （この順に） 探します。

- 指定されている場合、``--build-dir`` コマンドライン引数で設定されたディレクトリ。
- ``build_<target>_<sdkconfig>``
- ``build_<target>``
- ``build_<sdkconfig>``
- ``build``

上のいずれかのディレクトリが存在する限り、テストケースはそのディレクトリを使ってバイナリを書き込みます。上のディレクトリがどれも存在しない場合、テストケースはエラーで失敗します。

テストスクリプトをテストする
----------------------------

``sdkconfig.defaults`` を使う単一 DUT のテストケース
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

これは最も単純なユースケースです。例として :project:`examples/get-started/hello_world` を取ります。ESP32 ボードでテストすると仮定します。

.. code-block:: shell

    $ cd $IDF_PATH/examples/get-started/hello_world
    $ idf.py set-target esp32 build
    $ pytest --target esp32

``sdkconfig.ci.xxx`` を使う単一 DUT のテストケース
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

一部のテストケースは、異なる sdkconfig ファイルで実行する必要があるかもしれません。例として :project:`examples/system/console/basic` を取ります。ESP32 ボードでテストし、``sdkconfig.ci.history`` でテストすると仮定します。

.. code-block:: shell

    $ cd $IDF_PATH/examples/system/console/basic
    $ idf.py -DSDKCONFIG_DEFAULTS='sdkconfig.defaults;sdkconfig.ci.history' -B build_esp32_history set-target esp32 build
    $ pytest --target esp32 -k "not nohistory"

.. note::

    ここで ``pytest --target esp32 -k history`` を使うと、``pytest -k`` は文字列一致でテストケースを絞り込むため、両方のテストケースが選ばれます。

すべての sdkconfig ファイルで同時にビルドしてテストしたい場合は、補助スクリプトとして CI スクリプトを使うべきです。

.. code-block:: shell

    $ cd $IDF_PATH/examples/system/console/basic
    $ idf-ci build run --target esp32 --only-test-related
    $ pytest --target esp32

``sdkconfig.ci.history`` のアプリは ``build_esp32_history`` にビルドされ、``sdkconfig.ci.nohistory`` のアプリは ``build_esp32_nohistory`` にビルドされます。``pytest --target esp32`` は両方のアプリでテストを実行します。

複数 DUT のテストケース
^^^^^^^^^^^^^^^^^^^^^^^

一部のテストケースは、複数の DUT で実行する必要があるかもしれません。例として :project:`examples/openthread` を取ります。テストケース関数は次のようになります。

.. code-block:: python

    @pytest.mark.parametrize(
        'config, count, app_path, target', [
            ('rcp|cli_h2|br', 3,
             f'{os.path.join(os.path.dirname(__file__), "ot_rcp")}'
             f'|{os.path.join(os.path.dirname(__file__), "ot_cli")}'
             f'|{os.path.join(os.path.dirname(__file__), "ot_br")}',
             'esp32c6|esp32h2|esp32s3'),
        ],
        indirect=True,
    )
    def test_thread_connect(dut:Tuple[IdfDut, IdfDut, IdfDut]) -> None:
        ...

テストケースは次で実行されます。

- ``ot_rcp`` を書き込んだ ESP32-C6
- ``ot_cli`` を書き込んだ ESP32-H2
- ``ot_br`` を書き込んだ ESP32-S3

もちろん必要なバイナリを手動でビルドすることもできますが、補助スクリプトとして CI スクリプトを使うこともできます。

.. code-block:: shell

    $ cd $IDF_PATH/examples/openthread
    $ idf-ci build run --only-test-related -k test_thread_connect
    $ pytest -k test_thread_connect

.. important::

    複数 DUT のテストケースでは、すべてのターゲットを列挙することが必須です。そうしないと、テストケースはエラーで失敗します。

CI のテストケースをデバッグする
-------------------------------

CI のテストケースの失敗をローカルで再現できないことがあります。この場合、CI でビルドされたバイナリを使ってテストケースをデバッグする必要があるかもしれません。

pytest に CI からバイナリをダウンロードさせるには、``--pipeline-id <pipeline_id>`` 付きで pytest を実行します。たとえば次のとおりです。

.. code-block:: shell

    $ cd $IDF_PATH/examples/get-started/hello_world
    $ pytest --target esp32 --pipeline-id 123456

ローカルに ``build_esp32_default`` や ``build`` ディレクトリがあっても、pytest はパイプライン 123456 からバイナリをダウンロードし、そのバイナリを ``build_esp32_default`` に置きます。そのあと、このバイナリでテストケースを実行します。

.. note::

    <pipeline_id> は親パイプラインの id であるべきです。MR ページでコピーできます。

Pytest のヒントとコツ
=====================

カスタムクラス
--------------

通常、次の条件でカスタムクラスを書きたくなることがあります。

1. 一定数の DUT 向けに、再利用可能な関数をさらに追加する。
2. カスタムの setup 関数と teardown 関数を追加する。

このコード例は :idf_file:`panic/panic_base/conftest.py <tools/test_apps/system/panic/panic_base/conftest.py>` から取ったものです。

.. code-block:: python

    class PanicTestDut(IdfDut):
        ...

    @pytest.fixture(scope='module')
    def monkeypatch_module(request: FixtureRequest) -> MonkeyPatch:
        mp = MonkeyPatch()
        request.addfinalizer(mp.undo)
        return mp


    @pytest.fixture(scope='module', autouse=True)
    def replace_dut_class(monkeypatch_module: MonkeyPatch) -> None:
        monkeypatch_module.setattr('pytest_embedded_idf.dut.IdfDut', PanicTestDut)

``monkeypatch_module`` は、`モジュールスコープ <https://docs.pytest.org/en/latest/how-to/fixtures.html#scope-sharing-fixtures-across-classes-modules-packages-or-session>`__ の `monkeypatch <https://docs.pytest.org/en/latest/how-to/monkeypatch.html>`__ fixture を提供します。

``replace_dut_class`` は、`モジュールスコープ <https://docs.pytest.org/en/latest/how-to/fixtures.html#scope-sharing-fixtures-across-classes-modules-packages-or-session>`__ の `autouse <https://docs.pytest.org/en/latest/how-to/fixtures.html#autouse-fixtures-fixtures-you-don-t-have-to-request>`__ fixture です。この関数は ``IdfDut`` クラスをカスタムクラスで置き換えます。

不安定なテストをマークする
--------------------------

一部のテストケースは Ethernet または Wi-Fi に基づいています。しかし、ネットワークの問題によりテストが不安定になることがあります。そのため、特定のテストケースを不安定としてマークできます。

このコード例は :idf_file:`pytest_esp_eth.py <components/esp_eth/test_apps/test_app_eth/pytest_esp_eth.py>` から取ったものです。

.. code-block:: python

    @pytest.mark.flaky(reruns=3, reruns_delay=5)
    def test_esp_eth_ip101(dut: IdfDut) -> None:
        ...

この flaky マーカーは、テスト関数が失敗した場合、テストケースが 5 秒の遅延で最大 3 回再実行されることを意味します。

既知の失敗をマークする
----------------------

テストが次の理由で一貫して失敗することがあります。

- テスト対象の機能 （またはテスト自体） にバグがある。
- テスト環境が不安定 （たとえばネットワークの問題） で、失敗率が高い。

この場合、ユーザーが読みやすい理由とともに、このテストケースを `xfail <https://docs.pytest.org/en/latest/how-to/skipping.html#xfail-mark-test-functions-as-expected-to-fail>`__ マーカーでマークできます。

.. attention::

    文字列条件の使用は避けてください。たとえば ``@pytest.mark.xfail('config.getvalue("target") == "esp32s2"', ...)`` です。この条件は、与えられたパラメータ化テストインスタンスについて解決された実際のターゲットではなく、セッションレベルの CLI ``--target`` オプションに対して評価されるため、同じテストが複数のターゲットでパラメータ化されているときに黙って不一致になり、信頼できない結果を生むことがあります。

    代わりに、``idf_parametrize`` に渡す特定のパラメータ化値へ ``xfail`` マーカーを直接付けてください （:ref:`異なる実行環境で同じアプリを使う <pytest-same-app-different-running-environments>` を参照）。そうすれば、マーカーは収集時にその値へ結び付きます。

このコード例は :idf_file:`pytest_panic.py <tools/test_apps/system/panic/panic_base/pytest_panic.py>` から取ったものです。

.. code-block:: python

    @pytest.mark.generic
    @idf_parametrize(
        'config,target,markers',
        [
            (
                'memprot_esp32s2',
                'esp32s2',
                pytest.mark.xfail(reason='Incorrect panic reason may be observed', run=False),
            ),
            ('memprot_esp32c3', 'esp32c3'),
        ],
        indirect=['config', 'target'],
    )
    def test_cache_error(dut: PanicTestDut, test_func_name: str) -> None:

このマーカーは、テストが ESP32-S2 で既知の失敗であることを意味します。

テストが常に単一のターゲットだけでパラメータ化される場合は曖昧さがないため、代わりに無条件の ``@pytest.mark.xfail(reason=..., run=False)`` を使えます。

夜間実行のテストケースをマークする
----------------------------------

一部のテストケースは、ランナーが不足しているため、夜間実行パイプラインでのみ起動されます。

.. code-block:: python

    @pytest.mark.nightly_run

このマーカーは、テストケースが環境変数 ``NIGHTLY_RUN`` または ``INCLUDE_NIGHTLY_RUN`` があるときだけ実行されることを意味します。

CI で一時的に無効にしたテストをマークする
-----------------------------------------

.. warning::

    ``temp_skip_ci`` と ``temp_skip`` のマーカーは非推奨です。代わりに ``idf-ci`` が提供する ``disable_test`` マーカーを使ってください。詳細は `移行ガイド <https://docs.espressif.com/projects/idf-ci/en/latest/guides/pytest-markers.html#migrating-from-temp-skip-and-temp-skip-ci>`__ を参照してください。

ローカルでは通る一部のテストケースは、ランナーが不足しているため、CI で一時的に無効にする必要があるかもしれません。

非推奨の方法:

.. code-block:: python

    @pytest.mark.temp_skip_ci(targets=['esp32', 'esp32s2'], reason='lack of runners')

このマーカーは、テストケースがローカルでは ``pytest --target esp32`` でまだ実行できるが、CI では実行されないことを意味します。

推奨の方法:

.. code-block:: python

    @pytest.mark.disable_test(targets=['esp32', 'esp32s2'], reason='lack of runners')

``disable_test`` マーカーが効くのは CI だけです。ローカルでは、テストケースは引き続き ``pytest --target esp32`` で実行できます。そのため、``disable_test`` は ``temp_skip_ci`` と ``temp_skip`` の両方を置き換えます。

ターゲットのほかに、``disable_test`` は sdkconfig 名（``configs``）と、`esp-bool-parser <https://github.com/espressif/esp-bool-parser>`_ で評価する真偽式でも絞り込めます。適用されるのは最も近い ``disable_test`` マーカーだけなので、同じテストケースに複数の ``temp_skip`` / ``temp_skip_ci`` マーカーがある場合は、1 つにまとめる必要があります。詳細は `disable_test のドキュメント <https://docs.espressif.com/projects/idf-ci/en/latest/guides/pytest-markers.html#disable-test>`__ を参照してください。

新しいマーカーを追加する
------------------------

現在、カスタムマーカーは 2 種類使っています。ターゲットマーカーは、テストケースがどのターゲットチップをサポートするかを示し、env マーカーは、テストケースを対応するタグを持つ CI ランナーへ割り当てるべきことを指定します。

:idf_file:`pytest.ini` の下に 1 行追加することで、新しいマーカーを追加できます。テスト環境の種類を指定するマーカーなら、``env_markers`` 節へ追加すべきです。そうでなければ、``markers`` 節へ追加すべきです。構文は ``<marker_name>: <marker_description>`` であるべきです。

バイナリの自動書き込みをスキップする
------------------------------------

テストスクリプトをデバッグしているときは、毎回のバイナリ自動書き込みをスキップすると便利です。

これを行うには、``--skip-autoflash y`` 付きで pytest を呼び出せます。

統計を記録する
--------------

テストの実行中に、性能テストの統計のような統計を記録する必要があるかもしれません。

テストスクリプトで `record_xml_attribute <https://docs.pytest.org/en/latest/how-to/output.html?highlight=junit#record-xml-attribute>`__ fixture を使えます。統計は JUnit レポートの属性として記録されます。

ログシステム
------------

テストケースの実行中に、追加のログ行を入れる必要があるかもしれません。

これを行うには `Python の logging モジュール <https://docs.python.org/3/library/logging.html>`__ を使えます。

fixture として提供されるログ関数をいくつか示します。

``log_performance``
^^^^^^^^^^^^^^^^^^^

.. code-block:: python

    def test_hello_world(
        dut: IdfDut,
        log_performance: Callable[[str, object], None],
    ) -> None:
        log_performance('test', 1)


上の例は、あらかじめ定義された形式 ``[performance][test]: 1`` で性能項目をログし、``--junitxml <filepath>`` が指定されている場合は JUnit レポートの ``properties`` タグの下に記録します。JUnit のテストケースノードは次のようになります。

.. code-block:: html

    <testcase classname="examples.get-started.hello_world.pytest_hello_world" file="examples/get-started/hello_world/pytest_hello_world.py" line="13" name="esp32.default.test_hello_world" time="8.389">
        <properties>
            <property name="test" value="1"/>
        </properties>
    </testcase>

``check_performance``
^^^^^^^^^^^^^^^^^^^^^

性能項目をログし、値が有効範囲内かを確認するための C マクロ ``TEST_PERFORMANCE_LESS_THAN`` と ``TEST_PERFORMANCE_GREATER_THAN`` を提供しています。性能項目の値が C コードでは測定できないことがあるため、同じ目的の Python 関数も提供しています。Python 関数は、異なる ``#ifdef`` ブロックの下にある同じ性能項目のしきい値をうまく認識できないため、C マクロを使う方法が推奨であることに注意してください。

.. code-block:: python

    def test_hello_world(
        dut: IdfDut,
        check_performance: Callable[[str, float, str], None],
    ) -> None:
        check_performance('RSA_2048KEY_PUBLIC_OP', 123, 'esp32')
        check_performance('RSA_2048KEY_PUBLIC_OP', 19001, 'esp32')

上の例は、まずコンポーネント固有の性能ヘッダーファイル （たとえば ADC の性能テストでは :idf_file:`components/esp_adc/test_apps/adc/include/adc_performance.h` ） から性能項目 ``RSA_2048KEY_PUBLIC_OP`` のしきい値を取得し、そのあと値が最小制限に達したか、最大制限を超えたかを確認します。

``IDF_PERFORMANCE_MAX_RSA_2048KEY_PUBLIC_OP`` の値が 19000 だと仮定します。すると、最初の ``check_performance`` 行は通り、2 行目は警告 ``[Performance] RSA_2048KEY_PUBLIC_OP value is 19001, doesn\'t meet pass standard 19000.0`` で失敗します。

さらに読む
==========

-  `pytest のドキュメント <https://docs.pytest.org/en/stable/>`_
-  `pytest-embedded のドキュメント <https://docs.espressif.com/projects/pytest-embedded/en/latest/>`_
