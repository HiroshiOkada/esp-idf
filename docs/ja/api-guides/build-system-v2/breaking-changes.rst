破壊的変更
**********

:link_to_translation:`en:[English]`

:doc:`ビルドシステム v1 </api-guides/build-system>` 向けに書かれたコンポーネントの多くは、変更なしで v2 でもビルドできます。ただし、v1 と v2 の設計の違いにより、v1 コンポーネントに変更が必要になることがあります。このページは、それらの違いと、それぞれへの合わせ方の一覧です。1 つのコンポーネントを v1 と v2 の両方でビルドし続ける方法は、:doc:`managing-compatibility` を参照してください。これらの変更の背景にある概念は :doc:`design` で説明します。

.. _cmakev2-post-elf-unavailable:

``idf_build_add_post_elf_dependency`` と ``idf_build_get_post_elf_dependencies`` は使えません
=============================================================================================

v1 では、実行ファイルがリンクされたあと、バイナリイメージが生成される前に処理を実行する必要があるコンポーネントは、``idf_build_add_post_elf_dependency`` で依存関係を登録し、``idf_build_get_post_elf_dependencies`` でそのような依存関係の一覧を取得します（:doc:`ビルドシステム v1 </api-guides/build-system>` の API を参照）。これらの関数は v2 では **使えません**。

v2 では、代わりにビルドイベントコールバックを使います。コンポーネントの ``project_include.cmake`` で、``idf_component_register_build_event_callback`` を使って ``POST_ELF`` コールバックを登録します。コールバックは実行ファイルのターゲット名を受け取ります。それを使って ``POST_BUILD`` コマンドを付けるか（たとえば ``add_custom_command(TARGET ... POST_BUILD ...)`` ）、実行ファイルに依存するカスタムターゲットを追加します。これにより、内部のビルドプロパティに頼らずに、ELF のあと、バイナリの前に実行するという同じ順序を実現できます。:doc:`build-event-callbacks` を参照してください。

.. _cmakev2-build-components:

ビルドプロパティ ``BUILD_COMPONENTS`` は使えません
==================================================

v1 では、ビルドシステムはプロジェクトがビルドするコンポーネントを、ビルドプロパティ ``BUILD_COMPONENTS`` に集めます。これは、CMake のスクリプトモードでコンポーネントを早期に評価し、``idf_component_register`` で与えられた依存関係に基づいて集めることで実現されます。``BUILD_COMPONENTS`` は、あとで CMake の ``add_subdirectory`` によって再び評価されます。この方法にはいくつかの制約があります。第一に、早期評価の時点では Kconfig 変数が分からないため、コンポーネントは Kconfig 変数に基づく依存関係を表せません。第二に、CMake のスクリプトモードはビルドターゲットや動作を定義するコマンドを許さないため、コンポーネントでどのコマンドを使え、いつ実際に評価されるのかが分かりにくくなっていました。

v2 はこの 2 段階のコンポーネント評価をなくすため、ビルドプロパティ ``BUILD_COMPONENTS`` は存在しません。``idf_build_get_property`` で取得しようとするとエラーになります。``BUILD_COMPONENTS`` は、v1 では主に、ほかにどのコンポーネントがビルドされるかを知り、たとえばソースファイルを追加して動作を変えるためにコンポーネントが使っていました。v2 では、これを ``$<TARGET_EXISTS:tgt>`` ジェネレータ式で置き換えられます。

たとえば v1 では、``esp_netif`` コンポーネントもビルドされるとき、``esp_eth`` コンポーネントは追加の ``esp_eth_netif_glue.c`` ファイル付きでコンパイルされます。

.. code-block:: cmake

    idf_build_get_property(components_to_build BUILD_COMPONENTS)
    if(esp_netif IN_LIST components_to_build)
        list(APPEND srcs "src/esp_eth_netif_glue.c")
    endif()

v2 で動かすには、``BUILD_COMPONENTS`` の使用を次のように置き換える必要があります。

.. code-block:: cmake

    if(IDF_BUILD_V2)
        target_sources(${COMPONENT_TARGET} PRIVATE "$<$<TARGET_EXISTS:idf::esp_netif>:src/esp_eth_netif_glue.c>")
    else()
        idf_build_get_property(components_to_build BUILD_COMPONENTS)
        if(esp_netif IN_LIST components_to_build)
            list(APPEND srcs "src/esp_eth_netif_glue.c")
        endif()
    endif()

.. note::

    ``$<TARGET_EXISTS:tgt>`` ジェネレータ式は v1 と v2 の両方で動きます。ここでは、2 つの異なる方法を示すためだけに ``IDF_BUILD_V2`` を使っています。

.. _cmakev2-early-expansion:

変数 ``CMAKE_BUILD_EARLY_EXPANSION`` は設定されません
=====================================================

v1 では、各コンポーネントは 2 回評価されます。コンポーネントの要件を集める CMake スクリプトモードでの早期パスと、そのあと ``add_subdirectory`` でコンポーネントを評価してターゲットを定義する通常のパスです。v1 は早期パスのあいだ ``CMAKE_BUILD_EARLY_EXPANSION`` 変数を設定し、コンポーネントはそれを使って、ターゲットの定義やビルド時の状態の読み取りなど、通常のパスでだけ実行すべき処理を囲みます。

.. code-block:: cmake

    if(NOT CMAKE_BUILD_EARLY_EXPANSION)
        # In v1, this runs only in the regular pass, not the early one.
        # ...
    endif()

v2 は :ref:`単一パス評価 <cmakev2-term-single-pass-evaluation>` を使います。各コンポーネントは通常の CMake コードとして 1 回評価されるため、早期パスはなく、``CMAKE_BUILD_EARLY_EXPANSION`` は設定されません。これは、この変数の 2 つの使い方に影響します。

* ``if(NOT CMAKE_BUILD_EARLY_EXPANSION)`` （通常の形）は常に真なので、その本体は v1 の通常のパスとまったく同じように 1 回実行されます。この形は変更不要で、v1 と v2 の両方で有効なままです。
* ``if(CMAKE_BUILD_EARLY_EXPANSION)`` は v1 の早期パスでのみ実行され、v2 では実行されません。これに頼っていたコードは、v2 に早期パスがないため、作り直す必要があります。

.. _cmakev2-kconfig-file-names:

``Kconfig`` と ``Kconfig.projbuild`` のファイル名の標準化
=========================================================

v1 では、``idf_component_register`` で ``Kconfig`` と ``Kconfig.projbuild`` に独自のファイル名を使えます。v1 では、ビルドに参加するコンポーネントが早期のコンポーネント評価で集められ、Kconfig ファイルの独自名を指定できるためです。v2 は早期評価を行わず、Kconfig ファイルは固定の ``Kconfig`` と ``Kconfig.projbuild`` というファイル名に基づいて集められます。これらはコンポーネントのルートディレクトリに置く必要があります。この慣習に従わない Kconfig ファイルの名前を変えるか、慣習に従う Kconfig ファイルから読み込むことで解決できます。

.. _cmakev2-config-visibility:

コンポーネント設定の可視性
==========================

v1 では、``sdkconfig`` はビルドに含まれるコンポーネントの Kconfig ファイルから生成されます。そのため、たとえば別のコンポーネントの依存関係として必要とされないためにコンポーネントがビルドに含まれない場合、コンポーネントの評価時にその設定は見えず、使えません。v2 では、``sdkconfig`` は使えるすべてのコンポーネントの Kconfig ファイルから生成されます。そのため、v1 と違い、設定オプションがあることは、それを提供するコンポーネントがビルドに参加していることを保証しません。

たとえば、あるコンポーネントは ``CONFIG_VFS_SUPPORT_IO`` が設定されているときだけ ``vfs`` をリンクするかもしれません。v1 では、``vfs`` がビルドに含まれるときだけこのオプションが見えるため、これは動きます。

.. code-block:: cmake

    if(CONFIG_VFS_SUPPORT_IO)
        target_link_libraries(${COMPONENT_LIB} PUBLIC idf::vfs)
    endif()

v2 では、``vfs`` がビルドになくてもこのオプションが見えるため、条件が真でも ``idf::vfs`` ターゲットが存在しないことがあります。設定オプションが、そのコンポーネントの存在をもう意味しないため、オプションが設定されているときに ``vfs`` が必要なコンポーネントは、``idf_component_include`` で明示的にビルドへ取り込む必要があります（:doc:`component-dependencies` を参照）。

.. code-block:: cmake

    if(CONFIG_VFS_SUPPORT_IO)
        idf_component_include(vfs)
        target_link_libraries(${COMPONENT_LIB} PUBLIC idf::vfs)
    endif()

.. important::

    この変更は、コンポーネントの ``CMakeLists.txt`` だけでなく、ソースファイルにも当てはまります。コンポーネントのコードは、別のコンポーネントの Kconfig 変数が設定されているというだけで、その機能が使えるとはみなせません。たとえば、``CONFIG_VFS_SUPPORT_IO`` が設定され、コンポーネントのコードが ``vfs`` コンポーネントの機能に依存する場合、ソースコードで ``CONFIG_VFS_SUPPORT_IO`` を確認するだけでは足りません。``vfs`` コンポーネントがビルドに含まれ、コンポーネントが ``CMakeLists.txt`` で ``vfs`` への依存を宣言していることを確かめる必要があります。

.. _cmakev2-project-include-order:

``project_include.cmake`` ファイルは特定の順序では読み込まれません
==================================================================

v1 では、コンポーネントの ``project_include.cmake`` ファイルは、ビルドプロパティ ``BUILD_COMPONENTS`` が指定する順序で読み込まれます。``BUILD_COMPONENTS`` のコンポーネントは、早期評価で決まった要件に基づいて並べられます。そのため、コンポーネント間に循環依存がなければ、コンポーネントの ``project_include.cmake`` は、その依存先の ``project_include.cmake`` ファイルのあとでのみ読み込まれます。対照的に、v2 はコンポーネントの早期評価を行わず、``BUILD_COMPONENTS`` も存在しません。したがって v2 では、``project_include.cmake`` ファイルは、ビルドに参加するものだけでなく、探索されたすべてのコンポーネントについて、コンポーネントが探索された順序で読み込まれます。その結果、``project_include.cmake`` ファイル間のグローバルスコープでのファイル横断の機能には、v2 ではもう頼れません。

.. note::

    別の ``project_include.cmake`` ファイルで定義された関数やマクロは、CMake 関数の中や、ほかの非グローバルスコープで呼び出すなら、引き続き呼べます。v2 で信頼できないのは、グローバルスコープでの相互作用だけです。

コンポーネントの厳密な優先順位
==============================

v2 は、同じ名前のコンポーネントについて、:ref:`cmake-components-same-name` で説明したコンポーネントの優先順位に厳密に従います。v1 では、``EXTRA_COMPONENT_DIRS`` 変数で指定したディレクトリで見つかったコンポーネントを、``idf_component.yml`` マニフェストファイルで指定した `ローカルディレクトリ依存関係`_ で上書きできましたが、v2 ではもうできません。

.. _cmakev2-optional-requires:

``idf_component_optional_requires`` の動作が変わりました
========================================================

v1 では、``idf_component_optional_requires`` 関数は、指定したコンポーネントがすでにビルドに含まれている場合、たとえば別のコンポーネントがすでに必要としている場合にだけ、そのコンポーネントへの依存を追加します。これを実現するため、v1 は早期評価の段階で生成され、ビルドに関わるすべてのコンポーネントを列挙するビルドプロパティ ``BUILD_COMPONENTS`` を調べます。

v2 には早期の収集段階がなく、``BUILD_COMPONENTS`` も存在しません。ビルドシステムは依存関係を評価しながらコンポーネントを探索するため、v2 は同じ「すでにビルドにある場合だけ」という確認を使えず、別の規則を選ぶ必要があります。

ビルドシステムは 2 つの動作をサポートし、ビルドプロパティ ``IDF_COMPONENT_OPTIONAL_REQUIRES_MODE`` で制御します。

* **IMMEDIATE（既定）**: コンポーネントが ``idf_component_optional_requires(type req_component)`` を呼ぶと、``req_component`` が認識されていれば（探索されていれば）、ビルドシステムはそれを取り込み、呼び出し元へリンクします。プロジェクトの残りが実際にそのコンポーネントを必要とするかは確認しません。これは複数バイナリのプロジェクト（複数の実行ファイルまたはバイナリ）では安全ですが、必要以上のコンポーネントを引き込み、ビルド時間を延ばすことがあります。

* **DEFERRED**: ビルドシステムは直ちに取り込んだりリンクしたりしません。要求を記録し、あとで ``idf_build_library`` で解決します。任意のコンポーネントは、そのライブラリの依存関係グラフに入った場合にだけリンクされます。これは v1 の意味に合い、リンクするコンポーネント数を最小に保ちます。複数のライブラリをビルドするときは **使ってはいけません** （下記を参照）。

複数バイナリのプロジェクトとは、実行ファイルまたはバイナリを複数作るプロジェクトです。たとえば、同じツリーから複数のアプリケーション実行ファイルをビルドする場合です（:doc:`multiple-binaries` を参照）。そのようなプロジェクトは、``idf_build_library`` または ``idf_build_executable`` を複数回呼びます。v2 では、コンポーネントターゲットはすべてのライブラリでグローバルに共有されます。``IDF_COMPONENT_OPTIONAL_REQUIRES_MODE`` が **DEFERRED** に設定されていると、ビルドシステムは各ライブラリを処理するときに任意の要件を解決します。2 つ目以降のライブラリを処理するとき、最初のライブラリがすでに使っているコンポーネントターゲットへ新しいリンクを追加することがあります。最初のライブラリのメタデータ（リンカフラグメントやリンクしたコンポーネントの一覧など）は、そのライブラリを処理した時点ですでに計算済みで、更新されません。その結果、最初のライブラリのリンカスクリプト生成とセクション配置が、誤っていたり古かったりすることがあります。このため、複数のライブラリをビルドするときは DEFERRED モードは許されず、その場合ビルドはエラーで失敗します。**IMMEDIATE** モードにはこの問題がありません。任意の要件は、ライブラリごとのメタデータが計算される前の、コンポーネント評価中に適用されるためです。副作用として、必要以上のコンポーネントを引き込み、ビルド時間を延ばすことがあります。

``idf_project_default`` （単一実行ファイルのプロジェクトの通常の入口）は、まだライブラリが作られていないとき、既定の実行ファイルをビルドする前に ``IDF_COMPONENT_OPTIONAL_REQUIRES_MODE`` を **DEFERRED** に設定します。したがって、プロジェクトが ``idf_project_default()`` を使い、実行ファイルを 1 つだけビルドするなら、DEFERRED の動作が自動で得られ、何もする必要はありません。

``idf_project_default`` を使わず、``idf_project_init`` を呼んだあと低レベル API（``idf_build_executable`` 、``idf_build_library`` ）を自分で呼ぶ場合、既定のモードは **IMMEDIATE** です。ライブラリまたは実行ファイルを 1 つだけビルドし、``idf_project_default`` と同じ効率的で v1 に近い動作が欲しい場合は、プロジェクト初期化のあとで自分でモードを DEFERRED に設定します。

.. code-block:: cmake

    idf_project_init()
    idf_build_set_property(IDF_COMPONENT_OPTIONAL_REQUIRES_MODE DEFERRED)
    idf_build_executable(my_app COMPONENTS main ...)
    # ... rest of your project ...

複数のライブラリをビルドする場合は、``IDF_COMPONENT_OPTIONAL_REQUIRES_MODE`` を ``DEFERRED`` に設定 **しないでください**。ビルドはエラーになります。その場合は、既定の IMMEDIATE のままにしてください。

.. _cmakev2-exclude-components:

``EXCLUDE_COMPONENTS`` の動作が変わりました
===========================================

v1 では、``EXCLUDE_COMPONENTS`` は、ビルドするコンポーネントの最初の集合である ``COMPONENTS`` リストから、列挙した名前を取り除くだけです。列挙したコンポーネントは、ビルドシステムに知られたままです。依存関係の解決は、別のコンポーネントがそれを必要とすると、警告なしでそのようなコンポーネントを戻します。その結果、v1 が除外するのは、ビルド内のほかのどのコンポーネントも必要としないコンポーネントだけです。

v2 では、``EXCLUDE_COMPONENTS`` に名前があるコンポーネントは探索されません。インターフェースターゲットはなく、その Kconfig ファイルは集められず、``project_include.cmake`` も読み込まれません。ビルドシステムは、それが存在しないものとして扱います。それを必要とするコンポーネントは、``Failed to resolve component`` というエラーで失敗します。``idf_component_optional_requires`` と、``OPTIONAL`` 付きの ``idf_component_include`` は、それを黙って飛ばします。

ほかのどのコンポーネントも必要としないコンポーネントを除外するプロジェクトは、v1 と v2 で同じように動きます。v1 が除外したコンポーネントを戻すことに頼っていたプロジェクトは、``EXCLUDE_COMPONENTS`` からその名前を外すか、依存関係を任意にする必要があります。

.. _ローカルディレクトリ依存関係: https://docs.espressif.com/projects/idf-component-manager/en/latest/reference/manifest_file.html#local-directory-dependencies
