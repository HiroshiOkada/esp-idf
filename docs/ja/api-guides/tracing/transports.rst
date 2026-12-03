アプリケーションレベルトレーシングトランスポート（apptrace）
============================================================

:link_to_translation:`en:[English]`

**Application Level Tracing** ライブラリ（``app_trace`` コンポーネント）は、:doc:`esp_trace <index>` トレーシングシステムが既定で使うトランスポートです。JTAG または UART インターフェース経由でホストと {IDF_TARGET_NAME} の間で任意データを転送し、プログラム実行へのオーバーヘッドは小さいです。JTAG と UART を同時に使うことも可能です。UART インターフェースは主に SEGGER SystemView ツールとの接続に使われます（:doc:`sysview` を参照）。USB Serial JTAG ペリフェラル経由のトレーシングは apptrace ではなく別トランスポートが提供します。

本ページはトランスポート自体を文書化します。構成方法、この経路での任意アプリケーションデータの送受信、データ収集に使うホスト側 OpenOCD コマンドです。このトランスポート上に構築される高レベル機能は別途文書化されています。

- SEGGER SystemView によるシステム動作分析: :doc:`sysview` を参照。
- Gcov によるソースコードカバレッジ: :doc:`gcov` を参照。
- 独自トレースレコーダの接続: :doc:`custom-trace-library` を参照。

概要
----

開発者はこのライブラリで、実行時のアプリケーション固有の状態をホストへ送り、逆方向でコマンドやその他の情報を受信できます。このライブラリの主なスタンドアロン用途は次のとおりです。

1. アプリケーション固有データの収集。:ref:`app_trace-application-specific-tracing` を参照。
2. ホストへの軽量ロギング。:ref:`app_trace-logging-to-host` を参照。

JTAG インターフェース経由で動作するときに使うトレーシングコンポーネントを下図に示します。

.. figure:: ../../../_static/app_trace-overview.jpg
    :align: center
    :alt: JTAG 経由で動作するときのトレーシングコンポーネント

    JTAG 経由で動作するときに使うトレーシングコンポーネント


動作モード
----------

本ライブラリは 2 つの動作モードをサポートします。

**ポストモーテムモード:** これが既定モードです。ホスト側との対話は不要です。このモードでは、トレーシングモジュールはホストが *HW UP BUFFER* からすべてのデータを読み終えたかを確認せず、古いデータを新しいデータで直接上書きします。クラッシュ直前のプログラム動作の分析など、最新のトレースデータだけが重要な場合に有用です。ホストは JTAG 経由の場合など、ユーザー要求時や専用 OpenOCD コマンドで後からデータを読めます。

**ストリーミングモード:** ホストが {IDF_TARGET_NAME} に接続するとトレーシングモジュールはこのモードに入ります。このモードでは *HW UP BUFFER* へ新データを書く前に十分な空きがあるか確認し、必要ならホストがデータを読んで十分なメモリを解放するのを待ちます。最大待ち時間は、ユーザーが対応 API に渡すタイムアウト値で制御されます。最大待ち時間に有限値を指定してトレースバッファへ書こうとすると、データが破棄されることがあります。特に ISR や OS スケジューラコードなど時間クリティカルなコードからのトレーシングでは、無限タイムアウトはシステム異常を招く可能性があります。


構成オプションと依存関係
------------------------

本機能の利用は 2 つのコンポーネントに依存します。

1. **ホスト側:** アプリケーショントレーシングは JTAG 経由で行うため、ホストで OpenOCD をセットアップして実行する必要があります。手順は :doc:`JTAG デバッグ </api-guides/jtag-debugging/index>` を参照してください。

2. **ターゲット側:** menuconfig でアプリケーショントレーシング機能を有効にできます。**重要:** まず ``CONFIG_ESP_TRACE_TRANSPORT`` を ``ESP-IDF apptrace`` に設定する必要があります。関連するアプリケーションレベルトレーシングオプションが利用可能になります。ここでトレースデータの送信先を構成できます。UART インターフェースでは、ポート番号、ボーレート、TX／RX ピン番号、UART 関連の追加パラメータを定義する必要があります。トレースライブラリ（例: SEGGER SystemView）を選択した場合も、これらの設定がライブラリに使われます。

.. note::

    より高いデータレートとドロップパケット数の最小化のため、JTAG クロック周波数の設定を最適化し、最大にしつつ JTAG の安定動作を維持することを推奨します。`JTAG 速度の最適化（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/index.html#jtag-debugging-tip-optimize-jtag-speed>`_ を参照してください。

上記以外の menuconfig オプションがいくつかあります。

1. パニック時にホストへ最後のトレースデータをフラッシュするしきい値（``CONFIG_APPTRACE_POSTMORTEM_FLUSH_THRESH``）。JTAG 経由の性質上このオプションが必要です。このモードではトレースデータは 16 KB ブロック単位でホストに公開されます。ポストモーテムモードで 1 ブロックが満杯になるとホストに公開され、前のブロックは利用できなくなります。つまりトレースデータは 16 KB 粒度で上書きされます。パニック時、現在の入力ブロックの最新データがホストに公開され、ホストは事後分析のために読めます。ごく少量のデータがまだホストに公開されていない状態でシステムパニックが起きることがあります。その場合、収集済みの前の 16 KB は失われ、ホストは最新だがごく小さなトレース片しか見えません。問題診断には不十分なことがあります。この menuconfig オプションでその状況を避けられます。パニック時のデータフラッシュしきい値を制御します。例えば、直近のトレースデータとして最低 512 バイト必要と決め、パニック時点で 512 バイト未満の保留データしかない場合はフラッシュせず、前の 16 KB を上書きしない、とできます。本オプションはポストモーテムモードかつ JTAG 経由のときのみ意味があります。

2. パニック時にホストへ最後のトレースデータをフラッシュするタイムアウト（``CONFIG_APPTRACE_ONPANIC_HOST_FLUSH_TMO``）。本オプションはストリーミングモードでのみ意味があり、パニック時にホストが最後のデータを読むまでトレーシングモジュールが待つ最大時間を制御します。

3. 内部同期ロック（``CONFIG_APPTRACE_LOCK_ENABLE``）。複数タスクが同時にトレースデータを生成するときのデータ破損を防ぐため、ロックでトレースバッファ書き込みを保護するには本オプションを有効にします。

4. UART RX/TX リングバッファサイズ（``CONFIG_APPTRACE_UART_TX_BUFF_SIZE``）。バッファサイズは UART 経由で転送するデータ量に依存します。

5. UART TX メッセージサイズ（``CONFIG_APPTRACE_UART_TX_MSG_SIZE``）。転送する単一メッセージの最大サイズです。


本ライブラリの使い方
--------------------

本ライブラリはホストと {IDF_TARGET_NAME} 間で任意データを転送する API を提供します。menuconfig で有効にすると、アプリケーショントレーシングモジュールは menuconfig の構成を使ってシステム起動時に自動初期化されます。対応 API を呼んでデータの送信、受信、フラッシュができます。

オプションとして、弱いコールバック関数 :cpp:func:`esp_apptrace_get_user_params()` を実装して既定構成を上書きできます。トレースライブラリが選択されていないとき、このコールバックが有効になり、Application Level Tracing ライブラリ（``app_trace`` コンポーネント）がスタンドアロンで動作します。それ以外では構成上書きに :cpp:func:`esp_trace_get_user_params()` が使われます。

クイックスタート概要
--------------------

1. Application Level Tracing API によるスタンドアロン利用

   menuconfig でトレースライブラリを無効にし、Application Level Tracing トランスポートを有効にします。

   - ``CONFIG_ESP_TRACE_LIBRARY`` を ``None`` に設定
   - ``CONFIG_ESP_TRACE_TRANSPORT`` を ``ESP-IDF apptrace`` に設定

   代わりに ``sdkconfig.defaults`` で次のオプションを設定してスタンドアロンモードを強制できます。

   .. code-block:: none

      CONFIG_ESP_TRACE_ENABLE=y
      CONFIG_ESP_TRACE_LIB_NONE=y
      CONFIG_ESP_TRACE_TRANSPORT_APPTRACE=y

   ``CONFIG_APPTRACE_DESTINATION`` で送信先を構成します。

2. ``esp_apptrace_get_user_params()`` による実行時構成

   - Kconfig で ``All (runtime selection)`` （``APPTRACE_DEST_ALL``）を選ぶと、コールバックは実行時に JTAG と UART を切り替え、パラメータを調整できます。
   - Kconfig で単一の送信先（JTAG または UART）を選ぶと、コールバックは実行時にその送信先のパラメータを上書きできますが、送信先タイプは切り替えられません。

.. note::

    アプリケーショントレーシングは esp_trace ライブラリへのトランスポートアダプターとしても動作できます。その場合、Application Level Tracing ライブラリは直接使用されず、選択した esp_trace ライブラリ経由で新しい API が使われます。:doc:`index` を参照してください。

.. note::

    以下のコード例は、Application Level Tracing ライブラリをトレースライブラリなしでスタンドアロン使用するときに有効です。


.. _app_trace-application-specific-tracing:

.. _Application Specific Tracing:

アプリケーション固有トレーシング
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

一般に、各方向で転送するデータの種類と、そのデータの解釈（処理）方法を決める必要があります。ターゲットとホスト間でデータを転送するには次の手順が必要です。

1. **構成:** アプリケーショントレーシングは menuconfig の構成を使ってシステム起動時に自動初期化されます。実行時に既定構成を上書きする必要がある場合（例: カスタム UART ピン）、:cpp:func:`esp_apptrace_get_user_params()` コールバックを実装します。

    .. code-block:: c

        #include "esp_app_trace.h"

        esp_apptrace_config_t *esp_apptrace_get_user_params(void)
        {
            esp_apptrace_config_t config = APPTRACE_CONFIG_DEFAULT();

            // Customize configuration if needed
            // For example, to use different UART pins:
            config.dest_cfg.uart.tx_pin_num = GPIO_NUM_17;
            config.dest_cfg.uart.rx_pin_num = GPIO_NUM_16;

            return config;
        }

    .. note::

        本コールバックは任意です。menuconfig 設定を上書きする必要があるときだけ実装してください。多くの用途では menuconfig での構成で十分です。

2. ターゲット側では、ホストへトレースデータを書き込むアルゴリズムを実装します。以下はその例です。

    .. code-block:: c

        #include "esp_app_trace.h"
        ...
        char buf[] = "Hello World!";
        esp_err_t res = esp_apptrace_write(buf, strlen(buf), ESP_APPTRACE_TMO_INFINITE);
        if (res != ESP_OK) {
            ESP_LOGE(TAG, "Failed to write data to host!");
            return res;
        }

    :cpp:func:`esp_apptrace_write()` は memcpy でユーザーデータを内部バッファにコピーします。場合によっては :cpp:func:`esp_apptrace_buffer_get()` と :cpp:func:`esp_apptrace_buffer_put()` の方が最適です。バッファを割り当てて開発者自身が埋められます。以下に示します。

    .. code-block:: c

        #include "esp_app_trace.h"
        ...
        int number = 10;
        char *ptr = (char *)esp_apptrace_buffer_get(32, 100/*tmo in us*/);
        if (ptr == NULL) {
            ESP_LOGE(TAG, "Failed to get buffer!");
            return ESP_FAIL;
        }
        sprintf(ptr, "Here is the number %d", number);
        esp_err_t res = esp_apptrace_buffer_put(ptr, 100/*tmo in us*/);
        if (res != ESP_OK) {
            /* in case of error host tracing tool (e.g., OpenOCD) will report incomplete user buffer */
            ESP_LOGE(TAG, "Failed to put buffer!");
            return res;
        }

    ホストからデータを受信する必要がある場合の例を以下に示します。

    .. code-block:: c

        #include "esp_app_trace.h"
        ...
        char buf[32];
        char down_buf[32];
        size_t sz = sizeof(buf);

        /* config down buffer */
        esp_err_t res = esp_apptrace_down_buffer_config(down_buf, sizeof(down_buf));
        if (res != ESP_OK) {
            ESP_LOGE(TAG, "Failed to config down buffer!");
            return res;
        }
        /* check for incoming data and read them if any */
        res = esp_apptrace_read(buf, &sz, 0/*do not wait*/);
        if (res != ESP_OK) {
            ESP_LOGE(TAG, "Failed to read data from host!");
            return res;
        }
        if (sz > 0) {
            /* we have data, process them */
            ...
        }

    :cpp:func:`esp_apptrace_read()` は memcpy でホストデータをユーザーバッファにコピーします。場合によっては :cpp:func:`esp_apptrace_down_buffer_get()` と :cpp:func:`esp_apptrace_down_buffer_put()` の方が最適です。読み取りバッファのチャンクを占有してその場で処理できます。以下に示します。

    .. code-block:: c

        #include "esp_app_trace.h"
        ...
        char down_buf[32];
        uint32_t *number;
        size_t sz = 32;

        /* config down buffer */
        esp_err_t res = esp_apptrace_down_buffer_config(down_buf, sizeof(down_buf));
        if (res != ESP_OK) {
            ESP_LOGE(TAG, "Failed to config down buffer!");
            return res;
        }
        char *ptr = (char *)esp_apptrace_down_buffer_get(&sz, 100/*tmo in us*/);
        if (ptr == NULL) {
            ESP_LOGE(TAG, "Failed to get buffer!");
            return ESP_FAIL;
        }
        if (sz > 4) {
            number = (uint32_t *)ptr;
            printf("Here is the number %d", *number);
        } else {
            printf("No data");
        }
        res = esp_apptrace_down_buffer_put(ptr, 100/*tmo in us*/);
        if (res != ESP_OK) {
            /* in case of error host tracing tool (e.g., OpenOCD) will report incomplete user buffer */
            ESP_LOGE(TAG, "Failed to put buffer!");
            return res;
        }

3. 次に、:ref:`はじめにガイド <get-started-build>` で説明する手順に従い、プログラムイメージをビルドしてターゲットにダウンロードします。

4. OpenOCD を実行します（:doc:`JTAG デバッグ </api-guides/jtag-debugging/index>` を参照）。

5. OpenOCD の telnet サーバーに接続します。ターミナルで ``telnet <oocd_host> 4444`` を実行できます。OpenOCD と同じマシンで telnet セッションを開く場合、上記コマンドの ``<oocd_host>`` に ``localhost`` を使えます。

6. 専用 OpenOCD コマンドでトレースデータ収集を開始します。トレースデータを転送し、指定ファイルまたはソケットへリダイレクトします。対応コマンドの説明は `OpenOCD Application Level Tracing Commands`_ を参照してください。

7. 最後に受信データを処理します。データ形式はユーザーが定義するため、処理段階は本ドキュメントの範囲外です。データプロセッサの出発点として ``$IDF_PATH/tools/esp_app_trace`` の Python スクリプト ``sysviewtrace_proc.py`` （機能テスト用）と ``logtrace_proc.py`` （詳細は `Logging to Host`_ セクション参照）が有用です。


.. _OpenOCD Application Level Tracing Commands:

OpenOCD アプリケーションレベルトレーシングコマンド
""""""""""""""""""""""""""""""""""""""""""""""""""

*HW UP BUFFER* はユーザーデータブロック間で共有され、割り当てメモリの充填は API 呼び出し元（タスクまたは ISR コンテキスト）に代わって行われます。マルチスレッド環境では、バッファを埋めるタスク／ISR が別の高優先度タスク／ISR にプリエンプトされることがあります。ホストがそのチャンクを読む時点でユーザーデータ準備が完了していない可能性があります。この条件に対処するため、トレーシングモジュールはすべてのユーザーデータチャンクの先頭に、割り当てユーザーバッファサイズ（2 バイト）と実際に書き込まれたデータ長（2 バイト）を含むヘッダーを付加します。ヘッダーの合計長は 4 バイトです。トレースデータを読む OpenOCD コマンドは不完全なユーザーデータチャンクを読むとエラーを報告しますが、いずれにせよユーザーチャンク全体（未充填領域を含む）の内容を出力ファイルに書き込みます。

利用可能な OpenOCD アプリケーショントレーシングコマンドを以下に説明します。

.. note::

    現在、OpenOCD はターゲットへ任意ユーザーデータを送るコマンドを提供していません。


コマンドの使い方:

``esp apptrace [start <options>] | [stop] | [status] | [dump <cores_num> <outfile>]``

サブコマンド:

``start``
    トレーシングを開始します（連続ストリーミング）。
``stop``
    トレーシングを停止します。
``status``
    トレーシング状態を取得します。
``dump``
    すべてのデータをダンプします（ポストモーテムダンプ）。


start コマンドの構文:

  ``start <outfile> [poll_period [trace_size [stop_tmo [wait4halt [skip_size]]]]``

``outfile``
    両 CPU のデータを保存するファイルパス。形式は ``file://path/to/file`` である必要があります。
``poll_period``
    利用可能なトレースデータのポーリング周期（ms）。0 より大きいと非ブロックモードで実行されます。既定は 1 ms。
``trace_size``
    収集するデータの最大サイズ（バイト）。指定量を受信したらトレーシングは停止します。既定は -1（トレースサイズによる停止トリガーは無効）。
``stop_tmo``
    アイドルタイムアウト（秒）。指定時間データがないとトレーシングは停止します。既定は -1（この停止トリガーを無効化）。ターゲットからのトレーシングコマンド間の最長休止より長い値に設定することもできます。
``wait4halt``
    0 なら即座にトレーシングを開始します。それ以外はターゲットが停止（リセット後、ブレークポイントなど）するのを待ち、自動で再開してトレーシングを開始します。既定は 0。
``skip_size``
    開始時にスキップするバイト数。既定は 0。

.. note::

    ``poll_period`` が 0 の場合、トレーシングが停止するまで OpenOCD telnet コマンドラインは利用できません。ボードをリセットするか OpenOCD ウィンドウ（telnet セッションのウィンドウではない）で Ctrl+C を押して手動停止する必要があります。別の方法として ``trace_size`` を設定し、このサイズのデータが収集されるまで待ちます。その時点でトレーシングは自動停止します。

コマンド使用例:

.. highlight:: none

1.  2048 バイトのトレースデータをファイル ``trace.log`` に収集します。ファイルは ``openocd-esp32`` ディレクトリに保存されます。

    ::

        esp apptrace start file://trace.log 1 2048 5 0 0

    トレースデータは非ブロックモードで取得・保存されます。2048 バイトを収集した後、または 5 秒以上データがない場合にこの処理は自動停止します。

    .. note::

        トレースデータは OpenOCD に利用可能になる前にバッファされます。"Data timeout!" メッセージが表示される場合、タイムアウト前にターゲットが OpenOCD へバッファを空にするだけのデータを送っていない可能性が高いです。タイムアウトを増やすか、``esp_apptrace_flush()`` で特定間隔でデータをフラッシュしてください。

2.  非ブロックモードで無期限にトレースデータを取得します。

    ::

        esp apptrace start file://trace.log 1 -1 -1 0 0

    収集サイズの上限もデータタイムアウトも設定されません。OpenOCD telnet プロンプトで ``esp apptrace stop`` を実行するか、OpenOCD ウィンドウで Ctrl+C を押して停止できます。

3.  トレースデータを無期限に取得して保存します。

    ::

        esp apptrace start file://trace.log 0 -1 -1 0 0

    トレーシングが停止するまで OpenOCD telnet コマンドラインプロンプトは利用できません。OpenOCD ウィンドウで Ctrl+C を押して停止します。

4.  ターゲットが停止するのを待ちます。次にターゲットの動作を再開してデータ取得を開始します。2048 バイト収集後に停止します。

    ::

        esp apptrace start file://trace.log 0 2048 -1 1 0

    リセット直後にトレーシングを構成するには、OpenOCD の ``reset halt`` コマンドを使います。


.. _app_trace-logging-to-host:

.. _Logging to Host:

ホストへのロギング
^^^^^^^^^^^^^^^^^^

ESP-IDF は有用な機能を実装しています。アプリケーションレベルトレーシングライブラリ経由のホストへのロギングです。セミホスティングの一種で、すべての `ESP_LOGx` 呼び出しが UART の代わりにホストへ出力する文字列を送ります。「ホストへ出力」は UART ロギング時の一部の処理を省略できるため有用です。作業の大半はホスト側で行われます。

既定では ESP-IDF のロギングライブラリは vprintf 風関数で専用 UART に書式付き出力を書きます。一般に次の手順が含まれます。

1. 書式文字列を解析して各引数の型を取得します。
2. 型に応じて各引数を文字列表現に変換します。
3. 書式文字列と変換済み引数を UART に送ります。

vprintf 風関数の実装はある程度最適化できますが、上記の手順はいずれも必要で各ステップに時間がかかります（特に項目 3）。問題特定のためログを追加するとプログラムの振る舞いが変わり、問題を再現できなくなることがよくあります。最悪の場合、プログラムが正常に動作せずエラーやハングで終わります。

この問題を克服する方法として、UART ビットレートを上げる（または別の高速インターフェースを使う）、文字列フォーマット処理をホストへ移す、があります。

アプリケーションレベルトレーシング機能で ``esp_apptrace_vprintf`` 関数を使いログ情報をホストへ転送できます。本関数は書式文字列と引数の完全な解析は行いません。渡された引数の数を計算し、書式文字列アドレスとともにホストへ送るだけです。ホストでは専用 Python スクリプトでログデータを処理して出力します。


制限事項
""""""""

JTAG 経由ロギングの現在の実装にはいくつかの制限があります。

1. ``ESP_EARLY_LOGx`` マクロからのトレーシングはサポートしません。
2. サイズが 4 バイトを超える printf 引数（``double`` や ``uint64_t`` など）はサポートしません。
3. 書式文字列と引数として .rodata セクションの文字列のみサポートします。
4. printf 引数の最大数は 256 です。


使い方
""""""

トレースモジュール経由のロギングを使うには次を行います。

1. ``CONFIG_ESP_TRACE_TRANSPORT`` を ``ESP-IDF apptrace`` に設定してアプリケーショントレーシングを有効にします。関連するアプリケーションレベルトレーシングオプションが利用可能になります。
2. ターゲット側で vprintf 風の :cpp:func:`esp_apptrace_vprintf` をインストールします。ログデータをホストへ送ります。例: ``esp_log_set_vprintf(esp_apptrace_vprintf);``。再び UART にログを送るには ``esp_log_set_vprintf(vprintf);`` を使います。
3. `Application Specific Tracing`_ の項目 4〜6（OpenOCD セットアップとトレース収集）に従います。
4. 収集したログレコードを出力するには、ターミナルで ``$IDF_PATH/tools/esp_app_trace/logtrace_proc.py /path/to/trace/file /path/to/program/elf/file`` を実行します。


ログトレースプロセッサのコマンドオプション
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

コマンドの使い方:

``logtrace_proc.py [-h] [--no-errors] <trace_file> <elf_file>``

位置引数:

``trace_file``
    ログトレースファイルのパス。
``elf_file``
    プログラム ELF ファイルのパス。

オプション引数:

``-h``, ``--help``
    ヘルプメッセージを表示して終了します。
``--no-errors``, ``-n``
    エラーを出力しません。


アプリケーション例
------------------

- :example:`system/tracing/app_trace_basic` は、Application Level Tracing Library を使って JTAG 経由でホストへメッセージをログし、UART ログより高速な代替を提供する方法を示します。
- :example:`system/tracing/app_trace_to_plot` は、JTAG 経由でホストへダミーセンサーデータを送信してプロットする方法を示します。

API リファレンス
----------------

トランスポート API は `Application Level Tracing API リファレンス（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/app_trace.html>`_ を参照してください。高レベル ``esp_trace`` API は `ESP Trace API リファレンス（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_trace.html>`_ を参照してください。
