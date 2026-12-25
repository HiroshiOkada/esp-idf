概要
====

:link_to_translation:`en:[English]`


Bluetooth\ :sup:`®` 無線技術は、主に次の 2 種類に分かれる短距離通信の規格です。

- **Bluetooth Classic:** 音声伝送など、連続した高スループットのデータストリーミング向けに最適化されています。
- **Bluetooth Low Energy （Bluetooth LE）:** センサーやウェアラブルなど、低消費電力で断続的なデータ伝送向けに設計されています。

.. only:: SOC_BT_CLASSIC_SUPPORTED

   {IDF_TARGET_NAME} はデュアルモードの Bluetooth、つまり Bluetooth Classic と Bluetooth LE の両方に対応しています。


チップごとの Bluetooth 対応
---------------------------

次の表は、ESP-IDF における ESP チップの Bluetooth 対応をまとめたものです。

.. list-table::
    :header-rows: 1

    * - チップシリーズ
      - Bluetooth Classic （BR/EDR）
      - Bluetooth LE
    * - ESP32
      - |supported|
      - |supported|
    * - ESP32-S3
      - |unsupported|
      - |supported|
    * - ESP32-S31
      - |supported|
      - |supported|
    * - ESP32-C2
      - |unsupported|
      - |supported|
    * - ESP32-C3
      - |unsupported|
      - |supported|
    * - ESP32-C5
      - |unsupported|
      - |supported|
    * - ESP32-C6
      - |unsupported|
      - |supported|
    * - ESP32-C61
      - |unsupported|
      - |supported|
    * - ESP32-H2
      - |unsupported|
      - |supported|
    * - ESP32-H4
      - |unsupported|
      - |supported|


Bluetooth プロトコルスタック
----------------------------

Bluetooth プロトコルスタックは、Bluetooth デバイスが互いを発見し、接続を確立し、データを交換する方法を定義する階層型の通信アーキテクチャです。コントローラスタックとホストスタックからなり、HCI （Host Controller Interface） を介して通信します。


**コントローラスタック**

コントローラスタックには、通常次の要素が含まれます。

- **PHY （物理層）:** Bluetooth の無線信号を送受信します。

- **Baseband （ベースバンド）:** タイミングとパケット処理を管理します。

- **Link Layer （リンク層）:** Bluetooth リンクの確立、維持、データ伝送を管理します。

具体的な実装と対応機能は、Bluetooth の種類とチップによって異なります。


**ホストスタック**

ホストスタックには、次のプロトコルとプロファイルが含まれます。

- **GAP （汎用アクセスプロファイル）:** デバイスの発見、接続の確立、デバイスのロールを管理します。

- **L2CAP （論理リンク制御および適応プロトコル）:** 上位層プロトコルのデータを多重化し、転送します。

- **ATT/GATT （属性プロトコル／汎用属性プロファイル）:** Bluetooth LE で、属性に基づくデータ交換に使います。

- **SMP （セキュリティマネージャプロトコル）:** Bluetooth LE で、ペアリングとセキュリティに使います。

- **SDP （サービス発見プロトコル）:** Bluetooth Classic で、サービス発見に使います。

ホストとコントローラは、通常は同じチップ上で動作します。その場合、ESP-IDF は VHCI （Virtual Host Controller Interface） を介して両者を接続します。チップはコントローラのみとしても動作でき、その場合ホストは別のデバイス上で動作します。


ESP-IDF のホスト実装
--------------------

ESP-IDF は、ESP-Bluedroid と ESP-NimBLE の 2 つのホスト実装を提供します。ESP-Bluedroid が既定のホストです。ESP-NimBLE は、ESP-Bluedroid よりもヒープメモリとフラッシュメモリの使用量が少なくて済みます。

.. only:: SOC_BT_CLASSIC_SUPPORTED

   ESP-Bluedroid は Bluetooth Classic と Bluetooth LE に対応します。ESP-NimBLE は Bluetooth LE のみに対応します。

.. only:: not SOC_BT_CLASSIC_SUPPORTED

   {IDF_TARGET_NAME} では、ESP-Bluedroid と ESP-NimBLE は Bluetooth LE のみに対応します。

.. only:: SOC_BLE_SUPPORTED

   :doc:`Bluetooth LE の概要 <../ble/overview>` では、2 つのホストを比較しています。:doc:`ESP ホストの主要機能の対応状況 <../ble/host-feature-support-status>` では、各ホストにおける主要機能の対応状況を示します。


Bluetooth の動作環境
--------------------

有効にすると、Bluetooth ホストは 1 つ以上の FreeRTOS タスクで動作します。ESP-Bluedroid はホストの処理を複数のタスクに分散し、ESP-NimBLE は単一のホストタスクを使います。


関連ドキュメント
----------------

.. only:: SOC_BLE_SUPPORTED

   - Bluetooth LE の紹介とアプリケーション例については、:doc:`Bluetooth LE 入門 <../ble/get-started/ble-introduction>` を参照してください。

.. only:: SOC_BT_CLASSIC_SUPPORTED

   - Bluetooth Classic のプロファイル、プロトコル、アプリケーション例については、:doc:`Bluetooth Classic <../classic-bt/overview>` を参照してください。

.. only:: SOC_BLE_MESH_SUPPORTED

   - Bluetooth LE Mesh については、:doc:`ESP-BLE-MESH <../esp-ble-mesh/ble-mesh-index>` を参照してください。

.. only:: SOC_BLE_AUDIO_SUPPORTED

   - Bluetooth LE Audio については、:doc:`Bluetooth LE Audio <../esp-ble-audio/ble-audio-index>` を参照してください。


.. |supported| image:: ../../../_static/ble/feature_status/supported.svg
   :class: align-center
   :width: 65px
   :height: 20px
.. |unsupported| image:: ../../../_static/ble/feature_status/unsupported.svg
   :class: align-center
   :width: 79px
   :height: 20px
