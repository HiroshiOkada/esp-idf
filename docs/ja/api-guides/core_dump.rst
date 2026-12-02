コアダンプ
==========

:link_to_translation:`en:[English]`

概要
----

コアダンプは、致命的エラー発生時にパニックハンドラーが自動保存するソフトウェア状態情報の集合です。コアダンプは失敗時点のソフトウェア状態の事後解析に有用です。ESP-IDF はコアダンプ生成をサポートします。

コアダンプには失敗時点のシステム内すべてのタスクのスナップショットが含まれ、各スナップショットにはタスクの制御ブロック（TCB）とスタックがあります。タスクスナップショットを解析すると、どのタスクがどの命令（コード行）で、どのコールスタックがクラッシュにつながったかを調べられます。コアダンプ属性を付けた変数であれば、必要に応じて変数内容もダンプできます。

コアダンプデータは特定フォーマットのコアダンプファイルへ保存されます。詳細は英語版の `Core dump internals <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/core_dump_internals.html>`_ を参照してください。ただし ESP-IDF の ``idf.py`` コマンドには、コアダンプファイルのデコードと解析用のサブコマンドがあります。


設定
----

.. note::

    「Core dump」設定オプションは、ビルドに ``espcoredump`` コンポーネントが含まれる場合にのみ利用できます。プロジェクトにコアダンプを含めるには、``idf_component_register`` 登録時に ``REQUIRES`` または ``PRIV_REQUIRES`` で ``espcoredump`` コンポーネントを依存として追加してください。

送信先
^^^^^^

``CONFIG_ESP_COREDUMP_TO_FLASH_OR_UART`` オプションでコアダンプの有効/無効と、有効時の送信先を選びます。クラッシュ時に生成されたコアダンプファイルはフラッシュへ保存するか、UART 経由で接続ホストへ出力できます。


フォーマットとサイズ
^^^^^^^^^^^^^^^^^^^^

コアダンプファイルは ELF 形式で生成され、拡張機能により問題のあったタスクとクラッシュしたソフトウェアに関する包括的な情報を保存できます。ELF 形式は柔軟で、将来の改訂で追加情報の保存が拡張可能です。

``CONFIG_ESP_COREDUMP_MAX_TASKS_NUM`` オプションでコアダンプが保存するタスクスナップショット数を設定します。クラッシュしたタスクのレジスタとスタックは、このオプションに関係なく常に保存されます。他タスクは優先度順（最高優先度の Ready タスクから）に含まれます。

データ整合性チェック
^^^^^^^^^^^^^^^^^^^^

コアダンプファイルには SHA256 チェックサムが含まれ、ファイル整合性と破損の有無を検証します。SHA256 は複数ビットエラーを含む破損を高い確率で検出できます。

予約スタックサイズ
^^^^^^^^^^^^^^^^^^

コアダンプ処理は、他のすべてのタスクスタックを解析して保存する必要があるため、別スタックから実行されます。``CONFIG_ESP_COREDUMP_STACK_SIZE`` オプションでコアダンプ用スタックのサイズ（バイト数）を制御します。

0 バイトにするとコアダンプ処理は ISR スタック上で動作し、わずかにメモリを節約できます。0 より大きいと別スタックが生成されます。

.. note::

   別スタックを使う場合、コアダンプ処理自体がスタックオーバーフローを起こさないよう、推奨スタックサイズは 1300 バイト以上です。


.. only:: not esp32c5

    コアダンプメモリ領域
    ^^^^^^^^^^^^^^^^^^^^

    既定ではコアダンプは CPU レジスタ、タスクデータ、パニック理由の要約を保存します。``CONFIG_ESP_COREDUMP_CAPTURE_DRAM`` を選択すると、``.bss`` と ``.data`` セクションおよび ``heap`` データもダンプに含まれます。

    コアダンプは稼働時間（uptime）も保存し、``idf.py coredump-info`` は ``Uptime`` 行に出力します。これは ``esp_core_dump_write()`` 開始時点の :cpp:func:`esp_timer_get_time` の値で、カウントはアプリケーション起動の ``esp_timer_early_init()`` から始まります。ブートローダーと ``esp_timer_early_init()`` より前の起動コードで費やした時間は含まれないため、チップリセットから数えるログのタイムスタンプより短くなります。

    デバッグ体験向上のためこれらセクションのダンプを推奨しますが、コアダンプファイルは大きくなります。必要な追加ストレージはアプリケーションの DRAM 使用量に応じて変わります。

    .. only:: SOC_SPIRAM_SUPPORTED

        .. note::

            クラッシュしたタスクの TCB とスタックを除き、外部 RAM 上のデータはコアダンプファイルに保存されません。``EXT_RAM_BSS_ATTR`` や ``EXT_RAM_NOINIT_ATTR`` 属性の変数、``extram_bss`` セクションのデータが含まれます。

コアダンプをフラッシュへ
------------------------

コアダンプをフラッシュに保存する場合、専用のコアダンプパーティションに保存されます。コアダンプパーティションの指定により、フラッシュチップ上にコアダンプファイル用の領域が確保されます。

ESP-IDF の既定パーティションテーブルを使うとコアダンプパーティションは自動宣言されます。カスタムパーティションテーブルでは、次のようにコアダンプパーティションを宣言する必要があります。

.. code-block:: none

    # Name,   Type, SubType, Offset,  Size
    # Note: if you have increased the bootloader size, make sure to update the offsets to avoid overlap
    nvs,      data, nvs,     0x9000,  0x6000
    phy_init, data, phy,     0xf000,  0x1000
    factory,  app,  factory, 0x10000, 1M
    coredump, data, coredump,,        64K

.. important::

    デバイスで英語版の `フラッシュ暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/flash-encryption.html>`_ が有効な場合、コアダンプパーティション宣言に ``encrypted`` フラグを追加してください。暗号化パーティションから ``idf.py coredump-info`` または ``idf.py coredump-debug`` でコアダンプを読めないことに注意してください。ESP 上から読み取るとパーティションを自動復号して解析用に送るため、たとえば ``idf.py coredump-info -c <path-to-core-dump>`` の実行を推奨します。

    .. code-block:: none

        coredump, data, coredump,,       64K, encrypted

パーティション名に特別な要件はありません。アプリケーションのニーズに応じて選べますが、タイプは ``data``、サブタイプは ``coredump`` である必要があります。パーティションサイズ選択時は、コアダンプファイルに 20 バイトの固定オーバーヘッドとタスクごとに 12 バイトのオーバーヘッドがあることに注意してください。これには各タスクの TCB とスタックサイズは含みません。したがってパーティションサイズは少なくとも ``20 + max tasks number x (12 + TCB size + max task stack size)`` バイト必要です。

フラッシュからコアダンプを解析する一般的なコマンドの例:

.. code-block:: bash

    idf.py coredump-info

または

.. code-block:: bash

    idf.py coredump-debug


.. note::

    ``idf.py coredump-info`` と ``idf.py coredump-debug`` は ESP-IDF 環境で使いやすくするための `esp-coredump` ツールのラッパーです。詳細は :ref:`core_dump_commands` を参照してください。


コアダンプを UART へ
--------------------

コアダンプを UART へ出力する場合、出力ファイルは Base64 エンコードされます。``CONFIG_ESP_COREDUMP_DECODE`` オプションで、ESP-IDF モニターが自動デコードするか、手動デコード用にエンコードのまま保持するかを選べます。


自動デコード
^^^^^^^^^^^^

``CONFIG_ESP_COREDUMP_DECODE`` を UART コアダンプの自動デコードに設定すると、ESP-IDF モニターがデータを自動デコードし、関数アドレスをソース行に変換してモニターに表示します。ESP-IDF モニターへの出力は次のようなものです。

.. code-block:: none

    ===============================================================
    ==================== ESP32 CORE DUMP START ====================

    Crashed task handle: 0x3ffafba0, name: 'main', GDB name: 'process 1073413024'
    Crashed task is not in the interrupt context
    Panic reason: abort() was called at PC 0x400d66b9 on core 0
    Uptime: 5123456 us (5.123 s)

    ================== CURRENT THREAD REGISTERS ===================
    exccause       0x1d (StoreProhibitedCause)
    excvaddr       0x0
    epc1           0x40084013
    epc2           0x0
    ...
    ==================== CURRENT THREAD STACK =====================
    #0  0x4008110d in panic_abort (details=0x3ffb4f0b "abort() was called at PC 0x400d66b9 on core 0") at /builds/espressif/esp-idf/components/esp_system/panic.c:472
    #1  0x4008510c in esp_system_abort (details=0x3ffb4f0b "abort() was called at PC 0x400d66b9 on core 0") at /builds/espressif/esp-idf/components/esp_system/port/esp_system_chip.c:93
    ...
    ======================== THREADS INFO =========================
      Id   Target Id          Frame
    * 1    process 1073413024 0x4008110d in panic_abort (details=0x3ffb4f0b "abort() was called at PC 0x400d66b9 on core 0") at /builds/espressif/esp-idf/components/esp_system/panic.c:472
      2    process 1073413368 vPortTaskWrapper (pxCode=0x0, pvParameters=0x0) at /builds/espressif/esp-idf/components/freertos/FreeRTOS-Kernel/portable/xtensa/port.c:133
    ...
           TCB             NAME PRIO C/B  STACK USED/FREE
    ---------- ---------------- -------- ----------------
    0x3ffafba0             main      1/1         368/3724
    0x3ffafcf8            IDLE0      0/0         288/1240
    0x3ffafe50            IDLE1      0/0         416/1108
    ...
    ==================== THREAD 1 (TCB: 0x3ffafba0, name: 'main') =====================
    #0  0x4008110d in panic_abort (details=0x3ffb4f0b "abort() was called at PC 0x400d66b9 on core 0") at /builds/espressif/esp-idf/components/esp_system/panic.c:472
    #1  0x4008510c in esp_system_abort (details=0x3ffb4f0b "abort() was called at PC 0x400d66b9 on core 0") at /builds/espressif/esp-idf/components/esp_system/port/esp_system_chip.c:93
    ...
    ==================== THREAD 2 (TCB: 0x3ffafcf8, name: 'IDLE0') =====================
    #0  vPortTaskWrapper (pxCode=0x0, pvParameters=0x0) at /builds/espressif/esp-idf/components/freertos/FreeRTOS-Kernel/portable/xtensa/port.c:133
    #1  0x40000000 in ?? ()
    ...
    ======================= ALL MEMORY REGIONS ========================
    Name   Address   Size   Attrs
    ...
    .iram0.vectors 0x40080000 0x403 R XA
    .iram0.text 0x40080404 0xb8ab R XA
    .dram0.data 0x3ffb0000 0x2114 RW A
    ...
    ===================== ESP32 CORE DUMP END =====================
    ===============================================================

``CONFIG_ESP_COREDUMP_UART_DELAY`` で、コアダンプを UART へ出力する前に任意の遅延を追加できます。

手動デコード
^^^^^^^^^^^^

``CONFIG_ESP_COREDUMP_DECODE`` をデコードなしに設定すると、Base64 エンコードされたコアダンプ本体が、次のヘッダーとフッターに挟まれて UART へ出力されます。

.. code-block:: none

    ================= CORE DUMP START =================
    <body of Base64-encoded core dump, save it to file on disk>
    ================= CORE DUMP END ===================

コアダンプのテキスト本体は手動でファイルに保存することを推奨します。``CORE DUMP START`` と ``CORE DUMP END`` 行はコアダンプテキストファイルに含めてはいけません。保存したテキストは次のコマンドでデコードできます。

.. code-block:: bash

    idf.py coredump-info -c </path/to/saved/base64/text>

または

.. code-block:: bash

    idf.py coredump-debug -c </path/to/saved/base64/text>


.. _core_dump_commands:

コアダンプコマンド
------------------

ESP-IDF にはコアダンプの取得と解析用の専用コマンドがあります。

* ``idf.py coredump-info`` — フラッシュからコアダンプを読み、クラッシュタスクのレジスタ、コールスタック、システム内タスク一覧、メモリ領域、コアダンプに保存されたメモリ内容（TCB とスタック）を表示します。
* ``idf.py coredump-debug`` — フラッシュからコアダンプを読み、ELF として保存し、そのファイルで GDB デバッグセッションを実行します。メモリ、変数、タスク状態を手動で調べられます。コアダンプにすべてのメモリが保存されるわけではないため、意味のあるのはスタック上に割り当てられた変数の値だけであることに注意してください。

``idf.py coredump-info --help`` と ``idf.py coredump-debug --help`` で使用法の詳細を得られます。たとえばコアダンプをファイルに保存し、実行のたびにフラッシュから読み直す必要を避けられます。

``idf.py coredump-info`` はコアダンプから変数も表示できます。

* ``--print-var`` は変数または式を表示します。値ごとに 1 回使います。例: ``--print-var g_batt.mv --print-var "/x g_state.flags"``。GDB 形式文字（``/x`` など）は任意です。
* ``--print-all-vars`` は ``COREDUMP_*_ATTR`` 属性でコアダンプに配置したすべての変数を 16 進で表示します。

値は ``USER VARIABLES`` セクションに、``name = value`` 形式で 1 行ずつ表示されます。コアダンプにない値は ``<not in core dump>`` と表示されます。変数をコアダンプに配置する方法は :ref:`core_dump_dumping_variables` を参照してください。

.. code-block:: bash

    idf.py coredump-info --print-all-vars --print-var g_batt.mv --print-var "/x g_state.flags"

追加引数を渡したりカスタム ELF を使いたい上級ユーザーは、`esp-coredump <https://github.com/espressif/esp-coredump>`_ ツールを直接使えます。ESP-IDF 環境では次で情報を得られます。

.. code-block:: bash

    esp-coredump --help


バックトレース内の ROM 関数
---------------------------

クラッシュ時点で、一部またはクラッシュしたタスクのコールスタックに 1 つ以上の ROM 関数が含まれることがあります。ROM はプログラム ELF の一部ではないため、GDB はプロローグを解析してバックトレースをデコードしますが、最初に遭遇した ROM 関数でエラーメッセージとともに解析が壊れます。

この問題を回避するため、Espressif が提供する `ROM ELF <https://github.com/espressif/esp-rom-elfs/releases>`_ がターゲットとリビジョンに基づき ESP-IDF モニターが自動ロードします。ROM ELF の詳細は `esp-rom-elfs <https://github.com/espressif/esp-rom-elfs/blob/master/README.md>`_ を参照してください。


.. _core_dump_dumping_variables:

要求に応じた変数のダンプ
--------------------------

クラッシュの根本原因を理解するために変数の最終値を読みたいことがあります。コアダンプは、宣言変数に特別な属性を付けることで GDB 経由の変数データ取得をサポートします。


サポートされる表記と RAM 領域
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. list::

   * ``COREDUMP_DRAM_ATTR`` は変数をダンプに含まれる DRAM 領域へ配置します。
   :SOC_RTC_FAST_MEM_SUPPORTED or SOC_RTC_SLOW_MEM_SUPPORTED: * ``COREDUMP_RTC_ATTR`` は変数をダンプに含まれる RTC 領域へ配置します。
   :SOC_RTC_FAST_MEM_SUPPORTED: * ``COREDUMP_RTC_FAST_ATTR`` は変数をダンプに含まれる RTC_FAST 領域へ配置します。


例
^^^

1. `プロジェクト設定メニュー（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/kconfig/project-configuration-guide.html#project-configuration-menu>`_ で ``CONFIG_ESP_COREDUMP_TO_FLASH_OR_UART`` を有効にし、保存して終了します。

2. プロジェクトで DRAM 領域のグローバル変数を作成します。例:

.. code-block:: bash

   // uint8_t global_var;
   COREDUMP_DRAM_ATTR uint8_t global_var;

3. メインアプリケーションで任意の値を設定し、``assert(0)`` でクラッシュを起こします。

.. code-block:: bash

   global_var = 25;
   assert(0);

4. ターゲットデバイスにビルド、書き込み、実行し、ダンプ情報を待ちます。

5. 次のコマンドで GDB コアダンプを開始します。``PORT`` はデバイスの USB ポートです。

.. code-block:: bash

   idf.py coredump-debug

6. GDB シェルで ``p global_var`` と入力して変数内容を取得します。

.. code-block:: bash

   (gdb) p global_var
   $1 = 25 '\031'

関連ドキュメント
^^^^^^^^^^^^^^^^

- 英語版の `Core dump internals <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/core_dump_internals.html>`_
