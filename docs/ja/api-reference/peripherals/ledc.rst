LED 制御（LEDC）
================

:link_to_translation:`en:[English]`

概要
----

LED 制御（LEDC）ペリフェラルは、主に LED の明るさを制御するために設計されていますが、ほかの目的の PWM 信号の生成にも使えます。独立した波形を生成できるチャネルが {IDF_TARGET_SOC_LEDC_CHANNEL_NUM} 個あり、たとえば RGB LED デバイスの駆動に使えます。

.. only:: esp32

    LEDC のチャネルは、8 チャネルずつの 2 つのグループに分かれます。一方のグループは高速モードで動作します。このモードはハードウェアで実装され、PWM デューティサイクルを自動的に、グリッチなしで変更できます。もう一方のグループは低速モードで動作し、PWM デューティサイクルはドライバーがソフトウェアで変更する必要があります。各グループは、異なるクロック源を使うこともできます。

PWM コントローラーは、デューティサイクルを徐々に自動で増減できるため、プロセッサが介入しなくてもフェードを行えます。


機能の概要
----------

.. only:: esp32

    LEDC のチャネルを :ref:`高速モードまたは低速モード <ledc-api-high_low_speed_mode>` のどちらかで設定するには、3 つの手順を踏みます。


.. only:: not esp32

    LEDC のチャネルの設定は、3 つの手順で行います。ESP32 とは異なり、{IDF_TARGET_NAME} はチャネルを「低速」モードで設定することだけに対応している点に注意してください。

1. :ref:`ledc-api-configure-timer` で、PWM 信号の周波数とデューティサイクルの分解能を指定します。
2. :ref:`ledc-api-configure-channel` で、タイマーと、PWM 信号を出力する GPIO を関連付けます。
3. :ref:`ledc-api-change-pwm-signal` で出力を駆動し、LED の明るさを変えます。ソフトウェアで完全に制御することも、ハードウェアのフェード機能を使うこともできます。

任意の手順として、フェード終了時の割り込みを設定することもできます。

.. figure:: ../../../_static/ledc-api-settings.jpg
    :align: center
    :alt: LED PWM コントローラー API の主要な設定
    :figclass: align-center

    LED PWM コントローラー API の主要な設定

.. note::

    初期設定では、先にタイマーを設定し（:cpp:func:`ledc_timer_config` を呼ぶ）、そのあとチャネルを設定する（:cpp:func:`ledc_channel_config` を呼ぶ）ことを推奨します。これにより、IO パッドから PWM 信号が出始めるとき、PWM 周波数が目的の値になります。


.. _ledc-api-configure-timer:

タイマーの設定
^^^^^^^^^^^^^^

タイマーの設定は、関数 :cpp:func:`ledc_timer_config` を呼び、次の設定を含むデータ構造体 :cpp:type:`ledc_timer_config_t` を渡して行います。

.. list::

    :esp32:     - 速度モード :cpp:type:`ledc_mode_t`
    :not esp32: - 速度モード（値は ``LEDC_LOW_SPEED_MODE`` である必要があります）
    - タイマー番号 :cpp:type:`ledc_timer_t`
    - Hz 単位の PWM 信号周波数
    - PWM デューティの分解能
    - ソースクロック :cpp:type:`ledc_clk_cfg_t`

周波数とデューティ分解能は互いに依存します。PWM 周波数を高くするほど、使えるデューティ分解能は低くなり、その逆も成り立ちます。LED の明るさの変更以外の目的でこの API を使う予定がある場合、この関係が重要になることがあります。詳細は :ref:`ledc-api-supported-range-frequency-duty-resolution` を参照してください。

ソースクロックも PWM 周波数を制限することがあります。ソースクロックの周波数が高いほど、設定できる PWM 周波数の上限は高くなります。

.. only:: esp32

    .. list-table:: {IDF_TARGET_NAME} の LEDC ソースクロックの特性
       :widths: 5 5 5 20
       :header-rows: 1

       * - クロック名
         - クロック周波数
         - 速度モード
         - クロックの機能
       * - APB_CLK
         - 80 MHz
         - 高速 / 低速
         - /
       * - REF_TICK
         - 1 MHz
         - 高速 / 低速
         - 動的周波数スケーリングに対応
       * - RC_FAST_CLK
         - ~ 8 MHz
         - 低速
         - 動的周波数スケーリングに対応、ライトスリープに対応

.. only:: esp32s2

    .. list-table:: {IDF_TARGET_NAME} の LEDC ソースクロックの特性
       :widths: 15 15 30
       :header-rows: 1

       * - クロック名
         - クロック周波数
         - クロックの機能
       * - APB_CLK
         - 80 MHz
         - /
       * - REF_TICK
         - 1 MHz
         - 動的周波数スケーリングに対応
       * - RC_FAST_CLK
         - ~ 8 MHz
         - 動的周波数スケーリングに対応、ライトスリープに対応
       * - XTAL_CLK
         - 40 MHz
         - 動的周波数スケーリングに対応

.. only:: esp32s3 or esp32c3

    .. list-table:: {IDF_TARGET_NAME} の LEDC ソースクロックの特性
       :widths: 15 15 30
       :header-rows: 1

       * - クロック名
         - クロック周波数
         - クロックの機能
       * - APB_CLK
         - 80 MHz
         - /
       * - RC_FAST_CLK
         - ~ 20 MHz
         - 動的周波数スケーリングに対応、ライトスリープに対応
       * - XTAL_CLK
         - 40 MHz
         - 動的周波数スケーリングに対応

.. only:: esp32c2

    .. list-table:: {IDF_TARGET_NAME} の LEDC ソースクロックの特性
       :widths: 15 15 30
       :header-rows: 1

       * - クロック名
         - クロック周波数
         - クロックの機能
       * - PLL_60M_CLK
         - 60 MHz
         - /
       * - RC_FAST_CLK
         - ~ 20 MHz
         - 動的周波数スケーリングに対応、ライトスリープに対応
       * - XTAL_CLK
         - 40/26 MHz
         - 動的周波数スケーリングに対応

.. only:: esp32c5

    .. list-table:: {IDF_TARGET_NAME} の LEDC ソースクロックの特性
       :widths: 15 15 30
       :header-rows: 1

       * - クロック名
         - クロック周波数
         - クロックの機能
       * - PLL_80M_CLK
         - 80 MHz
         - /
       * - RC_FAST_CLK
         - ~ 17.5 MHz
         - 動的周波数スケーリングに対応、ライトスリープに対応
       * - XTAL_CLK
         - 48 MHz
         - 動的周波数スケーリングに対応

.. only:: esp32c6 or esp32c61 or esp32p4 or esp32s31

    .. list-table:: {IDF_TARGET_NAME} の LEDC ソースクロックの特性
       :widths: 15 15 30
       :header-rows: 1

       * - クロック名
         - クロック周波数
         - クロックの機能
       * - PLL_80M_CLK
         - 80 MHz
         - /
       * - RC_FAST_CLK
         - ~ 17.5 MHz
         - 動的周波数スケーリングに対応、ライトスリープに対応
       * - XTAL_CLK
         - 40 MHz
         - 動的周波数スケーリングに対応

.. only:: esp32h2

    .. list-table:: {IDF_TARGET_NAME} の LEDC ソースクロックの特性
       :widths: 15 15 30
       :header-rows: 1

       * - クロック名
         - クロック周波数
         - クロックの機能
       * - PLL_96M_CLK
         - 96 MHz
         - /
       * - RC_FAST_CLK
         - ~ 8 MHz
         - 動的周波数スケーリングに対応、ライトスリープに対応
       * - XTAL_CLK
         - 32 MHz
         - 動的周波数スケーリングに対応

.. only:: esp32h21 or esp32h4

    .. list-table:: {IDF_TARGET_NAME} の LEDC ソースクロックの特性
       :widths: 15 15 30
       :header-rows: 1

       * - クロック名
         - クロック周波数
         - クロックの機能
       * - PLL_96M_CLK
         - 96 MHz
         - /
       * - RC_FAST_CLK
         - ~ 20 MHz
         - 動的周波数スケーリングに対応、ライトスリープに対応
       * - XTAL_CLK
         - 32 MHz
         - 動的周波数スケーリングに対応

.. note::

    .. only:: SOC_CLK_RC_FAST_SUPPORT_CALIBRATION

        1. {IDF_TARGET_NAME} で LEDC のクロック源に RC_FAST_CLK を選ぶと、クロックの正確な周波数を得るために内部キャリブレーションが実行されます。これにより、出力 PWM 信号の周波数の精度が確保されます。

    .. only:: not SOC_CLK_RC_FAST_SUPPORT_CALIBRATION

        1. {IDF_TARGET_NAME} で LEDC のクロック源に RC_FAST_CLK を選ぶと、出力 PWM 信号の周波数があまり正確でないことがあります。ハードウェアの制限により、クロックの正確な周波数を得る内部キャリブレーションが行われず、理論上の周波数値が使われるためです。

    .. only:: not SOC_LEDC_HAS_TIMER_SPECIFIC_MUX

        2. {IDF_TARGET_NAME} では、すべてのタイマーが 1 つのクロック源を共有します。つまり、タイマーごとに異なるクロック源を使うことはできません。

LEDC ドライバーには、ソースクロックの周波数と目的の PWM 信号周波数から、タイマーで可能な最大分解能を求めるヘルパー関数 :cpp:func:`ledc_find_suitable_duty_resolution` があります。

どのチャネルもタイマーを必要としなくなったら、同じ関数 :cpp:func:`ledc_timer_config` を呼んで設定を解除できます。渡す設定構造体 :cpp:type:`ledc_timer_config_t` は、次のとおりです。

-  :cpp:member:`ledc_timer_config_t::speed_mode` 設定を解除するタイマーが属する速度モード（:cpp:type:`ledc_mode_t`）

-  :cpp:member:`ledc_timer_config_t::timer_num` 設定を解除するタイマーの ID（:cpp:type:`ledc_timer_t`）

-  :cpp:member:`ledc_timer_config_t::deconfigure` 指定したタイマーの設定を解除するには、これを true にします


.. _ledc-api-configure-channel:

チャネルの設定
^^^^^^^^^^^^^^

タイマーを設定したら、目的のチャネル（:cpp:type:`ledc_channel_t` のうち 1 つ）を設定します。関数 :cpp:func:`ledc_channel_config` を呼んで行います。

タイマーの設定と同様に、チャネルの設定関数には、チャネルの設定パラメータを含む構造体 :cpp:type:`ledc_channel_config_t` を渡します。

この時点で、チャネルは動作を始め、:cpp:type:`ledc_channel_config_t` で設定した選択済みの GPIO に、タイマー設定で指定した周波数と与えられたデューティサイクルの PWM 信号を生成します。チャネルの動作（信号生成）は、関数 :cpp:func:`ledc_stop` を呼べばいつでも一時停止できます。


.. _ledc-api-change-pwm-signal:

PWM 信号を変更する
^^^^^^^^^^^^^^^^^^

チャネルが動作を始め、一定のデューティサイクルと周波数の PWM 信号を生成するようになったあと、この信号を変える方法がいくつかあります。LED を駆動するときは、主にデューティサイクルを変えて光の強さを変えます。

次の 2 つの節では、ソフトウェアとハードウェアフェードを使ってデューティサイクルを変える方法を説明します。必要であれば信号の周波数も変えられます。:ref:`ledc-api-change-pwm-frequency` で説明します。

.. only:: not esp32

    .. note::

        {IDF_TARGET_NAME} の LED PWM コントローラーのタイマーとチャネルは、すべて低速モードだけに対応しています。PWM 設定の変更は、ソフトウェアで明示的にトリガーする必要があります（下記を参照）。


ソフトウェアで PWM デューティサイクルを変更する
"""""""""""""""""""""""""""""""""""""""""""""""

デューティサイクルを設定するには、専用の関数 :cpp:func:`ledc_set_duty` を使います。そのあと :cpp:func:`ledc_update_duty` を呼んで変更を有効にします。現在の設定値を確認するには、対応する ``_get_`` 関数 :cpp:func:`ledc_get_duty` を使います。

デューティサイクルと、ほかのいくつかのチャネルパラメータを設定するもう 1 つの方法は、:ref:`ledc-api-configure-channel` で説明した :cpp:func:`ledc_channel_config` を呼ぶことです。

関数へ渡すデューティサイクルの値の範囲は、選択した ``duty_resolution`` に依存し、``0`` から ``(2 ** duty_resolution)`` までです。たとえば、選択したデューティ分解能が 10 の場合、デューティサイクルの値は 0 から 1024 の範囲になります。これは約 0.1% の分解能です。

.. only:: esp32 or esp32s2 or esp32s3 or esp32c3 or esp32c2 or esp32c6 or esp32h2 or esp32p4

    .. warning::

        {IDF_TARGET_NAME} では、チャネルに結び付いたタイマーが最大のデューティ分解能を選んでいるとき、デューティサイクルの値を ``(2 ** duty_resolution)`` に設定できません。設定すると、ハードウェア内部のデューティカウンタがオーバーフローし、動作が乱れます。

    .. only:: esp32h2

        上のハードウェア制限は、チップリビジョン v1.2 より前にだけ適用されます。

    .. only:: esp32p4

        上のハードウェア制限は、チップリビジョン v3.0 より前にだけ適用されます。


ハードウェアで PWM デューティサイクルを変更する
"""""""""""""""""""""""""""""""""""""""""""""""

LEDC ハードウェアには、あるデューティサイクルの値から別の値へ徐々に移行する手段があります。この機能を使うには、:cpp:func:`ledc_fade_func_install` でフェードを有効にし、利用できるフェード関数のいずれかを呼んで設定します。

* :cpp:func:`ledc_set_fade_with_time`
* :cpp:func:`ledc_set_fade_with_step`
* :cpp:func:`ledc_set_fade`

.. only:: SOC_LEDC_GAMMA_CURVE_FADE_SUPPORTED

    {IDF_TARGET_NAME} では、ハードウェアが CPU の介入なしに、連続した線形フェードを追加で実行できます。ガンマ補正付きのフェードを行いたい場合に、この機能が役立ちます。

    人間の目が感じる輝度は、PWM デューティサイクルと線形の関係にありません。人が LED の明るさの変化を線形に感じるようにするには、デューティサイクルの変化を非線形にする必要があります。これがガンマ補正です。LED コントローラーは、区分線形近似によってガンマ曲線のフェードを模擬できます。:cpp:func:`ledc_fill_multi_fade_param_list` は、区分線形フェードのパラメータを組み立てるのに役立つ関数です。まず、フェードパラメータを保存するメモリブロックを割り当てます。次に、開始と終了の PWM デューティサイクルの値、ガンマ補正関数、および目的の線形区間の総数をヘルパー関数へ渡すと、計算結果が割り当てた領域へ書き込まれます。:cpp:type:`ledc_fade_param_config_t` の配列を手動で組み立てることもできます。フェードパラメータの構造体を準備したら、準備した :cpp:type:`ledc_fade_param_config_t` のリストへのポインタとフェード範囲の総数を :cpp:func:`ledc_set_multi_fade` へ渡して、連続フェードを設定できます。

.. only:: esp32

    :cpp:func:`ledc_fade_start` でフェードを開始します。フェードはブロッキングモードまたは非ブロッキングモードで動作できます。2 つのフェードモードの違いは :cpp:enum:`ledc_fade_mode_t` を確認してください。どちらのフェードモードでも、直前のフェードが終わるまで、次のフェードや固定デューティの更新は有効になりません。ハードウェアの制限により、目標のデューティに達する前にフェードを止める方法はありません。

.. only:: not esp32

    :cpp:func:`ledc_fade_start` でフェードを開始します。フェードはブロッキングモードまたは非ブロッキングモードで動作できます。2 つのフェードモードの違いは :cpp:enum:`ledc_fade_mode_t` を確認してください。どちらのフェードモードでも、直前のフェードが終わるか停止するまで、次のフェードや固定デューティの更新は有効になりません。進行中のフェードを止めるには、:cpp:func:`ledc_fade_stop` を呼ぶ必要があります。

フェード動作の完了通知を受け取るには、フェードサービスをインストールしたあと、:cpp:func:`ledc_cb_register` を呼んでチャネルごとにフェード終了コールバック関数を登録できます。フェード終了コールバックのプロトタイプは :cpp:type:`ledc_cb_t` で定義されています。コールバック関数からはブール値を返してください。このコールバック関数によって優先度の高いタスクが起床したかどうかを示します。割り込みサービスルーチンが IRAM にあるため、コールバックと、それが呼び出す関数は IRAM に配置してください。:cpp:func:`ledc_cb_register` は、コールバックとユーザーコンテキストのアドレスが正しくないと判断すると、警告メッセージを出力します。

不要になったら、:cpp:func:`ledc_fade_func_uninstall` でフェードと、それに関連する割り込みを無効にできます。


.. _ledc-api-change-pwm-frequency:

PWM 周波数を変更する
""""""""""""""""""""

LEDC API には、動作中に PWM 周波数を変える方法がいくつかあります。

    * :cpp:func:`ledc_set_freq` を呼んで周波数を設定します。現在の周波数を確認する対応する関数 :cpp:func:`ledc_get_freq` があります。
    * :cpp:func:`ledc_bind_channel_timer` を呼んで別のタイマーをチャネルに結び付け、周波数とデューティ分解能を変更します。
    * :cpp:func:`ledc_channel_config` を呼んで、チャネルのタイマーを変更します。


PWM の追加の制御
""""""""""""""""

PWM 出力を変更するために使える、タイマー固有の関数がいくつかあります。

* :cpp:func:`ledc_timer_rst`
* :cpp:func:`ledc_timer_pause`
* :cpp:func:`ledc_timer_resume`

最初の関数は、タイマーの設定後に起動できるよう、:cpp:func:`ledc_timer_config` が内部で呼び出します。

.. only:: SOC_LEDC_SUPPORT_ETM and SOC_ETM_SUPPORTED

    LEDC の ETM イベントとタスク
    ----------------------------

    LEDC は、`ETM <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/etm.html>`_ モジュールへ接続できるさまざまなイベントを生成できます。タイマーが対応するイベントは :cpp:type:`ledc_timer_etm_event_type_t` に、チャネルが対応するイベントは :cpp:type:`ledc_channel_etm_event_type_t` に列挙されています。:cpp:func:`ledc_timer_new_etm_event` または :cpp:func:`ledc_channel_new_etm_event` をそれぞれ呼ぶと、``ETM event`` ハンドルを作成できます。
    LEDC は、ほかのイベントからトリガーされて自動的に実行されるタスクにも対応しています。タイマーが対応するタスクは :cpp:type:`ledc_timer_etm_task_type_t` に、チャネルが対応するタスクは :cpp:type:`ledc_channel_etm_task_type_t` に列挙されています。:cpp:func:`ledc_timer_new_etm_task` または :cpp:func:`ledc_channel_new_etm_task` をそれぞれ呼ぶと、``ETM task`` ハンドルを作成できます。

    ETM と LEDC を組み合わせた便利な用途には、次のものがあります。

        * 決まった数のパルスを持つ PWM 信号を生成する
        * PWM 周期を外部信号と同期させる
        * CPU の介入なしに、PWM 信号の出力やフェードを開始または停止する

    LEDC のイベントとタスクを ETM チャネルへ接続する方法は、`ETM <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/etm.html>`_ のドキュメントを参照してください。

電源管理
--------

LEDC ドライバーは、システムがライトスリープへ入るのを防ぐ電源管理ロックを使いません。代わりに、:cpp:member:`ledc_channel_config_t::sleep_mode` を設定すると、スリープ中の LEDC ペリフェラルの電源ドメインの状態と、PWM 信号の出力の振る舞いを選べます。既定のモードは :cpp:enumerator:`LEDC_SLEEP_MODE_NO_ALIVE_NO_PD` で、信号を出力せず、スリープ中に LEDC の電源ドメインをパワーダウンしないことを意味します。

ライトスリープ中も信号出力を維持する必要がある場合は、:cpp:enumerator:`LEDC_SLEEP_MODE_KEEP_ALIVE` を選びます。結び付いた LEDC タイマーのクロック源がライトスリープに対応していれば、システムがライトスリープに入っても PWM 信号は出力を続けられます。その代わり、クロック源と LEDC が属する電源ドメインをパワーダウンできないため、スリープ中の消費電力が高くなります。スリープに入る前に未完了のフェードがある場合、フェードはスリープ中も続けられますが、目標のデューティに正確には達しないことがあります。ウェイクアップ後に目標のデューティへ調整されます。

.. only:: SOC_LEDC_SUPPORT_SLEEP_RETENTION

    もう 1 つのスリープモード :cpp:enumerator:`LEDC_SLEEP_MODE_NO_ALIVE_ALLOW_PD` は、スリープ中の消費電力をいくらか節約できますが、その代わりに消費するメモリが増えます。システムはライトスリープに入る前に LEDC のレジスタコンテキストを保持し、ウェイクアップ後に復元します。これにより、スリープ中に LEDC の電源ドメインをパワーダウンできます。未完了のフェードは、スリープからのウェイクアップ時に再開しません。代わりに、スリープに入る直前のデューティサイクルと一致する固定デューティサイクルの PWM 信号を出力します。


.. only:: esp32

    .. _ledc-api-high_low_speed_mode:

    LEDC の高速モードと低速モード
    -----------------------------

    高速モードでは、タイマー設定をグリッチなしで切り替えられます。つまり、タイマー設定を変更すると、タイマーの次のオーバーフロー割り込みで変更が自動的に適用されます。一方、低速タイマーを更新するときは、ソフトウェアで設定の変更を明示的にトリガーする必要があります。LEDC ドライバーは、たとえば :cpp:func:`ledc_timer_config` が呼ばれたときに、これをバックグラウンドで処理します。

    速度モードの詳細は、**{IDF_TARGET_NAME} テクニカルリファレンスマニュアル** > **LED PWM コントローラー（LEDC）** [`PDF <{IDF_TARGET_TRM_EN_URL}#ledpwm>`__] を参照してください。

    .. _ledc-api-supported-range-frequency-duty-resolution:

.. only:: not esp32

    .. _ledc-api-supported-range-frequency-duty-resolution:

周波数とデューティ分解能の対応範囲
----------------------------------

LED PWM コントローラーは、主に LED を駆動するよう設計されています。PWM デューティサイクルの設定には大きな柔軟性があります。たとえば、PWM 周波数 5 kHz では、最大のデューティ分解能は 13 ビットになります。これは、デューティを 0 から 100% の範囲で約 0.012% の分解能（2 ** 13 = 8192 段階の LED の明るさ）で設定できることを意味します。ただし、これらのパラメータは、LED PWM コントローラーのタイマーをクロックするクロック信号に依存し、そのタイマーがチャネルをクロックします（:ref:`タイマーの設定 <ledc-api-configure-timer>` と **{IDF_TARGET_NAME} テクニカルリファレンスマニュアル** > **LED PWM コントローラー（LEDC）** [`PDF <{IDF_TARGET_TRM_EN_URL}#ledpwm>`__] を参照）。

LEDC は、ほかのデバイスをクロックするのに十分な、より高い周波数の信号生成にも使えます。たとえばデジタルカメラモジュールです。この場合、利用できる最大周波数はデューティ分解能 1 ビットで 40 MHz です。これは、デューティサイクルが 50% に固定され、調整できないことを意味します。

LEDC API は、LEDC ハードウェアの範囲を超える周波数とデューティ分解能を設定しようとすると、エラーを報告するよう設計されています。たとえば、周波数を 20 MHz、デューティ分解能を 3 ビットに設定しようとすると、シリアルモニタに次のエラーが報告されます。

.. highlight:: none

::

    E (196) ledc: requested frequency and duty resolution cannot be achieved, try reducing freq_hz or duty_resolution. div_param=128

このような場合は、デューティ分解能か周波数のどちらかを下げる必要があります。たとえばデューティ分解能を 2 にすると、この問題は解消され、デューティサイクルを 25% 刻み、つまり 25%、50%、または 75% に設定できます。

LEDC ドライバーは、対応する最小値を下回る周波数とデューティ分解能の組み合わせを設定しようとする試みも捕捉して報告します。たとえば次のとおりです。

::

    E (196) ledc: requested frequency and duty resolution cannot be achieved, try increasing freq_hz or duty_resolution. div_param=128000000

デューティ分解能は、通常 :cpp:type:`ledc_timer_bit_t` を使って設定します。この列挙型は 10 ビットから 15 ビットの範囲をカバーします。より小さいデューティ分解能（10 から 1 まで）が必要な場合は、同等の数値を直接入力します。


アプリケーション例
------------------

.. list::

    * :example:`peripherals/ledc/ledc_basic` は、LEDC を使って LOW SPEED モードで PWM 信号を生成する方法を示します。
    * :example:`peripherals/ledc/ledc_fade` は、LEDC のフェード機能を使って LED の明るさを制御する方法を示します。
    :SOC_LEDC_GAMMA_CURVE_FADE_SUPPORTED: * :example:`peripherals/ledc/ledc_gamma_curve_fade` は、LEDC を使って、ガンマ補正付きで RGB LED の色を制御する方法を示します。
    :SOC_LEDC_SUPPORT_ETM and SOC_ETM_SUPPORTED: * :example:`peripherals/ledc/ledc_dimmer` は、LEDC と ETM を使い、商用電源のゼロクロスに同期したトライアックのゲートトリガパルスを生成する方法を示します。


API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/ledc.html>`_

.. only:: SOC_LEDC_SUPPORT_ETM and SOC_ETM_SUPPORTED

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/ledc.html>`_
