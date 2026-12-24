API ドキュメントのテンプレート
==============================

:link_to_translation:`en:[English]`

.. note::

    *手順*

    1. API を文書化するテンプレートとして、このファイル (:idf_file:`docs/en/api-reference/template.rst`) を使います。
    2. ファイル名を、文書化する API を表すヘッダーファイルの名前に変えます。
    3. ``..include::`` を使い、API フォルダにある説明のファイルを取り込みます。

        * README.rst
        * example.rst
        * ...

    4. 必要なら、このファイルへ直接説明を書きます。
    5. 終わったら、この手順のような説明と、不要な見出しをすべて削除します。

概要
----

.. note::

    *手順*

    1. この API をどこで、どのように使えるかの概要を書きます。
    2. 該当する場合は、特定の関数の機能を示すコードスニペットを入れます。
    3. 節を区別するには、次の `見出しレベル <https://www.sphinx-doc.org/en/master/usage/restructuredtext/basics.html#sections>`_ を使います。

        * 部には、上線付きの ``#``
        * 章には、上線付きの ``*``
        * 節には ``=``
        * 小節には ``-``
        * 小小節には ``^``
        * 段落には ``"``

アプリケーション例
------------------

.. note::

    *手順*

    1. この API の機能を示す、実用的な例を 1 つ以上用意します。
    2. 各例は、``esp-idf/examples/`` フォルダにあるプロジェクトの形に従います。
    3. 例をこのフォルダに置き、``README.md`` ファイルを追加します。
    4. ``README.md`` に、示す機能の概要を書きます。
    5. 概要が良ければ、読者はソースコードを開かなくても例の動作を理解できます。
    6. 例の複雑さに応じて、コードの説明を部分に分け、各部分の機能の概要を書きます。
    7. 該当する場合は、フロー図とアプリケーション出力のスクリーンショットを入れます。
    8. 最後に、この節へ各例の要約と、``esp-idf/examples/`` の対応フォルダへのリンクを追加します。

API リファレンス
----------------

.. highlight:: none

.. note::

    *手順*

    1. ESP-IDF リポジトリは、:doc:`Doxygen がヘッダーファイルから取り出すコードマークアップ <../contribute/documenting-code>` を使い、API リファレンスのドキュメントを自動更新します。

    2. 更新はドキュメントのビルドのたびに行われ、:idf_file:`docs/doxygen/Doxyfile` の ``INPUT`` 文に列挙されたすべてのヘッダーファイルに対して Sphinx 拡張 ``esp_extensions/run_doxygen.py`` を呼び出します。

    3. ``INPUT`` 文の各行 （``##`` で始まるコメント以外） には、対応する ``*.inc`` ファイルの生成に使うヘッダーファイル ``*.h`` へのパスがあります。::

        ##
        ## Wi-Fi - API Reference
        ##
        ../components/esp32/include/esp_wifi.h \
        ../components/esp32/include/esp_smartconfig.h \

    4. ヘッダーを展開するとき、``sdkconfig.h`` でデフォルト定義されるマクロと、SoC 固有の ``include/soc/*_caps.h`` ヘッダーで定義されるマクロも展開されます。これにより、``IDF_TARGET`` の値に応じてヘッダーが内容を含めたり除外したりできます。

    5. ``*.inc`` ファイルには、ドキュメントのビルドのたびに自動生成される API メンバーの整形済みリファレンスがあります。すべての ``*.inc`` ファイルは Sphinx の ``_build`` ディレクトリに置かれます。たとえば ``esp_wifi.h`` について生成されるディレクティブを見るには、``python gen-dxd.py esp32/include/esp_wifi.h`` を実行します。

    6. ``*.inc`` ファイルの内容をドキュメントに出すには、次のように取り込みます。::

       .. include-build-file:: inc/esp_wifi.inc

       例は :idf_file:`docs/en/api-reference/network/esp_wifi.rst` を参照してください。

    7. 必要なら、``*.inc`` ファイルを使う代わりに、独自の方法で API を説明しても構いません。例は :idf_file:`docs/en/api-reference/storage/fatfs.rst` を参照してください。

       よく使う ``.. doxygen...::`` ディレクティブは次のとおりです。

        * 関数 - ``.. doxygenfunction:: name_of_function``
        * 共用体 -``.. doxygenunion:: name_of_union``
        * 構造体 -``.. doxygenstruct:: name_of_structure`` と ``:members:``
        * マクロ - ``.. doxygendefine:: name_of_define``
        * 型定義 - ``.. doxygentypedef:: name_of_type``
        * 列挙 - ``.. doxygenenum:: name_of_enumeration``

       追加情報は `Breathe のドキュメント <https://breathe.readthedocs.io/en/latest/directives.html>`_ を参照してください。

       ヘッダーファイルへのリンクを出すには、`link custom role` ディレクティブを次のように使います。::

       * :component_file:`path_to/header_file.h`

    8. いずれの場合も、API リファレンスを生成するには、文書化する ``*.h`` ヘッダーへのパスで :idf_file:`docs/doxygen/Doxyfile` を更新する必要があります。

    9. 変更をコミットし、ドキュメントをビルドしたら、この節がどのように描画されたかを確認します。必要なら、対応するヘッダーファイルの :doc:`注釈を直します <../contribute/documenting-code>`。
