GCC
*****

:link_to_translation:`en:[English]`


GCC のバージョン
==================

以前の GCC のバージョンは GCC 11.2.0 でした。すべてのターゲットで、GCC 12.2.0 にアップグレードされました。GCC 11.2.0 から 12.2.0 にコードを移植する必要がある場合は、以下に示す一連の GCC 公式移植ガイドを参照してください。

* `GCC 12 への移植 <https://gcc.gnu.org/gcc-12/porting_to.html>`_


警告
======

GCC 12.2.0 へのアップグレードにより、新しい警告が追加されたり、既存の警告が強化されたりしました。GCC のすべての警告の詳細は、`GCC の警告オプション <https://gcc.gnu.org/onlinedocs/gcc-12.2.0/gcc/Warning-Options.html>`_ にあります。コードを十分に確認し、可能であれば警告を修正してください。ただし、警告の種類とコードの複雑さによっては、誤検知でありながら、対処に手間のかかる修正が必要になるものもあります。その場合は、複数の方法で警告を抑制できます。この節では、遭遇しやすい一般的な警告と、その修正方法を説明します。


``-Wuse-after-free``
----------------------

通常、この警告はリリースレベルのコードでは誤検知になりません。ただし、テストケースでは現れることがあります。ESP-IDF の ``test_realloc.c`` で、どのように修正したかの例を次に示します。

.. code-block:: c

    void *x = malloc(64);
    void *y = realloc(x, 48);
    TEST_ASSERT_EQUAL_PTR(x, y);

警告 ``-Wuse-after-free`` を避けるため、ポインタを int に変換できます。

.. code-block:: c

    int x = (int) malloc(64);
    int y = (int) realloc((void *) x, 48);
    TEST_ASSERT_EQUAL_UINT32((uint32_t) x, (uint32_t) y);

``-Waddress``
---------------

GCC 12.2.0 では、警告オプション ``-Waddress`` が強化され、if 文の中で配列へのポインタを検査するコードをより積極的に検出するようになりました。

次のコードは、この警告を出します。

.. code-block:: c

    char array[8];
    ...
    if (array)
        memset(array, 0xff, sizeof(array));


不要な検査を取り除くと、警告は解消されます。

.. code-block:: c

    char array[8];
    ...
    memset(array, 0xff, sizeof(array));


ESP-IDF の外部での RISC-V ビルド
==================================

RISC-V 拡張の ``zicsr`` と ``zifencei`` は、``I`` 拡張から分離されました。GCC 12 はこの変更を反映しています。そのため、ESP-IDF フレームワークの外部で RISC-V の ESP32 チップ向けにビルドするときは、ビルドシステムで -march オプションを指定する際に、接尾辞 ``_zicsr_zifencei`` を含める必要があります。

例:

.. code-block:: bash

  riscv32-esp-elf-gcc main.c -march=rv32imac

現在は、次に置き換えられています。

.. code-block:: bash

  riscv32-esp-elf-gcc main.c -march=rv32imac_zicsr_zifencei
