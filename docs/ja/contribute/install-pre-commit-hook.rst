ESP-IDF プロジェクトへの pre-commit フックのインストール
========================================================

:link_to_translation:`en:[English]`

``pre-commit`` のインストール
-----------------------------

``pip install pre-commit`` を実行します。

``pre-commit`` フックのインストール
-----------------------------------

1. ESP-IDF プロジェクトのディレクトリへ移動します。

2. ``pre-commit install --allow-missing-config -t pre-commit -t commit-msg`` を実行します。この方法でフックを入れると、``.pre-commit-config.yaml`` がないブランチでもコミットできます。

3. ``git commit`` コマンドを実行すると、pre-commit フックが自動で動きます。

``pre-commit`` フックのアンインストール
---------------------------------------

``pre-commit uninstall`` を実行します。

関連文書
--------

詳しい使い方は、pre-commit_ のドキュメントを参照してください。

.. _pre-commit: https://pre-commit.com/

Windows ユーザーによくある問題
------------------------------

``/usr/bin/env: python: Permission denied.``

    Git Bash を使っている場合は、``which python`` を実行して python 実行ファイルの場所を確認してください。

    実行ファイルが ``~/AppData/Local/Microsoft/WindowsApps/`` の下にある場合、それは Windows AppStore へのリンクであり、本物の実行ファイルではありません。

    Python を手動でインストールし、``PATH`` 環境変数を更新してください。

``USERPROFILE`` に ASCII 以外の文字が含まれている

    ``pre-commit`` のキャッシュのパスに ASCII 以外の文字があると、特定のフック用の環境を初期化するときに ``pre-commit`` が失敗することがあります。対処は、pre-commit を実行する前に ``PRE_COMMIT_HOME`` を、標準的な文字だけのパスに設定することです。

    - CMD: ``set PRE_COMMIT_HOME=C:\somepath\pre-commit``
    - PowerShell: ``$Env:PRE_COMMIT_HOME = "C:\somepath\pre-commit"``
    - git bash: ``export PRE_COMMIT_HOME="/c/somepath/pre-commit"``
