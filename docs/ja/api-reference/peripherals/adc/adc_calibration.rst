アナログ・デジタルコンバータ（ADC）キャリブレーションドライバー
===============================================================

:link_to_translation:`en:[English]`

はじめに
--------

.. only:: not esp32s31

    {IDF_TARGET_NAME} では、アナログ・デジタルコンバータ（ADC）は入力アナログ電圧を基準と比較し、出力デジタル結果の各ビットを決定します。設計上、{IDF_TARGET_NAME} の ADC 基準電圧は 1100 mV です。ただし実際の基準電圧はチップにより 1000 mV から 1200 mV の範囲になります。本ガイドでは、基準電圧の差の影響を抑え、より正確な結果を得る ADC キャリブレーションドライバーを紹介します。

.. only:: esp32s31

    本ガイドでは、ADC 生結果をミリボルト単位のより正確な電圧へ変換する ADC キャリブレーションドライバーを紹介します。キャリブレーションスキーム作成後は :cpp:func:`adc_cali_chan_raw_to_voltage` を呼びます。


機能の概要
----------

ADC キャリブレーションドライバーをインストールして使う典型的な手順は、次の節で説明します。

.. list::

 - :ref:`adc-calibration-scheme-creation` — キャリブレーションスキームハンドルの作成と削除方法を説明します。
 - :ref:`adc-result-conversion` — ADC 生結果を校正結果へ変換する方法を説明します。
 - :ref:`adc-thread-safety` — ドライバーがスレッドセーフであることを保証する API を列挙します。
 - :ref:`Minimize Noise <adc-minimize-noise>` — ノイズを抑える一般的な方法を説明します。
 :esp32: - :ref:`adc-kconfig-options` — ドライバー動作に影響する対応 Kconfig オプションを列挙します。


.. _adc-calibration-scheme-creation:

キャリブレーションスキームの作成
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ADC キャリブレーションドライバーは ADC キャリブレーションスキームを提供します。ドライバーの観点では、スキームはキャリブレーションハンドル :cpp:type:`adc_cali_handle_t` 向けに作成されます。

:cpp:func:`adc_cali_check_scheme` でチップがサポートするスキームを確認できます。既知ならこの手順は省略し、対応する作成関数を呼べます。

カスタムスキームを使う場合は :cpp:func:`adc_cali_check_scheme` を変更するか、この手順を省略してカスタム作成関数を呼びます。

.. only:: esp32 or esp32s2 or esp32c2 or esp32s31

    ADC キャリブレーション Line Fitting スキーム
    ````````````````````````````````````````````

    {IDF_TARGET_NAME} は :c:macro:`ADC_CALI_SCHEME_VER_LINE_FITTING` スキームをサポートします。作成には先に :cpp:type:`adc_cali_line_fitting_config_t` を設定します。

    - :cpp:member:`adc_cali_line_fitting_config_t::unit_id`、ADC 生結果の由来 ADC です。
    - :cpp:member:`adc_cali_line_fitting_config_t::atten`、生結果が使う ADC 減衰です。
    - :cpp:member:`adc_cali_line_fitting_config_t::bitwidth`、生結果のビット幅です。

    .. only:: esp32s31

        対応しているのは :c:macro:`ADC_ATTEN_DB_0` のみです。:cpp:func:`adc_cali_chan_raw_to_voltage` で生結果を変換します。各チャネルは差動ペアの片側に属します。偶数チャネルは N 側（シングルエンドでは極性反転）、奇数は P 側です。キャリブレーション eFuse が未焼成でもスキーム作成は成功し、恒等変換（``k = 1``、``b = 0``）を適用します。

    .. only:: esp32s2

        ESP32-S2 のワンショット変換は 13 ビット生結果、連続変換は 12 ビット生結果です。:cpp:member:`adc_cali_line_fitting_config_t::bitwidth` を生結果の出所に合わせてください。ドライバーは係数適用前に 12 ビット連続結果を内部正規化します。

    .. only:: esp32

        設定 :cpp:member:`adc_cali_line_fitting_config_t::default_vref` もあります。通常は 0 で十分です。Line Fitting はこの値に依存しません。ただしボードで Line Fitting に必要な eFuse ビットが未焼成なら、ドライバーはこの値でキャリブレーションします。

        :cpp:func:`adc_cali_scheme_line_fitting_check_efuse` で eFuse ビットを確認できます。通常 Line Fitting の eFuse 値は :c:macro:`ADC_CALI_LINE_FITTING_EFUSE_VAL_EFUSE_TP` または :c:macro:`ADC_CALI_LINE_FITTING_EFUSE_VAL_EFUSE_VREF` で、eFuse に焼かれたパラメータでキャリブレーションします。

        eFuse 値が :c:macro:`ADC_CALI_LINE_FITTING_EFUSE_VAL_DEFAULT_VREF` のときは :cpp:member:`esp_adc_cali_line_fitting_init::default_vref` を設定します。default vref はキャリブレーション時パラメータとして渡す ADC 基準電圧の推定値です。

    設定後、:cpp:func:`adc_cali_create_scheme_line_fitting` で Line Fitting ハンドルを作成します。

    .. only:: esp32s2

        :c:macro:`ESP_ERR_INVALID_ARG` や :c:macro:`ESP_ERR_NO_MEM` などで失敗することがあります。特に :c:macro:`ESP_ERR_NOT_SUPPORTED` は、必要なキャリブレーション eFuse ビットがボードに焼かれていないことを意味します。

    .. code:: c

        ESP_LOGI(TAG, "calibration scheme version is %s", "Line Fitting");
        adc_cali_line_fitting_config_t cali_config = {
            .unit_id = unit,
            .atten = atten,
            .bitwidth = ADC_BITWIDTH_DEFAULT,
        };
        ESP_ERROR_CHECK(adc_cali_create_scheme_line_fitting(&cali_config, &handle));


    キャリブレーションが不要になったら :cpp:func:`adc_cali_delete_scheme_line_fitting` でハンドルを削除してください。


    Line Fitting スキームの削除
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~

    .. code:: c

        ESP_LOGI(TAG, "delete %s calibration scheme", "Line Fitting");
        ESP_ERROR_CHECK(adc_cali_delete_scheme_line_fitting(handle));


.. only:: esp32c3 or esp32s3 or esp32c6 or esp32h2 or esp32c5 or esp32p4

    ADC キャリブレーション Curve Fitting スキーム
    ``````````````````````````````````````````````

    {IDF_TARGET_NAME} は :c:macro:`ADC_CALI_SCHEME_VER_CURVE_FITTING` スキームをサポートします。作成には先に :cpp:type:`adc_cali_curve_fitting_config_t` を設定します。


    .. only:: esp32c3 or esp32s3

        -  :cpp:member:`adc_cali_curve_fitting_config_t::unit_id`、ADC 生結果の由来 ADC です。
        -  :cpp:member:`adc_cali_curve_fitting_config_t::chan`、拡張用に残されたメンバーです。スキームは減衰でのみ異なり、チャネル間の差はありません。
        -  :cpp:member:`adc_cali_curve_fitting_config_t::atten`、生結果が使う ADC 減衰です。
        -  :cpp:member:`adc_cali_curve_fitting_config_t::bitwidth`、生結果のビット幅です。

    .. only:: esp32c6 or esp32h2 or esp32c5 or esp32p4

        -  :cpp:member:`adc_cali_curve_fitting_config_t::unit_id`、ADC 生結果の由来 ADC です。
        -  :cpp:member:`adc_cali_curve_fitting_config_t::chan`、生結果の ADC チャネルです。スキームは減衰だけでなくチャネルにも関連します。
        -  :cpp:member:`adc_cali_curve_fitting_config_t::atten`、生結果が使う ADC 減衰です。
        -  :cpp:member:`adc_cali_curve_fitting_config_t::bitwidth`、生結果のビット幅です。

    設定後、:cpp:func:`adc_cali_create_scheme_curve_fitting` で Curve Fitting ハンドルを作成します。:c:macro:`ESP_ERR_INVALID_ARG` や :c:macro:`ESP_ERR_NO_MEM` などで失敗することがあります。

    ADC キャリブレーション eFuse 関連の失敗
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    :cpp:func:`adc_cali_create_scheme_curve_fitting` が :c:macro:`ESP_ERR_NOT_SUPPORTED` を返すとき、必要なキャリブレーション eFuse ビットがボード上で正しくありません。

    ESP-IDF が提供する ADC キャリブレーションスキームは、特定のオンチップ eFuse ビットの値に基づきます。Espressif はモジュール製造時にこれらのビットを焼くため、利用者が自分で焼く必要は通常ありません。

    このエラーが出た場合は `Technical Inquiries <https://www.espressif.com/en/contact-us/technical-inquiries>`__ からお問い合わせください。

    Curve Fitting スキームの作成
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    .. code:: c

        ESP_LOGI(TAG, "calibration scheme version is %s", "Curve Fitting");
        adc_cali_curve_fitting_config_t cali_config = {
            .unit_id = unit,
            .atten = atten,
            .bitwidth = ADC_BITWIDTH_DEFAULT,
        };
        ESP_ERROR_CHECK(adc_cali_create_scheme_curve_fitting(&cali_config, &handle));


    キャリブレーションが不要になったら :cpp:func:`adc_cali_delete_scheme_curve_fitting` でスキームをハンドルから削除してください。


    Curve Fitting スキームの削除
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    .. code:: c

        ESP_LOGI(TAG, "delete %s calibration scheme", "Curve Fitting");
        ESP_ERROR_CHECK(adc_cali_delete_scheme_curve_fitting(handle));


.. note::

    カスタムキャリブレーションスキームを使う場合は、作成関数でハンドルを作れます。ESP ADC キャリブレーションインタフェースは ``components/esp_adc/interface/adc_cali_interface.h`` の関数テーブル ``adc_cali_scheme_t`` を参照してください。


.. _adc-result-conversion:

結果の変換
^^^^^^^^^^

キャリブレーション特性を設定したら、ADC 生結果を mV 単位の校正結果へ変換します。

.. only:: not esp32s31

    :cpp:func:`adc_cali_raw_to_voltage` を呼びます。チャネル依存補正が必要なスキームでは :cpp:func:`adc_cali_chan_raw_to_voltage` を使います。

.. only:: esp32s31

    生結果は 17 ビットコンパレータベクトルです。生結果を生成した ADC チャネルを渡して :cpp:func:`adc_cali_chan_raw_to_voltage` を呼びます。偶数チャネルは N 側、奇数は P 側です。

これらの関数は不正引数で失敗することがあります。特に :c:macro:`ESP_ERR_INVALID_STATE` はスキーム未作成を意味します。:cpp:func:`adc_cali_check_scheme` で対応スキームを確認するか、カスタムスキームでハンドルを作成してください。

.. only:: esp32c2

    .. note::

        ADC キャリブレーションは :c:macro:`ADC_ATTEN_DB_0` と :c:macro:`ADC_ATTEN_DB_12` のみサポートです。:c:macro:`ADC_ATTEN_DB_0` では減衰 0 dB で、950 mV を超える入力はサポートされません。:c:macro:`ADC_ATTEN_DB_12` では 11 dB 減衰で、2800 mV を超える入力はサポートされません。

電圧の取得
~~~~~~~~~~~~

.. only:: not esp32s31

    .. code:: c

        ESP_ERROR_CHECK(adc_cali_raw_to_voltage(adc_cali_handle, adc_raw[0][0], &voltage[0][0]));
        ESP_LOGI(TAG, "ADC%d Channel[%d] Cali Voltage: %d mV", ADC_UNIT_1 + 1, EXAMPLE_ADC1_CHAN0, voltage[0][0]);

.. only:: esp32s31

    .. code:: c

        ESP_ERROR_CHECK(adc_cali_chan_raw_to_voltage(adc_cali_handle, EXAMPLE_ADC1_CHAN0, adc_raw[0][0], &voltage[0][0]));
        ESP_LOGI(TAG, "ADC%d Channel[%d] Cali Voltage: %d mV", ADC_UNIT_1 + 1, EXAMPLE_ADC1_CHAN0, voltage[0][0]);


.. _adc-thread-safety:

スレッドセーフ
^^^^^^^^^^^^^^

ファクトリ関数 :cpp:func:`adc_cali_create_scheme_line_fitting` と :cpp:func:`adc_cali_create_scheme_curve_fitting` はドライバーによりスレッドセーフであることが保証されます。追加ロックなしで異なる RTOS タスクから呼べます。

第 1 引数が :cpp:type:`adc_cali_handle_t` のほかの関数はスレッドセーフではないため、複数タスクからの呼び出しは避けてください。


.. only:: esp32

    .. _adc-kconfig-options:

    Kconfig オプション
    ^^^^^^^^^^^^^^^^^^

    - ``CONFIG_ADC_CALI_EFUSE_TP_ENABLE`` — キャリブレーション eFuse 値が :cpp:type:`ADC_CALI_LINE_FITTING_EFUSE_VAL_EFUSE_TP` でない場合、コードサイズ削減のため無効化できます。
    - ``CONFIG_ADC_CALI_EFUSE_VREF_ENABLE`` — 値が :cpp:type:`ADC_CALI_LINE_FITTING_EFUSE_VAL_EFUSE_VREF` でない場合、コードサイズ削減のため無効化できます。
    - ``CONFIG_ADC_CALI_LUT_ENABLE`` — :c:macro:`ADC_ATTEN_DB_12` 下で生結果をキャリブレーションしない場合、コードサイズ削減のため無効化できます。


.. _adc-minimize-noise:

ノイズの低減
^^^^^^^^^^^^

{IDF_TARGET_NAME} の ADC はノイズに敏感で、読み取り値に大きなばらつきが出ることがあります。用途に応じ、使用中の ADC 入力パッドにバイパスコンデンサ（例: 100 nF セラミック）を接続してノイズを抑えることを検討してください。マルチサンプリングもノイズ影響の軽減に有効です。

.. only:: esp32

    .. figure:: ../../../../_static/diagrams/adc/adc-noise-graph.jpg
        :align: center
        :alt: ADC noise mitigation

        コンデンサと 64 サンプルマルチサンプリングによるノイズ低減の模式図。


API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/adc/adc_calibration.html>`_

