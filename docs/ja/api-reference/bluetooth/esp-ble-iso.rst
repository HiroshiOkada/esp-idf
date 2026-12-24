:orphan:

ESP-BLE-ISO
===========

:link_to_translation:`en:[English]`

ESP-BLE-ISO は、Bluetooth LE アイソクロナスチャネルの API を提供し、時刻同期した接続指向 (CIS) と非接続 (BIS) のストリーミングを可能にします。実装は Bluetooth コントローラの ISO 対応の上に構築され、:doc:`esp-ble-audio` コンポーネントと一緒に使うことを想定しています。

**チャネルの種類**

* **Connected Isochronous Streams (CIS)** — 2 台のデバイス間の双方向アイソクロナスリンクです。事前に ACL 接続を確立する必要があります。時刻同期したユニキャストオーディオ （例: LE Audio） に使います。
* **Broadcast Isochronous Streams (BIS)** — Broadcaster から 1 台以上の Synchronized Receiver への一方向アイソクロナスストリームです。事前の接続は不要です。ブロードキャストオーディオとグループ視聴に使います。

これらの API で、Connected ISO Group (CIG) の作成または参加、Broadcast ISO Group (BIG) の作成または同期、ISO データパスの設定、アイソクロナスデータ （例: LC3 オーディオ） の送受信ができます。より上位の LE Audio プロファイルとコーデック API は、:doc:`esp-ble-audio` を参照してください。

アーキテクチャの概要と統合の詳細は、:doc:`Bluetooth LE Audio のドキュメント <../../api-guides/esp-ble-audio/ble-audio-index>`、特に :doc:`ESP-BLE-ISO のアーキテクチャ <../../api-guides/esp-ble-audio/ble-audio-architecture-iso>` を参照してください。

.. warning::

    これは **プレビューリリース** です。ESP-BLE-ISO の API、データ構造、設定パラメータは、今後のリリースで変わることがあります。型の名前変更や再構成、関数シグネチャの変更、フィールドの削除などの破壊的変更は、事前の通知なく入ることがあります。

アプリケーション例
------------------

* **BIG (Broadcast Isochronous Group)**
  - :example:`bluetooth/esp_ble_iso/big_broadcaster` は、BIG を作成し、BIS でアイソクロナスデータを送る方法を示します。
  - :example:`bluetooth/esp_ble_iso/big_receiver` は、BIG に同期し、BIS からアイソクロナスデータを受け取る方法を示します。
* **CIS (Connected Isochronous Stream)**
  - :example:`bluetooth/esp_ble_iso/cis_central` は、CIG/CIS を作成してアイソクロナスデータを送る CIS Central として動作する方法を示します。
  - :example:`bluetooth/esp_ble_iso/cis_peripheral` は、CIS を受け入れてアイソクロナスデータを受け取る CIS Peripheral として動作する方法を示します。


API リファレンス
----------------

ESP-BLE-ISO の API は、次の部分に分かれます。

* `ESP-BLE-ISO 共通 API`_


ESP-BLE-ISO 共通 API
--------------------

この節には、``esp_ble_iso_common_api.h`` のマクロ、型定義、関数があります。BIS インデックスとデータパスのマクロ、コントローラの遅延と間隔の上限、CIG/BIG のパラメータと構造体、ISO サーバーとチャネルの操作、データパスの設定、BIG の作成/同期/終了、GAP イベント型、ISO 共通の初期化です。

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-iso.html>`_
