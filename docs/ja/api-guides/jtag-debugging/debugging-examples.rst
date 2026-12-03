デバッグの例
============

:link_to_translation:`en:[English]`

この節では、:ref:`jtag-debugging-examples-eclipse` と :ref:`jtag-debugging-examples-command-line` から GDB でデバッグする手順を説明します。

.. highlight:: none


.. _jtag-debugging-examples-eclipse:

Eclipse
-------

ターゲットの準備ができ、:example:`get-started/blink` 例が書き込まれていることを確認してください。:ref:`jtag-debugging-using-debugger-eclipse` の手順に従ってデバッガーを設定・起動します。デバッガーがターゲットを停止した状態、つまり ``app_main()`` に設定されたブレークポイントで停止したところから続けます。

.. figure:: ../../../_static/debug-perspective.jpg
    :align: center
    :alt: Eclipse の Debug パースペクティブ
    :figclass: align-center

    Eclipse の Debug パースペクティブ


この節の例
^^^^^^^^^^^^^^^^^^^^^^^^

1. :ref:`jtag-debugging-examples-eclipse-01`
2. :ref:`jtag-debugging-examples-eclipse-02`
3. :ref:`jtag-debugging-examples-eclipse-03`
4. :ref:`jtag-debugging-examples-eclipse-04`
5. :ref:`jtag-debugging-examples-eclipse-05`
6. :ref:`jtag-debugging-examples-eclipse-06`
7. :ref:`jtag-debugging-examples-eclipse-07`


.. _jtag-debugging-examples-eclipse-01:

コード、コールスタック、スレッドの移動
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ターゲットが停止しているとき、デバッガーは「Debug」ウィンドウにスレッド一覧を表示します。プログラムが停止したコード行は下の別ウィンドウでハイライトされます（下図）。LED の点滅は止まります。

.. figure:: ../../../_static/debugging-target-halted.jpg
    :align: center
    :alt: デバッグ中にターゲットが停止
    :figclass: align-center

    デバッグ中にターゲットが停止

プログラムが停止したスレッドが展開され、コールスタックが表示されます。これは、ターゲットが停止したハイライト行に至る関数呼び出しの列です。Thread #1 のコールスタック先頭行には最後に呼ばれた ``app_main()`` があり、その下の行には ``main_task()`` からの呼び出しが示されます。スタックの各行には呼び出し元のファイル名と行番号も含まれます。スタック項目をクリック／ハイライトすると、下のウィンドウにそのファイルの内容が表示されます。

スレッドを展開するとアプリケーション全体を移動できます。コールスタックが長い Thread #5 を展開します。関数呼び出しのほか ``0x4000000c`` のような数値が見えます。これはソース形式で提供されないバイナリコードのアドレスです。

.. figure:: ../../../_static/debugging-navigate-through-the-stack.jpg
    :align: center
    :alt: コールスタックの移動
    :figclass: align-center

    コールスタックの移動

右側の別ウィンドウでは、プロジェクトがソースを提供していてもバイナリのみでも、逆アセンブルされた機械語を表示できます。

Thread #1 の ``app_main()`` に戻り、以降の例で詳しく見る ``blink.c`` の馴染みのコードを確認します。デバッガーはアプリケーション全体のコード移動を容易にします。ステップ実行やブレークポイント作業に便利で、以下でも扱います。


.. _jtag-debugging-examples-eclipse-02:

ブレークポイントの設定と解除
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

デバッグでは、重要なコード行でアプリケーションを止め、変数、メモリ、レジスタ／ペリフェラルの状態を調べたいことがあります。そのためにブレークポイントを使います。特定の行へ素早く到達して停止する便利な方法です。

LED の状態が変わるタイミングで 2 つのブレークポイントを設定します。上のコード一覧では 33 行と 36 行です。キーボードの Control を押しながら ``blink.c`` の行番号 ``33`` をダブルクリックします。ダイアログが開くので OK で確定します。ダイアログを出したくない場合は行番号だけダブルクリックします。36 行にもブレークポイントを設定します。

.. figure:: ../../../_static/debugging-setting-breakpoint.jpg
    :align: center
    :alt: ブレークポイントの設定
    :figclass: align-center

    ブレークポイントの設定

設定したブレークポイントの数と位置は右上の「Breakpoints」ウィンドウに表示されます。「Show Breakpoints Supported by Selected Target」をクリックして一覧を更新します。今設定した 2 つ以外に、デバッガー起動時に ``app_main()`` に設定された一時ブレークポイントが含まれる場合があります。ブレークポイントは最大 2 つまで（:ref:`jtag-debugging-tip-breakpoints` 参照）なので、削除しないとデバッグは失敗します。

.. figure:: ../../../_static/debugging-three-breakpoints-set.jpg
    :align: center
    :alt: 3 つのブレークポイント設定／最大 2 つまで
    :figclass: align-center

    3 つのブレークポイント設定／最大 2 つまで

「Resume」をクリックすると（「Resume」がグレーアウトしている場合は「Thread #8」下の ``blink_task()`` をクリック）、プロセッサが動き、ブレークポイントで停止します。もう一度「Resume」で再開し、2 つ目のブレークポイントで停止する、という流れを繰り返せます。

「Resume」でプログラムを再開するたびに LED の状態が変わることも確認できます。

ブレークポイントの詳細は :ref:`jtag-debugging-tip-breakpoints` と :ref:`jtag-debugging-tip-where-breakpoints` を参照してください。


.. _jtag-debugging-examples-eclipse-03:

ターゲットの手動停止
^^^^^^^^^^^^^^^^^^^^^^^^^^^

デバッグ中、アプリケーションを再開してイベント待ちや無限ループに入り、ブレークポイントがない場合があります。そのときは「Suspend」で手動中断し、デバッグモードに戻れます。

確認するには、すべてのブレークポイントを削除し「Resume」をクリックしてから「Suspend」をクリックします。アプリケーションは任意の位置で停止し、LED の点滅も止まります。デバッガーはスレッドを展開し、停止したコード行をハイライトします。

.. figure:: ../../../_static/debugging-target-halted-manually.jpg
    :align: center
    :alt: 手動でターゲットを停止
    :figclass: align-center

    手動でターゲットを停止

上の例では、アプリケーションは ``freertos_hooks.c`` の 52 行で停止しています。「Resume」で再開するか、以下で説明するデバッグを続けられます。


.. _jtag-debugging-examples-eclipse-04:

コードのステップ実行
^^^^^^^^^^^^^^^^^^^^^^^^^

「Step Into (F5)」と「Step Over (F6)」でコードをステップ実行できます。違いは、「Step Into (F5)」はサブルーチン呼び出しの中に入り、「Step Over (F6)」は 1 行として呼び出しを飛ばすことです。

この機能を示す前に、前節の内容を踏まえ、``blink.c`` の ``36`` 行にブレークポイントが 1 つだけあることを確認してください。

F8 でプログラムを再開して停止させます。「Step Over (F6)」を数回押し、デバッガーが 1 行ずつ進む様子を確認します。

.. figure:: ../../../_static/debugging-step-over.jpg
    :align: center
    :alt: 「Step Over (F6)」でのステップ実行
    :figclass: align-center

    「Step Over (F6)」でのステップ実行

代わりに「Step Into (F5)」を押すと、デバッガーはサブルーチン呼び出しの中に入ります。

.. figure:: ../../../_static/debugging-step-into.jpg
    :align: center
    :alt: 「Step Into (F5)」でのステップ実行
    :figclass: align-center

    「Step Into (F5)」でのステップ実行

この例では、デバッガーは ``gpio_set_level(BLINK_GPIO, 0)`` の中に入り、``gpio.c`` ドライバコードへ移動しました。

``next`` コマンド利用時の制限については :ref:`jtag-debugging-tip-why-next-works-as-step` を参照してください。


.. _jtag-debugging-examples-eclipse-05:

メモリの確認と設定
^^^^^^^^^^^^^^^^^^^^^^^^^^^

メモリの内容を表示・設定するには、「Debug」パースペクティブ下部の「Memory」タブを使います。

「Memory」タブで、個別 GPIO の ON/OFF に使う ``GPIO_OUT_REG`` とラベル付けされたメモリ位置 ``0x3FF44004`` の読み書きを行います。

詳細は *{IDF_TARGET_NAME} Technical Reference Manual* > *IO MUX and GPIO Matrix (GPIO, IO_MUX)* [`PDF <{IDF_TARGET_TRM_EN_URL}#iomuxgpio>`__] を参照してください。

これまでと同じ ``blink.c`` プロジェクトで、``gpio_set_level`` 命令の直後に 2 つのブレークポイントを設定します。「Memory」タブで「Add Memory Monitor」をクリックし、ダイアログに ``0x3FF44004`` を入力します。

F8 でプログラムを再開し、「Monitor」タブを観察します。

.. figure:: ../../../_static/debugging-memory-location-on.jpg
    :align: center
    :alt: メモリ位置 0x3FF44004 の 1 ビットが ON に変化
    :figclass: align-center

    メモリ位置 0x3FF44004 の 1 ビットが ON に変化

F8 を押すたびに、メモリ位置 ``0x3FF44004`` で 1 ビットが反転し（LED の状態も変わります）、それが確認できるはずです。

.. figure:: ../../../_static/debugging-memory-location-off.jpg
    :align: center
    :alt: メモリ位置 0x3FF44004 の 1 ビットが ON に変化
    :figclass: align-center

    メモリ位置 0x3FF44004 の 1 ビットが OFF に変化

メモリを設定するには同じ「Monitor」タブと同じメモリ位置を使います。先ほど観察したのと逆のビットパターンを入力します。Enter を押すとすぐに LED の状態が変わります。


.. _jtag-debugging-examples-eclipse-06:

プログラム変数の監視と設定
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

よくあるデバッグ作業は、実行中のプログラム変数の値を確認することです。この機能を示すため、``blink.c`` を更新し、``blink_task`` 定義の上にグローバル変数 ``int i`` を宣言します。``while(1)`` 内に ``i++`` を追加し、点滅のたびに ``i`` が増えるようにします。

新しいコードで混乱しないようデバッガーを終了し、ESP へビルド・書き込みしてデバッガーを再起動します。OpenOCD の再起動は不要です。

アプリケーションが停止したら、``i++`` を置いた行にブレークポイントを設定します。

次に「Breakpoints」ウィンドウで「Expressions」タブをクリックします。表示されない場合は、メニュー Window > Show View > Expressions で追加します。「Add new expression」をクリックし ``i`` を入力します。

F8 でプログラムを再開します。停止のたびに ``i`` の値が増えているのが見えます。

.. figure:: ../../../_static/debugging-watch-variable.jpg
    :align: center
    :alt: プログラム変数 i の監視
    :figclass: align-center

    プログラム変数 i の監視


``i`` を変更するには「Value」列に新しい数値を入力します。「Resume (F8)」後、入力した値から ``i`` のインクリメントが続きます。


.. _jtag-debugging-examples-eclipse-07:

条件付きブレークポイントの設定
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

より応用的な例です。条件を満たしたときだけプログラムを止めるブレークポイントを設定できます。ブレークポイントを右クリックし「Breakpoint Properties」を選びます。「Type:」を「Hardware」にし、「Condition:」に ``i == 2`` などを入力します。

.. figure:: ../../../_static/debugging-setting-conditional-breakpoint.jpg
    :align: center
    :alt: 条件付きブレークポイントの設定
    :figclass: align-center

    条件付きブレークポイントの設定

``i`` の現在値が ``2`` 未満（必要なら変更）の状態で再開すると、``i == 2`` が真になるまで LED を点滅させ、最後に停止します。


.. _jtag-debugging-examples-command-line:

コマンドライン
--------------

ターゲットの準備ができ、:example:`get-started/blink` 例が書き込まれていることを確認してください。:ref:`jtag-debugging-using-debugger-command-line` の手順に従ってデバッガーを設定・起動します。デバッガーが ``app_main()`` のブレークポイントで停止した状態から続けます::

    Temporary breakpoint 1, app_main () at /home/user-name/esp/blink/main/./blink.c:43
    43      xTaskCreate(&blink_task, "blink_task", configMINIMAL_STACK_SIZE, NULL, 5, NULL);
    (gdb)


この節の例
^^^^^^^^^^^^^^^^^^^^^^^^

1. :ref:`jtag-debugging-examples-command-line-01`
2. :ref:`jtag-debugging-examples-command-line-02`
3. :ref:`jtag-debugging-examples-command-line-03`
4. :ref:`jtag-debugging-examples-command-line-04`
5. :ref:`jtag-debugging-examples-command-line-05`
6. :ref:`jtag-debugging-examples-command-line-06`
7. :ref:`jtag-debugging-examples-command-line-07`
8. :ref:`jtag-debugging-examples-command-line-08`


.. _jtag-debugging-examples-command-line-01:

コード、コールスタック、スレッドの移動
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

``(gdb)`` プロンプトが出ていれば、アプリケーションは停止しています。LED は点滅しないはずです。

停止位置を調べるには ``l`` または ``list`` を入力します。デバッガーは停止点付近の数行を表示します（``blink.c`` の 43 行） ::

    (gdb) l
    38      }
    39  }
    40
    41  void app_main()
    42  {
    43      xTaskCreate(&blink_task, "blink_task", configMINIMAL_STACK_SIZE, NULL, 5, NULL);
    44  }
    (gdb)


コード一覧の動作は、例えば ``l 30, 40`` で特定の行範囲を表示して確認できます。

``bt`` または ``backtrace`` で、このコードに至る関数呼び出しを確認できます::

    (gdb) bt
    #0  app_main () at /home/user-name/esp/blink/main/./blink.c:43
    #1  0x400d057e in main_task (args=0x0) at /home/user-name/esp/esp-idf/components/{IDF_TARGET_PATH_NAME}/./cpu_start.c:339
    (gdb)

出力の #0 行は、アプリケーション停止前の最後の呼び出し、つまり先に一覧した ``app_main ()`` です。``app_main ()`` は ``cpu_start.c`` 339 行の ``main_task`` から呼ばれました。

``cpu_start.c`` の ``main_task`` のコンテキストへは ``frame N`` （N = 1、``main_task`` は #1 に表示）を入力します::

    (gdb) frame 1
    #1  0x400d057e in main_task (args=0x0) at /home/user-name/esp/esp-idf/components/{IDF_TARGET_PATH_NAME}/./cpu_start.c:339
    339     app_main();
    (gdb)

``l`` を入力すると ``app_main()`` を呼んだコード（339 行）が表示されます::

    (gdb) l
    334         ;
    335     }
    336 #endif
    337     //Enable allocation in region where the startup stacks were located.
    338     heap_caps_enable_nonos_stack_heaps();
    339     app_main();
    340     vTaskDelete(NULL);
    341 }
    342
    (gdb)

前の行も一覧すれば、探していた ``main_task`` 関数が見えます::

    (gdb) l 326, 341
    326 static void main_task(void* args)
    327 {
    328     // Now that the application is about to start, disable boot watchdogs
    329     REG_CLR_BIT(TIMG_WDTCONFIG0_REG(0), TIMG_WDT_FLASHBOOT_MOD_EN_S);
    330     REG_CLR_BIT(RTC_CNTL_WDTCONFIG0_REG, RTC_CNTL_WDT_FLASHBOOT_MOD_EN);
    331 #if !CONFIG_FREERTOS_UNICORE
    332     // Wait for FreeRTOS initialization to finish on APP CPU, before replacing its startup stack
    333     while (port_xSchedulerRunning[1] == 0) {
    334         ;
    335     }
    336 #endif
    337     //Enable allocation in region where the startup stacks were located.
    338     heap_caps_enable_nonos_stack_heaps();
    339     app_main();
    340     vTaskDelete(NULL);
    341 }
    (gdb)

ほかのコードを見るには ``i threads`` を入力し、ターゲット上のスレッド一覧を表示します::

    (gdb) i threads
      Id   Target Id         Frame
      8    Thread 1073411336 (dport) 0x400d0848 in dport_access_init_core (arg=<optimized out>)
        at /home/user-name/esp/esp-idf/components/{IDF_TARGET_PATH_NAME}/./dport_access.c:170
      7    Thread 1073408744 (ipc0) xQueueGenericReceive (xQueue=0x3ffae694, pvBuffer=0x0, xTicksToWait=1644638200,
        xJustPeeking=0) at /home/user-name/esp/esp-idf/components/freertos/./queue.c:1452
      6    Thread 1073431096 (Tmr Svc) prvTimerTask (pvParameters=0x0)
        at /home/user-name/esp/esp-idf/components/freertos/./timers.c:445
      5    Thread 1073410208 (ipc1 : Running) 0x4000bfea in ?? ()
      4    Thread 1073432224 (dport) dport_access_init_core (arg=0x0)
        at /home/user-name/esp/esp-idf/components/{IDF_TARGET_PATH_NAME}/./dport_access.c:150
      3    Thread 1073413156 (IDLE) prvIdleTask (pvParameters=0x0)
        at /home/user-name/esp/esp-idf/components/freertos/./tasks.c:3282
      2    Thread 1073413512 (IDLE) prvIdleTask (pvParameters=0x0)
        at /home/user-name/esp/esp-idf/components/freertos/./tasks.c:3282
    * 1    Thread 1073411772 (main : Running) app_main () at /home/user-name/esp/blink/main/./blink.c:43
    (gdb)

スレッド一覧には各スレッドの直近の関数呼び出しと、利用可能なら C ソースファイル名が表示されます。

``thread N`` （``N`` はスレッド ID）で特定スレッドへ移動できます。動作確認のためスレッド 5 へ移動します::

    (gdb) thread 5
    [Switching to thread 5 (Thread 1073410208)]
    #0  0x4000bfea in ?? ()
    (gdb)

続けてバックトレースを確認します::

    (gdb) bt
    #0  0x4000bfea in ?? ()
    #1  0x40083a85 in vPortCPUReleaseMutex (mux=<optimized out>) at /home/user-name/esp/esp-idf/components/freertos/./port.c:415
    #2  0x40083fc8 in vTaskSwitchContext () at /home/user-name/esp/esp-idf/components/freertos/./tasks.c:2846
    #3  0x4008532b in _frxt_dispatch ()
    #4  0x4008395c in xPortStartScheduler () at /home/user-name/esp/esp-idf/components/freertos/./port.c:222
    #5  0x4000000c in ?? ()
    #6  0x4000000c in ?? ()
    #7  0x4000000c in ?? ()
    #8  0x4000000c in ?? ()
    (gdb)

バックトレースには複数のエントリがあることがあります。ターゲットが停止したコードに至った関数呼び出しの順序を確認できます。関数名の代わりに ``??`` がある場合は、C ソースなしのバイナリのみで利用可能であることを示します。``0x4000bfea`` のような値は関数呼び出しのメモリアドレスです。

``bt``、``i threads``、``thread N``、``list`` でアプリケーション全体を移動できます。ステップ実行やブレークポイント作業に便利で、以下でも扱います。


.. _jtag-debugging-examples-command-line-02:

ブレークポイントの設定と解除
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

デバッグでは、重要なコード行でアプリケーションを止め、変数、メモリ、レジスタ／ペリフェラルの状態を調べたいことがあります。そのためにブレークポイントを使います。特定の行へ素早く到達して停止する便利な方法です。

LED の状態が変わるタイミングで 2 つのブレークポイントを設定します。上の一覧では 33 行と 36 行です。``break M`` （M は行番号）で設定できます::

    (gdb) break 33
    Breakpoint 2 at 0x400db6f6: file /home/user-name/esp/blink/main/./blink.c, line 33.
    (gdb) break 36
    Breakpoint 3 at 0x400db704: file /home/user-name/esp/blink/main/./blink.c, line 36.

``c`` を入力するとプロセッサが動き、ブレークポイントで停止します。もう一度 ``c`` で再開し、2 つ目で停止する、を繰り返します::

    (gdb) c
    Continuing.
    Target halted. PRO_CPU: PC=0x400DB6F6 (active)    APP_CPU: PC=0x400D10D8

    Breakpoint 2, blink_task (pvParameter=0x0) at /home/user-name/esp/blink/main/./blink.c:33
    33          gpio_set_level(BLINK_GPIO, 0);
    (gdb) c
    Continuing.
    Target halted. PRO_CPU: PC=0x400DB6F8 (active)    APP_CPU: PC=0x400D10D8
    Target halted. PRO_CPU: PC=0x400DB704 (active)    APP_CPU: PC=0x400D10D8

    Breakpoint 3, blink_task (pvParameter=0x0) at /home/user-name/esp/blink/main/./blink.c:36
    36          gpio_set_level(BLINK_GPIO, 1);
    (gdb)

``c`` で再開したときだけ LED の状態変化も確認できます。

設定済みブレークポイントの数と位置は ``info break`` で確認します::

    (gdb) info break
    Num     Type           Disp Enb Address    What
    2       breakpoint     keep y   0x400db6f6 in blink_task at /home/user-name/esp/blink/main/./blink.c:33
        breakpoint already hit 1 time
    3       breakpoint     keep y   0x400db704 in blink_task at /home/user-name/esp/blink/main/./blink.c:36
        breakpoint already hit 1 time
    (gdb)

ブレークポイント番号（``Num``）は ``2`` から始まることに注意してください。デバッガー起動時の ``thb app_main`` で ``app_main()`` に最初のブレークポイントが設定されていたためです。一時ブレークポイントだったため自動削除され、一覧には残りません。

ブレークポイント削除は ``delete N`` （短縮 ``d N``）、``N`` は番号です::

    (gdb) delete 1
    No breakpoint number 1.
    (gdb) delete 2
    (gdb)

Read more about breakpoints under :ref:`jtag-debugging-tip-breakpoints` and :ref:`jtag-debugging-tip-where-breakpoints`


.. _jtag-debugging-examples-command-line-03:

アプリケーションの停止と再開
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ブレークポイントなしでイベント待ちや無限ループに入った場合、Ctrl+C で手動中断しデバッグモードに戻れます。

確認するにはブレークポイントをすべて削除し ``c`` で再開、その後 Ctrl+C を入力します。任意の位置で停止し LED も止まり、デバッガーは次を出力します::

    (gdb) c
    Continuing.
    ^CTarget halted. PRO_CPU: PC=0x400D0C00             APP_CPU: PC=0x400D0C00 (active)
    [New Thread 1073433352]

    Program received signal SIGINT, Interrupt.
    [Switching to Thread 1073413512]
    0x400d0c00 in esp_vApplicationIdleHook () at /home/user-name/esp/esp-idf/components/{IDF_TARGET_PATH_NAME}/./freertos_hooks.c:52
    52          asm("waiti 0");
    (gdb)

上の例では ``freertos_hooks.c`` の 52 行で停止しています。``c`` で再開するか、以下のデバッグを続けられます。


.. _jtag-debugging-examples-command-line-04:

コードのステップ実行
^^^^^^^^^^^^^^^^^^^^^

``step`` と ``next`` （短縮 ``s``、``n``）でもステップ実行できます。``step`` はサブルーチンの中に入り、``next`` は 1 行として呼び出しを飛ばします。

前節の ``break`` と ``delete`` を使い、``blink.c`` の ``36`` 行にブレークポイントが 1 つだけあることを確認してください::

    (gdb) info break
    Num     Type           Disp Enb Address    What
    3       breakpoint     keep y   0x400db704 in blink_task at /home/user-name/esp/blink/main/./blink.c:36
        breakpoint already hit 1 time
    (gdb)

``c`` でプログラムを再開し、停止させます::

    (gdb) c
    Continuing.
    Target halted. PRO_CPU: PC=0x400DB754 (active)    APP_CPU: PC=0x400D1128

    Breakpoint 3, blink_task (pvParameter=0x0) at /home/user-name/esp/blink/main/./blink.c:36
    36          gpio_set_level(BLINK_GPIO, 1);
    (gdb)

``n`` を数回入力し、1 行ずつ進む様子を確認します::

    (gdb) n
    Target halted. PRO_CPU: PC=0x400DB756 (active)    APP_CPU: PC=0x400D1128
    Target halted. PRO_CPU: PC=0x400DB758 (active)    APP_CPU: PC=0x400D1128
    Target halted. PRO_CPU: PC=0x400DC04C (active)    APP_CPU: PC=0x400D1128
    Target halted. PRO_CPU: PC=0x400DB75B (active)    APP_CPU: PC=0x400D1128
    37          vTaskDelay(1000 / portTICK_PERIOD_MS);
    (gdb) n
    Target halted. PRO_CPU: PC=0x400DB75E (active)    APP_CPU: PC=0x400D1128
    Target halted. PRO_CPU: PC=0x400846FC (active)    APP_CPU: PC=0x400D1128
    Target halted. PRO_CPU: PC=0x400DB761 (active)    APP_CPU: PC=0x400D1128
    Target halted. PRO_CPU: PC=0x400DB746 (active)    APP_CPU: PC=0x400D1128
    33          gpio_set_level(BLINK_GPIO, 0);
    (gdb)

代わりに ``s`` を入力すると、サブルーチン呼び出しの中に入ります::

    (gdb) s
    Target halted. PRO_CPU: PC=0x400DB748 (active)    APP_CPU: PC=0x400D1128
    Target halted. PRO_CPU: PC=0x400DB74B (active)    APP_CPU: PC=0x400D1128
    Target halted. PRO_CPU: PC=0x400DC04C (active)    APP_CPU: PC=0x400D1128
    Target halted. PRO_CPU: PC=0x400DC04F (active)    APP_CPU: PC=0x400D1128
    gpio_set_level (gpio_num=GPIO_NUM_4, level=0) at /home/user-name/esp/esp-idf/components/esp_driver_gpio/src/gpio.c:183
    183     GPIO_CHECK(GPIO_IS_VALID_OUTPUT_GPIO(gpio_num), "GPIO output gpio_num error", ESP_ERR_INVALID_ARG);
    (gdb)

In this particular case debugger stepped inside ``gpio_set_level(BLINK_GPIO, 0)`` and effectively moved to ``gpio.c`` driver code.

See :ref:`jtag-debugging-tip-why-next-works-as-step` for potential limitation of using ``next`` command.


.. _jtag-debugging-examples-command-line-05:

メモリの確認と設定
^^^^^^^^^^^^^^^^^^

メモリ内容の表示は ``x`` コマンドです。パラメーターで形式と表示個数を変えられます。詳細は ``help x`` を実行してください。書き込みは ``set`` です。

``GPIO_OUT_REG`` （``0x3FF44004``）の読み書きで ``x`` と ``set`` の動作を示します。

詳細は *{IDF_TARGET_NAME} Technical Reference Manual* > *IO MUX and GPIO Matrix (GPIO, IO_MUX)* [`PDF <{IDF_TARGET_TRM_EN_URL}#iomuxgpio>`__] を参照してください。

同じ ``blink.c`` で ``gpio_set_level`` 直後に 2 つのブレークポイントを設定します。``c`` を 2 回入力してブレークポイントへ進み、``x /1wx 0x3FF44004`` で ``GPIO_OUT_REG`` を表示します::

    (gdb) c
    Continuing.
    Target halted. PRO_CPU: PC=0x400DB75E (active)    APP_CPU: PC=0x400D1128
    Target halted. PRO_CPU: PC=0x400DB74E (active)    APP_CPU: PC=0x400D1128

    Breakpoint 2, blink_task (pvParameter=0x0) at /home/user-name/esp/blink/main/./blink.c:34
    34          vTaskDelay(1000 / portTICK_PERIOD_MS);
    (gdb) x /1wx 0x3FF44004
    0x3ff44004: 0x00000000
    (gdb) c
    Continuing.
    Target halted. PRO_CPU: PC=0x400DB751 (active)    APP_CPU: PC=0x400D1128
    Target halted. PRO_CPU: PC=0x400DB75B (active)    APP_CPU: PC=0x400D1128

    Breakpoint 3, blink_task (pvParameter=0x0) at /home/user-name/esp/blink/main/./blink.c:37
    37          vTaskDelay(1000 / portTICK_PERIOD_MS);
    (gdb) x /1wx 0x3FF44004
    0x3ff44004: 0x00000010
    (gdb)

GPIO4 に接続した LED を点滅している場合、LED の状態が変わるたびに 4 ビット目が反転するのが見えるはずです::

    0x3ff44004: 0x00000000
    ...
    0x3ff44004: 0x00000010

LED が消灯（``0x3ff44004: 0x00000000`` 表示）のとき、``set`` で同じ位置に ``0x00000010`` を書き込みビットを立ててみます::

    (gdb) x /1wx 0x3FF44004
    0x3ff44004: 0x00000000
    (gdb) set {unsigned int}0x3FF44004=0x000010

``set {unsigned int}0x3FF44004=0x000010`` 入力直後に LED が点灯するはずです。


.. _jtag-debugging-examples-command-line-06:

プログラム変数の監視と設定
^^^^^^^^^^^^^^^^^^^^^^^^^^

よくあるデバッグ作業は、実行中のプログラム変数の値を確認することです。この機能を示すため、``blink.c`` を更新し、``blink_task`` 定義の上にグローバル変数 ``int i`` を宣言します。``while(1)`` 内に ``i++`` を追加し、点滅のたびに ``i`` が増えるようにします。

新しいコードで混乱しないようデバッガーを終了し、ESP へビルド・書き込みしてデバッガーを再起動します。OpenOCD の再起動は不要です。

アプリケーションが停止したら ``watch i`` を入力します::

    (gdb) watch i
    Hardware watchpoint 2: i
    (gdb)

``i`` が変更される各所にウォッチポイントが入ります。``continue`` （``c``）で再開し、停止するのを観察します::

    (gdb) c
    Continuing.
    Target halted. PRO_CPU: PC=0x400DB751 (active)    APP_CPU: PC=0x400D0811
    [New Thread 1073432196]

    Program received signal SIGTRAP, Trace/breakpoint trap.
    [Switching to Thread 1073432196]
    0x400db751 in blink_task (pvParameter=0x0) at /home/user-name/esp/blink/main/./blink.c:33
    33          i++;
    (gdb)

あと数回再開して ``i`` を増やします。``print i`` （``p i``）で現在値を確認できます::

    (gdb) p i
    $1 = 3
    (gdb)

``i`` を変更するには次の ``set`` を使います（変更確認は ``p i``）::

    (gdb) set var i = 0
    (gdb) p i
    $3 = 0
    (gdb)

ウォッチポイントは最大 2 つです（:ref:`jtag-debugging-tip-breakpoints` 参照）。


.. _jtag-debugging-examples-command-line-07:

条件付きブレークポイントの設定
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

条件を満たしたときだけ停止するブレークポイントを設定できます。既存ブレークポイントを削除して次を試します::

    (gdb) break blink.c:34 if (i == 2)
    Breakpoint 3 at 0x400db753: file /home/user-name/esp/blink/main/./blink.c, line 34.
    (gdb)

上のコマンドは ``blink.c`` の ``34`` 行で ``i == 2`` のとき停止する条件付きブレークポイントを設定します。

``i`` が ``2`` 未満の状態で再開すると、``i == 2`` になるまで点滅し、最後に停止します::

    (gdb) set var i = 0
    (gdb) c
    Continuing.
    Target halted. PRO_CPU: PC=0x400DB755 (active)    APP_CPU: PC=0x400D112C
    Target halted. PRO_CPU: PC=0x400DB753 (active)    APP_CPU: PC=0x400D112C
    Target halted. PRO_CPU: PC=0x400DB755 (active)    APP_CPU: PC=0x400D112C
    Target halted. PRO_CPU: PC=0x400DB753 (active)    APP_CPU: PC=0x400D112C

    Breakpoint 3, blink_task (pvParameter=0x0) at /home/user-name/esp/blink/main/./blink.c:34
    34          gpio_set_level(BLINK_GPIO, 0);
    (gdb)


.. _jtag-debugging-examples-command-line-08:

FreeRTOS オブジェクトのデバッグ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

FreeRTOS タスク間の相互作用をデバッグするときに役立つ内容です。

FreeRTOS タスクの相互作用を調べるには GDB の ``freertos`` コマンドを使えます。``freertos`` は GDB 標準ではなく、`freertos-gdb <https://pypi.org/project/freertos-gdb>`_ Python 拡張由来です。次のようにサブコマンドがあります::

    (gdb) freertos
    "freertos" must be followed by the name of a subcommand.
    List of freertos subcommands:

    freertos queue --  Generate a print out of the current queues info.
    freertos semaphore --  Generate a print out of the current semaphores info.
    freertos task --  Generate a print out of the current tasks and their states.
    freertos timer --  Generate a print out of the current timers info.

拡張の詳細は https://pypi.org/project/freertos-gdb を参照してください。

.. note::

    freertos-gdb Python モジュールは ESP-IDF の Python パッケージ要件に含まれ、自動インストールされるはずです（:ref:`get-started-set-up-tools` 参照）。

    ``idf.py gdb`` 経由で GDB を起動すると FreeRTOS 拡張は自動読み込みされます。それ以外は GDB 内で ``python import freertos_gdb`` で有効にできます。

    Python 共有ライブラリ付きの Python 3.6 以上が必要です。


コマンドのヘルプ
^^^^^^^^^^^^^^^^^^^^^^^^^^

ここまでのコマンドは入門向けの基本です。ほかのコマンドはヘルプで確認してください。特定コマンドの構文と機能は ``(gdb)`` で ``help`` とコマンド名を入力します::

    (gdb) help next
    Step program, proceeding through subroutine calls.
    Usage: next [N]
    Unlike "step", if the current source line calls a subroutine,
    this command does not enter the subroutine, but instead steps over
    the call, in effect treating it as a single source line.
    (gdb)

``help`` だけでコマンドクラスの一覧が得られ、詳細へ進めます。必要なら GDB チートシート（例：https://darkdust.net/files/GDB%20Cheat%20Sheet.pdf）も参照してください（組み込み環境ではすべてが使えるわけではありません）。


デバッグセッションの終了
^^^^^^^^^^^^^^^^^^^^^^^^

デバッガーを終了するには ``q`` を入力します::

    (gdb) q
    A debugging session is active.

        Inferior 1 [Remote target] will be detached.

    Quit anyway? (y or n) y
    Detaching from program: /home/user-name/esp/blink/build/blink.elf, Remote target
    Ending remote debugging.
    user-name@computer-name:~/esp/blink$
