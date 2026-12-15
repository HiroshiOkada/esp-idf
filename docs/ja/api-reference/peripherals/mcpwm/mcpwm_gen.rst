=========================================
MCPWM ジェネレーター: PWM 波形の作成
=========================================

:link_to_translation:`en:[English]`

.. contents::
    :local:
    :depth: 2

ジェネレーターは最終的なデジタル出力です。固定のデューティ設定はなく、タイマーとコンパレーターイベントで駆動するレベルを教えます。単純な PWM は容易で、非対称、補完、位相依存の波形の余地も残ります。

より単純な PWM 周辺機器との大きな違いの 1 つです。MCPWM は周波数とデューティを聞くだけでなく、各重要イベントで何が起きるか記述できます。最初に概念が増えますが、波形構造をはるかに厳密に制御できます。

最初の PWM 出力
================

これは前ページの :doc:`タイマー <mcpwm_timer>` / :doc:`オペレーター <mcpwm_operator>` / :doc:`コンパレーター <mcpwm_cmpr>` 設定の完成形です。タイマーゼロで GPIO をハイに駆動します。コンパレーターが 15 に達したらローに駆動します。50 ティック周期では、出力は 15 ティック（30%）ハイです。

アプリケーション: 基本的な単一出力 PWM
----------------------------------------

RC サーボ制御信号、LED 調光、極性と保護が他で済んでいる基本的なデューティ制御出力など、最も単純な単一出力 PWM に使います。

.. code-block:: c

    mcpwm_gen_handle_t generator = NULL;
    mcpwm_generator_config_t gen_config = { .gen_gpio_num = 18 };
    ESP_ERROR_CHECK(mcpwm_new_generator(oper, &gen_config, &generator));

    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_timer_event(
        generator, MCPWM_GEN_TIMER_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_UP, MCPWM_TIMER_EVENT_EMPTY,
            MCPWM_GEN_ACTION_HIGH)));
    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(
        generator, MCPWM_GEN_COMPARE_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_UP, comparator, MCPWM_GEN_ACTION_LOW)));

.. figure:: /../_static/mcpwm/single_edge_asym_active_high.svg
    :align: center
    :alt: Up-counting, active-high PWM: set high at zero and low at compare.

    アップカウント、アクティブハイ PWM: ゼロでハイ、コンペアでローに設定します。

ジェネレーター設定は小さいです。

.. list::

    - :cpp:member:`gen_gpio_num <mcpwm_generator_config_t::gen_gpio_num>` — PWM 出力を載せる GPIO です。同一オペレーターの 2 番目のジェネレーターを同じ動作で設定すると、同じ時間基準から 2 番目のピンを駆動します。
    - :cpp:member:`invert_pwm <mcpwm_generator_config_t::flags::invert_pwm>` — GPIO マトリクスで PWM 信号を反転します。動作変更とは別の最終出力のハードウェア反転です。どちらか一方だけを選び、両方は使わないでください。

動作設定
========

設定名は何が起きるかをそのまま示します。特定イベントで :cpp:enumerator:`MCPWM_GEN_ACTION_HIGH <mcpwm_generator_action_t::MCPWM_GEN_ACTION_HIGH>`、:cpp:enumerator:`MCPWM_GEN_ACTION_LOW <mcpwm_generator_action_t::MCPWM_GEN_ACTION_LOW>`、または :cpp:enumerator:`MCPWM_GEN_ACTION_TOGGLE <mcpwm_generator_action_t::MCPWM_GEN_ACTION_TOGGLE>` です。ヘルパーマクロが呼び出し側で方向、イベント源、出力レベルの 3 選択を見えるようにします。

アップカウントタイマーでは、:cpp:enumerator:`MCPWM_TIMER_EVENT_EMPTY <mcpwm_timer_event_t::MCPWM_TIMER_EVENT_EMPTY>` がゼロ境界で、:cpp:enumerator:`MCPWM_TIMER_EVENT_FULL <mcpwm_timer_event_t::MCPWM_TIMER_EVENT_FULL>` がタイマーピークで発火します。アップカウントモードではピークが周期と一致するため、``FULL`` は周期境界に来ます。アップダウンモードではピークは ``period_ticks / 2`` なので、``FULL`` は周期中央に来ます。コンペア動作はコンパレーターの閾値を使います。最初の例は「周期をハイで開始し、カウントが 15 に達したらアクティブ部分を終える」意味です。タイマー範囲外のコンペア値はそのイベントを出しません。

すべての動作はタイマー方向を指定する必要があります。選択が目に見える差を与えるのは主にアップダウンモードです。アップカウントモードではカウンタは上向きにしか動かないため、:cpp:enumerator:`MCPWM_TIMER_DIRECTION_UP <mcpwm_timer_direction_t::MCPWM_TIMER_DIRECTION_UP>` 用に設定した動作が発火します。それでも明示的に書く必要があります。アップダウンモードでは両エッジが重要なら、:cpp:enumerator:`MCPWM_TIMER_DIRECTION_UP <mcpwm_timer_direction_t::MCPWM_TIMER_DIRECTION_UP>` と :cpp:enumerator:`MCPWM_TIMER_DIRECTION_DOWN <mcpwm_timer_direction_t::MCPWM_TIMER_DIRECTION_DOWN>` の両方用に動作を設定します。これが 1 コンパレーターを中心整列 PWM に変えます。

古典的な波形の例
================

以下の例は前節の最初の PWM 出力を土台に、同じタイマー、オペレーター、コンパレーターオブジェクトを再利用して他の一般的な波形を作ります。

アクティブ極性の反転
--------------------

一部のゲートドライバと LED はアクティブローです。ローアクティブのゲートドライバイネーブル、反転 LED 経路、既に反転したボードレベルインターフェースなどです。GPIO 反転を足す代わりに、周期境界でロー、コンパレーターでハイに設定します。

.. code-block:: c

    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_timer_event(
        generator, MCPWM_GEN_TIMER_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_UP, MCPWM_TIMER_EVENT_FULL, MCPWM_GEN_ACTION_LOW)));
    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(
        generator, MCPWM_GEN_COMPARE_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_UP, comparator, MCPWM_GEN_ACTION_HIGH)));

.. figure:: /../_static/mcpwm/single_edge_asym_active_low.svg
    :align: center
    :alt: Up-counting, active-low PWM. Change the actions, rather than the wiring, when the output polarity is part of the design.

    アップカウント、アクティブロー PWM。出力極性が設計の一部なら配線ではなく動作を変えます。

周期内へのパルス配置
--------------------

短いパルスを周期内の制御位置に置く必要があるとき（ADC サンプル窓、周辺機器トリガパルス、ラッチストローブ）— 2 コンペア値が開閉エッジを選びます。

.. code-block:: c

    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(
        generator, MCPWM_GEN_COMPARE_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_UP, comparator_a, MCPWM_GEN_ACTION_HIGH)));
    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(
        generator, MCPWM_GEN_COMPARE_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_UP, comparator_b, MCPWM_GEN_ACTION_LOW)));

.. figure:: /../_static/mcpwm/pulse_placement_asym.svg
    :align: center
    :alt: Pulse placement: the distance between the two compare values is the pulse width.

    パルス配置: 2 コンペア値の間隔がパルス幅です。

``comparator_a`` を ``comparator_b`` より小さくします。同じティックオフセットで両方を動かすと位置だけ変わり幅は変わりません。片方だけ動かすと幅が変わります。ハードウェアが両エッジを置くため、タイマーコールバックより精密です。

2 エッジ非対称 PWM
------------------

1 周期内で複数エッジを独立に置く必要があり、アクティブ区間を中心対称に保つ必要がないとき（特定の非対称インバータ変調やカスタムゲート駆動タイミングなど）— 2 ジェネレーターと 2 コンパレーターを使います。各ジェネレーターは 1 周期に 1 エッジを持ち、ハイ時間が周期境界にまたがります。

.. code-block:: c

    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(
        gen_a, MCPWM_GEN_COMPARE_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_UP, cmp_a, MCPWM_GEN_ACTION_HIGH)));
    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(
        gen_a, MCPWM_GEN_COMPARE_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_UP, cmp_b, MCPWM_GEN_ACTION_LOW)));
    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(
        gen_b, MCPWM_GEN_COMPARE_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_UP, cmp_a, MCPWM_GEN_ACTION_LOW)));
    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(
        gen_b, MCPWM_GEN_COMPARE_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_UP, cmp_b, MCPWM_GEN_ACTION_HIGH)));

.. figure:: /../_static/mcpwm/dual_edge_asym_active_low.svg
    :align: center
    :alt: Dual-edge asymmetric (edge-aligned) PWM: two generators produce complementary outputs with two edges per cycle.

    デュアルエッジ非対称（エッジ整列）PWM: 2 ジェネレーターが 1 周期 2 エッジの補完出力を生成します。

中心整列 PWM
------------

高調波動作を気にするモータ駆動、インバーター、パワー段は、より対称なスイッチングと低い高調波歪のため中心整列 PWM を好みます。タイマー作成時に ``MCPWM_TIMER_COUNT_MODE_UP_DOWN`` を選び、両方向で同じ閾値を使います。

.. code-block:: c

    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(
        generator, MCPWM_GEN_COMPARE_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_UP, comparator, MCPWM_GEN_ACTION_HIGH)));
    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(
        generator, MCPWM_GEN_COMPARE_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_DOWN, comparator, MCPWM_GEN_ACTION_LOW)));

.. figure:: /../_static/mcpwm/dual_edge_sym_active_low.svg
    :align: center
    :alt: Center-aligned PWM: the up-count and down-count actions create matching edges around the period center.

    中心整列 PWM: アップカウントとダウンカウント動作が周期中央付近に対応するエッジを作ります。

タイマーは各完全なアップダウン周期でピークに達しゼロに戻るため、周波数計算では両脚を考慮してください。反対動作の 2 番目ジェネレーターを足すと、補完的な *論理* 出力ができます。

.. figure:: /../_static/mcpwm/dual_edge_sym_complementary.svg
    :align: center
    :alt: Complementary generator actions have no dead time by themselves; do not connect them directly to a power stage.

    補完ジェネレーター動作だけではデッドタイムはありません。パワー段に直接接続しないでください。

.. warning::

    論理補完出力はまだ安全なハーフブリッジ出力ではありません。ハイサイドとローサイド素子に有限のターンオフ遅延があるなら、デッドタイムを足し、実ゲートピンで非重複を検証してください。

デューティ更新
==============

ジェネレーター動作ではなくコンパレータ閾値を設定してデューティを変えます。閾値はタイマーティック単位です。アップカウント・アクティブハイ波形では ``compare_value / period_ticks`` がデューティ比です。アプリが必要とする調整粒度を 1 ティックが満たすよう十分な分解能を選んでください。

.. code-block:: c

    mcpwm_comparator_set_compare_value(comparator, 25); // 50 %

強制レベル
==========

コンパレータ閾値を調整すると通常デューティが変わります。一時的に出力を奪い、すべてのイベント動作を無視して固定レベルを保持したいときは強制レベル API を使います。:func:`mcpwm_generator_set_force_level` は ``level`` と ``hold_on`` フラグを取ります。

- ``level`` （第 2 引数）は強制する生ジェネレーターレベルです。``0`` または ``1`` はすべてのイベント動作を上書きし、``-1`` は強制を解放してイベント動作に制御を戻します。
- ``hold_on`` （第 3 引数）は強制レベルの持続時間です。``true`` は別の呼び出しで解放するまで保持し、``false`` は次のイベント動作が上書きできます。

例えば ``mcpwm_generator_set_force_level(generator, 0, true)`` はすべてのイベント動作を上書きし、生ジェネレーターをローに保持します。強制はデッドタイムと GPIO 反転より前に作用するため、それらの機能使用時はオシロスコープで物理ピンレベルを確認してください。

強制レベルは電源投入チェック、一時的なフォルト後安全出力、モード遷移状態に有用です。適切な PWM 設定の長期代替ではありません。

ハーフブリッジには 2 番目ジェネレーターを足し、:ref:`dead-time module <mcpwm-dead-time>` を設定して重複しない補完出力を作ります。

.. _mcpwm-dead-time:

デッドタイムとハーフブリッジ駆動
==================================

デッドタイムは出力エッジを遅らせ、ハーフブリッジの両スイッチがオフの短い間隔を残します。トランジスタターンオフ遅延を補い、ショートスルーを防ぐ助けになります。パワー段接続前に設定し検証してください。

ハーフブリッジはハイサイドとローサイドスイッチでロードを DC バスから駆動します。両スイッチは通常 N チャネル MOSFET です。ローサイドソースはグランドにあり駆動は容易ですが、ハイサイドソースは出力と一緒に揺れるためゲートにはバス電圧より高い駆動電圧が必要です。MCPWM 出力は 3.3 V ロジックでゲートを直接駆動できません。例えば IRS2101 は別の低電圧ドライバ電源（VCC、通常 10〜20 V）を使い、COM は電源地に接続します。ブートストラップダイオードは VCC から VB へ、外部ブートストラップコンデンサは VB と VS の間です。VS は OUT スイッチノードに接続する必要があります。ハイサイド出力は HO、ローサイドは LO で、両方ともゲート抵抗経由で各 MOSFET ゲートを駆動します。VCC は高電圧 DC バスではありません。ローサイドオン中に規制ドライバ電源からブートストラップコンデンサを充電するブートストラップダイオードです。2 スイッチを同時にオンオフすると、まだターンオフ中の方が既にオンになった方と重なり、両方を通じてバスをグランドにショートします。デッドタイムは両方オフの隙間を挿入し、前のスイッチが完全オフしてから次をオンにします。

.. figure:: /../_static/mcpwm/half_bridge_dead_time.svg
    :align: center
    :alt: Half-bridge gate-driver circuit with bootstrap supply and dead-time comparison.

    ブートストラップ電源とデッドタイム比較のハーフブリッジゲートドライバ回路。

補完出力の作成
--------------

1 オペレーターに 2 ジェネレーターを作成します。ジェネレーター A を立ち上がり遅延付きで自分の出力に、続けて立ち下がり遅延と反転付きでジェネレーター B に渡します。

.. note::

    ジェネレーター A はオペレーターハンドルから割り当てられた最初のジェネレーター、ジェネレーター B は 2 番目です。

.. code-block:: c

    mcpwm_dead_time_config_t dead_time = { .posedge_delay_ticks = 2 };
    ESP_ERROR_CHECK(mcpwm_generator_set_dead_time(gen_a, gen_a, &dead_time));
    dead_time = (mcpwm_dead_time_config_t) {
        .negedge_delay_ticks = 2,
        .flags.invert_output = true,
    };
    ESP_ERROR_CHECK(mcpwm_generator_set_dead_time(gen_a, gen_b, &dead_time));

.. figure:: /../_static/mcpwm/deadtime_active_high_complementary.svg
    :align: center
    :alt: Complementary PWM with a dead-time interval between the switch transitions.

    スイッチ遷移間にデッドタイム区間がある補完 PWM。

経路とパラメータの理解
----------------------

:func:`mcpwm_generator_set_dead_time(in_generator, out_generator, config) <mcpwm_generator_set_dead_time>` はデッドタイムを小さな信号処理段として扱います。入出力に同じジェネレーターを渡すとその出力をその場で変更します。入力に ``gen_a``、出力に ``gen_b`` を渡すと B を A から導出し、補完例が 1 PWM 源を共有する方法です。

:cpp:member:`posedge_delay_ticks <mcpwm_dead_time_config_t::posedge_delay_ticks>` は立ち上がりエッジを、:cpp:member:`negedge_delay_ticks <mcpwm_dead_time_config_t::negedge_delay_ticks>` は立ち下がりエッジを遅らせます。ティックは接続タイマーの分解能を使うため、10 MHz で 2 ティックは 200 ns です。下図は基本効果を示します。``pwm_A`` の立ち上がりは ``RED`` （Rising Edge Delay）ティック遅れ、``pwm_B`` の立ち下がりは ``FED`` （Falling Edge Delay）ティック遅れます。スイッチとゲートドライバデータシートの最大ターンオフ遅延にマージンを足して開始し、トランジスタゲートで測定し、プロセス、温度、レイアウトがまだ十分なマージンを残すことを確認した後だけ短くしてください。両遅延をゼロにするとデッドタイム段をバイパスします。:cpp:member:`invert_output <mcpwm_dead_time_config_t::flags::invert_output>` はその段の後で極性を変えます。

.. figure:: /../_static/mcpwm/deadtime_active_high.svg
    :align: center
    :alt: Basic dead-time effect: rising edge delayed (RED) and falling edge delayed (FED) relative to the original.

    基本デッドタイム効果: 立ち上がり遅延（RED）と立ち下がり遅延（FED）が元波形に対して遅れます。

.. important::

    立ち上がりと立ち下がり遅延リソースのトポロジのため、意図した経路を宣言するには各ジェネレーターで :cpp:func:`mcpwm_generator_set_dead_time` を 1 回呼ぶことを推奨します。1 ジェネレーターだけ遅延が必要でも、他方の経路に意図せず影響しないよう、ゼロ遅延設定で他方ジェネレーターにも :cpp:func:`mcpwm_generator_set_dead_time` を呼んでください。例:

    .. code-block:: c

        mcpwm_dead_time_config_t dead_time = { .negedge_delay_ticks = 2 };
        ESP_ERROR_CHECK(mcpwm_generator_set_dead_time(gen_a, gen_a, &dead_time));
        dead_time.negedge_delay_ticks = 0;
        ESP_ERROR_CHECK(mcpwm_generator_set_dead_time(gen_b, gen_b, &dead_time));

オペレーターあたりのリソース制限
--------------------------------

ハードウェアはオペレーターあたり立ち上がり 1 つと立ち下がり 1 つの遅延リソースしかないため、同じ遅延タイプを両ジェネレーターに独立して割り当てないでください。次は立ち上がりリソースを 2 回要求して無効です。

.. code-block:: c

    mcpwm_dead_time_config_t rise_delay = { .posedge_delay_ticks = 10 };
    ESP_ERROR_CHECK(mcpwm_generator_set_dead_time(gen_a, gen_a, &rise_delay));
    // This second independent rising-edge delay cannot be allocated.
    ESP_ERROR_CHECK(mcpwm_generator_set_dead_time(gen_b, gen_b, &rise_delay));

立ち上がり遅延を A、立ち下がり遅延を B に割り当てられます。B に両遅延リソースを使い A がモジュールをバイパスすることもできます。最初のジェネレーターが両遅延リソースを使うと、他ジェネレーターはデッドタイムを使えません。

その他の出力パターン
--------------------

上の補完設定が通常のハーフブリッジの出発点です。出力反転を入れ替えれば非重複を保ちつつ両出力をアクティブローにできます。

.. figure:: /../_static/mcpwm/deadtime_active_low_complementary.svg
    :align: center
    :alt: Active-low complementary outputs. The timing resources are the same; only the post-dead-time polarity changes.

    アクティブロー補完出力。タイミングリソースは同じで、デッドタイム後の極性だけ変わります。

1 チャネルだけエッジ遅延が必要なときもデッドタイムは有用です。1 出力にゼロ遅延設定を渡してバイパスし、利用可能な遅延を他出力に適用します。

.. figure:: /../_static/mcpwm/deadtime_reda_bypassb.svg
    :align: center
    :alt: Delay A's rising edge while B bypasses dead time. This is not a complementary half bridge; it is an independent edge-placement tool.

    A の立ち上がりを遅らせ B はデッドタイムをバイパス。補完ハーフブリッジではなく独立したエッジ配置ツールです。

.. figure:: /../_static/mcpwm/deadtime_redb_fedb_bypassa.svg
    :align: center
    :alt: Bypass A and delay both edges of B, consuming both delay resources.

    A をバイパスし B の両エッジを遅延し、両遅延リソースを消費します。

単一エッジ遅延も個別に適用できます。次図は A をバイパスし B の立ち下がりだけ遅延し、FED リソースのみを使います。

.. figure:: /../_static/mcpwm/deadtime_fedb_bypassa.svg
    :align: center
    :alt: Apply only the falling-edge delay to B, leaving A unchanged. This uses one delay resource.

    B に立ち下がり遅延だけを適用し A は変更しません。1 遅延リソースを使用します。

出力が反転するとデッドタイム動作もそれに応じてずれます。次は基本遅延のアクティブロー版で、反転フラグが両出力の極性を遅延段の後で反転します。

.. figure:: /../_static/mcpwm/deadtime_active_low.svg
    :align: center
    :alt: Active-low dead time: same delay resources, but the output polarity is inverted after the delay stage.

    アクティブローデッドタイム: 同じ遅延リソースですが、遅延段の後で出力極性が反転します。

.. note::

    各エッジの位置を独立に動かす波形には、デッドタイムモジュールの代わりに 2 コンパレーターとジェネレーター動作を使ってください。要件が遅延エッジと極性制御に特化しているときはデッドタイムモジュールが適しています。

安全な境界での更新
------------------

変更したデッドタイム値を既知の境界でのみ有効にしたいときは、オペレーターの :cpp:member:`update_dead_time_on_tez <mcpwm_operator_config_t::flags::update_dead_time_on_tez>`、:cpp:member:`update_dead_time_on_tep <mcpwm_operator_config_t::flags::update_dead_time_on_tep>`、または :cpp:member:`update_dead_time_on_sync <mcpwm_operator_config_t::flags::update_dead_time_on_sync>` フラグを設定します。

.. note::

    両方の物理ゲートピンをプローブしてください。GPIO 反転、キャリア変調、ゲートドライバ極性はトランジスタで見えるものを変えます。複数段が信号を反転すると、2 回の反転で打ち消されソフトウェアでは正しく見えてハードウェアが予期しない動作をすることがあるため、常に実波形で検証してください。

その他のイベント源
==================

ジェネレーター動作は GPIO フォルトイベントや同期イベントにも直接反応できます。

.. list::

    - :cpp:func:`mcpwm_generator_set_action_on_fault_event()` — GPIO フォルトへの即時ハードウェア反応。オペレータートリガースロットは限られています。
    - :cpp:func:`mcpwm_generator_set_action_on_sync_event()` — 同期エッジでの遷移。各ジェネレーターに同期動作スロットが 1 つです。
    - :cpp:func:`mcpwm_generator_set_action_on_brake_event()` — オペレーター :ref:`brake <mcpwm-brake>` 中のジェネレーターごとの出力状態。ブレーキモードとタイマー方向ごとに設定します。完全な例は :ref:`Fault connection <mcpwm-brake-fault-connection>` を参照してください。

安全ポリシーと持続ブレーキには、オペレーター :ref:`brake mechanism <mcpwm-brake>` を優先してください。ジェネレーターフォルト動作は局所エッジレベル応答に最適です。ブレーキは出力段全体の安全状態と復帰動作を定義します。

API リファレンス
================

MCPWM ジェネレータードライバー関数
----------------------------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_gen.html>`_
