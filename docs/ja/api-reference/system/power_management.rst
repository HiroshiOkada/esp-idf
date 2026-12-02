電源管理
================

:link_to_translation:`en:[English]`

概要
--------

ESP-IDF に含まれる電源管理アルゴリズムは、アプリケーションコンポーネントの要件を満たしつつ、可能な限り小さな消費電力でアプリケーションを動かすため、Advanced Peripheral Bus（APB）周波数、CPU 周波数を調整し、チップをライトスリープモードに入れることができます。

アプリケーションコンポーネントは、電源管理ロックを作成して取得することで要件を表明できます。

例:

- APB からクロック供給される周辺機能のドライバーは、周辺機能使用中は APB 周波数をサポートされる最大値に設定するよう要求できます。
- RTOS は、実行準備が整ったタスクがある間、CPU を設定された最高周波数で動作するよう要求できます。
- 周辺機能ドライバーは割り込みを有効にする必要がある場合があり、その場合はライトスリープの無効化を要求する必要があります。

APB または CPU 周波数の引き上げやライトスリープの無効化は消費電流を増やすため、コンポーネントによる電源管理ロックの使用は最小限に留めてください。

設定
-------------

電源管理はコンパイル時に ``CONFIG_PM_ENABLE`` オプションで有効にできます。

電源管理機能を有効にすると、割り込みレイテンシが増加するコストがかかります。追加レイテンシは CPU 周波数、シングル／デュアルコアモード、周波数切り替えの要否など複数の要因に依存します。最小の追加レイテンシは 0.2 μs（CPU 周波数 240 MHz で周波数スケーリングが無効の場合）です。最大の追加レイテンシは 40 μs（周波数スケーリングが有効で、割り込み入り時に 40 MHz から 80 MHz へ切り替わる場合）です。

動的周波数スケーリング（DFS）と自動ライトスリープは、:cpp:func:`esp_pm_configure` を呼び出すことでアプリケーションで有効にできます。引数は周波数スケーリング設定を定義する構造体 :cpp:class:`esp_pm_config_t` です。この構造体では次の 3 フィールドを初期化する必要があります。

.. list::

    - ``max_freq_mhz``: 最大 CPU 周波数（MHz）。つまり ``ESP_PM_CPU_FREQ_MAX`` ロック取得時に使用する周波数です。通常は既定の CPU 周波数に設定します。

    :esp32 or esp32s2: - ``min_freq_mhz``: 最小 CPU 周波数（MHz）。電源管理ロックを保持していないときに使用する周波数を示します。1 MHz の REF_TICK 既定クロックを生成するには 10 MHz が最小周波数であることに注意してください。

    :not esp32 and not esp32s2: - ``min_freq_mhz``: 最小 CPU 周波数（MHz）。電源管理ロックを保持していないときに使用する周波数を示します。

    - ``light_sleep_enable``: ロックが取得されていないときにシステムが自動的にライトスリープに入るかどうか（``true``/``false``）。


  または、menuconfig で ``CONFIG_PM_DFS_INIT_AUTO`` オプションを有効にすると、最大 CPU 周波数は ``CONFIG_ESP_DEFAULT_CPU_FREQ_MHZ`` 設定で決まり、最小 CPU 周波数は XTAL 周波数に固定されます。

.. note::

  自動ライトスリープは FreeRTOS の Tickless Idle 機能に基づいています。``CONFIG_FREERTOS_USE_TICKLESS_IDLE`` オプションが menuconfig で有効でない状態で自動ライトスリープを要求すると、:cpp:func:`esp_pm_configure` はエラー ``ESP_ERR_NOT_SUPPORTED`` を返します。

.. note::

  ライトスリープでは周辺機能のクロックがゲートされ、割り込み（GPIO および内部周辺機能から）は生成されません。:doc:`sleep_modes` ドキュメントで説明するウェイクアップソースを使って、ライトスリープ状態からウェイクアップできます。

.. warning::

  自動ライトスリープはタイマーウェイクアップを使って実装されています。タイマーウェイクアップソースは手動で設定しないでください。

.. only:: SOC_PM_SUPPORT_EXT0_WAKEUP and SOC_PM_SUPPORT_EXT1_WAKEUP

  たとえば EXT0 および EXT1 ウェイクアップソースを使って GPIO 経由でチップをウェイクアップできます。

.. only:: SOC_PM_SUPPORT_EXT1_WAKEUP and not SOC_PM_SUPPORT_EXT0_WAKEUP

  たとえば EXT1 ウェイクアップソースを使って GPIO 経由でチップをウェイクアップできます。


電源管理ロック
----------------------

{IDF_TARGET_MAX_CPU_FREQ: default="Not updated yet", esp32="80 MHz, 160 MHz, or 240 MHz", esp32s2="80 MHz, 160 MHz, or 240 MHz", esp32s3="80 MHz, 160 MHz, or 240 MHz", esp32c2="80 MHz or 120 MHz", esp32c3="80 MHz or 160 MHz", esp32c6="80 MHz or 160 MHz", esp32p4="360 MHz", esp32c5="80 MHz, 160 MHz or 240 MHz", esp32c61="80 MHz or 160 MHz", esp32h4="48 MHz, 64 MHz, or 96 MHz", esp32s31="240 MHz or 320 MHz"}
{IDF_TARGET_MAX_APB_FREQ: default="80 MHz", esp32c2="40 MHz", esp32c5="40 MHz", esp32c6="40 MHz", esp32c61="40 MHz", esp32h2="32 MHz", esp32h21="32 MHz", esp32h4="32 MHz", esp32p4="90 MHz", esp32s31="53.3 MHz"}

アプリケーションはロックを取得／解放して電源管理アルゴリズムを制御できます。アプリケーションがロックを取得すると、以下で説明するように電源管理アルゴリズムの動作が制限されます。ロックが解放されると、その制限は解除されます。

電源管理ロックには取得／解放のカウンタがあります。同じ回数取得されたロックは、関連する制限を解除するために同じ回数解放する必要があります。

{IDF_TARGET_NAME} は、下表で説明する 3 種類のロックをサポートします。

.. list-table::
  :header-rows: 1
  :widths: 25 60

  * - ロック
    - 説明
  * - ``ESP_PM_CPU_FREQ_MAX``
    - CPU 周波数を :cpp:func:`esp_pm_configure` で設定した最大値にするよう要求します。{IDF_TARGET_NAME} では、この値は {IDF_TARGET_MAX_CPU_FREQ} に設定できます。
  * - ``ESP_PM_APB_FREQ_MAX``
    - APB 周波数をサポートされる最大値にするよう要求します。{IDF_TARGET_NAME} では {IDF_TARGET_MAX_APB_FREQ} です。
  * - ``ESP_PM_NO_LIGHT_SLEEP``
    - ライトスリープへの自動切り替えを無効にします。

{IDF_TARGET_NAME} 電源管理アルゴリズム
---------------------------------------

動的周波数スケーリングが有効な場合の CPU および APB 周波数の切り替えは下表に示します。最大 CPU 周波数は :cpp:func:`esp_pm_configure` または ``CONFIG_ESP_DEFAULT_CPU_FREQ_MHZ`` で指定できます。

.. include:: inc/power_management_{IDF_TARGET_PATH_NAME}.rst

いずれのロックも取得されておらず、:cpp:func:`esp_pm_configure` の呼び出しでライトスリープが有効な場合、システムはライトスリープモードに入ります。ライトスリープの継続時間は次によって決まります。

- 有限タイムアウトでブロックされた FreeRTOS タスク
- :doc:`高分解能タイマー <esp_timer>` API で登録されたタイマー

ライトスリープの継続時間は、最も近いイベント（タスクのブロック解除またはタイマー満了）の前にチップがウェイクアップするよう選ばれます。

不要なウェイクアップを避けるには、``esp_timer`` を ``skip_unhandled_events`` オプション ``true`` で初期化することを検討してください。このフラグを持つタイマーはシステムをウェイクアップせず、消費電力の低減に役立ちます。

自動ライトスリープの時間補償機構
-------------------------------------------------

ESP-IDF は自動ライトスリープに予測的な時間補償機構を使用します。システムは各ライトスリープサイクルの後に実際のウェイクアップオーバーヘッドを測定し、次のスリープサイクルのウェイクアップオーバーヘッドの予測に使います。

システムは次に予定されたイベントに基づいてスリープ時間を計算し、予測されたウェイクアップオーバーヘッド（前サイクルから）を差し引いてウェイクアップタイマーを設定します。ウェイクアップ後、スリープ中は FreeRTOS の systick 割り込みが停止するため、スリープ中に経過した tick を補償して FreeRTOS の tick カウント精度を保つために :cpp:func:`vTaskStepTick()` を呼ぶ必要があります。同時に実際のオーバーヘッドを測定して次の予測用に保存し、システム動作に適応するフィードバックループを形成します。

ただし、キャッシュミス、CPU 周波数変更、フラッシュレイテンシの変動、ハードウェア状態の復元時間などにより、実際のオーバーヘッドは変動します。実際のオーバーヘッドが予測を超えると、実際のスリープ時間が期待値を超え、:cpp:func:`vTaskStepTick()` に過大な tick 補償値が渡され、アサーション失敗を引き起こすことがあります。

``CONFIG_PM_LIGHTSLEEP_TICK_OVERFLOW_PROTECTION`` オプションは、ウェイクアップオーバーヘッドが予測を超えたときのアサーション失敗を防ぐ安全機構を提供します。有効にすると、システムは tick 補償値を制限してオーバーフローを防ぎます。

有効時のオーバースリープの扱いは次のとおりです。

- オーバースリープが許容範囲内（``CONFIG_PM_LIGHTSLEEP_TICK_OVERFLOW_TOLERANCE`` で設定、既定: 2 tick）の場合、システムは ``slept_ticks`` を ``xExpectedIdleTime`` に静かに制限し、アサーション失敗を防ぎます。
- オーバースリープが許容範囲を超える場合（バグを示す可能性あり）、システムは tick を制限せず、エラーメッセージをログ出力し、アサーション失敗が発生します。
- まれなエッジケースでは tick を失い、FreeRTOS の tick カウント（``xTickCount``）が実時間（``esp_timer``）より遅れることがあります。:cpp:func:`vTaskDelay()` を使うタスクは想定よりわずかに長い遅延を経験し、FreeRTOS ソフトウェアタイマーの精度が低下することがあります。

無効時（既定）では、システムはより正確な tick 補償を提供し、時間に敏感なアプリケーションの精度を高めます。エッジケースでウェイクアップオーバーヘッドの見積もりが不十分でライトスリープのオーバースリープが起きると、アサーション失敗とシステムクラッシュが発生することがあります。

tick 精度を保つため、既定ではこのオプションは無効のままにすることを推奨します。:cpp:func:`vTaskStepTick()` に関連するアサーション失敗が発生し、RTOS の tick 時間と実時間のわずかなずれを許容できる場合にのみ有効にしてください。

デバッグとプロファイリング
--------------------------

電源管理サブシステムは、アプリケーションでの電源管理ロック使用のデバッグとプロファイリングに役立つ次の関数を提供します。

- :cpp:func:`esp_pm_dump_locks` - 現在作成されているすべてのロックの一覧を指定ストリームにダンプし、型、名前、現在の取得状態を表示します。
- :cpp:func:`esp_pm_get_lock_stats_all` - 作成されたロック数と現在取得されている数を含む、すべての PM ロックタイプの統計を取得します。
- :cpp:func:`esp_pm_lock_get_stats` - 特定のロックインスタンスの詳細統計（取得回数、プロファイリング有効時は保持時間合計など）を取得します。

これらの関数は特に次の用途に有用です。

1. 取得されたまま解放されないロック（リーク）の特定
2. 省電力を妨げているコンポーネントの把握
3. ロック使用パターンの分析による消費電力の最適化
4. アプリケーションでのロック管理に関する問題のデバッグ

個別ロックのタイミング情報（プロファイリング機能）を有効にするには、menuconfig で ``CONFIG_PM_PROFILING`` オプションを有効にしてください。

アプリケーション例
-------------------

:example:`lowpower/power_management` 例は、動的周波数スケーリング、自動ライトスリープ、電源管理ロックを示します。

動的周波数スケーリングと周辺機能ドライバー
------------------------------------------------

DFS が有効な場合、APB 周波数は 1 つの RTOS tick 内で複数回変わることがあります。APB 周波数の変更は一部の周辺機能の動作に影響しませんが、問題が起きる周辺機能もあります。たとえば Timer Group 周辺機能のタイマーはカウントを続けますが、カウント速度は APB 周波数に比例して変わります。

``REF_TICK``、``XTAL``、``RC_FAST`` （すなわち ``RTC_8M``）などの周辺機能クロックソースの周波数は APB 周波数の影響を受けません。したがって DFS 中も周辺機能の動作を一貫させるには、これらのクロックのいずれかを周辺機能のクロックソースとして選ぶことを推奨します。より具体的なガイダンスは、各周辺機能の「API リファレンス > 周辺機能 API」ページの「Power Management」セクションを参照してください。

電源管理ロックをサポートする一般的なドライバーを以下に示します。ロックの種類はターゲット、選択したクロックソース、ドライバー設定に依存します。詳細は各周辺機能 API リファレンスの「Power Management」セクションを参照してください。

.. list::

    :SOC_GPSPI_SUPPORTED: - **SPI master**: 各トランザクション中。
    :SOC_I2C_SUPPORTED: - **I2C**: 各トランザクション中。
    :SOC_SDMMC_HOST_SUPPORTED: - **SDMMC**: 各トランザクション中。
    :SOC_I2S_SUPPORTED: - **I2S**: :cpp:func:`i2s_channel_enable` から :cpp:func:`i2s_channel_disable` の呼び出しの間。
    :SOC_GPSPI_SUPPORTED: - **SPI slave**: 初期化から終了まで。
    :SOC_SPI_SUPPORT_SLAVE_HD_VER2: - **SPI slave HD**: 初期化から終了まで。
    :SOC_GPTIMER_SUPPORTED: - **GPTimer**: :cpp:func:`gptimer_enable` から :cpp:func:`gptimer_disable` の呼び出しの間。
    :SOC_EMAC_SUPPORTED: - **Ethernet**: :cpp:func:`esp_eth_driver_install` から :cpp:func:`esp_eth_driver_uninstall` の呼び出しの間。
    :SOC_WIFI_SUPPORTED: - **WiFi**: モデムがアクティブな間。WiFi Modem-sleep が有効な場合、ラジオが無効な間はロックが動的に解放されます。
    :SOC_TWAI_SUPPORTED: - **TWAI**: レガシードライバー使用時は :cpp:func:`twai_driver_install` から :cpp:func:`twai_driver_uninstall` まで、新ドライバー使用時は :cpp:func:`twai_node_enable` から :cpp:func:`twai_node_disable` の間。
    :SOC_BT_SUPPORTED and esp32: - **Bluetooth**: コントローラーが有効な間。Bluetooth Modem-sleep が有効な場合、ラジオが無効な間は ``ESP_PM_APB_FREQ_MAX`` ロックは解放されますが、``ESP_PM_NO_LIGHT_SLEEP`` ロックは ``CONFIG_BTDM_CTRL_LOW_POWER_CLOCK`` が "External 32 kHz crystal" に設定されない限り保持されます。
    :SOC_BT_SUPPORTED and not esp32: - **Bluetooth**: コントローラーが有効な間。Bluetooth Modem-sleep が有効な場合、ラジオが無効な間は ``ESP_PM_APB_FREQ_MAX`` ロックは解放されますが、``ESP_PM_NO_LIGHT_SLEEP`` ロックは保持されます。
    :SOC_PCNT_SUPPORTED: - **PCNT**: :cpp:func:`pcnt_unit_enable` から :cpp:func:`pcnt_unit_disable` の呼び出しの間。
    :SOC_SDM_SUPPORTED: - **Sigma-delta**: :cpp:func:`sdm_channel_enable` から :cpp:func:`sdm_channel_disable` の呼び出しの間。
    :SOC_MCPWM_SUPPORTED: - **MCPWM**: :cpp:func:`mcpwm_timer_enable` から :cpp:func:`mcpwm_timer_disable`、および :cpp:func:`mcpwm_capture_timer_enable` から :cpp:func:`mcpwm_capture_timer_disable` の呼び出しの間。

.. only:: SOC_PM_SUPPORT_TOP_PD

    ライトスリープ時の周辺機能パワーダウン
    ---------------------------------

        {IDF_TARGET_NAME} は、ライトスリープ中に周辺機能をパワーダウンすることをサポートします。

        ``CONFIG_PM_POWER_DOWN_PERIPHERAL_IN_LIGHT_SLEEP`` が有効な場合、ドライバーが周辺機能を初期化するとき、周辺機能の動作レジスタコンテキストをスリープ保持リンクに登録します。スリープに入る前に ``REG_DMA`` 周辺機能がスリープ保持リンク内の設定を読み取り、設定に従ってレジスタコンテキストをメモリにバックアップします。``REG_DMA`` はウェイクアップ時にメモリから周辺機能レジスタへコンテキストを復元します。

        現在 ESP-IDF は次の周辺機能のライトスリープコンテキスト保持をサポートしています。コンテキストは自動復元されるか、ユーザーがこの機能を有効にして周辺機能パワーダウンモードに入るオプションを提供します。

        .. list::

            - INT_MTX
            - TEE/APM
            - IO_MUX / GPIO
            - MSPI (SPI0/1)
            - SYSTIMER
            :SOC_TIMER_SUPPORT_SLEEP_RETENTION: - GPTimer
            :SOC_RMT_SUPPORT_SLEEP_RETENTION: - RMT
            :SOC_ETM_SUPPORT_SLEEP_RETENTION: - ETM
            :SOC_LEDC_SUPPORT_SLEEP_RETENTION: - LEDC
            :SOC_I2C_SUPPORT_SLEEP_RETENTION: - I2C
            :SOC_I2S_SUPPORT_SLEEP_RETENTION: - I2S
            :SOC_MCPWM_SUPPORT_SLEEP_RETENTION: - MCPWM
            :SOC_UART_SUPPORT_SLEEP_RETENTION: - All UARTs
            :SOC_TEMPERATURE_SENSOR_SUPPORT_SLEEP_RETENTION: - Temperature Sensor
            :SOC_TWAI_SUPPORT_SLEEP_RETENTION: - All TWAIs
            :SOC_PARLIO_SUPPORT_SLEEP_RETENTION: - PARL_IO
            :SOC_SPI_SUPPORT_SLEEP_RETENTION: - All GPSPIs
            :SOC_EMAC_SUPPORT_SLEEP_RETENTION: - EMAC
            :SOC_LCDCAM_LCD_SUPPORT_SLEEP_RETENTION: - I80 LCD

        一部の周辺機能はライトスリープコンテキスト保持をサポートしていないか、レジスタ消失から生き残れません。それらは機能が有効でも周辺機能のパワーダウンを妨げます。

        .. list::

            :SOC_SDIO_SLAVE_SUPPORTED: - SDIO Slave
            :SOC_PCNT_SUPPORTED: - PCNT

        次の周辺機能（およびこのセクションのいずれのグループにもリストされていないもの）はまだサポートされていません。アプリケーションがこれらを使用する場合、スリープからのウェイクアップ後に正しく動作しないことがあります。

        .. list::

            - ASSIST_DEBUG
            - Trace
            - Crypto: AES/ECC/HMAC/RSA/SHA/DS/XTA_AES/ECDSA
            - USB-Serial-JTAG
            - SARADC

        .. note::

            スリープ中に周辺機能の電源ドメインがパワーダウンすると、IO_MUX と GPIO の両モジュールが非アクティブになり、チップピンの状態はこれらのモジュールによって維持されません。スリープ中の IO の状態を保持するには、GPIO 状態を設定する前後に :cpp:func:`gpio_hold_dis` と :cpp:func:`gpio_hold_en` を呼ぶことが重要です。これにより IO 設定がラッチされ、スリープ中に IO がフローティングになるのを防ぎます。


API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/power_management.html>`_
