メモリ同期
**********

:link_to_translation:`en:[English]`

.. toctree::
   :maxdepth: 1


はじめに
========

.. only:: SOC_PSRAM_DMA_CAPABLE

   {IDF_TARGET_NAME} は、接続された PSRAM に次の方法でアクセスできます。

   - CPU
   - DMA

.. only:: SOC_CACHE_INTERNAL_MEM_VIA_L1CACHE

   {IDF_TARGET_NAME} は、内部メモリに次の方法でアクセスできます。

   - CPU
   - DMA

既定では、CPU は上記のメモリにキャッシュ経由でアクセスします。一方 DMA はキャッシュを経由せず、直接メモリにアクセスします。

その結果、キャッシュデータの整合性の問題が起こり得ます。

- DMA トランザクションがメモリの一部の内容を変更し、その内容がすでにキャッシュされている場合：

   - CPU は古いデータを読むことがあります。
   - キャッシュ内の古いデータがメモリへ書き戻されることがあります。先の DMA トランザクションで更新された新しいデータが上書きされます。

- CPU があるアドレスの内容を変更する場合。その内容はキャッシュ内にあり、まだメモリにはないことがあります（キャッシュは自身の戦略に従ってメモリへ書き戻します）。このとき：

   - 次にこの内容をメモリから読む DMA トランザクションは、古いデータを取得します。

このようなキャッシュデータ整合性の問題に対処する一般的な方法は次の 3 つです。

.. list::

   1. ハードウェアベースのキャッシュコヒーレントインターコネクトですが、{IDF_TARGET_NAME} にはその機能がありません。
   2. キャッシュ不能メモリから DMA バッファを使うことです。キャッシュ不能メモリとは、CPU がキャッシュを経由せずにアクセスする種類のメモリを指します。
   3. メモリ同期 API を明示的に呼び出し、キャッシュの内容をメモリへ書き戻すか、キャッシュの内容を無効化することです。


メモリ同期ドライバー
====================

このようなキャッシュデータ整合性の問題に対処する推奨方法は、ESP-IDF の ``esp_mm`` コンポーネントが提供するメモリ同期 API :cpp:func:`esp_cache_msync` を使うことです。


ドライバーの概念
----------------

キャッシュメモリ同期の方向：

- :c:macro:`ESP_CACHE_MSYNC_FLAG_DIR_C2M` は、キャッシュからメモリへの同期用です。
- :c:macro:`ESP_CACHE_MSYNC_FLAG_DIR_M2C` は、メモリからキャッシュへの同期用です。

キャッシュメモリ同期の種類：

- :c:macro:`ESP_CACHE_MSYNC_FLAG_TYPE_DATA` は、データアドレス領域への同期用です。
- :c:macro:`ESP_CACHE_MSYNC_FLAG_TYPE_INST` は、命令アドレス領域への同期用です。


ドライバーの動作
----------------

:cpp:func:`esp_cache_msync` を呼ぶと、キャッシュとメモリの間で同期が行われます。第 1 引数 ``addr`` と第 2 引数 ``size`` を合わせて、同期対象のメモリ領域を表します。第 3 引数 ``flags`` については次のとおりです。

.. list::

   - :c:macro:`ESP_CACHE_MSYNC_FLAG_DIR_C2M`。このフラグでは、指定アドレス領域の内容がメモリへ書き戻されます。この方向は、CPU によりアドレスの内容が更新された **後** に通常使われます（たとえばアドレスへの ``memset``）。この方向の操作は、同じアドレスへの DMA 操作の **前** に行う必要があります。
   - :c:macro:`ESP_CACHE_MSYNC_FLAG_DIR_M2C`。このフラグでは、指定アドレス領域の内容がキャッシュから無効化されます。この方向は、DMA によりアドレスの内容が更新された **後** に通常使われます。この方向の操作は、同じアドレスを CPU が読む **前** に行う必要があります。

上記 2 つのフラグで同期方向を選びます。特に、どちらのフラグも使わない場合、:cpp:func:`esp_cache_msync` は既定で :c:macro:`ESP_CACHE_MSYNC_FLAG_DIR_C2M` 方向を選びます。両方のフラグを同時に設定することはできません。

.. list::

   - :c:macro:`ESP_CACHE_MSYNC_FLAG_TYPE_DATA`。
   - :c:macro:`ESP_CACHE_MSYNC_FLAG_TYPE_INST`。

上記 2 つのフラグで同期アドレスの種類を選びます。特に、どちらのフラグも使わない場合、:cpp:func:`esp_cache_msync` は既定で :c:macro:`ESP_CACHE_MSYNC_FLAG_TYPE_DATA` 種類を選びます。両方のフラグを同時に設定することはできません。


.. list::

   - :c:macro:`ESP_CACHE_MSYNC_FLAG_INVALIDATE`。このフラグは、領域がメモリへ書き戻された後に、指定アドレス領域へキャッシュ無効化を行うために使われます。主に :c:macro:`ESP_CACHE_MSYNC_FLAG_DIR_C2M` 方向で使われます。:c:macro:`ESP_CACHE_MSYNC_FLAG_DIR_M2C` 方向では、:c:macro:`ESP_CACHE_MSYNC_FLAG_INVALIDATE` を設定しなかった場合と同じ動作になります。
   - :c:macro:`ESP_CACHE_MSYNC_FLAG_UNALIGNED`。このフラグは、アドレスとサイズの整合性チェックを行わずに :cpp:func:`esp_cache_msync` API で同期を強制します。詳細は後述の `アドレス整合性の要件`_ 節を参照してください。


アドレス整合性の要件
====================

:cpp:func:`esp_cache_msync` を使うには、アドレスとサイズの整合性要件（バイト単位）があります。要件はキャッシュに由来します。

- 開始アドレスとサイズの両方がキャッシュメモリ同期の整合性要件を満たすアドレス領域を **整合アドレス領域** と定義します。
- 開始アドレスまたはサイズのいずれかが要件を満たさないアドレス領域を **非整合アドレス領域** と定義します。

既定では、非整合アドレス領域を指定すると、:cpp:func:`esp_cache_msync` は :c:macro:`ESP_ERR_INVALID_ARG` エラーと、必要な整合性を返します。


アドレス整合性要件に関する警告
------------------------------

:c:macro:`ESP_CACHE_MSYNC_FLAG_UNALIGNED` フラグを設定してこのチェックをバイパスできます。このフラグの使用には十分注意してください。非整合アドレス領域へのキャッシュメモリ同期は、メモリを黙って破損させることがあります。

たとえば、次を仮定します。

- 整合性要件は 0x40 バイトです。
- :cpp:func:`esp_cache_msync` を ``ESP_CACHE_MSYNC_FLAG_DIR_M2C | ESP_CACHE_MSYNC_FLAG_UNALIGNED`` フラグ付きで呼び、指定アドレス領域が 0x4000_0020 ～ 0x4000_0060 である（下図の **data C** を参照）。

この設定では、アドレス領域 0x4000_0000 ～ 0x4000_0080 にキャッシュ無効化がトリガーされます（下図の **sync item0** および **sync item1** を参照）。

0x4000_0000 ～ 0x4000_0020（下図の **data A**）または 0x4000_0060 ～ 0x4000_0080（下図の **data B**）の内容がまだメモリへ書き戻されていない場合、これらの **data A** と **data B** は破棄されます。

.. image:: /../_static/diagrams/mmu/cache_align_issue.png
    :scale: 80 %
    :align: center


API リファレンス
================

API リファレンス — ESP Msync ドライバー
---------------------------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/mm_sync.html>`_
