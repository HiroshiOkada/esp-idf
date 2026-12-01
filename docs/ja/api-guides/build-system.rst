ビルドシステム
****************

:link_to_translation:`en:[English]`

この文書は、ESP-IDF ビルドシステムの実装と「コンポーネント」という考え方を説明します。新しい ESP-IDF プロジェクトやコンポーネントをどう構成し、どうビルドするかを知りたいときに読んでください。


概要
====

ESP-IDF のプロジェクトは、いくつかのコンポーネントを組み合わせたものとして見られます。たとえば、現在の湿度を表示する Web サーバーなら、次のようなものが考えられます。

- ESP-IDF の基本ライブラリ（libc、ROM バインディングなど）
- Wi-Fi ドライバー
- TCP/IP スタック
- FreeRTOS オペレーティングシステム
- Web サーバー
- 湿度センサーのドライバー
- それらをまとめるメインのコード

ESP-IDF は、これらのコンポーネントを明示し、設定できるようにします。プロジェクトをコンパイルするとき、ビルドシステムは ESP-IDF のディレクトリ、プロジェクトのディレクトリ、そして（任意で）追加のカスタムコンポーネントディレクトリから、すべてのコンポーネントを探します。そのあと、テキストのメニューで ESP-IDF プロジェクトを設定し、各コンポーネントをカスタマイズできます。プロジェクト内のコンポーネントを設定したあと、ビルドシステムがプロジェクトをコンパイルします。


概念
----

- ``project`` は、単一の ``app`` （実行ファイル）をビルドするためのファイルと設定すべてに加え、パーティションテーブル、データパーティションやファイルシステムパーティション、ブートローダーといった補助要素を含むディレクトリです。

- ``Project configuration`` は、プロジェクトのルートディレクトリにある ``sdkconfig`` という 1 つのファイルに入ります。この設定ファイルは ``idf.py menuconfig`` で変更し、プロジェクトの設定をカスタマイズします。1 つのプロジェクトにプロジェクト設定はちょうど 1 つです。

- ``app`` は、ESP-IDF がビルドする実行ファイルです。1 つのプロジェクトは通常 2 つの app をビルドします。「project app」（メインの実行ファイル、つまり自分のファームウェア）と「bootloader app」（project app を起動する最初のブートローダー）です。

- ``Components`` は、独立したコードのモジュールです。スタティックライブラリ（.a ファイル）にコンパイルされ、app にリンクされます。ESP-IDF 自身が提供するものと、ほかの場所から持ってくるものがあります。

- ``Target`` は、アプリケーションをビルドする対象のハードウェアです。使っている ESP-IDF が対応するターゲットの一覧は、`idf.py --list-targets` で見られます。

プロジェクトに含まれないものもあります。

- ``ESP-IDF`` はプロジェクトの一部ではありません。独立していて、``esp-idf`` ディレクトリのパスを持つ環境変数 ``IDF_PATH`` によってプロジェクトと結びつきます。これで ESP-IDF フレームワークをプロジェクトから切り離せます。

- コンパイル用のツールチェーンはプロジェクトの一部ではありません。ツールチェーンは、システムのコマンドライン PATH にインストールします。


ビルドシステムの使い方
======================

.. _idf.py:

idf.py
------

コマンドラインツール ``idf.py`` は、プロジェクトのビルドを簡単に扱うフロントエンドです。次のツールを扱います。

- プロジェクトをビルドできるよう設定する CMake_
- プロジェクトをビルドする Ninja_
- ターゲットへ書き込む `esptool`_

``idf.py`` でビルドシステムを設定する詳細は、英語版の `IDF Frontend <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-py.html>`_ を参照してください。


CMake を直接使う
----------------

:ref:`idf.py` は便宜のための CMake_ のラッパーです。CMake を直接呼び出すこともできます。

.. highlight:: bash

``idf.py`` が何かをするとき、あとから参照しやすいように、実行するコマンドを 1 つずつ表示します。たとえば ``idf.py build`` は、bash シェル（または Windows のコマンドプロンプトでの同等のコマンド）で次を実行するのと同じです::

  mkdir -p build
  cd build
  cmake .. -G Ninja   # or 'Unix Makefiles'
  ninja

上の一覧では、``cmake`` コマンドがプロジェクトを設定し、最終的なビルドツールが使うビルドファイルを生成します。この場合の最終的なビルドツールは Ninja_ です。``ninja`` を実行すると、実際にプロジェクトがビルドされます。

``cmake`` を 2 回以上実行する必要はありません。最初のビルドのあと、毎回 ``ninja`` を実行するだけです。プロジェクトの再設定が必要なら、``ninja`` が自動的に ``cmake`` を呼び直します。

下位のビルドツール（Ninja または Make）へ渡す並列ビルドジョブ数は、``idf.py`` の ``-j`` / ``--jobs`` オプションで制御できます。たとえば次のとおりです。

.. code-block:: bash

    idf.py -j 6 build

同じ値は環境変数 ``IDF_PY_BUILD_JOBS`` でも設定できます。``-j`` / ``--jobs`` を付けないときの既定値になります。

.. code-block:: bash

    IDF_PY_BUILD_JOBS=6 idf.py build

``idf.py`` の代わりに CMake、``ninja``、``make`` を直接呼び出す場合は、それぞれの本来のオプションや環境変数で並列度を制御します。

CMake を ``ninja`` または ``make`` と使う場合、``idf.py`` のサブコマンドに対応するターゲットもあります。たとえばビルドディレクトリで ``make menuconfig`` または ``ninja menuconfig`` を実行すると、``idf.py menuconfig`` と同じように動きます。

.. note::

   すでに CMake_ に慣れていると、ESP-IDF の CMake ベースのビルドシステムは、定型コードを減らすために CMake の機能の多くを包んでいるため、慣れない感じがするかもしれません。より「CMake らしい」コンポーネントの書き方は、`純粋な CMake コンポーネントを書く`_ を参照してください。


.. _flash-with-ninja-or-make:

Ninja または Make で書き込む
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ninja または make から、次のようなターゲットを実行して、直接ビルドと書き込みができます::

  ninja flash

Or::

  make app-flash

使えるターゲットは ``flash``、``app-flash`` （app のみ）、``bootloader-flash`` （ブートローダーのみ）です。

この方法で書き込むとき、シリアルポートとボーレートを指定するには、環境変数 ``ESPPORT`` と ``ESPBAUD`` を任意で設定します。OS や IDE のプロジェクトで環境変数を設定できます。コマンドラインで直接指定することもできます::

  ESPPORT=/dev/ttyUSB0 ninja flash

.. note::

  このようにコマンドの先頭で環境変数を指定するのは Bash の構文です。Linux と macOS で動きます。Windows のコマンドプロンプトでは動きませんが、Windows 上の Bash 系シェルでは動きます。

Or::

  make -j3 app-flash ESPPORT=COM4 ESPBAUD=2000000

.. note::

  コマンドラインの末尾で変数を指定するのは ``make`` の構文で、すべてのプラットフォームの ``make`` で動きます。


IDE で CMake を使う
-------------------

CMake と連携する IDE も使えます。IDE は、プロジェクトの ``CMakeLists.txt`` へのパスを知りたがります。CMake 連携のある IDE は、多くの場合、IDE の一部としてソースをビルドする独自のビルドツール（CMake はこれを「ジェネレータ」と呼びます）を提供します。

「flash」のような、ビルド以外の独自手順を IDE に加えるときは、こうした「特別な」コマンドには ``idf.py`` を実行することを推奨します。

ESP-IDF と CMake を IDE に統合する詳細は、`ビルドシステムのメタデータ`_ を参照してください。

.. _setting-python-interpreter:

Python インタープリタを設定する
-------------------------------

ESP-IDF は Python 3.11 以降で問題なく動きます。

``idf.py`` とその他の Python スクリプトは、既定の Python インタープリタ、つまり ``python`` で動きます。``python3 $IDF_PATH/tools/idf.py ...`` のように別のインタープリタへ切り替えたり、シェルエイリアスや別のスクリプトでコマンドを短くしたりできます。

CMake を直接使う場合、``cmake -D PYTHON=python3 ...`` を実行すると、CMake は既定の Python インタープリタを上書きします。

CMake 付きの IDE を使う場合、IDE の UI で CMake キャッシュの上書きとして ``PYTHON`` を設定すると、既定の Python インタープリタを上書きします。

コマンドラインで Python のバージョンをもっと一般的に管理するには、pyenv_ または virtualenv_ を参照してください。既定の Python バージョンを変えられます。


.. _build-acceleration:

ビルドの高速化
----------------

ESP-IDF は、ビルドを速くするいくつかのツールに対応しています。これらのツールは、実際のコンパイラ呼び出しを包むコンパイラランチャーとして動きます。

CCache
^^^^^^

CCache_ はコンパイラキャッシュです。以前のコンパイルをキャッシュして、再コンパイルを速くします。有効なとき、同じソースコードとコンパイラフラグでコンパイルが繰り返されると、CCache は再コンパイルせずにキャッシュした結果を返します。

有効化と無効化の詳細は、英語版の `idf.py のグローバルオプション <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-py.html#idf-py-global-options>`_ を参照してください。

Configdep ラッパー
^^^^^^^^^^^^^^^^^^

``esp-idf-configdep`` は、コンパイラが生成した依存ファイルを後処理し、``sdkconfig.h`` の変更による不要な再ビルドを減らします。

通常、``sdkconfig.h`` をインクルードするすべてのソースファイルは、設定オプションが 1 つでも変わると再ビルドされます。コンパイラが ``sdkconfig.h`` を直接の依存として記録するからです。Configdep は最初のビルドのあと依存ファイルを編集し、ソースファイルが ``sdkconfig.h`` に直接依存しないようにします。代わりに、``esp-idf-kconfig`` が作る特別なファイル構造に依存します。各設定オプションに専用のファイルがあり、あるオプションが変わると、対応するファイルだけが更新されます。こうして、変わったオプションを実際に使うソースファイルだけが再ビルドされ、プロジェクト全体は再ビルドされません。

重要な点として、ソースファイルは変更されません。中身は引き続き ``#include <sdkconfig.h>`` であり、Configdep を動かすためにソースコードを書き換える必要はありません。このツールは、生成された依存ファイル（``.d``）だけを扱います。

再ビルドの間に、少数の設定オプションを頻繁に変えるときに特に有効です。Configdep は既定で有効です。

有効化と無効化の詳細は、英語版の `idf.py のグローバルオプション <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-py.html#idf-py-global-options>`_ を参照してください。

高速化ツールを連鎖させる
^^^^^^^^^^^^^^^^^^^^^^^^

複数の高速化ツールを有効にすると、コンパイラランチャーとして連鎖します。連鎖は決まった順序で適用されます。

1. **esp-idf-configdep** （有効な場合）: 依存ファイルを処理し、``sdkconfig.h`` の変更による再ビルドを最適化します
2. **ccache** （有効な場合）: コンパイルをキャッシュします

連鎖の各ツールは次のツールを包み、最終的に実際のコンパイラを呼び出します。複数のツールの利点を組み合わせられます。ただし、組み合わせが常に最適な性能になるとは限りません。プロジェクトに最適な性能を得るには、高速化ツールの組み合わせを試す必要があることがあります。

.. _example-project-structure:

プロジェクトの例
================

.. highlight:: none

プロジェクトのディレクトリツリーの例は、次のようになります。

.. code-block:: none

    - myProject/
                 - CMakeLists.txt
                 - sdkconfig
                 - dependencies.lock
                 - bootloader_components/ - boot_component/ - CMakeLists.txt
                                                            - Kconfig
                                                            - src1.c
                 - components/ - component1/ - CMakeLists.txt
                                             - Kconfig
                                             - src1.c
                               - component2/ - CMakeLists.txt
                                             - Kconfig
                                             - src1.c
                                             - include/ - component2.h
                 - managed_components/ - namespace__component-name/ - CMakelists.txt
                                                                    - src1.c
                                                                    - idf_component.yml
                                                                    - include/ - src1.h
                 - main/       - CMakeLists.txt
                               - src1.c
                               - src2.c
                               - idf_component.yml
                 - build/

この例の "myProject" には、次の要素があります。

- 最上位のプロジェクト ``CMakeLists.txt``。CMake がプロジェクトのビルド方法を知るための主ファイルで、プロジェクト全体の CMake 変数を設定することもあります。残りのビルドシステムを実装する :idf_file:`/tools/cmake/project.cmake` をインクルードします。最後にプロジェクト名を設定し、プロジェクトを定義します。

- プロジェクト設定ファイル "sdkconfig"。``idf.py menuconfig`` を実行すると作成または更新され、プロジェクト内のすべてのコンポーネント（ESP-IDF 自身を含む）の設定を保持します。``sdkconfig`` をプロジェクトのソース管理に入れるかどうかは任意です。このファイルの詳細は、英語版の設定ガイドの `sdkconfig ファイル <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/kconfig/project-configuration-guide.html#sdkconfig-file>`_ を参照してください。

- "dependencies.lock" には、プロジェクトで現在使っている管理コンポーネントとそのバージョンの一覧が入ります。``dependencies.lock`` は、IDF Component Manager でプロジェクトのコンポーネントを追加または更新すると、自動的に生成または更新されます。手で編集しないでください。どのコンポーネントにも ``idf_component.yml`` がなければ、``dependencies.lock`` は作られません。

- 任意の "idf_component.yml" には、コンポーネントとその依存関係のメタデータが入ります。IDF Component Manager がこれらの依存関係をダウンロードし、解決するために使います。詳細は `idf_component.yml <https://docs.espressif.com/projects/idf-component-manager/en/latest/reference/manifest_file.html>`_ を参照してください。

- 任意の "bootloader_components" ディレクトリには、ブートローダープロジェクトの中でコンパイルし、リンクする必要があるコンポーネントが入ります。プロジェクトがこの種のカスタムブートローダーコンポーネントを持つ必要はありませんが、新しい機能を埋め込むためにブートローダーを変更する場合に役立ちます。

- 任意の "components" ディレクトリには、プロジェクトの一部であるコンポーネントが入ります。プロジェクトがこの種のカスタムコンポーネントを持つ必要はありませんが、再利用するコードを整理したり、ESP-IDF に含まれないサードパーティのコンポーネントを入れたりするときに役立ちます。代わりに、最上位の CMakeLists.txt で ``EXTRA_COMPONENT_DIRS`` を設定し、ほかの場所のコンポーネントを探すこともできます。

- "main" ディレクトリは、プロジェクト自身のソースコードを含む特別なコンポーネントです。"main" は既定の名前です。CMake 変数 ``COMPONENT_DIRS`` はこのコンポーネントを含みますが、変数は変更できます。詳細は :ref:`main の名前を変える <rename-main>` を参照してください。プロジェクトにソースファイルが多い場合は、すべてを "main" に置くのではなく、ほとんどをコンポーネントに分けることを推奨します。

- "build" ディレクトリは、ビルド出力が作られる場所です。まだなければ ``idf.py`` がこのディレクトリを作ります。CMake はここでプロジェクトを設定し、中間のビルドファイルを生成します。メインのビルドが走ったあと、このディレクトリには中間のオブジェクトファイルとライブラリ、および最終的なバイナリも入ります。通常、ソース管理には入れず、プロジェクトのソースコードと一緒には配布しません。

- "managed_components" ディレクトリは、IDF Component Manager が管理するコンポーネントを置くために作ります。管理コンポーネントには通常、バージョンや依存関係などのメタデータを定義する ``idf_component.yml`` マニフェストがあります。ただし Git リポジトリから取得するコンポーネントでは、マニフェストは任意です。"managed_components" の中身を手で変更するのは避けてください。変更が必要なら、コンポーネントを ``components`` ディレクトリへコピーします。"managed_components" は通常 Git でバージョン管理せず、プロジェクトのソースコードと一緒には配布しません。

各コンポーネントディレクトリには、コンポーネントの ``CMakeLists.txt`` があります。このファイルには、コンポーネントのビルドと、プロジェクト全体への統合を制御する変数定義が入ります。詳細は `コンポーネントの CMakeLists ファイル`_ を参照してください。

各コンポーネントは、``menuconfig`` で設定できる `コンポーネントの設定`_ のオプションを定義する ``Kconfig`` を含むこともあります。一部のコンポーネントは ``Kconfig.projbuild`` と ``project_include.cmake`` も含みます。これらは `プロジェクトの一部を上書きする`_ ための特別なファイルです。


プロジェクトの CMakeLists ファイル
==================================

各プロジェクトには、プロジェクト全体のビルド設定を含む最上位の ``CMakeLists.txt`` が 1 つあります。既定では、プロジェクトの CMakeLists はかなり小さくできます。


最小の CMakeLists の例
----------------------

.. highlight:: cmake

最小のプロジェクト::

      cmake_minimum_required(VERSION 3.22)
      include($ENV{IDF_PATH}/tools/cmake/project.cmake)
      project(myProject)


.. _project-mandatory-parts:

必須の部分
----------

上に示した 3 行を、その順序で含めることが、すべてのプロジェクトに必要です。

- ``cmake_minimum_required(VERSION 3.22)`` は、プロジェクトのビルドに必要な CMake の最小バージョンを伝えます。ESP-IDF は CMake 3.22 以降で動くように設計されています。この行は CMakeLists.txt の最初の行でなければなりません。
- ``include($ENV{IDF_PATH}/tools/cmake/project.cmake)`` は、プロジェクトの設定やすべてのコンポーネントの検出など、残りの CMake 機能を取り込みます。
- ``project(myProject)`` はプロジェクト自身を作り、プロジェクト名を指定します。プロジェクト名は app の最終バイナリのファイル名に使われます。つまり ``myProject.elf`` と ``myProject.bin`` です。1 つの CMakeLists ファイルに定義できるプロジェクトは 1 つだけです。


.. _optional_project_variable:

任意のプロジェクト変数
----------------------

これらの変数には既定値があり、動作をカスタマイズするために上書きできます。実装の詳細は :idf_file:`/tools/cmake/project.cmake` を参照してください。

- ``COMPONENT_DIRS``: コンポーネントを探すディレクトリ。既定は ``IDF_PATH/components``、``PROJECT_DIR/components``、``EXTRA_COMPONENT_DIRS`` です。これらの場所を探したくない場合は、この変数を上書きします。

- ``EXTRA_COMPONENT_DIRS``: コンポーネントを探す追加ディレクトリの任意のリスト。パスはプロジェクトディレクトリからの相対パスか、絶対パスです。

- ``COMPONENTS``: プロジェクトにビルドするコンポーネント名のリスト。既定は ``COMPONENT_DIRS`` で見つかったすべてのコンポーネントです。ビルドを速くするためにプロジェクトを「絞る」ときに使います。コンポーネント登録の REQUIRES または PRIV_REQUIRES でほかのコンポーネントを「要求」すると、そのコンポーネントは自動的にこのリストへ加わるので、``COMPONENTS`` はとても短くできます。``COMPONENTS`` に ``main`` だけを指定する代わりに、``MINIMAL_BUILD`` :ref:`ビルドプロパティ <cmake-build-properties>` も使えます。

- ``BOOTLOADER_IGNORE_EXTRA_COMPONENT``: ``bootloader_components/`` に置いたコンポーネントのうち、ブートローダーのコンパイルで無視するものの任意のリスト。ブートローダーコンポーネントをプロジェクト内で条件付きに含めるときに使います。

- ``BOOTLOADER_EXTRA_COMPONENT_DIRS``: ブートローダーの一部としてコンパイルするコンポーネントを探す、追加ディレクトリの任意のリスト。これはビルドプロパティです。

これらの変数のパスは、絶対パスでも、プロジェクトディレクトリからの相対パスでも構いません。

変数を設定するには、`cmake の set コマンド <cmake set_>`_、つまり ``set(VARIABLE "VALUE")`` を使います。``set()`` は ``cmake_minimum(...)`` のあと、``include(...)`` の前に置きます。


.. _rename-main:

``main`` コンポーネントの名前を変える
-------------------------------------

ビルドシステムは ``main`` コンポーネントを特別に扱います。期待される場所 PROJECT_DIR/main にあれば、ビルドへ自動的に追加されるコンポーネントです。ビルド内のほかのすべてのコンポーネントも依存関係として追加されるので、依存関係を自分で探す必要がなく、最初から動くビルドになります。``main`` の名前を変えると、この裏側の処理は失われます。名前を変えたコンポーネントの場所を指定し、依存関係を手で指定する必要があります。具体的な手順は次のとおりです。

1. ``main`` ディレクトリの名前を変えます。
2. プロジェクトの CMakeLists.txt で ``EXTRA_COMPONENT_DIRS`` に、名前を変えた ``main`` ディレクトリを含めます。
3. 名前を変えたコンポーネントの CMakeLists.txt で、REQUIRES または PRIV_REQUIRES により依存関係を指定します。:ref:`コンポーネント登録 <cmake_minimal_component_cmakelists>` を参照してください。

.. note::

   ``main`` コンポーネントのないプロジェクトは、``MINIMAL_BUILD`` :ref:`ビルドプロパティ <cmake-build-properties>` を使えません。このプロパティは ``main`` コンポーネントがあることに明示的に依存します。``main`` を含まないプロジェクトでは、``MINIMAL_BUILD`` ビルドプロパティを設定しないでください。

既定のビルド指定を上書きする
----------------------------

ビルドは、すべてのコンポーネントのすべてのソースをコンパイルするときに使う、グローバルなビルド指定（コンパイルフラグ、定義など）をいくつか設定します。

.. highlight:: cmake

たとえば、既定のビルド指定の 1 つはコンパイルオプション ``-Wextra`` です。これを ``-Wno-extra`` で上書きしたい場合は、``project()`` のあとで行います::


    cmake_minimum_required(VERSION 3.22)
    include($ENV{IDF_PATH}/tools/cmake/project.cmake)
    project(myProject)

    idf_build_set_property(COMPILE_OPTIONS "-Wno-error" APPEND)

ユーザーが設定したコンパイルオプションは、既定のビルド指定に上書きされません。既定の指定は ``project()`` の中で設定されるからです。


.. _component-directories:

コンポーネントの CMakeLists ファイル
====================================

各プロジェクトには 1 つ以上のコンポーネントがあります。コンポーネントは ESP-IDF の一部、プロジェクト自身の components ディレクトリの一部、またはカスタムのコンポーネントディレクトリから追加したものです（:ref:`上記 <component-directories>` を参照）。

コンポーネントとは、``COMPONENT_DIRS`` リストの中にあり、``CMakeLists.txt`` を含む任意のディレクトリです。


コンポーネントを探す
--------------------

``COMPONENT_DIRS`` のディレクトリ一覧から、プロジェクトのコンポーネントを探します。このリストのディレクトリは、それ自身がコンポーネント（つまり `CMakeLists.txt` を含む）であるか、サブディレクトリがコンポーネントである最上位ディレクトリです。

CMake がプロジェクトを設定するとき、ビルドに含まれるコンポーネントをログに出します。この一覧は、特定のコンポーネントが含まれるか除外されるかを調べるときに役立ちます。


.. _cmake-components-same-name:

同じ名前のコンポーネントが複数ある場合
----------------------------------------

ESP-IDF がコンパイルするコンポーネントを集めるときの検索の優先順位は、高い方から次のとおりです。

* プロジェクトのコンポーネント
* ``EXTRA_COMPONENT_DIRS`` のコンポーネント
* IDF Component Manager が ``PROJECT_DIR/managed_components`` へダウンロードした、プロジェクトの管理コンポーネント。IDF Component Manager が無効なら対象外です。
* ESP-IDF のコンポーネント（``IDF_PATH/components``）

これらのディレクトリの 2 つ以上に同じ名前のコンポーネントサブディレクトリがあると、優先順位の高い方を使います。たとえば、ESP-IDF のコンポーネントを変更した版で上書きするには、そのコンポーネントを ESP-IDF の components ディレクトリからプロジェクトの components ディレクトリへコピーし、そこで変更します。この使い方なら、ESP-IDF ディレクトリ自身には手を付けずに済みます。

.. note::

  既存のプロジェクトでコンポーネントを新しい場所へ移して上書きしても、プロジェクトは新しいパスを自動的には見ません。``idf.py reconfigure`` を実行する（またはプロジェクトの build フォルダを削除する）してから、もう一度ビルドしてください。


.. _cmake_minimal_component_cmakelists:

最小のコンポーネント CMakeLists
-------------------------------

.. highlight:: cmake

最小のコンポーネント ``CMakeLists.txt`` は、``idf_component_register`` でコンポーネントをビルドシステムに登録するだけです::

  idf_component_register(SRCS "foo.c" "bar.c"
                         INCLUDE_DIRS "include"
                         REQUIRES mbedtls)

- ``SRCS`` はソースファイル（``*.c``、``*.cpp``、``*.cc``、``*.S``）のリストです。これらのソースファイルはコンポーネントライブラリへコンパイルされます。
- ``INCLUDE_DIRS`` は、このコンポーネントを要求する任意のコンポーネントと、メインのソースファイルに対して、グローバルなインクルード検索パスへ加えるディレクトリのリストです。
- ``REQUIRES`` は必須ではありませんが、このコンポーネントが使うほかのコンポーネントを宣言するために、とてもよく必要になります。:ref:`コンポーネントの要件 <component-requirements>` を参照してください。

コンポーネント名のライブラリがビルドされ、最終的な app にリンクされます。

ディレクトリは通常、``CMakeLists.txt`` 自身からの相対パスで指定しますが、絶対パスも使えます。

``idf_component_register`` にはほかの引数も渡せます。それらの引数は :ref:`ここ <cmake-component-register>` で説明します。

より完全なコンポーネント ``CMakeLists.txt`` の例は、`コンポーネント要件の例`_ と `コンポーネント CMakeLists の例`_ を参照してください。


.. _preset_component_variables:

あらかじめ設定されるコンポーネント変数
----------------------------------------

次のコンポーネント固有の変数は、コンポーネントの CMakeLists の中で使えますが、変更しないでください。

- ``COMPONENT_DIR``: コンポーネントのディレクトリ。``CMakeLists.txt`` を含むディレクトリの絶対パスになります。コンポーネントのパスに空白を含めることはできません。``CMAKE_CURRENT_SOURCE_DIR`` と同じです。
- ``COMPONENT_NAME``: コンポーネントの名前。コンポーネントディレクトリの名前と同じです。
- ``COMPONENT_ALIAS``: ビルドシステムがコンポーネント用に内部で作るライブラリのエイリアス。
- ``COMPONENT_LIB``: ビルドシステムがコンポーネント用に内部で作るライブラリの名前。
- ``COMPONENT_VERSION``: idf_component.yml で指定し、IDF Component Manager が設定するコンポーネントのバージョン。

次の変数はプロジェクトレベルで設定されますが、コンポーネントの CMakeLists で使えます。

- ``CONFIG_*``: プロジェクト設定の各値には、cmake で使える対応する変数があります。名前はすべて ``CONFIG_`` で始まります。プロジェクト設定の仕組みは、英語版の `プロジェクト設定ガイド <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/kconfig/project-configuration-guide.html>`_ を参照してください。
- ``ESP_PLATFORM``: CMake ファイルが ESP-IDF ビルドシステムの中で処理されるとき、1 に設定されます。


ビルドとプロジェクトの変数
--------------------------

次は、ビルドプロパティとして使え、コンポーネントの CMakeLists.txt から ``idf_build_get_property`` で値を問い合わせられる、プロジェクトおよびビルドの変数の一部です。

- ``PROJECT_NAME``: プロジェクトの名前。プロジェクトの CMakeLists.txt で設定します。
- ``PROJECT_DIR``: プロジェクトの CMakeLists を含むプロジェクトディレクトリの絶対パス。``CMAKE_SOURCE_DIR`` と同じです。
- ``COMPONENTS``: このビルドに含まれるすべてのコンポーネントの名前。セミコロン区切りの CMake リストです。
- ``IDF_VER``: ESP-IDF の Git バージョン（``git describe`` の結果）
- ``IDF_VERSION_MAJOR``、``IDF_VERSION_MINOR``、``IDF_VERSION_PATCH``: 条件式で使う ESP-IDF バージョンの構成要素。``IDF_VER`` より精度は低いです。``v4.0-dev-*``、``v4.0-beta1``、``v4.0-rc1``、``v4.0`` はすべて同じ ``IDF_VERSION_*`` になりますが、``IDF_VER`` は異なります。
- ``IDF_TARGET``: プロジェクトをビルドするターゲットの名前。
- ``PROJECT_VER``: プロジェクトのバージョン。

  * ``CONFIG_APP_PROJECT_VER_FROM_CONFIG`` が設定されている場合は、``CONFIG_APP_PROJECT_VER`` の値を使います。
  * そうでなく、プロジェクトの CMakeLists.txt で ``PROJECT_VER`` が設定されていれば、その値を使います。
  * そうでなく、``PROJECT_DIR/version.txt`` があれば、その内容を ``PROJECT_VER`` として使います。
  * そうでなく、CMakeLists.txt の ``project()`` 呼び出しに ``project(... VERSION x.y.z.w )`` のように ``VERSION`` 引数があれば、それを ``PROJECT_VER`` として使います。``VERSION`` 引数は `CMake の標準 <https://cmake.org/cmake/help/v3.22/command/project.html>`_ に従う必要があります。
  * そうでなく、プロジェクトが Git リポジトリの中にあれば、git describe の出力を使います。
  * それ以外では、``PROJECT_VER`` は "1" になります。
- ``EXTRA_PARTITION_SUBTYPES``: 追加のパーティションサブタイプの CMake リスト。各サブタイプの説明は、``type_name, subtype_name, numeric_value`` 形式のカンマ区切り文字列です。コンポーネントは、このリストへ追加することで新しいサブタイプを加えられます。

ほかのビルドプロパティは :ref:`ここ <cmake-build-properties>` にあります。


.. _component_build_control:

コンポーネントのコンパイルを制御する
------------------------------------

.. highlight:: cmake

特定のコンポーネントに属するソースファイルをコンパイルするとき、コンパイラオプションを渡すには `target_compile_options`_ を使います::

  target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-unused-variable)

コンパイルフラグを 1 つのソースファイルに適用するには、CMake の `set_source_files_properties`_ を使います::

    set_source_files_properties(mysrc.c
        PROPERTIES COMPILE_FLAGS
        -Wno-unused-variable
    )

上流のコードが警告を出すときに役立ちます。

.. note::

    ``idf_component_register`` の ``SRC_DIRS`` でソースファイルを集めている場合、CMake の `set_source_files_properties`_ は使えません。詳細は :ref:`cmake-file-globbing` を参照してください。

これらのコマンドは、コンポーネントの CMakeLists で ``idf_component_register`` を呼び出したあとに置きます。

.. only:: esp32p4

    .. _cmake-llvm-optimizations:

    LLVM Optimizations
    ^^^^^^^^^^^^^^^^^^

    ESP-IDF can apply extra LLVM/Clang optimizations to selected sources. Enable the options in menuconfig. Mark a component or a file list in CMake. ESP-IDF sets the corresponding compiler flags, so projects do not write those flags by hand.

    英語版の `プロジェクト設定メニュー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/kconfig/project-configuration-guide.html#project-configuration-menu>`_ で、Compiler options > LLVM optimizations の下の ``CONFIG_COMPILER_LLVM_MEMCPY_OPTIMIZATION`` を有効にします。 Flags apply only to components or source files you select in CMake.

    Apply to the whole component:

    .. code-block:: cmake

      idf_component_register(SRCS "foo.c" "bar.c"
                             INCLUDE_DIRS "."
                             ENABLE_LLVM_OPT)

    Apply to one or more source files (call after ``idf_component_register``):

    .. code-block:: cmake

      idf_component_enable_llvm_opt(SRCS "foo.c" "bar.c")

    Source paths must match the paths passed to ``idf_component_register``. As with ``set_source_files_properties``, source-level selection is not supported with sources discovered through ``SRC_DIRS``.

    Third-party components such as LVGL do not call these helpers. After ``idf_component_register``, get the dependency's library target and apply the exported flags with standard CMake. ``IDF_LLVM_OPT_ALL`` holds the flags for every LLVM optimization enabled in menuconfig; ``IDF_LLVM_OPT_MEMCPY`` には、``CONFIG_COMPILER_LLVM_MEMCPY_OPTIMIZATION`` のフラグだけが入ります。 Both are empty when those options are off or the compiler is not Clang:

    Library target of the managed ``lvgl`` component (registry name :code:`lvgl__lvgl`), not its source list:

    .. code-block:: cmake

      idf_component_get_property(lvgl_lib "lvgl__lvgl" COMPONENT_LIB)
      if(IDF_LLVM_OPT_ALL)
          target_compile_options(${lvgl_lib} PRIVATE ${IDF_LLVM_OPT_ALL})
      endif()

    To apply only the memcpy optimization:

    .. code-block:: cmake

      idf_component_get_property(lvgl_lib "lvgl__lvgl" COMPONENT_LIB)
      if(IDF_LLVM_OPT_MEMCPY)
          target_compile_options(${lvgl_lib} PRIVATE ${IDF_LLVM_OPT_MEMCPY})
      endif()

    This does not patch the third-party CMakeLists. Do not apply it to every source in a large component; see the limitations below.

    Advanced users can append extra Clang or LLVM flags. These are applied together with any LLVM optimizations enabled in menuconfig. Omit ``SRCS`` to apply them to the whole component:

    .. code-block:: cmake

      idf_component_enable_llvm_opt(
          SRCS "foo.c"
          OPTIONS "-mllvm=-my-custom-llvm-option")

    The current menuconfig option speeds up ``memcpy`` using the RISC-V PIE extension. Install and select the Espressif Clang toolchain with ``IDF_TOOLCHAIN=clang``; IDF does not substitute flags when the active compiler is GCC. Further menuconfig options can be added later without changing the CMake enable API. See :example:`system/llvm_opt` and :example:`system/llvm_memcpy_opt`.

    Limitations:

    - Requires the Espressif Clang toolchain. ``ENABLE_LLVM_OPT``, ``idf_component_enable_llvm_opt``, ``IDF_LLVM_OPT_ALL``, and ``IDF_LLVM_OPT_MEMCPY`` have no effect when the selected compiler is not Clang.
    - Currently validated on ESP32-P4 only.
    - Apply only to hot paths. Prefer a measured file list. Results depend on alignment, size, chip revision, and flash/cache layout.
    - Do **not** enable this for the whole project or for every source in a large component. The generated code uses the PIE coprocessor. The first PIE instruction in a task that does not currently own PIE traps into the kernel, which lazy-saves the previous owner's registers and restores this task's; that switch repeats for every such task and can make the application slower overall. Extra code size (I-cache) can also hurt, but is secondary. 英語版の `FreeRTOS の IDF 向け追加機能 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/freertos_idf.html>`_ を参照してください。
    - Do not use this memcpy option from an ISR: PIE coprocessor use in interrupt context is not allowed and aborts.
    - Do not treat the CMake markers as a global ``-O`` replacement.


.. _component-configuration:

コンポーネントの設定
======================

各コンポーネントは、``CMakeLists.txt`` と並んで ``Kconfig`` を持てます。ここには、そのコンポーネントの設定メニューへ加える設定が入ります。

これらの設定は、menuconfig を実行したときの "Component Settings" メニューの下にあります。

コンポーネントの Kconfig を作るには、ESP-IDF に同梱されている Kconfig のどれかを出発点にするのが簡単です。

例は `条件付き設定を追加する`_ を参照してください。より詳しいガイドは、英語版の `コンポーネント設定ガイド <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/kconfig/component-configuration-guide.html>`_ を参照してください。


プリプロセッサ定義
==================

ESP-IDF ビルドシステムは、コマンドラインに次の C プリプロセッサ定義を加えます。

- ``ESP_PLATFORM``: ビルドが ESP-IDF の中で行われているかを判定できます。
- ``IDF_VER``: git のバージョン文字列として定義されます。タグ付きリリースなら ``v2.0``、任意のコミットなら ``v1.0-275-g0efaa4f`` のような値です。


.. _component-requirements:

コンポーネントの要件
======================

各コンポーネントをコンパイルするとき、ESP-IDF ビルドシステムは依存関係を再帰的に評価します。つまり各コンポーネントは、依存するコンポーネント（"requires"）を宣言する必要があります。


コンポーネントを書くとき
------------------------

.. code-block:: cmake

   idf_component_register(...
                          REQUIRES mbedtls
                          PRIV_REQUIRES console spiffs)

- ``REQUIRES`` には、このコンポーネントの *公開* ヘッダから #include されるヘッダを持つコンポーネントをすべて設定します。

- ``PRIV_REQUIRES`` には、このコンポーネントの *任意のソースファイル* から #include されるヘッダを持つコンポーネントを、すでに ``REQUIRES`` にない限りすべて設定します。また、このコンポーネントが正しく動くためにリンクが必要なコンポーネントも設定します。

- ``REQUIRES`` と ``PRIV_REQUIRES`` の値は、設定オプション（``CONFIG_xxx`` マクロ）に依存してはいけません。要件は設定が読み込まれる前に展開されるからです。ほかのコンポーネント変数（インクルードパスやソースファイルなど）は、設定オプションに依存できます。

- ``REQUIRES`` のどちらか、または両方を設定しなくても構いません。コンポーネントに、RTOS や libc などに必要な `共通コンポーネント要件`_ 以外の要件がない場合です。

コンポーネントが一部のターゲットチップ（``IDF_TARGET`` の値）だけに対応する場合、``idf_component_register`` の呼び出しで ``REQUIRED_IDF_TARGETS`` を指定して、その要件を表せます。この場合、コンポーネントがビルドに含まれるのに選択したターゲットに対応していなければ、ビルドシステムはエラーを出します。

.. note::

  CMake の用語では、``REQUIRES`` と ``PRIV_REQUIRES`` は、CMake 関数 ``target_link_libraries(... PUBLIC ...)`` と ``target_link_libraries(... PRIVATE ...)`` のおおよそのラッパーです。


.. _example component requirements:

コンポーネント要件の例
----------------------

``car`` コンポーネントが ``engine`` コンポーネントを使い、``engine`` が ``spark_plug`` コンポーネントを使う、という場合を考えます。

.. code-block:: none

    - autoProject/
                 - CMakeLists.txt
                 - components/ - car/ - CMakeLists.txt
                                         - car.c
                                         - car.h
                               - engine/ - CMakeLists.txt
                                         - engine.c
                                         - include/ - engine.h
                               - spark_plug/  - CMakeLists.txt
                                              - spark_plug.c
                                              - spark_plug.h


Car コンポーネント
^^^^^^^^^^^^^^^^^^

.. highlight:: c

``car.h`` は ``car`` コンポーネントの公開インターフェースです。このヘッダの宣言を使うため、``engine.h`` を直接インクルードします::

  /* car.h */
  #include "engine.h"

  #ifdef ENGINE_IS_HYBRID
  #define CAR_MODEL "Hybrid"
  #endif

car.c も ``car.h`` をインクルードします::

  /* car.c */
  #include "car.h"

そのため ``car/CMakeLists.txt`` は、``car`` が ``engine`` を要求することを宣言する必要があります。

.. code-block:: cmake

  idf_component_register(SRCS "car.c"
                    INCLUDE_DIRS "."
                    REQUIRES engine)

- ``SRCS`` は ``car`` コンポーネントのソースファイルのリストです。
- ``INCLUDE_DIRS`` は、このコンポーネントの公開インクルードディレクトリのリストです。公開インターフェースは ``car.h`` なので、``car.h`` を含むディレクトリをここに挙げます。
- ``REQUIRES`` は、このコンポーネントの公開インターフェースが要求するコンポーネントのリストです。``car.h`` は公開ヘッダで ``engine`` のヘッダをインクルードするので、ここに ``engine`` を含めます。これで、``car.h`` をインクルードするほかのコンポーネントも、必要な ``engine.h`` を再帰的にインクルードできます。


Engine コンポーネント
^^^^^^^^^^^^^^^^^^^^^

.. highlight:: c

``engine`` コンポーネントにも公開ヘッダ ``include/engine.h`` がありますが、このヘッダはより単純です::

  /* engine.h */
  #define ENGINE_IS_HYBRID

  void engine_start(void);

実装は ``engine.c`` にあります::

  /* engine.c */
  #include "engine.h"
  #include "spark_plug.h"

  ...

このコンポーネントでは、``engine`` は ``spark_plug`` に依存しますが、これは非公開の依存です。``spark_plug.h`` は ``engine.c`` のコンパイルには必要ですが、``engine.h`` のインクルードには不要です。

そのため ``engine/CMakeLists.txt`` では ``PRIV_REQUIRES`` を使えます。

.. code-block:: cmake

  idf_component_register(SRCS "engine.c"
                    INCLUDE_DIRS "include"
                    PRIV_REQUIRES spark_plug)

その結果、``car`` コンポーネントのソースファイルは、コンパイラの検索パスに ``spark_plug`` のインクルードディレクトリを加える必要がありません。コンパイルが速くなり、コンパイラのコマンドラインが不必要に長くなるのを防げます。


Spark Plug コンポーネント
^^^^^^^^^^^^^^^^^^^^^^^^^

``spark_plug`` コンポーネントは、ほかの何にも依存しません。公開ヘッダ ``spark_plug.h`` はありますが、ほかのコンポーネントのヘッダはインクルードしません。

そのため ``spark_plug/CMakeLists.txt`` に ``REQUIRES`` や ``PRIV_REQUIRES`` は不要です。

.. code-block:: cmake

  idf_component_register(SRCS "spark_plug.c"
                    INCLUDE_DIRS ".")


ソースファイルのインクルードディレクトリ
----------------------------------------

各コンポーネントのソースファイルは、``idf_component_register`` に渡した引数で指定された、次のインクルードパスでコンパイルされます。

.. code-block:: cmake

  idf_component_register(..
                         INCLUDE_DIRS "include"
                         PRIV_INCLUDE_DIRS "other")


- 現在のコンポーネントの ``INCLUDE_DIRS`` と ``PRIV_INCLUDE_DIRS``。
- ``REQUIRES`` と ``PRIV_REQUIRES`` に挙げたほかのすべてのコンポーネントの ``INCLUDE_DIRS`` （現在のコンポーネントの公開および非公開の依存すべて）。
- 再帰的に、それらのコンポーネントの ``REQUIRES`` リストの ``INCLUDE_DIRS`` すべて（このコンポーネントの依存の公開依存を、再帰的に展開したもの）。


main コンポーネントの要件
-------------------------

``main`` という名前のコンポーネントは特別です。ビルド内のほかのすべてのコンポーネントを自動的に要求します。そのため、このコンポーネントに ``REQUIRES`` や ``PRIV_REQUIRES`` を渡す必要はありません。``main`` を使わなくなったときに変える必要があるものは、:ref:`main の名前を変える <rename-main>` を参照してください。


.. _component-common-requirements:

共通コンポーネント要件
----------------------

重複を避けるため、すべてのコンポーネントは、明示しなくてもいくつかの「共通」IDF コンポーネントを自動的に要求します。これらのコンポーネントのヘッダは、常にインクルードできます。

共通コンポーネントの一覧は、cxx、esp_libc、freertos、esp_hw_support、heap、log、soc、hal、esp_rom、esp_common、esp_system、xtensa/riscv です。

.. _including-components-in-the-build:

ビルドにコンポーネントを含める
--------------------------------

- 既定では、すべてのコンポーネントがビルドに含まれます。
- ``COMPONENTS`` を、プロジェクトが直接使うコンポーネントの最小リストに設定すると、ビルドは必要なコンポーネントも含むように広がります。コンポーネントの完全なリストは次のとおりです。

  - ``COMPONENTS`` に明示したコンポーネント。
  - それらのコンポーネントの要件（再帰的に評価）。
  - すべてのコンポーネントが依存する :ref:`共通コンポーネント <component-common-requirements>`。

- ``COMPONENTS`` を必要なコンポーネントの最小リストにすると、コンパイル時間を大きく減らせます。
- ``MINIMAL_BUILD`` :ref:`ビルドプロパティ <cmake-build-properties>` を ``ON`` にすると、``COMPONENTS`` に ``main`` だけを含めるショートカットになります。ビルドに含まれるのは、:ref:`共通コンポーネント <component-common-requirements>`、``main`` コンポーネント、およびそれに直接・間接に結び付くすべての依存です。``MINIMAL_BUILD`` が有効なときに ``COMPONENTS`` も定義されていると、``COMPONENTS`` が優先されます。

.. note::

   最小のコンポーネントリストを使うと、esp_psram や espcoredump が提供する機能や設定は、既定ではプロジェクトから使えないことがあります。``COMPONENTS`` を使うときは、必要なコンポーネントがすべて含まれるようにしてください。同様に ``MINIMAL_BUILD`` を使うときは、コンポーネント登録の ``REQUIRES`` または ``PRIV_REQUIRES`` に、必要なコンポーネントをすべて指定してください。

.. _component-circular-dependencies:

循環依存
--------

プロジェクトには、コンポーネント A がコンポーネント B を要求し（``REQUIRES`` または ``PRIV_REQUIRES``）、コンポーネント B がコンポーネント A を要求する、という関係があり得ます。これを依存の循環、または循環依存と呼びます。

CMake は通常、リンカのコマンドラインでコンポーネントライブラリ名を 2 回繰り返すことで、循環依存を自動的に扱います。ただしこの方法が常に効くとは限らず、"Undefined reference to ..." というリンカエラーでビルドが失敗することがあります。循環依存の中のコンポーネントが定義するシンボルを参照しています。大きな循環依存、つまり A > B > C > D > A のときに特に起こりやすいです。

最良の解決は、循環依存がなくなるようにコンポーネントを再構成することです。多くの場合、循環依存のないソフトウェア構成は、モジュール性と層の明確さという望ましい性質を持ち、長期的に保守しやすくなります。ただし、循環依存を取り除けるとは限りません。

循環依存によるリンカエラーを回避する最も単純な回避策は、コンポーネントライブラリの 1 つの CMake プロパティ `LINK_INTERFACE_MULTIPLICITY`_ を増やすことです。CMake は、このライブラリとその依存を、リンカのコマンドラインで 2 回より多く繰り返します。

たとえば次のとおりです。

.. code-block:: cmake

    set_property(TARGET ${COMPONENT_LIB} APPEND PROPERTY LINK_INTERFACE_MULTIPLICITY 3)

- この行は、コンポーネントの CMakeLists.txt で ``idf_component_register`` のあとに置きます。
- 可能なら、多くのほかのコンポーネントに依存して循環依存を作っているコンポーネントに、この行を置きます。循環の一部である任意のコンポーネントに置くこともできます。リンカエラーに出ているソースファイルを持つコンポーネント、またはリンカエラーに出ているシンボルを定義するコンポーネントから始めるのがよいでしょう。
- 通常は値を 3 に増やす（既定は 2）だけで足ります。効かなければ、さらに増やしてみてください。
- このオプションを加えると、リンカのコマンドラインが長くなり、リンクの段階が遅くなります。


高度な回避策: 未定義シンボル
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

循環依存の原因が 1 つか 2 つのシンボルだけで、ほかの依存は直線的な場合、リンカエラーを避ける別の方法があります。「逆」依存に必要な特定のシンボルを、リンク時の未定義シンボルとして指定します。

たとえば、コンポーネント A がコンポーネント B に依存し、コンポーネント B もコンポーネント A の ``reverse_ops`` を参照する必要がある（ほかは不要）場合、コンポーネント B の CMakeLists.txt に次のような行を加えると、リンク時に循環を解決できます。

.. code-block:: cmake

    # This symbol is provided by 'Component A' at link time
    target_link_libraries(${COMPONENT_LIB} INTERFACE "-u reverse_ops")

- ``-u`` 引数は、依存の順序に関係なく、リンカが常にこのシンボルをリンクに含めることを意味します。
- この行は、コンポーネントの CMakeLists.txt で ``idf_component_register`` のあとに置きます。
- コンポーネント B がコンポーネント A のヘッダにアクセスする必要がなく、少数のシンボルにリンクするだけなら、B から A への ``REQUIRES`` の代わりにこの行を使えます。ビルドシステムでのコンポーネント構造がさらに単純になります。

この CMake 関数の詳細は、`target_link_libraries`_ のドキュメントを参照してください。


.. _component-requirements-implementation:

ビルドシステム実装での要件
----------------------------

- CMake の設定処理のごく早い段階で、スクリプト ``expand_requirements.cmake`` が実行されます。このスクリプトは、すべてのコンポーネントの CMakeLists.txt を部分的に評価し、コンポーネント要件のグラフを作ります（この :ref:`グラフには循環があり得ます <component-circular-dependencies>`）。グラフは、ビルドディレクトリに ``component_depends.cmake`` を生成するために使われます。
- メインの CMake プロセスがこのファイルをインクルードし、ビルドに含めるコンポーネントのリスト（内部変数 ``BUILD_COMPONENTS``）を決めます。``BUILD_COMPONENTS`` は依存が先に来るようにソートされますが、コンポーネント依存グラフには循環があるため、すべてのコンポーネントで保証はできません。同じコンポーネントの集合と依存であれば、順序は決定的であるべきです。
- ``BUILD_COMPONENTS`` の値は、CMake が "Component names: " としてログに出します。
- そのあと、ビルドに含まれるコンポーネントの設定が評価されます。
- 各コンポーネントは通常どおりビルドに含まれ、CMakeLists.txt がもう一度評価されて、コンポーネントライブラリがビルドへ追加されます。


コンポーネント依存の順序
^^^^^^^^^^^^^^^^^^^^^^^^

``BUILD_COMPONENTS`` の中のコンポーネントの順序は、ビルド中のほかの順序も決めます。

- :ref:`project_include.cmake` ファイルがプロジェクトにインクルードされる順序。
- コンパイル用のヘッダパスのリストが生成される順序（``-I`` 引数）。あるコンポーネントのソースファイルには、そのコンポーネントの依存のヘッダパスだけがコンパイラへ渡されます。


リンク時の依存を追加する
^^^^^^^^^^^^^^^^^^^^^^^^

.. highlight:: cmake

The ESP-IDF CMake helper function ``idf_component_add_link_dependency`` adds a link-only dependency between one component and another. In almost all cases, it is better to use the ``PRIV_REQUIRES`` feature in ``idf_component_register`` to create a dependency. However, in some cases, it's necessary to add the link-time dependency of another component to this component, i.e., the reverse order to ``PRIV_REQUIRES`` （例: 英語版の `SPI Flash ドライバーの上書き <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/spi_flash_override_driver.html>`_）。

To make another component depend on this component at link time::

  idf_component_add_link_dependency(FROM other_component)

Place this line after the line with ``idf_component_register``.

It's also possible to specify both components by name::

  idf_component_add_link_dependency(FROM other_component TO that_component)


.. _override_project_config:
.. _プロジェクトの一部を上書きする:

Overriding Parts of the Project
===============================

.. _project_include.cmake:

Project_include.cmake
---------------------

For components that have build requirements that must be evaluated before any component CMakeLists files are evaluated, you can create a file called ``project_include.cmake`` in the component directory. This CMake file is included when ``project.cmake`` is evaluating the entire project.

``project_include.cmake`` files are used inside ESP-IDF, for defining project-wide build features such as ``esptool`` command line arguments and the ``bootloader`` "special app".

Unlike component ``CMakeLists.txt`` files, when including a ``project_include.cmake`` file the current source directory (``CMAKE_CURRENT_SOURCE_DIR`` and working directory) is the project directory. Use the variable ``COMPONENT_DIR`` for the absolute directory of the component.

Note that ``project_include.cmake`` isn't necessary for the most common component uses, such as adding include directories to the project, or ``LDFLAGS`` to the final linking step. These values can be customized via the ``CMakeLists.txt`` file itself. 詳細は `任意のプロジェクト変数`_ を参照してください。

``project_include.cmake`` files are included in the order given in ``BUILD_COMPONENTS`` variable (as logged by CMake). This means that a component's ``project_include.cmake`` file will be included after it's all dependencies' ``project_include.cmake`` files, unless both components are part of a dependency cycle. This is important if a ``project_include.cmake`` file relies on variables set by another component. See also :ref:`above <component-requirements-implementation>`.

Take great care when setting variables or targets in a ``project_include.cmake`` file. As the values are included in the top-level project CMake pass, they can influence or break functionality across all components!


Kconfig.projbuild
-----------------

This is an equivalent to ``project_include.cmake`` for :ref:`component-configuration` Kconfig files. If you want to include configuration options at the top level of menuconfig, rather than inside the "Component Configuration" sub-menu, then these can be defined in the Kconfig.projbuild file alongside the ``CMakeLists.txt`` file.

Take care when adding configuration values in this file, as they will be included across the entire project configuration. Where possible, it's generally better to create a Kconfig file for :ref:`component-configuration`.

詳細は、英語版の `Kconfig ファイル <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/kconfig/configuration_structure.html#kconfig-files>`_ を参照してください。

Wrappers to Redefine or Extend Existing Functions
-------------------------------------------------

Thanks to the linker's wrap feature, it is possible to redefine or extend the behavior of an existing ESP-IDF function. To do so, you will need to provide the following CMake declaration in your project's ``CMakeLists.txt`` file:

.. code-block:: cmake

    target_link_libraries(${COMPONENT_LIB} INTERFACE "-Wl,--wrap=function_to_redefine")

Where ``function_to_redefine`` is the name of the function to redefine or extend. This option will let the linker replace all the calls to ``function_to_redefine`` functions in the binary libraries with calls to ``__wrap_function_to_redefine`` function. Thus, you must define this new symbol in your application.

The linker will provide a new symbol named ``__real_function_to_redefine`` which points to the former implementation of the function to redefine. It can be called from the new implementation, making it an extension of the former one.

This mechanism is shown in the example :example:`build_system/wrappers`. Check :idf_file:`examples/build_system/wrappers/README.md` for more details.


Override the Default Bootloader
-------------------------------

Thanks to the optional ``bootloader_components`` directory present in your ESP-IDF project, it is possible to override the default ESP-IDF bootloader. To do so, a new ``bootloader_components/main`` component should be defined, which will make the project directory tree look like the following:

    - myProject/
                 - CMakeLists.txt
                 - sdkconfig
                 - bootloader_components/ - main/ - CMakeLists.txt
                                                  - Kconfig
                                                  - my_bootloader.c
                 - main/       - CMakeLists.txt
                               - app_main.c

                 - build/


Here, the ``my_bootloader.c`` file becomes source code for the new bootloader, which means that it will need to perform all the required operations to set up and load the ``main`` application from flash.

It is also possible to conditionally replace the bootloader depending on a certain condition, such as the target for example. This can be achieved thanks to the ``BOOTLOADER_IGNORE_EXTRA_COMPONENT`` CMake variable. This list can be used to tell the ESP-IDF bootloader project to ignore and not compile the given components present in ``bootloader_components``. For example, if one wants to use the default bootloader for ESP32 target, then ``myProject/CMakeLists.txt`` should look like the following::

    include($ENV{IDF_PATH}/tools/cmake/project.cmake)

    if(${IDF_TARGET} STREQUAL "esp32")
        set(BOOTLOADER_IGNORE_EXTRA_COMPONENT "main")
    endif()

    project(main)

It is important to note that this can also be used for any other bootloader components than ``main``. In all cases, the prefix ``bootloader_component`` must not be specified.

See :example:`custom_bootloader/bootloader_override` for an example of overriding the default bootloader.

Similarly to regular applications, it is possible to include external components, not placed in `bootloader_component`, as part of the bootloader build thanks to the build property ``BOOTLOADER_EXTRA_COMPONENT_DIRS``. It can either refer to a directory that contains several components, or refer to a single component. For example:

    include($ENV{IDF_PATH}/tools/cmake/project.cmake)

    idf_build_set_property(BOOTLOADER_EXTRA_COMPONENT_DIRS "/path/to/extra/component/" APPEND)

    project(main)

See :example:`custom_bootloader/bootloader_extra_dir` for an example of adding extra components to the bootloader build.

.. _config_only_component:

Configuration-Only Components
=============================

Special components which contain no source files, only ``Kconfig.projbuild`` and ``Kconfig``, can have a one-line ``CMakeLists.txt`` file which calls the function ``idf_component_register()`` with no arguments specified. This function will include the component in the project build, but no library will be built *and* no header files will be added to any included paths.


Debugging CMake
===============

For full details about CMake_ and CMake commands, see the `CMake v3.22 documentation`_.

Some tips for debugging the ESP-IDF CMake-based build system:

- When CMake runs, it prints quite a lot of diagnostic information including lists of components and component paths.
- Running ``cmake -DDEBUG=1`` will produce more verbose diagnostic output from the IDF build system.
- Running ``cmake`` with the ``--trace`` or ``--trace-expand`` options will give a lot of information about control flow. See the `cmake command line documentation`_.

When included from a project CMakeLists file, the ``project.cmake`` file defines some utility modules and global variables and then sets ``IDF_PATH`` if it was not set in the system environment.

It also defines an overridden custom version of the built-in CMake_ ``project`` function. This function is overridden to add all of the ESP-IDF specific project functionality.


.. _warn-undefined-variables:

Warning On Undefined Variables
------------------------------

By default, the function of warnings on undefined variables is disabled.

To enable this function, we can pass the ``--warn-uninitialized`` flag to CMake_ or pass the ``--cmake-warn-uninitialized`` flag to ``idf.py`` so it will print a warning if an undefined variable is referenced in the build. This can be very useful to find buggy CMake files.

Browse the :idf_file:`/tools/cmake/project.cmake` file and supporting functions in :idf:`/tools/cmake/` for more details.


.. _component_cmakelists_example:
.. _コンポーネント CMakeLists の例:


Example Component CMakeLists
============================

Because the build environment tries to set reasonable defaults that will work most of the time, component ``CMakeLists.txt`` can be very small or even empty （`最小のコンポーネント CMakeLists`_ を参照）。 However, overriding `preset_component_variables`_ is usually required for some functionality.

Here are some more advanced examples of component CMakeLists files.


.. _add_conditional_config:
.. _条件付き設定を追加する:

Adding Conditional Configuration
--------------------------------

The configuration system can be used to conditionally compile some files depending on the options selected in the project configuration.

.. highlight:: none

``Kconfig``::

    config FOO_ENABLE_BAR
        bool "Enable the BAR feature."
        help
            This enables the BAR feature of the FOO component.

``CMakeLists.txt``::

    set(srcs "foo.c" "more_foo.c")

    if(CONFIG_FOO_ENABLE_BAR)
        list(APPEND srcs "bar.c")
    endif()

   idf_component_register(SRCS "${srcs}"
                        ...)

This example makes use of the CMake `if <cmake if_>`_ function and `list APPEND <cmake list_>`_ function.

This can also be used to select or stub out an implementation, as such:

``Kconfig``::

    config ENABLE_LCD_OUTPUT
        bool "Enable LCD output."
        help
            Select this if your board has an LCD.

    config ENABLE_LCD_CONSOLE
        bool "Output console text to LCD"
        depends on ENABLE_LCD_OUTPUT
        help
            Select this to output debugging output to the LCD

    config ENABLE_LCD_PLOT
        bool "Output temperature plots to LCD"
        depends on ENABLE_LCD_OUTPUT
        help
            Select this to output temperature plots

.. highlight:: cmake

``CMakeLists.txt``::

    if(CONFIG_ENABLE_LCD_OUTPUT)
       set(srcs lcd-real.c lcd-spi.c)
    else()
       set(srcs lcd-dummy.c)
    endif()

    # We need font if either console or plot is enabled
    if(CONFIG_ENABLE_LCD_CONSOLE OR CONFIG_ENABLE_LCD_PLOT)
       list(APPEND srcs "font.c")
    endif()

    idf_component_register(SRCS "${srcs}"
                        ...)


Conditions Which Depend on the Target
-------------------------------------

The current target is available to CMake files via ``IDF_TARGET`` variable.

In addition to that, if target ``xyz`` is used (``IDF_TARGET=xyz``), then Kconfig variable ``CONFIG_IDF_TARGET_XYZ`` will be set.

Note that component dependencies may depend on ``IDF_TARGET`` variable, but not on Kconfig variables. Also one can not use Kconfig variables in ``include`` statements in CMake files, but ``IDF_TARGET`` can be used in such context.


Source Code Generation
----------------------

Some components will have a situation where a source file isn't supplied with the component itself but has to be generated from another file. Say our component has a header file that consists of the converted binary data of a BMP file, converted using a hypothetical tool called bmp2h. The header file is then included in as C source file called graphics_lib.c::

    add_custom_command(OUTPUT logo.h
         COMMAND bmp2h -i ${COMPONENT_DIR}/logo.bmp -o logo.h
         DEPENDS ${COMPONENT_DIR}/logo.bmp
         VERBATIM)

    add_custom_target(logo DEPENDS logo.h)
    add_dependencies(${COMPONENT_LIB} logo)

    set_property(DIRECTORY "${COMPONENT_DIR}" APPEND PROPERTY
         ADDITIONAL_CLEAN_FILES logo.h)

This answer is adapted from the `CMake FAQ entry <cmake faq generated files_>`_, which contains some other examples that will also work with ESP-IDF builds.

In this example, logo.h will be generated in the current directory (the build directory) while logo.bmp comes with the component and resides under the component path. Because logo.h is a generated file, it should be cleaned when the project is cleaned. For this reason, it is added to the `ADDITIONAL_CLEAN_FILES`_ property.

.. note::

   If generating files as part of the project CMakeLists.txt file, not a component CMakeLists.txt, then use build property ``PROJECT_DIR`` instead of ``${COMPONENT_DIR}`` and ``${PROJECT_NAME}.elf`` instead of ``${COMPONENT_LIB}``.)

If a a source file from another component included ``logo.h``, then ``add_dependencies`` would need to be called to add a dependency between the two components, to ensure that the component source files were always compiled in the correct order.


.. _cmake_embed_data:

Embedding Binary Data
---------------------

Sometimes you have a file with some binary or text data that you'd like to make available to your component, but you don't want to reformat the file as a C source.

You can specify argument ``EMBED_FILES`` in the component registration, giving space-delimited names of the files to embed::

  idf_component_register(...
                         EMBED_FILES server_root_cert.der)

Or if the file is a string, you can use the variable ``EMBED_TXTFILES``. This will embed the contents of the text file as a null-terminated string::

  idf_component_register(...
                         EMBED_TXTFILES server_root_cert.pem)

.. highlight:: c

The file's contents will be added to the .rodata section in flash, and are available via symbol names as follows::

  extern const uint8_t server_root_cert_pem_start[] asm("_binary_server_root_cert_pem_start");
  extern const uint8_t server_root_cert_pem_end[]   asm("_binary_server_root_cert_pem_end");

The names are generated from the full name of the file, as given in ``EMBED_FILES``. Characters /, ., etc. are replaced with underscores. The _binary prefix in the symbol name is added by objcopy and is the same for both text and binary files.

.. highlight:: cmake

To embed a file into a project, rather than a component, you can call the function ``target_add_binary_data`` like this::

  target_add_binary_data(myproject.elf "main/data.bin" TEXT)

Place this line after the ``project()`` line in your project CMakeLists.txt file. Replace ``myproject.elf`` with your project name. The final argument can be ``TEXT`` to embed a null-terminated string, or ``BINARY`` to embed the content as-is.

Use the optional ``ALIGN`` argument to align the embedded data's start symbol to a positive power of two. For example, to align binary data to 16 bytes::

  target_add_binary_data(myproject.elf "main/data.bin" BINARY ALIGN 16)

For an example of using this technique, see the "main" component of the file_serving example :example_file:`protocols/http_server/file_serving/main/CMakeLists.txt` - two files are loaded at build time and linked into the firmware.

.. highlight:: cmake

It is also possible to embed a generated file::

  add_custom_command(OUTPUT my_processed_file.bin
                    COMMAND my_process_file_cmd my_unprocessed_file.bin)
  target_add_binary_data(my_target "my_processed_file.bin" BINARY)

In the example above, ``my_processed_file.bin`` is generated from ``my_unprocessed_file.bin`` through some command ``my_process_file_cmd``, then embedded into the target.

To specify a dependence on a target, use the ``DEPENDS`` argument::

  add_custom_target(my_process COMMAND ...)
  target_add_binary_data(my_target "my_embed_file.bin" BINARY DEPENDS my_process)

The ``DEPENDS`` argument to ``target_add_binary_data`` ensures that the target executes first.


Code and Data Placements
------------------------

ESP-IDF has a feature called linker script generation that enables components to define where its code and data will be placed in memory through linker fragment files. These files are processed by the build system, and is used to augment the linker script used for linking app binary. 英語版の `リンカスクリプト生成 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/linker-script-generation.html>`_ に、クイックスタートと仕組みの説明があります。


.. _component-build-full-override:

Fully Overriding the Component Build Process
--------------------------------------------

.. highlight:: cmake

Obviously, there are cases where all these recipes are insufficient for a certain component, for example when the component is basically a wrapper around another third-party component not originally intended to be compiled under this build system. In that case, it's possible to forego the ESP-IDF build system entirely by using a CMake feature called ExternalProject_. Example component CMakeLists::

  # External build process for quirc, runs in source dir and
  # produces libquirc.a
  externalproject_add(quirc_build
      PREFIX ${COMPONENT_DIR}
      SOURCE_DIR ${COMPONENT_DIR}/quirc
      CONFIGURE_COMMAND ""
      BUILD_IN_SOURCE 1
      BUILD_COMMAND make CC=${CMAKE_C_COMPILER} libquirc.a
      INSTALL_COMMAND ""
      )

   # Add libquirc.a to the build process
   add_library(quirc STATIC IMPORTED GLOBAL)
   add_dependencies(quirc quirc_build)

   set_target_properties(quirc PROPERTIES IMPORTED_LOCATION
        ${COMPONENT_DIR}/quirc/libquirc.a)
   set_target_properties(quirc PROPERTIES INTERFACE_INCLUDE_DIRECTORIES
        ${COMPONENT_DIR}/quirc/lib)

   set_directory_properties( PROPERTIES ADDITIONAL_CLEAN_FILES
        "${COMPONENT_DIR}/quirc/libquirc.a")

(The above CMakeLists.txt can be used to create a component named ``quirc`` that builds the quirc_ project using its own Makefile.)

- ``externalproject_add`` defines an external build system.

  - ``SOURCE_DIR``, ``CONFIGURE_COMMAND``, ``BUILD_COMMAND`` and ``INSTALL_COMMAND`` should always be set. ``CONFIGURE_COMMAND`` can be set to an empty string if the build system has no "configure" step. ``INSTALL_COMMAND`` will generally be empty for ESP-IDF builds.
  - Setting ``BUILD_IN_SOURCE`` means the build directory is the same as the source directory. Otherwise, you can set ``BUILD_DIR``.
  - Consult the ExternalProject_ documentation for more details about ``externalproject_add()``

- The second set of commands adds a library target, which points to the "imported" library file built by the external system. Some properties need to be set in order to add include directories and tell CMake where this file is.
- Finally, the generated library is added to `ADDITIONAL_CLEAN_FILES`_. This means ``make clean`` will delete this library. (Note that the other object files from the build won't be deleted.)


.. _ADDITIONAL_CLEAN_FILES_note:

ExternalProject Dependencies and Clean Builds
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

CMake has some unusual behavior around external project builds:

- `ADDITIONAL_CLEAN_FILES`_ only works when "make" or "ninja" is used as the build system. If an IDE build system is used, it won't delete these files when cleaning.
- However, the ExternalProject_ configure & build commands will *always* be re-run after a clean is run.
- Therefore, there are two alternative recommended ways to configure the external build command:

    1. Have the external ``BUILD_COMMAND`` run a full clean compile of all sources. The build command will be run if any of the dependencies passed to ``externalproject_add`` with ``DEPENDS`` have changed, or if this is a clean build (ie any of ``idf.py clean``, ``ninja clean``, or ``make clean`` was run.)
    2. Have the external ``BUILD_COMMAND`` be an incremental build command. Pass the parameter ``BUILD_ALWAYS 1`` to ``externalproject_add``. This means the external project will be built each time a build is run, regardless of dependencies. This is only recommended if the external project has correct incremental build behavior, and doesn't take too long to run.

The best of these approaches for building an external project will depend on the project itself, its build system, and whether you anticipate needing to frequently recompile the project.


.. _custom-sdkconfig-defaults:

Custom Sdkconfig Defaults
=========================

.. note::

  ``sdkconfig.defaults`` の詳細は、英語版の `sdkconfig.defaults ファイル <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/kconfig/configuration_structure.html#sdkconfig-defaults-file>`_ を参照してください。

For example projects or other projects where you don't want to specify a full sdkconfig configuration, but you do want to override some key values from the ESP-IDF defaults, it is possible to create a file ``sdkconfig.defaults`` in the project directory. This file will be used when creating a new config from scratch, or when any new config value hasn't yet been set in the ``sdkconfig`` file.

To override the name of this file or to specify multiple files, set the ``SDKCONFIG_DEFAULTS`` environment variable or set ``SDKCONFIG_DEFAULTS`` in top-level ``CMakeLists.txt``. File names that are not specified as full paths are resolved relative to current project's directory.

When specifying multiple files, use a semicolon as the list separator. Files listed first will be applied first. If a particular key is defined in multiple files, the definition in the latter file will override definitions from former files.

Some of the IDF examples include a ``sdkconfig.ci`` file. This is part of the continuous integration (CI) test framework and is ignored by the normal build process.


Target-dependent Sdkconfig Defaults
-----------------------------------

If and only if an ``sdkconfig.defaults`` file exists, the build system will also attempt to load defaults from an ``sdkconfig.defaults.TARGET_NAME`` file, where ``TARGET_NAME`` is the value of ``IDF_TARGET``. For example, for ``esp32`` target, default settings will be taken from ``sdkconfig.defaults`` first, and then from ``sdkconfig.defaults.esp32``. If there are no generic default settings, an empty ``sdkconfig.defaults`` still needs to be created if the build system should recognize any additional target-dependent ``sdkconfig.defaults.TARGET_NAME`` files.

If ``SDKCONFIG_DEFAULTS`` is used to override the name of defaults file/files, the name of target-specific defaults file will be derived from ``SDKCONFIG_DEFAULTS`` value/values using the rule above. When there are multiple files in ``SDKCONFIG_DEFAULTS``, target-specific file will be applied right after the file bringing it in, before all latter files in ``SDKCONFIG_DEFAULTS``

For the following example, suppose the build target is ``esp32`` and these files exist in the project directory:

.. code-block:: none

    sdkconfig.defaults
    sdkconfig.defaults.esp32
    sdkconfig_devkit1

**Example 1**: ``SDKCONFIG_DEFAULTS="sdkconfig.defaults;sdkconfig_devkit1"``

The build system will apply the files in this order:

1. ``sdkconfig.defaults``.
2. ``sdkconfig.defaults.esp32`` - build system will always try to load target specific variation of every file listed in ``SDKCONFIG_DEFAULTS``.
3. ``sdkconfig_devkit1``.
4. The build system will also attempt to load a file named ``sdkconfig_devkit1.esp32``, but because there is no file with this name, no additional file will be loaded.

**Example 2**: ``SDKCONFIG_DEFAULTS="sdkconfig_devkit1"``

The build system will apply the files in this order:

1. ``sdkconfig_devkit1``.
2. The build system will also attempt to load a file named ``sdkconfig_devkit1.esp32``, but because there is no file with this name, no additional file will be loaded.

.. warning::

    In the second example, the standard ``sdkconfig.defaults`` (or its target specific variation) is not applied, because it was not explicitly included in ``SDKCONFIG_DEFAULTS``.

プロジェクト設定の仕組みの詳細は、英語版の `プロジェクト設定ガイド <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/kconfig/project-configuration-guide.html>`_ を参照してください。設定ファイルのより低レベルの情報は、英語版の `設定ファイルの構造と関係 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/kconfig/configuration_structure.html>`_ を参照してください。

.. _flash_parameters:

Flash Arguments
===============

There are some scenarios that we want to flash the target board without IDF. For this case we want to save the built binaries, esptool and esptool write-flash arguments. It's simple to write a script to save binaries and esptool.

After running a project build, the build directory contains binary output files (``.bin`` files) for the project and also the following flashing data files:

- ``flash_project_args`` contains arguments to flash the entire project (app, bootloader, partition table, PHY data if this is configured).
- ``flash_app_args`` contains arguments to flash only the app.
- ``flash_bootloader_args`` contains arguments to flash only the bootloader.

.. highlight:: bash

You can pass any of these flasher argument files to ``esptool`` as follows::

  esptool --chip esp32 write-flash @build/flash_project_args

Alternatively, it is possible to manually copy the parameters from the argument file and pass them on the command line.

The build directory also contains a generated file ``flasher_args.json`` which contains project flash information, in JSON format. This file is used by ``idf.py`` and can also be used by other tools which need information about the project build.


Building the Bootloader
=======================

The bootloader is a special "subproject" inside :idf:`/components/bootloader/subproject`. It has its own project CMakeLists.txt file and builds separate .ELF and .BIN files to the main project. However, it shares its configuration and build directory with the main project.

The subproject is inserted as an external project from the top-level project, by the file :idf_file:`/components/bootloader/project_include.cmake`. The main build process runs CMake for the subproject, which includes discovering components (a subset of the main components) and generating a bootloader-specific config (derived from the main ``sdkconfig``).


.. _write-pure-component:
.. _純粋な CMake コンポーネントを書く:

Writing Pure CMake Components
=============================

The ESP-IDF build system "wraps" CMake with the concept of "components", and helper functions to automatically integrate these components into a project build.

However, underneath the concept of "components" is a full CMake build system. It is also possible to make a component which is pure CMake.

.. highlight:: cmake

Here is an example minimal "pure CMake" component CMakeLists file for a component named ``json``::

  add_library(json STATIC
  cJSON/cJSON.c
  cJSON/cJSON_Utils.c)

  target_include_directories(json PUBLIC cJSON)

- This is actually an equivalent declaration to the `espressif/cjson <https://github.com/espressif/idf-extra-components/tree/master/cjson>`_ managed component.
- This file is quite simple as there are not a lot of source files. For components with a large number of files, the globbing behavior of ESP-IDF's component logic can make the component CMakeLists style simpler.)
- Any time a component adds a library target with the component name, the ESP-IDF build system will automatically add this to the build, expose public include directories, etc. If a component wants to add a library target with a different name, dependencies will need to be added manually via CMake commands.


Using Third-Party CMake Projects with Components
================================================

CMake is used for a lot of open-source C and C++ projects — code that users can tap into for their applications. One of the benefits of having a CMake build system is the ability to import these third-party projects, sometimes even without modification! This allows for users to be able to get functionality that may not yet be provided by a component, or use another library for the same functionality.

.. highlight:: cmake

Importing a library might look like this for a hypothetical library ``foo`` to be used in the ``main`` component::

  # Register the component
  idf_component_register(...)

  # Set values of hypothetical variables that control the build of `foo`
  set(FOO_BUILD_STATIC OFF)
  set(FOO_BUILD_TESTS OFF)

  # Create and import the library targets
  add_subdirectory(foo)

  # Publicly link `foo` to `main` component
  target_link_libraries(main PUBLIC foo)

For an actual example, take a look at :example:`build_system/cmake/import_lib`. Take note that what needs to be done in order to import the library may vary. It is recommended to read up on the library's documentation for instructions on how to import it from other projects. Studying the library's CMakeLists.txt and build structure can also be helpful.

It is also possible to wrap a third-party library to be used as a component in this manner. For example, the :component:`mbedtls` component is a wrapper for Espressif's fork of `mbedtls <https://github.com/Mbed-TLS/mbedtls>`_. See its :component_file:`component CMakeLists.txt <mbedtls/CMakeLists.txt>`.

The CMake variable ``ESP_PLATFORM`` is set to 1 whenever the ESP-IDF build system is being used. Tests such as ``if (ESP_PLATFORM)`` can be used in generic CMake code if special IDF-specific logic is required.


Using ESP-IDF Components from External Libraries
------------------------------------------------

The above example assumes that the external library ``foo`` (or ``tinyxml`` in the case of the ``import_lib`` example) doesn't need to use any ESP-IDF APIs apart from common APIs such as libc, libstdc++, etc. If the external library needs to use APIs provided by other ESP-IDF components, this needs to be specified in the external CMakeLists.txt file by adding a dependency on the library target ``idf::<componentname>``.

For example, in the ``foo/CMakeLists.txt`` file::

  add_library(foo bar.c fizz.cpp buzz.cpp)

  if(ESP_PLATFORM)
    # On ESP-IDF, bar.c needs to include esp_flash.h from the spi_flash component
    target_link_libraries(foo PRIVATE idf::spi_flash)
  endif()


Using Prebuilt Libraries with Components
========================================

.. highlight:: cmake

Another possibility is that you have a prebuilt static library (``.a`` file), built by some other build process.

The ESP-IDF build system provides a utility function ``add_prebuilt_library`` for users to be able to easily import and use prebuilt libraries::

  add_prebuilt_library(target_name lib_path [REQUIRES req1 req2 ...] [PRIV_REQUIRES req1 req2 ...])

where:

- ``target_name``- name that can be used to reference the imported library, such as when linking to other targets
- ``lib_path``- path to prebuilt library; may be an absolute or relative path to the component directory

Optional arguments ``REQUIRES`` and ``PRIV_REQUIRES`` specify dependency on other components. These have the same meaning as the arguments for ``idf_component_register``.

Take note that the prebuilt library must have been compiled for the same target as the consuming project. Configuration relevant to the prebuilt library must also match. If not paid attention to, these two factors may contribute to subtle bugs in the app.

For an example, take a look at :example:`build_system/cmake/import_prebuilt`.


Using ESP-IDF in Custom CMake Projects
======================================

ESP-IDF provides a template CMake project for easily creating an application. However, in some instances the user might already have an existing CMake project or may want to create a custom one. In these cases it is desirable to be able to consume IDF components as libraries to be linked to the user's targets (libraries/executables).

It is possible to do so by using the :ref:`build system APIs provided <cmake_buildsystem_api>` by :idf_file:`tools/cmake/idf.cmake`. For example:

.. code-block:: cmake

  cmake_minimum_required(VERSION 3.22)
  project(my_custom_app C)

  # Include CMake file that provides ESP-IDF CMake build system APIs.
  include($ENV{IDF_PATH}/tools/cmake/idf.cmake)

  # Include ESP-IDF components in the build, may be thought as an equivalent of
  # add_subdirectory() but with some additional processing and magic for ESP-IDF build
  # specific build processes.
  idf_build_process(esp32)

  # Create the project executable and plainly link the esp_libc component to it using
  # its alias, idf::esp_libc.
  add_executable(${CMAKE_PROJECT_NAME}.elf main.c)
  target_link_libraries(${CMAKE_PROJECT_NAME}.elf idf::esp_libc)

  # Let the build system know what the project executable is to attach more targets, dependencies, etc.
  idf_build_executable(${CMAKE_PROJECT_NAME}.elf)

The example in :example:`build_system/cmake/idf_as_lib` demonstrates the creation of an application equivalent to :example:`hello world application <get-started/hello_world>` using a custom CMake project.

.. only:: esp32

   .. note:: The IDF build system can only set compiler flags for source files that it builds. When an external CMakeLists.txt file is used and PSRAM is enabled, remember to add ``-mfix-esp32-psram-cache-issue`` to the C compiler arguments. このフラグの詳細は ``CONFIG_SPIRAM_CACHE_WORKAROUND`` を参照してください。


.. _cmake_buildsystem_api:

ESP-IDF CMake Build System API
==============================

Idf-build-commands
------------------

.. code-block:: none

  idf_build_get_property(var property [GENERATOR_EXPRESSION])

Retrieve a :ref:`build property <cmake-build-properties>` *property* and store it in *var* accessible from the current scope. Specifying *GENERATOR_EXPRESSION* will retrieve the generator expression string for that property, instead of the actual value, which can be used with CMake commands that support generator expressions.

.. code-block:: none

  idf_build_set_property(property val [APPEND])

Set a :ref:`build property <cmake-build-properties>` *property* with value *val*. Specifying *APPEND* will append the specified value to the current value of the property. If the property does not previously exist or it is currently empty, the specified value becomes the first element/member instead.

.. code-block:: none

  idf_build_component(component_dir [component_source])

Present a directory *component_dir* that contains a component to the build system. Relative paths are converted to absolute paths with respect to current directory.

An optional *component_source* argument can be specified to indicate the source of the component. (default: "project_components")

This argument determines the overriding priority for components with the same name. For detailed information, see :ref:`cmake-components-same-name`.

This argument supports the following values (from highest to lowest priority):

- "project_components" - project components
- "project_extra_components" - components from ``EXTRA_COMPONENT_DIRS``
- "project_managed_components" - custom project dependencies managed by the IDF Component Manager
- "idf_components" - ESP-IDF built-in components, typically under :idf:`/components`

For instance, if a component named "json" is present as both "idf_components", and "project_components", the component as "project_components" takes precedence over the one as "idf_components".

.. warning::

    All calls to this command must be performed before `idf_build_process`. This command does not guarantee that the component will be processed during build (see the `COMPONENTS` argument description for `idf_build_process`).

.. code-block:: none

  idf_build_process(target
                    [PROJECT_DIR project_dir]
                    [PROJECT_VER project_ver]
                    [PROJECT_NAME project_name]
                    [SDKCONFIG sdkconfig]
                    [SDKCONFIG_DEFAULTS sdkconfig_defaults]
                    [BUILD_DIR build_dir]
                    [COMPONENTS component1 component2 ...])

Performs the bulk of the behind-the-scenes magic for including ESP-IDF components such as component configuration, libraries creation, dependency expansion and resolution. Among these functions, perhaps the most important from a user's perspective is the libraries creation by calling each component's ``idf_component_register``. This command creates the libraries for each component, which are accessible using aliases in the form idf::*component_name*.
These aliases can be used to link the components to the user's own targets, either libraries or executables.

The call requires the target chip to be specified with *target* argument. Optional arguments for the call include:

- PROJECT_DIR - directory of the project; defaults to CMAKE_SOURCE_DIR
- PROJECT_NAME - name of the project; defaults to CMAKE_PROJECT_NAME
- PROJECT_VER - version/revision of the project; defaults to "1"
- SDKCONFIG - output path of generated sdkconfig file; defaults to PROJECT_DIR/sdkconfig or CMAKE_SOURCE_DIR/sdkconfig depending if PROJECT_DIR is set
- SDKCONFIG_DEFAULTS - list of files containing default config to use in the build (list must contain full paths); defaults to empty. For each value *filename* in the list, the config from file *filename.target*, if it exists, is also loaded.
- BUILD_DIR - directory to place ESP-IDF build-related artifacts, such as generated binaries, text files, components; defaults to CMAKE_BINARY_DIR
- COMPONENTS - select components to process among the components known by the build system (added via `idf_build_component`). This argument is used to trim the build.
  Other components are automatically added if they are required in the dependency chain, i.e., the public and private requirements of the components in this list are automatically added, and in turn the public and private requirements of those requirements, so on and so forth. If not specified, all components known to the build system are processed.

.. code-block:: none

  idf_build_executable(executable)

Specify the executable *executable* for ESP-IDF build. This attaches additional targets such as dependencies related to flashing, generating additional binary files, etc. Should be called after ``idf_build_process``.

.. code-block:: none

  idf_build_get_config(var config [GENERATOR_EXPRESSION])

Get the value of the specified config. Much like build properties, specifying *GENERATOR_EXPRESSION* will retrieve the generator expression string for that config, instead of the actual value, which can be used with CMake commands that support generator expressions. Actual config values are only known after call to ``idf_build_process``, however.

.. code-block:: none

  idf_build_add_post_elf_dependency(elf_filename dep_target)

Register a dependency that must run after the ELF is linked (post-ELF) and before the binary image is generated. This is useful when a component needs to post‑process the ELF in place prior to ``elf2image`` execution (for example, inserting metadata, stripping sections, or generating additional symbol files). The dependency target ``dep_target`` must be a valid CMake target. If your rule reads or modifies the ELF, declare the ELF file as a ``DEPENDS`` of your custom command.

.. important::

   When creating post‑ELF steps, ensure the build graph remains acyclic:

   - Do not make the ELF itself the output of your custom command. Produce a separate output (for example, ``app.elf.post``, ``app.elf.symbols``, or a simple marker file).
   - If you must modify the ELF in place, also produce an additional output file and update its timestamp to be newer than the ELF after modification (for example, using ``cmake -E touch``). This ensures the output file has a newer timestamp than the modified ELF, so CMake considers the rule satisfied and won't re-run it on subsequent builds.

   Following these rules ensures the post‑ELF hook runs in the intended order without triggering infinite rebuild loops.

Example:

.. code-block:: cmake

    # Create a custom command to process the ELF file after linking
    idf_build_get_property(elf_target EXECUTABLE GENERATOR_EXPRESSION)
    add_custom_command(
        OUTPUT "${CMAKE_BINARY_DIR}/${CMAKE_PROJECT_NAME}.stripped_marker"
        COMMAND ${CMAKE_OBJCOPY} --strip-debug
                "$<TARGET_FILE:$<GENEX_EVAL:${elf_target}>>"
        COMMAND ${CMAKE_COMMAND} -E touch
                "${CMAKE_BINARY_DIR}/${CMAKE_PROJECT_NAME}.stripped_marker"
        DEPENDS "$<TARGET_FILE:$<GENEX_EVAL:${elf_target}>>"
    )

    # Wrap it in a custom target
    add_custom_target(strip_elf DEPENDS
        "${CMAKE_BINARY_DIR}/${CMAKE_PROJECT_NAME}.stripped_marker"
    )

    # Register it to run after the ELF is linked but before the BIN is generated
    idf_build_add_post_elf_dependency("${CMAKE_PROJECT_NAME}.elf" strip_elf)

.. code-block:: none

  idf_build_get_post_elf_dependencies(elf_filename out_var)

Retrieve the list of post-ELF dependencies registered for the given ELF file and store it in ``out_var``.


.. _cmake-build-properties:

Idf-build-properties
--------------------

These are properties that describe the build. Values of build properties can be retrieved by using the build command ``idf_build_get_property``. For example, to get the Python interpreter used for the build:

.. code-block:: cmake

  idf_build_get_property(python PYTHON)
  message(STATUS "The Python interpreter is: ${python}")

- BUILD_DIR - build directory; set from ``idf_build_process`` BUILD_DIR argument
- BUILD_COMPONENTS - list of components included in the build; set by ``idf_build_process``
- BUILD_COMPONENT_ALIASES - list of library alias of components included in the build; set by ``idf_build_process``
- C_COMPILE_OPTIONS - compile options applied to all components' C source files
- COMPILE_OPTIONS - compile options applied to all components' source files, regardless of it being C or C++
- COMPILE_DEFINITIONS - compile definitions applied to all component source files
- CXX_COMPILE_OPTIONS - compile options applied to all components' C++ source files
- DEPENDENCIES_LOCK - lock file path used in component manager. The default value is `dependencies.lock` under the project path.
- EXECUTABLE - project executable; set by call to ``idf_build_executable``
- EXECUTABLE_NAME - name of project executable without extension; set by call to ``idf_build_executable``
- EXECUTABLE_DIR - path containing the output executable
- IDF_COMPONENT_MANAGER - the component manager is enabled by default, but if this property is set to ``0`` it was disabled by the IDF_COMPONENT_MANAGER environment variable
- IDF_PATH - ESP-IDF path; set from IDF_PATH environment variable, if not, inferred from the location of ``idf.cmake``
- IDF_TARGET - target chip for the build; set from the required target argument for ``idf_build_process``
- IDF_VER - ESP-IDF version; set from either a version file or the Git revision of the IDF_PATH repository
- INCLUDE_DIRECTORIES - include directories for all component source files
- KCONFIGS - list of Kconfig files found in components in build; set by ``idf_build_process``
- KCONFIG_PROJBUILDS - list of Kconfig.projbuild files found in components in build; set by ``idf_build_process``
- MINIMAL_BUILD - perform a minimal build by including only the "common" components required by all other components, along with the components that are direct or transitive dependencies only of the ``main`` component. By default, this property is disabled (set to ``OFF``), but it can be enabled by setting it to ``ON``.
- PROJECT_NAME - name of the project; set from ``idf_build_process`` PROJECT_NAME argument
- PROJECT_DIR - directory of the project; set from ``idf_build_process`` PROJECT_DIR argument
- PROJECT_VER - version of the project; set from ``idf_build_process`` PROJECT_VER argument
- PYTHON - Python interpreter used for the build; set from PYTHON environment variable if available, if not "python" is used
- SDKCONFIG - full path to output config file; set from ``idf_build_process`` SDKCONFIG argument
- SDKCONFIG_DEFAULTS - list of files containing default config to use in the build; set from ``idf_build_process`` SDKCONFIG_DEFAULTS argument
- SDKCONFIG_HEADER - full path to C/C++ header file containing component configuration; set by ``idf_build_process``
- SDKCONFIG_CMAKE - full path to CMake file containing component configuration; set by ``idf_build_process``
- SDKCONFIG_JSON - full path to JSON file containing component configuration; set by ``idf_build_process``
- SDKCONFIG_JSON_MENUS - full path to JSON file containing config menus; set by ``idf_build_process``


Idf-component-commands
----------------------

.. code-block:: none

  idf_component_get_property(var component property [GENERATOR_EXPRESSION])

Retrieve a specified *component*'s :ref:`component property <cmake-component-properties>`, *property* and store it in *var* accessible from the current scope. Specifying *GENERATOR_EXPRESSION* will retrieve the generator expression string for that property, instead of the actual value, which can be used with CMake commands that support generator expressions.

.. code-block:: none

  idf_component_set_property(component property val [APPEND])

Set a specified *component*'s :ref:`component property <cmake-component-properties>`, *property* with value *val*. Specifying *APPEND* will append the specified value to the current value of the property. If the property does not previously exist or it is currently empty, the specified value becomes the first element/member instead.

.. _cmake-component-register:

.. code-block:: none

  idf_component_register([[SRCS src1 src2 ...] | [[SRC_DIRS dir1 dir2 ...] [EXCLUDE_SRCS src1 src2 ...]]
                         [INCLUDE_DIRS dir1 dir2 ...]
                         [PRIV_INCLUDE_DIRS dir1 dir2 ...]
                         [REQUIRES component1 component2 ...]
                         [PRIV_REQUIRES component1 component2 ...]
                         [LDFRAGMENTS ldfragment1 ldfragment2 ...]
                         [REQUIRED_IDF_TARGETS target1 target2 ...]
                         [EMBED_FILES file1 file2 ...]
                         [EMBED_TXTFILES file1 file2 ...]
                         [KCONFIG kconfig]
                         [KCONFIG_PROJBUILD kconfig_projbuild]
                         [WHOLE_ARCHIVE])

Register a component to the build system. Much like the ``project()`` CMake command, this should be called from the component's CMakeLists.txt directly (not through a function or macro) and is recommended to be called before any other command. Here are some guidelines on what commands can **not** be called before ``idf_component_register``:

  - commands that are not valid in CMake script mode
  - custom commands defined in project_include.cmake
  - build system API commands except ``idf_build_get_property``; although consider whether the property may not have been set yet

Commands that set and operate on variables are generally okay to call before ``idf_component_register``.

The arguments for ``idf_component_register`` include:

  - SRCS - component source files used for creating a static library for the component; if not specified, component is a treated as a config-only component and an interface library is created instead.
  - SRC_DIRS, EXCLUDE_SRCS - used to glob source files (.c, .cpp, .S) by specifying directories, instead of specifying source files manually via SRCS. Note that this is subject to the :ref:`limitations of globbing in CMake <cmake-file-globbing>`. Source files specified in EXCLUDE_SRCS are removed from the globbed files.
  - INCLUDE_DIRS - paths, relative to the component directory, which will be added to the include search path for all other components which require the current component
  - PRIV_INCLUDE_DIRS - directory paths, must be relative to the component directory, which will be added to the include search path for this component's source files only
  - REQUIRES - public component requirements for the component
  - PRIV_REQUIRES - private component requirements for the component; ignored on config-only components
  - LDFRAGMENTS - component linker fragment files
  - REQUIRED_IDF_TARGETS - specify the only target the component supports
  - KCONFIG - override the default Kconfig file
  - KCONFIG_PROJBUILD - override the default Kconfig.projbuild file
  - WHOLE_ARCHIVE - if specified, the component library is surrounded by ``-Wl,--whole-archive``, ``-Wl,--no-whole-archive`` when linked. This has the same effect as setting ``WHOLE_ARCHIVE`` component property.

.. only:: esp32p4

  On ESP32-P4, ``idf_component_register`` also accepts ``ENABLE_LLVM_OPT`` to apply LLVM optimizations enabled in menuconfig to all source files in the component. Ignored when the selected compiler is not Clang. See :ref:`cmake-llvm-optimizations`.

The following are used for :ref:`embedding data into the component <cmake_embed_data>`, and is considered as source files when determining if a component is config-only. This means that even if the component does not specify source files, a static library is still created internally for the component if it specifies either:

  - EMBED_FILES - binary files to be embedded in the component
  - EMBED_TXTFILES - text files to be embedded in the component


.. _cmake-component-properties:

Idf-component-properties
------------------------

These are properties that describe a component. Values of component properties can be retrieved by using the build command ``idf_component_get_property``. For example, to get the directory of the ``freertos`` component:

.. code-block:: cmake

  idf_component_get_property(dir freertos COMPONENT_DIR)
  message(STATUS "The 'freertos' component directory is: ${dir}")

- COMPONENT_ALIAS - alias for COMPONENT_LIB used for linking the component to external targets; set by ``idf_build_component`` and alias library itself is created by ``idf_component_register``
- COMPONENT_DIR - component directory; set by ``idf_build_component``
- COMPONENT_OVERRIDEN_DIR - contains the directory of the original component if :ref:`this component overrides another component <cmake-components-same-name>`
- COMPONENT_LIB - name for created component static/interface library; set by ``idf_build_component`` and library itself is created by ``idf_component_register``
- COMPONENT_NAME - name of the component; set by ``idf_build_component`` based on the component directory name
- COMPONENT_TYPE - type of the component, whether LIBRARY or CONFIG_ONLY. A component is of type LIBRARY if it specifies source files or embeds a file
- COMPONENT_SOURCE - source of the component, one of "idf_components", "project_managed_components", "project_components", "project_extra_components". This is used to determine the override precedence of components with the same name.
- EMBED_FILES - list of files to embed in component; set from ``idf_component_register`` EMBED_FILES argument
- EMBED_TXTFILES - list of text files to embed in component; set from ``idf_component_register`` EMBED_TXTFILES argument
- INCLUDE_DIRS - list of component include directories; set from ``idf_component_register`` INCLUDE_DIRS argument
- KCONFIG - component Kconfig file; set by ``idf_build_component``
- KCONFIG_PROJBUILD - component Kconfig.projbuild; set by ``idf_build_component``
- LDFRAGMENTS - list of component linker fragment files; set from ``idf_component_register`` LDFRAGMENTS argument
- MANAGED_PRIV_REQUIRES - list of private component dependencies added by the IDF component manager from dependencies in ``idf_component.yml`` manifest file
- MANAGED_REQUIRES - list of public component dependencies added by the IDF component manager from dependencies in ``idf_component.yml`` manifest file
- PRIV_INCLUDE_DIRS - list of component private include directories; set from ``idf_component_register`` PRIV_INCLUDE_DIRS on components of type LIBRARY
- PRIV_REQUIRES - list of private component dependencies; set from value of ``idf_component_register`` PRIV_REQUIRES argument and dependencies in ``idf_component.yml`` manifest file
- REQUIRED_IDF_TARGETS - list of targets the component supports; set from ``idf_component_register`` REQUIRED_IDF_TARGETS argument
- REQUIRES - list of public component dependencies; set from value of ``idf_component_register`` REQUIRES argument and dependencies in ``idf_component.yml`` manifest file
- SRCS - list of component source files; set from SRCS or SRC_DIRS/EXCLUDE_SRCS argument of ``idf_component_register``
- WHOLE_ARCHIVE - if this property is set to ``TRUE`` (or any boolean "true" CMake value: 1, ``ON``, ``YES``, ``Y``), the component library is surrounded by ``-Wl,--whole-archive``, ``-Wl,--no-whole-archive`` when linked. This can be used to force the linker to include every object file into the executable, even if the object file doesn't resolve any references from the rest of the application. This is commonly used when a component contains plugins or modules which rely on link-time registration. This property is ``FALSE`` by default. It can be set to ``TRUE`` from the component CMakeLists.txt file.


.. _cmake-file-globbing:

File Globbing & Incremental Builds
==================================

.. highlight:: cmake

The preferred way to include source files in an ESP-IDF component is to list them manually via SRCS argument to ``idf_component_register``::

  idf_component_register(SRCS library/a.c library/b.c platform/platform.c
                         ...)

This preference reflects the `CMake best practice <https://gist.github.com/mbinna/c61dbb39bca0e4fb7d1f73b0d66a4fd1/>`_ of manually listing source files. This could, however, be inconvenient when there are lots of source files to add to the build. The ESP-IDF build system provides an alternative way for specifying source files using ``SRC_DIRS``::

  idf_component_register(SRC_DIRS library platform
                         ...)

This uses globbing behind the scenes to find source files in the specified directories. Be aware, however, that if a new source file is added and this method is used, then CMake won't know to automatically re-run and this file won't be added to the build.

The trade-off is acceptable when you're adding the file yourself, because you can trigger a clean build or run ``idf.py reconfigure`` to manually re-run CMake_. However, the problem gets harder when you share your project with others who may check out a new version using a source control tool like Git...

For components which are part of ESP-IDF, we use a third party Git CMake integration module (:idf_file:`/tools/cmake/third_party/GetGitRevisionDescription.cmake`) which automatically re-runs CMake any time the repository commit changes. This means if you check out a new ESP-IDF version, CMake will automatically rerun.

For project components (not part of ESP-IDF), there are a few different options:

- If keeping your project file in Git, ESP-IDF will automatically track the Git revision and re-run CMake if the revision changes.
- If some components are kept in a third git repository (not the project repository or ESP-IDF repository), you can add a call to the ``git_describe`` function in a component CMakeLists file in order to automatically trigger re-runs of CMake when the Git revision changes.
- If not using Git, remember to manually run ``idf.py reconfigure`` whenever a source file may change.
- To avoid this problem entirely, use ``SRCS`` argument to ``idf_component_register`` to list all source files in project components.

The best option will depend on your particular project and its users.


.. _build_system_metadata:
.. _ビルドシステムのメタデータ:

Build System Metadata
=====================

For integration into IDEs and other build systems, when CMake runs the build process generates a number of metadata files in the ``build/`` directory. To regenerate these files, run ``cmake`` or ``idf.py reconfigure`` (or any other ``idf.py`` build command).

- ``compile_commands.json`` is a standard format JSON file which describes every source file which is compiled in the project. A CMake feature generates this file, and many IDEs know how to parse it.
- ``project_description.json`` contains some general information about the ESP-IDF project, configured paths, etc.
- ``flasher_args.json`` contains esptool arguments to flash the project's binary files. There are also ``flash_*_args`` files which can be used directly with esptool. See `Flash arguments`_.
- ``CMakeCache.txt`` is the CMake cache file which contains other information about the CMake process, toolchain, etc.
- ``config/sdkconfig.json`` is a JSON-formatted version of the project configuration values.
- ``config/kconfig_menus.json`` is a JSON-formatted version of the menus shown in menuconfig, for use in external IDE UIs.


JSON Configuration Server
-------------------------

A tool called ``kconfserver`` is provided to allow IDEs to easily integrate with the configuration system logic. ``kconfserver`` is designed to run in the background and interact with a calling process by reading and writing JSON over process stdin & stdout.

You can run ``kconfserver`` from a project via ``idf.py confserver`` or ``ninja kconfserver``, or a similar target triggered from a different build generator.

For more information about ``kconfserver``, see the `esp-idf-kconfig documentation <https://docs.espressif.com/projects/esp-idf-kconfig/en/latest/kconfserver/index.html>`_.


Build System Internals
======================

Build Scripts
-------------

The listfiles for the ESP-IDF build system reside in :idf:`/tools/cmake`. The modules which implement core build system functionality are as follows:

    - build.cmake - Build related commands i.e., build initialization, retrieving/setting build properties, build processing.
    - component.cmake - Component related commands i.e., adding components, retrieving/setting component properties, registering components.
    - kconfig.cmake - Generation of configuration files (sdkconfig, sdkconfig.h, sdkconfig.cmake, etc.) from Kconfig files.
    - ldgen.cmake - Generation  of  final linker script from linker fragment files.
    - target.cmake - Setting build target and toolchain file.
    - utilities.cmake - Miscellaneous helper commands.

 Aside from these files, there are two other important CMake scripts in :idf:`/tools/cmake`:

    - idf.cmake - Sets up the build and includes the core modules listed above. Included in CMake projects in order to access ESP-IDF build system functionality.
    - project.cmake - Includes ``idf.cmake`` and provides a custom ``project()`` command that takes care of all the heavy lifting of building an executable. Included in the top-level CMakeLists.txt of standard ESP-IDF projects.

The rest of the files in :idf:`/tools/cmake` are support or third-party scripts used in the build process.


Build Process
-------------

This section describes the standard ESP-IDF application build process. The build process can be broken down roughly into four phases:

.. blockdiag::
    :scale: 100%
    :caption: ESP-IDF Build System Process
    :align: center

    blockdiag idf-build-system-process {
        Initialization -> Enumeration
        Enumeration -> Processing
        Processing -> Finalization
    }


Initialization
^^^^^^^^^^^^^^

This phase sets up necessary parameters for the build.

    - Upon inclusion of ``idf.cmake`` in ``project.cmake``, the following steps are performed:
        - Set ``IDF_PATH`` from environment variable or inferred from path to ``project.cmake`` included in the top-level CMakeLists.txt.
        - Add :idf:`/tools/cmake` to ``CMAKE_MODULE_PATH`` and include core modules plus the various helper/third-party scripts.
        - Set build tools/executables such as default Python interpreter.
        - Get ESP-IDF git revision and store as ``IDF_VER``.
        - Set global build specifications i.e., compile options, compile definitions, include directories for all components in the build.
        - Add components in :idf:`components` to the build.
    - The initial part of the custom ``project()`` command performs the following steps:
        - Set ``IDF_TARGET`` from environment variable or CMake cache and the corresponding ``CMAKE_TOOLCHAIN_FILE`` to be used.
        - Add components in ``EXTRA_COMPONENT_DIRS`` to the build.
        - Prepare arguments for calling command ``idf_build_process()`` from variables such as ``COMPONENTS``/``EXCLUDE_COMPONENTS``, ``SDKCONFIG``, ``SDKCONFIG_DEFAULTS``.

  The call to ``idf_build_process()`` command marks the end of this phase.


Enumeration
^^^^^^^^^^^
  This phase builds a final list of components to be processed in the build, and is performed in the first half of ``idf_build_process()``.

    - Retrieve each component's public and private requirements. A child process is created which executes each component's CMakeLists.txt in script mode. The values of ``idf_component_register`` REQUIRES and PRIV_REQUIRES argument is returned to the parent build process. This is called early expansion. The variable ``CMAKE_BUILD_EARLY_EXPANSION`` is defined during this step.
    - Recursively include components based on public and private requirements.
    - Unless IDF Component Manager is disabled, it is called to resolve the dependencies of the components:
      - Looks for manifests and dependencies contained in the project.
      - Starts the version solving process to resolve the dependencies of the components.
      - When the version solving process succeeds, the IDF Component Manager downloads dependencies, integrates them into the build, and creates a ``dependencies.lock`` file that contains a list of the exact versions of the dependencies installed by the IDF Component Manager.


Processing
^^^^^^^^^^

  This phase processes the components in the build, and is the second half of ``idf_build_process()``.

  - Load project configuration from sdkconfig file and generate an sdkconfig.cmake and sdkconfig.h header. These define configuration variables/macros that are accessible from the build scripts and C/C++ source/header files, respectively.
  - Include each component's ``project_include.cmake``.
  - Add each component as a subdirectory, processing its CMakeLists.txt. The component CMakeLists.txt calls the registration command, ``idf_component_register`` which adds source files, include directories, creates component library, links dependencies, etc.


Finalization
^^^^^^^^^^^^
  This phase is everything after ``idf_build_process()``.

  - Create executable and link the component libraries to it.
  - Generate project metadata files such as project_description.json and display relevant information about the project built.

Browse :idf_file:`/tools/cmake/project.cmake` for more details.


.. _migrating_from_make:

Migrating from ESP-IDF GNU Make System
======================================

Some aspects of the CMake-based ESP-IDF build system are very similar to the older GNU Make-based system. The developer needs to provide values the include directories, source files etc. There is a syntactical difference, however, as the developer needs to pass these as arguments to the registration command, ``idf_component_register``.


Automatic Conversion Tool
-------------------------

An automatic project conversion tool is available in `tools/cmake/convert_to_cmake.py` in ESP-IDF v4.x releases. The script was removed in v5.0 because of its `make` build system dependency.


No Longer Available in CMake
----------------------------

Some features are significantly different or removed in the CMake-based system. The following variables no longer exist in the CMake-based build system:

- ``COMPONENT_BUILD_DIR``: Use ``CMAKE_CURRENT_BINARY_DIR`` instead.
- ``COMPONENT_LIBRARY``: Defaulted to ``$(COMPONENT_NAME).a``, but the library name could be overridden by the component. The name of the component library can no longer be overridden by the component.
- ``CC``, ``LD``, ``AR``, ``OBJCOPY``: Full paths to each tool from the gcc xtensa cross-toolchain. Use ``CMAKE_C_COMPILER``, ``CMAKE_C_LINK_EXECUTABLE``, ``CMAKE_OBJCOPY``, etc instead. `Full list here <cmake language variables_>`_.
- ``HOSTCC``, ``HOSTLD``, ``HOSTAR``: Full names of each tool from the host native toolchain. These are no longer provided, external projects should detect any required host toolchain manually.
- ``COMPONENT_ADD_LDFLAGS``: Used to override linker flags. Use the CMake `target_link_libraries`_ command instead.
- ``COMPONENT_ADD_LINKER_DEPS``: List of files that linking should depend on. `target_link_libraries`_ will usually infer these dependencies automatically. For linker scripts, use the provided custom CMake function ``target_linker_scripts``.
- ``COMPONENT_SUBMODULES``: No longer used, the build system will automatically enumerate all submodules in the ESP-IDF repository.
- ``COMPONENT_EXTRA_INCLUDES``: Used to be an alternative to ``COMPONENT_PRIV_INCLUDEDIRS`` for absolute paths. Use ``PRIV_INCLUDE_DIRS`` argument to ``idf_component_register`` for all cases now (can be relative or absolute).
- ``COMPONENT_OBJS``: Previously, component sources could be specified as a list of object files. Now they can be specified as a list of source files via ``SRCS`` argument to `idf_component_register`.
- ``COMPONENT_OBJEXCLUDE``: Has been replaced with ``EXCLUDE_SRCS`` argument to ``idf_component_register``. Specify source files (as absolute paths or relative to component directory), instead.
- ``COMPONENT_EXTRA_CLEAN``: Set property ``ADDITIONAL_CLEAN_FILES`` instead but note :ref:`CMake has some restrictions around this functionality <ADDITIONAL_CLEAN_FILES_note>`.
- ``COMPONENT_OWNBUILDTARGET`` & ``COMPONENT_OWNCLEANTARGET``: Use CMake `ExternalProject`_ instead. See :ref:`component-build-full-override` for full details.
- ``COMPONENT_CONFIG_ONLY``: Call ``idf_component_register`` without any arguments instead. See `Configuration-Only Components`_.
- ``CFLAGS``, ``CPPFLAGS``, ``CXXFLAGS``: Use equivalent CMake commands instead. `コンポーネントのコンパイルを制御する`_ を参照してください。


No Default Values
-----------------

Unlike in the legacy Make-based build system, the following have no default values:

- Source directories (``COMPONENT_SRCDIRS`` variable in Make, ``SRC_DIRS`` argument to ``idf_component_register`` in CMake)
- Include directories (``COMPONENT_ADD_INCLUDEDIRS`` variable in Make, ``INCLUDE_DIRS`` argument to ``idf_component_register`` in CMake)


No Longer Necessary
-------------------

- In the legacy Make-based build system, it is required to also set ``COMPONENT_SRCDIRS`` if ``COMPONENT_SRCS`` is set. In CMake, the equivalent is not necessary i.e., specifying ``SRC_DIRS`` to ``idf_component_register`` if ``SRCS`` is also specified (in fact, ``SRCS`` is ignored if ``SRC_DIRS`` is specified).


Flashing from Make
------------------

``make flash`` and similar targets still work to build and flash. However, project ``sdkconfig`` no longer specifies serial port and baud rate. Environment variables can be used to override these. See :ref:`flash-with-ninja-or-make` for more details.

Application Examples
--------------------

- :example:`build_system/wrappers` demonstrates how to use a linker feature to redefine or override any public function in both ESP-IDF and the bootloader, allowing modification or extension of a function's default behavior.

- :example:`custom_bootloader/bootloader_override` demonstrates how to override the second stage bootloader from a regular project, providing a custom bootloader that prints an extra message on startup, with the ability to conditionally override the bootloader based on certain conditions like target-dependency or Kconfig options.

- :example:`build_system/cmake/import_lib` demonstrates how to import and use third-party libraries using ExternalProject CMake module.

- :example:`build_system/cmake/import_prebuilt` demonstrates how to import a prebuilt static library into the ESP-IDF build system, build a component with dependencies, and link it to the main component, ultimately outputting the current running partition.

- :example:`build_system/cmake/idf_as_lib` demonstrates the creation of an application equivalent to :example:`hello world application <get-started/hello_world>` using a custom CMake project.

- :example:`build_system/cmake/multi_config` demonstrates how to build multiple configurations of a single application from a single codebase, it is useful for creating binaries for multiple similar products.

- :example:`build_system/cmake/plugins` demonstrates features of the ESP-IDF build system related to link time registration of plugins, allowing you to add multiple implementations of a certain feature without the need to make the application aware of all these implementations.

.. _esp-idf-template: https://github.com/espressif/esp-idf-template
.. _cmake: https://cmake.org
.. _ninja: https://ninja-build.org
.. _esptool: https://github.com/espressif/esptool/#readme
.. _CMake v3.22 documentation: https://cmake.org/cmake/help/v3.22/index.html
.. _cmake command line documentation: https://cmake.org/cmake/help/v3.22/manual/cmake.1.html#options
.. _cmake add_library: https://cmake.org/cmake/help/v3.22/command/add_library.html
.. _cmake if: https://cmake.org/cmake/help/v3.22/command/if.html
.. _cmake list: https://cmake.org/cmake/help/v3.22/command/list.html
.. _cmake project: https://cmake.org/cmake/help/v3.22/command/project.html
.. _cmake set: https://cmake.org/cmake/help/v3.22/command/set.html
.. _cmake string: https://cmake.org/cmake/help/v3.22/command/string.html
.. _cmake faq generated files: https://gitlab.kitware.com/cmake/community/-/wikis/FAQ#how-can-i-generate-a-source-file-during-the-build
.. _ADDITIONAL_CLEAN_FILES: https://cmake.org/cmake/help/v3.22/prop_dir/ADDITIONAL_CLEAN_FILES.html
.. _ExternalProject: https://cmake.org/cmake/help/v3.22/module/ExternalProject.html
.. _cmake language variables: https://cmake.org/cmake/help/v3.22/manual/cmake-variables.7.html#variables-for-languages
.. _set_source_files_properties: https://cmake.org/cmake/help/v3.22/command/set_source_files_properties.html
.. _target_compile_options: https://cmake.org/cmake/help/v3.22/command/target_compile_options.html
.. _target_link_libraries: https://cmake.org/cmake/help/v3.22/command/target_link_libraries.html#command:target_link_libraries
.. _cmake_toolchain_file: https://cmake.org/cmake/help/v3.22/variable/CMAKE_TOOLCHAIN_FILE.html
.. _LINK_INTERFACE_MULTIPLICITY: https://cmake.org/cmake/help/v3.22/prop_tgt/LINK_INTERFACE_MULTIPLICITY.html
.. _quirc: https://github.com/dlbeer/quirc
.. _pyenv: https://github.com/pyenv/pyenv#readme
.. _virtualenv: https://virtualenv.pypa.io/en/stable/
