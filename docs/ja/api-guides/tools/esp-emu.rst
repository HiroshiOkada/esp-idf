ESP エミュレータ (esp-emu)
==========================

:link_to_translation:`en:[English]`

Espressif は {IDF_TARGET_NAME} をサポートするエミュレータ `esp-emu <https://github.com/espressif/esp-emulator>`_ をメンテナンスしています。このエミュレータは {IDF_TARGET_NAME} の CPU、メモリ、および複数の周辺機器をエミュレートすることで、実機なしでアプリケーションを実行できます。

:doc:`idf.py <idf-py>` では、エミュレータ上でアプリケーションの実行とデバッグができます。実機にフラッシュする前にアプリケーションを試験する便利な方法です。

前提条件
-------------

``idf.py`` でエミュレータを使うには、まず ``esp-emu`` ツールをインストールする必要があります。ESP-IDF は Linux （x86_64 および arm64） と macOS （arm64） 向けにビルド済みバイナリを提供しています。

推奨するインストール方法は、ESP-IDF のインストールに使う ESP-IDF Installation Manager （EIM） です。新規インストールでは、ツール選択の手順で ``esp-emu`` を選んでください。

既存の ESP-IDF インストールにツールを追加するには、次のコマンドを実行します。

.. code-block:: console

    eim fix -p <path-to-esp-idf-installation> --idf-tools esp-emu

インストールが完了したら、ESP-IDF ディレクトリで ``. ./export.sh`` を実行し、エミュレータのバイナリを ``PATH`` に追加してください。

ビルド済みバイナリは、追加のシステムライブラリを必要としません。

カスタムの場所にインストールしたエミュレータバイナリを使うには、環境変数 ``ESP_EMU_PATH`` にバイナリのフルパスを設定してください。

使用方法
--------

アプリケーションの実行
~~~~~~~~~~~~~~~~~~~~~~

エミュレータでアプリケーションをビルドして実行するには、次のコマンドを実行します。

.. code-block:: console

    idf.py esp-emu

このコマンドはアプリケーションをビルドし、マージしたフラッシュイメージを生成して、エミュレータを起動します。エミュレータは独自のコンソールを持ち、ファームウェアの出力をターミナルに直接表示します。

エミュレータを停止するには ``Ctrl-C`` を押します。指定した ``--timeout`` が経過したとき、または出力中に指定した ``--exit-on`` の文字列が検出されたときも、エミュレータは終了します。

指定した時間のあとにエミュレータを停止するには、``--timeout`` オプションを使います。

.. code-block:: console

    idf.py esp-emu --timeout 10s

出力に指定した文字列が現れたときに、エミュレータを終了コード 0 で終了させるには、``--exit-on`` オプションを使います。

.. code-block:: console

    idf.py esp-emu --exit-on 'main_task: Returned from app_main'

デバッグ
~~~~~~~~~

2 つのターミナルウィンドウを使って、エミュレータで動作するアプリケーションをデバッグできます。

* 1 つ目のターミナルで、GDB モードでエミュレータを起動します。

  .. code-block:: console

    idf.py esp-emu --gdb

  このコマンドは、リセットベクタで停止した状態でエミュレータを起動し、GDB サーバーを立ち上げます。GDB が接続すると、アプリケーションの実行が始まります。エミュレータのコンソール出力は、このターミナルに表示されたままです。

* 2 つ目のターミナルで、GDB セッションを開始します。

  .. code-block:: console

    idf.py gdb

  このコマンドは対話型の GDB セッションを起動し、エミュレータに接続します。そのあと、実機で動作するアプリケーションをデバッグするときと同じ方法で、アプリケーションをデバッグできます。

追加引数の渡し
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

エミュレータに追加引数を直接渡すには、``--esp-emu-extra-args`` オプションを使います。

たとえば、エミュレータがファームウェアに示す Wi-Fi SSID を設定するには、次を実行します。

.. code-block:: console

    idf.py esp-emu --esp-emu-extra-args "--wifi-ssid esp-test"

サポートされるオプションの完全な一覧は、`esp-emu README <https://github.com/espressif/esp-emulator/blob/main/README.md>`__ を参照してください。
