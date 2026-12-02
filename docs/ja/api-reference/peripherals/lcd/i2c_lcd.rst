I2C インターフェースの LCD
==========================

:link_to_translation:`en:[English]`

#. I2C バスを作成します。詳細は :doc:`I2C API ドキュメント </api-reference/peripherals/i2c>` を参照してください。

    .. code-block:: c

        i2c_master_bus_handle_t i2c_bus = NULL;
        i2c_master_bus_config_t bus_config = {
            .clk_source = I2C_CLK_SRC_DEFAULT,
            .glitch_ignore_cnt = 7,
            .i2c_port = I2C_BUS_PORT,
            .sda_io_num = EXAMPLE_PIN_NUM_SDA,
            .scl_io_num = EXAMPLE_PIN_NUM_SCL,
            .flags.enable_internal_pullup = true,
        };
        ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &i2c_bus));

#. I2C バスから LCD の IO デバイスハンドルを割り当てます。この手順では、次の情報を指定します。

    - :cpp:member:`esp_lcd_panel_io_i2c_config_t::dev_addr` は LCD コントローラチップの I2C デバイスアドレスを設定します。LCD ドライバーはこのアドレスでコントローラチップと通信します。
    - :cpp:member:`esp_lcd_panel_io_i2c_config_t::scl_speed_hz` は I2C クロック周波数（Hz）を設定します。値は LCD 仕様の推奨範囲を超えないようにしてください。
    - :cpp:member:`esp_lcd_panel_io_i2c_config_t::lcd_cmd_bits` と :cpp:member:`esp_lcd_panel_io_i2c_config_t::lcd_param_bits` は、LCD コントローラチップが認識するコマンドとパラメータのビット幅を設定します。チップ固有のため、事前に LCD 仕様を参照してください。
    - :cpp:member:`esp_lcd_panel_io_i2c_config_t::transaction_timeout_ms` は、下層の各 I2C 転送のタイムアウト（ミリ秒）を設定します。``0`` または ``-1`` は無期限待ちです。正の値を指定すると、タイムアウト時にパネル IO 呼び出しは ``ESP_ERR_TIMEOUT`` を返します。バス共有やスレーブがバスをハングさせうる場合に有用です。

    .. code-block:: c

        esp_lcd_panel_io_handle_t io_handle = NULL;
        esp_lcd_panel_io_i2c_config_t io_config = {
            .dev_addr = EXAMPLE_I2C_HW_ADDR,
            .scl_speed_hz = EXAMPLE_LCD_PIXEL_CLOCK_HZ,
            .control_phase_bytes = 1, // refer to LCD spec
            .dc_bit_offset = 6,       // refer to LCD spec
            .lcd_cmd_bits = EXAMPLE_LCD_CMD_BITS,
            .lcd_param_bits = EXAMPLE_LCD_CMD_BITS,
        };
        ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(i2c_bus, &io_config, &io_handle));

#. LCD コントローラドライバーをインストールします。LCD コントローラドライバーは、LCD コントローラチップへコマンドとパラメータを送ります。この手順では、前の手順で割り当てた I2C IO デバイスハンドルと、パネル固有の設定を指定します。

    - :cpp:member:`esp_lcd_panel_dev_config_t::reset_gpio_num` は LCD のハードウェアリセット用 GPIO 番号を設定します。ハードウェアリセットピンがない場合は ``-1`` にします。
    - :cpp:member:`esp_lcd_panel_dev_config_t::bits_per_pixel` はピクセル色データのビット幅を設定します。LCD ドライバーはこの値からコントローラチップへ送るバイト数を計算します。

    .. code-block:: c

        esp_lcd_panel_handle_t panel_handle = NULL;
        esp_lcd_panel_dev_config_t panel_config = {
            .bits_per_pixel = 1,
            .reset_gpio_num = EXAMPLE_PIN_NUM_RST,
        };
        ESP_ERROR_CHECK(esp_lcd_new_panel_ssd1306(io_handle, &panel_config, &panel_handle));

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/lcd/i2c_lcd.html>`_
