プロセッサ間呼び出し（IPC）
============================

:link_to_translation:`en:[English]`

.. note::

    ここでの IPC は **"Inter-Processor Call"（プロセッサ間呼び出し）** の略であり、他のオペレーティングシステムで見られる "Inter-Process Communication"（プロセス間通信） **ではありません**。

概要
----

{IDF_TARGET_NAME} はデュアルコアであるため、特定のコールバックを特定のコアから実行しなければならないシナリオがあります。たとえば次のとおりです。

- 特定コアの割り込みソースへ ISR を割り当てる場合（特定コアの割り込みソースを解放する場合も同様）
- 特定のチップ（ESP32 など）で、特定のコア専用のメモリ（RTC Fast Memory など）にアクセスする場合
- 別コアのレジスタや状態を読み取る場合

IPC（Inter-Processor Call）機能により、呼び出し元コアから別のコア（ターゲットコア）上でコールバック関数の実行をトリガーできます。コールバックはタスクコンテキストまたは割り込みコンテキストのいずれかでターゲットコア上で実行されます。実行コンテキストに応じて、コールバック実装に異なる制約が適用されます。

タスクコンテキストでの IPC
--------------------------

IPC 機能は、アプリケーション起動時に各コア用の IPC タスクを作成することで、タスクコンテキストでのコールバック実行を実装します。呼び出し元コアがターゲットコア上でコールバックを実行する必要があるとき、コールバックはターゲットコアの IPC タスクのコンテキストで実行されます。

タスクコンテキストで IPC を使う際は、次を考慮してください。

- IPC コールバックは、できるだけ単純で短くするのが望ましいです。IPC コールバックは **ブロックしたり yield してはいけません**。
- IPC タスクは可能な限り最高優先度（つまり ``configMAX_PRIORITIES - 1``）で作成されます。

    - 呼び出し元優先度の使用 （``CONFIG_ESP_IPC_USES_CALLERS_PRIORITY``） が有効な場合、ターゲットコアの IPC タスクは、コールバック実行前にターゲットコアの現在優先度まで下げられます。
    - 呼び出し元優先度の使用 （``CONFIG_ESP_IPC_USES_CALLERS_PRIORITY``） が無効な場合、ターゲットコアは常に可能な限り最高優先度でコールバックを実行します。

- コールバックの複雑さに応じて、IPC タスクのスタックサイズを IPC タスクスタックサイズ （``CONFIG_ESP_IPC_TASK_STACK_SIZE``） で設定する必要がある場合があります。
- IPC 機能は内部でミューテックスにより保護されます。そのため、2 つ以上の呼び出し元コアからの同時 IPC 呼び出しは、先着順で直列化されます。

API の使い方
^^^^^^^^^^^^

タスクコンテキスト IPC コールバックには次の制約があります。

- コールバックは :cpp:type:`esp_ipc_func_t` 型でなければなりません。
- コールバックは **ブロックしたり yield してはいけません**。そうするとターゲットコアの IPC タスクがブロックまたは yield します。
- ``vTaskPrioritySet(NULL, x)`` のように、IPC タスクの状態を変更する呼び出しは避けてください。

IPC 機能は、ターゲットコアのタスクコンテキストでコールバックを実行する次の API を提供します。呼び出し元コアは、コールバックの実行が完了するまでブロックするか、実行が開始され次第すぐに戻れます。

- :cpp:func:`esp_ipc_call` はターゲットコア上で IPC 呼び出しをトリガーします。この関数は、ターゲットコアの IPC タスクがコールバックの実行を **開始する** までブロックします。
- :cpp:func:`esp_ipc_call_blocking` はターゲットコア上で IPC をトリガーします。この関数は、ターゲットコアの IPC タスクがコールバックの実行を **完了する** までブロックします。

割り込みコンテキストでの IPC
----------------------------

コアダンプ、GDB スタブ、各種単体テスト、ハードウェア暫定対処などでは、別コアの状態を迅速に取得する必要がある場合があります。IPC ISR 機能は、各コアで IPC 用に High Priority Interrupt を確保することで、High Priority Interrupt コンテキストからのコールバック実行を実装します。呼び出し元コアがターゲットコア上でコールバックを実行する必要があるとき、コールバックはターゲットコアの High Priority Interrupt のコンテキストで実行されます。

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

    このようなシナリオでは、IPC ISR 機能は `High Priority Interrupt <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/hlinterrupts.html>`_ コンテキストでのコールバック実行をサポートします。

High Priority Interrupt コンテキストで IPC を使う際は、次を考慮してください。

.. list::

    :CONFIG_IDF_TARGET_ARCH_XTENSA: - コールバックは High Priority Interrupt コンテキストで実行されるため、コールバックはすべてアセンブリで記述する必要があります。アセンブリコールバックの詳細は下記の API の使い方を参照してください。
    - 確保された High Priority Interrupt の優先度は、システムチェック割り込みレベル （``CONFIG_ESP_SYSTEM_CHECK_INT_LEVEL``） オプションに依存します。

コールバック実行時には、次を考慮してください。

.. list::

    - 呼び出し元コアは優先度レベル 3 以下の割り込みを無効にします。
    :CONFIG_IDF_TARGET_ARCH_XTENSA: - 確保された割り込みの優先度はシステムチェック割り込みレベル （``CONFIG_ESP_SYSTEM_CHECK_INT_LEVEL``） に依存しますが、IPC ISR コールバック実行中は、``CONFIG_ESP_SYSTEM_CHECK_INT_LEVEL`` の設定にかかわらず、ターゲットコアは優先度レベル 5 以下の割り込みを無効にします。
    :CONFIG_IDF_TARGET_ARCH_RISCV: - 確保された割り込みの優先度はシステムチェック割り込みレベル （``CONFIG_ESP_SYSTEM_CHECK_INT_LEVEL``） に依存しますが、IPC ISR コールバック実行中は、ターゲットコアはすべての割り込みを無効にします。

API の使い方
^^^^^^^^^^^^

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

    High Priority Interrupt IPC コールバックには次の制約があります。

    - コールバックは :cpp:type:`esp_ipc_isr_func_t` 型ですが、実装はすべてアセンブリで行う必要があります。
    - コールバックはレジスタウィンドウが無効な状態で ``CALLX0`` 命令により呼び出されます。したがってコールバックは次の制約があります。
        - ``entry`` や ``retw`` など、レジスタウィンドウ関連の命令を呼んではいけません。
        - レジスタウィンドウが無効なため、他の C 関数を呼んではいけません。
    - コールバックは 4 バイト整列アドレスの IRAM に配置する必要があります。
    - コールバックの呼び出し時、またはコールバックから戻る際に、レジスタ ``a2``、``a3``、``a4`` は自動的に保存/復元されるため、コールバック内で使えます。コールバックでは **それらのレジスタのみ** を使ってください。
        - ``a2`` にはコールバックの ``void *arg`` が入ります。
        - ``a3`` / ``a4`` はスクラッチレジスタとして自由に使えます。

.. only:: CONFIG_IDF_TARGET_ARCH_RISCV

    High Priority Interrupt IPC コールバックは :cpp:type:`esp_ipc_isr_func_t` 型であり、通常の割り込みハンドラーと同じ制約があります。コールバック関数は C で記述できます。

IPC 機能は、High Priority Interrupt コンテキストでコールバックを実行する次の API を提供します。

- :cpp:func:`esp_ipc_isr_call` はターゲットコア上で IPC 呼び出しをトリガーします。この関数は、ターゲットコアがコールバックの実行を **開始する** までビジーウェイトします。
- :cpp:func:`esp_ipc_isr_call_blocking` はターゲットコア上で IPC 呼び出しをトリガーします。この関数は、ターゲットコアがコールバックの実行を **完了する** までビジーウェイトします。

これらの関数は他の CPU を割り込み、High Priority Interrupt のコンテキストでコールバックを実行します。一般的な使用パターンは 2 つあります。

- 他の CPU と共有するクリティカルセクションに入らない単純なコールバックでは、:cpp:func:`esp_ipc_isr_call` または :cpp:func:`esp_ipc_isr_call_blocking` を直接呼び出します。
- 呼び出し元 CPU が他の CPU が使うクリティカルセクションに入る可能性がある場合、または他の CPU を停止したまま複数のコールバックを実行する必要がある場合は、まず :cpp:func:`esp_ipc_isr_stall_other_cpu` または :cpp:func:`esp_ipc_isr_stall_other_cpu_safe` で他の CPU を停止します。次に :cpp:func:`esp_ipc_isr_call` または :cpp:func:`esp_ipc_isr_call_blocking` でコールバックを実行します。操作完了後、:cpp:func:`esp_ipc_isr_release_other_cpu` で他の CPU を解放します。

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

    次のコードブロックは、ターゲットコアのサイクルカウントを読み取るだけの High Priority Interrupt IPC コールバック（アセンブリ）を示します。

    .. code-block:: asm

        /* esp_test_ipc_isr_get_cycle_count_other_cpu(void *arg) */
        // this function reads CCOUNT of the target core and stores it in arg.
        // use only a2, a3 and a4 regs here.
        .section    .iram1, "ax"
        .align      4
        .global     esp_test_ipc_isr_get_cycle_count_other_cpu
        .type       esp_test_ipc_isr_get_cycle_count_other_cpu, @function
        // Args:
        // a2 - void* arg
        esp_test_ipc_isr_get_cycle_count_other_cpu:
        rsr.ccount a3
        s32i    a3, a2, 0
        ret

    共有クリティカルセクションによるデッドロックが起こり得ない場合は、コールバックを直接呼び出せます。

    .. code-block:: c

        uint32_t cycle_count;
        esp_ipc_isr_call_blocking(esp_test_ipc_isr_get_cycle_count_other_cpu, (void *)&cycle_count);

    または、1 回以上の IPC 呼び出しの前に他の CPU を安全に停止します。

    .. code-block:: c

        while (esp_ipc_isr_stall_other_cpu_safe() != ESP_OK) {
            // Optionally, add a timeout or yield to avoid infinite loop
        }
        uint32_t cycle_count;
        esp_ipc_isr_call_blocking(esp_test_ipc_isr_get_cycle_count_other_cpu, (void *)&cycle_count);
        esp_ipc_isr_release_other_cpu();

    .. note::

        利用可能なスクラッチレジスタ数は、ほとんどの単純な用途には十分です。より多くのスクラッチレジスタが必要な場合、``void *arg`` はレジスタ保存領域として使うバッファを指せます。コールバックはより多くのレジスタを保存/復元できます。:example:`system/ipc/ipc_isr` を参照してください。

    .. note::

        High Priority Interrupt IPC コールバックのより多くの例は、:idf_file:`components/esp_system/port/arch/xtensa/esp_ipc_isr_routines.S` および :idf_file:`components/esp_system/test_apps/esp_system_unity_tests/main/port/arch/xtensa/test_ipc_isr.S` を参照してください。

.. only:: CONFIG_IDF_TARGET_ARCH_RISCV

    使用例は :idf_file:`examples/system/ipc/ipc_isr/riscv/main/main.c` を参照してください。

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

    使用例は :idf_file:`examples/system/ipc/ipc_isr/xtensa/main/main.c` を参照してください。

High Priority Interrupt IPC API は、ターゲットコアを停止/再開する次の便利関数も提供します。これらの API は High Priority Interrupt IPC を利用しますが、内部コールバックは独自に供給します。

.. list::

    :CONFIG_IDF_TARGET_ARCH_RISCV: - :cpp:func:`esp_ipc_isr_stall_other_cpu` はターゲットコアを停止します。呼び出し元コアはレベル 3 以下の割り込みを無効にし、ターゲットコアはすべての割り込みを無効にしたままビジーウェイトします。:cpp:func:`esp_ipc_isr_release_other_cpu` が呼ばれるまでビジーウェイトを続けます。
    :CONFIG_IDF_TARGET_ARCH_XTENSA: - :cpp:func:`esp_ipc_isr_stall_other_cpu` はターゲットコアを停止します。呼び出し元コアはレベル 3 以下の割り込みを無効にし、ターゲットコアはレベル 5 以下の割り込みを無効にしたままビジーウェイトします。:cpp:func:`esp_ipc_isr_release_other_cpu` が呼ばれるまでビジーウェイトを続けます。
    - :cpp:func:`esp_ipc_isr_stall_other_cpu_safe` は、他のコアがクリティカルセクションまたは ISR コンテキストにいない場合にのみ停止を試みます。他のコアがそのような状態にある場合、停止は安全でないとみなし、コアを解放してエラーを返します。
    - :cpp:func:`esp_ipc_isr_release_other_cpu` はターゲットコアを再開します。

アプリケーション例
------------------

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

    - :example:`system/ipc/ipc_isr/xtensa` は、High Priority Interrupt コンテキストで IPC ISR 機能を使い、他の CPU の状態を迅速に取得する方法を示します。2 つのアセンブリコールバックが、他コアの PS レジスタを返し、入力引数に基づく処理中にレジスタを保存/復元します。

.. only:: CONFIG_IDF_TARGET_ARCH_RISCV

    - :example:`system/ipc/ipc_isr/riscv` は、{IDF_TARGET_NAME} で High Priority Interrupt コンテキストに IPC ISR 機能を使う方法を示します。他の CPU の状態を迅速に取得する方法と、コールバック関数から複数の値を返す方法を含みます。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ipc.html>`_

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ipc.html>`_
