ビルドシステム v2
*****************

:link_to_translation:`en:[English]`

.. attention::

    ビルドシステム v2 は現在、**テストと評価** を目的とした **テクニカルプレビュー** です。機能、動作、性能は **予告なく変わることがあり**、この段階では **本番利用は推奨しません**。

はじめに
========

ESP-IDF の CMake ベースのビルドシステム v2（この文書では単に v2 と呼びます）は、ESP-IDF ビルドシステムの次世代です。:doc:`CMake ベースのビルドシステム v1 </api-guides/build-system>` （v1 と呼びます）の後継です。v1 は、以前の GNU Make ベースのビルドシステムに代わって CMake が使われるようになった ESP-IDF v4.0 以降、既定のビルドシステムでした。v1 と同様に、v2 もコンポーネントと呼ばれる再利用可能な単位から ESP-IDF プロジェクトをビルドしてリンクします。そのうえで、当初の CMake ベース設計にあった構造上の制約をいくつか解消します。

v2 が導入する主な変更は次のとおりです。

- **設定に基づくコンポーネント依存関係。** コンポーネントの依存関係を Kconfig の設定オプションで表せるため、プロジェクトに組み込むコンポーネントの集合を設定に合わせられます。:doc:`component-dependencies` を参照してください。
- **コンポーネントの単一パス評価。** v2 は、v1 が CMake のスクリプトモードで行っていた早期のコンポーネント評価をなくします。各コンポーネントは通常の CMake コードとして 1 回だけ評価されるため、ビルドの動きを追いやすくなります。このモデルは :doc:`design` で説明します。
- **ネイティブ CMake コンポーネント。** コンポーネントを ``idf_component_register`` のラッパーなしの、素の CMake スタティックライブラリとして書けます。これにより、ネイティブの CMake 機能をすべて使えます。:ref:`cmakev2-component-native` を参照してください。

v2 は、v1 との後方互換性をできるだけ保つように設計されています。v1 向けに書かれたプロジェクトとコンポーネントの多くは、変更なしで v2 でもビルドできます。設計の違いによって v1 のコンポーネントに変更が必要な場合は、:doc:`breaking-changes` にまとめています。既存のプロジェクトを v2 へ移す手順は :doc:`updating-project` を参照してください。

以下のガイドに対応する実行可能なアプリケーションは、:example:`ビルドシステム v2 の例 <build_system/cmakev2>` にあります。このガイド全体で使う用語は :doc:`glossary` にまとめています。

ガイド
======

.. toctree::
   :maxdepth: 1

   creating-project
   updating-project
   creating-component
   updating-component
   managing-compatibility
   component-dependencies
   third-party-libraries
   idf-as-library
   multiple-binaries
   multiple-configurations
   subprojects
   build-event-callbacks

リファレンス
============

.. toctree::
   :maxdepth: 1

   design
   breaking-changes
   api
   glossary
   ビルドシステム v1 </api-guides/build-system>
