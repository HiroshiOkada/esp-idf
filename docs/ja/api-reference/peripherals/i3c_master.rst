I3C マスターインターフェース
============================

:link_to_translation:`en:[English]`

{IDF_TARGET_I3C_INTERNAL_PULLUP_PIN:default="Not updated!", esp32p4="GPIO32/GPIO33"}

本ドキュメントでは、ESP-IDF の I3C マスタードライバーの機能を説明します。目次は次のとおりです。

.. contents::
    :local:
    :depth: 2

概要
====

I3C はシリアル同期式の半二重通信プロトコルで、I2C プロトコルの拡張版です。I2C との互換性をおおむね維持しつつ、I3C はより高い速度、低消費電力、豊富な機能を提供します。

I3C のハードウェア関連情報は、I3C テクニカルリファレンスマニュアルを参照してください。

I3C プロトコルの主な機能は次のとおりです。

- **I2C との後方互換**: I3C バスは I2C デバイスと I3C デバイスを同時にサポートできます
- ** より高い速度**: I3C は最大 12.5 MHz、I2C は最大 1 MHz に達できます
- ** 静的アドレス割り当て**: SETDASA 手順により静的アドレスに基づいて動的アドレスを手動割り当てします
- ** 動的アドレス割り当て**: ENTDAA 手順により動的アドレスを自動割り当てし、アドレス競合を避けます
- ** インバンド割り込み（IBI）**: 追加の割り込み線なしに、スレーブデバイスが I3C バス経由で割り込み要求を送れます
- ** 共通コマンドコード（CCC）**: バス管理とデバイス設定のためのブロードキャストおよびダイレクト CCC コマンドをサポートします

.. important::

    1. I2C デバイスと併用する場合、I3C バスに接続する I2C デバイスはクロックストレッチを** サポートまたは有効にしてはいけません**。I2C スレーブがクロックをストレッチすると、ハードウェア状態機械がハングします。
    2. I3C の周波数は回路設計とタイミング調整に依存します。使用中の I3C デバイスのマニュアルを参照してください。
    3. 一部の I3C スレーブデバイスは応答機構（ACK/NACK）に厳しいタイミング要件があります。使用中の I3C スレーブデバイスのマニュアルを参照してください。

クイックスタート
================

本節では I3C マスタードライバーの使い方を素早く案内します。バスの作成、デバイスの追加、データ転送の方法を示します。一般的な利用フローは次のとおりです。

.. blockdiag::
    :scale: 100%
    :caption: I3C ドライバーの一般的な利用フロー（画像をクリックすると原寸表示）
    :align: center

    blockdiag {
        default_fontsize = 14;
        node_width = 250;
        node_height = 80;
        class emphasis [color = pink, style = dashed];

        create_bus [label="Create I3C Bus\n(i3c_new_master_bus)"];
        add_device [label="Add Device\n(add_i2c_device / \nadd_i3c_static_device / \nscan_devices_by_entdaa)"];
        transfer [label="Data Transfer\n(transmit / receive / \ntransmit_receive)", class="emphasis"];
        cleanup [label="Remove Device and Bus\n(rm_device / del_master_bus)"];

        create_bus -> add_device -> transfer -> cleanup;
    }

I3C バスの作成
--------------

I3C マスターバスはドライバー内で :cpp:type:`i3c_master_bus_handle_t` として表されます。ドライバーは内部で複数バスを管理できるリソースプールを維持し、要求時に空いているバスポートを割り当てます。

.. figure:: ../../../_static/diagrams/i3c/i3c_bus_structure.svg
    :align: center
    :alt: I3C バス構成

    I3C バス構成

I3C バスインスタンスを作成するときは、:cpp:type:`i3c_master_bus_config_t` で GPIO ピン、クロック源、周波数などのパラメータを設定します。これらのパラメータがバスの動作を決めます。次のコードは基本的な I3C バスの作成方法を示します。

.. code:: c

    #include "driver/i3c_master.h"

    i3c_master_bus_config_t i3c_mst_config = {
        .sda_io_num = I3C_MASTER_SDA_IO,                    // GPIO number for SDA signal line
        .scl_io_num = I3C_MASTER_SCL_IO,                    // GPIO number for SCL signal line
        .i3c_scl_freq_hz_od = 600 * 1000,                   // SCL clock frequency in Open-Drain mode, please refer to device manual for appropriate values
        .i3c_scl_freq_hz_pp = 2 * 1000 * 1000,              // SCL clock frequency in Push-Pull mode, please refer to device manual for appropriate values
        .i3c_sda_od_hold_time_ns = 25,                      // Hold time of SDA after SCL falling edge in Open-Drain mode (nanoseconds), recommended to set to 25, please refer to device manual for appropriate values
        .i3c_sda_pp_hold_time_ns = 0,                       // Hold time of SDA after SCL falling edge in Push-Pull mode (nanoseconds), default is 0, please refer to device manual for appropriate values
        .entdaa_device_num = 0,                             // Maximum number of devices allowed to be dynamically discovered through ENTDAA, range from [0x0, 0x7F], 0x0 means dynamic device discovery is not used
    };

    i3c_master_bus_handle_t bus_handle;
    ESP_ERROR_CHECK(i3c_new_master_bus(&i3c_mst_config, &bus_handle));

.. note::

    I3C プロトコルでは、アドレスフェーズとデータ転送フェーズの間で、各転送中にオープンドレインとプッシュプルモードを自動切り替えする必要があります。ESP32-P4 では、{IDF_TARGET_I3C_INTERNAL_PULLUP_PIN} のみが内部プルアップスイッチの自動開閉と、内部プルアップ抵抗値のユーザー調整をサポートします。他の GPIO を使う場合、内部プルアップが不十分なことがあり、外部プルアップ抵抗の追加を推奨します。ただしプッシュプルモードではこのプルアップを解除できず、追加の消費電力が増えることがあります。

レガシー I2C デバイスの追加と駆動
---------------------------------

.. figure:: ../../../_static/diagrams/i3c/i3c_i2c_write.svg
    :align: center
    :alt: レガシー I2C デバイスへの書き込み

    レガシー I2C デバイスへの書き込み

.. figure:: ../../../_static/diagrams/i3c/i3c_i2c_read.svg
    :align: center
    :alt: レガシー I2C デバイスからの読み取り

    レガシー I2C デバイスからの読み取り

I3C バスはレガシー I2C デバイスとの互換をサポートします。EEPROM やセンサーなどのレガシー I2C デバイスを I3C バスに接続する場合、I3C 通信中に I2C スレーブがクロックストレッチを**行ってはいけない** 点に注意してください。具体的な手順は次のとおりです。

.. code:: c

    // 1. Create I3C bus (refer to the code above)
    i3c_master_bus_handle_t bus_handle;
    ESP_ERROR_CHECK(i3c_new_master_bus(&i3c_mst_config, &bus_handle));

    // 2. Add I2C device
    i3c_device_i2c_config_t i2c_dev_cfg = {
        .device_address = 0x50,        // 7-bit address of I2C device
        .scl_freq_hz = 100 * 1000,     // Clock frequency of I2C device (100 kHz)
    };
    i3c_master_i2c_device_handle_t i2c_dev_handle;
    ESP_ERROR_CHECK(i3c_master_bus_add_i2c_device(bus_handle, &i2c_dev_cfg, &i2c_dev_handle));

    // 3. Write data to I2C device
    uint8_t write_data[10] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A};
    ESP_ERROR_CHECK(i3c_master_i2c_device_transmit(i2c_dev_handle, write_data, sizeof(write_data), -1)); // -1 means infinite timeout

    // 4. Read data from I2C device
    uint8_t read_data[10] = {0};
    ESP_ERROR_CHECK(i3c_master_i2c_device_receive(i2c_dev_handle, read_data, sizeof(read_data), -1));

    // 5. Write-read combined transaction (write register address first, then read data, no STOP in between)
    uint8_t reg_addr = 0x00;
    uint8_t read_buffer[5] = {0};
    ESP_ERROR_CHECK(i3c_master_i2c_device_transmit_receive(i2c_dev_handle, &reg_addr, 1, read_buffer, sizeof(read_buffer), -1));

    // 6. Clean up resources
    ESP_ERROR_CHECK(i3c_master_bus_rm_i2c_device(i2c_dev_handle));
    ESP_ERROR_CHECK(i3c_del_master_bus(bus_handle));

このシナリオでは次を行います。

1. :cpp:func:`i3c_new_master_bus` で I3C バスインスタンスを作成しました
2. :cpp:func:`i3c_master_bus_add_i2c_device` で I2C デバイスを追加しました。デバイスの静的アドレスとクロック周波数の指定が必要です
3. :cpp:func:`i3c_master_i2c_device_transmit` でデータを書き込みました。既定ではブロッキングモードです。非ブロッキングは :ref:`dma-support` を参照してください。他の転送関数も同様です
4. :cpp:func:`i3c_master_i2c_device_receive` でデータを読み取りました
5. :cpp:func:`i3c_master_i2c_device_transmit_receive` で書き読み複合トランザクションを実行しました（先にレジスタアドレスを書き、その後データを読み、間に STOP なしで、よく使われるパターンです）
6. 最後にリソースを解放しました

SETDASA による I3C デバイスの追加と駆動
---------------------------------------

I3C 転送中に起こりうる具体的な動作については、標準 I3C プロトコルを参照してください。次の図は、本ドキュメント内の I3C 転送図を理解するための I3C 転送の挙動を簡潔に説明します。

.. figure:: ../../../_static/diagrams/i3c/i3c_icon.svg
    :align: center
    :alt: I3C 転送の凡例

    I3C 転送の凡例

I3C デバイスの静的アドレスが分かっている場合、SETDASA 方式でデバイスを追加できます。

.. figure:: ../../../_static/diagrams/i3c/i3c_setdasa.svg
    :align: center
    :alt: I3C ダイレクト動的アドレス割り当て

    I3C ダイレクト動的アドレス割り当て

.. code:: c

    // 1. Create I3C bus
    i3c_master_bus_handle_t bus_handle;
    ESP_ERROR_CHECK(i3c_new_master_bus(&i3c_mst_config, &bus_handle));

    // 2. Add I3C device (using SETDASA)
    i3c_device_i3c_config_t i3c_dev_cfg = {
        .dynamic_addr = 0x08,          // Dynamic address assigned to the device, can be any value except reserved addresses in the I3C protocol, or can be obtained through `i3c_master_get_valid_address_slot` to get an available dynamic address
        .static_addr = 0x74,            // Static address of the device (obtained from device manual)
    };
    i3c_master_i3c_device_handle_t i3c_dev_handle;
    ESP_ERROR_CHECK(i3c_master_bus_add_i3c_static_device(bus_handle, &i3c_dev_cfg, &i3c_dev_handle));

    // 3. Write data to I3C device
    uint8_t write_data[100] = {0};
    ESP_ERROR_CHECK(i3c_master_i3c_device_transmit(i3c_dev_handle, write_data, sizeof(write_data), -1));

    // 4. Read data from I3C device
    uint8_t read_data[100] = {0};
    ESP_ERROR_CHECK(i3c_master_i3c_device_receive(i3c_dev_handle, read_data, sizeof(read_data), -1));

    // 5. Write-read combined transaction
    uint8_t reg_addr = 0x12;
    uint8_t read_buffer[10] = {0};
    ESP_ERROR_CHECK(i3c_master_i3c_device_transmit_receive(i3c_dev_handle, &reg_addr, 1, read_buffer, sizeof(read_buffer), -1));

    // 6. Clean up resources
    ESP_ERROR_CHECK(i3c_master_bus_rm_i3c_device(i3c_dev_handle));
    ESP_ERROR_CHECK(i3c_del_master_bus(bus_handle));

このシナリオでは次のとおりです。

1. :cpp:func:`i3c_master_bus_add_i3c_static_device` で I3C デバイスを追加します
2. デバイスの静的アドレス（デバイスマニュアルから取得）と割り当てる動的アドレスを指定する必要があります
3. ドライバーは SETDASA 手順を自動実行して動的アドレスを割り当てます。アドレス競合があると ``ESP_ERR_INVALID_STATE`` を返します
4. その後、:cpp:func:`i3c_master_i3c_device_transmit`、:cpp:func:`i3c_master_i3c_device_receive`、:cpp:func:`i3c_master_i3c_device_transmit_receive` で動的アドレスを使ってデータ転送できます。既定ではブロッキングモードです。非ブロッキングは :ref:`dma-support` を参照してください。他の転送関数も同様です
5. 最後にリソースを解放します

ENTDAA による I3C デバイスの追加と駆動
--------------------------------------

バス上の I3C デバイスが不明な場合、またはシステムに自動発見とアドレス割り当てをさせたい場合は、ENTDAA 方式を使えます。

.. figure:: ../../../_static/diagrams/i3c/i3c_entdaa.svg
    :align: center
    :alt: I3C 自動動的アドレス割り当て

    I3C 自動動的アドレス割り当て

.. code:: c

    // 1. Create I3C bus (need to set entdaa_device_num)
    i3c_master_bus_config_t i3c_mst_config = {
        // ... other configurations ...
        .entdaa_device_num = 5,        // Maximum number of devices that can be dynamically discovered by the driver
    };
    i3c_master_bus_handle_t bus_handle;
    ESP_ERROR_CHECK(i3c_new_master_bus(&i3c_mst_config, &bus_handle));

    // 2. Scan I3C devices on the bus
    i3c_master_i3c_device_table_handle_t table_handle = NULL;
    ESP_ERROR_CHECK(i3c_master_scan_devices_by_entdaa(bus_handle, &table_handle));

    // 3. Get the number of discovered devices
    size_t device_count = 0;
    ESP_ERROR_CHECK(i3c_master_get_device_count(table_handle, &device_count));
    printf("Found %zu I3C devices\n", device_count);

    // 4. Iterate through all devices and get device information
    i3c_master_i3c_device_handle_t dev = NULL;
    for (size_t i = 0; i < device_count; i++) {
        i3c_master_i3c_device_handle_t dev_handle = NULL;
        ESP_ERROR_CHECK(i3c_master_get_device_handle(table_handle, i, &dev_handle));

        // Get device information
        i3c_device_information_t info;
        ESP_ERROR_CHECK(i3c_master_i3c_device_get_info(dev_handle, &info));
        printf("Device %d: Dynamic Addr=0x%02X, BCR=0x%02X, DCR=0x%02X, PID=0x%016llX\n",
               i, info.dynamic_addr, info.bcr, info.dcr, info.pid);

        if (info.pid == /* Device PID, obtained from device manual */) {
            dev = dev_handle;
            break;
        }
    }
    // Release device handle table, call when no longer needed
    ESP_ERROR_CHECK(i3c_master_free_device_handle_table(table_handle));

    // 5. Perform data transfer through transmit or receive
    ESP_ERROR_CHECK(i3c_master_i3c_device_transmit(dev, data, sizeof(data), -1));
    ESP_ERROR_CHECK(i3c_master_i3c_device_receive(dev, data, sizeof(data), -1));

このシナリオでは次のとおりです。

1. バス作成時に ``entdaa_device_num`` を設定します。これは発見されるデバイス数の期待値です
2. :cpp:func:`i3c_master_scan_devices_by_entdaa` でバス上のすべての I3C デバイスをスキャンします
3. システムは各デバイスに動的アドレスを自動割り当てします
4. :cpp:func:`i3c_master_get_device_count` でデバイス数を取得できます
5. :cpp:func:`i3c_master_get_device_handle` で各デバイスのハンドルを取得します
6. :cpp:func:`i3c_master_i3c_device_get_info` で詳細情報（動的アドレス、BCR、DCR、PID）を取得します
7. 取得した情報に基づき、:cpp:func:`i3c_master_i3c_device_transmit` または :cpp:func:`i3c_master_i3c_device_receive` でデータ転送します

.. note::

    :cpp:func:`i3c_master_scan_devices_by_entdaa` はスレッドセーフで、2 つのスレッドが同時にアドレッシングすることはありません。プロトコル上、:cpp:func:`i3c_master_scan_devices_by_entdaa` によりスレーブがアドレス指定され発見されると、2 回目のアドレッシングには応答できなくなります。したがって、異なるスレッドでのアドレッシングによるアドレス変更は起こりません。本インターフェースは初期化後の新規デバイス追加をサポートします。再スキャンするには、CCC 機構で I3C バス上のアドレスをリセットするか、電源サイクルでバス上のアドレス情報をクリアしてください。

共通コマンドコード（CCC）転送
------------------------------

I3C プロトコルは共通コマンドコード（CCC）でバス管理とデバイス設定を行います。:cpp:func:`i3c_master_transfer_ccc` で CCC コマンドを送れます。

CCC 転送はブロードキャスト（全デバイス宛）またはダイレクト（特定デバイス宛）にできます。

.. figure:: ../../../_static/diagrams/i3c/i3c_broadcast_ccc.svg
    :align: center
    :alt: I3C ブロードキャストコマンド

    I3C ブロードキャストコマンド

.. figure:: ../../../_static/diagrams/i3c/i3c_direct_ccc.svg
    :align: center
    :alt: I3C ダイレクトコマンド

    I3C ダイレクトコマンド

.. code:: c

    // Broadcast CCC command example: Send RSTDAA (Reset All Dynamic Addresses)
    i3c_master_ccc_transfer_config_t ccc_trans = {
        .ccc_command = I3C_CCC_RSTDAA,
        .direction = I3C_MASTER_TRANSFER_DIRECTION_WRITE,
        .device_address = 0,  // Broadcast command, this field is ignored
        .data = NULL,
        .data_size = 0,
    };
    ESP_ERROR_CHECK(i3c_master_transfer_ccc(bus_handle, &ccc_trans));

    // Direct CCC command example: Read device's GETPID (Get Device ID)
    uint8_t pid_data[6] = {0};
    ccc_trans = (i3c_master_ccc_transfer_config_t) {
        .ccc_command = I3C_CCC_GETPID,
        .direction = I3C_MASTER_TRANSFER_DIRECTION_READ,
        .device_address = 0x08,  // Target device address, which is the dynamic address
        .data = pid_data,
        .data_size = sizeof(pid_data),
    };
    ESP_ERROR_CHECK(i3c_master_transfer_ccc(bus_handle, &ccc_trans));

.. note::

    :cpp:func:`i3c_master_transfer_ccc` は常にブロッキングで、DMA や非同期設定の影響を受けません。CCC コマンドの具体形式は I3C プロトコルを確認する必要があり、:cpp:member:`i3c_master_ccc_transfer_config_t::direction` に ``I3C_MASTER_TRANSFER_DIRECTION_READ`` または ``I3C_MASTER_TRANSFER_DIRECTION_WRITE`` を、コマンド送信または値取得の形式に応じて :cpp:member:`i3c_master_ccc_transfer_config_t::data` と :cpp:member:`i3c_master_ccc_transfer_config_t::data_size` を設定してください。

リソースのクリーンアップ
------------------------

以前インストールした I3C バスまたはデバイスが不要になったら、:cpp:func:`i3c_master_bus_rm_i3c_device` または :cpp:func:`i3c_master_bus_rm_i2c_device` でデバイスを削除し、続けて :cpp:func:`i3c_del_master_bus` でリソースを回収して基盤ハードウェアを解放します。

.. code:: c

    ESP_ERROR_CHECK(i3c_master_bus_rm_i3c_device(i3c_dev_handle));
    ESP_ERROR_CHECK(i3c_del_master_bus(bus_handle));

高度な機能
==========

クロック源とタイミングパラメータの微調整
----------------------------------------

クロック源の選択
^^^^^^^^^^^^^^^^

I3C バスのクロック源は :cpp:member:`i3c_master_bus_config_t::clock_source` で選択できます。

.. code:: c

    i3c_master_bus_config_t i3c_mst_config = {
        // ... other configurations ...
        .clock_source = I3C_MASTER_CLK_SRC_DEFAULT, // Default clock source
    };

.. note::

    I3C のプッシュプル出力周波数が 3 MHz を超える場合、クロック源を :cpp:enumerator:`i3c_master_clock_source_t::I3C_MASTER_CLK_SRC_PLL_F120M` または :cpp:enumerator:`i3c_master_clock_source_t::I3C_MASTER_CLK_SRC_PLL_F160M` に設定してください。

I3C ドライバーは豊富なタイミングパラメータ設定を提供します。実際のハードウェアに応じてこれらを調整し、性能を最適化したりタイミング問題を解決できます。

デューティサイクルとホールド時間
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

一部の I3C スレーブデバイスは応答機構（ACK/NACK）に厳しいタイミング要件があります。SCL 波形のデューティサイクルや SDA ホールド時間などです。次の設定項目でこれらのパラメータを設定できます。

.. code:: c

    i3c_master_bus_config_t i3c_mst_config = {
        // ... other configurations ...
        .i3c_scl_pp_duty_cycle = 0.5,          // Push-Pull mode duty cycle, usually 0.5 (default value 0 also means 0.5)
        .i3c_scl_od_duty_cycle = 0.5,          // Open-Drain mode duty cycle, usually 0.5 (default value 0 also means 0.5)
        .i3c_sda_od_hold_time_ns = 25,          // Open-Drain mode hold time, default 25 ns
        .i3c_sda_pp_hold_time_ns = 0,           // Push-Pull mode hold time, default 0 ns
    };

これらのパラメータの具体値は、デバイスマニュアルと実機テストに基づいて決める必要があります。

イベントコールバック
--------------------

I3C ドライバーはイベントコールバック機構をサポートし、転送完了時や IBI 割り込み受信時にアプリケーションへ通知できます。

I3C コントローラが送受信完了などのイベントを生成すると、割り込みで CPU に通知されます。特定イベント発生時に関数を呼びたい場合は、I3C および I2C スレーブ向けにそれぞれ :cpp:func:`i3c_master_i3c_device_register_event_callbacks` と :cpp:func:`i3c_master_i2c_device_register_event_callbacks` を呼び、I3C ドライバーの割り込みサービスルーチン（ISR）にイベントコールバックを登録できます。コールバックは ISR 内で呼ばれるため、ブロックする操作を含めてはいけません。呼び出す API のサフィックスを確認し、ISR サフィックス付き FreeRTOS API だけを関数内で呼んでください。コールバック関数は、より高優先度のタスクのブロック解除があったかどうかを示すブール戻り値を持ちます。

I2C スレーブのイベントコールバックは ``i3c_master_i2c_event_callbacks_t`` を参照してください。

    * :cpp:member:`i3c_master_i2c_event_callbacks_t::on_trans_done` にマスター「転送完了」イベントのコールバックを設定できます。関数プロトタイプは :cpp:type:`i3c_master_i2c_callback_t` で宣言されています。本コールバックは、I2C スレーブデバイスで DMA が有効かつ非同期転送を使う場合にのみ使用できます。詳細は :ref:`dma-support` を参照してください。

I3C スレーブのイベントコールバックは ``i3c_master_i3c_event_callbacks_t`` を参照してください。

    * :cpp:member:`i3c_master_i3c_event_callbacks_t::on_trans_done` にマスター「転送完了」イベントのコールバックを設定できます。関数プロトタイプは :cpp:type:`i3c_master_i3c_callback_t` で宣言されています。本コールバックは、I3C スレーブデバイスで DMA が有効かつ非同期転送を使う場合にのみ使用できます。詳細は :ref:`dma-support` を参照してください。

    * :cpp:member:`i3c_master_i3c_event_callbacks_t::on_ibi` に IBI イベントのコールバックを設定できます。関数プロトタイプは :cpp:type:`i3c_master_ibi_callback_t` で宣言されています。IBI イベントの詳細は :ref:`in-band-interrupt` を参照してください。

.. note::

    コールバック関数は ISR コンテキストで実行されるため、次に従ってください。

    - ブロックする操作は実行できません
    - ISR サフィックス付き FreeRTOS API のみ呼び出せます
    - ``CONFIG_I3C_MASTER_ISR_CACHE_SAFE`` が有効な場合、コールバック関数は IRAM に配置する必要があります

.. _in-band-interrupt:

インバンド割り込み（IBI）
-------------------------

I3C プロトコルはインバンド割り込み（IBI）をサポートし、スレーブデバイスが追加の割り込み線なしに I3C バス経由で割り込み要求を送れます。

IBI の設定
^^^^^^^^^^

I3C バス設定構造体 :cpp:type:`i3c_master_bus_config_t` には IBI 関連のグローバル設定項目があります。

- :cpp:member:`i3c_master_bus_config_t::ibi_rstart_trans_en` は IBI 時の再スタートトランザクションを有効にします。I3C コントローラは IBI 完了後、IBI で中断されたコマンドの実行を続けます。バスアイドル中に IBI が発生し、I3C 転送タスクが空でない場合、コントローラはそのタスクの実行を続けます。IBI が I3C コントローラ転送と競合してアービトレーションに勝った場合、中断されたタスクは IBI 処理完了後に実行を続けます。
- :cpp:member:`i3c_master_bus_config_t::ibi_silent_sir_rejected` を 0 に書き込むと、スレーブ割り込み要求（SIR）が拒否されたときにアプリケーション層へ通知しません。1 にすると、IBI ステータスは IBI FIFO に書き込まれ、アプリケーション層に通知されます。
- :cpp:member:`i3c_master_bus_config_t::ibi_no_auto_disable` を設定すると、コントローラがインバンド割り込みを NACK した後に IBI を自動無効化せず、インバンド割り込みを有効のままにします。

:cpp:func:`i3c_master_i3c_device_ibi_config` で特定デバイスの IBI を設定できます。

.. code:: c

    i3c_ibi_config_t ibi_cfg = {
        .enable_ibi = true,
        .enable_ibi_payload = true,  // Allow IBI to carry payload
    };
    ESP_ERROR_CHECK(i3c_master_i3c_device_ibi_config(dev_handle, &ibi_cfg));

IBI イベントの処理
^^^^^^^^^^^^^^^^^^

IBI イベントの詳細情報は、コールバックから :cpp:type:`i3c_master_ibi_info_t` 経由で提供されます。

:cpp:member:`i3c_master_ibi_info_t::ibi_id` は IBI の生識別子で、通常はスレーブの動的アドレスから符号化されます。生値、すなわち動的アドレス + 読み書きビットです。:cpp:member:`i3c_master_ibi_info_t::ibi_sts` はコントローラが報告する IBI ステータスフィールドです。:cpp:member:`i3c_master_ibi_info_t::data_length` はペイロードバッファ :cpp:member:`i3c_master_ibi_info_t::ibi_data` 内の有効バイト数です。:cpp:member:`i3c_master_ibi_info_t::ibi_data` は IBI に関連するオプションのペイロードバイトです。有効なのは先頭 :cpp:member:`i3c_master_ibi_info_t::data_length` バイトのみです。

.. code:: c

    static bool i3c_ibi_callback(i3c_master_i3c_device_handle_t dev_handle, const i3c_master_ibi_info_t *ibi_info, void *user_ctx)
    {
        // Can copy IBI event data to user-provided context and do further processing in task
        // i3c_master_ibi_info_t is a user-defined structure, here including ibi_id and ibi_data_len, members can be added or removed according to actual needs
        i3c_master_ibi_info_t evt = {
            .ibi_id = ibi_info->ibi_id,
            .ibi_data_len = ibi_info->data_length,
        };

        return false;
    }

    i3c_master_i3c_event_callbacks_t cbs = {
        .on_ibi = i3c_ibi_callback,
    };
    ESP_ERROR_CHECK(i3c_master_i3c_device_register_event_callbacks(dev_handle, &cbs, NULL));

.. _dma-support:

DMA と非同期転送
----------------

I3C ドライバーは大容量データ転送用の DMA と非同期転送をサポートし、転送効率を上げ CPU 使用率を下げられます。

DMA の有効化
^^^^^^^^^^^^

:cpp:func:`i3c_master_bus_decorate_dma` でバスに DMA を設定できます。

.. code:: c

    i3c_master_dma_config_t dma_config = {
        .max_transfer_size = 4096,  // Maximum transfer size (bytes)
        .dma_burst_size = 16,       // DMA burst size (bytes)
    };
    ESP_ERROR_CHECK(i3c_master_bus_decorate_dma(bus_handle, &dma_config));

非同期転送の有効化
^^^^^^^^^^^^^^^^^^

DMA が有効なら、さらに非同期転送を有効にして性能を上げられます。

.. code:: c

    i3c_master_bus_config_t i3c_mst_config = {
        // ... other configurations ...
        .trans_queue_depth = 5,  // Set the depth of internal transfer queue
        .flags = {
            .enable_async_trans = 1,  // Enable asynchronous transfer
        }
    };

このとき、I3C マスター転送関数は呼び出し後すぐに戻ります。各転送完了時に :cpp:member:`i3c_master_i3c_event_callbacks_t::on_trans_done` コールバックが呼ばれ、転送完了を示します。すべての転送完了を待つ必要がある場合は、:cpp:func:`i3c_master_bus_wait_all_done` で待機できます。

.. code:: c

    // Start multiple asynchronous transfers
    ESP_ERROR_CHECK(i3c_master_i3c_device_transmit(dev_handle1, data1, size1, -1));
    ESP_ERROR_CHECK(i3c_master_i3c_device_transmit(dev_handle2, data2, size2, -1));
    ESP_ERROR_CHECK(i3c_master_i3c_device_transmit(dev_handle3, data3, size3, -1));

    // Wait for all transfers to complete
    ESP_ERROR_CHECK(i3c_master_bus_wait_all_done(bus_handle, -1));

スレッドセーフ
--------------

I3C ドライバーの次の関数はスレッドセーフで、追加のロック保護なしに異なる RTOS タスクから呼び出せます。

ファクトリ関数:

- :cpp:func:`i3c_new_master_bus`
- :cpp:func:`i3c_del_master_bus`

I3C マスター操作関数（バス操作シグナルによりスレッドセーフを保証）:

- :cpp:func:`i3c_master_bus_add_i3c_static_device`
- :cpp:func:`i3c_master_bus_rm_i3c_device`
- :cpp:func:`i3c_master_i3c_device_transmit`
- :cpp:func:`i3c_master_i3c_device_receive`
- :cpp:func:`i3c_master_i3c_device_transmit_receive`
- :cpp:func:`i3c_master_i2c_device_transmit`
- :cpp:func:`i3c_master_i2c_device_receive`
- :cpp:func:`i3c_master_i2c_device_transmit_receive`
- :cpp:func:`i3c_master_transfer_ccc`

キャッシュセーフ
----------------

既定では、キャッシュが無効（SPI フラッシュ書き込み中など）のとき、I3C 割り込みは遅延し、イベントコールバックがタイムリーに実行できず、リアルタイムアプリケーションのシステム応答に影響します。

Kconfig オプション ``CONFIG_I3C_MASTER_ISR_CACHE_SAFE`` を有効にすると回避できます。有効化後は次のとおりです。

1. キャッシュ無効時も割り込みは動作し続けます
2. ISR が使うすべての関数は IRAM に配置されます
3. ドライバーオブジェクトは DRAM に配置されます（誤って PSRAM にマップされるのを防ぐため）

本オプションはキャッシュ無効時の割り込み動作を保証しますが、より多くの IRAM を消費します。

.. note::

    本オプション有効時、キャッシュ無効中も ISR コールバックは動作し続けます。したがって、コールバックとそのコンテキストも IRAM セーフであることを保証してください。同時に、データ転送バッファも DRAM に配置する必要があります。

低消費電力について
------------------

電源管理で ``CONFIG_PM_ENABLE`` が有効な場合、システムはスリープモードに入る前にクロック源を調整または無効にすることがあり、I3C 転送エラーの原因になります。

これを防ぐため、I3C ドライバーは内部で電源管理ロックを作成します。転送関数呼び出し後、このロックが作動し、システムがスリープに入らずタイマーが正しく動作し続けます。転送完了後、ドライバーは自動でロックを解放し、システムはスリープに入れます。

Kconfig オプション
------------------

I3C ドライバーの設定に使える Kconfig オプションは次のとおりです。

- ``CONFIG_I3C_MASTER_ISR_CACHE_SAFE``: キャッシュ無効時（SPI フラッシュ書き込み中など）も I3C 割り込みが正しく動作するようにします
- ``CONFIG_I3C_MASTER_ISR_HANDLER_IN_IRAM``: I3C マスター ISR ハンドラーを IRAM に配置し、性能を上げキャッシュミスを減らします
- ``CONFIG_I3C_MASTER_ENABLE_DEBUG_LOG``: I3C デバッグログを有効にします

リソース消費について
--------------------

:doc:`/api-guides/tools/idf-size` ツールで I3C ドライバーのコードとデータ消費を確認できます。次はテスト前提条件です（ESP32-P4 を例）。

- コンパイラ最適化レベルは ``-Os`` に設定し、コードサイズを最小化します。
- 既定ログレベルは ``ESP_LOG_INFO`` に設定し、デバッグ情報と性能のバランスを取ります。
- 次のドライバー最適化オプションは無効です。
    - ``CONFIG_I3C_MASTER_ISR_HANDLER_IN_IRAM`` - ISR ハンドラーは IRAM に配置しません。
    - ``CONFIG_I3C_MASTER_ISR_CACHE_SAFE`` - キャッシュセーフオプションは有効にしません。

**注: 以下のデータは厳密ではなく参考用です。チップモデルによって異なる場合があります。**

+------------------+------------+-------+------+-------+-------+------------+-------+------------+---------+
| Component Layer  | Total Size | DIRAM | .bss | .data | .text | Flash Code | .text | Flash Data | .rodata |
+==================+============+=======+======+=======+=======+============+=======+============+=========+
| hal              |         30 |     0 |    0 |     0 |     0 |         30 |    18 |          0 |      12 |
+------------------+------------+-------+------+-------+-------+------------+-------+------------+---------+
| driver           |       9249 |    12 |   12 |     0 |     0 |       9237 |  8666 |        571 |     571 |
+------------------+------------+-------+------+-------+-------+------------+-------+------------+---------+

アプリケーション例
==================

- :example:`peripherals/i3c/i3c_i2c_basic` は、I3C マスタードライバーを初期化し、I2C インターフェースで ICM42688 センサーからデータを読む基本的な手順を示します。

- :example:`peripherals/i3c/i3c_lsm6dscx` は、I3C マスターモードで接続した LSM6DSOX センサーからデータを読み書きする方法と、インバンド割り込み（IBI）イベント処理を示します。

API リファレンス
================

I3C ドライバー API
------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/i3c_master.html>`_

I3C ドライバー I2C スレーブ API
-------------------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/i3c_master.html>`_

I3C ドライバー型
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/i3c_master.html>`_

I3C HAL 型
----------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/i3c_master.html>`_
