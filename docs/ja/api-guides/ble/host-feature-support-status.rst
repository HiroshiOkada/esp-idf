:orphan:

ESP ホストの主要機能の対応状況
==============================

:link_to_translation:`en:[English]`

下の表は、ESP-Bluedroid ホストと ESP-NimBLE ホストにおける主要機能の対応状況です。{IDF_TARGET_NAME} 上で Bluetooth LE のコントローラーとホストを同時に動かす場合、ホストの機能はコントローラーの対応状況によって制限されることがあります。:doc:`{IDF_TARGET_NAME} の主要機能の対応状況 <ble-feature-support-status>` を確認してください。

|supported_def| **この機能は、開発と内部テストが完了しています。** [1]_

|experimental_def| **この機能は開発済みで、現在は内部テストを実施しています。** 評価やフィードバックのために試せますが、不具合が起きる可能性には注意してください。

|developing_def| **この機能は現在開発中で、YYYY/MM の終わりまでに対応する見込みです。** 進捗と提供時期については、今後の更新で案内されます。急ぎの必要がある場合は、試用できるか、`カスタマーサポート <https://www.espressif.com/en/contact-us/sales-questions>`__ にお問い合わせください。

|unsupported_def| **この機能は、このホストでは対応していません。** 関連する要件がある場合は、この機能に対応している他の Espressif の Bluetooth ホストを優先して選んでください。どのチップシリーズも要件を満たさない場合は、`カスタマーサポート <https://www.espressif.com/en/contact-us/sales-questions>`__ にお問い合わせください。研究開発チームが社内で実現可能性を評価します。

|NA_def| このラベルの機能は、次の種類です。

- **コントローラーのみの機能:** HCI より下にのみ存在する機能で、Advertising Channel Index のように、ホストの API では設定も有効化もできません。ホスト側の対応は不要です。

.. list-table::
    :width: 100%
    :widths: auto
    :header-rows: 1

    * - .. centered:: Core Spec
      - .. centered:: Major Features
      - .. centered:: ESP-Bluedroid Host
      - .. centered:: ESP-NimBLE Host
    * - .. centered:: |4.2|
      - LE Data Packet Length Extension
      - |supported|
      - |supported|
    * -
      - LE Secure Connections
      - |supported|
      - |supported|
    * -
      - Link Layer Privacy
      - |supported|
      - |supported|
    * -
      - Link Layer Extended Filter Policies
      - |supported|
      - |supported|
    * - .. centered:: |5.0|
      - 2 Msym/s PHY for LE
      - |supported|
      - |supported|
    * -
      - LE Long Range (Coded PHY S=2/S=8)
      - |supported|
      - |supported|
    * -
      - High Duty Cycle Non-Connectable Advertising
      - |supported|
      - |supported|
    * -
      - LE Advertising Extensions
      - |supported|
      - |supported|
    * -
      - LE Channel Selection Algorithm #2
      - |supported|
      - |supported|
    * - .. centered:: |5.1|
      - Angle of Arrival (AoA)/Angle of Departure (AoD)
      - |supported|
      - |supported|
    * -
      - GATT Caching
      - |experimental|
      - |experimental|
    * -
      - Randomized Advertising Channel Indexing
      - |NA|
      - |NA|
    * -
      - Periodic Advertising Sync Transfer
      - |supported|
      - |supported|
    * - .. centered:: |5.2|
      - LE Isochronous Channels (BIS/CIS)
      - |experimental|
      - |experimental|
    * -
      - Enhanced Attribute Protocol
      - |unsupported|
      - |experimental|
    * -
      - LE Power Control
      - |experimental|
      - |experimental|
    * - .. centered:: |5.3|
      - AdvDataInfo in Periodic Advertising
      - |supported|
      - |supported|
    * -
      - LE Enhanced Connection Update (Connection Subrating)
      - |experimental|
      - |experimental|
    * -
      - LE Channel Classification
      - |supported|
      - |supported|
    * - .. centered:: |5.4|
      - Advertising Coding Selection
      - |experimental|
      - |supported|
    * -
      - Encrypted Advertising Data
      - |experimental|
      - |experimental|
    * -
      - LE GATT Security Levels Characteristic
      - |experimental|
      - |experimental|
    * -
      - Periodic Advertising with Responses
      - |experimental|
      - |experimental|
    * - .. centered:: |6.0|
      - Channel Sounding
      - |experimental|
      - |experimental|
    * -
      - LL Extended Feature Set
      - |experimental|
      - |developing202612|
    * -
      - Decision-Based Advertising Filtering
      - |unsupported|
      - |unsupported|
    * -
      - Enhancements for ISOAL
      - |experimental|
      - |experimental|
    * -
      - Monitoring Advertisers
      - |experimental|
      - |experimental|
    * -
      - Frame Space Update
      - |unsupported|
      - |unsupported|
    * - .. centered:: |6.1|
      - Randomized Resolvable Private Address (RPA) Updates
      - |unsupported|
      - |unsupported|
    * - .. centered:: |6.2|
      - HCI USB LE Isochronous Support
      - |unsupported|
      - |unsupported|
    * -
      - LE Test Mode Enhancements
      - |unsupported|
      - |unsupported|
    * -
      - Shorter Connection Intervals
      - |unsupported|
      - |unsupported|
    * -
      - Channel Sounding Amplitude-based Attack Resilience
      - |unsupported|
      - |unsupported|
    * - .. centered:: |6.3|
      - Channel Sounding Inline Phase Correction Term Transfer
      - |unsupported|
      - |unsupported|
    * -
      - Channel Sounding PHY-specific RTT Accuracy
      - |unsupported|
      - |unsupported|
    * -
      - Running Out of Bits
      - |unsupported|
      - |unsupported|

.. [1]
   対応している機能の Bluetooth SIG 認証情報を知りたい場合は、`Bluetooth SIG の製品データベース <https://qualification.bluetooth.com/Listings/Search>`__ を参照してください。

このドキュメントは、お客様に対する拘束力のある約束ではありません。

上に示した機能の対応状況は、一般的な情報提供のみを目的としており、予告なく変更されることがあります。

最新の情報を確認し、ご自身の要件に機能が適しているかを確かめるため、`カスタマーサポート <https://www.espressif.com/en/contact-us/sales-questions>`__ への相談を推奨します。

.. |supported| image:: ../../../_static/ble/feature_status/supported.svg
   :class: align-center
.. |developing202512| image:: ../../../_static/ble/feature_status/developing202512.svg
   :class: align-center
   :width: 120px
.. |developing202603| image:: ../../../_static/ble/feature_status/developing202603.svg
   :class: align-center
   :width: 125px
.. |developing202612| image:: ../../../_static/ble/feature_status/developing202612.svg
   :class: align-center
   :width: 125px
.. |unsupported| image:: ../../../_static/ble/feature_status/unsupported.svg
   :class: align-center
.. |experimental| image:: ../../../_static/ble/feature_status/experimental.svg
   :class: align-center
.. |NA| image:: ../../../_static/ble/feature_status/NA.svg
   :class: align-center
.. |supported_def| image:: ../../../_static/ble/feature_status/supported.svg
.. |developing_def| image:: ../../../_static/ble/feature_status/developingYYYYMM.svg
.. |unsupported_def| image:: ../../../_static/ble/feature_status/unsupported.svg
.. |experimental_def| image:: ../../../_static/ble/feature_status/experimental.svg
.. |NA_def| image:: ../../../_static/ble/feature_status/NA.svg
.. |4.2| replace:: `4.2 <https://www.bluetooth.com/specifications/specs/core-specification-4-2/>`__
.. |5.0| replace:: `5.0 <https://www.bluetooth.com/specifications/specs/core-specification-5-0/>`__
.. |5.1| replace:: `5.1 <https://www.bluetooth.com/specifications/specs/core-specification-5-1/>`__
.. |5.2| replace:: `5.2 <https://www.bluetooth.com/specifications/specs/core-specification-5-2/>`__
.. |5.3| replace:: `5.3 <https://www.bluetooth.com/specifications/specs/core-specification-5-3/>`__
.. |5.4| replace:: `5.4 <https://www.bluetooth.com/specifications/specs/core-specification-5-4/>`__
.. |6.0| replace:: `6.0 <https://www.bluetooth.com/specifications/specs/core-specification-6-0/>`__
.. |6.1| replace:: `6.1 <https://www.bluetooth.com/specifications/specs/core-specification-6-1/>`__
.. |6.2| replace:: `6.2 <https://www.bluetooth.com/specifications/specs/core-specification-6-2/>`__
.. |6.3| replace:: `6.3 <https://www.bluetooth.com/specifications/specs/core-specification-6-3/>`__
