GCC
*****

:link_to_translation:`en:[English]`


GCC のバージョン
==================

以前の GCC のバージョンは GCC 12.2.0 でした。すべてのターゲットで、GCC 13.2.0 にアップグレードされました。GCC 12.2.0 から 13.2.0 にコードを移植する必要がある場合は、以下に示す一連の GCC 公式移植ガイドを参照してください。

* `GCC 13 への移植 <https://gcc.gnu.org/gcc-13/porting_to.html>`_


よくある移植の問題と修正方法
================================

``stdio.h`` は ``sys/types.h`` をインクルードしなくなりました
---------------------------------------------------------------

問題
^^^^^^

以前のツールチェーンでは動作していたコードで、コンパイルエラーが発生することがあります。例えば、次のとおりです。

.. code-block:: c

    #include <stdio.h>
    clock_t var; // error: expected specifier-qualifier-list before 'clock_t'

解決方法
^^^^^^^^^^

この問題を解決するには、正しいヘッダーをインクルードする必要があります。コードは次のように書き換えてください。

.. code-block:: c

    #include <time.h>
    clock_t var;
