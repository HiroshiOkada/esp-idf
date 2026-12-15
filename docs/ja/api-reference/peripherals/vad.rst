Voice Activity Detection（VAD）
===============================

:link_to_translation:`en:[English]`


はじめに
--------

Voice Activity Detection（VAD）モジュールは、音声ウェイクアップなどのマルチメディア機能向け第一段階アルゴリズムのハードウェア実装を支援します。

また、低消費電力の音声ウェイクアップソリューション向けのハードウェアサポートも提供します。

.. only:: SOC_LP_I2S_SUPPORTED

    LP I2S のドキュメントは :doc:`Low Power Inter-IC Sound <./lp_i2s>` を参照してください。


ハードウェア状態機械
--------------------

LP VAD ドライバーは LP VAD モジュールを設定する構造体 :cpp:type:`lp_vad_config_t` を提供します。

- :cpp:member:`lp_vad_config_t::init_frame_num`、VAD がノイズ除去に使う初期フレーム数です。誤検出率の低減に役立ちます。大きすぎると音声活動の取りこぼしにつながることがあります。
- :cpp:member:`lp_vad_config_t::min_energy_thresh`、最小エネルギーしきい値です。この値よりエネルギーが高い音声活動が検出されます。
- :cpp:member:`lp_vad_config_t::skip_band_energy_thresh`、通過帯域エネルギーしきい値をスキップするかどうかです。通過帯域エネルギー検査は、周波数領域全体に対する通過帯域エネルギーの割合が要求しきい値を満たすかを判定します。環境によっては通過帯域エネルギー検査を有効にすると誤検出率は下がる一方、検出漏れ率が上がることがあります。
- :cpp:member:`lp_vad_config_t::speak_activity_thresh`、speak-activity-listening-state にいるとき、検出された speak activity の数がこの値を超えると VAD は speak-activity-detected-state に遷移します。
- :cpp:member:`lp_vad_config_t::non_speak_activity_thresh`、speak-activity-detected-state にいるとき、検出された speak activity の数がこの値より大きく :cpp:member:`lp_vad_config_t::max_speak_activity_thresh` より小さい場合、
    * 検出された non-speak activity の数がこの値を超えると VAD は speak-activity-listening-state に遷移します。
    * 検出された non-speak activity の数がこの値未満なら VAD は speak-activity-detected-state のままです。
- :cpp:member:`lp_vad_config_t::min_speak_activity_thresh`、speak-activity-detected-state にいるとき、検出された speak activity の数がこの値より大きく :cpp:member:`lp_vad_config_t::max_speak_activity_thresh` より小さい場合、VAD 状態機械は :cpp:member:`lp_vad_config_t::non_speak_activity_thresh` の値に依存します。
- :cpp:member:`lp_vad_config_t::max_speak_activity_thresh`、speak-activity-detected-state にいるとき、検出された speak activity の数がこの値を超えると VAD は speak-activity-listening-state に遷移します。

上記の設定により、次に示す VAD 状態機械を変更できます。

.. code-block:: text

                                               ┌──────────────────────────────────┐
                                               │                                  │
                                 ┌─────────────┤  speak-activity-listening-state  │ ◄───────────────┐
                                 │             │                                  │                 │
                                 │             └──────────────────────────────────┘                 │
                                 │                          ▲                                       │
                                 │                          │                                       │
                                 │                          │                                       │
                                 │                          │                                       │
                                 │                          │                                       │
    detected speak activity      │                          │  detected speak activity              │   detected speak activity
            >=                   │                          │          >=                           │           >=
    'speak_activity_thresh'      │                          │  'min_speak_activity_thresh'          │   'max_speak_activity_thresh'
                                 │                          │                                       │
                                 │                          │          &&                           │
                                 │                          │                                       │
                                 │                          │  detected non-speak activity          │
                                 │                          │           <                           │
                                 │                          │  'non_speak_activity_thresh'          │
                                 │                          │                                       │
                                 │                          │                                       │
                                 │                          │                                       │
                                 │                          │                                       │
                                 │                          │                                       │
                                 │              ┌───────────┴─────────────────────┐                 │
                                 │              │                                 │                 │
                                 └───────────►  │ speak-activity-detected-state   ├─────────────────┘
                                                │                                 │
                                                └─┬───────────────────────────────┘
                                                  │
                                                  │                     ▲
                                                  │                     │
                                                  │                     │
                                                  │                     │  detected speak activity
                                                  │                     │          >=
                                                  │                     │  'min_speak_activity_thresh'
                                                  │                     │
                                                  │                     │          &&
                                                  │                     │
                                                  │                     │  detected non-speak activity
                                                  │                     │           <
                                                  └─────────────────────┘  'non_speak_activity_thresh'


HP ドライバーの機能概要
-----------------------

VAD HP ドライバーは LP VAD を HP コアの制御下で動作させるための設定に使います。音声活動が検出されると VAD により HP コアをウェイクアップすることもできます。

リソースの割り当て
^^^^^^^^^^^^^^^^^^

.. only:: SOC_LP_I2S_SUPPORT_VAD

    :cpp:type:`lp_vad_init_config_t` は LP I2S VAD ユニットハンドルを作成するための設定構造体です。LP I2S VAD ユニットハンドルを作成するには、先に LP I2S チャネルハンドルを作成します。:doc:`Low Power Inter-IC Sound <./lp_i2s>` を参照してください。

    :cpp:func:`lp_i2s_vad_new_unit` でハンドルを作成します。VAD ユニットを使わなくなったら :cpp:func:`lp_i2s_vad_del_unit` で割り当てリソースを解放してください。

    .. code:: c

        vad_unit_handle_t vad_handle = NULL;
        lp_vad_init_config_t init_config = {
        .lp_i2s_chan = rx_handle,
        .vad_config = {
            .init_frame_num = 100,
            .min_energy_thresh = 100,
            .speak_activity_thresh = 10,
            .non_speak_activity_thresh = 30,
            .min_speak_activity_thresh = 3,
            .max_speak_activity_thresh = 100,
            },
        };
        ESP_ERROR_CHECK(lp_i2s_vad_new_unit(vad_id, init_config, &vad_handle));

        ESP_ERROR_CHECK(lp_i2s_vad_del_unit(vad_handle));

VAD の有効化と無効化
^^^^^^^^^^^^^^^^^^^^

.. only:: SOC_LP_I2S_SUPPORT_VAD

    VAD ユニットで音声活動を検出する前に、:cpp:func:`lp_i2s_vad_enable` で VAD ユニットを有効にしてください。この関数はドライバー状態を **init** から **enable** に切り替え、VAD ハードウェアも有効にします。:cpp:func:`lp_i2s_vad_disable` は逆の操作で **init** に戻し、ハードウェアも停止します。

HP コアのウェイクアップ
^^^^^^^^^^^^^^^^^^^^^^^

.. only:: SOC_LP_I2S_SUPPORT_VAD

    :cpp:func:`esp_sleep_enable_vad_wakeup` で VAD を HP コアのウェイクアップ源として動作させられます。スリープ中も VAD を動かすには、システムが RTC ドメインと XTAL 電源を維持する必要があります。コード例は次のとおりです。

    .. code:: c

        ESP_ERROR_CHECK(esp_sleep_enable_vad_wakeup());


LP ドライバーの機能概要
-----------------------

VAD LP ドライバーは主に LP コアのウェイクアップ向けです。VAD は HP コアの制御下で設定でき、音声活動が検出されると LP コアをウェイクアップできます。

リソースの割り当て
^^^^^^^^^^^^^^^^^^

.. only:: SOC_LP_I2S_SUPPORT_VAD

    :cpp:type:`lp_core_lp_vad_cfg_t` と :cpp:func:`lp_core_lp_vad_init` で VAD LP ドライバーを初期化します。

    :cpp:func:`lp_core_lp_vad_deinit` で割り当てリソースを解放します。

VAD の有効化と無効化
^^^^^^^^^^^^^^^^^^^^

.. only:: SOC_LP_I2S_SUPPORT_VAD

    :cpp:func:`lp_core_lp_vad_enable` と :cpp:func:`lp_core_lp_vad_disable` でハードウェアの有効化／無効化を行います。

LP コアのウェイクアップ
^^^^^^^^^^^^^^^^^^^^^^^

.. only:: SOC_LP_I2S_SUPPORT_VAD

    :cpp:type:`ulp_lp_core_cfg_t` で :c:macro:`ULP_LP_CORE_WAKEUP_SOURCE_LP_VAD` を設定すると、VAD を LP コアのウェイクアップ源として使えます。

    .. code:: c

        static void load_and_start_lp_core_firmware(ulp_lp_core_cfg_t* cfg, const uint8_t* firmware_start, const uint8_t* firmware_end)
        {
            TEST_ASSERT(ulp_lp_core_load_binary(firmware_start,
                                                (firmware_end - firmware_start)) == ESP_OK);

            TEST_ASSERT(ulp_lp_core_run(cfg) == ESP_OK);
        }

        ulp_lp_core_cfg_t cfg = {
            .wakeup_source = ULP_LP_CORE_WAKEUP_SOURCE_LP_VAD,
        };
        load_and_start_lp_core_firmware(&cfg, lp_core_main_vad_bin_start, lp_core_main_vad_bin_end);


API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/vad.html>`_
