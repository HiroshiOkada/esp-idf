コアダンプイメージの構造
--------------------------

:link_to_translation:`en:[English]`

コアダンプファイルは ELF 形式で生成され、クラッシュ発生時点の CPU レジスタやメモリ内容を含むソフトウェア状態に関する包括的な情報を提供します。

メモリ状態には、プログラムのアドレス空間にマップされたすべてのタスクのスナップショットが埋め込まれます。CPU 状態には、コアダンプ生成時のレジスタ値が含まれます。コアダンプファイルは、この情報を登録するために ELF 構造のサブセットを使います。

ロード可能な ELF セグメントはプロセスのメモリ状態の保存に使われ、ELF ノート （``ELF.PT_NOTE``） はプロセスのメタデータ （PID、レジスタ、シグナルなど） の保存に使われます。特に CPU の状態は、特別な名前とタイプ （``CORE``、``NT_PRSTATUS type``） を持つノートに保存されます。

コアダンプレイアウトの概要は次のとおりです。

.. figure:: ../../_static/core_dump_format_elf.png
    :align: center
    :alt: Core Dump ELF Image Format
    :figclass: align-center

    Core Dump ELF Image Format

.. note::

    上の図に示すイメージファイルの形式は現在のバージョンの形式を表しており、将来のリリースで変更される可能性があります。


実装の概要
----------

次の図は、コアダンプの実装に関するいくつかの基本事項を示します。

.. figure:: ../../_static/core_dump_impl.png
    :align: center
    :alt: Core Dump Implementation Overview
    :figclass: align-center

    Core Dump Implementation Overview

.. note::

    上の図は一部の詳細を省略しており、現在のコアダンプの実装を表しています。これは後で変更される可能性があります。
