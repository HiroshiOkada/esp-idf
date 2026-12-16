マルチ接続ガイド
================

:link_to_translation:`en:[English]`

はじめに
--------

次の表は、ESP の Bluetooth LE ホストごとに対応する同時接続数の上限です。マルチ接続では、接続パラメータを適切に設定する必要があります。一般に、接続数が増えるほど、接続間隔もそれに合わせて長くします。パラメータの推奨値と SDK の設定の詳細は、表にある対応するサンプルを参照してください。

このドキュメントで接続数の上限とは、デバイスがセントラルまたはペリフェラルのどちらとして動作する場合でも、同時に維持できるアクティブな接続の最大数を指します。

ホストの SDKconfig
^^^^^^^^^^^^^^^^^^

.. list-table:: ESP Bluetooth LE ホストごとの最大同時接続数
   :header-rows: 1
   :widths: 15 29 30 21

   * - ホスト
     - 最大接続数
     - SDKconfig
     - サンプル
   * - ESP-Bluedroid
     - |max_bluedroid_connections|
     - |bluedroid_enable_config|

       |bluedroid_connection_num|
     - |bluedroid_example|
   * - ESP-NimBLE
     - |max_nimble_connections|
     - |nimble_connection_num|
     - |nimble_example|

コントローラーの SDKconfig
^^^^^^^^^^^^^^^^^^^^^^^^^^

.. only:: esp32

   - ``CONFIG_BTDM_CTRL_BLE_MAX_CONN``

   設定項目 **BTDM_CTRL_BLE_MAX_CONN** は、コントローラーが同時に対応できる Bluetooth LE 接続数の上限を指定します。この値は、上の表で定めたホスト側の最大接続数と一致している必要があります。

.. only:: esp32c3 or esp32s3

   - ``CONFIG_BT_CTRL_BLE_MAX_ACT``

   設定項目 **BT_CTRL_BLE_MAX_ACT** は、コントローラーが同時に処理できる Bluetooth LE アクティビティ数の上限を定義します。Bluetooth LE の各アクティビティは 1 つのリソースを消費します。対象は次のとおりです。

   - 接続
   - アドバタイズ
   - スキャン
   - 周期同期

   したがって、このパラメータは次のように設定します。

   **最大接続数 + 必要なアドバタイズ、スキャン、周期同期のインスタンス数**

   **例:** ホストが最大 8 接続に対応し、アプリケーションがアドバタイズ 1 つとスキャン 1 つを同時に必要とする場合は、**BT_CTRL_BLE_MAX_ACT** を 10 （8 + 1 + 1）に設定します。

.. only:: not esp32 and not esp32c3 and not esp32s3

   - コントローラーに関する SDK の設定は不要です。

注意
----

1. 複数の接続に対応できるかは、アプリケーション全体のメモリ使用量に大きく依存します。マルチ接続の性能を高めるため、不要な機能は無効にすることを推奨します。

2. デバイスがペリフェラルとして動作する場合、接続の安定性と全体の性能は、セントラルデバイスと、交渉で決まった接続パラメータの影響を受けます。

.. only:: not esp32 and not esp32c3 and not esp32s3 and not esp32c2

   3. ESP-Bluedroid はメモリ使用量が比較的大きいため、同時に維持できる接続数は ESP-NimBLE より少なくなります。

   4. アプリケーションが上記の値より多くの同時接続を必要とする場合は、`カスタマーサポート <https://www.espressif.com/en/contact-us/sales-questions>`__ にお問い合わせください。

.. |bluedroid_enable_config| replace:: ``CONFIG_BT_MULTI_CONNECTION_ENBALE``
.. |bluedroid_connection_num| replace:: ``CONFIG_BT_ACL_CONNECTIONS``
.. |bluedroid_example| replace:: :example:`multi_conn <bluetooth/bluedroid/ble/ble_multi_conn>`
.. |nimble_connection_num| replace:: ``CONFIG_BT_NIMBLE_MAX_CONNECTIONS``
.. |nimble_example| replace:: :example:`multi_conn<bluetooth/nimble/ble_multi_conn>`

.. only:: esp32 or esp32c3 or esp32s3

   .. |max_bluedroid_connections| replace:: 9
   .. |max_nimble_connections| replace:: 9

.. only:: esp32c2

   .. |max_bluedroid_connections| replace:: 2
   .. |max_nimble_connections| replace:: 2

.. only:: esp32h2 or esp32h21

   .. |max_bluedroid_connections| replace:: 15
   .. |max_nimble_connections| replace:: 70

.. only:: esp32c6 or esp32c5 or esp32c61 or esp32h4 or esp32s31

   .. |max_bluedroid_connections| replace:: 50
   .. |max_nimble_connections| replace:: 70
