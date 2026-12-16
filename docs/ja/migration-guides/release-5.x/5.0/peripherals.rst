ペリフェラル
==============

:link_to_translation:`en:[English]`

ペリフェラルのクロックゲーティング
--------------------------------------

これまでと同様、ペリフェラルのクロックゲーティングは引き続きドライバー自身が処理します。ユーザーがペリフェラルモジュールのクロックゲーティングを扱う必要はありません。

ただし、``hal`` コンポーネントと ``soc`` コンポーネントに基づいて独自のドライバーを実装する上級ユーザー向けに、以前のクロックゲーティングのインクルードパスは ``driver/periph_ctrl.h`` から ``esp_private/periph_ctrl.h`` へ変更されました。

RTC サブシステム制御
----------------------

RTC 制御 API は、``driver/rtc_cntl.h`` から ``esp_private/rtc_ctrl.h`` へ移動しました。

.. _deprecate_adc_driver:

ADC
-----

ADC のワンショットモードと連続モードのドライバー
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ADC ワンショットモードのドライバーは再設計されました。

- 新しいドライバーは ``esp_adc`` コンポーネントにあり、インクルードパスは ``esp_adc/adc_oneshot.h`` です。
- レガシードライバーは、以前のインクルードパス ``driver/adc.h`` で引き続き利用できます。

ADC 連続モードのドライバーは、``driver`` コンポーネントから ``esp_adc`` コンポーネントへ移動しました。

- インクルードパスは ``driver/adc.h`` から ``esp_adc/adc_continuous.h`` へ変更されました。

いずれのドライバーでも、レガシーのインクルードパス ``driver/adc.h`` を使おうとすると、既定で次のビルド警告が出ます。

.. code-block:: text

    legacy adc driver is deprecated, please migrate to use esp_adc/adc_oneshot.h and esp_adc/adc_continuous.h for oneshot mode and continuous mode drivers respectively

ADC キャリブレーションドライバー
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ADC キャリブレーションのドライバーは再設計されました。

- 新しいドライバーは ``esp_adc`` コンポーネントにあり、インクルードパスは ``esp_adc/adc_cali.h`` と ``esp_adc/adc_cali_scheme.h`` です。

レガシードライバーは、``esp_adc_cal.h`` をインクルードすれば引き続き利用できます。ただし、レガシードライバーのインクルードパスを引き続き使う場合は、CMakeLists.txt のコンポーネント要件の一覧に ``esp_adc`` コンポーネントを追加してください。

レガシーのインクルードパス ``esp_adc_cal.h`` を使おうとすると、既定で次のビルド警告が出ます。

.. code-block:: text

    legacy adc calibration driver is deprecated, please migrate to use esp_adc/adc_cali.h and esp_adc/adc_cali_scheme.h

API の変更
^^^^^^^^^^^^

- ADC の電源管理 API ``adc_power_acquire`` と ``adc_power_release`` は非公開になり、``esp_private/adc_share_hw_ctrl.h`` へ移動しました。

    - この 2 つの API は、以前はハードウェアエラッタの回避策のために公開されていました。
    - 現在は、ADC の電源管理はドライバーが内部で完全に処理します。
    - この API がまだ必要なユーザーは、``esp_private/adc_share_hw_ctrl.h`` をインクルードすれば、これらの関数を引き続き使えます。

- ``driver/adc2_wifi_private.h`` は ``esp_private/adc_share_hw_ctrl.h`` へ移動しました。
- ``adc_unit_t`` の列挙値 ``ADC_UNIT_BOTH``、``ADC_UNIT_ALTER``、``ADC_UNIT_MAX`` は削除されました。
- 次の列挙型は、一部の列挙値がすべてのチップでサポートされているわけではないため、削除されました。サポートされていない値を使うと、ドライバーが実行時エラーを起こします。

    - 列挙型 ``ADC_CHANNEL_MAX``
    - 列挙型 ``ADC_ATTEN_MAX``
    - 列挙型 ``ADC_CONV_UNIT_MAX``

- ESP32 の API ``hall_sensor_read`` は削除されました。ホールセンサーは、ESP32 ではサポートされなくなりました。
- API ``adc_set_i2s_data_source`` と ``adc_i2s_mode_init`` は非推奨になりました。関連する列挙型 ``adc_i2s_source_t`` も非推奨になりました。``esp_adc/adc_continuous.h`` を使うよう移行してください。
- API ``adc_digi_filter_reset``、``adc_digi_filter_set_config``、``adc_digi_filter_get_config``、``adc_digi_filter_enable`` は削除されました。これらの API の動作は保証されません。列挙型 ``adc_digi_filter_idx_t``、``adc_digi_filter_mode_t``、および構造体 ``adc_digi_iir_filter_t`` も削除されました。
- API ``esp_adc_cal_characterize`` は非推奨になりました。代わりに ``adc_cali_create_scheme_curve_fitting`` または ``adc_cali_create_scheme_line_fitting`` へ移行してください。
- API ``esp_adc_cal_raw_to_voltage`` は非推奨になりました。代わりに ``adc_cali_raw_to_voltage`` へ移行してください。
- API ``esp_adc_cal_get_voltage`` は非推奨になりました。代わりに ``adc_oneshot_get_calibrated_result`` へ移行してください。

GPIO
------

- 以前の Kconfig オプション `RTCIO_SUPPORT_RTC_GPIO_DESC` は削除されたため、``rtc_gpio_desc`` 配列は使えません。代わりに ``rtc_io_desc`` 配列を使ってください。

- GPIO 割り込みのユーザーコールバックでは、割り込みを発生させた GPIO のピン番号を得るために、GPIO 割り込みステータスレジスタを読むことはできなくなりました。代わりに、コールバック引数を使って GPIO のピン番号を判定してください。

    - 以前は、GPIO 割り込みが発生すると、ユーザーコールバックを呼び出したあとで GPIO の割り込みステータスレジスタがクリアされていました。そのため、ユーザーはコールバックの中で GPIO の割り込みステータスレジスタを読み、どの GPIO が割り込みを発生させたかを判定できました。
    - しかし、ユーザーコールバックを呼び出したあとに割り込みステータスレジスタをクリアすると、エッジトリガ割り込みを取りこぼす可能性があります。たとえば、ユーザーコールバックの実行中にエッジトリガ割り込みが発生または再発生すると、その割り込みは、登録されたユーザーコールバックが処理されないままクリアされます。
    - 現在は、GPIO の割り込みステータスレジスタは、ユーザーコールバックを呼び出す **前** にクリアされます。そのため、ユーザーは、どのピンが割り込みを発生させたかを判定するために GPIO 割り込みステータスレジスタを読むことはできません。代わりに、コールバック引数を使ってピン番号を渡してください。

.. only:: SOC_SDM_SUPPORTED

    .. _deprecate_sdm_legacy_driver:

    レガシーのシグマデルタ変調器ドライバーは非推奨です
    ----------------------------------------------------

    シグマデルタ変調器のドライバーは、:doc:`シグマデルタ変調 <../../../api-reference/peripherals/sdm>` として再設計されました。

    - 新しいドライバーはファクトリパターンを実装しており、SDM チャネルは内部でプール管理されます。そのため、ユーザーが SDM チャネルを GPIO へ手動で固定する必要はありません。
    - すべての SDM チャネルを動的に割り当てられます。

    新しいドライバー API の使用を推奨しますが、レガシードライバーは以前のインクルードパス ``driver/sigmadelta.h`` で引き続き利用できます。ただし、既定では ``driver/sigmadelta.h`` をインクルードすると、次のビルド警告が出ます。この警告は、Kconfig オプション ``CONFIG_SDM_SUPPRESS_DEPRECATE_WARN`` で抑制できます。

    .. code-block:: text

        The legacy sigma-delta driver is deprecated, please use driver/sdm.h

    概念と使い方における主な破壊的変更は、次のとおりです。

    概念上の破壊的変更
    ^^^^^^^^^^^^^^^^^^^^

    - SDM チャネルの表現は、``sigmadelta_channel_t`` から不透明ポインタである :cpp:type:`sdm_channel_handle_t` へ変わりました。
    - SDM チャネルの設定は、以前の ``sigmadelta_config_t`` ではなく、:cpp:type:`sdm_config_t` に格納されるようになりました。
    - レガシードライバーでは、SDM チャネルのクロック源を設定する必要はありませんでした。新しいドライバーでは、:cpp:member:`sdm_config_t::clk_src` に適切なクロック源を設定する必要があります。利用できるクロック源は :cpp:type:`soc_periph_sdm_clk_src_t` に列挙されています。
    - レガシードライバーでは、チャネルに ``prescale`` を設定する必要があり、これは変調器がパルスを出力する周波数を表します。新しいドライバーでは、:cpp:member:`sdm_config_t::sample_rate_hz` を使ってオーバーサンプルレートを設定してください。
    - レガシードライバーでは、出力アナログ値を決めるために ``duty`` を設定していました。これは、より適切な名前である ``density`` に変更されました。

    使い方の破壊的変更
    ^^^^^^^^^^^^^^^^^^^^

    - チャネルの設定は、:cpp:func:`sdm_new_channel` でのチャネル割り当て時に行っていました。新しいドライバーでは、実行時に変更できるのは ``density`` だけで、:cpp:func:`sdm_channel_set_pulse_density` を使います。``gpio number`` や ``prescale`` などの他のパラメータは、チャネル割り当て時にのみ設定できます。
    - これ以降のチャネル操作の前に、:cpp:func:`sdm_channel_enable` を呼び出して、チャネルをあらかじめ **有効化** してください。この関数は、**電源管理** のようなシステムレベルのサービスを管理するのに役立ちます。

.. only:: SOC_GPTIMER_SUPPORTED

    .. _deprecate_gptimer_legacy_driver:

    レガシーのタイマーグループドライバーは非推奨です
    --------------------------------------------------

    タイマーグループのドライバーは、:doc:`汎用タイマー <../../../api-reference/peripherals/gptimer>` として再設計されました。これは、汎用タイマーの使い方を統一し、簡素化するためのものです。

    新しいドライバー API の使用を推奨しますが、レガシードライバーは以前のインクルードパス ``driver/timer.h`` で引き続き利用できます。ただし、既定では ``driver/timer.h`` をインクルードすると、次のビルド警告が出ます。この警告は、Kconfig オプション ``CONFIG_GPTIMER_SUPPRESS_DEPRECATE_WARN`` で抑制できます。

    .. code-block:: text

        legacy timer group driver is deprecated, please migrate to driver/gptimer.h

    概念と使い方における主な破壊的変更は、次のとおりです。

    概念上の破壊的変更
    ^^^^^^^^^^^^^^^^^^^^

    - ハードウェアタイマーの識別に使われていた ``timer_group_t`` と ``timer_idx_t`` は、ユーザーのコードから削除されました。新しいドライバーでは、タイマーは :cpp:type:`gptimer_handle_t` で表します。
    - タイマーのクロック源の定義は :cpp:type:`gptimer_clock_source_t` へ移され、以前の ``timer_src_clk_t`` は使われません。
    - タイマーのカウント方向の定義は :cpp:type:`gptimer_count_direction_t` へ移され、以前の ``timer_count_dir_t`` は使われません。
    - レベル割り込みのみがサポートされ、``timer_intr_t`` と ``timer_intr_mode_t`` は使われません。
    - 自動リロードは、:cpp:member:`gptimer_alarm_config_t::auto_reload_on_alarm` フラグを設定することで有効になります。``timer_autoreload_t`` は使われません。

    使い方の破壊的変更
    ^^^^^^^^^^^^^^^^^^^^

    - タイマーの初期化は、:cpp:func:`gptimer_new_timer` からタイマーインスタンスを作成することで行います。クロック源、分解能、方向などの基本設定は、:cpp:type:`gptimer_config_t` で設定してください。なお、アラームイベントの個別の設定は、ドライバーのインストール段階では不要です。
    - アラームイベントは :cpp:func:`gptimer_set_alarm_action` で設定し、パラメータは :cpp:type:`gptimer_alarm_config_t` で設定します。
    - カウント値の設定と取得は、:cpp:func:`gptimer_set_raw_count` と :cpp:func:`gptimer_get_raw_count` で行います。ドライバーは、生の値を UTC タイムスタンプへ変換しません。タイマーの分解能はユーザーにも分かっているため、変換はユーザー側で行ってください。
    - :cpp:member:`gptimer_event_callbacks_t::on_alarm` に有効なコールバック関数が設定されている場合、ドライバーは割り込みサービスもインストールします。コールバックの中で、ユーザーは低レベルのレジスタ（「割り込みステータスのクリア」、「アラームイベントの再有効化」など）を扱う必要はありません。そのため、``timer_group_get_intr_status_in_isr`` や ``timer_group_get_auto_reload_in_isr`` のような関数は、もう使われません。
    - アラームイベントが発生したときにアラーム設定を更新するには、割り込みコールバックの中で :cpp:func:`gptimer_set_alarm_action` を呼び出せます。そのあと、アラームは再び有効になります。
    - :cpp:member:`gptimer_alarm_config_t::auto_reload_on_alarm` が true に設定されている場合、アラームはドライバーによって常に再度有効化されます。

UART
------

.. list-table::
    :width: 700 px
    :header-rows: 1

    * - 削除または非推奨の項目
      - 代替
      - 備考
    * - ``uart_isr_register()``
      - なし
      - UART の割り込み処理は、ドライバー自身が実装しています。
    * - ``uart_isr_free()``
      - なし
      - UART の割り込み処理は、ドライバー自身が実装しています。
    * - :cpp:type:`uart_config_t` の ``use_ref_tick``
      - :cpp:member:`uart_config_t::source_clk`
      - クロック源を選択します。
    * - ``uart_enable_pattern_det_intr()``
      - :cpp:func:`uart_enable_pattern_det_baud_intr`
      - パターン検出割り込みを有効にします。

I2C
-----

.. list-table::
    :width: 700 px
    :header-rows: 1

    * - 削除または非推奨の項目
      - 代替
      - 備考
    * - ``i2c_isr_register()``
      - なし
      - I2C の割り込み処理は、ドライバー自身が実装しています。
    * - ``i2c_isr_register()``
      - なし
      - I2C の割り込み処理は、ドライバー自身が実装しています。
    * - ``i2c_opmode_t``
      - なし
      - ESP-IDF のどこでも使われていません。

SPI
-----

.. list-table::
    :width: 700 px
    :header-rows: 1

    * - 削除または非推奨の項目
      - 代替
      - 備考
    * - ``spi_cal_clock()``
      - :cpp:func:`spi_get_actual_clock`
      - SPI の実際の動作周波数を取得します。

- 内部ヘッダーファイル ``spi_common_internal.h`` は、``esp_private/spi_common_internal.h`` へ移動しました。

.. only:: SOC_SDMMC_HOST_SUPPORTED

    SDMMC
    -------

    .. list-table::
        :width: 700 px
        :header-rows: 1

        * - 削除または非推奨の項目
          - 代替
          - 備考
        * - ``sdmmc_host_pullup_en()``
          - :cpp:member:`sdmmc_slot_config_t::flags` に ``SDMMC_SLOT_FLAG_INTERNAL_PULLUP`` フラグを設定します
          - 内部プルアップを有効にします。

LEDC
------

.. list-table::
    :width: 700 px
    :header-rows: 1

    * - 削除または非推奨の項目
      - 代替
      - 備考
    * - :cpp:type:`ledc_timer_config_t` の ``bit_num``
      - :cpp:member:`ledc_timer_config_t::duty_resolution`
      - デューティサイクルの分解能を設定します。

.. only:: SOC_PCNT_SUPPORTED

    .. _deprecate_pcnt_legacy_driver:

    レガシー PCNT ドライバーは非推奨です
    --------------------------------------

    パルスカウンタのドライバーは再設計されました（:doc:`パルスカウンタ <../../../api-reference/peripherals/pcnt>` を参照）。これは、PCNT ペリフェラルの使い方を統一し、簡素化するためのものです。

    新しいドライバー API の使用を推奨しますが、レガシードライバーは以前のインクルードパス ``driver/pcnt.h`` で引き続き利用できます。ただし、``driver/pcnt.h`` をインクルードすると、既定で次のビルド警告が出ます。この警告は、Kconfig オプション ``CONFIG_PCNT_SUPPRESS_DEPRECATE_WARN`` で抑制できます。

    .. code-block:: text

        legacy pcnt driver is deprecated, please migrate to use driver/pulse_cnt.h

    概念と使い方における主な破壊的変更は、次のとおりです。

    概念上の破壊的変更
    ^^^^^^^^^^^^^^^^^^^^

    - ハードウェアのユニットとチャネルの識別に使われていた ``pcnt_port_t``、``pcnt_unit_t``、``pcnt_channel_t`` は、ユーザーのコードから削除されました。新しいドライバーでは、PCNT ユニットは :cpp:type:`pcnt_unit_handle_t` で表し、同様に PCNT チャネルは :cpp:type:`pcnt_channel_handle_t` で表します。どちらも不透明ポインタです。
    - ``pcnt_evt_type_t`` は使われなくなり、共通の **ウォッチポイントイベント** に置き換えられました。イベントコールバック :cpp:type:`pcnt_watch_cb_t` の中では、:cpp:type:`pcnt_watch_event_data_t` から異なるウォッチポイントを区別できます。
    - ``pcnt_count_mode_t`` は :cpp:type:`pcnt_channel_edge_action_t` に置き換えられ、``pcnt_ctrl_mode_t`` は :cpp:type:`pcnt_channel_level_action_t` に置き換えられました。

    使い方の破壊的変更
    ^^^^^^^^^^^^^^^^^^^^

    - 以前は、PCNT ユニットの設定とチャネルの設定は、``pcnt_unit_config`` という 1 つの関数にまとめられていました。現在は、それぞれ 2 つのファクトリ API、:cpp:func:`pcnt_new_unit` と :cpp:func:`pcnt_new_channel` に分割されています。

        - PCNT ユニットの初期化に必要なのは、カウント範囲だけです。GPIO 番号の割り当ては :cpp:func:`pcnt_new_channel` へ移されました。
        - High／Low 制御モードと、正／負エッジのカウントモードは、独立した関数 :cpp:func:`pcnt_channel_set_edge_action` と :cpp:func:`pcnt_channel_set_level_action` で設定します。

    - ``pcnt_get_counter_value`` は :cpp:func:`pcnt_unit_get_count` に置き換えられました。
    - ``pcnt_counter_pause`` は :cpp:func:`pcnt_unit_stop` に置き換えられました。
    - ``pcnt_counter_resume`` は :cpp:func:`pcnt_unit_start` に置き換えられました。
    - ``pcnt_counter_clear`` は :cpp:func:`pcnt_unit_clear_count` に置き換えられました。
    - ``pcnt_intr_enable`` と ``pcnt_intr_disable`` は削除されました。新しいドライバーでは、イベントコールバック :cpp:func:`pcnt_unit_register_event_callbacks` を登録することで割り込みが有効になります。
    - ``pcnt_event_enable`` と ``pcnt_event_disable`` は削除されました。新しいドライバーでは、ウォッチポイントの追加と削除、:cpp:func:`pcnt_unit_add_watch_point` と :cpp:func:`pcnt_unit_remove_watch_point` によって、PCNT イベントを有効または無効にします。
    - ``pcnt_set_event_value`` は削除されました。新しいドライバーでは、:cpp:func:`pcnt_unit_add_watch_point` でウォッチポイントを追加するときに、イベント値も設定します。
    - ``pcnt_get_event_value`` と ``pcnt_get_event_status`` は削除されました。新しいドライバーでは、これらの情報はイベントコールバック :cpp:type:`pcnt_watch_cb_t` の中で、:cpp:type:`pcnt_watch_event_data_t` により提供されます。
    - ``pcnt_isr_register`` と ``pcnt_isr_unregister`` は削除されました。ユーザーのコードから ISR ハンドラを登録することは、許可されなくなりました。代わりに、:cpp:func:`pcnt_unit_register_event_callbacks` を呼び出してイベントコールバックを登録してください。
    - ``pcnt_set_pin`` は削除され、新しいドライバーでは実行時に GPIO を切り替えることはできません。他の GPIO へ変更したい場合は、:cpp:func:`pcnt_del_channel` で既存の PCNT チャネルを削除し、:cpp:func:`pcnt_new_channel` で新しい GPIO 番号を使って再インストールしてください。
    - ``pcnt_filter_enable``、``pcnt_filter_disable``、``pcnt_set_filter_value`` は、:cpp:func:`pcnt_unit_set_glitch_filter` に置き換えられました。同時に、``pcnt_get_filter_value`` は削除されました。
    - ``pcnt_set_mode`` は、:cpp:func:`pcnt_channel_set_edge_action` と :cpp:func:`pcnt_channel_set_level_action` に置き換えられました。
    - ``pcnt_isr_service_install``、``pcnt_isr_service_uninstall``、``pcnt_isr_handler_add``、``pcnt_isr_handler_remove`` は、:cpp:func:`pcnt_unit_register_event_callbacks` に置き換えられました。新しいドライバーでは、既定の ISR ハンドラは遅延インストールされます。

.. only:: SOC_TEMP_SENSOR_SUPPORTED

    .. _deprecate_tsens_legacy_driver:

    レガシーの温度センサードライバーは非推奨です
    ----------------------------------------------

    温度センサーのドライバーは再設計され、新しいドライバーの使用を推奨します。ただし、旧ドライバーも引き続き利用できますが、新しいドライバーと同時には使えません。

    新しいドライバーは ``driver/temperature_sensor.h`` からインクルードできます。旧ドライバーは、以前のインクルードパス ``driver/temp_sensor.h`` で引き続き利用できます。ただし、``driver/temp_sensor.h`` をインクルードすると、既定で次のビルド警告が出ます。この警告は、menuconfig オプション ``CONFIG_TEMP_SENSOR_SUPPRESS_DEPRECATE_WARN`` を有効にすることで抑制できます。

    .. code-block:: text

        legacy temperature sensor driver is deprecated, please migrate to driver/temperature_sensor.h

    設定内容は変更されました。旧バージョンでは、``clk_div`` と ``dac_offset`` を設定する必要がありました。新しいバージョンでは、``tsens_range`` を選ぶだけで済みます。

    温度センサーの使用手順は変更されました。旧バージョンでは、``config->start->read_celsius`` を使って値を取得できました。新しいバージョンでは、まず ``temperature_sensor_install`` で温度センサードライバーをインストールし、使い終わったらアンインストールしてください。詳細は :doc:`温度センサー <../../../api-reference/peripherals/temp_sensor>` を参照してください。

.. only:: SOC_RMT_SUPPORTED

    .. _deprecate_rmt_legacy_driver:

    レガシー RMT ドライバーは非推奨です
    --------------------------------------

    RMT ドライバーは再設計されました（:doc:`RMT トランシーバ <../../../api-reference/peripherals/rmt>` を参照）。これは、RMT ペリフェラルの使い方を統一し、拡張するためのものです。

    新しいドライバー API の使用を推奨しますが、レガシードライバーは以前のインクルードパス ``driver/rmt.h`` で引き続き利用できます。ただし、``driver/rmt.h`` をインクルードすると、既定で次のビルド警告が出ます。この警告は、Kconfig オプション ``CONFIG_RMT_SUPPRESS_DEPRECATE_WARN`` で抑制できます。

    .. code-block:: text

        The legacy RMT driver is deprecated, please use driver/rmt_tx.h and/or driver/rmt_rx.h

    概念と使い方における主な破壊的変更は、次のとおりです。

    概念上の破壊的変更
    ^^^^^^^^^^^^^^^^^^^^

    - ハードウェアチャネルの識別に使われていた ``rmt_channel_t`` は、ユーザースペースから削除されました。新しいドライバーでは、RMT チャネルは :cpp:type:`rmt_channel_handle_t` で表します。チャネルはユーザーが指定するのではなく、ドライバーが動的に割り当てます。
    - ``rmt_item32_t`` は :cpp:type:`rmt_symbol_word_t` に置き換えられました。これにより、構造体の中に入れ子の共用体を置くことを避けられます。
    - ``rmt_mem_t`` は削除されました。ユーザーが RMT メモリブロック（別名 RMTMEM）へ直接アクセスすることは許可していません。RMTMEM への直接アクセスは意味がなく、誤りを招きます。特に、RMT チャネルが DMA チャネルにも接続されている場合はなおさらです。
    - ``rmt_mem_owner_t`` は削除されました。所有権はユーザーではなく、ドライバーが制御するようになったためです。
    - ``rmt_source_clk_t`` は :cpp:type:`rmt_clock_source_t` に置き換えられました。両者にバイナリ互換性はない点に注意してください。
    - ``rmt_data_mode_t`` は削除されました。RMT のメモリアクセスモードは、常に Non-FIFO および DMA モードを使うよう設定されます。
    - ``rmt_mode_t`` は削除されました。ドライバーには、TX チャネルと RX チャネル向けの独立したインストール関数があるためです。
    - ``rmt_idle_level_t`` は削除されました。TX チャネルのアイドルレベルは、:cpp:member:`rmt_transmit_config_t::eot_level` で設定できます。
    - ``rmt_carrier_level_t`` は削除されました。キャリア極性は、:cpp:member:`rmt_carrier_config_t::polarity_active_low` で設定できます。
    - ``rmt_channel_status_t`` と ``rmt_channel_status_result_t`` は削除されました。これらはどこでも使われていません。
    - RMT チャネルによる送信では、ユーザーが RMT シンボルを用意することは想定していません。代わりに、ユーザーデータを RMT シンボルへ変換する方法をドライバーに伝える RMT エンコーダーを提供する必要があります。

    使い方の破壊的変更
    ^^^^^^^^^^^^^^^^^^^^

    - チャネルのインストールは、TX と RX で :cpp:func:`rmt_new_tx_channel` と :cpp:func:`rmt_new_rx_channel` に分かれました。
    - ``rmt_set_clk_div`` と ``rmt_get_clk_div`` は削除されました。チャネルのクロック設定は、チャネルのインストール時にのみ行えます。
    - ``rmt_set_rx_idle_thresh`` と ``rmt_get_rx_idle_thresh`` は削除されました。新しいドライバーでは、RX チャネルのアイドルしきい値は、新しい概念である :cpp:member:`rmt_receive_config_t::signal_range_max_ns` として再設計されました。
    - ``rmt_set_mem_block_num`` と ``rmt_get_mem_block_num`` は削除されました。新しいドライバーでは、メモリブロック数は :cpp:member:`rmt_tx_channel_config_t::mem_block_symbols` と :cpp:member:`rmt_rx_channel_config_t::mem_block_symbols` によって決まります。
    - ``rmt_set_tx_carrier`` は削除されました。新しいドライバーでは、キャリアの動作を設定するために :cpp:func:`rmt_apply_carrier` を使います。
    - ``rmt_set_mem_pd`` と ``rmt_get_mem_pd`` は削除されました。メモリの電源は、ドライバーが自動的に管理します。
    - ``rmt_memory_rw_rst``、``rmt_tx_memory_reset``、``rmt_rx_memory_reset`` は削除されました。メモリのリセットは、ドライバーが自動的に管理します。
    - ``rmt_tx_start`` と ``rmt_rx_start`` は、TX チャネルと RX チャネルの両方に使う 1 つの関数 :cpp:func:`rmt_enable` に統合されました。
    - ``rmt_tx_stop`` と ``rmt_rx_stop`` は、TX チャネルと RX チャネルの両方に使う 1 つの関数 :cpp:func:`rmt_disable` に統合されました。
    - ``rmt_set_memory_owner`` と ``rmt_get_memory_owner`` は削除されました。RMT メモリの所有者ガードは、ドライバーが自動的に追加します。
    - ``rmt_set_tx_loop_mode`` と ``rmt_get_tx_loop_mode`` は削除されました。新しいドライバーでは、ループモードは :cpp:member:`rmt_transmit_config_t::loop_count` で設定します。
    - ``rmt_set_source_clk`` と ``rmt_get_source_clk`` は削除されました。クロック源の設定は、チャネルのインストール時に、:cpp:member:`rmt_tx_channel_config_t::clk_src` と :cpp:member:`rmt_rx_channel_config_t::clk_src` によってのみ行えます。
    - ``rmt_set_rx_filter`` は削除されました。新しいドライバーでは、フィルタのしきい値は、新しい概念である :cpp:member:`rmt_receive_config_t::signal_range_min_ns` として再設計されました。
    - ``rmt_set_idle_level`` と ``rmt_get_idle_level`` は削除されました。TX チャネルのアイドルレベルは、:cpp:member:`rmt_transmit_config_t::eot_level` で設定できます。
    - ``rmt_set_rx_intr_en``、``rmt_set_err_intr_en``、``rmt_set_tx_intr_en``、``rmt_set_tx_thr_intr_en``、``rmt_set_rx_thr_intr_en`` は削除されました。新しいドライバーでは、ユーザースペースから割り込みをオンまたはオフにすることはできません。代わりに、コールバック関数を提供します。
    - ``rmt_set_gpio`` と ``rmt_set_pin`` は削除されました。新しいドライバーは、実行時に GPIO を動的に切り替えることに対応していません。
    - ``rmt_config`` は削除されました。新しいドライバーでは、基本設定はチャネルのインストール段階で行います。
    - ``rmt_isr_register`` と ``rmt_isr_deregister`` は削除されました。割り込みはドライバー自身が割り当てます。
    - ``rmt_driver_install`` は、:cpp:func:`rmt_new_tx_channel` と :cpp:func:`rmt_new_rx_channel` に置き換えられました。
    - ``rmt_driver_uninstall`` は :cpp:func:`rmt_del_channel` に置き換えられました。
    - ``rmt_fill_tx_items``、``rmt_write_items``、``rmt_write_sample`` は削除されました。新しいドライバーでは、ユーザーデータを RMT シンボルへ変換するエンコーダーを、ユーザーが提供する必要があります。
    - ``rmt_get_counter_clock`` は削除されました。チャネルのクロック分解能は、ユーザーが :cpp:member:`rmt_tx_channel_config_t::resolution_hz` で設定するためです。
    - ``rmt_wait_tx_done`` は :cpp:func:`rmt_tx_wait_all_done` に置き換えられました。
    - ``rmt_translator_init``、``rmt_translator_set_context``、``rmt_translator_get_context`` は削除されました。新しいドライバーでは、トランスレータは RMT エンコーダーに置き換えられました。
    - ``rmt_get_ringbuf_handle`` は削除されました。新しいドライバーは、RMT シンボルの保存にリングバッファを使いません。代わりに、入力データはユーザーが提供したバッファへ直接保存されます。ユーザーバッファは、内部で DMA リンクへマウントすることさえできます。
    - ``rmt_register_tx_end_callback`` は :cpp:func:`rmt_tx_register_event_callbacks` に置き換えられました。ここでは、:cpp:member:`rmt_tx_event_callbacks_t::on_trans_done` イベントコールバックを登録できます。
    - ``rmt_set_intr_enable_mask`` と ``rmt_clr_intr_enable_mask`` は削除されました。割り込みはドライバーが処理するため、ユーザーが気にする必要はありません。
    - ``rmt_add_channel_to_group`` と ``rmt_remove_channel_from_group`` は、RMT 同期マネージャーに置き換えられました。:cpp:func:`rmt_new_sync_manager` を参照してください。
    - ``rmt_set_tx_loop_count`` は削除されました。新しいドライバーのループ回数は、:cpp:member:`rmt_transmit_config_t::loop_count` で設定します。
    - ``rmt_enable_tx_loop_autostop`` は削除されました。新しいドライバーでは、TX ループの自動停止は、利用できる場合は常に有効であり、設定できなくなりました。

LCD
-----

- LCD パネルの初期化の流れは、少し変更されました。現在、:cpp:func:`esp_lcd_panel_init` はディスプレイを自動的にはオンにしません。ディスプレイを手動でオンにするには、:cpp:func:`esp_lcd_panel_disp_on_off` を呼び出す必要があります。なお、これはバックライトをオンにすることとは異なります。この破壊的変更により、画面をオンにする前に、定義済みのパターンを画面へ書き込めます。これにより、パワーオンリセット後の画面上のランダムなノイズを避けやすくなります。
- :cpp:func:`esp_lcd_panel_disp_off` は非推奨になりました。代わりに :cpp:func:`esp_lcd_panel_disp_on_off` を使ってください。
- ``dc_as_cmd_phase`` は削除されました。SPI LCD ドライバーは、現在、9 ビットの SPI LCD に対応していません。LCD の D/C ラインの制御には、常に専用の GPIO を使ってください。
- RGB パネルのイベントコールバックを登録する方法は、:cpp:type:`esp_lcd_rgb_panel_config_t` から、別の API :cpp:func:`esp_lcd_rgb_panel_register_event_callbacks` へ移されました。ただし、イベントコールバックのシグネチャは変わっていません。
- :cpp:type:`esp_lcd_rgb_panel_config_t` にあった以前の ``relax_on_idle`` フラグは、:cpp:member:`esp_lcd_rgb_panel_config_t::refresh_on_demand` に名前が変わりました。意味は同じですが、名前が明確になっています。
- ``refresh_on_demand`` フラグを有効にして RGB LCD を作成した場合、ドライバーは :cpp:func:`esp_lcd_panel_draw_bitmap` の中でリフレッシュを開始しません。画面をリフレッシュするには、ユーザーが自分で :cpp:func:`esp_lcd_rgb_panel_refresh` を呼び出す必要があります。
- :cpp:type:`esp_lcd_color_space_t` は非推奨になりました。色空間の記述には :cpp:type:`lcd_color_space_t` を、RGB 色のデータの並び順の記述には :cpp:type:`lcd_rgb_element_order_t` を使ってください。

.. only:: SOC_MCPWM_SUPPORTED

    .. _deprecate_mcpwm_legacy_driver:

    レガシー MCPWM ドライバーは非推奨です
    ----------------------------------------

    MCPWM ドライバーは再設計され（:doc:`MCPWM </api-reference/peripherals/mcpwm/index>` を参照）、同時にレガシードライバーは非推奨になりました。

    新しいドライバーの目的は、各 MCPWM サブモジュールを互いに独立させ、リソース接続の自由度をユーザーに返すことです。

    新しいドライバー API の使用を推奨しますが、レガシードライバーは以前のインクルードパス ``driver/mcpwm.h`` で引き続き利用できます。ただし、レガシードライバーを使うと、既定で次のビルド警告が出ます。この警告は、Kconfig オプション ``CONFIG_MCPWM_SUPPRESS_DEPRECATE_WARN`` で抑制できます。

    .. code-block:: text

        legacy MCPWM driver is deprecated, please migrate to the new driver (include driver/mcpwm_prelude.h)

    概念と使い方における主な破壊的変更は、次のとおりです。

    概念上の破壊的変更
    ^^^^^^^^^^^^^^^^^^^^

    新しい MCPWM ドライバーはオブジェクト指向であり、ほとんどの MCPWM サブモジュールには、対応するドライバーオブジェクトがあります。ドライバーオブジェクトは、:cpp:func:`mcpwm_new_timer` のようなファクトリ関数で作成します。IO 制御関数では、まずオブジェクトハンドルが常に必要です。

    レガシードライバーには、MCPWM オペレーターはそれぞれ異なる MCPWM タイマーに接続すべきだという不適切な仮定がありました。実際には、ハードウェアにそのような制限はありません。新しいドライバーでは、1 つの MCPWM タイマーを複数のオペレーターに接続できるため、オペレーターは最良の同期性能を得られます。

    レガシードライバーは、PWM 波形の生成方法を、いわゆる ``mcpwm_duty_type_t`` としてあらかじめ定めていました。しかし、そこに列挙されているデューティサイクルモードでは、とても十分とは言えません。同様に、レガシードライバーにはいくつかの既定の ``mcpwm_deadtime_type_t`` がありますが、これもすべてのユースケースをカバーしていません。さらに、ユーザーはデューティサイクルモードとデッドタイムモードの名前で混乱しがちです。新しいドライバーにはそのような制限はありませんが、ユーザーはジェネレーターの動作を一から組み立てる必要があります。

    レガシードライバーでは、GPIO、ソフトウェア、および他のタイマーモジュールによって MCPWM タイマーを同期する方法が統一されていませんでした。これはユーザーの学習コストを増やしていました。新しいドライバーでは、同期 API が統一されています。

    レガシードライバーは、「フォルト検出器」と「フォルトハンドラ」の概念を混同していました。そのため、API はユーザーにとって非常に分かりにくいものでした。新しいドライバーでは、フォルトオブジェクトは障害の発生源を表すだけであり、「フォルトハンドラ」の概念を表すために **ブレーキ** という新しい概念を導入しました。さらに、新しいドライバーはソフトウェアフォルトに対応しています。

    レガシードライバーは、キャプチャサブモジュール向けのコールバック関数しか提供していませんでした。新しいドライバーは、タイマー停止、コンパレーター一致、フォルト進入、ブレーキなど、さまざまな MCPWM サブモジュール向けに、より有用なコールバックを提供します。

    - ``mcpwm_io_signals_t`` と ``mcpwm_pin_config_t`` は使われません。GPIO の設定は、サブモジュールの設定構造体へ移されました。
    - ``mcpwm_timer_t`` と ``mcpwm_generator_t`` は使われません。タイマーとジェネレーターは、:cpp:type:`mcpwm_timer_handle_t` と :cpp:type:`mcpwm_gen_handle_t` で表します。
    - ``mcpwm_fault_signal_t`` と ``mcpwm_sync_signal_t`` は使われません。フォルト源と同期源は、:cpp:type:`mcpwm_fault_handle_t` と :cpp:type:`mcpwm_sync_handle_t` で表します。
    - ``mcpwm_capture_signal_t`` は使われません。キャプチャチャネルは :cpp:type:`mcpwm_cap_channel_handle_t` で表します。

    使い方の破壊的変更
    ^^^^^^^^^^^^^^^^^^^^

    - ``mcpwm_gpio_init`` と ``mcpwm_set_pin``: GPIO の設定は、サブモジュール自身の設定へ移されました。たとえば、PWM の GPIO は :cpp:member:`mcpwm_generator_config_t::gen_gpio_num` で設定します。
    - ``mcpwm_init``: 期待する PWM 波形を得るには、少なくとも 1 つの MCPWM タイマーと MCPWM オペレーターを割り当て、:cpp:func:`mcpwm_operator_connect_timer` を呼び出してそれらを接続する必要があります。そのあと、:cpp:func:`mcpwm_generator_set_action_on_timer_event` や :cpp:func:`mcpwm_generator_set_action_on_compare_event` などを呼び出して、さまざまなイベントに対するジェネレーターのアクションを設定してください。
    - ``mcpwm_group_set_resolution``: 新しいドライバーでは、グループの分解能は最大値に固定されており、通常は 80 MHz です。
    - ``mcpwm_timer_set_resolution``: MCPWM タイマーの分解能は :cpp:member:`mcpwm_timer_config_t::resolution_hz` で設定します。
    - ``mcpwm_set_frequency``: PWM 周波数は、:cpp:member:`mcpwm_timer_config_t::resolution_hz`、:cpp:member:`mcpwm_timer_config_t::count_mode`、:cpp:member:`mcpwm_timer_config_t::period_ticks` によって決まります。
    - ``mcpwm_set_duty``: PWM のデューティサイクルを設定するには、:cpp:func:`mcpwm_comparator_set_compare_value` を呼び出してコンパレーターのしきい値を変更してください。
    - ``mcpwm_set_duty_type``: あらかじめ用意されたデューティサイクルの種類はありません。デューティサイクルの種類は、異なるジェネレーターアクションを設定することで構成します。たとえば :cpp:func:`mcpwm_generator_set_action_on_timer_event` です。
    - ``mcpwm_set_signal_high`` と ``mcpwm_set_signal_low`` は、:cpp:func:`mcpwm_generator_set_force_level` に置き換えられました。新しいドライバーでは、バックグラウンドでデューティサイクルを 0% または 100% に変えるのではなく、ジェネレーターに強制アクションを設定することで実現します。
    - ``mcpwm_start`` と ``mcpwm_stop`` は、:cpp:func:`mcpwm_timer_start_stop` に置き換えられました。MCPWM タイマーの開始と停止には、より多くのモードがあります。:cpp:type:`mcpwm_timer_start_stop_cmd_t` を参照してください。
    - ``mcpwm_carrier_init`` は :cpp:func:`mcpwm_operator_apply_carrier` に置き換えられました。
    - ``mcpwm_carrier_enable`` と ``mcpwm_carrier_disable``: キャリアサブモジュールの有効化と無効化は、キャリア設定構造体 :cpp:type:`mcpwm_carrier_config_t` が NULL かどうかを確認することで自動的に行われます。
    - ``mcpwm_carrier_set_period`` は :cpp:member:`mcpwm_carrier_config_t::frequency_hz` に置き換えられました。
    - ``mcpwm_carrier_set_duty_cycle`` は :cpp:member:`mcpwm_carrier_config_t::duty_cycle` に置き換えられました。
    - ``mcpwm_carrier_oneshot_mode_enable`` は :cpp:member:`mcpwm_carrier_config_t::first_pulse_duration_us` に置き換えられました。
    - ``mcpwm_carrier_oneshot_mode_disable`` は削除されました。キャリアの最初のパルス（ワンショットパルス）を無効にすることは、ハードウェアではサポートされていません。
    - ``mcpwm_carrier_output_invert`` は、:cpp:member:`mcpwm_carrier_config_t::invert_before_modulate` と :cpp:member:`mcpwm_carrier_config_t::invert_after_modulate` に置き換えられました。
    - ``mcpwm_deadtime_enable`` と ``mcpwm_deadtime_disable`` は、:cpp:func:`mcpwm_generator_set_dead_time` に置き換えられました。
    - ``mcpwm_fault_init`` は :cpp:func:`mcpwm_new_gpio_fault` に置き換えられました。
    - ``mcpwm_fault_set_oneshot_mode`` と ``mcpwm_fault_set_cyc_mode`` は、:cpp:func:`mcpwm_operator_set_brake_on_fault` と :cpp:func:`mcpwm_generator_set_action_on_brake_event` に置き換えられました。
    - ``mcpwm_capture_enable`` は削除されました。:cpp:func:`mcpwm_capture_enable_channel` と重複していました。
    - ``mcpwm_capture_disable`` は削除されました。:cpp:func:`mcpwm_capture_capture_disable_channel` と重複していました。
    - ``mcpwm_capture_enable_channel`` と ``mcpwm_capture_disable_channel`` は、:cpp:func:`mcpwm_capture_channel_enable` と :cpp:func:`mcpwm_capture_channel_disable` に置き換えられました。
    - ``mcpwm_capture_signal_get_value`` と ``mcpwm_capture_signal_get_edge``: キャプチャタイマーのカウント値とキャプチャエッジは、キャプチャイベントのコールバックの中で、:cpp:type:`mcpwm_capture_event_data_t` を通じて提供されます。キャプチャデータは、キャプチャイベントが発生したときにのみ意味があります。キャプチャデータを取得する単一の API を用意しても意味がありません。
    - ``mcpwm_sync_enable`` は削除されました。:cpp:func:`mcpwm_sync_configure` と重複していました。
    - ``mcpwm_sync_configure`` は :cpp:func:`mcpwm_timer_set_phase_on_sync` に置き換えられました。
    - ``mcpwm_sync_disable`` は、:cpp:member:`mcpwm_timer_sync_phase_config_t::sync_src` を ``NULL`` に設定することと同等です。
    - ``mcpwm_set_timer_sync_output`` は :cpp:func:`mcpwm_new_timer_sync_src` に置き換えられました。
    - ``mcpwm_timer_trigger_soft_sync`` は :cpp:func:`mcpwm_soft_sync_activate` に置き換えられました。
    - ``mcpwm_sync_invert_gpio_synchro`` は、:cpp:member:`mcpwm_gpio_sync_src_config_t::active_neg` を設定することと同等です。
    - ``mcpwm_isr_register`` は削除されました。代わりに、さまざまなイベントコールバックを登録できます。たとえば、キャプチャイベントのコールバックを登録するには、:cpp:func:`mcpwm_capture_channel_register_event_callbacks` を使えます。

.. only:: SOC_DEDICATED_GPIO_SUPPORTED

    専用 GPIO ドライバー
    ----------------------

    - ``cpu_ll.h`` にあった、専用 GPIO に関連する低レベル（LL）関数は、すべて ``dedic_gpio_cpu_ll.h`` へ移動され、名前が変更されました。

.. only:: SOC_I2S_SUPPORTED

    .. _deprecate_i2s_legacy_driver:

    I2S ドライバー
    ----------------

    I2S ドライバーは再設計されました（:doc:`I2S ドライバー <../../../api-reference/peripherals/i2s>` を参照）。これは、ESP32-C3 と ESP32-S3 の新しい機能をすべてサポートする際に露呈した、ドライバーの欠点を正すためのものです。新しいドライバーの API は、対応する I2S モードのヘッダーファイル :component_file:`esp_driver_i2s/include/driver/i2s_std.h`、:component_file:`esp_driver_i2s/include/driver/i2s_pdm.h`、または :component_file:`esp_driver_i2s/include/driver/i2s_tdm.h` をインクルードすることで利用できます。

    一方、``driver/i2s.h`` にある旧ドライバーの API は、後方互換性のために引き続きサポートされます。ただし、プロジェクトで旧 API を使い続けると警告が出ます。これらの警告は、Kconfig オプション ``CONFIG_I2S_SUPPRESS_DEPRECATE_WARN`` で抑制できます。

    概念上の破壊的変更
    ^^^^^^^^^^^^^^^^^^^^

    独立した TX／RX チャネル
    """"""""""""""""""""""""""

    新しい I2S ドライバーの最小制御単位は、複数のチャネルからなる I2S コントローラー全体ではなく、個々の TX／RX チャネルになりました。

    - 同じ I2S コントローラーの TX チャネルと RX チャネルは、別々に制御できます。つまり、別々に開始または停止できるよう設定されています。
    - :cpp:type:`i2s_chan_handle_t` ハンドル型は、I2S チャネルを一意に識別するために使います。すべての API はチャネルハンドルを必要とし、ユーザーはチャネルハンドルを自分で管理する必要があります。
    - ESP32-C3 と ESP32-S3 では、同じコントローラー内の TX チャネルと RX チャネルを、異なるクロックまたはモードに設定できます。
    - ただし、ESP32 と ESP32-S2 では、同じコントローラーの TX チャネルと RX チャネルは、一部のハードウェアリソースを依然として共有します。そのため、設定によって、同じコントローラー内の一方のチャネルがもう一方のチャネルに影響することがあります。
    - ``I2S_NUM_AUTO`` を I2S ポート ID として設定すると、ドライバーが利用可能な TX／RX チャネルを探し、チャネルを利用可能な I2S コントローラーへ自動的に登録できます。ただし、ドライバーはチャネルを特定のポートへ登録することにも対応しています。
    - TX／RX チャネルとサウンドチャネルを区別するため、I2S ドライバーの文脈における「チャネル」は TX／RX チャネルだけを指します。一方、サウンドチャネルは「スロット」と呼びます。

    I2S モードの分類
    """"""""""""""""""

    I2S の通信モードは、次の 3 つのモードに分類されます。次の点に注意してください。

    - **標準モード**: 標準モードには常に 2 つのスロットがあり、Philips、MSB、および PCM（ショートフレーム同期）形式に対応します。詳細は :component_file:`esp_driver_i2s/include/driver/i2s_std.h` を参照してください。
    - **PDM モード**: PDM モードは、16 ビットのデータ幅を持つ 2 つのスロットだけに対応しますが、PDM TX と PDM RX の設定は少し異なります。PDM TX では、サンプルレートを :cpp:member:`i2s_pdm_tx_clk_config_t::sample_rate` で設定でき、そのクロック周波数はアップサンプリングの設定に依存します。PDM RX では、サンプルレートを :cpp:member:`i2s_pdm_rx_clk_config_t::sample_rate` で設定でき、そのクロック周波数はダウンサンプリングの設定に依存します。詳細は :component_file:`esp_driver_i2s/include/driver/i2s_pdm.h` を参照してください。
    - **TDM モード**: TDM モードは最大 16 スロットに対応します。Philips、MSB、PCM（ショートフレーム同期）、および PCM（ロングフレーム同期）形式で動作できます。詳細は :component_file:`esp_driver_i2s/include/driver/i2s_tdm.h` を参照してください。

    特定のモードで新しいチャネルを割り当てるときは、対応する関数でそのチャネルを初期化してください。将来、既定値が変わる場合に備えて、ヘルパーマクロを使って既定の設定を生成することを強く推奨します。

    独立したスロット設定とクロック設定
    """"""""""""""""""""""""""""""""""""""

    スロット設定とクロック設定は、別々に構成できます。

    - スロット、クロック、GPIO ピンの設定を初期化するには、:cpp:func:`i2s_channel_init_std_mode`、:cpp:func:`i2s_channel_init_pdm_rx_mode`、:cpp:func:`i2s_channel_init_pdm_tx_mode`、または :cpp:func:`i2s_channel_init_tdm_mode` を呼び出します。
    - :cpp:func:`i2s_channel_reconfig_std_slot`、:cpp:func:`i2s_channel_reconfig_pdm_rx_slot`、:cpp:func:`i2s_channel_reconfig_pdm_tx_slot`、または :cpp:func:`i2s_channel_reconfig_tdm_slot` を呼び出すと、初期化後にスロット設定を変更できます。
    - :cpp:func:`i2s_channel_reconfig_std_clock`、:cpp:func:`i2s_channel_reconfig_pdm_rx_clock`、:cpp:func:`i2s_channel_reconfig_pdm_tx_clock`、または :cpp:func:`i2s_channel_reconfig_tdm_clock` を呼び出すと、初期化後にクロック設定を変更できます。
    - :cpp:func:`i2s_channel_reconfig_std_gpio`、:cpp:func:`i2s_channel_reconfig_pdm_rx_gpio`、:cpp:func:`i2s_channel_reconfig_pdm_tx_gpio`、または :cpp:func:`i2s_channel_reconfig_tdm_gpio` を呼び出すと、初期化後に GPIO の設定を変更できます。

    その他
    """"""""

    - 新しい I2S ドライバーでは、誤った状態で API が呼ばれるのを防ぐために、状態と状態機械を採用しています。
    - ADC モードと DAC モードは削除されました。これらは、それぞれの専用ドライバーとレガシー I2S ドライバーでのみサポートされます。

    使い方の破壊的変更
    ^^^^^^^^^^^^^^^^^^^^

    新しい I2S ドライバーを使うには、次の手順に従ってください。

    1. :cpp:func:`i2s_new_channel` を呼び出して、チャネルハンドルを取得します。この手順では、動作ロールと I2S ポートを指定します。また、TX または RX のチャネルハンドルはドライバーが生成します。TX と RX の両方のチャネルハンドルを入力する必要はありませんが、少なくとも 1 つのハンドルが必要です。両方のハンドルを入力した場合、ドライバーは全二重モードで動作します。同じポートで TX チャネルと RX チャネルの両方が利用でき、MCLK、BCLK、および WS 信号を共有します。ただし、TX または RX のどちらか一方のチャネルハンドルだけを入力した場合、そのチャネルは単方向モードでのみ動作します。
    2. :func:`i2s_channel_init_std_mode`、:func:`i2s_channel_init_pdm_rx_mode`、:func:`i2s_channel_init_pdm_tx_mode`、または :func:`i2s_channel_init_tdm_mode` を呼び出して、チャネルを指定したモードに初期化します。この手順では、対応するスロット、クロック、および GPIO の設定が必要です。
    3. （任意）:cpp:func:`i2s_channel_register_event_callback` を呼び出して、ISR のイベントコールバック関数を登録します。I2S のイベントは、イベントキューから非同期に受け取るのではなく、コールバック関数で同期的に受け取れるようになりました。
    4. :cpp:func:`i2s_channel_enable` を呼び出して、I2S チャネルのハードウェアを開始します。新しいドライバーでは、インストール後に I2S が自動的に開始することはありません。チャネルが開始しているかどうかは、ユーザーが明確に把握している必要があります。
    5. :cpp:func:`i2s_channel_read` または :cpp:func:`i2s_channel_write` でデータを読み書きします。:cpp:func:`i2s_channel_read` には RX チャネルハンドルだけを、:cpp:func:`i2s_channel_write` には TX チャネルハンドルだけを入力します。
    6. （任意）スロット、クロック、および GPIO の設定は、対応する reconfig 関数で変更できますが、設定を更新する前に :cpp:func:`i2s_channel_disable` を呼び出す必要があります。
    7. :cpp:func:`i2s_channel_disable` を呼び出して、I2S チャネルのハードウェアを停止します。
    8. チャネルが不要になったら、:cpp:func:`i2s_del_channel` を呼び出して、チャネルのリソースを削除して解放します。ただし、削除する前にチャネルを無効にしておく必要があります。

.. only:: SOC_TWAI_SUPPORTED

    TWAI ドライバー
    ------------------

    非推奨となった ``CAN`` ペリフェラルドライバーは削除されました。代わりに ``TWAI`` ドライバーを使ってください（アプリケーションでは ``driver/twai.h`` をインクルードします）。

レジスタアクセスマクロ
------------------------

以前は、すべてのレジスタアクセスマクロを式として使えたため、次の記述が許されていました::

    uint32_t val = REG_SET_BITS(reg, bits, mask);

ESP-IDF v5.0 では、レジスタへ書き込む、またはリード・モディファイ・ライトするレジスタアクセスマクロは、式としては使えなくなり、文としてのみ使えます。これは次のマクロに適用されます。``REG_WRITE``、``REG_SET_BIT``、``REG_CLR_BIT``、``REG_SET_BITS``、``REG_SET_FIELD``、``WRITE_PERI_REG``、``CLEAR_PERI_REG_MASK``、``SET_PERI_REG_MASK``、``SET_PERI_REG_BITS``。

レジスタへ書き込まれるはずだった値を保存するには、操作を次のように分けます::

    uint32_t new_val = REG_READ(reg) | mask;
    REG_WRITE(reg, new_val);

変更後のレジスタの値（書き込んだ値とは異なる場合があります）を取得するには、明示的な読み出しを追加します::

    REG_SET_BITS(reg, bits, mask);
    uint32_t new_val = REG_READ(reg);
