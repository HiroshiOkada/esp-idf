.. _cmakev2-glossary:

用語集
******

:link_to_translation:`en:[English]`

このページは、ビルドシステム v2 の文書全体で使う用語を定義します。用語はビルドシステム v2 に固有です。ESP-IDF でより一般的な意味もある用語については、この文書ではここでの定義が当てはまります。

.. _cmakev2-term-application:

アプリケーション（app）
   ビルドシステムがコンポーネントの集合から作る実行ファイルと、:ref:`ターゲット <cmakev2-term-target>` へ書き込むバイナリイメージです。プロジェクトは通常、2 つのアプリケーションをビルドします。プロジェクトアプリケーション（ファームウェア）とブートローダーです。``app`` は同義語です。

.. _cmakev2-term-backward-compatible-component:

後方互換コンポーネント
   ``idf_component_register`` で宣言したコンポーネントです。v1 も対応する機能の範囲に収まっている限り、ビルドシステム v1 と v2 の両方でビルドできます。:ref:`ネイティブコンポーネント <cmakev2-term-native-component>` と対比してください。

.. _cmakev2-term-build-event-callback:

ビルドイベントコールバック
   コンポーネントが ``idf_component_register_build_event_callback`` で登録し、ビルドの決まった時点で実行する関数です。現在対応しているイベントは ``POST_ELF`` だけで、実行ファイルがリンクされたあと、バイナリイメージが生成される前に発生します。:doc:`build-event-callbacks` を参照してください。

.. _cmakev2-term-build-property:

ビルドプロパティ
   プロジェクト全体に共通の設定で、``idf_build_properties`` ターゲットに保存され、``idf_build_get_property`` と ``idf_build_set_property`` でアクセスします。:ref:`コンポーネントプロパティ <cmakev2-term-component-property>` および :ref:`ライブラリプロパティ <cmakev2-term-library-property>` と対比してください。

.. _cmakev2-term-common-components:

共通コンポーネント
   ``freertos`` や ``log`` のような中核のコンポーネントです。ビルドシステムは、``idf_component_register`` で宣言したすべてのコンポーネントの依存関係として、明示的な ``REQUIRES`` なしでこれらを追加します。:ref:`ネイティブコンポーネント <cmakev2-term-native-component>` は何も自動では受け取らないため、これらも含め、使うコンポーネントをすべて取り込む必要があります。

.. _cmakev2-term-component:

コンポーネント
   再利用でき、個別にコンパイルされるコードの単位で、``CMakeLists.txt`` ファイルを含むディレクトリです。ビルドシステムは各コンポーネントをライブラリへコンパイルし、アプリケーションが必要とするものをリンクします。コンポーネントの名前は、そのディレクトリの名前です。

.. _cmakev2-term-component-library-target:

コンポーネントライブラリターゲット
   コンポーネントが、通常は ``add_library`` で作るライブラリターゲットです。その名前は、ビルドシステムが ``COMPONENT_TARGET`` 変数でコンポーネントへ渡します（``COMPONENT_LIB`` としても使えます）。コンポーネントのコンパイル済みコードを持ちます。:ref:`インターフェースターゲット <cmakev2-term-interface-target>` とは別です。

.. _cmakev2-term-component-property:

コンポーネントプロパティ
   1 つのコンポーネントに付く設定で、その :ref:`インターフェースターゲット <cmakev2-term-interface-target>` に保存され、``idf_component_get_property`` と ``idf_component_set_property`` でアクセスします。例は ``WHOLE_ARCHIVE`` 、``LDFRAGMENTS`` 、``LINKER_SCRIPTS`` です。

.. _cmakev2-term-component-source:

コンポーネントの出所
   ビルドシステムがコンポーネントを探す場所で、それぞれに優先順位があります。高い順に、``project_components`` （プロジェクトの ``main`` と ``components`` ディレクトリ）、``project_extra_components`` （``EXTRA_COMPONENT_DIRS`` のディレクトリ）、``project_managed_components`` （コンポーネントマネージャーが取得）、``idf_managed_components`` （ESP-IDF 自身のルート管理コンポーネント。コンポーネントマネージャーが解決）、``idf_components`` （ESP-IDF に同梱）です。優先順位の高い出所のコンポーネントは、優先順位の低い同じ名前のコンポーネントを隠します。:doc:`design` を参照してください。

.. _cmakev2-term-configuration:

設定（sdkconfig）
   プロジェクトの Kconfig ベースの設定です。``sdkconfig`` ファイルに保存され、ソースコードと ``CMakeLists.txt`` ファイルへ ``CONFIG_*`` オプションとして公開されます。v2 では、設定はビルドに入るものだけでなく、:ref:`探索された <cmakev2-term-discovery>` すべてのコンポーネントの Kconfig から生成されます。:doc:`/api-guides/kconfig/index` を参照してください。

.. _cmakev2-term-discovery:

探索
   コンポーネントをビルドシステムへ登録することです。そのディレクトリ、Kconfig ファイル、``project_include.cmake`` を記録し、:ref:`インターフェースターゲット <cmakev2-term-interface-target>` を作ります。探索されたコンポーネントは既知で設定可能ですが、コンパイルはされません。:ref:`取り込み <cmakev2-term-inclusion>` と対比してください。

.. _cmakev2-term-inclusion:

取り込み
   探索済みのコンポーネントを評価してビルドへ入れることです。ビルドシステムはそのコンポーネントに ``add_subdirectory`` を呼び、``CMakeLists.txt`` を実行して :ref:`コンポーネントライブラリターゲット <cmakev2-term-component-library-target>` を作ります。取り込まれたコンポーネントだけが、コンパイルされてリンクされます。取り込みは ``idf_component_include`` が行います。:ref:`探索 <cmakev2-term-discovery>` と対比してください。

.. _cmakev2-term-interface-alias:

インターフェースの別名
   コンポーネントの :ref:`インターフェースターゲット <cmakev2-term-interface-target>` の ``idf::<name>`` 別名です。ほかのコンポーネントがコンポーネントを参照する、標準的で読みやすい方法です。たとえば ``idf::spi_flash`` です。

.. _cmakev2-term-interface-target:

インターフェースターゲット
   :ref:`探索 <cmakev2-term-discovery>` 時にコンポーネント用に作られる ``idf_<name>`` ターゲットです。コンポーネントのプロパティを持ち、ほかのコンポーネントがリンクする対象です。通常は :ref:`インターフェースの別名 <cmakev2-term-interface-alias>` ``idf::<name>`` を通します。:ref:`コンポーネントライブラリターゲット <cmakev2-term-component-library-target>` とは別です。

.. _cmakev2-term-library:

ライブラリ
   ``idf_build_library`` が作るインターフェースライブラリで、コンポーネントの集合とその推移的な依存関係をまとめます。実行ファイルへリンクすると、それらのコンポーネントのコード、インクルードパス、リンクオプションが入ります。コンポーネント自身の :ref:`ライブラリターゲット <cmakev2-term-component-library-target>` や、最終的なバイナリイメージと混同しないでください。

.. _cmakev2-term-library-property:

ライブラリプロパティ
   ``idf_build_library`` が作る 1 つの :ref:`ライブラリ <cmakev2-term-library>` について記録される設定です。たとえば、リンクしたコンポーネントの一覧です。:ref:`ビルドプロパティ <cmakev2-term-build-property>` および :ref:`コンポーネントプロパティ <cmakev2-term-component-property>` と対比してください。

.. _cmakev2-term-linker-fragment:

リンカフラグメント
   コンポーネントの ``LDFRAGMENTS`` プロパティを通して出されるファイルで、リンカスクリプト生成器がコンポーネントのコードとデータをメモリ領域へ置くために使います。``LINKER_SCRIPTS`` で追加するリンカスクリプトとは別です。:doc:`/api-guides/linker-script-generation` を参照してください。

.. _cmakev2-term-main-component:

main コンポーネント
   ``idf_project_default`` が既定のアプリケーションをビルドする元になる、``main`` という名前のコンポーネントです。``main`` からビルドすることは ``idf_project_default`` の慣習であり、ビルドシステムの要件ではありません。低レベル API を使うプロジェクトは、任意のコンポーネントからアプリケーションをビルドできます。

.. _cmakev2-term-native-component:

ネイティブコンポーネント
   ``idf_component_register`` の代わりに ``add_library`` で直接作る、素の CMake スタティックライブラリとして書いたコンポーネントです。ネイティブの CMake をすべて使えますが、そのままでは v2 でしかビルドできません。:ref:`後方互換コンポーネント <cmakev2-term-backward-compatible-component>` と対比してください。

.. _cmakev2-term-optional-dependency:

任意の依存関係
   ``idf_component_optional_requires`` で宣言する依存関係で、相手のコンポーネントがビルドに含まれているときだけリンクします。v2 は ``IMMEDIATE`` または ``DEFERRED`` のいずれかのモードで解決します。:ref:`cmakev2-optional-requires` を参照してください。

.. _cmakev2-term-project:

プロジェクト
   最上位の ``CMakeLists.txt`` 、通常は :ref:`main コンポーネント <cmakev2-term-main-component>` 、および任意で追加コンポーネントを置く ``components`` ディレクトリを含むディレクトリです。1 つ以上の :ref:`アプリケーション <cmakev2-term-application>` へビルドされます。:doc:`creating-project` を参照してください。

.. _cmakev2-term-single-pass-evaluation:

単一パス評価
   各コンポーネントが通常の CMake コードとしてちょうど 1 回 :ref:`評価される <cmakev2-term-inclusion>` 、v2 の設計上の性質です。v1 は代わりに、CMake スクリプトモードでの早期パスを含めて、コンポーネントを 2 回評価していました。:doc:`design` を参照してください。

.. _cmakev2-term-target:

ターゲット
   プロジェクトをビルドする対象のチップです。たとえば ``esp32`` で、``idf.py set-target`` で選び、``IDF_TARGET`` ビルドプロパティと ``CONFIG_IDF_TARGET`` オプションとして使えます。「ターゲット」という言葉は、:ref:`インターフェースターゲット <cmakev2-term-interface-target>` のように CMake のビルドターゲットも指します。この文書では、限定しない限り「ターゲット」はチップを指します。
