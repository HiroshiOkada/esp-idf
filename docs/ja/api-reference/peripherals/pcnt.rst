パルスカウンタ（PCNT）
======================

:link_to_translation:`en:[English]`

はじめに
--------

PCNT（Pulse Counter、パルスカウンタ）モジュールは、入力信号の立ち上がりエッジおよび／または立ち下がりエッジの数をカウントするために設計されています。{IDF_TARGET_NAME} のモジュール内には、複数のパルスカウンタユニットがあります [1]_。各ユニットは実質的に独立したカウンタで、複数のチャネルを持ち、各チャネルは立ち上がり／立ち下がりエッジでカウンタをインクリメント／デクリメントできます。さらに、各チャネルは個別に設定できます。

PCNT チャネルは **edge** タイプと **level** タイプの信号に反応できますが、単純な用途ではエッジ信号の検出だけで十分なことが多いです。PCNT チャネルは両方のパルスエッジ（立ち上がりエッジと立ち下がりエッジ）に反応するよう設定でき、各エッジでユニットのカウンタを増やす、減らす、変更しないのいずれかに設定できます。**level** 信号はいわゆる **制御信号** で、同じチャネルに接続されたエッジ信号のカウントモードを制御するために使います。エッジ信号とレベル信号の両方を組み合わせて使うことで、PCNT ユニットは **クアドラチャデコーダ** として動作できます。

これに加えて、PCNT ユニットには独立したグリッチフィルタが備わっており、信号からノイズを除去するのに役立ちます。

通常、PCNT モジュールは次のようなシナリオで使えます。

- 一定時間内のパルス数をカウントし、周期信号の周波数を求める
- クアドラチャ信号をデコードし、速度と方向を得る

機能の概要
----------

PCNT の機能は、次の節に分けて説明します。

.. list::

    - :ref:`pcnt-resource-allocation` - 適切な設定で PCNT ユニットとチャネルを割り当てる方法を説明します。作業が終わったあとのリソース解放も含みます。
    - :ref:`pcnt-setup-channel-actions` - さまざまな信号エッジとレベルに対して PCNT チャネルがどう動作するよう設定するかを説明します。
    - :ref:`pcnt-watch-points` - ウォッチポイント（カウントが特定の値に達したときに PCNT ユニットへイベントを発生させる設定）の構成方法を説明します。
    :SOC_PCNT_SUPPORT_STEP_NOTIFY: - :ref:`pcnt-step-notify` - ウォッチステップ（カウントの増分が特定の値に達したときに PCNT ユニットへイベントを発生させる設定）の構成方法を説明します。
    - :ref:`pcnt-register-event-callbacks` - ウォッチポイントイベントのコールバック関数に独自のコードを接続する方法を説明します。
    - :ref:`pcnt-set-glitch-filter` - 内部グリッチフィルタの有効化とタイミングパラメータの設定方法を説明します。
    :SOC_PCNT_SUPPORT_CLEAR_SIGNAL: - :ref:`pcnt-set-clear-signal` - 外部クリア信号のパラメータ設定方法を説明します。
    - :ref:`pcnt-enable-disable-unit` - PCNT ユニットの有効化と無効化の方法を説明します。
    - :ref:`pcnt-unit-io-control` - グリッチフィルタの有効化、ユニットの開始・停止、カウント値の取得・クリアなど、PCNT ユニットの IO 制御関数を説明します。
    - :ref:`pcnt-power-management` - チップが低消費電力モードへ入るのを妨げる機能を説明します。
    - :ref:`pcnt-iram-safe` - キャッシュ無効時に PCNT 割り込みと IO 制御関数をよりよく動かすためのヒントを説明します。
    - :ref:`pcnt-thread-safe` - ドライバーがスレッドセーフであることを保証する API を列挙します。
    - :ref:`pcnt-kconfig-options` - ドライバーの挙動に影響する Kconfig オプションを列挙します。

.. _pcnt-resource-allocation:

リソースの割り当て
^^^^^^^^^^^^^^^^^^

PCNT ユニットとチャネルは、それぞれ :cpp:type:`pcnt_unit_handle_t` と :cpp:type:`pcnt_channel_handle_t` で表されます。利用可能なすべてのユニットとチャネルはドライバーのリソースプールで管理されるため、基になるインスタンス ID を知る必要はありません。

PCNT ユニットをインストールする
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

PCNT ユニットをインストールするには、あらかじめ次の設定構造体を用意する必要があります。:cpp:type:`pcnt_unit_config_t` です。

.. list::

    -  :cpp:member:`pcnt_unit_config_t::group_id` は、どの PCNT ペリフェラルグループ（ハードウェアインスタンス）からユニットを割り当てるかを指定します。``[0, PCNT_LL_INST_NUM)`` の範囲で有効なグループインデックスである必要があります。チップに独立した PCNT グループが複数ある場合（例：ESP32-S31）、このフィールドでユニットを特定のグループに固定できます。
    -  :cpp:member:`pcnt_unit_config_t::clk_src` は、PCNT ユニットのクロック源を選択します。
    -  :cpp:member:`pcnt_unit_config_t::low_limit` と :cpp:member:`pcnt_unit_config_t::high_limit` は、内部ハードウェアカウンタの範囲を指定します。カウンタは上限または下限を超えると、自動的にゼロにリセットされます。
    -  :cpp:member:`pcnt_unit_config_t::intr_priority` は割り込み優先度を設定します。``0`` にすると、ドライバーは既定優先度の割り込みを割り当てます。それ以外の場合は、指定した優先度が使われます。
    -  :cpp:member:`pcnt_unit_config_t::flags::accum_count` は、カウンタ用の内部アキュムレータを作成するかどうかを設定します。カウンタのビット幅を拡張したいときに役立ちます。既定ではハードウェアで最大 16 ビットです。オーバーフロー損失の補償にこの機能を使う方法は、:ref:`pcnt-compensate-overflow-loss` も参照してください。
    :SOC_PCNT_SUPPORT_STEP_NOTIFY: -  :cpp:member:`pcnt_unit_config_t::flags::en_step_notify_up` は、正方向のカウントについてウォッチステップを有効にするかどうかを設定します。
    :SOC_PCNT_SUPPORT_STEP_NOTIFY: -  :cpp:member:`pcnt_unit_config_t::flags::en_step_notify_down` は、負方向のカウントについてウォッチステップを有効にするかどうかを設定します。

.. note::

    **同一 PCNT グループ** 内のすべてのユニットは、同じハードウェア割り込み源と同じペリフェラルクロックを共有します。したがって、同一グループに複数の PCNT ユニットをインストールするときは、次の制約があります。

    - 同一グループ内のすべてのユニットで、:cpp:member:`pcnt_unit_config_t::intr_priority` と :cpp:member:`pcnt_unit_config_t::clk_src` は同じである必要があります。一致しない場合、:cpp:func:`pcnt_new_unit` は :c:macro:`ESP_ERR_INVALID_ARG` を返します。

ユニットの割り当てと初期化は、:cpp:type:`pcnt_unit_config_t` を入力パラメータとして :cpp:func:`pcnt_new_unit` を呼び出すことで行います。正常に実行された場合のみ、PCNT ユニットハンドルが返されます。プールに空き PCNT ユニットがない場合（ユニットリソースを使い切った場合）、この関数は :c:macro:`ESP_ERR_NOT_FOUND` エラーを返します。

以前に作成した PCNT ユニットが不要になった場合は、:cpp:func:`pcnt_del_unit` を呼んでリソースを解放することを推奨します。そうすれば、基になるユニットハードウェアを他の用途に使えます。PCNT ユニットを削除する前に、次の前提を満たしていることを確認してください。

- ユニットが init 状態であること。つまり、:cpp:func:`pcnt_unit_disable` で無効化されているか、まだ有効化されていないこと。
- 接続されている PCNT チャネルがすべて :cpp:func:`pcnt_del_channel` で削除されていること。

.. code:: c

    #define EXAMPLE_PCNT_HIGH_LIMIT 100
    #define EXAMPLE_PCNT_LOW_LIMIT  -100

    pcnt_unit_config_t unit_config = {
        .high_limit = EXAMPLE_PCNT_HIGH_LIMIT,
        .low_limit = EXAMPLE_PCNT_LOW_LIMIT,
    };
    pcnt_unit_handle_t pcnt_unit = NULL;
    ESP_ERROR_CHECK(pcnt_new_unit(&unit_config, &pcnt_unit));

PCNT チャネルをインストールする
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

PCNT チャネルをインストールするには、あらかじめ :cpp:type:`pcnt_chan_config_t` 構造体を初期化し、:cpp:func:`pcnt_new_channel` を呼び出します。:cpp:type:`pcnt_chan_config_t` 構造体の設定フィールドは次のとおりです。

- :cpp:member:`pcnt_chan_config_t::edge_gpio_num` と :cpp:member:`pcnt_chan_config_t::level_gpio_num` は、**edge** タイプ信号と **level** タイプ信号に使う GPIO 番号を指定します。実際に使わない方は ``-1`` を割り当てられ、その場合 **仮想 IO** になります。レベル／エッジ信号の一方が固定（変化しない）の単純なパルスカウント用途では、チャネル割り当て時に信号を仮想 IO に設定して GPIO を節約できます。レベル／エッジ信号を仮想 IO にすると、内部で固定の High／Low 論理レベルへルーティングされ、GPIO を他の用途に使えます。
- :cpp:member:`pcnt_chan_config_t::flags::virt_edge_io_level` と :cpp:member:`pcnt_chan_config_t::flags::virt_level_io_level` は、**edge** と **level** 入力の仮想 IO レベルを指定し、そのような制御信号が確定的な状態になるようにします。:cpp:member:`pcnt_chan_config_t::edge_gpio_num` または :cpp:member:`pcnt_chan_config_t::level_gpio_num` のいずれかが ``-1`` に設定されている場合にのみ有効です。
- :cpp:member:`pcnt_chan_config_t::flags::invert_edge_input` と :cpp:member:`pcnt_chan_config_t::flags::invert_level_input` は、入力信号を PCNT ハードウェアに入る前に反転するかどうかを決めます。反転は PCNT ハードウェアではなく GPIO マトリクスで行われます。

チャネルの割り当てと初期化は、上記の :cpp:type:`pcnt_chan_config_t` を入力パラメータとし、さらに :cpp:func:`pcnt_new_unit` が返した PCNT ユニットハンドルを渡して :cpp:func:`pcnt_new_channel` を呼び出すことで行います。正常に実行されれば PCNT チャネルハンドルが返されます。ユニット内に空き PCNT チャネルがない場合（チャネルリソースを使い切った場合）、この関数は :c:macro:`ESP_ERR_NOT_FOUND` エラーを返します。特定のユニットに PCNT チャネルをインストールするときは、ユニットが init 状態であることを確認してください。そうでない場合、この関数は :c:macro:`ESP_ERR_INVALID_STATE` エラーを返します。

以前に作成した PCNT チャネルが不要になった場合は、:cpp:func:`pcnt_del_channel` を呼んでリソースを解放することを推奨します。そうすれば、基になるチャネルハードウェアを他の用途に使えます。

.. code:: c

    #define EXAMPLE_CHAN_GPIO_A 0
    #define EXAMPLE_CHAN_GPIO_B 2

    pcnt_chan_config_t chan_config = {
        .edge_gpio_num = EXAMPLE_CHAN_GPIO_A,
        .level_gpio_num = EXAMPLE_CHAN_GPIO_B,
    };
    pcnt_channel_handle_t pcnt_chan = NULL;
    ESP_ERROR_CHECK(pcnt_new_channel(pcnt_unit, &chan_config, &pcnt_chan));

.. note::

    PCNT ドライバーは、エッジ信号またはレベル信号の GPIO に内部プルアップ／プルダウンを設定しません。信号源に定義されたアイドルレベルが必要な場合は、:cpp:func:`gpio_set_pull_mode`、:cpp:func:`gpio_pullup_en`、:cpp:func:`gpio_pullup_dis` などの関数で明示的に GPIO のプルモードを設定してください。

.. _pcnt-setup-channel-actions:

チャネル動作の設定
^^^^^^^^^^^^^^^^^^

PCNT は、入力パルス信号がトグルするときに内部カウント値を増減または保持します。エッジ信号および／またはレベル信号ごとに異なる動作を設定できます。

- :cpp:func:`pcnt_channel_set_edge_action` は、:cpp:member:`pcnt_chan_config_t::edge_gpio_num` に接続された信号の立ち上がりエッジと立ち下がりエッジに対する動作を設定します。対応する動作は :cpp:type:`pcnt_channel_edge_action_t` に列挙されています。
- :cpp:func:`pcnt_channel_set_level_action` は、:cpp:member:`pcnt_chan_config_t::level_gpio_num` に接続された信号の High レベルと Low レベルに対する動作を設定します。対応する動作は :cpp:type:`pcnt_channel_level_action_t` に列挙されています。:cpp:func:`pcnt_new_channel` で PCNT チャネルを割り当てる際に :cpp:member:`pcnt_chan_config_t::level_gpio_num` を ``-1`` にしている場合は、この関数は必須ではありません。

.. code:: c

    // decrease the counter on rising edge, increase the counter on falling edge
    ESP_ERROR_CHECK(pcnt_channel_set_edge_action(pcnt_chan, PCNT_CHANNEL_EDGE_ACTION_DECREASE, PCNT_CHANNEL_EDGE_ACTION_INCREASE));
    // keep the counting mode when the control signal is high level, and reverse the counting mode when the control signal is low level
    ESP_ERROR_CHECK(pcnt_channel_set_level_action(pcnt_chan, PCNT_CHANNEL_LEVEL_ACTION_KEEP, PCNT_CHANNEL_LEVEL_ACTION_INVERSE));

.. _pcnt-watch-points:

ウォッチポイント
^^^^^^^^^^^^^^^^

各 PCNT ユニットは、関心のある複数の値を監視するよう設定できます。監視する値は **ウォッチポイント** とも呼ばれます。ウォッチポイント自体は、:cpp:member:`pcnt_unit_config_t::low_limit` と :cpp:member:`pcnt_unit_config_t::high_limit` で :cpp:type:`pcnt_unit_config_t` に設定した範囲を超えることはできません。カウンタがいずれかのウォッチポイントに達するとウォッチイベントが発生し、:cpp:func:`pcnt_unit_register_event_callbacks` でウォッチイベントコールバックが登録されていれば割り込みで通知されます。イベントコールバックの登録方法は :ref:`pcnt-register-event-callbacks` を参照してください。

ウォッチポイントは :cpp:func:`pcnt_unit_add_watch_point` と :cpp:func:`pcnt_unit_remove_watch_point` で追加・削除できます。よく使うウォッチポイントは **ゼロクロス**、**最大／最小カウント**、その他のしきい値です。利用可能なウォッチポイント数には限りがあり、空きハードウェアリソースが見つからない場合 :cpp:func:`pcnt_unit_add_watch_point` は :c:macro:`ESP_ERR_NOT_FOUND` エラーを返します。同じウォッチポイントを複数回追加することはできず、その場合は :c:macro:`ESP_ERR_INVALID_STATE` エラーになります。

使わないウォッチポイントは :cpp:func:`pcnt_unit_remove_watch_point` で削除し、ウォッチポイントリソースを解放することを推奨します。

.. code:: c

    // add zero across watch point
    ESP_ERROR_CHECK(pcnt_unit_add_watch_point(pcnt_unit, 0));
    // add high limit watch point
    ESP_ERROR_CHECK(pcnt_unit_add_watch_point(pcnt_unit, EXAMPLE_PCNT_HIGH_LIMIT));

.. only:: not SOC_PCNT_SUPPORT_RUNTIME_THRES_UPDATE

    .. note::

        ハードウェアの制約により、ウォッチポイントを追加したあとは、:cpp:func:`pcnt_unit_clear_count` を呼んで有効にする必要があります。

.. only:: SOC_PCNT_SUPPORT_STEP_NOTIFY

    .. _pcnt-step-notify:

    ウォッチステップ
    ^^^^^^^^^^^^^^^^

    PCNT ユニットは、関心のある特定の増分値（正でも負でもよい）を監視するよう設定できます。この増分監視機能は **ウォッチステップ** とも呼ばれます。ウォッチステップを使うには、:cpp:member:`pcnt_unit_config_t::flags::en_step_notify_up` または :cpp:member:`pcnt_unit_config_t::flags::en_step_notify_down` を有効にする必要があります。ステップ間隔自体は、:cpp:member:`pcnt_unit_config_t::low_limit` と :cpp:member:`pcnt_unit_config_t::high_limit` で :cpp:type:`pcnt_unit_config_t` に設定した範囲を超えることはできません。カウンタの増分がステップ間隔に達するとウォッチイベントが発生し、:cpp:func:`pcnt_unit_register_event_callbacks` でウォッチイベントコールバックが登録されていれば割り込みで通知されます。イベントコールバックの登録方法は :ref:`pcnt-register-event-callbacks` を参照してください。

    ウォッチステップは :cpp:func:`pcnt_unit_add_watch_step` と :cpp:func:`pcnt_unit_remove_watch_step` で追加・削除できます。パラメータ ``step_interval`` は正 （正方向のステップ。例：[N]->[N+1]->[N+2]->...）または負 （負方向のステップ。例：[N]->[N-1]->[N-2]->...）にできます。同じ方向にはウォッチステップを 1 つだけ追加できます。そうでない場合は :c:macro:`ESP_ERR_INVALID_STATE` エラーになります。

    .. note::

        ハードウェアの制約により、一部のチップでは一方の方向のウォッチステップしか追加できない場合があります。詳細は :cpp:func:`pcnt_unit_add_watch_step` の戻り値を確認してください。

    使わないウォッチステップは :cpp:func:`pcnt_unit_remove_watch_step` で削除し、ウォッチステップリソースを解放することを推奨します。

    .. note::

        ウォッチステップとウォッチポイントが同時に発生した場合（同じ絶対位置で）、コールバック関数は 1 回だけ呼び出されます。

        カウントが上限／下限に達すると、ステップ増分は 0 にリセットされます。ステップ間隔の厳密な値にはあまり依存しないでください。

    .. code:: c

        // add positive direction watch step with 100 step intervals
        ESP_ERROR_CHECK(pcnt_unit_add_watch_step(pcnt_unit, 100));

    .. _pcnt-register-event-callbacks:

.. only:: not SOC_PCNT_SUPPORT_STEP_NOTIFY

    .. _pcnt-register-event-callbacks:



イベントコールバックの登録
^^^^^^^^^^^^^^^^^^^^^^^^^^

PCNT ユニットが有効なウォッチポイントのいずれかに達すると、特定のイベントが生成され、割り込みで CPU に通知されます。イベント発生時に実行したい関数がある場合は、:cpp:func:`pcnt_unit_register_event_callbacks` で割り込みサービスルーチンに関数を接続してください。サポートされるイベントコールバックは :cpp:type:`pcnt_event_callbacks_t` に列挙されています。

- :cpp:member:`pcnt_event_callbacks_t::on_reach` は、ウォッチポイントイベント用のコールバック関数を設定します。この関数は ISR コンテキスト内で呼ばれるため、ブロックしないようにしてください（関数内では ``ISR`` サフィックスの付いた FreeRTOS API だけを呼ぶなど）。関数プロトタイプは :cpp:type:`pcnt_watch_cb_t` で宣言されています。

パラメータ ``user_ctx`` 経由で、独自のコンテキストを :cpp:func:`pcnt_unit_register_event_callbacks` に渡すこともできます。このユーザーデータはコールバック関数へ直接渡されます。

コールバック関数内では、ドライバーが特定イベントのイベントデータを渡します。たとえば、ウォッチポイントイベントまたはウォッチステップイベントのデータは :cpp:type:`pcnt_watch_event_data_t` として宣言されています。

-  :cpp:member:`pcnt_watch_event_data_t::watch_point_value` は、イベント発生時のカウント値を保持します。
-  :cpp:member:`pcnt_watch_event_data_t::zero_cross_mode` は、直近で PCNT ユニットがゼロ点をどのように横切ったかを保持します。可能なゼロクロスモードは :cpp:type:`pcnt_unit_zero_cross_mode_t` に列挙されています。通常、ゼロクロスモードの違いは **カウント方向** と **カウントのステップサイズ** の違いを意味します。

コールバック関数を登録すると割り込みサービスの遅延インストールが行われるため、:cpp:func:`pcnt_unit_enable` でユニットを有効化する前にだけこの関数を呼ぶべきです。そうでない場合、:c:macro:`ESP_ERR_INVALID_STATE` エラーを返すことがあります。

.. code:: c

    static bool example_pcnt_on_reach(pcnt_unit_handle_t unit, const pcnt_watch_event_data_t *edata, void *user_ctx)
    {
        BaseType_t high_task_wakeup;
        QueueHandle_t queue = (QueueHandle_t)user_ctx;
        // send watch point to queue, from this interrupt callback
        xQueueSendFromISR(queue, &(edata->watch_point_value), &high_task_wakeup);
        // return whether a high priority task has been waken up by this function
        return (high_task_wakeup == pdTRUE);
    }

    pcnt_event_callbacks_t cbs = {
        .on_reach = example_pcnt_on_reach,
    };
    QueueHandle_t queue = xQueueCreate(10, sizeof(int));
    ESP_ERROR_CHECK(pcnt_unit_register_event_callbacks(pcnt_unit, &cbs, queue));

.. _pcnt-set-glitch-filter:

グリッチフィルタの設定
^^^^^^^^^^^^^^^^^^^^^^

PCNT ユニットには、信号中の短いグリッチを無視するフィルタがあります。グリッチフィルタで設定できるパラメータは :cpp:type:`pcnt_glitch_filter_config_t` に列挙されています。

- :cpp:member:`pcnt_glitch_filter_config_t::max_glitch_ns` は最大グリッチ幅をナノ秒単位で設定します。信号パルスの幅がこの値より小さい場合、ノイズとして扱われ、内部カウンタは増減しません。

上記のフィルタ設定を渡して :cpp:func:`pcnt_unit_set_glitch_filter` を呼ぶと、PCNT ユニットでグリッチフィルタを有効にできます。あとからフィルタ設定に ``NULL`` を渡して :cpp:func:`pcnt_unit_set_glitch_filter` を呼べば、グリッチフィルタを無効にできます。

この関数はユニットが init 状態のときに呼ぶ必要があります。そうでない場合、:c:macro:`ESP_ERR_INVALID_STATE` エラーを返します。

.. note::

    グリッチフィルタは APB クロックで動作します。パルスを取りこぼさないには、最大グリッチ幅が 1 サイクル以上の APB_CLK （APB が 80 MHz のときは通常 12.5 ns）である必要があります。APB 周波数は動的周波数スケーリング （DFS） で変わるため、その場合フィルタは期待どおり動作しないことがあります。そのため、ドライバーは各 PCNT ユニット用に電源管理ロックをインストールします。PCNT ドライバーの電源管理方針の詳細は :ref:`pcnt-power-management` を参照してください。

.. code:: c

    pcnt_glitch_filter_config_t filter_config = {
        .max_glitch_ns = 1000,
    };
    ESP_ERROR_CHECK(pcnt_unit_set_glitch_filter(pcnt_unit, &filter_config));

.. only:: SOC_PCNT_SUPPORT_CLEAR_SIGNAL

    .. _pcnt-set-clear-signal:

    外部クリア信号の使用
    ^^^^^^^^^^^^^^^^^^^^

    PCNT ユニットは GPIO からクリア信号を受け取れます。クリア信号で設定できるパラメータは :cpp:type:`pcnt_clear_signal_config_t` に列挙されています。

        -  :cpp:member:`pcnt_clear_signal_config_t::clear_signal_gpio_num` は **clear** 信号に使う GPIO 番号を指定します。既定のアクティブレベルは High です。
        -  :cpp:member:`pcnt_clear_signal_config_t::flags::invert_clear_signal` は、入力信号を PCNT ハードウェアに入る前に反転するかどうかを決めます。反転は PCNT ハードウェアではなく GPIO マトリクスで行われます。

    .. note::

        PCNT ドライバーは、クリア信号の GPIO に内部プルアップ／プルダウンを設定しません。クリア信号に定義されたアイドルレベルが必要な場合は、GPIO API で明示的にプルモードを設定してください。

    この信号は :cpp:func:`pcnt_unit_clear_count` を呼ぶのと同様に動作しますが、ソフトウェアのレイテンシの影響を受けず、低レイテンシが求められる状況に適しています。この信号の反転頻度が高すぎないことにも注意してください。

    .. code:: c

        pcnt_clear_signal_config_t clear_signal_config = {
            .clear_signal_gpio_num = PCNT_CLEAR_SIGNAL_GPIO,
        };
        ESP_ERROR_CHECK(pcnt_unit_set_clear_signal(pcnt_unit, &clear_signal_config));

    .. _pcnt-enable-disable-unit:

.. only:: not SOC_PCNT_SUPPORT_CLEAR_SIGNAL

    .. _pcnt-enable-disable-unit:

ユニットの有効化と無効化
^^^^^^^^^^^^^^^^^^^^^^^^

PCNT ユニットで IO 制御を行う前に、まず :cpp:func:`pcnt_unit_enable` で有効化する必要があります。内部的に、この関数は次を行います。

* PCNT ドライバーの状態を **init** から **enable** へ切り替えます。
* :cpp:func:`pcnt_unit_register_event_callbacks` で遅延インストールされていた場合、割り込みサービスを有効にします。
* インストール済みであれば、適切な電源管理ロックを取得します。詳細は :ref:`pcnt-power-management` を参照してください。

逆に、:cpp:func:`pcnt_unit_disable` は PCNT ドライバーを **init** 状態に戻し、割り込みサービスを無効化し、電源管理ロックを解放します。

.. code::c

    ESP_ERROR_CHECK(pcnt_unit_enable(pcnt_unit));

.. _pcnt-unit-io-control:

ユニットの IO 制御
^^^^^^^^^^^^^^^^^^

開始／停止とクリア
~~~~~~~~~~~~~~~~~~

:cpp:func:`pcnt_unit_start` を呼ぶと PCNT ユニットが動作を開始し、パルス信号に応じてカウンタを増減します。逆に :cpp:func:`pcnt_unit_stop` は PCNT ユニットを停止しますが、現在のカウント値は保持します。カウンタのクリアは :cpp:func:`pcnt_unit_clear_count` を呼ぶ場合のみ行えます。

:cpp:func:`pcnt_unit_start` と :cpp:func:`pcnt_unit_stop` は、:cpp:func:`pcnt_unit_enable` でユニットを有効化したあとに呼ぶ必要があります。そうでない場合、:c:macro:`ESP_ERR_INVALID_STATE` エラーを返します。

.. code::c

    ESP_ERROR_CHECK(pcnt_unit_clear_count(pcnt_unit));
    ESP_ERROR_CHECK(pcnt_unit_start(pcnt_unit));

カウント値の取得
~~~~~~~~~~~~~~~~

:cpp:func:`pcnt_unit_get_count` をいつでも呼べば、現在のカウント値を読み取れます。戻り値は **符号付き** 整数で、符号は方向を表すのに使えます。

.. code:: c

    int pulse_count = 0;
    ESP_ERROR_CHECK(pcnt_unit_get_count(pcnt_unit, &pulse_count));

.. _pcnt-compensate-overflow-loss:

オーバーフロー損失の補償
~~~~~~~~~~~~~~~~~~~~~~~~

内部ハードウェアカウンタは、上限または下限に達すると自動的にゼロにクリアされます。そのカウント損失を補償してカウンタのビット幅を拡張したい場合は、次の手順を行えます。

.. list::

    1. PCNT ユニットをインストールするときに :cpp:member:`pcnt_unit_config_t::flags::accum_count` を有効にします。
    2. 上限／下限を :ref:`pcnt-watch-points` として追加します。
    3. これで :cpp:func:`pcnt_unit_get_count` が返すカウント値は、ハードウェアのカウント値に加え、上限／下限オーバーフローによる損失も累積した値になります。

.. note::

    :cpp:func:`pcnt_unit_clear_count` は、累積カウント値もリセットします。

.. note::

    カウントオーバーフロー補償を有効にするときは、上限／下限のカウント限界をできるだけ大きくすることを推奨します。頻繁な割り込みを避け、システム性能を改善し、複数回のオーバーフローによる補償失敗を防げます。

.. _pcnt-power-management:

電源管理
^^^^^^^^

電源管理が有効なとき （``CONFIG_PM_ENABLE`` がオンのとき）、システムはライトスリープに入る前に APB 周波数を調整するため、PCNT グリッチフィルタが有効な信号をノイズと誤認する場合があります。

これを防ぐため、ドライバーは :cpp:enumerator:`ESP_PM_APB_FREQ_MAX` タイプの電源管理ロックを取得し、APB 周波数を一定に保てます。このロックは :cpp:func:`pcnt_unit_enable` で PCNT ユニットを有効化するときに取得し、:cpp:func:`pcnt_unit_disable` で無効化するときに解放します。

.. _pcnt-iram-safe:

IRAM セーフ
^^^^^^^^^^^

既定では、Flash の書き込み／消去などでキャッシュが無効になると、PCNT 割り込みは遅延されます。そのためアラーム割り込みが間に合わず、リアルタイム用途では望ましくありません。

次の機能を持つ Kconfig オプション、PCNT ISR の IRAM セーフ （``CONFIG_PCNT_ISR_IRAM_SAFE``） があります。

1. キャッシュが無効でも割り込みを処理します
2. ISR が使うすべての関数を IRAM に配置します [2]_
3. ドライバーオブジェクトを DRAM に配置します（誤って PSRAM にマップされるのを防ぐため）

キャッシュ無効時にも割り込みを実行できますが、IRAM 消費が増える代償があります。

別の Kconfig オプション、PCNT 制御関数を IRAM に配置する （``CONFIG_PCNT_CTRL_FUNC_IN_IRAM``） を使うと、よく使う IO 制御関数も IRAM に置けます。キャッシュ無効時にも実行できます。対象は次のとおりです。

- :cpp:func:`pcnt_unit_start`
- :cpp:func:`pcnt_unit_stop`
- :cpp:func:`pcnt_unit_clear_count`
- :cpp:func:`pcnt_unit_get_count`

.. _pcnt-thread-safe:

スレッドセーフ
^^^^^^^^^^^^^^

ファクトリ関数 :cpp:func:`pcnt_new_unit` と :cpp:func:`pcnt_new_channel` は、ドライバーによりスレッドセーフが保証されます。つまり、追加のロックなしで異なる RTOS タスクから呼び出せます。

次の関数は ISR コンテキストでの実行が許可されています。ドライバーはクリティカルセクションで、タスクと ISR の両方から同時に呼ばれないようにしています。

- :cpp:func:`pcnt_unit_start`
- :cpp:func:`pcnt_unit_stop`
- :cpp:func:`pcnt_unit_clear_count`
- :cpp:func:`pcnt_unit_get_count`

第 1 引数に :cpp:type:`pcnt_unit_handle_t` または :cpp:type:`pcnt_channel_handle_t` を取るその他の関数は、スレッドセーフとは見なされません。複数のタスクから呼ばないようにしてください。

.. _pcnt-kconfig-options:

Kconfig オプション
^^^^^^^^^^^^^^^^^^

- PCNT 制御関数を IRAM に配置する （``CONFIG_PCNT_CTRL_FUNC_IN_IRAM``） は、PCNT 制御関数の配置先（IRAM または Flash）を制御します。詳細は :ref:`pcnt-iram-safe` を参照してください。
- PCNT ISR の IRAM セーフ （``CONFIG_PCNT_ISR_IRAM_SAFE``） は、キャッシュ無効時に既定の ISR ハンドラーが動作できるかを制御します。詳細は :ref:`pcnt-iram-safe` を参照してください。
- PCNT のデバッグログを有効にする （``CONFIG_PCNT_ENABLE_DEBUG_LOG``） は、デバッグログ出力を有効にします。有効にするとファームウェアのバイナリサイズが増えます。

アプリケーション例
------------------

* :example:`peripherals/pcnt/rotary_encoder` は、PCNT ペリフェラルを使って一般的なロータリエンコーダ EC11 が生成する差動信号をデコードする方法と、ロータリエンコーダからライトスリープでシステムをウェイクする設定方法を示します。


API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/pcnt.html>`_

.. [1]
   ESP チップシリーズによって、PCNT ユニットとチャネルの数は異なることがあります。詳細は [`TRM <{IDF_TARGET_TRM_EN_URL}#pcnt>`__] を参照してください。ドライバーはそれ以上の PCNT ユニットとチャネルの要求自体は拒みませんが、利用可能なハードウェアリソースを使い切るとエラーを返します。リソース割り当て（:cpp:func:`pcnt_new_unit` など）を行うときは、必ず戻り値を確認してください。

.. [2]
   :cpp:member:`pcnt_event_callbacks_t::on_reach` コールバックと、そこから呼ばれる関数も IRAM に配置する必要があります。これは利用者が自分で対応してください。
