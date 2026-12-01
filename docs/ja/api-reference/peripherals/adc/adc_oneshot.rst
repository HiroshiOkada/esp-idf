アナログ・デジタルコンバータ（ADC）ワンショットモードドライバー
===============================================================

:link_to_translation:`en:[English]`

はじめに
--------

この文書は、{IDF_TARGET_NAME} の ADC ワンショットモードドライバーを説明します。

ワンショットモードでは、選んだアナログ入力チャネルに対して、必要なときに 1 回だけ ADC 変換を実行できます。たまにサンプリングする用途や、きっかけに応じてサンプリングする用途に向いています。

.. only:: SOC_ADC_DMA_SUPPORTED

    連続してデータを取得するには、{IDF_TARGET_NAME} の `ADC 連続モードドライバー（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/adc/adc_continuous.html>`_ を使います。

機能の概要
----------

ADC をインストールして動かす、典型的な手順は次の節で説明します。

- :ref:`adc-oneshot-resource-allocation` - ADC ハンドルを得るために設定するパラメータと、ADC の使用を終えたときにリソースを解放する方法を説明します。
- :ref:`adc-oneshot-unit-configuration` - ADC の生の変換結果を得るために、ADC ユニットへ設定するパラメータを説明します。
- :ref:`adc-oneshot-read-conversion-result` - ADC の生の変換結果を得る方法を説明します。
- :ref:`hardware_limitations_adc_oneshot` - ADC に関するハードウェアの制限を説明します。
- :ref:`adc-oneshot-power-management` - 電源管理に関する情報を説明します。
- :ref:`adc-oneshot-iram-safe` - キャッシュが無効なときに、ADC の生の変換結果を読むための留意点を説明します。
- :ref:`adc-oneshot-thread-safety` - ドライバーがスレッドセーフであることを保証している API を列挙します。
- :ref:`adc-oneshot-kconfig-options` - ドライバーの動作を変える、対応している Kconfig オプションを列挙します。

.. _adc-oneshot-resource-allocation:

リソースの割り当て
^^^^^^^^^^^^^^^^^^

ADC ワンショットモードドライバーは、{IDF_TARGET_NAME} の SAR ADC モジュールを基に実装されています。ESP チップによって、独立した ADC の数は異なることがあります。ワンショットモードドライバーから見ると、ADC インスタンスは :cpp:type:`adc_oneshot_unit_handle_t` で表します。

ADC インスタンスをインストールするには、必要な初期設定構造体 :cpp:type:`adc_oneshot_unit_init_cfg_t` を設定します。

- :cpp:member:`adc_oneshot_unit_init_cfg_t::unit_id` は ADC を選びます。この ADC 専用のアナログ IO は、`テクニカルリファレンスマニュアル <{IDF_TARGET_TRM_EN_URL}>`__ を参照してください。
- :cpp:member:`adc_oneshot_unit_init_cfg_t::clk_src` は ADC のクロック源を選びます。0 にすると、ドライバーは既定のクロック源を使います。詳細は :cpp:type:`adc_oneshot_clk_src_t` を参照してください。
- :cpp:member:`adc_oneshot_unit_init_cfg_t::ulp_mode` は、ADC を ULP モードで動かすかどうかを設定します。

.. todo::

    ULP ADC に関するドキュメントをここに追加します。

ADC の初期設定を終えたら、用意した :cpp:type:`adc_oneshot_unit_init_cfg_t` を渡して :cpp:func:`adc_oneshot_new_unit` を呼びます。割り当てに成功すると、この関数は ADC ユニットのハンドルを返します。

この関数は、引数が不正な場合やメモリ不足などの理由で失敗することがあります。特に、割り当てようとした ADC インスタンスがすでに登録されていると、:c:macro:`ESP_ERR_NOT_FOUND` を返します。使える ADC の数は :c:macro:`SOC_ADC_PERIPH_NUM` に記録されています。

以前に作成した ADC インスタンスが不要になったら、:cpp:func:`adc_oneshot_del_unit` を呼んで解放してください。関連するハードウェアとソフトウェアのリソースも解放されます。

通常のワンショットモードで ADC ユニットのハンドルを作る
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code:: c

    adc_oneshot_unit_handle_t adc1_handle;
    adc_oneshot_unit_init_cfg_t init_config1 = {
        .unit_id = ADC_UNIT_1,
        .ulp_mode = ADC_ULP_MODE_DISABLE,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config1, &adc1_handle));


ADC ユニットを解放する
~~~~~~~~~~~~~~~~~~~~~~

.. code:: c

    ESP_ERROR_CHECK(adc_oneshot_del_unit(adc1_handle));


.. _adc-oneshot-unit-configuration:

ユニットの設定
^^^^^^^^^^^^^^

ADC インスタンスを作成したあと、:cpp:type:`adc_oneshot_chan_cfg_t` を設定して、アナログ信号を測定する ADC の IO を構成します。

- :cpp:member:`adc_oneshot_chan_cfg_t::atten` は ADC の減衰です。`データシート <{IDF_TARGET_DATASHEET_EN_URL}>`__ の ``ADC Characteristics`` を参照してください。
- :cpp:member:`adc_oneshot_chan_cfg_t::bitwidth` は、生の変換結果のビット幅です。

.. note::

    IO に対応する ADC チャネル番号は、`テクニカルリファレンスマニュアル <{IDF_TARGET_TRM_EN_URL}>`__ で ADC の IO を確認してください。

    あわせて、:cpp:func:`adc_continuous_io_to_channel` と :cpp:func:`adc_continuous_channel_to_io` で、ADC チャネルと ADC の IO を調べられます。

設定を有効にするには、上の設定構造体を渡して :cpp:func:`adc_oneshot_config_channel` を呼びます。設定する ADC チャネルも指定します。:cpp:func:`adc_oneshot_config_channel` は複数回呼べるので、別の ADC チャネルをそれぞれ設定できます。ドライバーは、これらのチャネル設定を内部に保存します。


2 つの ADC チャネルを設定する
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. only:: not esp32s31

    .. code:: c

        adc_oneshot_chan_cfg_t config = {
            .bitwidth = ADC_BITWIDTH_DEFAULT,
            .atten = ADC_ATTEN_DB_12,
        };
        ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, EXAMPLE_ADC1_CHAN0, &config));
        ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, EXAMPLE_ADC1_CHAN1, &config));

.. only:: esp32s31

    .. code:: c

        adc_oneshot_chan_cfg_t config = {
            .bitwidth = ADC_BITWIDTH_DEFAULT,
            .atten = ADC_ATTEN_DB_0,
        };
        ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, EXAMPLE_ADC1_CHAN0, &config));
        ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, EXAMPLE_ADC1_CHAN1, &config));


.. _adc-oneshot-read-conversion-result:

変換結果を読む
^^^^^^^^^^^^^^

上の設定が終わると、ADC は設定済みのチャネルからアナログ信号を測定できます。:cpp:func:`adc_oneshot_read` を呼ぶと、ADC チャネルの生の変換結果を取得できます。

- :cpp:func:`adc_oneshot_read` は安全に使えます。ADC はほかのドライバーや周辺機能と共有されています。:ref:`hardware_limitations_adc_oneshot` を参照してください。この関数はミューテックスを使い、ハードウェアの同時使用を避けます。そのため、ISR のコンテキストでは使わないでください。ほかのドライバーや周辺機能が ADC を使っていると失敗し、:c:macro:`ESP_ERR_TIMEOUT` を返すことがあります。このときの ADC の生の結果は無効です。

引数が不正なときも、この関数は失敗します。

この関数が返す変換結果は生データです。キャリブレーション API で mV 単位の電圧に変換します。`キャリブレーション（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/adc/adc_calibration.html>`_ を参照してください。

.. only:: esp32s31

    {IDF_TARGET_NAME} では、:cpp:func:`adc_oneshot_read` は 17 ビットのコンパレータベクトルを返します。:cpp:func:`adc_cali_chan_raw_to_voltage` を呼びます。偶数チャネルは N 側、奇数チャネルは P 側です。

.. only:: not esp32s31

    :cpp:func:`adc_cali_raw_to_voltage` を呼びます。方式が ADC チャネルを必要とする場合は、:cpp:func:`adc_cali_chan_raw_to_voltage` を使います。


生の結果を読む
~~~~~~~~~~~~~~

.. code:: c

    ESP_ERROR_CHECK(adc_oneshot_read(adc1_handle, EXAMPLE_ADC1_CHAN0, &adc_raw[0][0]));
    ESP_LOGI(TAG, "ADC%d Channel[%d] Raw Data: %d", ADC_UNIT_1 + 1, EXAMPLE_ADC1_CHAN0, adc_raw[0][0]);

    ESP_ERROR_CHECK(adc_oneshot_read(adc1_handle, EXAMPLE_ADC1_CHAN1, &adc_raw[0][1]));
    ESP_LOGI(TAG, "ADC%d Channel[%d] Raw Data: %d", ADC_UNIT_1 + 1, EXAMPLE_ADC1_CHAN1, adc_raw[0][1]);


.. _hardware_limitations_adc_oneshot:

ハードウェアの制限
^^^^^^^^^^^^^^^^^^

.. list::

    :not esp32s31: - 乱数生成器（RNG）は ADC を入力源に使います。:cpp:func:`adc_oneshot_read` が動作しているあいだ、RNG が生成する乱数のランダム性は下がります。
    :SOC_ADC_DMA_SUPPORTED: - 特定の ADC ユニットは、ある時点では連続モードかワンショットモードのどちらか一方でしか動作できません。:cpp:func:`adc_oneshot_read` はこの保護を提供します。
    :esp32 or esp32s2 or esp32s3: - ADC2 は Wi-Fi でも使われます。:cpp:func:`adc_oneshot_read` は、Wi-Fi ドライバーと ADC ワンショットモードドライバーのあいだの保護を提供します。
    :esp32c3: - ハードウェアの制限により、ADC2 のワンショットモードはサポートされなくなりました。結果が安定しません。この問題は `ESP32-C3 Series SoC Errata <https://www.espressif.com/sites/default/files/documentation/esp32-c3_errata_en.pdf>`_ に記載されています。互換性のため、``CONFIG_ADC_ONESHOT_FORCE_USE_ADC2_ON_C3`` を有効にすると、ADC2 を強制的に使えます。
    :esp32: - ESP32-DevKitC では、開発ボードが自動書き込みに使っているため、GPIO0 をワンショットモードで使えません。
    :esp32: - ESP-WROVER-KIT では、別の目的で外部接続されているため、GPIO 0、2、4、15 は使えません。

.. _adc-oneshot-power-management:

電源管理
^^^^^^^^

電源管理が有効なとき、つまり ``CONFIG_PM_ENABLE`` がオンのとき、システムがアイドル状態になるとシステムクロック周波数が変わることがあります。ただし ADC ワンショットモードドライバーはポーリングで動作し、:cpp:func:`adc_oneshot_read` は関数が戻るまで CPU をポーリングします。このあいだ、ADC ワンショットモードドライバーが動いているタスクはブロックされません。そのため、読み取り中のクロック周波数は安定しています。


.. _adc-oneshot-iram-safe:

IRAM セーフ
^^^^^^^^^^^

既定では、ADC ワンショットモードドライバーの API は、キャッシュが無効なときには実行しない想定です。フラッシュの書き込みや消去、OTA などの理由でキャッシュが無効になることがあります。キャッシュが無効なときにこれらの API を実行すると、``Illegal Instruction`` や ``Load/Store Prohibited`` のようなエラーが出ることがあります。


.. _adc-oneshot-thread-safety:

スレッドセーフ
^^^^^^^^^^^^^^

- :cpp:func:`adc_oneshot_new_unit`
- :cpp:func:`adc_oneshot_config_channel`
- :cpp:func:`adc_oneshot_read`
- :cpp:func:`adc_oneshot_del_unit`

上の関数はスレッドセーフであることが保証されています。追加のロックで保護しなくても、別々の RTOS タスクから呼べます。


.. _adc-oneshot-kconfig-options:

Kconfig オプション
^^^^^^^^^^^^^^^^^^

- ``CONFIG_ADC_ONESHOT_CTRL_FUNC_IN_IRAM`` は、ADC の高速読み取り関数を置く場所（IRAM または Flash）を制御します。詳細は :ref:`adc-oneshot-iram-safe` を参照してください。


アプリケーション例
------------------

* :example:`peripherals/adc/oneshot_read` は、ADC ワンショットモードドライバーで GPIO ピンからワンショットの ADC 読み取り値を取得する方法と、ADC キャリブレーション関数で mV 単位の校正済み結果を得る方法を、{IDF_TARGET_NAME} で示します。


API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/adc/adc_oneshot.html>`_
