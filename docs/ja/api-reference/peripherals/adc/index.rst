アナログ・デジタルコンバータ（ADC）
===================================

:link_to_translation:`en:[English]`

概要
----

このガイドは、{IDF_TARGET_NAME} の ADC（アナログ・デジタルコンバータ）コントローラを説明します。最初に、変換の原理、生データの分解能、基準電圧、減衰といった基本を紹介します。そのあと、対応している 2 つのドライバーモード、ワンショットモードと連続モード、および精度を高める ADC キャリブレーションを順に説明します。

{IDF_TARGET_NAME} には、複数の入力チャネルからアナログ信号を測定する ADC が {IDF_TARGET_SOC_ADC_PERIPH_NUM} 個あります。測定チャネル（アナログ対応ピン）の数、電圧範囲、その他の ADC 特性は、`データシート <{IDF_TARGET_DATASHEET_EN_URL}>`__ を参照してください。


ADC 変換
--------

.. only:: not esp32s31

    ADC 変換は、入力されたアナログ電圧をデジタル値へ変換する処理です。ADC ドライバー API が返す結果は、アナログ入力をデジタルで表した生データです。

    既定では、この生の ADC 結果のビット幅は 12 ビットです。入力電圧の範囲は 4096（2\ :sup:`12`）段階に分割され、検出できる入力信号の最小変化が決まります。

    生の ADC 結果 ``data`` に対応する電圧 ``Vdata`` は、次の式で計算します。

    .. math::

        V_{data} = \frac{data}{2^{bitwidth} - 1} \times V_{ref}

    ここで、

    - ``data`` は生の ADC 結果です。
    - ``bitwidth`` は ADC 結果の分解能です（例: 12 ビット）。
    - ``Vref`` は ADC の基準電圧です。

    設計上、``Vref`` は 1100 mV です。ただし製造ばらつきにより、実際の値はチップによって 1000 mV から 1200 mV の範囲になります。

    校正済みの正確な電圧を得るには、`キャリブレーション（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/adc/adc_calibration.html>`_ を参照してください。実際の ``Vref`` に基づいて生の結果を補正する、ADC キャリブレーションドライバーの使い方を説明しています。

.. only:: esp32s31

    ADC 変換は、入力されたアナログ電圧をデジタル値へ変換する処理です。ESP32-S31 では、:cpp:func:`adc_oneshot_read` と :cpp:func:`adc_continuous_read` の結果をミリボルトの電圧へ変換するために、:cpp:func:`adc_cali_chan_raw_to_voltage` を使います。


ADC の減衰
----------

.. only:: not esp32s31

    ADC は 0 V から ``Vref`` までのアナログ電圧を測定できます。それより高い電圧を測るには、信号を ADC に渡す前に減衰させます。

    対応している減衰量は次のとおりです。

    - 0 dB（k≈100%）
    - 2.5 dB（k≈75%）
    - 6 dB（k≈50%）
    - 12 dB（k≈25%）

    減衰量を大きくすると、より高い入力電圧を測定できます。減衰を適用したあとの電圧 ``Vdata`` は、次の式で計算します。

    .. math::

        V_{data} = \frac{V_{ref}}{k}\times{\frac{data}{2^{bitwidth} - 1}}

    ここで、

    - ``k`` は減衰量に対応する比率です。
    - その他の変数は上で定義したとおりです。

    .. only:: not esp32

        各減衰設定に対応する入力電圧範囲の詳細は、`データシート <{IDF_TARGET_DATASHEET_EN_URL}>`__ の Electrical Characteristics > ADC Characteristics を参照してください。

    .. only:: esp32

        各減衰設定に対応する入力電圧範囲の詳細は、`データシート <{IDF_TARGET_DATASHEET_EN_URL}>`__ の Function Description > Analog Peripherals > Analog-to-Digital Converter (ADC) を参照してください。

.. only:: esp32s31

    ESP32-S31 が対応している減衰は 0 dB だけです。シングルエンド入力の範囲は約 -2 V から 2 V です。対応するアナログ IO と電気的特性は、`データシート <{IDF_TARGET_DATASHEET_EN_URL}>`__ を参照してください。

ドライバーの使い方
------------------

.. list::

    - ADC ユニットは **ワンショットモード** に対応しています。ワンショットモードは単発のサンプリングに向いています。ADC は一度に 1 つのチャネルをサンプリングします。
    :SOC_ADC_DMA_SUPPORTED: - 各 ADC ユニットは **連続モード** に対応しています。連続モードは連続サンプリング用です。ADC は複数のチャネルを順にサンプリングするか、1 つのチャネルを連続してサンプリングします。

実装の詳細は、次のガイドを参照してください。

.. toctree::
    :maxdepth: 2

    adc_oneshot
    連続モード（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/adc/adc_continuous.html>


ADC キャリブレーション
----------------------

ADC キャリブレーションドライバーは、ソフトウェアで偏差を補正し、より正確な出力結果を得ます。

詳細は、次のガイドを参照してください。

.. toctree::
    :maxdepth: 2

    キャリブレーション（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/adc/adc_calibration.html>

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/adc/index.html>`_
