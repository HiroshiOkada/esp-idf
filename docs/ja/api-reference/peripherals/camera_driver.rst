カメラコントローラードライバー
==============================

:link_to_translation:`en:[English]`

はじめに
--------

{IDF_TARGET_NAME} には、外部のカメラセンサーと通信するための、次のハードウェアがあります。

.. list::

    :SOC_MIPI_CSI_SUPPORTED: - MIPI カメラシリアルインターフェース（MIPI CSI）
    :SOC_ISP_DVP_SUPPORTED: - ISP モジュール経由のデジタルビデオポート（ISP DVP）
    :SOC_LCDCAM_CAM_SUPPORTED: - LCD_CAM モジュール経由のデジタルビデオポート（LCD_CAM DVP）

カメラコントローラードライバーは、これらのハードウェアペリフェラルへのインターフェースを提供します。

機能の概要
----------

.. list::

    - :ref:`cam-resource-allocation` -- カメラコントローラーのインスタンスを割り当てて設定する方法と、不要になったリソースを解放する方法を説明します。
    - :ref:`cam-enable-disable` -- カメラコントローラーを有効または無効にする方法を説明します。
    - :ref:`cam-start-stop` -- カメラコントローラーを開始または停止する方法を説明します。
    - :ref:`cam-receive` -- カメラセンサーから信号を受信する方法を説明します。
    - :ref:`cam-callback` -- ユーザー定義のイベントコールバック関数を登録する方法を説明します。
    - :ref:`cam-thread-safety` -- スレッドセーフな API を列挙します。
    - :ref:`cam-kconfig-options` -- ドライバーの動作に影響する、対応している Kconfig オプションを列挙します。
    - :ref:`cam-iram-safe` -- キャッシュが無効なときも、CSI の割り込みと制御関数が確実に動くようにする指針を示します。

.. _cam-resource-allocation:

リソースの割り当て
^^^^^^^^^^^^^^^^^^

カメラコントローラードライバーをインストールする
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

カメラコントローラードライバーは、次のいずれかの方法で実装できます。

.. list::

    :SOC_MIPI_CSI_SUPPORTED: - :cpp:func:`esp_cam_new_csi_ctlr`
    :SOC_ISP_DVP_SUPPORTED: - :cpp:func:`esp_cam_new_isp_dvp_ctlr`
    :SOC_LCDCAM_CAM_SUPPORTED: - :cpp:func:`esp_cam_new_lcd_cam_ctlr`

.. only:: SOC_MIPI_CSI_SUPPORTED

    CSI ペリフェラルを使ってカメラコントローラードライバーを実装できます。:cpp:type:`esp_cam_ctlr_csi_config_t` で設定します。

    :cpp:type:`esp_cam_ctlr_csi_config_t` を指定したあと、:cpp:func:`esp_cam_new_csi_ctlr` を呼んで CSI カメラコントローラーのハンドルを割り当て、初期化します。成功すると、この関数は CSI カメラコントローラーのハンドルを返します。次の例を参照してください。

    .. code:: c

        #include "esp_cam_ctlr.h"
        #include "esp_cam_ctlr_types.h"
        #include "esp_cam_ctlr_csi.h"

        void app_main(void)
        {
            esp_cam_ctlr_csi_config_t csi_config = {
                .ctlr_id = 0,
                .h_res = MIPI_CSI_DISP_HSIZE,
                .v_res = MIPI_CSI_DISP_VSIZE_640P,
                .lane_bit_rate_mbps = MIPI_CSI_LANE_BITRATE_MBPS,
                .input_data_color_type = CAM_CTLR_COLOR_RAW8,
                .output_data_color_type = CAM_CTLR_COLOR_RGB565,
                .data_lane_num = 2,
                .byte_swap_en = false,
                .queue_items = 1,
            };

            esp_cam_ctlr_handle_t handle = NULL;
            ESP_ERROR_CHECK(esp_cam_new_csi_ctlr(&csi_config, &handle));
        }

    {IDF_TARGET_NAME} の CSI ペリフェラルには、安定した 2.5 V の電源が必要です。MIPI CSI ドライバーを使う前に、回路図を参照し、電源ピンが 2.5 V に接続されていることを確認してください。

    .. only:: SOC_GP_LDO_SUPPORTED

        {IDF_TARGET_NAME} では、内部の可変 LDO で CSI に電源を供給できます。LDO チャネルの出力ピンを、CSI の電源ピンへ接続します。CSI ドライバーを初期化する前に、`低ドロップアウト電圧レギュレータ（LDO） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/ldo_regulator.html>`_ の API を使い、LDO の出力を 2.5 V に設定してください。

.. only:: SOC_ISP_DVP_SUPPORTED

    ISP DVP ペリフェラルを使ってカメラコントローラードライバーを実装できます。:cpp:type:`esp_cam_ctlr_isp_dvp_cfg_t` で設定します。

    :cpp:type:`esp_cam_ctlr_isp_dvp_cfg_t` を指定したあと、:cpp:func:`esp_cam_new_isp_dvp_ctlr` を呼んで ISP DVP カメラコントローラーのハンドルを割り当て、初期化します。成功すると、この関数は ISP DVP カメラコントローラーのハンドルを返します。次の例を参照してください。

    :cpp:func:`esp_cam_new_isp_dvp_ctlr` を呼ぶ前に、:cpp:func:`esp_isp_new_processor` で ISP ハンドルを作成します。

    .. code:: c

        #include "esp_err.h"
        #include "esp_cam_ctlr.h"
        #include "esp_cam_ctlr_isp_dvp.h"
        #include "driver/isp.h"

        #define MIPI_CSI_DISP_HSIZE   800   // example value, replace with actual resolution
        #define MIPI_CSI_DISP_VSIZE   600   // example value, replace with actual resolution

        void app_main(void)
        {
            isp_proc_handle_t isp_proc = NULL;
            esp_isp_processor_cfg_t isp_config = {
                .clk_hz = 120 * 1000 * 1000,
                .input_data_source = ISP_INPUT_DATA_SOURCE_DVP,
                .input_data_color_type = ISP_COLOR_RAW8,
                .output_data_color_type = ISP_COLOR_RGB565,
                .has_line_start_packet = false,
                .has_line_end_packet = false,
                .h_res = MIPI_CSI_DISP_HSIZE,
                .v_res = MIPI_CSI_DISP_VSIZE,
            };
            ESP_ERROR_CHECK(esp_isp_new_processor(&isp_config, &isp_proc));

            esp_cam_ctlr_handle_t cam_handle = NULL;
            esp_cam_ctlr_isp_dvp_cfg_t dvp_ctlr_config = {
                .data_width = 8,
                .data_io = {53, 54, 52, 0, 1, 45, 46, 47, -1, -1, -1, -1, -1, -1, -1, -1},
                .pclk_io = 21,
                .hsync_io = 5,
                .vsync_io = 23,
                .de_io = 22,
                .io_flags.vsync_invert = 1,
                .queue_items = 10,
            };
            ESP_ERROR_CHECK(esp_cam_new_isp_dvp_ctlr(isp_proc, &dvp_ctlr_config, &cam_handle));
        }

.. only:: SOC_LCDCAM_CAM_SUPPORTED

    LCD_CAM の DVP ポートを使ってカメラコントローラードライバーを実装できます。:cpp:type:`esp_cam_ctlr_dvp_config_t` で設定します。

    :cpp:member:`esp_cam_ctlr_dvp_config_t::exexternal_xtal`: 外部で生成した xclk を使うときに設定します。設定しない場合、カメラドライバーが内部で xclk を生成します。

    :cpp:type:`esp_cam_ctlr_lcd_cam_cfg_t` を指定したあと、:cpp:func:`esp_cam_new_lcd_cam_ctlr` を呼んで DVP カメラコントローラーのハンドルを割り当て、初期化します。成功すると、この関数は DVP カメラコントローラーのハンドルを返します。次の例を参照してください。

    :cpp:func:`esp_cam_new_dvp_ctlr` を呼んだあと、アライメントの制約を満たすカメラバッファを割り当てるか、:cpp:func:`esp_cam_ctlr_alloc_buffer` を呼んで自動的に割り当てます。

    フォーマット変換を設定するには、:cpp:func:`esp_cam_ctlr_format_conversion` を呼びます。ドライバーは次の変換に対応しています。

    * YUV から RGB
    * RGB から YUV
    * YUV から YUV

    対応する色の範囲は次のとおりです。

    * フルレンジ: RGB と YUV のどちらも 0-255
    * リミテッドレンジ: RGB は 16-240、YUV の Y は 16-240、U-V は 16-235

    .. note::

        - :cpp:member:`esp_cam_ctlr_dvp_config_t::cam_data_width` を 8 に設定した場合:

            - CAM_PCLK の周波数は 80 MHz 未満を推奨します。
            - :cpp:func:`esp_cam_ctlr_format_conversion` で YUV-RGB のフォーマット変換も設定する場合、CAM_PCLK の周波数は 60 MHz 未満を推奨します。

        - :cpp:member:`esp_cam_ctlr_dvp_config_t::cam_data_width` を 16 に設定した場合:

            - CAM_PCLK の周波数は 40 MHz 未満を推奨します。
            - :cpp:func:`esp_cam_ctlr_format_conversion` で YUV-RGB のフォーマット変換も設定する場合、CAM_PCLK の周波数は 30 MHz 未満を推奨します。

    .. code:: c

        #include "esp_err.h"
        #include "esp_cam_ctlr.h"
        #include "esp_cam_ctlr_types.h"
        #include "esp_cam_ctlr_isp_dvp.h"

        void app_main(void)
        {
            esp_cam_ctlr_handle_t cam_handle = NULL;

            esp_cam_ctlr_dvp_pin_config_t pin_cfg = {
                .data_width = EXAMPLE_DVP_CAM_DATA_WIDTH,
                .data_io = {
                    EXAMPLE_DVP_CAM_D0_IO,
                    EXAMPLE_DVP_CAM_D1_IO,
                    EXAMPLE_DVP_CAM_D2_IO,
                    EXAMPLE_DVP_CAM_D3_IO,
                    EXAMPLE_DVP_CAM_D4_IO,
                    EXAMPLE_DVP_CAM_D5_IO,
                    EXAMPLE_DVP_CAM_D6_IO,
                    EXAMPLE_DVP_CAM_D7_IO,
                },
                .vsync_io = EXAMPLE_DVP_CAM_VSYNC_IO,
                .de_io = EXAMPLE_DVP_CAM_DE_IO,
                .pclk_io = EXAMPLE_DVP_CAM_PCLK_IO,
                .xclk_io = EXAMPLE_DVP_CAM_XCLK_IO, // Set XCLK pin to generate XCLK signal
            };

            esp_cam_ctlr_dvp_config_t dvp_config = {
                .ctlr_id = 0,
                .clk_src = CAM_CLK_SRC_DEFAULT,
                .h_res = CONFIG_EXAMPLE_CAM_HRES,
                .v_res = CONFIG_EXAMPLE_CAM_VRES,
                .input_data_color_type = CAM_CTLR_COLOR_RGB565,
                .output_data_color_type = CAM_CTLR_COLOR_RGB565,
                .dma_burst_size = 128,
                .pin = &pin_cfg,
                .bk_buffer_dis = 1,
                .xclk_freq = EXAMPLE_DVP_CAM_XCLK_FREQ_HZ,
            };

            ESP_ERROR_CHECK(esp_cam_new_dvp_ctlr(&dvp_config, &cam_handle));
        }

カメラコントローラードライバーをアンインストールする
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

不要になったカメラコントローラードライバーのリソースを解放するには、:cpp:func:`esp_cam_ctlr_del` を呼びます。これにより、使用しているハードウェアが解放されます。

.. _cam-enable-disable:

カメラコントローラードライバーを有効または無効にする
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

カメラコントローラーを操作する前に、:cpp:func:`esp_cam_ctlr_enable` を呼んでドライバーを有効にします。ドライバーの状態が **init** から **enable** へ切り替わります。

.. code:: c

        #include "esp_cam_ctlr.h"
        #include "esp_cam_ctlr_types.h"
        #include "esp_err.h"

        void app_main(void)
        {
            esp_cam_ctlr_handle_t handle;
            ESP_ERROR_CHECK(esp_cam_ctlr_enable(handle));
        }

ドライバーを無効にして **init** 状態へ戻すには、:cpp:func:`esp_cam_ctlr_disable` を呼びます。

.. code:: c

        #include "esp_err.h"
        #include "esp_cam_ctlr.h"
        #include "esp_cam_ctlr_types.h"

        void app_main(void)
        {
            esp_cam_ctlr_handle_t handle;
            ESP_ERROR_CHECK(esp_cam_ctlr_disable(handle));
        }

.. _cam-start-stop:

カメラコントローラードライバーを開始または停止する
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

カメラセンサーから信号を受信する前に、:cpp:func:`esp_cam_ctlr_start` を呼んでドライバーを開始します。ドライバーの状態が **enable** から **start** へ切り替わります。

.. code:: c

        #include "esp_err.h"
        #include "esp_log.h"
        #include "esp_cam_ctlr.h"
        #include "esp_cam_ctlr_types.h"

        void app_main(void)
        {
            esp_cam_ctlr_handle_t handle = NULL;
            ESP_ERROR_CHECK(esp_cam_ctlr_start(handle));
            ESP_LOGI("CAM", "Camera controller started successfully");
        }

ドライバーを停止して **enable** 状態へ戻すには、:cpp:func:`esp_cam_ctlr_stop` を呼びます。

.. code:: c

        #include "esp_err.h"
        #include "esp_cam_ctlr.h"
        #include "esp_cam_ctlr_types.h"

        void app_main(void)
        {
            esp_cam_ctlr_handle_t handle = NULL;
            ESP_ERROR_CHECK(esp_cam_ctlr_stop(handle));
        }

.. _cam-receive:

カメラセンサーからデータを受信する
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

カメラセンサーからデータを受信するには、:cpp:func:`esp_cam_ctlr_receive` を呼びます。

.. code:: c

    #include "esp_err.h"
    #include "esp_cam_ctlr.h"
    #include "esp_cam_ctlr_types.h"

    ESP_ERROR_CHECK(esp_cam_ctlr_receive(handle, &my_trans, ESP_CAM_CTLR_MAX_DELAY));

.. _cam-callback:

イベントコールバックを登録する
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

カメラコントローラードライバーがデータの受信を始めると、イベントが動的に発生することがあります。イベントが発生したときにユーザー定義の関数を実行するには、:cpp:func:`esp_cam_ctlr_register_event_callbacks` でコールバック関数を登録します。対応しているイベントコールバックは、:cpp:type:`esp_cam_ctlr_evt_cbs_t` に列挙されています。

- :cpp:member:`esp_cam_ctlr_evt_cbs_t::on_get_new_trans` -- ドライバーがトランザクションを終え、新しいトランザクション記述子を取得しようとするときに呼ばれます。:cpp:func:`s_ctlr_csi_start` の中でも呼ばれます。このコールバックが新しいトランザクション記述子を渡さない場合、``bk_buffer_dis`` フラグがセットされていれば、ドライバーは内部のバックアップバッファを使います。

- :cpp:member:`esp_cam_ctlr_evt_cbs_t::on_trans_finished` -- ドライバーがトランザクションを終えたときに呼ばれます。この関数は ISR コンテキストで実行されます。ブロックしないようにしてください（たとえば、``ISR`` サフィックス付きの FreeRTOS API だけを使います）。

.. _cam-thread-safety:

スレッド安全性
^^^^^^^^^^^^^^

次のファクトリ関数はスレッドセーフです。追加のロックなしで、別々の RTOS タスクから呼び出せます。

.. list::

    :SOC_MIPI_CSI_SUPPORTED: - :cpp:func:`esp_cam_new_csi_ctlr`
    :SOC_ISP_DVP_SUPPORTED: - :cpp:func:`esp_cam_new_isp_dvp_ctlr`
    - :cpp:func:`esp_cam_ctlr_del`

.. _cam-kconfig-options:

Kconfig オプション
^^^^^^^^^^^^^^^^^^

キャッシュが無効なとき、次の Kconfig オプションが割り込みハンドラの動作に影響します。

.. list::

    :SOC_MIPI_CSI_SUPPORTED: - ``CONFIG_CAM_CTLR_MIPI_CSI_ISR_CACHE_SAFE``。詳細は :ref:`cam-thread-safety` を参照してください。
    :SOC_ISP_DVP_SUPPORTED: - ``CONFIG_CAM_CTLR_ISP_DVP_ISR_CACHE_SAFE``。詳細は :ref:`cam-thread-safety` を参照してください。

.. _cam-iram-safe:

IRAM 安全性
^^^^^^^^^^^

既定では、フラッシュの書き込みまたは消去でキャッシュが無効になっている間、CSI の割り込みは遅延します。キャッシュが再び有効になったあとに処理されます。

次の Kconfig オプションは、次のことを行います。

.. list::

    :SOC_MIPI_CSI_SUPPORTED: - ``CONFIG_CAM_CTLR_MIPI_CSI_ISR_CACHE_SAFE``
    :SOC_ISP_DVP_SUPPORTED: - ``CONFIG_CAM_CTLR_ISP_DVP_ISR_CACHE_SAFE``

- キャッシュが無効でも、割り込みを処理できるようにします。
- ISR が使うすべての関数を IRAM に配置します。
- ドライバーオブジェクトを DRAM に配置します（PSRAM へマップされないようにするため）。

これにより、キャッシュが無効な間も割り込みを実行できますが、IRAM の使用量は増えます。キャッシュが無効なときは、ユーザーのコールバックと、それに関連するコードおよびデータが IRAM セーフまたは DRAM セーフであることを確認してください。

アプリケーション例
------------------

* :example:`peripherals/camera/mipi_isp_dsi` は、``esp_driver_cam`` コンポーネントを使い、ISP モジュール経由で MIPI CSI カメラセンサーから信号を取り込み、DSI インターフェース経由で LCD 画面に表示する方法を示します。
* :example:`peripherals/camera/dvp_isp_dsi` は、``esp_driver_cam`` コンポーネントを使い、ISP モジュール経由で DVP カメラセンサーから信号を取り込み、DSI インターフェース経由で LCD 画面に表示する方法を示します。
* :example:`peripherals/camera/dvp_dsi` は、``esp_driver_cam`` コンポーネントを使い、DVP カメラセンサーのデータを取り込んで MIPI DSI の LCD に表示する方法を示します。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/camera_driver.html>`_
