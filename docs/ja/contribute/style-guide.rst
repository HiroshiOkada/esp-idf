Espressif IoT Development Framework スタイルガイド
==================================================

:link_to_translation:`en:[English]`

このガイドについて
------------------

このスタイルガイドの目的は、ESP-IDF 全体で共通のコーディング慣行を使うことを促すことです。

スタイルガイドは、読みやすく、保守しやすく、堅牢なコードを書くための規則の集まりです。コードベース全体で同じ見た目のコードを書くことで、ほかの人がコードを読んで理解しやすくなります。空白と改行に同じ慣例を使うことで、将来の変更が巨大で読みにくい差分を生む可能性を減らします。モジュール構造の共通パターンに従い、言語機能を一貫して使うことで、ほかの人がコードの振る舞いを理解しやすくなります。

規則はできるだけ単純に保つようにしているため、起こりうるすべての場合を網羅できるわけではありません。場合によっては、読みやすさ、保守性、または堅牢性のために、これらの単純な規則を曲げる必要があります。

ESP-IDF で使われている第三者のコードを変更するときは、そのプロジェクトが書かれているコーディングスタイルに従ってください。そうすることで、上流プロジェクトへマージするための有用な変更を提案しやすくなります。

C コードの書式
--------------

.. highlight:: c

.. _style-guide-naming:

命名
^^^^

* 単一のソースファイルでのみ使う変数または関数は、``static`` として宣言してください。
* 公開名 （非 static の変数と関数） には、名前の衝突を避けるため、コンポーネントごとまたは単位ごとの接頭辞を付けて名前空間を分けてください。たとえば ``esp_vfs_register()`` や ``esp_console_run()`` です。Espressif 固有の名前の接頭辞を ``esp_`` で始めることは任意ですが、同じコンポーネント内のほかの名前と一貫させてください。
* static 変数には、識別しやすいように ``s_`` の接頭辞を付けてください。たとえば ``static bool s_invert`` です。
* 不要な省略 （たとえば ``data`` を ``dat`` に短縮すること） は避けてください。ただし、省略しなければ名前が非常に長くなる場合は除きます。

インデント
^^^^^^^^^^

各インデントレベルには空白 4 つを使います。インデントにタブは使わないでください。Tab キーを押すたびに空白 4 つを出力するよう、エディタを設定してください。

垂直方向の空白
^^^^^^^^^^^^^^

関数の間には空行を 1 行置きます。関数の先頭や末尾に空行を置かないでください。

.. code-block:: c

    void function1()
    {
        do_one_thing();
        do_another_thing();
                                    // 誤り。ここに空行を置かないでください
    }
                                    // ここに空行を置きます
    void function2()
    {
                                    // 誤り。ここに空行を使わないでください
        int var = 0;
        while (var < SOME_CONSTANT) {
            do_stuff(&var);
        }
    }

読みやすさを大きく損なわない限り、1 行の最大長は 120 文字です。

水平方向の空白
^^^^^^^^^^^^^^

- 条件分岐とループのキーワードの後には、必ず空白を 1 つ入れてください。

.. code-block:: c

    if (condition) {    // 正しい
        // ...
    }

    switch (n) {        // 正しい
        case 0:
            // ...
    }

    for(int i = 0; i < CONST; ++i) {    // 誤り
        // ...
    }

- 二項演算子の前後には空白を 1 つ入れてください。単項演算子には空白は不要です。乗算と除算の演算子の前後の空白は省略しても構いません。

.. code-block:: c

    const int y = y0 + (x - x0) * (y1 - y0) / (x1 - x0);    // 正しい

    const int y = y0 + (x - x0)*(y1 - y0)/(x1 - x0);        // これも可

    int y_cur = -y;                                         // 正しい
    ++y_cur;

    const int y = y0+(x-x0)*(y1-y0)/(x1-x0);                // 誤り

``.`` 演算子と ``->`` 演算子の前後に空白は不要です。

- 行の中に水平方向の空白を入れると、コードが読みやすくなることがあります。たとえば、空白を入れて関数の引数を揃えることができます。

.. code-block:: c

    esp_rom_gpio_connect_in_signal(PIN_CAM_D6,   I2S0I_DATA_IN14_IDX, false);
    esp_rom_gpio_connect_in_signal(PIN_CAM_D7,   I2S0I_DATA_IN15_IDX, false);
    esp_rom_gpio_connect_in_signal(PIN_CAM_HREF, I2S0I_H_ENABLE_IDX,  false);
    esp_rom_gpio_connect_in_signal(PIN_CAM_PCLK, I2S0I_DATA_IN15_IDX, false);

ただし、誰かが最初の引数により長い識別子 （たとえば ``PIN_CAM_VSYNC`` ） を持つ新しい行を追加しようとすると、収まらなくなります。そのため、ほかの行も揃え直す必要があり、コミットに意味のない変更が加わります。

したがって、水平方向の揃えは控えめに使ってください。特に、あとからリストへ新しい行が追加されると予想される場合はそうです。

水平方向の揃えに TAB 文字は絶対に使わないでください。

行末に余分な空白を絶対に付けないでください。

波括弧
^^^^^^

- 関数定義では、波括弧を別の行に置いてください。

.. code-block:: c

    // これは正しい:
    void function(int arg)
    {

    }

    // 次のようにはしない:
    void function(int arg) {

    }

- 関数の中では、条件文とループ文と同じ行に開き波括弧を置いてください。

.. code-block:: c

    if (condition) {
        do_one();
    } else if (other_condition) {
        do_two();
    }


コメント
^^^^^^^^

単一行コメントには ``//`` を使います。複数行コメントでは、各行に ``//`` を使うか、``/* */`` ブロックを使うかのどちらでも構いません。

書式とは直接関係しませんが、コメントを効果的に使うための注意をいくつか挙げます。

- 一部の機能を無効にするために、単一のコメントを使わないでください。

.. code-block:: c

    void init_something()
    {
        setup_dma();
        // load_resources();                // なぜこれがコメントアウトされているのか、と読者は尋ねる
        start_timer();
    }

- あるコードがもう必要ない場合は、完全に削除してください。必要なら、いつでもこのファイルの git 履歴から調べられます。一時的な理由で呼び出しを無効にし、将来復元するつもりなら、隣接する行に説明を書いてください。

.. code-block:: c

    void init_something()
    {
        setup_dma();
        // TODO: ここでリソースを読み込むべきだが、ローダーはまだ完全には統合されていない。
        // load_resources();
        start_timer();
    }

- ``#if 0 ... #endif`` ブロックについても同じです。使わないコードブロックは完全に削除してください。そうでない場合は、そのブロックが無効になっている理由を説明するコメントを追加してください。将来必要になるかもしれないコード断片を保存するために、``#if 0 ... #endif`` やコメントを使わないでください。

- 作者や変更日についての些細なコメントは追加しないでください。任意の行を誰が変更したかは、いつでも git で調べられます。たとえば、次のコメントは有用な情報を加えず、コードを散らかすだけです。

.. code-block:: c

    void init_something()
    {
        setup_dma();
        // XXX add 2016-09-01
        init_dma_list();
        fill_dma_item(0);
        // end XXX add
        start_timer();
    }


行末
^^^^

コミットには、LF （Unix 形式） の行末を持つファイルだけを含めてください。

Windows ユーザーは、``core.autocrlf`` を設定することで、ローカルでは CRLF （Windows 形式） の行末でチェックアウトし、LF の行末でコミットするよう git を設定できます。GitHub には、このオプションの設定についての `ドキュメント <https://docs.github.com/en/get-started/getting-started-with-git/configuring-git-to-handle-line-endings?platform=windows>`_ があります。

ブランチ内の一部のコミットが誤って LF の行末を追加している場合は、MSYS2 または Unix の端末で次のコマンドを実行して Unix 形式へ変換できます （あらかじめ IDF の作業ディレクトリへ移動し、正しいブランチがチェックアウトされていることを確認してください）。

.. code-block:: bash

    git rebase --exec 'git diff-tree --no-commit-id --name-only -r HEAD | xargs dos2unix && git commit -a --amend --no-edit --allow-empty' master

この行は master 上で rebase することに注意してください。別のブランチ上で rebase する場合は、末尾のブランチ名を変更してください。

単一のコミットを更新する場合は、まず ``dos2unix FILENAME`` を実行し、そのあと ``git commit --amend`` を実行できます。

コードの書式設定
^^^^^^^^^^^^^^^^

ESP-IDF はソースコードの書式設定に Astyle を使います。設定は :project_file:`tools/ci/astyle-rules.yml` ファイルに保存されています。

最初は、すべてのコンポーネントが書式チェックから除外されています。コンポーネントを ``components_not_formatted_temporary`` リストから削除すると、そのコンポーネントの書式チェックを有効にできます。そのあと、次を実行します。

.. code-block:: bash

    pre-commit run --files <path_to_files> astyle_py

あるいは、``astyle_py`` を手動で実行することもできます。``pip install astyle_py==VERSION`` でインストールできます。:project_file:`.pre-commit-config.yaml` ファイルで指定されているものと同じバージョンがインストールされていることを確認してください。``astyle_py`` をインストールしたら、次を実行します。

.. code-block:: bash

    astyle_py --rules=$IDF_PATH/tools/ci/astyle-rules.yml <path-to-file>


型定義
^^^^^^

``snake_case`` とし、``_t`` 接尾辞で終わるようにしてください。

.. code-block:: c

    typedef int signed_32_bit_t;

列挙型
^^^^^^

列挙型は `typedef` を通して定義し、名前空間を分けてください。

.. code-block:: c

    typedef enum
    {
        MODULE_FOO_ONE,
        MODULE_FOO_TWO,
        MODULE_FOO_THREE
    } module_foo_t;


.. _assertions:

アサーション
^^^^^^^^^^^^

ソースコードで真であるべき条件を検査するには、``assert.h`` で定義されている標準 C の ``assert()`` 関数を使ってください。既定の設定では、``false`` または ``0`` を返すアサーション条件は ``abort()`` を呼び出し、:doc:`致命的なエラー </api-guides/fatal-errors>` を引き起こします。

``assert()`` は、深刻な内部ロジックのバグや破損によって回復不能なエラーが起き、プログラムを継続できない場合にだけ使ってください。回復可能なエラー （無効な外部入力によって起こりうるエラーを含む） では、:doc:`エラー値を返すべきです </api-guides/error-handling>` 。

.. note::

    ``esp_err_t`` 型の値が ``ESP_OK`` に等しいことをアサートするときは、``assert()`` ではなく :ref:`esp-error-check-macro` を使ってください。

ESP-IDF プロジェクトは、アサーションを無効にして設定できます （``CONFIG_COMPILER_OPTIMIZATION_ASSERTION_LEVEL`` を参照）。したがって、``assert()`` 文の中で呼び出す関数には副作用があってはなりません。

また、次のようなコードパターンがあるため、アサーションが無効なときに 「変数が設定されているが使われていない」 という警告を避ける特定の技法を使う必要があります。

.. code-block:: c

    int res = do_something();
    assert(res == 0);

``assert`` が最適化で取り除かれると、``res`` の値は使われなくなり、コンパイラがこれについて警告します。ただし、アサーションが無効でも、関数 ``do_something()`` は呼び出されなければなりません。

変数が単一の文で宣言および初期化されている場合、良い方法は新しい行でそれを ``void`` へキャストすることです。コンパイラは警告を出さず、変数は最終的なバイナリから最適化で取り除くこともできます。

.. code-block:: c

    int res = do_something();
    assert(res == 0);
    (void)res;

変数が別に宣言されている場合、たとえば複数のアサーションで使う場合は、GCC 属性 ``__attribute__((unused))`` を付けて宣言できます。コンパイラは未使用変数の警告を出さず、変数は最適化で取り除くこともできます。

.. code-block:: c

    int res __attribute__((unused));

    res = do_something();
    assert(res == 0);

    res = do_something_else();
    assert(res != 0);


ヘッダーファイルのガード
------------------------

公開向けのヘッダーファイルには、すべてプリプロセッサガードが必要です。pragma が推奨されます。

.. code-block:: c

    #pragma once

次のパターンよりこちらを使ってください。

.. code-block:: c

    #ifndef FILE_NAME_H
    #define FILE_NAME_H
    ...
    #endif // FILE_NAME_H

ガードマクロに加えて、すべての C ヘッダーファイルには、C++ コードからヘッダーを使えるように ``extern "C"`` ガードが必要です。次の順序を使ってください。まず ``pragma once`` 、次に任意の ``#include`` 文、そのあと ``extern "C"`` ガードです。

.. code-block:: c

    #pragma once

    #include <stdint.h>

    #ifdef __cplusplus
    extern "C" {
    #endif

    /* ここに宣言を書く */

    #ifdef __cplusplus
    }
    #endif


include 文
----------

``#include`` 文を書くときは、次の順序を保つようにしてください。

* C 標準ライブラリのヘッダー。
* その他の POSIX 標準ヘッダーと、それらへの一般的な拡張 （``sys/queue.h`` など）。
* 一般的な IDF ヘッダー （``esp_log.h`` 、``esp_system.h`` 、``esp_timer.h`` 、``esp_sleep.h`` など）。
* FreeRTOS など、ほかのコンポーネントのヘッダー。
* 現在のコンポーネントの公開ヘッダー。
* 非公開ヘッダー。

C 標準ライブラリのヘッダーとその他の POSIX ヘッダーには山括弧を使います （``#include <stdio.h>`` ）。

それ以外のすべてのヘッダーには二重引用符を使います （``#include "esp_log.h"`` ）。


C++ コードの書式
----------------

C と同じ規則が適用されます。それらだけでは足りない場合は、次の規則を適用してください。

ファイル名
^^^^^^^^^^

C++ ヘッダーファイルの拡張子は ``.hpp`` です。C++ ソースファイルの拡張子は ``.cpp`` です。後者は、コンパイラが通常の C ソースファイルと区別するために重要です。

命名
^^^^

* **クラスと構造体** の名前は、先頭を大文字にした ``CamelCase`` で書いてください。メンバー変数とメソッドは ``snake_case`` にしてください。``CamelCase`` の例外は、読みやすさが大きく下がる場合です。たとえば ``GPIOOutput`` では、読みやすくするためにアンダースコア ``_`` を使って ``GPIO_Output`` とすることが許されます。
* **名前空間** は小文字の ``snake_case`` にしてください。
* **テンプレート** は、関数宣言の上の行で指定します。
* オブジェクト指向プログラミング （OOP） におけるインターフェースは、接尾辞 ``...Interface`` なしで名付けてください。そうすれば、あとから通常のクラスからインターフェースを抽出したり、その逆を行ったりするときに、破壊的変更をせずに済みます。

クラス内のメンバーの順序
^^^^^^^^^^^^^^^^^^^^^^^^

優先順位は次のとおりです。

* 最初に public メンバー、次に protected 、そのあと private を置きます。メンバーのない public 、protected 、または private の節は省略します。
* 最初にコンストラクタとデストラクタ、次にメンバー関数、そのあとメンバー変数を置きます。

たとえば次のとおりです。

.. code-block:: cpp

    class ForExample {
    public:
        // 最初にコンストラクタ、次にデフォルトコンストラクタ、そのあとデストラクタ
        ForExample(double example_factor_arg);
        ForExample();
        ~ForExample();

        // そのあと残りの公開メソッド
        set_example_factor(double example_factor_arg);

        // そのあと公開メンバー変数
        uint32_t public_data_member;

    private:
        // 最初に非公開メソッド
        void internal_method();

        // そのあと非公開メンバー変数
        double example_factor;
    };

空白
^^^^

* 名前空間の内側はインデントしないでください。
* ``public`` 、``protected`` 、``private`` のラベルは、対応する ``class`` ラベルと同じインデントレベルに置いてください。

簡単な例
^^^^^^^^

.. code-block:: cpp

    // ファイル spaceship.h
    #ifndef SPACESHIP_H_
    #define SPACESHIP_H_
    #include <cstdlib>

    namespace spaceships {

    class SpaceShip {
    public:
        SpaceShip(size_t crew);
        size_t get_crew_size() const;

    private:
        const size_t crew;
    };

    class SpaceShuttle : public SpaceShip {
    public:
        SpaceShuttle();
    };

    class Sojuz : public SpaceShip {
    public:
        Sojuz();
    };

    template <typename T>
    class CargoShip {
    public:
        CargoShip(const T &cargo);

    private:
        T cargo;
    };

    } // namespace spaceships

    #endif // SPACESHIP_H_

    // ファイル spaceship.cpp
    #include "spaceship.h"

    namespace spaceships {

    // 初期化リストで値を初期化するだけなら、
    // コンストラクタの波括弧を同じ行に置くことは問題ない
    SpaceShip::SpaceShip(size_t crew) : crew(crew) { }

    size_t SpaceShip::get_crew_size() const
    {
        return crew;
    }

    SpaceShuttle::SpaceShuttle() : SpaceShip(7)
    {
        // さらに初期化を行う
    }

    Sojuz::Sojuz() : SpaceShip(3)
    {
        // さらに初期化を行う
    }

    template <typename T>
    CargoShip<T>::CargoShip(const T &cargo) : cargo(cargo) { }

    } // namespace spaceships


CMake のコードスタイル
----------------------

- 空白 4 つでインデントします。
- 1 行の最大長は 120 文字です。行を分割するときは、可能な範囲で読みやすさに焦点を当ててください （たとえば、キーワードと引数の組を個別の行にまとめる）。
- ``endforeach()`` 、``endif()`` などの後ろにある任意の括弧の中には何も書かないでください。
- コマンド、関数、マクロの名前には小文字 （``with_underscores`` ） を使います。
- ローカルスコープの変数には小文字 （``with_underscores`` ） を使います。
- グローバルスコープの変数には大文字 （``WITH_UNDERSCORES`` ） を使います。
- それ以外は cmake-lint_ プロジェクトの既定に従ってください。

.. _python-code-style:

Python のコードスタイル
-----------------------

ESP-IDF のツールの大部分 （``idf.py`` とそのアクション、ビルドシステムのヘルパー、:idf:`tools` 以下のスクリプト） は Python で書かれています。貢献を移植可能に保つため、新しい Python コードは ESP-IDF がサポートするすべての Python バージョンで動作すべきです。対象は、:doc:`はじめに </get-started/start-project>` に記載された最小サポートバージョンから、最新のリリース済み Python バージョンまでです。この範囲全体で利用できない構文や標準ライブラリ機能に依存しないでください。

lint と書式設定
^^^^^^^^^^^^^^^

Python コードは `Ruff <https://docs.astral.sh/ruff/>`_ によって lint と書式設定が行われ、`mypy <https://www.mypy-lang.org/>`_ によって型チェックされます。設定は :project_file:`ruff.toml` と :project_file:`.mypy.ini` にあります。個々の規則を覚える必要はありません。最初のコミットの前に :doc:`pre-commit フック <install-pre-commit-hook>` を一度インストールすれば、それ以降のすべてのコミットでこれらのツールが自動的に実行され、変更がコードベースのほかの部分と一貫した状態に保たれます。

依存関係
^^^^^^^^

Python の依存関係は、:idf:`tools/requirements` 以下の requirements ファイルで宣言します。パッケージ名だけを列挙し、そこではバージョンを固定しないでください。バージョン制約は、ESP-IDF リポジトリの外にある constraint ファイルで別に管理されているため、requirements ファイルにバージョンをハードコードするのは通常誤りです。

共有コードの再利用 (esp-pylib)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ESP-IDF は、コア要件として `esp-pylib <https://github.com/espressif/esp-pylib>`_ を同梱しています。これは Espressif の Python ツール間で共有されるユーティリティを集め、それらが一貫して振る舞うようにするものです。Python ツールを追加または変更するときは、自分で実装するよりこれらのヘルパーを優先してください。たとえば、自分で ``print()`` を呼ぶ代わりに共有ロガーを通して出力し、共通のエラー処理とコマンドラインの構成要素を再実装せずに再利用してください。利用できるものと使い方は、`esp-pylib README <https://github.com/espressif/esp-pylib>`_ を参照してください。


EditorConfig を使ったプロジェクトのコードスタイル設定
-----------------------------------------------------

EditorConfig は、開発者が異なるエディタと IDE の間で一貫したコーディングスタイルを定義し、維持するのを助けます。EditorConfig プロジェクトは、コーディングスタイルを定義するファイル形式と、エディタがそのファイル形式を読み、定義されたスタイルに従えるようにするテキストエディタプラグインの集まりから成ります。EditorConfig ファイルは読みやすく、バージョン管理システムともうまく連携します。

詳細は `EditorConfig <https://editorconfig.org>`_ のウェブサイトを参照してください。

第三者コンポーネントのコードスタイル
------------------------------------

ESP-IDF は多数の第三者コンポーネントを統合しており、それらは異なるコードスタイルを持つことがあります。

FreeRTOS
^^^^^^^^

FreeRTOS が採用しているコードスタイルは、`FreeRTOS スタイルガイド <https://www.freertos.org/FreeRTOS-Coding-Standard-and-Style-Guide.html#StyleGuide>`_ に記載されています。FreeRTOS ソースコードの書式設定は `Uncrustify <https://github.com/uncrustify/uncrustify>`_ を使って自動化されているため、FreeRTOS のコードスタイル用 Uncrustify 設定 （``uncrustify.cfg`` ） のコピーが ESP-IDF の FreeRTOS コンポーネント内に保存されています。

FreeRTOS のソースファイルを変更した場合は、次の手順に従って更新後のファイルを再度書式設定できます。

1. システムに Uncrustify (v0.69.0) がインストールされていることを確認します。
2. 更新した FreeRTOS ソースファイルに対して次のコマンドを実行します （``source.c`` は書式設定が必要なソースファイルへのパスです）。

.. code-block:: bash

    uncrustify -c $IDF_PATH/components/freertos/FreeRTOS-Kernel/uncrustify.cfg --replace source.c --no-backup

コードのドキュメント化
----------------------

こちらのガイドを参照してください。:doc:`documenting-code`

構造
----

未執筆です。


言語機能
--------

未執筆です。

.. _cmake-lint: https://github.com/richq/cmake-lint
