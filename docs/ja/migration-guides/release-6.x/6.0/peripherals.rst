周辺機能
============

:link_to_translation:`en:[English]`

共通の変更
--------------

レガシードライバーの依存関係の削除
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

レガシーのドライバーコンポーネント :component:`driver` は非推奨となり、次のドライバーコンポーネントへの公開依存を含まなくなりました。

.. list::
    :class: no-bullet

    - :component:`esp_driver_ana_cmpr`
    - :component:`esp_driver_dac`
    - :component:`esp_driver_gptimer`
    - :component:`esp_driver_i2s`
    - :component:`esp_driver_ledc`
    - :component:`esp_driver_mcpwm`
    - :component:`esp_driver_parlio`
    - :component:`esp_driver_pcnt`
    - :component:`esp_driver_rmt`
    - :component:`esp_driver_sdio`
    - :component:`esp_driver_sdm`
    - :component:`esp_driver_sdmmc`
    - :component:`esp_driver_sdspi`
    - :component:`esp_driver_spi`
    - :component:`esp_driver_tsens`
    - :component:`esp_driver_twai`
    - :component:`esp_driver_uart`
    - :component:`esp_driver_usb_serial_jtag`

プロジェクトがレガシーの :component:`driver` コンポーネントを使っている場合は、:component:`driver` コンポーネントへの依存を削除し、新しいドライバーコンポーネント（通常は ``esp_driver_xxx``）への依存をプロジェクトに追加することを強く推奨します。

レガシーの :component:`driver` コンポーネントを残す必要がある場合（たとえば、プロジェクトがレガシーの ``i2c`` ドライバーに依存している場合）は、プロジェクトの依存リスト（通常は ``<project_root>/main/CMakeLists.txt``）に :component:`driver` コンポーネントを残し、:component:`driver` に含まれなくなったコンポーネント依存を、必要に応じて手動で追加してください。

すべてのドライバーの ``io_loop_back`` 設定が削除されました
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

異なるドライバーオブジェクトは同じ GPIO 番号を共有でき、より複雑な機能を実現できます。たとえば、RMT ペリフェラルの TX チャネルと RX チャネルを同じ GPIO にバインドして、1-Wire バスの読み書きタイミングを模擬できます。以前のバージョンでは、この「ループバック」機能を実現するために、ドライバーで ``io_loop_back`` 設定を構成する必要がありました。この設定は削除されました。異なるドライバーで同じ GPIO 番号を設定するだけで、同じ機能を実現できます。

ペリフェラルのクロックゲーティング
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ペリフェラルのクロックゲーティングはドライバー層で管理されます。ユーザーがペリフェラルモジュールのクロックゲーティングを手動で扱う必要はありません。対応する API は、非公開ヘッダーファイル ``esp_private/periph_ctrl.h`` からインクルードされます。同じ目的の別のヘッダーファイル ``driver/periph_ctrl.h`` は削除されました。

RTC サブシステムの制御
~~~~~~~~~~~~~~~~~~~~~~~~~~

低消費電力モジュールは通常、割り込み番号などの共通リソースを共有します。競合を避けるため、これらの共有リソースを容易に管理する非公開 API が ``esp_private/rtc_ctrl.h`` ヘッダーファイルに用意されています。同じ目的の別のヘッダーファイル ``driver/rtc_cntl.h`` は削除されました。

ドライバーヘッダーファイルからの FreeRTOS 依存の削除
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

v6.0 以降、IDF ドライバーの移植性を高めるため、すべての公開ドライバーヘッダーファイルはオペレーティングシステム固有（FreeRTOS）のヘッダーをインクルードしなくなりました。そのため、この暗黙のインクルードに依存していたアプリケーションコードは、v6.0 以降では対応する FreeRTOS ヘッダーを明示的にインクルードする必要があります。

ADC
-------

レガシー ADC ドライバー ``driver/adc.h`` はバージョン 5.0 から非推奨です（`5.0 の ADC の節（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/migration-guides/release-5.x/5.0/peripherals.html#deprecate_adc_driver>`_ を参照）。バージョン 6.0 以降、レガシードライバーは完全に削除されました。新しいドライバーは :component:`esp_adc` にあり、ヘッダーファイルのパスは ``esp_adc/adc_oneshot.h``、``esp_adc/adc_continuous.h``、``esp_adc/adc_cali.h``、``esp_adc/adc_cali_scheme.h`` です。

RMT
-------

設定構造体 :cpp:type:`rmt_tx_channel_config_t` の ``io_od_mode`` メンバーは削除されました。オープンドレインモードを使う場合は、:func:`gpio_od_enable` 関数を手動で呼ぶ必要があります。

.. only:: SOC_MCPWM_SUPPORTED

    MCPWM
    ---------

    設定構造体 :cpp:type:`mcpwm_generator_config_t` の ``io_od_mode`` メンバーは削除されました。オープンドレインモードを使う場合は、:func:`gpio_od_enable` 関数を手動で呼ぶ必要があります。

    次の設定構造体から ``pull_up`` と ``pull_down`` メンバーが削除されました。IO のプルアップ抵抗とプルダウン抵抗を設定するには、:func:`gpio_set_pull_mode` 関数を手動で呼ぶ必要があります。

    .. list::

        - :cpp:type:`mcpwm_generator_config_t`
        - :cpp:type:`mcpwm_gpio_fault_config_t`
        - :cpp:type:`mcpwm_gpio_sync_src_config_t`
        - :cpp:type:`mcpwm_capture_channel_config_t`

    デフォルトの MCPWM グループクロック分周器は 1 に変更されました。これにより、より高いデフォルト分解能を得られます。

    レガシー MCPWM ドライバーの削除
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    レガシー MCPWM ドライバー ``driver/mcpwm.h`` はバージョン 5.0 から非推奨です（`5.0 の MCPWM の節（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/migration-guides/release-5.x/5.0/peripherals.html#deprecate_mcpwm_legacy_driver>`_ を参照）。バージョン 6.0 以降、レガシードライバーは完全に削除されました。新しいドライバーは :component:`esp_driver_mcpwm` にあり、ヘッダーファイルのパスは ``driver/mcpwm_prelude`` です。

    可変長引数ジェネレーター API の削除
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    このリリースでは、レガシーの可変長引数（「varg」）ジェネレーター API が削除されました。ジェネレーターのアクション設定に可変長引数形式の呼び出しを使っていたコードは、明示的で型付けされた API へ移行する必要があります。これらの API は設定構造体と、型が明確なセッター関数を使います（たとえば :cpp:type:`mcpwm_generator_config_t`、:cpp:type:`mcpwm_gen_timer_event_action_t`、:cpp:type:`mcpwm_generator_set_action_on_timer_event`）。

    移行手順（概要）:

    - 可変長引数形式のアクション設定を、ヘルパー構造体やマクロと専用のセッター関数に置き換えます::

        .. code-block:: c

            /* Old (varg) */
            mcpwm_generator_set_actions_on_compare_event(my_generator,
                MCPWM_GEN_COMPARE_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, my_comparator, MCPWM_GEN_ACTION_LOW),
                MCPWM_GEN_COMPARE_EVENT_ACTION(MCPWM_TIMER_DIRECTION_DOWN, my_comparator, MCPWM_GEN_ACTION_HIGH),
                MCPWM_GEN_COMPARE_EVENT_ACTION_END());

            /* New */
            mcpwm_generator_set_action_on_compare_event(my_generator,
                MCPWM_GEN_COMPARE_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, my_comparator, MCPWM_GEN_ACTION_LOW));
            mcpwm_generator_set_action_on_compare_event(my_generator,
                MCPWM_GEN_COMPARE_EVENT_ACTION(MCPWM_TIMER_DIRECTION_DOWN, my_comparator, MCPWM_GEN_ACTION_HIGH));

GPIO
--------

- :func:`gpio_iomux_in` と :func:`gpio_iomux_out` は :func:`gpio_iomux_input` と :func:`gpio_iomux_output` に置き換えられ、内部使用専用の非公開 API として ``esp_private/gpio.h`` ヘッダーファイルへ移動しました。

- ``components/esp_rom/esp32xx/include/esp32xx/rom/gpio.h`` にあるすべての GPIO ROM API に ``rom_`` プレフィックスが追加されました。たとえば、:func:`gpio_iomux_in` は :func:`rom_gpio_iomux_in` になりました。

- ``MAX_PAD_GPIO_NUM``、``MAX_GPIO_NUM``、``DIG_IO_HOLD_BIT_SHIFT`` マクロは削除されました。

- :func:`gpio_uninstall_isr_service` に :cpp:type:`esp_err_t` 戻り値の型が追加されました。

GPIO ディープスリープウェイクアップ API の削除
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

次の GPIO ドライバー API は削除されました。

- :func:`gpio_deep_sleep_wakeup_enable`。代わりに :func:`gpio_wakeup_enable_on_hp_periph_powerdown_sleep` を使ってください
- :func:`gpio_deep_sleep_wakeup_disable`。代わりに :func:`gpio_wakeup_disable_on_hp_periph_powerdown_sleep` を使ってください

非推奨マクロ ``GPIO_IS_DEEP_SLEEP_WAKEUP_VALID_GPIO()`` は削除されました。代わりに ``GPIO_IS_HP_PERIPH_PD_WAKEUP_VALID_IO()`` を使ってください。

**移行例:**

旧コード:

.. code-block:: c

    #include "driver/gpio.h"

    // Enable GPIO wakeup
    gpio_deep_sleep_wakeup_enable(GPIO_NUM_0, GPIO_INTR_LOW_LEVEL);

    // Check validity
    if (GPIO_IS_DEEP_SLEEP_WAKEUP_VALID_GPIO(GPIO_NUM_0)) {
        // ...
    }

新コード:

.. code-block:: c

    #include "driver/gpio.h"

    // Enable GPIO wakeup (works for both deep sleep and light sleep with peripheral powerdown)
    gpio_wakeup_enable_on_hp_periph_powerdown_sleep(GPIO_NUM_0, GPIO_INTR_LOW_LEVEL);

    // Check validity
    if (GPIO_IS_HP_PERIPH_PD_WAKEUP_VALID_IO(GPIO_NUM_0)) {
        // ...
    }

詳細は、システム移行ガイドの :ref:`GPIO ウェイクアップ API の変更 <gpio_wakeup_api_changes>` 節を参照してください。

LEDC
--------

- :func:`ledc_timer_set` は削除されました。代わりに :func:`ledc_timer_config` または :func:`ledc_set_freq` を使ってください。

- ``LEDC_APB_CLK_HZ`` と ``LEDC_REF_CLK_HZ`` は削除されました。

- ``LEDC_SLOW_CLK_RTC8M`` マクロは削除されました。代わりに ``LEDC_SLOW_CLK_RC_FAST`` を使ってください。

- esp_driver_ledc の公開必須コンポーネントから esp_driver_gpio が削除されました。

- :func:`ledc_isr_register` は非推奨になりました。LEDC の割り込み処理はドライバー自身が実装するため、必要な場合にのみイベントコールバックを登録してください。

- :cpp:member:`ledc_channel_config_t::intr_type` は非推奨になりました。`LEDC_INTR_FADE_END` 割り込みの有効／無効の制御は、ドライバーが内部で扱います。ユーザーは引き続き :cpp:func:`ledc_cb_register` で、この割り込みのコールバックを登録できます。

- :cpp:enumerator:`soc_periph_ledc_clk_src_legacy_t::LEDC_USE_RTC8M_CLK` は削除されました。代わりに ``LEDC_USE_RC_FAST_CLK`` を使ってください。

UART
--------

- ``UART_FIFO_LEN`` マクロは削除されました。代わりに ``UART_HW_FIFO_LEN`` を使ってください。

- ``soc/uart_channel.h`` ヘッダーファイルは削除されました。すべての UART GPIO 検索マクロは ``soc/uart_pins.h`` にあります。たとえば、``UART_NUM_0_TXD_DIRECT_GPIO_NUM`` は ``U0TXD_GPIO_NUM`` と同等です。

.. only:: SOC_I2C_SUPPORTED

    I2C
    -------

    レガシー I2C ドライバーのサポート終了
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    .. warning::

        レガシー I2C ドライバー（``driver/i2c.h``）は、ESP-IDF v6.0 で **サポート終了（EOL）** とマークされ、**v7.0 で削除される予定** です。

        - ESP-IDF は、レガシードライバーに対する更新、バグ修正、セキュリティパッチを適時には提供しません。
        - 新しい I2C ドライバー ``driver/i2c_master.h`` と ``driver/i2c_slave.h`` への移行を強く推奨します。
        - コンパイル時の警告を一時的に抑止するには、``CONFIG_I2C_SUPPRESS_DEPRECATE_WARN`` を有効にしてください。

    新しい I2C ドライバーは、改善されたスレーブ機能とマスター機能を提供します。詳細は `5.2 の I2C 移行ガイド（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/migration-guides/release-5.x/5.2/peripherals.html#migration_guide_i2c_driver_5_2>`_ と :doc:`I2C ドライバープログラミングガイド <../../../api-reference/peripherals/i2c>` を参照してください。

    I2C スレーブドライバーの更新
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    I2C スレーブドライバーは v5.4 で再設計されました。現在のバージョンでは、古い I2C スレーブドライバーは削除されています。

    概念上の主な変更
    ^^^^^^^^^^^^^^^^^^^^

    - 以前は、I2C スレーブドライバーが能動的な読み書きを行っていました。新しいバージョンでは、これらの操作はマスターのイベントでトリガーされるコールバックを介して受動的に扱われ、標準的な I2C スレーブの動作に合わせています。

    使い方の主な変更
    ^^^^^^^^^^^^^^^^^^^^

    - ``i2c_slave_receive`` は削除されました。新しいドライバーでは、データの受信はコールバックで扱います。
    - ``i2c_slave_transmit`` は ``i2c_slave_write`` に置き換えられました。
    - ``i2c_slave_write_ram`` は削除されました。
    - ``i2c_slave_read_ram`` は削除されました。

    I2C マスタードライバーの更新
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    I2C マスタードライバーの API 定義にも、いくつかの変更があります。

    使い方の主な変更
    ^^^^^^^^^^^^^^^^^^^^

    次の関数は、バスから NACK を検出したときに ``ESP_ERR_INVALID_STATE`` ではなく ``ESP_ERR_INVALID_RESPONSE`` を返すようになりました。

    - ``i2c_master_transmit``
    - ``i2c_master_multi_buffer_transmit``
    - ``i2c_master_transmit_receive``
    - ``i2c_master_execute_defined_operations``

レガシータイマーグループドライバーの削除
--------------------------------------------

レガシータイマーグループドライバー ``driver/timer.h`` はバージョン 5.0 から非推奨です（`5.0 のタイマの節（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/migration-guides/release-5.x/5.0/peripherals.html#deprecate_gptimer_legacy_driver>`_ を参照）。バージョン 6.0 以降、レガシードライバーは完全に削除されました。新しいドライバーは :component:`esp_driver_gptimer` にあり、ヘッダーファイルのパスは ``driver/gptimer.h`` です。

.. only:: SOC_I2S_SUPPORTED

    レガシー I2S ドライバーの削除
    ---------------------------------

    - レガシーの i2s ドライバー ``driver/i2s.h`` はバージョン 5.0 から非推奨です（`5.0 の I2S の節（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/migration-guides/release-5.x/5.0/peripherals.html#deprecate_i2s_legacy_driver>`_ を参照）。バージョン 6.0 以降、レガシードライバーは完全に削除されました。新しいドライバーは :component:`esp_driver_i2s` にあり、ヘッダーファイルのパスは ``driver/i2s_std.h``、``driver/i2s_pdm.h``、``driver/i2s_tdm.h`` です。
    - API ``i2s_set_adc_mode``、``i2s_adc_enable``、``i2s_adc_disable`` はバージョン 5.0 から非推奨です。バージョン 6.0 以降、これらの API は完全に削除されました。

.. only:: SOC_PCNT_SUPPORTED

    レガシー PCNT ドライバーの削除
    ----------------------------------

    レガシー PCNT ドライバー ``driver/pcnt.h`` はバージョン 5.0 から非推奨です（`5.0 の PCNT の節（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/migration-guides/release-5.x/5.0/peripherals.html#deprecate_pcnt_legacy_driver>`_ を参照）。バージョン 6.0 以降、レガシードライバーは完全に削除されました。新しいドライバーは :component:`esp_driver_pcnt` にあり、ヘッダーファイルのパスは ``driver/pulse_cnt.h`` です。

    PCNT の GPIO プルアップ／プルダウン設定
    -------------------------------------------

    新しい PCNT ドライバーは、エッジ、レベル、クリア信号に使う GPIO の内部プルアップ／プルダウン抵抗を、有効または無効にしなくなりました。入力信号に決まったアイドルレベルが必要な場合は、対応する GPIO API を呼んで GPIO のプルモードを明示的に設定してください。

.. only:: SOC_RMT_SUPPORTED

    レガシー RMT ドライバーの削除
    ---------------------------------

    レガシー RMT ドライバー ``driver/rmt.h`` はバージョン 5.0 から非推奨です（`5.0 の RMT の節（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/migration-guides/release-5.x/5.0/peripherals.html#deprecate_rmt_legacy_driver>`_ を参照）。バージョン 6.0 以降、レガシードライバーは完全に削除されました。新しいドライバーは :component:`esp_driver_rmt` にあり、ヘッダーファイルのパスは ``driver/rmt_tx.h``、``driver/rmt_rx.h``、``driver/rmt_encoder.h`` です。

DMA ドライバー
------------------

- DMA コアドライバーは、元の ``esp_hw_support`` コンポーネントから分離され、独立した ``esp_driver_dma`` コンポーネントとして提供されるようになりました。``esp_async_memcpy.h`` と ``esp_dma_utils.h`` のドライバーを使っている場合は、プロジェクトに ``esp_driver_dma`` コンポーネントへの依存を追加してください。
- ``GDMA_ISR_IRAM_SAFE`` Kconfig オプションは、潜在的なリスクのため削除されました。キャッシュが無効な期間における各 DMA チャネルの割り込み動作は、互いに独立しています。
- ``gdma_new_channel`` は削除されました。GDMA チャネルを要求するときは、バス種別に応じて ``gdma_new_ahb_channel`` または ``gdma_new_axi_channel`` を使ってください。
- :cpp:type:`async_memcpy_config_t` から ``sram_trans_align`` と ``psram_trans_align`` メンバーが削除されました。DMA バースト転送サイズを設定するには、:cpp:member:`async_memcpy_config_t::dma_burst_size` を使ってください。
- ``esp_dma_capable_malloc`` と ``esp_dma_capable_calloc`` 関数は削除されました。DMA とキャッシュアライメントに適したメモリを割り当てるには、:component_file:`heap/include/esp_heap_caps.h` の :cpp:func:`heap_caps_malloc` と :cpp:func:`heap_caps_calloc` を、``MALLOC_CAP_DMA|MALLOC_CAP_CACHE_ALIGNED`` と一緒に使ってください。

SDMMC
---------

- :cpp:type:`sdmmc_host_t` 構造体の ``get_dma_info`` メンバー、ならびに ``sdspi_host_get_dma_info`` と ``sdmmc_host_get_dma_info`` 関数は削除されました。DMA の設定はドライバーが内部で扱うようになりました。

.. only:: SOC_DAC_SUPPORTED

    レガシー DAC ドライバーの削除
    ---------------------------------

    レガシー DAC ドライバー ``driver/dac.h`` はバージョン 5.1 から非推奨です（`5.1 の DAC の節（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/migration-guides/release-5.x/5.1/peripherals.html#deprecate_dac_legacy_driver>`_ を参照）。バージョン 6.0 以降、レガシードライバーは完全に削除されました。新しいドライバーは :component:`esp_driver_dac` にあり、ヘッダーファイルのパスは ``driver/dac_oneshot.h``、``driver/dac_continuous.h``、``driver/dac_cosine.h`` です。

.. only:: SOC_TEMP_SENSOR_SUPPORTED

    レガシー温度センサードライバーの削除
    ----------------------------------------

    レガシー温度センサードライバー ``driver/temp_sensor.h`` はバージョン 5.0 から非推奨です（`5.0 の温度センサーの節（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/migration-guides/release-5.x/5.0/peripherals.html#deprecate_tsens_legacy_driver>`_ を参照）。バージョン 6.0 以降、レガシードライバーは完全に削除されました。新しいドライバーは :component:`esp_driver_tsens` にあり、ヘッダーファイルのパスは ``driver/temperature_sensor.h`` です。

.. only:: SOC_SDM_SUPPORTED

    レガシーシグマデルタ変調ドライバーの削除
    --------------------------------------------

    レガシーのシグマデルタ変調ドライバー ``driver/sigmadelta.h`` はバージョン 5.0 から非推奨です（`5.0 の SDM の節（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/migration-guides/release-5.x/5.0/peripherals.html#deprecate_sdm_legacy_driver>`_ を参照）。バージョン 6.0 以降、レガシードライバーは完全に削除されました。新しいドライバーは :component:`esp_driver_sdm` にあり、ヘッダーファイルのパスは ``driver/sdm.h`` です。

    - :func:`sdm_channel_set_duty` は削除されました。代わりに :func:`sdm_channel_set_pulse_density` を使ってください。

LCD
-------

- LCD ドライバーの GPIO 番号の型は、``int`` からより型安全な ``gpio_num_t`` に変更されました。たとえば、GPIO 番号として ``5`` を使う代わりに、``GPIO_NUM_5`` を使う必要があります。
- :cpp:type:`esp_lcd_i80_bus_config_t` 構造体の ``psram_trans_align`` と ``sram_trans_align`` メンバーは、DMA バースト転送サイズを設定する :cpp:member:`esp_lcd_i80_bus_config_t::dma_burst_size` メンバーに置き換えられました。
- :cpp:type:`esp_lcd_rgb_panel_config_t` 構造体の ``psram_trans_align`` と ``sram_trans_align`` メンバーも、DMA バースト転送サイズを設定する :cpp:member:`esp_lcd_rgb_panel_config_t::dma_burst_size` メンバーに置き換えられました。
- :cpp:type:`esp_lcd_panel_dev_config_t` 構造体の ``color_space`` と ``rgb_endian`` 設定オプションは、RGB 要素の順序を設定する :cpp:member:`esp_lcd_panel_dev_config_t::rgb_ele_order` メンバーに置き換えられました。対応する型 ``lcd_color_rgb_endian_t`` と ``esp_lcd_color_space_t`` も削除されました。代わりに :cpp:type:`lcd_rgb_element_order_t` を使ってください。
- ``esp_lcd_panel_disp_off`` 関数は削除されました。表示のオン／オフを制御するには、:func:`esp_lcd_panel_disp_on_off` 関数を使ってください。
- :cpp:type:`esp_lcd_rgb_panel_event_callbacks_t` の ``on_bounce_frame_finish`` メンバーは、完全なフレームバッファを安全に再利用できることを示す :cpp:member:`esp_lcd_rgb_panel_event_callbacks_t::on_frame_buf_complete` に置き換えられました。
- I2C インターフェース向けの LCD IO 層ドライバーには、以前は新しい I2C マスターバスドライバーとレガシーの I2C マスターバスドライバーに基づく 2 つの実装がありました。レガシー I2C ドライバーが非推奨になるのに伴い、LCD IO 層でのサポートは削除されました。現在は ``driver/i2c_master.h`` が提供する API だけが使われます。
- :cpp:type:`esp_lcd_dpi_panel_config_t` 構造体の ``pixel_format`` メンバーは削除されました。MIPI DSI ドライバーの入力ピクセルデータ形式を設定するには、:cpp:member:`esp_lcd_dpi_panel_config_t::in_color_format` だけを使うことを推奨します。
- :cpp:type:`esp_lcd_rgb_panel_config_t` 構造体の ``bits_per_pixel`` メンバーは削除されました。内部フレームバッファの色深度は、:cpp:member:`esp_lcd_rgb_panel_config_t::in_color_format` メンバーによって決まります。
- ``esp_lcd_dpi_panel_set_color_conversion`` 関数は、YUV から RGB への色変換プロファイルを設定する :cpp:func:`esp_lcd_dpi_panel_set_yuv_conversion` に置き換えられました。
- :cpp:func:`esp_lcd_rgb_panel_set_yuv_conversion` 関数のシグネチャが変わりました。設定型 ``esp_lcd_yuv_conv_config_t`` は :cpp:type:`esp_lcd_color_conv_yuv_config_t` に置き換えられました。
- NT35510 LCD デバイスドライバーは ESP-IDF から移動し、`ESP コンポーネントレジストリ <https://components.espressif.com/components/espressif/esp_lcd_nt35510/versions/1.0.0/readme>`__ で公開されています。プロジェクトが NT35510 ドライバーを使う場合は、``idf.py add-dependency "espressif/esp_lcd_nt35510"`` を実行してプロジェクトに追加できます。
- :cpp:type:`esp_lcd_dpi_panel_config_t` の ``use_dma2d`` メンバーは削除されました。DPI パネルで DMA2D を有効にするには、:func:`esp_lcd_dpi_panel_enable_dma2d` 関数を使ってください。DMA2D を使わない場合、バイナリサイズを約 10KB 削減できます。

色の型
----------

``components/hal/include/hal/color_types.h`` ヘッダーファイルにある次の型は削除されました。代わりに FourCC 形式（:cpp:type:`esp_color_fourcc_t`）を使ってください。

- :cpp:type:`color_space_t`。色空間の列挙型は削除されました。色空間とピクセル形式を指定するには、FourCC 形式を使ってください。
- :cpp:type:`color_space_pixel_format_t`。色空間のピクセル形式を表す共用体は削除されました。ピクセル形式を指定するには、:cpp:type:`esp_color_fourcc_t` 型と対応する FourCC マクロ定義を使ってください。

移行例:

.. code-block:: c

    /* Old */
    color_space_pixel_format_t format = {
        .color_space = COLOR_SPACE_RGB,
        .pixel_format = COLOR_PIXEL_RGB565
    };

    /* New */
    esp_color_fourcc_t format = ESP_COLOR_FOURCC_RGB565;

SPI
-------

- ``CONFIG_SPI_MASTER_IN_IRAM`` オプションは、menuconfig でデフォルトでは非表示になり、``CONFIG_FREERTOS_IN_IRAM`` に依存します。この変更は、IRAM 内の SPI 関数がフラッシュに配置された FreeRTOS 関数を呼んだときにクラッシュする可能性を防ぐためのものです。
- SPI マスターの IRAM 最適化を有効にするには、次のとおりです。

    1. menuconfig で ``Component config`` → ``FreeRTOS`` → ``Port`` に移動します。
    2. ``Place FreeRTOS functions in IRAM`` （``CONFIG_FREERTOS_IN_IRAM``）を有効にします。
    3. menuconfig で ``Component config`` → ``ESP-Driver:SPI Configurations`` に移動します。
    4. ``Place transmitting functions of SPI master into IRAM`` （``CONFIG_SPI_MASTER_IN_IRAM``）を有効にします。

    .. note::

        ``CONFIG_FREERTOS_IN_IRAM`` を有効にすると、IRAM の使用量が増える点に注意してください。SPI の性能を最適化するときは、このトレードオフを考慮してください。

- ESP32 と ESP32S2 の、非推奨だった HSPI および VSPI 関連の IOMUX ピンマクロは削除されました。

PSRAM
---------

非推奨のヘッダーファイル ``esp_spiram.h`` は削除されました。代わりに ``esp_psram.h`` を使ってください。

SPI フラッシュドライバー
----------------------------

- 非推奨の ``enum`` 型 ``esp_flash_speed_t`` は削除されました。メインフラッシュの速度は ``CONFIG_ESPTOOLPY_FLASHFREQ`` オプションで制御します。
- 非推奨のヘッダーファイル ``esp_spi_flash.h`` は削除されました。代わりに ``spi_flash_mmap.h`` を使ってください。
- 非推奨の API ``spi_flash_dump_counters`` は削除されました。代わりに :cpp:func:`esp_flash_dump_counters` を使ってください。
- 非推奨の API ``spi_flash_get_counters`` は削除されました。代わりに :cpp:func:`esp_flash_get_counters` を使ってください。
- 非推奨の API ``spi_flash_reset_counters`` は削除されました。代わりに :cpp:func:`esp_flash_reset_counters` を使ってください。
- ``esp_flash_os_functions_t::start`` に新しい引数 ``flags`` が追加されました。呼び出し側と実装側は、この引数を適切に扱う必要があります。
- Kconfig オプション ``CONFIG_SPI_FLASH_ROM_DRIVER_PATCH`` は削除されました。このオプションが広く使われる可能性は低く、誤用すると深刻な問題を引き起こす可能性があるため、削除することになりました。

ヘッダーファイルの再編成
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

いくつかの内部ヘッダーファイルは、可視性と想定される用途をよりよく反映するよう再編成されました。

- **フラッシュチップドライバー関連のヘッダー** は ``esp_flash_chips/`` ディレクトリへ移動しました。
  - ``spi_flash_chip_driver.h``
  - ``spi_flash_chip_*.h``
  - ``spi_flash_defs.h``
  - ``spi_flash_override.h``
  - ``esp_flash_types.h``
  - ``esp_flash_t`` 構造体の定義は ``esp_flash.h`` から ``esp_flash_chips/esp_flash_types.h`` へ移動しました。アプリケーションは構造体メンバーに直接アクセスしないでください。代わりに公開 API を使ってください（たとえば、``chip->size`` に直接アクセスする代わりに :cpp:func:`esp_flash_get_size` を使います）。
  - ``esp_flash_os_functions_t`` 構造体の定義は ``esp_flash.h`` から ``esp_flash_chips/esp_flash_types.h`` へ移動しました。
  - ``spi_flash_chip_t`` 型の前方宣言は、``esp_flash.h`` とすべての ROM ヘッダー（``components/esp_rom/esp32xx/include/esp32xx/rom/esp_flash.h``）から削除されました。この型は ``esp_flash_chips/esp_flash_types.h`` でのみ定義されるようになりました。アプリケーションはこの型を直接使わないでください。カスタムチップドライバーの実装だけを想定しています。

  .. note::

      ``esp_flash_chips/`` のヘッダーは **半公開** です。サポートされていないフラッシュチップ向けのカスタムチップドライバーを実装する必要がある上級ユーザーを想定していますが、**安定版 API とはみなされず**、予告なく変更されることがあります。ほとんどのユースケースでは、代わりに ``esp_flash.h`` の公開 API を使ってください。詳細は :doc:`SPI フラッシュのオーバーライドドライバー <../../../api-reference/peripherals/spi_flash/spi_flash_override_driver>` を参照してください。

- **内部ヘッダー** は ``esp_private/`` ディレクトリへ移動し、公開（安定版）ヘッダーファイルには含まれなくなりました。
  - ``esp_flash_internal.h``
  - ``memspi_host_driver.h``

タッチエレメント
--------------------

``touch_element`` コンポーネントは `ESP コンポーネントレジストリ <https://components.espressif.com/components/espressif/touch_element/versions/1.0.0/readme>`__ へ移動しました。

``idf.py add-dependency "espressif/touch_element"`` を実行して、この依存をプロジェクトに追加できます。

タッチセンサー
------------------

バージョン 3 のタッチセンサーの ``touch_sensor_sample_config_t::bypass_shield_output`` メンバーは、バージョン 3 のハードウェアでサポートされていないため削除されました。

ULP タッチドライバーから、レガシータッチセンサードライバーへの依存が削除されました。タッチチャネル ID を示すには、``touch_pad_t`` の代わりに ``int`` を使う必要があります。

I2S
-------

- ``i2s_port_t`` 型は削除されました。代わりに ``int`` 型を使ってください。列挙子 ``I2S_NUM_0``、``I2S_NUM_1``、``I2S_NUM_2``、``I2S_NUM_AUTO`` は、互換性を保つためマクロ定義に置き換えられました。

USB
-------

``usb`` コンポーネントは `ESP コンポーネントレジストリ <https://components.espressif.com/components/espressif/usb>`__ へ移動しました。

``idf.py add-dependency "espressif/usb"`` を実行して、この依存をプロジェクトに追加できます。

.. only:: SOC_TWAI_SUPPORTED

    TWAI
    --------

    TWAI はバージョン 5.5 で新しいドライバーインターフェースを提供し、より柔軟な設定と豊富な機能をサポートします。レガシードライバーの使用は推奨されなくなりました。移行については、5.5 の移行ガイド :doc:`TWAI 移行ガイド <../../release-5.x/5.5/peripherals>` と、新しいドライバーのプログラミングガイド :doc:`TWAI ドライバープログラミングガイド <../../../api-reference/peripherals/twai>` を参照してください。

    レガシードライバーを引き続き使う必要がある場合は、設定オプション ``CONFIG_TWAI_SUPPRESS_DEPRECATE_WARN`` を有効にして、非推奨警告を抑止できます。
