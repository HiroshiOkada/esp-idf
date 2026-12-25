はじめに
========

:link_to_translation:`en:[English]`

このドキュメントでは、ESP-IDF の Bluetooth Low Energy （Bluetooth LE）スタックのアーキテクチャを概説し、関連するドキュメントとサンプルへのリンクを示します。

.. only:: esp32

    {IDF_TARGET_NAME} はデュアルモード Bluetooth 4.2 に対応しており、デュアルモード Bluetooth 4.2 と Bluetooth LE 5.0 の認証を取得しています。

.. only:: esp32c3 or esp32s3

    {IDF_TARGET_NAME} は Bluetooth 5.0 （LE）に対応しており、Bluetooth LE 5.4 の認証を取得しています。

.. only:: esp32c2 or esp32c6 or esp32h2 or esp32h21 or esp32c5 or esp32c61

    {IDF_TARGET_NAME} は Bluetooth 5.0 （LE）に対応しており、Bluetooth LE 5.3 の認証を取得しています。

ESP-IDF の Bluetooth LE スタックは階層構造で、{IDF_TARGET_NAME} シリーズのチップ上で Bluetooth の機能を実現します。構成を次の図に示します。

.. only:: esp32 or esp32s3 or esp32s31 or esp32c3 or esp32c6 or esp32c5 or esp32c61

    .. figure:: ../../../_static/bluetooth-architecture.png
        :align: center
        :scale: 90%
        :alt: {IDF_TARGET_NAME} の Bluetooth LE スタック構成

        {IDF_TARGET_NAME} の Bluetooth LE スタック構成

.. only:: esp32c2

    .. figure:: ../../../_static/bluetooth-architecture-no-ble-mesh.png
        :align: center
        :scale: 90%
        :alt: {IDF_TARGET_NAME} の Bluetooth LE スタック構成

        {IDF_TARGET_NAME} の Bluetooth LE スタック構成

.. only:: esp32h2 or esp32h21

    .. figure:: ../../../_static/bluetooth-architecture-no-blufi.png
        :align: center
        :scale: 90%
        :alt: {IDF_TARGET_NAME} の Bluetooth LE スタック構成

        {IDF_TARGET_NAME} の Bluetooth LE スタック構成

下の表は、チップシリーズごとに Bluetooth LE の各モジュールが対応しているかを示します。

.. list-table::
    :width: 100%
    :widths: auto
    :header-rows: 1

    * - チップシリーズ
      - コントローラー
      - ESP-Bluedroid
      - ESP-NimBLE
      - ESP-BLE-MESH
      - ESP-BLE-ISO
      - ESP-BLE-AUDIO
      - BluFi
    * - ESP32
      - Y
      - Y
      - Y
      - Y
      - \–
      - \–
      - Y
    * - ESP32-S3
      - Y
      - Y
      - Y
      - Y
      - \–
      - \–
      - Y
    * - ESP32-S31
      - Y
      - Y
      - Y
      - Y
      - Y
      - Y
      - Y
    * - ESP32-C2
      - Y
      - Y
      - Y
      - \–
      - \–
      - \–
      - Y
    * - ESP32-C3
      - Y
      - Y
      - Y
      - Y
      - \–
      - \–
      - Y
    * - ESP32-C5
      - Y
      - Y
      - Y
      - Y
      - \–
      - \–
      - Y
    * - ESP32-C6
      - Y
      - Y
      - Y
      - Y
      - \–
      - \–
      - Y
    * - ESP32-C61
      - Y
      - Y
      - Y
      - Y
      - \–
      - \–
      - Y
    * - ESP32-H2
      - Y
      - Y
      - Y
      - Y
      - \–
      - \–
      - \–
    * - ESP32-H4
      - Y
      - Y
      - Y
      - Y
      - Y
      - Y
      - \–

以降の節では各層を簡単に説明し、関連するドキュメントとサンプルへのリンクを示します。

ESP Bluetooth コントローラー
----------------------------

最下層は ESP Bluetooth コントローラーです。PHY、Baseband、Link Controller、Link Manager、Device Manager、HCI などのモジュールで構成されます。ハードウェアインターフェースとリンクを管理します。機能はライブラリとして提供され、API から利用できます。この層は、ハードウェアおよび下位の Bluetooth プロトコルと直接やり取りします。

- :doc:`API リファレンス <../../api-reference/bluetooth/controller_vhci>`
- :example:`サンプル <bluetooth/hci>`

ホスト
------

ホストは ESP-Bluedroid と ESP-NimBLE の 2 つです。主な違いは次のとおりです。

- どちらも Bluetooth LE に対応していますが、ESP-NimBLE の方がヒープとフラッシュの使用量が少なくて済みます。

.. only:: SOC_BT_CLASSIC_SUPPORTED

  - ESP-Bluedroid は Bluetooth Classic と Bluetooth LE の両方に対応し、ESP-NimBLE は Bluetooth LE のみに対応しています。

ESP-Bluedroid
^^^^^^^^^^^^^

ESP-Bluedroid は、Android 標準の Bluetooth スタックである Bluedroid を改変したものです。Bluetooth Upper Layer （BTU）と Bluetooth Transport Controller 層（BTC）の 2 層で構成されます。BTU 層は、L2CAP、GATT/ATT、SMP、GAP などの下位の Bluetooth プロトコルと、その他のプロファイルを処理します。BTU 層は、「bta」で始まるインターフェースを提供します。BTC 層は、アプリケーション層へ「esp」で始まるインターフェースを提供し、GATT ベースのプロファイルの処理や、その他の処理を担います。API はすべて ESP_API 層にあります。開発するときは、「esp」で始まる Bluetooth LE の API を使ってください。

.. only:: SOC_BT_CLASSIC_SUPPORTED

  {IDF_TARGET_NAME} 向けの ESP-Bluedroid は、Bluetooth Classic と Bluetooth LE に対応しています。

.. only:: not SOC_BT_CLASSIC_SUPPORTED

  {IDF_TARGET_NAME} 向けの ESP-Bluedroid は Bluetooth LE のみに対応しています。Bluetooth Classic には対応していません。

- API リファレンス

  - :doc:`../../api-reference/bluetooth/bt_common`
  - :doc:`Bluetooth LE <../../api-reference/bluetooth/bt_le>`

.. only:: esp32

    - :example:`Bluetooth LE 4.2 のサンプル <bluetooth/bluedroid/ble>`

.. only:: not esp32

    - :example:`Bluetooth LE 4.2 のサンプル <bluetooth/bluedroid/ble>`
    - :example:`Bluetooth LE 5.0 のサンプル <bluetooth/bluedroid/ble_50>`

ESP-NimBLE
^^^^^^^^^^

ESP-NimBLE は、Apache Mynewt が開発した NimBLE ホストスタックを基にしたホストスタックです。NimBLE ホストスタックは、{IDF_TARGET_NAME} シリーズと FreeRTOS 向けに移植されています。移植層は、NimBLE の既存 API をすべて残し、初期化用の ESP-NimBLE API を 1 つだけ追加することで簡潔に保たれており、アプリケーションの開発者が扱いやすくなっています。

ESP-NimBLE は Bluetooth LE のみに対応しています。Bluetooth Classic には対応していません。

- `Apache Mynewt NimBLE ユーザーガイド <https://mynewt.apache.org/latest/network/index.html>`__
- API リファレンス

  - `NimBLE API リファレンス <https://mynewt.apache.org/latest/network/ble_hs/ble_hs.html>`__
  - :doc:`初期化用の ESP-NimBLE API リファレンス <../../api-reference/bluetooth/nimble/index>`

- :example:`サンプル <bluetooth/nimble>`

プロファイル
------------

ホストスタックの上には、Espressif が実装したプロファイルと、いくつかの共通プロファイルがあります。設定に応じて、これらのプロファイルは ESP-Bluedroid または ESP-NimBLE の上で動作します。

.. only:: SOC_BLE_MESH_SUPPORTED

  ESP-BLE-MESH
  ^^^^^^^^^^^^

  ESP-BLE-MESH は Zephyr の Bluetooth Mesh スタックの上に構築されており、デバイスのプロビジョニングとノードの制御に対応しています。Proxy、Relay、Low Power、Friend などのノード機能にも対応しています。

  - :doc:`ESP-BLE-MESH のドキュメント <../esp-ble-mesh/ble-mesh-index>`: 機能一覧、はじめに、アーキテクチャ、サンプルの説明、よくある質問など。
  - :example:`サンプル <bluetooth/esp_ble_mesh>`

.. only:: SOC_BLUFI_SUPPORTED

  BluFi
  ^^^^^

  {IDF_TARGET_NAME} の BluFi は、Bluetooth のチャネル経由で Wi-Fi ネットワークを設定する機能です。Wi-Fi の設定と認証情報を {IDF_TARGET_NAME} へ渡す、安全なプロトコルを提供します。この情報を使うと、{IDF_TARGET_NAME} は AP へ接続するか、softAP を開始できます。

  - :doc:`BluFi のドキュメント <blufi>`
  - :example:`サンプル <bluetooth/blufi>`

.. only:: SOC_BLE_AUDIO_SUPPORTED

  ESP-BLE-AUDIO
  ^^^^^^^^^^^^^

  Bluetooth LE Audio は、Bluetooth Core Specification 5.2 で導入されたオーディオのアーキテクチャです。ESP-BLE-AUDIO は、ESP-BLE-ISO トランスポートの上に、Generic Audio Framework のプロファイルとサービスを提供します。どちらも ESP-Bluedroid または ESP-NimBLE の上で動作します。

  - :doc:`ESP-IDF の LE Audio ドキュメント <../esp-ble-audio/ble-audio-index>`: 規格の概要、アーキテクチャ、機能の対応状況など。
  - :example:`サンプル <bluetooth/esp_ble_audio>`

アプリケーション
----------------

最上位の層はアプリケーションです。提供されている API とプロファイルを使い、ESP-Bluedroid と ESP-NimBLE のスタックの上に独自のアプリケーションを構築して、用途に合わせた Bluetooth LE アプリケーションを作成できます。
