ESP-IDF と必要なツールは、好みに応じて次のいずれかでインストールできます。

- `EIM の GUI によるオンラインインストール`_

  多くの利用者向けです。インターネットに接続したグラフィカルな画面から ESP-IDF とツールを入れます。
- `EIM の CLI によるオンラインインストール`_

  インターネットに接続したコマンドラインから ESP-IDF とツールを入れます。
- `保存した設定によるオンラインインストール`_

  別の PC からコピーした設定ファイルで ESP-IDF とツールを入れます。GUI と CLI のどちらでも使えますが、インターネット接続が必要です。
- `オフラインインストール`_

  インターネットに接続せず、ローカルのパッケージから ESP-IDF とツールを入れます。


EIM の GUI によるオンラインインストール
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ESP-IDF Installation Manager のアプリケーション `eim` を開きます。

``New Installation`` の下にある ``Start Installation`` をクリックします。

.. figure:: ../../_static/get-started-eim-gui.png
    :align: center
    :alt: EIM でインストールを開始する

    EIM でインストールを開始する

.. note::

    ESP-IDF を一度もインストールしたことがない場合、``Manage Installations`` は表示されません。そのときは ``New Installation`` だけが選べます。

``Easy Installation`` の下にある ``Start Easy Installation`` をクリックすると、既定の設定で最新の安定版 ESP-IDF がインストールされます。

.. figure:: ../../_static/get-started-eim-gui-install.png
    :align: center
    :alt: EIM の簡易インストール

    EIM の簡易インストール

前提条件とパスの確認に通ると ``Ready to Install`` が表示されます。``Start Installation`` をクリックしてインストールを始めます。

.. figure:: ../../_static/get-started-eim-gui-ready-install.png
    :align: center
    :alt: EIM のインストール準備完了

    EIM のインストール準備完了

インストール中は、画面で進行状況を確認できます。

.. figure:: ../../_static/get-started-eim-gui-installing.png
    :align: center
    :alt: EIM のインストール中

    EIM のインストール中

終わると ``Installation Complete`` が表示されます。

.. figure:: ../../_static/get-started-eim-gui-install-complete.png
    :align: center
    :alt: EIM のインストール完了

    EIM のインストール完了

失敗した場合は、次を試してください。

- 画面下部の ``Logs`` でエラーの詳細を確認します。問題を解消してから ``Try Again`` でやり直します。
- あるいは `カスタムインストール <https://docs.espressif.com/projects/idf-im-ui/en/latest/expert_installation.html>`_ を使います。

.. note::

    - ESP-IDF のバージョンやインストール先を選ぶには ``Custom Installation`` を使います。手順は `EIM ドキュメント > Expert Installations <https://docs.espressif.com/projects/idf-im-ui/en/latest/expert_installation.html>`__ を参照してください。
    - 既存のインストールを管理するには `EIM ドキュメント > Version Management <https://docs.espressif.com/projects/idf-im-ui/en/latest/version_management.html>`__ を参照してください。


EIM の CLI によるオンラインインストール
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

既定の設定で最新の安定版を非対話モードで入れるには、次を実行します。

.. code-block:: bash

    eim install

上のコマンドで問題が出た場合や、インストール先、ESP-IDF のバージョン、その他のオプションを変えたい場合は、対話ウィザードを起動して画面の指示に従います。

.. code-block:: bash

    eim wizard

対話ウィザードに入れたい ESP-IDF のバージョンがない場合は、次のコマンドで公開されている `バージョン <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/versions.html#releases>`__ を指定できます。たとえば ESP-IDF v5.4.2 は次のとおりです。

.. code-block:: bash

    eim install -i v5.4.2

インストールが終わると、ターミナルに次のようなメッセージが出ます。

.. code-block:: bash

    2025-11-03T15:54:12.537993300+08:00 - INFO - Wizard result: %{r}
    2025-11-03T15:54:12.544174+08:00 - INFO - Successfully installed IDF
    2025-11-03T15:54:12.545913900+08:00 - INFO - Now you can start using IDF tools

.. note::

    - 利用できるオプションは次で確認します。
        .. code-block:: bash

            eim --help
    - CLI の詳細は次を参照してください。

      * `EIM ドキュメント > CLI Configuration <https://docs.espressif.com/projects/idf-im-ui/en/latest/cli_configuration.html>`__
      * `EIM ドキュメント > CLI Commands <https://docs.espressif.com/projects/idf-im-ui/en/latest/cli_commands.html>`__


保存した設定によるオンラインインストール
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ESP-IDF をインストールすると、インストーラーはインストール先ディレクトリの ``eim_config.toml`` に設定を保存します。このファイルを別のコンピューターで使うと、同じ構成を再現できます。

既存の ``eim_config.toml`` でインストールする手順は `EIM ドキュメント > Configuration Files <https://docs.espressif.com/projects/idf-im-ui/en/latest/gui_configuration.html#configuration-files>`__ を参照してください。


オフラインインストール
~~~~~~~~~~~~~~~~~~~~~~

GUI と CLI のどちらもオフラインインストールに対応しています。手順は `EIM ドキュメント > Offline Installation <https://docs.espressif.com/projects/idf-im-ui/en/latest/offline_installation.html>`__ を参照してください。


次の手順
========

ESP-IDF で開発を始められます。最初のアプリケーションをビルドして動かすには、:ref:`get-started-build` に進んでください。
