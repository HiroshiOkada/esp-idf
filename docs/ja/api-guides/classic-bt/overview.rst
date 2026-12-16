:orphan:

概要
====

:link_to_translation:`en:[English]`

このドキュメントでは、ESP-IDF の Bluetooth Classic スタックのアーキテクチャを概説し、関連するドキュメントとサンプルへのリンクを示します。

.. only:: esp32

    {IDF_TARGET_NAME} はデュアルモード Bluetooth 4.2 に対応しています。

ESP-IDF の Bluetooth Classic スタックは階層構造で、{IDF_TARGET_NAME} シリーズのチップ上で Bluetooth の機能を実現します。構成を次の図に示します。

.. figure:: ../../../_static/classic-bluetooth-architecture.png
    :align: center
    :scale: 90%
    :alt: {IDF_TARGET_NAME} の Bluetooth Classic スタック構成

    {IDF_TARGET_NAME} の Bluetooth Classic スタック構成

以降の節では各層を簡単に説明し、関連するドキュメントとサンプルへのリンクを示します。

ESP Bluetooth コントローラ
--------------------------

最下層は ESP Bluetooth コントローラです。PHY、Baseband、Link Controller、Link Manager、Device Manager、HCI などのモジュールで構成されます。ハードウェアインターフェースとリンクを管理します。機能はライブラリとして提供され、API から利用できます。この層は、ハードウェアおよび下位の Bluetooth プロトコルと直接やり取りします。

.. only:: SOC_ORCA_BREDR_CONTROLLER

    {IDF_TARGET_NAME} では、Orca BR/EDR Controller の任意の機能を、ビルド時に Kconfig で選択します。:doc:`esp-bredr-controller-kconfig` を参照してください。

- :doc:`API リファレンス <../../api-reference/bluetooth/controller_vhci>`
- :example:`サンプル <bluetooth/hci/controller_hci_uart>`

ホスト
------

IDF には、Bluetooth Classic に対応するホストが 1 つあり、それが ESP-Bluedroid です。

ESP-Bluedroid
^^^^^^^^^^^^^

ESP-Bluedroid は、Android 標準の Bluetooth スタックである Bluedroid を改変したものです。Bluetooth Upper Layer （BTU） と Bluetooth Transport Controller 層 （BTC） の 2 層で構成されます。BTU 層は、L2CAP などの下位の Bluetooth プロトコルと、その他のプロファイルを処理します。BTU 層は、「bta」で始まるインターフェースを提供します。BTC 層は、主にアプリケーション層へ「esp」で始まるインターフェースを提供し、その他の処理を担います。API はすべて ESP_API 層にあります。開発するときは、「esp」で始まる Bluetooth Classic の API を使ってください。

- API リファレンス

  - :doc:`../../api-reference/bluetooth/bt_common`
  - :doc:`../../api-reference/bluetooth/classic_bt`
- :example:`サンプル <bluetooth/bluedroid/classic_bt>`

アプリケーション
----------------

最上位の層はアプリケーションです。提供されている API とプロファイルを使い、ESP-Bluedroid スタックの上に独自のアプリケーションを構築して、用途に合わせた Bluetooth Classic アプリケーションを作成できます。
