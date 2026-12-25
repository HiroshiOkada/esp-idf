スリープモード
================

:link_to_translation:`en:[English]`

{IDF_TARGET_SPI_POWER_DOMAIN:default="VDD_SPI", esp32="VDD_SDIO"}
{IDF_TARGET_RTC_POWER_DOMAIN:default="VDD3P3_RTC", esp32c5="VDDPST1", esp32c6="VDDPST1", esp32c61="VDDPST1", esp32p4="VDD_LP"}

概要
------

{IDF_TARGET_NAME} は、2 つの主要な省電力モードに対応しています。ライトスリープとディープスリープです。アプリケーションが使う機能に応じて、いくつかのサブスリープモードがあります。これらのスリープモードとサブスリープモードは :ref:`sleep_modes` を参照してください。さらに、消費電力を下げるためのパワーダウンのオプションを設定できます。詳細は :ref:`power_down_options` を参照してください。

スリープモードには、いくつかのウェイクアップソースがあります。これらは組み合わせることもでき、いずれかのソースがトリガーされるとチップはウェイクアップします。:ref:`api-reference-wakeup-source` は、これらのウェイクアップソースと設定 API を詳しく説明します。

パワーダウンのオプションとウェイクアップソースの設定は任意です。スリープモードに入る前であれば、いつでも設定できます。

そのあと、アプリケーションはスリープ開始 API を呼び、いずれかのスリープモードに入ります。詳細は :ref:`enter_sleep` を参照してください。ウェイクアップ条件を満たすと、アプリケーションはスリープから起きます。ウェイクアップ原因の取得は :ref:`wakeup_cause` を、ウェイクアップ後のウェイクアップソースの扱いは :ref:`disable_sleep_wakeup_source` を参照してください。

.. _sleep_modes:

スリープモード
----------------

ライトスリープモードでは、デジタル周辺機能、RAM の大部分、および CPU はクロックがゲートされ、供給電圧が下がります。ライトスリープから出ると、デジタル周辺機能、RAM、CPU は動作を再開し、内部状態は保持されます。

ディープスリープモードでは、CPU、RAM の大部分、および APB_CLK からクロックが供給されるデジタル周辺機能すべての電源が切れます。チップのうち、電源が入ったままの部分は次だけです。

    .. list::

        - RTC コントローラ
        :SOC_ULP_SUPPORTED: - ULP コプロセッサ
        :SOC_RTC_FAST_MEM_SUPPORTED: - RTC FAST メモリ
        :SOC_RTC_SLOW_MEM_SUPPORTED: - RTC SLOW メモリ

.. only:: SOC_WIFI_SUPPORTED and SOC_BT_SUPPORTED

    Wi-Fi / Bluetooth とスリープモード
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ディープスリープとライトスリープでは、無線周辺機能の電源が切れます。ディープスリープまたはライトスリープに入る前に、アプリケーションは適切な呼び出しで Wi-Fi と Bluetooth を無効にする必要があります（:cpp:func:`nimble_port_stop`、:cpp:func:`nimble_port_deinit`、:cpp:func:`esp_bluedroid_disable`、:cpp:func:`esp_bluedroid_deinit`、:cpp:func:`esp_bt_controller_disable`、:cpp:func:`esp_bt_controller_deinit`、:cpp:func:`esp_wifi_stop`）。これらの関数を呼ばなくても、ディープスリープまたはライトスリープでは Wi-Fi と Bluetooth の接続は維持されません。

    Wi-Fi / Bluetooth の接続を維持する必要がある場合は、Wi-Fi / Bluetooth の Modem-sleep モードと自動ライトスリープ機能を有効にしてください（英語版の `電源管理 API <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/power_management.html>`_ を参照）。これにより、Wi-Fi / Bluetooth ドライバーが必要としたときにシステムがスリープから自動的にウェイクアップし、接続を維持できます。

.. only:: SOC_WIFI_SUPPORTED and not SOC_BT_SUPPORTED

    Wi-Fi とスリープモード
    ^^^^^^^^^^^^^^^^^^^^^^^^

    ディープスリープとライトスリープでは、無線周辺機能の電源が切れます。ディープスリープまたはライトスリープに入る前に、アプリケーションは適切な呼び出しで Wi-Fi を無効にする必要があります（:cpp:func:`esp_wifi_stop`）。この関数を呼ばなくても、ディープスリープまたはライトスリープでは Wi-Fi の接続は維持されません。

    Wi-Fi の接続を維持する必要がある場合は、Wi-Fi の Modem-sleep モードと自動ライトスリープ機能を有効にしてください（英語版の `電源管理 API <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/power_management.html>`_ を参照）。これにより、Wi-Fi ドライバーが必要としたときにシステムがスリープから自動的にウェイクアップし、AP への接続を維持できます。

.. only:: esp32s2 or esp32s3 or esp32c2 or esp32c3

    サブスリープモード
    ^^^^^^^^^^^^^^^^^^^^

    下の表は、最初の行にサブスリープモードを、最初の列にそれらが対応する機能を示します。より多くの機能に対応するモードは、スリープ中の消費電力が大きくなることがあります。スリープシステムは、ユーザーが必要とする機能をすべて満たしつつ、消費電力が最も少ないモードを自動的に選びます。

    ディープスリープ:

    .. list-table::
       :widths: auto
       :header-rows: 2

       * -
         - DSLP_ULTRA_LOW
         - DSLP_DEFAULT
         - DSLP_8MD256/
       * -
         -
         -
         - DSLP_ADC_TSENS
       * - ULP / タッチセンサー（ESP32-S2 と ESP32-S3 のみ）
         - Y
         - Y
         - Y
       * - 高温時の RTC IO 入力 / RTC メモリ
         -
         - Y
         - Y
       * - ADC_TSEN_MONITOR
         -
         -
         - Y
       * - RTC_SLOW_CLK のクロック源としての 8MD256
         -
         -
         - Y

    機能:

    1. 高温時の RTC IO 入力 / RTC メモリ（実験的）: RTC IO を入力ピンとして使うか、高温で RTC メモリを使います。これらの機能を無効にすると、チップは超低消費電力モードに入れます。API :cpp:func:`esp_sleep_sub_mode_config` に引数 `ESP_SLEEP_ULTRA_LOW_MODE` を渡して制御します。

    2. ADC_TSEN_MONITOR: モニタモードで ADC / 温度センサーを使います（ULP が制御します）。API :cpp:func:`ulp_adc_init` またはその上位 API で有効になります。モニタモードのある ESP32-S2 と ESP32-S3 だけで使えます。

    3. RTC_SLOW_CLK のクロック源としての 8MD256: Kconfig オプション ``CONFIG_RTC_CLK_SRC_INT_8MD256`` で 8MD256 を RTC_SLOW_CLK のクロック源に選ぶと、ディープスリープ中にチップはこのサブスリープモードへ自動的に入ります。

    ライトスリープ:

    .. list-table::
       :widths: auto
       :header-rows: 2

       * -
         - LSLP_DEFAULT
         - LSLP_ADC_TSENS
         - LSLP_8MD256
         - LSLP_LEDC8M/
       * -
         -
         -
         -
         - LSLP_XTAL_FPU
       * - ULP / タッチセンサー（ESP32-S2 と ESP32-S3 のみ）
         - Y
         - Y
         - Y
         - Y
       * - 高温時の RTC IO 入力 / RTC メモリ
         - Y
         - Y
         - Y
         - Y
       * - ADC_TSEN_MONITOR
         -
         - Y
         - Y
         - Y
       * - RTC_SLOW_CLK のクロック源としての 8MD256
         -
         -
         - Y
         - Y
       * - デジタル周辺機能が使う 8 MHz RC クロック源
         -
         -
         -
         - Y
       * - XTAL クロックをオンのままにする
         -
         -
         -
         - Y

    機能: （上のディープスリープモードの 8MD256 と ADC_TSEN_MONITOR の機能も参照）

    1. デジタル周辺機能が使う 8 MHz RC クロック源: 現在、ライトスリープ中にこのクロック源を使うのは LEDC だけです。LEDC がこのクロック源を選ぶと、この機能は自動的に有効になります。

    2. XTAL クロックをオンのままにする: ライトスリープ中も XTAL クロックをオンに保ちます。``ESP_PD_DOMAIN_XTAL`` 電源ドメインで制御します。

    .. only:: esp32s2

        {IDF_TARGET_NAME} は、LSLP_8MD256、LSLP_LEDC8M、LSLP_XTAL_FPU の機能に同じ電力モードを使います。

    .. only:: esp32s3

        {IDF_TARGET_NAME} の既定モードは、すでに ADC_TSEN_MONITOR 機能に対応しています。

    .. only:: esp32c2 or esp32c3

        {IDF_TARGET_NAME} には、ADC_TSEN_MONITOR 機能も LSLP_ADC_TSENS 機能もありません。

.. _api-reference-wakeup-source:

ウェイクアップソース
----------------------

ウェイクアップソースは、``esp_sleep_enable_X_wakeup`` API で有効にできます。ウェイクアップのあと、ウェイクアップソースは無効になりません。不要になった場合は、:cpp:func:`esp_sleep_disable_wakeup_source` API で無効にできます。:ref:`disable_sleep_wakeup_source` を参照してください。

{IDF_TARGET_NAME} が対応するウェイクアップソースは、次のとおりです。

タイマー
^^^^^^^^^^

RTC コントローラには内蔵タイマーがあり、あらかじめ定めた時間のあとチップをウェイクアップできます。時間はマイクロ秒の精度で指定しますが、実際の分解能は RTC_SLOW_CLK に選んだクロック源によります。

.. only:: SOC_ULP_SUPPORTED

    RTC クロックの選択肢の詳細は、**{IDF_TARGET_NAME} テクニカルリファレンスマニュアル** > **ULP コプロセッサ** [`PDF <{IDF_TARGET_TRM_EN_URL}#ulp>`__] を参照してください。

このウェイクアップモードでは、スリープ中に RTC 周辺機能や RTC メモリの電源を入れておく必要はありません。

:cpp:func:`esp_sleep_enable_timer_wakeup` 関数で、タイマーによるスリープからのウェイクアップを有効にできます。

.. only:: SOC_PM_SUPPORT_TOUCH_SENSOR_WAKEUP

    タッチパッド
    ^^^^^^^^^^^^^^

    RTC IO モジュールには、タッチセンサーの割り込みが起きたときにウェイクアップをトリガーするロジックがあります。タッチセンサーの割り込みからウェイクアップするには、チップがディープスリープまたはライトスリープに入る前に、タッチパッドの割り込みを設定する必要があります。

    .. only:: esp32

        ESP32 のリビジョン 0 と 1 は、RTC 周辺機能の電源を強制的にオンにしない場合にだけ、このウェイクアップモードに対応します（ESP_PD_DOMAIN_RTC_PERIPH を ESP_PD_OPTION_AUTO にします）。

    :cpp:func:`esp_sleep_enable_touchpad_wakeup` 関数で、このウェイクアップソースを有効にできます。

.. only:: SOC_PM_SUPPORT_EXT0_WAKEUP

    外部ウェイクアップ（``ext0``）
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    RTC IO モジュールには、いずれかの RTC GPIO が定められた論理レベルになったときにウェイクアップをトリガーするロジックがあります。RTC IO は RTC 周辺機能の電源ドメインの一部です。このウェイクアップソースを要求すると、ディープスリープ中も RTC 周辺機能の電源は入ったままになります。

    このモードでは RTC IO モジュールが有効になるため、内部プルアップまたはプルダウン抵抗も使えます。:cpp:func:`esp_deep_sleep_start` を呼ぶ前に、:cpp:func:`rtc_gpio_pullup_en` と :cpp:func:`rtc_gpio_pulldown_en` 関数でアプリケーションから設定する必要があります。

    .. only:: esp32

        ESP32 のリビジョン 0 と 1 では、このウェイクアップソースは ULP およびタッチのウェイクアップソースと互換性がありません。

    :cpp:func:`esp_sleep_enable_ext0_wakeup` 関数で、このウェイクアップソースを有効にできます。

    .. warning::

        スリープからウェイクアップしたあと、ウェイクアップに使った IO パッドは RTC IO として設定されます。このパッドをデジタル GPIO として使う前に、:cpp:func:`rtc_gpio_deinit` 関数で設定し直す必要があります。

.. only:: SOC_PM_SUPPORT_EXT1_WAKEUP

    .. _sleep-ext1-wakeup:

    外部ウェイクアップ（``ext1``）
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    RTC コントローラには、複数の RTC GPIO を使ってウェイクアップをトリガーするロジックがあります。ext1 ウェイクアップのトリガーには、次の 2 つの論理関数のいずれかを使えます。

    .. only:: esp32

        - 選んだピンのいずれかが High ならウェイクアップする（``ESP_EXT1_WAKEUP_ANY_HIGH``）
        - 選んだピンがすべて Low ならウェイクアップする（``ESP_EXT1_WAKEUP_ALL_LOW``）

    .. only:: not esp32

        - 選んだピンのいずれかが High ならウェイクアップする（``ESP_EXT1_WAKEUP_ANY_HIGH``）
        - 選んだピンのいずれかが Low ならウェイクアップする（``ESP_EXT1_WAKEUP_ANY_LOW``）

    このウェイクアップソースは RTC コントローラが制御します。RTC 周辺機能の電源が切れていても、ウェイクアップに対応します。スリープモード中は、RTC IO がある RTC 周辺機能の電源ドメインの電源が切れますが、ESP-IDF はシステムがスリープモードに入る前にウェイクアップピンの状態を自動的にロックし、スリープモードから出るときにロックを解除します。そのため、ウェイクアップピンの内部プルアップまたはプルダウン抵抗は、引き続き設定できます::

        esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_ON);
        rtc_gpio_pullup_dis(gpio_num);
        rtc_gpio_pulldown_en(gpio_num);

    ``RTC_PERIPH`` ドメインを切る場合は、HOLD 機能を使い、スリープ中もピンのプルアップとプルダウンを維持します。システムがスリープモードに入る前に、HOLD 機能がピンに対して内部で働きます。これで消費電力をさらに減らせます::

        rtc_gpio_pullup_dis(gpio_num);
        rtc_gpio_pulldown_en(gpio_num);

    一部のチップには ``RTC_PERIPH`` ドメインがありません。その場合、スリープモード中のピンのプルアップとプルダウンを維持するには、HOLD 機能だけを使えます::

        gpio_pullup_dis(gpio_num);
        gpio_pulldown_en(gpio_num);

    :cpp:func:`esp_sleep_enable_ext1_wakeup_io` 関数で、ext1 ウェイクアップ IO を追加し、対応するウェイクアップレベルを設定できます。

    :cpp:func:`esp_sleep_disable_ext1_wakeup_io` 関数で、ext1 ウェイクアップ IO を取り除けます。

    .. only:: SOC_PM_SUPPORT_EXT1_WAKEUP_MODE_PER_PIN

        RTC コントローラは、設定可能な IO が同時に異なるウェイクアップレベルを使える、ウェイクアップのトリガーにも対応しています。:cpp:func:`esp_sleep_enable_ext1_wakeup_io` で設定できます。

    .. only:: not SOC_PM_SUPPORT_EXT1_WAKEUP_MODE_PER_PIN

        .. note::

           ハードウェアの制限により、EXT1 ウェイクアップに複数の IO を使う場合、IO ごとに異なるウェイクアップレベルを設定することはできません。:cpp:func:`esp_sleep_enable_ext1_wakeup_io` には、対応する検査の仕組みがあります。

    .. warning::

        - EXT1 ウェイクアップを使うと、IO パッドは RTC IO として設定されます。これらのパッドをデジタル GPIO として使う前に、:cpp:func:`rtc_gpio_deinit` 関数を呼んで設定し直す必要があります。

        - RTC 周辺機能をパワーダウンする設定の場合（既定はこれです）、スリープに入る前にウェイクアップ IO はホールド状態になります。そのため、ライトスリープからウェイクアップしたあと、ピンを設定し直すには ``rtc_gpio_hold_dis`` を呼んでホールド機能を無効にしてください。ディープスリープからのウェイクアップでは、これはアプリケーションの起動段階ですでに処理されます。

.. only:: SOC_ULP_SUPPORTED

    ULP コプロセッサによるウェイクアップ
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ULP コプロセッサは、チップがスリープモードのあいだも動作でき、センサーのポーリング、ADC や GPIO の状態の監視、特定のイベントを検出したときのチップのウェイクアップに使えます。ULP コプロセッサは RTC 周辺機能の電源ドメインの一部であり、RTC SLOW メモリに格納されたプログラムを実行します。このウェイクアップモードを要求すると、スリープ中も RTC SLOW メモリの電源は入ります。ULP コプロセッサがプログラムの実行を始める前に、RTC 周辺機能の電源は自動的に入ります。プログラムの実行が止まると、RTC 周辺機能の電源は再び自動的に切れます。

    .. only:: esp32

        ESP32 のリビジョン 0 と 1 は、RTC 周辺機能の電源を強制的にオンにしない場合にだけ、このウェイクアップモードに対応します（ESP_PD_DOMAIN_RTC_PERIPH を ESP_PD_OPTION_AUTO にします）。

    :cpp:func:`esp_sleep_enable_ulp_wakeup` 関数で、このウェイクアップソースを有効にできます。

.. only:: SOC_PM_SUPPORT_USB_WAKEUP

    USB ウェイクアップ（ライトスリープのみ）
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} は、USB 2.0 High-Speed OTG バス上で動作を検出すると、ライトスリープからウェイクアップできます。このウェイクアップソースは、USB ホストがバスをサスペンドしているあいだライトスリープに入り、ホストがバスをレジュームしたときにウェイクアップする、USB デバイスアプリケーション向けです。

    このウェイクアップソースは、High-Speed USB に対応した USB-OTG 対応ターゲットだけで使えます。USB Serial/JTAG 周辺機能には対応していません。

    高速接続周辺機能の電源ドメイン（``ESP_PD_DOMAIN_CNNT``）は、スリープ中も電源を入れたままにする必要があります。:cpp:func:`esp_sleep_pd_config` で次のように設定します::

        esp_sleep_pd_config(ESP_PD_DOMAIN_CNNT, ESP_PD_OPTION_ON);

    :cpp:func:`esp_sleep_enable_usb_wakeup` 関数で、このウェイクアップソースを有効にできます。

.. only:: SOC_RTCIO_WAKE_SUPPORTED

    ライトスリープからの GPIO ウェイクアップ
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    .. only:: SOC_PM_SUPPORT_EXT0_WAKEUP and SOC_PM_SUPPORT_EXT1_WAKEUP

        上で説明した EXT0 と EXT1 のウェイクアップソースに加え、ライトスリープモードでは外部入力からのウェイクアップ方法がもう 1 つあります。このウェイクアップソースでは、:cpp:func:`gpio_wakeup_enable` 関数を使い、各ピンを個別に High または Low レベルでウェイクアップするよう設定できます。RTC IO だけで使える EXT0 と EXT1 とは異なり、このウェイクアップソースは任意の IO（RTC またはデジタル）で使えます。

    .. only:: SOC_PM_SUPPORT_EXT1_WAKEUP and not SOC_PM_SUPPORT_EXT0_WAKEUP

        上で説明した EXT1 ウェイクアップソースに加え、ライトスリープモードでは外部入力からのウェイクアップ方法がもう 1 つあります。このウェイクアップソースでは、:cpp:func:`gpio_wakeup_enable` 関数を使い、各ピンを個別に High または Low レベルでウェイクアップするよう設定できます。RTC IO だけで使える EXT1 とは異なり、このウェイクアップソースは任意の IO（RTC またはデジタル）で使えます。

    .. only:: not (SOC_PM_SUPPORT_EXT0_WAKEUP or SOC_PM_SUPPORT_EXT1_WAKEUP)

        ライトスリープモードでは、外部入力からのウェイクアップ方法がもう 1 つあります。このウェイクアップソースでは、:cpp:func:`gpio_wakeup_enable` 関数を使い、各ピンを個別に High または Low レベルでウェイクアップするよう設定できます。このウェイクアップソースは任意の IO（RTC またはデジタル）で使えます。

    :cpp:func:`esp_sleep_enable_gpio_wakeup` 関数で、このウェイクアップソースを有効にできます。

    .. warning::

        ライトスリープモードに入る前に、駆動する GPIO ピンが {IDF_TARGET_SPI_POWER_DOMAIN} 電源ドメインに含まれるかを確認してください。含まれる場合、この電源ドメインはスリープ中も ON のままにするよう設定する必要があります。

        たとえば ESP32-WROOM-32 ボードでは、GPIO16 と GPIO17 が {IDF_TARGET_SPI_POWER_DOMAIN} 電源ドメインに結ばれています。ライトスリープ中も High のままにする設定の場合、電源ドメインは電源 ON のままにするよう設定してください。:cpp:func:`esp_sleep_pd_config()` で行えます::

            esp_sleep_pd_config(ESP_PD_DOMAIN_VDDSDIO, ESP_PD_OPTION_ON);

    .. only:: SOC_PM_SUPPORT_TOP_PD

       .. note::

            .. only::  SOC_GPIO_SUPPORT_HP_PERIPH_PD_SLEEP_WAKEUP

                ライトスリープモードで Kconfig オプション ``CONFIG_PM_POWER_DOWN_PERIPHERAL_IN_LIGHT_SLEEP`` を設定した場合も :cpp:func:`gpio_wakeup_enable` で GPIO ウェイクアップを続けるには、まず :cpp:func:`rtc_gpio_init` と :cpp:func:`rtc_gpio_set_direction` を呼び、RTCIO を入力モードに設定する必要があります。

                あるいは、その条件では :cpp:func:`esp_sleep_enable_gpio_wakeup_on_hp_periph_powerdown` を直接使い、GPIO ウェイクアップができます。デジタル IO の電源ドメインの電源が切れるためです。

            .. only::  not SOC_GPIO_SUPPORT_HP_PERIPH_PD_SLEEP_WAKEUP

                ライトスリープモードで Kconfig オプション ``CONFIG_PM_POWER_DOWN_PERIPHERAL_IN_LIGHT_SLEEP`` を設定した場合も :cpp:func:`gpio_wakeup_enable` で GPIO ウェイクアップを続けるには、まず :cpp:func:`rtc_gpio_init` と :cpp:func:`rtc_gpio_set_direction` を呼び、RTCIO を入力モードに設定する必要があります。

    .. only:: SOC_GPIO_SUPPORT_HP_PERIPH_PD_SLEEP_WAKEUP

        .. _deep_sleep_gpio_wakeup:

        ディープスリープからの GPIO ウェイクアップ
        ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

        ライトスリープモードで使える GPIO ウェイクアップの仕組みに加え、{IDF_TARGET_NAME} は GPIO を使ったディープスリープからのウェイクアップにも対応しています。

        このウェイクアップソースは :cpp:func:`esp_sleep_enable_gpio_wakeup_on_hp_periph_powerdown` で実装され、1 つ以上の GPIO とウェイクアップレベル（High または Low）を選べます。ディープスリープの GPIO ウェイクアップソースとして使えるのは、{IDF_TARGET_RTC_POWER_DOMAIN} 電源ドメインから電源が供給される GPIO だけです。対応ピンの正確な集合は、`データシート <{IDF_TARGET_DATASHEET_EN_URL}>`__ の IO Pins の節で確認できます。

        .. note::
            この API は、周辺機能の電源ドメインがパワーダウンしているときのライトスリープモードでも動作します（``CONFIG_PM_POWER_DOWN_PERIPHERAL_IN_LIGHT_SLEEP`` を参照）。この場合、スリープ中は GPIO モジュールの電源が切れるため、:cpp:func:`esp_sleep_enable_gpio_wakeup` の代わりに使ってください。

        GPIO を使ってディープスリープからウェイクアップする完全な例は、:example:`system/deep_sleep` を参照してください。

.. only:: not SOC_RTCIO_WAKE_SUPPORTED and not esp32h2

    GPIO ウェイクアップ
    ^^^^^^^^^^^^^^^^^^^^^

    .. only:: SOC_GPIO_SUPPORT_HP_PERIPH_PD_SLEEP_WAKEUP

        GPIO ウェイクアップ API は 2 つあり、それぞれ異なるスリープの場面向けです。

    .. only:: not SOC_GPIO_SUPPORT_HP_PERIPH_PD_SLEEP_WAKEUP

        {IDF_TARGET_NAME} では、:cpp:func:`esp_sleep_enable_gpio_wakeup` と :cpp:func:`gpio_wakeup_enable` を組み合わせると、ライトスリープからチップをウェイクアップできます。

        .. only:: SOC_PM_SUPPORT_EXT1_WAKEUP

            RTC GPIO を使ってディープスリープからウェイクアップするには、EXT1 ウェイクアップ（:cpp:func:`esp_sleep_enable_ext1_wakeup_io`）を使います。:ref:`sleep-ext1-wakeup` を参照してください。

    **1. :cpp:func:`esp_sleep_enable_gpio_wakeup` - ライトスリープ用（GPIO モジュールの電源がオン）**

        GPIO モジュールの電源がオンのままのとき、任意の IO を外部入力として使い、ライトスリープからチップをウェイクアップできます。:cpp:func:`gpio_wakeup_enable` 関数で、各ピンを個別に High または Low レベルでウェイクアップするよう設定できます。そのあと、:cpp:func:`esp_sleep_enable_gpio_wakeup` 関数を呼んで、このウェイクアップソースを有効にします。

        .. only:: SOC_GPIO_SUPPORT_HP_PERIPH_PD_SLEEP_WAKEUP

            .. note::
                ``CONFIG_PM_POWER_DOWN_PERIPHERAL_IN_LIGHT_SLEEP`` が有効なとき、この API は **使えません**。この場合、スリープ中に GPIO モジュールの電源が切れるためです。代わりに :cpp:func:`esp_sleep_enable_gpio_wakeup_on_hp_periph_powerdown` を使ってください。

        .. only:: not SOC_GPIO_SUPPORT_HP_PERIPH_PD_SLEEP_WAKEUP

            .. note::
                ``CONFIG_PM_POWER_DOWN_PERIPHERAL_IN_LIGHT_SLEEP`` が有効なときに :cpp:func:`gpio_wakeup_enable` を使い続けるには、:cpp:func:`rtc_gpio_init` と :cpp:func:`rtc_gpio_set_direction` を呼び、ピンを RTC GPIO 入力として使います。

    .. only:: SOC_GPIO_SUPPORT_HP_PERIPH_PD_SLEEP_WAKEUP

        **2. :cpp:func:`esp_sleep_enable_gpio_wakeup_on_hp_periph_powerdown` - ディープスリープ、および周辺機能をパワーダウンするライトスリープ用**

            VDD3P3_RTC 電源ドメインから電源が供給される IO は、周辺機能の電源ドメインがパワーダウンしているときに、ディープスリープまたはライトスリープからチップをウェイクアップできます。ウェイクアップピンとウェイクアップのトリガーレベルは、:cpp:func:`esp_sleep_enable_gpio_wakeup_on_hp_periph_powerdown` を呼んで設定します。この関数は次で動作します。

            - ディープスリープモード（常時）
            - ``CONFIG_PM_POWER_DOWN_PERIPHERAL_IN_LIGHT_SLEEP`` が有効なときのライトスリープモード

            .. only:: SOC_RTC_GPIO_EDGE_WAKEUP_SUPPORTED

                {IDF_TARGET_NAME} では、この API はエッジトリガーのウェイクアップモードも受け付けます。``ESP_GPIO_WAKEUP_GPIO_POSEDGE`` （立ち上がりエッジ）、``ESP_GPIO_WAKEUP_GPIO_NEGEDGE`` （立ち下がりエッジ）、``ESP_GPIO_WAKEUP_GPIO_ANYEDGE`` （両エッジ）です。``ESP_GPIO_WAKEUP_GPIO_ANYEDGE`` では、アイドルレベルが不定なため、内部プルアップ / プルダウンは無効になります（``CONFIG_ESP_SLEEP_GPIO_ENABLE_INTERNAL_RESISTORS`` が有効なとき）。外部プル、またはすでに安定しているラインを推奨します。

            .. note::
                この API で使えるのは、VDD3P3_RTC 電源ドメインから電源が供給される GPIO（RTC IO）だけです。対応ピンの正確な集合は、`データシート <{IDF_TARGET_DATASHEET_EN_URL}>`__ の IO Pins の節で確認できます。

    .. note::
        GPIO / IO のウェイクアップ信号は、レベルでもエッジでも、ウェイクアップロジックが確実にサンプリングできるよう、少なくとも RTC スロークロックの 3 サイクル分、保持する（またはそのパルス幅を持つ）必要があります。スロークロック 1 サイクルの長さは ``CONFIG_RTC_CLK_SRC`` によります（例: RC_SLOW が約 136 kHz なら 1 サイクル約 7.4 µs、XTAL32K が 32.768 kHz なら 1 サイクル約 30.5 µs）。これは :cpp:func:`esp_sleep_enable_gpio_wakeup` と :cpp:func:`esp_sleep_enable_gpio_wakeup_on_hp_periph_powerdown` の両方に当てはまります。

.. only:: esp32h2

    GPIO ウェイクアップ
    ^^^^^^^^^^^^^^^^^^^^^

    任意の IO を外部入力として使い、ライトスリープからチップをウェイクアップできます。各ピンは :cpp:func:`gpio_wakeup_enable` で個別に設定できます（Low / High レベルのみ）。そのあと、:cpp:func:`esp_sleep_enable_gpio_wakeup` 関数を呼んで、このウェイクアップソースを有効にします。


.. _uart_wakeup_light_sleep:

UART ウェイクアップ（ライトスリープのみ）
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

{IDF_TARGET_NAME} が外部デバイスから UART 入力を受けるとき、入力データが届いたらチップをウェイクアップする必要があることがよくあります。UART 周辺機能は、ライトスリープからチップをウェイクアップできる複数のウェイクアップモードに対応しています。ウェイクアップモードとそのパラメータは、:cpp:func:`uart_wakeup_setup` 関数で設定できます。

UART ウェイクアップは、次のモードに対応しています。

.. only:: SOC_UART_WAKEUP_SUPPORT_ACTIVE_THRESH_MODE

    **モード 0（UART_WK_MODE_ACTIVE_THRESH）- アクティブエッジしきい値によるウェイクアップ**

        すべてのクロックの電源が切れているとき、RXD ピンを一定回数トグルするとチップをウェイクアップできます。立ち上がりエッジの数がしきい値以上になると、チップはウェイクアップします。しきい値は、:cpp:type:`uart_wakeup_cfg_t` 構造体の ``rx_edge_threshold`` フィールドで設定できます。

.. only:: SOC_UART_WAKEUP_SUPPORT_FIFO_THRESH_MODE

    **モード 1（UART_WK_MODE_FIFO_THRESH）- RX FIFO しきい値によるウェイクアップ**

        UART Core のクロックは動作したままなので、UART RX はデータを受信して RX FIFO に格納できます。RX FIFO 内のバイト数が設定したしきい値を超えると、チップはライトスリープからウェイクアップできます。しきい値は、:cpp:type:`uart_wakeup_cfg_t` 構造体の ``rx_fifo_threshold`` フィールドで設定できます。

.. only:: SOC_UART_WAKEUP_SUPPORT_START_BIT_MODE

    **モード 2（UART_WK_MODE_START_BIT）- スタートビット検出によるウェイクアップ**

        UART RX がスタートビットを検出すると、チップはウェイクアップします。

.. only:: SOC_UART_WAKEUP_SUPPORT_CHAR_SEQ_MODE

    **モード 3（UART_WK_MODE_CHAR_SEQ）- 文字シーケンス検出によるウェイクアップ**

        UART RX が特定の文字シーケンスを受信すると、チップはウェイクアップします。文字シーケンスは、:cpp:type:`uart_wakeup_cfg_t` 構造体の ``wake_chars_seq`` フィールドで設定できます。文字シーケンスは、任意の記号を表す '*' によるワイルドカード照合に対応しています。

:cpp:func:`esp_sleep_enable_uart_wakeup` 関数で、このウェイクアップソースを有効にできます。

.. only:: SOC_UART_WAKEUP_SUPPORT_ACTIVE_THRESH_MODE

    UART ウェイクアップモード 0 からウェイクアップしたあと、UART ポートから追加のデータを送るか、Active モードで UART モジュールをリセットしてください。そうしないと、次の UART ウェイクアップは、設定したしきい値より立ち上がりエッジが 2 つ少ない時点で発生します。

    .. only:: SOC_PM_SUPPORT_TOP_PD

       .. note::

           ライトスリープモードで Kconfig オプション ``CONFIG_PM_POWER_DOWN_PERIPHERAL_IN_LIGHT_SLEEP`` を設定すると、UART ウェイクアップは無効になります。

.. only:: SOC_ULP_LP_UART_SUPPORTED

    LP_UART は、ULP LP コアのコプロセッサをウェイクアップできます。LP_UART は、上で説明した HP UART と同じウェイクアップモードに対応しています。アクティブエッジしきい値、RX FIFO しきい値、スタートビット検出、文字シーケンス検出の各ウェイクアップです。

    LP_UART で ULP LP コアをウェイクアップするには、次の手順に従います。

    #. :cpp:type:`ulp_lp_core_cfg_t` 構造体の ``wakeup_source`` フィールドに、:c:macro:`ULP_LP_CORE_WAKEUP_SOURCE_LP_UART` フラグを設定します。
    #. LP UART を初期化します（:cpp:func:`lp_core_uart_init` を呼びます）。
    #. :cpp:func:`lp_core_uart_wakeup_setup` 関数に :cpp:type:`uart_wakeup_cfg_t` 構造体を渡し、LP_UART のウェイクアップモードを設定します。設定方法は HP UART と同じです。

    .. only:: SOC_LP_CORE_LP_UART_WAKEUP_KEEP_TRIGGERED

       .. note::

           ``SOC_LP_CORE_LP_UART_WAKEUP_KEEP_TRIGGERED`` のあるチップでは、ウェイクアップイベントのあと、LP UART のウェイクアップ信号はトリガーされたままになります。LP コアの起動フロー（:cpp:func:`ulp_lp_core_update_wakeup_cause`）は、この状態を消すため :cpp:func:`ulp_lp_core_lp_uart_reset_wakeup_en` と :cpp:func:`lp_core_uart_clear_buf` を自動的に呼びます。標準の起動フローを使わない場合は、自分で処理する必要があります。処理しないと、ウェイクアップが繰り返されます。

    LP_UART ウェイクアップのサンプルコードは、:example:`system/ulp/lp_core/lp_uart/lp_uart_char_seq_wakeup` を参照してください。

.. _disable_sleep_wakeup_source:

スリープのウェイクアップソースを無効にする
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

以前に設定したウェイクアップソースは、あとから :cpp:func:`esp_sleep_disable_wakeup_source` API で無効にできます。この関数は、指定したウェイクアップソースのトリガーを無効にします。引数が ``ESP_SLEEP_WAKEUP_ALL`` の場合は、すべてのトリガーを無効にできます。

.. _power_down_options:

パワーダウンのオプション
--------------------------

アプリケーションは、RTC 周辺機能と RTC メモリに特定のパワーダウンモードを強制できます。ディープスリープモードでは、電流消費をさらに減らすため、一部の IO を分離することもできます。

RTC 周辺機能とメモリのパワーダウン
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

既定では、:cpp:func:`esp_deep_sleep_start` と :cpp:func:`esp_light_sleep_start` は、有効なウェイクアップソースが必要としない RTC 電源ドメインをすべてパワーダウンします。この動作を上書きするには、:cpp:func:`esp_sleep_pd_config` 関数を使います。

.. only:: esp32

    注: ESP32 のリビジョン 0 では、リセット後にディープスリープスタブが実行できるよう、ディープスリープ中も RTC FAST メモリは常に有効のままです。ディープスリープ後にクリーンなリセット動作が不要なアプリケーションでは、これを上書きできます。

.. only:: SOC_RTC_SLOW_MEM_SUPPORTED

    プログラム内の一部の変数を RTC SLOW メモリに置くと（たとえば ``RTC_DATA_ATTR`` 属性を使うと）、RTC SLOW メモリは既定で電源が入ったままになります。必要なら、:cpp:func:`esp_sleep_pd_config` 関数でこれを上書きできます。

.. only:: not SOC_RTC_SLOW_MEM_SUPPORTED and SOC_RTC_FAST_MEM_SUPPORTED

    {IDF_TARGET_NAME} には RTC FAST メモリしかありません。プログラム内の一部の変数に ``RTC_DATA_ATTR``、``RTC_SLOW_ATTR``、``RTC_FAST_ATTR`` 属性を付けると、それらはすべて RTC FAST メモリに入ります。既定では電源が入ったままになります。必要なら、:cpp:func:`esp_sleep_pd_config` 関数でこれを上書きできます。

.. _spi_flash_power_down_dpd:

フラッシュを Deep Power-Down モードにする
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ライトスリープでは、ESP-IDF はまず **Deep Power-Down（DPD）** で SPI フラッシュのスリープ電流を下げることを推奨します。``CONFIG_ESP_SLEEP_SET_FLASH_DPD`` を有効にすると、電源レールはオンのまま、SPI フラッシュが deep power-down コマンドモードに入ります。多くの SPI フラッシュデバイスでは電流は通常非常に低く（多くの場合 1 µA 未満）、SPI フラッシュの電源を完全に入れ直すときのウェイクアップ遅延もありません。

ほぼすべての用途で、SPI フラッシュの電源を切る場合と比べ、DPD の方が総合的なバランスに優れます。実行の安全性が高く、消費電力も非常に低くなります。

.. note::
    **両立しない戦略:** ライトスリープ中に SPI フラッシュをパワーダウンすること（``CONFIG_ESP_SLEEP_POWER_DOWN_FLASH``、または ``esp_sleep_pd_config(ESP_PD_DOMAIN_VDDSDIO, ESP_PD_OPTION_OFF)``）は、DPD と **併用できません**。Kconfig は、``CONFIG_ESP_SLEEP_POWER_DOWN_FLASH`` が無効なときにだけ ``CONFIG_ESP_SLEEP_SET_FLASH_DPD`` を出します。

.. warning::

    この機能を使う前に、チップで使っている SPI フラッシュデバイスのデータシートを確認し、Deep Power-Down モードに対応していることを確かめてください。

.. _spi_flash_power_down:

フラッシュのパワーダウン
^^^^^^^^^^^^^^^^^^^^^^^^^^

既定では、潜在的な問題を避けるため、:cpp:func:`esp_light_sleep_start` 関数は SPI フラッシュをパワーダウン **しません**。具体的には、SPI フラッシュの電源を切るには時間がかかり、そのあいだにシステムがウェイクアップすることがあります。すると、SPI フラッシュが完全に電源オフになる前に、実際には電源が入ります。その結果、SPI フラッシュが正しく動作しない可能性があります。

したがって理論上は、SPI フラッシュが完全に電源オフになってからシステムをウェイクアップするなら問題ありません。しかし実際には、SPI フラッシュのパワーダウン期間は予測しにくく（たとえば SPI フラッシュの電源回路にフィルタコンデンサを足すと、この期間がずっと長くなることがあります）、制御もできません（たとえば非同期のウェイクアップ信号により、実際のスリープ時間を制御できません）。

.. warning::

    SPI フラッシュの電源回路にフィルタコンデンサを追加している場合は、SPI フラッシュのパワーダウンを可能な限り避けてください。

そのため、ESP-IDF を使うときは SPI フラッシュをパワーダウンしないことを推奨します。電力に敏感なアプリケーションでは、SPI フラッシュをパワーダウンする代わりに、Kconfig オプション ``CONFIG_ESP_SLEEP_FLASH_LEAKAGE_WORKAROUND`` を使い、ライトスリープ中の SPI フラッシュの消費電力を下げることを推奨します。

.. only:: SOC_SPIRAM_SUPPORTED

    PSRAM にも同様の Kconfig オプション ``CONFIG_ESP_SLEEP_PSRAM_LEAKAGE_WORKAROUND`` があります。

それでもリスクを十分に理解したうえで、消費電力をさらに下げるために SPI フラッシュをパワーダウンする場合は、次の仕組みを確認してください。

    .. list::

        - Kconfig オプション ``CONFIG_ESP_SLEEP_POWER_DOWN_FLASH`` を設定すると、RTC タイマーが唯一のウェイクアップソース **かつ** スリープ時間が SPI フラッシュのパワーダウン期間より長いときにだけ、SPI フラッシュをパワーダウンします。
        - ``esp_sleep_pd_config(ESP_PD_DOMAIN_VDDSDIO, ESP_PD_OPTION_OFF)`` を呼ぶと、RTC タイマーがウェイクアップソースとして有効でない **または** スリープ時間が SPI フラッシュのパワーダウン期間より長いときに、SPI フラッシュをパワーダウンします。

.. note::

    .. list::

        - ESP-IDF は、ライトスリープのあらゆる条件で SPI フラッシュをパワーダウンできる仕組みを提供していません。
        - :cpp:func:`esp_deep_sleep_start` 関数は、ユーザー設定にかかわらず SPI フラッシュを強制的にパワーダウンします。

.. _spi_flash_sleep_strategy_recommendations:

フラッシュのスリープ戦略の推奨
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

スリープの場面では、SPI フラッシュの扱い方がシステムの安全性と消費電力に直接影響します。アプリケーションの場面によって、これらの要因の優先度は異なります。適切な SPI フラッシュのスリープ戦略を選ぶことが重要です。

フラッシュの電源を入れたままにする
""""""""""""""""""""""""""""""""""""

SPI フラッシュの待機時消費電力は製品によって異なります。ESP シリーズのチップでは、SPI フラッシュの待機時消費電力は通常 30 µA 未満です。次の場面では、SPI フラッシュの電源を入れたままにすることを推奨します。

1. システムの安定性への要求が極めて高く、SPI フラッシュの電源オフに伴う潜在的なリスクを一切受け入れられない。

2. スリープ時間が短いか予測できない。たとえば、非同期のウェイクアップソース（GPIO、UART など）がある場合です。

3. SPI フラッシュの電源回路に大きなフィルタコンデンサがあり、実際の SPI フラッシュのパワーダウン時間を見積もるのが難しい。

上の場合、SPI フラッシュの電源を入れたままにするのが最も保守的で安全な選択です。ただし、待機時消費電力は比較的高くなります（約 10–30 µA）。

フラッシュを Deep Power-Down（DPD）モードにする
"""""""""""""""""""""""""""""""""""""""""""""""""

待機時電力がまだ高すぎる場合は、``CONFIG_ESP_SLEEP_SET_FLASH_DPD`` による **Deep Power-Down** を優先してください。数値、タイミング、有効化の方法は :ref:`spi_flash_power_down_dpd` を参照してください。

DPD モードは、次の場面に適しています。

1. スリープ中の SPI フラッシュの消費電力を大きく下げる必要があり、かつ SPI フラッシュの再給電のリスクは避けたい。

2. スリープ時間が短いか予測できない。たとえば、非同期のウェイクアップソース（GPIO、UART など）がある場合です。

3. 使用する SPI フラッシュチップが、Deep Power-Down モードに明示的に対応している。

.. only:: not SOC_PM_FLASH_KEEP_POWER_IN_LSLP

    フラッシュをパワーダウンする
    """"""""""""""""""""""""""""""

    スリープ中に SPI フラッシュをパワーダウンする方法は、:ref:`spi_flash_power_down` を参照してください。次の条件を満たすか、十分に評価したあとで、この戦略を検討できます。

    1. アプリケーションが、極めて低い消費電力を厳密に要求している。

    2. ウェイクアップソースを制御できる。通常は、RTC タイマーのウェイクアップソースだけを有効にします。

    3. 実際のスリープ時間が、SPI フラッシュが完全にパワーダウンするのに必要な時間より長いことを保証できる。ESP シリーズのチップでは、SPI フラッシュが完全にパワーダウンするのに必要な時間は 300 ms より長いことがあります。SPI フラッシュの電源回路に並列コンデンサがある場合は、より長いスリープ時間が必要になることがあります。

    4. スリープ時間が短すぎると、SPI フラッシュの電源オンとパワーダウンの過程の消費電力が、電源を入れたままにする場合の消費電力を超えることがあります。

    5. SPI フラッシュの電源と IO の状態を十分に制御でき、スリープ中のピンのプルアップによる SPI フラッシュのリークを避けられる。

    SPI フラッシュのパワーダウン過程は、ハードウェア設計、IO のインピーダンス特性、電源、環境要因の影響を大きく受けます。ESP-IDF は、ライトスリープモードで SPI フラッシュが安全にパワーダウンすることを保証できません。そのためこの方法は、リスクを制御でき、十分に検証した場面にだけ適しています。

IO の設定（ディープスリープのみ）
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

一部の {IDF_TARGET_NAME} の IO には内部プルアップまたはプルダウンがあり、既定で有効です。外部回路がディープスリープモードでこのピンを駆動すると、これらのプルアップとプルダウンを電流が流れ、電流消費が増えることがあります。

.. only:: SOC_RTCIO_HOLD_SUPPORTED and SOC_RTCIO_INPUT_OUTPUT_SUPPORTED

    余分な電流を防ぐためにピンを分離するには、:cpp:func:`rtc_gpio_isolate` 関数を呼びます。

    たとえば ESP32-WROVER モジュールでは、GPIO12 は外部でプルアップされ、ESP32 チップ内にも内部プルダウンがあります。つまりディープスリープでは、これらの外部抵抗と内部抵抗をいくらかの電流が流れ、ディープスリープ電流が可能な最小値より増えます。

    このような余分な電流を除くには、:cpp:func:`esp_deep_sleep_start` の前に次のコードを追加します::

        rtc_gpio_isolate(GPIO_NUM_12);

.. only:: esp32c2 or esp32c3

    ディープスリープモードでは、次のようになります。
        - デジタル GPIO（GPIO6 ～ 21）はハイインピーダンス状態です。
        - RTC GPIO（GPIO0 ～ 5）は、ホールド機能が有効かどうかにより、次の状態になります。
            - ホールド機能が有効でない場合、RTC GPIO はハイインピーダンス状態になります。
            - ホールド機能が有効な場合、RTC GPIO はそのホールド時点でラッチしたピン状態を保持します。

.. _enter_sleep:

スリープへの移行
------------------

:cpp:func:`esp_light_sleep_start` または :cpp:func:`esp_deep_sleep_start` 関数で、それぞれライトスリープまたはディープスリープモードに入れます。そのあと、システムは要求されたウェイクアップソースとパワーダウンのオプションに従い、RTC コントローラのパラメータを設定します。

ウェイクアップソースを何も設定せずにスリープモードに入ることもできます。この場合、外部リセットがかかるまで、チップは無期限にスリープモードのままです。

.. note::

    スリープ処理はキャッシュを無効にします。スリープを要求するタスクのタスクスタックは、内部メモリ（DRAM または RTC fast メモリ）に置いてください。スタックが PSRAM にあるタスクがライトスリープまたはディープスリープを要求すると、拒否され、エラーが返ります。

UART 出力の扱い
^^^^^^^^^^^^^^^^^

スリープに入る前に、スリープフローは **コンソール UART** （デバッグ出力に使う UART。``CONFIG_ESP_CONSOLE_UART_NUM`` で選択）を準備し、APB クロックの変化やパワーダウンによって文字化けや未定義の動作が起きないようにします。適用する戦略は設定でき、データの完全性、スリープ突入時間、消費電力に影響します。

**既定の動作（自動モード）**

:cpp:func:`esp_sleep_set_console_uart_handling_mode` を呼ばない場合は、次の既定戦略を使います。

- **ディープスリープ**: スリープに入る前に、コンソール UART の FIFO 内のデータをすべて送り終えるまで常に待ちます。デバッグ出力をすべて送り、データを失わないためです。
- **ライトスリープ**: 動作は、UART の電源ドメインがパワーダウンするかどうかによります。
    - UART の電源が維持される場合（たとえば HP 周辺機能ドメインがパワーダウンしない場合）: 現在のフレームが完了したあと、UART 出力は **一時停止** します。ウェイクアップ後に再開し、スリープ前に UART TX FIFO に残っていたデータは引き続き送られます。
    - UART の電源ドメインがパワーダウンする場合: スリープフローは、コンソール UART の TX FIFO 内のデータをすべて送り終えるまで待ってからスリープに入ります。他の UART のデータは破棄し、より速くスリープに入ります。

**コンソール UART の扱いを設定する**

:cpp:func:`esp_sleep_set_console_uart_handling_mode` を呼び、次のいずれかのモードを選ぶと、既定を上書きできます（:cpp:enum:`esp_sleep_uart_handling_mode_t` を参照）。

- :cpp:enumerator:`ESP_SLEEP_AUTO_FLUSH_SUSPEND_UART` （既定）: 上で説明したとおり、スリープの種類と電源ドメインに基づいて、フラッシュまたは一時停止を自動的に選びます。
- :cpp:enumerator:`ESP_SLEEP_ALWAYS_FLUSH_UART`: スリープに入る前に、コンソール UART の TX FIFO 内のデータをすべて送り終えるまで常に待ちます。デバッグ出力をすべて見えるようにする必要があるときに使います。スリープ突入は長くなり、チップが Active 状態にとどまる時間も長くなるため、消費電力が増えます。
- :cpp:enumerator:`ESP_SLEEP_ALWAYS_SUSPEND_UART`: 現在の UART フレームが完了するまで待ち、そのあと UART を一時停止します。ライトスリープ中も UART の電源が維持される場合、ウェイク後に送信は続きます。UART の電源ドメインがパワーダウンする場合、未送信のデータは失われます。
- :cpp:enumerator:`ESP_SLEEP_ALWAYS_DISCARD_UART`: コンソール UART の FIFO 内の未送信データをすべて破棄し、直ちにスリープに入ります。デバッグ出力を破棄してよいときに、最も速いスリープ突入と最も低い電力のために使います。
- :cpp:enumerator:`ESP_SLEEP_NO_HANDLING`: スリープ前にコンソール UART へ何も処理をしません。UART の状態が安全だと分かっているときにだけ使います（未処理の出力がない、またはコンソール UART が無効、など）。

.. note::

    スリープフローはクリティカルセクションで実行されます。コンソール UART をフラッシュするモード（:cpp:enumerator:`ESP_SLEEP_ALWAYS_FLUSH_UART` や、HP 周辺機能ドメインがパワーダウンするときのライトスリープ / ディープスリープの既定動作など）を使う場合は、``CONFIG_ESP_INT_WDT_TIMEOUT_MS`` を ``SOC_UART_FIFO_LEN`` ×（現在のボーレートで 1 文字を送る時間）より **大きく** してください。大きくしないと、TX FIFO にデータが多すぎる場合、フラッシュが割り込みウォッチドッグのタイムアウトより長くなり、スリープ突入中にウォッチドッグリセットが起きることがあります。

.. note::

    コンソール UART のフラッシュは、ウェイクアップ期限を計算したあとに行われます。フラッシュが要求したライトスリープの時間より長くかかると、コンパレータを仕掛ける時点では期限がすでに過ぎており、:cpp:func:`esp_light_sleep_start` はスリープに入らず :c:macro:`ESP_ERR_SLEEP_REJECT` を返します。

例: 毎回のスリープの前に、デバッグ出力をすべて送ります。

.. code-block:: c

    fflush(stdout);
    esp_sleep_set_console_uart_handling_mode(ESP_SLEEP_ALWAYS_FLUSH_UART);
    esp_light_sleep_start();

例: スリープ突入時間を最小にし、コンソール出力の破棄を許します。

.. code-block:: c

    esp_sleep_set_console_uart_handling_mode(ESP_SLEEP_ALWAYS_DISCARD_UART);
    esp_deep_sleep_start();

.. _wakeup_cause:

スリープからのウェイクアップ原因の確認
----------------------------------------

:cpp:func:`esp_sleep_get_wakeup_cause` 関数で、どのウェイクアップソースがスリープモードからのウェイクアップをトリガーしたかを確認できます。

.. only:: SOC_PM_SUPPORT_TOUCH_SENSOR_WAKEUP

    タッチパッドについては、:cpp:func:`esp_sleep_get_touchpad_wakeup_status` 関数で、どのタッチピンがウェイクアップを起こしたかを識別できます。

.. only:: SOC_PM_SUPPORT_EXT1_WAKEUP

    ext1 ウェイクアップソースについては、:cpp:func:`esp_sleep_get_ext1_wakeup_status` 関数で、どの GPIO がウェイクアップを起こしたかを識別できます。

アプリケーションの例
----------------------

.. list::

    - :example:`protocols/sntp` は、ディープスリープの基本機能の実装を示します。ESP モジュールは定期的にウェイクアップし、NTP サーバーから時刻を取得します。
    :SOC_WIFI_SUPPORTED: - :example:`wifi/power_save` は、Wi-Fi 接続を維持するための Wi-Fi Modem-sleep モードと自動ライトスリープ機能の使い方を示します。
    :SOC_BT_SUPPORTED: - :example:`bluetooth/nimble/power_save` は、Bluetooth 接続を維持するための Bluetooth Modem-sleep モードと自動ライトスリープ機能の使い方を示します。
    :SOC_ULP_SUPPORTED: - :example:`system/deep_sleep` は、さまざまなディープスリープのウェイクアップトリガーと、ULP コプロセッサのプログラミングの使い方を示します。
    :not SOC_ULP_SUPPORTED and not esp32c3 and not esp32h2 and SOC_PM_SUPPORT_EXT1_WAKEUP and SOC_GPIO_SUPPORT_HP_PERIPH_PD_SLEEP_WAKEUP: - :example:`system/deep_sleep` は、{IDF_TARGET_NAME} が対応する、RTC タイマー、GPIO、EXT1 などのさまざまなソースによるディープスリープのウェイクアップの使い方を示します。
    :not SOC_ULP_SUPPORTED and not esp32c3 and not esp32h2 and SOC_PM_SUPPORT_EXT1_WAKEUP and not SOC_GPIO_SUPPORT_HP_PERIPH_PD_SLEEP_WAKEUP: - :example:`system/deep_sleep` は、{IDF_TARGET_NAME} が対応する、RTC タイマーや EXT1 などのさまざまなソースによるディープスリープのウェイクアップの使い方を示します。
    :not SOC_ULP_SUPPORTED and not esp32c3 and not esp32h2 and not SOC_PM_SUPPORT_EXT1_WAKEUP: - :example:`system/deep_sleep` は、{IDF_TARGET_NAME} が対応する、RTC タイマーや GPIO などのさまざまなソースによるディープスリープのウェイクアップの使い方を示します。
    :esp32c3: - :example:`system/deep_sleep` は、ESP32-C3 が対応する、RTC タイマーや GPIO などのさまざまなソースによるディープスリープのウェイクアップの使い方を示します。
    :esp32h2: - :example:`system/deep_sleep` は、ESP32-H2 が対応する、RTC タイマーや EXT1 などのさまざまなソースによるディープスリープのウェイクアップの使い方を示します。
    - :example:`system/light_sleep` は、{IDF_TARGET_NAME} が対応する、タイマーや GPIO などのさまざまなソースによるライトスリープのウェイクアップの使い方を示します。
    :SOC_PM_SUPPORT_USB_WAKEUP: - :example:`peripherals/usb/device/tusb_serial_device` は、ライトスリープからの USB 2.0 ウェイクアップの使い方を示します。
    :SOC_TOUCH_SENSOR_SUPPORTED and SOC_PM_SUPPORT_TOUCH_SENSOR_WAKEUP: - :example:`peripherals/touch_sensor/touch_sens_sleep` は、タッチセンサーによるライトスリープとディープスリープのウェイクアップの使い方を示します。
    :SOC_VBAT_SUPPORTED: - :example:`lowpower/vbat` は、ディープスリープ中のバックアップ電池（VBAT）の使い方を示します。主電源を外したあとも、RTC タイマーを動かし続けられます。
    :SOC_VDDBAT_PROTECT_SUPPORTED: - :example:`lowpower/vddbat` は、VDDBAT の低電圧コールバックからディープスリープに入り、電池が回復したらウェイクアップするアプリケーションを示します。

API リファレンス
------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/sleep_modes.html>`_
