リンカスクリプトの生成
========================

:link_to_translation:`en:[English]`

概要
--------

コードとデータを配置できる :ref:`メモリ領域 <memory-layout>` はいくつかあります。コードと読み取り専用データは既定でフラッシュに、書き込み可能なデータは RAM になど配置されます。ただし、これらの既定配置を変更する必要がある場合もあります。

たとえば、次を配置する必要があるかもしれません。

.. list::

    * パフォーマンス上の理由でクリティカルなコードを RAM に。
    * キャッシュ無効時にも実行できるよう、実行可能コードを IRAM に。
    :Esp_ROM_SUPPORT_DEEP_SLEEP_WAKEUP_STUB: * ウェイクスタブ用に RTC メモリにコード。
    :SOC_ULP_SUPPORTED: * ULP コプロセッサ用に RTC メモリにコード。

リンカスクリプト生成機構を使うと、ESP-IDF 内でコンポーネント単位にこれらの配置を指定できます。コンポーネントはシンボル、オブジェクト、またはアーカイブ全体をどこに置きたいかの情報を提示します。ビルド時にコンポーネントが提示した情報が収集・解析・処理され、生成された配置ルールが app のリンクに使われます。

クイックスタート
----------------

この節では、コード／データを RAM や RTC メモリへ素早く配置する手順を示します。これらは ESP-IDF が標準で提供する配置です。

このガイドでは、次の構成を想定します::

    components
    └── my_component
        ├── CMakeLists.txt
        ├── Kconfig
        ├── src/
        │   ├── my_src1.c
        │   ├── my_src2.c
        │   └── my_src3.c
        └── my_linker_fragment_file.lf

- ビルド時にライブラリ ``libmy_component.a`` としてアーカイブされる ``my_component`` というコンポーネント
- ライブラリ下にアーカイブされる 3 つのソースファイル ``my_src1.c``、``my_src2.c``、``my_src3.c``。それぞれ ``my_src1.o``、``my_src2.o``、``my_src3.o`` としてコンパイルされる
- ``my_src1.o`` では関数 ``my_function1`` が定義され、``my_src2.o`` では関数 ``my_function2`` が定義される
- ``my_component`` の Kconfig にブール型の ``PERFORMANCE_MODE`` （y/n） と整数型の ``PERFORMANCE_LEVEL`` （範囲 0〜3） がある

リンカフラグメントファイルの作成と指定
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

まずリンカフラグメントファイルを作成する必要があります。リンカフラグメントファイルは、希望する配置を書き込む ``.lf`` 拡張子のテキストファイルです。作成後、ビルドシステムへ提示します。ESP-IDF がサポートするビルドシステム向けの手順は次のとおりです。

コンポーネントの ``CMakeLists.txt`` で、``idf_component_register`` 呼び出しに引数 ``LDFRAGMENTS`` を指定します。``LDFRAGMENTS`` の値は、作成したリンカフラグメントファイルへの絶対パス、またはコンポーネントディレクトリからの相対パスにできます。

.. code-block:: cmake

    # file paths relative to CMakeLists.txt
    idf_component_register(...
                           LDFRAGMENTS "path/to/linker_fragment_file.lf" "path/to/another_linker_fragment_file.lf"
                           ...
                           )


配置の指定
^^^^^^^^^^^^^^^^^^^^^

次の粒度で配置を指定できます。

    - オブジェクトファイル （``.obj`` または ``.o`` ファイル）
    - シンボル （関数／変数）
    - アーカイブ （``.a`` ファイル）

.. _ldgen-placing-object-files :

オブジェクトファイルの配置
""""""""""""""""""""""""""

``my_src1.o`` 全体がパフォーマンス上クリティカルであるとし、RAM に置きたいとします。一方 ``my_src2.o`` 全体にはディープスリープ復帰後に必要なシンボルが含まれるため、RTC メモリに置く必要があります。

リンカフラグメントファイルには次のように書けます。

.. code-block:: none

    [mapping:my_component]
    archive: libmy_component.a
    entries:
        my_src1 (noflash)     # places all my_src1 code/read-only data under IRAM/DRAM
        my_src2 (rtc)         # places all my_src2 code/ data and read-only data under RTC fast memory/RTC slow memory

``my_src3.o`` はどうなるか。指定がないため、``my_src3.o`` には既定の配置が使われます。既定配置の詳細は :ref:`こちら <ldgen-default-placements>`。

シンボルの配置
""""""""""""""""

例を続けると、``object1.o`` で定義された関数のうち ``my_function1`` だけがクリティカルで、``object2.o`` では ``my_function2`` だけがチップのディープスリープ復帰後に実行される必要があるとします。次のように書けます。

.. code-block:: none

    [mapping:my_component]
    archive: libmy_component.a
    entries:
        my_src1:my_function1 (noflash)
        my_src2:my_function2 (rtc)

``my_src1.o`` と ``my_src2.o`` の残りの関数および ``object3.o`` 全体には既定配置が使われます。データの配置も同様に、関数名の代わりに変数名を書けます::

       my_src1:my_variable (noflash)

.. warning::

    シンボル粒度でのコード／データ配置には :ref:`制限<ldgen-symbol-granularity-placements>` があります。配置を確実にするには、関連するコードとデータをソースファイルにまとめ、:ref:`オブジェクト粒度の配置<ldgen-placing-object-files>` を使う方法もあります。

アーカイブ全体の配置
"""""""""""""""""""""""

この例では、コンポーネントアーカイブ全体を RAM に置く必要があるとします。次のように書けます。

.. code-block:: none

    [mapping:my_component]
    archive: libmy_component.a
    entries:
        * (noflash)

同様に、コンポーネント全体を RTC メモリに置く場合は次のとおりです。

.. code-block:: none

    [mapping:my_component]
    archive: libmy_component.a
    entries:
        * (rtc)


.. _ldgen-conditional-placements:

設定に依存する配置
""""""""""""""""""""""""""""""""""

特定の条件が真のときだけコンポーネントライブラリ全体に特別な配置を適用したい場合があります。たとえば ``CONFIG_PERFORMANCE_MODE == y`` のときです。次のように書けます。

.. code-block:: none

    [mapping:my_component]
    archive: libmy_component.a
    entries:
        if PERFORMANCE_MODE = y:
            * (noflash)
        else:
            * (default)

より複雑な設定依存の配置として、``CONFIG_PERFORMANCE_LEVEL == 1`` のときは ``object1.o`` のみ RAM、``CONFIG_PERFORMANCE_LEVEL == 2`` のときは ``object1.o`` と ``object2.o``、``CONFIG_PERFORMANCE_LEVEL == 3`` のときはアーカイブ内のすべてのオブジェクトファイルを RAM に置きたいとします。これらがすべて偽のときはライブラリ全体を RTC メモリに置きます。このシナリオはやや不自然ですが、次のように書けます。

.. code-block:: none

    [mapping:my_component]
    archive: libmy_component.a
    entries:
        if PERFORMANCE_LEVEL = 1:
            my_src1 (noflash)
        elif PERFORMANCE_LEVEL = 2:
            my_src1 (noflash)
            my_src2 (noflash)
        elif PERFORMANCE_LEVEL = 3:
            my_src1 (noflash)
            my_src2 (noflash)
            my_src3 (noflash)
        else:
            * (rtc)

条件判定のネストも可能です。次は上のスニペットと等価です。

.. code-block:: none

    [mapping:my_component]
    archive: libmy_component.a
    entries:
        if PERFORMANCE_LEVEL <= 3 && PERFORMANCE_LEVEL > 0:
            if PERFORMANCE_LEVEL >= 1:
                object1 (noflash)
                if PERFORMANCE_LEVEL >= 2:
                    object2 (noflash)
                    if PERFORMANCE_LEVEL >= 3:
                        object2 (noflash)
        else:
            * (rtc)

.. _ldgen-default-placements:

``default`` 配置
^^^^^^^^^^^^^^^^^^^^^^^^^^^

ここまで、配置ルール ``rtc`` と ``noflash`` が指定されない場合のフォールバックとして「既定配置」が言及されてきました。トークン ``noflash`` や ``rtc`` は単なるキーワードではなく、:ref:`スキーム <ldgen-scheme-fragment>` と呼ばれるエンティティであることに注意してください。

``rtc`` や ``noflash`` と同様に、既定の配置ルールを定義する ``default`` スキームが存在します。名前のとおり、コードとデータが通常置かれる場所、つまりコード／定数はフラッシュ、変数は RAM などです。既定スキームの詳細は :ref:`こちら <ldgen-default-scheme>`。

.. note::

    リンカスクリプト生成機構を使う ESP-IDF コンポーネントの例は、:component_file:`freertos/CMakeLists.txt` を参照してください。``freertos`` はパフォーマンス上の理由でオブジェクトファイルを命令 RAM に配置するためにこれを使っています。

これでクイックスタートは終わりです。以下では機構の内部をもう少し詳しく説明します。カスタム配置の作成や既定動作の変更に役立つ節です。

リンカスクリプト生成の内部
----------------------------------

リンクは C/C++ ソースを実行ファイルにするプロセスの最終段階です。ツールチェーンのリンカが実行し、コード／データの配置などを指定するリンカスクリプトを受け取ります。リンカスクリプト生成機構でもこのプロセスは同じですが、リンカへ渡すリンカスクリプトは次から動的に生成されます。 （1）収集した :ref:`リンカフラグメントファイル <ldgen-linker-fragment-files>` と （2）:ref:`リンカスクリプトテンプレート <ldgen-linker-script-template>`。

.. note::

    リンカスクリプト生成機構を実装するツールは :idf:`tools/ldgen` 以下にあります。

.. _ldgen-linker-fragment-files :

リンカフラグメントファイル
^^^^^^^^^^^^^^^^^^^^^^^^^^

クイックスタートで述べたとおり、フラグメントファイルは希望する配置を含む ``.lf`` 拡張子の単純なテキストファイルです。しかしこれはフラグメントファイルの内容の簡略説明です。実際に含まれるのは「フラグメント」です。フラグメントは情報の断片を含み、それらを組み合わせると、オブジェクトファイルのセクションを出力バイナリのどこに置くかを示す配置ルールになります。フラグメントには 3 種類あります。:ref:`sections <ldgen-sections-fragment>`、:ref:`scheme <ldgen-scheme-fragment>`、:ref:`mapping <ldgen-mapping-fragment>`。

文法
"""""""

3 種類のフラグメントは共通の文法を共有します。

.. code-block:: none

    [type:name]
    key: value
    key:
        value
        value
        value
        ...

- type: フラグメントの種類。``sections``、``scheme``、``mapping`` のいずれか。
- name: フラグメント名。指定したフラグメント種類内で一意である必要があります。
- key, value: フラグメントの内容。フラグメント種類ごとにサポートするキーとキー値の文法が異なる場合があります。

    - :ref:`sections <ldgen-sections-fragment>` と :ref:`scheme <ldgen-scheme-fragment>` でサポートされるキーは ``entries`` のみ
    - :ref:`mappings <ldgen-mapping-fragment>` では ``archive`` と ``entries`` の両方をサポート

.. note::

    同じ種類・同じ名前のフラグメントが複数見つかった場合は例外がスローされます。

.. note::

    フラグメント名とキーに使える文字は英数字とアンダースコアのみです。

.. _ldgen-condition-checking :

**条件判定**

条件判定により、リンカスクリプト生成を設定を意識したものにできます。設定値を含む式が真か偽かに応じて、キーに対する特定の値セットを使えます。評価には kconfiglib パッケージの ``eval_string`` を使い、その構文と制限に従います。サポートされる演算子は次のとおりです。

    - 比較
        - LessThan ``<``
        - LessThanOrEqualTo ``<=``
        - MoreThan ``>``
        - MoreThanOrEqualTo ``>=``
        - Equal ``=``
        - NotEqual ``!=``
    - 論理
        - Or ``||``
        - And ``&&``
        - Negation ``!``
    - グループ化
        - Parenthesis ``()``

条件判定は、他言語の ``if...elseif/elif...else`` ブロックと同様に振る舞います。キー値とフラグメント全体の両方で条件判定が可能です。次の 2 つのサンプルフラグメントは等価です。

.. code-block:: none

    # Value for keys is dependent on config
    [type:name]
    key_1:
        if CONDITION = y:
            value_1
        else:
            value_2
    key_2:
        if CONDITION = y:
            value_a
        else:
            value_b

.. code-block:: none

    # Entire fragment definition is dependent on config
    if CONDITION = y:
        [type:name]
        key_1:
            value_1
        key_2:
            value_a
    else:
        [type:name]
        key_1:
            value_2
        key_2:
            value_b

**コメント**

リンカフラグメントファイルのコメントは ``#`` で始まります。他言語と同様、説明やドキュメントに使われ、処理時は無視されます。

種類
"""""

.. _ldgen-sections-fragment :

**Sections**

Sections フラグメントは、GCC コンパイラが出力するオブジェクトファイルセクションの一覧を定義します。既定のセクション （``.text``、``.data`` など） でも、``__attribute__`` キーワードによるユーザー定義セクションでも構いません。

オプションの ``+`` は、リストにそのセクションを含めるとともに、それで始まるセクションも含めることを示します。両方を明示的に列挙するよりこちらが推奨です。

.. code-block:: none

    [sections:name]
    entries:
        .section+
        .section
        ...

例:

.. code-block:: none

    # Non-preferred
    [sections:text]
    entries:
        .text
        .text.*
        .literal
        .literal.*

    # Preferred, equivalent to the one above
    [sections:text]
    entries:
        .text+              # means .text and .text.*
        .literal+           # means .literal and .literal.*

.. _ldgen-scheme-fragment :

**Scheme**

Scheme フラグメントは、sections フラグメントが割り当てられる ``target`` を定義します。

.. code-block:: none

    [scheme:name]
    entries:
        sections -> target
        sections -> target
        ...

例:

.. code-block:: none

    [scheme:noflash]
    entries:
        text -> iram0_text          # the entries under the sections fragment named text will go to iram0_text
        rodata -> dram0_data        # the entries under the sections fragment named rodata will go to dram0_data

.. _ldgen-default-scheme:

``default`` スキーム

``default`` という名前の特別なスキームが存在します。このスキームは特別で、そのエントリから包括的な配置ルールが生成されるためです。つまり、エントリが ``text -> flash_text`` なら、``flash_text`` ターゲット向けの配置ルールが生成されます。

.. code-block:: none

    *(.literal .literal.* .text .text.*)

これらの包括ルールは、マッピングが指定されなかったものへのフォールバックルールとして機能します。


``default scheme`` は :component_file:`esp_system/app.lf` で定義されています。クイックスタートで参照した組み込みスキームの ``noflash`` と ``rtc`` もこのファイルで定義されています。


.. _ldgen-mapping-fragment :

**Mapping**

Mapping フラグメントは、マップ可能なエンティティ、すなわちオブジェクトファイル、関数名、変数名、アーカイブに使う scheme フラグメントを定義します。

.. code-block:: none

    [mapping:name]
    archive: archive                # output archive file name, as built (i.e., libxxx.a)
    entries:
        object:symbol (scheme)      # symbol granularity
        object (scheme)             # object granularity
        * (scheme)                  # archive granularity

配置の粒度には 3 レベルあります。

    - symbol: オブジェクトファイル名とシンボル名を指定。シンボル名は関数名または変数名。
    - object: オブジェクトファイル名のみ指定。
    - archive: ``*`` を指定。アーカイブ下のすべてのオブジェクトファイルの省略記法。

エントリの意味を理解するため、オブジェクト粒度の配置例を展開します。

.. code-block:: none

    object (scheme)

scheme フラグメントのエントリ定義から展開すると次のようになります。

.. code-block:: none

    object (sections -> target,
            sections -> target,
            ...)

sections フラグメントをエントリ定義付きで展開すると:

.. code-block:: none

    object (.section,      # given this object file
            .section,      # put its sections listed here at this
            ... -> target, # target

            .section,
            .section,      # same should be done for these sections
            ... -> target,

            ...)           # and so on

例:

.. code-block:: none

    [mapping:map]
    archive: libfreertos.a
    entries:
        * (noflash)

エンティティとスキームに加え、エントリにフラグも指定できます。次のフラグがサポートされています （注: <> = 引数名、[] = 省略可能）。

1. ALIGN(<alignment>[, pre, post])

    ``alignment`` で指定した量だけ配置をアラインします。次を生成します。

.. code-block::none

    . = ALIGN(<alignment>)

    mapping フラグメントエントリから生成された入力セクション記述の前および／または後 （``pre``、``post``、または両方の指定による） に配置されます。``pre`` も ``post`` も指定しない場合、アラインメントコマンドは入力セクション記述の前に生成されます。順序に依存します。

2. SORT([<sort_by_first>, <sort_by_second>])

    入力セクション記述に ``SORT_BY_NAME``、``SORT_BY_ALIGNMENT``、``SORT_BY_INIT_PRIORITY`` または ``SORT`` を出力します。

    ``sort_by_first`` と ``sort_by_second`` に指定できる値は ``name``、``alignment``、``init_priority`` です。

    両方とも未指定の場合、入力セクションは名前でソートされます。両方指定した場合、ネストしたソートは https://sourceware.org/binutils/docs/ld/Input-Section-Wildcards.html で説明されるルールに従います。

3. KEEP()

    入力セクション記述を KEEP コマンドで囲み、リンカが配置を破棄するのを防ぎます。詳細は https://sourceware.org/binutils/docs/ld/Input-Section-Keep.html を参照してください。

4.SURROUND(<name>)

    配置の前後にシンボルを生成します。生成されるシンボル名は ``_<name>_start`` と ``_<name>_end`` です。たとえば ``name`` == sym1 の場合、

.. code-block::none

    _sym1_start = ABSOLUTE(.)
    ...
    _sym2_end = ABSOLUTE(.)

    これらのシンボルは C/C++ コードから参照できます。順序に依存します。

フラグを追加するときは、スキーム内の特定の ``section -> target`` を指定する必要があります。複数の ``section -> target`` にはカンマで区切ります。例:

.. code-block:: none

    # Notes:
    # A. semicolon after entity-scheme
    # B. comma before section2 -> target2
    # C. section1 -> target1 and section2 -> target2 should be defined in entries of scheme1
    entity1 (scheme1);
        section1 -> target1 KEEP() ALIGN(4, pre, post),
        section2 -> target2 SURROUND(sym) ALIGN(4, post) SORT()

まとめると、たとえば次の mapping フラグメントは、

.. code-block:: none

    [mapping:name]
    archive: lib1.a
    entries:
        obj1 (noflash);
            rodata -> dram0_data KEEP() SORT() ALIGN(8) SURROUND(my_sym)

リンカスクリプト上で次の出力を生成します。

.. code-block:: none

    . = ALIGN(8)
    _my_sym_start = ABSOLUTE(.)
    KEEP(lib1.a:obj1.*( SORT(.rodata) SORT(.rodata.*) ))
    _my_sym_end = ABSOLUTE(.)

フラグの説明で述べたとおり、ALIGN と SURROUND は順序に依存します。したがって、同じ mapping フラグメントでこれら 2 つを入れ替えると、代わりに次が生成されます。

.. code-block:: none

    _my_sym_start = ABSOLUTE(.)
    . = ALIGN(8)
    KEEP(lib1.a:obj1.*( SORT(.rodata) SORT(.rodata.*) ))
    _my_sym_end = ABSOLUTE(.)

.. _ldgen-symbol-granularity-placements :

シンボル粒度の配置について
""""""""""""""""""""""""""""""""

シンボル粒度の配置は、コンパイラフラグ ``-ffunction-sections`` と ``-ffdata-sections`` により可能です。ESP-IDF は既定でこれらのフラグ付きでコンパイルします。
ユーザーがこれらのフラグを外すと、シンボル粒度の配置は機能しません。さらに、フラグがあっても、コンパイラが出力するセクションへの依存により留意すべき制限が残ります。

たとえば ``-ffunction-sections`` では、各関数ごとに別セクションが出力され、セクション名は ``.text.{func_name}`` や ``.literal.{func_name}`` のように予測可能に構成されます。関数内の文字列リテラルはプール化されたセクション名や生成されたセクション名に入るため、この限りではありません。

``-fdata-sections`` では、グローバルスコープのデータについてコンパイラは ``.data.{var_name}``、``.rodata.{var_name}``、``.bss.{var_name}`` のいずれかを予測可能に出力するため、これらには ``Type I`` マッピングエントリが使えます。
一方、関数スコープで宣言された static データでは、生成されるセクション名は変数名と他情報をマングルした結果になるため、この限りではありません。

.. _ldgen-linker-script-template :

リンカスクリプトテンプレート
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

リンカスクリプトテンプレートは、生成された配置ルールを埋め込む骨組みです。通常のリンカスクリプトですが、生成された配置ルールを置く位置を示す特別なマーカー構文があります。

``target`` トークンで収集された配置ルールを参照するには、次の構文を使います。

.. only:: SOC_MEM_NON_CONTIGUOUS_SRAM

    .. code-block:: none

        arrays[target]      /* refers to objects under the SURROUND keyword */
        mapping[target]     /* refers to all other data */

.. only:: not SOC_MEM_NON_CONTIGUOUS_SRAM

    .. code-block:: none

        mapping[target]

例:

以下はリンカスクリプトテンプレートの抜粋例です。出力セクション ``.iram0.text`` を定義し、内部にターゲット ``iram0_text`` を参照するマーカーがあります。

.. only:: SOC_MEM_NON_CONTIGUOUS_SRAM

    .. code-block:: none

        .iram0.text :
        {
            /* Code marked as running out of IRAM */
            _iram_text_start = ABSOLUTE(.);

            /* Markers referencing iram0_text */
            arrays[iram0_text]
            mapping[iram0_text]

            _iram_text_end = ABSOLUTE(.);
        } > iram0_0_seg

.. only:: not SOC_MEM_NON_CONTIGUOUS_SRAM

    .. code-block:: none

        .iram0.text :
        {
            /* Code marked as running out of IRAM */
            _iram_text_start = ABSOLUTE(.);

            /* Marker referencing iram0_text */
            mapping[iram0_text]

            _iram_text_end = ABSOLUTE(.);
        } > iram0_0_seg

ジェネレータが次のフラグメント定義を収集したとします。

.. code-block:: none

    [sections:text]
        .text+
        .literal+

    [sections:iram]
        .iram1+

    [scheme:default]
    entries:
        text -> flash_text
        iram -> iram0_text

    [scheme:noflash]
    entries:
        text -> iram0_text

    [mapping:freertos]
    archive: libfreertos.a
    entries:
        * (noflash)

生成されたリンカスクリプトの対応する抜粋は次のとおりです。

.. code-block:: c

    .iram0.text :
    {
        /* Code marked as running out of IRAM */
        _iram_text_start = ABSOLUTE(.);

        /* Placement rules generated from the processed fragments, placed where the marker was in the template */
        *(.iram1 .iram1.*)
        *libfreertos.a:(.literal .text .literal.* .text.*)

        _iram_text_end = ABSOLUTE(.);
    } > iram0_0_seg

``*libfreertos.a:(.literal .text .literal.* .text.*)``

    ``freertos`` mapping フラグメントのエントリ ``* (noflash)`` から生成されたルールです。アーカイブ ``libfreertos.a`` 下のすべてのオブジェクトファイルの ``text`` セクションはターゲット ``iram0_text`` （``noflash`` スキームに従い） に収集され、テンプレート内でマーカーが ``iram0_text`` を参照する位置に配置されます。

``*(.iram1 .iram1.*)``

    既定スキームのエントリ ``iram -> iram0_text`` から生成されたルールです。既定スキームが ``iram -> iram0_text`` エントリを指定しているため、マーカーが ``iram0_text`` を参照する場所に配置されます。既定スキームから生成されたルールであるため、同じターゲット名で収集された他のルールより先に来ます。

    現在使用しているリンカスクリプトテンプレートは :component_file:`esp_system/ld/{IDF_TARGET_PATH_NAME}/sections.ld.in` です。生成される出力スクリプト ``sections.ld`` はビルドディレクトリに出力されます。
