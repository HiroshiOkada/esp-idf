致命的なエラー
==============

:link_to_translation:`en:[English]`

.. _Overview:

概要
----

プログラムの実行を、明確に定義された方法で続けられない状況があります。ESP-IDF では、こうした状況に次のものが含まれます。

- CPU 例外: |CPU_EXCEPTIONS_LIST|
- システムレベルの確認と保護機構:

    .. list::

        - 英語版の `割り込みウォッチドッグ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/wdts.html>`_ のタイムアウト
        - 英語版の `タスクウォッチドッグ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/wdts.html>`_ のタイムアウト（``CONFIG_ESP_TASK_WDT_PANIC`` が設定されている場合だけ致命的です）
        - キャッシュアクセスエラー
        :SOC_MEMPROT_SUPPORTED: - メモリ保護のフォルト
        - ブラウンアウト検出イベント
        - スタックオーバーフロー
        - スタックスマッシング保護の確認
        - ヒープ整合性の確認
        - 未定義動作サニタイザー（UBSAN）の確認

- ``assert``、``configASSERT``、および英語版の `同様のマクロ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/error-handling.html>`_ による、失敗したアサーション。

このガイドでは、ESP-IDF がこれらのエラーを処理する手順を説明し、エラーの調査方法を示します。

.. _Panic-Handler:

パニックハンドラー
------------------

:ref:`Overview` に挙げたすべてのエラー原因は、*パニックハンドラー* が処理します。

パニックハンドラーは、まずエラーの原因をコンソールへ出力します。CPU 例外の場合、メッセージは次のようになります。

.. parsed-literal::

    Guru Meditation Error: Core 0 panic'ed (|ILLEGAL_INSTR_MSG|). Exception was unhandled.

一部のシステムレベルの確認（割り込みウォッチドッグ、キャッシュアクセスエラー）では、メッセージは次のようになります。

.. parsed-literal::

    Guru Meditation Error: Core 0 panic'ed (|CACHE_ERR_MSG|). Exception was unhandled.

どの場合も、エラー原因は括弧内に出力されます。考えられるエラー原因の一覧は、:ref:`Guru-Meditation-Errors` を参照してください。

パニックハンドラーのその後の動作は、``CONFIG_ESP_SYSTEM_PANIC`` の設定で選べます。使えるオプションは次のとおりです。

- レジスタを出力して再起動する（``CONFIG_ESP_SYSTEM_PANIC_PRINT_REBOOT``）。既定のオプションです。

    例外が起きた時点のレジスタ値とバックトレースを出力し、チップを再起動します。

- レジスタを出力して停止する（``CONFIG_ESP_SYSTEM_PANIC_PRINT_HALT``）

    上のオプションと同様ですが、再起動せずに停止します。プログラムを再開するには、外部からのリセットが必要です。

- 何も出力せずに再起動する（``CONFIG_ESP_SYSTEM_PANIC_SILENT_REBOOT``）

    レジスタもバックトレースも出力せず、直ちにチップを再起動します。

- GDB Stub を起動する（``CONFIG_ESP_SYSTEM_PANIC_GDBSTUB``）

    コンソールの UART ポート経由で GDB と通信できる GDB サーバーを開始します。このオプションが提供するのは、読み取り専用のデバッグ、または事後デバッグだけです。詳細は `GDB Stub`_ を参照してください。

.. note::

    設定オプション ``CONFIG_ESP_SYSTEM_PANIC`` の選択肢 ``CONFIG_ESP_SYSTEM_PANIC_GDBSTUB`` は、コンポーネント ``esp_gdbstub`` がビルドに含まれている場合にだけ使えます。

パニックハンドラーの動作は、ほかの設定オプションの影響も受けます。

- ``CONFIG_ESP_DEBUG_OCDAWARE`` が有効な場合（既定で有効です）、パニックハンドラーは JTAG デバッガが接続されているかを検出します。接続されている場合、実行は停止し、制御はデバッガへ渡されます。この場合、レジスタとバックトレースはコンソールへダンプされず、GDBStub やコアダンプの機能は使われません。

- 英語版の `コアダンプ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/core_dump.html>`_ 機能が有効な場合、システムの状態（タスクスタックとレジスタ）は、あとから解析するためにフラッシュまたは UART へダンプされます。

- ``CONFIG_ESP_PANIC_HANDLER_IRAM`` が無効な場合（既定で無効です）、パニックハンドラーのコードは IRAM ではなくフラッシュメモリに置かれます。そのため、フラッシュキャッシュが無効な間に ESP-IDF がクラッシュすると、パニックハンドラーは GDB Stub またはコアダンプを実行する前に、フラッシュキャッシュを自動で再度有効にします。クラッシュ中にフラッシュキャッシュの状態も壊れている場合、これにはわずかなリスクが加わります。

    このオプションを有効にすると、パニックハンドラーのコード（必要な UART 関数を含む）は IRAM に置かれるため、SRAM で使えるメモリ空間が減ります。ただし、フラッシュキャッシュが無効な間のクラッシュ（たとえば SPI フラッシュへの書き込み中）や、例外が起きたときにフラッシュキャッシュが壊れている場合など、複雑な問題をデバッグするには必要になることがあります。

- ``CONFIG_ESP_SYSTEM_PANIC_REBOOT_DELAY_SECONDS`` が有効（既定では無効）で、0 より大きい数に設定されている場合、パニックハンドラーはその秒数だけ再起動を遅らせます。シリアル出力を監視するツールに、出力を止めて調べる手段がない場合に役立ちます。再起動を遅らせると、その間にパニックハンドラーの出力（バックトレースなど）を調べてデバッグできます。遅延のあと、デバイスは再起動します。リセット理由は保持されます。

次の図は、パニックハンドラーの動作を示します。

.. blockdiag::
    :scale: 100%
    :caption: パニックハンドラーの流れ（クリックで拡大）
    :align: center

    blockdiag panic-handler {
        orientation = portrait;
        default_group_color = white;
        node_width = 200;
        node_height = 70;

        cpu_exception [label = "CPU 例外", shape=roundedbox];
        sys_check [label = "キャッシュエラー,\n割り込み WDT,\nabort()", shape=roundedbox];
        check_ocd [label = "JTAG デバッガは\n接続されている?", shape=diamond, height=80];
        print_error_cause [label = "エラー原因を\n出力する"];
        use_jtag [label = "JTAG デバッガへ\n信号を送る", shape=roundedbox];
        dump_registers [label = "レジスタと\nバックトレースを出力"];
        check_coredump [label = "コアダンプは\n有効?", shape=diamond, height=80];
        do_coredump [label = "UART または\nフラッシュへコアダンプ"];
        check_gdbstub [label = "GDB Stub は\n有効?", shape=diamond, height=80];
        do_gdbstub [label = "GDB Stub を開始", shape=roundedbox];
        halt [label = "停止", shape=roundedbox];
        reboot [label = "再起動", shape=roundedbox];
        check_halt [label = "停止する?", shape=diamond, height=80];

        group {cpu_exception, sys_check};

        cpu_exception -> print_error_cause;
        sys_check -> print_error_cause;
        print_error_cause -> check_ocd;
        check_ocd -> use_jtag [label = "はい"];
        check_ocd -> dump_registers [label = "いいえ"];
        dump_registers -> check_coredump
        check_coredump -> do_coredump [label = "はい"];
        do_coredump -> check_gdbstub;
        check_coredump -> check_gdbstub [label = "いいえ"];
        check_gdbstub -> check_halt [label = "いいえ"];
        check_gdbstub -> do_gdbstub [label = "はい"];
        check_halt -> halt [label = "はい"];
        check_halt -> reboot [label = "いいえ"];
    }

レジスタダンプとバックトレース
------------------------------

``CONFIG_ESP_SYSTEM_PANIC_SILENT_REBOOT`` オプションが有効でなければ、パニックハンドラーは CPU レジスタの一部とバックトレースをコンソールへ出力します。

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

    .. code-block:: none

        Core 0 register dump:
        PC      : 0x400e14ed  PS      : 0x00060030  A0      : 0x800d0805  A1      : 0x3ffb5030
        A2      : 0x00000000  A3      : 0x00000001  A4      : 0x00000001  A5      : 0x3ffb50dc
        A6      : 0x00000000  A7      : 0x00000001  A8      : 0x00000000  A9      : 0x3ffb5000
        A10     : 0x00000000  A11     : 0x3ffb2bac  A12     : 0x40082d1c  A13     : 0x06ff1ff8
        A14     : 0x3ffb7078  A15     : 0x00000000  SAR     : 0x00000014  EXCCAUSE: 0x0000001d
        EXCVADDR: 0x00000000  LBEG    : 0x4000c46c  LEND    : 0x4000c477  LCOUNT  : 0xffffffff

        Backtrace: 0x400e14ed:0x3ffb5030 0x400d0802:0x3ffb5050

.. only:: CONFIG_IDF_TARGET_ARCH_RISCV

    .. code-block:: none

        Core  0 register dump:
        MEPC    : 0x420048b4  RA      : 0x420048b4  SP      : 0x3fc8f2f0  GP      : 0x3fc8a600
        TP      : 0x3fc8a2ac  T0      : 0x40057fa6  T1      : 0x0000000f  T2      : 0x00000000
        S0/FP   : 0x00000000  S1      : 0x00000000  A0      : 0x00000001  A1      : 0x00000001
        A2      : 0x00000064  A3      : 0x00000004  A4      : 0x00000001  A5      : 0x00000000
        A6      : 0x42001fd6  A7      : 0x00000000  S2      : 0x00000000  S3      : 0x00000000
        S4      : 0x00000000  S5      : 0x00000000  S6      : 0x00000000  S7      : 0x00000000
        S8      : 0x00000000  S9      : 0x00000000  S10     : 0x00000000  S11     : 0x00000000
        T3      : 0x00000000  T4      : 0x00000000  T5      : 0x00000000  T6      : 0x00000000
        MSTATUS : 0x00001881  MTVEC   : 0x40380001  MCAUSE  : 0x00000007  MTVAL   : 0x00000000
        MHARTID : 0x00000000

出力されるレジスタ値は、例外フレーム内のレジスタ値です。つまり、CPU 例外または別の致命的なエラーが起きた瞬間の値です。

パニックハンドラーが ``abort()`` 呼び出しの結果として実行された場合、レジスタダンプは出力されません。

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

    割り込みウォッチドッグのタイムアウトなど、場合によっては、パニックハンドラーが追加の CPU レジスタ（EPC1 から EPC4）と、もう一方の CPU で実行中のコードのレジスタやバックトレースを出力することがあります。

    バックトレースの行には、現在のタスクの各スタックフレームについて、PC:SP の組が含まれます。PC はプログラムカウンタ、SP はスタックポインタです。致命的なエラーが ISR の中で起きた場合、バックトレースには、割り込まれたタスクと ISR の両方の PC:SP の組が含まれることがあります。

英語版の `IDF Monitor <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-monitor.html>`_ を使うと、プログラムカウンタの値はコード上の位置（関数名、ファイル名、行番号）へ変換され、出力に追加の行が注釈として付きます。

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

    .. code-block:: none

        Core 0 register dump:
        PC      : 0x400e14ed  PS      : 0x00060030  A0      : 0x800d0805  A1      : 0x3ffb5030
        0x400e14ed: app_main at /Users/user/esp/example/main/main.cpp:36

        A2      : 0x00000000  A3      : 0x00000001  A4      : 0x00000001  A5      : 0x3ffb50dc
        A6      : 0x00000000  A7      : 0x00000001  A8      : 0x00000000  A9      : 0x3ffb5000
        A10     : 0x00000000  A11     : 0x3ffb2bac  A12     : 0x40082d1c  A13     : 0x06ff1ff8
        0x40082d1c: _calloc_r at /Users/user/esp/esp-idf/components/newlib/syscalls.c:51

        A14     : 0x3ffb7078  A15     : 0x00000000  SAR     : 0x00000014  EXCCAUSE: 0x0000001d
        EXCVADDR: 0x00000000  LBEG    : 0x4000c46c  LEND    : 0x4000c477  LCOUNT  : 0xffffffff

        Backtrace: 0x400e14ed:0x3ffb5030 0x400d0802:0x3ffb5050
        0x400e14ed: app_main at /Users/user/esp/example/main/main.cpp:36

        0x400d0802: main_task at /Users/user/esp/esp-idf/components/{IDF_TARGET_PATH_NAME}/cpu_start.c:470

.. only:: CONFIG_IDF_TARGET_ARCH_RISCV

    .. code-block:: none

        Core  0 register dump:
        MEPC    : 0x420048b4  RA      : 0x420048b4  SP      : 0x3fc8f2f0  GP      : 0x3fc8a600
        0x420048b4: app_main at /Users/user/esp/example/main/hello_world_main.c:20

        0x420048b4: app_main at /Users/user/esp/example/main/hello_world_main.c:20

        TP      : 0x3fc8a2ac  T0      : 0x40057fa6  T1      : 0x0000000f  T2      : 0x00000000
        S0/FP   : 0x00000000  S1      : 0x00000000  A0      : 0x00000001  A1      : 0x00000001
        A2      : 0x00000064  A3      : 0x00000004  A4      : 0x00000001  A5      : 0x00000000
        A6      : 0x42001fd6  A7      : 0x00000000  S2      : 0x00000000  S3      : 0x00000000
        0x42001fd6: uart_write at /Users/user/esp/esp-idf/components/vfs/vfs_uart.c:201

        S4      : 0x00000000  S5      : 0x00000000  S6      : 0x00000000  S7      : 0x00000000
        S8      : 0x00000000  S9      : 0x00000000  S10     : 0x00000000  S11     : 0x00000000
        T3      : 0x00000000  T4      : 0x00000000  T5      : 0x00000000  T6      : 0x00000000
        MSTATUS : 0x00001881  MTVEC   : 0x40380001  MCAUSE  : 0x00000007  MTVAL   : 0x00000000
        MHARTID : 0x00000000

    さらに、英語版の `IDF Monitor <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-monitor.html>`_ は、パニックハンドラーがボードから提供するスタックダンプを使って、バックトレースを生成して出力することもできます。
    出力は次のようになります。

    .. code-block:: none

        Backtrace:

        0x42006686 in bar (ptr=ptr@entry=0x0) at ../main/hello_world_main.c:18
        18      *ptr = 0x42424242;
        #0  0x42006686 in bar (ptr=ptr@entry=0x0) at ../main/hello_world_main.c:18
        #1  0x42006692 in foo () at ../main/hello_world_main.c:22
        #2  0x420066ac in app_main () at ../main/hello_world_main.c:28
        #3  0x42015ece in main_task (args=<optimized out>) at /Users/user/esp/components/freertos/port/port_common.c:142
        #4  0x403859b8 in vPortEnterCritical () at /Users/user/esp/components/freertos/port/riscv/port.c:130
        #5  0x00000000 in ?? ()
        Backtrace stopped: frame did not save the PC

    上のバックトレースは便利ですが、英語版の `IDF Monitor <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-monitor.html>`_ を使う必要があります。別のモニタプログラムを使いながらバックトレースを生成して出力するには、menuconfig の "Backtracing method" メニューで ``CONFIG_ESP_SYSTEM_USE_EH_FRAME`` オプションを有効にできます。

    このオプションを使うと、コンパイラはプロジェクトの各関数について DWARF 情報を生成します。CPU 例外が起きると、パニックハンドラーはこのデータを解析し、失敗したタスクのバックトレースを求めます。出力は次のようになります。

    .. code-block:: none

        Backtrace: 0x42009e9a:0x3fc92120 0x42009ea6:0x3fc92120 0x42009ec2:0x3fc92130 0x42024620:0x3fc92150 0x40387d7c:0x3fc92160 0xfffffffe:0x3fc92170

    これらの ``PC:SP`` の組は、現在のタスクの各スタックフレームについて、PC（プログラムカウンタ）と SP（スタックポインタ）を表します。


    ``CONFIG_ESP_SYSTEM_USE_EH_FRAME`` オプションの主な利点は、バックトレースをボード自身が生成することです（英語版の `IDF Monitor <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-monitor.html>`_ は不要です）。一方、欠点は、コンパイルされたバイナリのサイズが増えることです（増加は 20% から 100% の範囲です）。さらに、このオプションはコンパイルされたバイナリにデバッグ情報を含めます。そのため、量産ビルドではこのオプションを有効にしないことを強く推奨します。

    デバイス自身でこのようなバックトレースを生成する別の方法は、menuconfig の "Backtracing method" メニューで ``CONFIG_ESP_SYSTEM_USE_FRAME_POINTER`` オプションを有効にすることです。

    このオプションを使うと、コンパイラはプログラムの各ルーチンのフレームを追跡する CPU レジスタを予約します。このレジスタにより、パニックハンドラーは任意の時点で、特に CPU 例外が起きたときに、呼び出しスタックを巻き戻せます。

    ``CONFIG_ESP_SYSTEM_USE_FRAME_POINTER`` オプションを有効にすると、コンパイルされたバイナリのサイズが増え、性能はおよそ 1% 低下します。サイズの増加は、通常およそ 5 から 8% です。アプリケーションを RISC-V の Zcmp 拡張付きでコンパイルすると、およそ 10 から 15% になります。コンパイラが、圧縮された push と pop の命令をフレームポインタと一緒に使えないためです。ブートローダーは常にフレームポインタなしでビルドされるので、そのサイズは変わりません。``CONFIG_ESP_SYSTEM_USE_EH_FRAME`` オプションとは異なり、コンパイラは生成されたバイナリにデバッグ情報を生成しないため、この機能は量産ビルドでも使えます。

致命的なエラーが起きた場所を見つけるには、"Backtrace" 行のあとに続く行を見てください。致命的なエラーの場所は先頭の行で、続く行が呼び出しスタックを示します。

.. _GDB-Stub:

GDB Stub
--------

``CONFIG_ESP_SYSTEM_PANIC_GDBSTUB`` オプションが有効な場合、致命的なエラーが起きてもパニックハンドラーはチップをリセットしません。代わりに、一般に GDB Stub と呼ばれる GDB リモートプロトコルサーバーを開始します。このとき、ホストコンピュータで動いている GDB インスタンスに、{IDF_TARGET_NAME} の UART ポートへ接続するよう指示できます。

英語版の `IDF Monitor <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-monitor.html>`_ を使うと、UART 上で GDB Stub のプロンプトを検出したときに GDB が自動で開始されます。出力は次のようになります。

.. code-block:: none

    Entering gdb stub now.
    $T0b#e6GNU gdb (crosstool-NG crosstool-ng-1.22.0-80-gff1f415) 7.10
    Copyright (C) 2015 Free Software Foundation, Inc.
    License GPLv3+: GNU GPL version 3 or later <http://gnu.org/licenses/gpl.html>
    This is free software: you are free to change and redistribute it.
    There is NO WARRANTY, to the extent permitted by law.  Type "show copying"
    and "show warranty" for details.
    This GDB was configured as "--host=x86_64-build_apple-darwin16.3.0 --target={IDF_TARGET_TOOLCHAIN_PREFIX}".
    Type "show configuration" for configuration details.
    For bug reporting instructions, please see:
    <http://www.gnu.org/software/gdb/bugs/>.
    Find the GDB manual and other documentation resources online at:
    <http://www.gnu.org/software/gdb/documentation/>.
    For help, type "help".
    Type "apropos word" to search for commands related to "word"...
    Reading symbols from /Users/user/esp/example/build/example.elf...done.
    Remote debugging using /dev/cu.usbserial-31301
    0x400e1b41 in app_main ()
        at /Users/user/esp/example/main/main.cpp:36
    36      *((int*) 0) = 0;
    (gdb)

GDB プロンプトでは、CPU レジスタ、ローカル変数と静的変数、メモリの任意の場所を調べられます。ブレークポイントの設定、PC の変更、実行の継続はできません。プログラムをリセットするには、GDB を終了して外部リセットを行います。IDF Monitor では Ctrl-T Ctrl-R、または開発ボードの外部リセットボタンを使います。

.. _RTC-Watchdog-Timeout:

RTC ウォッチドッグのタイムアウト
--------------------------------

{IDF_TARGET_RTCWDT_RTC_RESET:default="Not updated", esp32="RTCWDT_RTC_RESET", esp32s2="RTCWDT_RTC_RST", esp32s3="RTCWDT_RTC_RST", esp32c3="RTCWDT_RTC_RST", esp32c2="RTCWDT_RTC_RST", esp32c6="LP_WDT_SYS", esp32h2="LP_WDT_SYS", esp32p4="LP_WDT_SYS"}

RTC ウォッチドッグは、起動コードで実行時間を追跡するために使われ、不安定な電源によるロックアップを防ぐのにも役立ちます。既定で有効です（``CONFIG_BOOTLOADER_WDT_ENABLE`` を参照）。実行時間を超えると、RTC ウォッチドッグはシステムを再起動します。この場合、第 1 段階（ROM）ブートローダーは、再起動理由 ``RTC Watchdog Timeout`` を含むメッセージを出力します。

.. code-block:: none

    rst:0x10 ({IDF_TARGET_RTCWDT_RTC_RESET})


RTC ウォッチドッグは、第 1 段階（ROM）ブートローダーからアプリケーションの起動までの実行時間を対象にします。最初は第 1 段階（ROM）ブートローダーで設定され、その後ブートローダーで ``CONFIG_BOOTLOADER_WDT_TIME_MS`` オプションにより設定されます（既定は 9000 ms）。アプリケーションの初期化段階では、低速クロックの供給元が変わっている可能性があるため再設定され、最後に ``app_main()`` 呼び出しの直前で無効になります。``CONFIG_BOOTLOADER_WDT_DISABLE_IN_USER_CODE`` オプションを使うと、``app_main`` の前に RTC ウォッチドッグが無効になるのを防げます。代わりに RTC ウォッチドッグは有効なままなので、アプリケーションのコードで定期的にフィードする必要があります。

RTC ウォッチドッグは、パニック中にシステムがハングするのを防ぐため、システムの :ref:`パニックハンドラー <Panic-Handler>` でも使われます。パニックハンドラーの中で、RTC ウォッチドッグのタイムアウトは 10 秒に再設定されます。パニックハンドラーの実行が 10 秒を超えると、システムは RTC ウォッチドッグによってリセットされます。

.. _Guru-Meditation-Errors:

Guru Meditation エラー
----------------------

.. Note to editor: titles of the following section need to match exception causes printed by the panic handler. Do not change the titles (insert spaces, reword, etc.) unless the panic handler messages are also changed.

.. Note to translator: When translating this section, avoid translating the following section titles. "Guru Meditation" in the title of this section should not be translated either. Keep these two notes when translating.

この節では、``Guru Meditation Error: Core panic'ed`` メッセージのあとの括弧内に出力される、さまざまなエラー原因の意味を説明します。

.. note::

    "Guru Meditation" の歴史的な由来は、`Guru Meditation の Wikipedia の記事 <https://en.wikipedia.org/wiki/Guru_Meditation>`_ を参照してください。


|ILLEGAL_INSTR_MSG|
^^^^^^^^^^^^^^^^^^^

この CPU 例外は、実行された命令が有効な命令ではなかったことを示します。このエラーの最も一般的な原因は、次のとおりです。

- FreeRTOS のタスク関数が return した。FreeRTOS では、タスク関数を終了する必要がある場合、return するのではなく、:cpp:func:`vTaskDelete` を呼んで自分自身を削除してください。

- SPI フラッシュから次の命令を読めなかった。これは通常、次の場合に起きます。

    - アプリケーションが SPI フラッシュのピンを、別の機能（GPIO、UART など）として設定し直した。SPI フラッシュのピンの詳細は、ハードウェア設計ガイドラインと、チップまたはモジュールのデータシートを参照してください。

    - 外部デバイスが誤って SPI フラッシュのピンに接続され、{IDF_TARGET_NAME} と SPI フラッシュの間の通信を妨害した。

- C++ のコードで、非 void 関数から値を返さずに抜けることは、未定義動作とみなされます。最適化が有効なとき、コンパイラはこのような関数のエピローグを省略することがよくあります。その結果、|ILLEGAL_INSTR_MSG| 例外になることが最も多いです。既定では、ESP-IDF のビルドシステムは ``-Werror=return-type`` を有効にします。これは、return 文の欠落をコンパイル時エラーとして扱うという意味です。ただし、アプリケーションプロジェクトがコンパイラ警告を無効にすると、この問題は検出されず、実行時に |ILLEGAL_INSTR_MSG| 例外が起きます。

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

    InstrFetchProhibited
    ^^^^^^^^^^^^^^^^^^^^

    この CPU 例外は、命令のアドレスが命令 RAM または ROM の有効な領域に属していないため、CPU が命令を読めなかったことを示します。

    通常、これは有効なコードを指していない関数ポインタを呼び出そうとしたことを意味します。``PC`` （プログラムカウンタ）レジスタが手がかりになります。ゼロになるか、ごみの値（``0x4xxxxxxx`` ではない値）が入ります。

    LoadProhibited, StoreProhibited
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    これらの CPU 例外は、アプリケーションが無効なメモリ位置から読み出そうとしたとき、またはそこへ書き込もうとしたときに起きます。書き込みまたは読み出しされたアドレスは、レジスタダンプの ``EXCVADDR`` レジスタにあります。このアドレスがゼロの場合、通常はアプリケーションが NULL ポインタを間接参照しようとしたことを意味します。このアドレスがゼロに近い場合、通常は構造体のメンバにアクセスしようとしたが、構造体へのポインタが NULL だったことを意味します。このアドレスがそれ以外（``0x3fxxxxxx`` から ``0x6xxxxxxx`` の範囲にないごみの値）の場合、データへのアクセスに使ったポインタが初期化されていないか、壊れた可能性が高いです。

    IntegerDivideByZero
    ^^^^^^^^^^^^^^^^^^^

    アプリケーションが、整数のゼロ除算をしようとしました。

    LoadStoreAlignment
    ^^^^^^^^^^^^^^^^^^

    アプリケーションがメモリ位置を読み書きしようとし、アドレスのアライメントがロードまたはストアのサイズと一致しませんでした。たとえば、32 ビットの読み出しは 4 バイト境界のアドレスからしか行えず、16 ビットの書き込みは 2 バイト境界のアドレスにしか行えません。

    LoadStoreError
    ^^^^^^^^^^^^^^

    この例外は、次の場合に起きることがあります。

    - アプリケーションが、32 ビットの読み書きだけに対応するメモリ領域に対して、8 ビットまたは 16 ビットの読み出し、またはそこへの書き込みをしようとした。たとえば、命令メモリ（IRAM、IROM）への ``char*`` ポインタを間接参照すると、このようなエラーになります。

    - アプリケーションが、IROM や DROM のような読み取り専用のメモリ領域へ書き込もうとした。

    Unhandled Debug Exception
    ^^^^^^^^^^^^^^^^^^^^^^^^^

    この CPU 例外は、命令 ``BREAK`` が実行されたときに起きます。

.. only:: CONFIG_IDF_TARGET_ARCH_RISCV

    Instruction Address Misaligned
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    この CPU 例外は、実行する命令のアドレスが 2 バイト境界に揃っていないことを示します。

    Instruction Access Fault, Load Access Fault, Store Access Fault
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    この CPU 例外は、アプリケーションが無効なメモリ位置を実行、読み出し、または書き込みしようとしたときに起きます。書き込みまたは読み出しされたアドレスは、レジスタダンプの ``MTVAL`` レジスタにあります。このアドレスがゼロの場合、通常はアプリケーションが NULL ポインタを間接参照しようとしたことを意味します。このアドレスがゼロに近い場合、通常は構造体のメンバにアクセスしようとしたが、構造体へのポインタが NULL だったことを意味します。このアドレスがそれ以外（``0x3fxxxxxx`` から ``0x6xxxxxxx`` の範囲にないごみの値）の場合、データへのアクセスに使ったポインタが初期化されていないか、壊れていた可能性が高いです。

    Breakpoint
    ^^^^^^^^^^

    この CPU 例外は、命令 ``EBREAK`` が実行されたときに起きます。:ref:`FreeRTOS-End-Of-Stack-Watchpoint` も参照してください。

    Load Address Misaligned, Store Address Misaligned
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    アプリケーションがメモリ位置を読み書きしようとし、アドレスのアライメントがロードまたはストアのサイズと一致しませんでした。たとえば、32 ビットのロードは 4 バイト境界のアドレスからしか行えず、16 ビットのロードは 2 バイト境界のアドレスからしか行えません。

Interrupt Watchdog Timeout on CPU0/CPU1
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

割り込みウォッチドッグのタイムアウトが起きたことを示します。詳細は英語版の `ウォッチドッグ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/wdts.html>`_ を参照してください。

.. _cache_error:

|CACHE_ERR_MSG|
^^^^^^^^^^^^^^^

状況によっては、ESP-IDF はキャッシュ経由の外部 SPI フラッシュと SPI RAM へのアクセスを一時的に無効にします。たとえば、spi_flash API を使って SPI フラッシュの領域を読み出し、書き込み、消去、または mmap するときに、これが起きます。このような状況ではタスクは停止され、``ESP_INTR_FLAG_IRAM`` で登録されていない割り込みハンドラーは無効になります。このフラグで登録した割り込みハンドラーは、コードとデータがすべて IRAM と DRAM にあるようにしてください。詳細は、英語版の `SPI Flash API のドキュメント <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/spi_flash_concurrency.html#iram-safe-interrupt-handlers>`_ と、`IRAM セーフな割り込みハンドラー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/intr_alloc.html#iram-safe-interrupts-handlers>`_ の節を参照してください。

.. only:: SOC_MEMPROT_SUPPORTED

    Memory Protection Fault
    ^^^^^^^^^^^^^^^^^^^^^^^

    ESP-IDF では、次の種類のメモリアクセスを防ぐために、{IDF_TARGET_NAME} の Permission Control 機能を使います。

    * プログラムの読み込み後に、命令 RAM へ書き込む
    * データ RAM（ヒープと、静的な .data および .bss に使われる領域）からコードを実行する

    このような操作は、ほとんどのプログラムには必要ありません。このような操作を禁止すると、通常、ソフトウェアの脆弱性を悪用しにくくなります。動的読み込みや自己書き換えコードに依存するアプリケーションは、``CONFIG_ESP_SYSTEM_MEMPROT`` Kconfig オプションでこの保護を無効にできます。

    フォルトが起きると、パニックハンドラーはフォルトのアドレスと、それを引き起こしたメモリアクセスの種類を報告します。

その他の致命的なエラー
----------------------

.. only:: SOC_BOD_SUPPORTED

    ブラウンアウト
    ^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} には内蔵のブラウンアウト検出器があり、既定で有効です。電源電圧が安全なレベルを下回ると、ブラウンアウト検出器はシステムリセットを起動できます。ブラウンアウト検出器は、``CONFIG_ESP_BROWNOUT_DET`` と ``CONFIG_ESP_BROWNOUT_DET_LVL_SEL`` オプションで設定できます。

    ブラウンアウト検出器が起動すると、次のメッセージが出力されます。

    .. code-block:: none

        Brownout detector was triggered

    メッセージの出力後、チップはリセットされます。

    電源電圧が速い速度で低下している場合、メッセージの一部だけがコンソールに見えることがあります。


壊れたヒープ
^^^^^^^^^^^^

ESP-IDF のヒープ実装には、ヒープ構造の実行時確認がいくつか含まれます。追加の確認（"Heap Poisoning"）は menuconfig で有効にできます。確認の 1 つが失敗すると、次のようなメッセージが出力されます。

.. code-block:: none

    CORRUPT HEAP: Bad tail at 0x3ffe270a. Expected 0xbaad5678 got 0xbaac5678
    assertion "head != NULL" failed: file "/Users/user/esp/esp-idf/components/heap/multi_heap_poisoning.c", line 201, function: multi_heap_free
    abort() was called at PC 0x400dca43 on core 0

詳細は、英語版の `ヒープメモリのデバッグ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/heap_debug.html>`_ のドキュメントを参照してください。

|STACK_OVERFLOW|
^^^^^^^^^^^^^^^^

.. only:: SOC_ASSIST_DEBUG_SUPPORTED

    .. _Hardware-Stack-Guard:

    ハードウェアスタックガード
    """"""""""""""""""""""""""

    {IDF_TARGET_NAME} には、SP レジスタを監視し、割り当てられたスタックメモリの範囲内にあることを確認できる、統合された assist-debug モジュールがあります。assist-debug モジュールは、割り込み処理と FreeRTOS のコンテキストスイッチのたびに、新しいスタック境界を設定する必要があります。これは性能にわずかな影響を与えることがあります。

    assist-debug モジュールの追加の詳細は、次のとおりです。

    - ハードウェアで実装されている
    - スタックポインタレジスタの値を監視する
    - スタック境界を監視している間、追加の CPU 時間やメモリを必要としない

    assist-debug モジュールがスタックオーバーフローを検出すると、パニックハンドラーが実行され、次のようなメッセージが表示されます。

    .. parsed-literal::

        Guru Meditation Error: Core 0 panic'ed (Stack protection fault).

    ハードウェアスタックガードは、``CONFIG_ESP_SYSTEM_HW_STACK_GUARD`` オプションで無効にできます。

.. _FreeRTOS-End-Of-Stack-Watchpoint:

FreeRTOS のスタック終端ウォッチポイント
"""""""""""""""""""""""""""""""""""""""

ESP-IDF は、ウォッチポイントに基づく、独自の FreeRTOS スタックオーバーフロー検出機構を提供します。FreeRTOS がタスクコンテキストを切り替えるたびに、ウォッチポイントの 1 つがスタックの最後の 32 バイトを監視するよう設定されます。

一般に、これによりウォッチポイントは想定より最大 28 バイト早く起動することがあります。値 32 が選ばれているのは、FreeRTOS のスタックカナリアのサイズ（20 バイト）より大きいためです。この方法を採用すると、スタックカナリアが壊れたあとではなく、壊れる前にウォッチポイントが起動します。

.. note::

    すべてのスタックオーバーフローがウォッチポイントを起動するとは限りません。タスクがスタックカナリアの位置を超えたメモリへ書き込むことがあり、その場合ウォッチポイントは起動しません。

ウォッチポイントが起動すると、メッセージは次のようになります。

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

    .. code-block:: none

        Debug exception reason: Stack canary watchpoint triggered (task_name)

.. only:: CONFIG_IDF_TARGET_ARCH_RISCV

    .. code-block:: none

        Guru Meditation Error: Core  0 panic'ed (Breakpoint). Exception was unhandled.

この機能は、``CONFIG_FREERTOS_WATCHPOINT_END_OF_STACK`` オプションで有効にできます。


FreeRTOS のスタックチェック
"""""""""""""""""""""""""""

``CONFIG_FREERTOS_CHECK_STACKOVERFLOW`` を参照してください。

スタックスマッシング
^^^^^^^^^^^^^^^^^^^^

スタックスマッシング保護（GCC の ``-fstack-protector*`` フラグに基づきます）は、ESP-IDF で ``CONFIG_COMPILER_STACK_CHECK_MODE`` オプションを使って有効にできます。スタックスマッシングが検出されると、次のようなメッセージが出力されます。

.. code-block:: none

    Stack smashing protect failure!

    abort() was called at PC 0x400d2138 on core 0

    Backtrace: 0x4008e6c0:0x3ffc1780 0x4008e8b7:0x3ffc17a0 0x400d2138:0x3ffc17c0 0x400e79d5:0x3ffc17e0 0x400e79a7:0x3ffc1840 0x400e79df:0x3ffc18a0 0x400e2235:0x3ffc18c0 0x400e1916:0x3ffc18f0 0x400e19cd:0x3ffc1910 0x400e1a11:0x3ffc1930 0x400e1bb2:0x3ffc1950 0x400d2c44:0x3ffc1a80
    0

バックトレースは、スタックスマッシングが起きた関数を指しているはずです。ローカル配列への境界のないアクセスがないか、関数のコードを確認してください。

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

    .. |CPU_EXCEPTIONS_LIST| replace:: 不正な命令、ロード/ストアのアライメントエラー、ロード/ストア禁止エラー、二重例外。
    .. |ILLEGAL_INSTR_MSG| replace:: IllegalInstruction
    .. |CACHE_ERR_MSG| replace:: Cache error
    .. |STACK_OVERFLOW| replace:: スタックオーバーフロー

.. only:: CONFIG_IDF_TARGET_ARCH_RISCV

    .. |CPU_EXCEPTIONS_LIST| replace:: 不正な命令、ロード/ストアのアライメントエラー、ロード/ストア禁止エラー。
    .. |ILLEGAL_INSTR_MSG| replace:: Illegal instruction
    .. |CACHE_ERR_MSG| replace:: Cache error
    .. |STACK_OVERFLOW| replace:: スタックオーバーフロー


.. only:: SOC_CPU_HAS_LOCKUP_RESET

    CPU のロックアップ
    ^^^^^^^^^^^^^^^^^^

    CPU のロックアップリセットは、二重例外が起きたとき、つまり CPU がすでに例外ハンドラーの中にいるときに例外が起きたときに発生します。最も一般的な原因は、キャッシュが外部メモリへアクセスできない状態になっているときです。そのような場合、パニックハンドラーも命令を取得できず、データを読めないため、同様にクラッシュします。

    ロックアップの原因についてより多くの情報を集めるには、キャッシュが無効でもアクセスできる IRAM にパニックハンドラーのコードを置けます。これは ``CONFIG_ESP_PANIC_HANDLER_IRAM`` で行えます。


未定義動作サニタイザー（UBSAN）のチェック
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

未定義動作サニタイザー（UBSAN）は、正しくない可能性のある操作に実行時確認を追加するコンパイラ機能です。たとえば次のような操作です。

- オーバーフロー（乗算のオーバーフロー、符号付き整数のオーバーフロー）
- シフトの基数または指数のエラー（たとえば 32 ビットを超えるシフト）
- 整数変換のエラー

対応している確認の完全な一覧は、``-fsanitize=undefined`` オプションの `GCC のドキュメント <https://gcc.gnu.org/onlinedocs/gcc/Instrumentation-Options.html>`_ を参照してください。

UBSAN を有効にする
""""""""""""""""""

UBSAN は既定で無効です。ビルドシステムで ``-fsanitize=undefined`` コンパイラオプションを追加すると、ファイル、コンポーネント、またはプロジェクトの単位で有効にできます。

SoC のハードウェアレジスタヘッダーファイル（``soc/xxx_reg.h``）を使うコードに対して UBSAN を有効にする場合は、``-fno-sanitize=shift-base`` オプションで shift-base サニタイザーを無効にすることを推奨します。ESP-IDF のレジスタヘッダーファイルには、現在、この特定のサニタイザーオプションで偽陽性を引き起こすパターンが含まれているためです。

プロジェクト単位で UBSAN を有効にするには、プロジェクトの ``CMakeLists.txt`` ファイルの末尾に次のコードを追加します。

.. code-block:: none

    idf_build_set_property(COMPILE_OPTIONS "-fsanitize=undefined" "-fno-sanitize=shift-base" APPEND)

代わりに、これらのオプションを環境変数 ``EXTRA_CFLAGS`` と ``EXTRA_CXXFLAGS`` で渡すこともできます。

UBSAN を有効にすると、コードとデータのサイズが大幅に増えます。ごく単純なものを除き、ほとんどのアプリケーションは、アプリケーション全体で UBSAN を有効にするとマイクロコントローラの利用可能な RAM に収まりません。そのため、試験対象の特定のコンポーネントに対して UBSAN を有効にすることを推奨します。

プロジェクトの ``CMakeLists.txt`` ファイルから特定のコンポーネント（``component_name``）に対して UBSAN を有効にするには、ファイルの末尾に次のコードを追加します。

.. code-block:: none

    idf_component_get_property(lib component_name COMPONENT_LIB)
    target_compile_options(${lib} PRIVATE "-fsanitize=undefined" "-fno-sanitize=shift-base")

.. note::

    ビルドシステムのドキュメントにある、英語版の `ビルドプロパティ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/build-system.html#cmake-build-properties>`_ と `コンポーネントプロパティ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/build-system.html#cmake-component-properties>`_ を参照してください。

同じコンポーネントの ``CMakeLists.txt`` から、特定のコンポーネント（``component_name``）に対して UBSAN を有効にするには、ファイルの末尾に次を追加します。

.. code-block:: none

    target_compile_options(${COMPONENT_LIB} PRIVATE "-fsanitize=undefined" "-fno-sanitize=shift-base")

UBSAN の出力
""""""""""""

UBSAN がエラーを検出すると、メッセージとバックトレースが出力されます。例:

.. code-block:: none

    Undefined behavior of type out_of_bounds

    Backtrace:0x4008b383:0x3ffcd8b0 0x4008c791:0x3ffcd8d0 0x4008c587:0x3ffcd8f0 0x4008c6be:0x3ffcd950 0x400db74f:0x3ffcd970 0x400db99c:0x3ffcd9a0

英語版の `IDF Monitor <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-monitor.html>`_ を使うと、バックトレースは関数名とソースコード上の位置へデコードされ、問題が起きた場所を指します（ここでは ``main.c:128`` です）。

.. code-block:: none

    0x4008b383: panic_abort at /path/to/esp-idf/components/esp_system/panic.c:367

    0x4008c791: esp_system_abort at /path/to/esp-idf/components/esp_system/system_api.c:106

    0x4008c587: __ubsan_default_handler at /path/to/esp-idf/components/esp_system/ubsan.c:152

    0x4008c6be: __ubsan_handle_out_of_bounds at /path/to/esp-idf/components/esp_system/ubsan.c:223

    0x400db74f: test_ub at main.c:128

    0x400db99c: app_main at main.c:56 (discriminator 1)

UBSAN が報告するエラーの種類は、次のとおりです。


.. list-table::
    :widths: 40 60
    :header-rows: 1

    * - 名前
      - 意味
    * - ``type_mismatch``、``type_mismatch_v1``
      - ポインタの値が正しくありません。NULL、アライメント違反、または指定された型と互換がありません。
    * - ``add_overflow``、``sub_overflow``、``mul_overflow``、``negate_overflow``
      - 加算、減算、乗算、符号反転での整数オーバーフローです。
    * - ``divrem_overflow``
      - 0 または ``INT_MIN`` による整数の除算です。
    * - ``shift_out_of_bounds``
      - 左シフトまたは右シフト演算子でのオーバーフローです。
    * - ``out_of_bounds``
      - 配列の範囲外へのアクセスです。
    * - ``unreachable``
      - 到達しないはずのコードが実行されました。
    * - ``missing_return``
      - 値を返すべき関数が、値を返さずに終了しました（C++ のみ）。
    * - ``vla_bound_not_positive``
      - 可変長配列のサイズが正の値ではありません。
    * - ``load_invalid_value``
      - ``bool`` または ``enum`` （C++ のみ）の変数の値が不正です（範囲外）。
    * - ``nonnull_arg``
      - ``nonnull`` 属性付きで宣言された関数に、NULL 引数が渡されました。
    * - ``nonnull_return``
      - ``returns_nonnull`` 属性付きで宣言された関数が、NULL を返しました。
    * - ``builtin_unreachable``
      - ``__builtin_unreachable`` 関数が呼ばれました。
    * - ``pointer_overflow``
      - ポインタ演算でのオーバーフローです。
