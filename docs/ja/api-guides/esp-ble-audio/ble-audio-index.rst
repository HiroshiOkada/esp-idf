:orphan:

Bluetooth\ :sup:`®` LE Audio
=============================

:link_to_translation:`en:[English]`

Bluetooth LE Audio は、Bluetooth Core Specification 5.2 で導入されたオーディオのアーキテクチャです。このドキュメントを読むときは、次の 2 つを分けて考えると分かりやすくなります。

- **規格** は、Bluetooth SIG が定義するプロファイル、サービス、役割の集合です。LE アイソクロナストランスポートの上に重ねた Generic Audio Framework です。プラットフォームに依存せず、:doc:`Bluetooth LE Audio 規格 <ble-audio-introduction>` で説明します。
- **実装** は、特定のプラットフォームで規格を実現するソフトウェアです。ESP-IDF の実装は、:doc:`ESP-IDF の Bluetooth LE Audio アーキテクチャ <ble-audio-architecture-overview>` で説明します。

ESP-IDF では、実装は 2 つのコンポーネントとして提供されます。

- **ESP-BLE-ISO** はアイソクロナストランスポートを提供します。オーディオを運ぶ Connected Isochronous Stream と Broadcast Isochronous Stream （CIS/BIS） です。:doc:`API リファレンス <../../api-reference/bluetooth/esp-ble-iso>` を参照してください。
- **ESP-BLE-AUDIO** は、ESP-BLE-ISO の上に構築した Generic Audio Framework のプロファイルとサービスを提供します。:doc:`API リファレンス <../../api-reference/bluetooth/esp-ble-audio>` を参照してください。

どちらのコンポーネントも、ESP-IDF の 2 つの Bluetooth ホストスタック、**Bluedroid** または **NimBLE** の上で動作します。可能な限り、API と動作は 2 つのホストで同じに保たれます。動作の違いが避けられない場合は、アーキテクチャの文書で理由とともに明示します。

個々の機能の対応状況は、:doc:`機能の対応状況 <ble-audio-feature-support-status>` を参照してください。

.. toctree::
    :maxdepth: 1

    ble-audio-introduction
    ble-audio-architecture-overview
    ble-audio-feature-support-status
