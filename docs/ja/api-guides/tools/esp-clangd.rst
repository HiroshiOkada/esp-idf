**************************************
IDF アプリケーションでの Clangd の利用
**************************************

:link_to_translation:`en:[English]`

Clangd は IDE やエディタで C/C++ コードをナビゲート・補完するための言語サーバーです。本ガイドでは、クロスコンパイルや組み込み開発向けにエディタで clangd を使う方法を説明します。ESP-Clangd は clangd の軽微なパッチ版です。パッチによりカスタム設定ファイルがサポートされ、後述の `ESP-Clangd Custom Configuration`_ で説明します。

組み込みプロジェクト向けの調整
==============================

PC 上のネイティブ開発では通常、追加設定は不要です。組み込みやクロスコンパイルでは、プロジェクト・コンパイラ・ターゲットに応じた特別な設定が多く、標準設定では動作しないことが多いです。

以下の設定は IDF アプリケーションコードおよび一般的な組み込みプロジェクトで重要です。「重要」ブロックには IDF コード向けの推奨設定があります。

コンパイルデータベース
----------------------

Clangd はコンパイルデータベース ``compile_commands.json`` からプロジェクトコードの解析に必要な情報を取得します。``command`` エントリからコンパイラパス、ターゲット triple などを読み取ります。ビルドシステムが ``compile_commands.json`` を生成できます。Clangd は既定の場所を検索します（詳細は `Project setup <https://clangd.llvm.org/installation#project-setup>`__）。

それ以外の場合は、``CompileFlags: CompilationDatabase`` でデータベースを含むディレクトリを指定する必要があります（`CompilationDatabase <https://clangd.llvm.org/config.html#compilationdatabase>`__。``None`` と ``Ancestors`` はキーワードです）。

.. important::

    IDF アプリケーションは CMake でビルドされ、``build/`` ディレクトリ（``<project>/build/compile_commands.json``）にコンパイルデータベースを生成します。これは clangd の既定の場所のため、追加設定は不要です。

複数の ``compile_commands.json`` データベース
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

プロジェクトやビルドシステムは、コプロセッサコードなどサブディレクトリごとに複数の ``compile_commands.json`` を使うことがあります。この場合、Project Configuration の ``.clangd`` ファイルに Fragments を追加し、``If: PathMatch`` でパスをマッチさせ、フラグメントごとに別の ``CompileFlags: CompilationDatabase`` を設定します（`Loading and combining fragments <https://clangd.llvm.org/config.html#loading-and-combining-fragments>`__）。

.. important::

    IDF アプリケーションの ULP コプロセッサ C コードには、次の設定を含む ``<project>/.clangd`` を追加してください。

    .. code-block:: yaml

        ---
        If:
          PathMatch: main/ulp/.*
        CompileFlags:
          CompilationDatabase: build/esp-idf/main/ulp_main

    ``---`` は Fragment 構文の一部です。パスは ``.clangd`` の位置からの相対パスです。``main/ulp/`` には ULP コプロセッサ用 C コードがあります。``build/esp-idf/main/ulp_main`` にはビルドシステムが ULP コード用に生成した ``compile_commands.json`` があります。

外部コンパイラの許可
--------------------

組み込みプロジェクトでは、clangd 起動時に ``--query-driver=...`` コマンドライン引数を渡します。この許可リスト引数は ``compile_commands.json`` と連携し、``command`` エントリに現れる外部コンパイラにマッチするグロブパターンを指定し、clangd が安全に実行できるコンパイラを示します。Clangd はマッチしたコンパイラを実行してシステムインクルードパスと組み込みヘッダを取得します。

.. important::

    IDF アプリケーションでは、多くのクロスコンパイルプロジェクトと同様、次の単純な引数を clangd に渡します。

    .. code-block:: yaml

        --query-driver=**


コンパイラオプションのフィルタ
------------------------------

Clangd の内部コンパイラフロントエンドは、コンパイルデータベース各エントリの ``command`` フィールドのオプションで起動されます。ビルドシステムが clangd が認識しないオプションを使う場合があります。``CompileFlags: Add[]`` と ``CompileFlags: Remove[]`` でそのようなオプションをフィルタできます。

.. important::

    既定では IDF アプリケーションは ``IDF_TOOLCHAIN=gcc`` で構成されるため、一部の GCC 固有オプションは無視すべきです。簡略化のため、AST に影響しないコード生成オプションをすべて削除します。

    .. code-block:: yaml

        CompileFlags:
          Remove: [-m*, -f*]

    ``IDF_TOOLCHAIN=clang`` でビルドする IDF アプリケーションではフィルタは不要です。


組み込みヘッダ
----------------

組み込みヘッダ（リソースヘッダとも呼ばれます）はコンパイラが提供します。これは標準ライブラリヘッダとは異なります。``stddef.h`` や ``stdbool.h`` などが含まれます。

Clangd は既定セットを同梱しますが、ターゲットにより近づけるにはクロスコンパイルツールチェーンの組み込みヘッダを使ってください。``CompileFlags: BuiltinHeaders: QueryDriver`` を設定すると、コンパイルデータベースに従って clangd がそれらを見つけます（詳細は `BuiltinHeaders <https://clangd.llvm.org/config.html#builtinheaders>`__）。適切な ``--query-driver=`` 引数も設定してください。

.. important::

    IDF アプリケーションで Espressif ツールチェーンの組み込みヘッダを使うには、次のオプションを設定します。

    .. code-block:: yaml

        CompileFlags:
          BuiltinHeaders: QueryDriver


Clangd の設定
================

clangd はコマンドライン引数、環境変数、設定ファイルで構成できます。利用できるオプションはこれらの仕組み間で完全には一致しませんが、一部は共有されます。

設定ファイルは複数スコープで利用できます（詳細は `Files <https://clangd.llvm.org/config.html#files>`__）。

プロジェクト設定ファイル
------------------------

ソースツリーに ``.clangd`` を置けます。同じディレクトリとそのサブディレクトリのソースに適用されます。Clangd は開いているファイルのすべての親ディレクトリで ``.clangd`` を検索します。

独自設定が必要なアプリケーションやライブラリにはプロジェクト設定を使います。

.. important::

    IDF および IDF アプリケーションコード向け推奨設定は :project_file:`tools/clangd-config.yaml` にあります。

ユーザー設定ファイル
--------------------

Clangd は開くすべてのファイルにグローバル（ユーザー）設定を適用します。ユーザー設定は次のとおりです。

- ``~/.config/clangd/config.yaml`` （Linux）
- ``C:\Users\user\AppData\Local\clangd\config.yaml`` （Windows）
- ``~/Library/Preferences/clangd/config.yaml`` （macOS）

共通設定をユーザー設定に置き、Fragments と Conditions でパスにマッチする設定を指定できます（詳細は `If <https://clangd.llvm.org/config.html#if>`__）。

.. _ESP-Clangd Custom Configuration:

ESP-Clangd のカスタム設定
-------------------------

ESP-Clangd はコマンドライン引数 ``--custom-config-file=<path/to/yaml>`` を追加します。カスタム設定は開いているファイルの場所に関係なく適用されるため、ユーザー設定と混ぜずにプロジェクト群（例：特定チップ向け）ごとに別設定を使えます。

カスタム設定はユーザー設定およびプロジェクト設定より優先されます。``CompileFlags: Remove[]`` など集合型パラメータはすべてのスコープでマージされます。

.. important::

    IDF アプリケーションでは、エディタワークスペースから clangd を起動する際に :project_file:`tools/clangd-config.yaml` へのフルパスを渡してください::

        <path/to/tools>/esp-clangd/bin/clangd --custom-config-file=<path/to/IDF>/tools/clangd-config.yaml ...

VS Code の例
=============

ESP-IDF は、通常の EIM または ``idf_tools.py`` インストール時に他のツールとともに ESP-Clangd を自動インストールします。

``<project>/.vscode/settings.json`` の次のスニペットは VS Code の設定例です。お使いのエディタや IDE に合わせて調整してください。

.. code-block:: json

    {
        "clangd.path": "${env:HOME}/.espressif/tools/esp-clangd/esp-22.1.4_20260825/esp-clangd/bin/clangd",
        "clangd.arguments": [
            "--custom-config-file=${env:HOME}/Path/To/IDF/tools/clangd-config.yaml",
            "--query-driver=**",
            "--log=verbose"
        ]
    }

ESP-IDF に同梱されている :project_file:`tools/clangd-config.yaml` は次のとおりです。

.. literalinclude:: ../../../../tools/clangd-config.yaml
    :language: yaml
