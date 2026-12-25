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

ESP-IDF の CMake ヘルパー関数 ``idf_component_add_link_dependency`` は、あるコンポーネントから別のコンポーネントへの、リンクだけの依存を追加します。ほとんどの場合、依存を作るには ``idf_component_register`` の ``PRIV_REQUIRES`` を使う方が適切です。ただし、このコンポーネントへ、別のコンポーネントのリンク時の依存を足す必要があることがあります。``PRIV_REQUIRES`` とは逆の向きです（例: 英語版の `SPI Flash ドライバーの上書き <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/spi_flash_override_driver.html>`_）。

別のコンポーネントが、リンク時にこのコンポーネントへ依存するようにするには、次のように書きます::

  idf_component_add_link_dependency(FROM other_component)

この行は、``idf_component_register`` のある行のあとに置きます。

両方のコンポーネントを名前で指定することもできます::

  idf_component_add_link_dependency(FROM other_component TO that_component)


.. _override_project_config:
.. _プロジェクトの一部を上書きする:

プロジェクトの一部を上書きする
==================================

.. _project_include.cmake:

Project_include.cmake
---------------------

コンポーネントの CMakeLists を評価する前にビルド要件を評価しなければならないコンポーネントでは、コンポーネントディレクトリに ``project_include.cmake`` というファイルを作れます。この CMake ファイルは、``project.cmake`` がプロジェクト全体を評価するときにインクルードされます。

ESP-IDF の内部では、``project_include.cmake`` を使って、``esptool`` のコマンドライン引数や ``bootloader`` の「特別な app」など、プロジェクト全体のビルド機能を定義しています。

コンポーネントの ``CMakeLists.txt`` とは違い、``project_include.cmake`` をインクルードしているときの現在のソースディレクトリ（``CMAKE_CURRENT_SOURCE_DIR`` と作業ディレクトリ）は、プロジェクトディレクトリです。コンポーネントの絶対パスには、変数 ``COMPONENT_DIR`` を使います。

インクルードディレクトリをプロジェクトへ足す、最終リンクへ ``LDFLAGS`` を足す、といったよくある用途では、``project_include.cmake`` は必要ありません。これらの値は ``CMakeLists.txt`` 自身でカスタマイズできます。詳細は `任意のプロジェクト変数`_ を参照してください。

``project_include.cmake`` は、``BUILD_COMPONENTS`` 変数の順序（CMake がログに出す順序）でインクルードされます。そのため、両方のコンポーネントが依存の循環に入っていない限り、あるコンポーネントの ``project_include.cmake`` は、その依存すべての ``project_include.cmake`` のあとにインクルードされます。``project_include.cmake`` が別のコンポーネントの設定した変数に頼る場合、この順序は重要です。:ref:`上記 <component-requirements-implementation>` も参照してください。

``project_include.cmake`` で変数やターゲットを設定するときは、十分に注意してください。値は最上位プロジェクトの CMake 処理に取り込まれるため、すべてのコンポーネントの動作に影響したり、壊したりすることがあります。


Kconfig.projbuild
-----------------

これは、:ref:`コンポーネントの設定 <component-configuration>` の Kconfig に対する、``project_include.cmake`` に相当するファイルです。設定オプションを "Component Configuration" サブメニューの中ではなく、menuconfig の最上位に含めたいときは、``CMakeLists.txt`` と並べた Kconfig.projbuild に定義できます。

このファイルに設定値を足すときは注意してください。プロジェクト設定の全体に含まれることになります。可能な場合は、:ref:`コンポーネントの設定 <component-configuration>` 用の Kconfig を作る方が、一般的には適切です。

詳細は、英語版の `Kconfig ファイル <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/kconfig/configuration_structure.html#kconfig-files>`_ を参照してください。

既存の関数を再定義または拡張するラッパー
------------------------------------------

リンカの wrap 機能を使うと、既存の ESP-IDF 関数の振る舞いを再定義したり、広げたりできます。そのために、プロジェクトの ``CMakeLists.txt`` に次の CMake 宣言を書きます。

.. code-block:: cmake

    target_link_libraries(${COMPONENT_LIB} INTERFACE "-Wl,--wrap=function_to_redefine")

``function_to_redefine`` は、再定義または拡張する関数の名前です。このオプションにより、リンカはバイナリライブラリ内の ``function_to_redefine`` への呼び出しを、すべて ``__wrap_function_to_redefine`` への呼び出しに置き換えます。そのため、アプリケーションでこの新しいシンボルを定義する必要があります。

リンカは、再定義する関数の元の実装を指す ``__real_function_to_redefine`` という新しいシンボルを用意します。新しい実装から呼び出せるので、元の実装を広げる形にできます。

この仕組みは、例 :example:`build_system/wrappers` で示しています。詳細は :idf_file:`examples/build_system/wrappers/README.md` を参照してください。


既定のブートローダーを上書きする
--------------------------------

ESP-IDF プロジェクトにある任意の ``bootloader_components`` ディレクトリを使うと、既定の ESP-IDF ブートローダーを上書きできます。そのために、新しい ``bootloader_components/main`` コンポーネントを定義します。プロジェクトのディレクトリツリーは次のようになります。

    - myProject/
                 - CMakeLists.txt
                 - sdkconfig
                 - bootloader_components/ - main/ - CMakeLists.txt
                                                  - Kconfig
                                                  - my_bootloader.c
                 - main/       - CMakeLists.txt
                               - app_main.c

                 - build/


ここで ``my_bootloader.c`` は、新しいブートローダーのソースコードになります。フラッシュから ``main`` アプリケーションをセットアップして読み込むために必要な処理を、すべて行う必要があります。

ターゲットなど、ある条件に応じてブートローダーを条件付きで置き換えることもできます。CMake 変数 ``BOOTLOADER_IGNORE_EXTRA_COMPONENT`` を使います。このリストで、``bootloader_components`` にある指定したコンポーネントを、ESP-IDF のブートローダープロジェクトが無視してコンパイルしないように伝えられます。たとえば ESP32 ターゲットでは既定のブートローダーを使うなら、``myProject/CMakeLists.txt`` は次のようになります::

    include($ENV{IDF_PATH}/tools/cmake/project.cmake)

    if(${IDF_TARGET} STREQUAL "esp32")
        set(BOOTLOADER_IGNORE_EXTRA_COMPONENT "main")
    endif()

    project(main)

これは ``main`` 以外のブートローダーコンポーネントにも使えます。いずれの場合も、接頭辞 ``bootloader_component`` は指定しません。

既定のブートローダーを上書きする例は、:example:`custom_bootloader/bootloader_override` を参照してください。

通常のアプリケーションと同様に、`bootloader_component` に置いていない外部コンポーネントを、ビルドプロパティ ``BOOTLOADER_EXTRA_COMPONENT_DIRS`` によってブートローダーのビルドへ含められます。複数のコンポーネントを含むディレクトリを指すことも、単一のコンポーネントを指すこともできます。たとえば次のとおりです。

    include($ENV{IDF_PATH}/tools/cmake/project.cmake)

    idf_build_set_property(BOOTLOADER_EXTRA_COMPONENT_DIRS "/path/to/extra/component/" APPEND)

    project(main)

ブートローダーのビルドへコンポーネントを追加する例は、:example:`custom_bootloader/bootloader_extra_dir` を参照してください。

.. _config_only_component:

設定だけのコンポーネント
========================

ソースファイルを含まず、``Kconfig.projbuild`` と ``Kconfig`` だけを持つ特別なコンポーネントでは、引数なしで関数 ``idf_component_register()`` を呼ぶ 1 行の ``CMakeLists.txt`` にできます。この関数はコンポーネントをプロジェクトのビルドへ含めますが、ライブラリはビルドされず、ヘッダファイルもどのインクルードパスにも追加されません。


CMake をデバッグする
====================

CMake_ と CMake コマンドの詳細は、`CMake v3.22 のドキュメント <CMake v3.22 documentation_>`_ を参照してください。

ESP-IDF の CMake ベースのビルドシステムをデバッグするときのヒントです。

- CMake を実行すると、コンポーネントの一覧やコンポーネントのパスを含む、かなり多くの診断情報が表示されます。
- ``cmake -DDEBUG=1`` を実行すると、IDF ビルドシステムから、より詳しい診断出力が出ます。
- ``cmake`` に ``--trace`` または ``--trace-expand`` を付けると、制御の流れについて多くの情報が得られます。`cmake のコマンドラインのドキュメント <cmake command line documentation_>`_ を参照してください。

プロジェクトの CMakeLists からインクルードされると、``project.cmake`` はいくつかのユーティリティモジュールとグローバル変数を定義し、システム環境で ``IDF_PATH`` が未設定なら、それを設定します。

また、組み込みの CMake_ ``project`` 関数を上書きしたカスタム版も定義します。ESP-IDF 固有のプロジェクト機能をすべて加えるために、この関数を上書きしています。


.. _warn-undefined-variables:

未定義変数に対する警告
----------------------

既定では、未定義の変数に対する警告は無効です。

有効にするには、CMake_ に ``--warn-uninitialized`` フラグ（CMake 4.4 以降では ``-Wuninitialized``）を渡すか、``idf.py`` に ``--cmake-warn-uninitialized`` フラグを渡します。ビルドの中で未定義の変数が参照されると、警告が表示されます。不具合のある CMake ファイルを見つけるときに役立ちます。

CMake 4.4 以降では、この設定はビルドディレクトリの CMake キャッシュに残り、そのディレクトリでの以降の CMake 実行でも警告が出続けます。再び止めるには、CMake_ に ``-Wno-uninitialized`` を渡します。``idf.py`` は、``--cmake-warn-uninitialized`` なしで CMake を実行するとき、たとえば ``idf.py reconfigure`` のときに、このフラグを渡します。ビルド処理が始めた CMake の実行では、この設定が維持されます。

詳細は、:idf_file:`/tools/cmake/project.cmake` と、:idf:`/tools/cmake/` にある補助関数を参照してください。


.. _component_cmakelists_example:
.. _コンポーネント CMakeLists の例:


コンポーネント CMakeLists の例
================================

ビルド環境は、ほとんどの場合にそのまま使える妥当な既定値を設定しようとするので、コンポーネントの ``CMakeLists.txt`` はとても短くでき、空にすることもできます（`最小のコンポーネント CMakeLists`_ を参照）。ただし、一部の機能では、通常 `preset_component_variables`_ の上書きが必要です。

コンポーネントの CMakeLists の、より進んだ例を示します。


.. _add_conditional_config:
.. _条件付き設定を追加する:

条件付き設定を追加する
----------------------

設定システムを使うと、プロジェクト設定で選んだオプションに応じて、一部のファイルを条件付きでコンパイルできます。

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

この例では、CMake の `if <cmake if_>`_ と `list の APPEND <cmake list_>`_ を使っています。

実装を選ぶことも、スタブに差し替えることもできます。たとえば次のとおりです。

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


ターゲットに依存する条件
------------------------

現在のターゲットは、変数 ``IDF_TARGET`` を通じて CMake ファイルから参照できます。

さらに、ターゲット ``xyz`` を使っているとき（``IDF_TARGET=xyz``）は、Kconfig 変数 ``CONFIG_IDF_TARGET_XYZ`` が設定されます。

コンポーネントの依存は ``IDF_TARGET`` に依存できますが、Kconfig 変数には依存できません。また、CMake ファイルの ``include`` 文では Kconfig 変数は使えません。``IDF_TARGET`` はこの文脈で使えます。


ソースコードの生成
------------------

コンポーネント自身にはソースファイルが付属せず、別のファイルから生成しなければならないことがあります。たとえば、コンポーネントに BMP ファイルのバイナリデータを変換したヘッダがあり、仮想のツール bmp2h で変換したとします。そのヘッダを、graphics_lib.c という C ソースファイルからインクルードします::

    add_custom_command(OUTPUT logo.h
         COMMAND bmp2h -i ${COMPONENT_DIR}/logo.bmp -o logo.h
         DEPENDS ${COMPONENT_DIR}/logo.bmp
         VERBATIM)

    add_custom_target(logo DEPENDS logo.h)
    add_dependencies(${COMPONENT_LIB} logo)

    set_property(DIRECTORY "${COMPONENT_DIR}" APPEND PROPERTY
         ADDITIONAL_CLEAN_FILES logo.h)

この方法は `CMake FAQ の項目 <cmake faq generated files_>`_ を基にしています。ESP-IDF のビルドでも使える、ほかの例も載っています。

この例では、logo.h は現在のディレクトリ（ビルドディレクトリ）に生成され、logo.bmp はコンポーネントに付属してコンポーネントのパスにあります。logo.h は生成されたファイルなので、プロジェクトをクリーンするときに削除する必要があります。そのため、`ADDITIONAL_CLEAN_FILES`_ プロパティへ追加しています。

.. note::

   プロジェクトの CMakeLists.txt の一部としてファイルを生成する場合（コンポーネントの CMakeLists.txt ではない場合）は、``${COMPONENT_DIR}`` の代わりにビルドプロパティ ``PROJECT_DIR`` を、``${COMPONENT_LIB}`` の代わりに ``${PROJECT_NAME}.elf`` を使います。

別のコンポーネントのソースファイルが ``logo.h`` をインクルードするなら、2 つのコンポーネントの間に依存を足すために ``add_dependencies`` を呼ぶ必要があります。コンポーネントのソースファイルが、常に正しい順序でコンパイルされるようにするためです。


.. _cmake_embed_data:

バイナリデータを埋め込む
------------------------

コンポーネントから使いたいバイナリデータやテキストデータのファイルがあり、C のソースへ整形し直したくないことがあります。

コンポーネントの登録で引数 ``EMBED_FILES`` を指定し、埋め込むファイル名を空白区切りで渡せます::

  idf_component_register(...
                         EMBED_FILES server_root_cert.der)

ファイルの中身が文字列なら、変数 ``EMBED_TXTFILES`` を使えます。テキストファイルの内容を、ゼロ終端の文字列として埋め込みます::

  idf_component_register(...
                         EMBED_TXTFILES server_root_cert.pem)

.. highlight:: c

ファイルの内容はフラッシュの .rodata セクションへ追加され、次のシンボル名で参照できます::

  extern const uint8_t server_root_cert_pem_start[] asm("_binary_server_root_cert_pem_start");
  extern const uint8_t server_root_cert_pem_end[]   asm("_binary_server_root_cert_pem_end");

名前は、``EMBED_FILES`` に渡したファイルの完全な名前から生成されます。``/`` や ``.`` などの文字はアンダースコアに置き換わります。シンボル名の _binary 接頭辞は objcopy が付け、テキストファイルでもバイナリファイルでも同じです。

.. highlight:: cmake

コンポーネントではなくプロジェクトへファイルを埋め込むには、関数 ``target_add_binary_data`` を次のように呼びます::

  target_add_binary_data(myproject.elf "main/data.bin" TEXT)

この行は、プロジェクトの CMakeLists.txt で ``project()`` の行のあとに置きます。``myproject.elf`` はプロジェクト名に置き換えます。最後の引数は、ゼロ終端の文字列として埋め込む ``TEXT`` か、内容をそのまま埋め込む ``BINARY`` です。

任意の引数 ``ALIGN`` を使うと、埋め込んだデータの開始シンボルを、2 の正の累乗へ揃えられます。たとえばバイナリデータを 16 バイト境界へ揃えるには、次のようにします::

  target_add_binary_data(myproject.elf "main/data.bin" BINARY ALIGN 16)

この方法の例は、file_serving の例の "main" コンポーネント :example_file:`protocols/http_server/file_serving/main/CMakeLists.txt` を参照してください。2 つのファイルをビルド時に読み込み、ファームウェアへリンクしています。

.. highlight:: cmake

生成したファイルを埋め込むこともできます::

  add_custom_command(OUTPUT my_processed_file.bin
                    COMMAND my_process_file_cmd my_unprocessed_file.bin)
  target_add_binary_data(my_target "my_processed_file.bin" BINARY)

上の例では、コマンド ``my_process_file_cmd`` によって ``my_unprocessed_file.bin`` から ``my_processed_file.bin`` が生成され、そのあとターゲットへ埋め込まれます。

ターゲットへの依存を指定するには、引数 ``DEPENDS`` を使います::

  add_custom_target(my_process COMMAND ...)
  target_add_binary_data(my_target "my_embed_file.bin" BINARY DEPENDS my_process)

``target_add_binary_data`` の ``DEPENDS`` 引数により、そのターゲットが先に実行されます。


コードとデータの配置
--------------------

ESP-IDF には、リンカスクリプト生成という機能があります。コンポーネントはリンカフラグメントファイルを通じて、自分のコードとデータをメモリのどこに置くかを定義できます。ビルドシステムがこれらのファイルを処理し、app バイナリのリンクに使うリンカスクリプトを補います。英語版の `リンカスクリプト生成 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/linker-script-generation.html>`_ に、クイックスタートと仕組みの説明があります。


.. _component-build-full-override:

コンポーネントのビルド処理を完全に上書きする
----------------------------------------------

.. highlight:: cmake

ここまでのやり方では足りないコンポーネントもあります。たとえば、このビルドシステムでコンパイルすることを想定していないサードパーティのコンポーネントを包むラッパーが、そのコンポーネントの本体である場合です。そのときは、CMake の機能 ExternalProject_ を使い、ESP-IDF のビルドシステムを使わずに済ませられます。コンポーネントの CMakeLists の例です::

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

上の CMakeLists.txt で、``quirc`` という名前のコンポーネントを作れます。quirc_ プロジェクトを、それ自身の Makefile でビルドします。

- ``externalproject_add`` は、外部のビルドシステムを定義します。

  - ``SOURCE_DIR``、``CONFIGURE_COMMAND``、``BUILD_COMMAND``、``INSTALL_COMMAND`` は常に設定します。ビルドシステムに "configure" の段階がなければ、``CONFIGURE_COMMAND`` は空文字列にできます。ESP-IDF のビルドでは、``INSTALL_COMMAND`` は通常空です。
  - ``BUILD_IN_SOURCE`` を設定すると、ビルドディレクトリはソースディレクトリと同じになります。そうしない場合は ``BUILD_DIR`` を設定できます。
  - ``externalproject_add()`` の詳細は、ExternalProject_ のドキュメントを参照してください。

- 2 つ目の一連のコマンドは、外部システムがビルドした「インポートされた」ライブラリファイルを指すライブラリターゲットを追加します。インクルードディレクトリを足し、このファイルの場所を CMake に伝えるために、いくつかのプロパティを設定する必要があります。
- 最後に、生成されたライブラリを `ADDITIONAL_CLEAN_FILES`_ へ追加します。``make clean`` がこのライブラリを削除するようになります。ビルドでできたほかのオブジェクトファイルは削除されません。


.. _ADDITIONAL_CLEAN_FILES_note:

外部プロジェクトの依存とクリーンビルド
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

外部プロジェクトのビルドについて、CMake には少し変わった振る舞いがあります。

- `ADDITIONAL_CLEAN_FILES`_ が効くのは、ビルドシステムに "make" または "ninja" を使っているときだけです。IDE のビルドシステムでは、クリーンしてもこれらのファイルは削除されません。
- 一方、クリーンを実行したあと、ExternalProject_ の configure と build のコマンドは必ず再実行されます。
- そのため、外部ビルドコマンドの設定には、推奨される方法が 2 つあります。

    1. 外部の ``BUILD_COMMAND`` で、すべてのソースをクリーンしてから完全にコンパイルします。``externalproject_add`` に ``DEPENDS`` で渡した依存のどれかが変わったとき、またはクリーンビルドのとき（``idf.py clean``、``ninja clean``、``make clean`` のいずれかを実行したとき）に、ビルドコマンドが実行されます。
    2. 外部の ``BUILD_COMMAND`` をインクリメンタルビルドのコマンドにします。``externalproject_add`` にパラメータ ``BUILD_ALWAYS 1`` を渡します。依存に関係なく、ビルドを実行するたびに外部プロジェクトがビルドされます。外部プロジェクトのインクリメンタルビルドが正しく、実行に時間がかかりすぎない場合にだけ推奨します。

外部プロジェクトをビルドするのにどの方法がよいかは、プロジェクト自身、そのビルドシステム、そしてプロジェクトを頻繁に再コンパイルする必要があるかどうかによります。


.. _custom-sdkconfig-defaults:

sdkconfig のカスタム既定値
============================

.. note::

  ``sdkconfig.defaults`` の詳細は、英語版の `sdkconfig.defaults ファイル <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/kconfig/configuration_structure.html#sdkconfig-defaults-file>`_ を参照してください。

例のプロジェクトなど、sdkconfig の設定をすべて指定したくはないが、ESP-IDF の既定値のうち重要な値は上書きしたいプロジェクトでは、プロジェクトディレクトリに ``sdkconfig.defaults`` というファイルを作れます。このファイルは、設定を最初から作り直すとき、または新しい設定値がまだ ``sdkconfig`` に設定されていないときに使われます。

このファイルの名前を変えたり、複数のファイルを指定したりするには、環境変数 ``SDKCONFIG_DEFAULTS`` を設定するか、最上位の ``CMakeLists.txt`` で ``SDKCONFIG_DEFAULTS`` を設定します。フルパスでないファイル名は、現在のプロジェクトディレクトリからの相対パスとして解決されます。

複数のファイルを指定するときは、区切りにセミコロンを使います。先に挙げたファイルから適用されます。同じキーが複数のファイルで定義されていると、あとのファイルの定義が前のファイルの定義を上書きします。

IDF の例の一部には ``sdkconfig.ci`` があります。これは継続的インテグレーション（CI）のテストフレームワークの一部であり、通常のビルド処理では無視されます。


ターゲットごとの sdkconfig 既定値
-----------------------------------

``sdkconfig.defaults`` がある場合に限り、ビルドシステムは ``sdkconfig.defaults.TARGET_NAME`` からも既定値を読み込もうとします。``TARGET_NAME`` は ``IDF_TARGET`` の値です。たとえば ``esp32`` ターゲットでは、既定の設定はまず ``sdkconfig.defaults`` から、次に ``sdkconfig.defaults.esp32`` から取られます。共通の既定設定がなくても、ターゲットごとの ``sdkconfig.defaults.TARGET_NAME`` をビルドシステムに認識させたいなら、空の ``sdkconfig.defaults`` を作る必要があります。

``SDKCONFIG_DEFAULTS`` で既定ファイルの名前を上書きしている場合、ターゲット固有の既定ファイルの名前は、上の規則に従って ``SDKCONFIG_DEFAULTS`` の値から導かれます。``SDKCONFIG_DEFAULTS`` に複数のファイルがあるとき、ターゲット固有のファイルは、それを持ち込んだファイルの直後、``SDKCONFIG_DEFAULTS`` のそれ以降のファイルより前に適用されます。

次の例では、ビルドターゲットが ``esp32`` で、プロジェクトディレクトリに次のファイルがあるとします。

.. code-block:: none

    sdkconfig.defaults
    sdkconfig.defaults.esp32
    sdkconfig_devkit1

**例 1**: ``SDKCONFIG_DEFAULTS="sdkconfig.defaults;sdkconfig_devkit1"``

ビルドシステムは、次の順序でファイルを適用します。

1. ``sdkconfig.defaults``。
2. ``sdkconfig.defaults.esp32``。ビルドシステムは、``SDKCONFIG_DEFAULTS`` に挙げた各ファイルについて、ターゲット固有の変種を常に読み込もうとします。
3. ``sdkconfig_devkit1``。
4. ビルドシステムは ``sdkconfig_devkit1.esp32`` というファイルも読み込もうとしますが、この名前のファイルはないので、追加のファイルは読み込まれません。

**例 2**: ``SDKCONFIG_DEFAULTS="sdkconfig_devkit1"``

ビルドシステムは、次の順序でファイルを適用します。

1. ``sdkconfig_devkit1``。
2. ビルドシステムは ``sdkconfig_devkit1.esp32`` というファイルも読み込もうとしますが、この名前のファイルはないので、追加のファイルは読み込まれません。

.. warning::

    2 つ目の例では、標準の ``sdkconfig.defaults`` （およびそのターゲット固有の変種）は適用されません。``SDKCONFIG_DEFAULTS`` に明示的に含まれていないからです。

プロジェクト設定の仕組みの詳細は、英語版の `プロジェクト設定ガイド <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/kconfig/project-configuration-guide.html>`_ を参照してください。設定ファイルのより低レベルの情報は、英語版の `設定ファイルの構造と関係 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/kconfig/configuration_structure.html>`_ を参照してください。

.. _flash_parameters:

書き込み引数
============

IDF を使わずにターゲットボードへ書き込みたいことがあります。そのときは、ビルドしたバイナリ、esptool、および esptool の write-flash 引数を残しておきます。バイナリと esptool を保存するスクリプトは簡単に書けます。

プロジェクトのビルドを実行したあと、ビルドディレクトリにはプロジェクトのバイナリ出力（``.bin`` ファイル）に加え、次の書き込み用データファイルがあります。

- ``flash_project_args`` には、プロジェクト全体（app、ブートローダー、パーティションテーブル、設定されていれば PHY データ）を書き込む引数が入ります。
- ``flash_app_args`` には、app だけを書き込む引数が入ります。
- ``flash_bootloader_args`` には、ブートローダーだけを書き込む引数が入ります。

.. highlight:: bash

これらの書き込み引数ファイルは、次のように ``esptool`` へ渡せます::

  esptool --chip esp32 write-flash @build/flash_project_args

引数ファイルからパラメータを手でコピーし、コマンドラインに渡すこともできます。

ビルドディレクトリには、生成された ``flasher_args.json`` もあります。プロジェクトの書き込み情報を JSON 形式で持ちます。このファイルは ``idf.py`` が使い、プロジェクトのビルドについての情報が必要なほかのツールも使えます。


ブートローダーをビルドする
==========================

ブートローダーは、:idf:`/components/bootloader/subproject` の中にある特別な「サブプロジェクト」です。独自のプロジェクト CMakeLists.txt を持ち、メインプロジェクトとは別の .ELF と .BIN をビルドします。一方、設定とビルドディレクトリはメインプロジェクトと共有します。

このサブプロジェクトは、ファイル :idf_file:`/components/bootloader/project_include.cmake` によって、最上位プロジェクトから外部プロジェクトとして挿入されます。メインのビルド処理はサブプロジェクトに対して CMake を実行します。その中には、コンポーネントの検出（メインのコンポーネントの一部）と、ブートローダー固有の設定の生成（メインの ``sdkconfig`` から導出）が含まれます。


.. _write-pure-component:
.. _純粋な CMake コンポーネントを書く:

純粋な CMake コンポーネントを書く
===================================

ESP-IDF のビルドシステムは、「コンポーネント」という考え方と、これらのコンポーネントをプロジェクトのビルドへ自動的に組み込むヘルパー関数で、CMake を包んでいます。

ただし、その「コンポーネント」の下には、完全な CMake のビルドシステムがあります。純粋な CMake のコンポーネントを作ることもできます。

.. highlight:: cmake

``json`` という名前のコンポーネントについて、最小の「純粋な CMake」のコンポーネント CMakeLists の例です::

  add_library(json STATIC
  cJSON/cJSON.c
  cJSON/cJSON_Utils.c)

  target_include_directories(json PUBLIC cJSON)

- これは、管理コンポーネント `espressif/cjson <https://github.com/espressif/idf-extra-components/tree/master/cjson>`_ と同等の宣言です。
- ソースファイルが多くないので、このファイルはかなり単純です。ファイルが多いコンポーネントでは、ESP-IDF のコンポーネント処理が行うグロブの方が、コンポーネントの CMakeLists をより単純にできることがあります。
- コンポーネントがコンポーネント名のライブラリターゲットを追加すると、ESP-IDF のビルドシステムはそれを自動的にビルドへ加え、公開インクルードディレクトリを公開します。コンポーネント名と違う名前のライブラリターゲットを追加したい場合は、CMake コマンドで依存を手作業で足す必要があります。


コンポーネントでサードパーティの CMake プロジェクトを使う
===========================================================

オープンソースの C や C++ のプロジェクトの多くは CMake を使っています。アプリケーションから利用できるコードです。CMake のビルドシステムがあると、こうしたサードパーティのプロジェクトを、変更せずに取り込めることがあります。コンポーネントがまだ提供していない機能を得たり、同じ機能に別のライブラリを使ったりできます。

.. highlight:: cmake

仮想のライブラリ ``foo`` を ``main`` コンポーネントで使うときの取り込みは、次のようになります::

  # Register the component
  idf_component_register(...)

  # Set values of hypothetical variables that control the build of `foo`
  set(FOO_BUILD_STATIC OFF)
  set(FOO_BUILD_TESTS OFF)

  # Create and import the library targets
  add_subdirectory(foo)

  # Publicly link `foo` to `main` component
  target_link_libraries(main PUBLIC foo)

実際の例は :example:`build_system/cmake/import_lib` を参照してください。ライブラリを取り込むために必要な作業は、ライブラリによって異なります。ほかのプロジェクトから取り込む手順は、そのライブラリのドキュメントを読むことを推奨します。ライブラリの CMakeLists.txt とビルド構成を調べることも役立ちます。

同じ方法で、サードパーティのライブラリを包み、コンポーネントとして使うこともできます。たとえば :component:`mbedtls` コンポーネントは、Espressif がフォークした `mbedtls <https://github.com/Mbed-TLS/mbedtls>`_ のラッパーです。:component_file:`コンポーネントの CMakeLists.txt <mbedtls/CMakeLists.txt>` を参照してください。

CMake 変数 ``ESP_PLATFORM`` は、ESP-IDF のビルドシステムを使っているときは常に 1 です。IDF 固有の処理が必要なときは、一般的な CMake コードの中で ``if (ESP_PLATFORM)`` のような判定を使えます。


外部ライブラリから ESP-IDF のコンポーネントを使う
---------------------------------------------------

上の例は、外部ライブラリ ``foo`` （``import_lib`` の例では ``tinyxml``）が、libc や libstdc++ などの共通 API 以外の ESP-IDF API を必要としない前提です。外部ライブラリがほかの ESP-IDF コンポーネントの提供する API を使う必要があるなら、外部の CMakeLists.txt で、ライブラリターゲット ``idf::<componentname>`` への依存を追加して指定します。

たとえば ``foo/CMakeLists.txt`` では次のようにします::

  add_library(foo bar.c fizz.cpp buzz.cpp)

  if(ESP_PLATFORM)
    # On ESP-IDF, bar.c needs to include esp_flash.h from the spi_flash component
    target_link_libraries(foo PRIVATE idf::spi_flash)
  endif()


コンポーネントでビルド済みライブラリを使う
==========================================

.. highlight:: cmake

別のビルド処理で作った、ビルド済みのスタティックライブラリ（``.a`` ファイル）を持っている場合もあります。

ESP-IDF のビルドシステムは、ビルド済みライブラリを簡単に取り込んで使うためのユーティリティ関数 ``add_prebuilt_library`` を提供します::

  add_prebuilt_library(target_name lib_path [REQUIRES req1 req2 ...] [PRIV_REQUIRES req1 req2 ...])

各引数の意味は次のとおりです。

- ``target_name`` - インポートしたライブラリを参照する名前。ほかのターゲットへリンクするときなどに使います
- ``lib_path`` - ビルド済みライブラリへのパス。絶対パスか、コンポーネントディレクトリからの相対パスです

任意の引数 ``REQUIRES`` と ``PRIV_REQUIRES`` は、ほかのコンポーネントへの依存を指定します。意味は ``idf_component_register`` の引数と同じです。

ビルド済みライブラリは、それを使うプロジェクトと同じターゲット向けにコンパイルされている必要があります。ビルド済みライブラリに関係する設定も一致している必要があります。ここを見落とすと、app で見つけにくい不具合の原因になることがあります。

例は :example:`build_system/cmake/import_prebuilt` を参照してください。


カスタムの CMake プロジェクトで ESP-IDF を使う
================================================

ESP-IDF は、アプリケーションを簡単に作るためのテンプレート CMake プロジェクトを提供しています。一方、既存の CMake プロジェクトをすでに持っている場合や、独自のプロジェクトを作りたい場合もあります。そのときは、IDF のコンポーネントをライブラリとして使い、ユーザー自身のターゲット（ライブラリや実行ファイル）へリンクできると便利です。

:idf_file:`tools/cmake/idf.cmake` が提供する :ref:`ビルドシステムの API <cmake_buildsystem_api>` を使うと、それができます。たとえば次のとおりです。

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

:example:`build_system/cmake/idf_as_lib` の例は、カスタムの CMake プロジェクトで、:example:`Hello World アプリケーション <get-started/hello_world>` と同等のアプリケーションを作る方法を示しています。

.. only:: esp32

   .. note:: IDF のビルドシステムがコンパイラフラグを設定できるのは、自身がビルドするソースファイルだけです。外部の CMakeLists.txt を使い、PSRAM を有効にしているときは、C コンパイラの引数に ``-mfix-esp32-psram-cache-issue`` を追加してください。このフラグの詳細は ``CONFIG_SPIRAM_CACHE_WORKAROUND`` を参照してください。


.. _cmake_buildsystem_api:

ESP-IDF の CMake ビルドシステム API
=======================================

idf_build のコマンド
--------------------

.. code-block:: none

  idf_build_get_property(var property [GENERATOR_EXPRESSION])

:ref:`ビルドプロパティ <cmake-build-properties>` *property* を取得し、現在のスコープからアクセスできる *var* に格納します。*GENERATOR_EXPRESSION* を指定すると、実際の値ではなく、そのプロパティのジェネレータ式文字列を取得します。ジェネレータ式に対応する CMake コマンドで使えます。

.. code-block:: none

  idf_build_set_property(property val [APPEND])

:ref:`ビルドプロパティ <cmake-build-properties>` *property* を、値 *val* に設定します。*APPEND* を指定すると、指定した値をプロパティの現在の値へ追加します。プロパティがまだないか、現在空なら、指定した値が最初の要素になります。

.. code-block:: none

  idf_build_component(component_dir [component_source])

コンポーネントを含むディレクトリ *component_dir* を、ビルドシステムへ提示します。相対パスは、現在のディレクトリを基準に絶対パスへ変換されます。

任意の引数 *component_source* で、コンポーネントの出所を示せます（既定: "project_components"）。

この引数は、同じ名前のコンポーネントを上書きするときの優先順位を決めます。詳細は :ref:`同じ名前のコンポーネントが複数ある場合 <cmake-components-same-name>` を参照してください。

この引数は、次の値に対応します（優先順位の高い方から）。

- "project_components" - プロジェクトのコンポーネント
- "project_extra_components" - ``EXTRA_COMPONENT_DIRS`` のコンポーネント
- "project_managed_components" - IDF Component Manager が管理する、プロジェクトのカスタム依存
- "idf_components" - ESP-IDF 組み込みのコンポーネント。通常は :idf:`/components` の下にあります

たとえば "json" という名前のコンポーネントが "idf_components" と "project_components" の両方にあると、"project_components" の方が "idf_components" より優先されます。

.. warning::

    このコマンドの呼び出しは、すべて `idf_build_process` より前に行う必要があります。このコマンドは、ビルド中にそのコンポーネントが処理されることを保証しません（`idf_build_process` の引数 `COMPONENTS` の説明を参照してください）。

.. code-block:: none

  idf_build_process(target
                    [PROJECT_DIR project_dir]
                    [PROJECT_VER project_ver]
                    [PROJECT_NAME project_name]
                    [SDKCONFIG sdkconfig]
                    [SDKCONFIG_DEFAULTS sdkconfig_defaults]
                    [BUILD_DIR build_dir]
                    [COMPONENTS component1 component2 ...])

ESP-IDF のコンポーネントをビルドへ含めるための、中心的な処理を行います。コンポーネントの設定、ライブラリの作成、依存の展開と解決などです。その中で特に重要なのは、各コンポーネントの ``idf_component_register`` を呼んでライブラリを作る処理です。このコマンドは各コンポーネントのライブラリを作り、idf::*component_name* という形式のエイリアスでアクセスできます。
これらのエイリアスを使うと、コンポーネントを自分のターゲット（ライブラリまたは実行ファイル）へリンクできます。

呼び出しでは、引数 *target* でターゲットチップを指定する必要があります。任意の引数は次のとおりです。

- PROJECT_DIR - プロジェクトのディレクトリ。既定は CMAKE_SOURCE_DIR です
- PROJECT_NAME - プロジェクトの名前。既定は CMAKE_PROJECT_NAME です
- PROJECT_VER - プロジェクトのバージョンまたはリビジョン。既定は "1" です
- SDKCONFIG - 生成される sdkconfig ファイルの出力パス。既定は、PROJECT_DIR が設定されていれば PROJECT_DIR/sdkconfig、そうでなければ CMAKE_SOURCE_DIR/sdkconfig です
- SDKCONFIG_DEFAULTS - ビルドで使う既定設定を含むファイルのリスト（リストにはフルパスが必要）。既定は空です。リストの各値 *filename* について、ファイル *filename.target* が存在すれば、その設定も読み込まれます
- BUILD_DIR - 生成されたバイナリ、テキストファイル、コンポーネントなど、ESP-IDF のビルド関連の生成物を置くディレクトリ。既定は CMAKE_BINARY_DIR です
- COMPONENTS - ビルドシステムが知っているコンポーネント（`idf_build_component` で追加したもの）のうち、処理するコンポーネントを選びます。ビルドを絞るために使います。
  依存の連鎖で必要になるほかのコンポーネントは自動的に追加されます。このリストのコンポーネントの公開要件と非公開要件が自動的に追加され、さらにそれらの要件の公開要件と非公開要件も追加され、以下同様です。指定しなければ、ビルドシステムが知っているすべてのコンポーネントが処理されます。

.. code-block:: none

  idf_build_executable(executable)

ESP-IDF のビルドで使う実行ファイル *executable* を指定します。書き込みに関する依存や、追加のバイナリファイルの生成など、追加のターゲットを結び付けます。``idf_build_process`` のあとに呼び出してください。

.. code-block:: none

  idf_build_get_config(var config [GENERATOR_EXPRESSION])

指定した config の値を取得します。ビルドプロパティと同様に、*GENERATOR_EXPRESSION* を指定すると、実際の値ではなく、その config のジェネレータ式文字列を取得します。ジェネレータ式に対応する CMake コマンドで使えます。ただし、実際の config の値が分かるのは ``idf_build_process`` を呼び出したあとです。

.. code-block:: none

  idf_build_add_post_elf_dependency(elf_filename dep_target)

ELF をリンクしたあと（post-ELF）、バイナリイメージを生成する前に実行しなければならない依存を登録します。``elf2image`` を実行する前に、コンポーネントが ELF をその場で後処理するときに役立ちます（メタデータを挿入する、セクションを削る、追加のシンボルファイルを生成する、など）。依存ターゲット ``dep_target`` は、有効な CMake ターゲットでなければなりません。ルールが ELF を読んだり変更したりするなら、カスタムコマンドの ``DEPENDS`` に ELF ファイルを宣言してください。

.. important::

   post-ELF の手順を作るときは、ビルドグラフが循環しないようにしてください。

   - ELF 自身をカスタムコマンドの出力にしないでください。別の出力を作ります（たとえば ``app.elf.post``、``app.elf.symbols``、または単純なマーカーファイル）。
   - ELF をその場で変更しなければならない場合は、追加の出力ファイルも作り、変更後にそのタイムスタンプを ELF より新しくしてください（たとえば ``cmake -E touch`` を使います）。出力ファイルのタイムスタンプが変更後の ELF より新しければ、CMake はそのルールを満たしたとみなし、以降のビルドで再実行しません。

   これらの規則に従うと、post-ELF のフックは意図した順序で実行され、無限の再ビルドループを引き起こしません。

例:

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

指定した ELF ファイルに登録されている post-ELF 依存のリストを取得し、``out_var`` に格納します。


.. _cmake-build-properties:

idf_build のプロパティ
----------------------

ビルドを表すプロパティです。値はビルドコマンド ``idf_build_get_property`` で取得できます。たとえば、ビルドに使う Python インタープリタを得るには次のようにします。

.. code-block:: cmake

  idf_build_get_property(python PYTHON)
  message(STATUS "The Python interpreter is: ${python}")

- BUILD_DIR - ビルドディレクトリ。``idf_build_process`` の引数 BUILD_DIR から設定されます
- BUILD_COMPONENTS - ビルドに含まれるコンポーネントのリスト。``idf_build_process`` が設定します
- BUILD_COMPONENT_ALIASES - ビルドに含まれるコンポーネントのライブラリエイリアスのリスト。``idf_build_process`` が設定します
- C_COMPILE_OPTIONS - すべてのコンポーネントの C ソースファイルに適用されるコンパイルオプション
- COMPILE_OPTIONS - C か C++ かにかかわらず、すべてのコンポーネントのソースファイルに適用されるコンパイルオプション
- COMPILE_DEFINITIONS - すべてのコンポーネントのソースファイルに適用されるコンパイル定義
- CXX_COMPILE_OPTIONS - すべてのコンポーネントの C++ ソースファイルに適用されるコンパイルオプション
- DEPENDENCIES_LOCK - コンポーネントマネージャが使うロックファイルのパス。既定値は、プロジェクトのパスの下の ``dependencies.lock`` です
- EXECUTABLE - プロジェクトの実行ファイル。``idf_build_executable`` の呼び出しで設定されます
- EXECUTABLE_NAME - 拡張子を除いたプロジェクトの実行ファイル名。``idf_build_executable`` の呼び出しで設定されます
- EXECUTABLE_DIR - 出力される実行ファイルを含むパス
- IDF_COMPONENT_MANAGER - コンポーネントマネージャは既定で有効です。このプロパティが ``0`` なら、環境変数 IDF_COMPONENT_MANAGER によって無効にされています
- IDF_PATH - ESP-IDF のパス。環境変数 IDF_PATH から設定され、未設定なら ``idf.cmake`` の場所から推定されます
- IDF_TARGET - ビルドの対象チップ。``idf_build_process`` の必須引数 target から設定されます
- IDF_VER - ESP-IDF のバージョン。バージョンファイル、または IDF_PATH リポジトリの Git リビジョンから設定されます
- INCLUDE_DIRECTORIES - すべてのコンポーネントのソースファイル用のインクルードディレクトリ
- KCONFIGS - ビルド内のコンポーネントで見つかった Kconfig ファイルのリスト。``idf_build_process`` が設定します
- KCONFIG_PROJBUILDS - ビルド内のコンポーネントで見つかった Kconfig.projbuild ファイルのリスト。``idf_build_process`` が設定します
- MINIMAL_BUILD - ほかのすべてのコンポーネントが必要とする「共通」コンポーネントと、``main`` コンポーネントだけの直接または間接の依存であるコンポーネントだけを含めて、最小のビルドを行います。既定ではこのプロパティは無効（``OFF``）ですが、``ON`` にすると有効になります
- PROJECT_NAME - プロジェクトの名前。``idf_build_process`` の引数 PROJECT_NAME から設定されます
- PROJECT_DIR - プロジェクトのディレクトリ。``idf_build_process`` の引数 PROJECT_DIR から設定されます
- PROJECT_VER - プロジェクトのバージョン。``idf_build_process`` の引数 PROJECT_VER から設定されます
- PYTHON - ビルドに使う Python インタープリタ。環境変数 PYTHON があればそれから設定され、なければ "python" が使われます
- SDKCONFIG - 出力される設定ファイルへのフルパス。``idf_build_process`` の引数 SDKCONFIG から設定されます
- SDKCONFIG_DEFAULTS - ビルドで使う既定設定を含むファイルのリスト。``idf_build_process`` の引数 SDKCONFIG_DEFAULTS から設定されます
- SDKCONFIG_HEADER - コンポーネント設定を含む C/C++ ヘッダファイルへのフルパス。``idf_build_process`` が設定します
- SDKCONFIG_CMAKE - コンポーネント設定を含む CMake ファイルへのフルパス。``idf_build_process`` が設定します
- SDKCONFIG_JSON - コンポーネント設定を含む JSON ファイルへのフルパス。``idf_build_process`` が設定します
- SDKCONFIG_JSON_MENUS - 設定メニューを含む JSON ファイルへのフルパス。``idf_build_process`` が設定します


idf_component のコマンド
--------------------------

.. code-block:: none

  idf_component_get_property(var component property [GENERATOR_EXPRESSION])

指定した *component* の :ref:`コンポーネントプロパティ <cmake-component-properties>` *property* を取得し、現在のスコープからアクセスできる *var* に格納します。*GENERATOR_EXPRESSION* を指定すると、実際の値ではなく、そのプロパティのジェネレータ式文字列を取得します。ジェネレータ式に対応する CMake コマンドで使えます。

.. code-block:: none

  idf_component_set_property(component property val [APPEND])

指定した *component* の :ref:`コンポーネントプロパティ <cmake-component-properties>` *property* を、値 *val* に設定します。*APPEND* を指定すると、指定した値をプロパティの現在の値へ追加します。プロパティがまだないか、現在空なら、指定した値が最初の要素になります。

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

コンポーネントをビルドシステムへ登録します。CMake コマンド ``project()`` と同様に、コンポーネントの CMakeLists.txt から直接呼び出してください（関数やマクロを経由しません）。ほかのコマンドより前に呼ぶことを推奨します。``idf_component_register`` より前に呼べないコマンドの目安は次のとおりです。

  - CMake のスクリプトモードで有効でないコマンド
  - project_include.cmake で定義したカスタムコマンド
  - ``idf_build_get_property`` 以外のビルドシステム API コマンド。ただし、そのプロパティがまだ設定されていない可能性も考慮してください

変数を設定したり操作したりするコマンドは、通常 ``idf_component_register`` より前に呼んでも問題ありません。

``idf_component_register`` の引数には、次のものがあります。

  - SRCS - コンポーネントのスタティックライブラリを作るために使う、コンポーネントのソースファイル。指定しないと、コンポーネントは設定だけのコンポーネントとして扱われ、代わりにインターフェースライブラリが作られます。
  - SRC_DIRS, EXCLUDE_SRCS - SRCS でソースファイルを手作業で指定する代わりに、ディレクトリを指定してソースファイル（.c、.cpp、.S）をグロブします。:ref:`CMake のグロブの制限 <cmake-file-globbing>` を受けます。EXCLUDE_SRCS に指定したソースファイルは、グロブした結果から除かれます。
  - INCLUDE_DIRS - コンポーネントディレクトリからの相対パス。現在のコンポーネントを要求するほかのすべてのコンポーネントの、インクルード検索パスへ追加されます
  - PRIV_INCLUDE_DIRS - ディレクトリのパス。コンポーネントディレクトリからの相対パスでなければなりません。このコンポーネントのソースファイルだけのインクルード検索パスへ追加されます
  - REQUIRES - このコンポーネントの公開要件
  - PRIV_REQUIRES - このコンポーネントの非公開要件。設定だけのコンポーネントでは無視されます
  - LDFRAGMENTS - コンポーネントのリンカフラグメントファイル
  - REQUIRED_IDF_TARGETS - コンポーネントが対応する唯一のターゲットを指定します
  - KCONFIG - 既定の Kconfig ファイルを上書きします
  - KCONFIG_PROJBUILD - 既定の Kconfig.projbuild ファイルを上書きします
  - WHOLE_ARCHIVE - 指定すると、リンク時にコンポーネントライブラリが ``-Wl,--whole-archive`` と ``-Wl,--no-whole-archive`` で囲まれます。コンポーネントプロパティ ``WHOLE_ARCHIVE`` を設定するのと同じ効果です。

.. only:: esp32p4

  ESP32-P4 では、``idf_component_register`` は ``ENABLE_LLVM_OPT`` も受け付けます。menuconfig で有効にした LLVM の最適化を、コンポーネント内のすべてのソースファイルへ適用します。選択したコンパイラが Clang でないときは無視されます。:ref:`LLVM の最適化 <cmake-llvm-optimizations>` を参照してください。

次の引数は :ref:`コンポーネントへデータを埋め込む <cmake_embed_data>` ために使い、コンポーネントが設定だけかどうかを判定するときはソースファイルとみなされます。そのため、ソースファイルを指定していなくても、次のどちらかを指定すると、コンポーネントのために内部でスタティックライブラリが作られます。

  - EMBED_FILES - コンポーネントへ埋め込むバイナリファイル
  - EMBED_TXTFILES - コンポーネントへ埋め込むテキストファイル


.. _cmake-component-properties:

idf_component のプロパティ
----------------------------

コンポーネントを表すプロパティです。値はビルドコマンド ``idf_component_get_property`` で取得できます。たとえば ``freertos`` コンポーネントのディレクトリを得るには、次のようにします。

.. code-block:: cmake

  idf_component_get_property(dir freertos COMPONENT_DIR)
  message(STATUS "The 'freertos' component directory is: ${dir}")

- COMPONENT_ALIAS - コンポーネントを外部ターゲットへリンクするために使う、COMPONENT_LIB のエイリアス。``idf_build_component`` が設定し、エイリアスライブラリ自体は ``idf_component_register`` が作ります
- COMPONENT_DIR - コンポーネントのディレクトリ。``idf_build_component`` が設定します
- COMPONENT_OVERRIDEN_DIR - :ref:`このコンポーネントが別のコンポーネントを上書きする <cmake-components-same-name>` 場合に、元のコンポーネントのディレクトリが入ります
- COMPONENT_LIB - 作成されるコンポーネントのスタティックライブラリ、またはインターフェースライブラリの名前。``idf_build_component`` が設定し、ライブラリ自体は ``idf_component_register`` が作ります
- COMPONENT_NAME - コンポーネントの名前。コンポーネントディレクトリの名前に基づき、``idf_build_component`` が設定します
- COMPONENT_TYPE - コンポーネントの種類。LIBRARY または CONFIG_ONLY です。ソースファイルを指定するか、ファイルを埋め込むと、種類は LIBRARY になります
- COMPONENT_SOURCE - コンポーネントの出所。"idf_components"、"project_managed_components"、"project_components"、"project_extra_components" のいずれかです。同じ名前のコンポーネントを上書きする優先順位を決めるために使います
- EMBED_FILES - コンポーネントへ埋め込むファイルのリスト。``idf_component_register`` の引数 EMBED_FILES から設定されます
- EMBED_TXTFILES - コンポーネントへ埋め込むテキストファイルのリスト。``idf_component_register`` の引数 EMBED_TXTFILES から設定されます
- INCLUDE_DIRS - コンポーネントのインクルードディレクトリのリスト。``idf_component_register`` の引数 INCLUDE_DIRS から設定されます
- KCONFIG - コンポーネントの Kconfig ファイル。``idf_build_component`` が設定します
- KCONFIG_PROJBUILD - コンポーネントの Kconfig.projbuild。``idf_build_component`` が設定します
- LDFRAGMENTS - コンポーネントのリンカフラグメントファイルのリスト。``idf_component_register`` の引数 LDFRAGMENTS から設定されます
- MANAGED_PRIV_REQUIRES - IDF Component Manager が、``idf_component.yml`` マニフェストの依存から追加した、非公開のコンポーネント依存のリスト
- MANAGED_REQUIRES - IDF Component Manager が、``idf_component.yml`` マニフェストの依存から追加した、公開のコンポーネント依存のリスト
- PRIV_INCLUDE_DIRS - コンポーネントの非公開インクルードディレクトリのリスト。種類が LIBRARY のコンポーネントで、``idf_component_register`` の PRIV_INCLUDE_DIRS から設定されます
- PRIV_REQUIRES - 非公開のコンポーネント依存のリスト。``idf_component_register`` の引数 PRIV_REQUIRES の値と、``idf_component.yml`` マニフェストの依存から設定されます
- REQUIRED_IDF_TARGETS - コンポーネントが対応するターゲットのリスト。``idf_component_register`` の引数 REQUIRED_IDF_TARGETS から設定されます
- REQUIRES - 公開のコンポーネント依存のリスト。``idf_component_register`` の引数 REQUIRES の値と、``idf_component.yml`` マニフェストの依存から設定されます
- SRCS - コンポーネントのソースファイルのリスト。``idf_component_register`` の引数 SRCS、または SRC_DIRS と EXCLUDE_SRCS から設定されます
- WHOLE_ARCHIVE - このプロパティが ``TRUE`` （または CMake で真になる値。1、``ON``、``YES``、``Y``）のとき、リンク時にコンポーネントライブラリが ``-Wl,--whole-archive`` と ``-Wl,--no-whole-archive`` で囲まれます。オブジェクトファイルがアプリケーションの残りの部分から参照を解決しなくても、すべてのオブジェクトファイルを実行ファイルへ含めるよう、リンカに強制できます。リンク時の登録に頼るプラグインやモジュールをコンポーネントが含むときに、よく使います。既定は ``FALSE`` です。コンポーネントの CMakeLists.txt から ``TRUE`` に設定できます


.. _cmake-file-globbing:

ファイルのグロブとインクリメンタルビルド
==========================================

.. highlight:: cmake

ESP-IDF のコンポーネントへソースファイルを含めるときの推奨は、``idf_component_register`` の引数 SRCS で手作業で列挙することです::

  idf_component_register(SRCS library/a.c library/b.c platform/platform.c
                         ...)

この推奨は、ソースファイルを手作業で列挙するという `CMake の推奨されるやり方 <https://gist.github.com/mbinna/c61dbb39bca0e4fb7d1f73b0d66a4fd1/>`_ に沿っています。ただし、ビルドへ足すソースファイルが多いと不便なことがあります。ESP-IDF のビルドシステムは、``SRC_DIRS`` でソースファイルを指定する別の方法を提供します::

  idf_component_register(SRC_DIRS library platform
                         ...)

これは内部でグロブを使い、指定したディレクトリからソースファイルを探します。ただし、この方法を使っているときに新しいソースファイルを足しても、CMake は自動的に再実行すべきことを知らないので、そのファイルはビルドへ追加されません。

自分でファイルを足すなら、この代償は受け入れられます。クリーンビルドを走らせるか、``idf.py reconfigure`` を実行して CMake_ を手作業で再実行できるからです。一方、Git のようなソース管理ツールで新しい版をチェックアウトするかもしれない人とプロジェクトを共有すると、問題は難しくなります。

ESP-IDF の一部であるコンポーネントでは、サードパーティの Git と CMake の連携モジュール（:idf_file:`/tools/cmake/third_party/GetGitRevisionDescription.cmake`）を使っています。リポジトリのコミットが変わると、CMake を自動的に再実行します。新しい ESP-IDF のバージョンをチェックアウトすると、CMake が自動的に再実行されます。

プロジェクトのコンポーネント（ESP-IDF の一部ではないもの）には、いくつかの選択肢があります。

- プロジェクトのファイルを Git で管理しているなら、ESP-IDF は Git のリビジョンを自動的に追跡し、リビジョンが変わると CMake を再実行します。
- 一部のコンポーネントを、プロジェクトのリポジトリでも ESP-IDF のリポジトリでもない別の git リポジトリに置いているなら、コンポーネントの CMakeLists で関数 ``git_describe`` を呼べます。Git のリビジョンが変わったときに、CMake の再実行を自動的に引き起こします。
- Git を使わないなら、ソースファイルが変わる可能性があるたびに、``idf.py reconfigure`` を手作業で実行してください。
- この問題を完全に避けるには、``idf_component_register`` の引数 ``SRCS`` を使い、プロジェクトのコンポーネントのソースファイルをすべて列挙します。

どの方法がよいかは、個々のプロジェクトとその利用者によります。


.. _build_system_metadata:
.. _ビルドシステムのメタデータ:

ビルドシステムのメタデータ
============================

IDE やほかのビルドシステムへ統合するために、CMake がビルド処理を実行すると、``build/`` ディレクトリにいくつかのメタデータファイルが生成されます。これらのファイルを再生成するには、``cmake`` または ``idf.py reconfigure`` （またはほかの ``idf.py`` のビルドコマンド）を実行します。

- ``compile_commands.json`` は、プロジェクトでコンパイルされるすべてのソースファイルを記述する、標準形式の JSON ファイルです。CMake の機能がこのファイルを生成し、多くの IDE が解析方法を知っています。
- ``project_description.json`` には、ESP-IDF プロジェクトについての一般的な情報や、設定されたパスなどが入ります。
- ``flasher_args.json`` には、プロジェクトのバイナリファイルを書き込むための esptool の引数が入ります。esptool に直接渡せる ``flash_*_args`` ファイルもあります。:ref:`書き込み引数 <flash_parameters>` を参照してください。
- ``CMakeCache.txt`` は CMake のキャッシュファイルで、CMake の処理やツールチェーンなど、ほかの情報が入ります。
- ``config/sdkconfig.json`` は、プロジェクトの設定値を JSON 形式にしたものです。
- ``config/kconfig_menus.json`` は、menuconfig に表示されるメニューを JSON 形式にしたもので、外部の IDE の UI で使います。


JSON 設定サーバー
-----------------

``kconfserver`` というツールは、IDE が設定システムのロジックと簡単に連携できるようにするために提供されています。``kconfserver`` はバックグラウンドで動き、プロセスの標準入力と標準出力を通じて JSON を読み書きし、呼び出し元のプロセスとやり取りするように設計されています。

プロジェクトから ``kconfserver`` を実行するには、``idf.py confserver`` または ``ninja kconfserver``、あるいは別のビルドジェネレータから引き起こす同様のターゲットを使います。

``kconfserver`` の詳細は、`esp-idf-kconfig のドキュメント <https://docs.espressif.com/projects/esp-idf-kconfig/en/latest/kconfserver/index.html>`_ を参照してください。


ビルドシステムの内部
======================

ビルドスクリプト
----------------

ESP-IDF ビルドシステムのリストファイルは :idf:`/tools/cmake` にあります。ビルドシステムの中核の機能を実装するモジュールは、次のとおりです。

    - build.cmake - ビルドに関するコマンド。ビルドの初期化、ビルドプロパティの取得と設定、ビルドの処理です。
    - component.cmake - コンポーネントに関するコマンド。コンポーネントの追加、コンポーネントプロパティの取得と設定、コンポーネントの登録です。
    - kconfig.cmake - Kconfig ファイルから設定ファイル（sdkconfig、sdkconfig.h、sdkconfig.cmake など）を生成します。
    - ldgen.cmake - リンカフラグメントファイルから、最終的なリンカスクリプトを生成します。
    - target.cmake - ビルドターゲットとツールチェーンファイルを設定します。
    - utilities.cmake - その他のヘルパーコマンドです。

 これらのファイルのほかに、:idf:`/tools/cmake` には重要な CMake スクリプトが 2 つあります。

    - idf.cmake - ビルドを準備し、上に挙げた中核モジュールをインクルードします。ESP-IDF のビルドシステムの機能へアクセスするために、CMake プロジェクトからインクルードします。
    - project.cmake - ``idf.cmake`` をインクルードし、実行ファイルのビルドの手間の大部分を引き受けるカスタムの ``project()`` コマンドを提供します。標準的な ESP-IDF プロジェクトの最上位 CMakeLists.txt からインクルードします。

:idf:`/tools/cmake` の残りのファイルは、ビルド処理で使う補助スクリプト、またはサードパーティのスクリプトです。


ビルドの処理
------------

この節では、標準的な ESP-IDF アプリケーションのビルド処理を説明します。ビルド処理は、おおよそ 4 つの段階に分けられます。

.. blockdiag::
    :scale: 100%
    :caption: ESP-IDF ビルドシステムの処理
    :align: center

    blockdiag idf-build-system-process {
        Initialization -> Enumeration
        Enumeration -> Processing
        Processing -> Finalization
    }


初期化
^^^^^^

この段階では、ビルドに必要なパラメータを準備します。

    - ``project.cmake`` が ``idf.cmake`` をインクルードすると、次の手順が実行されます。
        - 環境変数から ``IDF_PATH`` を設定するか、最上位の CMakeLists.txt がインクルードした ``project.cmake`` のパスから推定します。
        - :idf:`/tools/cmake` を ``CMAKE_MODULE_PATH`` へ追加し、中核モジュールと、各種のヘルパーやサードパーティのスクリプトをインクルードします。
        - 既定の Python インタープリタなど、ビルドツールと実行ファイルを設定します。
        - ESP-IDF の git リビジョンを取得し、``IDF_VER`` として保存します。
        - グローバルなビルド指定、つまりビルド内のすべてのコンポーネント向けのコンパイルオプション、コンパイル定義、インクルードディレクトリを設定します。
        - :idf:`components` のコンポーネントをビルドへ追加します。
    - カスタムの ``project()`` コマンドの最初の部分では、次の手順を実行します。
        - 環境変数または CMake キャッシュから ``IDF_TARGET`` を設定し、使う ``CMAKE_TOOLCHAIN_FILE`` を対応させます。
        - ``EXTRA_COMPONENT_DIRS`` のコンポーネントをビルドへ追加します。
        - ``COMPONENTS`` / ``EXCLUDE_COMPONENTS``、``SDKCONFIG``、``SDKCONFIG_DEFAULTS`` などの変数から、コマンド ``idf_build_process()`` を呼ぶ引数を準備します。

  ``idf_build_process()`` コマンドの呼び出しが、この段階の終わりです。


列挙
^^^^
  この段階では、ビルドで処理するコンポーネントの最終的なリストを作ります。``idf_build_process()`` の前半で行われます。

    - 各コンポーネントの公開要件と非公開要件を取得します。子プロセスが作られ、各コンポーネントの CMakeLists.txt をスクリプトモードで実行します。``idf_component_register`` の引数 REQUIRES と PRIV_REQUIRES の値が、親のビルド処理へ返されます。これを早期展開と呼びます。この手順の間、変数 ``CMAKE_BUILD_EARLY_EXPANSION`` が定義されます。
    - 公開要件と非公開要件に基づき、コンポーネントを再帰的に含めます。
    - IDF Component Manager が無効でなければ、コンポーネントの依存を解決するために呼び出されます。
      - プロジェクトに含まれるマニフェストと依存を探します。
      - コンポーネントの依存を解決するために、バージョン解決の処理を始めます。
      - バージョン解決が成功すると、IDF Component Manager は依存をダウンロードしてビルドへ統合し、IDF Component Manager がインストールした依存の正確なバージョンの一覧を含む ``dependencies.lock`` を作ります。


処理
^^^^

  この段階では、ビルド内のコンポーネントを処理します。``idf_build_process()`` の後半です。

  - sdkconfig ファイルからプロジェクト設定を読み込み、sdkconfig.cmake とヘッダ sdkconfig.h を生成します。これらは、ビルドスクリプトから使える設定変数と、C/C++ のソースやヘッダから使えるマクロを、それぞれ定義します。
  - 各コンポーネントの ``project_include.cmake`` をインクルードします。
  - 各コンポーネントをサブディレクトリとして追加し、その CMakeLists.txt を処理します。コンポーネントの CMakeLists.txt は登録コマンド ``idf_component_register`` を呼び、ソースファイルやインクルードディレクトリの追加、コンポーネントライブラリの作成、依存のリンクなどを行います。


仕上げ
^^^^^^
  この段階は、``idf_build_process()`` のあとのすべてです。

  - 実行ファイルを作り、コンポーネントライブラリをリンクします。
  - project_description.json などのプロジェクトのメタデータファイルを生成し、ビルドしたプロジェクトについての関連情報を表示します。

詳細は :idf_file:`/tools/cmake/project.cmake` を参照してください。


.. _migrating_from_make:

ESP-IDF の GNU Make システムから移行する
==========================================

CMake ベースの ESP-IDF ビルドシステムには、古い GNU Make ベースのシステムとよく似た点があります。開発者は、インクルードディレクトリやソースファイルなどの値を渡す必要があります。ただし書き方は異なり、登録コマンド ``idf_component_register`` の引数として渡します。


自動変換ツール
--------------

ESP-IDF v4.x のリリースには、`tools/cmake/convert_to_cmake.py` というプロジェクトの自動変換ツールがありました。`make` ビルドシステムへの依存があるため、このスクリプトは v5.0 で削除されました。


CMake では使えなくなったもの
----------------------------

CMake ベースのシステムでは、大きく変わった機能や、なくなった機能があります。次の変数は、CMake ベースのビルドシステムにはもうありません。

- ``COMPONENT_BUILD_DIR``: 代わりに ``CMAKE_CURRENT_BINARY_DIR`` を使います。
- ``COMPONENT_LIBRARY``: 既定は ``$(COMPONENT_NAME).a`` でしたが、ライブラリ名はコンポーネントから上書きできました。コンポーネントライブラリの名前は、コンポーネントから上書きできなくなりました。
- ``CC``、``LD``、``AR``、``OBJCOPY``: gcc の xtensa クロスツールチェーンの各ツールへのフルパスです。代わりに ``CMAKE_C_COMPILER``、``CMAKE_C_LINK_EXECUTABLE``、``CMAKE_OBJCOPY`` などを使います。`一覧はこちら <cmake language variables_>`_ を参照してください。
- ``HOSTCC``、``HOSTLD``、``HOSTAR``: ホストのネイティブツールチェーンの各ツールの完全な名前です。これらは提供されなくなったので、外部プロジェクトは必要なホストのツールチェーンを自分で検出してください。
- ``COMPONENT_ADD_LDFLAGS``: リンカフラグの上書きに使っていました。代わりに CMake の `target_link_libraries`_ コマンドを使います。
- ``COMPONENT_ADD_LINKER_DEPS``: リンクが依存すべきファイルのリストです。`target_link_libraries`_ は、通常これらの依存を自動的に推定します。リンカスクリプトには、用意されているカスタムの CMake 関数 ``target_linker_scripts`` を使います。
- ``COMPONENT_SUBMODULES``: 使われなくなりました。ビルドシステムは、ESP-IDF リポジトリ内のすべてのサブモジュールを自動的に列挙します。
- ``COMPONENT_EXTRA_INCLUDES``: 絶対パスについて、``COMPONENT_PRIV_INCLUDEDIRS`` の代わりに使っていました。今はすべての場合に、``idf_component_register`` の引数 ``PRIV_INCLUDE_DIRS`` を使います（相対パスでも絶対パスでも構いません）。
- ``COMPONENT_OBJS``: 以前は、コンポーネントのソースをオブジェクトファイルのリストとして指定できました。今は、``idf_component_register`` の引数 ``SRCS`` で、ソースファイルのリストとして指定します。
- ``COMPONENT_OBJEXCLUDE``: ``idf_component_register`` の引数 ``EXCLUDE_SRCS`` に置き換わりました。代わりに、ソースファイルを指定します（絶対パスか、コンポーネントディレクトリからの相対パス）。
- ``COMPONENT_EXTRA_CLEAN``: 代わりにプロパティ ``ADDITIONAL_CLEAN_FILES`` を設定します。ただし、:ref:`この機能には CMake の制限がある <ADDITIONAL_CLEAN_FILES_note>` 点に注意してください。
- ``COMPONENT_OWNBUILDTARGET`` と ``COMPONENT_OWNCLEANTARGET``: 代わりに CMake の `ExternalProject`_ を使います。詳細は :ref:`コンポーネントのビルド処理を完全に上書きする <component-build-full-override>` を参照してください。
- ``COMPONENT_CONFIG_ONLY``: 代わりに、引数なしで ``idf_component_register`` を呼びます。:ref:`設定だけのコンポーネント <config_only_component>` を参照してください。
- ``CFLAGS``、``CPPFLAGS``、``CXXFLAGS``: 代わりに、同等の CMake コマンドを使います。`コンポーネントのコンパイルを制御する`_ を参照してください。


既定値がないもの
----------------

古い Make ベースのビルドシステムとは違い、次のものには既定値がありません。

- ソースディレクトリ（Make では変数 ``COMPONENT_SRCDIRS``、CMake では ``idf_component_register`` の引数 ``SRC_DIRS``）
- インクルードディレクトリ（Make では変数 ``COMPONENT_ADD_INCLUDEDIRS``、CMake では ``idf_component_register`` の引数 ``INCLUDE_DIRS``）


不要になったもの
----------------

- 古い Make ベースのビルドシステムでは、``COMPONENT_SRCS`` を設定するなら ``COMPONENT_SRCDIRS`` も設定する必要がありました。CMake では、対応する指定は不要です。つまり、``SRCS`` も指定しているときに ``idf_component_register`` へ ``SRC_DIRS`` を指定する必要はありません（実際、``SRC_DIRS`` を指定すると ``SRCS`` は無視されます）。


Make から書き込む
-----------------

``make flash`` や同様のターゲットは、ビルドと書き込みに今でも使えます。ただし、プロジェクトの ``sdkconfig`` はシリアルポートとボーレートを指定しなくなりました。これらを上書きするには、環境変数を使えます。詳細は :ref:`Ninja または Make で書き込む <flash-with-ninja-or-make>` を参照してください。

アプリケーションの例
--------------------

- :example:`build_system/wrappers` は、リンカの機能を使って ESP-IDF とブートローダーの両方で公開関数を再定義または上書きし、関数の既定の振る舞いを変更したり広げたりする方法を示します。

- :example:`custom_bootloader/bootloader_override` は、通常のプロジェクトから第 2 ステージのブートローダーを上書きする方法を示します。起動時に追加のメッセージを表示するカスタムブートローダーを用意し、ターゲット依存や Kconfig のオプションなどの条件に応じて、ブートローダーを条件付きで上書きできます。

- :example:`build_system/cmake/import_lib` は、ExternalProject という CMake モジュールを使って、サードパーティのライブラリを取り込んで使う方法を示します。

- :example:`build_system/cmake/import_prebuilt` は、ビルド済みのスタティックライブラリを ESP-IDF のビルドシステムへ取り込み、依存のあるコンポーネントをビルドして main コンポーネントへリンクし、最終的に現在動作しているパーティションを出力する方法を示します。

- :example:`build_system/cmake/idf_as_lib` は、カスタムの CMake プロジェクトで、:example:`Hello World アプリケーション <get-started/hello_world>` と同等のアプリケーションを作る方法を示します。

- :example:`build_system/cmake/multi_config` は、1 つのコードベースから 1 つのアプリケーションの複数の設定をビルドする方法を示します。よく似た複数の製品向けのバイナリを作るときに役立ちます。

- :example:`build_system/cmake/plugins` は、プラグインのリンク時登録に関する ESP-IDF ビルドシステムの機能を示します。ある機能の実装を複数追加でき、アプリケーションがそれらの実装をすべて知っている必要はありません。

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
