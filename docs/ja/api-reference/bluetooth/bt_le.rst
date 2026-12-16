Bluetooth\ :sup:`®` LE
====================================

:link_to_translation:`en:[English]`

**Bluetooth LE** は、ウェアラブル、センサー、スマートホーム製品などの IoT デバイスに、低消費電力の無線通信を提供します。この節では **Bluetooth LE API リファレンス** を説明します。デバイスの探索、データの交換、Bluetooth LE 経由の Wi-Fi プロビジョニングを行う API を扱います。

使い方の概念とチュートリアルは、**API ガイド** の :doc:`Bluetooth LE <../../../api-guides/ble/index>` を参照してください。

ESP-IDF の Bluetooth LE API は、次の部分で構成されます。

- :doc:`Bluetooth LE GAP <esp_gap_ble>`

  アドバタイズ、スキャン、接続の管理、セキュリティ操作を扱います。

- :doc:`Bluetooth LE GATT 定義 <esp_gatt_defs>`

  GATT 操作で使う属性、キャラクタリスティック、UUID の共通データ型と定数です。

- :doc:`Bluetooth LE GATT サーバー <esp_gatts>`

  リモートのクライアントへサービスとキャラクタリスティックを公開します (ペリフェラルの役割)。

- :doc:`Bluetooth LE GATT クライアント <esp_gattc>`

  リモートのサーバー上のサービスを探索し、アクセスします (セントラルの役割)。

- :doc:`Bluetooth LE 暗号化アドバタイズデータ <esp_ble_ead>`

  AES-CCM でアドバタイズのペイロードを暗号化および復号します (Bluetooth Core Specification 5.4)。

.. only:: SOC_BLUFI_SUPPORTED

   - :doc:`Bluetooth LE BluFi <esp_blufi>`

     Bluetooth LE 経由で Wi-Fi のプロビジョニングと設定を行います。

各部分には、通常、**概要**、**アプリケーション例**、**API リファレンス** があり、目的、主な機能、使用例、詳しい API 文書を扱います。

.. toctree::
   :maxdepth: 1
   :hidden:

   Bluetooth LE GAP <esp_gap_ble>
   Bluetooth LE GATT 定義 <esp_gatt_defs>
   Bluetooth LE GATT サーバー <esp_gatts>
   Bluetooth LE GATT クライアント <esp_gattc>
   Bluetooth LE 暗号化アドバタイズデータ <esp_ble_ead>
   :SOC_BLUFI_SUPPORTED: Bluetooth LE BluFi <esp_blufi>
