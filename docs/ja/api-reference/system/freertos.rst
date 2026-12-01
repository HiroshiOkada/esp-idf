FreeRTOS の概要
===============

:link_to_translation:`en:[English]`

概要
----

FreeRTOS はオープンソースの RTOS（リアルタイムオペレーティングシステム）カーネルで、ESP-IDF にコンポーネントとして組み込まれています。そのため、ESP-IDF のアプリケーションと、多くの ESP-IDF コンポーネントは FreeRTOS を前提に書かれています。FreeRTOS カーネルは、ESP チップで使えるすべてのアーキテクチャ（Xtensa と RISC-V）に移植されています。

さらに ESP-IDF は、マルチコアの ESP チップで SMP（対称型マルチプロセッシング）をサポートするため、複数の FreeRTOS 実装を提供します。この文書では、FreeRTOS コンポーネントの概要、ESP-IDF が提供する複数の FreeRTOS 実装、およびすべての実装に共通する点を説明します。

実装
----

`公式の FreeRTOS <https://www.freertos.org/index.html>`_ （以下、Vanilla FreeRTOS）はシングルコアの RTOS です。さまざまなマルチコアの ESP ターゲットに対応するため、ESP-IDF は次の FreeRTOS 実装をサポートします。

ESP-IDF FreeRTOS
^^^^^^^^^^^^^^^^

ESP-IDF FreeRTOS は Vanilla FreeRTOS v10.5.1 を基にした FreeRTOS 実装ですが、SMP をサポートするために大幅な変更が加えられています。ESP-IDF FreeRTOS がサポートするコアは最大 2 つ（デュアルコア SMP）ですが、この構成に合わせて、設計上より最適化されています。ESP-IDF FreeRTOS とその変更点の詳細は、:doc:`freertos_idf` を参照してください。

.. note::

    ESP-IDF FreeRTOS は、現在 ESP-IDF の既定の FreeRTOS 実装です。

.. only:: not (CONFIG_IDF_TARGET_ARCH_RISCV and SOC_HP_CPU_HAS_MULTIPLE_CORES)

    .. _amazon_smp_freertos:

    Amazon SMP FreeRTOS
    ^^^^^^^^^^^^^^^^^^^

    Amazon SMP FreeRTOS は、Amazon が公式にサポートする FreeRTOS の SMP 実装です。Amazon SMP FreeRTOS は N コア（3 つ以上のコア）をサポートできます。``CONFIG_FREERTOS_SMP`` オプションで有効にできます（ESP32 でのみ利用できます）。詳細は `Amazon SMP FreeRTOS の公式ドキュメント <https://freertos.org/symmetric-multiprocessing-introduction.html>`_ を参照してください。

    .. warning::

        Amazon SMP FreeRTOS の実装（および ESP-IDF への移植）は、現在実験的なベータ版です。動作が大きく変わったり、互換性のない API 変更が入ったりすることがあります。

設定
----

カーネルの設定
^^^^^^^^^^^^^^

Vanilla FreeRTOS では、ポートとアプリケーションが ``FreeRTOSConfig.h`` ヘッダーファイルにさまざまな ``#define config...`` マクロ定義を追加して、カーネルを設定します。Vanilla FreeRTOS は、カーネルの動作や機能を有効または無効にできるカーネル設定オプションの一覧をサポートします。

**ただし、ESP-IDF のすべての FreeRTOS ポートでは、FreeRTOSConfig.h ヘッダーファイルは非公開であり、ユーザーが変更してはいけません**。``FreeRTOSConfig.h`` にあるカーネル設定オプションの多くは、ESP-IDF が必要とするか、ESP-IDF がサポートしないため、ハードコードされています。ユーザーが設定できるカーネル設定オプションは、すべて menuconfig の ``Component Config/FreeRTOS/Kernel`` で公開されています。

ユーザーが設定できるカーネルオプションの一覧は、英語版の `Kconfig オプションリファレンス <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/kconfig-reference.html#configuration-options-reference>`_ を参照してください。次は、よく使うカーネル設定オプションの一部です。

- ``CONFIG_FREERTOS_UNICORE`` は、FreeRTOS をコア 0 だけで実行します。これは **Vanilla FreeRTOS を実行することと同等ではありません**。さらに、このオプションは :component:`freertos` 以外のコンポーネントの動作に影響することがあります。FreeRTOS をシングルコアで実行したときの影響は、ESP-IDF FreeRTOS を使う場合は :ref:`freertos-idf-single-core` を参照してください。それ以外の場合は、Amazon SMP FreeRTOS の公式ドキュメントを参照してください。代わりに、ESP-IDF コンポーネント内の ``CONFIG_FREERTOS_UNICORE`` の出現箇所を検索することもできます。

.. only:: not SOC_HP_CPU_HAS_MULTIPLE_CORES

    .. note::
        {IDF_TARGET_NAME} はシングルコアの SoC であるため、``CONFIG_FREERTOS_UNICORE`` は常に有効です。

- ``CONFIG_FREERTOS_ENABLE_BACKWARD_COMPATIBILITY`` は、v8.0 以降で非推奨になった一部の FreeRTOS マクロ、型、関数との後方互換性を有効にします。

ポートの設定
^^^^^^^^^^^^

カーネル設定に含まれない、その他の FreeRTOS 関連の設定オプションは、menuconfig の ``Component Config/FreeRTOS/Port`` で公開されています。これらのオプションでは、次のような項目を設定します。

- FreeRTOS ポート自体（ティックタイマーの選択、ISR のスタックサイズなど）
- FreeRTOS の実装やポートに追加された機能

FreeRTOS の使用
---------------

アプリケーションのエントリポイント
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Vanilla FreeRTOS とは異なり、ESP-IDF で FreeRTOS を使う場合、:cpp:func:`vTaskStartScheduler` と :cpp:func:`vTaskEndScheduler` を **呼んではいけません**。ESP-IDF が FreeRTOS を自動的に起動します。ユーザーは、アプリケーションのエントリポイントとなる ``void app_main(void)`` 関数を定義する必要があります。この関数は、ESP-IDF の起動時に自動的に呼び出されます。

- 通常は、``app_main`` からアプリケーションの残りのタスクを生成します。
- ``app_main`` 関数は、どの時点でも return できます（アプリケーションが終了する前でも構いません）。
- ``app_main`` 関数は ``main`` タスクから呼び出されます。

.. _freertos_system_tasks:

バックグラウンドタスク
^^^^^^^^^^^^^^^^^^^^^^

起動時に、ESP-IDF と FreeRTOS カーネルは、バックグラウンドで動作する複数のタスクを自動的に作成します（次の表）。

.. list-table:: 起動時に作成されるタスクの一覧
    :widths: 10 75 5 5 5
    :header-rows: 1

    * - タスク名
      - 説明
      - スタックサイズ
      - 親和性
      - 優先度
    * - アイドルタスク（ ``IDLEx`` ）
      - アイドルタスク（ ``IDLEx`` ）は各コアに対して作成され、そのコアにピン留めされます。``x`` はコア番号です。シングルコア構成が有効な場合、``x`` は省略されます。
      - ``CONFIG_FREERTOS_IDLE_TASK_STACKSIZE``
      - コア x
      - ``0``
    * - FreeRTOS タイマータスク（ ``Tmr Svc`` ）
      - アプリケーションが FreeRTOS タイマー API のいずれかを呼ぶと、FreeRTOS は Timer Service/Daemon タスクを作成します
      - ``CONFIG_FREERTOS_TIMER_TASK_STACK_DEPTH``
      - コア 0
      - ``CONFIG_FREERTOS_TIMER_TASK_PRIORITY``
    * - メインタスク（ ``main`` ）
      - ``app_main`` を呼ぶだけのタスクです。``app_main`` が return すると、このタスクは自分自身を削除します
      - ``CONFIG_ESP_MAIN_TASK_STACK_SIZE``
      - ``CONFIG_ESP_MAIN_TASK_AFFINITY``
      - ``1``
    * - IPC タスク（ ``ipcx`` ）
      - ``CONFIG_FREERTOS_UNICORE`` が false のとき、IPC タスク（ ``ipcx`` ）が各コアに対して作成され、そのコアにピン留めされます。IPC タスクは、プロセッサ間呼び出し（IPC）機能の実装に使われます。
      - ``CONFIG_ESP_IPC_TASK_STACK_SIZE``
      - コア x
      - ``24``
    * - ESP タイマータスク（ ``esp_timer`` ）
      - ESP-IDF は、ESP タイマーのコールバックを処理する ESP タイマータスクを作成します
      - ``CONFIG_ESP_TIMER_TASK_STACK_SIZE``
      - コア 0
      - ``22``

.. note::

    アプリケーションがほかの ESP-IDF 機能（たとえば Wi-Fi や Bluetooth）を使う場合、上の表のタスクに加えて、それらの機能が独自のバックグラウンドタスクを作成することがあります。

FreeRTOS の追加機能
-------------------

ESP-IDF は、リングバッファ、ESP-IDF 形式のティックフックとアイドルフック、TLSP 削除コールバックなど、FreeRTOS を補う機能を提供します。詳細は英語版の `FreeRTOS 追加機能 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/freertos_additions.html>`_ を参照してください。

.. _freertos-heap:

FreeRTOS ヒープ
---------------

Vanilla FreeRTOS は、独自の `ヒープ実装の選択肢 <https://www.freertos.org/a00111.html>`_ を提供します。ただし ESP-IDF はすでに独自のヒープを実装しているため（:doc:`mem_alloc` を参照）、ESP-IDF は Vanilla FreeRTOS が提供するヒープ実装を使いません。ESP-IDF のすべての FreeRTOS ポートは、FreeRTOS のメモリ割り当てと解放の呼び出し（たとえば ``pvPortMalloc()`` と ``pvPortFree()``）を、ESP-IDF のヒープ API（:cpp:func:`heap_caps_malloc` と :cpp:func:`heap_caps_free`）へ対応付けます。ただし FreeRTOS ポートは、FreeRTOS が動的に割り当てたメモリを、すべて内部メモリに配置します。

.. note::

    FreeRTOS のタスクやオブジェクトを外部メモリに置きたい場合は、次の方法を使えます。

    - ``...CreateWithCaps()`` API のいずれか（:cpp:func:`xTaskCreateWithCaps` や :cpp:func:`xQueueCreateWithCaps` など）で、タスクやオブジェクトを割り当てます。詳細は英語版の `追加 API <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/freertos_additions.html#freertos-idf-additional-api>`_ を参照してください。
    - :cpp:func:`heap_caps_malloc` で、それらのオブジェクト用の外部メモリを手動で割り当てます。そのあと、割り当てたメモリから ``...CreateStatic()`` 形式の FreeRTOS 関数のいずれかでオブジェクトを作成します。

アプリケーション例
------------------

- :example:`system/freertos/basic_freertos_smp_usage` は、{IDF_TARGET_NAME} の SMP アーキテクチャで、タスクの作成、通信、同期、バッチ処理に基本的な FreeRTOS API を使う方法を示します。

- :example:`system/freertos/real_time_stats` は、FreeRTOS の関数 `vTaskGetRunTimeStats()` を使い、FreeRTOS の実行時間全体ではなく、指定した期間についてのタスクの CPU 使用率を取得する方法を示します。
