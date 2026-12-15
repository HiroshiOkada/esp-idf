低消費電力 Inter-IC Sound（LP I2S）
====================================

:link_to_translation:`en:[English]`

はじめに
--------

LP I2S（Low Power Inter-IC Sound）は音声データ送信用の同期プロトコルです。低消費電力モードでの Voice Activity Detection（VAD）や一部のデジタル音声アプリケーション向けにデータ受信インターフェースも提供します。VAD の詳細は :doc:`Voice Activity Detection <./vad>` を参照してください。

.. only:: SOC_I2S_SUPPORTED

    .. note::

        I2S のドキュメントは :doc:`Inter-IC Sound <./i2s>` を参照してください。

I2S 標準バスは次の 3 信号を定義します。
- BCK: ビットクロック
- WS: ワードセレクト
- SD: シリアルデータ

基本的な I2S データバスにはマスター 1 つとスレーブ 1 つがあり、通信中ロールは変わりません。

.. only:: esp32p4

    {IDF_TARGET_NAME} の LP I2S は I2S スレーブとしてのみ動作をサポートします。

{IDF_TARGET_NAME} の LP I2S モジュールは独立した RX ユニットを提供し、チップがスリープモードで動作中でもデータを受信できます。HP I2S と比べ、LP I2S は DMA アクセスをサポートしません。代わりに別の内部メモリにデータを格納します。

I2S 通信モード
--------------

標準モード
^^^^^^^^^^

標準モードでは常に左右 2 つの音声チャネル（「スロット」）があります。スロットは 16 ビット幅のサンプルデータをサポートします。スロットの通信フォーマットは :ref:`i2s-communication-mode` を参照してください。

PDM モード（RX）
^^^^^^^^^^^^^^^^

RX チャネルの PDM（Pulse-density Modulation）モードは PDM フォーマットのデータを受信できます。16 ビット幅のサンプルデータのみサポートします。スロットの通信フォーマットは :ref:`i2s-communication-mode` を参照してください。

機能概要
--------

リソースの割り当て
^^^^^^^^^^^^^^^^^^

LP I2S チャネルハンドルを作成するには、LP I2S チャネル設定構造体 :cpp:type:`lp_i2s_chan_config_t` を用意し、:cpp:func:`lp_i2s_new_channel` を呼び出します。

LP I2S チャネルを使わなくなったら、:cpp:func:`lp_i2s_del_channel` で割り当てリソースを解放してください。

.. code:: c

    //initialization
    lp_i2s_chan_handle_t rx_handle = NULL;
    lp_i2s_chan_config_t config = {
        .id = 0,
        .role = I2S_ROLE_SLAVE,
        .threshold = 512,
    };
    ESP_ERROR_CHECK(lp_i2s_new_channel(&config, NULL, &rx_handle));

    //deinitialization
    ESP_ERROR_CHECK(lp_i2s_del_channel(rx_chan));


イベントコールバックの登録
^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`lp_i2s_register_event_callbacks` で独自の関数をドライバー ISR にフックできます。サポートするイベントコールバックは :cpp:type:`lp_i2s_evt_cbs_t` に一覧があります。

これらのコールバックは ISR コンテキストで呼ばれるため、ISR に適した実装にしてください。ブロックする処理を書かないでください。コールバックのプロトタイプは :cpp:type:`lp_i2s_callback_t` で宣言されています。

:cpp:func:`lp_i2s_register_event_callbacks` の ``user_data`` パラメータで独自のコンテキストも登録でき、コールバックに直接渡されます。

コールバックが内部 RAM にないと :c:macro:`ESP_ERR_INVALID_ARG` などで失敗することがあります。既定の ISR ハンドラーは `ESP_INTR_FLAG_IRAM` フラグで割り当てられるため、コールバックは IRAM に置いてください。詳細はエラーログを確認してください。:c:macro:`ESP_ERR_INVALID_STATE` の場合は LP I2S チャネルが有効で、この時点ではコールバックを追加できません。

.. code:: c

    lp_i2s_evt_cbs_t cbs = {
            .on_thresh_met = s_lp_i2s_on_thresh_met,
            .on_request_new_trans = s_lp_i2s_on_request_new_trans,
    };
    ESP_ERROR_CHECK(lp_i2s_register_event_callbacks(rx_chan, &cbs, &trans));

LP I2S の有効化と無効化
^^^^^^^^^^^^^^^^^^^^^^^

LP I2S でデータを受信する前に、:cpp:func:`lp_i2s_channel_enable` で LP I2S チャネルを有効にしてください。この関数はドライバー状態を **init** から **enable** に切り替えます。:cpp:func:`lp_i2s_channel_disable` は逆の操作で、**init** に戻します。

通信モード
^^^^^^^^^^

.. list::

    - :cpp:func:`lp_i2s_channel_init_std_mode` で LP I2S チャネルを STD モードに初期化できます。初期化ヘルパーの例は次のとおりです。
      - :c:macro:`LP_I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG`
      - :c:macro:`LP_I2S_STD_MSB_SLOT_DEFAULT_CONFIG`
      - :c:macro:`LP_I2S_STD_PCM_SHORT_SLOT_DEFAULT_CONFIG`

    - :cpp:func:`lp_i2s_channel_init_pdm_rx_mode` で LP I2S チャネルを PDM モードに初期化できます。:c:macro:`LP_I2S_PDM_RX_SLOT_DEFAULT_CONFIG` が初期化ヘルパーです。

LP I2S によるデータ読み取り
^^^^^^^^^^^^^^^^^^^^^^^^^^^

LP I2S チャネルを有効にすると、:cpp:func:`lp_i2s_channel_read` と :cpp:func:`lp_i2s_channel_read_until_bytes` が使えます。

.. list::

    - :cpp:func:`lp_i2s_channel_read` では、LP I2S チャネルが新しいデータを受信していれば、:cpp:type:`lp_i2s_trans_t` で指定した ``buffer`` にデータを移します。指定した ``buflen`` 分の受信を試みます。受信データが足りない場合は ``received_size`` で実際のバイト数を確認してください。新しい受信データがなければ ``timeout_ms`` までブロックします。

    - :cpp:func:`lp_i2s_channel_read_until_bytes` は :cpp:func:`lp_i2s_channel_read` のラッパーで、``buflen`` バイト受信するまでブロックします。

    - どちらの API でも :cpp:member:`lp_i2s_evt_cbs_t::on_request_new_trans` を設定している場合、ドライバーはコールバックのたびに新しい LP I2S トランザクション記述子（:cpp:type:`lp_i2s_trans_t`）をイベントデータ構造体（:cpp:type:`lp_i2s_evt_data_t`）から要求します。つまり（:cpp:type:`lp_i2s_trans_t`）の ``buffer`` は受信の準備ができている必要があります。


スレッドセーフ
^^^^^^^^^^^^^^

すべての API はドライバーによりスレッドセーフが保証され、追加のロックなしで異なる RTOS タスクから呼び出せます。

すべての API は ISR コンテキストでは使用できません。


API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/lp_i2s.html>`_
