==========
コンソール
==========

:link_to_translation:`en:[English]`

ESP-IDF は ``console`` コンポーネントを提供します。シリアルポート上の対話型コンソールを作るための部品が含まれます。このコンポーネントには、次の機能があります。

- 行編集。`linenoise`_ ライブラリが提供します。バックスペースと矢印キーの処理、コマンド履歴のスクロール、コマンドの自動補完、引数のヒントを含みます。
- コマンドラインの引数への分割。
- 引数の解析。`argtable3`_ ライブラリが提供します。このライブラリには、GNU 形式のコマンドライン引数を解析する API があります。
- コマンドの登録とディスパッチを行う関数。
- 基本的な REPL（Read-Evaluate-Print-Loop）環境を作る関数。

.. note::

    これらの機能は、組み合わせても、個別にでも使えます。たとえば、行編集とコマンド登録は使い、引数の解析には `argtable3`_ の代わりに ``getopt`` や独自のコードを使えます。同様に、コマンドの分割と引数の解析はそのまま使い、コマンド入力には ``fgets`` のような、より単純な手段を使えます。

.. note::

    ハードウェアの USB シリアルインターフェースに対応したチップでコンソールアプリケーションを使うときは、副シリアルコンソール出力を無効にすることを推奨します。副出力は出力専用であり、対話型アプリケーションでは意味がありません。

行編集
------

行編集機能を使うと、ユーザーはコマンドを打ち込み、``backspace`` キーで文字を消し、左右のキーでコマンド内を移動し、上下のキーで以前に入力したコマンドへ移動し、``tab`` キーで自動補完できます。

.. note::

    この機能は、端末アプリケーションの ANSI エスケープシーケンス対応に依存します。そのため、生の UART データを表示するシリアルモニタは、行編集ライブラリと一緒に使えません。:example:`system/console` の例を実行したとき、コマンドプロンプト（たとえば ``esp>``）の代わりに ``[6n`` のようなエスケープシーケンスが見える場合、そのシリアルモニタはエスケープシーケンスに対応していません。動作が確認されているプログラムは、GNU screen、minicom、および esp-idf-monitor（プロジェクトディレクトリで ``idf.py monitor`` を実行して起動できます）です。

`linenoise <https://github.com/antirez/linenoise>`_ ライブラリが提供する関数の概要は、次のとおりです。

設定
^^^^

Linenoise ライブラリは、明示的な初期化を必要としません。ただし、行編集のメイン関数を呼ぶ前に、一部の設定の既定値を変更する必要があることがあります。

- :cpp:func:`linenoiseClearScreen`

  エスケープシーケンスで端末画面を消去し、カーソルを左上へ移動します。

- :cpp:func:`linenoiseSetMultiLine`

  単一行編集モードと複数行編集モードを切り替えます。単一行モードでは、コマンドの長さが端末の幅を超えると、テキストの末尾が見えるように行内でスクロールし、先頭は隠れます。単一行モードは、キーを押すたびに画面を更新するために送るデータが少ないため、複数行モードより表示の乱れが少なくなります。一方、単一行モードではコマンドの編集や、端末からのコマンドテキストのコピーが難しくなります。既定は単一行モードです。

- :cpp:func:`linenoiseAllowEmpty`

  空行に対して、linenoise ライブラリが長さ 0 の文字列を返すか（``true`` のとき）、``NULL`` を返すか（``false`` のとき）を設定します。既定では、長さ 0 の文字列を返します。

- :cpp:func:`linenoiseSetMaxLineLen`

  linenoise ライブラリの行の最大長を設定します。既定の長さは 4096 バイトです。RAM の使用量を最適化するため、既定値を変更できます。

- :cpp:func:`linenoiseSetReadFunction`

  linenoise が使う読み出し関数を設定します。

- :cpp:func:`linenoiseSetReadCharacteristics`

  読み出し用ファイルディスクリプタの特性（たとえばブロッキングモードかノンブロッキングモードか）を設定します。この関数は ``linenoise.c`` に弱い定義があり、強い定義を用意すると上書きできます。

メインループ
^^^^^^^^^^^^

- :cpp:func:`linenoise`

  多くの場合、コンソールアプリケーションには、何らかの read/eval ループがあります。:cpp:func:`linenoise` は、ユーザーのキー入力を処理し、``enter`` キーが押されたら完成した行を返す、ただ 1 つの関数です。ループの ``read`` の部分を担います。

- :cpp:func:`linenoiseFree`

  :cpp:func:`linenoise` 関数から取得したコマンドラインバッファを解放するため、この関数を呼ぶ必要があります。


ヒントと補完
^^^^^^^^^^^^

- :cpp:func:`linenoiseSetCompletionCallback`

  ユーザーが ``tab`` キーを押すと、linenoise ライブラリは補完コールバックを呼びます。コールバックは、それまでに入力されたコマンドの内容を調べ、:cpp:func:`linenoiseAddCompletion` を呼んで補完候補の一覧を提供します。補完機能が必要な場合は、:cpp:func:`linenoiseSetCompletionCallback` を呼んでこの補完コールバックを登録します。

  ``console`` コンポーネントは、登録済みコマンドの補完を提供する関数 :cpp:func:`esp_console_get_completion` を用意しています（下記を参照）。

- :cpp:func:`linenoiseAddCompletion`

  補完コールバックから呼び、現在入力中のコマンドの補完候補をライブラリへ知らせる関数です。

- :cpp:func:`linenoiseSetHintsCallback`

  ユーザーの入力が変わるたびに、linenoise はヒントコールバックを呼びます。このコールバックは、それまでに入力されたコマンドラインを調べ、ヒントの文字列（たとえばコマンド引数の一覧）を返せます。ライブラリは、編集中の同じ行に、別の色でヒントテキストを表示することがあります。

- :cpp:func:`linenoiseSetFreeHintsCallback`

  ヒントコールバックが返すヒント文字列が動的に割り当てられている、または別の方法で回収する必要がある場合は、その後始末を行う関数を :cpp:func:`linenoiseSetFreeHintsCallback` で登録します。


履歴
^^^^

- :cpp:func:`linenoiseHistorySetMaxLen`

  メモリに保持する、最近入力したコマンドの数を設定します。ユーザーは上下の矢印キーで履歴をたどれます。

- :cpp:func:`linenoiseHistoryAdd`

  Linenoise はコマンドを履歴へ自動では追加しません。コマンド文字列を履歴へ追加するには、アプリケーションがこの関数を呼ぶ必要があります。

- :cpp:func:`linenoiseHistorySave`

  RAM 上のコマンド履歴をテキストファイルへ保存します。たとえば SD カードや、フラッシュメモリ上のファイルシステムです。

- :cpp:func:`linenoiseHistoryLoad`

  :cpp:func:`linenoiseHistorySave` の対になる関数で、ファイルから履歴を読み込みます。

- :cpp:func:`linenoiseHistoryFree`

  コマンド履歴の保存に使ったメモリを解放します。linenoise ライブラリの使用を終えたときに呼びます。


コマンドラインの引数への分割
----------------------------

``console`` コンポーネントは、コマンドライン文字列を引数へ分割する :cpp:func:`esp_console_split_argv` 関数を提供します。この関数は、見つかった引数の数（``argc``）を返し、``argc, argv`` 形式の引数を受け取る任意の関数へ ``argv`` 引数として渡せる、ポインタの配列を埋めます。

コマンドラインは、次の規則で引数へ分割されます。

- 引数は空白で区切ります
- 引数の中に空白が必要な場合は、``\`` （バックスラッシュ）でエスケープできます。
- 認識される他のエスケープシーケンスは、``\\`` （リテラルのバックスラッシュになります）と ``\"`` （二重引用符になります）です。
- 引数は二重引用符で囲めます。引用符を置けるのは、引数の先頭と末尾だけです。引数の中の引用符は、上で説明したようにエスケープする必要があります。引数を囲む引用符は、``esp_console_split_argv`` 関数が取り除きます。

例:

- ``abc def 1 20 .3`` > [ ``abc``, ``def``, ``1``, ``20``, ``.3`` ]
- ``abc "123 456" def`` > [ ``abc``, ``123 456``, ``def`` ]
- ```a\ b\\c\"`` > [ ``a b\c"`` ]


引数の解析
----------

引数の解析のため、``console`` コンポーネントには `argtable3 <https://www.argtable.org/>`_ ライブラリが含まれます。`argtable3 <https://www.argtable.org/>`_ の入門は `チュートリアル <https://www.argtable.org/tutorial/>`_ を参照してください。GitHub リポジトリには `例 <https://github.com/argtable/argtable3/tree/master/examples>`_ もあります。


コマンドの登録とディスパッチ
----------------------------

``console`` コンポーネントには、コマンドの登録、ユーザーが入力したコマンドと登録済みコマンドの照合、およびコマンドラインで与えられた引数によるそれらのコマンドの呼び出しを扱うユーティリティ関数があります。

アプリケーションは、まず :cpp:func:`esp_console_init` を呼んでコマンド登録モジュールを初期化し、:cpp:func:`esp_console_cmd_register` を呼んでコマンドハンドラーを登録します。

各コマンドについて、アプリケーションは次の情報を（``esp_console_cmd_t`` 構造体の形で）渡します。

- コマンド名（空白を含まない文字列）
- コマンドの動作を説明するヘルプテキスト
- コマンドの引数を列挙する、任意のヒントテキスト。引数の解析に Argtable3 を使う場合は、ヒントテキストの代わりに、argtable の引数定義構造体へのポインタを渡すと、ヒントテキストを自動生成できます。
- コマンドハンドラー関数（コンテキストなし）、または
- コマンドハンドラー関数（コンテキストあり）。この関数を渡した場合は、コマンドを呼んでよい時点より **前に**、コンテキストを初期化するため :cpp:func:`esp_console_cmd_set_context` を追加で呼ぶ必要があります。

.. note::

    使えるのは、コンテキストを取るコマンドハンドラー関数か、コンテキストを取らないコマンドハンドラー関数のどちらか一方です。コンテキストを取るコマンドハンドラー関数を使う場合は、コンテキストを初期化するため、必ず :cpp:func:`esp_console_cmd_set_context` を呼んでください。呼ばないと、関数が未初期化のコンテキストへアクセスすることがあります。

コマンド登録モジュールは、他にもいくつかの関数を提供します。

- :cpp:func:`esp_console_run`

  この関数はコマンドライン文字列を受け取り、:cpp:func:`esp_console_split_argv` で argc/argv の引数リストへ分割し、登録済みコマンドの一覧からそのコマンドを探し、見つかればハンドラーを実行します。

- :cpp:func:`esp_console_register_help_command`

  登録済みコマンドの一覧へ ``help`` コマンドを追加します。このコマンドは、登録済みのすべてのコマンドを、引数とヘルプテキストと一緒に表示します。

- :cpp:func:`esp_console_get_completion`

  linenoise ライブラリの :cpp:func:`linenoiseSetCompletionCallback` と一緒に使うコールバック関数です。登録済みコマンドの一覧に基づいて、linenoise へ補完候補を提供します。

- :cpp:func:`esp_console_get_hint`

  linenoise ライブラリの :cpp:func:`linenoiseSetHintsCallback` と一緒に使うコールバック関数です。登録済みコマンドの引数ヒントを linenoise へ提供します。


コンソール REPL 環境の初期化
----------------------------

基本的な REPL 環境を作るため、``console`` コンポーネントは、上で説明した関数を組み合わせた、いくつかの便利な API を提供します。

典型的なアプリケーションでは、REPL 環境の初期化に必要なのは :cpp:func:`esp_console_new_repl_stdio` の呼び出しだけです。ドライバーのインストール、コンソールの基本設定、REPL タスクを実行するスレッドの生成、およびいくつかの便利なコマンド（たとえば ``help``）の登録が含まれます。

そのあと、:cpp:func:`esp_console_cmd_register` で独自のコマンドを登録できます。REPL 環境は、:cpp:func:`esp_console_start_repl` を呼ぶまで、初期化済みの状態を保ちます。


アプリケーションの例
--------------------

- :example:`system/console/basic` は、Console コンポーネントの REPL（Read-Eval-Print Loop）API を使い、{IDF_TARGET_NAME} 上に対話型シェルを作る方法を示します。シリアルインターフェース経由で操作でき、UART と USB インターフェースに対応し、コマンドラインインターフェースを必要とするアプリケーションの土台にできます。

- :example:`system/console/advanced` は、Console コンポーネントを使い、{IDF_TARGET_NAME} 上に対話型シェルを作る方法を示します。シリアルインターフェース経由で操作でき、UART と USB インターフェースに対応し、コマンドラインインターフェースを必要とするアプリケーションの土台になります。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/console.html>`_
