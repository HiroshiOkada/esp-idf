======================
MCPWM 高度なトピック
======================

:link_to_translation:`en:[English]`

.. contents::
    :local:
    :depth: 2

分解能と共有クロック
====================

``resolution_hz`` はタイマーティックレートです。1 ティックは ``1 / resolution_hz`` 秒です。MCPWM は選んだ源クロックから分周器を選びます。要求レートが割り切れる場合はそれを優先します。そうでなければドライバーはグループクロックを可能な限り高く保ち、最も近い達成可能なサブモジュールレートを選びます。

グループ分周器は共有です。キャプチャクロックがグループから来るターゲットでは、PWM とキャプチャタイマーもそれを共有します。複数オブジェクトが異なる分解能を必要とするときは、任意に混ぜず単調な 1 順序（すべて高→低または低→高）で割り当ててください。

下のクロックツリーは単一源クロックの分岐を示します。グループ分周器はグループ全体で一度固定され、各タイマーはその上に自分のプリスケーラだけを得ます。

.. mermaid::

    flowchart LR
        src["Source clock<br/>(e.g. 80 MHz)"]:::src -->|"÷ group prescale<br/>shared by the group"| grp["Group clock<br/>(e.g. 40 MHz)"]:::grp
        grp -->|"÷ timer prescale"| pwm["PWM timer<br/>resolution_hz = 10 MHz"]:::mod
        grp -->|"÷ capture prescale"| cap["Capture timer<br/>resolution_hz = 20 MHz"]:::mod
        classDef src fill:#fef3c7,stroke:#d97706,color:#78350f
        classDef grp fill:#dbeafe,stroke:#2563eb,color:#172554
        classDef mod fill:#dcfce7,stroke:#16a34a,color:#14532d

グループプリスケールは共有のため、すべてのタイマーに対して一度選ばれます。後から異なる分解能を要求しても固定分周器は動かせないため、ドライバーはグループクロックを可能な限り高く保ち、新しいサブモジュールには最も近い達成可能なプリスケールを選びます。

電源管理とスリープ
==================

電源管理が有効なとき、:cpp:func:`mcpwm_timer_enable()` と :cpp:func:`mcpwm_capture_timer_enable()` は :cpp:enumerator:`esp_pm_lock_type_t::ESP_PM_NO_LIGHT_SLEEP` ロックを保持し、タイマーが安定したクロック周波数を保ちます。:cpp:func:`mcpwm_timer_disable()` または :cpp:func:`mcpwm_capture_timer_disable()` でロックを解放します。

タイマー設定とキャプチャタイマー設定の両方に :cpp:member:`allow_pd <mcpwm_timer_config_t::flags::allow_pd>` フィールドがあります（後者は :cpp:type:`mcpwm_capture_timer_config_t` 内）。アプリケーションがスリープ中の MCPWM 電源ドメインの電源断を許すなら設定します。ドライバーはレジスタを保存・復元し、RAM の代償を払います。能力はターゲット依存です。

ISR とタスクの安全性
====================

タイマー、コンパレーター、フォルト、オペレーターブレーキ、キャプチャのコールバックは ISR コンテキストで実行されます。非ブロックに保ち、ISR セーフな RTOS 呼び出しのみ使ってください。グループで最初に登録されたコールバックが共有割り込み優先度を固定します。そのグループの後続イベント利用者はすべて同じ優先度にしてください。

:cpp:func:`mcpwm_new_timer()` などのファクトリ関数はスレッドセーフです。:cpp:func:`mcpwm_timer_set_period()` と :cpp:func:`mcpwm_comparator_set_compare_value()` は ISR コンテキストから実行できます。他の制御 API は一般にスレッドセーフではありません。同一オブジェクトに複数タスクからアクセスするなら直列化してください。

キャッシュセーフなリアルタイム動作
==================================

通常、キャッシュが無効な間（フラッシュ操作中等）は MCPWM 割り込みは遅延されます。コールバックを動かし続ける必要があるときは ``CONFIG_MCPWM_ISR_CACHE_SAFE`` を有効にします。ISR 必須コードを IRAM に、オブジェクトを DRAM に置き、内部 RAM 使用量が増えます。

.. note::

    このオプション有効時も MCPWM 割り込みは即座に発火し、キャッシュ無効中でも遅延されません。ただし割り込み経路上のすべての関数 — 登録コールバックとその呼び出し先を含む — は IRAM に置く必要があります。キャッシュオフでは CPU はフラッシュから命令を取れないため、フラッシュに残る関数を呼ぶと CPU がクラッシュします。オプションが IRAM に移すのはドライバー自身の ISR コードだけです。コールバックとその呼び出し先は明示的に IRAM に置いてください（例: ``IRAM_ATTR``）。

``CONFIG_MCPWM_CTRL_FUNC_IN_IRAM`` を追加すると :cpp:func:`mcpwm_timer_set_period()` と :cpp:func:`mcpwm_comparator_set_compare_value()` も IRAM に置かれ、キャッシュオフ中もそれらの呼び出しが動きます。例えばフラッシュ書き込みルーチン内のようなキャッシュ無効コンテキストから PWM 周期やデューティを再調整でき、キャッシュ再び有効になるのを待つ必要がありません。

Kconfig オプション
==================

.. list::

    - キャッシュセーフ割り込み（``CONFIG_MCPWM_ISR_CACHE_SAFE``）はキャッシュセーフ割り込みを有効にします。
    - 選択制御関数の IRAM 配置（``CONFIG_MCPWM_CTRL_FUNC_IN_IRAM``）は選んだ制御関数を IRAM に移します。
    - MCPWM デバッグログ（``CONFIG_MCPWM_ENABLE_DEBUG_LOG``）はグローバルログ設定を無視して MCPWM ドライバーにデバッグログのコンパイルと出力を強制し、ドライバーだけのランタイムログレベルを verbose に上げます。他モジュールは影響を受けません。代償はファームウェアサイズの増加です。
