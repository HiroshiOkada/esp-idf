Bluetooth 共通
==================

:link_to_translation:`en:[English]`

例
------

    ターゲットごとの UART 経由の HCI コントローラ例は、UART 経由の HCI を提供するすべてのターゲットに対応する単一の例 :example:`bluetooth/hci/controller_hci_uart` に置き換わりました。

    .. list-table::
        :header-rows: 1
        :widths: 40 60

        * - 削除された例
          - 以前対象としていたターゲット
        * - ``examples/bluetooth/hci/controller_hci_uart_esp32``
          - ESP32
        * - ``examples/bluetooth/hci/controller_hci_uart_esp32c3_and_esp32s3``
          - ESP32-C3、ESP32-S3
        * - ``examples/bluetooth/nimble/hci``
          - ESP32-C2、ESP32-C5、ESP32-C6、ESP32-C61、ESP32-H2、ESP32-H21、ESP32-H4、ESP32-S31

    削除された各ディレクトリには、新しい例を指す ``README.md`` だけが残っています。ターゲットは ``idf.py set-target <target>`` で選んでください。HCI UART のピン、ボーレート、ハードウェアフロー制御の設定は、削除された例が使っていた値を既定とするため、配線を変える必要はありません。

    統合された例は、HCI UART トランスポートを Bluetooth コントローラが提供することに依存しています。そのため、削除された例から派生したアプリケーションは、それに合わせて更新する必要があります。

    .. only:: esp32

        HCI UART のピンは、アプリケーションではなくコントローラが割り当てるようになりました。新しいオプション ``CONFIG_BTDM_CTRL_HCI_UART_INIT_BY_CONTROLLER`` により、:cpp:func:`esp_bt_controller_init` は HCI UART と UHCI のバスクロックを有効にし、``CONFIG_BTDM_CTRL_HCI_UART_TX_PIN`` と ``CONFIG_BTDM_CTRL_HCI_UART_RX_PIN`` を適用します。``CONFIG_BTDM_CTRL_HCI_UART_FLOW_CTRL_EN`` が有効なときは、``CONFIG_BTDM_CTRL_HCI_UART_RTS_PIN`` と ``CONFIG_BTDM_CTRL_HCI_UART_CTS_PIN`` も適用します。

        ``controller_hci_uart_esp32`` から派生したアプリケーションは、以前は :cpp:func:`esp_bt_controller_init` を呼ぶ前に、``uart_ll_enable_bus_clock()``、``uhci_ll_enable_bus_clock()``、``uart_set_pin()`` を使って、これらのクロックを有効にし、UART ピンを自ら設定していました。このコードを削除し、代わりに ``CONFIG_BTDM_CTRL_HCI_UART_INIT_BY_CONTROLLER`` を有効にしてください。アプリケーションが HCI UART を自ら管理する必要がある場合は、このオプションを無効のままにしてください。オプションを有効にすると、コントローラはアプリケーションが設定した HCI UART ピンを上書きします。

    .. only:: esp32c3 or esp32s3

        UHCI ベースの HCI UART トランスポートは、アプリケーションではなくコントローラが提供するようになりました。新しいオプション ``CONFIG_BT_CTRL_HCI_UART_INIT_BY_CONTROLLER`` により、:cpp:func:`esp_bt_controller_init` はトランスポートを組み込み、``HCI UART(H4) Options`` メニューで設定した内容を使って ``esp_bt_controller_config_t::hci_tl_funcs`` を埋めます。これには ``CONFIG_BT_CTRL_HCI_UART_PORT``、``CONFIG_BT_CTRL_HCI_UART_BAUDRATE``、``CONFIG_BT_CTRL_HCI_UART_FLOW_CTRL_EN``、および TX、RX、RTS、CTS ピンが含まれます。

        ``controller_hci_uart_esp32c3_and_esp32s3`` から派生したアプリケーションは、以前は自らのソースファイルで LL とレジスタアクセスを使って、このトランスポートを実装していました。このコードを削除し、代わりに ``CONFIG_BT_CTRL_HCI_UART_INIT_BY_CONTROLLER`` を有効にしてください。

        ``CONFIG_BT_CTRL_HCI_MODE_UART_H4`` を選んだとき、:cpp:func:`esp_bt_controller_init` は、``esp_bt_controller_config_t::hci_tl_funcs`` が渡されるか、``CONFIG_BT_CTRL_HCI_UART_INIT_BY_CONTROLLER`` が有効である必要があります。そうでなければ、トランスポートがないことを報告し、``ESP_ERR_INVALID_ARG`` を返します。

        ダイレクトテストモードでは、``CONFIG_BT_CTRL_HCI_UART_DTM_MODE`` がハードウェアフロー制御なしで HCI UART を設定します。:component_file:`/bt/include/esp32c3/include/esp_bt.h` で宣言された新しい関数 ``esp_bt_hci_uart_reconfig_pin()`` を使うと、実行時に TX ピンと RX ピンを変更できます。

    .. only:: SOC_ESP_NIMBLE_CONTROLLER

        HCI UART トランスポートは変わっておらず、例の場所だけが変わりました。新しい例は Bluetooth コントローラだけを起動し、NimBLE ホストには依存しません。そのため ``examples/bluetooth/nimble/`` ではなく ``examples/bluetooth/hci/`` に置かれています。

        削除された例にあった DTM の設定コマンドは、新しい例のコンソールが提供し、``CONFIG_EXAMPLE_BLE_DTM_CONFIGURATION_COMMAND`` で有効にします。
