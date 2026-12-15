MIPI DSI インターフェース LCD
=============================

:link_to_translation:`en:[English]`

{IDF_TARGET_SOC_MEMSPI_ENCRYPTION_ALIGNMENT:default="16"}

#. DSI バスを作成します。D-PHY も初期化されます。

    .. code-block:: c

        esp_lcd_dsi_bus_handle_t mipi_dsi_bus = NULL;
        esp_lcd_dsi_bus_config_t bus_config = {
            .bus_id = 0, // index from 0, specify the DSI host to use
            .num_data_lanes = 2, // Number of data lanes to use, can't set a value that exceeds the chip's capability
            .lane_bit_rate_mbps = EXAMPLE_MIPI_DSI_LANE_BITRATE_MBPS, // Bit rate of the data lanes, in Mbps
        };
        ESP_ERROR_CHECK(esp_lcd_new_dsi_bus(&bus_config, &mipi_dsi_bus));

#. DSI バスから DBI インターフェースを派生します。DBI インターフェースは esp_lcd コンポーネントで主に制御 IO 層として使われ、LCD デバイス内の設定レジスタの読み書き機能を提供します。この手順では次の情報を指定します。

    - :cpp:member:`esp_lcd_dbi_io_config_t::virtual_channel` は使用する仮想チャネル番号を設定します。仮想チャネルは、異なるソースからのデータを多重化する論理チャネルです。接続する LCD が 1 台だけなら ``0`` に設定できます。
    - :cpp:member:`esp_lcd_dbi_io_config_t::lcd_cmd_bits` と :cpp:member:`esp_lcd_dbi_io_config_t::lcd_param_bits` は、LCD コントローラチップが認識するコマンドとパラメータのビット幅を設定します。チップ固有のため、事前に LCD の仕様を参照してください。

    .. code-block:: c

        esp_lcd_panel_io_handle_t mipi_dbi_io = NULL;
        esp_lcd_dbi_io_config_t dbi_config = {
            .virtual_channel = 0,
            .lcd_cmd_bits = 8,   // according to the LCD spec
            .lcd_param_bits = 8, // according to the LCD spec
        };
        ESP_ERROR_CHECK(esp_lcd_new_panel_io_dbi(mipi_dsi_bus, &dbi_config, &mipi_dbi_io));

#. LCD コントローラードライバーをインストールします。LCD コントローラードライバーは、LCD コントローラチップへコマンドとパラメータを送ります。この手順では、前の手順で割り当てた MIPI DBI IO ハンドルと、パネル固有の設定を指定します。

    - :cpp:member:`esp_lcd_panel_dev_config_t::bits_per_pixel` は各ピクセルのビット幅を設定します。LCD ドライバーはこの値から、LCD コントローラチップへ送るバイト数を計算します。
    - :cpp:member:`esp_lcd_panel_dev_config_t::reset_gpio_num` はリセットピンの GPIO 番号を設定します。LCD コントローラチップにリセットピンがない場合は ``-1`` に設定できます。
    - :cpp:member:`esp_lcd_panel_dev_config_t::rgb_ele_order` はピクセルデータの RGB 要素順を設定します。**RGB** または ** BGR** を選べます。

    .. code-block:: c

        esp_lcd_panel_handle_t ili9881c_ctrl_panel = NULL;
        esp_lcd_panel_dev_config_t lcd_dev_config = {
            .bits_per_pixel = 24, // MIPI LCD usually uses 24 bit (i.e., RGB888) per pixel
            .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB,
            .reset_gpio_num = EXAMPLE_PIN_NUM_LCD_RST,
        };
        ESP_ERROR_CHECK(esp_lcd_new_panel_ili9881c(mipi_dbi_io, &lcd_dev_config, &ili9881c_ctrl_panel));

#. 前の手順で返された LCD 制御パネルで、LCD デバイスをリセットし、基本的な初期化の後に表示をオンにできます。

    .. code-block:: c

        ESP_ERROR_CHECK(esp_lcd_panel_reset(ili9881c_ctrl_panel));
        ESP_ERROR_CHECK(esp_lcd_panel_init(ili9881c_ctrl_panel));
        ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(ili9881c_ctrl_panel, true));

#. ただし、制御パネルだけでは MIPI LCD へピクセルデータを送れません。MIPI LCD は高解像度で、LCD コントローラに GRAM がありません。LCD フレームバッファを維持し、MIPI DSI DPI インターフェース経由で LCD にフラッシュする必要があります。DPI データパネルを割り当てるには、DPI クロック周波数、ピクセル形式、ビデオタイミングなど多くの必須パラメータを指定します。

    - :cpp:member:`esp_lcd_dpi_panel_config_t::virtual_channel` は使用する仮想チャネル番号を設定します。DBI インターフェースと同様、DPI インターフェースにも仮想チャネルを設定する必要があります。接続する LCD が 1 台だけなら ``0`` に設定できます。
    - :cpp:member:`esp_lcd_dpi_panel_config_t::dpi_clk_src` は DPI インターフェースのクロック源を設定します。利用可能なクロック源は :cpp:type:`mipi_dsi_dpi_clock_source_t` に列挙されています。
    - :cpp:member:`esp_lcd_dpi_panel_config_t::dpi_clock_freq_mhz` は DPI クロック周波数を MHz で設定します。ピクセルクロック周波数を高くするとリフレッシュレートは上がりますが、DMA 帯域が不足したり LCD コントローラチップが高いピクセルクロックに対応していない場合、ちらつきが起こることがあります。
    - :cpp:member:`esp_lcd_dpi_panel_config_t::in_color_format` は入力ピクセルデータのピクセル形式を設定します。利用可能なピクセル形式は :cpp:type:`lcd_color_format_t` に列挙されています。MIPI LCD では色深度を最大にするため、通常 ** RGB888** を使います。
    - :cpp:member:`esp_lcd_dpi_panel_config_t::video_timing` は LCD パネル固有のタイミングパラメータを設定します。必要なパラメータは LCD 解像度やブランキングポーチを含め :cpp:type:`esp_lcd_video_timing_t` に列挙されています。LCD のデータシートに従って設定してください。

    .. code-block:: c

        esp_lcd_panel_handle_t mipi_dpi_panel = NULL;
        esp_lcd_dpi_panel_config_t dpi_config = {
            .virtual_channel = 0,
            .dpi_clk_src = MIPI_DSI_DPI_CLK_SRC_DEFAULT,
            .dpi_clock_freq_mhz = 1 * 1000,
            .in_color_format = LCD_COLOR_FMT_RGB888,
            .video_timing = {
                .h_size = EXAMPLE_MIPI_DSI_LCD_H_RES,
                .v_size = EXAMPLE_MIPI_DSI_LCD_V_RES,
                .hsync_back_porch = EXAMPLE_MIPI_DSI_LCD_HBP,
                .hsync_pulse_width = EXAMPLE_MIPI_DSI_LCD_HSYNC,
                .hsync_front_porch = EXAMPLE_MIPI_DSI_LCD_HFP,
                .vsync_back_porch = EXAMPLE_MIPI_DSI_LCD_VBP,
                .vsync_pulse_width = EXAMPLE_MIPI_DSI_LCD_VSYNC,
                .vsync_front_porch = EXAMPLE_MIPI_DSI_LCD_VFP,
            },
        };
        ESP_ERROR_CHECK(esp_lcd_new_panel_dpi(mipi_dsi_bus, &dpi_config, &mipi_dpi_panel));
        ESP_ERROR_CHECK(esp_lcd_panel_init(mipi_dpi_panel));

#. 描画ビットマップフック関数の設定（オプション）

    DMA2D で 2D ビットマップコピーを高速化する場合、ドライバーは組み込みの DMA2D ビットマップコピーフックを提供しています。:func:`esp_lcd_dpi_panel_enable_dma2d` を呼ぶだけで有効にできます。

    .. code-block:: c

        ESP_ERROR_CHECK(esp_lcd_dpi_panel_enable_dma2d(mipi_dpi_panel));

    .. note::

        ハードウェア上の制約により、外部メモリ暗号化が有効な場合、DMA2D がアクセスできるアドレスと長さは {IDF_TARGET_SOC_MEMSPI_ENCRYPTION_ALIGNMENT} バイトにアライメントされている必要があります。描画バッファのアドレスと長さが {IDF_TARGET_SOC_MEMSPI_ENCRYPTION_ALIGNMENT} バイトにアライメントされていることを確認してください。:example:`peripherals/lcd/mipi_dsi` は LVGL を使って再描画領域を制約し、アライメントを保証する方法を示しています。

    より高度な用途では、回転やスケーリングなどに :doc:`/api-reference/peripherals/ppa` を使うなど、描画ビットマップ用のカスタムフックを追加できます。

    .. code-block:: c

        esp_lcd_panel_hooks_t hooks = {
            .draw_bitmap_hook = custom_draw_bitmap_hook,
        };
        ESP_ERROR_CHECK(esp_lcd_dpi_panel_register_hooks(mipi_dpi_panel, &hooks, &user_ctx));

    カスタムフックが非同期の場合（フックが PPA 転送を開始して即座に戻り、ハードウェアがバックグラウンドでピクセル処理を続ける場合など）、ハードウェア処理が実際に完了した後にだけ :cpp:member:`esp_lcd_draw_bitmap_hook_data_t::on_hook_end` を呼び出してください。``on_hook_end`` は DPI パネルドライバーが実装し ``hook_data`` に埋め込むため、自分で書く必要はなく、非同期処理完了時に呼び出して描画トランザクション終了をドライバーに通知するだけです。カラートランスファ完了コールバックが登録されていれば、そのタイミングで呼ばれます。

    パネルドライバーは前の描画の完了を待ちません。同期はカスタムフックの責任です。最も単純な方法は描画を直列化することです（前の描画が完了する前に新しい描画を開始しない）。以下の例はその方針を示しています。PPA のようなアクセラレータのトランザクションキューで複数描画を同時投入する場合は、トランザクションごとに ``hook_data`` のコピーを別途保持し、ハードウェア完了までソースバッファを有効に保ち、重なる宛先領域には注意してください。

    次のスニペットは非同期カスタムフックの例です。PPA を開始して即座に戻し、PPA 完了コールバックから ``on_hook_end`` を呼びます。例ではセマフォで描画を直列化し、同時に進行する描画は 1 つだけにしています。

    .. code-block:: c

        typedef struct {
            esp_lcd_panel_handle_t panel;
            esp_lcd_draw_bitmap_hook_data_t hook_data;
            SemaphoreHandle_t draw_sem;
            // ... other fields, e.g. ppa_client_handle_t
        } draw_bitmap_hook_ctx_t;

        static bool ppa_trans_done_callback(ppa_client_handle_t ppa_client, ppa_event_data_t *edata, void *user_ctx)
        {
            draw_bitmap_hook_ctx_t *ctx = (draw_bitmap_hook_ctx_t *)user_ctx;
            bool need_yield = false;

            // on_hook_end is provided by the DPI panel driver; just call it when done
            if (ctx->hook_data.on_hook_end) {
                if (ctx->hook_data.on_hook_end(ctx->panel)) {
                    need_yield = true;
                }
            }

            BaseType_t task_woken = pdFALSE;
            xSemaphoreGiveFromISR(ctx->draw_sem, &task_woken);
            if (task_woken == pdTRUE) {
                need_yield = true;
            }
            return need_yield;
        }

        static esp_err_t custom_draw_bitmap_hook(esp_lcd_panel_handle_t panel,
                                                 const esp_lcd_draw_bitmap_hook_data_t *hook_data,
                                                 void *user_ctx)
        {
            draw_bitmap_hook_ctx_t *ctx = (draw_bitmap_hook_ctx_t *)user_ctx;

            // Simplest sync: wait until the previous draw finishes
            xSemaphoreTake(ctx->draw_sem, portMAX_DELAY);

            // Save hook_data so the completion callback can call on_hook_end later
            ctx->hook_data = *hook_data;

            // Start an asynchronous PPA transfer, then return immediately
            // ppa_do_scale_rotate_mirror(...);
            return ESP_OK;
        }

MIPI DPHY の電源
----------------

{IDF_TARGET_NAME} の MIPI DPHY には専用の 2.5 V 電源が必要です。回路図を参照し、電源ピン（多くは ``VDD_MIPI_DPHY`` と表記）が 2.5 V 電源に正しく接続されていることを、MIPI DSI ドライバーを使う前に確認してください。

.. only:: SOC_GP_LDO_SUPPORTED

    {IDF_TARGET_NAME} では、MIPI DPHY を内部の調整可能 LDO で給電できます。LDO チャネルの出力ピンを MIPI DPHY の電源ピンに接続します。DSI ドライバーを初期化する前に、`LDO レギュレータ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/ldo_regulator.html>`_ で提供される API を使い、LDO 出力電圧を 2.5 V に設定してください。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/lcd/dsi_lcd.html>`_
