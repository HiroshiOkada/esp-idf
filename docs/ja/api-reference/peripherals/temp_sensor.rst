温度センサー
============

:link_to_translation:`en:[English]`

はじめに
--------

{IDF_TARGET_NAME} には、チップ内部温度を測定する内蔵センサーがあります。温度センサーモジュールには、8 ビットのシグマデルタ型アナログ・デジタル変換器（ADC）と、温度測定を補正するデジタル・アナログ変換器（DAC）が含まれます。

.. note::

    温度センサーは主に **シリコン内部** の温度を測るために設計されています。温度変化の推移はよく反映できますが、精密な測定値は得られません。そのため、周囲温度の測定用途には推奨しません。

機能の概要
----------

温度センサーの機能は、次の節に分けて説明します。

.. list::

    - :ref:`temp-resource-allocation` - 温度センサーハンドルを得るために設定すべきパラメータと、作業完了後のリソース解放方法を説明します。
    - :ref:`temp-enable-and-disable-temperature-sensor` - 温度センサーの有効化と無効化の方法を説明します。
    - :ref:`temp-get-temperature-value` - リアルタイムの温度値の取得方法を説明します。
    :SOC_TEMPERATURE_SENSOR_INTR_SUPPORT: - :ref:`temp-install-temperature-threshold-callback` - 温度しきい値コールバックの登録方法を説明します。
    - :ref:`temp-power-management` - 消費電力モード変更（ライトスリープモードなど）が温度センサーに与える影響を説明します。
    :SOC_TEMPERATURE_SENSOR_INTR_SUPPORT: - :ref:`temp-iram-safe` - キャッシュ無効時に温度センサー割り込みをよりよく動かすためのヒントを説明します。
    - :ref:`temp-thread-safety` - ドライバーをスレッドセーフにする方法を説明します。
    :SOC_TEMPERATURE_SENSOR_SUPPORT_ETM: - :ref:`temperature-sensor-etm-event-and-task` - ETM チャネルに接続できるイベントとタスクを説明します。

.. _temp-resource-allocation:

リソースの割り当て
^^^^^^^^^^^^^^^^^^

{IDF_TARGET_NAME} の内蔵温度センサーハードウェアは 1 つだけです。温度センサーインスタンスは :cpp:type:`temperature_sensor_handle_t` で表され、これがコンテキストの起点でもあります。同じ :cpp:type:`temperature_sensor_handle_t` を使うことで、さまざまな関数呼び出しから温度センサーのプロパティにアクセスし変更でき、制御と管理ができます。この変数はハードウェアと設定の情報を伴い、温度 API の引数として常に渡されます。必要に応じて :cpp:type:`temperature_sensor_handle_t` 型のポインタを作成し、API に渡せば十分です。

内蔵温度センサーをインストールするには、まず検出環境の温度範囲を見積もります。たとえば室内であれば 10 °C ～ 30 °C 程度、電球内であれば 60 °C ～ 110 °C 程度になることがあります。これに基づき、あらかじめ設定構造体 :cpp:type:`temperature_sensor_config_t` を定義します。

- :cpp:member:`range_min`：見積もった測定範囲の最小値です。
- :cpp:member:`range_max`：見積もった測定範囲の最大値です。
- :cpp:member:`temperature_sensor_config_t::intr_priority` は割り込み優先度を設定します。``0`` にすると、ドライバーは優先度が低または中の割り込み（1、2、3 のいずれか）を割り当てます。それ以外の場合は、ビットマスクではなく 1、2、3 の優先度番号を使います。
- :cpp:member:`allow_pd` は、ライトスリープモードでドライバーがシステムによるペリフェラルの電源断を許すかどうかを設定します。スリープに入る前に、システムは温度センサーのレジスタコンテキストをバックアップし、スリープを抜けるときに復元します。ペリフェラルの電源を切るとより多くの電力を節約できますが、レジスタコンテキスト保存用のメモリ消費は増えます。消費電力とメモリ消費のトレードオフです。この設定は特定のハードウェア機能に依存します。非対応チップで有効にすると、``not able to power down in light sleep`` のようなエラーメッセージが表示されます。

範囲を設定したら、構造体を :cpp:func:`temperature_sensor_install` に渡すと、温度センサーインスタンスが生成され、ハンドルが返されます。

前述のとおり、測定範囲によって測定誤差は異なります。与えられた範囲に応じて最小誤差を選ぶ内部機構があるため、測定誤差を気にする必要はありません。

温度センサーが不要になったら、:cpp:func:`temperature_sensor_uninstall` を呼んでリソースを解放してください。

温度センサーハンドルを作成する
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

* ステップ 1：測定範囲を見積もります。本例では 20 °C ～ 50 °C です。
* ステップ 2：範囲を設定し、ハンドルを取得します。

.. code:: c

    temperature_sensor_handle_t temp_handle = NULL;
    temperature_sensor_config_t temp_sensor_config = TEMPERATURE_SENSOR_CONFIG_DEFAULT(20, 50);
    ESP_ERROR_CHECK(temperature_sensor_install(&temp_sensor_config, &temp_handle));

.. _temp-enable-and-disable-temperature-sensor:

温度センサーの有効化と無効化
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

1. :cpp:func:`temperature_sensor_enable` を呼んで温度センサーを有効化します。内部の温度センサー回路が動作を開始し、ドライバーの状態は init から enable に遷移します。
2. 温度センサーを無効化するには、:cpp:func:`temperature_sensor_disable` を呼び出してください。

.. _temp-get-temperature-value:

温度値の取得
^^^^^^^^^^^^

:cpp:func:`temperature_sensor_enable` で温度センサーを有効化したあと、:cpp:func:`temperature_sensor_get_celsius` を呼べば現在の温度を取得できます。

.. code:: c

    // Enable temperature sensor
    ESP_ERROR_CHECK(temperature_sensor_enable(temp_handle));
    // Get converted sensor data
    float tsens_out;
    ESP_ERROR_CHECK(temperature_sensor_get_celsius(temp_handle, &tsens_out));
    printf("Temperature in %f °C\n", tsens_out);
    // Disable the temperature sensor if it is not needed and save the power
    ESP_ERROR_CHECK(temperature_sensor_disable(temp_handle));


.. only:: SOC_TEMPERATURE_SENSOR_INTR_SUPPORT

    .. _temp-install-temperature-threshold-callback:

    温度しきい値コールバックのインストール
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} は、温度値を継続的に監視して自動的にトリガーすることをサポートしています。温度が所定のしきい値に達すると割り込みが発生します。アラームや再起動など、独自の割り込みコールバックを登録できます。しきい値コールバックの準備方法は次のとおりです。

    - :cpp:member:`temperature_sensor_event_callbacks_t::on_threshold`：この関数は ISR コンテキスト内で呼ばれるため、ブロックしないようにしてください（関数内では ``ISR`` サフィックスの付いた FreeRTOS API だけを呼ぶなど）。関数プロトタイプは :cpp:type:`temperature_thres_cb_t` で宣言されています。

    パラメータ ``user_arg`` 経由で、独自のコンテキストを :cpp:func:`temperature_sensor_register_callbacks` に渡すこともできます。ユーザーデータはコールバック関数へ直接渡されます。

    .. code:: c

        IRAM_ATTR static bool temp_sensor_monitor_cbs(temperature_sensor_handle_t tsens, const temperature_sensor_threshold_event_data_t *edata, void *user_data)
        {
            ESP_DRAM_LOGI("tsens", "Temperature value is higher or lower than threshold, value is %d\n...\n\n", edata->celsius_value);
            return false;
        }

        // Callback configurations
        temperature_sensor_abs_threshold_config_t threshold_cfg = {
            .high_threshold = 50,
            .low_threshold = -10,
        };
        // Set absolute value monitor threshold.
        temperature_sensor_set_absolute_threshold(temp_sensor, &threshold_cfg);
        // Register interrupt callback
        temperature_sensor_event_callbacks_t cbs = {
            .on_threshold = temp_sensor_monitor_cbs,
        };
        // Install temperature callback.
        temperature_sensor_register_callbacks(temp_sensor, &cbs, NULL);

    .. _temp-power-management:

.. only:: not SOC_TEMPERATURE_SENSOR_INTR_SUPPORT

    .. _temp-power-management:

電源管理
^^^^^^^^

温度センサーは APB クロックを使わないため、``CONFIG_PM_ENABLE`` で電源管理が有効でも動作し続けます。

.. only:: SOC_TEMPERATURE_SENSOR_INTR_SUPPORT

    .. _temp-iram-safe:

    IRAM セーフ
    ^^^^^^^^^^^

    既定では、Flash の書き込み／消去などでキャッシュが無効になると、温度センサー割り込みは遅延されます。そのためイベントコールバックが間に合わず、リアルタイム用途では望ましくありません。

    次の効果がある Kconfig オプション、温度センサー ISR の IRAM セーフ （``CONFIG_TEMP_SENSOR_ISR_IRAM_SAFE``） があります。

    1. キャッシュが無効でも処理される割り込みを有効にします。
    2. ISR が使うすべての関数を IRAM に配置します。

    キャッシュ無効時にも割り込みを実行できますが、IRAM 消費が増える代償があります。

    .. _temp-thread-safety:

.. only:: not SOC_TEMPERATURE_SENSOR_INTR_SUPPORT

    .. _temp-thread-safety:

スレッドセーフ
^^^^^^^^^^^^^^

温度センサードライバーでは、通常このドライバーは 1 つのタスクでのみ使う想定のため、スレッドセーフを保証する保護は追加していません。複数のタスクから使う場合は、追加のロックで保護してください。

.. only:: SOC_TEMPERATURE_SENSOR_SUPPORT_ETM

    .. _temperature-sensor-etm-event-and-task:

    ETM イベントおよびタスク
    ^^^^^^^^^^^^^^^^^^^^^^^^

    温度センサーは、:doc:`ETM </api-reference/peripherals/etm>` モジュールと連携するイベントを生成できます。サポートされるイベントは :cpp:type:`temperature_sensor_etm_event_type_t` に列挙されています。:cpp:func:`temperature_sensor_new_etm_event` を呼べば、対応する ETM イベントハンドルを得られます。サポートされるタスクは :cpp:type:`temperature_sensor_etm_task_type_t` に列挙されています。:cpp:func:`temperature_sensor_new_etm_task` を呼べば、対応する ETM タスクハンドルを得られます。

    .. note::

        - :cpp:member:`temperature_sensor_etm_event_type_t::event_type` の :cpp:enumerator:`TEMPERATURE_SENSOR_EVENT_OVER_LIMIT` は、最初に設定したしきい値の種類に依存します。:cpp:func:`temperature_sensor_set_absolute_threshold` で絶対しきい値を設定した場合、:cpp:enumerator:`TEMPERATURE_SENSOR_EVENT_OVER_LIMIT` は絶対しきい値を指します。同様に、:cpp:func:`temperature_sensor_set_delta_threshold` でデルタしきい値を設定した場合、:cpp:enumerator:`TEMPERATURE_SENSOR_EVENT_OVER_LIMIT` はデルタしきい値を指します。

    イベントとタスクを ETM チャネルに接続する方法は、:doc:`ETM </api-reference/peripherals/etm>` のドキュメントを参照してください。

予期しない動作
--------------

1. チップから得られる値は、通常、周囲温度と異なります。温度センサーはチップ内に内蔵されているため、ある程度チップの温度を測っているからです。

2. 温度センサーをインストールするとき、ドライバーが ``the boundary you gave cannot meet the range of internal temperature sensor`` と表示することがあります。内蔵温度センサーには測定限界があるためで、:cpp:type:`temperature_sensor_config_t` の誤った設定によるものです。例は次のとおりです。

    (1) 完全に範囲外、例：200 °C ～ 300 °C。
    (2) あらかじめ定義された各測定範囲の境界をまたぐ、例：40 °C ～ 110 °C。

アプリケーション例
------------------

* :example:`peripherals/temperature_sensor/temp_sensor` は、内蔵温度センサーの使い方を示し、異なる DAC レベルとオフセットに基づく測定範囲と誤差を紹介します。

.. only:: SOC_TEMPERATURE_SENSOR_INTR_SUPPORT

  * :example:`peripherals/temperature_sensor/temp_sensor_monitor` は、温度センサーで温度値を継続的に自動監視し、特定の値に達したとき、または連続 2 回のサンプル間の変化が設定より大きい／小さいときに割り込みを発生させる方法を示します。


API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/temp_sensor.html>`_

.. only:: SOC_TEMPERATURE_SENSOR_SUPPORT_ETM

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/temp_sensor.html>`_
