:orphan:

機能の対応状況
==============

:link_to_translation:`en:[English]`

このページは、ESP-IDF における Bluetooth LE Audio 機能の対応状況を追跡します。ESP-BLE-AUDIO が提供する Generic Audio Framework のプロファイルとサービス、および ESP-BLE-ISO が提供するアイソクロナストランスポートが対象です。

.. note::

   下で対応済みと記した Bluetooth LE Audio の機能は、現在 **プレビュー** です。API と動作は暫定であり、今後のリリースで変わることがあります。

下の表は、ESP-IDF が現在対応している Bluetooth LE Audio のプロファイルとサービスを示します。

.. list-table::
    :header-rows: 1
    :widths: 28 12 60

    * - プロファイル / サービス
      - 対応
      - 備考
    * - LE アイソクロナスチャネル (CIS / BIS)
      - はい
      - :doc:`ESP-BLE-ISO <../../api-reference/bluetooth/esp-ble-iso>` による ISO への直接アクセス。
    * - BAP
      - はい
      - 6 つの BAP 役割すべて: Unicast Client、Unicast Server、Broadcast Source、Broadcast Sink、Broadcast Assistant、Scan Delegator。
    * - PACS
      - はい
      - BAP Unicast Server と Broadcast Sink が使います。
    * - ASCS
      - はい
      - BAP Unicast Server が使います。
    * - BASS
      - はい
      - BAP Scan Delegator と Broadcast Assistant が使います。
    * - CAP
      - はい
      - 3 つの CAP 役割すべて: Acceptor、Initiator、Commander。
    * - CAS
      - はい
      - CAP Acceptor 上の必須サービス。
    * - CSIP / CSIS
      - はい
      - Set Member と Set Coordinator の役割。
    * - VCP / VCS
      - はい
      - Volume Renderer と Volume Controller の役割。
    * - VOCS
      - はい
      - 出力ごとの音量オフセット制御。VCS に任意のサブサービスとして含まれます。
    * - AICS
      - はい
      - オーディオ入力の制御。VCS と MICS に任意のサブサービスとして含まれます。
    * - MICP / MICS
      - はい
      - Microphone Device と Microphone Controller の役割。
    * - MCP / MCS
      - 一部
      - Media Control Server と Media Control Client の役割に対応しています。OTP/OTS に基づくメディアオブジェクト転送には、現在対応していません。
    * - CCP / TBS
      - はい
      - Call Control Server と Call Control Client の役割。GTBS と TBS を含みます。
    * - HAP / HAS
      - はい
      - Hearing Aid と Hearing Aid Unicast Client の役割。HAS によるプリセットの読み書きを含みます。
    * - TMAP / TMAS
      - はい
      - 6 つの TMAP 役割すべて: CG、CT、UMS、UMR、BMS、BMR。
    * - GMAP / GMAS
      - はい
      - 4 つの GMAP 役割すべて: UGG、UGT、BGS、BGR。
    * - PBP
      - はい
      - Public Broadcast Source と Public Broadcast Sink の役割。
    * - OTP / OTS
      - いいえ
      - Object Transfer Profile/Service （MCP/MCS がメディアオブジェクト転送に使う） には、現在対応していません。

.. note::

   プロファイルとサービスの定義は、:doc:`Bluetooth LE Audio 規格 <ble-audio-introduction>` を参照してください。

   Bluetooth Low Energy 全般の機能対応は、:doc:`主な機能の対応状況 <../ble/ble-feature-support-status>` を参照してください。
