========================
イベントループライブラリ
========================

:link_to_translation:`en:[English]`

概要
----

イベントループライブラリを使うと、コンポーネントがイベントを宣言し、他のコンポーネントが、そのイベントが起きたときに実行するコードであるハンドラーを登録できます。これにより、疎結合なコンポーネントは、アプリケーションを介さずに、他のコンポーネントの状態変化へ必要な動作を結び付けられます。また、コードの実行を直列化し、別のコンテキストへ遅らせることで、イベント処理が単純になります。

.. only:: SOC_WIFI_SUPPORTED

    よくある例は、高レベルライブラリが Wi-Fi ライブラリを使う場合です。:ref:`{IDF_TARGET_NAME} の Wi-Fi プログラミングモデル <wifi-programming-model>` を直接購読し、それらのイベントに応じて動作できます。

.. only:: SOC_BT_SUPPORTED

    .. note::

        Bluetooth スタックの各モジュールは、イベントループライブラリではなく、専用のコールバック関数を通じてアプリケーションへイベントを届けます。

``esp_event`` API の使い方
--------------------------

このライブラリの利用者にとって重要なオブジェクトは、イベントとイベントループの 2 つです。

イベントは、アクセスポイントへの Wi-Fi 接続の成功のような、重要な出来事を示します。イベントを参照するときは、2 部構成の識別子を使います。詳細は :ref:`イベントの宣言と定義 <esp-event-declaring-defining-events>` を参照してください。イベントループは、イベントとイベントハンドラーの間の橋渡しです。イベントソースは、イベントループライブラリが提供する API を使ってイベントをイベントループへポストし、イベントループへ登録されたイベントハンドラーが、特定の種類のイベントに応答します。

このライブラリの使い方は、おおむね次の流れです。

1. ユーザーは、イベントがループへポストされたときに実行する関数を定義します。この関数をイベントハンドラーと呼び、:cpp:type:`esp_event_handler_t` と同じシグネチャを持ちます。
2. :cpp:func:`esp_event_loop_create` でイベントループを作成します。型 :cpp:type:`esp_event_loop_handle_t` の、ループへのハンドルが出力されます。この API で作成したイベントループを、ユーザーイベントループと呼びます。一方、:ref:`既定のイベントループ <esp-event-default-loops>` で説明する、既定のイベントループという特別な種類もあります。
3. コンポーネントは、:cpp:func:`esp_event_handler_register_with` を使ってイベントハンドラーをループへ登録します。ハンドラーは複数のループへ登録できます。:ref:`ハンドラー登録に関する注意 <esp-event-handler-registration>` を参照してください。
4. イベントソースは、:cpp:func:`esp_event_post_to` を使ってイベントをループへポストします。
5. ハンドラーが呼ばれないようにしたいコンポーネントは、:cpp:func:`esp_event_handler_unregister_with` を使ってループから登録を解除できます。
6. 不要になったイベントループは、:cpp:func:`esp_event_loop_delete` で削除できます。

コードでは、上の流れは次のようになります。

.. code-block:: c

    // 1. イベントハンドラーを定義する
    void run_on_event(void* handler_arg, esp_event_base_t base, int32_t id, void* event_data)
    {
        // イベントハンドラーの処理
    }

    void app_main()
    {
        // 2. 作成するループの性質を指定するため、型 esp_event_loop_args_t の設定構造体が必要です。他の API が操作対象のループを参照するために必要な、型 esp_event_loop_handle_t のハンドルを取得します。
        esp_event_loop_args_t loop_args = {
            .queue_size = ...,
            .task_name = ...
            .task_priority = ...,
            .task_stack_size = ...,
            .task_core_id = ...
        };

        esp_event_loop_handle_t loop_handle;

        esp_event_loop_create(&loop_args, &loop_handle);

        // 3. (1) で定義したイベントハンドラーを登録します。MY_EVENT_BASE と MY_EVENT_ID は仮のイベントを指定し、それがループへポストされたときハンドラー run_on_event が実行されます。
        esp_event_handler_register_with(loop_handle, MY_EVENT_BASE, MY_EVENT_ID, run_on_event, ...);

        ...

        // 4. イベントをループへポストします。イベントはイベントループのキューに入ります。いずれイベントループは、ポストされたイベントへ登録されたイベントハンドラー（ここでは run_on_event）を実行します。手順を簡単にするため、この例では app_main から esp_event_post_to を呼びますが、ポストは他のどのタスクからでもできます（そちらの方がより実用的です）。
        esp_event_post_to(loop_handle, MY_EVENT_BASE, MY_EVENT_ID, ...);

        ...

        // 5. 不要になったハンドラーの登録を解除する
        esp_event_handler_unregister_with(loop_handle, MY_EVENT_BASE, MY_EVENT_ID, run_on_event);

        ...

        // 6. 不要になったイベントループを削除する
        esp_event_loop_delete(loop_handle);
    }

.. _esp-event-declaring-defining-events:

イベントの宣言と定義
--------------------

前に述べたとおり、イベントは 2 部構成の識別子からなります。イベントベースとイベント ID です。イベントベースは、独立したイベントのグループを識別します。イベント ID は、そのグループの中のイベントを識別します。イベントベースとイベント ID は、それぞれ人の姓と名に相当します。姓は家族を識別し、名はその家族の中の人を識別します。

イベントループライブラリは、イベントベースを簡単に宣言し、定義するためのマクロを提供します。

イベントベースの宣言:

.. code-block:: c

    ESP_EVENT_DECLARE_BASE(EVENT_BASE);

イベントベースの定義:

.. code-block:: c

    ESP_EVENT_DEFINE_BASE(EVENT_BASE);

.. note::

    ESP-IDF では、システムイベントのベース識別子は大文字で、末尾に ``_EVENT`` が付きます。たとえば、Wi-Fi イベントのベースは ``WIFI_EVENT`` として宣言および定義され、Ethernet イベントのベースは ``ETHERNET_EVENT``、という具合です。目的は、イベントベースを定数のように見せることです（マクロ ``ESP_EVENT_DECLARE_BASE`` と ``ESP_EVENT_DEFINE_BASE`` の定義から見ると、これらはグローバル変数です）。

イベント ID は、列挙型として宣言することを推奨します。可視性のため、これらは通常、公開ヘッダーファイルに置きます。

イベント ID:

.. code-block:: c

    enum {
        EVENT_ID_1,
        EVENT_ID_2,
        EVENT_ID_3,
        ...
    }

.. _esp-event-default-loops:

既定のイベントループ
--------------------

既定のイベントループは、システムイベント（たとえば Wi-Fi イベント）に使う特別な種類のループです。このループのハンドルはユーザーから隠されており、作成、削除、ハンドラーの登録と登録解除、イベントのポストは、ユーザーイベントループ用 API の変種を通じて行います。次の表は、それらの変種と、対応するユーザーイベントループの API を示します。

.. list-table::
    :header-rows: 1
    :widths: 60 60
    :align: center

    * - ユーザーイベントループ
      - 既定のイベントループ
    * - :cpp:func:`esp_event_loop_create`
      - :cpp:func:`esp_event_loop_create_default`
    * - :cpp:func:`esp_event_loop_delete`
      - :cpp:func:`esp_event_loop_delete_default`
    * - :cpp:func:`esp_event_handler_register_with`
      - :cpp:func:`esp_event_handler_register`
    * - :cpp:func:`esp_event_handler_unregister_with`
      - :cpp:func:`esp_event_handler_unregister`
    * - :cpp:func:`esp_event_post_to`
      - :cpp:func:`esp_event_post`

両者のシグネチャを比べると、ほぼ同じです。違いは、既定のイベントループ API ではループハンドルを指定しない点です。

API の違いと、システムイベントのポスト先として特別に定められている点を除けば、既定のイベントループとユーザーイベントループの動作に違いはありません。メモリを節約するために独自のループを作らない場合は、ユーザー自身のイベントを既定のイベントループへポストすることもできます。

.. _esp-event-handler-registration:

ハンドラー登録に関する注意
--------------------------

:cpp:func:`esp_event_handler_register_with` を複数回呼ぶと、1 つのハンドラーを複数のイベントへ個別に登録できます。それらの呼び出しでは、ハンドラーを実行するイベントベースとイベント ID を指定できます。

ただし、次の場合にハンドラーを実行したいことがあります。

(1) ループへポストされたすべてのイベント
(2) 特定のベース識別子を持つすべてのイベント

これは、特別なイベントベース識別子 ``ESP_EVENT_ANY_BASE`` と、特別なイベント ID ``ESP_EVENT_ANY_ID`` で可能です。これらの特別な識別子は、:cpp:func:`esp_event_handler_register_with` のイベントベース引数とイベント ID 引数として渡せます。

したがって、:cpp:func:`esp_event_handler_register_with` に渡せる引数は次のとおりです。

1. <event base>、<event ID> - ベースが <event base> でイベント ID が <event ID> のイベントがループへポストされたとき、ハンドラーが実行されます
2. <event base>、ESP_EVENT_ANY_ID - ベースが <event base> の任意のイベントがループへポストされたとき、ハンドラーが実行されます
3. ESP_EVENT_ANY_BASE、ESP_EVENT_ANY_ID - 任意のイベントがループへポストされたとき、ハンドラーが実行されます

例として、次のハンドラー登録を行ったとします。

.. code-block:: c

    esp_event_handler_register_with(loop_handle, MY_EVENT_BASE, MY_EVENT_ID, run_on_event_1, ...);
    esp_event_handler_register_with(loop_handle, MY_EVENT_BASE, ESP_EVENT_ANY_ID, run_on_event_2, ...);
    esp_event_handler_register_with(loop_handle, ESP_EVENT_ANY_BASE, ESP_EVENT_ANY_ID, run_on_event_3, ...);

仮のイベント ``MY_EVENT_BASE``、``MY_EVENT_ID`` がポストされると、3 つのハンドラー ``run_on_event_1``、``run_on_event_2``、``run_on_event_3`` がすべて実行されます。

仮のイベント ``MY_EVENT_BASE``、``MY_OTHER_EVENT_ID`` がポストされると、``run_on_event_2`` と ``run_on_event_3`` だけが実行されます。

仮のイベント ``MY_OTHER_EVENT_BASE``、``MY_OTHER_EVENT_ID`` がポストされると、``run_on_event_3`` だけが実行されます。

ハンドラー自身の登録解除
^^^^^^^^^^^^^^^^^^^^^^^^

一般に、イベントループによって実行されるイベントハンドラーが、**そのイベントループで登録や登録解除を行うことは許可されません**。ただし例外が 1 つあり、ハンドラーが自分自身の登録を解除することは許可されます。たとえば、次のコードが可能です。

.. code-block:: c

    void run_on_event(void* handler_arg, esp_event_base_t base, int32_t id, void* event_data)
    {
        esp_event_loop_handle_t *loop_handle = (esp_event_loop_handle_t*) handler_arg;
        esp_event_handler_unregister_with(*loop_handle, MY_EVENT_BASE, MY_EVENT_ID, run_on_event);
    }

    void app_main(void)
    {
        esp_event_loop_handle_t loop_handle;
        esp_event_loop_create(&loop_args, &loop_handle);
        esp_event_handler_register_with(loop_handle, MY_EVENT_BASE, MY_EVENT_ID, run_on_event, &loop_handle);
        // ... どこかの時点で MY_EVENT_BASE と MY_EVENT_ID をポストし、ループを実行する
    }


ハンドラーの登録順とディスパッチ順
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

一般的な規則は、ディスパッチ時にポストされたイベントへ一致するハンドラーのうち、先に登録されたものが先に実行される、というものです。登録をすべて単一のタスクで行うなら、他のハンドラーより先に登録することで、どれを先に実行するかを制御できます。この動作を利用する場合、複数のタスクがハンドラーを登録するときは注意が必要です。「先に登録されたものが先に実行される」という動作自体はそのまま成り立ちますが、先に実行されたタスクのハンドラーが先に登録されます。単一のタスクが続けて登録したハンドラーは、互いの相対順のままディスパッチされます。ただし、そのタスクが登録の途中で、同じくハンドラーを登録する別のタスクにプリエンプトされた場合、ディスパッチ時にはそれらのハンドラーも間に入って実行されます。


イベントループのプロファイリング
--------------------------------

作成されたすべてのイベントループについて統計を集めるには、イベントループのプロファイリング （``CONFIG_ESP_EVENT_LOOP_PROFILING``） を有効にします。集めた統計をファイルストリームへ出力するには、:cpp:func:`esp_event_dump` を使います。ダンプに含まれる情報の詳細は、:cpp:func:`esp_event_dump` の API リファレンスを参照してください。

アプリケーションの例
--------------------

- :example:`system/esp_event/default_event_loop` は、{IDF_TARGET_NAME} の既定のイベントループでイベントをポストし、処理する方法を示します。イベントの宣言と定義、既定のイベントループの作成、ループへのイベントのポスト、イベントハンドラーの登録と登録解除を含みます。

- :example:`system/esp_event/user_event_loops` は、{IDF_TARGET_NAME} でユーザーイベントループを作成し、使う方法を示します。イベントループの作成と実行、ハンドラーの登録と登録解除、イベントのポストを含み、既定のイベントループを超えたさまざまな用途を扱えます。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_event.html>`_

関連文書
--------

.. toctree::
    :maxdepth: 1
