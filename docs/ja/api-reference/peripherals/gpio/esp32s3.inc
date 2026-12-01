.. This file gets included from other .rst files in this folder.
.. It contains target-specific snippets.
.. Comments and '---' lines act as delimiters.
..
.. This is necessary mainly because RST doesn't support substitutions
.. (defined in RST, not in Python) inside code blocks. If that is ever implemented,
.. These code blocks can be moved back to the main .rst files, with target-specific
.. file names being replaced by substitutions.

.. gpio-summary

{IDF_TARGET_NAME} チップには、45 本の物理 GPIO ピン（GPIO0 ~ GPIO21 および GPIO26 ~ GPIO48）があります。各ピンは汎用 I/O として使えるほか、内部ペリフェラルの信号へ接続できます。GPIO マトリクス、IO MUX、RTC IO MUX により、ペリフェラルの入力信号は任意の GPIO ピンから取り込め、ペリフェラルの出力信号は任意の GPIO ピンへ配線できます。これらのモジュールを組み合わせることで、I/O を柔軟に構成できます。詳細は *{IDF_TARGET_NAME} テクニカルリファレンスマニュアル* > *IO MUX and GPIO Matrix (GPIO, IO_MUX)* [`PDF <{IDF_TARGET_TRM_EN_URL}#iomuxgpio>`__] を参照してください。

次の表は、ピンの用途を補足します。制限のある GPIO については、表の備考を確認してください。

.. list-table::
    :header-rows: 1
    :widths: 8 12 12 20

    * - GPIO
      - アナログ機能
      - RTC GPIO
      - 備考

    * - GPIO0
      -
      - RTC_GPIO0
      -
    * - GPIO1
      - ADC1_CH0
      - RTC_GPIO1
      -
    * - GPIO2
      - ADC1_CH1
      - RTC_GPIO2
      -
    * - GPIO3
      - ADC1_CH2
      - RTC_GPIO3
      -
    * - GPIO4
      - ADC1_CH3
      - RTC_GPIO4
      -
    * - GPIO5
      - ADC1_CH4
      - RTC_GPIO5
      -
    * - GPIO6
      - ADC1_CH5
      - RTC_GPIO6
      -
    * - GPIO7
      - ADC1_CH6
      - RTC_GPIO7
      -
    * - GPIO8
      - ADC1_CH7
      - RTC_GPIO8
      -
    * - GPIO9
      - ADC1_CH8
      - RTC_GPIO9
      -
    * - GPIO10
      - ADC1_CH9
      - RTC_GPIO10
      -
    * - GPIO11
      - ADC2_CH0
      - RTC_GPIO11
      -
    * - GPIO12
      - ADC2_CH1
      - RTC_GPIO12
      -
    * - GPIO13
      - ADC2_CH2
      - RTC_GPIO13
      -
    * - GPIO14
      - ADC2_CH3
      - RTC_GPIO14
      -
    * - GPIO15
      - ADC2_CH4
      - RTC_GPIO15
      -
    * - GPIO16
      - ADC2_CH5
      - RTC_GPIO16
      -
    * - GPIO17
      - ADC2_CH6
      - RTC_GPIO17
      -
    * - GPIO18
      - ADC2_CH7
      - RTC_GPIO18
      -
    * - GPIO19
      - ADC2_CH8
      - RTC_GPIO19
      - USB-JTAG

    * - GPIO20
      - ADC2_CH9
      - RTC_GPIO20
      - USB-JTAG

    * - GPIO21
      -
      - RTC_GPIO21
      -
    * - GPIO26
      -
      -
      - SPI0/1

    * - GPIO27
      -
      -
      - SPI0/1

    * - GPIO28
      -
      -
      - SPI0/1

    * - GPIO29
      -
      -
      - SPI0/1

    * - GPIO30
      -
      -
      - SPI0/1

    * - GPIO31
      -
      -
      - SPI0/1

    * - GPIO32
      -
      -
      - SPI0/1

    * - GPIO33
      -
      -
      - SPI0/1

    * - GPIO34
      -
      -
      - SPI0/1

    * - GPIO35
      -
      -
      - SPI0/1

    * - GPIO36
      -
      -
      - SPI0/1

    * - GPIO37
      -
      -
      - SPI0/1

    * - GPIO38
      -
      -
      -
    * - GPIO39
      -
      -
      -
    * - GPIO40
      -
      -
      -
    * - GPIO41
      -
      -
      -
    * - GPIO42
      -
      -
      -
    * - GPIO43
      -
      -
      -
    * - GPIO44
      -
      -
      -
    * - GPIO45
      -
      -
      -
    * - GPIO46
      -
      -
      -
    * - GPIO47
      -
      -
      -
    * - GPIO48
      -
      -
      -
.. Note::

    - ストラッピングピン: 一部のピンはストラッピングピンとして使われます。詳細は *{IDF_TARGET_NAME} データシート* > *Boot Configurations* [`PDF <{IDF_TARGET_DATASHEET_EN_URL}#cd-pins-strap>`__] を参照してください。
    - SPI0/1: GPIO26 ~ GPIO32 は、通常 SPI フラッシュと PSRAM に使われ、ほかの用途には推奨しません。Octal フラッシュ、Octal PSRAM、またはその両方を使う場合、GPIO33 ~ GPIO37 は SPIIO4 ~ SPIIO7 と SPIDQS に接続されます。そのため、ESP32-S3R8 / ESP32-S3R8V チップを搭載したボードでは、GPIO33 ~ GPIO37 もほかの用途には推奨しません。
    - USB-JTAG: GPIO19 と GPIO20 は、既定で USB-JTAG に使われます。通常の GPIO として動作するよう設定し直すと、USB-JTAG 機能は無効になります。

---
