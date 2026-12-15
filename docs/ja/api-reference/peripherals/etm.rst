イベントタスクマトリクス（ETM）
===============================

:link_to_translation:`en:[English]`

導入
----

通常、ペリフェラル X が特定のイベントをペリフェラル Y に知らせるには、ペリフェラル X からの CPU 割り込みを経由し、CPU が X に代わって Y に通知するしかありません。ただし時間の厳しいアプリケーションでは、CPU 割り込みが入れる遅延は無視できません。

イベントタスクマトリクス（ETM）モジュールを使うと、一部のペリフェラルは、あらかじめ設定した接続を通じて、CPU 割り込みを介さずにほかのペリフェラルへイベントを直接通知できます。ペリフェラル間を正確かつ低遅延で同期でき、CPU がこれらのイベントを処理しなくてよいため CPU の負荷も減ります。

.. blockdiag:: /../_static/diagrams/etm/etm_channel.diag
    :caption: ETM チャネルの概要
    :align: center

ETM モジュールには複数のプログラム可能なチャネルがあり、特定の **イベント** を特定の ** タスク** へ接続します。イベントが活性化すると、ETM チャネルは対応するタスクを自動的に起動します。

ETM に対応するペリフェラルは、ETM で接続できる独自のイベントとタスクの組を提供します。ETM チャネルは任意のイベントを任意のタスクへ接続でき、同じペリフェラル上のイベントをタスクへ戻すこともできます。ただし 1 つの ETM チャネルが同時に接続できるのは、1 つのイベントと 1 つのタスクだけです（1 対 1）。異なるイベントで同じタスクを起動したいときは、ETM チャネルを増やします。

ETM モジュールを使うと、典型的には次のような機能を実装できます。

- タイマのアラームイベントが起きたときに GPIO をトグルする
- GPIO でパルスのエッジを検出したときに ADC 変換を開始する

機能の概要
----------

このドキュメントの次の節では、ETM モジュールを構成して使う典型的な手順を扱います。

- :ref:`etm-channel-allocation` は、ETM チャネルのインストールとアンインストールを説明します。
- :ref:`etm-event` は、新しい ETM イベントハンドルの割り当て、または各種ペリフェラルから既存ハンドルを取得する方法を説明します。
- :ref:`etm-task` は、新しい ETM タスクハンドルの割り当て、または各種ペリフェラルから既存ハンドルを取得する方法を説明します。
- :ref:`etm-channel-control` は、共通の ETM チャネル制御関数を説明します。
- :ref:`etm-power-management` は、電力を節約するためにドライバーが提供する選択肢と戦略を説明します。
- :ref:`etm-thread-safety` は、ドライバーがスレッドセーフであることを保証する API を列挙します。
- :ref:`etm-kconfig-options` は、ドライバーの振る舞いに別の効果を与えるために使える Kconfig オプションを列挙します。

.. _etm-channel-allocation:

ETM チャネルの割り当て
^^^^^^^^^^^^^^^^^^^^^^

{IDF_TARGET_NAME} には同一の ETM チャネルが多数あります [1]_。ソフトウェアでは各チャネルを :cpp:type:`esp_etm_channel_handle_t` で表します。ETM コアドライバーは利用可能なハードウェアリソースをプールで管理するため、どのチャネルが使用中かを気にする必要はありません。:cpp:func:`esp_etm_new_channel` を呼ぶとドライバーがチャネルを割り当て、:cpp:func:`esp_etm_del_channel` を呼ぶと削除します。チャネル割り当てに必要な条件は :cpp:type:`esp_etm_channel_config_t` で渡します。

ETM チャネルを削除する前に、:cpp:func:`esp_etm_channel_disable` で無効にするか、:cpp:func:`esp_etm_channel_enable` でまだ有効にしていないことを確認してください。

.. _etm-event:

ETM イベント
^^^^^^^^^^^^

ETM イベントはイベント源を抽象化し、個々のイベント源の詳細を隠します。ソフトウェアでは :cpp:type:`esp_etm_event_handle_t` で表し、アプリケーションが異なる種類のイベントをより扱いやすくします。ETM イベントはさまざまなペリフェラルから生成できるため、イベントハンドルの取得方法はペリフェラルごとに違います。ETM イベントを使わなくなったら、``NULL`` のイベントハンドルで :cpp:func:`esp_etm_channel_connect` を呼んで切断し、それから :cpp:func:`esp_etm_del_event` を呼んでイベント資源を解放します。

GPIO イベント
~~~~~~~~~~~~~

GPIO の ** エッジ** イベントは最も一般的なイベント種別で、任意の GPIO ピンから生成できます。:cpp:type:`gpio_etm_event_config_t` の設定を渡して :cpp:func:`gpio_new_etm_event` を呼ぶと、GPIO イベントハンドルを作れます。

- :cpp:member:`gpio_etm_event_config_t::edge` または :cpp:member:`gpio_etm_event_config_t::edges` は、どのエッジでイベントを起動するかを決めます。対応するエッジ種別は :cpp:type:`gpio_etm_event_edge_t` に列挙されています。

GPIO の ETM イベントハンドルと GPIO 番号の接続を作る必要があります。そのために、あとから :cpp:func:`gpio_etm_event_bind_gpio` を呼んでください。GPIO 番号を設定できるのは、:cpp:func:`gpio_new_etm_event` で作った ETM イベントハンドルだけです。ほかの種類の ETM イベントでこの関数を呼ぶと :c:macro:`ESP_ERR_INVALID_ARG` を返します。この関数は GPIO の初期化を行わないため、方向やプルアップ／プルダウンは別に :cpp:func:`gpio_config` で設定します。

ほかのペリフェラルのイベント
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list::

    :SOC_SYSTIMER_SUPPORT_ETM: - :cpp:func:`esp_systick_new_etm_alarm_event` を呼ぶと、RTOS Systick から ETM イベントを取得できます。CPU コアごとに 1 つです。
    :SOC_SYSTIMER_SUPPORT_ETM: - esp_timer から ETM イベントハンドルを取得する方法は :doc:`/api-reference/system/esp_timer` を参照してください。
    :SOC_TIMER_SUPPORT_ETM: - GPTimer から ETM イベントハンドルを取得する方法は :ref:`gptimer-etm-event-and-task` を参照してください。
    :SOC_GDMA_SUPPORT_ETM: - 非同期メモリコピーから ETM イベントハンドルを取得する方法は :doc:`/api-reference/peripherals/async_memcpy` を参照してください。
    :SOC_MCPWM_SUPPORT_ETM: - MCPWM から ETM イベントハンドルを取得する方法は :doc:`/api-reference/peripherals/mcpwm/mcpwm_etm` を参照してください。
    :SOC_ANA_CMPR_SUPPORT_ETM: - アナログコンパレータから ETM イベントハンドルを取得する方法は :doc:`/api-reference/peripherals/ana_cmpr` を参照してください。
    :SOC_TEMPERATURE_SENSOR_SUPPORT_ETM: - 温度センサーから ETM イベントハンドルを取得する方法は :doc:`/api-reference/peripherals/temp_sensor` を参照してください。
    :SOC_I2S_SUPPORTS_ETM:  - I2S から ETM イベントハンドルを取得する方法は :doc:`/api-reference/peripherals/i2s` を参照してください。
    :SOC_LEDC_SUPPORT_ETM:  - LEDC から ETM イベントハンドルを取得する方法は :doc:`/api-reference/peripherals/ledc` を参照してください。

.. _etm-task:

ETM タスク
^^^^^^^^^^

ETM タスクはタスクの動作を抽象化し、ソフトウェアでは :cpp:type:`esp_etm_task_handle_t` で表します。タスクを同じ方法で管理し表現できます。ETM タスクはさまざまなペリフェラルに割り当てられるため、タスクハンドルの取得方法はペリフェラルごとに違います。ETM タスクを使わなくなったら、``NULL`` のタスクハンドルで :cpp:func:`esp_etm_channel_connect` を呼んで切断し、それから :cpp:func:`esp_etm_del_task` を呼んでタスク資源を解放します。

GPIO タスク
~~~~~~~~~~~

GPIO タスクは最も一般的なタスク種別です。1 つの GPIO は 1 つ以上の GPIO ETM タスク動作を取れ、1 つの GPIO ETM タスク動作は複数の GPIO を管理することさえできます。ETM チャネルがタスクを活性化すると、管理されているすべての GPIO が同時にセット、クリア、またはトグルできます。:cpp:type:`gpio_etm_task_config_t` の設定を渡して :cpp:func:`gpio_new_etm_task` を呼ぶと、GPIO タスクハンドルを作れます。

- :cpp:member:`gpio_etm_task_config_t::action` または :cpp:member:`gpio_etm_task_config_t::actions` は、ETM タスクがどの GPIO 動作を取るかを決めます。対応する動作は :cpp:type:`gpio_etm_task_action_t` に列挙されています。1 つの GPIO が複数の動作を取る必要があるときは、:cpp:member:`gpio_etm_task_config_t::actions` の配列へ動作を入れ、1 回の :cpp:func:`gpio_new_etm_task` 呼び出しでアクションタスクを作らなければなりません。

GPIO の ETM タスクと GPIO 番号の接続を作るには、:cpp:func:`gpio_etm_task_add_gpio` を呼びます。タスクハンドルにさらに GPIO を管理させたいときは、この関数を複数回呼べます。GPIO を管理できるのは、:cpp:func:`gpio_new_etm_task` で作った ETM タスクハンドルだけです。ほかの種類の ETM タスクでこの関数を呼ぶと :c:macro:`ESP_ERR_INVALID_ARG` を返します。この関数は GPIO の初期化を行わないため、方向やプルアップ／プルダウンは別に :cpp:func:`gpio_config` で設定します。

:cpp:func:`esp_etm_del_task` で GPIO の ETM タスクを削除する前に、以前追加した GPIO をすべて :cpp:func:`gpio_etm_task_rm_gpio` で外してください。

ほかのペリフェラルのタスク
~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list::

    :SOC_TIMER_SUPPORT_ETM: - GPTimer から ETM タスクハンドルを取得する方法は :ref:`gptimer-etm-event-and-task` を参照してください。
    :SOC_TEMPERATURE_SENSOR_SUPPORT_ETM: - 温度センサーから ETM タスクハンドルを取得する方法は :doc:`/api-reference/peripherals/temp_sensor` を参照してください。
    :SOC_I2S_SUPPORTS_ETM:  - I2S から ETM タスクハンドルを取得する方法は :doc:`/api-reference/peripherals/i2s` を参照してください。
    :SOC_LEDC_SUPPORT_ETM:  - LEDC から ETM タスクハンドルを取得する方法は :doc:`/api-reference/peripherals/ledc` を参照してください。

.. _etm-channel-control:

ETM チャネルの制御
^^^^^^^^^^^^^^^^^^

イベントとタスクを接続する
~~~~~~~~~~~~~~~~~~~~~~~~~~

ETM イベントは、:cpp:func:`esp_etm_channel_connect` で同じ ETM チャネルへ接続されるまで、ETM タスクと結び付きません。特に、``NULL`` のタスクまたはイベントハンドルでこの関数を呼ぶと、チャネルをタスクやイベントから切断します。この関数は、チャネルを有効にする前でもあとでも呼べます。ただし実行中に接続を変えるのは危険です。チャネルが周期の途中にあり、新しい接続がすぐには効かないことがあるためです。

チャネルを有効または無効にする
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

:cpp:func:`esp_etm_channel_enable` と :cpp:func:`esp_etm_channel_disable` で、ETM チャネルの動作を有効または無効にできます。

ETM チャネルのプロファイリング
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ETM チャネルに適切なイベントとタスクが設定されているかを確認するには、:cpp:func:`esp_etm_dump` を呼んで、動作中のすべての ETM チャネルと、それに結び付いたイベントとタスクをダンプします。ダンプの形式は次のとおりです。

::

    ===========ETM Dump Start==========
    channel 0: event 48 ==> task 17
    channel 1: event 48 ==> task 90
    channel 2: event 48 ==> task 94
    ===========ETM Dump End============

ダンプ情報に印刷されるデジタル ID は、``soc/soc_etm_source.h`` で定義されています。

.. _etm-power-management:

電力管理
^^^^^^^^

電力管理が有効なとき、つまり ``CONFIG_PM_ENABLE`` がオンのとき、システムはスリープに入る前にクロック源を調整または無効にし、ETM ペリフェラルの電源を切ることがあります。その結果、イベントとタスクの既存の接続は失われ、起床後に ETM チャネルは正しく動作できません。そのため既定では、ドライバーは内部で電力管理ロックを取得し、システムが ETM ペリフェラルの電源を切ることを禁じます。

.. only:: SOC_ETM_SUPPORT_SLEEP_RETENTION

    さらに電力を節約したいときは、:cpp:member:`esp_etm_channel_config_t::etm_chan_flags::allow_pd` を ``true`` に設定できます。すると ETM レジスタはスリープ前に退避され、起床後に復元されます。このオプションを有効にすると、レジスタコンテキストを保存するためのメモリ消費が増えます。

.. _etm-thread-safety:

スレッド安全性
^^^^^^^^^^^^^^

ETM コアドライバーはスレッドセーフです。

- ファクトリ関数（たとえば :cpp:func:`esp_etm_new_channel`、:cpp:func:`gpio_new_etm_task`、およびほかの ``*_new_etm_*`` 作成関数）はスレッドセーフで、異なる RTOS タスクから同時に呼べます。
- チャネル制御 API（たとえば :cpp:func:`esp_etm_channel_connect`、:cpp:func:`esp_etm_channel_enable`、:cpp:func:`esp_etm_channel_disable`、:cpp:func:`esp_etm_del_channel`）もスレッドセーフです。異なるチャネルへの同時操作は安全です。同じチャネルへの同時操作は内部で直列化されます。操作が現在のチャネル状態と両立しないときは :c:macro:`ESP_ERR_INVALID_STATE` を返します。
- ISR 環境で実行できる関数はありません。

.. _etm-kconfig-options:

Kconfig オプション
^^^^^^^^^^^^^^^^^^

- ``CONFIG_ETM_ENABLE_DEBUG_LOG`` はデバッグログ出力を有効にします。このオプションを有効にすると、ファームウェアバイナリのサイズも増えます。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/etm.html>`_

.. [1]
   ESP チップシリーズによって ETM チャネルの数は異なります。詳細は *{IDF_TARGET_NAME} Technical Reference Manual* > Chapter **Event Task Matrix (ETM)** [`PDF <{IDF_TARGET_TRM_EN_URL}#evntaskmatrix>`__] を参照してください。ドライバーは、より多くのチャネルを申請することを禁じませんが、利用可能なハードウェアリソースを使い切るとエラーを返します。チャネルを割り当てるとき（:cpp:func:`esp_etm_new_channel`）は、必ず戻り値を確認してください。
