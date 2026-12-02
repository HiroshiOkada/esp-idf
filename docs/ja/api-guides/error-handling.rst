.. highlight:: c

エラー処理
==========

:link_to_translation:`en:[English]`

概要
----

実行時エラーの識別と処理は、堅牢なアプリケーションを開発するうえで重要です。実行時エラーには、次のような種類があります。

- 回復可能なエラー:

  - 関数が戻り値（エラーコード）で示すエラー
  - ``throw`` キーワードで送出する C++ 例外

- 回復不可能（致命的）なエラー:

  - 失敗したアサーション（``assert`` マクロおよび英語版の `同様の手段 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/contribute/style-guide.html#assertions>`_）と ``abort()`` 呼び出し
  - CPU 例外: 保護されたメモリ領域へのアクセス、不正命令など
  - システムレベルのチェック: ウォッチドッグタイムアウト、キャッシュアクセスエラー、スタックオーバーフロー、スタックスマッシング、ヒープ破損など

本ガイドでは、主に ESP-IDF における **回復可能なエラー** の処理機構を紹介し、一般的なエラー処理パターンを示します。一部の節では **回復不可能なエラー** 向けのマクロにも触れ、エラー重大度のレベルが異なるシナリオでの利用を説明します。

回復不可能なエラーの診断手順については、:doc:`致命的なエラー <fatal-errors>` を参照してください。


エラーコード
------------

ESP-IDF 固有の関数の大半は、エラーコードを返すために :cpp:type:`esp_err_t` 型を使います。:cpp:type:`esp_err_t` は符号付き整数型です。成功（エラーなし）はゼロと定義された ``ESP_OK`` で示されます。

各種 ESP-IDF ヘッダーファイルは、プリプロセッサの define で考えられるエラーコードを定義します。通常、これらの define は ``ESP_ERR_`` 接頭辞で始まります。一般的な失敗（メモリ不足、タイムアウト、無効な引数など）向けの共通エラーコードは ``esp_err.h`` で定義されています。ESP-IDF の各コンポーネントは、特定の状況向けに追加のエラーコードを定義することがあります。

エラーコードの一覧は、英語版の `エラーコードリファレンス <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/error-codes.html>`_ を参照してください。


エラーコードをエラーメッセージに変換する
------------------------------------------

ESP-IDF コンポーネントで定義された各エラーコードについて、:cpp:type:`esp_err_t` 値は :cpp:func:`esp_err_to_name` または :cpp:func:`esp_err_to_name_r` でエラーコード名に変換できます。たとえば ``0x101`` を :cpp:func:`esp_err_to_name` に渡すと、``ESP_ERR_NO_MEM`` 文字列が返されます。このような文字列をログ出力に使うと、どのエラーが発生したか把握しやすくなります。

さらに、一致する ``ESP_ERR_`` 値が見つからない場合、:cpp:func:`esp_err_to_name_r` はエラーコードを `標準 POSIX エラーコード <https://pubs.opengroup.org/onlinepubs/9699919799/basedefs/errno.h.html>`_ として解釈しようとします。これは ``strerror_r`` 関数で行われます。POSIX エラーコード（``ENOENT``、``ENOMEM`` など）は ``errno.h`` で定義され、通常は ``errno`` 変数から得られます。ESP-IDF ではこの変数はスレッドローカルであり、複数の FreeRTOS タスクがそれぞれ独自の ``errno`` コピーを持ちます。``errno`` を設定する関数は、実行中のタスクの値だけを変更します。

この機能は既定で有効ですが、アプリケーションのバイナリサイズ削減のため無効にできます。``CONFIG_ESP_ERR_TO_NAME_LOOKUP`` を参照してください。無効にしても :cpp:func:`esp_err_to_name` と :cpp:func:`esp_err_to_name_r` は定義され、呼び出せます。この場合、:cpp:func:`esp_err_to_name` は ``UNKNOWN ERROR`` を返し、:cpp:func:`esp_err_to_name_r` は ``Unknown error 0xXXXX(YYYYY)`` を返します。``0xXXXX`` と ``YYYYY`` はそれぞれエラーコードの 16 進表現と 10 進表現です。

.. _esp-error-check-macro:

回復不可能なエラー向けマクロ
----------------------------

``esp_err.h`` で定義される :c:macro:`ESP_ERROR_CHECK` マクロは、ESP-IDF アプリケーションで回復不可能なエラーを扱うために使われます。標準の ``assert`` マクロと同様に動作しますが、:cpp:type:`esp_err_t` 値が :c:macro:`ESP_OK` と等しいかを確認します。:c:macro:`ESP_OK` でない場合、:c:macro:`ESP_ERROR_CHECK` は詳細なエラーメッセージを出力し ``abort()`` を呼び出してアプリケーションを終了します。

:c:macro:`ESP_ERROR_CHECK` の動作は、アサーション関連の設定オプションで制御できます。

- ``CONFIG_COMPILER_OPTIMIZATION_ASSERTIONS_ENABLE`` が設定されている場合（既定）、マクロはエラーメッセージを出力してプログラムを終了します。
- ``CONFIG_COMPILER_OPTIMIZATION_ASSERTIONS_SILENT`` が有効な場合、エラーメッセージを出さずにプログラムを終了します。
- ``CONFIG_COMPILER_OPTIMIZATION_ASSERTIONS_DISABLE`` （``NDEBUG`` が定義される）の場合、マクロはエラーメッセージを出力するだけでプログラムは終了しません。

エラーを致命的とみなし、アプリケーションを安全に続行できない状況では :c:macro:`ESP_ERROR_CHECK` を使います。エラーから回復できる場合は、次の節で説明するマクロを使います。

``ESP_ERROR_CHECK_WITHOUT_ABORT``
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

``esp_err.h`` で定義される :c:macro:`ESP_ERROR_CHECK_WITHOUT_ABORT` マクロは、**回復可能なエラー向けマクロ** と密接に関連しています。:c:macro:`ESP_ERROR_CHECK` と同様に動作しますが、``abort()`` でプログラムを終了する代わりに、同じ形式でエラーメッセージを出力し、値が :c:macro:`ESP_OK` でなければエラーコードを返します。アプリケーションは実行を続けられるため、エラーを報告したいが致命的ではない場合に適しています。

:c:macro:`ESP_ERROR_CHECK_WITHOUT_ABORT` の動作は、:c:macro:`ESP_ERROR_CHECK` と同じアサーション関連の設定オプションで制御されます。``CONFIG_COMPILER_OPTIMIZATION_ASSERTIONS_DISABLE`` または ``CONFIG_COMPILER_OPTIMIZATION_ASSERTIONS_SILENT`` のいずれかが有効な場合、マクロはエラーメッセージを出力しません。それ以外の場合はエラーメッセージを出力します。

診断目的でエラーを出力したいがアプリケーションを停止したくない場合は :c:macro:`ESP_ERROR_CHECK_WITHOUT_ABORT` を使います。

エラーメッセージは通常、次のようになります。

.. code-block:: none

    ESP_ERROR_CHECK failed: esp_err_t 0x107 (ESP_ERR_TIMEOUT) at 0x400d1fdf

    file: "/Users/user/esp/example/main/main.c" line 20
    func: app_main
    expression: sdmmc_card_init(host, &card)

    Backtrace: 0x40086e7c:0x3ffb4ff0 0x40087328:0x3ffb5010 0x400d1fdf:0x3ffb5030 0x400d0816:0x3ffb5050

.. note::

    英語版の `ESP-IDF モニター <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/tools/idf-monitor.html>`__ を使う場合、バックトレース内のアドレスはファイル名と行番号に変換されます。

- 1 行目は、エラーコードを 16 進値として、およびソースコードで使われる識別子として示します。後者は ``CONFIG_ESP_ERR_TO_NAME_LOOKUP`` オプションの設定に依存します。エラーが発生したプログラム内のアドレスも出力されます。

- 続く行は、:c:macro:`ESP_ERROR_CHECK` マクロが呼ばれたプログラム内の位置と、マクロの引数として渡された式を示します。

- 最後にバックトレースが出力されます。これは、すべての致命的エラーに共通するパニックハンドラーの出力の一部です。バックトレースの詳細は :doc:`致命的なエラー <fatal-errors>` を参照してください。


回復可能なエラー向けマクロ
--------------------------

回復可能なエラー向けに、ESP-IDF は ``esp_check.h`` で定義されたマクロ群を提供します。**ESP_RETURN_ON_...**、**ESP_GOTO_ON_...**、**ESP_RETURN_VOID_ON_...**、**ESP_RETURN_ON_ERROR_CLEANUP** マクロにより、簡潔で一貫したエラー処理が可能になり、可読性と保守性が向上します。``ESP_ERROR_CHECK`` と異なり、これらのマクロはプログラムを終了せず、エラーメッセージを出力して適宜 return またはジャンプします。割り込みサービスルーチン（ISR）で使う場合は、対応する ``_ISR`` 版（:c:macro:`ESP_RETURN_ON_ERROR_ISR` など）があり、割り込みコンテキストで安全に動作します。

マクロは次のとおり定義されます。

- **ESP_RETURN_ON_...**: エラーまたは失敗条件を検出したら関数から return します。

    - :c:macro:`ESP_RETURN_ON_ERROR` — エラーコードを確認し、:c:macro:`ESP_OK` でなければメッセージを出力してエラーコードを返します。
    - :c:macro:`ESP_RETURN_ON_FALSE` — 条件を確認し、false ならメッセージを出力して指定された ``err_code`` を返します。
    - :c:macro:`ESP_RETURN_ON_ERROR_ISR` — ISR コンテキスト向け。
    - :c:macro:`ESP_RETURN_ON_FALSE_ISR` — ISR コンテキスト向け。

- **ESP_GOTO_ON_...**: エラーまたは失敗条件を検出したらラベルへジャンプします。

    - :c:macro:`ESP_GOTO_ON_ERROR` — エラーコードを確認し、:c:macro:`ESP_OK` でなければメッセージを出力し、``ret`` をそのコードに設定して ``goto_tag`` へジャンプします。
    - :c:macro:`ESP_GOTO_ON_FALSE` — 条件を確認し、false ならメッセージを出力し、``ret`` を ``err_code`` に設定して ``goto_tag`` へジャンプします。
    - :c:macro:`ESP_GOTO_ON_ERROR_ISR` — ISR コンテキスト向け。
    - :c:macro:`ESP_GOTO_ON_FALSE_ISR` — ISR コンテキスト向け。

- **ESP_RETURN_VOID_...**: エラーまたは失敗条件を検出したら ``void`` 関数から return します。

    - :c:macro:`ESP_RETURN_VOID_ON_ERROR` — エラーコードを確認し、:c:macro:`ESP_OK` でなければメッセージを出力して return します。
    - :c:macro:`ESP_RETURN_VOID_ON_FALSE` — 条件を確認し、false ならメッセージを出力して return します。
    - :c:macro:`ESP_RETURN_VOID_ON_ERROR_ISR` — ISR コンテキスト向け。
    - :c:macro:`ESP_RETURN_VOID_ON_FALSE_ISR` — ISR コンテキスト向け。

- **ESP_RETURN_ON_ERROR_CLEANUP**: エラー検出時にクリーンアップコードを実行したあと関数から return します。return する前にリソースを解放する必要がある場合に有用です。:cpp:type:`esp_err_t` を返す式を評価し、結果が :c:macro:`ESP_OK` でなければ、可変引数で指定したクリーンアップコード（リソース解放やログ出力など）を実行してから、現在の関数からエラーコードを返します。

チェック失敗時にこれらのマクロが出力する内容は、``CONFIG_COMPILER_OPTIMIZATION_CHECK_LEVEL`` で設定されます。「Address only」と「Silent」は、アプリケーションバイナリからエラーメッセージを除外します。「Address only」では、失敗したチェックでもチェックのアドレスを出力し、``idf.py monitor`` または ``addr2line`` でファイルと行に解決できます。失敗した ``*_ON_ERROR`` チェックではエラーコードも出力されます。既存のオプション ``CONFIG_COMPILER_OPTIMIZATION_CHECKS_SILENT`` は、ほかの Kconfig オプションが別のレベルを選んでも「Silent」を強制します。

.. _check_macros_examples:

エラー処理の例
--------------

いくつかの例

.. code-block:: c

    static const char* TAG = "Test";

    esp_err_t test_func(void)
    {
        esp_err_t ret = ESP_OK;

        ESP_ERROR_CHECK(x);                                         // err message printed if `x` is not `ESP_OK`, and then `abort()`.
        ESP_ERROR_CHECK_WITHOUT_ABORT(x);                           // err message printed if `x` is not `ESP_OK`, without `abort()`.
        ESP_RETURN_ON_ERROR(x, TAG, "fail reason 1");               // err message printed if `x` is not `ESP_OK`, and then function returns with code `x`.
        ESP_GOTO_ON_ERROR(x, err, TAG, "fail reason 2");            // err message printed if `x` is not `ESP_OK`, `ret` is set to `x`, and then jumps to `err`.
        ESP_RETURN_ON_FALSE(a, err_code, TAG, "fail reason 3");     // err message printed if `a` is not `true`, and then function returns with code `err_code`.
        ESP_GOTO_ON_FALSE(a, err_code, err, TAG, "fail reason 4");  // err message printed if `a` is not `true`, `ret` is set to `err_code`, and then jumps to `err`.

        ESP_RETURN_ON_ERROR_CLEANUP(init_resource(), free_mem(), deinit_resource()); // if failure, clean up resources by calling `free_mem()` and `deinit_resource()`, then return the error code.

        ESP_RETURN_ON_ERROR_CLEANUP(                                // if more complex cleanup is needed, use a `do {...} while(0)` block, (required for ESP_LOG usage).
            sensor_calibrate(),
            do {
                if (err_rc_ == ESP_ERR_TIMEOUT) {
                    ESP_LOGE(TAG, "Sensor calibration timeout");
                }
                sensor_deinit();
                ESP_LOGE(TAG, "Sensor cleanup completed");
            } while (0)
        );

    err:
        // clean up
        return ret;
    }

エラー処理パターン
------------------

1. 回復を試みる。状況に応じて、次の方法を試せます。

    - 時間をおいて呼び出しを再試行する
    - ドライバーの終了処理を試み、再度初期化する
    - アウトオブバンドの仕組みでエラー状態を修正する（応答しない外部ペリフェラルのリセットなど）

    例:

    .. code-block:: c

        esp_err_t err;
        do {
            err = sdio_slave_send_queue(addr, len, arg, timeout);
            // keep retrying while the sending queue is full
        } while (err == ESP_ERR_TIMEOUT);
        if (err != ESP_OK) {
            // handle other errors
        }

2. 呼び出し元へエラーを伝播する。ミドルウェアコンポーネントでは、同じエラーコードで関数を終了し、リソース割り当てをロールバックする必要がある場合があります。

    例:

    .. code-block:: c

        sdmmc_card_t* card = calloc(1, sizeof(sdmmc_card_t));
        if (card == NULL) {
            return ESP_ERR_NO_MEM;
        }
        esp_err_t err = sdmmc_card_init(host, &card);
        if (err != ESP_OK) {
            // Clean up
            free(card);
            // Propagate the error to the upper layer (e.g., to notify the user).
            // Alternatively, application can define and return custom error code.
            return err;
        }

3. 回復不可能なエラーに変換する。たとえば ``ESP_ERROR_CHECK`` を使います。詳細は `回復不可能なエラー向けマクロ`_ を参照してください。

    エラー時にアプリケーションを終了することは、ミドルウェアコンポーネントでは通常望ましくありませんが、アプリケーションレベルでは許容されることがあります。

    多くの ESP-IDF の例は、各種 API のエラー処理に ``ESP_ERROR_CHECK`` を使っています。これはアプリケーションのベストプラクティスではなく、例のコードを簡潔にするためです。

    例:

    .. code-block:: c

        ESP_ERROR_CHECK(spi_bus_initialize(host, bus_config, dma_chan));


C++ 例外
--------

:ref:`cplusplus_exceptions` を参照してください。

API リファレンス
----------------

英語版の `API リファレンス <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_err.html#esp-check-api-ref>`_ を参照してください。
