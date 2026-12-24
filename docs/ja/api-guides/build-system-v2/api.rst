API リファレンス
****************

:link_to_translation:`en:[English]`

このページは、``tools/cmakev2`` の CMake ソースから抽出した、ビルドシステム v2 の公開 API のリファレンスです。実際の使い方は、:doc:`ビルドシステム v2 <index>` のガイドを参照してください。

この日本語ビルドでは、CMake ソースから API 一覧を自動生成しません。関数、マクロ、変数、プロパティの説明は、英語版の `API リファレンス <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/build-system-v2/api.html>`_ を参照してください。

.. contents::
   :local:
   :depth: 1

.. _cmakev2_functions:

関数
====

一覧は英語版の API リファレンスにあります。

.. _cmakev2_macros:

マクロ
======

一覧は英語版の API リファレンスにあります。

.. _cmakev2_variables:

変数
====

一覧は英語版の API リファレンスにあります。

.. _cmakev2_build_properties:

ビルドプロパティ
================

ビルドプロパティはプロジェクト全体に共通で、``idf_build_get_property`` と ``idf_build_set_property`` で読み書きします。一覧は英語版の API リファレンスにあります。

.. _cmakev2_component_properties:

コンポーネントプロパティ
========================

コンポーネントプロパティは 1 つのコンポーネントに付き、``idf_component_get_property`` と ``idf_component_set_property`` で読み書きします。一覧は英語版の API リファレンスにあります。
