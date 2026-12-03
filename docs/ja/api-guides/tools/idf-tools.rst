ダウンロード可能な IDF ツール
==============================

:link_to_translation:`en:[English]`

ESP-IDF のビルドプロセスは、クロスコンパイラツールチェーン、CMake ビルドシステムなど、多くのツールに依存しています。

必要なバージョンのツールが利用できる場合は、OS 固有のパッケージマネージャー（apt、yum、brew など）でツールをインストールする方法が推奨されます。これは :doc:`はじめに <../../get-started/index>` にも反映されています。たとえば Linux と macOS では、CMake を OS のパッケージマネージャーでインストールすることを推奨します。

ただし、ESP-IDF 専用で OS のパッケージリポジトリにはないツールもあります。さらに ESP-IDF のバージョンごとに、正しく動作するために必要なツールのバージョンが異なります。この 2 点を解決するため、ESP-IDF では正しいツールバージョンをダウンロード・インストールし、環境をそれに合わせて設定するスクリプト群を提供しています。

以降の説明では、これらダウンロード可能なツールを単に「ツール」と呼びます。ESP-IDF で使われるその他の種類のツールは次のとおりです。

* ``idf.py`` など ESP-IDF に同梱されている Python スクリプト
* PyPI からインストールする Python パッケージ

次の節ではインストール方法を説明し、各プラットフォームにインストールされるツールの一覧を示します。

.. note::

    このドキュメントは、インストールをカスタマイズしたい上級ユーザー、インストール手順を理解したいユーザー、ESP-IDF 開発者向けです。

    ツールのインストール手順をお探しの場合は、:doc:`はじめに <../../get-started/index>` を参照してください。


ツールのメタデータファイル
--------------------------

各プラットフォームに必要なツールとそのバージョンの一覧は :idf_file:`tools/tools.json` にあります。このファイルのスキーマは :idf_file:`tools/tools_schema.json` で定義されています。

このファイルは、ツールのインストールや環境変数の設定時に :idf_file:`tools/idf_tools.py` スクリプトが使用します。

.. _idf-tools-path:

ツールのインストールディレクトリ
--------------------------------

環境変数 ``IDF_TOOLS_PATH`` は、ツールをダウンロードしてインストールする場所を指定します。未設定の場合、Linux と macOS では既定で ``$HOME/.espressif``、Windows では ``%USER_PROFILE%\.espressif`` になります。

``IDF_TOOLS_PATH`` ディレクトリ内で、ツールのインストールスクリプトは次のディレクトリとファイルを作成します。

- ``dist`` — ツールのアーカイブをダウンロードする場所です。
- ``tools`` — ツールを展開する場所です。ツールは ``tools/TOOL_NAME/VERSION/`` というサブディレクトリに展開されます。この構成により、ツールの異なるバージョンを並行してインストールできます。
- ``idf-env.json`` — ターゲットや機能などのユーザーインストールオプションがこのファイルに保存されます。ターゲットはツールをインストールし最新に保つチップターゲットの選択です。機能はインストールすべき Python パッケージセットを決めます。これらのオプションは後述します。
- ``python_env`` — ツールとは直接関係ありません。仮想 Python 環境がサブディレクトリにインストールされます。環境変数 ``IDF_PYTHON_ENV_PATH`` を設定すれば、Python 環境ディレクトリは別の場所に置けます。

  - ``idf_version.txt`` — ``python_env`` 配下の各 Python 環境サブディレクトリ内にあり、その環境に対応する ESP-IDF バージョンを記録します。バージョンは ``5.3`` のような形式で ESP-IDF ``v5.3`` を表します。

- ``root_managed_components`` — グローバルにインストールされたコンポーネントを ``idf-component-manager`` が管理するディレクトリです。
- ``espidf.constraints.*.txt`` — 各 ESP-IDF リリースごとに 1 つ、Python パッケージのバージョン要件を含む制約ファイルです。

GitHub アセットのミラー
-----------------------

ツールインストーラがダウンロードするツールの多くは GitHub Release Assets で、GitHub 上のソフトウェアリリースに添付されたファイルです。

GitHub からのダウンロードにアクセスできない、または遅い場合は、GitHub アセット用ミラーを設定できます。

Espressif のダウンロードサーバーを使うには、環境変数 ``IDF_GITHUB_ASSETS`` を ``dl.espressif.com/github_assets`` に設定します。中国では ``dl.espressif.cn/github_assets`` の方が高速な場合があります。インストール処理が ``github.com`` からツールをダウンロードするとき、URL はこのサーバーを使うように書き換えられます。

``github.com`` のダウンロード URL 形式に合致する URL であれば、任意のミラーサーバーが使えます。インストール処理がダウンロードする GitHub アセット URL については、``https://github.com`` を ``https://${IDF_GITHUB_ASSETS}`` に置き換えます。

.. note::

    Espressif のダウンロードサーバーは現時点では GitHub のすべてをミラーしているわけではなく、一部リリースに添付されたアセットファイルと、一部リリースのソースアーカイブのみをミラーしています。

.. _idf-tools-py:

``idf_tools.py`` スクリプト
-----------------------------

ESP-IDF に同梱の :idf_file:`tools/idf_tools.py` スクリプトは次の機能を持ちます。

* ``install`` : ツールを ``${IDF_TOOLS_PATH}/dist`` にダウンロードし、``${IDF_TOOLS_PATH}/tools/TOOL_NAME/VERSION`` に展開します。

  ``install`` コマンドは ``TOOL_NAME`` または ``TOOL_NAME@VERSION`` 形式でインストールするツールのリストを受け付けます。``all`` を指定すると必須・オプションを含むすべてのツールをインストールします。引数なし、または ``required`` の場合は必須ツールのみをインストールします。

* ``download`` : ``install`` と似ていますが、ツールを展開しません。オプションの ``--platform`` 引数で特定プラットフォーム用のツールをダウンロードできます。

* ``export`` : インストールしたツールを使うために設定すべき環境変数を一覧表示します。多くのツールでは ``PATH`` 環境変数の設定で十分ですが、追加の環境変数が必要なツールもあります。

  環境変数は ``shell`` 形式または ``key-value`` 形式で出力でき、``--format`` パラメータで指定します。

  - ``export`` のオプションパラメータ:

    - ``--unset`` : 特定のグローバル変数を解除し、``export.{sh/fish}`` 呼び出し前の状態に環境を戻す文を生成します。
    - ``--add_paths_extras`` : ``$PATH`` に追加された ESP-IDF 関連の追加パスを ``${IDF_TOOLS_PATH}/esp-idf.json`` に記録し、アクティブな ESP-IDF 環境を無効化するときにグローバル変数を削除するのに使います。たとえば ``export.{sh/fish}`` スクリプト処理中に ``$PATH`` へ新しいパスが追加された場合、このオプションで ``${IDF_TOOLS_PATH}/esp-idf.json`` に保存します。

  - ``shell`` : シェルで評価できる出力を生成します。Linux と macOS では次のような出力になります。

    .. code-block:: none

        export PATH="/home/user/.espressif/tools/tool/v1.0.0/bin:$PATH"

    Windows では次のようになります。

    .. code-block:: none

        set "PATH=C:\Users\user\.espressif\tools\v1.0.0\bin;%PATH%"

    .. note::

        PowerShell 形式での環境変数のエクスポートは現時点ではサポートされていません。代わりに ``key-value`` 形式が使えます。

    シェルが対応していれば、このコマンドの出力で環境変数を更新できます。たとえば次のとおりです。

    .. code-block:: none

        eval $($IDF_PATH/tools/idf_tools.py export)

  - ``key-value`` : 他のスクリプトがパースしやすい ``VARIABLE=VALUE`` 形式で出力します。

    .. code-block:: none

        PATH=/home/user/.espressif/tools/tool/v1.0.0:$PATH

    この出力を消費するスクリプトは、出力内の ``$VAR`` または ``%VAR%`` パターンの展開を行う必要があります。

* ``list`` : 既知のツールバージョンを一覧表示し、インストール済みかどうかを示します。

  出力をカスタマイズするオプションがあります。

  - ``--outdated`` : ``IDF_TOOLS_PATH`` にインストールされているツールのうち、古いバージョンのみを一覧表示します。

* ``check`` : 各ツールについて、システム PATH と ``IDF_TOOLS_PATH`` の両方で利用可能かどうかを確認します。

* ``install-python-env`` : ``${IDF_TOOLS_PATH}/python_env``、または環境変数 ``IDF_PYTHON_ENV_PATH`` で指定したディレクトリに Python 仮想環境を作成し、必要な Python パッケージをそこにインストールします。仮想環境が既に存在する場合、``espidf.constraints.*.txt`` ファイルに従い、パッケージを最新バージョンに更新します。

  * オプションの ``--features`` 引数で、追加または削除する機能をカンマ区切りで指定できます。

    #. ``-`` で始まる機能は削除され、``+`` または符号なしの機能は追加されます。機能 ``XY`` を削除する構文は ``--features=-XY``、追加は ``--features=+XY`` または ``--features=XY`` です。同じ機能に対して削除と追加の両方を指定した場合、操作は行われません。

    #. 各機能について、要件ファイルが存在する必要があります。たとえば ``${IDF_PATH}/tools/requirements/requirements.XY.txt`` が存在し、インストールする Python パッケージのリストを含む場合、機能 ``XY`` は有効です。

    #. ビルド、フラッシュ、モニタ、コンソールデバッグなど ESP-IDF の中核機能を保証する必須の ``core`` 機能が 1 つあります。オプション機能は任意の数だけ定義できます。

    #. 選択された機能リストは ``idf-env.json`` に保存されます。

    #. 要件ファイルにはインストールしたい Python パッケージのリストと、https://dl.espressif.com からダウンロードされ ``${IDF_TOOLS_PATH}`` に保存される ``espidf.constraints.*.txt`` ファイル（特定の ESP-IDF バージョン向けのパッケージバージョン要件を含む）があります。

  .. note::

    **推奨はされませんが**、``--no-constraints`` 引数、または環境変数 ``IDF_PYTHON_CHECK_CONSTRAINTS`` を ``no`` に設定することで、制約ファイルのダウンロードと使用を無効にできます。

* ``check-python-dependencies`` : 必要な Python パッケージがすべてインストールされているか確認します。``idf-env.json`` の機能リストで選択された ``${IDF_PATH}/tools/requirements/requirements.*.txt`` のパッケージが、``espidf.constraints.*.txt`` で指定されたバージョンと照合されます。

  .. note::

    制約ファイルは ``install-python-env`` コマンドでダウンロードされます。``install-python-env`` と同様、``--no-constraints`` 引数、または環境変数 ``IDF_PYTHON_CHECK_CONSTRAINTS`` を ``no`` に設定して制約ファイルの使用を無効にできます。

* ``uninstall`` : 現在アクティブな ESP-IDF バージョンで使われていないツールを表示し、削除します。

  - ``--dry-run`` : インストール済みの未使用ツールを表示します。
  - ``--remove-archives`` : さらに、以前ダウンロードしたインストールパッケージの古いバージョンをすべて削除します。

.. _idf-tools-install:

インストールスクリプト
----------------------

ESP-IDF リポジトリのルートに、ツールインストールを支援するシェル向けのユーザー向けインストールスクリプトがあります。

* Windows コマンドプロンプト用 ``install.bat``
* PowerShell 用 ``install.ps1``
* Bash 用 ``install.sh``
* Fish 用 ``install.fish``

これらは ``IDF_TOOLS_PATH`` にツールをダウンロード・インストールするほか、Python 仮想環境を準備し、必要なパッケージをその環境にインストールします。

スクリプトは任意で、チップターゲットのカンマ区切りリストと、機能有効化用の ``--enable-*`` 引数を受け付けます。これらの引数は ``idf_tools.py`` に渡され、``idf-env.json`` に保存されます。そのため、チップターゲットと機能は段階的に有効にできます。

全チップターゲット用のツールをインストールするには、オプション引数なしで ``idf_tools.py install --targets=all`` を実行します。同様に、ESP-IDF 中核機能用の Python パッケージは ``idf_tools.py install-python-env --features=core`` でインストールします。

特定チップターゲット用のみインストールすることもできます。たとえば ``install.sh esp32`` は ESP32 用のツールのみをインストールします。例は :ref:`手順 3. ツールのセットアップ <get-started-set-up-tools-legacy>` を参照してください。

``install.sh --enable-XY`` は機能 ``XY`` を有効にします（``idf_tools.py install-python-env --features=core,XY`` を実行）。

.. _idf-tools-export:

エクスポートスクリプト
----------------------

インストールしたツールはユーザーまたはシステムの ``PATH`` 環境変数に恒久的に追加されないため、コマンドラインで使うには追加の手順が必要です。次のスクリプトは現在のシェルの環境変数を変更し、正しいバージョンのツールを利用可能にします。

* Windows コマンドプロンプト用 ``export.bat``
* PowerShell 用 ``export.ps1``
* Bash 用 ``export.sh``
* Fish 用 ``export.fish``

.. note::

    Bash でシェル環境を変更するには、``export.sh`` を ``. ./export.sh`` のようにソースする必要があります。先頭のドットとスペースを含めてください。

    ``export.sh`` は Bash、Zsh、sh、dash など様々なシェルで使えます。Bash または Zsh では任意のパスから実行でき（例: ``. ./<<some_path>>/export.sh``）、``IDF_PATH`` を自動検出します。それ以外のシェルでは ``IDF_PATH`` を正しく見つけるため、ESP-IDF ディレクトリから実行する必要があります（``. ./export.sh``）。

activate.py
~~~~~~~~~~~

環境セットアップは、基盤となる ``tools/activate.py`` Python スクリプトが担当します。このスクリプトは必要な準備とチェックを行い、一時ファイルを生成し、エクスポートスクリプトがそれをソースします。

``activate.py`` はスタンドアロンコマンドとしても動作します。実行すると ESP-IDF 環境を持つ新しい子シェルが起動し、利用後 ``exit`` で終了できます。子シェルを終了すると、最初にスクリプトを実行した親シェルに戻ります。

``activate.py`` の動作は ``--shell`` オプションなどで変更できます。利用可能なオプションは ``activate.py --help`` を参照してください。

.. note::

    Windows では ``activate.py`` は ``python activate.py`` で実行してください。新しいウィンドウがすぐ閉じるのではなく、現在のターミナルウィンドウで動作します。


その他のインストール方法
------------------------

環境によっては、``idf_tools.py`` により使いやすいラッパーが提供されます。

* :ref:`ESP-IDF Installation Manager <get-started-how-to-get-esp-idf>` がツールをダウンロード・インストールできます。内部ではインストーラが ``idf_tools.py`` を使用します。
* `ESP-IDF Eclipse Plugin <https://github.com/espressif/idf-eclipse-plugin/blob/master/README.md>`_ にはツールセットアップ用のメニュー項目があります。内部ではプラグインが ``idf_tools.py`` を呼び出します。
* `VSCode ESP-IDF Extension <https://github.com/espressif/vscode-esp-idf-extension/blob/master/docs/tutorial/install.md>`_ にはオンボーディングフローがあり、ツールのセットアップを支援します。拡張機能は ``idf_tools.py`` に直接依存しませんが、同じインストール方法を使います。

カスタムインストール
--------------------

上記の方法は ESP-IDF ユーザーに推奨されますが、ESP-IDF アプリケーションのビルドに必須ではありません。ESP-IDF ビルドシステムは、必要なツールがどこかにインストールされ ``PATH`` で利用可能であることを前提とします。

カスタムインストールを行う場合は、環境変数 ``ESP_IDF_VERSION`` を現在の ESP-IDF バージョンを反映する形式（``v5.3`` を表す ``5.3`` など）で設定してください。この変数はバージョン固有設定のために一部コンポーネントで必要で、標準インストールでは通常 ``idf_tools.py export`` スクリプトが設定します。

.. _idf-tools-uninstall:

ESP-IDF のアンインストール
---------------------------

ESP-IDF をアンインストールするには、インストール時に設定したツールと環境変数の両方を削除する必要があります。

* :ref:`ESP-IDF Installation Manager <get-started-how-to-get-esp-idf>` を使うユーザーは、GUI または CLI で ESP-IDF を削除できます。
* サポートされている :ref:`インストールスクリプト <idf-tools-install>` の実行で行ったインストールを削除するには、ダウンロード・インストールされたツールを含む :ref:`ツールのインストールディレクトリ <idf-tools-path>` ごと削除するだけです。:ref:`エクスポートスクリプト <idf-tools-export>` で設定した環境変数は永続的ではなく、新しい環境を開くと残りません。
* カスタムインストールの場合は、上記のツール削除に加え、ESP-IDF ツール用に変更した環境変数やシステム PATH（``IDF_PYTHON_ENV_PATH`` や ``IDF_TOOLS_PATH`` など）を手動で元に戻す必要がある場合があります。ツールを手動コピーした場合は、それらのファイルを追跡して手動削除する必要があります。
* `ESP-IDF Eclipse Plugin <https://github.com/espressif/idf-eclipse-plugin/blob/master/README.md>`_ や `VSCode ESP-IDF Extension <https://github.com/espressif/vscode-esp-idf-extension/blob/master/docs/tutorial/install.md>`_ などのプラグインをインストールした場合は、各コンポーネントのドキュメントに記載されたアンインストール手順に従ってください。

.. note::

  ESP-IDF ツールのアンインストールでは、プロジェクトファイルやコードは削除されません。作業を失わないよう、削除内容に注意してください。手順が不明な場合は、インストール手順に戻って確認してください。

  これらの手順は、本ドキュメントの手順に従ってツールをインストールした場合を想定しています。カスタムインストール方法を使った場合は、手順を適宜調整してください。

.. _idf-tools-list:

ESP-IDF ツール一覧
--------------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-tools.html>`_
