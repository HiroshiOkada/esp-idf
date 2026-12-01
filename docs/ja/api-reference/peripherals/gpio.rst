GPIO と RTC GPIO
================

:link_to_translation:`en:[English]`

GPIO の概要
-----------

.. include:: gpio/{IDF_TARGET_PATH_NAME}.inc
    :start-after: gpio-summary
    :end-before: ---

.. only:: SOC_RTCIO_INPUT_OUTPUT_SUPPORTED

    .. only:: not SOC_LP_PERIPHERALS_SUPPORTED

        GPIO を「RTC」の低消費電力サブシステムとアナログサブシステムへ配線すると、別の「RTC GPIO」が機能します。次のときに、これらのピン機能を使えます。

    .. only:: SOC_LP_PERIPHERALS_SUPPORTED

        GPIO を「RTC」の低消費電力サブシステム、アナログサブシステム、および低消費電力（LP）ペリフェラルへ配線すると、別の「RTC GPIO」が機能します。次のときに、これらのピン機能を使えます。

    .. list::

        - ディープスリープモードのとき
        :SOC_ULP_FSM_SUPPORTED: - `超低消費電力 FSM コプロセッサ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ulp.html>`_ が動作しているとき
        :SOC_RISCV_COPROC_SUPPORTED: - `超低消費電力 RISC-V コプロセッサ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ulp-risc-v.html>`_ が動作しているとき
        :SOC_LP_CORE_SUPPORTED: - `超低消費電力 LP-Core コプロセッサ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ulp-lp-core.html>`_ が動作しているとき
        - ADC や DAC などのアナログ機能を使っているとき
        :SOC_LP_PERIPHERALS_SUPPORTED: - LP_UART や LP_I2C などの LP ペリフェラルを使っているとき

IO の設定
---------

IO は次の 2 通りに使えます。

- 単純な GPIO 入力としてピンのレベルを読む、または単純な GPIO 出力として目的のレベルをピンに出します。
- ペリフェラル信号の入力または出力として使います。

IDF のペリフェラルドライバーは、ピンをペリフェラル信号の入力または出力として使えるように、必要な IO 設定を常に適用します。そのためユーザーは、通常、IO を単純な入力または出力として設定するだけで済みます。:cpp:func:`gpio_config` は、I/O モードや内部のプルアップ抵抗とプルダウン抵抗などをピンにまとめて設定できる API です。USB PHY が共用しているピンも含みます。

アプリケーションによっては、1 本の IO ピンを 2 つの用途に使えます。たとえば LEDC の PWM 信号を出力する IO は、GPIO 入力としても動作し、割り込みや GPIO の ETM イベントを生成できます。このように IO ピンを兼用する場合は、設定の手順に注意してください。:cpp:func:`gpio_config` は現在の設定をすべて上書きします。出力信号をピンへ接続する LEDC ドライバー API を呼ぶ前に、この関数でピンモードを :cpp:enumerator:`gpio_mode_t::GPIO_MODE_INPUT` に設定してください。ピンの入力を有効にする以外の設定が不要なら、いつでも :cpp:func:`gpio_input_enable` を呼べます。同じ目的を果たせます。

IO の現在の設定を確認する
-------------------------

GPIO ドライバーには、プルアップとプルダウン、入出力の有効化、ピンのマッピングなど、IO の現在の設定を表示する :cpp:func:`gpio_dump_io_configuration` があります。次の例は、GPIO4、GPIO18、GPIO26 の設定を出力します。

::

    gpio_dump_io_configuration(stdout, (1ULL << 4) | (1ULL << 18) | (1ULL << 26));

出力は次のようになります。

::

    ================IO DUMP Start================
    IO[4] -
      Pullup: 1, Pulldown: 0, DriveCap: 2
      InputEn: 1, OutputEn: 0, OpenDrain: 0
      FuncSel: 1 (GPIO)
      GPIO Matrix SigIn ID: (simple GPIO input)
      SleepSelEn: 1

    IO[18] -
      Pullup: 0, Pulldown: 0, DriveCap: 2
      InputEn: 0, OutputEn: 1, OpenDrain: 0
      FuncSel: 1 (GPIO)
      GPIO Matrix SigOut ID: 256 (simple GPIO output)
      SleepSelEn: 1

    IO[26] **RESERVED** -
      Pullup: 1, Pulldown: 0, DriveCap: 2
      InputEn: 1, OutputEn: 0, OpenDrain: 0
      FuncSel: 0 (IOMUX)
      SleepSelEn: 1

    =================IO DUMP End==================

すべての IO の設定を出力する場合は、次を使います。

::

    gpio_dump_io_configuration(stdout, SOC_GPIO_VALID_GPIO_MASK);

IO ピンが GPIO マトリクス経由でペリフェラル信号へ配線されている場合、出力に表示される信号 ID は、ヘッダーファイル :component_file:`soc/{IDF_TARGET_PATH_NAME}/include/soc/gpio_sig_map.h` で定義されています。``**RESERVED**`` は、その IO が SPI フラッシュまたは PSRAM に占有されていることを示します。ほかの用途へ設定し直すことは、強く推奨しません。

テクニカルリファレンスマニュアルに書かれた既定の設定値に依存しないでください。ブートローダーや、app_main より前のアプリケーション起動コードで変更されている場合があります。

.. only:: SOC_GPIO_SUPPORT_PIN_GLITCH_FILTER or SOC_GPIO_FLEX_GLITCH_FILTER_NUM

    GPIO グリッチフィルタ
    ---------------------

    {IDF_TARGET_NAME} チップには、入力 GPIO から不要なグリッチパルスを取り除くハードウェアフィルタがあります。割り込みの誤った発生を減らし、ノイズがペリフェラル側へ伝わるのを防げます。

    .. only:: SOC_GPIO_SUPPORT_PIN_GLITCH_FILTER

        各 GPIO にはグリッチフィルタを設定できます。サンプルクロック **2** 周期より短いパルスを取り除きます。フィルタの時間は設定できません。サンプルクロックは IO_MUX のクロック源です。ドライバーでは、この種類のフィルタを ``pin glitch filter`` と呼びます。:cpp:func:`gpio_new_pin_glitch_filter` を呼ぶと、フィルタのハンドルを作成できます。ピンのグリッチフィルタの設定は、すべて :cpp:type:`gpio_pin_glitch_filter_config_t` 構造体にあります。

        - :cpp:member:`gpio_pin_glitch_filter_config_t::gpio_num` は、グリッチフィルタを有効にする GPIO 番号を設定します。

    .. only:: SOC_GPIO_FLEX_GLITCH_FILTER_NUM

        {IDF_TARGET_FLEX_GLITCH_FILTER_NUM:default="8"}

        {IDF_TARGET_NAME} には、時間を設定できるフレキシブルグリッチフィルタが {IDF_TARGET_FLEX_GLITCH_FILTER_NUM} 個あります。この種類のフィルタを ``flex flitch filter`` と呼びます。それぞれ任意の入力 GPIO に適用できます。ただし、同じ GPIO に複数のフィルタを適用しても、1 つだけ適用した場合と変わりません。:cpp:func:`gpio_new_flex_glitch_filter` を呼ぶと、フィルタのハンドルを作成できます。フレキシブルグリッチフィルタの設定は、すべて :cpp:type:`gpio_flex_glitch_filter_config_t` 構造体にあります。

        - :cpp:member:`gpio_flex_glitch_filter_config_t::gpio_num` は、フレックスグリッチフィルタを適用する GPIO を設定します。
        - :cpp:member:`gpio_flex_glitch_filter_config_t::window_width_ns` と :cpp:member:`gpio_flex_glitch_filter_config_t::window_thres_ns` は、グリッチフィルタの主要なパラメータです。:cpp:member:`gpio_flex_glitch_filter_config_t::window_width_ns` の期間中、幅が :cpp:member:`gpio_flex_glitch_filter_config_t::window_thres_ns` より短いパルスは破棄されます。:cpp:member:`gpio_flex_glitch_filter_config_t::window_thres_ns` を :cpp:member:`gpio_flex_glitch_filter_config_t::window_width_ns` より大きくすることはできません。

    .. only:: SOC_GPIO_SUPPORT_PIN_GLITCH_FILTER and SOC_GPIO_FLEX_GLITCH_FILTER_NUM

        ``pin glitch filter`` と ``flex glitch filter`` は互いに独立しています。同じ GPIO で両方を有効にできます。

    グリッチフィルタは既定で無効です。:cpp:func:`gpio_glitch_filter_enable` を呼ぶと有効になります。フィルタを削除するには、:cpp:func:`gpio_del_glitch_filter` を呼びます。削除する前に、:cpp:func:`gpio_glitch_filter_disable` を呼んで無効にしてください。


.. only:: SOC_GPIO_SUPPORT_PIN_HYS_FILTER

    GPIO ヒステリシスフィルタ
    -------------------------

    {IDF_TARGET_NAME} は、入力ピンのハードウェアヒステリシスに対応しています。入力電圧が論理 0 と論理 1 の判定しきい値に近いとき、サンプリングが不安定になって GPIO 割り込みが誤って発生するのを減らせます。入力の論理レベルがゆっくり変化する場合や、電圧のセットアップ時間が長すぎる場合に、特に有効です。

    .. only:: SOC_GPIO_SUPPORT_PIN_HYS_CTRL_BY_EFUSE

        各ピンで、ヒステリシス機能を個別に有効にできます。既定では eFuse によって制御され、機能は無効です。ソフトウェアから手動で有効または無効にすることもできます。:cpp:member:`gpio_config_t::hys_ctrl_mode` でヒステリシスの制御モードを選びます。制御モードは、:cpp:func:`gpio_config` でほかの GPIO 設定と一緒に設定されます。

        .. note::

            ヒステリシス機能が eFuse によって制御されている場合でも、ピンごとに個別に制御できます。特定の GPIO でヒステリシス機能を有効にするには、追加で `eFuse を焼く <https://docs.espressif.com/projects/esptool/en/latest/esp32/espefuse/index.html>`_ 必要があります。

    .. only:: not SOC_GPIO_SUPPORT_PIN_HYS_CTRL_BY_EFUSE

        各ピンで、ヒステリシス機能を個別に有効にできます。既定では有効になっていません。:cpp:member:`gpio_config_t::hys_ctrl_mode` でヒステリシスの制御モードを選びます。制御モードは、:cpp:func:`gpio_config` でほかの GPIO 設定と一緒に設定されます。


アプリケーション例
------------------

.. list::

    * :example:`peripherals/gpio/generic_gpio` は、GPIO を設定してパルスを生成し、割り込みと組み合わせて使う方法を示します。
    :esp32s2: * :example:`peripherals/gpio/matrix_keyboard` は、専用の GPIO API で一般的なマトリクスキーボードを駆動する方法を示します。GPIO のグループのレベルを操作し、エッジ割り込みを発生させ、GPIO のグループのレベルを読み取ります。


API リファレンス - 通常の GPIO
------------------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/gpio.html>`_


.. only:: SOC_RTCIO_INPUT_OUTPUT_SUPPORTED

    API リファレンス - RTC GPIO
    ---------------------------

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/gpio.html>`_

.. only:: SOC_GPIO_SUPPORT_PIN_GLITCH_FILTER or SOC_GPIO_FLEX_GLITCH_FILTER_NUM

      API リファレンス - GPIO グリッチフィルタ
      ----------------------------------------

      このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

      `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/gpio.html>`_
