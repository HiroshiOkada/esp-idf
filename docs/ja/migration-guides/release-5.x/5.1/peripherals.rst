周辺機能
==========

:link_to_translation:`en:[English]`

.. only:: SOC_DAC_SUPPORTED

    .. _deprecate_dac_legacy_driver:

    DAC
    -----

    DAC ドライバーは再設計されました（:doc:`DAC API リファレンス <../../../api-reference/peripherals/dac>` を参照）。インターフェースを統一し、DAC ペリフェラルの用途を広げることが目的です。新しいドライバー API の使用を推奨しますが、レガシードライバーは従来のインクルードパス ``driver/dac.h`` で引き続き利用できます。ただし、既定では ``driver/dac.h`` をインクルードすると、``The legacy DAC driver is deprecated, please use 'driver/dac_oneshot.h', 'driver/dac_cosine.h' or 'driver/dac_continuous.h' instead`` のようなビルド警告が出ます。この警告は、Kconfig オプション ``CONFIG_DAC_SUPPRESS_DEPRECATE_WARN`` で抑制できます。

    概念と使い方における主な破壊的変更は、次のとおりです。

    概念における破壊的変更
    ~~~~~~~~~~~~~~~~~~~~~~~~

    - ハードウェアチャネルの識別に使われていた ``dac_channel_t`` は、ユーザースペースから削除されました。チャネルのインデックスは ``0`` から始まるため、代わりに `DAC_CHAN_0` と `DAC_CHAN_1` を使ってください。新しいドライバーでは、:cpp:type:`dac_channel_mask_t` を使って DAC チャネルを選択できます。これらのチャネルは、:cpp:type:`dac_channels_handle_t` で表される同一のチャネルグループに割り当てることができます。
    - ``dac_cw_scale_t`` は、レガシードライバーと新しいドライバーを切り離すため、:cpp:type:`dac_cosine_atten_t` に置き換えられました。
    - ``dac_cw_phase_t`` は :cpp:type:`dac_cosine_phase_t` に置き換えられました。列挙値は、位相角そのものになりました。
    - ``dac_cw_config_t`` は :cpp:type:`dac_cosine_config_t` に置き換えられました。ただし ``en_ch`` フィールドは、チャネルグループの割り当て時に指定するため、削除されました。

    .. only:: esp32s2

        - ``dac_digi_convert_mode_t`` は削除されました。ドライバーは、:cpp:func:`dac_channels_write_continuously` または :cpp:func:`dac_channels_write_cyclically` を呼び出すことで、DMA データを異なる方法で送信できるようになりました。
        - ``dac_digi_config_t`` は :cpp:type:`dac_continuous_config_t` に置き換えられました。

    使い方における破壊的変更
    ~~~~~~~~~~~~~~~~~~~~~~~~~~

    - ``dac_pad_get_io_num`` は削除されました。
    - ``dac_output_voltage`` は :cpp:func:`dac_oneshot_output_voltage` に置き換えられました。
    - ``dac_output_enable`` は削除されました。ワンショットモードでは、チャネルを割り当てたあと有効になります。
    - ``dac_output_disable`` は削除されました。ワンショットモードでは、チャネルを削除する前に無効になります。
    - ``dac_cw_generator_enable`` は :cpp:func:`dac_cosine_start` に置き換えられました。
    - ``dac_cw_generator_disable`` は :cpp:func:`dac_cosine_stop` に置き換えられました。
    - ``dac_cw_generator_config`` は :cpp:func:`dac_cosine_new_channel` に置き換えられました。

    .. only:: esp32

        - ``dac_i2s_enable`` は :cpp:func:`dac_continuous_enable` に置き換えられましたが、先に :cpp:func:`dac_continuous_new_channels` で連続 DAC チャネルを割り当てる必要があります。
        - ``dac_i2s_disable`` は :cpp:func:`dac_continuous_disable` に置き換えられました。

    .. only:: esp32s2

        - ``dac_digi_init`` と ``dac_digi_controller_config`` は :cpp:func:`dac_continuous_new_channels` に統合されました。
        - ``dac_digi_deinit`` は :cpp:func:`dac_continuous_del_channels` に置き換えられました。
        - ``dac_digi_start``、``dac_digi_fifo_reset``、``dac_digi_reset`` は :cpp:func:`dac_continuous_enable` に統合されました。
        - ``dac_digi_stop`` は :cpp:func:`dac_continuous_disable` に置き換えられました。


.. only:: SOC_GPSPI_SUPPORTED

    GPSPI
    -------

    次の項目は非推奨です。ESP-IDF v5.1 以降、GPSPI のクロックソースを設定できます。

    - ``spi_get_actual_clock`` は非推奨です。代わりに :cpp:func:`spi_device_get_actual_freq` を使ってください。

.. only:: SOC_LEDC_SUPPORTED

    LEDC
    ------

    - :cpp:enumerator:`soc_periph_ledc_clk_src_legacy_t::LEDC_USE_RTC8M_CLK` は非推奨です。代わりに ``LEDC_USE_RC_FAST_CLK`` を使ってください。
