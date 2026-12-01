==================================
POSIX 対応（POSIX スレッドを含む）
==================================

:link_to_translation:`en:[English]`

概要
----

ESP-IDF は FreeRTOS を基盤にしていますが、サードパーティのコードを移植しやすい、POSIX 互換の API を一通り提供します。これには、POSIX スレッド ``pthread`` API のよく使う部分への対応が含まれます。

POSIX スレッドは、ESP-IDF では同等の FreeRTOS 機能を包むラッパーとして実装されています。pthread API を使うときの実行時メモリと性能のオーバーヘッドはかなり小さいです。ESP-IDF の pthread サポートから使えるのは、pthread と FreeRTOS にある機能の一部です。

ESP-IDF で pthread を使うには、ツールチェインの libc に含まれる標準ヘッダー ``pthread.h`` をインクルードします。ESP-IDF 固有のヘッダー ``esp_pthread.h`` は、pthread から一部の ESP-IDF 機能を使うための、POSIX 以外の API を追加で提供します。

POSIX スレッドに加え、ESP-IDF は :ref:`POSIX メッセージキュー <posix_message_queues>` にも対応しています。

``std::thread``、``std::mutex``、``std::condition_variable`` などの C++ 標準ライブラリの実装は、pthread と他の POSIX API（GCC の libstdc++ 経由）で実現されています。そのため、ここで述べた制限は、対応する C++ 標準ライブラリの機能にも当てはまります。

ESP-IDF に実装してほしい有用な API がある場合は、詳細を添えて `GitHub で機能リクエスト <https://github.com/espressif/esp-idf/issues>`_ を開いてください。

RTOS との統合
-------------

ESP-IDF は、リアルタイムスケジューラを持つリアルタイムオペレーティングシステムです。スレッドが実行を止めるのは、より優先度の高いタスクが実行可能になったとき、ミューテックスのような OS の同期オブジェクトでブロックしたとき、または ``sleep``、:cpp:func:`vTaskDelay`、``usleep``、``nanosleep`` のいずれかを呼んだときです。

.. note::

    ``unistd.h`` で宣言された ``usleep`` や、``time.h`` で宣言された ``nanosleep`` のような、標準 libc または C++ の sleep 関数を呼ぶとき、タスクがブロックしてコアを yield するのは、スリープ時間が 1 FreeRTOS tick 周期 （``CONFIG_FREERTOS_HZ``） 以上の場合です。それより短いと、スレッドは他の RTOS タスクへ yield せず、ビジーウェイトします。

.. note::

    POSIX の ``errno`` は、ESP-IDF の ``esp_libc`` が提供します。そのため設定 ``configUSE_POSIX_ERRNO`` は使われません。無効のままにしてください。

既定では、すべての POSIX スレッドの RTOS 優先度は同じです。:ref:`独自 API <esp-pthread>` を呼ぶと変更できます。

標準機能
--------

ESP-IDF では、次の標準 API が実装されています。

各関数の標準の引数と動作の詳細は、`標準の POSIX スレッドの文書 <https://man7.org/linux/man-pages/man7/pthreads.7.html>`__ または ``pthread.h`` を参照してください。標準 API との違いや制限は、以下に記します。

.. _posix_thread_api:

スレッド API
^^^^^^^^^^^^

* ``pthread_create()``
    - ``attr`` 引数が対応しているのは、スタックサイズとデタッチ状態の設定だけです。他の属性フィールドは無視されます。
    - FreeRTOS のタスク関数と異なり、``start_routine`` 関数は戻ってよいです。関数が戻ると、デタッチ型のスレッドは自動的に削除されます。既定の join 可能な型のスレッドは、``pthread_join()`` が呼ばれるまでサスペンドされます。
* ``pthread_join()``
* ``pthread_detach()``
* ``pthread_exit()``
* ``sched_yield()``
* ``pthread_self()``
    - この関数を、pthread ではない FreeRTOS タスクから呼ぶと、アサートに失敗します。
* ``pthread_equal()``

スレッド属性
^^^^^^^^^^^^

* ``pthread_attr_init()``
* ``pthread_attr_destroy()``
    - この関数はリソースを解放する必要がなく、代わりに ``attr`` 構造体を既定値へリセットします。実装は ``pthread_attr_init()`` と同じです。
* ``pthread_attr_getstacksize()`` / ``pthread_attr_setstacksize()``
* ``pthread_attr_getdetachstate()`` / ``pthread_attr_setdetachstate()``

一度だけ
^^^^^^^^

* ``pthread_once()``

静的初期化定数 ``PTHREAD_ONCE_INIT`` に対応しています。

.. note::

    この関数は、pthread または FreeRTOS API で作成したタスクから呼べます。

ミューテックス
^^^^^^^^^^^^^^

POSIX ミューテックスは、FreeRTOS のミューテックスセマフォとして実装されています。"fast" または "error check" のミューテックスは通常型、"recursive" のミューテックスは再帰型です。そのため、:cpp:func:`xSemaphoreCreateMutex` で作成したミューテックスと同じ優先度継承の動作になります。

* ``pthread_mutex_init()``
* ``pthread_mutex_destroy()``
* ``pthread_mutex_lock()``
* ``pthread_mutex_timedlock()``
* ``pthread_mutex_trylock()``
* ``pthread_mutex_unlock()``
* ``pthread_mutexattr_init()``
* ``pthread_mutexattr_destroy()``
* ``pthread_mutexattr_gettype()`` / ``pthread_mutexattr_settype()``

静的初期化定数 ``PTHREAD_MUTEX_INITIALIZER`` に対応しています。他のミューテックス型向けの、標準外の静的初期化定数には対応していません。

.. note::

    これらの関数は、pthread または FreeRTOS API で作成したタスクから呼べます。

条件変数
^^^^^^^^

* ``pthread_cond_init()``
    - ``attr`` 引数は実装されておらず、無視されます。
* ``pthread_cond_destroy()``
* ``pthread_cond_signal()``
* ``pthread_cond_broadcast()``
* ``pthread_cond_wait()``
* ``pthread_cond_timedwait()``

静的初期化定数 ``PTHREAD_COND_INITIALIZER`` に対応しています。

* ``pthread_cond_timedwait()`` のタイムアウトの分解能は、RTOS の tick 周期です（``CONFIG_FREERTOS_HZ`` を参照）。タイムアウトは、要求した時刻から最大 1 tick 周期遅れることがあります。

.. note::

    これらの関数は、pthread または FreeRTOS API で作成したタスクから呼べます。

セマフォ
^^^^^^^^

ESP-IDF では、POSIX の **名前なし** セマフォが実装されています。使える API は次のとおりです。特記がない限り、`POSIX 標準で規定されたセマフォ <https://pubs.opengroup.org/onlinepubs/9699919799/basedefs/semaphore.h.html>`_ を実装します。

* `sem_init() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/sem_init.html>`_
* `sem_destroy() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/sem_destroy.html>`_

    - ``pshared`` は無視されます。セマフォは、常に FreeRTOS タスク間で共有できます。

* `sem_post() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/sem_post.html>`_

    - セマフォの値がすでに ``SEM_VALUE_MAX`` の場合、``-1`` が返り、``errno`` に ``EAGAIN`` が設定されます。

* `sem_wait() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/sem_wait.html>`_
* `sem_trywait() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/sem_trywait.html>`_
* `sem_timedwait() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/sem_timedwait.html>`_

    - abstime で渡された時刻は、次の FreeRTOS tick へ切り上げられます。
    - 実際のタイムアウトは、切り上げ先の tick よりあと、その次の tick より前に起きます。
    - 可能性は低いですが、タイムアウト計算の直後にタスクがプリエンプトされ、その後のブロッキングする OS 呼び出しのタイムアウトが、プリエンプトされていた時間だけ遅れることがあります。

* `sem_getvalue() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/sem_getvalue.html>`_

読み書きロック
^^^^^^^^^^^^^^

POSIX のリーダ・ライタロック仕様のうち、次の API 関数が実装されています。

* `pthread_rwlock_init() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_rwlock_init.html>`_

    - ``attr`` 引数は実装されておらず、無視されます。

* `pthread_rwlock_destroy() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_rwlock_destroy.html>`_
* `pthread_rwlock_rdlock() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_rwlock_rdlock.html>`_
* `pthread_rwlock_tryrdlock() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_rwlock_tryrdlock.html>`_
* `pthread_rwlock_wrlock() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_rwlock_wrlock.html>`_
* `pthread_rwlock_trywrlock() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_rwlock_trywrlock.html>`_
* `pthread_rwlock_unlock() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_rwlock_unlock.html>`_
* `pthread_rwlock_timedwrlock() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_rwlock_timedwrlock.html>`_
* `pthread_rwlock_timedrdlock() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_rwlock_timedrdlock.html>`_

静的初期化定数 ``PTHREAD_RWLOCK_INITIALIZER`` に対応しています。

.. note::

    これらの関数は、pthread または FreeRTOS API で作成したタスクから呼べます。

スレッド固有データ
^^^^^^^^^^^^^^^^^^

* ``pthread_key_create()``
    - ``destr_function`` 引数に対応しており、スレッド関数が正常に終了したとき、``pthread_exit()`` を呼んだとき、または基になるタスクが FreeRTOS 関数 :cpp:func:`vTaskDelete` で直接削除されたときに呼ばれます。
* ``pthread_key_delete()``
* ``pthread_setspecific()`` / ``pthread_getspecific()``

.. note::

    これらの関数は、pthread または FreeRTOS API で作成したタスクから呼べます。FreeRTOS API で作成したタスクから呼ぶときは、タスクが削除される前にスレッド固有データが片付けられるよう、``CONFIG_FREERTOS_TLSP_DELETION_CALLBACKS`` を有効にしてください。

.. note::

    ESP-IDF には、スレッドローカルストレージの他の手段もあり、より性能の高いものもあります。英語版の `スレッドローカルストレージ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/thread-local-storage.html>`_ を参照してください。

.. _posix_message_queues:

メッセージキュー
^^^^^^^^^^^^^^^^

メッセージキューの実装は、`FreeRTOS-Plus-POSIX <https://www.freertos.org/FreeRTOS-Plus/FreeRTOS_Plus_POSIX/index.html>`_ プロジェクトに基づいています。ESP-IDF では、メッセージキューはどのファイルシステムにも現れません。メッセージの優先度には対応していません。

POSIX メッセージキュー仕様のうち、次の API 関数が実装されています。

* `mq_open() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/mq_open.html>`_

    - ``name`` 引数には、POSIX の規定に加え、次の追加の制限があります。
        - 先頭がスラッシュでなければなりません。
        - 長さは 255 + 2 文字以下でなければなりません（先頭のスラッシュを含み、終端のヌルバイトは含みません）。ただし ``name`` 用のメモリは内部で動的に割り当てられるため、短いほど消費するメモリは少なくなります。
    - ``mode`` 引数は実装されておらず、無視されます。
    - 対応している ``oflags`` は、``O_RDWR``、``O_CREAT``、``O_EXCL``、``O_NONBLOCK`` です。

* `mq_close() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/mq_close.html>`_
* `mq_unlink() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/mq_unlink.html>`_
* `mq_receive() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/mq_receive.html>`_

    - メッセージの優先度には対応していないため、``msg_prio`` は使われません。

* `mq_timedreceive() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/mq_receive.html>`_

    - メッセージの優先度には対応していないため、``msg_prio`` は使われません。

* `mq_send() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/mq_send.html>`_

    - メッセージの優先度には対応していないため、``msg_prio`` は効果がありません。

* `mq_timedsend() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/mq_send.html>`_

    - メッセージの優先度には対応していないため、``msg_prio`` は効果がありません。

* `mq_getattr() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/mq_getattr.html>`_

`mq_notify() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/mq_notify.html>`_ と `mq_setattr() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/mq_setattr.html>`_ は実装されていません。

ビルド
......

POSIX メッセージキュー API を使うには、コンポーネントの ``CMakeLists.txt`` で ``rt`` を要求事項に追加してください。

.. note::

    以前に別の FreeRTOS プロジェクトで `FreeRTOS-Plus-POSIX <https://www.freertos.org/FreeRTOS-Plus/FreeRTOS_Plus_POSIX/index.html>`_ を使ったことがある場合は、IDF のインクルードパスが POSIX 風である点に注意してください。そのためアプリケーションは、サブディレクトリの ``FreeRTOS_POSIX/mqueue.h`` ではなく、``mqueue.h`` を直接インクルードします。

未実装
------

``pthread.h`` ヘッダーは標準ヘッダーであり、ESP-IDF では実装されていない追加の API と機能を含みます。次のとおりです。

* ``pthread_cancel()`` を呼ぶと ``ENOSYS`` を返します。
* ``pthread_condattr_init()`` を呼ぶと ``ENOSYS`` を返します。
* `mq_notify() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/mq_notify.html>`_ を呼ぶと ``ENOSYS`` を返します。
* `mq_setattr() <https://pubs.opengroup.org/onlinepubs/9699919799/functions/mq_setattr.html>`_ を呼ぶと ``ENOSYS`` を返します。

ここに挙げていない他の POSIX スレッド関数は実装されておらず、ESP-IDF アプリケーションから参照すると、コンパイラエラーまたはリンカエラーになります。

.. _esp-pthread:

ESP-IDF の拡張
--------------

``esp_pthreads.h`` ヘッダーで定義された API :cpp:func:`esp_pthread_set_cfg` は、その後の ``pthread_create()`` の呼び出しの動作を制御する独自の拡張を提供します。現在、次の設定ができます。

.. list::

    - 新しいスレッドの既定のスタックサイズです。``pthread_create()`` で指定しないときに使います（``CONFIG_PTHREAD_TASK_STACK_SIZE_DEFAULT`` を上書きします）。
    - スタックメモリのケーパビリティは、pthread のスタックをどの種類のメモリから割り当てるかを決めます。このフィールドには、:component_file:`heap/include/esp_heap_caps.h` で定義された ESP-IDF のヒープケーパビリティフラグを指定します。メモリは 8 ビットアクセス可能（``MALLOC_CAP_8BIT``）である必要があり、それに加えてユーザーが選んだ他のフラグも指定できます。スタックメモリのケーパビリティが正しいことを確認するのはユーザーの責任です。メモリの配置について詳しくは、:ref:`メモリケーパビリティ <memory_capabilities>` を参照してください。
    - 新しいスレッドの RTOS 優先度です（``CONFIG_PTHREAD_TASK_PRIO_DEFAULT`` を上書きします）。
    :SOC_HP_CPU_HAS_MULTIPLE_CORES: - 新しいスレッドのコアアフィニティとコアへのピン留めです（``CONFIG_PTHREAD_TASK_CORE_DEFAULT`` を上書きします）。
    - 新しいスレッドの FreeRTOS タスク名です（``CONFIG_PTHREAD_TASK_NAME_DEFAULT`` を上書きします）。

この設定の範囲は、呼び出したスレッド（または FreeRTOS タスク）です。:cpp:func:`esp_pthread_set_cfg` は、異なるスレッドやタスクから独立して呼べます。現在の設定で ``inherit_cfg`` フラグが立っていると、新しく作られたスレッドは作成元の設定を継承します（そのスレッドが ``pthread_create()`` を再帰的に呼ぶ場合）。フラグが立っていなければ、新しいスレッドは既定の設定になります。

アプリケーションの例
--------------------

- :example:`system/pthread` は、pthread API でスレッドを作る方法を示します。
- :example:`cxx/pthread` は、スレッドと一緒に C++ 標準ライブラリの関数を使う方法を示します。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/pthread.html>`_
