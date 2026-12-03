************
IDF モニター
************

:link_to_translation:`en:[English]`

IDF モニターは esp-idf-monitor_ パッケージをシリアルターミナルプログラムとして使い、ターゲットデバイスのシリアルポートとの送受信を中継します。ESP-IDF 固有の機能も提供します。

IDF モニターは ESP-IDF プロジェクトから ``idf.py monitor`` を実行して起動できます。

キーボードショートカット
========================

IDF モニターを操作しやすくするため、表に示すキーボードショートカットを使用してください。これらはカスタマイズ可能です。詳細は `Configuration File`_ 節を参照してください。

.. list-table::
   :header-rows: 1
   :widths: 15 25 55

   * - キーボードショートカット
     - 動作
     - 説明
   * - Ctrl + ]
     - プログラムを終了
     -
   * - Ctrl + T
     - メニューエスケープキー
     - 押したあと、以下のいずれかのキーを押します。
   * - * Ctrl + T
     - メニュー文字自体をリモートへ送信
     -
   * - * Ctrl + ]
     - 終了文字自体をリモートへ送信
     -
   * - * Ctrl + P
     - RTS/DTR ラインでターゲットをブートローダへリセットしアプリを一時停止
     - RTS と DTR ライン（接続されている場合）でターゲットをブートローダにリセットします。ボードのアプリケーション実行を止め、他デバイスの起動を待つときに有用です。詳細は :ref:`target-reset-into-bootloader` を参照してください。
   * - * Ctrl + R
     - RTS でターゲットボードをリセット
     - RTS ライン（接続されている場合）でターゲットボードをリセットし、アプリケーションを再開します。
   * - * Ctrl + F
     - プロジェクトをビルドしてフラッシュ
     - idf_monitor を一時停止してプロジェクトの ``flash`` ターゲットを実行し、その後 idf_monitor を再開します。変更されたソースファイルは再コンパイルされ再フラッシュされます。以前フラッシュしたバイナリがある場合は既定で :ref:`高速再フラッシュ <flash-with-idf-py>` を使用します。idf_monitor が引数 ``-E`` で起動されている場合はターゲット ``encrypted-flash`` が実行されます。
   * - * Ctrl + E (or E)
     - プロジェクトをビルドしてフルフラッシュ
     - Ctrl + F と同様（``flash`` ターゲットを実行）ですが、環境変数 ``IDF_FLASH_FULL`` を設定して高速再フラッシュを無効にします。``idf.py flash -a`` / ``--all`` と同等です。idf_monitor が引数 ``-E`` で起動されている場合はターゲット ``encrypted-flash`` が実行されます。esp-idf-monitor 1.10.0 以降が必要です。
   * - * Ctrl + A (or A)
     - アプリのみをビルドしてフラッシュ
     - idf_monitor を一時停止して ``app-flash`` ターゲットを実行し、その後 idf_monitor を再開します。``flash`` ターゲットと似ていますが、メインアプリのみビルド・再フラッシュされます。idf_monitor が引数 ``-E`` で起動されている場合はターゲット ``encrypted-app-flash`` が実行されます。
   * - * Ctrl + Y
     - 画面へのログ出力の表示/停止を切り替え
     - 有効中は受信シリアルデータをすべて破棄します。モニターを終了せずにログ出力を素早く一時停止して確認できます。
   * - * Ctrl + L
     - ファイルへのログ保存の開始/停止を切り替え
     - カレントワーキングディレクトリにファイルを作成し、同じショートカット（または IDF モニター終了）で無効化するまで出力をそのファイルに書き込みます。
   * - * Ctrl + I (or I)
     - タイムスタンプ表示の開始/停止を切り替え
     - IDF モニターは各行の先頭にタイムスタンプを表示できます。形式は ``--timestamp-format`` コマンドライン引数で変更できます。
   * - * Ctrl + H (or H)
     - すべてのキーボードショートカットを表示
     -
   * - * Ctrl + X (or X)
     - プログラムを終了
     -
   * - Ctrl + C
     - 実行中のアプリケーションを中断
     - IDF モニターを一時停止し、実行時に GDB_ プロジェクトデバッガでアプリケーションをデバッグします。ランタイム GDBStub （``CONFIG_ESP_SYSTEM_GDBSTUB_RUNTIME``）の有効化が必要です。

``Ctrl-]`` と ``Ctrl-T`` 以外に押されたキーはすべてシリアルポートへ送信されます。


自動カラー表示
==============

IDF モニターはログレベルに基づいて出力に自動で色を付けます。冗長なログ整形を避けてシリアルコンソール経由の転送バイト数を減らし、ログ送信の遅延低減によりパフォーマンスが向上することがあります。プリコンパイルライブラリ（Wi-Fi など）への色付けやアプリケーションバイナリサイズ削減にも寄与します。

自動カラー表示は既定で有効です。無効にするにはコマンドラインオプション ``--disable-auto-color`` を使用してください。

色付けはログレベルの後に、オプションのタイムスタンプとタグに基づきます。{IDF_TARGET_NAME} 側で色付けを有効にするにはログの色付け （``CONFIG_LOG_COLORS``）を参照してください。

ログの詳細は :doc:`Logging <../../api-reference/system/log>` を参照してください。

.. note::

    メッセージに改行が含まれると自動カラー表示は正しく動作しません。この場合 IDF モニターはメッセージの最初の行のみ色付けします。


ESP-IDF 固有の機能
==================

自動アドレスデコード
~~~~~~~~~~~~~~~~~~~~

チップが実行可能コードを指す 16 進アドレスを出力すると、IDF モニターはソースコード内の位置（ファイル名と行番号）を検索し、次の行に黄色で表示します。

.. highlight:: none

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

  ESP-IDF アプリがクラッシュしてパニックすると、次のようなレジスタダンプとバックトレースが出力されます::

      Guru Meditation Error of type StoreProhibited occurred on core  0. Exception was unhandled.
      Register dump:
      PC      : 0x400f360d  PS      : 0x00060330  A0      : 0x800dbf56  A1      : 0x3ffb7e00
      A2      : 0x3ffb136c  A3      : 0x00000005  A4      : 0x00000000  A5      : 0x00000000
      A6      : 0x00000000  A7      : 0x00000080  A8      : 0x00000000  A9      : 0x3ffb7dd0
      A10     : 0x00000003  A11     : 0x00060f23  A12     : 0x00060f20  A13     : 0x3ffba6d0
      A14     : 0x00000047  A15     : 0x0000000f  SAR     : 0x00000019  EXCCAUSE: 0x0000001d
      EXCVADDR: 0x00000000  LBEG    : 0x4000c46c  LEND    : 0x4000c477  LCOUNT  : 0x00000000

      Backtrace: 0x400f360d:0x3ffb7e00 0x400dbf56:0x3ffb7e20 0x400dbf5e:0x3ffb7e40 0x400dbf82:0x3ffb7e60 0x400d071d:0x3ffb7e90

  IDF モニターはダンプに詳細を追加します::

      Guru Meditation Error of type StoreProhibited occurred on core  0. Exception was unhandled.
      Register dump:
      PC      : 0x400f360d  PS      : 0x00060330  A0      : 0x800dbf56  A1      : 0x3ffb7e00
      0x400f360d: do_something_to_crash at /home/gus/esp/32/idf/examples/get-started/hello_world/main/./hello_world_main.c:57
      (inlined by) inner_dont_crash at /home/gus/esp/32/idf/examples/get-started/hello_world/main/./hello_world_main.c:52
      A2      : 0x3ffb136c  A3      : 0x00000005  A4      : 0x00000000  A5      : 0x00000000
      A6      : 0x00000000  A7      : 0x00000080  A8      : 0x00000000  A9      : 0x3ffb7dd0
      A10     : 0x00000003  A11     : 0x00060f23  A12     : 0x00060f20  A13     : 0x3ffba6d0
      A14     : 0x00000047  A15     : 0x0000000f  SAR     : 0x00000019  EXCCAUSE: 0x0000001d
      EXCVADDR: 0x00000000  LBEG    : 0x4000c46c  LEND    : 0x4000c477  LCOUNT  : 0x00000000

      Backtrace: 0x400f360d:0x3ffb7e00 0x400dbf56:0x3ffb7e20 0x400dbf5e:0x3ffb7e40 0x400dbf82:0x3ffb7e60 0x400d071d:0x3ffb7e90
      0x400f360d: do_something_to_crash at /home/gus/esp/32/idf/examples/get-started/hello_world/main/./hello_world_main.c:57
      (inlined by) inner_dont_crash at /home/gus/esp/32/idf/examples/get-started/hello_world/main/./hello_world_main.c:52
      0x400dbf56: still_dont_crash at /home/gus/esp/32/idf/examples/get-started/hello_world/main/./hello_world_main.c:47
      0x400dbf5e: dont_crash at /home/gus/esp/32/idf/examples/get-started/hello_world/main/./hello_world_main.c:42
      0x400dbf82: app_main at /home/gus/esp/32/idf/examples/get-started/hello_world/main/./hello_world_main.c:33
      0x400d071d: main_task at /home/gus/esp/32/idf/components/{IDF_TARGET_PATH_NAME}/./cpu_start.c:254

.. only:: CONFIG_IDF_TARGET_ARCH_RISCV

  ESP-IDF アプリがクラッシュしてパニックすると、次のようなレジスタダンプとバックトレースが出力されます::

      abort() was called at PC 0x42067cd5 on core 0

      Stack dump detected
      Core  0 register dump:
      MEPC    : 0x40386488  RA      : 0x40386b02  SP      : 0x3fc9a350  GP      : 0x3fc923c0
      TP      : 0xa5a5a5a5  T0      : 0x37363534  T1      : 0x7271706f  T2      : 0x33323130
      S0/FP   : 0x00000004  S1      : 0x3fc9a3b4  A0      : 0x3fc9a37c  A1      : 0x3fc9a3b2
      A2      : 0x00000000  A3      : 0x3fc9a3a9  A4      : 0x00000001  A5      : 0x3fc99000
      A6      : 0x7a797877  A7      : 0x76757473  S2      : 0xa5a5a5a5  S3      : 0xa5a5a5a5
      S4      : 0xa5a5a5a5  S5      : 0xa5a5a5a5  S6      : 0xa5a5a5a5  S7      : 0xa5a5a5a5
      S8      : 0xa5a5a5a5  S9      : 0xa5a5a5a5  S10     : 0xa5a5a5a5  S11     : 0xa5a5a5a5
      T3      : 0x6e6d6c6b  T4      : 0x6a696867  T5      : 0x66656463  T6      : 0x62613938
      MSTATUS : 0x00001881  MTVEC   : 0x40380001  MCAUSE  : 0x00000007  MTVAL   : 0x00000000

      MHARTID : 0x00000000

      Stack memory:
      3fc9a350: 0xa5a5a5a5 0xa5a5a5a5 0x3fc9a3b0 0x403906cc 0xa5a5a5a5 0xa5a5a5a5 0xa5a5a5a50
      3fc9a370: 0x3fc9a3b4 0x3fc9423c 0x3fc9a3b0 0x726f6261 0x20292874 0x20736177 0x6c6c61635
      3fc9a390: 0x43502074 0x34783020 0x37363032 0x20356463 0x63206e6f 0x2065726f 0x000000300
      3fc9a3b0: 0x00000030 0x36303234 0x35646337 0x3c093700 0x0000002a 0xa5a5a5a5 0x3c0937f48
      3fc9a3d0: 0x00000001 0x3c0917f8 0x3c0937d4 0x0000002a 0xa5a5a5a5 0xa5a5a5a5 0xa5a5a5a5e
      3fc9a3f0: 0x0001f24c 0x000006c8 0x00000000 0x0001c200 0xffffffff 0xffffffff 0x000000200
      3fc9a410: 0x00001000 0x00000002 0x3c093818 0x3fccb470 0xa5a5a5a5 0xa5a5a5a5 0xa5a5a5a56
      .....

  IDF モニターはスタックダンプを解析してダンプに詳細を追加します::

    abort() was called at PC 0x42067cd5 on core 0
    0x42067cd5: __assert_func at /builds/idf/crosstool-NG/.build/riscv32-esp-elf/src/newlib/newlib/libc/stdlib/assert.c:62 (discriminator 8)

    Stack dump detected
    Core  0 register dump:
    MEPC    : 0x40386488  RA      : 0x40386b02  SP      : 0x3fc9a350  GP      : 0x3fc923c0
    0x40386488: panic_abort at /home/marius/esp-idf_2/components/esp_system/panic.c:367

    0x40386b02: rtos_int_enter at /home/marius/esp-idf_2/components/freertos/port/riscv/portasm.S:35

    TP      : 0xa5a5a5a5  T0      : 0x37363534  T1      : 0x7271706f  T2      : 0x33323130
    S0/FP   : 0x00000004  S1      : 0x3fc9a3b4  A0      : 0x3fc9a37c  A1      : 0x3fc9a3b2
    A2      : 0x00000000  A3      : 0x3fc9a3a9  A4      : 0x00000001  A5      : 0x3fc99000
    A6      : 0x7a797877  A7      : 0x76757473  S2      : 0xa5a5a5a5  S3      : 0xa5a5a5a5
    S4      : 0xa5a5a5a5  S5      : 0xa5a5a5a5  S6      : 0xa5a5a5a5  S7      : 0xa5a5a5a5
    S8      : 0xa5a5a5a5  S9      : 0xa5a5a5a5  S10     : 0xa5a5a5a5  S11     : 0xa5a5a5a5
    T3      : 0x6e6d6c6b  T4      : 0x6a696867  T5      : 0x66656463  T6      : 0x62613938
    MSTATUS : 0x00001881  MTVEC   : 0x40380001  MCAUSE  : 0x00000007  MTVAL   : 0x00000000

    MHARTID : 0x00000000

    Backtrace:
    panic_abort (details=details@entry=0x3fc9a37c "abort() was called at PC 0x42067cd5 on core 0") at /home/marius/esp-idf_2/components/esp_system/panic.c:367
    367     *((int *) 0) = 0; // NOLINT(clang-analyzer-core.NullDereference) should be an invalid operation on targets
    #0  panic_abort (details=details@entry=0x3fc9a37c "abort() was called at PC 0x42067cd5 on core 0") at /home/marius/esp-idf_2/components/esp_system/panic.c:367
    #1  0x40386b02 in esp_system_abort (details=details@entry=0x3fc9a37c "abort() was called at PC 0x42067cd5 on core 0") at /home/marius/esp-idf_2/components/esp_system/system_api.c:108
    #2  0x403906cc in abort () at /home/marius/esp-idf_2/components/newlib/abort.c:46
    #3  0x42067cd8 in __assert_func (file=file@entry=0x3c0937f4 "", line=line@entry=42, func=func@entry=0x3c0937d4 <__func__.8540> "", failedexpr=failedexpr@entry=0x3c0917f8 "") at /builds/idf/crosstool-NG/.build/riscv32-esp-elf/src/newlib/newlib/libc/stdlib/assert.c:62
    #4  0x4200729e in app_main () at ../main/iperf_example_main.c:42
    #5  0x42086cd6 in main_task (args=<optimized out>) at /home/marius/esp-idf_2/components/freertos/port/port_common.c:133
    #6  0x40389f3a in vPortEnterCritical () at /home/marius/esp-idf_2/components/freertos/port/riscv/port.c:129

各アドレスをデコードするため、IDF モニターはバックグラウンドで次のコマンドを実行します::

  {IDF_TARGET_TOOLCHAIN_PREFIX}-addr2line -pfiaC -e build/PROJECT.elf ADDRESS

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

  アドレスがアプリソースに一致しない場合、IDF モニターは ROM コードも確認します。ソースファイル名と行番号の代わりに、関数名の後に ``in ROM`` のみが表示されます::

    abort() was called at PC 0x40007c69 on core 0
    0x40007c69: ets_write_char in ROM

    Backtrace: 0x40081656:0x3ffb4ac0 0x40085729:0x3ffb4ae0 0x4008a7ce:0x3ffb4b00 0x40007c69:0x3ffb4b70 0x40008148:0x3ffb4b90 0x400d51d7:0x3ffb4c20 0x400e31bc:0x3ffb4c50 0x40087bc5:0x3ffb4c80
    0x40081656: panic_abort at /Users/espressif/esp-idf/components/esp_system/panic.c:452
    0x40085729: esp_system_abort at /Users/espressif/esp-idf/components/esp_system/port/esp_system_chip.c:90
    0x4008a7ce: abort at /Users/espressif/esp-idf/components/newlib/abort.c:38
    0x40007c69: ets_write_char in ROM
    0x40008148: ets_printf in ROM
    0x400d51d7: app_main at /Users/espressif/esp-idf/examples/get-started/hello_world/main/hello_world_main.c:49
    0x400e31bc: main_task at /Users/espressif/esp-idf/components/freertos/app_startup.c:208 (discriminator 13)
    0x40087bc5: vPortTaskWrapper at /Users/espressif/esp-idf/components/freertos/FreeRTOS-Kernel/portable/xtensa/port.c:162
    .....

.. only:: CONFIG_IDF_TARGET_ARCH_RISCV

  アドレスがアプリソースに一致しない場合、IDF モニターは ROM コードも確認します。ソースファイル名と行番号の代わりに、関数名の後に ``in ROM`` のみが表示されます::

    abort() was called at PC 0x400481c1 on core 0
    0x400481c1: ets_rsa_pss_verify in ROM

    Stack dump detected
    Core  0 register dump:
    MEPC    : 0x4038051c  RA      : 0x40383840  SP      : 0x3fc8f6b0  GP      : 0x3fc8b000
    0x4038051c: panic_abort at /Users/espressif/esp-idf/components/esp_system/panic.c:452
    0x40383840: __ubsan_include at /Users/espressif/esp-idf/components/esp_system/ubsan.c:313

    TP      : 0x3fc8721c  T0      : 0x37363534  T1      : 0x7271706f  T2      : 0x33323130
    S0/FP   : 0x00000004  S1      : 0x3fc8f714  A0      : 0x3fc8f6dc  A1      : 0x3fc8f712
    A2      : 0x00000000  A3      : 0x3fc8f709  A4      : 0x00000001  A5      : 0x3fc8c000
    A6      : 0x7a797877  A7      : 0x76757473  S2      : 0x00000000  S3      : 0x3fc8f750
    S4      : 0x3fc8f7e4  S5      : 0x00000000  S6      : 0x400481b0  S7      : 0x3c025841
    0x400481b0: ets_rsa_pss_verify in ROM
    .....

ROM ELF ファイルは ``IDF_PATH`` と ``ESP_ROM_ELF_DIR`` 環境変数に基づく場所から自動読み込みされます。``esp_idf_monitor`` を呼び出して特定の ROM ELF ファイルのパスを渡すことで上書きできます: ``python -m esp_idf_monitor --rom-elf-file [path to ROM ELF file]``。

.. note::

    環境変数 ``ESP_MONITOR_DECODE`` を ``0`` に設定するか、``python -m esp_idf_monitor --disable-address-decoding`` のようにコマンドラインオプションでアドレスデコードを無効にできます。

.. _idf-monitor-target-detection:

自動ターゲット検出
~~~~~~~~~~~~~~~~~~

既定では ``idf.py monitor`` はプロジェクトに設定されたターゲットに接続します。ただし未ビルドでターゲット未設定のプロジェクトでは任意のターゲットに接続でき、既定シリアルポート上のチップを自動検出してモニターに渡します。``idf.py set-target`` を先に呼ばずにクリーンなプロジェクトで ``idf.py monitor`` を実行できます。

接続時のターゲットリセット
~~~~~~~~~~~~~~~~~~~~~~~~~~

既定では IDF モニターは接続時にターゲットをリセットします。DTR と RTS シリアルラインでリセットします。接続時の自動リセットを防ぐには ``--no-reset`` オプションで起動してください（例: ``idf.py monitor --no-reset``）。環境変数 ``ESP_IDF_MONITOR_NO_RESET`` を ``1`` に設定しても同じ動作になります。

.. note::

    ``--no-reset`` オプションは特定ポートへの接続時（例: ``idf.py monitor --no-reset -p [PORT]``）も同様に適用されます。


.. _target-reset-into-bootloader:

ブートローダへのターゲットリセット
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

IDF モニターは、多くの環境で動作するよう調整された定義済みリセットシーケンスでチップをブートローダにリセットできます。さらにカスタムリセットシーケンスを設定でき、特殊な環境にも対応できます。

定義済みリセットシーケンスの使用
--------------------------------

IDF モニターの既定リセットシーケンスは幅広い環境で動作するよう設計されています。既定シーケンスでブートローダへリセットするには追加設定は不要です。

カスタムリセットシーケンス
--------------------------

上級ユーザーや特定ユースケース向けに、:ref:`configuration-file` でカスタムリセットシーケンスを設定できます。既定シーケンスが不十分な極端なケースで特に有用です。

カスタムリセットシーケンスを使う場合は、詳細を `IDF Monitor documentation`_ を参照してください。

GDBStub による GDB の起動
~~~~~~~~~~~~~~~~~~~~~~~~~

GDBStub はターゲット上で動作し、シリアルポート経由でホストと接続してデバッグコマンドを受け取るランタイムデバッグ機能です。メモリや変数の読み取り、コールスタックフレームの確認などに対応します。JTAG デバッグほど汎用ではありませんが、JTAG-USB ブリッジなど特別なハードウェアは不要で、通信はシリアルポートのみです。

ターゲットはランタイム GDBStub （``CONFIG_ESP_SYSTEM_GDBSTUB_RUNTIME``）を設定するとバックグラウンドで GDBStub を実行できます。シリアルポートに ``Ctrl+C`` が送られると GDBStub がプログラムをブレーク（停止）し、デバッグコマンドを処理します。

さらにパニック時の動作 （``CONFIG_ESP_SYSTEM_PANIC``）を ``GDBStub on panic`` に設定すると、クラッシュ時に GDBStub を実行できます。クラッシュ時 GDBStub はシリアル上に特殊な文字列パターンを出力して動作中であることを示します。

いずれの場合（``Ctrl+C`` の送信、または特殊パターンの受信）も、IDF モニターは自動で GDB を起動し、デバッグコマンドを送れます。GDB 終了後、RTS シリアルラインでターゲットをリセットします。このラインが未接続の場合はボードの Reset ボタンでリセットしてください。

.. note::

    バックグラウンドで IDF モニターは次のコマンドで GDB を起動します::

        {IDF_TARGET_TOOLCHAIN_PREFIX}-gdb -ex "set serial baud BAUD" -ex "target remote PORT" -ex interrupt build/PROJECT.elf :idf_target:`Hello NAME chip`


出力フィルタ
~~~~~~~~~~~~

IDF モニターは ``idf.py monitor --print-filter="xyz"`` のように起動でき、``--print-filter`` が出力フィルタ用パラメータです。既定は空文字列で、すべてが出力されます。``ESP_IDF_MONITOR_PRINT_FILTER`` 環境変数でも設定できます。

.. note::

   環境変数 ``ESP_IDF_MONITOR_PRINT_FILTER`` と引数 ``--print-filter`` の両方を使う場合、CLI 引数の設定が優先されます。

   出力制限は ``<tag>:<log_level>`` 形式の並びで指定でき、``<tag>`` はタグ文字列、``<log_level>`` は :doc:`logging <../../api-reference/system/log>` のレベルに対応する ``{N, E, W, I, D, V, *}`` の文字です。

たとえば ``--print_filter="tag1:W"`` は ``ESP_LOGW("tag1", ...)`` またはそれより低い冗長度（``ESP_LOGE("tag1", ...)`` など）で書かれた出力のみに一致して表示します。``<log_level>`` を省略するか ``*`` を使うと既定は Verbose レベルです。

.. note::

   コンパイル時に不要な出力を無効にするには、主に :doc:`logging library <../../api-reference/system/log>` を使います。IDF モニターの出力フィルタは再コンパイルなしにフィルタを調整できる二次的な手段です。

アプリのタグにスペース、アスタリスク ``*``、コロン ``:`` を含めないでください。出力フィルタ機能と互換性があります。

アプリ出力の最終行の後にキャリッジリターンがないと、フィルタが混乱することがあります。モニターは行の出力を始めた後、行を出力すべきでなかったと判明する場合があります。既知の問題で、直後に出力が続かない場合は常にキャリッジリターンを付けることで回避できます。

フィルタルールの例:
~~~~~~~~~~~~~~~~~~~

- ``*`` は任意のタグに一致します。ただし ``--print_filter="*:I tag1:E"`` では ``tag1`` についてはエラーのみ表示されます。``tag1`` ルールが ``*`` ルールより優先されるためです。
- 既定（空）ルールは ``*:V`` と同等です。Verbose 以下ですべてのタグに一致するため、すべてに一致します。
- ``"*:N"`` はログ関数の出力だけでなく ``printf`` などの出力も抑制します。これを避けるには ``*:E`` またはそれより高い冗長度を使います。
- ルール ``"tag1:V"``、``"tag1:v"``、``"tag1:"``、``"tag1:*"``、``"tag1"`` は同等です。
- ルール ``"tag1:W tag1:E"`` は ``"tag1:E"`` と同等です。同じタグ名の後続指定が前を上書きするためです。
- ルール ``"tag1:I tag2:W"`` は ``tag1`` を Info 以下、``tag2`` を Warning 以下のみ表示します。
- ルール ``"tag1:I tag2:W tag3:N"`` は実質的に前の例と同等です。``tag3:N`` により ``tag3`` は表示されません。
- ``"tag1:I tag2:W tag3:N *:V"`` における ``tag3:N`` は、``tag3:N`` がないと ``tag3`` メッセージが表示されうるため意味があります。``tag1`` と ``tag2`` のエラーは指定（以下）の冗長度で表示され、それ以外は既定で表示されます。

より複雑なフィルタの例
~~~~~~~~~~~~~~~~~~~~~~

次のログ断片はフィルタなしで取得したものです::

    load:0x40078000,len:13564
    entry 0x40078d4c
    E (31) esp_image: image at 0x30000 has invalid magic byte
    W (31) esp_image: image at 0x30000 has invalid SPI mode 255
    E (39) boot: Factory app partition is not bootable
    I (568) cpu_start: Pro cpu up.
    I (569) heap_init: Initializing. RAM available for dynamic allocation:
    I (603) cpu_start: Pro cpu start user code
    D (309) light_driver: [light_init, 74]:status: 1, mode: 2
    D (318) vfs: esp_vfs_register_fd_range is successful for range <54; 64) and VFS ID 1
    I (328) wifi: wifi driver task: 3ffdbf84, prio:23, stack:4096, core=0

フィルタオプション ``--print_filter="wifi esp_image:E light_driver:I"`` のキャプチャ出力は次のとおりです::

    E (31) esp_image: image at 0x30000 has invalid magic byte
    I (328) wifi: wifi driver task: 3ffdbf84, prio:23, stack:4096, core=0

オプション ``--print_filter="light_driver:D esp_image:N boot:N cpu_start:N vfs:N wifi:N *:V"`` の出力は次のとおりです::

    load:0x40078000,len:13564
    entry 0x40078d4c
    I (569) heap_init: Initializing. RAM available for dynamic allocation:
    D (309) light_driver: [light_init, 74]:status: 1, mode: 2


.. _idf-monitor-command-stream:

コマンドストリームモード
========================

対話的キーバインドにはモニター入力に TTY ターミナルが必要です。入力がパイプやファイルから来る、または入力がない場合（CI ジョブなど）は、モニターは自動でコマンドストリームモードに切り替わり、リダイレクトされた入力から行ベースのコマンドを読み取ります。

``--command-file`` でファイルから読むことは、複数の ``idf.py`` コマンドを連鎖するとき、他ツールの標準入力への影響を避けるため推奨されます。``idf.py monitor`` を ``flash`` なしで呼ぶ場合はパイプからの読み取りも安全です。以下に推奨ユースケースの例を示します。

.. code-block:: bash

    idf.py monitor --command-file commands.txt
    idf.py flash monitor --command-file commands.txt

stdin が TTY でない場合、``idf.py monitor`` へのパイプも動作します。

.. code-block:: bash

    printf 'reset\nexpect --timeout 10 ALL TESTS PASSED\n' | idf.py monitor

コマンド
~~~~~~~~

.. list-table::
    :widths: 30 70
    :header-rows: 1

    * - コマンド
      - 動作
    * - ``reset``
      - RTS ラインでチップをハードリセットします。
    * - ``flash``
      - ビルドシステムの ``flash`` ターゲットを実行します（既定で高速再フラッシュ）。
    * - ``flash-all``
      - 高速再フラッシュを無効にしてフルフラッシュで ``flash`` ターゲットを実行します（``idf.py flash -a`` と同等）。
    * - ``app-flash``
      - ビルドシステムの ``app-flash`` ターゲットを実行します。
    * - ``send <text>``
      - 設定された行末シーケンスの後に ``<text>`` をデバイスへ送信します。
    * - ``sleep <seconds>``
      - シリアル出力は継続しつつ、指定時間コマンド処理を一時停止します（浮動小数と ``inf`` を受け付けます）。
    * - ``expect <regex>``
      - ``re.search`` を使いシリアル行が Python 正規表現に一致するまで待ちます。
    * - ``expect --timeout <seconds> <regex>``
      - 正の有限時間まで一致を待ちます。タイムアウトはエラーを報告し残りのコマンドを中止します。
    * - ``output``
      - シリアル出力の画面表示を切り替えます。
    * - ``log``
      - ログファイルへの保存を切り替えます。
    * - ``timestamps``
      - シリアル出力へのタイムスタンプ付与を切り替えます。
    * - ``bootloader``
      - チップをダウンロード（ブートローダ）モードにリセットします。
    * - ``exit``
      - 保留中のシリアル出力をドレインしたあと IDF モニターを終了します。

空行と ``#`` で始まる行は無視されます。処理された各コマンドは標準エラーにエコーされ、標準出力をファイルへリダイレクトしてもスクリプトの進行が見えます。

``expect`` は新しい出力を待つ前に、最近受信した行の有界バッファも確認します。改行は一致前に除去されるため、``$`` アンカーは LF と CRLF の両方で動作します。行末のないプロンプトにも一致できます。

コマンドストリームの終了
~~~~~~~~~~~~~~~~~~~~~~~~

少なくとも 1 つコマンドを読んだ後、EOF でセッションが終了します。コマンドファイルは ``exit``、最後の ``expect``、または単に EOF で終えられます。開始時から標準入力が空の場合（``/dev/null`` へのリダイレクトや Docker を ``-i`` なしで実行など）、IDF モニターはウォッチ専用モードに入り、``Ctrl+C`` または ``SIGTERM`` で外部から停止するまでシリアル出力を表示し続けます。

例
~~

パターンを待って終了:

.. code-block:: bash

    printf 'expect ALL TESTS PASSED\n' | idf.py monitor > test.log

最終コマンドの ``expect`` により、パターン一致後にモニターが終了します。``--timeout`` がなければ無期限に待ちます。

最大 10 秒パターンを待つ:

.. code-block:: bash

    printf 'reset\nexpect --timeout 10 Hello world!\n' | idf.py monitor > boot.log

パターンが一致しないと後続コマンドは実行されません。IDF モニターは保留出力をドレインしてログをフラッシュしてから終了します。

デバイスをリセットして 10 秒分の起動出力を取得:

.. code-block:: bash

    printf 'reset\nsleep 10\n' | idf.py monitor > boot.log

空でないコマンドストリームでは EOF で終わるため ``exit`` は不要です。

コンソールアプリケーションの操作:

.. code-block:: bash

    idf.py monitor <<'EOF'
    reset
    expect esp>
    send free
    expect \d+
    exit
    EOF

ウォッチ専用モードで実行:

.. code-block:: bash

    idf.py monitor < /dev/null


.. note::

    コマンドストリームモードにはターミナルがないため、ターゲットの GDB stub から対話的 GDB セッションは開始できません。

このモードは ESP-IDF MCP の ``monitor device`` ツールで使われます。:ref:`mcp-monitor-device` を参照してください。


.. _configuration-file:
.. _Configuration File:

設定ファイル
============

``esp-idf-monitor`` は設定ファイルで既定動作を変更できます。カスタムキーバインドや、チップをブートローダモードにリセットするカスタムシーケンスの設定などに使えます。

設定ファイルの詳細は `IDF Monitor documentation`_ を参照してください。

ホスト側コマンドマーカー
========================

IDF モニターは、デバイスログ行が対応するマーカーで始まるときにホスト側ヘルパーコマンドを実行できます。

eFuse トークンデコード用に、ファームウェアログから次のいずれかを出力してください。

* ``IDF_MONITOR_EXECUTE_ESPEFUSE_SUMMARY <TOKEN> [extra arguments]``
* ``IDF_MONITOR_EXECUTE_ESPEFUSE_DUMP <TOKEN>``

マーカー検出時、モニターはホストで ``espefuse`` を呼び出し、デコード結果をインラインで表示します。

例 1（カスタムテーブル付きサマリー）:

.. code-block:: text

  I (441) app: IDF_MONITOR_EXECUTE_ESPEFUSE_SUMMARY EFSR:esp32c3:100:... --extend-efuse-table main/esp_efuse_custom_table.csv

この行は次に相当するホスト側コマンドを起動します。

.. code-block:: text

  espefuse --token EFSR:esp32c3:100:... --extend-efuse-table main/esp_efuse_custom_table.csv summary --active

例 2（生ダンプ）:

.. code-block:: text

  I (442) app: IDF_MONITOR_EXECUTE_ESPEFUSE_DUMP EFSR:esp32c3:100:...

この行は次に相当するホスト側コマンドを起動します。

.. code-block:: text

  espefuse --token EFSR:esp32c3:100:... dump

.. important::

    トークンペイロードは機密データとして扱ってください（特に ``EFSW`` / ``EFSRW``）。ステージング中で未焼成・未読保護のとき、平文で鍵値が露出することがあります。トークン形式と生成 API は `eFuse マネージャー（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/efuse.html>`_ を参照してください。


IDF モニターの既知の問題
========================

現在既知の問題は次のとおりです。

- メッセージに改行が含まれると、ログレベルを検出して自動カラー表示できません。この場合 IDF モニターは最初の行のみ色付けします。

  回避策として menuconfig でログの色付け （``CONFIG_LOG_COLORS``）を有効にできます。バイナリサイズやパフォーマンスへの影響がある場合があります。

- Windows では、IDF モニターを終了せずにターミナルを閉じると、一部ドライバがシリアルポートを解放しないことがあります。ポートを解放するには USB ケーブルの抜き差しが必要な場合や、再起動が必要な場合があります。CH9102 USB-UART ブリッジで観測されています。CP210x や CH340 など他のドライバは通常問題ありません。

  ターミナルを終了する前に IDF モニターを正しく閉じるか、別の USB-UART ブリッジの使用を検討してください。

IDF モニター使用時に他の問題がある場合は、`GitHub リポジトリ <https://github.com/espressif/esp-idf-monitor/issues>`_ で既知の問題と状況を確認してください。未報告の問題には新しい issue の作成をお勧めします。

.. _esp-idf-monitor: https://github.com/espressif/esp-idf-monitor
.. _IDF Monitor documentation: https://github.com/espressif/esp-idf-monitor/blob/v1.10.0/README.md#documentation
.. _gdb: https://sourceware.org/gdb/download/onlinedocs/
