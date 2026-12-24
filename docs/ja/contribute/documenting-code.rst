コードのドキュメント化
======================

:link_to_translation:`en:[English]`

この説明の目的は、`espressif/esp-idf`_ リポジトリで使われているドキュメントスタイルと、新しいドキュメントの追加方法を手短にまとめることです。

はじめに
--------

このリポジトリのコードをドキュメント化するときは、`Doxygen のスタイル <https://www.doxygen.nl/manual/docblocks.html#specialblock>`_ に従ってください。標準のコメントブロックへ、たとえば ``@param`` のような特別なコマンドを挿入することで行います。例: ::

    /**
     * @param ratio this is oxygen to air ratio
     */

Doxygen はコードを解析し、コマンドとその後に続くテキストを抽出し、そこからドキュメントを構築できます。

関数のドキュメントを含む典型的なコメントブロックは、次のようになります。

.. image:: ../../_static/doc-code-documentation-inline.png
    :align: center
    :alt: インラインのコードドキュメントの例

Doxygen はいくつかの書式スタイルをサポートしています。また、ドキュメントに含める詳細のレベルについて大きな柔軟性があります。利用できる機能に慣れるには、情報量が多く、よく整理された `Doxygen Manual <https://www.doxygen.nl/manual/index.html>`_ を確認してください。


なぜ Doxygen が必要なのか
-------------------------

最終的な目標は、すべてのコードが一貫してドキュメント化されていることを保証し、コードが変わったときに `Sphinx`_ や `Breathe`_ のようなツールを使って API ドキュメントの準備と自動更新を助けられるようにすることです。

これらのツールを使うと、上のコード片は次のように描画されます。

.. image:: ../../_static/doc-code-documentation-rendered.png
    :align: center
    :alt: 描画後のインラインコードの例


やってみよう
------------

このリポジトリ向けにコードを書くときは、次のガイドラインに従ってください。

1. 関数、構造体、typedef 、列挙型、マクロなど、コードのすべての構成要素をドキュメント化してください。ほかの人がコードを読むときにドキュメント化されていてほしいと思うのと同じように、ドキュメント化する項目の目的、機能、制限について十分な情報を提供してください。

2. 関数のドキュメントは、その関数が何をするかを説明するべきです。入力パラメータを受け取り、何らかの値を返す場合は、それらをすべて説明するべきです。

3. パラメータの前にデータ型を付けたり、空白以外の文字を付けたりしないでください。すべての空白と改行は 1 つの空白に圧縮されます。行を折り返したい場合は、2 回改行してください。

    .. image:: ../../_static/doc-code-function.png
        :align: center
        :alt: インラインでドキュメント化し、描画した関数の例

4. 関数の入力が void であるか、値を返さない場合は、``@param`` または ``@return`` を省略してください。

    .. image:: ../../_static/doc-code-void-function.png
        :align: center
        :alt: インラインでドキュメント化し、描画した void 関数の例

5. ``define`` と、``struct`` または ``enum`` のメンバーをドキュメント化するときは、各メンバーの後ろに次のような専用のコメントを置いてください。

    .. image:: ../../_static/doc-code-member.png
        :align: center
        :alt: インラインでドキュメント化し、描画したメンバーの例

6. 整ったリストを提供するには、コマンドのあとで改行してください （下の例の ``@return`` のように）。 ::

    *
    * @return
    *    - ESP_OK if erase operation was successful
    *    - ESP_ERR_NVS_INVALID_HANDLE if handle has been closed or is NULL
    *    - ESP_ERR_NVS_READ_ONLY if handle was opened as read only
    *    - ESP_ERR_NVS_NOT_FOUND if the requested key does not exist
    *    - other error codes from the underlying storage driver
    *

7. ドキュメント化するヘッダーファイル、またはライブラリを構成するファイル群の機能の概要は、同じディレクトリの別の ``README.rst`` ファイルに置いてください。このディレクトリに異なる API のヘッダーファイルがある場合は、ファイル名を ``apiname-readme.rst`` にしてください。


もう一歩進める
--------------

ドキュメントをさらに良くし、読者と書き手にとってより有用にするためのヒントをいくつか挙げます。

コードを書くときは、次のガイドラインに従ってください。

1. 実装を示すコード断片を追加してください。そのためには、断片を ``@code{c}`` コマンドと ``@endcode`` コマンドで囲みます。 ::

    *
    * @code{c}
    * // Example of using nvs_get_i32:
    * int32_t max_buffer_size = 4096; // default value
    * esp_err_t err = nvs_get_i32(my_handle, "max_buffer_size", &max_buffer_size);
    * assert(err == ESP_OK || err == ESP_ERR_NVS_NOT_FOUND);
    * // if ESP_ERR_NVS_NOT_FOUND was returned, max_buffer_size will still
    * // have its default value.
    * @endcode
    *

   コード断片は、それが説明する関数のコメントブロックの中に入れてください。

2. 重要な情報を強調するには、コマンド ``@attention`` または ``@note`` を使ってください。 ::

    *
    * @attention
    *     1. This API only impact WIFI_MODE_STA or WIFI_MODE_APSTA mode
    *     2. If the ESP32 is connected to an AP, call esp_wifi_disconnect to disconnect.
    *

   上の例は、番号付きリストの使い方も示しています。

3. 似た関数のグループに共通の説明を付けるには、それらを ``/**@{*/`` マークアップコマンドと ``/**@}*/`` マークアップコマンドで囲んでください。 ::

    /**@{*/
    /**
     * @brief common description of similar functions
     *
     */
    void  first_similar_function (void);
    void second_similar_function (void);
    /**@}*/

   実際の例は :component_file:`nvs_flash/include/nvs.h` を参照してください。

4. さらに進めて、繰り返しの define や列挙のような一部のコードを省略したい場合もあります。その場合は、コードを ``/** @cond */`` コマンドと ``/** @endcond */`` コマンドで囲んでください。このような実装の例は :component_file:`esp_driver_gpio/include/driver/gpio.h` にあります。

5. ドキュメントをさらに読みやすくするために markdown を使ってください。見出し、リンク、表などを追加できます。 ::

    *
    * [{IDF_TARGET_NAME} Technical Reference Manual]({IDF_TARGET_TRM_EN_URL})
    *

.. note::

    コード断片、注記、リンクなどは、ドキュメント化されたオブジェクトのいずれかに関連付けられたコメントブロックに囲まれていない場合、ドキュメントには現れません。

6. 説明とともに、1 つ以上の完全なコード例を用意してください。説明は、:idf:`examples` ディレクトリの特定のフォルダにある別ファイル ``README.md`` に置いてください。

ドキュメント形式の標準化
------------------------

テキストについては、整った Markdown (.md) または reST (.rst) ドキュメントを提供するため、次のガイドラインに従ってください。

1. 1 つの段落は 1 行で書いてください。下のように行を折り返さないでください。読みやすさのために行を折り返すのは、コードを書くときにだけ適しています。テキストを読みやすくするには、段落を分けるために空行を置くことを勧めます。

    .. figure:: ../../_static/doc-format1-recommend.png
        :align: center
        :scale: 20%
        :alt: 1 段落を 1 行で書く - 推奨 （クリックして拡大）

        1 段落を 1 行で書く （クリックして拡大）

    .. figure:: ../../_static/doc-format2-notrecommend.png
        :align: center
        :scale: 20%
        :alt: 1 段落を 1 行で書く - 非推奨 （クリックして拡大）

        同じ段落の中で改行しない （クリックして拡大）

2. 下のように、CN と EN のドキュメントの行番号を一致させてください。この方法の利点は、書き手と翻訳者の両方の時間を節約できることです。二言語を扱わない書き手がテキストを更新する必要があるとき、対応する CN または EN のドキュメントの同じ行だけを更新すれば済みます。翻訳者にとっては、ドキュメントが英語で更新された場合、あとで対応する CN のドキュメントのどこを更新すればよいかをすぐに見つけられます。さらに、EN と CN のドキュメントの総行数を比べることで、CN 版が EN 版より遅れているかどうかをすぐに調べられます。

    .. figure:: ../../_static/doc-format3-recommend.png
        :align: center
        :scale: 40%
        :alt: EN と CN のファイルの行番号を一致させる （クリックして拡大）

        EN と CN のドキュメントの行番号を一致させる （クリックして拡大）

ドキュメントのビルド
--------------------

ドキュメントをビルドするには、まず依存関係をインストールします。

1. `Doxygen <https://www.doxygen.nl/manual/install.html>`_ をインストールします。
2. ``./install.sh`` を実行して、必要な `ツール <https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/linux-macos-setup.html#step-3-set-up-the-tools>`_ をすでにセットアップしている可能性が高いです。ドキュメントのビルドを有効にするには、次を実行する必要があります。

    .. code-block:: bash

        ./install.sh --enable-docs

    この操作で ``esp-docs`` Python パッケージがインストールされます。このパッケージは `Sphinx <https://www.sphinx-doc.org/>`_ のラッパーであり、ESP-IDF ドキュメントのビルドに必要です。

依存関係をインストールしたら、``docs`` フォルダへ移動し、次を実行してドキュメントをビルドします。

.. code-block:: bash

    build-docs build

特定のターゲットと言語を選んで、必要なドキュメントだけをビルドすることもできます （処理が速くなります）。

.. code-block:: bash

    build-docs -t esp32 -l en build

より詳しい情報は、`esp-docs <https://docs.espressif.com/projects/esp-docs/en/latest/>`_ のドキュメントを参照してください。

まとめ
------

私たちは、すばらしいことをする良いコードが好きです。それがよくドキュメント化されていれば、すぐに動かして、すばらしいこともできるようになるので、さらに好きです。

さあ、コードとドキュメントを貢献してください。

関連文書
--------

* :doc:`../api-reference/template`


.. _espressif/esp-idf: https://github.com/espressif/esp-idf/

.. _interactive shell: http://interactive.blockdiag.com/?compression=deflate&src=eJxlUMFOwzAMvecrrO3aITYQQirlAIIzEseJQ5q4TUSIq8TVGIh_J2m7jbKc7Ge_5_dSO1Lv2soWvoVYgieNoMh7VGzJR9FJtugZ7lYQ0UcKEbYNOY36rRQHZHUPT68vV5tceGLbWCUzPfeaFFMoBZzecVc56vWwJFnWMmJ59CCZg617xpOFbTSyw0pmvT_HJ7hxtFNGBr6wvuu5SCkchcrZ1vAeXZomznh5YgTqfcpR02cBO6vZVDeXBRjMjKEcFRbLh8f18-Z2UUBDnqP9wmp9ncRmSSfND2ldGo2h_zse407g0Mxc1q7HzJ3-4jzYYTJjtQH3iSV-fgFzx50J

.. _Breathe: https://breathe.readthedocs.io/en/latest/
