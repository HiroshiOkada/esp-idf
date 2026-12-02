外部スタックでの関数呼び出し
============================

:link_to_translation:`en:[English]`

概要
----

指定した関数は、現在のタスクのスタックとは独立した、ユーザーが割り当てたスタック領域上で実行できます。この仕組みは、``printf`` のようにスタック消費が大きい共通関数を呼ぶタスクのスタック使用量を減らすのに役立ちます。対象関数は :cpp:func:`esp_execute_shared_stack_function` に引数として渡し、共有スタック領域上で実行できます。

.. warning::

  :cpp:func:`esp_execute_shared_stack_function` は、提供された共有スタックメモリに対して最小限の準備しか行いません。共有スタック上で実行する関数、またはその呼び出し先は、次のいずれも行わないでください。

  .. list::

     - スレッドローカルストレージの使用
     :SOC_CPU_HAS_FPU: - 浮動小数点ユニットの使用
     :SOC_CPU_HAS_PIE: - AI コプロセッサの使用
     :SOC_CPU_HAS_DSP: - DSP コプロセッサの使用
     - 現在実行中のタスクを削除するための vTaskDelete(NULL) の呼び出し

  さらに、共有スタック上で動作する関数またはその呼び出し先からは、バックトレースが正しく表示されません。制限はかなり厳しいため、将来 :cpp:func:`esp_execute_shared_stack_function` を非推奨にする可能性があります。:cpp:func:`esp_execute_shared_stack_function` でしか実現できないユースケースがある場合は、`GitHub Issue <https://github.com/espressif/esp-idf/issues>`_ を開いてください。

使い方
------

:cpp:func:`esp_execute_shared_stack_function` は次の 4 つの引数を取ります。

- 呼び出し元が割り当てるミューテックス。共有スタック領域の保護に使います
- その関数用に使うスタックへのポインタ
- スタックサイズ （バイト単位）
- 共有スタック上で実行する関数へのポインタ

ユーザー定義の関数はコールバックとして即座に呼び出され、現在のタスクのスタックではなくユーザー割り当てのスタックが使われます。

使用例は次のコードのとおりです。

.. code-block:: c

    void external_stack_function(void)
    {
        printf("Executing this printf from external stack! \n");
    }

    //Let us suppose we want to call printf using a separated stack space
    //allowing the app to reduce its stack size.
    void app_main()
    {
        //Allocate a stack buffer, from heap or as a static form:
        StackType_t *shared_stack = malloc(8192 * sizeof(StackType_t));
        assert(shared_stack != NULL);

        //Allocate a mutex to protect its usage:
        SemaphoreHandle_t printf_lock = xSemaphoreCreateMutex();
        assert(printf_lock != NULL);

        //Call the desired function using the macro helper:
        esp_execute_shared_stack_function(printf_lock,
                                        shared_stack,
                                        8192,
                                        external_stack_function);

        vSemaphoreDelete(printf_lock);
        free(shared_stack);
    }


.. _esp-call-with-stack-basic_usage:

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_function_with_shared_stack.html>`_
