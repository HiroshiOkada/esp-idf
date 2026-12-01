SPI インターフェースの LCD
==========================

:link_to_translation:`en:[English]`

#. SPI バスを作成します。詳細は :doc:`SPI マスター API </api-reference/peripherals/spi_master>` を参照してください。

    現在のドライバーは、SPI、Quad SPI、Octal SPI（Intel 8080 タイミングのシミュレーション）の各モードに対応しています。

    .. code-block:: c

        spi_bus_config_t buscfg = {
            .sclk_io_num = EXAMPLE_PIN_NUM_SCLK,
            .mosi_io_num = EXAMPLE_PIN_NUM_MOSI,
            .miso_io_num = EXAMPLE_PIN_NUM_MISO,
            .quadwp_io_num = -1,
            .quadhd_io_num = -1,
            .max_transfer_sz = EXAMPLE_LCD_H_RES * 80 * sizeof(uint16_t), // transfer 80 lines of pixels (assume pixel is RGB565) at most in one SPI transaction
        };
        ESP_ERROR_CHECK(spi_bus_initialize(LCD_HOST, &buscfg, SPI_DMA_CH_AUTO)); // Enable the DMA feature

#. SPI バスから LCD の IO デバイスハンドルを割り当てます。この手順では、次の情報を指定します。

    - :cpp:member:`esp_lcd_panel_io_spi_config_t::dc_gpio_num` は、DC 信号線の GPIO 番号を設定します（LCD によっては ``RS`` 線と呼びます）。LCD ドライバーはこの GPIO を使い、コマンド送信とデータ送信を切り替えます。
    - :cpp:member:`esp_lcd_panel_io_spi_config_t::cs_gpio_num` は、CS 信号線の GPIO 番号を設定します。LCD ドライバーはこの GPIO を使い、LCD チップを選択します。SPI バスに接続されているデバイスがこの LCD だけのときは、GPIO 番号を ``-1`` にするとバスを排他的に占有できます。
    - :cpp:member:`esp_lcd_panel_io_spi_config_t::pclk_hz` は、ピクセルクロックの周波数を Hz 単位で設定します。値は LCD の仕様が推奨する範囲を超えないようにしてください。
    - :cpp:member:`esp_lcd_panel_io_spi_config_t::spi_mode` は SPI モードを設定します。LCD ドライバーはこのモードで LCD と通信します。SPI モードの意味は :doc:`SPI マスター API </api-reference/peripherals/spi_master>` を参照してください。
    - :cpp:member:`esp_lcd_panel_io_spi_config_t::lcd_cmd_bits` と :cpp:member:`esp_lcd_panel_io_spi_config_t::lcd_param_bits` は、LCD コントローラチップが認識するコマンドとパラメータのビット幅を設定します。チップに依存するため、事前に LCD の仕様を参照してください。
    - :cpp:member:`esp_lcd_panel_io_spi_config_t::trans_queue_depth` は、SPI トランザクションキューの深さを設定します。値を大きくすると、より多くのトランザクションをキューに入れられますが、メモリ消費も増えます。
    - :cpp:member:`esp_lcd_panel_io_spi_config_t::cs_ena_pretrans` は、転送の前に CS を有効にしておく SPI ビットサイクル数を設定します（0 から 16）。
    - :cpp:member:`esp_lcd_panel_io_spi_config_t::cs_ena_posttrans` は、転送のあと CS を有効なままにする SPI ビットサイクル数を設定します（0 から 16）。

    .. code-block:: c

        esp_lcd_panel_io_handle_t io_handle = NULL;
        esp_lcd_panel_io_spi_config_t io_config = {
            .dc_gpio_num = EXAMPLE_PIN_NUM_LCD_DC,
            .cs_gpio_num = EXAMPLE_PIN_NUM_LCD_CS,
            .pclk_hz = EXAMPLE_LCD_PIXEL_CLOCK_HZ,
            .lcd_cmd_bits = EXAMPLE_LCD_CMD_BITS,
            .lcd_param_bits = EXAMPLE_LCD_PARAM_BITS,
            .spi_mode = 0,
            .trans_queue_depth = 10,
        };
        // Attach the LCD to the SPI bus
        ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)LCD_HOST, &io_config, &io_handle));

#. LCD コントローラードライバーをインストールします。LCD コントローラードライバーは、LCD コントローラチップへコマンドとパラメータを送ります。この手順では、前の手順で割り当てた SPI の IO デバイスハンドルと、パネル固有の設定を指定します。

    - :cpp:member:`esp_lcd_panel_dev_config_t::reset_gpio_num` は、LCD のハードウェアリセットの GPIO 番号を設定します。LCD にハードウェアリセットピンがない場合は ``-1`` にします。
    - :cpp:member:`esp_lcd_panel_dev_config_t::rgb_ele_order` は、各色データの RGB 要素の順序を設定します。
    - :cpp:member:`esp_lcd_panel_dev_config_t::bits_per_pixel` は、ピクセル色データのビット幅を設定します。LCD ドライバーはこの値から、LCD コントローラチップへ送るバイト数を計算します。
    - :cpp:member:`esp_lcd_panel_dev_config_t::data_endian` は、画面へ送るデータのエンディアンを指定します。RGB232 のように 1 バイト以内の色データでは指定する必要はありません。データのエンディアン指定に対応していないドライバーでは、このフィールドは無視されます。

    .. code-block:: c

        esp_lcd_panel_handle_t panel_handle = NULL;
        esp_lcd_panel_dev_config_t panel_config = {
            .reset_gpio_num = EXAMPLE_PIN_NUM_RST,
            .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_BGR,
            .bits_per_pixel = 16,
        };
        // Create LCD panel handle for ST7789, with the SPI IO device handle
        ESP_ERROR_CHECK(esp_lcd_new_panel_st7789(io_handle, &panel_config, &panel_handle));

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/lcd/spi_lcd.html>`_
