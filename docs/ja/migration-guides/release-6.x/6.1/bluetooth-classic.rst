:orphan:

クラシック Bluetooth
========================

:link_to_translation:`en:[English]`

Bluedroid
-------------

    次の Bluedroid の Kconfig オプションが変わりました。

    - ``BT_ENC_KEY_SIZE_CTRL_ENABLED`` は非推奨であり、将来のリリースで削除されます。

        ホストは、コントローラが ``HCI_Read_Local_Supported_Commands`` で対応を報告したとき、標準の ``HCI_Set_Min_Encryption_Key_Size`` コマンドを使うようになりました。標準コマンドがサポートされないときのフォールバックとして、Espressif のベンダー固有コマンドを有効にする新しいオプション ``CONFIG_BT_CLASSIC_ENABLE_ENC_KEY_SIZE_CTRL_VSC`` が追加されました。

.. only:: SOC_ORCA_BREDR_CONTROLLER

    BR/EDR コントローラの機能設定
    ---------------------------------

    ESP32 とは異なり、ESP32-S31 は Orca BR/EDR Controller という新しい Bluetooth Classic のコントローラ方式を採用しています。新しい方式は、Kconfig で別の利用者向けオプションを提供します。

    次の点に注意してください。

    - コントローラのオプションは、**Component config** > **Bluetooth** > **Controller Options** > **BR/EDR Controller Options** （コンポーネント設定 > Bluetooth > コントローラのオプション > BR/EDR コントローラのオプション） にあります。ESP32 のオプションとは互換がありません。
    - 任意の LM/LMP 機能は、Kconfig で明示的に有効にする必要があります。無効にした機能は登録されず、関連する HCI コマンドは **不明な HCI コマンド** （Unknown HCI Command、``0x01``） を返します。
    - Kconfig オプションと LMP 機能および HCI コマンドの対応は、:doc:`../../../api-guides/classic-bt/esp-bredr-controller-kconfig` を参照してください。
