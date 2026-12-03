デバッガーの使い方
------------------

:link_to_translation:`en:[English]`

この節では、次を含む複数の方法でデバッガーを設定して実行する手順を説明します。

* :ref:`jtag-debugging-using-debugger-eclipse`
* :ref:`jtag-debugging-using-debugger-command-line`
* :ref:`jtag-debugging-with-idf-py`

VS Code からデバッガーを実行する方法は、`Configuration for Visual Studio Code Debug <https://docs.espressif.com/projects/vscode-esp-idf-extension/en/latest/debugproject.html>`__ を参照してください。


.. _jtag-debugging-using-debugger-eclipse:

Eclipse
^^^^^^^

.. note::

    まず :ref:`jtag-debugging-with-idf-py` または :ref:`jtag-debugging-using-debugger-command-line` でデバッガーが動くことを確認し、その後 Eclipse を使うことをおすすめします。

Eclipse は、ソフトウェアアプリケーションの開発とデバッグ用の強力なツール群を提供する統合開発環境（IDE）です。ESP-IDF アプリケーションでは、`IDF Eclipse プラグイン <https://github.com/espressif/idf-eclipse-plugin>`_ が次の 2 つのデバッグ方法を提供します。

1.  `ESP-IDF GDB OpenOCD Debugging <https://docs.espressif.com/projects/espressif-ide/en/latest/openocddebugging.html>`_
2.  GDB Hardware Debugging

既定では、Eclipse は GDB Hardware Debugging プラグイン経由の OpenOCD デバッグをサポートします。これにはコマンドラインから OpenOCD サーバーを起動し、Eclipse から GDB クライアントを設定してデバッグを開始する必要があり、手間と設定ミスの原因になりやすいです。

デバッグを簡単にするため、IDF Eclipse プラグインにはカスタムの ESP-IDF GDB OpenOCD Debugging 機能があります。Eclipse 内から OpenOCD サーバーと GDB クライアントを設定でき、必要なパラメーターはプラグインが事前に入力します。ボタンを押すだけでデバッグを開始できます。

そのため、IDF Eclipse プラグイン経由の `ESP-IDF GDB OpenOCD Debugging <https://docs.espressif.com/projects/espressif-ide/en/latest/openocddebugging.html>`_ の利用をおすすめします。

**GDB Hardware Debugging**

.. note::

    何らかの理由で `ESP-IDF GDB OpenOCD Debugging <https://docs.espressif.com/projects/espressif-ide/en/latest/openocddebugging.html>`_ でデバッグできない場合にだけ、この方法をおすすめします。

``GDB Hardware Debugging`` プラグインをインストールするには、Eclipse を開き、``Help`` > ``Install New Software`` を選びます。

インストールが終わったら、次の手順でデバッグセッションを設定します。一部のパラメーターは共通、一部はプロジェクト固有です。以下では「blink」例プロジェクトのデバッグ設定を示します。まだの場合は、`Eclipse プラグイン <https://github.com/espressif/idf-eclipse-plugin/blob/master/README.md>`_ に従い、このプロジェクトを Eclipse ワークスペースに追加してください。:example:`get-started/blink` アプリケーションのソースは ESP-IDF リポジトリの :idf:`examples` ディレクトリにあります。

1.  Eclipse で ``Run`` > ``Debug Configuration`` を開きます。左ペインで ``GDB Hardware Debugging`` をダブルクリックする（または選んで ``New`` を押す）と、新しい構成が作成されます。

2.  右側のフォームで、この構成の ``Name:`` を入力します（例：「Blink checking」）。

3.  ``Main`` タブで ``Project:`` の ``Browse`` を押し、``blink`` プロジェクトを選びます。

4.  次の行の ``C/C++ Application:`` で ``Browse`` を押し、``blink.elf`` を選びます。``blink.elf`` がない場合は、プロジェクトがまだビルドされていない可能性があります。`Eclipse プラグイン <https://github.com/espressif/idf-eclipse-plugin/blob/master/README.md>`_ を参照してください。

5.  ``Build (if required) before launching`` で ``Disable auto build`` をクリックします。

    手順 1〜5 の設定例は下図のとおりです。

    .. figure:: ../../../_static/hw-debugging-main-tab.jpg
        :align: center
        :alt: GDB Hardware Debugging の設定 — Main タブ
        :figclass: align-center

        GDB Hardware Debugging の設定 — Main タブ

6.  ``Debugger`` タブを開き、``GDB Command`` に ``{IDF_TARGET_TOOLCHAIN_PREFIX}-gdb`` を入力してデバッガーを起動します。

7.  ``Remote host`` の既定設定を変更し、``Port number`` に ``3333`` を入力します。

    手順 6 と 7 の設定は次の図のとおりです。

    .. figure:: ../../../_static/hw-debugging-debugger-tab.jpg
        :align: center
        :alt: GDB Hardware Debugging の設定 — Debugger タブ
        :figclass: align-center

        GDB Hardware Debugging の設定 — Debugger タブ

8.  最後に変更が必要なタブは ``Startup`` です。``Initialization Commands`` で ``Reset and Delay (seconds)`` と ``Halt`` のチェックを外し、下の入力欄に次の行を入力します。

    .. code-block:: none

        mon reset halt
        maintenance flush register-cache
        set remote hardware-watchpoint-limit 2

    .. note::

        新しいデバッグセッションの前にフラッシュのイメージを自動更新するには、``Initialization Commands`` テキストボックスの先頭に次を追加します。

        .. code-block:: none

            mon reset halt
            mon program_esp ${workspace_loc:blink/build/blink.bin} 0x10000 verify

    ``program_esp`` コマンドの説明は :ref:`jtag-upload-app-debug` を参照してください。

9.  ``Load Image and Symbols`` の ``Load image`` のチェックを外します。

10. 同じタブの下の方で、デバッガーが CPU をリセットしたあとに停止する初期ブレークポイントを設定します。プラグインは ``Set break point at:`` に入力した関数の先頭にブレークポイントを置きます。このオプションにチェックを入れ、欄に ``app_main`` を入力します。

11. ``Resume`` にチェックを入れます。手順 8 の ``mon reset halt`` のあとプログラムが再開し、``app_main`` に設定したブレークポイントで停止します。

    手順 8〜11 の設定は次のとおりです。

    .. figure:: ../../../_static/hw-debugging-startup-tab.jpg
        :align: center
        :alt: GDB Hardware Debugging の設定 — Startup タブ
        :figclass: align-center

        GDB Hardware Debugging の設定 — Startup タブ

    ``Startup`` シーケンスや ``Initialization Commands`` が分かりにくい場合は、:ref:`jtag-debugging-tip-debugger-startup-commands` に追加の説明があります。

12. 上記の :ref:`jtag-debugging-configuring-target` を完了し、ターゲットが動作してデバッガーと通信できる状態なら、``Debug`` を押してデバッグを開始します。そうでなければ ``Apply`` で保存し、:ref:`jtag-debugging-configuring-target` に戻り、ここでデバッグを開始してください。

    手順 1〜12 が揃うと、「Debug」という新しい Eclipse パースペクティブが開きます（下図の例）。

    .. figure:: ../../../_static/debug-perspective.jpg
        :align: center
        :alt: Eclipse の Debug パースペクティブ
        :figclass: align-center

        Eclipse の Debug パースペクティブ

    GDB の使い方が分からない場合は、:ref:`jtag-debugging-examples` の :ref:`jtag-debugging-examples-eclipse` の例デバッグセッションを参照してください。


.. _jtag-debugging-using-debugger-command-line:

コマンドライン
^^^^^^^^^^^^^^

1.  まず :ref:`jtag-debugging-configuring-target` の手順を完了してください。デバッグセッション開始の前提です。

.. highlight:: bash

2.  新しいターミナルセッションを開き、デバッグ対象プロジェクトのディレクトリへ移動します。例：

    .. code-block:: none

        cd ~/esp/blink

.. highlight:: none

3.  デバッガー起動時には、いくつかの設定パラメーターとコマンドが必要です。ビルドシステムは効率的なデバッグ用に複数の ``.gdbinit`` ファイルを生成します。パスは ``build/project_description.json`` の ``gdbinit_files`` セクションにあります。定義は次のとおりです。

    .. code-block:: json

        "gdbinit_files": {
            "01_symbols": "application_path/build/gdbinit/symbols",
            "02_prefix_map": "application_path/build/gdbinit/prefix_map",
            "03_py_extensions": "application_path/build/gdbinit/py_extensions",
            "04_connect": "application_path/build/gdbinit/connect"
        }

    JSON キーの ``XX_`` プレフィックスは並べ替えのためです。ソートされた順序が、GDB に渡す推奨順序です。

    生成される ``.gdbinit`` ファイルの説明：

    * ``symbols`` — デバッグ用のシンボルソースを含みます。
    * ``prefix_map`` — GDB のソースパス変更用プレフィックスマップを設定します。詳細は `再現可能ビルドとデバッグ（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/reproducible-builds.html#reproducible-builds-and-debugging>`_ を参照してください。
    * ``py_extensions`` — GDB で Python 拡張を初期化します。``libpython`` 付きでビルドされた Python と、GDB がサポートするバージョンが必要です。互換性確認は ``{IDF_TARGET_TOOLCHAIN_PREFIX}-gdb --batch-silent --ex "python import os"`` を実行し、エラーなく終了することを確認してください。
    * ``connect`` — ターゲットデバイスへの接続に必要なコマンドを含みます。

    デバッグ体験を高めるため、生成設定と併用または代替でカスタム ``.gdbinit`` ファイルを作成できます。

.. highlight:: bash

4.  GDB を起動する準備ができました。次の例コマンドでシンボルを読み込み、ターゲットに接続します（起動時の出力を減らす ``-q`` オプション付き）。

    .. code-block:: none

        {IDF_TARGET_TOOLCHAIN_PREFIX}-gdb -q -x build/gdbinit/symbols -x build/gdbinit/prefix_map -x build/gdbinit/connect build/blink.elf

.. highlight:: none

5.  手順が正しければ、``(gdb)`` プロンプトで終わる次のようなログが表示されます。

    .. code-block:: none

        {IDF_TARGET_TOOLCHAIN_PREFIX}-gdb -q -x build/gdbinit/symbols -x build/gdbinit/prefix_map -x build/gdbinit/connect build/blink.elf

        user-name@computer-name:~/esp-idf/examples/get-started/blink$ {IDF_TARGET_TOOLCHAIN_PREFIX}-gdb -q -x build/gdbinit/symbols -x build/gdbinit/connect build/blink.elf
        Reading symbols from build/blink.elf...
        add symbol table from file "/home/user-name/esp-idf/examples/get-started/blink/build/bootloader/bootloader.elf"
        [Switching to Thread 1070141764]
        app_main () at /home/user-name/esp-idf/examples/get-started/blink/main/blink_example_main.c:95
        95          configure_led();
        add symbol table from file "/home/alex/.espressif/tools/esp-rom-elfs/20241011/{IDF_TARGET_PATH_NAME}_rev0_rom.elf"
        JTAG tap: {IDF_TARGET_PATH_NAME}.tap0 tap/device found: 0x00005c25 (mfg: 0x612 (Espressif Systems), part: 0x0005, ver: 0x0)
        [{IDF_TARGET_PATH_NAME}] Reset cause (3) - (Software core reset)
        Hardware assisted breakpoint 1 at 0x42009436: file /home/user-name/esp-idf/examples/get-started/blink/main/blink_example_main.c, line 92.
        [Switching to Thread 1070139884]

        Thread 2 "main" hit Temporary breakpoint 1, app_main () at /home/user-name/esp-idf/examples/get-started/blink/main/blink_example_main.c:92
        92      {
        (gdb)


    下から 3 行目は、デバッガーが ``build/gdbinit/connect`` で ``app_main()`` に設定したブレークポイントで停止したことを示します。プロセッサが停止しているため、LED は点滅しないはずです。観察と一致すれば、デバッグを開始できます。

    GDB の使い方が分からない場合は、:ref:`jtag-debugging-examples` の :ref:`jtag-debugging-examples-command-line` の例デバッグセッションを参照してください。


.. _jtag-debugging-with-idf-py:

idf.py のデバッグターゲット
^^^^^^^^^^^^^^^^^^^^^^^^^^^

上記のデバッグツールは ``idf.py`` からも便利に実行できます。次のコマンドがサポートされています。

1.  ``idf.py openocd``

    環境またはコマンドラインで定義した設定で、コンソール上で OpenOCD を実行します。``OPENOCD_SCRIPTS`` 環境変数で定義される既定のスクリプトディレクトリを使い、これはエクスポートスクリプト（``export.sh`` または ``export.bat``）から自動で設定されます。コマンドライン引数 ``--openocd-scripts`` でスクリプトの場所を上書きできます。

    .. include:: {IDF_TARGET_PATH_NAME}.inc
        :start-after: idf-py-openocd-default-cfg
        :end-before: ---

    現在のボード向け JTAG 設定は、環境変数 ``OPENOCD_COMMANDS`` または ``--openocd-commands`` で指定します。どちらも未定義のとき、OpenOCD は |idf-py-def-cfg| ボード定義で起動します。


2.  ``idf.py gdb``

    :ref:`jtag-debugging-using-debugger-command-line` と同様に GDB を起動し、現在のプロジェクトの ELF を参照する生成 GDB スクリプトを使います。詳細は :ref:`jtag-debugging-using-debugger-command-line` を参照してください。


3. ``idf.py gdbtui``

    2 と同じですが ``tui`` 引数付きで gdb を起動し、簡易なソースコードビューが使えます。


4.  ``idf.py gdbgui``

    ブラウザでそのままデバッグできる `gdbgui <https://www.gdbgui.com>`_ フロントエンドを起動します。このオプションを使うには、`インストール手順 <https://www.gdbgui.com/installation/>`_ に従い ``pipx`` 方式でツールをセットアップしてください。システム依存、制限、その他の制約はインストールページと `issue tracker <https://github.com/cs01/gdbgui/issues>`_ を参照してください。


    これらのデバッグ操作は 1 行のコマンドにまとめられ、ブロック／非ブロックの操作を一度に設定できます。``idf.py`` は、バックグラウンド操作（openocd など）を先頭、対話的な操作（gdb、monitor など）を末尾に並べる簡単なロジックを持ちます。

    非常に便利な組み合わせの例：

    .. code-block:: none

        idf.py openocd gdbgui monitor


    上記コマンドは OpenOCD をバックグラウンドで実行し、`gdbgui <https://www.gdbgui.com>`_ でブラウザにデバッガーフロントエンドを開き、アクティブなコンソールでシリアルモニターを開きます。
