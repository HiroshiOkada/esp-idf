Bluetooth\ :sup:`®` SIG 認証
=============================

:link_to_translation:`en:[English]`

コントローラー
^^^^^^^^^^^^^^

下の表は、各チップにおける Espressif の Bluetooth LE コントローラーの最新の認証を示します。Espressif モジュールの認証は、`SIG Qualification Workspace <https://qualification.bluetooth.com/MyProjects/ListingsSearch>`__ を確認してください。

.. list-table::
    :widths: 70 20 10
    :header-rows: 1

    * - .. centered:: チップ名
      - .. centered:: Design Number /
        .. centered:: Qualified Design ID [1]_
      - .. centered:: 仕様
        .. centered:: バージョン [2]_
    * - ESP32

        （Bluetooth LE モード）
      - .. centered:: |141661|
      - .. centered:: 5.0
    * - ESP32

        （デュアルモード: Bluetooth Classic と Bluetooth LE）
      - .. centered:: |147845|
      - .. centered:: 4.2
    * - ESP32-C2 (ESP8684)
      - .. centered:: |194009|
      - .. centered:: 5.3
    * - ESP32-C3
      - .. centered:: |239440|
      - .. centered:: 5.4
    * - ESP32-C5
      - .. centered:: |Q331318|
      - .. centered:: 6.0
    * - ESP32-C6
      - .. centered:: |Q335877|
      - .. centered:: 6.0
    * - ESP32-C61
      - .. centered:: |Q331318|
      - .. centered:: 6.0
    * - ESP32-S3
      - .. centered:: |239440|
      - .. centered:: 5.4
    * - ESP32-H2
      - .. centered:: |Q331318|
      - .. centered:: 6.0

ホスト
^^^^^^

下の表は、Espressif の Bluetooth LE ホストの最新の認証を示します。

.. list-table::
    :width: 100%
    :widths: auto
    :header-rows: 1

    * - .. centered:: ホスト
      - .. centered:: Design Number / Qualified Design ID [1]_
      - .. centered:: 仕様バージョン [2]_
    * - ESP-Bluedroid
      - .. centered:: |198312|
      - .. centered:: 5.3
    * - ESP-NimBLE
      - .. centered:: |Q371597|
      - .. centered:: 6.1

.. |141661| replace:: `141661 <https://qualification.bluetooth.com/ListingDetails/98048>`__
.. |147845| replace:: `147845 <https://qualification.bluetooth.com/ListingDetails/105426>`__
.. |239440| replace:: `239440 <https://qualification.bluetooth.com/ListingDetails/212759>`__
.. |194009| replace:: `194009 <https://qualification.bluetooth.com/ListingDetails/160725>`__
.. |199258| replace:: `199258 <https://qualification.bluetooth.com/ListingDetails/166887>`__
.. |198312| replace:: `198312 <https://qualification.bluetooth.com/ListingDetails/165785>`__
.. |Q371597| replace:: `Q371597 <https://qualification.bluetooth.com/ListingDetails/310315>`__
.. |Q331318| replace:: `Q331318 <https://qualification.bluetooth.com/ListingDetails/257081>`__
.. |Q335877| replace:: `Q335877 <https://qualification.bluetooth.com/ListingDetails/262779>`__

.. [1]
    2024 年 7 月 1 日以降、新しく認証された設計の識別番号は、Qualified Design ID （QDID）から `Design Number （DN） <https://qualification.support.bluetooth.com/hc/en-us/articles/26704417298573-What-do-I-need-to-know-about-the-new-Qualification-Program-Reference-Document-QPRD-v3#:~:text=The%20identifying%20number%20for%20a%20Design%20has%20changed%20from%20Qualified%20Design%20ID%20(QDID)%20to%20Design%20Number%20(DN)>`_ に変わりました。Qualified Product Details （Design Details、TCRL Version、ICS Details （合格したケース）など）を確認するには、`Bluetooth SIG のウェブサイト <https://www.bluetooth.com/>`__ にログインしてください。

.. [2]
    Bluetooth Core Specification の一部の機能はオプションです。そのため、特定の仕様バージョンの認証に合格しても、そのバージョンで規定されたすべての機能に対応しているとは限りません。各チップが対応する Bluetooth LE の機能は、:doc:`主要機能の対応状況 <ble-feature-support-status>` を参照してください。
