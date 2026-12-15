eFuse マネージャー
==================

:link_to_translation:`en:[English]`

{IDF_TARGET_CODING_SCHEMES:default="Reed-Solomon", esp32="3/4 or Repeat"}

導入
----

eFuse（Electronic Fuses）は、微細なワンタイムプログラマブルのヒューズです。「焼く」（プログラムする）ことで {IDF_TARGET_NAME} にデータを保存できます。eFuse のビットはデータフィールドにまとめられ、システムパラメータ（{IDF_TARGET_NAME} の ESP-IDF が使うデータ）にも、ユーザー定義のパラメータにも使えます。

eFuse マネージャーは、eFuse パラメータの定義、焼き込み、アクセスを助けるツールと API の集まりです。主なものは次のとおりです。

* CSV ファイルで eFuse のデータフィールドを定義する表形式。
* CSV ファイルで指定した eFuse データフィールドの C 構造体表現を生成する ``efuse_table_gen.py`` ツール。
* eFuse データフィールドを読み書きする C API。

eFuse マネージャーと ``idf.py``
-------------------------------

``idf.py`` は、``idf.py efuse-<subcommand>`` コマンドを通じて eFuse マネージャーの機能の一部を提供します。この文書では主に ``idf.py`` のコマンドを使いますが、高度な用途やまれな場合には ``espefuse`` のコマンドも出てきます。使えるコマンドは ``idf.py --help`` を実行し、``efuse-`` で始まるものを探してください。

ハードウェアの説明
------------------

{IDF_TARGET_NAME} には、システムパラメータとユーザーパラメータを保存できる eFuse がいくつかあります。各 eFuse は 1 ビットのフィールドで、1 にプログラムしたあとは 0 に戻せません。eFuse のビットは 256 ビットのブロックにまとめられ、各ブロックはさらに 8 個の 32 ビットレジスタに分かれます。一部のブロックはシステムパラメータ用に予約され、残りのブロックはユーザーパラメータに使えます。

詳細は *{IDF_TARGET_NAME} Technical Reference Manual* > *eFuse Controller (eFuse)* [`PDF <{IDF_TARGET_TRM_EN_URL}#efuse>`__] を参照してください。

.. only:: esp32

    {IDF_TARGET_NAME} には、それぞれ 256 ビットの eFuse ブロックが 4 つあります（すべてのビットをユーザーパラメータに使えるわけではありません）。

    * EFUSE_BLK0 はすべてシステム用途です
    * EFUSE_BLK1 はフラッシュ暗号化の鍵に使います。フラッシュ暗号化を使わない場合、このブロックはユーザーパラメータに使えます
    * EFUSE_BLK2 はセキュアブートの鍵に使います。セキュアブートを使わない場合、このブロックはユーザーパラメータに使えます
    * EFUSE_BLK3 はカスタム MAC アドレス用に一部を予約するか、すべてをユーザーパラメータに使えます。一部のビットは ESP-IDF が既に使っていることに注意してください

.. only:: not esp32 and not esp32c2

    {IDF_TARGET_NAME} には、それぞれ 256 ビットの eFuse ブロックが 11 あります（すべてのビットをユーザーパラメータに使えるわけではありません）。

    .. list::

        * EFUSE_BLK0 はすべてシステムパラメータに使います
        * EFUSE_BLK1 はすべてシステムパラメータに使います
        * EFUSE_BLK2 はすべてシステムパラメータに使います
        * EFUSE_BLK3（別名 EFUSE_BLK_USER_DATA）はユーザーパラメータに使えます
        * EFUSE_BLK4 から EFUSE_BLK8（別名 EFUSE_BLK_KEY0 から EFUSE_BLK_KEY4）は、セキュアブートまたはフラッシュ暗号化の鍵を保存できます。どちらの機能も使わない場合、これらのブロックはユーザーパラメータに使えます
        :SOC_EFUSE_BLOCK9_KEY_PURPOSE_QUIRK and SOC_ECDSA_SUPPORTED: * EFUSE_BLK9（別名 EFUSE_BLK_KEY5）は、ハードウェアのエラッタのため、フラッシュ暗号化と ECDSA 以外の用途に使えます
        :SOC_EFUSE_BLOCK9_KEY_PURPOSE_QUIRK and not SOC_ECDSA_SUPPORTED: * EFUSE_BLK9（別名 EFUSE_BLK_KEY5）は、ハードウェアのエラッタのため、フラッシュ暗号化以外の用途に使えます
        :not SOC_EFUSE_BLOCK9_KEY_PURPOSE_QUIRK: * EFUSE_BLK9（別名 EFUSE_BLK_KEY5）は、セキュアブートまたはフラッシュ暗号化の鍵を保存できます。どちらの機能も使わない場合、これらのブロックはユーザーパラメータに使えます
        * EFUSE_BLK10（別名 EFUSE_BLK_SYS_DATA_PART2）はシステムパラメータ用に予約されています

.. only:: esp32c2

    {IDF_TARGET_NAME} には、それぞれ 256 ビットの eFuse ブロックが 4 つあります（すべてのビットをユーザーパラメータに使えるわけではありません）。

    * EFUSE_BLK0 はすべてシステムパラメータに使います
    * EFUSE_BLK1 はすべてシステムパラメータに使います
    * EFUSE_BLK2 はすべてシステムパラメータに使います
    * EFUSE_BLK3（別名 EFUSE_BLK_KEY0）は、セキュアブートまたはフラッシュ暗号化の鍵を保存できます。どちらの機能も使わない場合、これらのブロックはユーザーパラメータに使えます

eFuse フィールドの定義
----------------------

eFuse フィールドは、決まった形式の CSV ファイルにレコードの表として定義します。このレコード形式では、任意の長さ、任意の個数のビットから eFuse フィールドを作れます。

さらに、サブフィールドからなる構造化された定義もできます。親の eFuse フィールドが、同じ eFuse ビットを占める複数の子フィールドから構成されます。

レコード形式
^^^^^^^^^^^^

単純な場合、各レコードは表の 1 行です。各レコードには次の値（列）があります。

{IDF_TARGET_MAX_EFUSE_BLK:default = "EFUSE_BLK10", esp32 = "EFUSE_BLK3", esp32c2 = "EFUSE_BLK3", esp32s31 = "EFUSE_BLK9"}

.. code-block:: none

    # field_name, efuse_block(EFUSE_BLK0..{IDF_TARGET_MAX_EFUSE_BLK}), bit_start(0..255), bit_count(1..256), comment

- ``field_name``

    - eFuse フィールドの名前です。
    - 名前の前に ``ESP_EFUSE_`` が自動で付き、C コードでフィールドを参照するときの名前になります。
    - ``field_name`` は、すべての eFuse フィールドの中で一意です。
    - この値を空にすると、このレコードは直前のレコードと結合されます。これにより、ビット順が任意の eFuse フィールドを定義できます（共通テーブルの ``MAC_FACTORY`` フィールドを参照）。
    - ``.`` を使うと子の eFuse フィールドを定義します。詳細は :ref:`structured-efuse-fields` を参照してください。

- ``efuse_block``

    - eFuse フィールドのブロック番号です。たとえば EFUSE_BLK0 から {IDF_TARGET_MAX_EFUSE_BLK} です。
    - これで、eFuse フィールドをどのブロックに置くかが決まります。

- ``bit_start``

    - ブロック内での eFuse のビットオフセット（0 から 255）です。
    - ``bit_start`` は省略できます。

        - 省略すると、直前のレコードが同じ eFuse ブロックにある場合、直前のレコードの ``bit_start + bit_count`` になります。
        - 直前のレコードが別の eFuse ブロックにあると、エラーになります。

- ``bit_count``

    - eFuse フィールドのサイズ（ビット数、1 から N）です。
    - ``bit_count`` は省略できません。
    - ``MAX_BLK_LEN`` にすると、そのブロックで許される最大の eFuse フィールドサイズになります。

        .. only:: esp32

            - ``MAX_BLK_LEN`` は eFuse の符号化方式を考慮します。
            - ``CONFIG_EFUSE_CODE_SCHEME_SELECTOR`` で選んだ符号化方式により、``MAX_BLK_LEN`` は 256（"None"）、192（"3/4"）、または 128（"REPEAT"）になります。

- ``comment``

    - eFuse フィールドを説明するコメントです。
    - コメントはそのまま C ヘッダーファイルにコピーされます。

eFuse フィールドが連続しないビット順を必要とする場合、そのフィールドは複数のレコード（複数行）にまたがります。最初のレコードの ``field_name`` にフィールド名を書き、続くレコードの ``field_name`` は空にして、同じフィールドに属することを示します。

次の例は、連続しない eFuse フィールド ``MAC_FACTORY`` と、そのあとの通常のフィールド ``MAC_FACTORY_CRC`` を指定するレコードです。

.. code-block:: none

    # Factory MAC address #
    #######################
    MAC_FACTORY,            EFUSE_BLK0,    72,    8,    Factory MAC addr [0]
    ,                       EFUSE_BLK0,    64,    8,    Factory MAC addr [1]
    ,                       EFUSE_BLK0,    56,    8,    Factory MAC addr [2]
    ,                       EFUSE_BLK0,    48,    8,    Factory MAC addr [3]
    ,                       EFUSE_BLK0,    40,    8,    Factory MAC addr [4]
    ,                       EFUSE_BLK0,    32,    8,    Factory MAC addr [5]
    MAC_FACTORY_CRC,        EFUSE_BLK0,    80,    8,    CRC8 for factory MAC address

これらの eFuse フィールドは、C コードでは ``ESP_EFUSE_MAC_FACTORY`` と ``ESP_EFUSE_MAC_FACTORY_CRC`` として使えます。

.. _structured-efuse-fields:

構造化された eFuse フィールド
------------------------------

通常、eFuse フィールドは 1 つのパラメータを表します。ただし、複数のサブフィールドからなる場合は、サブフィールドだけを個別に扱えると便利です。たとえば浮動小数点パラメータが入ったフィールドなら、符号、指数、仮数を別々の eFuse フィールドとして扱えます。

そのため、``field_name`` の ``.`` 演算子で構造化して定義できます。たとえば ``XX.YY.ZZ`` は、eFuse フィールド ``XX`` の子である ``YY`` の、さらに子である ``ZZ`` を定義します。

次のレコードは、構造化した定義の例です。

.. code-block:: none

    WR_DIS,                           EFUSE_BLK0,   0,    32,     Write protection
    WR_DIS.RD_DIS,                    EFUSE_BLK0,   0,    1,      Write protection for RD_DIS
    WR_DIS.FIELD_1,                   EFUSE_BLK0,   1,    1,      Write protection for FIELD_1
    WR_DIS.FIELD_2,                   EFUSE_BLK0,   2,    4,      Write protection for FIELD_2 (includes B1 and B2)
    WR_DIS.FIELD_2.B1,                EFUSE_BLK0,   2,    2,      Write protection for FIELD_2.B1
    WR_DIS.FIELD_2.B2,                EFUSE_BLK0,   4,    2,      Write protection for FIELD_2.B2
    WR_DIS.FIELD_3,                   EFUSE_BLK0,   5,    1,      Write protection for FIELD_3
    WR_DIS.FIELD_3.ALIAS,             EFUSE_BLK0,   5,    1,      Write protection for FIELD_3 (just a alias for WR_DIS.FIELD_3)
    WR_DIS.FIELD_4,                   EFUSE_BLK0,   7,    1,      Write protection for FIELD_4

上の例について注意する点は次のとおりです。

* ``WR_DIS`` レコードが親の eFuse フィールドを定義します。ほかのレコードは ``WR_DIS.`` という接頭辞のため、``WR_DIS`` の子フィールドです。
* 子フィールドは、親フィールドと同じビットを使う必要があります。子と親の ``bit_start`` と ``bit_count`` に注意してください。

    * 子フィールドのビットは、常に親フィールドの範囲内です。たとえば ``WR_DIS.RD_DIS`` は ``WR_DIS`` の最初の 1 ビット、``WR_DIS.FIELD_1`` は次の 1 ビットを占めます。
    * 子フィールドは、エイリアスの場合を除き、重なるビットを使えません。

* 子フィールドとしてエイリアスを作れます。たとえば ``WR_DIS.FIELD_3.ALIAS`` は ``WR_DIS.FIELD_3`` の子でありエイリアスで、どちらも同じビットを占めます。

すべての eFuse フィールドは、最終的に ``efuse_table_gen.py`` によって C 構造体へ変換されます。各フィールドの C 構造体の識別子は、レコードの ``field_name`` から決まり、``.`` はすべて ``_`` に置き換わります。たとえば ``WR_DIS.RD_DIS`` と ``WR_DIS.FIELD_2.B1`` の C シンボルは、それぞれ ``ESP_EFUSE_WR_DIS_RD_DIS`` と ``ESP_EFUSE_WR_DIS_FIELD_2_B1`` です。

``efuse_table_gen.py`` は、フィールドが互いに重ならず、あるフィールドの範囲内にあることも確認します。違反があると、次のようなエラーになります。

.. code-block:: none

    Field at USER_DATA, EFUSE_BLK3, 0, 256 intersected with SERIAL_NUMBER, EFUSE_BLK3, 0, 32

この場合、``SERIAL_NUMBER`` を ``USER_DATA.SERIAL_NUMBER`` として ``USER_DATA`` の子フィールドにすると解決できます。

.. code-block:: none

    Field at FIELD, EFUSE_BLK3, 0, 50 out of range FIELD.MAJOR_NUMBER, EFUSE_BLK3, 60, 32

この場合、``FIELD.MAJOR_NUMBER`` の ``bit_start`` を ``60`` から ``0`` に変え、``MAJOR_NUMBER`` が ``FIELD`` と重なるようにすると解決できます。

``efuse_table_gen.py`` ツール
-----------------------------

``efuse_table_gen.py`` は、CSV ファイルで定義した eFuse フィールドを表す C 構造体（型 :cpp:type:`esp_efuse_desc_t`）を含む C ソースファイルを生成します。生成の前に、渡された CSV ファイルに対して次も確認します。

- eFuse フィールドの名前が一意であること
- eFuse フィールドが重なるビットを使っていないこと

前述のとおり、eFuse フィールドはシステムパラメータにもユーザーパラメータにも使えます。システムパラメータのフィールドは ESP-IDF と {IDF_TARGET_NAME} に必須なので、**共通** CSV ファイル（``esp_efuse_table.csv``）で定義され、ESP-IDF の一部として配布されます。ユーザーパラメータのフィールドは、**カスタム** CSV ファイル（たとえば ``esp_efuse_custom_table.csv``）で定義します。

**共通** CSV ファイルから C ソースを生成するには、``idf.py efuse-common-table`` か次のコマンドを使います。

.. code-block:: bash

    cd $IDF_PATH/components/efuse/
    ./efuse_table_gen.py --idf_target {IDF_TARGET_PATH_NAME} {IDF_TARGET_PATH_NAME}/esp_efuse_table.csv

ツールは ``$IDF_PATH/components/efuse/{IDF_TARGET_PATH_NAME}`` に、次の C ソースとヘッダーを生成します。

* システムパラメータの eFuse フィールドの C 構造体を含む ``esp_efuse_table.c``
* ``include`` フォルダの ``esp_efuse_table.h``。アプリケーションはこのヘッダーをインクルードして、それらの C 構造体を使います

**カスタム** CSV ファイルから C ソースを生成するには、``idf.py efuse-custom-table`` か次のコマンドを使います。

.. code-block:: bash

    cd $IDF_PATH/components/efuse/
    ./efuse_table_gen.py --idf_target {IDF_TARGET_PATH_NAME} {IDF_TARGET_PATH_NAME}/esp_efuse_table.csv PROJECT_PATH/main/esp_efuse_custom_table.csv

ツールは ``PROJECT_PATH/main`` に、次の C ソースとヘッダーを生成します。

* ユーザーパラメータの eFuse フィールドの C 構造体を含む ``esp_efuse_custom_table.c``
* ``include`` フォルダの ``esp_efuse_custom_table.h``。アプリケーションはこのヘッダーをインクルードして、それらの C 構造体を使います

生成したフィールドを使うには、2 つのファイルをインクルードします。

.. code-block:: c

    #include "esp_efuse.h"
    #include "esp_efuse_table.h" // or "esp_efuse_custom_table.h"

対応する符号化方式
------------------

eFuse は、データの破損を検出したり訂正したりする、いくつかの符号化方式に対応しています。

.. only:: esp32

    {IDF_TARGET_NAME} は次の eFuse 符号化方式に対応しています。

    * ``None`` （値 0）。符号化方式を適用しません。
    * ``3/4`` （値 1）。
    * ``Repeat`` （値 2）。IDF では完全には対応しておらず、使用は推奨しません。

    符号化方式は、各 eFuse ブロックを個別に符号化します。さらに符号化されるのは EFUSE_BLK1、EFUSE_BLK2、EFUSE_BLK3 だけで、EFUSE_BLK0 は常に ``None`` です。

    符号化方式は、eFuse ブロック内の一部のビットをオーバーヘッドとして使います。したがって符号化方式を適用すると、ブロック内の 256 ビットのうち一部だけが eFuse フィールドとして使えます。

    * ``None``: 使えるビットは 256
    * ``3/4``: 使えるビットは 192
    * ``Repeat``: 使えるビットは 128

    符号化方式を使うと、書き込めるペイロードの長さが制限されます。詳細は *{IDF_TARGET_NAME} Technical Reference Manual* > *Chapter 20 eFuse Controller* [`PDF <{IDF_TARGET_TRM_EN_URL}#efuse>`__] > *Section 20.3.1.3 System Parameter coding_scheme* を参照してください。

    チップの符号化方式は、次の方法で分かります。

    * ``idf.py efuse-summary`` を実行する。
    * 書き込み中の ``esptool`` のログを見る。
    * アプリケーションから EFUSE_BLK3 ブロックに対して :cpp:func:`esp_efuse_get_coding_scheme` を呼ぶ。

    CSV ファイルで指定する eFuse フィールドは、常にチップが使う符号化方式に従う必要があります。``CONFIG_EFUSE_CODE_SCHEME_SELECTOR`` は、CSV ファイルがどの符号化方式を使うかを選びます。ソースを生成するとき、CSV のレコードが符号化方式に合わないとエラーが表示されます。その場合は、選んだ符号化方式の制限に合うよう、レコードの ``bit_start`` と ``bit_count`` を調整してください。

    .. note::

        符号化方式を変えたあとは、``efuse_common_table`` と ``efuse_custom_table`` を実行して、新しい符号化方式のテーブルを確認してください。

    プログラムが ``None`` でコンパイルされているのにチップが ``3/4`` を使っていると、eFuse API を呼んだときに ``ESP_ERR_CODING`` エラーになることがあります（フィールドがブロックの境界の外にあります）。フィールドが新しいブロック境界に合っていれば、API はエラーなく動作します。

    ``None`` 符号化方式
    ^^^^^^^^^^^^^^^^^^^^

    ``None`` は符号化方式を適用しないことを意味し、各 eFuse ブロックの 256 ビットすべてが使えます。ただし、eFuse ビットの破損に対する保護はありません。

    ``3/4`` 符号化方式
    ^^^^^^^^^^^^^^^^^^^

    ``3/4`` は、1 つの符号化単位に属するビットの書き込みに制限を課します。長さ 256 ビットのブロック全体が 4 つの符号化単位に分かれます。各符号化単位には、有用なデータ 6 バイトとサービスバイト 2 バイトがあります。この 2 バイトは、直前の 6 データバイトのチェックサムです。

    符号化単位ごとにチェックサムを計算するため、書き込みは符号化単位に分けて行う必要があります。そのため、``None`` で使う、複数回の書き込みで eFuse ビットを別々に焼く方法は使えません。ある符号化単位の eFuse フィールドのデータと、その単位のチェックサムは、一度に焼く必要があります。これをバッチ書き込みモードと呼びます。

    バッチ書き込みモードの結果、ある符号化単位は一度しか書けません（同じ符号化単位への繰り返しの書き込みは禁止されます）。したがって、実行時に書く符号化単位には eFuse フィールドを 1 つだけ置けます。ただし、符号化単位の eFuse フィールドを事前に（CSV レコードで）指定した場合や、:cpp:func:`esp_efuse_write_block` で書いた場合は、1 つの符号化単位に複数の eFuse フィールドを置けます。

    ``Repeat`` 符号化方式
    ^^^^^^^^^^^^^^^^^^^^^^

    ``Repeat`` は各 eFuse ビットを単に繰り返すため、``3/4`` のようなバッチ書き込みモードの制限はありません。その代わりオーバーヘッドが大きく、eFuse ブロックあたり使えるビットは 128 だけです。

.. only:: not esp32

    {IDF_TARGET_NAME} は符号化方式の選択に対応していません。次の符号化方式が、各 eFuse ブロックへ自動的に適用されます。

    * ``None``: EFUSE_BLK0 に適用されます
    * ``RS``: EFUSE_BLK1 から {IDF_TARGET_MAX_EFUSE_BLK} に適用されます

    ``None`` 符号化方式
    ^^^^^^^^^^^^^^^^^^^^

    ``None`` は EFUSE_BLK0 に自動的に適用されます。符号化は行わず、ハードウェアが EFUSE_BLK0 のバックアップを 4 つ保持します。つまり各ビットは 4 回保存されます。その結果、EFUSE_BLK0 は何度でも書けます。

    この方式はハードウェアが自動的に適用し、ソフトウェアからは見えません。

    ``RS`` 符号化方式
    ^^^^^^^^^^^^^^^^^^

    ``RS`` はリードソロモン符号化を使い、EFUSE_BLK1 から {IDF_TARGET_MAX_EFUSE_BLK} に自動的に適用されます。最大 6 バイトの自動誤り訂正に対応します。

    ソフトウェアは 32 バイトの EFUSE_BLKx を ``RS(44, 32)`` で符号化して 12 バイトのチェックシンボルを生成し、EFUSE_BLKx とチェックシンボルを同時に eFuse へ焼きます。

    eFuse コントローラーは、読み戻しのときに ``RS`` 符号化を自動的に復号し、誤り訂正を適用します。``RS`` のチェックシンボルは 256 ビットの eFuse ブロック全体に対して生成されるため、各ブロックは一度しか書けません。チェックシンボルがあるため、バッチ書き込みモードを使う必要があります。

バッチ書き込みモード
^^^^^^^^^^^^^^^^^^^^

実行時に eFuse フィールドへ書くとき、そのブロックの符号化方式によってはバッチ書き込みモードが必要です。次のように使います。

#. :cpp:func:`esp_efuse_batch_write_begin` を呼んでバッチ書き込みモードを有効にします。
#. 通常どおり各種の ``esp_efuse_write_...`` 関数で eFuse フィールドへ書きます。
#. すべての書き込みが終わったら :cpp:func:`esp_efuse_batch_write_commit` を呼びます。準備したデータを eFuse ブロックへ焼きます。

.. warning::

    ``{IDF_TARGET_CODING_SCHEMES}`` 符号化方式で既にデータが書かれている eFuse ブロックへは、必要なビットが空いていても、以前のデータのチェックサムやチェックシンボルを壊さずに追加で書くことはできません。

    チェックサムやチェックシンボルは新しいものに上書きされ、完全に破壊されます（ただしペイロードの eFuse 自体は損傷しません）。

    CUSTOM_MAC、SPI_PAD_CONFIG_HD、SPI_PAD_CONFIG_CS などに既に書かれたデータがある場合は、必要な事前焼き込みの eFuse を得るために Espressif へ連絡してください。

    テスト専用（推奨しません）: 符号化方式のデータに違反するエラーを無視または抑制し、eFuse ブロックの必要なビットを焼くことができます。

.. _efuse_API:

eFuse API
---------

フィールドへのアクセスは、記述構造体へのポインタを通じて行います。API 関数の基本操作は次のとおりです。

* :cpp:func:`esp_efuse_read_field_blob` - 読み出した eFuse ビットの配列を返します。
* :cpp:func:`esp_efuse_read_field_cnt` - "1" としてプログラムされたビット数を返します。
* :cpp:func:`esp_efuse_write_field_blob` - 配列を書きます。
* :cpp:func:`esp_efuse_write_field_cnt` - 要求した個数のビットを "1" として書きます。
* :cpp:func:`esp_efuse_get_field_size` - フィールド名からビット数を返します。
* :cpp:func:`esp_efuse_read_reg` - eFuse レジスタの値を返します。
* :cpp:func:`esp_efuse_write_reg` - eFuse レジスタへ値を書きます。
* :cpp:func:`esp_efuse_get_coding_scheme` - ブロックの eFuse 符号化方式を返します。
* :cpp:func:`esp_efuse_read_block` - オフセットから必要なサイズだけ、eFuse ブロックの鍵を読みます。
* :cpp:func:`esp_efuse_write_block` - オフセットから必要なサイズだけ、eFuse ブロックへ鍵を書きます。
* :cpp:func:`esp_efuse_batch_write_begin` - フィールド書き込みのバッチモードを設定します。
* :cpp:func:`esp_efuse_batch_write_commit` - バッチ書き込みモード用に準備したデータをすべて書き、バッチ書き込みモードをリセットします。
* :cpp:func:`esp_efuse_batch_write_cancel` - バッチ書き込みモードと準備したデータをリセットします。
* :cpp:func:`esp_efuse_get_key_dis_read` - 鍵ブロックの読み出し保護を返します。
* :cpp:func:`esp_efuse_set_key_dis_read` - 鍵ブロックの読み出し保護を設定します。
* :cpp:func:`esp_efuse_get_key_dis_write` - 鍵ブロックの書き込み保護を返します。
* :cpp:func:`esp_efuse_set_key_dis_write` - 鍵ブロックの書き込み保護を設定します。
* :cpp:func:`esp_efuse_get_key_purpose` - eFuse 鍵ブロックに現在設定されている purpose を返します。
* :cpp:func:`esp_efuse_write_key` - 鍵データのブロックを eFuse ブロックへプログラムします。
* :cpp:func:`esp_efuse_write_keys` - 未使用の eFuse ブロックへ鍵をプログラムします。
* :cpp:func:`esp_efuse_find_purpose` - 特定の purpose が設定された鍵ブロックを探します。
* :cpp:func:`esp_efuse_get_keypurpose_dis_write` - eFuse 鍵ブロックの key purpose フィールドの書き込み保護を返します（esp32 では常に true）。
* :cpp:func:`esp_efuse_key_block_unused` - 鍵ブロックが未使用なら true、そうでなければ false を返します。
* :cpp:func:`esp_efuse_destroy_block` - この eFuse ブロックのデータを破壊します。行うことは 2 つです。(1) 書き込み保護が設定されていなければ、まだセットされていない残りのビットを焼く。(2) ロックされていなければ、このブロックの読み出し保護を設定する。
* :cpp:func:`esp_efuse_token_dump` - コンパクトな 1 行の eFuse トークン（``EFSR``、``EFSW``、または ``EFSRW``）を生成します。デバイスのログからコピーし、ホストで ``espefuse --token ...`` により復号できます（eFuse へ直接アクセスできないときに便利です）。
* :cpp:func:`esp_efuse_token_burn` - トークンに符号化された、ステージされた eFuse 書き込みを焼くことで、デバイス上に ``EFSW`` トークンを適用します（ほかの種類のトークンは拒否されます）。

よく使うフィールドには、:cpp:func:`esp_efuse_get_pkg_ver` のような専用関数があります。

.. only:: SOC_EFUSE_KEY_PURPOSE_FIELD or SOC_SUPPORT_SECURE_BOOT_REVOKE_KEY

    鍵のための eFuse API
    --------------------

    .. only:: SOC_EFUSE_KEY_PURPOSE_FIELD

        EFUSE_BLK_KEY0 から EFUSE_BLK_KEY5 は、長さ 256 ビットの鍵を最大 6 つ保持するためのものです。各鍵には、その用途を定義する ``ESP_EFUSE_KEY_PURPOSE_x`` フィールドがあります。用途フィールドは :cpp:type:`esp_efuse_purpose_t` で説明されています。

        ``ESP_EFUSE_KEY_PURPOSE_XTS_AES_...`` のような用途は、フラッシュ暗号化に使います。

        ``ESP_EFUSE_KEY_PURPOSE_SECURE_BOOT_DIGEST...`` のような用途は、セキュアブートに使います。

        鍵の状態を扱うのに便利な eFuse API があります。

        * :cpp:func:`esp_efuse_get_purpose_field` - eFuse 鍵ブロックの key purpose へのポインタを返します。
        * :cpp:func:`esp_efuse_get_key` - 鍵ブロックへのポインタを返します。
        * :cpp:func:`esp_efuse_set_key_purpose` - eFuse 鍵ブロックの key purpose を設定します。
        * :cpp:func:`esp_efuse_set_keypurpose_dis_write` - eFuse 鍵ブロックの key purpose フィールドの書き込み保護を設定します。
        * :cpp:func:`esp_efuse_find_unused_key_block` - 未使用の鍵ブロックを探し、最初に見つかったものを返します。
        * :cpp:func:`esp_efuse_count_unused_key_blocks` - EFUSE_BLK_KEY0 から EFUSE_BLK_KEY_MAX の範囲にある、未使用の eFuse 鍵ブロックの数を返します。

    .. only:: SOC_SUPPORT_SECURE_BOOT_REVOKE_KEY

        * :cpp:func:`esp_efuse_get_digest_revoke` - セキュアブート公開鍵ダイジェストの失効ビットの状態を返します。
        * :cpp:func:`esp_efuse_set_digest_revoke` - セキュアブート公開鍵ダイジェストの失効ビットを設定します。
        * :cpp:func:`esp_efuse_get_write_protect_of_digest_revoke` - セキュアブート公開鍵ダイジェストの失効ビットの書き込み保護を返します。
        * :cpp:func:`esp_efuse_set_write_protect_of_digest_revoke` - セキュアブート公開鍵ダイジェストの失効ビットの書き込み保護を設定します。

新しいフィールドを追加する方法
------------------------------

1. フィールド用の空きビットを探します。``esp_efuse_table.csv``、``idf.py show-efuse-table``、または次のコマンドを参照してください。

.. include:: inc/show-efuse-table_{IDF_TARGET_NAME}.rst

角括弧に含まれないビット数が空きです（一部のビットは Espressif が予約しています）。すべてのフィールドは、ビットの重なりがないか確認されます。

既存のフィールドに子フィールドを追加するには、:ref:`structured-efuse-fields` を使えます。次の例は、``USER_DATA`` に ``SERIAL_NUMBER``、``MODEL_NUMBER``、``HARDWARE_REV`` を ``.`` 演算子で追加します。

.. code-block:: none

    USER_DATA.SERIAL_NUMBER,                  EFUSE_BLK3,    0,  32,
    USER_DATA.MODEL_NUMBER,                   EFUSE_BLK3,    32, 10,
    USER_DATA.HARDWARE_REV,                   EFUSE_BLK3,    42, 10,

一般に、新しい eFuse フィールドを追加する手順は次のとおりです。

#. CSV ファイルに、各 eFuse フィールドのレコードを追加します。
#. ``show_efuse_table`` コマンドを実行して eFuse テーブルを確認します。
#. ``efuse_common_table`` または ``efuse_custom_table`` を実行してソースファイルを生成します。

``intersects with`` や ``out of range`` のようなエラーが出ることがあります。対処は :ref:`structured-efuse-fields` の説明を参照してください。

ビット順
--------

eFuse のビット順はリトルエンディアンです（下の例を参照）。つまり eFuse ビットは LSB から MSB へ読み書きされます。

.. code-block:: none

    $ idf.py efuse-dump

    USER_DATA      (BLOCK3          ) [3 ] read_regs: 03020100 07060504 0B0A0908 0F0E0D0C 13121111 17161514 1B1A1918 1F1E1D1C
    BLOCK4         (BLOCK4          ) [4 ] read_regs: 03020100 07060504 0B0A0908 0F0E0D0C 13121111 17161514 1B1A1918 1F1E1D1C

    where is the register representation:

    EFUSE_RD_USR_DATA0_REG = 0x03020100
    EFUSE_RD_USR_DATA1_REG = 0x07060504
    EFUSE_RD_USR_DATA2_REG = 0x0B0A0908
    EFUSE_RD_USR_DATA3_REG = 0x0F0E0D0C
    EFUSE_RD_USR_DATA4_REG = 0x13121111
    EFUSE_RD_USR_DATA5_REG = 0x17161514
    EFUSE_RD_USR_DATA6_REG = 0x1B1A1918
    EFUSE_RD_USR_DATA7_REG = 0x1F1E1D1C

    where is the byte representation:

    byte[0] = 0x00, byte[1] = 0x01, ... byte[3] = 0x03, byte[4] = 0x04, ..., byte[31] = 0x1F

たとえば CSV ファイルが、256 ビットすべて（ブロック全体）を占める ``USER_DATA`` フィールドを記述しているとします。

.. code-block:: none

    USER_DATA,          EFUSE_BLK3,    0,  256,     User data
    USER_DATA.FIELD1,   EFUSE_BLK3,    16,  16,     Field1

    ID,                 EFUSE_BLK4,    8,  3,      ID bit[0..2]
    ,                   EFUSE_BLK4,    16, 2,      ID bit[3..4]
    ,                   EFUSE_BLK4,    32, 3,      ID bit[5..7]

上のように書かれた eFuse の ``USER_DATA`` ブロックを読むと、次の結果になります。

.. code-block:: c

    uint8_t buf[32] = { 0 };
    esp_efuse_read_field_blob(ESP_EFUSE_USER_DATA, &buf, sizeof(buf) * 8);
    // buf[0] = 0x00, buf[1] = 0x01, ... buf[31] = 0x1F

    uint32_t field1 = 0;
    size_t field1_size = ESP_EFUSE_USER_DATA[0]->bit_count; // can be used for this case because it only consists of one entry
    esp_efuse_read_field_blob(ESP_EFUSE_USER_DATA, &field1, field1_size);
    // field1 = 0x0302

    uint32_t field1_1 = 0;
    esp_efuse_read_field_blob(ESP_EFUSE_USER_DATA, &field1_1, 2); // reads only first 2 bits
    // field1 = 0x0002

    uint8_t id = 0;
    size_t id_size = esp_efuse_get_field_size(ESP_EFUSE_ID); // returns 6
    // size_t id_size = ESP_EFUSE_USER_DATA[0]->bit_count; // cannot be used because it consists of 3 entries. It returns 3 not 6
    esp_efuse_read_field_blob(ESP_EFUSE_ID, &id, id_size);
    // id = 0x91
    // b'100 10  001
    //   [3] [2] [3]

    uint8_t id_1 = 0;
    esp_efuse_read_field_blob(ESP_EFUSE_ID, &id_1, 3);
    // id = 0x01
    // b'001

ビルド時に eFuse を取得する
----------------------------

プロジェクトのビルド段階で eFuse の状態を取得できます。このための CMake 関数が 2 つあります。

* ``espefuse_get_json_summary()`` - ``espefuse summary --format json`` を呼び、JSON 文字列を返します（ファイルには保存しません）。
* ``espefuse_get_efuse()`` - JSON 文字列から指定した eFuse 名を探し、そのプロパティを返します。

JSON 文字列には次のプロパティがあります。

.. code-block:: json

    {
        "MAC": {
            "bit_len": 48,
            "block": 0,
            "category": "identity",
            "description": "Factory MAC Address",
            "efuse_type": "bytes:6",
            "name": "MAC",
            "pos": 0,
            "readable": true,
            "value": "94:b9:7e:5a:6e:58 (CRC 0xe2 OK)",
            "word": 1,
            "writeable": true
        },
    }

これらの関数は、プロジェクト最上位の ``CMakeLists.txt`` から使えます（:example_file:`system/efuse/CMakeLists.txt`）。

.. code-block:: cmake

    # ...
    project(hello_world)

    espefuse_get_json_summary(efuse_json)
    espefuse_get_efuse(ret_data ${efuse_json} "MAC" "value")
    message("MAC:" ${ret_data})

``value`` プロパティの形式は、``espefuse summary`` または ``idf.py efuse-summary`` の表示と同じです。

.. code-block:: none

    MAC:94:b9:7e:5a:6e:58 (CRC 0xe2 OK)

例のテスト :example_file:`system/efuse/CMakeLists.txt` は、カスタムターゲット ``efuse-filter`` を追加します。これにより、プロジェクトのビルド時だけでなく任意の時点で、``idf.py efuse-filter`` を実行して必要な eFuse（``efuse_names`` リストで指定）を読めます。

eFuse のデバッグと単体テスト
----------------------------

.. _virtual-efuses:

仮想 eFuse
^^^^^^^^^^

Kconfig オプション ``CONFIG_EFUSE_VIRTUAL`` は、eFuse マネージャーの内部で eFuse の値を仮想化します。書き込みはエミュレートされ、eFuse の値は恒久的には変わりません。デバッグや単体テストに便利です。

起動時に eFuse は RAM へコピーされます。eFuse の操作（読み書き）は、実際の eFuse レジスタではなく RAM に対して行われます。

``CONFIG_EFUSE_VIRTUAL`` に加え、``CONFIG_EFUSE_VIRTUAL_KEEP_IN_FLASH`` は eFuse をフラッシュメモリに保持する機能を追加します。このモードを使うには、``partition.csv`` のパーティションテーブルに ``efuse`` パーティションを含めてください。

.. code-block:: none

    efuse_em, data, efuse,   ,   0x2000,

起動時、eFuse はフラッシュからコピーされます。フラッシュが空の場合は、実際の eFuse から RAM へコピーしたあとフラッシュへ書きます。このオプションにより再起動後も eFuse を保持できるため、セキュアブートとフラッシュ暗号化の機能をテストできます。

フラッシュ暗号化のテスト
""""""""""""""""""""""""

フラッシュ暗号化は、eFuse の ``key`` と ``FLASH_CRYPT_CNT`` を物理的に焼く必要があるハードウェア機能です。フラッシュ暗号化が実際には有効でない場合、``CONFIG_EFUSE_VIRTUAL_KEEP_IN_FLASH`` を有効にしてもテストの手段が得られるだけで、ログが暗号化を示していてもフラッシュ内のものは暗号化されません。

この目的のために :cpp:func:`bootloader_flash_write` が適合されています。ただし、アプリケーション実行時にチップでフラッシュ暗号化が既に有効な場合、またはブートローダーが ``CONFIG_EFUSE_VIRTUAL_KEEP_IN_FLASH`` 付きで作られている場合、フラッシュの暗号化と復号は正しく動作します。つまり、暗号化されたフラッシュパーティションへ書くデータは暗号化され、暗号化されたパーティションから読むときは復号されます。

``espefuse``
^^^^^^^^^^^^

esptool には、{IDF_TARGET_NAME} の eFuse ビットを読み書きする便利なツール `espefuse <https://docs.espressif.com/projects/esptool/en/latest/{IDF_TARGET_PATH_NAME}/espefuse/index.html>`_ が含まれます。

このツールの機能の一部は、``idf.py`` のコマンドからも直接使えます。たとえば ``idf.py efuse-summary`` は ``espefuse summary`` と同等です。

.. include:: inc/espefuse_summary_{IDF_TARGET_NAME}.rst

すべての eFuse レジスタのダンプを取得します。

.. include:: inc/espefuse_summary_{IDF_TARGET_NAME}_dump.rst

遅延した WR_DIS の焼き込み
--------------------------

``WR_DIS`` （Write Disable）は、恒久的な書き込み保護を実装する特別な eFuse フィールドです。``WR_DIS`` の各ビットは、関連する 1 つ以上の eFuse フィールドへの以降のプログラムを禁止します。``WR_DIS`` のビットを一度焼くと、関連するフィールドは変更できなくなります。

BLOCK0 のステージされたデータを焼くとき、``WR_DIS`` のビットはほかの BLOCK0 データのあとで別に焼かれます。これにより、焼き込み関数は再試行で符号化エラーから回復できます。この方法は、ほかの BLOCK0 データが正しく焼かれたあとでのみ書き込み保護が掛かることを保証します。

トークンダンプ
--------------

*トークンダンプ* は、eFuse の状態を 1 行にまとめた表現です。デバイスのログからコピーし、あとでホストで復号できます。ホストツールで eFuse を直接読めない、または不便な場合のための機能です（たとえば UART ダウンロードが無効、セキュアダウンロードが有効、セキュアブートやフラッシュ暗号化が配備済み、デバイスが遠隔にある、など）。

.. code-block:: none

    EFSR:esp32c3:004:AAGAAAEAAAAAAAAEAAAAAAAAAAAAAAAA:AAAAAAAAAAAAAAAAAAAQAAAAAAAAAAAA:AgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA::::::::::epNVBg

トークンが表せるものは次のとおりです。

* 現在プログラムされている eFuse（読み出しスナップショット、`EFSR`）
* ステージされた（まだ焼いていない）書き込みセット（書き込みスナップショット、`EFSW`）。バッチ書き込みモードでは、:cpp:func:`esp_efuse_batch_write_commit` を呼ぶ **前** に、保留中の書き込みをダンプできます
* プログラム済みの eFuse とステージされた書き込みの両方を 1 つのトークンにしたもの（結合スナップショット、`EFSRW`）

トークンには CRC32 チェックサムが含まれ、切り捨てや偶発的な改変を検出します。

典型的な用途
^^^^^^^^^^^^

* **製造や現場での診断:** ロックダウンされたデバイスから eFuse の状態を取り出し、オフラインで復号します。
* **プロビジョニング後の確認:** 製造工程のあと、セキュリティ構成と鍵の purpose を確認します。
* **符号化エラーの調査:** ブロックデータと一緒に、符号化エラーレジスタのスナップショットを取得して共有します。
* **監査と追跡:** あとから見直すためのプロビジョニング成果物としてトークンを保存します。
* **ステージされた書き込みの転送:** ファームウェア（またはホスト）で ``EFSW`` を生成し、管理された手順で後から適用します。

対応するワークフロー
^^^^^^^^^^^^^^^^^^^^

* デバイス上:

    * :cpp:func:`esp_efuse_token_dump()` - 常に ``EFSR`` トークンに対応します。``EFSW`` と ``EFSRW`` は、まだ焼かれておらず読み出し保護も掛かっていないステージされた値を出すため、``CONFIG_EFUSE_ENABLE_STAGED_TOKEN_API`` が必要です。
    * :cpp:func:`esp_efuse_token_burn()` - ``EFSW`` トークンを受け取り、デバイス上でステージされた書き込みを適用します。

* ホスト上:

    * ``espefuse --token EFS... summary`` - トークンを復号し、デバイスに接続せずに eFuse のサマリーを表示します。
    * ``espefuse dump --format EFSR`` - 接続したチップから、共有やバックアップ用の ``EFSR`` トークンを生成します。
    * ``espefuse burn-efuse ... --show-token`` - ステージされた書き込みを表す ``EFSW`` トークンを生成します。

セキュリティ上の注意
^^^^^^^^^^^^^^^^^^^^

.. important::

    トークンは暗号化されていません。トークンは機密データとして扱ってください。

    * トークンには、**一意の識別子** （たとえば MAC や UUID に似たフィールド）と、**セキュリティに関わる構成ビット** （セキュアブート、フラッシュ暗号化、JTAG や UART の無効化、鍵の purpose）が含まれることがあります。
    * ``EFSW`` トークンは **ステージされた書き込み** を表します。ステージされたビューは、まだ焼かれておらず eFuse の読み出し保護ビットで保護されていない値を示すため、**書き込み専用の鍵データが平文で** 含まれることがあります。不可逆にロックされる前に、プロビジョニングの意図と秘密が漏れることがあります。
    * ``EFSRW`` トークンも同じステージされた部分を含むため、同じ平文の鍵漏えいのリスクがあります。
    * ターゲット上で一部の eFuse が読み出し禁止でも、トークンには **運用上機密な値** が残っていることがあります。

    ファームウェアがコンソールコマンド、リモートエンドポイント、またはその他の実行時 API で eFuse トークンを表示する場合、トークンを生成する前にその要求を認証し、認可しなければなりません。

推奨事項:

* トークンは信頼できる相手と、信頼できる経路でだけ共有してください（公開の Issue トラッカーは避けてください）。
* ほかの製造やプロビジョニングの成果物と同じようにトークンを保存してください（アクセス制限、保持期間の制限）。
* 診断と監査には ``EFSR`` トークンを優先し、ステージされた書き込み状態を転送する必要があるときだけ ``EFSW`` トークンを使ってください。

トークンの形式
^^^^^^^^^^^^^^

トークンは、コロン区切りの並びです。

.. code-block:: none

    <token_name>:<chip>:<ver>:<b64_block0>:...:<b64_blockN>:<b64_cerr>:<b64_crc32>

フィールド:

* ``token_name`` - ``EFSR``、``EFSW``、または ``EFSRW`` のいずれかです。
* ``chip`` - チップ名（小文字、ハイフンなし）。たとえば ``esp32c3`` です。
* ``ver`` - チップリビジョンを 3 桁の 10 進数（先頭ゼロ付き）で表します。たとえば ``004`` です。メジャーとマイナーのウェハバージョンから、式 ``ver = major * 100 + minor`` で作ります。メジャーが先頭の 1 桁、マイナーが末尾の 2 桁です。
* ``b64_block0 ... b64_blockN`` - ブロックごとのデータを Base64URL で符号化したものです。各ブロックは、32 ビットワードをリトルエンディアンのバイト順で連結したものです。ブロック数は形式の中に明示されず、チップの種類から決まります。トークン内のコロン（``:``）を数えることでも分かります。空のブロックは連続したコロン（``::``）で表します。
* ``b64_cerr`` - 符号化エラーレジスタのスナップショットを Base64URL で符号化したもので、省略可能です。エラーがなければ空でもかまいません。
* ``b64_crc32`` - トークン全体 ``"<token_name>:<chip>:<ver>:<b64_block0>:...:<b64_blockN>:<b64_cerr>:"`` に対する CRC32 を Base64URL で符号化したものです。CRC32 はリトルエンディアンで保存され、パディングなしの Base64URL で符号化されます。

トークンを正しく復号して解釈できるのは、作られたときと同じターゲットで処理する場合だけです。ESP-IDF の API と ``espefuse`` は、チップ名、チップリビジョン、ブロックレイアウト、および CRC32 の完全性を検証し、それらに依存します。いずれかがターゲットチップと一致しないと、復号エラーやフィールドの欠落が起きることがあります。

Base64URL は Base64 と同じアルファベットを使いますが、``+`` を ``-`` に、``/`` を ``_`` に置き換え、パディング（``=``）を省きます。

デバイス上でトークンを生成する
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`esp_efuse_token_dump()` で、バッファにトークンを作るか、ログへ出力します。

.. code-block:: c

    char token[1024]; /* size depends on target and eFuses */
    esp_efuse_token_type_t token_type = ESP_EFUSE_TOKEN_FROM_READ;
    ESP_ERROR_CHECK(esp_efuse_token_dump(token_type, token, sizeof(token)));
    ESP_LOGI(TAG, "IDF_MONITOR_EXECUTE_ESPEFUSE_SUMMARY %s", token);

トークンの種類:

* ``ESP_EFUSE_TOKEN_FROM_READ`` - プログラム済み eFuse のトークン（``EFSR`` で始まります）。
* ``ESP_EFUSE_TOKEN_FROM_STAGED`` - ステージされた書き込みのトークン（``EFSW`` で始まります）。まだ焼かれておらず読み出し保護も掛かっていない値を示すため、鍵が平文で出ることがあります。``CONFIG_EFUSE_ENABLE_STAGED_TOKEN_API`` が必要です。焼き戻せるのはこの種類だけです。
* ``ESP_EFUSE_TOKEN_FROM_READ_STAGED`` - 結合トークン（``EFSRW`` で始まります）。同じステージされた部分を含み、同じ平文の鍵漏えいのリスクがあります。``CONFIG_EFUSE_ENABLE_STAGED_TOKEN_API`` が必要です。

``buf == NULL`` のとき、トークンは色、タグ、タイムスタンプなしでコンソール（INFO レベル）に出力されます。

デバイス上でトークンを焼く
^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`esp_efuse_token_burn()` は、トークンに符号化されたステージ済みの eFuse 書き込みを焼くことで、デバイス上に ``EFSW`` トークンを適用します。関数はトークンの完全性（CRC32）を検証し、チップ名とリビジョンで互換性を確認します。ウェハバージョンの **メジャー** がターゲットチップと一致しないと、トークンは拒否されます。バージョン確認を飛ばすには、ignore 引数を使います。トークンを焼く例:

.. code-block:: c

    esp_efuse_batch_write_begin();
    esp_efuse_token_burn(token, false);  // set true to ignore major version mismatch
    esp_efuse_batch_write_commit();

メジャーバージョンの確認を省略してよいのは、トークンが同じ eFuse レイアウト向けに生成されたと分かっている場合だけです（たとえばマイナーなウェハリビジョンだけが違う同じターゲット）。その場合、トークンのバージョンが違ってよいのは末尾 2 桁だけで、先頭の桁（メジャーバージョン）は通常一致している必要があります。

ESP-IDF モニターとの連携
^^^^^^^^^^^^^^^^^^^^^^^^

``idf.py monitor`` の実行中、ログ行が次のいずれかのマーカーで始まっていれば、ホストはターゲットが出力した eFuse トークンを自動的に復号し、結果をインラインで表示できます。

* ``IDF_MONITOR_EXECUTE_ESPEFUSE_SUMMARY`` → ``espefuse --token {ARGS} summary --active``
* ``IDF_MONITOR_EXECUTE_ESPEFUSE_DUMP`` → ``espefuse --token <TOKEN> dump``

``{ARGS}`` には eFuse トークン（``EFSR`` / ``EFSW`` / ``EFSRW``）を含め、カスタムの eFuse 定義を読み込む ``--extend-efuse-table <csv>`` を含めてもかまいません。

例: 次は、ゼロでない eFuse フィールドだけを表示して出力を減らすため、``--active`` 付きで summary を実行しています。``--extend-efuse-table`` はカスタムの eFuse テーブル定義を読み込みます。

.. code-block:: text

   I (441) example: IDF_MONITOR_EXECUTE_ESPEFUSE_SUMMARY EFSR:esp32c3:100:AAAAAAAAAAAAAAAAAAAAAAAAAIAAAAAA:zIH3-VVgAAAAAAAAAAAAS8kmEVKwQgYB:ZSd8yloMSAJssOWmfZQw8lFbphuTZH574QcV3ggAAAA:AAAAAAAAAAEayAcAAAAAAAAAAAAAAAAAAAAAAAAAAAA:::::::::ydrNkQ --extend-efuse-table main/esp_efuse_custom_table.csv

    --- Executing monitor command: espefuse --token EFSR:esp32c3:100:AAAAAAAAAAAAAAAAAAAAAAAAAIAAAAAA:zIH3-VVgAAAAAAAAAAAAS8kmEVKwQgYB:ZSd8yloMSAJssOWmfZQw8lFbphuTZH574QcV3ggAAAA:AAAAAAAAAAEayAcAAAAAAAAAAAAAAAAAAAAAAAAAAAA:::::::::ydrNkQ --extend-efuse-table main/esp_efuse_custom_table.csv summary --active
    espefuse v5.1.0

    === Run "summary" command ===
    EFUSE_NAME (Block) Description  = [Meaningful Value] [Readable/Writeable] (Hex Value)
    ----------------------------------------------------------------------------------------
    Calibration fuses:
    K_RTC_LDO (BLOCK1)                                 BLOCK1 K_RTC_LDO                                   = 77 R/W (0b1001101)
    K_DIG_LDO (BLOCK1)                                 BLOCK1 K_DIG_LDO                                   = 68 R/W (0b1000100)
    V_RTC_DBIAS20 (BLOCK1)                             BLOCK1 voltage of rtc dbias20                      = 144 R/W (0x90)
    V_DIG_DBIAS20 (BLOCK1)                             BLOCK1 voltage of digital dbias20                  = 130 R/W (0x82)
    DIG_DBIAS_HVT (BLOCK1)                             BLOCK1 digital dbias when hvt                      = 21 R/W (0b10101)
    THRES_HVT (BLOCK1)                                 BLOCK1 pvt threshold when hvt                      = 400 R/W (0b0110010000)
    TEMP_CALIB (BLOCK2)                                Temperature calibration data                       = -10.600000000000001 R/W (0b101101010)
    OCODE (BLOCK2)                                     ADC OCode                                          = 101 R/W (0x65)
    ADC1_INIT_CODE_ATTEN0 (BLOCK2)                     ADC1 init code at atten0                           = 442 R/W (0b0110111010)
    ADC1_INIT_CODE_ATTEN1 (BLOCK2)                     ADC1 init code at atten1                           = 588 R/W (0b1001001100)
    ADC1_INIT_CODE_ATTEN2 (BLOCK2)                     ADC1 init code at atten2                           = 612 R/W (0b1001100100)
    ADC1_INIT_CODE_ATTEN3 (BLOCK2)                     ADC1 init code at atten3                           = 735 R/W (0b1011011111)
    ADC1_CAL_VOL_ATTEN0 (BLOCK2)                       ADC1 calibration voltage at atten0                 = 535 R/W (0b1000010111)
    ADC1_CAL_VOL_ATTEN1 (BLOCK2)                       ADC1 calibration voltage at atten1                 = 31 R/W (0b0000011111)
    ADC1_CAL_VOL_ATTEN2 (BLOCK2)                       ADC1 calibration voltage at atten2                 = 533 R/W (0b1000010101)
    ADC1_CAL_VOL_ATTEN3 (BLOCK2)                       ADC1 calibration voltage at atten3                 = 567 R/W (0b1000110111)

    Config fuses:
    ERR_RST_ENABLE (BLOCK0)                            Use BLOCK0 to check error record registers         = with check R/W (0b1)
    BLOCK_USR_DATA (BLOCK3)                            User data
    = 00 00 00 00 00 00 00 01 1a c8 07 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 R/W

    Flash fuses:
    FLASH_CAP (BLOCK1)                                 Flash capacity                                     = 4M R/W (0b001)
    FLASH_TEMP (BLOCK1)                                Flash temperature                                  = 105C R/W (0b01)
    FLASH_VENDOR (BLOCK1)                              Flash vendor                                       = XMC R/W (0b001)

    Identity fuses:
    BLK_VERSION_MINOR (BLOCK1)                         BLK_VERSION_MINOR                                  = 3 R/W (0b011)
    WAFER_VERSION_MAJOR (BLOCK1)                       WAFER_VERSION_MAJOR                                = 1 R/W (0b01)
    OPTIONAL_UNIQUE_ID (BLOCK2)                        Optional unique 128-bit ID
    = 65 27 7c ca 5a 0c 48 02 6c b0 e5 a6 7d 94 30 f2 R/W
    BLK_VERSION_MAJOR (BLOCK2)                         BLK_VERSION_MAJOR of BLOCK2                        = With calibration R/W (0b01)

    Mac fuses:
    MAC (BLOCK1)                                       MAC address
    = 60:55:f9:f7:81:cc (OK) R/W

    User fuses:
    MODULE_VERSION (BLOCK3)                            Module version (56-63)                             = 1 R/W (0x01)
    DEVICE_ROLE (BLOCK3)                               Device role (64-66)                                = 2 R/W (0b010)
    SETTING_1 (BLOCK3)                                 Setting 1 (67-72)                                  = 3 R/W (0b000011)
    SETTING_2 (BLOCK3)                                 Setting 2 (73-77)                                  = 4 R/W (0b00100)
    CUSTOM_SECURE_VERSION (BLOCK3)                     Custom secure version (78-93)                      = 31 R/W (0x001f)
    ...

例（ダンプ）:

.. code-block:: text

    I (441) example: IDF_MONITOR_EXECUTE_ESPEFUSE_DUMP EFSR:esp32c3:100:AAAAAAAAAAAAAAAAAAAAAAAAAIAAAAAA:zIH3-VVgAAAAAAAAAAAAS8kmEVKwQgYB:ZSd8yloMSAJssOWmfZQw8lFbphuTZH574QcV3ggAAAA:AAAAAAAAAAEayAcAAAAAAAAAAAAAAAAAAAAAAAAAAAA:::::::::ydrNkQ

    --- Executing monitor command: espefuse --token EFSR:esp32c3:100:AAAAAAAAAAAAAAAAAAAAAAAAAIAAAAAA:zIH3-VVgAAAAAAAAAAAAS8kmEVKwQgYB:ZSd8yloMSAJssOWmfZQw8lFbphuTZH574QcV3ggAAAA:AAAAAAAAAAEayAcAAAAAAAAAAAAAAAAAAAAAAAAAAAA:::::::::ydrNkQ dump
    espefuse v5.1.0

    === Run "dump" command ===
    BLOCK0          (                ) [0 ] dump: 00000000 00000000 00000000 00000000 80000000 00000000
    MAC_SPI_8M_0    (BLOCK1          ) [1 ] dump: f9f781cc 00006055 00000000 4b000000 521126c9 010642b0
    BLOCK_SYS_DATA  (BLOCK2          ) [2 ] dump: ca7c2765 02480c5a a6e5b06c f230947d 1ba65b51 7b7e6493 de1507e1 00000008
    BLOCK_USR_DATA  (BLOCK3          ) [3 ] dump: 00000000 01000000 0007c81a 00000000 00000000 00000000 00000000 00000000
    BLOCK_KEY0      (BLOCK4          ) [4 ] dump: 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000
    BLOCK_KEY1      (BLOCK5          ) [5 ] dump: 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000
    BLOCK_KEY2      (BLOCK6          ) [6 ] dump: 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000
    BLOCK_KEY3      (BLOCK7          ) [7 ] dump: 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000
    BLOCK_KEY4      (BLOCK8          ) [8 ] dump: 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000
    BLOCK_KEY5      (BLOCK9          ) [9 ] dump: 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000
    BLOCK_SYS_DATA2 (BLOCK10         ) [10] dump: 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000

アプリケーションの例
--------------------

- :example:`system/efuse` は、{IDF_TARGET_NAME} で eFuse API を使う方法を示します。共通テーブルとカスタムテーブルのフィールドに対する読み書きと、デバッグのための仮想 eFuse の使い方を説明します。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/efuse.html>`_
