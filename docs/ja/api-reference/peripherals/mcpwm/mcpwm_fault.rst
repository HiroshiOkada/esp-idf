==================================================
MCPWM フォルト: 保護信号を MCPWM に取り込む
==================================================

:link_to_translation:`en:[English]`

.. contents::
    :local:
    :depth: 2

フォルトオブジェクトは異常状態を表します。GPIO フォルトは過電流コンパレーターなどのハードウェア信号用です。ソフトウェアフォルトはアプリケーションロジックが同じ保護経路をトリガーできます。オブジェクトはオペレーター :ref:`brake <mcpwm-brake>` と組み合わせ、出力応答を定義します。

フォルト経路の目的は、保護がソフトウェアのポーリングやタスクスケジューリングにできるだけ依存しないようにすることです。モータ駆動や電力変換では、過電流、インターロック、緊急停止は通常、ハードウェアが先に安全な出力状態を強制し、その後ソフトウェアが記録と復帰を決めます。

アクティブロー GPIO フォルトの作成
==================================

消費するオペレーターと同じグループでフォルトを作成します。ピンの電気的プル設定は別の GPIO 設定です。パワー段を始める前に非アクティブレベルを明確にしてください。MCPWM ドライバーは GPIO フォルトピンに内部プル抵抗を有効にしません。フォルト信号が非アクティブ状態でピンを駆動しない場合は、:cpp:func:`gpio_set_pull_mode()` でプル方向を自分で設定してください。

.. code-block:: c

    mcpwm_fault_handle_t fault = NULL;
    mcpwm_gpio_fault_config_t fault_config = {
        .group_id = 0,
        .gpio_num = 4,
        .flags.active_level = 0,
    };
    ESP_ERROR_CHECK(mcpwm_new_gpio_fault(&fault_config, &fault));

GPIO フォルト設定で考慮するフィールドがいくつかあります。

.. list::

    - :cpp:member:`group_id <mcpwm_gpio_fault_config_t::group_id>` — フォルトが属する MCPWM グループです。フォルトを消費するオペレーターのグループと一致させる必要があります。
    - :cpp:member:`gpio_num <mcpwm_gpio_fault_config_t::gpio_num>` — フォルト信号を載せる GPIO です。
    - :cpp:member:`active_level <mcpwm_gpio_fault_config_t::flags::active_level>` — アクティブとみなすレベルです。例は ``0`` なのでフォルトはアクティブローです。何もフォルトをアサートしないとき、ピンのプル方向で非アクティブ（ハイ）を保つ必要があります。ドライバーはパッドのプル設定に触れないため、適宜 :cpp:func:`gpio_set_pull_mode()` でプルアップ／プルダウンを選んでください。
    - :cpp:member:`intr_priority <mcpwm_gpio_fault_config_t::intr_priority>` — フォルトイベントコールバックの割り込み優先度です。未設定（``0``）ならドライバーが低優先度を選びます。

ソフトウェアフォルトの作成
==========================

アプリケーションが検出した条件には、GPIO フォルトピンを配線する代わりに :cpp:func:`mcpwm_new_soft_fault()` で作成し、条件発生時に :cpp:func:`mcpwm_soft_fault_activate()` を呼びます。アクティベーションは 1 回のフォルトイベントです。出力ポリシーは依然としてオペレーター :ref:`brake <mcpwm-brake>` 機構で設定されます。

.. note::

    アクティベート前に :cpp:func:`mcpwm_operator_set_brake_on_fault()` でソフトフォルトをオペレーターにバインドしてください。ドライバーは :cpp:func:`mcpwm_new_soft_fault()` の時点ではソフトフォルトをオペレーターに付けません。オペレーター関連とブレーキモードはバインド呼び出しで設定され、ソフトフォルトは 1 オペレーターにのみバインドできます。バインド前に :cpp:func:`mcpwm_soft_fault_activate()` を呼ぶのは未定義動作です。

ジェネレーター動作のフォルトトリガ
==================================

GPIO フォルトは :cpp:func:`mcpwm_generator_set_action_on_fault_event()` 経由でジェネレーター動作を直接トリガーすることもできます。これは局所的なエッジレベル応答です。フォルトエッジで出力は変わりますが、安全状態はラッチしません。持続的ブレーキと復帰には、オペレーター :ref:`brake mechanism <mcpwm-brake>` を使ってください。

.. list-table::
    :header-rows: 1
    :widths: 22 34 28

    * - 機構
      - 動作
      - 適した用途
    * - ジェネレーターフォルト動作
      - フォルトエッジで 1 出力を即座に変更
      - 単一出力への局所高速反応
    * - オペレーターブレーキ
      - 安全状態、ラッチ、リカバリポリシーを定義
      - パワー段の主保護経路

フォルトイベントコールバック
============================

:cpp:member:`on_fault_enter <mcpwm_fault_event_callbacks_t::on_fault_enter>` と :cpp:member:`on_fault_exit <mcpwm_fault_event_callbacks_t::on_fault_exit>` コールバックは GPIO フォルト遷移を報告します。GPIO フォルトにのみ利用可能です。ドライバーはソフトフォルトへの登録を拒否します。ソフトフォルトはハードウェアで即座にブレーキし、コールバックはありません。コールバックは ISR コンテキストで実行されます。イベントにタイムスタンプを付けるか ISR セーフなプリミティブでタスクに通知し、記録と復帰の判断はタスクで行ってください。

.. code-block:: c

    mcpwm_fault_event_callbacks_t cbs = {
        .on_fault_enter = my_fault_enter_cb,
        .on_fault_exit = my_fault_exit_cb,
    };
    ESP_ERROR_CHECK(mcpwm_fault_register_event_callbacks(fault, &cbs, NULL));

API リファレンス
================

MCPWM フォルトドライバー関数
----------------------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/mcpwm/mcpwm_fault.html>`_
