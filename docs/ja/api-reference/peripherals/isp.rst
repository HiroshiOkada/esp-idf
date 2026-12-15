イメージシグナルプロセッサ（ISP）
=================================

:link_to_translation:`en:[English]`

はじめに
--------

{IDF_TARGET_NAME} には、多数の画像処理アルゴリズムからなる機能パイプラインであるイメージシグナルプロセッサ（ISP）が搭載されています。ISP は DVP カメラ、MIPI-CSI カメラ、またはシステムメモリから画像データを受け取り、DMA 経由で処理後の画像データをシステムメモリに書き込みます。ISP は他のカメラコントローラーモジュールと連携して動作するよう設計されており、単独では動作できません。

用語
----

.. list::

    - MIPI-CSI: カメラシリアルインターフェース。MIPI 仕様に準拠したカメラ向け高速シリアルインターフェースです
    - DVP: デジタルビデオパラレルインターフェース。一般に vsync、hsync、de、データ信号で構成されます
    - RAW: イメージセンサーから直接出力される未処理データ。通常 R、Gr、Gb、B の 4 チャネルに分かれ、ビット幅に応じて RAW8、RAW10、RAW12 などに分類されます
    - RGB: 赤、緑、青で構成されるカラー画像フォーマット。各色のビット幅に応じて RGB888、RGB565 などに分類されます
    - YUV: 輝度と色差で構成されるカラー画像フォーマット。データ配置に応じて YUV444、YUV422、YUV420 などに分類されます
    - AF: オートフォーカス
    - AWB: オートホワイトバランス
    - AE: オートエクスポージャ
    - HIST: ヒストグラム
    - BF: ベイヤノイズフィルタ
    - BLC: ブラックレベル補正
    - LSC: レンズシェーディング補正
    - CCM: カラー補正マトリクス

ISP パイプライン
----------------

.. blockdiag::
    :scale: 100%
    :caption: ISP パイプライン
    :align: center

    blockdiag isp_pipeline {
        orientation = portrait;
        node_height = 30;
        node_width = 120;
        span_width = 100;
        default_fontsize = 16;

        isp_header [label = "ISP Header"];
        isp_tail [label = "ISP Tail"];
        isp_chs [label = "Contrast &\n Hue & Saturation", width = 150, height = 70];
        isp_yuv [label = "YUV Limit\n YUB2RGB", width = 120, height = 70];

        isp_header -> BLC -> DPC -> BF -> LSC -> Demosaic -> WBG -> CCM -> Gamma -> RGB2YUV -> SHARP -> isp_chs -> isp_yuv -> CROP -> isp_tail;

        LSC -> HIST
        Demosaic -> WBG
        Demosaic -> AWB
        Demosaic -> AE
        Demosaic -> HIST
        WBG -> AWB
        Gamma -> AE
        RGB2YUV -> HIST
        RGB2YUV -> AF
    }

機能の概要
----------

ISP ドライバーは次のサービスを提供します。

- :ref:`isp-resource-allocation` — 適切な設定で ISP リソースを割り当てる方法と、使用後にリソースを解放する方法を説明します。
- :ref:`isp-enable-disable` — ISP プロセッサーを有効化・無効化する方法を説明します。
- :ref:`isp-dma-input` — メモリに保存した画像フレームを DW-GDMA 経由で ISP に投入する方法を説明します。
- :ref:`isp-af-statistics` — AF 統計をワンショットまたは連続で取得する方法を説明します。
- :ref:`isp-awb-statistics` — AWB のホワイトパッチ統計をワンショットまたは連続で取得する方法を説明します。
- :ref:`isp-ae-statistics` — AE 統計をワンショットまたは連続で取得する方法を説明します。
- :ref:`isp-hist-statistics` — ヒストグラム統計をワンショットまたは連続で取得する方法を説明します。
- :ref:`isp-bf` — BF 機能を有効化・設定する方法を説明します。
- :ref:`isp-blc` — BLC 機能を有効化・設定する方法を説明します。
- :ref:`isp-dpc` — 静的・動的デッドピクセル補正を設定する方法を説明します。
- :ref:`isp-lsc` — LSC 機能を有効化・設定する方法を説明します。
- :ref:`isp-ccm-config` — CCM を設定する方法を説明します。
- :ref:`isp-demosaic` — デモザイク機能を設定する方法を説明します。
- :ref:`isp-gamma-correction` — ガンマ補正を有効化・設定する方法を説明します。
- :ref:`isp-sharpen` — シャープン機能を設定する方法を説明します。
- :ref:`isp-crop` — 画像クロップ機能を有効化・設定する方法を説明します。
- :ref:`isp-callback` — ユーザー固有のコードを ISP ドライバーのイベントコールバックに接続する方法を説明します。
- :ref:`isp-thread-safety` — ドライバーがスレッドセーフを保証する API を列挙します。
- :ref:`isp-kconfig-options` — ドライバーに異なる効果をもたらす対応 Kconfig オプションを列挙します。
- :ref:`isp-iram-safe` — キャッシュが無効なときも ISP 割り込みと制御関数がより確実に動作するためのヒントを説明します。

.. _isp-resource-allocation:

リソースの割り当て
^^^^^^^^^^^^^^^^^^

ISP ドライバーのインストール
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ISP ドライバーは :cpp:type:`esp_isp_processor_cfg_t` で指定する設定が必要です。

:cpp:type:`esp_isp_processor_cfg_t` の設定を指定した場合、:cpp:func:`esp_isp_new_processor` を呼んで ISP プロセッサーを割り当て・初期化できます。正常に実行されると、この関数は ISP プロセッサーハンドルを返します。次のコードを参考にしてください。

.. code-block:: c

    esp_isp_processor_cfg_t isp_config = {
        .clk_src = ISP_CLK_SRC_DEFAULT,
        ...
    };

    isp_proc_handle_t isp_proc = NULL;
    ESP_ERROR_CHECK(esp_isp_new_processor(&isp_config, &isp_proc));

作成したハンドルで ISP ドライバーの有効化／無効化や、その他 ISP モジュールのインストールができます。

.. note::

    MIPI CSI または ISP_DVP をカメラコントローラーとして使う場合、ISP ペリフェラルは必要です。つまり ISP 機能が不要でも、:cpp:func:`esp_isp_new_processor` を呼んで ISP ドライバーをインストールする必要があります。

    ISP 機能が不要な場合、ISP ドライバーは ISP パイプラインをバイパスし、必要な機能だけを有効にできます。:cpp:member:`esp_isp_processor_cfg_t::bypass_isp` を設定すると実現できます。

ISP オートフォーカス（AF）ドライバーのインストール
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ISP オートフォーカス（AF）ドライバーは :cpp:type:`esp_isp_af_config_t` で指定する設定が必要です。

:cpp:type:`esp_isp_af_config_t` の設定を指定した場合、:cpp:func:`esp_isp_new_af_controller` を呼んで ISP AF コントローラーを割り当て・初期化できます。正常に実行されると、この関数は ISP AF コントローラーハンドルを返します。次のコードを参考にしてください。

.. code-block:: c

    esp_isp_af_config_t af_config = {
        .edge_thresh = 128,
    };
    isp_af_ctlr_t af_ctrlr = NULL;
    ESP_ERROR_CHECK(esp_isp_new_af_controller(isp_proc, &af_config, &af_ctrlr));

作成したハンドルで ISP AF ドライバーの有効化／無効化や、ISP AF 環境検出器モジュールのインストールができます。

ISP オートホワイトバランス（AWB）ドライバーのインストール
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ISP オートホワイトバランス（AWB）ドライバーは :cpp:type:`esp_isp_awb_config_t` で指定する設定が必要です。

:cpp:type:`esp_isp_awb_config_t` の設定を指定した場合、:cpp:func:`esp_isp_new_awb_controller` を呼んで ISP AWB コントローラーを割り当て・初期化できます。成功すると、この関数は ISP AWB コントローラーハンドルを返します。次のコードを参考にしてください。

.. code-block:: c

    isp_awb_ctlr_t awb_ctlr = NULL;
    uint32_t image_width = 800;
    uint32_t image_height = 600;
    /* The AWB configuration, please refer to the API comment for how to tune these parameters */
    esp_isp_awb_config_t awb_config = {
        .sample_point = ISP_AWB_SAMPLE_POINT_1,
        ...
    };
    ESP_ERROR_CHECK(esp_isp_new_awb_controller(isp_proc, &awb_config, &awb_ctlr));

このステップで作成した AWB ハンドルは、他の AWB API および AWB スキームで必要です。

ISP オートエクスポージャ（AE）ドライバーのインストール
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ISP オートエクスポージャ（AE）ドライバーは :cpp:type:`esp_isp_ae_config_t` で指定する設定が必要です。

:cpp:type:`esp_isp_ae_config_t` の設定を指定した場合、:cpp:func:`esp_isp_new_ae_controller` を呼んで ISP AE コントローラーを割り当て・初期化します。正常に実行されると、この関数は ISP AE コントローラーハンドルを返します。次のコードを参考にしてください。

.. code-block:: c

    esp_isp_ae_config_t ae_config = {
        .sample_point = ISP_AE_SAMPLE_POINT_0,
        ...
    };
    isp_ae_ctlr_t ae_ctlr = NULL;
    ESP_ERROR_CHECK(esp_isp_new_ae_controller(isp_proc, &ae_config, &ae_ctlr));

作成したハンドルで ISP AE ドライバーの有効化／無効化や、ISP AE 環境検出器のセットアップができます。

ISP ヒストグラム（HIST）ドライバーのインストール
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ISP ヒストグラム（HIST）ドライバーは :cpp:type:`esp_isp_hist_config_t` で指定する設定が必要です。

:cpp:type:`esp_isp_hist_config_t` の設定を指定した場合、:cpp:func:`esp_isp_new_hist_controller` を呼んで ISP ヒストグラムコントローラーを割り当て・初期化できます。正常に実行されると、この関数は ISP HIST コントローラーハンドルを返します。次のコードを参考にしてください。

.. list::

    - すべてのサブウィンドウ重みの小数部の合計は 256 である必要があります。そうでないと統計値が小さくなります。整数部は 0 にしてください。
    - すべての RGB 係数の小数部の合計は 256 である必要があります。そうでないと統計値が小さくなります。整数部は 0 にしてください。
    - segment_threshold は 0〜255 の範囲で昇順である必要があります。

.. code:: c

    esp_isp_hist_config_t hist_cfg = {
        .segment_threshold = {16, 32, 48, 64, 80, 96, 112, 128, 144, 160, 176, 192, 208, 224, 240},
        .hist_mode = ISP_HIST_SAMPLING_RGB,
        .rgb_coefficient.coeff_r = {
            .integer = 0,
            .decimal = 86,
        },
        .rgb_coefficient.coeff_g = {
            .integer = 0,
            .decimal = 85,
        },
        .rgb_coefficient.coeff_b = {
            .integer = 0,
            .decimal = 85,
        },
        .window_weight = {
            {{16, 0}}, {{10, 0}}, {{10, 0}}, {{10, 0}}, {{10, 0}},
            {{10, 0}}, {{10, 0}}, {{10, 0}}, {{10, 0}}, {{10, 0}},
            {{10, 0}}, {{10, 0}}, {{10, 0}}, {{10, 0}}, {{10, 0}},
            {{10, 0}}, {{10, 0}}, {{10, 0}}, {{10, 0}}, {{10, 0}},
            {{10, 0}}, {{10, 0}}, {{10, 0}}, {{10, 0}}, {{10, 0}},
        },
    };
    isp_hist_ctlr_t hist_ctlr_ctlr = NULL;
    ESP_ERROR_CHECK(esp_isp_new_hist_controller(isp_proc, &hist_config, &hist_ctlr));

作成したハンドルで ISP HIST ドライバーのセットアップの有効化／無効化ができます。

ISP ドライバーのアンインストール
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

以前インストールした ISP ドライバーが不要になった場合、次の API でリソースを解放し、基盤ハードウェアを返却することを推奨します。

.. list::

    - :cpp:func:`esp_isp_del_processor` — ISP プロセッサー用。
    - :cpp:func:`esp_isp_del_af_controller` — ISP AF コントローラー用。
    - :cpp:func:`esp_isp_del_awb_controller` — ISP AWB コントローラー用。
    - :cpp:func:`esp_isp_del_ae_controller` — ISP AE コントローラー用。
    - :cpp:func:`esp_isp_del_hist_controller` — ISP ヒストグラムコントローラー用。

.. _isp-enable-disable:

ISP の有効化と無効化
^^^^^^^^^^^^^^^^^^^^

ISP
~~~

ISP パイプラインを実行する前に、まず :cpp:func:`esp_isp_enable` を呼んで ISP プロセッサーを有効化する必要があります。この関数は次のことを行います。

* ドライバー状態を **init** から **enable** に切り替えます。

:cpp:func:`esp_isp_disable` を呼ぶと逆の操作となり、ドライバーを **init** 状態に戻します。

.. _isp-dma-input:

ISP DMA 入力
~~~~~~~~~~~~

カメラコントローラーからの画像ストリームに加え、ISP は DW-GDMA 経由でシステムメモリから画像フレームを読み取ることもできます。DMA 入力を使うには、:cpp:type:`esp_isp_processor_cfg_t` の :cpp:member:`esp_isp_processor_cfg_t::input_data_source` を :cpp:enumerator:`ISP_INPUT_DATA_SOURCE_DWGDMA` に設定し、画像フレームに応じて入力フォーマット、出力フォーマット、解像度を設定します。

DMA 入力は、ソフトウェア生成データ、オフライン RAW 画像、その他メモリ上のテスト画像を ISP に投入するのに有用です。カメラセンサーなしで ISP パイプラインを検証したり、特定入力画像で問題を再現したりできます。:cpp:func:`esp_isp_dma_process_frame` を呼ぶと、1 つの入力バッファを ISP に送り、処理済み画像を出力バッファに書き込みます。入出力バッファは DMA からアクセス可能である必要があります。ドライバーはキャッシュ可能バッファを自動同期します。入力バッファは非アライメントのキャッシュライトバックを使います。キャッシュ可能な出力バッファアドレスとそこから導かれるフレームサイズはキャッシュラインサイズにアライメントされている必要があります。

ISP AF コントローラー
~~~~~~~~~~~~~~~~~~~~~~

ISP AF を実行する前に、まず :cpp:func:`esp_isp_af_controller_enable` を呼んで ISP AF コントローラーを有効化する必要があります。この関数は次のことを行います。

* ドライバー状態を **init** から **enable** に切り替えます。

:cpp:func:`esp_isp_af_controller_disable` を呼ぶと逆の操作となり、ドライバーを **init** 状態に戻します。

.. _isp-af-statistics:

AF ワンショット統計と連続統計
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`esp_isp_af_controller_get_oneshot_statistics` を呼ぶと、ワンショット AF 統計結果を取得できます。 次のコードを参考にしてください。

上記ワンショット API に加え、ISP AF ドライバーは AF 統計を連続で開始する方法も提供します。:cpp:func:`esp_isp_af_controller_start_continuous_statistics` で連続統計を開始し、:cpp:func:`esp_isp_af_controller_stop_continuous_statistics` で停止します。

連続統計を使う場合は、統計結果を得るために :cpp:member:`esp_isp_af_env_detector_evt_cbs_t::on_env_statistics_done` または :cpp:member:`esp_isp_af_env_detector_evt_cbs_t::on_env_change` コールバックを登録する必要があります。 登録方法は :ref:`isp-callback` を参照してください。

.. note::

    連続統計を使う場合、AF 環境検出器は無効になります。

.. code:: c

    esp_isp_af_config_t af_config = {
        .edge_thresh = 128,
    };
    isp_af_ctlr_t af_ctrlr = NULL;
    ESP_ERROR_CHECK(esp_isp_new_af_controller(isp_proc, &af_config, &af_ctrlr));
    ESP_ERROR_CHECK(esp_isp_af_controller_enable(af_ctrlr));
    isp_af_result_t result = {};
    /* Trigger the AF statistics and get its result for one time with timeout value 2000 ms */
    ESP_ERROR_CHECK(esp_isp_af_controller_get_oneshot_statistics(af_ctrlr, 2000, &result));

    /* Start continuous AF statistics */
    ESP_ERROR_CHECK(esp_isp_af_controller_start_continuous_statistics(af_ctrlr));
    // You can do other stuffs here, the statistics result can be obtained in the callback
    // ......
    // vTaskDelay(pdMS_TO_TICKS(1000));
    /* Stop continuous AF statistics */
    ESP_ERROR_CHECK(esp_isp_af_controller_stop_continuous_statistics(af_ctrlr));

    /* Disable the AF controller */
    ESP_ERROR_CHECK(esp_isp_af_controller_disable(af_ctrlr));
    /* Delete the AF controller and free the resources */
    ESP_ERROR_CHECK(esp_isp_del_af_controller(af_ctrlr));

AF 環境検出器の設定
^^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`esp_isp_af_controller_set_env_detector` を呼ぶと、ISP AF 環境検出器を設定できます。 You can take following code as reference:

.. code-block:: c

    esp_isp_af_env_config_t env_config = {
        .interval = 10,
    };
    isp_af_ctlr_t af_ctrlr = NULL;
    ESP_ERROR_CHECK(esp_isp_new_af_controller(isp_proc, &af_config, &af_ctrlr));
    ESP_ERROR_CHECK(esp_isp_af_controller_set_env_detector(af_ctrlr, &env_config));

AF 環境検出器の設定 Threshold
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`esp_isp_af_controller_set_env_detector_threshold` を呼ぶと、ISP AF 環境検出器のしきい値を設定できます。

.. code-block:: c

    int definition_thresh = 0;
    int luminance_thresh = 0;
    ESP_ERROR_CHECK(esp_isp_af_env_detector_set_threshold(env_detector, definition_thresh, luminance_thresh));

ISP AWB コントローラー
~~~~~~~~~~~~~~~~~~~~~~~

ISP AWB を実行する前に、まず :cpp:func:`esp_isp_awb_controller_enable` を呼んで ISP AWB コントローラーを有効化する必要があります。この関数は次のことを行います。

* ドライバー状態を **init** から **enable** に切り替えます。

:cpp:func:`esp_isp_awb_controller_disable` を呼ぶと逆の操作となり、ドライバーを **init** 状態に戻します。

.. _isp-awb-statistics:

AWB ワンショット統計と連続統計
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`esp_isp_awb_controller_get_oneshot_statistics` を呼ぶと、ホワイトパッチのワンショット AWB 統計結果を取得できます。 次のコードを参考にしてください。

上記ワンショット API に加え、ISP AWB ドライバーは AWB 統計を連続で開始する方法も提供します。:cpp:func:`esp_isp_awb_controller_start_continuous_statistics` で連続統計を開始し、:cpp:func:`esp_isp_awb_controller_stop_continuous_statistics` で停止します。

連続統計を使う場合は、統計結果を得るために :cpp:member:`esp_isp_awb_cbs_t::on_statistics_done` コールバックを登録する必要があります。 登録方法は :ref:`isp-callback` を参照してください。

.. code-block:: c

    bool example_isp_awb_on_statistics_done_cb(isp_awb_ctlr_t awb_ctlr, const esp_isp_awb_evt_data_t *edata, void *user_data);
    // ...
    isp_awb_ctlr_t awb_ctlr = NULL;
    uint32_t image_width = 800;
    uint32_t image_height = 600;
    /* The AWB configuration, please refer to the API comment for how to tune these parameters */
    esp_isp_awb_config_t awb_config = {
        .sample_point = ISP_AWB_SAMPLE_POINT_1,
        ...
    };
    isp_awb_stat_result_t stat_res = {};
    /* Create the AWB controller */
    ESP_ERROR_CHECK(esp_isp_new_awb_controller(isp_proc, &awb_config, &awb_ctlr));
    /* Register the AWB callback */
    esp_isp_awb_cbs_t awb_cb = {
        .on_statistics_done = example_isp_awb_on_statistics_done_cb,
    };
    ESP_ERROR_CHECK(esp_isp_awb_register_event_callbacks(awb_ctlr, &awb_cb, NULL));
    /* Enable the AWB controller */
    ESP_ERROR_CHECK(esp_isp_awb_controller_enable(awb_ctlr));

    /* Get one-shot AWB statistics result */
    ESP_ERROR_CHECK(esp_isp_awb_controller_get_oneshot_statistics(awb_ctlr, -1, &stat_res));

    /* Start continuous AWB statistics, note that continuous statistics requires `on_statistics_done` callback */
    ESP_ERROR_CHECK(esp_isp_awb_controller_start_continuous_statistics(awb_ctlr));
    // You can do other stuffs here, the statistics result can be obtained in the callback
    // ......
    // vTaskDelay(pdMS_TO_TICKS(1000));
    /* Stop continuous AWB statistics */
    ESP_ERROR_CHECK(esp_isp_awb_controller_stop_continuous_statistics(awb_ctlr));

    /* Disable the AWB controller */
    ESP_ERROR_CHECK(esp_isp_awb_controller_disable(awb_ctlr));
    /* Delete the AWB controller and free the resources */
    ESP_ERROR_CHECK(esp_isp_del_awb_controller(awb_ctlr));

ISP AE コントローラー
~~~~~~~~~~~~~~~~~~~~~~

ISP AE を実行する前に、まず :cpp:func:`esp_isp_ae_controller_enable` を呼んで ISP AE コントローラーを有効化する必要があります。この関数は次のことを行います。

* ドライバー状態を **init** から **enable** に切り替えます。

:cpp:func:`esp_isp_ae_controller_disable` を呼ぶと逆の操作となり、ドライバーを **init** 状態に戻します。

.. _isp-ae-statistics:

AE ワンショット統計と連続統計
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`esp_isp_ae_controller_get_oneshot_statistics` を呼ぶと、ワンショット AE 統計結果を取得できます。 次のコードを参考にしてください。

AE ワンショット統計を使う場合は、結果が環境検出器で上書きされないよう AE 連続モードを無効にする必要があります。ワンショット操作が終わったら、再度連続モードを開始してください。

上記ワンショット API に加え、ISP AE ドライバーは AE 統計を連続で開始する方法も提供します。:cpp:func:`esp_isp_ae_controller_start_continuous_statistics` で連続統計を開始し、:cpp:func:`esp_isp_ae_controller_stop_continuous_statistics` で停止します。

連続統計を使う場合は、統計結果を得るために :cpp:member:`esp_isp_ae_env_detector_evt_cbs_t::on_env_statistics_done` または :cpp:member:`esp_isp_ae_env_detector_evt_cbs_t::on_env_change` コールバックを登録する必要があります。 登録方法は :ref:`isp-callback` を参照してください。

.. note::

    ワンショット統計を使う場合、AE 環境検出器は一時的に無効になり、ワンショット完了後に自動的に復帰します。

.. code-block:: c

    esp_isp_ae_config_t ae_config = {
        .sample_point = ISP_AE_SAMPLE_POINT_0,
    };
    isp_ae_ctlr_t ae_ctlr = NULL;
    ESP_ERROR_CHECK(esp_isp_new_ae_controller(isp_proc, &ae_config, &ae_ctlr));
    ESP_ERROR_CHECK(esp_isp_ae_controller_enable(ae_ctlr));
    isp_ae_result_t result = {};
    /* Trigger the AE statistics and get its result for one time with timeout value 2000 ms. */
    ESP_ERROR_CHECK(esp_isp_ae_controller_get_oneshot_statistics(ae_ctlr, 2000, &result));

    /* Start continuous AE statistics */
    ESP_ERROR_CHECK(esp_isp_ae_controller_start_continuous_statistics(ae_ctlr));
    // You can do other stuffs here, the statistics result can be obtained in the callback
    // ......
    // vTaskDelay(pdMS_TO_TICKS(1000));
    /* Stop continuous AE statistics */
    ESP_ERROR_CHECK(esp_isp_ae_controller_stop_continuous_statistics(ae_ctlr));

    /* Disable the AE controller */
    ESP_ERROR_CHECK(esp_isp_ae_controller_disable(ae_ctlr));
    /* Delete the AE controller and free the resources */
    ESP_ERROR_CHECK(esp_isp_del_ae_controller(ae_ctlr));

AE 環境検出器の設定
^^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`esp_isp_ae_controller_set_env_detector` を呼ぶと、ISP AE 環境検出器を設定できます。 次のコードを参考にしてください。

.. code:: c

    esp_isp_ae_env_config_t env_config = {
        .interval = 10,
    };
    ESP_ERROR_CHECK(esp_isp_ae_controller_set_env_detector(ae_ctlr, &env_config));

AE 環境検出器の設定 Threshold
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`esp_isp_ae_controller_set_env_detector_threshold` を呼ぶと、ISP AE 環境検出器のしきい値（1〜255）を設定できます。

.. code:: c

    esp_isp_ae_env_thresh_t env_thresh = {
        .low_thresh = 110,
        .high_thresh = 130,
    };
    ESP_ERROR_CHECK(esp_isp_ae_controller_set_env_detector_threshold(ae_ctlr, env_thresh));

.. _isp-hist:

ISP ヒストグラムコントローラー
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ISP ヒストグラム統計を実行する前に、まず :cpp:func:`esp_isp_hist_controller_enable` を呼んで ISP ヒストグラムコントローラーを有効化する必要があります。この関数は次のことを行います。

* ドライバー状態を **init** から **enable** に切り替えます。

:cpp:func:`esp_isp_hist_controller_disable` を呼ぶと逆の操作となり、ドライバーを **init** 状態に戻します。

.. _isp-hist-statistics:

ヒストグラム ワンショット統計と連続統計
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`esp_isp_hist_controller_get_oneshot_statistics` を呼ぶと、ワンショットヒストグラム統計結果を取得できます。 次のコードを参考にしてください。

上記ワンショット API に加え、ISP ヒストグラムドライバーはヒストグラム統計を連続で開始する方法も提供します。:cpp:func:`esp_isp_hist_controller_start_continuous_statistics` で連続統計を開始し、:cpp:func:`esp_isp_hist_controller_stop_continuous_statistics` で停止します。

連続統計を使う場合は、統計結果を得るために :cpp:member:`esp_isp_hist_cbs_t::on_statistics_done` コールバックを登録する必要があります。 登録方法は :ref:`isp-callback` を参照してください。

.. code:: c

    static bool s_hist_scheme_on_statistics_done_callback(isp_hist_ctlr_t awb_ctrlr, const esp_isp_hist_evt_data_t *edata, void *user_data)
    {
        for(int i = 0; i < 16; i++) {
            esp_rom_printf(DRAM_STR("val %d is %x\n"), i, edata->hist_result.hist_value[i]); // get the histogram statistic value
        }
        return true;
    }

    esp_isp_hist_cbs_t hist_cbs = {
        .on_statistics_done = s_hist_scheme_on_statistics_done_callback,
    };

    esp_isp_hist_register_event_callbacks(hist_ctlr, &hist_cbs, hist_ctlr);
    esp_isp_hist_controller_enable(hist_ctlr);


.. _isp-bf:

ISP BF コントローラー
~~~~~~~~~~~~~~~~~~~~~~

このパイプラインはベイヤモードでの画像入力ノイズ除去に使います。

:cpp:func:`esp_isp_bf_configure` を呼ぶと BF 機能を設定できます。 you can take following code as reference.

.. code-block:: c

    esp_isp_bf_config_t bf_config = {
        .denoising_level = 5,
        .bf_template = {
            {1, 2, 1},
            {2, 4, 2},
            {1, 2, 1},
        },
        ...
    };
    ESP_ERROR_CHECK(esp_isp_bf_configure(isp_proc, &bf_config));
    ESP_ERROR_CHECK(esp_isp_bf_enable(isp_proc));

:cpp:member:`esp_isp_bf_config_t::bf_template` はベイヤデノイズに使います。:cpp:member:`esp_isp_bf_config_t::bf_template` にはガウシアンフィルタテンプレートまたは平均フィルタテンプレートを設定できます。

:cpp:func:`esp_isp_bf_configure` を呼んだあと、:cpp:func:`esp_isp_bf_enable` を呼んで ISP BF コントローラーを有効化する必要があります。この関数は次のことを行います。

* ドライバー状態を **init** から **enable** に切り替えます。

:cpp:func:`esp_isp_bf_disable` を呼ぶと逆の操作となり、ドライバーを **init** 状態に戻します。


.. _isp-blc:

ISP BLC コントローラー
^^^^^^^^^^^^^^^^^^^^^^^^

ブラックレベル補正（BLC）は、画像のブラックレベルの不均一に起因する問題を改善することを目的とします。

:cpp:func:`esp_isp_blc_configure` を呼ぶと BLC モジュールを設定して補正を行えます。

.. code-block:: c

    esp_isp_blc_config_t blc_config = {
        .window = {
            .top_left = {
                .x = 0,
                .y = 0,
            },
            .btm_right = {
                .x = CONFIG_EXAMPLE_MIPI_CSI_DISP_HRES,
                .y = CONFIG_EXAMPLE_MIPI_CSI_DISP_VRES,
            },
        },
        .filter_enable = true,
        .filter_threshold = {
            .top_left_chan_thresh = 128,
            .top_right_chan_thresh = 128,
            .bottom_left_chan_thresh = 128,
            .bottom_right_chan_thresh = 128,
        },
        .stretch = {
            .top_left_chan_stretch_en = true,
            .top_right_chan_stretch_en = true,
            .bottom_left_chan_stretch_en = true,
            .bottom_right_chan_stretch_en = true,
        },
    };
    ESP_ERROR_CHECK(esp_isp_blc_configure(isp_proc, &blc_config));
    ESP_ERROR_CHECK(esp_isp_blc_enable(isp_proc));

:cpp:func:`esp_isp_blc_configure` を呼んだあと、:cpp:func:`esp_isp_blc_enable` を呼んで ISP BLC コントローラーを有効化する必要があります。この関数は次のことを行います。

* ドライバー状態を **init** から **enable** に切り替えます。

:cpp:func:`esp_isp_blc_disable` を呼ぶと逆の操作となり、ドライバーを **init** 状態に戻します。

:cpp:func:`esp_isp_blc_set_correction_offset` を呼ぶと BLC 補正オフセットを設定できます。

.. code-block:: c

    esp_isp_blc_offset_t blc_offset = {
        .top_left_chan_offset = 20,
        .top_right_chan_offset = 20,
        .bottom_left_chan_offset = 20,
        .bottom_right_chan_offset = 20,
    };
    ESP_ERROR_CHECK(esp_isp_blc_set_correction_offset(isp_proc, &blc_offset));


.. _isp-dpc:

ISP DPC コントローラー
^^^^^^^^^^^^^^^^^^^^^^^^

デッドピクセル補正（DPC）は、後続 ISP 処理段階の前に RAW ベイヤ画像の欠陥ピクセルを補正します。隣接するベイヤピクセルは色が異なるため、DPC は中心ピクセル周囲の同色 8 近傍で 3×3 の同色近傍を構成します。欠陥ピクセルを検出すると、ハードウェアは中心ピクセルを近傍の中央値で置き換えます。

DPC は次の 2 つの補完的な補正モードをサポートします。

- **静的補正** は固定位置の欠陥向けです。ソフトウェアは均一な白フレームで暗ピクセルを、均一な黒フレームで明ピクセルをキャリブレーションし、結果を座標リストにマージします。事前キャリブレーション済みリストの提供も可能です。設定時にドライバーはリストをハードウェア LUT に書き込み、ハードウェアは一致する座標のピクセルを毎フレーム近傍中央値で置き換えます。
- **動的補正** は一時的な欠陥や未知位置の欠陥向けで、座標リストは不要です。動的手法 1 は同色近傍の最小値・最大値と絶対しきい値で明・暗欠陥を検出します。動的手法 2 は近傍最大値の比率範囲で中心ピクセルを一次スクリーニングし、近傍推定と適応的な明・暗係数で二次テストを行います。

両モードは同時に有効化できます。DPC が無効の間に、使用する補正モードについて :cpp:func:`esp_isp_dpc_static_configure` と :cpp:func:`esp_isp_dpc_dynamic_configure` を呼び、共通 DPC 設定には :cpp:func:`esp_isp_dpc_configure` を呼び、続けて :cpp:func:`esp_isp_dpc_enable` を呼びます。静的座標リストを変更する場合は、再設定前に DPC を無効にしてください。

静的補正とキャリブレーション
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

静的補正は 0〜512 個の :cpp:type:`esp_isp_dpc_pixel_coord_t` 座標を受け付けます。各座標には ``x`` と ``y`` フィールドがあります。配列は y/x の昇順で、重複がなく、すべての座標が入力フレーム内である必要があります。:cpp:func:`esp_isp_dpc_static_configure` は呼び出し時に座標をハードウェア LUT 形式へ変換するため、呼び出し側は戻り後に座標配列を解放できます。

座標リストをキャリブレーションするには、均一な白フレームで暗ピクセルを、均一な黒フレームで明ピクセルを検出します。キャリブレーション開始 API の各呼び出しは内部で DPC を有効にし、対応する入力フレームを 1 枚受け付けます。結果を読み出すと DPC は再び無効になり、次のキャリブレーションまたは最終静的設定を開始できます。

次の手順で静的補正をキャリブレーションして有効化します。``white_frame`` と ``black_frame`` は均一な RAW 入力フレームである必要があります。取得方法は次のとおりです。

- **白フレーム**: センサー視野を均一でテクスチャのない明るいターゲットで満たします。積分球ソースやピンボケしたマット白反射板などです。影、周辺減光、反射、飽和領域は避けてください。
- **黒フレーム**: レンズキャップや暗室などですべての光を遮断します。光漏れ、ステータス LED、その他の迷光がセンサーに届かないようにしてください。

各フレームの ISP への投入と完了待ちの方法は入力ソースに依存します。以下は DMA 入力の例で、``output_frame`` は DMA 出力バッファです。

.. code-block:: c

    esp_isp_dpc_calibration_config_t white_calibration_config = {
        .threshold = 0xf0,
        .enable_output = true,
    };
    esp_isp_dpc_calibration_config_t black_calibration_config = {
        .threshold = 0x0a,
        .enable_output = true,
    };
    static esp_isp_dpc_calibration_ref_t white_ref;
    static esp_isp_dpc_calibration_ref_t black_ref;
    static esp_isp_dpc_calibration_ref_t merged_ref;

    // Find dark defective pixels from a white frame.
    esp_isp_dpc_static_calibration_start_once(isp_proc, ESP_ISP_DPC_CALIBRATION_IMAGE_WHITE, &white_calibration_config);
    // Feed white_frame to the ISP and wait until processing completes.
    // For example, with DMA input:
    esp_isp_dma_process_frame(isp_proc, output_frame, white_frame, 1000);
    esp_isp_dpc_calibration_read_result(isp_proc, 1000, &white_ref);

    // Find bright defective pixels from a black frame.
    esp_isp_dpc_static_calibration_start_once(isp_proc, ESP_ISP_DPC_CALIBRATION_IMAGE_BLACK, &black_calibration_config);
    // Feed black_frame to the ISP and wait until processing completes.
    // For example, with DMA input:
    esp_isp_dma_process_frame(isp_proc, output_frame, black_frame, 1000);
    esp_isp_dpc_calibration_read_result(isp_proc, 1000, &black_ref);

    // Merge, sort, and remove duplicate coordinates before writing the static LUT.
    const esp_isp_dpc_calibration_ref_t *calibration_refs[] = {
        &white_ref,
        &black_ref,
    };
    esp_isp_dpc_calibration_merge_result(calibration_refs, 2, &merged_ref);
    esp_isp_dpc_static_config_t static_dpc_config = {
        .dead_pixel_coords = merged_ref.dead_pixel_coords,
        .dead_pixel_count = merged_ref.dead_pixel_count,
    };
    esp_isp_dpc_config_t common_dpc_config = {
        .flags.update_once_configured = true,
    };
    esp_isp_dpc_static_configure(isp_proc, &static_dpc_config);
    esp_isp_dpc_configure(isp_proc, &common_dpc_config);
    esp_isp_dpc_enable(isp_proc);

:cpp:func:`esp_isp_dpc_calibration_merge_result` は任意の正の参照数を受け付けるソフトウェア専用ユーティリティです。ISP プロセッサーやハードウェアにはアクセスしません。すべての座標を y/x でソートし、重複を除去し、最大 :c:macro:`ESP_ISP_DPC_MAX_DEAD_PIXELS` 個の座標を保持します。

N 個の参照をマージするには、アドレス配列と要素数を :cpp:func:`esp_isp_dpc_calibration_merge_result` に渡します。

.. code-block:: c

    const esp_isp_dpc_calibration_ref_t *refs[] = {
        &ref_0,
        &ref_1,
        &ref_2,
    };
    const size_t ref_count = sizeof(refs) / sizeof(refs[0]);
    static esp_isp_dpc_calibration_ref_t merged_ref;

    ESP_ERROR_CHECK(esp_isp_dpc_calibration_merge_result(refs, ref_count, &merged_ref));

工場キャリブレーションなどで既に欠陥ピクセル座標リストがある場合、上記の白・黒フレームキャリブレーション手順は省略できます。座標配列を直接 :cpp:func:`esp_isp_dpc_static_configure` に渡してください。

.. code-block:: c

    static const esp_isp_dpc_pixel_coord_t factory_bad_pixels[] = {
        {.x = 24, .y = 24},
        {.x = 56, .y = 24},
        {.x = 25, .y = 72},
    };
    esp_isp_dpc_static_config_t static_dpc_config = {
        .dead_pixel_coords = factory_bad_pixels,
        .dead_pixel_count = sizeof(factory_bad_pixels) / sizeof(factory_bad_pixels[0]),
    };
    esp_isp_dpc_config_t common_dpc_config = {
        .flags.update_once_configured = true,
    };
    esp_isp_dpc_static_configure(isp_proc, &static_dpc_config);
    esp_isp_dpc_configure(isp_proc, &common_dpc_config);
    esp_isp_dpc_enable(isp_proc);

動的補正
~~~~~~~~~~

動的手法 1
++++++++++++

動的手法 1 は絶対しきい値を使います。ピクセルが ``max8 + high_threshold`` より大きいとき明候補、``min8 - low_threshold`` より小さいとき暗候補です。``min8`` と ``max8`` は同色 8 近傍から計算されます。

.. code-block:: c

    esp_isp_dpc_dynamic_config_t dpc_config = {
        .method = ESP_ISP_DPC_DYNAMIC_METHOD_1,
        .method_1 = {
            .high_threshold = 48,
            .low_threshold = 48,
        },
    };
    esp_isp_dpc_config_t common_dpc_config = {
        .flags.update_once_configured = true,
    };
    esp_isp_dpc_dynamic_configure(isp_proc, &dpc_config);
    esp_isp_dpc_configure(isp_proc, &common_dpc_config);
    esp_isp_dpc_enable(isp_proc);

動的手法 2
++++++++++++

動的手法 2 は 2 段階で欠陥ピクセルを検出します。

第 1 段階では同色 8 近傍の最大値 ``max8`` で中心ピクセル ``pixel_center`` をスクリーニングします。正常範囲は ``max8 * first_stage_lower_ratio < pixel_center < max8 * first_stage_upper_ratio`` です。この範囲内のピクセルは第 1 段階を通過し、境界と一致するか範囲外のピクセルは第 2 テストを受けます。第 1 段階の比率は固定小数点です: ``value = integer + decimal / ISP_DPC_RATIO_MAX``。有効範囲は 0.0〜1.0 です。小数の場合は ``integer`` を 0、``decimal`` を 0 … ``ISP_DPC_RATIO_MAX - 1`` に設定します。例: 0.5 は ``integer = 0``、``decimal = 8`` です。1.0 の場合は ``integer = 1``、``decimal = 0`` に設定します。

- ``first_stage_lower_ratio`` （範囲 ``0.0``〜``1.0``）: 第 1 段階正常範囲の下限です。上げるとより多くの暗ピクセルが第 2 段階へ送られ、下げるとより多くの暗ピクセルが第 1 段階を通過します。
- ``first_stage_upper_ratio`` （範囲 ``0.0``〜``1.0``）: 第 1 段階正常範囲の上限です。上げるとより多くの明ピクセルが第 1 段階を通過し、下げるとより多くの明ピクセルが第 2 段階へ送られます。``first_stage_lower_ratio`` より大きい必要があり、そうでないと設定関数は ``ESP_ERR_INVALID_ARG`` を返します。

第 2 段階では 8 近傍の平均 ``est``、``est`` と中心ピクセルの絶対差 ``dif = abs(est - pixel_center)``、およびそれらの平均 ``avg`` を計算します。``est >= pixel_center`` かつ ``dif > avg * dark_deviation_factor`` のとき暗ピクセル候補、``est < pixel_center`` かつ ``dif > (255 - avg) * bright_deviation_factor`` のとき明ピクセル候補を検出します。偏差係数は固定小数点です: ``value = integer + decimal / ISP_DPC_DEVIATION_FACTOR_MAX``。有効範囲は 0.0〜1.0 です。小数の場合は ``integer`` を 0、``decimal`` を 0 … ``ISP_DPC_DEVIATION_FACTOR_MAX - 1`` に設定します。例: 0.5 は ``integer = 0``、``decimal = 16`` です。1.0 の場合は ``integer = 1``、``decimal = 0`` に設定します。

- ``dark_deviation_factor`` （範囲 ``0.0``〜``1.0``）: 第 2 段階の暗ピクセル感度です。下げると必要な暗ピクセル偏差が減り補正が積極的になり、上げると保守的になります。
- ``bright_deviation_factor`` （範囲 ``0.0``〜``1.0``）: 第 2 段階の明ピクセル感度です。下げると必要な明ピクセル偏差が減り補正が積極的になり、上げると保守的になります。

.. code-block:: c

    esp_isp_dpc_dynamic_config_t dpc_config = {
        .method = ESP_ISP_DPC_DYNAMIC_METHOD_2,
        .method_2 = {
            .first_stage_lower_ratio = {
                .integer = 0,
                .decimal = 8,
            },
            .first_stage_upper_ratio = {
                .integer = 1,
                .decimal = 0,
            },
            .bright_deviation_factor = {
                .integer = 0,
                .decimal = 16,
            },
            .dark_deviation_factor = {
                .integer = 0,
                .decimal = 16,
            },
        },
    };
    esp_isp_dpc_config_t common_dpc_config = {
        .flags.update_once_configured = true,
    };
    esp_isp_dpc_dynamic_configure(isp_proc, &dpc_config);
    esp_isp_dpc_configure(isp_proc, &common_dpc_config);
    esp_isp_dpc_enable(isp_proc);

.. _isp-lsc:

ISP LSC コントローラー
~~~~~~~~~~~~~~~~~~~~~~~

レンズシェーディング補正（LSC）は、カメラレンズによる光の屈折の不均一に起因する問題を改善することを目的とします。

:cpp:func:`esp_isp_lsc_configure` を呼ぶと LSC モジュールを設定して補正できます。ハードウェアが補正関連の計算を行うには :cpp:type:`esp_isp_lsc_gain_array_t` が必要です。:cpp:func:`esp_isp_lsc_allocate_gain_array` はゲイン用メモリを適切なサイズで割り当てるヘルパーです。

.. code-block:: c

    esp_isp_lsc_gain_array_t gain_array = {};
    size_t gain_size = 0;
    ESP_ERROR_CHECK(esp_isp_lsc_allocate_gain_array(isp_proc, &gain_array, &gain_size));

    esp_isp_lsc_config_t lsc_config = {
        .gain_array = &gain_array,
    };
    isp_lsc_gain_t gain_val = {
        .decimal = 204,
        .integer = 0,
    };
    for (int i = 0; i < gain_size; i++) {
        gain_array.gain_r[i].val = gain_val.val;
        gain_array.gain_gr[i].val = gain_val.val;
        gain_array.gain_gb[i].val = gain_val.val;
        gain_array.gain_b[i].val = gain_val.val;
    }
    ESP_ERROR_CHECK(esp_isp_lsc_configure(isp_proc, &lsc_config));

:cpp:func:`esp_isp_lsc_configure` を呼んだあと、:cpp:func:`esp_isp_lsc_enable` を呼んで ISP LSC コントローラーを有効化する必要があります。:cpp:func:`esp_isp_lsc_disable` で LSC を無効にできます。LSC が無効のときも :cpp:func:`esp_isp_lsc_configure` の呼び出しは可能ですが、LSC 機能は有効化されたときのみ反映されます。


.. _isp-color:

ISP カラーコントローラー
~~~~~~~~~~~~~~~~~~~~~~~~

このパイプラインは画像のコントラスト、彩度、色相、明るさを調整するために使います。

:cpp:func:`esp_isp_color_configure` を呼ぶとカラー機能を設定できます。 you can take following code as reference.

{IDF_TARGET_SOC_ISP_COLOR_CONTRAST_MAX:default="1.0", esp32p4="1.0"}
{IDF_TARGET_SOC_ISP_COLOR_CONTRAST_DEFAULT:default="1.0", esp32p4="1.0"}

{IDF_TARGET_SOC_ISP_COLOR_SATURATION_MAX:default="1.0", esp32p4="1.0"}
{IDF_TARGET_SOC_ISP_COLOR_SATURATION_DEFAULT:default="1.0", esp32p4="1.0"}

{IDF_TARGET_SOC_ISP_COLOR_HUE_MAX:default="359", esp32p4="359"}
{IDF_TARGET_SOC_ISP_COLOR_HUE_DEFAULT:default="0", esp32p4="0"}

{IDF_TARGET_SOC_ISP_COLOR_BRIGHTNESS_MIN:default="-127", esp32p4="-127"}
{IDF_TARGET_SOC_ISP_COLOR_BRIGHTNESS_MAX:default="128", esp32p4="128"}
{IDF_TARGET_SOC_ISP_COLOR_BRIGHTNESS_DEFAULT:default="0", esp32p4="0"}

.. list::

    - コントラスト値は 0 〜 {IDF_TARGET_SOC_ISP_COLOR_CONTRAST_MAX}、デフォルトは {IDF_TARGET_SOC_ISP_COLOR_CONTRAST_DEFAULT} です
    - 彩度値は 0 〜 {IDF_TARGET_SOC_ISP_COLOR_SATURATION_MAX}、デフォルトは {IDF_TARGET_SOC_ISP_COLOR_SATURATION_DEFAULT} です
    - 色相値は 0 〜 {IDF_TARGET_SOC_ISP_COLOR_HUE_MAX}、デフォルトは {IDF_TARGET_SOC_ISP_COLOR_HUE_DEFAULT} です
    - 明るさ値は {IDF_TARGET_SOC_ISP_COLOR_BRIGHTNESS_MIN} 〜 {IDF_TARGET_SOC_ISP_COLOR_BRIGHTNESS_MAX}、デフォルトは {IDF_TARGET_SOC_ISP_COLOR_BRIGHTNESS_DEFAULT} です

.. code:: c

    esp_isp_color_config_t color_config = {
        .color_contrast = {
            .integer = 1,
            .decimal = 0,
        },
        .color_saturation = {
            .integer = 1,
            .decimal = 0,
        },
        .color_hue = 0,
        .color_brightness = 0,
    };
    ESP_ERROR_CHECK(esp_isp_color_configure(isp_proc, &color_config));
    ESP_ERROR_CHECK(esp_isp_color_enable(isp_proc));

:cpp:func:`esp_isp_color_configure` を呼んだあと、:cpp:func:`esp_isp_color_enable` を呼んで ISP カラーコントローラーを有効化する必要があります。この関数は次のことを行います。

* ドライバー状態を **init** から **enable** に切り替えます。

:cpp:func:`esp_isp_color_disable` を呼ぶと逆の操作となり、ドライバーを **init** 状態に戻します。

.. note::

    ISP DVP ペリフェラルで出力カラーフォーマットが RGB 色空間の場合、正しいデータ出力のためカメラドライバーで :ref:`isp-color` が自動的に有効になります。この場合 :cpp:func:`esp_isp_color_disable` は絶対に呼ばないでください。呼ぶとカメラデータが乱れる可能性があります。

.. _isp-ccm-config:

CCM の設定
^^^^^^^^^^^

カラー補正マトリクスは RGB888 ピクセルの色比率をスケーリングできます。アルゴリズムで画像色を調整するために使えます。例えば AWB 計算結果を入力してホワイトバランスに使ったり、フィルタアルゴリズムでフィルタとして使ったりできます。

カラー補正マトリクスを調整する式は次のとおりです。

.. code-block:: none

    [ R' ]     [ RR  RG  RB  ]   [ R ]
    [ G' ] =   [ GR  GG  GB  ] * [ G ]
    [ B' ]     [ BR  BG  BB  ]   [ B ]

次のコードも参照してください。

.. code-block:: c

    // ...
    // Configure CCM
    esp_isp_ccm_config_t ccm_cfg = {
        .matrix = {
            1.0, 0.0, 0.0,
            0.0, 1.0, 0.0,
            0.0, 0.0, 1.0
        },
        .saturation = false,
        ...
    };
    ESP_ERROR_CHECK(esp_isp_ccm_configure(isp_proc, &ccm_cfg));
    // The configured CCM will be applied to the image once the CCM module is enabled
    ESP_ERROR_CHECK(esp_isp_ccm_enable(isp_proc));
    // CCM can also be configured after it is enabled
    ccm_cfg.matrix[0][0] = 2.0;
    ESP_ERROR_CHECK(esp_isp_ccm_configure(isp_proc, &ccm_cfg));
    // Disable CCM if no longer needed
    ESP_ERROR_CHECK(esp_isp_ccm_disable(isp_proc));

.. _isp-demosaic:

ISP デモザイクコントローラー
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

このパイプラインは RAW 画像を RGB モードへ変換するデモザイクアルゴリズムに使います。

:cpp:func:`esp_isp_demosaic_configure` を呼ぶとデモザイク機能を設定できます。 you can take following code as reference.

.. code:: c

    esp_isp_demosaic_config_t demosaic_config = {
        .grad_ratio = {
            .integer = 2,
            .decimal = 5,
        },
        ...
    };

    ESP_ERROR_CHECK(esp_isp_demosaic_configure(isp_proc, &demosaic_config));
    ESP_ERROR_CHECK(esp_isp_demosaic_enable(isp_proc));

:cpp:func:`esp_isp_demosaic_configure` を呼んだあと、:cpp:func:`esp_isp_demosaic_enable` を呼んで ISP デモザイクコントローラーを有効化する必要があります。この関数は次のことを行います。

* ドライバー状態を **init** から **enable** に切り替えます。

:cpp:func:`esp_isp_demosaic_disable` を呼ぶと逆の操作となり、ドライバーを **init** 状態に戻します。

:cpp:func:`esp_isp_demosaic_configure` はドライバーが **init** 状態でも呼び出せますが、デモザイク設定が有効になるのは **enable** 状態のときのみです。

.. _isp-gamma-correction:

ガンマ補正の有効化
^^^^^^^^^^^^^^^^^^^^

人間の視覚系は物理輝度に対して非線形に敏感です。ISP パイプラインにガンマ補正を加え、RGB 座標を主観的明るさに比例する空間へ変換します。

ドライバーは :cpp:type:`isp_gamma_curve_points_t` を埋めるヘルパー API :cpp:func:`esp_isp_gamma_fill_curve_points` を提供します。これはガンマ補正曲線を記述する点群です。希望のガンマ補正曲線として点を手動宣言することもできます。R/G/B 各成分は独自のガンマ補正曲線を持て、:cpp:func:`esp_isp_gamma_configure` で設定できます。

典型的なコード例は次のとおりです。

.. code:: c

    #include <math.h>

    // Set the camera gamma to be 0.7, so the gamma correction curve is y = 256 * (x / 256) ^ 0.7
    static uint32_t s_gamma_curve(uint32_t x)
    {
        return pow((double)x / 256, 0.7) * 256;
    }

    isp_gamma_curve_points_t pts = {};
    ESP_ERROR_CHECK(esp_isp_gamma_fill_curve_points(s_gamma_curve, &pts));
    ESP_ERROR_CHECK(esp_isp_gamma_configure(isp_proc, COLOR_COMPONENT_R, &pts));
    ESP_ERROR_CHECK(esp_isp_gamma_configure(isp_proc, COLOR_COMPONENT_G, &pts));
    ESP_ERROR_CHECK(esp_isp_gamma_configure(isp_proc, COLOR_COMPONENT_B, &pts));

    // Enable gamma module after curve parameters configured
    ESP_ERROR_CHECK(esp_isp_gamma_enable(isp_proc));

    // Disable gamma if no longer needed
    ESP_ERROR_CHECK(esp_isp_gamma_disable(isp_proc));

.. _isp-sharpen:

ISP シャープンコントローラー
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

このパイプラインは YUV モードでの画像入力シャープニングに使います。

:cpp:func:`esp_isp_sharpen_configure` を呼ぶとシャープン機能を設定できます。 you can take following code as reference.

.. code:: c

    esp_isp_sharpen_config_t sharpen_config = {
        .h_thresh = 255,
        .sharpen_template = {
            {1, 2, 1},
            {2, 4, 2},
            {1, 2, 1},
        },
        ...
    };
    ESP_ERROR_CHECK(esp_isp_sharpen_configure(isp_proc, &sharpen_config));
    ESP_ERROR_CHECK(esp_isp_sharpen_enable(isp_proc));

:cpp:member:`esp_isp_sharpen_config_t::sharpen_template` はシャープニングに使います。:cpp:member:`esp_isp_sharpen_config_t::sharpen_template` にはガウシアンフィルタテンプレートまたは平均フィルタテンプレートを設定できます。

:cpp:func:`esp_isp_sharpen_configure` を呼んだあと、:cpp:func:`esp_isp_sharpen_enable` を呼んで ISP シャープンコントローラーを有効化する必要があります。この関数は次のことを行います。

* ドライバー状態を **init** から **enable** に切り替えます。

:cpp:func:`esp_isp_sharpen_disable` を呼ぶと逆の操作となり、ドライバーを **init** 状態に戻します。

:cpp:func:`esp_isp_sharpen_configure` はドライバーが **init** 状態でも呼び出せますが、シャープン設定が有効になるのは **enable** 状態のときのみです。

.. _isp-crop:

ISP 画像クロップコントローラー
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ISP 画像クロップ機能は元画像から指定領域を切り出し、後続処理のデータ量を減らして処理効率を高めます。クロップ機能は ISP パイプライン末尾で実行され、入力画像より小さい領域を出力できます。

.. note::

    ISP 画像クロップ機能は ESP32-P4 リビジョン 3.0 以降でのみ利用できます。

:cpp:func:`esp_isp_crop_configure` を呼ぶと画像クロップ機能を設定できます。 you can take the following code as reference:

.. code-block:: c

    esp_isp_crop_config_t crop_config = {
        .window = {
            .top_left = {
                .x = 100,  // Top-left X coordinate of crop region
                .y = 100,  // Top-left Y coordinate of crop region
            },
            .btm_right = {
                .x = 699,  // Bottom-right X coordinate of crop region
                .y = 499,  // Bottom-right Y coordinate of crop region
            }
        }
    };
    ESP_ERROR_CHECK(esp_isp_crop_configure(isp_proc, &crop_config));
    ESP_ERROR_CHECK(esp_isp_crop_enable(isp_proc));

:cpp:func:`esp_isp_crop_configure` を呼んだあと、:cpp:func:`esp_isp_crop_enable` を呼んで ISP 画像クロップコントローラーを有効化する必要があります。この関数は次のことを行います。

* ドライバー状態を **init** から **enable** に切り替えます。

:cpp:func:`esp_isp_crop_disable` を呼ぶと逆の操作となり、ドライバーを **init** 状態に戻します。

:cpp:func:`esp_isp_crop_configure` はドライバーが **init** 状態でも呼び出せますが、クロップ設定が有効になるのは **enable** 状態のときのみです。

.. note::

    - クロップ領域の左上座標（top_left）は右下座標（btm_right）より小さい必要があります
    - クロップ領域の左上座標（top_left）は偶数、右下座標（btm_right）は奇数である必要があります
    - クロップ領域は元画像の境界を超えられません
    - クロップ後の解像度に合わせて表示媒体（LCD など）のサイズを調整し、画面全体の表示と黒枠・伸びの回避を確保してください。


.. _isp-callback:

イベントコールバックの登録
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ISP モジュール起動後、特定のイベントを動的に生成できます。

パラメータ ``user_data`` 経由で、コールバック関数に独自のコンテキストも渡せます。ユーザーデータはコールバック関数へ直接渡されます。

.. note::

    以下のコールバック関数は ISR コンテキスト内で呼ばれます。関数がブロックしないよう保証してください（例: 関数内では ``ISR`` 接尾辞の付いた FreeRTOS API のみを呼ぶ）。

ISP プロセッサーイベントコールバックの登録
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ISP プロセッサーを有効化すると、複数 ISP サブモジュールの複数イベントを動的に生成できます。:cpp:func:`esp_isp_register_event_callbacks` を呼ぶと、関数を割り込みサービスルーチンに接続できます。サポートされるイベントコールバックは :cpp:type:`esp_isp_evt_cbs_t` に列挙されています。

- :cpp:member:`esp_isp_evt_cbs_t::on_sharpen_frame_done` はシャープンフレーム完了のコールバックを設定します。ISP シャープンサブモジュールが 1 フレームの処理を終えたあとに呼ばれます。関数プロトタイプは :cpp:type:`esp_isp_sharpen_callback_t` で宣言されています。

ISP AF 環境検出器イベントコールバックの登録
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ISP AF 環境検出器起動後、特定のイベントを動的に生成できます。イベント発生時に呼びたい関数がある場合、:cpp:func:`esp_isp_af_env_detector_register_event_callbacks` を呼んで割り込みサービスルーチンに接続してください。サポートされるイベントコールバックは :cpp:type:`esp_isp_af_env_detector_evt_cbs_t` に列挙されています。

-  :cpp:member:`esp_isp_af_env_detector_evt_cbs_t::on_env_statistics_done` は環境統計完了のコールバックを設定します。関数プロトタイプは :cpp:type:`esp_isp_ae_env_detector_callback_t` で宣言されています。
-  :cpp:member:`esp_isp_af_env_detector_evt_cbs_t::on_env_change` は環境変化のコールバックを設定します。関数プロトタイプは :cpp:type:`esp_isp_af_env_detector_callback_t` で宣言されています。

ISP AWB 統計完了イベントコールバックの登録
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ISP AWB コントローラーがホワイトパッチの統計を終えると、特定のイベントを動的に生成できます。統計完了イベントを通知されたい場合、:cpp:func:`esp_isp_awb_register_event_callbacks` を呼んで割り込みサービスルーチンに接続してください。サポートされるイベントコールバックは :cpp:type:`esp_isp_awb_cbs_t` に列挙されています。

-  :cpp:member:`esp_isp_awb_cbs_t::on_statistics_done` はホワイトパッチ統計完了時のコールバックを設定します。関数プロトタイプは :cpp:type:`esp_isp_awb_callback_t` で宣言されています。


ISP AE 環境検出器イベントコールバックの登録
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ISP AE 環境検出器起動後、特定のイベントを動的に生成できます。イベント発生時に呼びたい関数がある場合、:cpp:func:`esp_isp_ae_env_detector_register_event_callbacks` を呼んで割り込みサービスルーチンに接続してください。サポートされるイベントコールバックは :cpp:type:`esp_isp_ae_env_detector_evt_cbs_t` に列挙されています。

- :cpp:member:`esp_isp_ae_env_detector_evt_cbs_t::on_env_statistics_done` は環境統計完了のコールバックを設定します。関数プロトタイプは :cpp:type:`esp_isp_ae_env_detector_callback_t` で宣言されています。
- :cpp:member:`esp_isp_ae_env_detector_evt_cbs_t::on_env_change` sets a callback function for environment change. The function prototype is declared in :cpp:type:`esp_isp_ae_env_detector_callback_t`.


ISP HIST 統計完了イベントコールバックの登録
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ISP HIST コントローラーが輝度統計を終えると、特定のイベントを動的に生成できます。統計完了イベントを通知されたい場合、:cpp:func:`esp_isp_hist_register_event_callbacks` を呼んで割り込みサービスルーチンに接続してください。サポートされるイベントコールバックは :cpp:type:`esp_isp_hist_cbs_t` に列挙されています。

- :cpp:member:`esp_isp_hist_cbs_t::on_statistics_done` は輝度統計完了時のコールバックを設定します。関数プロトタイプは :cpp:type:`esp_isp_hist_callback_t` で宣言されています。

.. _isp-thread-safety:

スレッドセーフ
^^^^^^^^^^^^^^

次のファクトリ関数はドライバーによりスレッドセーフが保証されます。

.. list::

    - :cpp:func:`esp_isp_new_processor`
    - :cpp:func:`esp_isp_del_processor`
    - :cpp:func:`esp_isp_new_af_controller`
    - :cpp:func:`esp_isp_del_af_controller`
    - :cpp:func:`esp_isp_new_awb_controller`
    - :cpp:func:`esp_isp_del_awb_controller`
    - :cpp:func:`esp_isp_new_ae_controller`
    - :cpp:func:`esp_isp_del_ae_controller`
    - :cpp:func:`esp_isp_new_hist_controller`
    - :cpp:func:`esp_isp_del_hist_controller`

これらの関数は追加ロックなしで異なる RTOS タスクから呼び出せます。その他の API はスレッドセーフが保証されません。

.. _isp-kconfig-options:

Kconfig オプション
^^^^^^^^^^^^^^^^^^^

- ``CONFIG_ISP_ISR_IRAM_SAFE`` は、キャッシュ無効時にデフォルト ISR ハンドラをマスクするかどうかを制御します。

.. _isp-iram-safe:

IRAM セーフ
^^^^^^^^^^^

デフォルトでは、Flash の書き込みや消去によりキャッシュが無効になると、ISP 割り込みは延期されます。

Kconfig オプション ``CONFIG_ISP_ISR_IRAM_SAFE`` は次を行います。

-  キャッシュ無効時も割り込みをサービスできるようにします
-  ISR が使うすべての関数を IRAM に配置します
-  ドライバーオブジェクトを DRAM に配置します（誤って PSRAM にマップされないようにするため）

キャッシュ無効時も割り込みを実行できますが、IRAM 消費は増えます。このオプション有効時はキャッシュ無効中も ISR コールバックが動作します。そのためコールバックと関連コンテキストも IRAM セーフであることを確認してください。

Kconfig オプション ``CONFIG_ISP_CTRL_FUNC_IN_IRAM`` は次を行います。

- 一部の ISP 制御関数を IRAM に配置します。対象は次のとおりです。

    .. list::

        - :cpp:func:`esp_isp_sharpen_configure`
        - :cpp:func:`esp_isp_demosaic_configure`

アプリケーション例
------------------

* :example:`peripherals/isp/multi_pipelines` は、ISP パイプラインでカメラセンサーの画像信号を処理し、DSI 周辺機能経由で LCD に映像を表示する方法を示します。
* :example:`peripherals/isp/dma_input` は、メモリ上の RAW8 BGGR 画像を DW-GDMA 経由で ISP に投入する方法を示します。``pytest_isp_dma_input.py`` は処理後の RGB888 フレームを PPM 画像として保存し、チェックイン済みゴールデン画像とピクセル単位で比較します。
* `esp_video/examples <https://github.com/espressif/esp-video-components/tree/master/esp_video/examples>`_ には ISP 制御アルゴリズムを有効にする例があります。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/isp.html>`_
