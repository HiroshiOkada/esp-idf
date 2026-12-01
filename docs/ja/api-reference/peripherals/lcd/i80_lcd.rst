I80 インターフェースの LCD
==========================

:link_to_translation:`en:[English]`

#. :cpp:func:`esp_lcd_new_i80_bus` で I80 バスを作成します。Intel 8080 パラレルバスには、次のパラメータを設定します。

    - :cpp:member:`esp_lcd_i80_bus_config_t::clk_src` は、I80 バスのクロック源を設定します。既定のクロック源は ESP のターゲットによって異なることがあります。
    - :cpp:member:`esp_lcd_i80_bus_config_t::wr_gpio_num` は、ピクセルクロックの GPIO 番号を設定します（LCD の仕様によっては ``WR`` とも呼びます）。
    - :cpp:member:`esp_lcd_i80_bus_config_t::dc_gpio_num` は、データまたはコマンドを選ぶピンの GPIO 番号を設定します（LCD の仕様によっては ``RS`` とも呼びます）。D/C ラインがなく、データだけを受け取るデバイスでは ``-1`` にします。
    - :cpp:member:`esp_lcd_i80_bus_config_t::bus_width` は、データバスのビット幅を設定します（``8`` または ``16`` だけに対応しています）。
    - :cpp:member:`esp_lcd_i80_bus_config_t::data_gpio_nums` は、データバスの GPIO 番号の配列です。GPIO の本数は :cpp:member:`esp_lcd_i80_bus_config_t::bus_width` の値と同じにしてください。
    - :cpp:member:`esp_lcd_i80_bus_config_t::max_transfer_bytes` は、1 回のトランザクションで転送できる最大バイト数を設定します。

    .. code-block:: c

        esp_lcd_i80_bus_handle_t i80_bus = NULL;
        esp_lcd_i80_bus_config_t bus_config = {
            .clk_src = LCD_CLK_SRC_DEFAULT,
            .dc_gpio_num = EXAMPLE_PIN_NUM_DC,
            .wr_gpio_num = EXAMPLE_PIN_NUM_PCLK,
            .data_gpio_nums = {
                EXAMPLE_PIN_NUM_DATA0,
                EXAMPLE_PIN_NUM_DATA1,
                EXAMPLE_PIN_NUM_DATA2,
                EXAMPLE_PIN_NUM_DATA3,
                EXAMPLE_PIN_NUM_DATA4,
                EXAMPLE_PIN_NUM_DATA5,
                EXAMPLE_PIN_NUM_DATA6,
                EXAMPLE_PIN_NUM_DATA7,
            },
            .bus_width = 8,
            .max_transfer_bytes = EXAMPLE_LCD_H_RES * 100 * sizeof(uint16_t), // transfer 100 lines of pixels (assume pixel is RGB565) at most in one transaction
            .dma_burst_size = EXAMPLE_DMA_BURST_SIZE,
        };
        ESP_ERROR_CHECK(esp_lcd_new_i80_bus(&bus_config, &i80_bus));

#. I80 バスから LCD の IO デバイスハンドルを割り当てます。この手順では、次の情報を指定します。

    - :cpp:member:`esp_lcd_panel_io_i80_config_t::cs_gpio_num` は、チップセレクトピンの GPIO 番号を設定します。
    - :cpp:member:`esp_lcd_panel_io_i80_config_t::pclk_hz` は、ピクセルクロックの周波数を Hz 単位で設定します。ピクセルクロックを高くするとリフレッシュレートは上がりますが、DMA の帯域が足りない場合や、LCD コントローラチップが高いピクセルクロックに対応していない場合は、ちらつきの原因になります。
    - :cpp:member:`esp_lcd_panel_io_i80_config_t::lcd_cmd_bits` と :cpp:member:`esp_lcd_panel_io_i80_config_t::lcd_param_bits` は、LCD コントローラチップが認識するコマンドとパラメータのビット幅を設定します。チップに依存するため、事前に LCD の仕様を参照してください。
    - :cpp:member:`esp_lcd_panel_io_i80_config_t::trans_queue_depth` は、LCD の IO デバイスにキューイングできるトランザクションの最大数を設定します。値を大きくすると、より多くのトランザクションをキューに入れられますが、メモリ消費も増えます。

    .. note::

        出力ピクセルクロック PCLK の周波数には、データバス幅に依存する上限があります。

        - :cpp:member:`esp_lcd_i80_bus_config_t::bus_width` が 8 のとき、PCLK 周波数は 80 MHz 未満を推奨します。
        - :cpp:member:`esp_lcd_i80_bus_config_t::bus_width` が 16 のとき、PCLK 周波数は 40 MHz 未満を推奨します。

    .. code-block:: c

        esp_lcd_panel_io_handle_t io_handle = NULL;
        esp_lcd_panel_io_i80_config_t io_config = {
            .cs_gpio_num = EXAMPLE_PIN_NUM_CS,
            .pclk_hz = EXAMPLE_LCD_PIXEL_CLOCK_HZ,
            .trans_queue_depth = 10,
            .dc_levels = {
                .dc_idle_level = 0,
                .dc_cmd_level = 0,
                .dc_dummy_level = 0,
                .dc_data_level = 1,
            },
            .lcd_cmd_bits = EXAMPLE_LCD_CMD_BITS,
            .lcd_param_bits = EXAMPLE_LCD_PARAM_BITS,
        };
        ESP_ERROR_CHECK(esp_lcd_new_panel_io_i80(i80_bus, &io_config, &io_handle));

#. LCD コントローラードライバーをインストールします。LCD コントローラードライバーは、LCD コントローラチップへコマンドとパラメータを送ります。この手順では、前の手順で割り当てた I80 の IO デバイスハンドルと、パネル固有の設定を指定します。

    - :cpp:member:`esp_lcd_panel_dev_config_t::bits_per_pixel` は、ピクセル色データのビット幅を設定します。LCD ドライバーはこの値から、LCD コントローラチップへ送るバイト数を計算します。
    - :cpp:member:`esp_lcd_panel_dev_config_t::reset_gpio_num` は、リセットピンの GPIO 番号を設定します。LCD コントローラチップにリセットピンがない場合は ``-1`` にできます。
    - :cpp:member:`esp_lcd_panel_dev_config_t::rgb_ele_order` は、ピクセル色データの色の順序を設定します。

    .. code-block:: c

        esp_lcd_panel_dev_config_t panel_config = {
            .reset_gpio_num = EXAMPLE_PIN_NUM_RST,
            .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB,
            .bits_per_pixel = 16,
        };
        ESP_ERROR_CHECK(esp_lcd_new_panel_st7789(io_handle, &panel_config, &panel_handle));

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/lcd/i80_lcd.html>`_
