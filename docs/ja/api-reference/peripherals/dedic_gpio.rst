専用 GPIO
=========

:link_to_translation:`en:[English]`

概要
----

専用 GPIO は、CPU が GPIO マトリックスおよび IO MUX とやり取りするために設計されています。「専用」に設定された GPIO は CPU 命令で直接アクセスできるため、GPIO の反転速度を高くしやすく、ビットバンギングでシリアル／パラレルインタフェースをエミュレートしやすくなります。この「CPU 専用」方式で GPIO をトグルするオーバーヘッドは小さいため、オシロスコープを使った性能測定のような用途に適しています。


GPIO バンドルの作成／破棄
--------------------------

GPIO バンドルは複数の GPIO のグループで、1 つの CPU サイクルで同時に操作できます。1 つのバンドルに含められる GPIO の最大数は CPU ごとに制限があります。さらに GPIO バンドルは、そのバンドルが属する CPU との関連が強いです。**GPIO バンドルに対する操作はすべて、バンドルが属するのと同じ CPU コアで動作するタスク内で行ってください。** 同様に、その GPIO バンドルを操作できるのは、同じ CPU コアにインストールされた ISR だけです。

.. note::

    専用 GPIO は CPU 周辺機能に近く、CPU コアとの関連が強いです。GPIO バンドルのインストールと操作は同じタスク内で行い、そのタスクは CPU コアにピン留めすることを強く推奨します。たとえば GPIO_A が CPU_0 に接続されているのに、CPU_1 から専用 GPIO 命令が発行されても、GPIO_A を制御することはできません。

GPIO バンドルをインストールするには、:cpp:func:`dedic_gpio_new_bundle` を呼んでソフトウェアリソースを割り当て、専用チャネルをユーザーが選んだ GPIO に接続します。GPIO バンドルの設定は :cpp:type:`dedic_gpio_bundle_config_t` 構造体にまとめられています。

- :cpp:member:`dedic_gpio_bundle_config_t::gpio_array`: GPIO 番号を格納する配列です。
- :cpp:member:`dedic_gpio_bundle_config_t::array_size`: :cpp:member:`dedic_gpio_bundle_config_t::gpio_array` の要素数です。
- :cpp:member:`dedic_gpio_bundle_config_t::in_en` と :cpp:member:`dedic_gpio_bundle_config_t::out_en` は、GPIO の入力・出力機能を有効にするかどうかを設定します。
- :cpp:member:`dedic_gpio_bundle_config_t::in_invert` と :cpp:member:`dedic_gpio_bundle_config_t::out_invert` は、GPIO 信号を反転するかどうかを設定します。

次のコードは、出力専用の GPIO バンドルをインストールする例です。

.. highlight:: c

::

    // Create bundleA, output only
    dedic_gpio_bundle_handle_t bundleA = NULL;
    dedic_gpio_bundle_config_t bundleA_config = {
        .gpio_array = bundleA_gpios,
        .array_size = sizeof(bundleA_gpios) / sizeof(bundleA_gpios[0]),
        .flags = {
            .out_en = 1,
        },
    };
    ESP_ERROR_CHECK(dedic_gpio_new_bundle(&bundleA_config, &bundleA));


GPIO バンドルをアンインストールするには、:cpp:func:`dedic_gpio_del_bundle` を呼びます。


GPIO バンドルの操作
--------------------

.. list-table::
   :widths: 50 50
   :header-rows: 1

   * - 操作
     - 関数
   * - マスクでバンドル内の GPIO に書き込む
     - :cpp:func:`dedic_gpio_bundle_write`
   * - 指定 GPIO バンドルから出力されている値を読み取る
     - :cpp:func:`dedic_gpio_bundle_read_out`
   * - 指定 GPIO バンドルへ入力されている値を読み取る
     - :cpp:func:`dedic_gpio_bundle_read_in`

.. note::

    上記の関数だけでは、関数呼び出しのオーバーヘッドや内部のビット操作のため、GPIO の反転速度が十分に上がらないことがあります。オーバーヘッドを減らすには、代わりに :ref:`manipulate_gpios_by_writing_assembly_code` を試してください。その場合、スレッドセーフは利用者自身で担保する必要があります。

.. _manipulate_gpios_by_writing_assembly_code:

アセンブリコードで GPIO を操作する
----------------------------------

上級者向けには、アセンブリコードを書くか CPU 低レベル API を呼び出して GPIO を操作できます。一般的な手順は次のとおりです。

1. GPIO バンドルを割り当てる: :cpp:func:`dedic_gpio_new_bundle`
2. そのバンドルが占有するマスクを問い合わせる: :cpp:func:`dedic_gpio_get_out_mask` および／または :cpp:func:`dedic_gpio_get_in_mask`
3. そのマスクを使って CPU LL API（例: `dedic_gpio_cpu_ll_write_mask`）を呼ぶか、アセンブリコードを書く
4. IO をトグルする最速の方法は、専用の set/clear 命令を使うことです。

    .. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

        - GPIO のビットをセット: ``set_bit_gpio_out imm[7:0]``
        - GPIO のビットをクリア: ``clr_bit_gpio_out imm[7:0]``
        - 注: 即値の幅は専用 GPIO チャネル数に依存します

    .. only:: CONFIG_IDF_TARGET_ARCH_RISCV

        - GPIO のビットをセット: ``csrrsi rd, csr, imm[4:0]``
        - GPIO のビットをクリア: ``csrrci rd, csr, imm[4:0]``
        - 注: 下位 4 つの GPIO チャネルしか制御できません

.. only:: esp32s2

    対応している専用 GPIO 命令の詳細は、**{IDF_TARGET_NAME} テクニカルリファレンスマニュアル** > **IO MUX and GPIO Matrix (GPIO, IO_MUX)** [`PDF <{IDF_TARGET_TRM_EN_URL}#iomuxgpio>`__] を参照してください。

.. only:: esp32s3

    対応している専用 GPIO 命令の詳細は、**{IDF_TARGET_NAME} テクニカルリファレンスマニュアル** > **Processor Instruction Extensions (PIE) (to be added later)** [`PDF <{IDF_TARGET_TRM_EN_URL}#pie>`__] を参照してください。

.. only:: not (esp32s2 or esp32s3)

    対応している専用 GPIO 命令の詳細は、**{IDF_TARGET_NAME} テクニカルリファレンスマニュアル** > **ESP-RISC-V CPU** [`PDF <{IDF_TARGET_TRM_EN_URL}#riscvcpu>`__] を参照してください。

専用 CPU 命令の一部は、ヘルパーインライン関数として ``hal/dedic_gpio_cpu_ll.h`` にもラップされています。

.. note::

    アプリケーションでアセンブリコードを書くと、命令形式がターゲット間で保証されないため、ターゲット間の移植が難しくなることがあります。

.. only:: SOC_DEDIC_GPIO_HAS_INTERRUPT

    割り込み処理
    ------------

    専用 GPIO は、特定の入力イベントで割り込みを発生させることもできます。対応しているイベントはすべて :cpp:type:`dedic_gpio_intr_type_t` で定義されています。

    :cpp:func:`dedic_gpio_bundle_set_interrupt_and_callback` を呼ぶと、割り込みを有効にしてコールバックを登録できます。コールバック関数のプロトタイプは :cpp:type:`dedic_gpio_isr_callback_t` で定義されています。コールバックは、高優先度タスクが起こされた場合は true を返す必要があることに注意してください。

    .. highlight:: c

    ::

        // user defined ISR callback
        IRAM_ATTR bool dedic_gpio_isr_callback(dedic_gpio_bundle_handle_t bundle, uint32_t index, void *args)
        {
            SemaphoreHandle_t sem = (SemaphoreHandle_t)args;
            BaseType_t high_task_wakeup = pdFALSE;
            xSemaphoreGiveFromISR(sem, &high_task_wakeup);
            return high_task_wakeup == pdTRUE;
        }

        // enable positive edge interrupt on the second GPIO in the bundle (i.e., index 1)
        ESP_ERROR_CHECK(dedic_gpio_bundle_set_interrupt_and_callback(bundle, BIT(1), DEDIC_GPIO_INTR_POS_EDGE, dedic_gpio_isr_callback, sem));

        // wait for done semaphore
        xSemaphoreTake(sem, portMAX_DELAY);


アプリケーション例
------------------

.. list::

    * 専用 GPIO と関連 CPU 命令を使ったアセンブリによる UART／I2C／SPI プロトコルのソフトウェアエミュレーション（ビットバンギング）: :example:`peripherals/dedicated_gpio`。
    :SOC_DEDIC_GPIO_HAS_INTERRUPT: * :example:`peripherals/gpio/matrix_keyboard` は、専用 GPIO API でマトリックスキーボードを駆動する方法を示します。GPIO グループのレベル操作、エッジ割り込みの発生、GPIO グループのレベル読み取りを含みます。
    * :example:`peripherals/dedicated_gpio/soft_i2c` は、専用／高速 GPIO で I2C マスターをエミュレートし、バス上でライト・リードトランザクションを行い、厳密なタイミング要件のために一部の関数を IRAM に置く方法を示します。
    * :example:`peripherals/dedicated_gpio/soft_uart` は、{IDF_TARGET_NAME} 上で専用／高速 GPIO を使って UART バスをエミュレートし、TX ピンと RX ピンで送受信し、ボーレートなどは `menuconfig` で調整できる方法を示します。

    .. only:: CONFIG_IDF_TARGET_ARCH_RISCV

        * :example:`peripherals/dedicated_gpio/soft_spi` は、{IDF_TARGET_NAME} 上で専用／高速 GPIO を使い全二重 SPI バスをエミュレートする設定と使用方法を示します。


API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/dedic_gpio.html>`_
