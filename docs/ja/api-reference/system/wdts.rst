ウォッチドッグ
==============

:link_to_translation:`en:[English]`

ウォッチドッグタイマーは、システムの動作を監視し、応答しなくなった場合にシステムを再起動してソフトウェアまたはハードウェアの障害から自動的に回復することを目的としています。

概要
--------

ESP-IDF は複数種類のウォッチドッグタイマーをサポートしています。

.. list::

    - 割り込みウォッチドッグタイマー（IWDT）
    - タスクウォッチドッグタイマー（TWDT）
    - RTC/LP ウォッチドッグタイマー（RTC_WDT/LP_WDT）
    :SOC_XT_WDT_SUPPORTED: - XTAL32K ウォッチドッグタイマー（Crystal 32K Watchdog Timer、すなわち XTWDT）

割り込みウォッチドッグタイマー（IWDT）は、ISR（割り込みサービスルーチン）が長時間ブロックされて実行されないことを防ぎ、実行中に ISR がスタックすることを防ぎます。

タスクウォッチドッグタイマー（TWDT）は、タスクが長時間 yield せずに実行されるケースを検出します。

RTC/LP ウォッチドッグタイマー（RTC_WDT）は、電源投入からユーザーの main 関数までの起動時間を追跡できます。パニック処理時や低電力ドメインでも使用できます。

各ウォッチドッグタイマーは `プロジェクト設定メニュー（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/kconfig/project-configuration-guide.html#project-configuration-menu>`_ で有効にできます。ただし TWDT は実行時にも有効にできます。

.. _app-hardware-watchdog-timers:

ハードウェアウォッチドッグタイマー
----------------------------------

チップには 2 グループのウォッチドッグタイマーがあります。

.. list::

    :not esp32c2: - メインシステムウォッチドッグタイマー（MWDT_WDT）- 割り込みウォッチドッグタイマー（IWDT）とタスクウォッチドッグタイマー（TWDT）で使用。
    :esp32c2: - メインシステムウォッチドッグタイマー（MWDT_WDT）- 割り込みウォッチドッグタイマー（IWDT）で使用。
    - RTC ウォッチドッグタイマー（RTC_WDT）- 電源投入からユーザーの main 関数までの起動時間を追跡（既定ではユーザーの main 関数の直前に RTC ウォッチドッグは無効化されます）。

ブートローダーでのウォッチドッグの利用方法は :ref:`bootloader-watchdog` セクションを参照してください。

アプリの動作を調整し、起動後も RTC ウォッチドッグを有効のままにできます。チップリセットを避けるには、アプリで明示的にウォッチドッグをリセット（給餌）するか無効にする必要があります。そのためには ``CONFIG_BOOTLOADER_WDT_DISABLE_IN_USER_CODE`` オプションを設定し、必要に応じてアプリを変更してから再コンパイルします。この場合、次の API を使用します。

.. list::

    - :cpp:func:`wdt_hal_disable`: :ref:`hw-abstraction-hal-layer-disable-rtc-wdt` を参照
    - :cpp:func:`wdt_hal_feed`: :ref:`hw-abstraction-hal-layer-feed-rtc-wdt` を参照
    :esp32 or esp32s2: - :cpp:func:`rtc_wdt_feed`
    :esp32 or esp32s2: - :cpp:func:`rtc_wdt_disable`

RTC_WDT が時間内にリセット／無効化されないと、チップは自動的にリセットされます。詳細は :ref:`RTC-Watchdog-Timeout` を参照してください。

シャットダウンハンドラーが 1 つ、または複数が合計で ``CONFIG_ESP_SYSTEM_SHUTDOWN_HANDLER_TIMEOUT_MS`` より長くブロックすると、RTC ウォッチドッグがチップをリセットし、リセット理由は ``ESP_RST_WDT`` になります。これには、ブロックするハンドラー（たとえば ``esp_wifi_stop`` 内）が含まれ、タスクウォッチドッグは再起動タスクがブロックされている間期限切れにならずアイドルタスクが給餌を続けるため、本来はチップをリセットしない場合があります。``CONFIG_ESP_SLEEP_ENABLE_RTC_WDT_IN_SLEEP`` を有効にしない限り、ライトスリープはこのウォッチドッグを一時停止します。``CONFIG_BOOTLOADER_WDT_DISABLE_IN_USER_CODE`` との関係は :doc:`その他システム API <misc_system_api>` を参照してください。

割り込みウォッチドッグタイマー（IWDT）
--------------------------------------

{IDF_TARGET_IWDT_TIMER_GROUP:default="Timer Group 1", esp32c2="Timer Group 0"}

IWDT の目的は、割り込みサービスルーチン（ISR）が長時間（IWDT タイムアウト期間）ブロックされて実行されないようにすることです。ISR がタイムリーに実行されないことは、ISR レイテンシの増加やタスク切り替えの妨げ（タスク切り替えは ISR から実行されるため）につながるため望ましくありません。ISR の実行を妨げる要因には次があります。

- 割り込みの無効化
- クリティカルセクション（割り込みも無効化）
- 同じ／より高い優先度の他の ISR が、同じ／より低い優先度の ISR の実行をブロック

IWDT は {IDF_TARGET_IWDT_TIMER_GROUP} の MWDT_WDT ウォッチドッグタイマーを基盤ハードウェアタイマーとして使用し、各 CPU の FreeRTOS tick 割り込みでウォッチドッグタイマーに給餌します。特定 CPU の tick 割り込みが IWDT タイムアウト期間内に実行されない場合、その CPU で ISR が実行されない何かがブロックしていることを示します（上記の理由を参照）。

IWDT がタイムアウトすると、既定のアクションはパニックハンドラーを呼び出し、パニック理由を ``Interrupt wdt timeout on CPU0`` または ``Interrupt wdt timeout on CPU1`` （該当する場合）として表示することです。パニックハンドラーの設定動作（``CONFIG_ESP_SYSTEM_PANIC`` を参照）に応じて、IWDT タイムアウトの原因をデバッグ（バックトレース、OpenOCD、gdbstub など）するか、単にチップをリセット（本番環境では好まれる場合あり）できます。

何らかの理由で IWDT タイムアウト後にパニックハンドラーが実行できない場合、IWDT には第 2 段階タイムアウトがあり、チップをハードリセット（システムリセット）します。

設定
^^^^^^^^^^^^^

- IWDT は ``CONFIG_ESP_INT_WDT`` オプションで既定で有効です。
- IWDT のタイムアウトは ``CONFIG_ESP_INT_WDT_TIMEOUT_MS`` オプションで設定します。

    .. list::

        :SOC_SPIRAM_SUPPORTED: - PSRAM サポートが有効な場合、大量の PSRAM にアクセスするクリティカルセクションや割り込みルーチンが状況によって完了に時間がかかるため、既定のタイムアウトは長くなります。
        - IWDT の設定タイムアウト時間は、常に 2 回の FreeRTOS tick の間隔の少なくとも 2 倍以上長くする必要があります。たとえば 2 回の FreeRTOS tick が 10 ms 間隔で発生する場合、IWDT タイムアウトは少なくとも 20 ms より長くする必要があります（``CONFIG_FREERTOS_HZ`` を参照）。

チューニング
^^^^^^^^^^^^

割り込みまたはクリティカルセクションがタイムアウト期間より長く実行されるため IWDT タイムアウトが発生する場合は、コードの書き直しを検討してください。

- クリティカルセクションは可能な限り短くします。クリティカルでないコード／計算はクリティカルセクションの外に置きます。
- 割り込みハンドラーも可能な限り少ない計算にします。キューなどを使って ISR からタスクへデータを渡し、計算をタスクへ延期できます。

クリティカルセクションや割り込みハンドラーが他のイベントの発生を待ってブロックしてはいけません。処理時間を減らすことが不可能または望ましくない場合は、``CONFIG_ESP_INT_WDT_TIMEOUT_MS`` 設定を増やすことができます。

.. _task-watchdog-timer:

タスクウォッチドッグタイマー（TWDT）
------------------------------------

タスクウォッチドッグタイマー（TWDT）は、特定のタスクが与えられたタイムアウト期間内に実行できることを監視するために使用します。既定では TWDT は各 CPU のアイドルタスクを監視しますが、任意のタスクを TWDT の監視対象に登録できます。各 CPU のアイドルタスクを監視することで、TWDT はタスクが長時間 yield せずに実行されるケースを検出できます。これは、周辺機能でスピンループする不適切なコード、または無限ループに陥ったタスクの指標になり得ます。

.. only:: not esp32c2

    TWDT は Timer Group 0 の MWDT_WDT ウォッチドッグタイマーを基盤に構築されています。タイムアウトが発生すると割り込みがトリガーされます。

.. only:: esp32c2

    {IDF_TARGET_NAME} には Timer Group が 1 つだけあり、割り込みウォッチドッグ（IWDT）で使用されます。したがってタスクウォッチドッグは ``esp_timer`` コンポーネントを基盤にソフトウェアタイマーとして実装されます。タイムアウトが発生すると割り込みがトリガーされ、``esp_timer`` のメインタスクに通知されます。後者が以前登録された TWDT コールバックを実行します。

ユーザーはユーザーコードで関数 ``esp_task_wdt_isr_user_handler`` を定義して、タイムアウトイベントを受け取り既定動作を拡張できます。


使用方法
^^^^^^^^

TWDT でタスクを監視するには次の関数を使用できます。

- :cpp:func:`esp_task_wdt_init` で TWDT を初期化し、アイドルタスクを購読します。
- :cpp:func:`esp_task_wdt_add` で他のタスクを TWDT に購読します。
- 購読後、タスクから :cpp:func:`esp_task_wdt_reset` を呼んで TWDT に給餌する必要があります。
- :cpp:func:`esp_task_wdt_delete()` で以前購読したタスクの購読を解除します。
- :cpp:func:`esp_task_wdt_deinit()` でアイドルタスクの購読を解除し TWDT を終了します。


アプリケーションがより細かい粒度で監視する必要がある場合（特定の関数／スタブ／コードパスが呼ばれることを保証するなど）、TWDT は ``users`` の購読を許可します。

- :cpp:func:`esp_task_wdt_add_user` で TWDT の任意のユーザーを購読します。この関数は追加されたユーザーへのユーザーハンドルを返します。
- TWDT タイムアウトを防ぐには、ユーザーハンドルを使って :cpp:func:`esp_task_wdt_reset_user` を呼ぶ必要があります。
- :cpp:func:`esp_task_wdt_delete_user` で TWDT の任意のユーザーの購読を解除します。

設定
^^^^^^^^^^^^^

TWDT の既定タイムアウト期間は設定項目 ``CONFIG_ESP_TASK_WDT_TIMEOUT_S`` で設定します。単一タスクが CPU を独占する時間（長い集計計算など、他タスクへ yield しない想定）以上に設定してください。実行時に :cpp:func:`esp_task_wdt_init` を呼び出してこのタイムアウトを変更することもできます。

.. note::

    大きなフラッシュ領域の消去は時間がかかり、タスクが連続実行され TWDT タイムアウトを引き起こすことがあります。次の 2 つの方法で回避できます。

    - menuconfig で ``CONFIG_ESP_TASK_WDT_TIMEOUT_S`` を増やしてウォッチドッグタイムアウトを長くします。
    - 大きなフラッシュ領域を消去する前に :cpp:func:`esp_task_wdt_init` を再度呼び出してウォッチドッグタイムアウトを延長します。

    詳細は英語版の `SPI フラッシュ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/index.html>`_ を参照してください。

TWDT 設定を制御する次の設定オプションは、すべて既定で有効です。

.. list::

    - ``CONFIG_ESP_TASK_WDT_EN`` - TWDT 機能を有効にします。このオプションが無効だと、実行時に初期化しても TWDT は使用できません。
    - ``CONFIG_ESP_TASK_WDT_INIT`` - 起動時に TWDT を自動初期化します。このオプションが無効でも、:cpp:func:`esp_task_wdt_init` で実行時に初期化できます。
    :not SOC_HP_CPU_HAS_MULTIPLE_CORES: - ``CONFIG_ESP_TASK_WDT_CHECK_IDLE_TASK_CPU0`` - 起動時にアイドルタスクを TWDT に購読します。このオプションが無効でも、:cpp:func:`esp_task_wdt_init` を再度呼ぶか、:cpp:func:`esp_task_wdt_add` で :cpp:func:`xTaskGetIdleTaskHandleForCore` で得たアイドルタスクハンドルを渡して購読できます。
    :SOC_HP_CPU_HAS_MULTIPLE_CORES: - ``CONFIG_ESP_TASK_WDT_CHECK_IDLE_TASK_CPU0`` - 起動時に CPU0 アイドルタスクを TWDT に購読します。このオプションが無効でも、:cpp:func:`esp_task_wdt_init` を再度呼ぶか、:cpp:func:`esp_task_wdt_add` で :cpp:func:`xTaskGetIdleTaskHandleForCore` で得たアイドルタスクハンドルを渡して購読できます。
    :SOC_HP_CPU_HAS_MULTIPLE_CORES: - ``CONFIG_ESP_TASK_WDT_CHECK_IDLE_TASK_CPU1`` - 起動時に CPU1 アイドルタスクを TWDT に購読します。


.. note::

    TWDT タイムアウト時の既定動作は、警告とバックトレースを出力してアプリの実行を続けることです。タイムアウトでパニックとシステムリセットを起こしたい場合は、``CONFIG_ESP_TASK_WDT_PANIC`` で設定できます。


.. only:: SOC_XT_WDT_SUPPORTED

    XTAL32K ウォッチドッグタイマー（XTWDT）
    ------------------------------

    {IDF_TARGET_NAME} のオプションのクロック入力の 1 つは、外部 32 kHz 水晶オシレータ（XTAL32K）で、各種サブシステム（RTC など）のクロックソース（``XTAL32K_CLK``）として使用されます。

    XTWDT は XTAL32K が正しく動作していることを確認する専用ウォッチドッグタイマーです。``XTAL32K_CLK`` が ``RTC_SLOW_CLK`` のクロックソースとして動作し、発振を止めると、XTWDT が検出して割り込みを生成します。また、精度は劣りますが内部オシレータへ ``RTC_SLOW_CLK`` ソースを自動切り替えする機能も提供します。

    バックアップクロックへの切り替えはハードウェアで行われるため、ディープスリープ中にも発生できます。つまり、チップがディープスリープ中に ``XTAL32K_CLK`` が停止しても、タイマー満了を待つ予定どおりウェイクアップできます。

    ``XTAL32K_CLK`` が再び正常に動作し始めたら、``esp_xt_wdt_restore_clk`` を呼んでこのクロックソースに戻し、ウォッチドッグタイマーを再有効化できます。

    設定
    """""""""""""

    - 外部 32 KHz 水晶またはオシレータを選択した場合（``CONFIG_RTC_CLK_SRC``）、XTWDT は ``CONFIG_ESP_XT_WDT`` 設定オプションで有効にできます。
    - タイムアウトは ``CONFIG_ESP_XT_WDT_TIMEOUT`` オプションで設定します。
    - 自動バックアップクロック機能は ref:`CONFIG_ESP_XT_WDT_BACKUP_CLK_ENABLE` 設定オプションで有効にします。

タイムアウト段階
----------------

ESP-IDF のハードウェアウォッチドッグタイマーには 4 つのタイムアウト段階があります。前の段階で設定されたタイムアウト時間内に WDT に給餌されないと、次の段階がトリガーされます。各段階は、タイムアウト後に次のいずれかのアクションを取るよう設定できます。

- 割り込みをトリガーします。段階が満了すると割り込みがトリガーされます。
- CPU コアをリセットします。段階が満了すると指定 CPU コアがリセットされます。
- メインシステムをリセットします。段階が満了すると CPU とすべての周辺機能を含むメインシステムがリセットされます。メインシステムには CPU とすべての周辺機能が含まれ、RTC は例外でリセットされません。
- メインシステムと RTC をリセットします。段階が満了するとメインシステムと RTC の両方がリセットされます。このアクションは RTC_WDT でのみ利用できます。
- 無効。この段階はシステムに影響しません。

典型的な段階設定は、初期段階で割り込みアクションを置き、後段で最終的なシステムリセットへ段階的に処理することです。

段階は :cpp:func:`wdt_hal_config_stage` （または同等の API）で設定し、アプリケーションの動作に合わせて段階ごとのアクションを選択します。

JTAG とウォッチドッグ
---------------------

OpenOCD でデバッグしているとき、ブレークポイントに到達するたびに CPU は停止します。しかしブレークポイントでウォッチドッグタイマーが動き続けると、最終的にリセットがトリガーされデバッグが困難になります。したがって OpenOCD は各ブレークポイントで割り込みウォッチドッグとタスクウォッチドッグの両方のハードウェアタイマーを無効にします。さらに、ブレークポイントを離れても再び有効にしません。つまり、割り込みウォッチドッグとタスクウォッチドッグの機能は実質的に無効になります。{IDF_TARGET_NAME} が JTAG 経由で OpenOCD に接続されている間は、どちらのウォッチドッグからも警告やパニックは生成されません。

WDT トリガー時の一般的なエラーログと考えられる解決策
------------------------------------------------------------

- ``Guru Meditation Error: Core  0 panic'ed (Interrupt wdt timeout on CPU0).`` の後にバックトレース: 割り込みウォッチドッグタイマー（IWDT）が CPU 0 で割り込みが設定されたタイムアウトより長くブロックされていることを検出したことを示します。長時間実行される ISR やクリティカルセクションを短くするか、IWDT タイムアウトを延長して修正できます。
- ``Task watchdog got triggered. The following tasks/users did not reset the watchdog in time: - IDLE0 (CPU 0), Tasks currently running: CPU 0: main, CPU 1: IDLE1`` : タスクウォッチドッグタイマー（TWDT）が 1 つ以上のタスクが設定タイムアウト内に yield せず、アイドルタスクが TWDT に間に合わず給餌できなかったことを検出したことを示します。タスクが適切に yield するよう保証する、長時間タスクを短くする、TWDT タイムアウトを延長する、または :cpp:func:`esp_task_wdt_add`、:cpp:func:`esp_task_wdt_add_user`、:cpp:func:`esp_task_wdt_reset_user` でどのタスクのどのコードパスが最も時間がかかるか特定して修正できます。
- ``CONFIG_BOOTLOADER_WDT_DISABLE_IN_USER_CODE`` が有効で WDT タイムアウトを引き起こす: ユーザーコードから RTC WDT に十分な頻度で給餌されていることを確認してください。
- 起動中の WDT リセット: 有効なセカンドステージブートローダーが正しくフラッシュされていること、外部フラッシュとの通信問題がないことを確認してください。
- 動作中の WDT リセット: いつ発生するか特定してください。パニック、再起動、ライトスリープの入出時ですか？これらのシステム動作中に発生する場合、ESP-IDF 内部の問題を示す可能性があります。

アプリケーション例
--------------------

- :example:`system/task_watchdog` は、タスクウォッチドッグの初期化、タスクとユーザーの購読・購読解除、タスクとユーザーによるリセット（給餌）を示します。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/wdts.html>`_
