ビルドシステム
================

:link_to_translation:`en:[English]`

GNU Make ビルドシステムからの移行
-----------------------------------

ESP-IDF v5.0 は、GNU make ベースのプロジェクトをサポートしなくなりました。移行するには、:ref:`ビルドシステム <migrating_from_make>` ガイドに従ってください。

フラグメントファイルの文法の更新
----------------------------------

ESP-IDF v3.x でサポートされていた以前の文法は、ESP-IDF v5.0 で廃止されました。正しく移行するための注意点をいくつか示します。

1. インデントが強制されるようになりました。正しくインデントされていないフラグメントファイルは、実行時に解析例外を発生させます。以前のバージョンではこれは強制されていませんでしたが、以前のドキュメントと例では、正しくインデントされた文法が示されていました。
2. 条件判定では、古い条件エントリを ``if...elif...else`` 構造へ移行してください。詳細な文法は、:ref:`ldgen-conditional-placements` を参照してください。
3. mapping フラグメントにも、ほかのフラグメントの種類と同様に、名前が必要になりました。

コンポーネント要件を明示的に指定する
--------------------------------------

以前のバージョンの ESP-IDF では、:ref:`共通コンポーネント要件 <component-common-requirements>` に加えて、一部のコンポーネントが常に公開要件 （依存関係） として、ビルド内のすべてのコンポーネントに追加されていました。

* ``driver``
* ``efuse``
* ``esp_timer``
* ``lwip``
* ``vfs``
* ``esp_wifi``
* ``esp_event``
* ``esp_netif``
* ``esp_eth``
* ``esp_phy``

そのため、``idf_component_register`` でそれらを要件として指定しなくても、これらのコンポーネントのヘッダーファイルをインクルードできました。この動作は、さまざまな共通コンポーネントの推移的な依存関係によって引き起こされていました。

ESP-IDF v5.0 では、この動作は修正され、これらのコンポーネントは既定では公開要件として追加されなくなりました。

共通要件に含まれないコンポーネントのいずれかに依存するコンポーネントは、すべてこの依存関係を明示的に宣言する必要があります。宣言するには、そのコンポーネントの ``CMakeLists.txt`` 内にある ``idf_component_register`` の呼び出しに、``REQUIRES <component_name>`` または ``PRIV_REQUIRES <component_name>`` を追加してください。要件の指定について詳しくは、:ref:`コンポーネントの要件 <component-requirements>` を参照してください。

``COMPONENT_DIRS`` と ``EXTRA_COMPONENT_DIRS`` 変数の設定
-----------------------------------------------------------

.. highlight:: cmake

ESP-IDF v5.0 には、パスに空白文字を含むプロジェクトのビルドをサポートするための改善がいくつか含まれています。これを可能にするため、プロジェクトの CMakeLists.txt ファイルで ``COMPONENT_DIRS`` と ``EXTRA_COMPONENT_DIRS`` 変数を設定する方法に、いくつかの変更があります。

存在しないディレクトリを ``COMPONENT_DIRS`` または ``EXTRA_COMPONENT_DIRS`` に追加することは、サポートされなくなり、エラーになります。

``COMPONENT_DIRS`` または ``EXTRA_COMPONENT_DIRS`` 変数を文字列の連結で定義する方法は、非推奨になりました。これらの変数は、代わりに CMake のリストとして定義してください。たとえば、次のように書いてください::

    set(EXTRA_COMPONENT_DIRS path1 path2)
    list(APPEND EXTRA_COMPONENT_DIRS path3)

次のようには書かないでください::

    set(EXTRA_COMPONENT_DIRS "path1 path2")
    set(EXTRA_COMPONENT_DIRS "${EXTRA_COMPONENT_DIRS} path3")

これらの変数を CMake のリストとして定義する方法は、以前の ESP-IDF のバージョンと互換性があります。

``project_elf`` を指定した ``target_link_libraries`` の使い方の更新
---------------------------------------------------------------------

ESP-IDF v5.0 は、コンポーネントの CMake 変数の伝播に関する問題を修正しました。この問題により、1 つのコンポーネントに適用されるはずだったコンパイラフラグと定義が、プロジェクト内のすべてのコンポーネントに適用されていました。

この修正の副作用として、ESP-IDF v5.0 以降のユーザープロジェクトでは、``target_link_libraries`` に ``project_elf`` を明示的に指定して使う必要があり、カスタムの CMake プロジェクトでは ``PRIVATE``、``PUBLIC``、または ``INTERFACE`` 引数を指定する必要があります。これは破壊的変更であり、以前の ESP-IDF のバージョンとの後方互換性はありません。

たとえば、次のように書いてください::

    target_link_libraries(${project_elf} PRIVATE "-Wl,--wrap=esp_panic_handler")

次のようには書かないでください::

    target_link_libraries(${project_elf} "-Wl,--wrap=esp_panic_handler")

CMake のバージョンの更新
--------------------------

ESP-IDF v5.0 では、CMake の最小バージョンが 3.16 に引き上げられ、3.16 より低いバージョンはサポートされなくなりました。お使いのオペレーティングシステムのバージョンに適切な CMake がない場合は、``tools/idf_tools.py install cmake`` を実行して、適切なバージョンをインストールしてください。

この変更は、システムが提供する CMake と、カスタムの CMake を使う ESP-IDF のユーザーに影響します。

ターゲット固有の設定ファイルを適用する順序の変更
--------------------------------------------------

.. highlight:: none

ESP-IDF v5.0 は、ターゲット固有の設定ファイルと、SDKCONFIG_DEFAULTS に列挙されたほかのファイルを適用する順序を変更します。ターゲット固有のファイルは、それを持ち込んだファイルの直後、``SDKCONFIG_DEFAULTS`` 内のそれ以降のすべてのファイルより前に適用されるようになります。

たとえば::

    ``SDKCONFIG_DEFAULTS="sdkconfig.defaults;sdkconfig_devkit1"`` のとき、同じフォルダにファイル ``sdkconfig.defaults.esp32`` がある場合、ファイルは次の順序で適用されます。(1) sdkconfig.defaults (2) sdkconfig.defaults.esp32 (3) sdkconfig_devkit1。

前の項目のターゲット固有ファイル （たとえば上記の ``sdkconfig.defaults.esp32``） と、後の項目 （たとえば上記の ``sdkconfig_devkit1``） で、同じキーに異なる値がある場合、後者が前者のターゲット固有ファイルを上書きすることに注意してください。

ターゲット固有の設定値を持たせたい場合は、後の項目のターゲット固有ファイル （たとえば ``sdkconfig_devkit1.esp32``） に記述してください。
