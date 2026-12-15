GCC
*****

:link_to_translation:`en:[English]`

よくある移植の問題と修正方法
==============================

``sys/dirent.h`` は関数プロトタイプを含まなくなりました
---------------------------------------------------------

問題
^^^^^^

以前のツールチェーンでは動作していたコードで、コンパイルエラーが発生することがあります。例えば、次のとおりです。

.. code-block:: c

    #include <sys/dirent.h>
    /* .... */
    DIR* dir = opendir("test_dir");
    /* .... */
    /**
     * Compile error:
     * test.c: In function 'test_opendir':
     * test.c:100:16: error: implicit declaration of function 'opendir' [-Werror=implicit-function-declaration]
     *   100 |     DIR* dir = opendir(path);
     *       |                ^~~~~~~
     */

解決方法
^^^^^^^^^^

この問題を解決するには、正しいヘッダーをインクルードする必要があります。コードは次のように書き換えてください。

.. code-block:: c

    #include <dirent.h>
    /* .... */
    DIR* dir = opendir("test_dir");
