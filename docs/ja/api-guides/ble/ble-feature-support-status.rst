主要機能の対応状況
==================

:link_to_translation:`en:[English]`

下の表は、{IDF_TARGET_NAME} における Bluetooth LE の主要機能の対応状況です。

|supported_def| **この機能は、開発と内部テストが完了しています。** [1]_

|experimental_def| **この機能は開発済みで、現在は内部テストを実施しています。** 評価やフィードバックのために試せますが、不具合が起きる可能性には注意してください。

|developing_def| **この機能は現在開発中で、YYYY/MM の終わりまでに対応する見込みです。** 進捗と提供時期については、今後の更新で案内されます。急ぎの必要がある場合は、試用できるか、`カスタマーサポート <https://www.espressif.com/en/contact-us/sales-questions>`__ にお問い合わせください。

|unsupported_def| **この機能は、このチップシリーズでは対応していません。** 関連する要件がある場合は、この機能に対応している他の Espressif のチップシリーズを優先して選んでください。どのチップシリーズも要件を満たさない場合は、`カスタマーサポート <https://www.espressif.com/en/contact-us/sales-questions>`__ にお問い合わせください。研究開発チームが社内で実現可能性を評価します。

|NA_def| このラベルの機能は、次の 2 種類です。

- **ホストのみの機能:** HCI より上にのみ存在する機能です。GATT Caching がその例です。コントローラー側の対応は不要です。
- **コントローラーのみの機能:** HCI より下にのみ存在する機能で、Advertising Channel Index のように、ホストの API では設定も有効化もできません。ホスト側の対応は不要です。

.. list-table::
    :width: 100%
    :widths: auto
    :header-rows: 1

    * - .. centered:: Core Spec
      - .. centered:: Major Features
      - .. centered:: ESP Controller
      - .. centered:: ESP-Bluedroid Host
      - .. centered:: ESP-NimBLE Host
    * - .. centered:: |4.2|
      - LE Data Packet Length Extension
      - |supported|
      - |supported|
      - |supported|
    * -
      - LE Secure Connections
      - |supported|
      - |supported|
      - |supported|
    * -
      - Link Layer Privacy
      - |supported|
      - |supported|
      - |supported|
    * -
      - Link Layer Extended Filter Policies
      - |supported|
      - |supported|
      - |supported|
    * - .. centered:: |5.0|
      - 2 Msym/s PHY for LE
      - .. only:: SOC_BLE_50_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_50_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_50_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_50_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_50_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_50_SUPPORTED

            |unsupported|
    * -
      - LE Long Range (Coded PHY S=2/S=8)
      - .. only:: SOC_BLE_50_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_50_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_50_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_50_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_50_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_50_SUPPORTED

            |unsupported|
    * -
      - High Duty Cycle Non-Connectable Advertising
      - .. only:: SOC_BLE_50_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_50_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_50_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_50_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_50_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_50_SUPPORTED

            |unsupported|
    * -
      - LE Advertising Extensions
      - .. only:: SOC_BLE_50_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_50_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_50_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_50_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_50_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_50_SUPPORTED

            |unsupported|
    * -
      - LE Channel Selection Algorithm #2
      - .. only:: SOC_BLE_50_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_50_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_50_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_50_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_50_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_50_SUPPORTED

            |unsupported|
    * - .. centered:: |5.1|
      - .. only:: esp32h2

            Angle of Arrival (AoA)/Angle of Departure (AoD) [2]_
        .. only:: not esp32h2

            Angle of Arrival (AoA)/Angle of Departure (AoD)
      - .. only:: SOC_BLE_CTE_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_CTE_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_CTE_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_CTE_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_CTE_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_CTE_SUPPORTED

            |unsupported|
    * -
      - GATT Caching
      - |NA|
      - |experimental|
      - |experimental|
    * -
      - Randomized Advertising Channel Indexing
      - .. only:: esp32c2 or not SOC_ESP_NIMBLE_CONTROLLER

            |unsupported|
        .. only:: SOC_ESP_NIMBLE_CONTROLLER and not esp32c2

            |experimental|
      - |NA|
      - |NA|
    * -
      - Periodic Advertising Sync Transfer
      - .. only:: SOC_ESP_NIMBLE_CONTROLLER

            |supported|
        .. only:: not SOC_ESP_NIMBLE_CONTROLLER

            |unsupported|
      - .. only:: SOC_ESP_NIMBLE_CONTROLLER

            |supported|
        .. only:: not SOC_ESP_NIMBLE_CONTROLLER

            |unsupported|
      - .. only:: SOC_ESP_NIMBLE_CONTROLLER

            |supported|
        .. only:: not SOC_ESP_NIMBLE_CONTROLLER

            |unsupported|
    * - .. centered:: |5.2|
      - LE Isochronous Channels (BIS/CIS)
      - .. only:: SOC_BLE_ISO_SUPPORTED

            |experimental|
        .. only:: not SOC_BLE_ISO_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_ISO_SUPPORTED

            |experimental|
        .. only:: not SOC_BLE_ISO_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_ISO_SUPPORTED

            |experimental|
        .. only:: not SOC_BLE_ISO_SUPPORTED

            |unsupported|
    * -
      - Enhanced Attribute Protocol
      - |NA|
      - |unsupported|
      - |experimental|
    * -
      - LE Power Control
      - .. only:: SOC_BLE_POWER_CONTROL_SUPPORTED

            |experimental|
        .. only:: not SOC_BLE_POWER_CONTROL_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_POWER_CONTROL_SUPPORTED

            |experimental|
        .. only:: not SOC_BLE_POWER_CONTROL_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_POWER_CONTROL_SUPPORTED

            |experimental|
        .. only:: not SOC_BLE_POWER_CONTROL_SUPPORTED

            |unsupported|
    * - .. centered:: |5.3|
      - AdvDataInfo in Periodic Advertising
      - .. only:: SOC_BLE_PERIODIC_ADV_ENH_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_PERIODIC_ADV_ENH_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_PERIODIC_ADV_ENH_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_PERIODIC_ADV_ENH_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_PERIODIC_ADV_ENH_SUPPORTED

            |supported|
        .. only:: not SOC_BLE_PERIODIC_ADV_ENH_SUPPORTED

            |unsupported|
    * -
      - LE Enhanced Connection Update (Connection Subrating)
      - .. only:: SOC_BLE_SUBRATE_SUPPORTED

            |experimental|
        .. only:: not SOC_BLE_SUBRATE_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_SUBRATE_SUPPORTED

            |experimental|
        .. only:: not SOC_BLE_SUBRATE_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_SUBRATE_SUPPORTED

            |experimental|
        .. only:: not SOC_BLE_SUBRATE_SUPPORTED

            |unsupported|
    * -
      - LE Channel Classification
      - .. only:: SOC_ESP_NIMBLE_CONTROLLER and not esp32c2

            |experimental|
        .. only:: not SOC_ESP_NIMBLE_CONTROLLER or esp32c2

            |unsupported|
      - .. only:: SOC_ESP_NIMBLE_CONTROLLER and not esp32c2

            |experimental|
        .. only:: not SOC_ESP_NIMBLE_CONTROLLER or esp32c2

            |unsupported|
      - .. only:: SOC_ESP_NIMBLE_CONTROLLER and not esp32c2

            |experimental|
        .. only:: not SOC_ESP_NIMBLE_CONTROLLER or esp32c2

            |unsupported|
    * - .. centered:: |5.4|
      - Advertising Coding Selection
      - .. only:: (SOC_ESP_NIMBLE_CONTROLLER or esp32c3 or esp32s3) and not esp32c2

            |experimental|
        .. only:: not ((SOC_ESP_NIMBLE_CONTROLLER or esp32c3 or esp32s3) and not esp32c2)

            |unsupported|
      - .. only:: (SOC_ESP_NIMBLE_CONTROLLER or esp32c3 or esp32s3) and not esp32c2

            |experimental|
        .. only:: not ((SOC_ESP_NIMBLE_CONTROLLER or esp32c3 or esp32s3) and not esp32c2)

            |unsupported|
      - .. only:: (SOC_ESP_NIMBLE_CONTROLLER or esp32c3 or esp32s3) and not esp32c2

            |experimental|
        .. only:: not ((SOC_ESP_NIMBLE_CONTROLLER or esp32c3 or esp32s3) and not esp32c2)

            |unsupported|
    * -
      - Encrypted Advertising Data
      - |NA|
      - |experimental|
      - |experimental|
    * -
      - LE GATT Security Levels Characteristic
      - |NA|
      - |unsupported|
      - |experimental|
    * -
      - Periodic Advertising with Responses
      - .. only:: SOC_BLE_PERIODIC_ADV_WITH_RESPONSE

            |experimental|
        .. only:: not SOC_BLE_PERIODIC_ADV_WITH_RESPONSE

            |unsupported|
      - .. only:: SOC_BLE_PERIODIC_ADV_WITH_RESPONSE

            |experimental|
        .. only:: not SOC_BLE_PERIODIC_ADV_WITH_RESPONSE

            |unsupported|
      - .. only:: SOC_BLE_PERIODIC_ADV_WITH_RESPONSE

            |experimental|
        .. only:: not SOC_BLE_PERIODIC_ADV_WITH_RESPONSE

            |unsupported|
    * - .. centered:: |6.0|
      - Channel Sounding
      - |unsupported|
      - |unsupported|
      - |unsupported|
    * -
      - LL Extended Feature Set
      - .. only:: SOC_ESP_NIMBLE_CONTROLLER and not esp32c2

            |developing202612|
        .. only:: not SOC_ESP_NIMBLE_CONTROLLER or esp32c2

            |unsupported|
      - .. only:: SOC_ESP_NIMBLE_CONTROLLER and not esp32c2

            |developing202612|
        .. only:: not SOC_ESP_NIMBLE_CONTROLLER or esp32c2

            |unsupported|
      - .. only:: SOC_ESP_NIMBLE_CONTROLLER and not esp32c2

            |developing202612|
        .. only:: not SOC_ESP_NIMBLE_CONTROLLER or esp32c2

            |unsupported|
    * -
      - Decision-Based Advertising Filtering
      - |unsupported|
      - |unsupported|
      - |unsupported|
    * -
      - Enhancements for ISOAL
      - .. only:: SOC_BLE_ISO_SUPPORTED

            |experimental|
        .. only:: not SOC_BLE_ISO_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_ISO_SUPPORTED

            |experimental|
        .. only:: not SOC_BLE_ISO_SUPPORTED

            |unsupported|
      - .. only:: SOC_BLE_ISO_SUPPORTED

            |experimental|
        .. only:: not SOC_BLE_ISO_SUPPORTED

            |unsupported|
    * -
      - Monitoring Advertisers
      - .. only:: SOC_ESP_NIMBLE_CONTROLLER and not esp32c2

            |developing202612|
        .. only:: not SOC_ESP_NIMBLE_CONTROLLER or esp32c2

            |unsupported|
      - .. only:: SOC_ESP_NIMBLE_CONTROLLER and not esp32c2

            |developing202612|
        .. only:: not SOC_ESP_NIMBLE_CONTROLLER or esp32c2

            |unsupported|
      - .. only:: SOC_ESP_NIMBLE_CONTROLLER and not esp32c2

            |developing202612|
        .. only:: not SOC_ESP_NIMBLE_CONTROLLER or esp32c2

            |unsupported|
    * -
      - Frame Space Update
      - |unsupported|
      - |unsupported|
      - |unsupported|
    * - .. centered:: |6.1|
      - Randomized Resolvable Private Address (RPA) Updates
      - |unsupported|
      - |unsupported|
      - |unsupported|
    * - .. centered:: |6.2|
      - HCI USB LE Isochronous Support
      - |unsupported|
      - |unsupported|
      - |unsupported|
    * -
      - LE Test Mode Enhancements
      - |unsupported|
      - |unsupported|
      - |unsupported|
    * -
      - Shorter Connection Intervals
      - |unsupported|
      - |unsupported|
      - |unsupported|
    * -
      - Channel Sounding Amplitude-based Attack Resilience
      - |unsupported|
      - |unsupported|
      - |unsupported|
    * - .. centered:: |6.3|
      - Channel Sounding Inline Phase Correction Term Transfer
      - |unsupported|
      - |unsupported|
      - |unsupported|
    * -
      - Channel Sounding PHY-specific RTT Accuracy
      - |unsupported|
      - |unsupported|
      - |unsupported|
    * -
      - Running Out of Bits
      - |unsupported|
      - |unsupported|
      - |unsupported|

.. [1]
   対応している機能の Bluetooth SIG 認証情報を知りたい場合は、`Bluetooth SIG の製品データベース <https://qualification.bluetooth.com/Listings/Search>`__ を参照してください。

.. only:: esp32h2

    .. [2]
       注: ESP32-H2 では、Bluetooth LE 接続が暗号化されている場合、接続指向の Bluetooth LE Direction Finding （AoA/AoD）には対応していません。

一部の機能では、開発の大半がコントローラー側で完了している場合、ホストの対応状況はコントローラーの対応状況に制限されます。Bluetooth LE のコントローラーとホストを別々の Espressif チップで動作させる場合、ホストの機能は、ホストを動作させるチップ上のコントローラーの対応状況には制限されません。:doc:`ESP ホストの主要機能の対応状況 <host-feature-support-status>` を確認してください。

このドキュメントは、お客様に対する拘束力のある約束ではありません。

上に示した機能の対応状況は、一般的な情報提供のみを目的としており、予告なく変更されることがあります。

最新の情報を確認し、ご自身の要件に機能が適しているかを確かめるため、`カスタマーサポート <https://www.espressif.com/en/contact-us/sales-questions>`__ への相談を推奨します。

.. |supported| image:: ../../../_static/ble/feature_status/supported.svg
   :class: align-center
   :width: 65px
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
   :width: 75px
.. |experimental| image:: ../../../_static/ble/feature_status/experimental.svg
   :class: align-center
   :width: 75px
.. |NA| image:: ../../../_static/ble/feature_status/NA.svg
   :class: align-center
   :width: 25px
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
