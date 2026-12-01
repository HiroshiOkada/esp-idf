***********************************************
Windows で ESP-IDF ツールを更新する（レガシー）
***********************************************

:link_to_translation:`en:[English]`

.. warning::

    このドキュメントは、v6.0 より前の既定だった、ESP-IDF ツールのレガシーな更新方法です。

.. _get-started-install_bat-windows:

スクリプトで ESP-IDF ツールをインストールする
=============================================

Windows のコマンドプロンプトで、ESP-IDF をインストールしたディレクトリに移動し、次を実行します::

    install.bat

PowerShell の場合は、ESP-IDF をインストールしたディレクトリに移動し、次を実行します::

    install.ps1

ESP-IDF に必要なツールをダウンロードしてインストールします。指定のバージョンが既にある場合は何もしません。ツールは ESP-IDF Tools Installer で指定したディレクトリに入ります。既定は ``C:\Users\username\.espressif`` です。

.. _get-started-export_bat-windows:

エクスポートスクリプトで ESP-IDF ツールを PATH に加える
=======================================================

ESP-IDF tools installer は、スタートメニューに "ESP-IDF Command Prompt" のショートカットを作ります。このショートカットから開いたコマンドプロンプトでは、必要なツールが既に使えます。

そのショートカット以外のコマンドプロンプトで ESP-IDF を使う場合は、次の手順でツールを PATH に加えてください。

ESP-IDF を使うコマンドプロンプトで、ESP-IDF をインストールしたディレクトリに移動し、``export.bat`` を実行します::

    cd %userprofile%\esp\esp-idf
    export.bat

PowerShell の場合は、ESP-IDF をインストールしたディレクトリに移動し、``export.ps1`` を実行します::

    cd ~/esp/esp-idf
    export.ps1

これで、そのコマンドプロンプトからツールを使えます。
