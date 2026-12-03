.. _project-configuration-guide:

プロジェクト構成ガイド
======================

:link_to_translation:`en:[English]`

本ガイドでは、ESP-IDF におけるプロジェクト構成の次の 3 つの側面を説明します。

- 構成の編集方法（``idf.py menuconfig`` およびプラグイン経由の構成）
- 既定値とユーザー設定値の違い
- C コードと CMake での構成値の使い方
- プロジェクト向けの新しい構成オプションの定義方法
- 構成レポートとは何か、およびその読み方

.. _project-configuration-menu:

構成の編集
----------

:ref:`configuration-overview` で述べたように、構成オプションに**現在割り当てられている値**は ``sdkconfig`` ファイルに格納されます。このファイルは手動で編集すべきではありません。構成オプション間に関係があり、手動編集で壊れる可能性があるためです。代わりに ``idf.py menuconfig`` コマンド（または使用する特定の IDE に応じた代替手段）を使うべきです。

ユーザーが ``Kconfig`` ファイルで設定された構成オプションの既定値を再定義したい場合、``sdkconfig.defaults`` ファイルを使えます。そこで設定した値は ``Kconfig`` ファイルの値を上書きしますが、ユーザーは ``idf.py menuconfig`` から変更できます。構成オプションのユーザー設定値は ``sdkconfig`` ファイルに格納され、``sdkconfig.defaults`` は変更されません。

プロジェクトを構成する方法は、使用する IDE によって複数あります。最も一般的なのは ``idf.py menuconfig`` コマンドです。このコマンドは TUI（テキストベースのユーザーインターフェース）を開き、ユーザーが構成オプションを設定できます。構成は ``sdkconfig`` ファイルに保存されます。代替として IDE プラグインも使えます。

使用するツールに関係なく、構成値は次の順序で読み込まれます。既定では、同じ構成オプションの既定値は、後のステップの**既定値およびユーザー設定値の両方**によって上書きされます。ユーザー設定値は、後のステップの**他のユーザー設定値**だけによって上書きできます。これらのステップは自動で行われ、動作を説明するためにここで記述しています。

1. ``Kconfig`` 既定ファイルが、それらの関係とともに読み込まれます。
2. ``sdkconfig.defaults`` ファイルが見つかれば、そこからユーザー設定値が読み込まれます（``sdkconfig.defaults`` がユーザー設定値を格納する理由については下記の注記を参照）。
3. ``sdkconfig`` ファイルが存在すれば読み込まれます。次に何が起こるかは ``sdkconfig`` の値が既定かどうかによります。
    a. ``sdkconfig`` の値が既定で、かつ:
        - ``sdkconfig.defaults`` が既に当該構成オプションを設定している場合、``sdkconfig.defaults`` の値が使われます（``sdkconfig.defaults`` の値はユーザー設定とみなされます）。詳細は下記の注記を参照。
        - それ以外の場合、``sdkconfig`` の既定値が ``Kconfig`` の既定値と同じかどうかが確認されます。異なれば情報ステートメントが出力されます。いずれの場合も、既定では ``sdkconfig`` の既定値が使われます。詳細は :ref:`default-values-in-kconfig` セクションを参照。
    b. 値が既定でない場合、自動的に使用されます。

構成が保存されると、``sdkconfig`` ファイルの値のほか、``sdkconfig.h``、``sdkconfig.cmake``、``sdkconfig.json`` の値も更新されます。

.. note::

    名前にもかかわらず、``sdkconfig.defaults`` ファイルには構成オプションの既定値ではなく、ユーザーが設定した値が含まれます。この文脈の ``defaults`` は、``Kconfig`` ファイルで定義された構成オプションの既定値ではなく、与えられたプロジェクトの初期値を指します。


``idf.py menuconfig`` による構成
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ターミナルまたはコマンドラインで ``idf.py menuconfig`` を使うのが、最もシステムおよび IDE に依存しない構成方法です。このコマンドは TUI（テキストベースのユーザーインターフェース）を開き、ユーザーが構成オプションを設定できます。矢印キーでナビゲーションし、他のホットキーはウィンドウ下部に説明されています。

.. image:: /../_static/menuconfig-screen.png


Visual Studio Code 用 ESP-IDF プラグインによる構成
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Visual Studio Code 用 ESP-IDF プラグインをインストールした後は、拡張機能ドキュメントの `Project Configuration Editor <https://docs.espressif.com/projects/vscode-esp-idf-extension/en/latest/additionalfeatures/project-configuration.html>`_ セクションを参照してください。

ESP-IDE による構成
^^^^^^^^^^^^^^^^^^

`Eclipse IDE 用プラグイン <https://github.com/espressif/idf-eclipse-plugin/blob/master/README.md#Installation>`_ も提供しています。プロジェクト構成を編集するには、`SDK 構成に関するドキュメント <https://github.com/espressif/idf-eclipse-plugin/blob/master/README.md#sdk-configuration-editor>`_ に従ってください。

.. note::

    別の IDE／プラグインを使っている場合は、その IDE／プラグインのドキュメントを参照するか、コマンドラインの ``idf.py menuconfig`` を使用してください。

.. _default-values-in-kconfig:

既定値の扱い
^^^^^^^^^^^^

構成オプションには **既定値** と **ユーザー設定値** の 2 種類の値があります。既定値は ``Kconfig`` ファイルで定義され、構成システム（例: 初回ビルド時）が自動設定します。ユーザー設定値は ``idf.py menuconfig`` などの構成ツール（または ``sdkconfig.defaults`` ファイル）でユーザーが手動設定した値です。

ユーザーは ``idf.py menuconfig`` ツールなどで任意の構成オプションの値を変更できます。その場合、値は **ユーザー設定** と呼ばれます。ユーザー設定値を削除し、構成システムに当該構成オプションの既定値を決定させたい場合、``menuconfig`` ウィンドウでショートカット **R** （復元）を使えます。

.. warning::

    構成オプションの既定値は現在の値に「固定」されていません。与えられた構成オプションの現在の既定値の条件の妥当性が変わると、構成システムは当該構成オプションの値を自動更新します。

    次の Kconfig ファイルを想像してください。

    .. code-block:: kconfig

        config DEPENDENT
            int "Dependent option"
            default 1 if CONDITION
            default 0 if !CONDITION

        config CONDITION
            bool "Condition option"
            default y

    ``DEPENDENT`` 構成オプションが既定値を持っている間（ユーザーが手動設定していない間）、ユーザーが構成ツールで ``CONDITION`` オプションを ``n`` に設定すると、``DEPENDENT`` オプションは自動的に ``0`` に変わります。ユーザーが ``CONDITION`` を再び ``y`` に戻すと、``DEPENDENT`` は自動的に ``1`` に変わります。ユーザーが ``DEPENDENT`` の値を手動設定すると、``CONDITION`` が変わってもそれ以上変わりません。ユーザーは構成ツールで **R** を押して ``DEPENDENT`` の既定値を復元できます。

構成が保存されると、``sdkconfig`` ファイルの値のほか、``sdkconfig.h``、``sdkconfig.cmake``、``sdkconfig.json`` の値も更新されます。

本セクションの冒頭で述べたように、既定値は ``Kconfig`` ファイルに由来します。構成に成功すると、それらは ``sdkconfig`` ファイルに書き出されます。これにより既定値には 2 つの「種類」があります。

1. ``Kconfig`` ファイルの既定値（**Kconfig 既定値**）: 構成オプション定義で設定された既定値。``sdkconfig`` ファイルがないときに使用されます。
2. ``sdkconfig`` ファイルの既定値（**sdkconfig 既定値**）: ``sdkconfig`` ファイルで設定された既定値。``sdkconfig`` ファイルが作成されると、``Kconfig`` ファイルの既定値がコピーされます。``sdkconfig`` が既に存在して読み込まれるだけの場合、構成システムは ``sdkconfig`` の既定値が ``Kconfig`` の既定値と一致するかを確認しますが、自動更新はしません。

``sdkconfig`` ファイルを読み込むとき（例: ``idf.py menuconfig`` 実行時）、構成システムは ``sdkconfig`` の既定値が ``Kconfig`` ファイルの既定値と一致するかを確認します。多くの場合、``Kconfig`` 既定値と ``sdkconfig`` 既定値は同じです。ただし両者が異なる状況があり得ます。典型的には ``Kconfig`` の値が変更された ESP-IDF またはコンポーネントのバージョン間の切り替え、または誰かが ``sdkconfig`` を手動編集した場合です。

``Kconfig`` 既定値が ``sdkconfig`` 既定値と異なる場合、情報ステートメントがユーザーに通知します。ビルドの再現性のため、``sdkconfig`` 既定値が使われます。ユーザーが ``Kconfig`` 既定値を使いたい場合は ``idf.py refresh-config --policy=<POLICY>`` を実行できます。``<POLICY>`` は次のとおりです。

* ``sdkconfig``: ``sdkconfig`` 既定値を使用します。これが既定の動作です。
* ``interactive``: 各ケースで ``Kconfig`` 既定値を使うか ``sdkconfig`` 既定値を維持するかユーザーに尋ねます。
* ``kconfig``: ``Kconfig`` 既定値を使用します。

.. _configs-in-C-Cmake:

C コードと CMake で構成変数を使う方法
-------------------------------------

構成が ``sdkconfig`` ファイルに保存されるとき、``sdkconfig.h`` や ``sdkconfig.cmake`` など複数形式でも保存されます。これらのファイルの値は C コードと CMake スクリプトで使えます。

C コードでの構成オプション使用例:

.. code-block:: c

    // Contents of sdkconfig.h file (generated automatically, it should NOT be changed manually)
    //(...)
    #define CONFIG_USE_WARP 1
    #define CONFIG_WARP_SPEED 42
    //(...)

.. code-block:: c

    // Contents of C code file
    #include "sdkconfig.h"
    (...)
    #if CONFIG_USE_WARP
        set_warp_speed(CONFIG_WARP_SPEED);
    #else
        set_warp_speed(0);
    #endif

CMake スクリプトでの構成オプション使用例:

.. code-block:: cmake

    # Contents of sdkconfig.cmake file (generated automatically, it should NOT be changed manually)
    #(...)
    set(CONFIG_USE_WARP 1)
    set(CONFIG_WARP_SPEED 42)
    #(...)

.. code-block:: cmake

        # Contents of CMakeLists.txt file
        #(...)
        if(CONFIG_USE_WARP)
            set(WARP_SPEED ${CONFIG_WARP_SPEED})
        else()
            set(WARP_SPEED 0)
        endif()
        #(...)

.. _project-wide-config-options:

プロジェクト向けの新しい構成オプションの定義
--------------------------------------------

一部のアプリケーションは非常に複雑で多数の構成オプションを要します。そのような場合、プロジェクト向けに新しい構成オプションを定義すると有用です。コンポーネントと同様に、アプリケーションは独自の構成オプションを持てます。これらはプロジェクトの ``main`` フォルダ内の ``Kconfig`` または ``Kconfig.projbuild`` ファイルで定義されます。手順は :ref:`コンポーネント向けの新しい構成オプション定義 <component-configuration-guide>` と同じですが、``Kconfig`` または ``Kconfig.projbuild`` ファイルの**場所**だけが異なります（ルートフォルダの代わりに ``main``）。


.. _configuration-report:

構成レポート
------------

構成レポートは、プロジェクトの構成上の問題（存在する場合）の統一的な概要を提供する半構造化テキストです。プロジェクト構成に関連するすべてのメッセージ、警告、エラーを集約し、構成関連の問題のデバッグを支援します。このレポートは、プロジェクト構成が（再）構築されるたびにコンソールに自動出力されます。典型的にはプロジェクトの初回ビルド時、または ``idf.py menuconfig`` 実行時です。

構成レポートは、一般情報（パーサーバージョン、詳細度、ステータス）を含むヘッダーと、0 個以上のレポート領域で構成されます。各レポート領域は特定の問題に関連するメッセージをグループ化します。より詳細な出力には、ビルドまたは ``idf.py menuconfig`` の前に環境変数 ``KCONFIG_REPORT_VERBOSITY`` を ``verbose`` に設定してください。

構成レポートの例（実際の出力は色付き）:

.. code-block:: console

    Configuration report
    --------------------
    Parser Version: 1
    Verbosity: default
    Status: Finished with notifications

    Multiple Symbol/Choice Definitions
    ----------------------------------

    SYMBOL_NAME
        path/to/first/Kconfig_with_definition:line_number
        path/to/second/Kconfig_with_definition:line_number

    ANOTHER_SYMBOL_NAME
        another/path/to/first/Kconfig_with_definition:line_number
        another/path/to/second/Kconfig_with_definition:line_number

JSON 形式で構成レポートを生成する方法
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

構成レポートは ``idf.py config-report`` コマンドで JSON 形式に生成できます。このコマンドは ``build/config`` ディレクトリに ``kconfig_parse_report.json`` という名前でプロジェクト構成レポートの JSON ファイルを生成します。

.. code-block:: console

    idf.py config-report

.. warning::

    JSON ファイルの構造は実験段階であり、将来変更される可能性があります。

JSON ファイルには ``header`` と ``areas`` の 2 つの主要セクションがあります。

* ``header``: 構成レポートの一般情報（レポート種別、Kconfig パーサーバージョン、詳細度、ステータス、ユニークシンボル数、既定ポリシー）を含みます。
* ``areas``: レポート領域の一覧を含みます。各領域には、特定領域（例: 複数箇所で定義された構成オプションなど）に関連するエラー、警告、情報メッセージが含まれます。領域の完全な一覧は `esp-idf-kconfig ドキュメント <https://docs.espressif.com/projects/esp-idf-kconfig/en/latest/kconfiglib/configuration-report.html>`_ で定義されています。

JSON ファイルの例:

.. code-block:: json

    {
        "header": {
            "report_type": "kconfig",
            "parser_version": "1",
            "verbosity": "default",
            "status": "Finished with notifications",
            "number_of_unique_symbols": 100,
            "defaults_policy": "sdkconfig"
        },
        "areas": [
            {
                "title": "Multiple Symbol/Choice Definitions",
                "severity": "Info",
                "data": {
                    "EXAMPLE_SYMBOL_NAME": [
                        "path/to/Kconfig:42",
                        "path/to/another/Kconfig:32"
                    ]
                }
            }
        ]
    }

.. note::

    構成レポートの詳細情報は `esp-idf-kconfig ドキュメント <https://docs.espressif.com/projects/esp-idf-kconfig/en/latest/kconfiglib/configuration-report.html>`_ にあります。
