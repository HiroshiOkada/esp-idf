SPI または I80 インターフェース LCD の Parallel IO シミュレーション
====================================================================

:link_to_translation:`en:[English]`

Parallel IO はバス型のペリフェラルではありません。ドライバーは LCD 用の Parallel IO デバイスを直接作成します。現在ドライバーは SPI（データ幅 1 ビット）と I80（データ幅 8 ビット）モードをサポートしています。

#. :cpp:func:`esp_lcd_new_panel_io_parl` で Parallel IO デバイスを作成します。Parallel IO デバイスには次のパラメータを設定します。

    - :cpp:member:`esp_lcd_panel_io_parl_config_t::clk_src` は Parallel IO デバイスのクロック源です。既定のクロック源は ESP ターゲットによって異なることがあります。
    - :cpp:member:`esp_lcd_panel_io_parl_config_t::clk_gpio_num` はピクセルクロックの GPIO 番号です（LCD 仕様によっては ``WR`` や ``SCLK`` と呼ばれます）。
    - :cpp:member:`esp_lcd_panel_io_parl_config_t::dc_gpio_num` はデータ／コマンド選択ピンの GPIO 番号です（LCD 仕様によっては ``RS`` と呼ばれます）。
    - :cpp:member:`esp_lcd_panel_io_parl_config_t::cs_gpio_num` はチップセレクトピンの GPIO 番号です（Parallel IO LCD ドライバーは単一の LCD デバイスのみサポートします）。
    - :cpp:member:`esp_lcd_panel_io_parl_config_t::data_width` はデータバスのビット幅です（``1`` または ``8`` のみサポート）。
    - :cpp:member:`esp_lcd_panel_io_parl_config_t::data_gpio_nums` はデータバスの GPIO 番号の配列です。GPIO の本数は :cpp:member:`esp_lcd_panel_io_parl_config_t::data_width` と同じにしてください。
    - :cpp:member:`esp_lcd_panel_io_parl_config_t::max_transfer_bytes` は 1 トランザクションで転送できる最大バイト数です。
    - :cpp:member:`esp_lcd_panel_io_parl_config_t::dma_burst_size` は DMA バーストで転送するバイト数です。
    - :cpp:member:`esp_lcd_panel_io_parl_config_t::pclk_hz` はピクセルクロック周波数（Hz）です。周波数を上げるとリフレッシュレートは上がりますが、DMA 帯域が足りない、または LCD コントローラチップが高いピクセルクロックに対応していない場合は表示異常の原因になります。
    - :cpp:member:`esp_lcd_panel_io_parl_config_t::dc_levels` は DC のデータ選択とコマンド選択の有効レベルです。
    - :cpp:member:`esp_lcd_panel_io_parl_config_t::lcd_cmd_bits` と :cpp:member:`esp_lcd_panel_io_parl_config_t::lcd_param_bits` は LCD コントローラチップが認識するコマンドとパラメータのビット幅です。チップ固有のため、事前に LCD 仕様を参照してください。
    - :cpp:member:`esp_lcd_panel_io_parl_config_t::trans_queue_depth` は Parallel IO デバイスにキューできる最大トランザクション数です。大きいほど多くキューできますが、メモリ消費も増えます。

    .. code-block:: c

        esp_lcd_panel_io_handle_t io_handle = NULL;
        esp_lcd_panel_io_parl_config_t io_config = {
            .clk_src = PARLIO_CLK_SRC_DEFAULT,
            .dc_gpio_num = EXAMPLE_PIN_NUM_DC,
            .clk_gpio_num = EXAMPLE_PIN_NUM_PCLK,
            .data_gpio_nums = {
                EXAMPLE_PIN_NUM_DATA0, // set DATA0 to drive SPI interfaced LCD or set DATA0~7 to drive I80 interfaced LCD
            },
            .data_width = 1, // set 1 to drive SPI interfaced LCD or set 8 to drive I80 interfaced LCD
            .max_transfer_bytes = EXAMPLE_LCD_H_RES * 100 * sizeof(uint16_t), // transfer 100 lines of pixels (assume pixel is RGB565) at most in one transaction
            .dma_burst_size = EXAMPLE_DMA_BURST_SIZE,
            .cs_gpio_num = EXAMPLE_PIN_NUM_CS,
            .pclk_hz = EXAMPLE_LCD_PIXEL_CLOCK_HZ,
            .trans_queue_depth = 10,
            .dc_levels = {
                .dc_cmd_level = 0,
                .dc_data_level = 1,
            },
            .lcd_cmd_bits = EXAMPLE_LCD_CMD_BITS,
            .lcd_param_bits = EXAMPLE_LCD_PARAM_BITS,
        };

        ESP_ERROR_CHECK(esp_lcd_new_panel_io_parl(&io_config, io_handle));

    .. only:: not SOC_PARLIO_SUPPORT_I80_LCD

        .. note::

            ハードウェアの制約により、{IDF_TARGET_NAME} は Parallel IO で I80 インターフェース LCD を駆動できません。

#. LCD コントローラドライバーをインストールします。LCD コントローラドライバーは LCD コントローラチップへコマンドとパラメータを送ります。このステップでは、前のステップで確保した Parallel IO デバイスハンドルと、パネル固有の設定を指定します。

    - :cpp:member:`esp_lcd_panel_dev_config_t::reset_gpio_num` は LCD のハードウェアリセット GPIO 番号です。ハードウェアリセットピンがない場合は ``-1`` にします。
    - :cpp:member:`esp_lcd_panel_dev_config_t::rgb_ele_order` は各色データの RGB 要素順です。
    - :cpp:member:`esp_lcd_panel_dev_config_t::bits_per_pixel` はピクセル色データのビット幅です。LCD ドライバーはこれを使って LCD コントローラチップへ送るバイト数を計算します。
    - :cpp:member:`esp_lcd_panel_dev_config_t::data_endian` は画面へ送るデータのエンディアンです。RGB232 のように 1 バイト内の色データでは指定不要です。データエンディアン指定に対応しないドライバーではこのフィールドは無視されます。

    .. code-block:: c

        esp_lcd_panel_handle_t panel_handle = NULL;
        esp_lcd_panel_dev_config_t panel_config = {
            .reset_gpio_num = EXAMPLE_PIN_NUM_RST,
            .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_BGR,
            .bits_per_pixel = 16,
        };
        // Create LCD panel handle for ST7789, with the Parallel IO device handle
        ESP_ERROR_CHECK(esp_lcd_new_panel_st7789(io_handle, &panel_config, &panel_handle));

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/lcd/parl_lcd.html>`_
