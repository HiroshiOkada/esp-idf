FreeRTOS（追加機能）
================================

:link_to_translation:`en:[English]`

ESP-IDF は FreeRTOS が提供する機能を補う複数の機能を提供します。これらの追加機能は ESP-IDF がサポートするすべての FreeRTOS 実装（ESP-IDF FreeRTOS および Amazon SMP FreeRTOS）で利用できます。このドキュメントではこれらの追加機能を説明し、次のセクションに分かれています。

.. contents:: 目次
    :depth: 2

.. ---------------------------------------------------- Overview -------------------------------------------------------

概要
--------

ESP-IDF は次のように FreeRTOS の能力を補うさまざまな新機能を追加しています。

- **リングバッファ**: 任意の長さのエントリを受け付ける FIFO バッファを提供します。
- **ESP-IDF ティックおよびアイドルフック**: ESP-IDF は FreeRTOS のティックおよびアイドルフックと比べて数が多く柔軟な、複数のカスタムティック割り込みフックとアイドルタスクフックを提供します。
- **スレッドローカルストレージポインタ（TLSP）削除コールバック**: タスク削除時に TLSP 削除コールバックが自動実行され、ユーザーは TLSP を自動的に片付けできます。
- **IDF 追加 API**: FreeRTOS の機能を拡張する ESP-IDF 固有の関数です。
- **コンポーネント固有のプロパティ**: 現時点では ``ORIG_INCLUDE_PATH`` のみ追加されています。

.. -------------------------------------------------- Ring Buffers -----------------------------------------------------

リングバッファ
--------------

FreeRTOS は、タスクと ISR の間で任意サイズのデータを送る主要な仕組みとしてストリームバッファとメッセージバッファを提供します。ただし FreeRTOS のストリームバッファとメッセージバッファには次の制限があります。

- 厳密に送信者 1 人・受信者 1 人
- データはコピーで渡される
- 遅延送信（send acquire）用にバッファ領域を予約できない

したがって ESP-IDF は上記の問題に対処する独立したリングバッファ実装を提供しています。

ESP-IDF のリングバッファは厳密な FIFO バッファで、任意サイズの項目をサポートします。項目サイズが可変の場合、リングバッファは FreeRTOS キューよりメモリ効率が良い代替になります。リングバッファの容量は格納できる項目数ではなく、項目格納に使うメモリ量で測られます。

リングバッファは項目の送信 API、またはユーザーが手動で埋めるために項目用領域を割り当てる API を提供します。効率のため、**項目は常に参照でリングバッファから取得されます**。そのため、取得した項目はすべて :cpp:func:`vRingbufferReturnItem` または :cpp:func:`vRingbufferReturnItemFromISR` で **リングバッファに返却** し、完全に削除する必要があります。

リングバッファは次の 3 種類に分かれます。

**No-Split バッファ** は項目が連続メモリに格納されることを保証し、いかなる状況でも項目の分割を試みません。項目が連続メモリを占める必要があるときは No-Split バッファを使用します。**このバッファタイプのみ**、遅延送信用のバッファ領域予約を許可します。詳細は :cpp:func:`xRingbufferSendAcquire` と :cpp:func:`xRingbufferSendComplete` のドキュメントを参照してください。

**Allow-Split バッファ** は、バッファ末尾と先頭の空きを合わせて項目とそのヘッダーを格納できる場合、バッファ端の折り返し時に項目を 2 部分に分割することを許します。Allow-Split バッファは No-Split よりメモリ効率が良いですが、取得時に項目が 2 部分で返ることがあります。

**バイトバッファ** はデータを個別の項目として格納しません。すべてのデータはバイト列として格納され、任意のバイト数を毎回送受信できます。個別項目を維持する必要がない場合（バイトストリームなど）にバイトバッファを使用します。

.. note::

    No-Split バッファと Allow-Split バッファは、項目を常に 32 ビット境界アドレスに格納します。したがって項目取得時、項目ポインタは 32 ビット境界であることが保証されます。DMA にデータを送る場合に特に有用です。

.. note::

    No-Split または Allow-Split バッファに格納される各項目には、**ヘッダー用に追加で 8 バイト** が必要です。項目サイズは 32 ビット境界（4 バイトの倍数）に切り上げられますが、真の項目サイズはヘッダー内に記録されます。No-Split および Allow-Split バッファのサイズも作成時に切り上げられます。

使用方法
^^^^^^^^

次の例は :cpp:func:`xRingbufferCreate` と :cpp:func:`xRingbufferSend` でリングバッファを作成し項目を送信する用法を示します。

.. code-block:: c

    #include "freertos/ringbuf.h"
    static char tx_item[] = "test_item";

    ...

        //Create ring buffer
        RingbufHandle_t buf_handle;
        buf_handle = xRingbufferCreate(1028, RINGBUF_TYPE_NOSPLIT);
        if (buf_handle == NULL) {
            printf("Failed to create ring buffer\n");
        }

        //Send an item
        UBaseType_t res =  xRingbufferSend(buf_handle, tx_item, sizeof(tx_item), pdMS_TO_TICKS(1000));
        if (res != pdTRUE) {
            printf("Failed to send item\n");
        }

次の例は :cpp:func:`xRingbufferSend` の代わりに :cpp:func:`xRingbufferSendAcquire` と :cpp:func:`xRingbufferSendComplete` を使い、リングバッファ（:cpp:enumerator:`RINGBUF_TYPE_NOSPLIT` 型）上のメモリを取得してから項目を送信します。手順が 1 つ増えますが、書き込み先メモリのアドレスを得て自分で書き込めます。

.. code-block:: c

    #include "freertos/ringbuf.h"
    #include "soc/lldesc.h"

    typedef struct {
        lldesc_t dma_desc;
        uint8_t buf[1];
    } dma_item_t;

    #define DMA_ITEM_SIZE(N) (sizeof(lldesc_t)+(((N)+3)&(~3)))

    ...

        //Retrieve space for DMA descriptor and corresponding data buffer
        //This has to be done with SendAcquire, or the address may be different when we copy
        dma_item_t *item;
        UBaseType_t res =  xRingbufferSendAcquire(buf_handle,
                            (void**) &item, DMA_ITEM_SIZE(buffer_size), pdMS_TO_TICKS(1000));
        if (res != pdTRUE) {
            printf("Failed to acquire memory for item\n");
        }
        item->dma_desc = (lldesc_t) {
            .size = buffer_size,
            .length = buffer_size,
            .eof = 0,
            .owner = 1,
            .buf = item->buf,
        };
        //Actually send to the ring buffer for consumer to use
        res = xRingbufferSendComplete(buf_handle, (void *)item);
        if (res != pdTRUE) {
            printf("Failed to send item\n");
        }

次の例は **No-Split リングバッファ** から :cpp:func:`xRingbufferReceive` と :cpp:func:`vRingbufferReturnItem` で項目を取得して返却します。

.. code-block:: c

    ...

        //Receive an item from no-split ring buffer
        size_t item_size;
        char *item = (char *)xRingbufferReceive(buf_handle, &item_size, pdMS_TO_TICKS(1000));

        //Check received item
        if (item != NULL) {
            //Print item
            for (int i = 0; i < item_size; i++) {
                printf("%c", item[i]);
            }
            printf("\n");
            //Return Item
            vRingbufferReturnItem(buf_handle, (void *)item);
        } else {
            //Failed to receive item
            printf("Failed to receive item\n");
        }


次の例は **Allow-Split リングバッファ** から :cpp:func:`xRingbufferReceiveSplit` と :cpp:func:`vRingbufferReturnItem` で項目を取得して返却します。

.. code-block:: c

    ...

        //Receive an item from allow-split ring buffer
        size_t item_size1, item_size2;
        char *item1, *item2;
        BaseType_t ret = xRingbufferReceiveSplit(buf_handle, (void **)&item1, (void **)&item2, &item_size1, &item_size2, pdMS_TO_TICKS(1000));

        //Check received item
        if (ret == pdTRUE && item1 != NULL) {
            for (int i = 0; i < item_size1; i++) {
                printf("%c", item1[i]);
            }
            vRingbufferReturnItem(buf_handle, (void *)item1);
            //Check if item was split
            if (item2 != NULL) {
                for (int i = 0; i < item_size2; i++) {
                    printf("%c", item2[i]);
                }
                vRingbufferReturnItem(buf_handle, (void *)item2);
            }
            printf("\n");
        } else {
            //Failed to receive item
            printf("Failed to receive item\n");
        }


次の例は **バイトバッファ** から :cpp:func:`xRingbufferReceiveUpTo` と :cpp:func:`vRingbufferReturnItem` で項目を取得して返却します。

.. code-block:: c

    ...

        //Receive data from byte buffer
        size_t item_size;
        char *item = (char *)xRingbufferReceiveUpTo(buf_handle, &item_size, pdMS_TO_TICKS(1000), sizeof(tx_item));

        //Check received data
        if (item != NULL) {
            //Print item
            for (int i = 0; i < item_size; i++) {
                printf("%c", item[i]);
            }
            printf("\n");
            //Return Item
            vRingbufferReturnItem(buf_handle, (void *)item);
        } else {
            //Failed to receive item
            printf("Failed to receive item\n");
        }


上記で使った関数の ISR セーフ版は、:cpp:func:`xRingbufferSendFromISR`、:cpp:func:`xRingbufferReceiveFromISR`、:cpp:func:`xRingbufferReceiveSplitFromISR`、:cpp:func:`xRingbufferReceiveUpToFromISR`、:cpp:func:`vRingbufferReturnItemFromISR` を呼び出してください。

.. note::

    バイトがリングバッファ末尾で折り返す場合、``RingbufferReceive[UpTo][FromISR]()`` を 2 回呼ぶ必要があります。

リングバッファへの送信
^^^^^^^^^^^^^^^^^^^^^^

次の図は、項目またはデータの送信における No-Split と Allow-Split バッファとバイトバッファの違いを示します。図はサイズ **18、3、27 バイト** の 3 項目が順に **128 バイトのバッファ** に送信されると仮定しています。

.. packetdiag:: ../../../_static/diagrams/ring-buffer/ring_buffer_send_non_byte_buf.diag
    :caption: No-Split または Allow-Split リングバッファへの項目送信
    :align: center

No-Split および Allow-Split バッファでは、各データ項目の前に 8 バイトのヘッダーがあります。さらに各項目が占める領域は **最も近い 32 ビット境界サイズに切り上げ** られ、全体の 32 ビット境界を維持します。ただし真の項目サイズはヘッダー内に記録され、項目取得時に返されます。

上の図では、18、3、27 バイトの項目はそれぞれ **20、4、28 バイトに切り上げ** られます。各項目の前に 8 バイトヘッダーが追加されます。

.. packetdiag:: ../../../_static/diagrams/ring-buffer/ring_buffer_send_byte_buf.diag
    :caption: バイトバッファへの項目送信
    :align: center

バイトバッファはデータをバイト列として扱い、オーバーヘッド（ヘッダーなし）を発生させません。そのためバイトバッファへ送られたデータはすべて 1 項目にマージされます。

上の図では、18、3、27 バイトの項目は順にバイトバッファに書き込され、**48 バイトの 1 項目にマージ** されます。

SendAcquire と SendComplete の使用
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

No-Split バッファの項目は ``SendAcquire`` で厳密な FIFO 順に取得され、``SendComplete`` でバッファに送信されなければコンシューマからアクセスできません。複数項目を ``SendComplete`` なしで送信または取得でき、取得順と完了順は一致する必要はありません。ただしデータ項目の受信は FIFO 順であるため、最も早く取得した項目に対して ``SendComplete`` を呼ばないと後続項目を受信できません。

次の図は ``SendAcquire`` と ``SendComplete`` が同じ順序で行われないときに起きることを示します。開始時点で、16 バイトのデータ項目がすでにリングバッファに送信されています。その後 ``SendAcquire`` が 20、8、24 バイトの領域取得を呼び出します。

.. packetdiag:: ../../../_static/diagrams/ring-buffer/ring_buffer_send_acquire_complete.diag
    :caption: No-Split リングバッファでの SendAcquire/SendComplete
    :align: center

その後バッファを埋め（使用し）、8、24、20 の順で ``SendComplete`` により送信します。8 バイトと 24 バイトを送信しても、コンシューマは依然として 16 バイトのデータ項目しか取得できません。したがって 20 バイトに ``SendComplete`` を呼ばないと利用できず、20 バイト項目以降のデータ項目も同様です。

20 バイト項目がようやく完了すると、開始時点の 16 バイト項目の直後に、20、8、24 バイトの順ですべての 3 データ項目を受信できます。

Allow-Split バッファとバイトバッファは、取得バッファが完全である必要があるため（折り返し不可）、``SendAcquire`` または ``SendComplete`` の使用を許しません。


折り返し
^^^^^^^^^^^

次の図は、送信項目が折り返しを必要とするときの No-Split、Allow-Split、バイトバッファの違いを示します。図は **128 バイトのバッファ** に **折り返す 56 バイトの空き** があり、**28 バイトの項目** を送信すると仮定しています。

.. packetdiag:: ../../../_static/diagrams/ring-buffer/ring_buffer_wrap_no_split.diag
    :caption: No-Split バッファでの折り返し
    :align: center

No-Split バッファは **連続した空き領域にのみ項目を格納し、いかなる状況でも項目を分割しません**。バッファ末尾の空きが項目とヘッダーを完全に格納するには不足する場合、末尾の空きは **ダミーデータとしてマーク** され、バッファは折り返して項目を先頭の空きに格納します。

上の図では、バッファ末尾の 16 バイトの空きは 28 バイト項目を格納するには不足します。したがって 16 バイトはダミーデータとしてマークされ、項目は先頭の空きに書き込まれます。

.. packetdiag:: ../../../_static/diagrams/ring-buffer/ring_buffer_wrap_allow_split.diag
    :caption: Allow-Split バッファでの折り返し
    :align: center

Allow-Split バッファは、バッファ末尾の空きが項目データとヘッダーを格納するには不足する場合、**項目を 2 部分に分割** しようとします。分割された両部分にそれぞれヘッダーがあるため、追加で 8 バイトのオーバーヘッドがかかります。

上の図では、バッファ末尾の 16 バイトの空きは 28 バイト項目を格納するには不足します。したがって項目は 2 部分（8 バイトと 20 バイト）に分割され、2 部分としてバッファに書き込まれます。

.. note::

    Allow-Split バッファは分割項目の両部分を 2 つの別項目として扱うため、スレッドセーフに分割項目の両方を受信するには :cpp:func:`xRingbufferReceive` の代わりに :cpp:func:`xRingbufferReceiveSplit` を使用します。

.. packetdiag:: ../../../_static/diagrams/ring-buffer/ring_buffer_wrap_byte_buf.diag
    :caption: バイトバッファでの折り返し
    :align: center

バイトバッファは **バッファ末尾の空きに可能な限りデータを格納** し、残りは先頭の空きに格納します。バイトバッファでの折り返しにオーバーヘッドはかかりません。

上の図では、バッファ末尾の 16 バイトの空きは 28 バイトのデータを完全に格納するには不足します。したがって 16 バイトの空きをデータで埋め、残り 12 バイトを先頭の空きに書き込みます。バッファには 2 つの別々の連続部分にデータがあり、バイトバッファは各連続部分を別項目として扱います。

取得／返却
^^^^^^^^^^^^^^^^^^^^

次の図は、データの取得と返却における No-Split と Allow-Split バッファとバイトバッファの違いを示します。

.. packetdiag:: ../../../_static/diagrams/ring-buffer/ring_buffer_read_ret_non_byte_buf.diag
    :caption: No-Split および Allow-Split リングバッファでの取得／返却
    :align: center

No-Split および Allow-Split バッファの項目は **厳密な FIFO 順で取得** され、占有領域を解放するには **返却が必須** です。返却前に複数項目を取得でき、返却順は取得順と一致する必要はありません。ただし領域の解放は FIFO 順であるため、最も早く取得した項目を返却しないと後続項目の領域は解放されません。

上の図では、**16、20、8 バイトの項目が FIFO 順で取得** されています。ただし取得順とは異なる順で返却されています。まず 20 バイト項目が返却され、続いて 8 バイトと 16 バイト項目が返却されます。最初の項目である 16 バイト項目が返却されるまで領域は解放されません。

.. packetdiag:: ../../../_static/diagrams/ring-buffer/ring_buffer_read_ret_byte_buf.diag
    :caption: バイトバッファでのデータ取得／返却
    :align: center

バイトバッファは **返却前の複数回取得を許しません** （各取得の後に返却が必要で、次の取得の前に返却が必要です）。:cpp:func:`xRingbufferReceive` または :cpp:func:`xRingbufferReceiveFromISR` を使うと、格納されている連続データがすべて取得されます。:cpp:func:`xRingbufferReceiveUpTo` または :cpp:func:`xRingbufferReceiveUpToFromISR` で取得バイト数の上限を制限できます。各取得の後に返却が必要なため、データ返却と同時に領域が解放されます。

上の図では、バッファ末尾の 38 バイトの連続データが取得、返却、解放されます。次の :cpp:func:`xRingbufferReceive` または :cpp:func:`xRingbufferReceiveFromISR` の呼び出しは折り返し、先頭の 30 バイトの連続データについて同様に処理します。

.. note::

    Allow-Split バッファから項目を取得するには、:cpp:func:`xRingbufferReceive` または :cpp:func:`xRingbufferReceiveFromISR` ではなく :cpp:func:`xRingbufferReceiveSplit` または :cpp:func:`xRingbufferReceiveSplitFromISR` を使用する必要があります。

キューセット付きリングバッファ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

リングバッファは :cpp:func:`xRingbufferAddToQueueSetRead` で FreeRTOS キューセットに追加でき、リングバッファが項目またはデータを受信するたびにキューセットに通知されます。キューセットに追加した後、リングバッファから項目を取得する試みの前に常に :cpp:func:`xQueueSelectFromSet` を呼ぶ必要があります。選択されたキューセットメンバーがリングバッファか確認するには :cpp:func:`xRingbufferCanRead` を呼びます。

次の例はキューセットとリングバッファの使用を示します。

.. code-block:: c

    #include "freertos/queue.h"
    #include "freertos/ringbuf.h"

    ...

        //Create ring buffer and queue set
        RingbufHandle_t buf_handle = xRingbufferCreate(1028, RINGBUF_TYPE_NOSPLIT);
        QueueSetHandle_t queue_set = xQueueCreateSet(3);

        //Add ring buffer to queue set
        if (xRingbufferAddToQueueSetRead(buf_handle, queue_set) != pdTRUE) {
            printf("Failed to add to queue set\n");
        }

    ...

        //Block on queue set
        QueueSetMemberHandle_t member = xQueueSelectFromSet(queue_set, pdMS_TO_TICKS(1000));

        //Check if member is ring buffer
        if (member != NULL && xRingbufferCanRead(buf_handle, member) == pdTRUE) {
            //Member is ring buffer, receive item from ring buffer
            size_t item_size;
            char *item = (char *)xRingbufferReceive(buf_handle, &item_size, 0);

            //Handle item
            ...

        } else {
            ...
        }

静的割り当てのリングバッファ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`xRingbufferCreateStatic` は、特定のメモリ要件（外部 RAM への割り当てなど）でリングバッファを作成するために使えます。リングバッファが使うメモリブロックはすべて事前に手動割り当てし、:cpp:func:`xRingbufferCreateStatic` に渡してリングバッファとして初期化する必要があります。これらのブロックには次が含まれます。

- 型 :cpp:type:`StaticRingbuffer_t` のリングバッファデータ構造体。
- サイズ ``xBufferSize`` のリングバッファストレージ領域。No-Split および Allow-Split バッファでは ``xBufferSize`` は 32 ビット境界である必要があります。

これらのブロックの割り当て方法はユーザー要件に依存します（すべて静的宣言、または外部 RAM など特定 capability での動的割り当てなど）。

.. note::

    :cpp:func:`xRingbufferCreateStatic` で作成したリングバッファを削除するとき、:cpp:func:`vRingbufferDelete` はいずれのメモリブロックも解放しません。:cpp:func:`vRingbufferDelete` 呼び出し後、ユーザーが手動で解放する必要があります。

以下のコードスニペットは、リングバッファ全体を外部 RAM に割り当てる例です。

.. code-block:: c

    #include "freertos/ringbuf.h"
    #include "freertos/semphr.h"
    #include "esp_heap_caps.h"

    #define BUFFER_SIZE     400      //32-bit aligned size
    #define BUFFER_TYPE     RINGBUF_TYPE_NOSPLIT
    ...

    //Allocate ring buffer data structure and storage area into external RAM
    StaticRingbuffer_t *buffer_struct = (StaticRingbuffer_t *)heap_caps_malloc(sizeof(StaticRingbuffer_t), MALLOC_CAP_SPIRAM);
    uint8_t *buffer_storage = (uint8_t *)heap_caps_malloc(sizeof(uint8_t)*BUFFER_SIZE, MALLOC_CAP_SPIRAM);

    //Create a ring buffer with manually allocated memory
    RingbufHandle_t handle = xRingbufferCreateStatic(BUFFER_SIZE, BUFFER_TYPE, buffer_storage, buffer_struct);

    ...

    //Delete the ring buffer after used
    vRingbufferDelete(handle);

    //Manually free all blocks of memory
    free(buffer_struct);
    free(buffer_storage);


.. ------------------------------------------- ESP-IDF Tick and Idle Hooks ---------------------------------------------

ESP-IDF ティックおよびアイドルフック
------------------------------------

FreeRTOS は、コンパイル時にティックフックとアイドルフックをアプリケーションに提供することを許します。

- FreeRTOS ティックフックは ``CONFIG_FREERTOS_USE_TICK_HOOK`` オプションで有効にできます。アプリケーションは ``void vApplicationTickHook( void )`` コールバックを提供する必要があります。
- FreeRTOS アイドルフックは ``CONFIG_FREERTOS_USE_IDLE_HOOK`` オプションで有効にできます。アプリケーションは ``void vApplicationIdleHook( void )`` コールバックを提供する必要があります。

ただし FreeRTOS のティックフックとアイドルフックには次の欠点があります。

- FreeRTOS フックはコンパイル時に登録される
- 各フックは 1 つだけ登録できる
- マルチコアターゲットでは FreeRTOS フックは対称で、各コアのティック割り込みとアイドルタスクが同じフックを呼ぶ

したがって ESP-IDF は FreeRTOS のティックフックとアイドルフックの機能を補うティックフックとアイドルフックを提供します。ESP-IDF フックの特性は次のとおりです。

- 実行時に登録および登録解除できる
- 複数のフックを登録できる（各タイプ・各コアあたり最大 8 個）
- マルチコアターゲットではフックを非対称にでき、コアごとに異なるフックを登録できる

ESP-IDF フックは次の API で登録および登録解除できます。

- ティックフック:

    - :cpp:func:`esp_register_freertos_tick_hook` または :cpp:func:`esp_register_freertos_tick_hook_for_cpu` で登録
    - :cpp:func:`esp_deregister_freertos_tick_hook` または :cpp:func:`esp_deregister_freertos_tick_hook_for_cpu` で登録解除

- アイドルフック:

    - :cpp:func:`esp_register_freertos_idle_hook` または :cpp:func:`esp_register_freertos_idle_hook_for_cpu` で登録
    - :cpp:func:`esp_deregister_freertos_idle_hook` または :cpp:func:`esp_deregister_freertos_idle_hook_for_cpu` で登録解除

.. note::

    キャッシュが無効な間もティック割り込みはアクティブのままです。したがってティックフック（FreeRTOS または ESP-IDF）関数は内部 RAM に配置する必要があります。詳細は `IRAM セーフな割り込みハンドラー（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/spi_flash_concurrency.html#iram-safe-interrupt-handlers>`_ を参照してください。

.. -------------------------------------------------- TLSP Callback ----------------------------------------------------

TLSP 削除コールバック
-----------------------

Vanilla FreeRTOS はスレッドローカルストレージポインタ（TLSP）機能を提供します。これは特定タスクのタスク制御ブロック（TCB）に直接格納されるポインタです。TLSP により各タスクは独自のデータ構造へのポインタ集合を持てます。Vanilla FreeRTOS はユーザーに次を期待します。

- タスク作成後に :cpp:func:`vTaskSetThreadLocalStoragePointer` を呼んでタスクの TLSP を設定する。
- タスク存命中に :cpp:func:`pvTaskGetThreadLocalStoragePointer` を呼んでタスクの TLSP を取得する。
- タスク削除前に TLSP が指すメモリを解放する。

ただし、TLSP メモリの解放を自動化したい場合があります。そこで ESP-IDF は TLSP 削除コールバックの追加機能を提供します。これらのユーザー提供削除コールバックはタスク削除時に自動呼び出され、すべてのタスクコードに明示的な片付けロジックを追加しなくても TLSP メモリをクリーンアップできます。

TLSP 削除コールバックは TLSP と同様の方法で設定します。

- :cpp:func:`vTaskSetThreadLocalStoragePointerAndDelCallback` は特定の TLSP と関連コールバックの両方を設定します。
- Vanilla FreeRTOS 関数 :cpp:func:`vTaskSetThreadLocalStoragePointer` を呼ぶだけでは、その TLSP の削除コールバックは `NULL` に設定され、タスク削除時にその TLSP 用のコールバックは呼ばれません。

TLSP コールバックを実装するとき、ユーザーは次に注意してください。

- コールバックは **ブロックや yield を試みてはいけません**。クリティカルセクションは可能な限り短くしてください。
- コールバックは削除されたタスクのメモリが解放される直前に呼ばれます。したがって :cpp:func:`vTaskDelete` 自体から、またはアイドルタスクから呼ばれることがあります。

.. --------------------------------------------- ESP-IDF Additional API ------------------------------------------------

.. _freertos-idf-additional-api:

IDF 追加 API
------------------

:component_file:`freertos/esp_additions/include/freertos/idf_additions.h` ヘッダーには ESP-IDF が追加した FreeRTOS 関連ヘルパー関数が含まれます。``#include "freertos/idf_additions.h"`` でこのヘッダーをインクルードできます。

.. ------------------------------------------ Component Specific Properties --------------------------------------------

コンポーネント固有のプロパティ
------------------------------

基本 cmake ビルドプロパティで利用できる標準コンポーネント変数に加え、FreeRTOS コンポーネントは他モジュールとの統合を簡素化する引数（現時点では 1 つのみ）を提供します。

- `ORIG_INCLUDE_PATH` - freertos ルート include フォルダへの絶対パスを含みます。したがって ``#include "freertos/FreeRTOS.h"`` の代わりに、ヘッダーを直接参照できます: ``#include "FreeRTOS.h"``。


.. -------------------------------------------------- API Reference ----------------------------------------------------

API リファレンス
----------------

リングバッファ API
^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/freertos_additions.html>`_

フック API
^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/freertos_additions.html>`_

追加 API
^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/freertos_additions.html>`_
