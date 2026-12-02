スレッドローカルストレージ
============================

:link_to_translation:`en:[English]`

概要
----

スレッドローカルストレージ（TLS）は、存続するスレッドごとに変数のインスタンスが 1 つ割り当てられる仕組みです。ESP-IDF は、このような変数を次の 3 通りで利用できます。

- :ref:`freertos-native`: ESP-IDF FreeRTOS ネイティブ API。
- :ref:`pthread-api`: ESP-IDF pthread API。
- :ref:`c11-std`: C11 標準が、スレッドローカルとして変数を宣言する特別なキーワードを導入。

.. _freertos-native:

FreeRTOS ネイティブ API
-----------------------

ESP-IDF FreeRTOS は、スレッドローカル変数を管理する次の API を提供します。

- :cpp:func:`vTaskSetThreadLocalStoragePointer`
- :cpp:func:`pvTaskGetThreadLocalStoragePointer`
- :cpp:func:`vTaskSetThreadLocalStoragePointerAndDelCallback`

この場合、割り当て可能な変数の最大数は ``CONFIG_FREERTOS_THREAD_LOCAL_STORAGE_POINTERS`` で制限されます。変数はタスク制御ブロック（TCB）に保持され、インデックスでアクセスされます。インデックス 0 は ESP-IDF の内部用途のために予約されています。

上記 API を使うと、任意のサイズのスレッドローカル変数を割り当て、任意の数のタスクに割り当てられます。タスクごとに異なる TLS 変数セットを持たせられます。

変数サイズが 4 バイトを超える場合は、メモリの割り当てと解放が必要です。タスク削除時に FreeRTOS が変数の解放を開始しますが、適切なクリーンアップにはユーザーがコールバック関数を提供する必要があります。

.. _pthread-api:

Pthread API
-----------

ESP-IDF は、スレッドローカル変数を管理する次の英語版 `pthread API <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/pthread.html>`_ を提供します。

- :cpp:func:`pthread_key_create`
- :cpp:func:`pthread_key_delete`
- :cpp:func:`pthread_getspecific`
- :cpp:func:`pthread_setspecific`

これらの API は上記と同様の利点があり、いくつかの制限を取り除きます。変数の数はヒープ上の利用可能メモリサイズだけに制限されます。動的であるため、ネイティブ API よりパフォーマンスオーバーヘッドが増えます。

.. _c11-std:

C11 標準
--------

ESP-IDF FreeRTOS は、``__thread`` キーワードで指定する C11 標準に従ったスレッドローカル変数をサポートします。この機能の詳細は `GCC ドキュメント <https://gcc.gnu.org/onlinedocs/gcc-5.5.0/gcc/Thread-Local.html#Thread-Local>`_ を参照してください。

この種の変数用のストレージはタスクスタック上に割り当てられます。プログラム内のすべてのこのような変数用の領域が、たとえそのタスクがまったく使わなくても、システム内のすべてのタスクのスタック上に割り当てられることに注意してください。たとえば ESP-IDF のシステムタスク（``ipc``、``timer`` タスクなど）にも、この追加スタック領域が割り当てられます。そのため、この機能は慎重に使う必要があります。

C11 スレッドローカル変数にはトレードオフがあります。プログラミングでは便利で、最小限の CPU 命令でアクセスできます。一方、システム内のすべてのタスクのスタック使用量が増えます。静的な割り当ての性質上、システム内のすべてのタスクが同じ C11 スレッドローカル変数セットを持ちます。
