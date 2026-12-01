速度の最適化
==============

:link_to_translation:`en:[English]`

{IDF_TARGET_CONTROLLER_CORE_CONFIG:default="CONFIG_BT_CTRL_PINNED_TO_CORE_CHOICE", esp32="CONFIG_BTDM_CTRL_PINNED_TO_CORE_CHOICE", esp32s3="CONFIG_BT_CTRL_PINNED_TO_CORE_CHOICE"}
{IDF_TARGET_RF_TYPE:default="Wi-Fi/Bluetooth", esp32s2="Wi-Fi", esp32c6="Wi-Fi/Bluetooth/802.15.4", esp32c61="Wi-Fi/Bluetooth", esp32h2="Bluetooth/802.15.4", esp32h21="Bluetooth/802.15.4", esp32h4="Bluetooth/802.15.4", esp32c5="Wi-Fi/Bluetooth/802.15.4"}

概要
----

実行速度の最適化は、ソフトウェアの性能を左右する重要な要素です。より速く実行されるコードには、全体の消費電力が下がるなど、ほかの良い効果もあります。ただし、実行速度を上げると、:doc:`size` のような性能の別の面とトレードオフになることがあります。

最適化する対象を選ぶ
--------------------

アプリケーションファームウェアの関数が、バックグラウンドで週に 1 回だけ実行されるなら、その関数の実行に 10 ms かかっても 100 ms かかっても、大きな違いはないことがあります。関数が 10 Hz で絶えず実行されるなら、10 ms と 100 ms の違いは非常に重要です。

ほとんどのアプリケーションファームウェアでは、最適な性能が必要な関数はごく一部だけです。そのような関数は、非常に頻繁に実行されるか、レイテンシやスループットについてアプリケーションの要件を満たす必要があります。最適化の作業は、これらの特定の関数に絞ってください。

性能を測定する
--------------

何かを改善する最初の手順は、それを測定することです。

基本的な性能測定
^^^^^^^^^^^^^^^^

外界とのやり取りに対する性能を、直接測定できることがあります。たとえば、一般的なネットワーク性能を測る例として :example:`wifi/iperf` と :example:`ethernet/iperf` があります。オシロスコープやロジックアナライザを使い、デバイスの周辺機能とのやり取りのタイミングを測ることもできます。

それ以外の方法として、タイミングを測るコードを追加できます。

.. code-block:: c

    #include "esp_timer.h"

    void measure_important_function(void) {
        const unsigned MEASUREMENTS = 5000;
        uint64_t start = esp_timer_get_time();

        for (int retries = 0; retries < MEASUREMENTS; retries++) {
            important_function(); // This is the thing you need to measure
        }

        uint64_t end = esp_timer_get_time();

        printf("%u iterations took %llu milliseconds (%llu microseconds per invocation)\n",
               MEASUREMENTS, (end - start)/1000, (end - start)/MEASUREMENTS);
    }

対象を複数回実行すると、RTOS のコンテキストスイッチや測定のオーバーヘッドなどの要因を平均化できます。

- :cpp:func:`esp_timer_get_time` を使うと、マイクロ秒精度の実時間タイムスタンプが得られます。ただし、タイミング関数を呼ぶたびに、中程度のオーバーヘッドがあります。
- 標準の Unix 関数 ``gettimeofday()`` と ``utime()`` も使えます。ただし、オーバーヘッドは少し大きくなります。
- それ以外に、``hal/cpu_hal.h`` をインクルードして HAL 関数 ``cpu_hal_get_cycle_count()`` を呼ぶと、実行された CPU サイクル数が返ります。この関数はほかの方法よりオーバーヘッドが小さく、ごく短い実行時間を高い精度で測るのに向いています。

  .. only:: SOC_HP_CPU_HAS_MULTIPLE_CORES

      CPU サイクルはコアごとに数えます。この方法は、割り込みハンドラーから、または単一のコアにピン留めしたタスクからだけ使ってください。

- 「マイクロベンチマーク」（1～2 ミリ秒未満で終わる、ごく小さなコードだけを測ること）では、バイナリによってフラッシュキャッシュの挙動が変わり、測定時間に大きなばらつきが出ることがあります。バイナリの配置が変わると、特定の実行列でキャッシュミスの出方が変わるためです。テストコードが大きくなると、この影響は通常なら平均化されます。ベンチマークで小さな関数を複数回実行すると、フラッシュキャッシュミスの影響を減らせます。別の方法として、このコードを IRAM へ移します（:ref:`speed-targeted-optimizations` を参照）。

外部トレース
^^^^^^^^^^^^

英語版の `アプリケーションレベルのトレーストランスポート <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tracing/transports.html>`__ を使うと、コード自体への影響を最小限にして、コードの実行を測定できます。

タスク
^^^^^^

``CONFIG_FREERTOS_GENERATE_RUN_TIME_STATS`` を有効にすると、FreeRTOS API の :cpp:func:`vTaskGetRunTimeStats` で、各 FreeRTOS タスクが使ったプロセッサ時間の実行時情報を取得できます。

`SEGGER SystemView <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tracing/sysview.html#app-trace-system-behaviour-analysis-with-segger-systemview>`__ は、タスクの実行を可視化し、システム全体の性能上の問題や改善点を探すのに優れたツールです。

全体の速度を改善する
--------------------

次の最適化は、起動時間、スループット、レイテンシなど、ほぼすべてのコードの実行を改善します。

.. list::

    :esp32: - ``CONFIG_ESPTOOLPY_FLASHFREQ`` を 80 MHz に設定します。これは既定の 40 MHz の 2 倍であり、フラッシュからコードを読み込む速度と実行する速度が 2 倍になります。この設定を変える前に、{IDF_TARGET_NAME} とフラッシュチップを接続するボードまたはモジュールが、関係する温度範囲で 80 MHz 動作の定格を満たすことを確認してください。この情報はハードウェアのデータシートにあります。
    - ``CONFIG_ESPTOOLPY_FLASHMODE`` を QIO または QOUT モード（Quad I/O）に設定します。どちらも、既定の DIO モードと比べて、フラッシュからコードを読み込む速度と実行する速度がほぼ 2 倍になります。両方に対応している場合、QIO は QOUT よりわずかに速くなります。フラッシュチップの型番と、{IDF_TARGET_NAME} とフラッシュチップの間の電気的な接続の両方がクアッド I/O モードに対応している必要があります。対応していないと、SoC は正しく動作しません。
    - ``CONFIG_COMPILER_OPTIMIZATION`` を ``Optimize for performance (-O2)`` に設定します。既定の設定と比べてバイナリサイズがわずかに増えることがありますが、一部のコードの性能はほぼ確実に上がります。コードに C または C++ の未定義動作が含まれている場合、コンパイラの最適化レベルを上げると、それまでは現れなかった不具合が表面化することがあります。
    :SOC_ASSIST_DEBUG_SUPPORTED: - ``CONFIG_ESP_SYSTEM_HW_STACK_GUARD`` を無効にします。一部のコード、特にデバイスで割り込みが多発する場合の性能が、わずかに上がることがあります。
    :esp32: - アプリケーションが PSRAM を使い、ESP32 rev. 3（ECO3）を対象とする場合、``CONFIG_ESP32_REV_MIN`` を ``3`` に設定すると、PSRAM の不具合回避が無効になります。コードサイズが減り、全体の性能が上がります。
    :SOC_CPU_HAS_FPU: - 浮動小数点演算 ``float`` の使用を避けます。{IDF_TARGET_NAME} には単精度のハードウェア浮動小数点ユニットがありますが、浮動小数点の計算は整数の計算より常に遅くなります。可能なら、固定小数点表現、別の整数表現、または計算の一部を整数だけにしてから浮動小数点へ切り替える方法を使ってください。
    :not SOC_CPU_HAS_FPU: - 浮動小数点演算 ``float`` の使用を避けます。{IDF_TARGET_NAME} では、これらの計算はソフトウェアでエミュレートされるため、非常に遅くなります。可能なら、固定小数点表現、別の整数表現、または計算の一部を整数だけにしてから浮動小数点へ切り替える方法を使ってください。
    - 倍精度の浮動小数点演算 ``double`` の使用を避けます。これらの計算はソフトウェアでエミュレートされるため、非常に遅くなります。可能なら、整数ベースの表現か、単精度の浮動小数点を使ってください。


.. only:: esp32s2 or esp32s3 or esp32p4

    キャッシュサイズを変更する
    ^^^^^^^^^^^^^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} では、キャッシュサイズを大きくすると、ある程度まで全体の速度を上げられます。キャッシュミスの頻度を下げられる可能性があるためです。下に挙げる Kconfig オプションを使います。

    .. list::

        :esp32s2: - ``CONFIG_ESP32S2_INSTRUCTION_CACHE_SIZE``。
        :esp32s2: - ``CONFIG_ESP32S2_DATA_CACHE_SIZE``。
        :esp32s3: - ``CONFIG_ESP32S3_INSTRUCTION_CACHE_SIZE``。
        :esp32s3: - ``CONFIG_ESP32S3_DATA_CACHE_SIZE``。
        :esp32p4: - ``CONFIG_CACHE_L2_CACHE_SIZE``。


    .. note::

        キャッシュサイズを大きくすると、使える RAM の量も減ります。


.. only:: SOC_CACHE_L2_CACHE_SIZE_CONFIGURABLE

    .. note::

        {IDF_TARGET_NAME} では、L2 キャッシュサイズを Kconfig オプション ``CONFIG_CACHE_L2_CACHE_SIZE`` で設定できます。
        L2 キャッシュサイズを最小にすると、使える RAM は最大になりますが、キャッシュミスの頻度が増える可能性があります。
        L2 キャッシュサイズを最大にすると、キャッシュミスの頻度は下がる可能性がありますが、使える RAM は減ります。

ログのオーバーヘッドを減らす
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

標準出力はバッファされますが、バッファがいっぱいになると、ログ出力へデータを出せる速度がアプリケーションの上限になることがあります。起動時に大量のログを出す場合は特に関係しますが、ほかの時点でも同じ問題が起きます。解決方法は複数あります。

.. list::

    - アプリの ``CONFIG_LOG_DEFAULT_LEVEL`` を下げて、ログ出力の量を減らします（ブートローダー側の同等の設定は ``CONFIG_BOOTLOADER_LOG_LEVEL`` です）。バイナリサイズも減り、文字列の整形に使う CPU 時間も節約できます。
    :not SOC_USB_OTG_SUPPORTED: - ``CONFIG_ESP_CONSOLE_UART_BAUDRATE`` を上げて、ログ出力の速度を上げます。
    :SOC_USB_OTG_SUPPORTED: - ``CONFIG_ESP_CONSOLE_UART_BAUDRATE`` を上げて、ログ出力の速度を上げます。ただし、内蔵の USB-CDC を使っている場合、シリアルのスループットは設定したボーレートには依存しません。
    - アプリケーションがログレベルの動的な変更を必要とせず、タグを使ってモジュールごとにログを制御する必要もない場合は、``CONFIG_LOG_DYNAMIC_LEVEL_CONTROL`` を無効にし、``CONFIG_LOG_TAG_LEVEL_IMPL`` を変更することを検討してください。メモリ使用量が減り、アプリケーションのログ処理も約 10 倍速くなります。

推奨しない設定
^^^^^^^^^^^^^^

次のオプションも実行速度を上げますが、ファームウェアアプリケーションのデバッグがしにくくなり、不具合の重大さが増すことがあるため、推奨しません。

.. list::

   - ``CONFIG_COMPILER_OPTIMIZATION_ASSERTION_LEVEL`` を無効に設定します。ファームウェアのバイナリサイズも少し減ります。ただし、セキュリティに関するものを含め、ファームウェアの不具合の重大さが増すことがあります。特定の関数を最適化するためにこれが必要な場合は、そのソースファイル 1 つだけの先頭に ``#define NDEBUG`` を追加することを検討してください。

.. _speed-targeted-optimizations:


対象を絞った最適化
------------------

次の変更は、ファームウェアアプリケーションの選んだ部分の速度を上げます。

.. list::

    - 頻繁に実行するコードを IRAM へ移します。既定では、アプリのコードはすべてフラッシュキャッシュから実行されます。そのため、次の命令をフラッシュから読み込むあいだ、CPU がキャッシュミスで待つことがあります。IRAM へコピーされた関数は、起動時に一度読み込まれたあと、常に全速で実行されます。

      IRAM は限られた資源であり、IRAM を多く使うと使える DRAM が減ることがあります。コードを IRAM へ移すときは、方針を持って選んでください。詳細は英語版の `IRAM（命令 RAM） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/memory-types.html#iram>`__ を参照してください。

    - IRAM に置く必要のない個々のソースファイルでは、ジャンプテーブルの最適化を再び有効にできます。大きな ``switch cases`` のホットパスでは、これで性能が上がります。個々のソースファイルをコンパイルするときに ``-fjump-tables`` と ``-ftree-switch-conversion`` を追加する方法は、:ref:`component_build_control` を参照してください。

    - 多くの ESP-IDF コンポーネントとドライバーには、レイテンシを下げ速度を上げるため、性能が重要な関数を IRAM に置く設定オプションがあります。これらのオプション名は、通常 ``CONFIG_*_IN_IRAM``、``CONFIG_*_ISR_IN_IRAM``、``CONFIG_*_IRAM_OPT`` のような形です。例として、FreeRTOS 関数の ``CONFIG_FREERTOS_IN_IRAM``、Wi-Fi 処理の ``CONFIG_ESP_WIFI_IRAM_OPT``、UART の割り込み処理の ``CONFIG_UART_ISR_IN_IRAM``、SPI 処理の ``CONFIG_SPI_MASTER_ISR_IN_IRAM`` があります。これらのオプションは IRAM の使用量と速度を引き換えにします。アプリケーションの性能要件と、使える IRAM の空きに応じて、選んで使ってください。

起動時間を改善する
------------------

上に示した全体の性能改善に加えて、次のオプションを調整すると、起動時間を特に短くできます。

.. list::

   - ``CONFIG_LOG_DEFAULT_LEVEL`` と ``CONFIG_BOOTLOADER_LOG_LEVEL`` を最小にすると、起動時間に大きな影響があります。アプリの起動後にログを増やすには、``CONFIG_LOG_MAXIMUM_LEVEL`` も設定し、:cpp:func:`esp_log_level_set` を呼んで、より高いレベルのログを戻します。:example:`system/startup_time` の main 関数が、この方法を示しています。
   :SOC_RTC_FAST_MEM_SUPPORTED: - ディープスリープモードを使う場合、``CONFIG_BOOTLOADER_SKIP_VALIDATE_IN_DEEP_SLEEP`` を設定すると、スリープからのウェイクアップが速くなります。Secure Boot を使っている場合、これはセキュリティ上の妥協です。ウェイクアップ時に Secure Boot の検証が行われないためです。
   - ``CONFIG_BOOTLOADER_SKIP_VALIDATE_ON_POWER_ON`` を設定すると、パワーオンリセットからの起動のたびに行うバイナリの検証を省きます。短縮できる時間は、バイナリサイズとフラッシュの設定によります。フラッシュが予期せず壊れた場合、この設定にはいくらかのリスクがあります。このオプションを使う場合は、設定項目 （``CONFIG_BOOTLOADER_SKIP_VALIDATE_ON_POWER_ON``） のヘルプテキストを読み、説明と推奨事項を確認してください。
   - RTC の低速クロックの較正を無効にすると、起動時の時間を少し節約できます。無効にするには、``CONFIG_RTC_CLK_CAL_CYCLES`` を 0 に設定します。その結果、RTC の低速クロックをタイミング源として使うファームウェアの部分は、精度が下がります。
   :SOC_SPIRAM_SUPPORTED: - 外部メモリを使う場合（``CONFIG_SPIRAM`` が有効）、外部メモリのメモリテスト（``CONFIG_SPIRAM_MEMTEST``）を有効にすると、起動時間に大きな影響があります（テストするメモリ 4 MB あたり約 1 秒）。メモリテストを無効にすると、外部メモリをテストしない代わりに、起動時間が短くなります。
   :SOC_SPIRAM_SUPPORTED: - 外部メモリを使う場合（``CONFIG_SPIRAM`` が有効）、包括的なポイズニングを有効にすると、起動時間が長くなります（設定するメモリ 4 MiB あたり約 300 ミリ秒）。ヒープとして使うメモリ（外部メモリを含む）が、すべて既定値に設定されるためです。

サンプルプロジェクト :example:`system/startup_time` は、起動時間を最適化するよう事前に設定されています。ファイル :example_file:`system/startup_time/sdkconfig.defaults` に、これらの設定がすべて入っています。プロジェクト自身の ``sdkconfig`` ファイルの末尾にこれらを追記すると、設定をマージできます。ただし、各設定のドキュメントを先に読んでください。

タスクの優先度
--------------

ESP-IDF の FreeRTOS はリアルタイムオペレーティングシステムです。スループットが高いタスクやレイテンシが低いタスクには、すぐに実行できるよう高い優先度を与える必要があります。優先度は :cpp:func:`xTaskCreate` または :cpp:func:`xTaskCreatePinnedToCore` を呼ぶときに設定し、実行時には :cpp:func:`vTaskPrioritySet` で変更できます。

優先度の低いタスクが CPU を得られず、システム全体に問題が起きないように、タスクが CPU を明け渡すことも必要です。明け渡しには、:cpp:func:`vTaskDelay`、``sleep()``、またはセマフォ、キュー、タスク通知などでのブロックを使います。`タスクウォッチドッグタイマー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/wdts.html#task-watchdog-timer>`__ は、タスクが CPU を得られない状態を自動で検出する仕組みです。ただし、TWDT のタイムアウトは、必ずしも問題を意味しません。ファームウェアの正しい動作として、長い計算が必要なことがあるためです。その場合は、TWDT のタイムアウトを調整するか、TWDT 自体を無効にする必要があります。

.. _built-in-task-priorities:

組み込みタスクの優先度
^^^^^^^^^^^^^^^^^^^^^^

ESP-IDF は、固定の優先度で多数のシステムタスクを起動します。起動処理のあいだに自動で始まるものもあれば、アプリケーションファームウェアが特定の機能を初期化したときだけ始まるものもあります。性能を最適化するには、アプリケーションのタスク優先度を適切に構成し、システムタスクによってタスクが遅れないようにし、同時にシステムタスクが CPU を得られずにシステムのほかの機能へ影響しないようにしてください。

そのために、特定のタスクを分割する必要があることがあります。たとえば、時間的に重要な処理は優先度の高いタスクまたは割り込みハンドラーで行い、時間的に重要でない部分は優先度の低いタスクで行います。

ヘッダー :idf_file:`components/esp_system/include/esp_task.h` には、組み込みの ESP-IDF タスクシステムが使う優先度レベルのマクロがあります。システムタスクの詳細は :ref:`freertos_system_tasks` を参照してください。

よく使う優先度は次のとおりです。

.. Note: the following two lists should be kept the same, but the second list also shows CPU affinities

.. only:: not SOC_HP_CPU_HAS_MULTIPLE_CORES

    .. list::

        - `app_main タスク <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/startup.html#app-main-task>`__ は app_main 関数を実行し、優先度は最低（1）です。
        - 英語版の `ESP タイマー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_timer.html>`__ のシステムタスクは、タイマーイベントを管理してコールバックを実行し、優先度は高いです（22、``ESP_TASK_TIMER_PRIO``）。
        - FreeRTOS のタイマーコールバックを処理する FreeRTOS Timer Task は、スケジューラの初期化時に作られ、タスク優先度は最低（1）です。優先度は設定可能 （``CONFIG_FREERTOS_TIMER_TASK_PRIORITY``） です。
        - 英語版の `イベントループ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_event.html>`__ のシステムタスクは、既定のシステムイベントループを管理してコールバックを実行し、優先度は高いです（20、``ESP_TASK_EVENT_PRIO``）。この構成が使われるのは、アプリケーションが :cpp:func:`esp_event_loop_create_default` を呼ぶ場合だけです。代わりに、独自のタスク構成で :cpp:func:`esp_event_loop_create` を呼ぶこともできます。
        - 英語版の `lwIP <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/lwip.html>`__ の TCP/IP タスクの優先度は高いです（18、``ESP_TASK_TCPIP_PRIO``）。
        :SOC_WIFI_SUPPORTED: - :doc:`/api-guides/wifi-driver/index` タスクの優先度は高いです（23）。
        :SOC_WIFI_SUPPORTED: - Wi-Fi の wpa_supplicant コンポーネントは、Wi-Fi Protected Setup (WPS)、WPA2 EAP-TLS、Device Provisioning Protocol (DPP)、または BSS Transition Management (BTM) の機能を使っているあいだ、専用のタスクを作ることがあります。これらのタスクの優先度は、すべて低いです（2）。
        :SOC_BT_SUPPORTED: - `ブルートゥースコントローラ VHCI <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/controller_vhci.html>`__ タスクの優先度は高いです（23、``ESP_TASK_BT_CONTROLLER_PRIO``）。ブルートゥースコントローラは、低いレイテンシで要求に応答する必要があります。そのため、システム内で最も優先度の高いタスクの一つにしてください。
        :SOC_BT_SUPPORTED: - `NimBLE（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/nimble/index.html>`__ タスクの優先度は高いです（21）。
        - Ethernet ドライバーは、MAC が Ethernet フレームを受信するためのタスクを作ります。既定の構成 ``ETH_MAC_DEFAULT_CONFIG`` を使う場合、優先度は中程度から高めです（15）。Ethernet MAC を初期化するときに、独自の :cpp:class:`eth_mac_config_t` 構造体を渡すと、この設定を変更できます。
        - ``mDNS`` サービスのタスク優先度は、`性能の最適化 <https://docs.espressif.com/projects/esp-protocols/mdns/docs/latest/en/index.html#performance-optimization>`__ を確認してください。

.. only:: SOC_HP_CPU_HAS_MULTIPLE_CORES

    .. list::

        - `app_main タスク <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/startup.html#app-main-task>`__ は app_main 関数を実行し、優先度は最低（1）です。このタスクは、既定ではコア 0 にピン留めされます。ピン留め先は設定可能 （``CONFIG_ESP_MAIN_TASK_AFFINITY``） です。
        - 英語版の `ESP タイマー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_timer.html>`__ のシステムタスクは、高精度タイマーのイベントを管理してコールバックを実行し、優先度は高いです（22、``ESP_TASK_TIMER_PRIO``）。このタスクはコア 0 にピン留めされます。
        - FreeRTOS のタイマーコールバックを処理する FreeRTOS Timer Task は、スケジューラの初期化時に作られ、タスク優先度は最低（1）です。優先度は設定可能 （``CONFIG_FREERTOS_TIMER_TASK_PRIORITY``） です。このタスクはコア 0 にピン留めされます。
        - 英語版の `イベントループ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_event.html>`__ のシステムタスクは、既定のシステムイベントループを管理してコールバックを実行し、優先度は高いです（20、``ESP_TASK_EVENT_PRIO``）。コア 0 にピン留めされます。この構成が使われるのは、アプリケーションが :cpp:func:`esp_event_loop_create_default` を呼ぶ場合だけです。代わりに、独自のタスク構成で :cpp:func:`esp_event_loop_create` を呼ぶこともできます。
        - 英語版の `lwIP <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/lwip.html>`__ の TCP/IP タスクの優先度は高いです（18、``ESP_TASK_TCPIP_PRIO``）。どのコアにもピン留めされません。ピン留め先は設定可能 （``CONFIG_LWIP_TCPIP_TASK_AFFINITY``） です。
        :SOC_WIFI_SUPPORTED: - :doc:`/api-guides/wifi-driver/index` タスクの優先度は高いです（23）。既定ではコア 0 にピン留めされます。ピン留め先は設定可能 （``CONFIG_ESP_WIFI_TASK_CORE_ID``） です。
        :SOC_WIFI_SUPPORTED: - Wi-Fi の wpa_supplicant コンポーネントは、Wi-Fi Protected Setup (WPS)、WPA2 EAP-TLS、Device Provisioning Protocol (DPP)、または BSS Transition Management (BTM) の機能を使っているあいだ、専用のタスクを作ることがあります。これらのタスクの優先度はすべて低く（2）、どのコアにもピン留めされません。
        :SOC_BT_SUPPORTED: - `ブルートゥースコントローラ VHCI <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/controller_vhci.html>`__ タスクの優先度は高いです（23、``ESP_TASK_BT_CONTROLLER_PRIO``）。既定ではコア 0 にピン留めされます。ピン留め先は設定可能 （``{IDF_TARGET_CONTROLLER_CORE_CONFIG}``） です。ブルートゥースコントローラは、低いレイテンシで要求に応答する必要があります。そのため、単一の CPU に割り当てられたタスクの中で、常に最も優先度の高いものの一つにしてください。
        :SOC_BT_SUPPORTED: - `NimBLE（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/nimble/index.html>`__ タスクの優先度は高いです（21）。既定ではコア 0 にピン留めされます。ピン留め先は設定可能 （``CONFIG_BT_NIMBLE_PINNED_TO_CORE_CHOICE``） です。
        :esp32: - `Bluetooth API（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/index.html>`__ は、使用時に複数のタスクを作ります。
               - スタックのイベントコールバックタスク（"BTC"）の優先度は高いです（19）。
               - スタックの BTU レイヤータスクの優先度は高いです（20）。
               - ホスト HCI のホストタスクの優先度は高いです（22）。

               Bluedroid のタスクはすべて同じコアにピン留めされます。既定はコア 0 で、ピン留め先は設定可能 （``CONFIG_BT_BLUEDROID_PINNED_TO_CORE_CHOICE``） です。

        - Ethernet ドライバーは、MAC が Ethernet フレームを受信するためのタスクを作ります。既定の構成 ``ETH_MAC_DEFAULT_CONFIG`` を使う場合、優先度は中程度から高め（15）で、タスクはどのコアにもピン留めされません。Ethernet MAC を初期化するときに、独自の :cpp:class:`eth_mac_config_t` 構造体を渡すと、これらの設定を変更できます。
        - ``mDNS`` サービスのタスク優先度は、`性能の最適化 <https://docs.espressif.com/projects/esp-protocols/mdns/docs/latest/en/index.html#performance-optimization>`__ を確認してください。


アプリケーションのタスク優先度を選ぶ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. only:: not SOC_HP_CPU_HAS_MULTIPLE_CORES

    .. only:: SOC_WIFI_SUPPORTED or SOC_BT_SUPPORTED or SOC_IEEE802154_SUPPORTED

        一般に、組み込みの {IDF_TARGET_RF_TYPE} 処理より高い優先度をタスクに設定することは推奨しません。CPU を奪うと、システムが不安定になることがあるためです。

    ネットワークを使わない、非常に短く、タイミングが重要な処理には、最高優先度（24）の ISR、または実行時間がごく短いバーストだけに制限したタスクを使います。

    .. only:: SOC_WIFI_SUPPORTED or SOC_BT_SUPPORTED or SOC_IEEE802154_SUPPORTED

        優先度 19 を選ぶと、下位層の {IDF_TARGET_RF_TYPE} 機能は遅延なく動作でき、それでも lwIP の TCP/IP スタックや、時間的な重要性がより低い内部機能より先に実行されます。ネットワーク処理を行わない、時間的に重要なタスクには、これが最良の選択です。

    TCP/IP のネットワーク処理を行うタスクは、優先度の反転を避けるため、lwIP の TCP/IP タスク（18）より低い優先度で実行してください。

.. only:: not SOC_HP_CPU_HAS_MULTIPLE_CORES

    いくつかの例外、特に重要なものとして lwIP の TCP/IP タスクを除き、既定の構成ではほとんどの組み込みタスクがコア 0 にピン留めされます。そのため、アプリケーションは優先度の高いタスクをコア 1 に置きやすくなります。優先度 19 以上を使うと、アプリケーションタスクは、どの組み込みタスクにもプリエンプトされずにコア 1 で実行できます。各 CPU で動くタスクをさらに分離するには、lwIP タスク （``CONFIG_LWIP_TCPIP_TASK_AFFINITY``） を、どちらのコアでも動ける状態ではなく、コア 0 だけで動くように設定します。ほかにどのようなタスクが動いているかによって、TCP/IP の合計スループットが下がることがあります。

    .. only:: SOC_WIFI_SUPPORTED or SOC_BT_SUPPORTED or SOC_IEEE802154_SUPPORTED

        一般に、コア 0 のタスク優先度を、組み込みの {IDF_TARGET_RF_TYPE} 処理より高く設定することは推奨しません。CPU を奪うと、システムが不安定になることがあるためです。優先度 19 とコア 0 を選ぶと、下位層の {IDF_TARGET_RF_TYPE} 機能は遅延なく動作でき、それでも lwIP の TCP/IP スタックや、時間的な重要性がより低い内部機能より先に実行されます。これは、ネットワーク処理を行わない、時間的に重要なタスクの選択肢です。TCP/IP のネットワーク処理を行うタスクは、優先度の反転を避けるため、lwIP の TCP/IP タスク（18）より低い優先度で実行してください。

    .. note::

        組み込みの ESP-IDF タスクより常に優先してタスクを実行させるために、そのタスクをコア 1 にピン留めする必要はありません。代わりに、タスクをピン留めせず、優先度を 17 以下にします。そのコアでより優先度の高い組み込みタスクが動いていなければ、タスクはコア 0 でも実行できます。ピン留めしないタスクを使うと、CPU 全体の使用率は上がりますが、タスクスケジューリングの見通しは複雑になります。

.. note::

    内蔵の SPI フラッシュチップへ書き込むあいだ、タスクの実行は常に完全に停止します。実行を続けるのは、英語版の `IRAM セーフな割り込みハンドラー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/spi_flash_concurrency.html#iram-safe-interrupt-handlers>`__ だけです。

割り込み性能を改善する
----------------------

ESP-IDF は、割り込みのプリエンプトに対応した動的な `割り込みの割り当て <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/intr_alloc.html>`__ に対応しています。システム内の各割り込みには優先度があり、優先度の高い割り込みは優先度の低い割り込みをプリエンプトします。

タスクがクリティカルセクションの中にいない限り、割り込みハンドラーはどのタスクよりも優先して実行されます。そのため、割り込みハンドラーの実行に使う時間を最小にすることが重要です。

特定の割り込みハンドラーで最良の性能を得るには、次のようにします。

.. list::

    - :cpp:func:`esp_intr_alloc` を呼ぶときに、``ESP_INTR_FLAG_LEVEL2`` や ``ESP_INTR_FLAG_LEVEL3`` のようなフラグを使い、より重要な割り込みにより高い優先度を割り当てます。
    :SOC_HP_CPU_HAS_MULTIPLE_CORES: - 組み込みの {IDF_TARGET_RF_TYPE} タスクが動くよう設定されていない CPU に、割り込みを割り当てます。既定では、コア 1 に割り当てるということです。:ref:`built-in-task-priorities` を参照してください。割り込みは、:cpp:func:`esp_intr_alloc` を呼び出した CPU と同じ CPU に割り当てられます。
    - 割り込みハンドラー全体を IRAM から実行できることが確かな場合は、:cpp:func:`esp_intr_alloc` を呼ぶときに ``ESP_INTR_FLAG_IRAM`` フラグを設定して割り込みを割り当てます（英語版の `IRAM セーフな割り込みハンドラー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/spi_flash_concurrency.html#iram-safe-interrupt-handlers>`__ を参照）。アプリケーションファームウェアが内蔵 SPI フラッシュへ書き込むとき、割り込みが一時的に無効になることを防げます。
    - 割り込みハンドラーが IRAM セーフでなくても、頻繁に実行されるなら、ハンドラー関数をとにかく IRAM へ移すことを検討してください。割り込みコードの実行時にフラッシュキャッシュミスが起きる可能性を最小にできます（:ref:`speed-targeted-optimizations` を参照）。ハンドラーの一部だけが IRAM にあることが保証される場合は、割り込みを IRAM セーフとして印付ける ``ESP_INTR_FLAG_IRAM`` フラグを付けなくても、これを行えます。

.. _improve-network-speed:

ネットワーク速度を改善する
--------------------------

.. list::

    :SOC_WIFI_SUPPORTED: * Wi-Fi については、英語版の `Wi-Fi の性能を改善する <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-driver/wifi-performance-and-power-save.html#how-to-improve-wi-fi-performance>`__ と `Wi-Fi のバッファ使用量 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-driver/wifi-performance-and-power-save.html#wifi-buffer-usage>`__ を参照してください。
    * lwIP TCP/IP については、英語版の `性能の最適化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/lwip.html#lwip-performance>`__ を参照してください。
    :SOC_WIFI_SUPPORTED: * :example:`wifi/iperf` の例には、通常は RAM 使用量が増える代わりに、Wi-Fi TCP/IP のスループットを強く最適化した構成が入っています。これらのオプションをすべて追加するには、:example_file:`wifi/iperf/sdkconfig.defaults`、:example_file:`wifi/iperf/sdkconfig.defaults.{IDF_TARGET_PATH_NAME}`、:example_file:`wifi/iperf/sdkconfig.ci.99` の内容を、プロジェクトの ``sdkconfig`` ファイルへ追記します。これらのオプションの一部には、デバッグのしやすさが下がる、ファームウェアサイズが増える、メモリ使用量が増える、ほかの機能の性能が下がる、といったトレードオフがあることがあります。最良の結果を得るには、上でリンクしたドキュメントを読み、どのオプションがアプリに最も適するかを、関連する情報から判断してください。
    :SOC_EMAC_SUPPORTED: * :example:`ethernet/iperf` の例には、通常は RAM 使用量が増える代わりに、Ethernet TCP/IP のスループットを強く最適化した構成が入っています。詳細は :example_file:`ethernet/iperf/sdkconfig.defaults` を確認してください。これらのオプションの一部には、デバッグのしやすさが下がる、ファームウェアサイズが増える、メモリ使用量が増える、ほかの機能の性能が下がる、といったトレードオフがあることがあります。最良の結果を得るには、上でリンクしたドキュメントを読み、どのオプションがアプリに最も適するかを、関連する情報から判断してください。

I/O 性能を改善する
------------------

``read`` や ``write`` のような、プラットフォーム固有のバッファなしシステムコールの代わりに、``fread`` や ``fwrite`` のような標準 C ライブラリ関数を使うと、性能が下がることがあります。

``fread`` と ``fwrite`` は、速度より移植性を目的に設計されており、バッファを使う性質のため、いくらかのオーバーヘッドがあります。この 2 つの関数の使い方は、例 :example:`storage/fatfs/getting_started` を確認してください。

一方、``read`` と ``write`` は標準の POSIX API であり、VFS 経由で FatFs を扱うときに直接使えます。下位の実装は ESP-IDF が行います。この 2 つの関数の使い方は、例 :example:`storage/fatfs/fs_operations` を確認してください。

追加のヒントを下に示します。さらに詳しくは :doc:`/api-reference/storage/fatfs` を参照してください。

.. list::

    - 読み書き要求の最大サイズは、FatFs のクラスタサイズ（アロケーションユニットサイズ）と同じです。
    - 性能を良くするには、``fread`` と ``fwrite`` より ``read`` と ``write`` を優先してください。
    - ``fread`` や ``fgets`` のようなバッファ付き読み取り関数を速くするには、ファイルバッファのサイズを大きくすることを検討してください。Newlib の既定サイズは 128 バイトですが、4096、8192、または 16384 バイトに増やせます。特定のファイルポインタに対しては ``setvbuf`` 関数で局所的に行い、全体に対しては ``CONFIG_FATFS_VFS_FSTAT_BLKSIZE`` の設定を変更して行えます。

        .. note::

            バッファサイズを大きくすると、ヒープメモリの使用量も増えます。
