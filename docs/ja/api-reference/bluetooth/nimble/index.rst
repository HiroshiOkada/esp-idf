NimBLE ベースのホスト API
******************************

:link_to_translation:`en:[English]`

概要
========

Apache MyNewt NimBLE は、設定の自由度が高く、Bluetooth® SIG の認定を受けられる Bluetooth LE スタックで、ホストとコントローラの両方の機能を提供します。ESP-IDF がサポートする NimBLE ホストスタックは、ESP32 プラットフォームと FreeRTOS 向けに移植されたものです。下位のコントローラは Bluedroid の場合と同じであり、VHCI インターフェースを提供します。機能の一覧と NimBLE スタックの追加情報は、`NimBLE ユーザーガイド <https://mynewt.apache.org/latest/network/index.html>`_ を参照してください。Bluetooth LE Mesh を含む NimBLE の機能の大半は、ESP-IDF でサポートされています。移植層では NimBLE の既存の API をすべて残し、初期化用の ESP-NimBLE API を 1 つだけ追加しています。これにより移植層が簡潔になり、アプリケーション開発者が扱いやすくなります。

アーキテクチャ
================

現在、NimBLE のホストとコントローラの間では、UART や RAM など、異なるトランスポートを使えます。ただし ESP では、RAM トランスポートをそのまま使うことはできません。ESP のコントローラは VHCI インターフェースをサポートしており、NimBLE ホストが使うバッファ方式は ESP コントローラの方式と互換がないためです。そのため、NimBLE ホストと ESP コントローラの間に新しいトランスポートが追加されています。これを下の図に示します。この層は、トランスポートバッファのプールを維持し、ホストとコントローラの間でやり取りするバッファを、要件に合わせて整形します。

.. figure:: ../../../../_static/esp32_nimble_stack.png
    :align: center
    :alt: ESP NimBLE スタック
    :scale: 50

    ESP NimBLE スタック


スレッドモデル
================

NimBLE ホストは、アプリケーションのスレッドの中で動かすことも、独立した専用のスレッドで動かすこともできます。この柔軟性は、NimBLE の設計に元から備わっています。既定では、移植関数 ``nimble_port_freertos_init`` がスレッドを生成します。同じ関数をオーバーライドすると、この動作を変更できます。Bluetooth LE Mesh では、アドバタイズイベントをメインスレッドへ供給し続ける、追加のスレッド (アドバタイズスレッド) を使います。

プログラミング手順
====================

はじめに、menuconfig の ``CONFIG_BT_HOST`` で、NimBLE スタックが有効であることを確認してください。

NimBLE スタックを使う典型的なプログラミング手順は、次のステップからなります。
    * :cpp:func:`nvs_flash_init` API で NVS フラッシュを初期化します。ESP コントローラは初期化のとき NVS を使うためです。
    * ``nimble_port_init`` で、ホストとコントローラのスタックを初期化します。
    * 必要な NimBLE ホストの設定パラメータとコールバックを初期化します。
    * アプリケーション固有の処理や初期化を行います。
    * ``nimble_port_freertos_init`` で、ホストスタックのスレッドを実行します。

この文書では、NimBLE の API 自体は説明しません。シナリオごとのプログラミング手順と NimBLE API の詳細は、`NimBLE チュートリアル <https://mynewt.apache.org/latest/network/index.html#ble-user-guide>`_ を参照してください。

API リファレンス
====================

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/nimble/index.html>`_
