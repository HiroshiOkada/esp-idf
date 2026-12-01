RGB インターフェースの LCD
==========================

:link_to_translation:`en:[English]`

RGB LCD パネルは :cpp:func:`esp_lcd_new_rgb_panel` で作成します。設定は :cpp:type:`esp_lcd_rgb_panel_config_t` で指定します。

    - :cpp:member:`esp_lcd_rgb_panel_config_t::clk_src` は、RGB LCD コントローラのクロック源を選びます。使えるクロック源は :cpp:type:`lcd_clock_source_t` に列挙されています。
    - :cpp:member:`esp_lcd_rgb_panel_config_t::data_width` は、RGB インターフェースが使うデータ線の本数を設定します。8、16、24 にできます。
    - :cpp:member:`esp_lcd_rgb_panel_config_t::bits_per_pixel` は、1 ピクセルあたりのビット数を指定します。:cpp:member:`esp_lcd_rgb_panel_config_t::data_width` とは別です。既定では、このフィールドを 0 にすると、ドライバーは bpp を :cpp:member:`esp_lcd_rgb_panel_config_t::data_width` の値に自動で合わせます。ただし、場面によっては両者を別の値にする必要があります。たとえばシリアル RGB インターフェースの LCD はデータ線が ``8`` 本だけで済むことがありますが、色深度は ``RGB888`` になることがあり、その場合 :cpp:member:`esp_lcd_rgb_panel_config_t::bits_per_pixel` は ``24`` にします。
    - :cpp:member:`esp_lcd_rgb_panel_config_t::hsync_gpio_num`、:cpp:member:`esp_lcd_rgb_panel_config_t::vsync_gpio_num`、:cpp:member:`esp_lcd_rgb_panel_config_t::de_gpio_num`、:cpp:member:`esp_lcd_rgb_panel_config_t::pclk_gpio_num`、:cpp:member:`esp_lcd_rgb_panel_config_t::disp_gpio_num`、:cpp:member:`esp_lcd_rgb_panel_config_t::data_gpio_nums` は、RGB LCD コントローラが使う GPIO ピンです。使わないピンは ``-1`` にしてください。
    - :cpp:member:`esp_lcd_rgb_panel_config_t::dma_burst_size` は、DMA 転送バーストのサイズを指定します。この値は 2 の累乗にしてください。
    - :cpp:member:`esp_lcd_rgb_panel_config_t::bounce_buffer_size_px` は、バウンスバッファのサイズを指定します。「バウンスバッファ」モードのときだけ必要です。詳細は :ref:`bounce_buffer_with_single_psram_frame_buffer` を参照してください。
    - :cpp:member:`esp_lcd_rgb_panel_config_t::timings` は、LCD パネル固有のタイミングパラメータを指定します。:cpp:type:`esp_lcd_rgb_timing_t` に詳しいこれらのパラメータには、LCD の解像度とブランキングのポーチが含まれます。LCD のデータシートに合わせて設定してください。
    - :cpp:member:`esp_lcd_rgb_panel_config_t::fb_in_psram` は、フレームバッファを PSRAM から割り当てるかどうかを決めます。詳細は :ref:`single_frame_buffer_in_psram` を参照してください。
    - :cpp:member:`esp_lcd_rgb_panel_config_t::num_fbs` は、ドライバーが割り当てるフレームバッファの数を指定します。後方互換のため、``0`` にするとフレームバッファを 1 つ割り当てます。フレームバッファを 1 つも割り当てない場合は、代わりに :cpp:member:`esp_lcd_rgb_panel_config_t::no_fb` を使います。
    - :cpp:member:`esp_lcd_rgb_panel_config_t::no_fb` は、フレームバッファを割り当てるかどうかを決めます。設定すると、フレームバッファは割り当てられません。これは :ref:`bounce_buffer_only` モードとも呼びます。

.. note::

    - :cpp:member:`esp_lcd_rgb_panel_config_t::data_width` が 8 のとき:

        - PCLK 周波数は 80 MHz 未満を推奨します。
        - :cpp:func:`esp_lcd_rgb_panel_set_yuv_conversion` で YUV-RGB のフォーマット変換も設定している場合、PCLK 周波数は 60 MHz 未満を推奨します。

    - :cpp:member:`esp_lcd_rgb_panel_config_t::data_width` が 16 のとき:

        - PCLK 周波数は 40 MHz 未満を推奨します。
        - YUV-RGB のフォーマット変換も設定している場合、PCLK 周波数は 30 MHz 未満を推奨します。

GPIO マトリクスと IOMUX ピン
----------------------------

.. only:: esp32s31

    {IDF_TARGET_NAME} では、必要な信号がすべて専用ピンへ割り当てられていると、RGB LCD ドライバーは IOMUX を自動で使えます。

    - ``data_gpio_nums``、``hsync_gpio_num``、``vsync_gpio_num``、``pclk_gpio_num``、``de_gpio_num`` がすべて専用の IOMUX ピンと一致すると、ドライバーは GPIO マトリクスを自動でバイパスします。
    - これらの信号のいずれかが専用の IOMUX ピンと一致しないと、ドライバーは自動で GPIO マトリクス経由の配線に戻ります。

    ピクセルクロックを高くする構成では、タイミングの余裕を増やすため、IOMUX ピンの使用を推奨します。

    {IDF_TARGET_NAME} の専用 RGB IOMUX ピンは次のとおりです。

    - ``data_width = 8`` のとき、``DATA[0:7]`` を使います
    - ``data_width = 16`` のとき、``DATA[0:15]`` を使います
    - ``data_width = 24`` のとき、``DATA[0:23]`` を使います

    .. list-table::
       :widths: 35 65
       :header-rows: 1

       * - 信号
         - GPIO
       * - DATA[0:7]
         - 8, 9, 10, 11, 12, 13, 14, 15
       * - DATA[8:15]
         - 16, 17, 18, 19, 33, 34, 35, 36
       * - DATA[16:23]
         - 37, 38, 39, 2, 3, 4, 5, 7
       * - HSYNC
         - 44
       * - VSYNC
         - 45
       * - PCLK
         - 40
       * - DE
         - 43

.. only:: not esp32s31

    {IDF_TARGET_NAME} では、RGB 信号は GPIO マトリクス経由で配線されます。

RGB LCD のフレームバッファ動作モード
------------------------------------

多くの場合、RGB LCD ドライバーは画面サイズのフレームバッファを少なくとも 1 つ保持します。フレームバッファの数と配置に応じて、ドライバーはいくつかのバッファモードを提供します。

内部メモリの単一フレームバッファ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

これが既定であり、最も単純です。フラグやバウンスバッファのオプションを指定する必要はありません。フレームバッファは内部メモリから割り当てられます。フレームデータは DMA によってそのまま LCD へ読み出されます。動作に CPU の介入は不要ですが、限られた内部メモリをかなり消費するという欠点があります。

.. code:: c

    esp_lcd_panel_handle_t panel_handle = NULL;
    esp_lcd_rgb_panel_config_t panel_config = {
        .data_width = 16, // RGB565 in parallel mode, thus 16 bits in width
        .clk_src = LCD_CLK_SRC_DEFAULT,
        .disp_gpio_num = EXAMPLE_PIN_NUM_DISP_EN,
        .pclk_gpio_num = EXAMPLE_PIN_NUM_PCLK,
        .vsync_gpio_num = EXAMPLE_PIN_NUM_VSYNC,
        .hsync_gpio_num = EXAMPLE_PIN_NUM_HSYNC,
        .de_gpio_num = EXAMPLE_PIN_NUM_DE,
        .data_gpio_nums = {
            EXAMPLE_PIN_NUM_DATA0,
            EXAMPLE_PIN_NUM_DATA1,
            EXAMPLE_PIN_NUM_DATA2,
            // other GPIOs
            // The number of GPIOs here should be the same to the value of "data_width" above
            ...
        },
        // The timing parameters should refer to your LCD spec
        .timings = {
            .pclk_hz = EXAMPLE_LCD_PIXEL_CLOCK_HZ,
            .h_res = EXAMPLE_LCD_H_RES,
            .v_res = EXAMPLE_LCD_V_RES,
            .hsync_back_porch = 40,
            .hsync_front_porch = 20,
            .hsync_pulse_width = 1,
            .vsync_back_porch = 8,
            .vsync_front_porch = 4,
            .vsync_pulse_width = 1,
        },
    };
    ESP_ERROR_CHECK(esp_lcd_new_rgb_panel(&panel_config, &panel_handle));

.. _single_frame_buffer_in_psram:

PSRAM の単一フレームバッファ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

PSRAM があり、限られた内部メモリの代わりにフレームバッファをそこに置きたい場合、LCD 周辺機能は EDMA を使って PSRAM からフレームデータを直接取得でき、内部キャッシュをバイパスします。:cpp:member:`esp_lcd_rgb_panel_config_t::fb_in_psram` を ``true`` にすると有効になります。代償として、CPU と EDMA の両方が PSRAM にアクセスする必要があるとき、帯域は両者で **共有** され、EDMA と CPU はそれぞれ半分になります。ほかの周辺機能も EDMA を使っていると、ピクセルクロックが高い場合に LCD 周辺機能が帯域不足になり、表示が崩れることがあります。ピクセルクロックを十分に低くすれば、この方法は CPU の介入を最小にできます。

.. only:: esp32s3

    PSRAM は、メインフラッシュ（ファームウェアバイナリを格納するフラッシュ）と同じ SPI バスを共有します。ある時点で SPI バスを使えるのは 1 つの利用者だけです。メインフラッシュをファイルシステムにも使う場合（たとえば `SPIFFS（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/spiffs.html>`_）、下位の SPI バスの帯域も共有され、表示が崩れます。:cpp:func:`esp_lcd_rgb_panel_set_pclk` を使うと、ピクセルクロック周波数をより低い値へ更新できます。


.. code:: c

    esp_lcd_panel_handle_t panel_handle = NULL;
    esp_lcd_rgb_panel_config_t panel_config = {
        .data_width = 16, // RGB565 in parallel mode, thus 16 bits in width
        .clk_src = LCD_CLK_SRC_DEFAULT,
        .disp_gpio_num = EXAMPLE_PIN_NUM_DISP_EN,
        .pclk_gpio_num = EXAMPLE_PIN_NUM_PCLK,
        .vsync_gpio_num = EXAMPLE_PIN_NUM_VSYNC,
        .hsync_gpio_num = EXAMPLE_PIN_NUM_HSYNC,
        .de_gpio_num = EXAMPLE_PIN_NUM_DE,
        .data_gpio_nums = {
            EXAMPLE_PIN_NUM_DATA0,
            EXAMPLE_PIN_NUM_DATA1,
            EXAMPLE_PIN_NUM_DATA2,
            // other GPIOs
            // The number of GPIOs here should be the same to the value of "data_width" above
            ...
        },
        // The timing parameters should refer to your LCD spec
        .timings = {
            .pclk_hz = EXAMPLE_LCD_PIXEL_CLOCK_HZ,
            .h_res = EXAMPLE_LCD_H_RES,
            .v_res = EXAMPLE_LCD_V_RES,
            .hsync_back_porch = 40,
            .hsync_front_porch = 20,
            .hsync_pulse_width = 1,
            .vsync_back_porch = 8,
            .vsync_front_porch = 4,
            .vsync_pulse_width = 1,
        },
        .flags.fb_in_psram = true, // allocate frame buffer from PSRAM
    };
    ESP_ERROR_CHECK(esp_lcd_new_rgb_panel(&panel_config, &panel_handle));

.. _double_frame_buffer_in_psram:

PSRAM のダブルフレームバッファ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ティアリングを防ぐ最も単純な方法は、画面サイズのフレームバッファを 2 つ使うことです。内部メモリは限られているため、これらのバッファは PSRAM から割り当てる必要があります。これにより、CPU が書き込んでいるフレームバッファと、EDMA が読み出しているフレームバッファは、常に別々で独立しています。EDMA が 2 つのバッファを切り替えるのは、現在の書き込みが終わり、フレームが LCD へ送り終わったあとだけです。この方法の主な欠点は、2 つのフレームバッファの同期を保つ必要があることです。

.. code:: c

    esp_lcd_panel_handle_t panel_handle = NULL;
    esp_lcd_rgb_panel_config_t panel_config = {
        .data_width = 16, // RGB565 in parallel mode, thus 16 bits in width
        .num_fbs = 2,     // allocate double frame buffer
        .clk_src = LCD_CLK_SRC_DEFAULT,
        .disp_gpio_num = EXAMPLE_PIN_NUM_DISP_EN,
        .pclk_gpio_num = EXAMPLE_PIN_NUM_PCLK,
        .vsync_gpio_num = EXAMPLE_PIN_NUM_VSYNC,
        .hsync_gpio_num = EXAMPLE_PIN_NUM_HSYNC,
        .de_gpio_num = EXAMPLE_PIN_NUM_DE,
        .data_gpio_nums = {
            EXAMPLE_PIN_NUM_DATA0,
            EXAMPLE_PIN_NUM_DATA1,
            EXAMPLE_PIN_NUM_DATA2,
            // other GPIOs
            // The number of GPIOs here should be the same to the value of "data_width" above
            ...
        },
        // The timing parameters should refer to your LCD spec
        .timings = {
            .pclk_hz = EXAMPLE_LCD_PIXEL_CLOCK_HZ,
            .h_res = EXAMPLE_LCD_H_RES,
            .v_res = EXAMPLE_LCD_V_RES,
            .hsync_back_porch = 40,
            .hsync_front_porch = 20,
            .hsync_pulse_width = 1,
            .vsync_back_porch = 8,
            .vsync_front_porch = 4,
            .vsync_pulse_width = 1,
        },
        .flags.fb_in_psram = true, // allocate frame buffer from PSRAM
    };
    ESP_ERROR_CHECK(esp_lcd_new_rgb_panel(&panel_config, &panel_handle));

.. _user_custom_frame_buffer:

ユーザー独自のフレームバッファ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ドライバーに割り当てさせる代わりに、ユーザーが自分のフレームバッファを渡せます。このモードでは、フレームバッファの寿命はユーザーが自分で管理します。

.. code:: c

    esp_lcd_panel_handle_t panel_handle = NULL;
    esp_lcd_rgb_panel_config_t panel_config = {
        .data_width = 16, // RGB565 in parallel mode, thus 16 bits in width
        .clk_src = LCD_CLK_SRC_DEFAULT,
        .disp_gpio_num = EXAMPLE_PIN_NUM_DISP_EN,
        .pclk_gpio_num = EXAMPLE_PIN_NUM_PCLK,
        .vsync_gpio_num = EXAMPLE_PIN_NUM_VSYNC,
        .hsync_gpio_num = EXAMPLE_PIN_NUM_HSYNC,
        .de_gpio_num = EXAMPLE_PIN_NUM_DE,
        .data_gpio_nums = {
            EXAMPLE_PIN_NUM_DATA0,
            EXAMPLE_PIN_NUM_DATA1,
            EXAMPLE_PIN_NUM_DATA2,
            // other GPIOs
            // The number of GPIOs here should be the same to the value of "data_width" above
            ...
        },
        // The timing parameters should refer to your LCD spec
        .timings = {
            .pclk_hz = EXAMPLE_LCD_PIXEL_CLOCK_HZ,
            .h_res = EXAMPLE_LCD_H_RES,
            .v_res = EXAMPLE_LCD_V_RES,
            .hsync_back_porch = 40,
            .hsync_front_porch = 20,
            .hsync_pulse_width = 1,
            .vsync_back_porch = 8,
            .vsync_front_porch = 4,
            .vsync_pulse_width = 1,
        },
        .user_fbs[0] = user_frame_buffer, // use user custom frame buffer
    };
    ESP_ERROR_CHECK(esp_lcd_new_rgb_panel(&panel_config, &panel_handle));

.. _bounce_buffer_with_single_psram_frame_buffer:

単一の PSRAM フレームバッファとバウンスバッファ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このモードは、内部メモリから「バウンスバッファ」を 2 つ、PSRAM にメインのフレームバッファを 1 つ割り当てます。有効にするには、:cpp:member:`esp_lcd_rgb_panel_config_t::fb_in_psram` フラグを設定し、:cpp:member:`esp_lcd_rgb_panel_config_t::bounce_buffer_size_px` に 0 以外の値を指定します。バウンスバッファが保持するのは表示データの数行だけで、メインのフレームバッファよりはるかに小さくて済みます。LCD 周辺機能は DMA で一方のバウンスバッファからデータを読み、割り込みルーチンは CPU の DCache を使って、メインの PSRAM フレームバッファからもう一方のバウンスバッファへデータをコピーします。LCD 周辺機能がバウンスバッファの読み出しを終えると、バッファの役割が入れ替わり、CPU はもう一方を埋められます。このモードの利点は、より高いピクセルクロック周波数を実現できることです。バウンスバッファは EDMA 経路の FIFO より大きいため、短い帯域のスパイクに対してもより堅牢です。欠点は CPU 使用量が大きく増えることと、OTA やメインフラッシュへの NVS 書き込みのように外部メモリのキャッシュが無効なとき、LCD が **動作できない** ことです。

.. note::

    このモードで性能を最適にするには、Kconfig オプション ``CONFIG_SPIRAM_XIP_FROM_PSRAM`` を有効にして、「PSRAM XIP（Execute In Place）」機能をオンにすることを強く推奨します。これにより CPU は、命令と読み取り専用データをメインフラッシュではなく PSRAM から直接取得できます。さらに、SPI 1 経由でメインフラッシュへ書き込んでいるあいだも外部メモリのキャッシュは有効なままなので、アプリケーションの更新中に OTA の進捗バーを表示できます。

.. note::

    このモードも、PSRAM の帯域が限られていることによる問題があります。たとえば描画バッファが PSRAM にあり、その内容を CPU コア 1 が内部フレームバッファへコピーしているあいだに、CPU コア 0 が DMA EOF の ISR で別のメモリコピーを行うと、両方の CPU がキャッシュ経由で PSRAM にアクセスし、帯域を共有します。これにより DMA EOF の ISR でのメモリコピー時間が大幅に増え、ドライバーがバウンスバッファを間に合うように切り替えられず、画面がずれます。ESP32-S3 では、ドライバーはこの状態を検出し、LCD の VSYNC 割り込みハンドラで再起動できます。ただし、画面のちらつきは残ることがあります。

.. code:: c

    esp_lcd_panel_handle_t panel_handle = NULL;
    esp_lcd_rgb_panel_config_t panel_config = {
        .data_width = 16, // RGB565 in parallel mode, thus 16 bits in width
        .clk_src = LCD_CLK_SRC_DEFAULT,
        .bounce_buffer_size_px = 10 * EXAMPLE_LCD_H_RES, // allocate 10 lines data as bounce buffer from internal memory
        .disp_gpio_num = EXAMPLE_PIN_NUM_DISP_EN,
        .pclk_gpio_num = EXAMPLE_PIN_NUM_PCLK,
        .vsync_gpio_num = EXAMPLE_PIN_NUM_VSYNC,
        .hsync_gpio_num = EXAMPLE_PIN_NUM_HSYNC,
        .de_gpio_num = EXAMPLE_PIN_NUM_DE,
        .data_gpio_nums = {
            EXAMPLE_PIN_NUM_DATA0,
            EXAMPLE_PIN_NUM_DATA1,
            EXAMPLE_PIN_NUM_DATA2,
            // other GPIOs
            // The number of GPIOs here should be the same to the value of "data_width" above
            ...
        },
        // The timing parameters should refer to your LCD spec
        .timings = {
            .pclk_hz = EXAMPLE_LCD_PIXEL_CLOCK_HZ,
            .h_res = EXAMPLE_LCD_H_RES,
            .v_res = EXAMPLE_LCD_V_RES,
            .hsync_back_porch = 40,
            .hsync_front_porch = 20,
            .hsync_pulse_width = 1,
            .vsync_back_porch = 8,
            .vsync_front_porch = 4,
            .vsync_pulse_width = 1,
        },
        .flags.fb_in_psram = true, // allocate frame buffer from PSRAM
    };
    ESP_ERROR_CHECK(esp_lcd_new_rgb_panel(&panel_config, &panel_handle));

.. _bounce_buffer_only:

バウンスバッファのみ
^^^^^^^^^^^^^^^^^^^^

このモードは :ref:`bounce_buffer_with_single_psram_frame_buffer` に似ていますが、LCD ドライバーが初期化する PSRAM フレームバッファはありません。代わりに、ユーザーがバウンスバッファを埋めるコールバック関数を渡します。このドライバーは、書き込まれたピクセルがどこから来たかを気にしないため、コールバックでは、たとえばより小さい 8 ビット/ピクセルの PSRAM フレームバッファから 16 ビットの LCD へその場で変換したり、フレームバッファを持たずに手続き的にグラフィックスを生成したりできます。このオプションは、:cpp:member:`esp_lcd_rgb_panel_config_t::no_fb` フラグを設定し、:cpp:member:`esp_lcd_rgb_panel_config_t::bounce_buffer_size_px` の値を指定すると選ばれます。そのあと :cpp:func:`esp_lcd_rgb_panel_register_event_callbacks` を呼んで、:cpp:member:`esp_lcd_rgb_panel_event_callbacks_t::on_bounce_empty` コールバックを登録します。

.. only:: esp32s3

    .. note::

        うまく設計された組み込みアプリケーションでは、LCD がデータを消費する速さに DMA が追いつかない状況は避けるべきです。ただし、理論上は起こり得ます。{IDF_TARGET_NAME} のハードウェアでは、DMA がデータを待つあいだ、LCD はダミーバイトを出力します。DMA が連続ストリームで動き続けると、DMA がデータを読む LCD アドレスと、LCD 周辺機能がデータを出力するアドレスがずれ、画像が **恒久的に** ずれることがあります。
        これを防ぐには、``CONFIG_LCD_RGB_RESTART_IN_VSYNC`` を有効にして、VBlank 割り込みのあいだにドライバーが DMA を自動で再起動するようにするか、:cpp:func:`esp_lcd_rgb_panel_restart` を呼んで DMA を手動で再起動します。:cpp:func:`esp_lcd_rgb_panel_restart` は DMA を直ちに再起動するのではなく、次の VSYNC イベントで DMA が再起動することに注意してください。

ビットマップ描画のフック関数
----------------------------

DMA2D で 2D ビットマップのコピーを高速化したい場合、ドライバーには DMA2D のビットマップコピーフックが組み込まれています。:cpp:func:`esp_lcd_rgb_panel_enable_dma2d` を呼ぶだけで有効になります。

.. code-block:: c

    ESP_ERROR_CHECK(esp_lcd_rgb_panel_enable_dma2d(panel_handle));

より高度な用途では、ビットマップ描画用の独自フックを追加できます。たとえば PPA を使った回転や拡大縮小です。

.. code-block:: c

    esp_lcd_panel_hooks_t hooks = {
        .draw_bitmap_hook = custom_draw_bitmap_hook,
    };
    ESP_ERROR_CHECK(esp_lcd_rgb_panel_register_hooks(panel_handle, &hooks, &user_ctx));

独自フックが非同期の場合、たとえばフックが PPA 転送を開始して直ちに戻り、ハードウェアがバックグラウンドでピクセル処理を続ける場合は、ハードウェアの処理が実際に終わってから :cpp:member:`esp_lcd_draw_bitmap_hook_data_t::on_hook_end` を呼びます。``on_hook_end`` は RGB パネルドライバーが実装し、``hook_data`` へ入れて渡します。自分で書く必要はなく、非同期処理が完了したときに呼んで、描画トランザクションが終わったことをドライバーへ知らせます。色転送完了のコールバックが登録されていれば、そのときにも呼ばれます。

パネルドライバーは、前の描画が終わるのを待ちません。同期は独自フックの責任です。最も単純な方法は、次の例のように描画を直列化することです（前の描画が終わる前に新しい描画を始めない）。PPA のようなアクセラレータのトランザクションキューを使って複数の描画を同時に投入したい場合は、トランザクションごとに別の ``hook_data`` のコピーを保持し、ハードウェアが完了するまでソースバッファを有効なままにし、重なる転送先領域を注意深く扱ってください。

次の抜粋は非同期の独自フックです。PPA を開始して直ちに戻り、PPA の完了コールバックから ``on_hook_end`` を呼びます。例ではセマフォで描画を直列化し、同時に進行する描画は 1 つだけにします。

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

        // on_hook_end is provided by the RGB panel driver; just call it when done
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

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/lcd/rgb_lcd.html>`_
