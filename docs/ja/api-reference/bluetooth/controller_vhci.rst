コントローラと HCI
==================================================

:link_to_translation:`en:[English]`

.. only:: esp32 or esp32c3 or esp32s3 or esp32c2 or esp32c5 or esp32c6 or esp32c61 or esp32h2 or esp32h21 or esp32h4 or esp32s31

    アプリケーション例
    --------------------

    - :example:`bluetooth/hci/controller_hci_uart` は、{IDF_TARGET_NAME} 上で Bluetooth コントローラの HCI を UART 経由の通信に設定し、外部の Bluetooth ホストスタックと通信できるようにする方法を示します。

    - :example:`bluetooth/hci/ble_adv_scan_combined` は、仮想ホストコントローラインターフェース (HCI) を使い、アドバタイズとスキャンに Bluetooth の機能を使う方法を示します。この例では、ホストなしでホスト機能の一部を実装し、他のデバイスからスキャンしたアドバタイズレポートを表示します。

    - :example:`bluetooth/hci/controller_vhci_ble_adv` は、ESP-IDF の VHCI ble_advertising アプリケーションを使い、ホストなしでアドバタイズを行い、コントローラから受信した HCI イベントを表示する方法を示します。

API リファレンス
--------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/controller_vhci.html>`_


HCI ベンダー固有 (VS) コマンド
----------------------------------------

Espressif の HCI VS コマンドは、Espressif の Bluetooth ホストスタック、または内部デバッグ専用に設計されています。アプリケーション開発者は、これらの VS コマンドをアプリケーション内で初期化したり呼び出したりすることは **すべきではありません**。詳細は :doc:`bt_vhci` を参照してください。
