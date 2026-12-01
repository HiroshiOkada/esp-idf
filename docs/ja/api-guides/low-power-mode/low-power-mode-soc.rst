システム電源管理のための低消費電力モード
========================================

:link_to_translation:`en:[English]`

{IDF_TARGET_NAME} は、複数の低消費電力モードに対応しています。システム全体の電源管理という観点では、代表的なモードとして DFS、ライトスリープモード、ディープスリープモードがあります。これらのモードは、システムの機能に影響を与えずに、クロック周波数を下げる（DFS）か、スリープ状態に入ることで消費電力を下げます。スリープ中は、不要な電源ドメインの電源を切るか、使っていない周辺機能にクロックゲーティングをかけます。電源ドメインの電源を切ることがプログラムの実行コンテキストを壊すかどうかによって、スリープモードはライトスリープモードとディープスリープモードにさらに分けられます。

.. only:: SOC_WIFI_SUPPORTED or SOC_BLE_SUPPORTED

    さらに、{IDF_TARGET_NAME} の一般的な用途である Wi-Fi / Bluetooth の動作では、ESP-IDF が上のモードを細分化し、用途に合わせて最適化しています。詳細は、英語版の `Wi-Fi の低消費電力モード <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/low-power-mode/low-power-mode-wifi.html>`_ と、英語版の `Bluetooth LE の低消費電力モード <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/low-power-mode/low-power-mode-ble.html>`_ を参照してください。

この節では、まず具体的な用途は考えず、システム全体の観点から低消費電力モードを説明します。

DFS
---

動的周波数スケーリング（DFS）は、ESP-IDF に組み込まれた電源管理の基本機能です。DFS は、アプリケーションが保持している電源ロックに応じて、アドバンストペリフェラルバス（APB）の周波数と CPU 周波数を調整します。高性能ロックを保持しているときは高い周波数を使い、電源ロックを保持していないアイドル状態では低い周波数へ切り替えて、消費電力を下げます。これにより、動作中のアプリケーションの消費電力をできる限り抑えます。

DFS の周波数調整は、保持している電源ロックが要求する最大周波数に基づいて動作します。加えて、``CONFIG_FREERTOS_HZ`` の値も DFS の周波数調整に影響します。値を大きくするとタスクスケジューリングの頻度が上がり、システムの要求に応じてクロック周波数をより早く再調整できます。周波数調整の仕組みについて詳しくは、英語版の `電源管理 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/power_management.html>`_ を参照してください。

次の図は、DFS が動作しているときの理想的な電流の変化を示します。

.. code-block:: text

                    CPU と APB の MAX ロックを保持
                                  │
                                  │    CPU の MAX ロックを解放
                         ▲        │      /
                    電流 │        ▼     /
                         │   ──────────┐      APB の MAX ロックを解放
                         │             │           /
                         │             │          /
                         │             └─────────┐
                         │             ▲         │
                         │             │         │
                         │m 番目の tick│         └───────────
                         │                       ▲
                         │                       │
                         │          n 番目の tick│
                         └──────────────────────────────────────►
                                                            時間
              DFS の周波数調整における理想的な電流の変化

DFS は、CPU を動作させたまま低い消費電力が求められる場面に向いています。そのため DFS は、ほかの低消費電力モードと一緒に有効にすることが多く、詳細は以降の節で説明します。

.. _Light-sleep Mode:

ライトスリープモード
--------------------

ライトスリープモードは、{IDF_TARGET_NAME} にあらかじめ用意された低消費電力モードです。:cpp:func:`esp_light_sleep_start` を呼ぶと、ライトスリープモードへ切り替えられます。スリープに入ると、チップは各周辺機能の現在の動作状態に基づいて、不要な電源ドメインの電源を切り、使っていないモジュールにクロックゲーティングをかけます。{IDF_TARGET_NAME} は、複数のウェイクアップソースに対応しています。詳細は :doc:`スリープモード <../../api-reference/system/sleep_modes>` を参照してください。チップがライトスリープモードからウェイクアップすると、CPU はスリープに入る前のコンテキストから実行を続け、周辺機能の動作状態も影響を受けません。ライトスリープモードでチップの消費電力を効果的に下げるには、次に説明する自動ライトスリープモードを使うことを強く推奨します。

自動ライトスリープモードは、ESP-IDF の電源管理コンポーネント（英語版の `電源管理 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/power_management.html>`_）が、FreeRTOS の Tickless IDLE 機能を利用して提供する低消費電力モードです。アプリケーションがすべての電源ロックを解放し、すべての FreeRTOS タスクがブロック状態またはサスペンド状態になると、システムは、次にオペレーティングシステムをウェイクアップするイベントの時刻を自動的に計算します。その時刻までの時間が、設定された時間（``CONFIG_FREERTOS_IDLE_TIME_BEFORE_SLEEP``）を超える場合、``esp_pm`` コンポーネントはタイマーのウェイクアップソースを自動的に設定し、消費電力を下げるためにライトスリープへ入ります。このモードを有効にするには、DFS を設定するときに :cpp:type:`esp_pm_config_t` の ``light_sleep_enable`` フィールドを true にします。詳細は `DFS の設定`_ を参照してください。

.. code-block:: text

                                      ┌────────┐
                                      │        │
                                      │  DFS   │
                                      │        │
                                      └───┬────┘
                                          │
                                          ▼
      ┌──────────┐    アイドル時    ┌──────────┐  設定時間を超過  ┌──────────┐
      │          │  ─────────────►  │          │  ─────────────►  │          │
      │          │                  │          │                  │   自動   │
      │  動作中  │                  │ アイドル │                  │  ライト  │
      │          │                  │          │                  │ スリープ │
      │          │  ◄─────────────  │          │                  │          │
      └──────────┘  アイドルでない  └──────────┘                  └─────┬────┘
        ▲                                                               │
        │                  ウェイクアップソースを設定                   │
        └───────────────────────────────────────────────────────────────┘
                        自動ライトスリープモードの処理の流れ

自動ライトスリープモードの処理の流れから、理想的な電流の変化が分かります。図には、主な時点を示しています。

.. code-block:: text

                         ▲  DFS が周波数を下げる
                    電流 |        │    設定したアイドル時間を超える
                         |        ▼     / ライトスリープ
                         |     ┌──┐    /      ┌──┐
                         |     │  └──┐        │  └──┐
                         |     |     |        |     |
                         |     │     │        │     │
                         |  ───┘     └────────┘     └────
                         │                     \
                         │              ウェイクアップソースがウェイクアップ
                         └───────────────────────────────►
                                                      時間
                   自動ライトスリープモードの理想的な電流

.. note::

    - 自動ライトスリープモードの主な変化を分かりやすく示すため、上の図では DFS が周波数を下げる過程を省いています。

    - 自動ライトスリープモードは、外部からの要求にリアルタイムで応答する必要がない場面に向いています。

    - 自動ライトスリープモードは、タイマーのウェイクアップソースに基づいて動作します。そのため、アプリケーションでタイマーのウェイクアップソースを手動では設定しないでください。


.. _Deep-sleep Mode:

ディープスリープモード
----------------------

ディープスリープモードは、スリープ中に RTC / LP メモリと周辺機能だけを残し、それ以外のモジュールの電源を切ることで、消費電力をさらに下げるためのモードです。ライトスリープモードと同様に、API を呼んで入り、ウェイクアップのためのウェイクアップソースを設定する必要があります。:cpp:func:`esp_deep_sleep_start` を呼ぶと、ディープスリープモードへ切り替えられます。

ディープスリープモードでは、ウェイクアップソースの設定が必要です。{IDF_TARGET_NAME} は、複数のウェイクアップソースに対応しています。ウェイクアップソースの一覧は、:doc:`スリープモード <../../api-reference/system/sleep_modes>` を参照してください。これらのウェイクアップソースは組み合わせることもでき、いずれかがトリガーされるとウェイクアップします。ディープスリープに入るときにウェイクアップソースを設定しないと、チップは外部リセットがかかるまでスリープしたままです。ライトスリープモードとは異なり、ディープスリープモードからウェイクアップすると、それまでの CPU の実行コンテキストは失われます。ユーザープログラムへ入るには、ブートローダーを再び実行する必要があります。

ディープスリープモードの処理の流れは、次のとおりです。

.. code-block:: text

                ┌────────┐    API を呼ぶ    ┌──────────┐
                │        ├─────────────────►│ ディープ │
                │ 動作中 │                  │ スリープ │
                │        │                  │          │
                └────────┘                  └─────┬────┘
                   ▲                              │
                   └──────────────────────────────┘
                      ウェイクアップソースで起床
                   ディープスリープモードの処理の流れ

ディープスリープモードの主な用途では、システムは長い時間が経ってからウェイクアップし、処理を終えると再びディープスリープへ戻ります。理想的な電流の変化は、次のとおりです。

.. code-block:: text

               ▲
         電流  |
               |               API を呼ぶ
               |                  │
               |                  ▼
               |               ┌────┐
               |               │    │
               |ウェイクアップ |    |
               |ソースで起床\  |    |
               |             \ │    │
               │     ──────────┘    └────────────────
               │
               └──────────────────────────────────────────►
                                                      時間
              ディープスリープモードの理想的な電流

ディープスリープモードは、低消費電力のセンサー用途や、大半の時間はデータ送信が不要な状況で使えます。このような使い方は、一般にスタンバイモードと呼ばれます。


.. only:: ESP_ROM_SUPPORT_DEEP_SLEEP_WAKEUP_STUB

  デバイスは、ディープスリープから定期的にウェイクアップしてデータを測定・アップロードし、再びディープスリープへ戻れます。あるいは、複数回分のデータを RTC メモリに蓄え、次のウェイクアップ時にまとめて送信することもできます。この機能は deep-sleep-stub で実装できます。詳細は、英語版の `ディープスリープウェイクスタブ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/deep-sleep-stub.html>`_ を参照してください。

システム単体での低消費電力モードの設定
--------------------------------------

システム全体の観点から低消費電力モードを説明したので、この節では、共通の設定オプション、各モードの推奨設定、設定手順を示します。

共通の設定オプション
--------------------

.. note::

      以下の設定オプションは、概要だけを示します。詳細は、各オプションの Kconfig ヘルプを参照してください。

.. only:: esp32 or esp32s3

  - シングルコア / デュアルコアの動作モード（``CONFIG_FREERTOS_UNICORE``）
      マルチコアのチップでは、シングルコアの動作モードを選べます。


  - RTOS の Tick レート（Hz）（``CONFIG_FREERTOS_HZ``）
      このパラメータは、システムがタスクを周期的にスケジューリングする周波数を表します。


DFS の設定
----------

DFS には、次の設定項目があります。

- ``max_freq_mhz``
    CPU の最大周波数（MHz）です。CPU が最高の性能で動作するときの周波数を表します。通常は、チップの仕様が定める最大値に設定します。

- ``min_freq_mhz``
    CPU の最小周波数（MHz）です。システムがアイドル状態のときの CPU の動作周波数を表します。このフィールドには、水晶発振器（XTAL）の周波数、または XTAL の周波数を整数で割った値を設定できます。

- ``light_sleep_enable``
    このオプションを有効にすると、アイドル期間中にシステムが自動的にライトスリープへ入ります。つまり、前に説明した自動ライトスリープモードが有効になります。

具体的な設定手順は、次のとおりです。

1. ``CONFIG_PM_ENABLE`` を有効にします。
2. ``max_freq_mhz`` と ``min_freq_mhz`` を、次のように設定します。

  ::

    esp_pm_config_t pm_config = {
            .max_freq_mhz = CONFIG_EXAMPLE_MAX_CPU_FREQ_MHZ,
            .min_freq_mhz = CONFIG_EXAMPLE_MIN_CPU_FREQ_MHZ,
            .light_sleep_enable = false
    };
    ESP_ERROR_CHECK(esp_pm_configure(&pm_config));

推奨設定
++++++++

.. list-table::
  :header-rows: 1
  :widths: 40 20

  * - 設定名
    - 設定状態

  * - 電源管理コンポーネントを有効にする（``CONFIG_PM_ENABLE``）
    - ON

  * - RTOS の Tick レート（Hz）（``CONFIG_FREERTOS_HZ``）
    - 1000

  * - ``max_freq_mhz``
    - {IDF_TARGET_NAME} が対応する最大 CPU 周波数

  * - ``min_freq_mhz``
    - {CONFIG_XTAL_FREQ}

  * - ``light_sleep_enable``
    - false

.. note::
    上の表に挙げていない設定は、既定値のままです。


ライトスリープモードの設定
--------------------------

この節では、自動ライトスリープモードの推奨設定と設定手順を説明します。

.. note::

      以下の設定オプションは、概要だけを示します。詳細は、各オプションの Kconfig ヘルプを参照してください。

- スリープ状態に入る前の最小 IDLE Tick 数（``CONFIG_FREERTOS_IDLE_TIME_BEFORE_SLEEP``）
- ライトスリープ関連のコードを IRAM に配置する（``CONFIG_PM_SLP_IRAM_OPT``）
- RTOS の IDLE 関連のコードを IRAM に配置する（``CONFIG_PM_RTOS_IDLE_OPT``）
- RTC の低速クロック源（``CONFIG_RTC_CLK_SRC``）

  .. list-table::
    :header-rows: 1
    :widths: 40 40 20

    * - クロック源
      - タイマー精度
      - 周波数オフセット

    * - RTC_CLK_SRC_INT_RC
      - 高い
      - 大きい

    * - RTC_CLK_SRC_EXT_CRYS
      - 低い
      - 小さい

- チップのスリープ中はすべての GPIO を無効にする（``CONFIG_PM_SLP_DISABLE_GPIO``）

.. only:: SOC_PM_SUPPORT_MAC_BB_PD

    - MAC とベースバンドの電源を切る（``CONFIG_ESP_PHY_MAC_BB_PD``）


.. only:: SOC_PM_SUPPORT_CPU_PD

    - CPU の電源を切る（``CONFIG_PM_POWER_DOWN_CPU_IN_LIGHT_SLEEP``）

    .. only:: esp32p4

      ESP32-P4 では、バージョンが 3.0 より大きいチップだけが、CPU の電源ドメインを独立して電源オフにできます。

.. only:: SOC_PM_SUPPORT_TAGMEM_PD

    - I/D キャッシュのタグメモリの電源を切る（``CONFIG_PM_RESTORE_CACHE_TAGMEM_AFTER_LIGHT_SLEEP``）


.. only:: SOC_PM_SUPPORT_VDDSDIO_PD

    .. only:: SOC_PM_SUPPORT_VDDSDIO_PD and not SOC_PM_FLASH_KEEP_POWER_IN_LSLP

        - ライトスリープ中にフラッシュの電源を切る（``CONFIG_ESP_SLEEP_POWER_DOWN_FLASH``）

            .. only:: SOC_SPIRAM_SUPPORTED

              フラッシュと PSRAM は電源ピンを共有しているため、PSRAM の電源を切るとデータが失われます。ライトスリープがプログラムの実行を妨げないようにするには、このオプションを有効にする場合、システムが PSRAM を使っていない必要があります。

.. only:: SOC_PM_SUPPORT_TOP_PD

    - ライトスリープ中に、デジタル周辺機能モジュールと TOP 電源ドメイン配下のすべての子電源ドメインの電源を切る（``CONFIG_PM_POWER_DOWN_PERIPHERAL_IN_LIGHT_SLEEP``）

.. only:: SOC_PM_SUPPORT_RTC_PERIPH_PD

    - RTC デジタル周辺機能モジュールの電源を切ります。システムのスリープ中に RTC デジタル周辺機能の電源を自動的に切ることが、電源管理の既定の方針です。スリープ中も RTC デジタル周辺機能モジュールを有効にするには、``esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_ON)`` を呼びます。

.. only:: esp32c2

    - 電源管理モジュールが使うオンチップ RAM を減らします（``CONFIG_PM_SLEEP_FUNC_IN_IRAM``）。``CONFIG_PM_SLEEP_FUNC_IN_IRAM`` が無効のとき、下の表のオプションは、電源管理モジュールの各部分についてオンチップ RAM の最適化を有効にするか無効にするかを制御します。

    .. list-table::
      :header-rows: 1
      :widths: 30 60

      * - 設定名
        - 設定の説明

      * - ``CONFIG_PM_SLP_IRAM_OPT``
        - このオプションを有効にすると、ライトスリープとディープスリープへ出入りする処理がオンチップ RAM にリンクされます。スリープの移行時間は短くなりますが、オンチップ RAM をより多く使います。無効にすると、ライトスリープとディープスリープの処理はフラッシュへコンパイルされます。スリープの移行時間は長くなりますが、オンチップ RAM を節約できます。

      * - ``CONFIG_PM_RTOS_IDLE_OPT``
        - 自動ライトスリープモードでこのオプションを有効にすると、FreeRTOS のシステムティック、IDLE タスクのフック関数、および FreeRTOS の Tickless IDLE の処理がオンチップ RAM にリンクされます。無効の場合は、フラッシュにリンクされます。

      * - ``CONFIG_ESP_PERIPH_CTRL_FUNC_IN_IRAM``
        - このオプションを有効にすると、周辺機能のクロックとリセットの制御に関する処理がオンチップ RAM にリンクされます。無効の場合は、フラッシュにリンクされます。

      * - ``CONFIG_ESP_REGI2C_CTRL_FUNC_IN_IRAM``
        - このオプションを有効にすると、アナログ I2C の読み書きに関する処理がオンチップ RAM にリンクされます。無効の場合は、フラッシュにリンクされます。

設定手順:

1. ウェイクアップソースを設定します（詳細は :doc:`スリープモード <../../api-reference/system/sleep_modes>` を参照してください）。
2. ``CONFIG_PM_ENABLE`` を有効にします。
3. ``CONFIG_FREERTOS_USE_TICKLESS_IDLE`` を有効にします。
4. DFS のパラメータを設定します。
5. ``light_sleep_enable`` = true にします。詳細は次のとおりです。

  ::

    esp_pm_config_t pm_config = {
      .max_freq_mhz = CONFIG_EXAMPLE_MAX_CPU_FREQ_MHZ,
      .min_freq_mhz = CONFIG_EXAMPLE_MIN_CPU_FREQ_MHZ,
      #if CONFIG_FREERTOS_USE_TICKLESS_IDLE
      .light_sleep_enable = true
      #endif
    };
    ESP_ERROR_CHECK(esp_pm_configure(&pm_config));

6. 上で紹介した、その他の関連パラメータを設定します。

推奨設定
++++++++

.. only:: esp32c6

  .. list-table::
   :header-rows: 1
   :widths: 30 15

   * - 設定名
     - 設定状態

   * - 電源管理コンポーネントを有効にする（``CONFIG_PM_ENABLE``）
     - ON

   * - RTOS の Tickless IDLE モードを有効にする（``CONFIG_FREERTOS_USE_TICKLESS_IDLE``）
     - ON

   * - RTOS の Tick レート（Hz）（``CONFIG_FREERTOS_HZ``）
     - 1000

   * - スリープモードに入る前の最小 IDLE Tick 数（``CONFIG_FREERTOS_IDLE_TIME_BEFORE_SLEEP``）
     - 3

   * - ライトスリープ関連のコードを IRAM に配置する（``CONFIG_PM_SLP_IRAM_OPT``）
     - ON

   * - RTOS の IDLE 関連のコードを IRAM に配置する（``CONFIG_PM_RTOS_IDLE_OPT``）
     - ON

   * - RTC の低速クロック源（``CONFIG_RTC_CLK_SRC``）
     - 内蔵 136 kHz RC 発振器

   * - チップのスリープ中はすべての GPIO を無効にする（``CONFIG_PM_SLP_DISABLE_GPIO``）
     - ON

   * - MAC とベースバンドの電源を切る（``CONFIG_ESP_PHY_MAC_BB_PD``）
     - ON

   * - CPU の電源を切る（``CONFIG_PM_POWER_DOWN_CPU_IN_LIGHT_SLEEP``）
     - ON

   * - ライトスリープ中にフラッシュの電源を切る（``CONFIG_ESP_SLEEP_POWER_DOWN_FLASH``）
     - OFF

   * - ライトスリープ中にフラッシュをディープパワーダウンモードにする（``CONFIG_ESP_SLEEP_SET_FLASH_DPD``）
     - OFF

   * - ``max_freq_mhz``
     - {IDF_TARGET_NAME} が対応する最大 CPU 周波数

   * - ``min_freq_mhz``
     - {CONFIG_XTAL_FREQ}

   * - ``light_sleep_enable``
     - true

  .. note::
      上の表に挙げていない設定は、既定値のままです。

  .. note::
      ``CONFIG_ESP_SLEEP_SET_FLASH_DPD`` を有効にできるかどうかは、使用する SPI フラッシュが、ディープパワーダウンモードへ入る B9h コマンドと、そこから出る ABh コマンドに対応しているかで決まります。

.. only:: esp32s31

  .. list-table::
   :header-rows: 1
   :widths: 30 15

   * - 設定名
     - 設定状態

   * - 電源管理コンポーネントを有効にする（``CONFIG_PM_ENABLE``）
     - ON

   * - RTOS の Tickless IDLE モードを有効にする（``CONFIG_FREERTOS_USE_TICKLESS_IDLE``）
     - ON

   * - RTOS の Tick レート（Hz）（``CONFIG_FREERTOS_HZ``）
     - 1000

   * - スリープモードに入る前の最小 IDLE Tick 数（``CONFIG_FREERTOS_IDLE_TIME_BEFORE_SLEEP``）
     - 3

   * - ライトスリープ関連のコードを IRAM に配置する（``CONFIG_PM_SLP_IRAM_OPT``）
     - ON

   * - RTOS の IDLE 関連のコードを IRAM に配置する（``CONFIG_PM_RTOS_IDLE_OPT``）
     - ON

   * - RTC の低速クロック源（``CONFIG_RTC_CLK_SRC``）
     - 内蔵 136 kHz RC 発振器

   * - チップのスリープ中はすべての GPIO を無効にする（``CONFIG_PM_SLP_DISABLE_GPIO``）
     - ON

   * - MAC とベースバンドの電源を切る（``CONFIG_ESP_PHY_MAC_BB_PD``）
     - ON

   * - CPU の電源を切る（``CONFIG_PM_POWER_DOWN_CPU_IN_LIGHT_SLEEP``）
     - ON

   * - ライトスリープ中にフラッシュの電源を切る（``CONFIG_ESP_SLEEP_POWER_DOWN_FLASH``）
     - OFF

   * - ライトスリープ中にフラッシュをディープパワーダウンモードにする（``CONFIG_ESP_SLEEP_SET_FLASH_DPD``）
     - ON

   * - ``max_freq_mhz``
     - {IDF_TARGET_NAME} が対応する最大 CPU 周波数

   * - ``min_freq_mhz``
     - {CONFIG_XTAL_FREQ}

   * - ``light_sleep_enable``
     - true

  .. note::
      上の表に挙げていない設定は、既定値のままです。

  .. note::
      ``CONFIG_ESP_SLEEP_SET_FLASH_DPD`` を有効にできるかどうかは、使用する SPI フラッシュが、ディープパワーダウンモードへ入る B9h コマンドと、そこから出る ABh コマンドに対応しているかで決まります。

.. only:: esp32c5

  .. list-table::
   :header-rows: 1
   :widths: 30 15

   * - 設定名
     - 設定状態

   * - 電源管理コンポーネントを有効にする（``CONFIG_PM_ENABLE``）
     - ON

   * - RTOS の Tickless IDLE モードを有効にする（``CONFIG_FREERTOS_USE_TICKLESS_IDLE``）
     - ON

   * - RTOS の Tick レート（Hz）（``CONFIG_FREERTOS_HZ``）
     - 1000

   * - スリープモードに入る前の最小 IDLE Tick 数（``CONFIG_FREERTOS_IDLE_TIME_BEFORE_SLEEP``）
     - 3

   * - ライトスリープ関連のコードを IRAM に配置する（``CONFIG_PM_SLP_IRAM_OPT``）
     - ON

   * - RTOS の IDLE 関連のコードを IRAM に配置する（``CONFIG_PM_RTOS_IDLE_OPT``）
     - ON

   * - RTC の低速クロック源（``CONFIG_RTC_CLK_SRC``）
     - 内蔵 136 kHz RC 発振器

   * - チップのスリープ中はすべての GPIO を無効にする（``CONFIG_PM_SLP_DISABLE_GPIO``）
     - ON

   * - MAC とベースバンドの電源を切る（``CONFIG_ESP_PHY_MAC_BB_PD``）
     - ON

   * - CPU の電源を切る（``CONFIG_PM_POWER_DOWN_CPU_IN_LIGHT_SLEEP``）
     - ON

   * - ライトスリープ中にフラッシュをディープパワーダウンモードにする（``CONFIG_ESP_SLEEP_SET_FLASH_DPD``）
     - ON

   * - ``max_freq_mhz``
     - {IDF_TARGET_NAME} が対応する最大 CPU 周波数

   * - ``min_freq_mhz``
     - {CONFIG_XTAL_FREQ}

   * - ``light_sleep_enable``
     - true

  .. note::
      上の表に挙げていない設定は、既定値のままです。

  .. note::
      {IDF_TARGET_NAME} では、ライトスリープ中も SPI フラッシュへ給電し続ける必要があり、``CONFIG_ESP_SLEEP_POWER_DOWN_FLASH`` は使えません。

  .. note::
      ``CONFIG_ESP_SLEEP_SET_FLASH_DPD`` を有効にできるかどうかは、使用する SPI フラッシュが、ディープパワーダウンモードへ入る B9h コマンドと、そこから出る ABh コマンドに対応しているかで決まります。

.. only:: esp32c61

  .. list-table::
   :header-rows: 1
   :widths: 30 15

   * - 設定名
     - 設定状態

   * - 電源管理コンポーネントを有効にする（``CONFIG_PM_ENABLE``）
     - ON

   * - RTOS の Tickless IDLE モードを有効にする（``CONFIG_FREERTOS_USE_TICKLESS_IDLE``）
     - ON

   * - RTOS の Tick レート（Hz）（``CONFIG_FREERTOS_HZ``）
     - 1000

   * - スリープモードに入る前の最小 IDLE Tick 数（``CONFIG_FREERTOS_IDLE_TIME_BEFORE_SLEEP``）
     - 3

   * - ライトスリープ関連のコードを IRAM に配置する（``CONFIG_PM_SLP_IRAM_OPT``）
     - ON

   * - RTOS の IDLE 関連のコードを IRAM に配置する（``CONFIG_PM_RTOS_IDLE_OPT``）
     - ON

   * - RTC の低速クロック源（``CONFIG_RTC_CLK_SRC``）
     - 内蔵 136 kHz RC 発振器

   * - チップのスリープ中はすべての GPIO を無効にする（``CONFIG_PM_SLP_DISABLE_GPIO``）
     - ON

   * - MAC とベースバンドの電源を切る（``CONFIG_ESP_PHY_MAC_BB_PD``）
     - ON

   * - CPU の電源を切る（``CONFIG_PM_POWER_DOWN_CPU_IN_LIGHT_SLEEP``）
     - ON

   * - ライトスリープ中にフラッシュをディープパワーダウンモードにする（``CONFIG_ESP_SLEEP_SET_FLASH_DPD``）
     - ON

   * - ``max_freq_mhz``
     - {IDF_TARGET_NAME} が対応する最大 CPU 周波数

   * - ``min_freq_mhz``
     - {CONFIG_XTAL_FREQ}

   * - ``light_sleep_enable``
     - true

  .. note::
      上の表に挙げていない設定は、既定値のままです。

  .. note::
      {IDF_TARGET_NAME} では、ライトスリープ中も SPI フラッシュへ給電し続ける必要があり、``CONFIG_ESP_SLEEP_POWER_DOWN_FLASH`` は使えません。

  .. note::
      ``CONFIG_ESP_SLEEP_SET_FLASH_DPD`` を有効にできるかどうかは、使用する SPI フラッシュが、ディープパワーダウンモードへ入る B9h コマンドと、そこから出る ABh コマンドに対応しているかで決まります。

.. only:: esp32s3

  .. list-table::
   :header-rows: 1
   :widths: 30 15

   * - 設定名
     - 設定状態

   * - 電源管理コンポーネントを有効にする（``CONFIG_PM_ENABLE``）
     - ON

   * - RTOS の Tickless IDLE モードを有効にする（``CONFIG_FREERTOS_USE_TICKLESS_IDLE``）
     - ON

   * - RTOS の Tick レート（Hz）（``CONFIG_FREERTOS_HZ``）
     - 1000

   * - スリープモードに入る前の最小 IDLE Tick 数（``CONFIG_FREERTOS_IDLE_TIME_BEFORE_SLEEP``）
     - 3

   * - ライトスリープ関連のコードを IRAM に配置する（``CONFIG_PM_SLP_IRAM_OPT``）
     - OFF

   * - RTOS の IDLE 関連のコードを IRAM に配置する（``CONFIG_PM_RTOS_IDLE_OPT``）
     - OFF

   * - RTC の低速クロック源（``CONFIG_RTC_CLK_SRC``）
     - 内蔵 150 kHz OSC

   * - チップのスリープ中はすべての GPIO を無効にする（``CONFIG_PM_SLP_DISABLE_GPIO``）
     - ON

   * - MAC とベースバンドの電源を切る（``CONFIG_ESP_PHY_MAC_BB_PD``）
     - ON

   * - CPU の電源を切る（``CONFIG_PM_POWER_DOWN_CPU_IN_LIGHT_SLEEP``）
     - ON

   * - I/D キャッシュのタグメモリの電源を切る（``CONFIG_PM_RESTORE_CACHE_TAGMEM_AFTER_LIGHT_SLEEP``）
     - ON

   * - ライトスリープ中にフラッシュの電源を切る（``CONFIG_ESP_SLEEP_POWER_DOWN_FLASH``）
     - OFF

   * - ライトスリープ中にフラッシュをディープパワーダウンモードにする（``CONFIG_ESP_SLEEP_SET_FLASH_DPD``）
     - OFF

   * - ``max_freq_mhz``
     - {IDF_TARGET_NAME} が対応する最大 CPU 周波数

   * - ``min_freq_mhz``
     - {CONFIG_XTAL_FREQ}

   * - ``light_sleep_enable``
     - true

  .. note::
      上の表に挙げていない設定は、既定値のままです。

  .. note::
      ``CONFIG_ESP_SLEEP_SET_FLASH_DPD`` を有効にできるかどうかは、使用する SPI フラッシュが、ディープパワーダウンモードへ入る B9h コマンドと、そこから出る ABh コマンドに対応しているかで決まります。

.. only:: esp32c3

  .. list-table::
   :header-rows: 1
   :widths: 30 15

   * - 設定名
     - 設定状態

   * - 電源管理コンポーネントを有効にする（``CONFIG_PM_ENABLE``）
     - ON

   * - RTOS の Tickless IDLE モードを有効にする（``CONFIG_FREERTOS_USE_TICKLESS_IDLE``）
     - ON

   * - RTOS の Tick レート（Hz）（``CONFIG_FREERTOS_HZ``）
     - 1000

   * - スリープモードに入る前の最小 IDLE Tick 数（``CONFIG_FREERTOS_IDLE_TIME_BEFORE_SLEEP``）
     - 3

   * - ライトスリープ関連のコードを IRAM に配置する（``CONFIG_PM_SLP_IRAM_OPT``）
     - OFF

   * - RTOS の IDLE 関連のコードを IRAM に配置する（``CONFIG_PM_RTOS_IDLE_OPT``）
     - OFF

   * - RTC の低速クロック源（``CONFIG_RTC_CLK_SRC``）
     - 内蔵 150 kHz OSC

   * - チップのスリープ中はすべての GPIO を無効にする（``CONFIG_PM_SLP_DISABLE_GPIO``）
     - ON

   * - MAC とベースバンドの電源を切る（``CONFIG_ESP_PHY_MAC_BB_PD``）
     - ON

   * - CPU の電源を切る（``CONFIG_PM_POWER_DOWN_CPU_IN_LIGHT_SLEEP``）
     - ON

   * - ライトスリープ中にフラッシュの電源を切る（``CONFIG_ESP_SLEEP_POWER_DOWN_FLASH``）
     - OFF

   * - ライトスリープ中にフラッシュをディープパワーダウンモードにする（``CONFIG_ESP_SLEEP_SET_FLASH_DPD``）
     - OFF

   * - ``max_freq_mhz``
     - {IDF_TARGET_NAME} が対応する最大 CPU 周波数

   * - ``min_freq_mhz``
     - {CONFIG_XTAL_FREQ}

   * - ``light_sleep_enable``
     - true

  .. note::
      上の表に挙げていない設定は、既定値のままです。

  .. note::
      ``CONFIG_ESP_SLEEP_SET_FLASH_DPD`` を有効にできるかどうかは、使用する SPI フラッシュが、ディープパワーダウンモードへ入る B9h コマンドと、そこから出る ABh コマンドに対応しているかで決まります。

.. only:: esp32 or esp32s2

  .. list-table::
    :header-rows: 1
    :widths: 30 15

    * - 設定名
      - 設定状態

    * - 電源管理コンポーネントを有効にする（``CONFIG_PM_ENABLE``）
      - ON

    * - RTOS の Tickless IDLE モードを有効にする（``CONFIG_FREERTOS_USE_TICKLESS_IDLE``）
      - ON

    * - RTOS の Tick レート（Hz）（``CONFIG_FREERTOS_HZ``）
      - 1000

    * - スリープモードに入る前の最小 IDLE Tick 数（``CONFIG_FREERTOS_IDLE_TIME_BEFORE_SLEEP``）
      - 3

    * - ライトスリープ関連のコードを IRAM に配置する（``CONFIG_PM_SLP_IRAM_OPT``）
      - OFF

    * - RTOS の IDLE 関連のコードを IRAM に配置する（``CONFIG_PM_RTOS_IDLE_OPT``）
      - OFF

    * - RTC の低速クロック源（``CONFIG_RTC_CLK_SRC``）
      - 内蔵 150 kHz OSC

    * - チップのスリープ中はすべての GPIO を無効にする（``CONFIG_PM_SLP_DISABLE_GPIO``）
      - ON

    * - ``max_freq_mhz``
      - 160

    * - ``min_freq_mhz``
      - {CONFIG_XTAL_FREQ}

    * - ``light_sleep_enable``
      - true

  .. note::
      上の表に挙げていない設定は、既定値のままです。

.. only:: esp32c2

  .. list-table::
   :header-rows: 1
   :widths: 30 15

   * - 設定名
     - 設定状態

   * - 電源管理コンポーネントを有効にする（``CONFIG_PM_ENABLE``）
     - ON

   * - RTOS の Tickless IDLE モードを有効にする（``CONFIG_FREERTOS_USE_TICKLESS_IDLE``）
     - ON

   * - RTOS の Tick レート（Hz）（``CONFIG_FREERTOS_HZ``）
     - 1000

   * - スリープモードに入る前の最小 IDLE Tick 数（``CONFIG_FREERTOS_IDLE_TIME_BEFORE_SLEEP``）
     - 3

   * - ライトスリープ関連のコードを IRAM に配置する（``CONFIG_PM_SLP_IRAM_OPT``）
     - OFF

   * - RTOS の IDLE 関連のコードを IRAM に配置する（``CONFIG_PM_RTOS_IDLE_OPT``）
     - OFF

   * - RTC の低速クロック源（``CONFIG_RTC_CLK_SRC``）
     - 内蔵 150 kHz OSC

   * - チップのスリープ中はすべての GPIO を無効にする（``CONFIG_PM_SLP_DISABLE_GPIO``）
     - ON

   * - ライトスリープ中にフラッシュの電源を切る（``CONFIG_ESP_SLEEP_POWER_DOWN_FLASH``）
     - OFF

   * - ライトスリープ中にフラッシュをディープパワーダウンモードにする（``CONFIG_ESP_SLEEP_SET_FLASH_DPD``）
     - OFF

   * - ``max_freq_mhz``
     - 120

   * - ``min_freq_mhz``
     - {CONFIG_XTAL_FREQ}

   * - ``light_sleep_enable``
     - true

  .. note::
      上の表に挙げていない設定は、既定値のままです。

  .. note::
      ``CONFIG_ESP_SLEEP_SET_FLASH_DPD`` を有効にできるかどうかは、使用する SPI フラッシュが、ディープパワーダウンモードへ入る B9h コマンドと、そこから出る ABh コマンドに対応しているかで決まります。

ディープスリープモードの設定
----------------------------

ディープスリープモードでは、ウェイクアップソースに関する設定を除くと、ほかの設定が与える影響はわずかです。

設定手順:

1. ウェイクアップソースを設定します（詳細は :doc:`スリープモード <../../api-reference/system/sleep_modes>` を参照してください）。
2. 次のように API を呼びます。

.. code-block:: none

   /* Enter deep sleep */
   esp_deep_sleep_start();

次の設定オプションを使うと、スリープ中も特定のモジュールの電源を入れたままにできます。

- 外部 40 MHz XTAL の電源を入れる
    一部の特殊な用途では、スリープ中も高いクロック精度と安定性が必要なモジュールがあります（例: Bluetooth）。その場合は、スリープ中に外部 40 MHz XTAL を有効にすることを推奨します。
    有効にするコードと無効にするコードは、次のとおりです::

      ESP_ERROR_CHECK(esp_sleep_pd_config(ESP_PD_DOMAIN_XTAL, ESP_PD_OPTION_ON));
      ESP_ERROR_CHECK(esp_sleep_pd_config(ESP_PD_DOMAIN_XTAL, ESP_PD_OPTION_OFF));

- 内部 8 MHz OSC の電源を入れる
    一部の特殊な用途では、内部 8 MHz OSC をクロック源として使い、ライトスリープ中も通常どおり動作させる必要があるモジュールがあります（例: LEDC）。その場合は、スリープ中に内部 8 MHz OSC を有効にすることを推奨します。
    有効にするコードと無効にするコードは、次のとおりです::

      ESP_ERROR_CHECK(esp_sleep_pd_config(ESP_PD_DOMAIN_RTC8M, ESP_PD_OPTION_ON));
      ESP_ERROR_CHECK(esp_sleep_pd_config(ESP_PD_DOMAIN_RTC8M, ESP_PD_OPTION_OFF));
