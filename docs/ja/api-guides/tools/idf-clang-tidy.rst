********************
IDF Clang-Tidy
********************

:link_to_translation:`en:[English]`

IDF Clang Tidy は `clang-tidy <https://clang.llvm.org/extra/clang-tidy/>`__ を用いて現在のアプリに静的解析を実行するツールです。

.. warning::

   この機能と依存するツールチェーンは開発中です。最終リリース前に破壊的変更がある可能性があります。

   現在サポートされているのは clang ベースのツールチェーンのみです。プロジェクト構成前に環境または CMake キャッシュで ``IDF_TOOLCHAIN=clang`` を設定して有効化する必要があります。

前提条件
=============

初めてこのツールを使う場合は、次の手順で準備してください。

#. ``idf_tools.py install esp-clang`` を実行して clang-tidy に必要なバイナリをインストールします

   .. note::

      このツールチェーンは開発中です。最終リリース後は手動インストールは不要になります。

#. エクスポートスクリプト（``export.sh`` / ``export.bat`` / ...）を再実行して環境変数を更新します。

追加コマンド
==============

``clang-check``
---------------

``idf.py clang-check`` を実行するとコンパイルデータベースを再生成し、現在のプロジェクトフォルダで ``clang-tidy`` を実行します。出力は ``<project_dir>/warnings.txt`` に書き込まれます。

``idf.py clang-check --help`` で全文ドキュメントを確認できます。

``clang-html-report``
---------------------

#. ``pip install codereport`` で追加依存をインストールします。
#. ``idf.py clang-html-report`` で ``warnings.txt`` に基づき ``<project_dir>/html_report`` に HTML レポートを生成します。ブラウザで ``<project_dir>/html_report/index.html`` を開いて確認してください。

バグ報告
==========

このツールは `espressif/clang-tidy-runner <https://github.com/espressif/clang-tidy-runner>`__ でホストされています。バグや機能要望は `Github issues <https://github.com/espressif/clang-tidy-runner/issues>`__ から報告してください。
