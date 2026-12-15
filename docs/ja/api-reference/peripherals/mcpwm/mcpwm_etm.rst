===============================================
MCPWM ETM: 周辺機器間のハードウェア連携
===============================================

:link_to_translation:`en:[English]`

.. contents::
    :local:
    :depth: 2

.. only:: SOC_MCPWM_SUPPORT_ETM

    Event Task Matrix （ETM）は MCPWM タイマーまたはコンパレーターイベントを ETM タスクへ直接経路し、ISR 遅延を避けられます。他周辺機器が正確な PWM 位相で応答する必要があるときに使います。

    タイマーまたはコンパレーターから ETM イベントを作成し、宛先周辺機器から互換タスクを作成し、ETM チャネルで両方を接続します。宛先ドライバーのドキュメントがタスクと完全なチャネル設定を定義します。一般的な ETM ワークフロー（チャネル割り当てとイベントからタスクへの接続）については、`ETM（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/etm.html>`_ のドキュメントを参照してください。

    .. mermaid::

        flowchart LR
            T["MCPWM Timer<br/>TEZ/TEP event"]:::source --> E["ETM Channel"]:::route
            C["MCPWM Comparator<br/>compare event"]:::source --> E
            E --> D["Destination<br/>peripheral task"]:::dest
            classDef source fill:#dbeafe,stroke:#2563eb,color:#172554
            classDef route fill:#ede9fe,stroke:#7c3aed,color:#2e1065
            classDef dest fill:#dcfce7,stroke:#16a34a,color:#14532d

    タイマーは `TEZ` （タイマーがゼロに達する）または `TEP` （タイマーがピークに達する）イベントを出します。得るには:

    .. code-block:: c

        esp_etm_event_handle_t timer_event = NULL;
        ESP_ERROR_CHECK(mcpwm_timer_new_etm_event(timer,
            &(mcpwm_timer_etm_event_config_t) {
                .event_type = MCPWM_TIMER_ETM_EVENT_TEZ,
            }, &timer_event));
        // Create a destination ETM task, allocate a channel, then connect:
        // esp_etm_channel_connect(channel, timer_event, destination_task);

    コンパレーターは `EQUAL` イベントを提供し、タイマーカウントがコンパレーター値に等しくなるたびに発火します。イベントは谷や山だけでなく PWM 周期の任意位相に固定されます。得るには:

    .. code-block:: c

        esp_etm_event_handle_t cmp_event = NULL;
        ESP_ERROR_CHECK(mcpwm_comparator_new_etm_event(cmp,
            &(mcpwm_cmpr_etm_event_config_t) {
                .event_type = MCPWM_CMPR_ETM_EVENT_EQUAL,
            }, &cmp_event));
        // esp_etm_channel_connect(channel, cmp_event, destination_task);

    不要になったら :cpp:func:`esp_etm_del_event()` でイベントを解放してください。

    コンパレーターイベントの非常に一般的な用途は ADC サンプリングのトリガです。コンパレーターをサンプルしたい位相に置き、コンパレーターイベントで ADC を開始すると、コンバーターは PWM 周期と完全同相で、安定したきれいな波形をサンプルできます。リンク全体がハードウェアで行われるため、ADC サンプル点は CPU も ISR 遅延もなく PWM に追従します。

    .. only:: SOC_MCPWM_SUPPORT_EVENT_COMPARATOR

        どのコンパレーターがイベントを供給するかが重要です。**オペレーターコンパレーター** （:cpp:func:`mcpwm_new_comparator()`）はジェネレーターも駆動するため、コンペア値は実際の PWM 出力エッジを定義し、その ETM イベントはそのエッジに限定されます。それが出すエッジ以外の位相は要求できません。** イベントコンパレーター** （:cpp:func:`mcpwm_new_event_comparator()`）は専用の ETM タイミングマーカーです。ジェネレーターを駆動せず、オペレーターコンパレータースロットを消費せず、PWM 周期内の *任意* 位相で発火でき、PWM 波形に影響しません。その自由度がまさに ADC トリガに必要なものなので、イベントコンパレーターが推奨源です。電圧が安定したサンプル点を選び、たまたまエッジがある場所だけでなく。

    API リファレンス
    ================

    MCPWM ETM ドライバー関数
    --------------------------

    .. note::

        このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

        `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_etm.html>`_

.. only:: not SOC_MCPWM_SUPPORT_ETM

    {IDF_TARGET_NAME} は MCPWM ETM イベントをサポートしません。
