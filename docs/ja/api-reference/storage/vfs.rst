仮想ファイルシステムコンポーネント
==================================

:link_to_translation:`en:[English]`


概要
----

仮想ファイルシステム （VFS） コンポーネントは、ファイルのようなオブジェクトに対して操作できるドライバー向けの統一インターフェースを提供します。これらは実際のファイルシステム （FAT、SPIFFS など） でも、ファイルのようなインターフェースを提供するデバイスドライバーでも構いません。

本コンポーネントにより、``fopen`` や ``fprintf`` などの C ライブラリ関数が FS ドライバーで動作します。高レベルでは、各 FS ドライバーはあるパスプレフィックスにマウントされます。C ライブラリ関数がファイルを開く必要があるとき、VFS コンポーネントはファイルパスに関連付けられた FS ドライバーを検索し、そのドライバーへ呼び出しを転送します。VFS は、返された ``FILE*`` ストリームに対する読み取り、書き込み、その他の呼び出しも同じ FS ドライバーへ転送します。

例えば、FAT ファイルシステムドライバーを ``/fat`` プレフィックスにマウントし、``fopen("/fat/file.txt", "w")`` を呼び出せます。すると VFS コンポーネントは FAT ドライバーの ``open`` 関数を呼び出し、引数 ``/file.txt`` と適切なモードフラグを渡します。返された ``FILE*`` ストリームに対する C ライブラリ関数の以降の呼び出しも、すべて FAT ドライバーへ転送されます。


FS の登録
---------

FS ドライバーを登録するには、アプリケーションが :cpp:type:`esp_vfs_fs_ops_t` 構造体のインスタンスを定義し、FS API への関数ポインタで埋める必要があります。

.. warning::

    コンテキストポインタなしの API バージョンは非推奨であり、将来削除されます。詳細は :ref:`context_api` を参照してください。

.. highlight:: c

::

    // Both esp_vfs_fs_ops_t and its subcomponents have to have static storage
    static const esp_vfs_dir_ops_t myfs_dir = {
        .stat = &myfs_stat,
    };

    static const esp_vfs_fs_ops_t myfs = {
        .write = &myfs_write,
        .open = &myfs_open,
        .close = &myfs_close,
        .read = &myfs_read,
        .dir = &myfs_dir,
    };

    ESP_ERROR_CHECK(esp_vfs_register_fs("/data", &myfs, ESP_VFS_FLAG_STATIC, NULL));


非静的な :cpp:type:`esp_vfs_fs_ops_t`
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ファイルシステムを登録する推奨方法は、メモリ効率が高い静的に割り当てた :cpp:type:`esp_vfs_fs_ops_t` と ``ESP_VFS_FLAG_STATIC`` を併用することです。静的割り当てが使えない場合は、``ESP_VFS_FLAG_STATIC`` を ``ESP_VFS_FLAG_DEFAULT`` に置き換えられます。VFS に渡した構造体の深いコピーを RAM に作り、そのコピーを VFS コンポーネントが管理します。

.. highlight:: c

::

    // Possibly local scope
    {
        esp_vfs_dir_ops_t myfs_dir = {
            .stat = &myfs_stat,
        };

        bool some_condition = false;

        esp_vfs_fs_ops_t myfs = {
            .write = some_condition ? &myfs_special_write : &myfs_write,
            // ... other members
            .dir = &myfs_dir,
        };

        ESP_ERROR_CHECK(esp_vfs_register_fs("/data", &myfs, ESP_VFS_FLAG_DEFAULT, NULL));
    }

.. _context_api:

コンテキスト対応ファイルシステム
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

複数の FS インスタンスをマウントするときなど、マウントポイント固有のファイル記述子テーブルなどのコンテキストをファイルシステム関数へ渡すことが有益または必要な場合があります。このため、:cpp:type:`esp_vfs_fs_ops_t` には各メンバの ``_p`` 接尾辞付きの第 2 バージョンがあります。例えば ``read`` 関数には対応する ``read_p`` 関数があります。これらは追加の第 1 引数を取ります。FS 登録時は ``ESP_VFS_FLAG_CONTEXT_PTR`` を指定し、最後の引数としてコンテキストポインタを渡す必要があります。

::

    ssize_t myfs_write(myfs_t* fs, int fd, const void * data, size_t size);

    // In definition of esp_vfs_fs_ops_t:
        .write_p = &myfs_write,
    // ... other members initialized

    // When registering FS, pass the ESP_VFS_FLAG_CONTEXT_PTR flag, alongside FS context pointer as the third and fourth arguments, respectively
    // (hypothetical myfs_mount function is used for illustrative purposes)
    myfs_t* myfs_inst1 = myfs_mount(partition1->offset, partition1->size);
    ESP_ERROR_CHECK(esp_vfs_register_fs("/data1", &myfs, ESP_VFS_FLAG_STATIC | ESP_VFS_FLAG_CONTEXT_PTR, myfs_inst1));

    // Can register another instance:
    myfs_t* myfs_inst2 = myfs_mount(partition2->offset, partition2->size);
    ESP_ERROR_CHECK(esp_vfs_register_fs("/data2", &myfs, ESP_VFS_FLAG_STATIC | ESP_VFS_FLAG_CONTEXT_PTR, myfs_inst2));


同期入出力多重化
----------------

VFS コンポーネントでは、:cpp:func:`select` による同期入出力多重化がサポートされます。実装は次のように動作します。

1. :cpp:func:`select` は、さまざまな VFS ドライバーに属しうるファイル記述子で呼び出されます。

2. ファイル記述子は、VFS ドライバーごとにグループに分けられます。

3. ソケット以外の VFS ドライバーに属するファイル記述子は、本ページ後半で説明する :cpp:func:`start_select` により各 VFS ドライバーへ渡されます。この関数は、当該ドライバー向けの :cpp:func:`select` のドライバー固有実装です。これはノンブロッキング呼び出しであり、指定ファイル記述子に関連するイベント確認の環境を設定したら直ちに戻る必要があります。

4. ソケット VFS ドライバーに属するファイル記述子は、本ページ後半の :cpp:func:`socket_select` によりソケットドライバーへ渡されます。これはブロッキング呼び出しで、ソケットファイル記述子に関連するイベントがあるか、非ソケットドライバーが :cpp:func:`socket_select` の終了を通知するまで戻りません。

5. 各 VFS ドライバーから結果を集め、イベント確認用環境の終了処理によりすべてのドライバーを停止します。

6. :cpp:func:`select` 呼び出しが終了し、適切な結果を返します。


非ソケット VFS ドライバー
^^^^^^^^^^^^^^^^^^^^^^^^^

ソケット以外の VFS ドライバーに属するファイル記述子で :cpp:func:`select` を使う場合は、次の例と同様に :cpp:func:`start_select` と :cpp:func:`end_select` を登録する必要があります。

.. highlight:: c

::

    // In definition of esp_vfs_select_ops_t:
        .start_select = &uart_start_select,
        .end_select = &uart_end_select,
    // ... other members initialized

:cpp:func:`start_select` は、当該 VFS ドライバーに属するファイル記述子の読み取り/書き込み/エラー条件検出の環境を設定するために呼び出されます。

:cpp:func:`end_select` は、:cpp:func:`start_select` で設定した環境を停止/終了処理/解放するために呼び出されます。

.. note::

    まれな状況では、前に :cpp:func:`start_select` を呼ばずに :cpp:func:`end_select` が呼ばれることがあります。この場合 :cpp:func:`end_select` は正常に失敗する必要があります （クラッシュせずエラーを返すこと）。

詳細は :component_file:`esp_driver_uart/src/uart_vfs.c` の UART ペリフェラル向けリファレンス実装、とくに :cpp:func:`uart_vfs_dev_register`、:cpp:func:`uart_start_select`、:cpp:func:`uart_end_select` を参照してください。

VFS ファイル記述子で :cpp:func:`select` を使う例は次を確認してください。

- :example:`peripherals/uart/uart_select`
- :example:`system/select`


ソケット VFS ドライバー
^^^^^^^^^^^^^^^^^^^^^^^

ソケット VFS ドライバーは :cpp:func:`select` の独自内部実装を使い、非ソケット VFS ドライバーは読み取り/書き込み/エラー条件でそれに通知します。

ソケット VFS ドライバーは、次の関数が定義された状態で登録する必要があります。

.. highlight:: c

::

    // In definition of esp_vfs_select_ops_t:
        .socket_select = &lwip_select,
        .get_socket_select_semaphore = &lwip_get_socket_select_semaphore,
        .stop_socket_select = &lwip_stop_socket_select,
        .stop_socket_select_isr = &lwip_stop_socket_select_isr,
    // ... other members initialized

:cpp:func:`socket_select` はソケットドライバー向けの :cpp:func:`select` の内部実装です。ソケット VFS に属するファイル記述子でのみ動作します。

:cpp:func:`get_socket_select_semaphore` は、非ソケットドライバーが :cpp:func:`socket_select` 内の待機を止めるために使う同期オブジェクト （セマフォ） を返します。

:cpp:func:`stop_socket_select` は、:cpp:func:`get_socket_select_semaphore` が返したオブジェクトを渡して :cpp:func:`socket_select` 内の待機を止めるために使います。

:cpp:func:`stop_socket_select_isr` は :cpp:func:`stop_socket_select` と同じ機能ですが、ISR から使えます。

LWIP を使ったソケットドライバーのリファレンス実装は :component_file:`lwip/port/vfs_lwip.c` を参照してください。

.. note::

    ソケットファイル記述子だけに :cpp:func:`select` を使う場合は、コードサイズ削減とパフォーマンス向上のため ``CONFIG_VFS_SUPPORT_SELECT`` オプションを無効にできます。

    アクティブな :cpp:func:`select` 呼び出しの最中にソケットドライバーを変更しないでください。未定義の動作が起こる可能性があります。


パス
----

登録された各 FS には関連するパスプレフィックスがあります。このプレフィックスは、このパーティションの「マウントポイント」とみなせます。

マウントポイントがネストしている場合、ファイルを開くときは最も長く一致するパスプレフィックスを持つマウントポイントが使われます。例えば、VFS に次のファイルシステムが登録されているとします。

- /data 上の FS 1
- /data/static 上の FS 2

このとき:

- ``/data/log.txt`` を開くときは FS 1 が使われます。
- ``/data/static/index.html`` を開くときは FS 2 が使われます。
- FS 2 に ``/index.html"`` が存在しなくても、FS 1 は ``/static/index.html`` について **検索されません** 。

一般規則として、マウントポイント名はパス区切り （``/``） で始まり、区切りの後に少なくとも 1 文字を含む必要があります。ただし、空のマウントポイント名もサポートされ、アプリケーションが「フォールバック」ファイルシステムを提供したり VFS 機能を完全に上書きしたりする場合に使えます。プレフィックスが与えられたパスに一致しない場合に、そのファイルシステムが使われます。

VFS はパス名内のドット （``.``） を特別には扱いません。``..`` を親ディレクトリへの参照として扱いません。上の例では、パス ``/data/static/../log.txt`` を使っても FS 1 の ``/log.txt`` を開く呼び出しにはなりません。特定の FS ドライバー （FATFS など） はファイル名内のドットを異なる扱いにする場合があります。

ファイルを開くとき、FS ドライバーはファイルへの相対パスだけを受け取ります。例えば:

1. ``myfs`` ドライバーは ``/data`` をパスプレフィックスとして登録されている。
2. アプリケーションが ``fopen("/data/config.json", ...)`` を呼び出す。
3. VFS コンポーネントが ``myfs_open("/config.json", ...)`` を呼び出す。
4. ``myfs`` ドライバーが ``/config.json`` ファイルを開く。

VFS はファイルパス全体の長さに上限を設けませんが、FS パスプレフィックスは ``ESP_VFS_PATH_MAX`` 文字に制限します。個々の FS ドライバーは独自のファイル名長制限を持つ場合があります。


ファイル記述子
--------------

ファイル記述子は ``0`` から ``FD_SETSIZE - 1`` の小さな非負整数です。``FD_SETSIZE`` は ``sys/select.h`` で定義されます。最大のファイル記述子 （``CONFIG_LWIP_MAX_SOCKETS`` で設定） はソケット用に予約されます。VFS コンポーネントは、グローバルファイル記述子を ``s_vfs`` 配列に登録された VFS ドライバーインデックスへ対応付けるルックアップテーブル ``s_fd_table`` を保持します。

標準 I/O ストリーム （``stdin``、``stdout``、``stderr``） は、それぞれファイル記述子 ``0``、``1``、``2`` に対応付けられます。標準 I/O の詳細は :doc:`../../api-guides/stdio` を参照してください。

``eventfd()``
-------------

``eventfd()`` 呼び出しは、``select()`` ベースのループへカスタムイベントを通知する強力な手段です。ESP-IDF の ``eventfd()`` 実装は、一般に `man(2) eventfd <https://man7.org/linux/man-pages/man2/eventfd.2.html>`_ で説明されているものと同じですが、次を除きます。

- ``eventfd()`` を呼ぶ前に ``esp_vfs_eventfd_register()`` を呼ぶ必要があります。
- フラグのオプション ``EFD_CLOEXEC``、``EFD_NONBLOCK``、``EFD_SEMAPHORE`` はサポートされません。
- フラグにオプション ``EFD_SUPPORT_ISR`` が追加されています。このフラグは割り込みハンドラで eventfd を読み書きするために必要です。

Linux と同様、``eventfd()``、``eventfd_t``、``eventfd_read()``、``eventfd_write()`` も ``sys/eventfd.h`` で宣言されています。

``EFD_SUPPORT_ISR`` で eventfd を作成すると、このファイルが設定されている ``select()`` の開始と終了の間、およびファイルの読み書き時に、一時的に割り込みが無効になることに注意してください。


よく知られた VFS デバイス
-------------------------

IDF はアプリケーションが使える複数の VFS デバイスを定義しています。これらには次などがあります。

* ``/dev/uart/<UART NUMBER>`` — VFS ドライバーで開いた UART へのファイルマッピング。UART 番号は UART ペリフェラルの番号です。
* ``/dev/null`` — 書き込んだデータをすべて破棄し、読み取ると EOF を返すファイル。``CONFIG_VFS_INITIALIZE_DEV_NULL`` が有効なら自動作成されます。
* ``/dev/console`` — menuconfig の ``CONFIG_ESP_CONSOLE_UART`` と ``CONFIG_ESP_CONSOLE_SECONDARY`` で指定したプライマリおよびセカンダリ出力に接続されるファイル。詳細は :doc:`../../api-guides/stdio` を参照してください。


アプリケーションの例
--------------------

- :example:`system/eventfd` は、``eventfd()`` を使ってタスクと ISR からのイベントを ``select()`` ベースのメインループで集約する方法を示します。2 つのタスクとタイマー ISR （割り込みサービスルーチン） コールバックを使います。

- :example:`system/select` は、``select()`` 関数による同期 I/O 多重化の使い方を示します。UART とソケットのファイル記述子を使い、他タスクから送られたメッセージを受信するループバックとして両方を設定します。

- :example:`storage/semihost_vfs` は、セミホスティング VFS ドライバーの使い方を示します。ホストディレクトリの登録、UART からホスト上のファイルへの stdout リダイレクト、テキストファイルの内容の読み取りと表示を含みます。


API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/vfs.html>`_
