標準入出力とコンソール出力
============================

:link_to_translation:`en:[English]`

ESP-IDF は C 標準入出力機能、すなわち ``stdin``、``stdout``、``stderr`` ストリームと、これらのストリームを操作する ``printf()`` などの C 標準ライブラリ関数を提供します。

POSIX 系と同様に、これらのストリームはファイル記述子をラップするバッファ付きストリームです。

- ``stdin`` はファイル記述子 ``STDIN_FILENO`` （0）をラップする、ユーザー入力用のバッファ付き読み取りストリームです。
- ``stdout`` は ``STDOUT_FILENO`` （1）をラップする、ユーザー向け出力用のバッファ付き書き込みストリームです。
- ``stderr`` は ``STDERR_FILENO`` （2）をラップする、エラーメッセージ用のバッファ付き書き込みストリームです。

ESP-IDF では ``stdout`` と ``stderr`` の実用上の区別はなく、両方が同じ物理インターフェースへ送られます。多くのアプリケーションは ``stdout`` だけを使います。たとえば ESP-IDF のログ関数はログレベルに関わらず常に ``stdout`` へ書き込みます。

stdin、stdout、stderr の下層ファイル記述子は、英語版の `VFS ドライバー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/vfs.html>`_ に基づいて実装されています。

{IDF_TARGET_NAME} では、ESP-IDF は次の経路での I/O 向け VFS ドライバー実装を提供します。

.. list::

    - UART
    :SOC_USB_SERIAL_JTAG_SUPPORTED: - USB Serial/JTAG
    :SOC_USB_OTG_CONSOLE_SUPPORTED: - USB CDC（USB_OTG ペリフェラル使用）
    - 「Null」（出力なし）

標準入出力はこれらに限定されません。下記で標準入出力のカスタム送信先を有効にする方法を参照してください。

.. note::

    コンソール経路は、別ピンで英語版の `UART ドライバー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/uart.html>`_ で開くアプリケーション UART とは別です。UART ペリフェラルがコンソール出力を提供する場合、USB から UART へのブリッジチップが必要です。多くの開発ボードは、PC と既定の UART0 間のコンソール通信用にオンボードでこのブリッジを備えています。USB または USB Serial/JTAG ペリフェラルがコンソール出力を提供する場合、アダプタチップは不要です。開発ボードの USB コネクタはチップの USB D+/D- ピンに直接接続されます。他の UART ポートのトラフィックは、当該ポートがコンソールとして設定されていない限り ``idf.py monitor`` に現れません。詳細は英語版の `Establish Serial Connection with {IDF_TARGET_NAME} <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/get-started/establish-serial-connection.html>`_ を参照してください。

設定
----

標準入出力の組み込み実装は、次の Kconfig オプションで選択できます。

.. list::

    - ``CONFIG_ESP_CONSOLE_UART_DEFAULT`` — 標準入出力向けに UART を既定オプション（ピン番号、ボーレート）で有効化します。
    - ``CONFIG_ESP_CONSOLE_UART_CUSTOM`` — 標準入出力向けに UART を有効化し、TX/RX ピン番号とボーレートは Kconfig で設定できます。
    :SOC_USB_OTG_CONSOLE_SUPPORTED: - ``CONFIG_ESP_CONSOLE_USB_CDC`` — 標準入出力に USB CDC（USB_OTG ペリフェラル）を有効化します。必要なハードウェア接続の詳細は :doc:`USB OTG コンソール <usb-otg-console>` を参照してください。
    :SOC_USB_SERIAL_JTAG_SUPPORTED: - ``CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG`` — 標準入出力に USB Serial/JTAG を有効化します。必要なハードウェア接続の詳細は :doc:`USB Serial/JTAG コンソール <usb-serial-jtag-console>` を参照してください。
    - ``CONFIG_ESP_CONSOLE_NONE`` — 標準入出力を無効化します。このオプションを選ぶと ``stdin``、``stdout``、``stderr`` は ``/dev/null`` にマップされ、出力も入力も生成しません。

これらのいずれかを有効にすると、対応する VFS ドライバーがアプリケーションに組み込まれ、``stdin``、``stdout``、``stderr`` ストリームを開くのに使われます。``stdout`` と ``stderr`` への書き込みは選択したインターフェースへ送られ、選択したインターフェースからの入力は ``stdin`` で利用できます。

.. only:: SOC_USB_SERIAL_JTAG_SUPPORTED

    セカンダリ出力
    ^^^^^^^^^^^^^^^^

    ESP-IDF は標準出力をセカンダリ送信先へ送る組み込みサポートを持ちます。このオプションにより、たとえば UART と USB Serial/JTAG の両方でアプリ出力を同時に表示できます。

    セカンダリコンソールは出力のみであることに注意してください。

        - アプリケーションが ``stdout`` と ``stderr`` に書き込んだデータは、プライマリとセカンダリの両コンソールへ送られます
        - ``stdin`` にはプライマリコンソールからホストが送ったデータだけが含まれます

    次のセカンダリコンソールオプションがあります。

        - ``CONFIG_ESP_CONSOLE_SECONDARY_USB_SERIAL_JTAG``

    セカンダリコンソールは、下記のランタイム補助シンクに相当するコンパイル時の固定の出力専用送信先です。

標準ストリームと FreeRTOS タスク
----------------------------------

ESP-IDF は ``CONFIG_LIBC`` で定義される LibC 実装に応じて、標準入出力ストリームの 2 種類の実装を提供します。``stdin``、``stdout``、``stderr`` の挙動は実装間で特に、FreeRTOS タスク間での共有の仕方が異なります。

両実装に共通して、各ストリーム（``stdin``、``stdout``、``stderr``）には複数タスクからの同時アクセスを防ぐミューテックスがあります。たとえば 2 つのタスクが同時に ``stdout`` へ書き込む場合、ミューテックスが各タスクの出力が混ざらないようにします。

Newlib
^^^^^^

ESP-IDF では RAM 節約のため、``stdin``、``stdout``、``stderr`` 用の ``FILE`` オブジェクトはすべての FreeRTOS タスクで共有されますが、これらのオブジェクトへのポインタはタスクごとに固有です。つまり次のとおりです。

- ``stdin = fopen("/dev/uart/1", "r")`` のように、特定タスクの ``stdin``、``stdout``、``stderr`` を他タスクに影響せず変更できます。
- 新規タスクの既定 ``stdin``、``stdout``、``stderr`` ストリームを変えるには、タスク作成前に ``_GLOBAL_REENT->_stdin`` （``_stdout``、``_stderr``）を変更します。
- ``fclose`` で既定の ``stdin``、``stdout``、``stderr`` を閉じると ``FILE`` ストリームオブジェクトが閉じられ、他のすべてのタスクに影響します。

Picolibc
^^^^^^^^

POSIX 標準によれば、既定の ``stdin``、``stdout``、``stderr`` ストリームはすべてグローバルで FreeRTOS タスク間で共有されます。つまり次のとおりです。

- ``stdin``、``stdout``、``stderr`` を変更するとすべてのタスクに影響します。特定タスクだけ標準入出力ストリームを変えることはできません。
- スレッドローカルストリームが必要な場合は、ファイルストリームを開きタスク内で ``fscanf()``、``fprintf()`` などで使う形でアプリケーション側に実装する必要があります。

ブロッキングと非ブロッキング I/O
--------------------------------

UART
^^^^

既定では UART VFS は UART への読み書きに簡易関数を使います。書き込みはすべてのデータが UART FIFO に入るまでビジー待機し、読み取りは非ブロッキングで FIFO 内のデータだけを返します。この非ブロッキング読み取りのため、``fscanf("%d\n", &var);`` など上位 C ライブラリ呼び出しが期待どおりにならないことがあります。

UART ドライバーを使うアプリケーションは、VFS にドライバーの割り込み駆動ブロッキング読み書き関数を使わせられます。:cpp:func:`uart_vfs_dev_use_driver` で行えます。基本の非ブロッキング関数へ戻すには :cpp:func:`uart_vfs_dev_use_nonblocking` を呼びます。

割り込み駆動ドライバーをインストールした場合、``fcntl`` と ``O_NONBLOCK`` フラグで非ブロッキング動作の有効/無効もできます。

.. only:: SOC_USB_SERIAL_JTAG_SUPPORTED

    USB Serial/JTAG
    ^^^^^^^^^^^^^^^

    UART と同様、USB Serial/JTAG 向け VFS ドライバーは既定で簡易実装です。書き込みはブロッキング（すべてのデータが送られるまでビジー待機）で、読み取りは非ブロッキングで FIFO 内のデータだけを返します。:cpp:func:`usb_serial_jtag_vfs_use_nonblocking` を呼ぶと、USB Serial/JTAG ドライバーの割り込み駆動ブロッキング読み書きに変更できます。事前に :cpp:func:`usb_serial_jtag_driver_install` で USB Serial/JTAG ドライバーを初期化する必要があります。基本の非ブロッキング関数へ戻すには :cpp:func:`usb_serial_jtag_vfs_use_nonblocking` を呼びます。

    割り込み駆動ドライバーをインストールした場合、``fcntl`` と ``O_NONBLOCK`` で非ブロッキングの有効/無効もできます。

.. only:: SOC_USB_OTG_CONSOLE_SUPPORTED

    USB CDC（USB_OTG ペリフェラル）
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    USB CDC VFS ドライバーは既定でブロッキング I/O です。``fcntl`` と ``O_NONBLOCK`` で非ブロッキングを有効にできます。

改行変換
--------

VFS ドライバーは入出力向けに任意の改行変換機能を提供します。内部では多くのアプリケーションが LF（``\n``）で終端する行を送受信します。端末プログラムによっては CR や CRLF など別の行終端が必要な場合があります。

アプリケーションは次の Kconfig オプションでこの挙動をグローバルに設定できます。

    - 出力
        - ``CONFIG_LIBC_STDOUT_LINE_ENDING_CRLF``
        - ``CONFIG_LIBC_STDOUT_LINE_ENDING_CR``
        - ``CONFIG_LIBC_STDOUT_LINE_ENDING_LF``
    - 入力
        - ``CONFIG_LIBC_STDIN_LINE_ENDING_CRLF``
        - ``CONFIG_LIBC_STDIN_LINE_ENDING_CR``
        - ``CONFIG_LIBC_STDIN_LINE_ENDING_LF``


特定の VFS ドライバー向けの行終端変換も設定できます。

.. list::

    - UART: :cpp:func:`uart_vfs_dev_port_set_rx_line_endings` と :cpp:func:`uart_vfs_dev_port_set_tx_line_endings`
    :SOC_USB_SERIAL_JTAG_SUPPORTED: - USB Serial/JTAG: :cpp:func:`usb_serial_jtag_vfs_set_rx_line_endings` と :cpp:func:`usb_serial_jtag_vfs_set_tx_line_endings`
    :SOC_USB_OTG_CONSOLE_SUPPORTED: - USB CDC（USB_OTG）: :cpp:func:`esp_vfs_dev_cdcacm_set_rx_line_endings` と :cpp:func:`esp_vfs_dev_cdcacm_set_tx_line_endings`

バッファリング
--------------

既定では標準入出力ストリームは行バッファです。ストリームへ書き込んだデータは、改行が書かれるかバッファが満たされるまで下層デバイスへ送られません。たとえば ``printf("Hello")`` だけでは、``printf("\n")`` を呼ぶか、他の出力でバッファが満たされるまで UART へ送られません。

この挙動は ``setvbuf()`` で変更できます。たとえば ``stdout`` のバッファリングを無効にする場合:

.. code-block:: c

    setvbuf(stdout, NULL, _IONBF, 0);

``setvbuf()`` でバッファサイズを増やしたり、完全バッファモードに切り替えたりもできます。

標準入出力のカスタムチャネル
----------------------------

アプリケーション出力をカスタムチャネル（WebSocket 接続など）へ送るには、カスタム VFS ドライバーを作成します。詳細は英語版の `VFS ドキュメント <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/vfs.html>`_ を参照してください。VFS ドライバーは少なくとも次の関数を実装する必要があります。

    - ``open()`` と ``close()``
    - ``write()``
    - ``read()`` — カスタムチャネルを入力にも使う場合のみ
    - ``fstat()`` — 推奨。I/O ストリームの正しいバッファリング挙動のため
    - ``fcntl()`` — 非ブロッキング I/O が必要な場合のみ

カスタム VFS ドライバーを作成したら、:cpp:func:`esp_vfs_register_fs()` で VFS に登録し、``fopen()`` で ``stdout`` と ``stderr`` をカスタムチャネルへリダイレクトします。例:

.. code-block:: c

    FILE *f = fopen("/dev/mychannel", "w");
    if (f == NULL) {
        // handle the error here
    }
    stdout = f;
    stderr = f;

ログ関数（``ESP_LOGE()`` など）は ``stdout`` へ出力します。カスタム VFS 実装（またはその呼び出しコンポーネント）内でログを使う場合は忘れないでください。たとえばカスタム VFS の ``write()`` が失敗し ``ESP_LOGE()`` でログすると、再度 ``stdout`` 経由でカスタム VFS の ``write()`` が呼ばれ、無限ループになります。VFS ドライバーの ``write()`` 実装で再入状態を追跡し、書き込み処理中なら即 return することを推奨します。

コンソール I/O マルチプレクサ
------------------------------

上記のように ``stdout`` と ``stderr`` を手動でリダイレクトするほかに、ESP-IDF はコンソール I/O マルチプレクサを提供します。アプリケーションが 1 つ以上のカスタム VFS バックエンドを登録し、``stdin``/``stdout``/``stderr`` ストリーム自体を再割り当てせずにランタイムで切り替えられます。

マルチプレクサは ``/dev/console`` で公開され、バックエンドを 2 つの役割で管理します。

- **プライマリ** — 有効な読み書きバックエンド。アプリ入力（``stdin``）と出力（``stdout``/``stderr``）はすべてここを通ります。常にちょうど 1 つのバックエンドがプライマリです。:cpp:func:`esp_stdio_set_primary_driver` で選択します。呼び出しは直前のプライマリを返すため、あとで復元できます。直前のプライマリは削除されず、書き込み専用の補助として登録されたままです。Kconfig で選んだ既定コンソールは起動時に自動登録され、プライマリとして開始します。
- **補助（Auxiliary）** — 書き込み専用シンク。``stdout`` と ``stderr`` へ書き込まれたすべてのバイトは、プライマリに加えて登録済みのすべての補助へも分配されます。たとえば物理インターフェース上で対話コンソールを保ちながら、ログファイルやネットワーク接続へコンソール出力をミラーするのに有用です。

バックエンドは :cpp:func:`esp_stdio_register_driver` で追加（最初は補助）し、:cpp:func:`esp_stdio_unregister_driver` で削除します。現在プライマリのバックエンドは登録解除できません。先に :cpp:func:`esp_stdio_set_primary_driver` で別のものを昇格させてください。

同時に登録できるバックエンドの最大数（プライマリとすべての補助、Kconfig 既定を含む）は ``CONFIG_ESP_STDIO_MAX_VFS_ENTRIES`` で設定します。

マルチプレクサ API は ``esp_stdio.h`` で宣言され、``CONFIG_VFS_SUPPORT_IO`` が有効なとき利用できます。各呼び出しの完全な挙動は下記 :ref:`API リファレンス <esp-stdio-api-reference>` を参照してください。

例
^^^

:example:`system/esp_stdio/runtime_registration` は一連の流れを示します。カスタムバックエンドを登録し、有効コンソールにし、後で以前のものへ戻します。

上記のログに関する再入の注意はここでも当てはまります。バックエンドの ``write()`` 実装は、再帰的にコンソールへ書き込むログをトリガしてはいけません。

.. _esp-stdio-api-reference:

API リファレンス
^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の API リファレンス <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/stdio.html#api-reference>`_
