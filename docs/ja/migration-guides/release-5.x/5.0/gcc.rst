GCC
*****

:link_to_translation:`en:[English]`


GCC のバージョン
==================

以前の GCC のバージョンは GCC 8.4.0 でした。すべてのターゲットで、GCC 11.2.0 にアップグレードされました。GCC 8.4.0 から 11.2.0 にコードを移植する必要がある場合は、以下に示す一連の GCC 公式移植ガイドを参照してください。

* `GCC 9 への移植 <https://gcc.gnu.org/gcc-9/porting_to.html>`_
* `GCC 10 への移植 <https://gcc.gnu.org/gcc-10/porting_to.html>`_
* `GCC 11 への移植 <https://gcc.gnu.org/gcc-11/porting_to.html>`_


警告
======

GCC 11.2.0 へのアップグレードにより、新しい警告が追加されたり、既存の警告が強化されたりしました。GCC のすべての警告の詳細は、`GCC の警告オプション <https://gcc.gnu.org/onlinedocs/gcc-11.2.0/gcc/Warning-Options.html>`_ にあります。コードを十分に確認し、可能であれば警告を修正してください。ただし、警告の種類とコードの複雑さによっては、誤検知でありながら、対処に手間のかかる修正が必要になるものもあります。その場合は、複数の方法で警告を抑制できます。この節では、遭遇しやすい一般的な警告と、それらを抑制する方法を説明します。

.. warning::

    警告を抑制する前に、その警告が本当に誤検知であることを確認してください。


``-Wstringop-overflow``、``-Wstringop-overread``、``-Wstringop-truncation``、および ``-Warray-bounds``
--------------------------------------------------------------------------------------------------------

メモリや文字列のコピー関数や比較関数を使う場合、コンパイラがメモリや文字列のサイズを正しく判断できないと、``-Wstringop`` のいずれかの警告が発生します。以下の例は、これらの警告を引き起こすコードと、警告を抑制する方法を示します。

.. code-block:: c

    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wstringop-overflow"
    #pragma GCC diagnostic ignored "-Warray-bounds"
        memset(RTC_SLOW_MEM, 0, CONFIG_ULP_COPROC_RESERVE_MEM); // <<-- This line leads to warnings
    #pragma GCC diagnostic pop


.. code-block:: c

    #pragma GCC diagnostic push
    #if     __GNUC__ >= 11
    #pragma GCC diagnostic ignored "-Wstringop-overread" // <<-- This key had been introduced since GCC 11
    #endif
    #pragma GCC diagnostic ignored "-Warray-bounds"
                memcpy(backup_write_data, (void *)EFUSE_PGM_DATA0_REG, sizeof(backup_write_data)); // <<-- This line leads to warnings
    #pragma GCC diagnostic pop


``-Waddress-of-packed-member``
--------------------------------

GCC は、パックされた ``struct`` の非整列なメンバーにアクセスすると、非整列メモリアクセスによるペナルティがあるため、この警告を出します。ただし、すべての ESP チップ （Xtensa と RISC-V の両方のアーキテクチャ） は、非整列メモリアクセスを許可し、追加のペナルティは生じません。そのため、ほとんどの場合、この警告は無視できます。

.. code-block:: none

    components/bt/host/bluedroid/btc/profile/std/gatt/btc_gatt_util.c: In function 'btc_to_bta_gatt_id':
    components/bt/host/bluedroid/btc/profile/std/gatt/btc_gatt_util.c:105:21: warning: taking address of packed member of 'struct <anonymous>' may result in an unaligned pointer value [-Waddress-of-packed-member]
      105 |     btc_to_bta_uuid(&p_dest->uuid, &p_src->uuid);
          |                     ^~~~~~~~~~~~~


この警告が複数のソースファイルにわたる複数の箇所で発生する場合は、次に示すように、CMake のレベルで警告を抑制できます。

.. code-block:: cmake

    set_source_files_properties(
        "host/bluedroid/bta/gatt/bta_gattc_act.c"
        "host/bluedroid/bta/gatt/bta_gattc_cache.c"
        "host/bluedroid/btc/profile/std/gatt/btc_gatt_util.c"
        "host/bluedroid/btc/profile/std/gatt/btc_gatts.c"
        PROPERTIES COMPILE_FLAGS -Wno-address-of-packed-member)

ただし、箇所が 1 つか 2 つだけの場合は、次に示すように、ソースコードの中で直接警告を抑制できます。

.. code-block:: c

    #pragma GCC diagnostic push
    #if     __GNUC__ >= 9
    #pragma GCC diagnostic ignored "-Waddress-of-packed-member" <<-- This key had been introduced since GCC 9
    #endif
        uint32_t* reg_ptr = (uint32_t*)src;
    #pragma GCC diagnostic pop


64 ビット整数向けの ``llabs()``
---------------------------------

stdlib.h の関数 ``abs()`` は、``int`` 型の引数を取ります。64 ビットであるべき型には、``llabs()`` を使ってください。特に ``time_t`` では重要です。


Espressif ツールチェーンの変更
================================

Xtensa コンパイラの ``int32_t`` と ``uint32_t``
-------------------------------------------------

Xtensa コンパイラでは、``int32_t`` と ``uint32_t`` の型が、以前の ``int`` と ``unsigned int`` から、それぞれ ``long`` と ``unsigned long`` に変更されました。この変更により、上流の GCC と一致するようになりました。上流の GCC は、Xtensa、RISC-V、およびその他のアーキテクチャで、``int32_t`` と ``uint32_t`` に ``long`` 整数を使います。


.. list-table::
   :widths: 20 45 35
   :header-rows: 1

   * -
     - 2021r2 以前、GCC 8
     - 2022r1、GCC 11
   * - Xtensa
     - (unsigned) int
     - (unsigned) long
   * - riscv32
     - (unsigned) long
     - (unsigned) long


この変更が主に影響するのは、``<inttypes.h>`` が提供する型を使って文字列を書式化するコードです。これらの固定幅の型 （たとえば ``uint32_t``） を使う場合は、``%i`` や ``%x`` などのプレースホルダーを、それぞれ ``PRIi32`` と ``PRIx32`` に置き換える必要があります。``<inttypes.h>`` で定義されて *いない* 型 （たとえば ``int``） には、この特別な書式は *不要* です。

それ以外の場合、列挙型は ``int`` 型であることに注意してください。

一般に、``int32_t`` と ``int``、および ``uint32_t`` と ``unsigned int`` は、異なる型です。

アプリケーションの書式文字列に前述の更新を行わないと、コンパイル時に次のエラーが報告されます。

.. code-block:: none

    /Users/name/esp/esp-rainmaker/components/esp-insights/components/esp_diagnostics/include/esp_diagnostics.h:238:29: error: format '%u' expects argument of type 'unsigned int', but argument 3 has type 'uint32_t' {aka 'long unsigned int'} [-Werror=format=]
    238 |     esp_diag_log_event(tag, "EV (%u) %s: " format, esp_log_timestamp(), tag, ##__VA_ARGS__); \
        |                             ^~~~~~~~~~~~~~         ~~~~~~~~~~~~~~~~~~~
        |                                                    |
        |                                                    uint32_t {aka long unsigned int}
                                                  uint32_t {aka long unsigned int}

ビルドオプション ``CONFIG_COMPILER_DISABLE_GCC8_WARNINGS`` の削除
-------------------------------------------------------------------

``CONFIG_COMPILER_DISABLE_GCC8_WARNINGS`` オプションは、制約の厳しかった GCC 5 ツールチェーンの時代のレガシーコードをビルドできるようにするために導入されました。しかし、警告を修正できるだけの十分な時間が経過したため、このオプションは削除されました。

現在の GCC 11 では、コードを見直し、可能であればコンパイラの警告を修正してください。
