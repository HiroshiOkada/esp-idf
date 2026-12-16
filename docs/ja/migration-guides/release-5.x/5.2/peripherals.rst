周辺機能
==========

:link_to_translation:`en:[English]`

.. only:: SOC_UART_SUPPORTED

    UART
    ------

    - :c:macro:`UART_FIFO_LEN` は非推奨です。代わりに :c:macro:`UART_HW_FIFO_LEN` を使ってください。

.. only:: SOC_I2C_SUPPORTED

    .. _migration_guide_i2c_driver_5_2:

    I2C
    -----

    I2C ドライバーは再設計されました（:doc:`I2C API リファレンス <../../../api-reference/peripherals/i2c>` を参照）。インターフェースを統一し、I2C ペリフェラルの用途を広げることが目的です。新しいドライバー API の使用を推奨しますが、レガシードライバーは従来のインクルードパス ``driver/i2c.h`` で引き続き利用できます。

    概念と使い方における主な破壊的変更は、次のとおりです。

    概念における主な変更
    ~~~~~~~~~~~~~~~~~~~~~~

    - ``i2c_config_t`` は I2C バスの設定に使われていましたが、マスターとスレーブのどちらを設定するのかは明確ではありませんでした。新しい設計では、マスターとスレーブの初期化が分かれており、``i2c_master_bus_config_t`` または ``i2c_slave_config_t`` を使えます。
    - ``i2c_mode_t`` は、I2C コントローラーがスレーブモードとマスターモードのどちらで動作するかを示すために使われていました。この列挙体は非推奨になりました。新しいドライバーでは、マスター用 API とスレーブ用 API が異なるため、モードを手動で設定する必要はなくなりました。
    - ``i2c_rw_t`` は、I2C マスターコントローラーが書き込みと読み出しのどちらを行うかを示すために使われていました。これは非推奨になりました。
    - ``i2c_addr_mode_t`` は ``i2c_addr_bit_len_t`` に改名されました。
    - 従来のドライバーでは、操作をコマンドリスト（動的または静的に作成）へ連結する必要がありました。新しいドライバーではこれを内部で処理するため、操作はサイズと空間の両面でより効率的になります。
    - ``I2C_SCLK_SRC_FLAG_FOR_NOMAL`` のような機能フラグは、レガシードライバーでクロックソースの選択に使われていました。新しいドライバーでは、クロックソースを直接選べます。

    使い方における主な変更
    ~~~~~~~~~~~~~~~~~~~~~~~~

    - I2C バスの初期化は、2 段階で行います。まず :cpp:func:`i2c_new_master_bus` でバスを初期化し、次に :cpp:func:`i2c_master_bus_add_device` で I2C デバイスを初期化します。
    - ``i2c_reset_tx_fifo`` と ``i2c_reset_rx_fifo`` は削除されました。ユーザーが FIFO をリセットする必要はないためです。バス全体は、``i2c_master_bus_reset`` を呼び出せば、引き続きリセットできます。
    - ``i2c_cmd_link_xxx`` 関数は削除されました。ユーザーが自分でコマンドを連結する必要はなくなりました。
    - ``i2c_master_write_to_device`` は ``i2c_master_transmit`` に改名されました。
    - ``i2c_master_read_from_device`` は ``i2c_master_receive`` に改名されました。
    - ``i2c_master_write_read_device`` は ``i2c_master_transmit_receive`` に改名されました。
    - ``i2c_slave_write_buffer`` は ``i2c_slave_transmit`` に改名されました。
    - ``i2c_slave_read_buffer`` は ``i2c_slave_receive`` に改名されました。
