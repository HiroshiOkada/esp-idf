SM3 ハッシュアクセラレータ
==========================

:link_to_translation:`en:[English]`

SM3（GM/T 0004-2012）は、中国の商用暗号（SM）標準の暗号学的ハッシュ関数です。メッセージを 64 バイトのブロックで読み、SHA-256 に相当する 256 ビットのダイジェストを作ります。{IDF_TARGET_NAME} では、SHA アクセラレータが SM3 をハードウェアで計算します。

``esp_sm3`` API は、SM3 ハードウェアへの唯一のインターフェースです。SM3 は Mbed TLS や PSA Crypto の API からは使えません。

.. only:: esp32s31

    eFuse（``DIS_SM_CRYPT``）は、すべての SM 暗号機能を恒久的に無効にできます。この eFuse がセットされたチップでは、:cpp:func:`esp_sm3_create` と :cpp:func:`esp_sm3` は :c:macro:`ESP_ERR_NOT_SUPPORTED` を返します。戻り値は必ず確認してください。

ワンショットのダイジェスト
--------------------------

メッセージ全体が 1 つのバッファにあるときは :cpp:func:`esp_sm3` を使います。

.. code-block:: c

    #include "esp_sm3.h"

    uint8_t digest[ESP_SM3_DIGEST_LEN];

    esp_err_t err = esp_sm3(message, message_len, digest, sizeof(digest));
    if (err != ESP_OK) {
        // No digest was written. Handle the error.
    }

ストリーミングのダイジェスト
----------------------------

メッセージが部分的に届くときは、コンテキスト関数を使います。

.. code-block:: c

    #include "esp_sm3.h"

    uint8_t digest[ESP_SM3_DIGEST_LEN];
    esp_sm3_ctx_handle_t ctx = NULL;

    esp_err_t err = esp_sm3_create(&ctx);
    if (err != ESP_OK) {
        return err;
    }

    err = esp_sm3_update(ctx, part1, part1_len);
    if (err == ESP_OK) {
        err = esp_sm3_update(ctx, part2, part2_len);
    }
    if (err == ESP_OK) {
        err = esp_sm3_finish(ctx, digest, sizeof(digest));
    }

    esp_sm3_delete(ctx);

:cpp:func:`esp_sm3_create` はコンテキストを割り当て、ハンドルを ``ctx`` に書きます。関数が :c:macro:`ESP_ERR_NO_MEM` または :c:macro:`ESP_ERR_NOT_SUPPORTED` を返すとき、``ctx`` には NULL を書きます。コンテキストは不透明です。アプリケーションはそれを読んだり書いたりしてはいけません。

:cpp:func:`esp_sm3_delete` はメッセージのバイトとダイジェストの状態を消去し、それからコンテキストを解放します。呼び出しのあと、ハンドルは無効です。この関数を呼ばないと、コンテキストは割り当てられたままです。

:cpp:func:`esp_sm3_finish` のあとに :cpp:func:`esp_sm3_delete` を呼んでください。操作を中止するときも呼んでください。

並行性
------

:cpp:func:`esp_sm3_update` と :cpp:func:`esp_sm3_finish` は SHA ペリフェラルを取得します。ハードウェアがメッセージブロックを処理しているあいだだけ保持し、戻る前に解放します。:cpp:func:`esp_sm3_create` と :cpp:func:`esp_sm3_delete` はペリフェラルに触れません。

:cpp:func:`esp_sm3_update` は、新しいバイトが少なくとも 1 つの 64 バイトブロックを完成させるときだけペリフェラルを取得します。それより少ないバイトの呼び出しは、コンテキストへコピーして戻ります。:cpp:func:`esp_sm3_finish` は、パディングが最後のブロックを完成させるため、常にペリフェラルを取得します。

したがって操作は、ペリフェラルのほかの利用者にコストをかけずに、長いあいだ開いたままでいられます。異なるコンテキストの操作は、異なるタスクから並行して実行できます。

1 つのコンテキストを、2 つのタスクから同時に使わないでください。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/sm3.html>`_
