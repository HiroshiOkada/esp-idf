ビルドシステム
================

:link_to_translation:`en:[English]`

MINIMAL_BUILD プロパティを有効にしてビルドされる例
----------------------------------------------------

ESP-IDF の例のほとんどは、プロジェクトの ``CMakeLists.txt`` で ``idf_build_set_property(MINIMAL_BUILD ON)`` を使い、``MINIMAL_BUILD`` プロパティを有効にしてビルドされるようになりました。``main`` コンポーネントと、それに直接または間接に依存するコンポーネントだけをビルドに含めることで、ビルド時間を短縮します。

副次的な影響として、``Components config`` メニューに記載されているとおり、menuconfig にはこれらのコンポーネントだけが表示されます。``MINIMAL_BUILD`` を有効にした状態で、ほかのコンポーネントを表示してコンパイルするには、それらを ``main`` コンポーネントの依存関係、またはその直接または間接の依存関係として追加してください。詳細は :ref:`ビルドにコンポーネントを含める <including-components-in-the-build>` を参照してください。
