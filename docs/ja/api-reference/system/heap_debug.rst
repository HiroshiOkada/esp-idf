ヒープメモリデバッグ
====================

:link_to_translation:`en:[English]`

概要
----

ESP-IDF は、:ref:`heap information <heap-information>` の取得、:ref:`heap corruption detection <heap-corruption>`、:ref:`kernel address sanitizer (KASAN) <heap-kasan>`、:ref:`heap tracing <heap-tracing>` 向けのツールを統合しています。これらはメモリ関連のバグ追跡に役立ちます。

ヒープメモリアロケーター全般については、:doc:`ヒープメモリの割り当て </api-reference/system/mem_alloc>` を参照してください。

.. _heap-information:

ヒープ情報
----------

ヒープの状態情報を取得するには、次の関数を呼び出します。

- :cpp:func:`heap_caps_get_free_size` は、ケーパビリティごとの現在の空きメモリを返します。
- :cpp:func:`heap_caps_get_largest_free_block` は、ヒープ内の最大空きブロック、つまり現時点で可能な最大の単一割り当てサイズを返します。この値を追跡し合計空きヒープと比較すると、ヒープの断片化を検出できます。
- :cpp:func:`heap_caps_get_minimum_free_size` は、起動時に登録されたヒープ全体の「低水位」を追跡します。:cpp:func:`heap_caps_add_region_with_caps` で実行時に追加されたヒープ（``app_main`` 以降など）は対象外です。
- :cpp:func:`heap_caps_get_info` は :cpp:class:`multi_heap_info_t` 構造体を返し、上記関数の情報に加えヒープ固有のデータ（割り当て数など）を含みます。
- :cpp:func:`heap_caps_print_heap_info` は :cpp:func:`heap_caps_get_info` の要約を stdout に出力します。
- :cpp:func:`heap_caps_dump` および :cpp:func:`heap_caps_dump_all` は、ヒープ内の各ブロック構造の詳細を出力します。出力量が大きくなることがあります。


.. _heap-allocation-free:

ヒープ割り当て/解放フック
--------------------------

割り当て/解放検知フックを使うと、成功した割り当て/解放のたびに通知を受けられます。

- :cpp:func:`esp_heap_trace_alloc_hook` を定義すると、成功したメモリ割り当てのたびに通知されます。
- :cpp:func:`esp_heap_trace_free_hook` を定義すると、成功したメモリ解放のたびに通知されます。

この機能はヒープフックの使用 （``CONFIG_HEAP_USE_HOOKS``） オプションで有効化します。:cpp:func:`esp_heap_trace_alloc_hook` と :cpp:func:`esp_heap_trace_free_hook` は弱い宣言（例：``__attribute__((weak))``）のため、両方のフック定義は必須ではありません。ISR から割り当て/解放が技術的には可能なため（**強く非推奨**）、:cpp:func:`esp_heap_trace_alloc_hook` と :cpp:func:`esp_heap_trace_free_hook` は ISR から呼ばれる可能性があります。

フック内でブロック操作やメモリ割り当て/解放（またはそれを行う API 呼び出し）は推奨されません。一般に実装は簡潔にし、重い処理はフック外で行うのが最善です。

割り当て/解放フックの定義例：

.. code-block:: c

  #include "esp_heap_caps.h"

  void esp_heap_trace_alloc_hook(void* ptr, size_t size, uint32_t caps)
  {
    ...
  }
  void esp_heap_trace_free_hook(void* ptr)
  {
    ...
  }

  void app_main()
  {
    ...
  }


.. _heap-allocation-failed:

メモリ割り当て失敗フック
------------------------

:cpp:func:`heap_caps_register_failed_alloc_callback` で、割り当てが失敗するたびに呼ばれるコールバックを登録できます。

さらに、割り当て失敗時のシステムアボート （``CONFIG_HEAP_ABORT_WHEN_ALLOCATION_FAILS``） を有効にすると、割り当て失敗のたびに自動的にアボートできます。

割り当て失敗コールバックの登録例：

.. code-block:: c

  #include "esp_heap_caps.h"

  void heap_caps_alloc_failed_hook(size_t requested_size, uint32_t caps, const char *function_name)
  {
    printf("%s was called but failed to allocate %d bytes with 0x%X capabilities. \n",function_name, requested_size, caps);
  }

  void app_main()
  {
      ...
      esp_err_t error = heap_caps_register_failed_alloc_callback(heap_caps_alloc_failed_hook);
      ...
      void *ptr = heap_caps_malloc(allocation_size, MALLOC_CAP_DEFAULT);
      ...
  }


.. _heap-corruption:

ヒープ破損検出
--------------

ヒープ破損検出により、さまざまなヒープメモリエラーを検出できます。

- 範囲外書き込みとバッファオーバーフロー
- 解放済みメモリへの書き込み
- 解放済みまたは未初期化メモリからの読み取り

3 段階の破損検出レベルがあり、段階ごとに前より細かく検出します。

.. list::
    - `Basic (No Poisoning)`_
    - `Light Impact`_
    - `Comprehensive`_

アサーション
^^^^^^^^^^^^

ヒープ実装（:component_file:`heap/multi_heap.c` など）には、ヒープが破損していると失敗する多数のアサーションがあります。最も効果的に検出するには、アサーションレベル （``CONFIG_COMPILER_OPTIMIZATION_ASSERTION_LEVEL``） でアサーションを有効にしてください。

ヒープ整合性アサーションが失敗すると、``CORRUPT HEAP: multi_heap.c:225 detected at 0x3ffbb71c`` のような行が出力されます。表示されるメモリアドレスは、破損した内容を持つヒープ構造体のアドレスです。

:cpp:func:`heap_caps_check_integrity_all` や関連関数を手動で呼び、要求されたヒープメモリ全体の整合性を確認することもできます。アサーションが無効でも使用可能です。エラーを検出すると、破損ヒープ構造体のアドレスとともにエラーが出力されます。

ヒープ破損の特定
^^^^^^^^^^^^^^^^

メモリ破損は、破損の原因が症状と無関係なこともあり、最も見つけにくいクラスのバグの一つです。ヒントは次のとおりです。

- ``CORRUPT HEAP:`` メッセージ付きのクラッシュにはスタックトレースが含まれることが多いですが、通常は有用ではありません。クラッシュはヒープ破損に気づいたときの症状です。破損そのものは別の場所・より早い時点で起きていることが多いです。
- ヒープメモリデバッグの `Configuration`_ レベルを "Light impact" または "Comprehensive" に上げると、最初に破損したメモリアドレスをより正確に示します。
- :cpp:func:`heap_caps_check_integrity_all` または :cpp:func:`heap_caps_check_integrity_addr` を定期的に呼び、破損が起きた正確な時点を絞り込みます。チェック位置を動かして破損したコード領域を「包囲」できます。
- 破損したメモリアドレスに基づき、:ref:`JTAG debugging <jtag-debugging-introduction>` でウォッチポイントを設定し、書き込み時に CPU を停止できます。
- JTAG がない場合でも破損のおおよその時刻が分かれば、:cpp:func:`esp_cpu_set_watchpoint` で事前にソフトウェアウォッチポイントを設定できます。例：``esp_cpu_set_watchpoint(0, (void *)addr, 4, ESP_WATCHPOINT_STORE)``。ウォッチポイントは CPU ごとで、現在動作中の CPU にだけ設定されます。どの CPU が破損させているか不明なら、両方の CPU で呼び出してください。
- バッファオーバーフローには、``HEAP_TRACE_ALL`` モードの `heap tracing`_ で、どの呼び出し元がどのアドレスを割り当てたかが分かります。詳細は `Heap Tracing To Find Heap Corruption`_ を参照してください。破損アドレスの直前のアドレスを割り当てた関数がオーバーフロー元の可能性があります。
- :cpp:func:`heap_caps_dump` または :cpp:func:`heap_caps_dump_all` で、破損領域周辺のヒープブロックを把握し、オーバーフロー/アンダーフローの手がかりにできます。

.. _Configuration:

設定
^^^^

一時的にヒープ破損検出レベルを上げると、より詳細な情報が得られます。

プロジェクト設定の ``Component config`` 内の ``Heap memory debugging`` メニューで、ヒープ破損検出 （``CONFIG_HEAP_CORRUPTION_DETECTION``） を次の 3 レベルのいずれかに設定できます。


Basic (No Poisoning)
++++++++++++++++++++

これが既定レベルです。特別なヒープ破損機能は既定で無効ですが、提供されるアサーションは有効です。ヒープの内部データ構造が上書き/破損しているように見えると、ヒープ破損エラーが出力されます。通常はバッファオーバーランまたは範囲外書き込みを示します。

アサーションが有効な場合、二重解放（同じメモリを 2 回解放）でもアサーションがトリガーされます。

Basic モードで :cpp:func:`heap_caps_check_integrity` を呼ぶと、すべてのヒープ構造の整合性をチェックし、破損のように見える場合にエラーを出力します。


Light Impact
++++++++++++

このレベルは "Basic" 検出機能を含みます。さらに割り当てられた各メモリブロックに head/tail の「カナリアバイト」でポイズンが付きます。アプリがカナリアを上書きすると破損とみなされ、整合性チェックが失敗します。

head カナリアワードは ``0xABBA1234`` （バイト順では ``3412BAAB``）、tail カナリアワードは ``0xBAAD5678`` （``7856ADBA``）です。

Basic チェックでも多くの範囲外書き込みは検出できますが、失敗検出までのオーバーランバイト数はヒープ特性に依存します。Light Impact は 1 バイトのオーバーランでも検出できるためより正確です。

ライトインパクトチェックを有効にすると、各割り当てが追加メタデータを使うためメモリ使用量が増えます。

Light Impact モードで :cpp:func:`heap_caps_free` が呼ばれるたび、解放するバッファの head/tail カナリアが期待値と一致するかチェックされます。

:cpp:func:`heap_caps_check_integrity` または :cpp:func:`heap_caps_check_integrity_all` 呼び出し時は、割り当て済みヒープメモリブロックすべてのカナリアが期待値と一致するかチェックされます。

いずれの場合も、割り当てブロックの先頭 4 バイト（ユーザーへ返すバッファの前）は ``0xABBA1234``、末尾 4 バイト（返したバッファの後）は ``0xBAAD5678`` であるべきです。

値が異なる場合はバッファアンダーランまたはオーバーランを示します。オーバーランは割り当てサイズを超えて書き込み未割り当て領域へ書き込むこと、アンダーランは割り当てサイズを超えて読み取り未割り当て領域を読むことを意味します。


Comprehensive
+++++++++++++

このレベルは "Light Impact" 機能を含みます。さらに未初期化アクセスと use-after-free をチェックします。このモードでは新規割り当てメモリは ``0xCE``、解放済みメモリは ``0xFE`` で埋められます。

Comprehensive モードは、:cpp:func:`heap_caps_malloc` または :cpp:func:`heap_caps_free` のたびにパターン設定とチェックが必要なため、実行時性能へ大きな影響があります。ただし subtle な破損を見つけやすくなります。デバッグ時のみ有効にし、本番では使わないことを推奨します。

:cpp:func:`heap_caps_check_integrity` または :cpp:func:`heap_caps_check_integrity_all` でも、割り当てパターン ``0xCE`` と解放パターン ``0xFE`` がチェックされます。

Comprehensive モードでのクラッシュ
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Comprehensive モードで ``0xCECECECE`` 関連アドレスの読み書きでクラッシュした場合、未初期化メモリを読んだことを示します。:cpp:func:`heap_caps_calloc` （ゼロ初期化）を使うか、使用前に初期化してください。``0xCECECECE`` はスタック上の自動変数にも見えることがあります。ESP-IDF では多くのタスクスタックは最初ヒープから割り当てられ、C ではスタックメモリは既定で未初期化です。

例外レジスタダンプに ``0xFEFEFEFE`` が見える場合、解放後のヒープメモリを読んでおり use-after-free バグです。解放後はヒープメモリにアクセスしないように変更してください。

:cpp:func:`heap_caps_malloc` または :cpp:func:`heap_caps_realloc` が、解放メモリに ``0xFEFEFEFE`` があることを期待していたのに別パターンだったためにクラッシュした場合、すでに解放されたメモリへ書き込む use-after-free があります。

Comprehensive モードでの手動ヒープチェック
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

:cpp:func:`heap_caps_check_integrity` または :cpp:func:`heap_caps_check_integrity_all` は ``0xFEFEFEFE``、``0xABBA1234``、``0xBAAD5678`` 関連のエラーを出力することがあります。チェッカーは所定パターンを期待し、見つからなければエラーになります。

- 解放済みヒープブロックでは全バイトが ``0xFE`` であることを期待します。それ以外は解放後メモリが誤って上書きされた use-after-free を示します。
- 割り当て済みブロックは Light Impact と同様です。head/tail のカナリア ``0xABBA1234`` と ``0xBAAD5678`` をチェックし、不一致はバッファオーバー/アンダーランを示します。


.. _heap-kasan:

カーネルアドレスサニタイザ（KASAN）
-----------------------------------

KASAN はコンパイラ支援のヒープおよび DRAM メモリ安全チェッカーです。有効時、GCC はシャドウメモリ領域に対するランタイムチェックでメモリロード/ストアを計装します。違反（バッファオーバーフロー、アンダーフロー、use-after-free など）はアクセス時点で報告されます。

コンパイラ KASAN （``CONFIG_COMPILER_KASAN``） を有効にします。このオプションは実験的マークのため、先に実験的機能の有効化 （``CONFIG_IDF_EXPERIMENTAL_FEATURES``） を有効にしてください。

KASAN は開発・デバッグ時に最も有用です。

- 割り当てレッドゾーン設定（KASAN ヒープレッドゾーンサイズ （``CONFIG_KASAN_HEAP_REDZONE_SIZE``） を参照）によりヒープ範囲外アクセスを検出
- 解放ブロック検疫（KASAN 検疫サイズ （``CONFIG_KASAN_QUARANTINE_SIZE``） を参照）を有効にすると use-after-free を捕捉可能
- 多くのアプリ/コンポーネントコードを計装。低レベル HAL/ROM/ブートローダーは自動除外

トレードオフ：

- 計装コンポーネントのコードサイズは通常 1.5〜3 倍
- シャドウメモリは内部 DRAM をおおよそ 42〜64 KiB 確保（ターゲット依存）
- ランタイムオーバーヘッドは大きい。本番ファームウェアでは有効にしないでください

KASAN は独自のヒープフックとレッドゾーン方式を使います。ヒープポイズニングと同時有効化しないでください。ヒープ破損検出 （``CONFIG_HEAP_CORRUPTION_DETECTION``） は ``Basic (no poisoning)`` （既定）のままにしてください。

意図的な障害注入と回帰テストは ``tools/test_apps/system/kasan_test`` の ``kasan_test`` アプリを参照してください。


.. _heap-task-tracking:

ヒープタスクトラッキング
------------------------

ヒープタスクトラッキング （``CONFIG_HEAP_TASK_TRACKING``） で有効化できます。

起動以降に作成された各タスクのヒープ使用量を追跡し、getter または任意ストリームへのダンプで統計にアクセスできます。メモリ使用パターンとメモリリークの可能性特定に有用です。

削除タスクの統計保持 （``CONFIG_HEAP_TRACK_DELETED_TASKS``） を有効にすると、タスク削除後も統計を保持できます。

.. note::

    ヒープタスクトラッキングは静的割り当てタスクの削除を検出できません。以下の節を読む際、静的タスクは常に生存しているとみなされる点に留意してください。

デバッグ以外の目的での使用は、次の理由から強く非推奨です。

.. list::

    - 割り当て追跡と統計保存には無視できない RAM オーバーヘッドがあります。
    - 各割り当て/解放の追加処理によりヒープアロケーター全体の性能が大きく低下します。

.. note::

    ヒープタスクトラッキング機能が割り当てるメモリは、ダンプや統計アクセスでは見えません。

統計と情報の構造
^^^^^^^^^^^^^^^^

タスクごとに統計は 3 レベルに分類されます。

.. list::

    - タスクレベル統計
    - ヒープレベル統計
    - 割り当てレベル統計

タスクレベル統計の内容：

.. list::

    - タスク名
    - タスクハンドル
    - タスク状態（実行中/削除済み）
    - ピークメモリ使用量（タスク存続期間中の最大使用量）
    - 現在のメモリ使用量
    - メモリを割り当てたヒープ数

ヒープレベル統計（タスクが使用する各ヒープ）：

.. list::

    - ヒープ名
    - ヒープケーパビリティ（優先度なし）
    - ヒープ総サイズ
    - 当該ヒープ上のタスクの現在使用量
    - 当該ヒープ上のタスクのピーク使用量
    - 当該ヒープでのタスクの割り当て回数

割り当てレベル統計（当該ヒープでの各割り当て）：

.. list::

    - 割り当てアドレス
    - 割り当てサイズ

統計と情報のダンプ
^^^^^^^^^^^^^^^^^^

:cpp:func:`heap_caps_print_single_task_stat_overview` は特定タスクのヒープ使用概要を出力ストリームへ出力します。

.. code-block:: text

  ┌────────────────────┬─────────┬──────────────────────┬───────────────────┬─────────────────┐
  │ TASK               │ STATUS  │ CURRENT MEMORY USAGE │ PEAK MEMORY USAGE │ TOTAL HEAP USED │
  ├────────────────────┼─────────┼──────────────────────┼───────────────────┼─────────────────┤
  │          task_name │ ALIVE   │                    0 │              7152 │               1 │
  └────────────────────┴─────────┴──────────────────────┴───────────────────┴─────────────────┘

:cpp:func:`heap_caps_print_all_task_stat_overview` は全タスク（削除タスクの統計保持 （``CONFIG_HEAP_TRACK_DELETED_TASKS``） が有効なら削除済み含む）の概要を出力します。

.. code-block:: text

  ┌────────────────────┬─────────┬──────────────────────┬───────────────────┬─────────────────┐
  │ TASK               │ STATUS  │ CURRENT MEMORY USAGE │ PEAK MEMORY USAGE │ TOTAL HEAP USED │
  ├────────────────────┼─────────┼──────────────────────┼───────────────────┼─────────────────┤
  │          task_name │ DELETED │                11392 │             11616 │               1 │
  │    other_task_name │ ALIVE   │                    0 │              9408 │               2 │
  │               main │ ALIVE   │                 3860 │              7412 │               2 │
  │               ipc1 │ ALIVE   │                   32 │                44 │               1 │
  │               ipc0 │ ALIVE   │                10080 │             10092 │               1 │
  │      Pre-scheduler │ ALIVE   │                 2236 │              2236 │               1 │
  └────────────────────┴─────────┴──────────────────────┴───────────────────┴─────────────────┘

.. note::

    "Pre-scheduler" というタスク名は、スケジューラ開始前の割り当てを表します。実タスクではないため、"status" フィールド（"ALIVE" 表示）は意味がなく無視してください。

:cpp:func:`heap_caps_print_single_task_stat` で特定タスクの完全統計を、:cpp:func:`heap_caps_print_all_task_stat` で全タスクの統計をダンプできます。

.. code-block:: text

  [...]
  ├ ALIVE: main, CURRENT MEMORY USAGE 308, PEAK MEMORY USAGE 7412, TOTAL HEAP USED 2:
  │    ├ HEAP: RAM, CAPS: 0x0010580e, SIZE: 344400, USAGE: CURRENT 220 (0%), PEAK 220 (0%), ALLOC COUNT: 2
  │    │    ├ ALLOC 0x3fc99024, SIZE 88
  │    │    ├ ALLOC 0x3fc99124, SIZE 132
  │    └ HEAP: RAM, CAPS: 0x0010580e, SIZE: 22308, USAGE: CURRENT 88 (0%), PEAK 7192 (32%), ALLOC COUNT: 5
  │         ├ ALLOC 0x3fce99f8, SIZE 20
  │         ├ ALLOC 0x3fce9a10, SIZE 12
  │         ├ ALLOC 0x3fce9a20, SIZE 16
  │         ├ ALLOC 0x3fce9a34, SIZE 20
  │         ├ ALLOC 0x3fce9a4c, SIZE 20
  [...]
  └ ALIVE: Pre-scheduler, CURRENT MEMORY USAGE 2236, PEAK MEMORY USAGE 2236, TOTAL HEAP USED 1:
      └ HEAP: RAM, CAPS: 0x0010580e, SIZE: 344400, USAGE: CURRENT 2236 (0%), PEAK 2236 (0%), ALLOC COUNT: 11
            ├ ALLOC 0x3fc95cb0, SIZE 164
            ├ ALLOC 0x3fc95dd8, SIZE 12
            ├ ALLOC 0x3fc95dfc, SIZE 12
            ├ ALLOC 0x3fc95e20, SIZE 16
            ├ ALLOC 0x3fc95e48, SIZE 24
            ├ ALLOC 0x3fc95e78, SIZE 88
            ├ ALLOC 0x3fc95ee8, SIZE 88
            ├ ALLOC 0x3fc95f58, SIZE 88
            ├ ALLOC 0x3fc95fc8, SIZE 88
            ├ ALLOC 0x3fc96038, SIZE 1312
            ├ ALLOC 0x3fc96570, SIZE 344

.. note::

    上記ダンプは可読性のため "[...]" で切り詰めており、**main** と **Pre-scheduler** のみを示しています。:cpp:func:`heap_caps_print_all_task_stat` （または :cpp:func:`heap_caps_print_single_task_stat`）呼び出し時の表示例です。

.. note::

    本節の API の詳細な使用例は :example:`system/heap_task_tracking/basic` を参照してください。

統計と情報の取得
^^^^^^^^^^^^^^^^

:cpp:func:`heap_caps_get_single_task_stat` で特定タスクの情報にアクセスできます。取得内容は :cpp:func:`heap_caps_print_single_task_stat` のダンプと同じです。

:cpp:func:`heap_caps_get_all_task_stat` で全タスク（削除タスクの統計保持 （``CONFIG_HEAP_TRACK_DELETED_TASKS``） が有効なら削除済み含む）の概要にアクセスできます。内容は :cpp:func:`heap_caps_print_all_task_stat` のダンプと同じです。

各 getter は、ヒープタスクトラッキングが統計を集めるデータ構造へのポインタを要求します。構造体はユーザーが静的または動的に割り当てる配列へのポインタを含みます。

配列サイズ（タスクごとの割り当て数、使用ヒープ数、起動以降のタスク数など）は見積もりが難しいため、:cpp:func:`heap_caps_alloc_single_task_stat_arrays` （または :cpp:func:`heap_caps_alloc_all_task_stat_arrays`）で動的割り当てできます。

同様に :cpp:func:`heap_caps_free_single_task_stat_arrays` （または :cpp:func:`heap_caps_free_all_task_stat_arrays`）で解放できます。

.. note::

    本節 API の詳細は :example:`system/heap_task_tracking/advanced` を参照してください。


.. _heap-tracing:
.. _heap tracing:

ヒープトレース
--------------

ヒープトレースは、メモリを割り当て/解放するコードをトレースできます。2 つのトレースモードをサポートします。

- スタンドアロン：トレースデータをオンボードに保持するため、収集情報のサイズは専用バッファに制限され、解析はオンボードコードで行います。収集情報へアクセス/ダンプする API がいくつかあります。
- ホストベース：app_trace ライブラリで JTAG 経由ホストへトレースデータを送るため、スタンドアロンの制限がありません。後から専用ツールで解析できます。

ヒープトレースは次の 2 つの機能を果たします。

- リークチェック：割り当てられたが解放されないメモリを見つけます。
- ヒープ使用解析：トレース実行中にメモリを割り当て/解放するすべての関数を表示します。

メモリリークの診断方法
^^^^^^^^^^^^^^^^^^^^^^

メモリリークが疑われる場合、まずプログラムのどの部分がリークしているか特定します。:ref:`heap information <heap-information>` の :cpp:func:`heap_caps_get_free_size` や関連関数で、アプリ存続期間のメモリ使用を追跡します。空きメモリが減り続け回復しない単一関数または一連の関数まで絞り込みます。


スタンドアロンモード
^^^^^^^^^^^^^^^^^^^^

リーク元と思われるコードを特定したら：

- ヒープトレース出力先 （``CONFIG_HEAP_TRACING_DEST``） オプションを有効にします。
- プログラムの早い段階で :cpp:func:`heap_trace_init_standalone` を呼び、メモリトレース記録用バッファを登録します。
- :cpp:func:`heap_trace_start` でシステム内のすべての malloc/free 記録を開始します。疑わしいコードの直前に呼び出します。
- 疑わしいコードの実行完了後 :cpp:func:`heap_trace_stop` でトレースを停止します。割り当てと解放の両方のトレースが止まります。
- :cpp:func:`heap_trace_alloc_pause` で新規割り当てのトレースを一時停止し、解放のトレースは続けます。疑わしいコードの直後に呼び、新規割り当てが記録されないようにします。
- :cpp:func:`heap_trace_dump` でヒープトレース結果をダンプします。

アプリケーションコードでの典型的な初期化・開始・停止の例：

.. code-block:: c

  #include "esp_heap_trace.h"

  #define NUM_RECORDS 100
  static heap_trace_record_t trace_record[NUM_RECORDS]; // This buffer must be in internal RAM

  ...

  void app_main()
  {
      ...
      ESP_ERROR_CHECK( heap_trace_init_standalone(trace_record, NUM_RECORDS) );
      ...
  }

  void some_function()
  {
      ESP_ERROR_CHECK( heap_trace_start(HEAP_TRACE_LEAKS) );

      do_something_you_suspect_is_leaking();

      ESP_ERROR_CHECK( heap_trace_stop() );
      heap_trace_dump();
      ...
  }

ヒープトレースの出力例は次の形式に似ます。

.. only:: CONFIG_IDF_TARGET_ARCH_RISCV

  .. code-block:: none

    ====== Heap Trace: 8 records (8 capacity) ======
        3 bytes (@ 0x3fcb26f8, Internal) allocated CPU 0 ccount 0x1e7af728 freed
        6 bytes (@ 0x3fcb4ff0, Internal) allocated CPU 0 ccount 0x1e7afc38 freed
        9 bytes (@ 0x3fcb5000, Internal) allocated CPU 0 ccount 0x1e7b01d4 freed
        12 bytes (@ 0x3fcb5010, Internal) allocated CPU 0 ccount 0x1e7b0778 freed
        15 bytes (@ 0x3fcb5020, Internal) allocated CPU 0 ccount 0x1e7b0d18 freed
        18 bytes (@ 0x3fcb5034, Internal) allocated CPU 0 ccount 0x1e7b12b8 freed
        21 bytes (@ 0x3fcb504c, Internal) allocated CPU 0 ccount 0x1e7b1858 freed
        24 bytes (@ 0x3fcb5068, Internal) allocated CPU 0 ccount 0x1e7b1dfc freed
    ====== Heap Trace Summary ======
    Mode: Heap Trace All
    0 bytes alive in trace (0/8 allocations)
    records: 8 (8 capacity, 8 high water mark)
    total allocations: 8
    total frees: 8
    ================================

  または、フレームポインタの使用 （``CONFIG_ESP_SYSTEM_USE_FRAME_POINTER``） オプションが有効でスタック深度が適切に設定されている場合の例は次のとおりです。

.. code-block:: none

  ====== Heap Trace: 8 records (8 capacity) ======
      6 bytes (@ 0x3fc9f620, Internal) allocated CPU 0 ccount 0x1a31ac84 caller 0x40376321:0x40376379
  0x40376321: heap_caps_malloc at /path/to/idf/examples/components/heap/heap_caps.c:84
  0x40376379: heap_caps_malloc_default at /path/to/idf/examples/components/heap/heap_caps.c:110

  freed by 0x403839e4:0x42008096
  0x403839e4: free at /path/to/idf/examples/components/newlib/heap.c:40
  0x42008096: test_func_74 at /path/to/idf/examples/components/heap/test_apps/heap_tests/main/test_heap_trace.c:104 (discriminator 3)

      9 bytes (@ 0x3fc9f630, Internal) allocated CPU 0 ccount 0x1a31b618 caller 0x40376321:0x40376379
  0x40376321: heap_caps_malloc at /path/to/idf/examples/components/heap/heap_caps.c:84
  0x40376379: heap_caps_malloc_default at /path/to/idf/examples/components/heap/heap_caps.c:110

  freed by 0x403839e4:0x42008096
  0x403839e4: free at /path/to/idf/examples/components/newlib/heap.c:40
  0x42008096: test_func_74 at /path/to/idf/examples/components/heap/test_apps/heap_tests/main/test_heap_trace.c:104 (discriminator 3)

      12 bytes (@ 0x3fc9f640, Internal) allocated CPU 0 ccount 0x1a31bfac caller 0x40376321:0x40376379
  0x40376321: heap_caps_malloc at /path/to/idf/examples/components/heap/heap_caps.c:84
  0x40376379: heap_caps_malloc_default at /path/to/idf/examples/components/heap/heap_caps.c:110

  freed by 0x403839e4:0x42008096
  0x403839e4: free at /path/to/idf/examples/components/newlib/heap.c:40
  0x42008096: test_func_74 at /path/to/idf/examples/components/heap/test_apps/heap_tests/main/test_heap_trace.c:104 (discriminator 3)

      15 bytes (@ 0x3fc9f650, Internal) allocated CPU 0 ccount 0x1a31c940 caller 0x40376321:0x40376379
  0x40376321: heap_caps_malloc at /path/to/idf/examples/components/heap/heap_caps.c:84
  0x40376379: heap_caps_malloc_default at /path/to/idf/examples/components/heap/heap_caps.c:110

  freed by 0x403839e4:0x42008096
  0x403839e4: free at /path/to/idf/examples/components/newlib/heap.c:40
  0x42008096: test_func_74 at /path/to/idf/examples/components/heap/test_apps/heap_tests/main/test_heap_trace.c:104 (discriminator 3)

      18 bytes (@ 0x3fc9f664, Internal) allocated CPU 0 ccount 0x1a31d2d4 caller 0x40376321:0x40376379
  0x40376321: heap_caps_malloc at /path/to/idf/examples/components/heap/heap_caps.c:84
  0x40376379: heap_caps_malloc_default at /path/to/idf/examples/components/heap/heap_caps.c:110

  freed by 0x403839e4:0x42008096
  0x403839e4: free at /path/to/idf/examples/components/newlib/heap.c:40
  0x42008096: test_func_74 at /path/to/idf/examples/components/heap/test_apps/heap_tests/main/test_heap_trace.c:104 (discriminator 3)

      21 bytes (@ 0x3fc9f67c, Internal) allocated CPU 0 ccount 0x1a31dc68 caller 0x40376321:0x40376379
  0x40376321: heap_caps_malloc at /path/to/idf/examples/components/heap/heap_caps.c:84
  0x40376379: heap_caps_malloc_default at /path/to/idf/examples/components/heap/heap_caps.c:110

  freed by 0x403839e4:0x42008096
  0x403839e4: free at /path/to/idf/examples/components/newlib/heap.c:40
  0x42008096: test_func_74 at /path/to/idf/examples/components/heap/test_apps/heap_tests/main/test_heap_trace.c:104 (discriminator 3)

      24 bytes (@ 0x3fc9f698, Internal) allocated CPU 0 ccount 0x1a31e600 caller 0x40376321:0x40376379
  0x40376321: heap_caps_malloc at /path/to/idf/examples/components/heap/heap_caps.c:84
  0x40376379: heap_caps_malloc_default at /path/to/idf/examples/components/heap/heap_caps.c:110

  freed by 0x403839e4:0x42008096
  0x403839e4: free at /path/to/idf/examples/components/newlib/heap.c:40
  0x42008096: test_func_74 at /path/to/idf/examples/components/heap/test_apps/heap_tests/main/test_heap_trace.c:104 (discriminator 3)

      6 bytes (@ 0x3fc9f6b4, Internal) allocated CPU 0 ccount 0x1a320698 caller 0x40376321:0x40376379
  0x40376321: heap_caps_malloc at /path/to/idf/examples/components/heap/heap_caps.c:84
  0x40376379: heap_caps_malloc_default at /path/to/idf/examples/components/heap/heap_caps.c:110

  ====== Heap Trace Summary ======
  Mode: Heap Trace All
  6 bytes alive in trace (1/8 allocations)
  records: 8 (8 capacity, 8 high water mark)
  total allocations: 9
  total frees: 8
  ================================

.. note::

    上記の例では `IDF Monitor <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-monitor.html>`_ が PC アドレスをソースファイルと行番号へ自動デコードします。

    レコードリストがオーバーフローすると ``(NB: Internal Buffer has overflowed, so trace data is incomplete.)`` がログされます。トレース期間を短くするか、トレースバッファのレコード数を増やしてください。

    :cpp:func:`heap_trace_dump` または :cpp:func:`heap_trace_dump_caps` 呼び出し中に新規エントリがトレースされると、サマリーに ``(NB: New entries were traced while dumping, so trace dump may have duplicate entries.)`` がログされます。

``HEAP_TRACE_LEAKS`` または ``HEAP_TRACE_ALL`` モードでは、まだ解放されていないトレース済み割り当てごとに 1 行出力されます。

.. list::

    - ``XX bytes`` は割り当てバイト数です。
    - ``@ 0x...`` は :cpp:func:`heap_caps_malloc` または :cpp:func:`heap_caps_calloc` が返したヒープアドレスです。
    - ``Internal`` または ``PSRAM`` は割り当てメモリの一般的な位置です。
    - ``CPU x`` は割り当て時に動作していた CPU（0 または 1）です。
    - ``ccount 0x...`` は割り当て時の CCOUNT（CPU サイクルカウント）レジスタ値です。CPU 0 と 1 で値は異なります。
    :CONFIG_IDF_TARGET_ARCH_XTENSA: - ``caller 0x...`` は :cpp:func:`heap_caps_malloc` 呼び出しのコールスタック（PC アドレスのリスト）です。上記のようにソースと行番号へデコードできます。

``HEAP_TRACE_LEAKS`` モードでは、メモリ解放時に関連レコードは破棄されます。

``HEAP_TRACE_ALL`` では：

.. list::

  :CONFIG_IDF_TARGET_ARCH_RISCV: - メモリ解放時、関連レコードはリストに残り、``freed`` フィールドが true になります。
  :CONFIG_IDF_TARGET_ARCH_XTENSA: - メモリ解放時、関連レコードの ``freed by`` フィールドに :cpp:func:`heap_caps_free` 呼び出しのコールスタック（PC アドレスリスト）が入ります。上記のようにデコードできます。
  - 最大レコード数に達すると、古いレコードは破棄され新しいレコードに置き換わります。

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

    各トレースエントリのコールスタック深さはヒープトレーススタック深度 （``CONFIG_HEAP_TRACING_STACK_DEPTH``） で設定できます。各割り当て最大 32 フレーム（既定 2）。フレームごとに ``heap_trace_record_t`` は 8 バイト増えます。

.. only:: CONFIG_IDF_TARGET_ARCH_RISCV

    既定では各トレースエントリのコールスタック深さは 0（呼び出し元 PC は記録されません。割り当てアドレス、サイズなどはトレースされます）。フレームポインタの使用 （``CONFIG_ESP_SYSTEM_USE_FRAME_POINTER``） を有効にしてスタックを辿り、ヒープトレーススタック深度 （``CONFIG_HEAP_TRACING_STACK_DEPTH``） で深さを設定します。各割り当て最大 32 フレーム（既定 2）。フレームごとに ``heap_trace_record_t`` は 8 バイト増えます。

最後に、トレース実行中に割り当てられたが解放されなかった「リーク」バイト総数と、それを表す割り当て総数が出力されます。

ハッシュマップによる性能向上
++++++++++++++++++++++++++++

既定ではヒープトレースは静的割り当ての双方向リンクリストでトレースレコードを保持します。リストが肥大化すると項目検索に時間がかかり、非常に多くのレコードを保存するとアプリが正しく動けなくなるほど非効率になります。

そのためヒープトレースハッシュマップ （``CONFIG_HEAP_TRACE_HASH_MAP``） を有効にするとハッシュマップでレコードを保持でき、大量レコードでも大きな性能低下を避けやすくなります。

各ハッシュマップエントリは同じハッシュ ID を共有するレコードの単方向リンクリストです。

レコードのハッシュ ID はトレース対象メモリへのポインタから計算されます。ハッシュ関数は Fowler-Noll-Vo を改良し、[0, hashmap size[ に均等分散します。hashmap サイズはヒープトレースハッシュマップサイズ （``CONFIG_HEAP_TRACE_HASH_MAP_SIZE``） で定義します。

.. note::

  .. list::

    - ヒープトレースハッシュマップサイズ （``CONFIG_HEAP_TRACE_HASH_MAP_SIZE``） はエントリ数です。保存可能なレコード総数は :cpp:func:`heap_trace_init_standalone` 呼び出し時にユーザーが定義します。``N`` が最大レコード数、``H`` が hashmap エントリ数なら、各エントリは最大 ``N / H`` レコードを含みます。
    - ハッシュマップは双方向リストを補完し置換しません。メモリオーバーヘッドが大きくなることがあります。
    :SOC_SPIRAM_SUPPORTED: - ハッシュマップ用メモリは動的割り当て（既定は内部メモリ）ですが、外部 RAM へのヒープトレースハッシュマップ配置 （``CONFIG_HEAP_TRACE_HASH_MAP_IN_EXT_RAM``） で外部 RAM に置けます（SPI RAM の有効化 （``CONFIG_SPIRAM``） が有効なとき利用可能）。

ホストベースモード
^^^^^^^^^^^^^^^^^^

リーク元と思われるコードを特定したら：

- ヒープトレース出力先 （``CONFIG_HEAP_TRACING_DEST``） を ``Host-Based`` に設定します。
- アプリトレース出力先 （``CONFIG_APPTRACE_DESTINATION``） を ``JTAG`` に設定します。
- ``idf_component.yml`` に ``espressif/esp_sysview`` マネージドコンポーネント依存を追加します。
- 外部トレースライブラリの使用 （``CONFIG_ESP_TRACE_LIB_EXTERNAL``） を有効にします。
- プログラムの早い段階で :cpp:func:`heap_trace_init_tohost` を呼び、JTAG ヒープトレースモジュールを初期化します。
- :cpp:func:`heap_trace_start` で全メモリ割り当て/解放呼び出しの記録を開始します。疑わしいコードの直前に呼び出します。

  ホストベースモードでは、この関数の引数は無視され、``HEAP_TRACE_ALL`` を渡したときと同様、すべての割り当て/解放がホストへ送られます。

- 疑わしいコード完了後 :cpp:func:`heap_trace_stop` でトレースを停止します。

ホストベースモードの典型的な初期化・開始・停止例：

.. code-block:: c

  #include "esp_heap_trace.h"

  ...

  void app_main()
  {
      ...
      ESP_ERROR_CHECK( heap_trace_init_tohost() );
      ...
  }

  void some_function()
  {
      ESP_ERROR_CHECK( heap_trace_start(HEAP_TRACE_LEAKS) );

      do_something_you_suspect_is_leaking();

      ESP_ERROR_CHECK( heap_trace_stop() );
      ...
  }

ホストでヒープトレースを収集・解析する手順：

1.  :ref:`Step 5. First Steps on ESP-IDF <get-started-build>` の説明どおりビルドしターゲットへダウンロードします。

2.  OpenOCD を実行します（`JTAG デバッグ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/index.html>`_ を参照）。

.. note::

    この機能には OpenOCD バージョン ``v0.10.0-esp32-20181105`` 以降が必要です。

3. GDB でトレースを自動開始/停止できます。専用の ``gdbinit`` ファイルを用意します。

.. code-block:: c

    target remote :3333

    mon reset halt
    maintenance flush register-cache

    tb heap_trace_start
    commands
    mon esp sysview start file:///tmp/heap.svdat
    c
    end

    tb heap_trace_stop
    commands
    mon esp sysview stop
    end

    c

このファイルにより GDB はターゲットへ接続しリセットし、:cpp:func:`heap_trace_start` のブレークポイントでトレースを開始します。:cpp:func:`heap_trace_stop` のブレークポイントで停止します。トレースデータは ``/tmp/heap_log.svdat`` に保存されます。

4. ``{IDF_TARGET_TOOLCHAIN_PREFIX}-gdb -x gdbinit </path/to/program/elf>`` で GDB を実行します。

5. プログラムが :cpp:func:`heap_trace_stop` で停止したら GDB を終了します。トレースデータは ``/tmp/heap.svdat`` に保存されます。

6. 処理スクリプト ``$IDF_PATH/tools/esp_app_trace/sysviewtrace_proc.py -p -b </path/to/program/elf> /tmp/heap_log.svdat`` を実行します。

ヒープトレース出力例は次の形式に似ます。

.. code-block::

  Parse trace from '/tmp/heap.svdat'...
  Stop parsing trace. (Timeout 0.000000 sec while reading 1 bytes!)
  Process events from '['/tmp/heap.svdat']'...
  [0.002244575] HEAP: Allocated 1 bytes @ 0x3ffaffd8 from task "alloc" on core 0 by:
  /home/user/projects/esp/esp-idf/examples/system/tracing/sysview_tracing_heap_log/main/sysview_heap_log.c:47
  /home/user/projects/esp/esp-idf/components/freertos/port.c:355 (discriminator 1)

  [0.002258425] HEAP: Allocated 2 bytes @ 0x3ffaffe0 from task "alloc" on core 0 by:
  /home/user/projects/esp/esp-idf/examples/system/tracing/sysview_tracing_heap_log/main/sysview_heap_log.c:48
  /home/user/projects/esp/esp-idf/components/freertos/port.c:355 (discriminator 1)

  [0.002563725] HEAP: Freed bytes @ 0x3ffaffe0 from task "free" on core 0 by:
  /home/user/projects/esp/esp-idf/examples/system/tracing/sysview_tracing_heap_log/main/sysview_heap_log.c:31 (discriminator 9)
  /home/user/projects/esp/esp-idf/components/freertos/port.c:355 (discriminator 1)

  [0.002782950] HEAP: Freed bytes @ 0x3ffb40b8 from task "main" on core 0 by:
  /home/user/projects/esp/esp-idf/components/freertos/tasks.c:4590
  /home/user/projects/esp/esp-idf/components/freertos/tasks.c:4590

  [0.002798700] HEAP: Freed bytes @ 0x3ffb50bc from task "main" on core 0 by:
  /home/user/projects/esp/esp-idf/components/freertos/tasks.c:4590
  /home/user/projects/esp/esp-idf/components/freertos/tasks.c:4590

  [0.102436025] HEAP: Allocated 2 bytes @ 0x3ffaffe0 from task "alloc" on core 0 by:
  /home/user/projects/esp/esp-idf/examples/system/tracing/sysview_tracing_heap_log/main/sysview_heap_log.c:47
  /home/user/projects/esp/esp-idf/components/freertos/port.c:355 (discriminator 1)

  [0.102449800] HEAP: Allocated 4 bytes @ 0x3ffaffe8 from task "alloc" on core 0 by:
  /home/user/projects/esp/esp-idf/examples/system/tracing/sysview_tracing_heap_log/main/sysview_heap_log.c:48
  /home/user/projects/esp/esp-idf/components/freertos/port.c:355 (discriminator 1)

  [0.102666150] HEAP: Freed bytes @ 0x3ffaffe8 from task "free" on core 0 by:
  /home/user/projects/esp/esp-idf/examples/system/tracing/sysview_tracing_heap_log/main/sysview_heap_log.c:31 (discriminator 9)
  /home/user/projects/esp/esp-idf/components/freertos/port.c:355 (discriminator 1)

  [0.202436200] HEAP: Allocated 3 bytes @ 0x3ffaffe8 from task "alloc" on core 0 by:
  /home/user/projects/esp/esp-idf/examples/system/tracing/sysview_tracing_heap_log/main/sysview_heap_log.c:47
  /home/user/projects/esp/esp-idf/components/freertos/port.c:355 (discriminator 1)

  [0.202451725] HEAP: Allocated 6 bytes @ 0x3ffafff0 from task "alloc" on core 0 by:
  /home/user/projects/esp/esp-idf/examples/system/tracing/sysview_tracing_heap_log/main/sysview_heap_log.c:48
  /home/user/projects/esp/esp-idf/components/freertos/port.c:355 (discriminator 1)

  [0.202667075] HEAP: Freed bytes @ 0x3ffafff0 from task "free" on core 0 by:
  /home/user/projects/esp/esp-idf/examples/system/tracing/sysview_tracing_heap_log/main/sysview_heap_log.c:31 (discriminator 9)
  /home/user/projects/esp/esp-idf/components/freertos/port.c:355 (discriminator 1)

  [0.302436000] HEAP: Allocated 4 bytes @ 0x3ffafff0 from task "alloc" on core 0 by:
  /home/user/projects/esp/esp-idf/examples/system/tracing/sysview_tracing_heap_log/main/sysview_heap_log.c:47
  /home/user/projects/esp/esp-idf/components/freertos/port.c:355 (discriminator 1)

  [0.302451475] HEAP: Allocated 8 bytes @ 0x3ffb40b8 from task "alloc" on core 0 by:
  /home/user/projects/esp/esp-idf/examples/system/tracing/sysview_tracing_heap_log/main/sysview_heap_log.c:48
  /home/user/projects/esp/esp-idf/components/freertos/port.c:355 (discriminator 1)

  [0.302667500] HEAP: Freed bytes @ 0x3ffb40b8 from task "free" on core 0 by:
  /home/user/projects/esp/esp-idf/examples/system/tracing/sysview_tracing_heap_log/main/sysview_heap_log.c:31 (discriminator 9)
  /home/user/projects/esp/esp-idf/components/freertos/port.c:355 (discriminator 1)

  Processing completed.

  Processed 1019 events

  =============== HEAP TRACE REPORT ===============

  Processed 14 heap events.

  [0.002244575] HEAP: Allocated 1 bytes @ 0x3ffaffd8 from task "alloc" on core 0 by:
  /home/user/projects/esp/esp-idf/examples/system/tracing/sysview_tracing_heap_log/main/sysview_heap_log.c:47
  /home/user/projects/esp/esp-idf/components/freertos/port.c:355 (discriminator 1)

  [0.102436025] HEAP: Allocated 2 bytes @ 0x3ffaffe0 from task "alloc" on core 0 by:
  /home/user/projects/esp/esp-idf/examples/system/tracing/sysview_tracing_heap_log/main/sysview_heap_log.c:47
  /home/user/projects/esp/esp-idf/components/freertos/port.c:355 (discriminator 1)

  [0.202436200] HEAP: Allocated 3 bytes @ 0x3ffaffe8 from task "alloc" on core 0 by:
  /home/user/projects/esp/esp-idf/examples/system/tracing/sysview_tracing_heap_log/main/sysview_heap_log.c:47
  /home/user/projects/esp/esp-idf/components/freertos/port.c:355 (discriminator 1)

  [0.302436000] HEAP: Allocated 4 bytes @ 0x3ffafff0 from task "alloc" on core 0 by:
  /home/user/projects/esp/esp-idf/examples/system/tracing/sysview_tracing_heap_log/main/sysview_heap_log.c:47
  /home/user/projects/esp/esp-idf/components/freertos/port.c:355 (discriminator 1)

  Found 10 leaked bytes in 4 blocks.

.. _Heap Tracing To Find Heap Corruption:

ヒープトレースによるヒープ破損の特定
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ヒープトレースはヒープ破損の追跡にも使えます。ヒープのある領域が破損した場合、近傍アドレスで割り当てたプログラムの別部分が原因のことがあります。

破損のおおよその時期が分かる場合、``HEAP_TRACE_ALL`` モードでヒープトレースを有効にすると、使用されたすべてのメモリ割り当て関数と対応アドレスを記録できます。

この使い方は上記のメモリリーク検出と非常に似ています。割り当てられ解放されていないメモリの出力は同じです。解放済みメモリのレコードも表示されます。

性能への影響
^^^^^^^^^^^^

menuconfig でヒープトレースを有効にするとコードサイズが増え、トレース非実行時でも割り当て/解放性能へわずかな悪影響があります。

トレース実行中は停止時より割り当て/解放が大幅に遅くなります。記録するスタックフレーム深さを増やすと影響も増えます。

有効かつアクティブ時の性能低下を抑えるにはヒープトレースハッシュマップ （``CONFIG_HEAP_TRACE_HASH_MAP``） を有効にしてください。ハッシュマップでトレースレコードを処理し、割り当て/解放時間を大きく短縮できます。サイズはヒープトレースハッシュマップサイズ （``CONFIG_HEAP_TRACE_HASH_MAP_SIZE``） で変更できます。

.. only:: SOC_SPIRAM_SUPPORTED

  既定ではハッシュマップは内部 RAM に配置されます。外部 RAM へのヒープトレースハッシュマップ配置 （``CONFIG_HEAP_TRACE_HASH_MAP_IN_EXT_RAM``） で外部 RAM にも配置できます。SPI RAM の有効化 （``CONFIG_SPIRAM``） と外部メモリへの BSS セグメント許可 （``CONFIG_SPIRAM_ALLOW_BSS_SEG_EXTERNAL_MEMORY``） を有効にしてください。

誤検知メモリリーク
^^^^^^^^^^^^^^^^^^

:cpp:func:`heap_trace_dump` の出力がすべてメモリリークとは限りません。次の場合も出力されることがあります。

- :cpp:func:`heap_trace_start` 後に割り当て、:cpp:func:`heap_trace_stop` 後に解放されたメモリはリークダンプに現れます。
- 他タスクの割り当てがあり、タイミングによっては :cpp:func:`heap_trace_stop` 後に解放されることがあります。
- タスクが初めて stdio を使うとき（例：:cpp:func:`heap_caps_printf`）、libc がロック（RTOS ミューテックスセマフォ）を割り当て、タスク削除まで残ります。
- :cpp:func:`heap_caps_printf` の一部用途（浮動小数点出力など）がオンデマンドでヒープから割り当て、タスク削除まで残ることがあります。
- Bluetooth、Wi-Fi、TCP/IP ライブラリが入出力データ用ヒープバッファを割り当てます。通常は短命ですが、トレース中に下位層で送受信されたデータのバッファがリークトレースに現れることがあります。
- TCP 接続は ``TIME_WAIT`` 状態のためクローズ後も一部メモリを保持します。``TIME_WAIT`` 期間終了後に解放されます。

「本当の」リークと誤検知を区別するには、トレース実行中に疑わしいコードを複数回呼び、ヒープトレース出力でパターン（一致する複数割り当て）を探してください。

アプリケーション例
------------------

- :example:`system/heap_task_tracking/basic` はヒープタスクトラッキングの概要機能で、タスクごとのヒープ使用サマリ統計をダンプする例です。
- :example:`system/heap_task_tracking/advanced` は統計 getter 関数でタスクごとの完全なヒープ使用統計にアクセスする例です。

API リファレンス — ヒープタスクトラッキング
--------------------------------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/heap_debug.html>`_

API リファレンス — ヒープトレース
----------------------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/heap_debug.html>`_
