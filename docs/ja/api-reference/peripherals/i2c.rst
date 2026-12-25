集積回路間通信（I2C）
=====================

:link_to_translation:`en:[English]`

はじめに
--------

I2C は、シリアルで同期式の半二重通信プロトコルです。複数のデバイスに対応し、同一バス上で複数のマスターとスレーブを共存させられます。信号線は、抵抗でプルアップした 2 本の双方向オープンドレイン線、シリアルデータ線（SDA）とシリアルクロック線（SCL）です。

{IDF_TARGET_NAME} には、I2C バス上の通信を処理する I2C コントローラー（ポートとも呼びます）が {IDF_TARGET_SOC_HP_I2C_NUM} 個あります。

.. only:: not esp32c2

    1 つの I2C コントローラーは、マスターにもスレーブにもなれます。

.. only:: esp32c2

    I2C コントローラーは、マスターにしかなれません。

.. only:: SOC_LP_I2C_SUPPORTED

    さらに、{IDF_TARGET_NAME} チップには低消費電力（LP）I2C コントローラーが 1 つあります。通常の I2C を簡略化した版です。通常、LP I2C コントローラーが対応するのは基本的な I2C 機能だけで、RAM サイズはかなり小さく、スレーブモードには対応しません。HP I2C と LP I2C の相違点の一覧は、*{IDF_TARGET_NAME} テクニカルリファレンスマニュアル* > *I2C コントローラー（I2C）* > *機能* [`PDF <{IDF_TARGET_TRM_EN_URL}#i2c>`__] を参照してください。

    HP I2C では足りないときに、LP I2C ペリフェラルを使えます。ただし、LP I2C は HP I2C のすべての機能には対応していません。使う前にドキュメントを読んでください。

一般に、I2C スレーブデバイスは 7 ビットアドレスまたは 10 ビットアドレスを持ちます。{IDF_TARGET_NAME} は I2C のスタンダードモード（Sm）とファストモード（Fm）の両方に対応し、それぞれ最大 100 kHz と 400 kHz です。

.. warning::

    マスターモードでの SCL のクロック周波数は、400 kHz より大きくしないでください。

.. note::

    SCL の周波数は、プルアップ抵抗と配線容量の両方の影響を受けます。周波数を正確にするため、適切なプルアップ抵抗を選ぶことを強く推奨します。プルアップ抵抗の推奨値は、通常 1 kΩ から 10 kΩ です。

    周波数が高くなるほど、プルアップ抵抗は小さくします（ただし 1 kΩ 未満にはしません）。抵抗が大きいと電流が減り、クロックの切り替え時間が長くなって周波数が下がるためです。2 kΩ から 5 kΩ を推奨しますが、デバイスの消費電流に応じて調整が必要になる場合もあります。

.. only:: esp32

    .. note::

        ESP32 の I2C コントローラーは、スレーブとして動作するときにクロックストレッチに対応していません。ドライバーの設定に加え、アプリケーション層でもマスターとスレーブの速度合わせと同期に注意してください。マスターの処理が速すぎ、スレーブの応答が遅いと、通信エラーやデータの欠落が起きることがあります。マスターとスレーブのデータ同期には、アプリケーション層でのデータ検証、GPIO 信号による同期、またはほかの方法を推奨します。使う前に、用途に照らして ESP32 のスレーブモードがプロジェクトの要件を満たすか確認してください。

I2C のクロック設定
------------------

.. list::

    - :cpp:enumerator:`i2c_clock_source_t::I2C_CLK_SRC_DEFAULT`: I2C の既定のクロック源です。
    :SOC_I2C_SUPPORT_XTAL: - :cpp:enumerator:`i2c_clock_source_t::I2C_CLK_SRC_XTAL`: I2C のクロック源に使う外部水晶です。
    :SOC_I2C_SUPPORT_RTC: - :cpp:enumerator:`i2c_clock_source_t::I2C_CLK_SRC_RC_FAST`: I2C のクロック源に使う、内部の 20 MHz RC 発振器です。
    :SOC_I2C_SUPPORT_APB: - :cpp:enumerator:`i2c_clock_source_t::I2C_CLK_SRC_APB`: I2C のクロック源として使う APB クロックです。
    :SOC_I2C_SUPPORT_REF_TICK: - :cpp:enumerator:`i2c_clock_source_t::I2C_CLK_SRC_REF_TICK`: 1 MHz のクロックです。

機能の概要
----------

I2C ドライバーは、次の機能を提供します。

- :ref:`i2c-resource-allocation` - 適切な設定で I2C バスを割り当てる方法を説明します。動作が終わったリソースを解放する方法も含みます。
- :ref:`i2c-master-controller` - I2C マスターコントローラーの動作を説明します。データの送信、受信、および送受信を扱います。
- :ref:`i2c-slave-controller` - I2C スレーブコントローラーの動作を説明します。データの送信と受信を扱います。
- :ref:`i2c-power-management` - クロック源の違いが消費電力にどう影響するかを説明します。
- :ref:`i2c-iram-safe` - キャッシュが無効なときも、I2C の割り込みが確実に動くようにする指針を示します。
- :ref:`i2c-thread-safety` - ドライバーがスレッドセーフであることを保証する API を列挙します。
- :ref:`i2c-kconfig-options` - ドライバーに異なる効果をもたらす、対応している Kconfig オプションを列挙します。

.. _i2c-resource-allocation:

リソースの割り当て
^^^^^^^^^^^^^^^^^^

ドライバーでは、I2C マスターバスを :cpp:type:`i2c_master_bus_handle_t` で表します。使えるポートはリソースプールで管理され、要求に応じて空いているポートが割り当てられます。

I2C マスターバスとデバイスをインストールする
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

I2C マスターバスは、バス-デバイスモデルに基づいて設計されています。I2C マスターバスのインスタンスと I2C デバイスのインスタンスを割り当てるには、:cpp:type:`i2c_master_bus_config_t` と :cpp:type:`i2c_device_config_t` を別々に指定します。

.. figure:: ../../../_static/diagrams/i2c/i2c_master_module.png
    :align: center
    :alt: I2C マスターのバス-デバイスモジュール

    I2C マスターのバス-デバイスモジュール

I2C マスターバスには、:cpp:type:`i2c_master_bus_config_t` で指定する設定が必要です。

- :cpp:member:`i2c_master_bus_config_t::i2c_port` は、コントローラーが使う I2C ポートを設定します。
- :cpp:member:`i2c_master_bus_config_t::sda_io_num` は、シリアルデータバス（SDA）の GPIO 番号を設定します。
- :cpp:member:`i2c_master_bus_config_t::scl_io_num` は、シリアルクロックバス（SCL）の GPIO 番号を設定します。
- :cpp:member:`i2c_master_bus_config_t::clk_source` は、I2C バスのクロック源を選びます。使えるクロックは :cpp:type:`i2c_clock_source_t` に列挙されています。クロック源の違いが消費電力に与える影響は、:ref:`i2c-power-management` の節を参照してください。
- :cpp:member:`i2c_master_bus_config_t::glitch_ignore_cnt` は、マスターバスのグリッチ期間を設定します。線上のグリッチ期間がこの値より短い場合、そのグリッチを除去できます。通常の値は 7 です。
- :cpp:member:`i2c_master_bus_config_t::intr_priority` は、割り込みの優先度を設定します。``0`` にすると、ドライバーは優先度が低または中の割り込み（優先度は 1、2、3 のいずれか）を使います。それ以外の場合は、:cpp:member:`i2c_master_bus_config_t::intr_priority` が示す優先度を使います。ビットマスク形式（(1<<1)、(1<<2)、(1<<3)）ではなく、数値形式（1、2、3）を使ってください。
- :cpp:member:`i2c_master_bus_config_t::trans_queue_depth` は、内部の転送キューの深さを設定します。非同期トランザクションのときだけ有効です。
- :cpp:member:`i2c_master_bus_config_t::enable_internal_pullup` は、内部プルアップを有効にします。注意: これは、高い周波数でバスをプルアップするのに十分な強さではありません。適切な外部プルアップを推奨します。
- :cpp:member:`i2c_master_bus_config_t::allow_pd` は、ライトスリープモードでドライバーがペリフェラルの電源を落とすことを許すかどうかを設定します。スリープに入る前に、システムは I2C のレジスタコンテキストを退避し、スリープモードを抜けるときに復元します。ペリフェラルの電源を落とすと、より多くの電力を節約できますが、レジスタコンテキストの保存に使うメモリは増えます。消費電力とメモリ使用量のトレードオフです。この設定は特定のハードウェア機能に依存します。対応していないチップで有効にすると、``not able to power down in light sleep`` のようなエラーメッセージが表示されます。

:cpp:type:`i2c_master_bus_config_t` の設定を指定したら、:cpp:func:`i2c_new_master_bus` を呼んで I2C マスターバスを割り当て、初期化できます。この関数は、正常に動作すると I2C バスのハンドルを返します。特に、使える I2C ポートが残っていないときは、:c:macro:`ESP_ERR_NOT_FOUND` エラーを返します。

I2C マスターデバイスには、:cpp:type:`i2c_device_config_t` で指定する設定が必要です。

- :cpp:member:`i2c_device_config_t::dev_addr_length` は、スレーブデバイスのアドレスビット長を設定します。列挙子 :cpp:enumerator:`I2C_ADDR_BIT_LEN_7`、または対応している場合は :cpp:enumerator:`I2C_ADDR_BIT_LEN_10` から選べます。
- :cpp:member:`i2c_device_config_t::device_address` は、生の I2C デバイスアドレスを設定します。デバイスアドレスをこのメンバへ直接渡してください。7 ビットアドレスのデバイスでは、読み書きビットを含む 8 ビットアドレスではなく、**7 ビット** のアドレスを使います。
- :cpp:member:`i2c_device_config_t::scl_speed_hz` は、このデバイスの SCL 線の周波数を設定します。
- :cpp:member:`i2c_device_config_t::scl_wait_us` は、SCL の待ち時間（μs）を設定します。スレーブのクロックストレッチはかなり長い時間続くことがあり（12 ms に達することもあります）、通常この値はあまり小さくしないでください。``0`` を設定すると、レジスタの既定値を使います。設定値がハードウェアの対応する最大タイムアウトを超えると、対応する最大値に切り詰められます。

必須パラメータを :cpp:type:`i2c_device_config_t` 構造体へ設定したら、:cpp:func:`i2c_master_bus_add_device` を呼んで I2C デバイスのインスタンスを割り当て、マスターバスへ追加できます。この関数は、正常に動作すると I2C デバイスのハンドルを返します。特に、I2C バスが正しく初期化されていないときにこの関数を呼ぶと、:c:macro:`ESP_ERR_INVALID_ARG` エラーになります。

.. code:: c

    #include "driver/i2c_master.h"

    i2c_master_bus_config_t i2c_mst_config = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = TEST_I2C_PORT,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };

    i2c_master_bus_handle_t bus_handle;
    ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_mst_config, &bus_handle));

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = 0x58,
        .scl_speed_hz = 100000,
    };

    i2c_master_dev_handle_t dev_handle;
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &dev_cfg, &dev_handle));

ポート経由で I2C マスターハンドルを取得する
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

I2C マスターハンドルがあるモジュール（たとえばオーディオモジュール）で初期化されていても、別のモジュール（たとえばビデオモジュール）からそのハンドルを受け取るのが難しい場合があります。ヘルパー関数 :cpp:func:`i2c_master_get_bus_handle` を使うと、ポート経由で初期化済みのハンドルを取得できます。エラーを避けるため、事前にハンドルが初期化されていることを確認してください。

.. code:: c

    // Source File 1
    #include "driver/i2c_master.h"
    i2c_master_bus_handle_t bus_handle;
    i2c_master_bus_config_t i2c_mst_config = {
        ... // same as others
    };
    ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_mst_config, &bus_handle));

    // Source File 2
    #include "driver/i2c_master.h"
    i2c_master_bus_handle_t handle;
    ESP_ERROR_CHECK(i2c_master_get_bus_handle(0, &handle));

.. only:: SOC_LP_I2C_SUPPORTED

    LP I2C ペリフェラルで I2C マスターバスをインストールする
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    LP I2C ペリフェラルで I2C マスターバスをインストールする手順は、HP I2C ペリフェラルの場合とほぼ同じです。ただし、IO、クロック源、I2C ポート番号など、注意すべき違いがあります。次のコードは、LP_I2C で I2C マスターバスをインストールする方法を示します。

    .. code:: c

        #include "driver/i2c_master.h"

        i2c_master_bus_config_t i2c_mst_config = {
            .clk_source = LP_I2C_SCLK_DEFAULT,    // clock source for LP I2C, might different from HP I2C
            .i2c_port = LP_I2C_NUM_0,             // Assign to LP I2C port
            .scl_io_num = 7,                      // SCL IO number. Please refer to technical reference manual
            .sda_io_num = 6,                      // SDA IO number. Please refer to technical reference manual
            .glitch_ignore_cnt = 7,
            .flags.enable_internal_pullup = true,
        };

        i2c_master_bus_handle_t bus_handle;
        ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_mst_config, &bus_handle));

        i2c_device_config_t dev_cfg = {
            .dev_addr_length = I2C_ADDR_BIT_LEN_7,
            .device_address = 0x58,
            .scl_speed_hz = 100000,
        };

        i2c_master_dev_handle_t dev_handle;
        ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &dev_cfg, &dev_handle));

I2C マスターバスとデバイスをアンインストールする
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

以前にインストールした I2C バスまたはデバイスが不要になった場合は、:cpp:func:`i2c_master_bus_rm_device` または :cpp:func:`i2c_del_master_bus` を呼んでリソースを回収し、基盤のハードウェアを解放することを推奨します。

マスターバスを削除する前に、バスに接続されているすべてのデバイスを取り外してください。

I2C スレーブデバイスをインストールする
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

I2C スレーブには、:cpp:type:`i2c_slave_config_t` で指定する設定が必要です。

.. list::

    - :cpp:member:`i2c_slave_config_t::i2c_port` は、コントローラーが使う I2C ポートを設定します。
    - :cpp:member:`i2c_slave_config_t::sda_io_num` は、シリアルデータバス（SDA）の GPIO 番号を設定します。
    - :cpp:member:`i2c_slave_config_t::scl_io_num` は、シリアルクロックバス（SCL）の GPIO 番号を設定します。
    - :cpp:member:`i2c_slave_config_t::clk_source` は、I2C バスのクロック源を選びます。使えるクロックは :cpp:type:`i2c_clock_source_t` に列挙されています。クロック源の違いが消費電力に与える影響は、:ref:`i2c-power-management` の節を参照してください。
    - :cpp:member:`i2c_slave_config_t::send_buf_depth` は、送信用ソフトウェアバッファの長さを設定します。
    - :cpp:member:`i2c_slave_config_t::receive_buf_depth` は、受信用ソフトウェアバッファの長さを設定します。
    - :cpp:member:`i2c_slave_config_t::intr_priority` は、割り込みの優先度を設定します。``0`` にすると、ドライバーは優先度が低または中の割り込み（優先度は 1、2、3 のいずれか）を使います。それ以外の場合は、:cpp:member:`i2c_slave_config_t::intr_priority` が示す優先度を使います。ビットマスク形式（(1<<1)、(1<<2)、(1<<3)）ではなく、数値形式（1、2、3）を使ってください。割り込み優先度は一度設定すると、:cpp:func:`i2c_del_slave_device` を呼ぶまで変更できません。
    - :cpp:member:`i2c_slave_config_t::addr_bit_len` は、スレーブに 10 ビットアドレスを持たせる場合、``I2C_ADDR_BIT_LEN_10`` に設定します。
    - :cpp:member:`i2c_slave_config_t::allow_pd` を設定すると、ドライバーはスリープモードへ入る前と出たあとに I2C レジスタを退避および復元します。これにより、システムは I2C の電源ドメインをオフにできます。電力を節約できますが、消費する RAM は増えます。
    :SOC_I2C_SLAVE_SUPPORT_BROADCAST: - :cpp:member:`i2c_slave_config_t::broadcast_en` を ``true`` に設定すると、スレーブのブロードキャストを有効にします。スレーブは、マスターからゼネラルコールアドレス 0x00 を受信し、続く R/W ビットが 0 のとき、自身のアドレスにかかわらずマスターへ応答します。
    - :cpp:member:`i2c_slave_config_t::enable_internal_pullup` を設定すると、内部プルアップを有効にします。有効にした場合でも、外部のプルアップ抵抗を強く推奨します。

必須パラメータを :cpp:type:`i2c_slave_config_t` 構造体へ設定したら、:cpp:func:`i2c_new_slave_device` を呼んで I2C スレーブデバイスを割り当て、初期化できます。この関数は、正常に動作すると I2C スレーブのハンドルを返します。特に、使える I2C ポートが残っていないときは、:c:macro:`ESP_ERR_NOT_FOUND` エラーを返します。

.. code:: c

    i2c_slave_config_t i2c_slv_config = {
        .i2c_port = I2C_SLAVE_NUM,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .scl_io_num = I2C_SLAVE_SCL_IO,
        .sda_io_num = I2C_SLAVE_SDA_IO,
        .slave_addr = ESP_SLAVE_ADDR,
        .send_buf_depth = 100,
        .receive_buf_depth = 100,
    };

    i2c_slave_dev_handle_t slave_handle;
    ESP_ERROR_CHECK(i2c_new_slave_device(&i2c_slv_config, &slave_handle));

I2C スレーブデバイスをアンインストールする
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

以前にインストールした I2C スレーブデバイスが不要になった場合は、:cpp:func:`i2c_del_slave_device` を呼んでリソースを回収し、基盤のハードウェアを解放することを推奨します。

.. _i2c-master-controller:

I2C マスターコントローラー
^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`i2c_new_master_bus` で I2C マスタードライバーをインストールすると、{IDF_TARGET_NAME} はほかの I2C デバイスと通信できる状態になります。I2C の API では、標準的なトランザクションを行えます。波形は次のとおりです。

.. wavedrom:: /../_static/diagrams/i2c/i2c_trans_wave.json

I2C マスターの書き込み
~~~~~~~~~~~~~~~~~~~~~~

I2C マスターバスのインストールに成功したあと、:cpp:func:`i2c_master_transmit` を呼ぶだけで、スレーブデバイスへデータを書き込めます。この関数の仕組みは、次の図で説明できます。

処理を組み立てるため、ドライバーはコマンドリンクを使います。コマンドの並びをコマンドリンクへ格納し、実行のために I2C コントローラーへ渡します。

.. figure:: ../../../_static/diagrams/i2c/i2c_master_write_slave.png
    :align: center
    :alt: I2C マスターからスレーブへの書き込み

    I2C マスターからスレーブへの書き込み

スレーブへデータを書き込む簡単な例:

.. code:: c

    #define DATA_LENGTH 100
    i2c_master_bus_config_t i2c_mst_config = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = I2C_PORT_NUM_0,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .glitch_ignore_cnt = 7,
    };
    i2c_master_bus_handle_t bus_handle;

    ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_mst_config, &bus_handle));

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = 0x58,
        .scl_speed_hz = 100000,
    };

    i2c_master_dev_handle_t dev_handle;
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &dev_cfg, &dev_handle));

    ESP_ERROR_CHECK(i2c_master_transmit(dev_handle, data_wr, DATA_LENGTH, -1));


I2C マスターの書き込みは、1 回のトランザクションで複数のバッファを送ることにも対応しています。次のトランザクションを簡単な例とします。

.. code:: c

    uint8_t control_phase_byte = 0;
    size_t control_phase_size = 0;
    if (/*condition*/) {
        control_phase_byte = 1;
        control_phase_size = 1;
    }

    uint8_t *cmd_buffer = NULL;
    size_t cmd_buffer_size = 0;
    if (/*condition*/) {
        uint8_t cmds[4] = {BYTESHIFT(lcd_cmd, 3), BYTESHIFT(lcd_cmd, 2), BYTESHIFT(lcd_cmd, 1), BYTESHIFT(lcd_cmd, 0)};
        cmd_buffer = cmds;
        cmd_buffer_size = 4;
    }

    uint8_t *lcd_buffer = NULL;
    size_t lcd_buffer_size = 0;
    if (buffer) {
        lcd_buffer = (uint8_t*)buffer;
        lcd_buffer_size = buffer_size;
    }

    i2c_master_transmit_multi_buffer_info_t lcd_i2c_buffer[3] = {
        {.write_buffer = &control_phase_byte, .buffer_size = control_phase_size},
        {.write_buffer = cmd_buffer, .buffer_size = cmd_buffer_size},
        {.write_buffer = lcd_buffer, .buffer_size = lcd_buffer_size},
    };

    i2c_master_multi_buffer_transmit(handle, lcd_i2c_buffer, sizeof(lcd_i2c_buffer) / sizeof(i2c_master_transmit_multi_buffer_info_t), -1);


I2C マスターの読み出し
~~~~~~~~~~~~~~~~~~~~~~

I2C マスターバスのインストールに成功したあと、:cpp:func:`i2c_master_receive` を呼ぶだけで、スレーブデバイスからデータを読めます。この関数の仕組みは、次の図で説明できます。

.. figure:: ../../../_static/diagrams/i2c/i2c_master_read_slave.png
    :align: center
    :alt: I2C マスターがスレーブから読み出す

    I2C マスターがスレーブから読み出す

スレーブからデータを読む簡単な例:

.. code:: c

    #define DATA_LENGTH 100
    i2c_master_bus_config_t i2c_mst_config = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = I2C_PORT_NUM_0,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .glitch_ignore_cnt = 7,
    };
    i2c_master_bus_handle_t bus_handle;

    ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_mst_config, &bus_handle));

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = 0x58,
        .scl_speed_hz = 100000,
    };

    i2c_master_dev_handle_t dev_handle;
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &dev_cfg, &dev_handle));

    i2c_master_receive(dev_handle, data_rd, DATA_LENGTH, -1);

I2C マスターの書き込みと読み出し
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

一部の I2C デバイスは、データを読む前に設定を書き込む必要があります。そのために :cpp:func:`i2c_master_transmit_receive` を使えます。この関数の仕組みは、次の図で説明できます。

.. figure:: ../../../_static/diagrams/i2c/i2c_master_write_read_slave.png
    :align: center
    :alt: I2C マスターがスレーブへ書き込み、スレーブから読み出す

    I2C マスターがスレーブへ書き込み、スレーブから読み出す

書き込みと読み出しの間に STOP 条件ビットは挿入されません。したがって、この関数は I2C デバイスのレジスタを読む用途に適しています。スレーブデバイスへの書き込みと読み出しの簡単な例:

.. code:: c

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = 0x58,
        .scl_speed_hz = 100000,
    };

    i2c_master_dev_handle_t dev_handle;
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &dev_cfg, &dev_handle));
    uint8_t buf[20] = {0x20};
    uint8_t buffer[2];
    ESP_ERROR_CHECK(i2c_master_transmit_receive(dev_handle, buf, sizeof(buf), buffer, 2, -1));

I2C マスターのプローブ
~~~~~~~~~~~~~~~~~~~~~~

I2C ドライバーは、:cpp:func:`i2c_master_probe` を使って、指定したデバイスが I2C バスに接続されているかを検出できます。この関数が ``ESP_OK`` を返した場合、デバイスが検出されたことを意味します。

.. important::

    この関数を呼ぶときは、SCL ピンと SDA ピンにプルアップを接続してください。`xfer_timeout_ms` を正しく解釈したにもかかわらず `ESP_ERR_TIMEOUT` になる場合は、プルアップ抵抗を確認してください。手元に適切な抵抗がない場合は、`flags.enable_internal_pullup` を ``true`` に設定してもかまいません。

.. figure:: ../../../_static/diagrams/i2c/i2c_master_probe.png
    :align: center
    :alt: I2C マスターのプローブ

    I2C マスターのプローブ

I2C デバイスをプローブする簡単な例:

.. code:: c

    i2c_master_bus_config_t i2c_mst_config_1 = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = TEST_I2C_PORT,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    i2c_master_bus_handle_t bus_handle;

    ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_mst_config_1, &bus_handle));
    ESP_ERROR_CHECK(i2c_master_probe(bus_handle, 0x22, -1));
    ESP_ERROR_CHECK(i2c_del_master_bus(bus_handle));


I2C マスターでカスタムトランザクションを実行する
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

すべての I2C デバイスが、標準の I2C プロトコルに厳密に従うわけではありません。製造元によって独自の変種を実装していることがあるためです。たとえば、アドレスのシフトを要求するデバイスもあれば、要求しないデバイスもあります。同様に、特定の操作で応答確認（ACK）を必須とするデバイスもあれば、必須としないデバイスもあります。こうした違いに対応するため、:cpp:func:`i2c_master_execute_defined_operations` で、完全にカスタマイズした I2C トランザクションを定義して実行できます。トランザクションの順序、アドレッシング、応答確認の動作をデバイス固有の要件に合わせられるため、非標準のデバイスとも円滑に通信できます。

.. note::

    :cpp:type:`i2c_operation_job_t` でアドレスを自分で定義する場合は、:cpp:member:`i2c_device_config_t::device_address` を ``I2C_DEVICE_ADDRESS_NOT_USED`` に設定し、ドライバー内部のアドレス設定をスキップしてください。

ユーザー定義トランザクションのアドレス設定では、デバイスアドレスが ``0x20`` のとき、2 つの場合があります。次の例を参照してください。

.. code:: c

    i2c_device_config_t i2c_device = {
        .device_address = I2C_DEVICE_ADDRESS_NOT_USED,
        .scl_speed_hz = 100 * 1000,
        .scl_wait_us = 20000,
    };

    i2c_master_dev_handle_t dev_handle;

    i2c_master_bus_add_device(bus_handle, &i2c_device, &dev_handle);

    // Situation one: The device does not allow device address shift
    uint8_t address1 = 0x20;
    i2c_operation_job_t i2c_ops1[] = {
        { .command = I2C_MASTER_CMD_START },
        { .command = I2C_MASTER_CMD_WRITE, .write = { .ack_check = false, .data = (uint8_t *) &address1, .total_bytes = 1 } },
        { .command = I2C_MASTER_CMD_STOP },
    };

    // Situation one: The device address should be left shifted by one byte to include a write bit or a read bit (official protocol)
    uint8_t address2 = (0x20 << 1 | 0); // (0x20 << 1 | 1)
    i2c_operation_job_t i2c_ops2[] = {
        { .command = I2C_MASTER_CMD_START },
        { .command = I2C_MASTER_CMD_WRITE, .write = { .ack_check = false, .data = (uint8_t *) &address2, .total_bytes = 1 } },
        { .command = I2C_MASTER_CMD_STOP },
    };

一部のデバイスはアドレスを必要とせず、データだけで直接トランザクションできます。

.. code:: c

    uint8_t data[8] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};

    i2c_operation_job_t i2c_ops[] = {
        { .command = I2C_MASTER_CMD_START },
        { .command = I2C_MASTER_CMD_WRITE, .write = { .ack_check = false, .data = (uint8_t *)data, .total_bytes = 8 } },
        { .command = I2C_MASTER_CMD_STOP },
    };

    i2c_master_execute_defined_operations(dev_handle, i2c_ops, sizeof(i2c_ops) / sizeof(i2c_operation_job_t), -1);

読み出しの考え方は、書き込みと同じです。READ 操作の ``ack_value`` は、その操作で読み出すすべてのバイトに適用されます。したがって、``ack_value`` が ``I2C_NACK_VAL`` のとき、``total_bytes`` は 1 でなければなりません。そうでないと、関数は ``ESP_ERR_INVALID_ARG`` を返します。複数バイトを読むには、``READ (N-1, ACK)`` のあとに ``READ (1, NACK)`` を続け、ストップ条件の直前に読む最後のバイトを ``NACK`` にしてください。例は次のとおりです。

.. code:: c

    uint8_t address = (0x20 << 1 | 1);
    uint8_t rcv_data[10] = {};

    i2c_operation_job_t i2c_ops[] = {
        { .command = I2C_MASTER_CMD_START },
        { .command = I2C_MASTER_CMD_WRITE, .write = { .ack_check = false, .data = (uint8_t *) &address, .total_bytes = 1 } },
        { .command = I2C_MASTER_CMD_READ, .read = { .ack_value = I2C_ACK_VAL, .data = (uint8_t *)rcv_data, .total_bytes = 9 } },
        { .command = I2C_MASTER_CMD_READ, .read = { .ack_value = I2C_NACK_VAL, .data = (uint8_t *)(rcv_data + 9), .total_bytes = 1 } }, // This must be NACK
        { .command = I2C_MASTER_CMD_STOP },
    };

    i2c_master_execute_defined_operations(dev_handle, i2c_ops, sizeof(i2c_ops) / sizeof(i2c_operation_job_t), -1);

.. _i2c-slave-controller:

I2C スレーブコントローラー
^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`i2c_new_slave_device` で I2C スレーブドライバーをインストールすると、{IDF_TARGET_NAME} はスレーブとして、ほかの I2C マスターと通信できる状態になります。

I2C スレーブは、いつデータを送り、いつ受信するかを知っている I2C マスターほど能動的ではありません。多くの場合、I2C スレーブは受動的であり、データを送受信できるかどうかは、主にマスターの動作に依存します。そのため、ドライバーには I2C マスターからの読み出し要求と書き込み要求を処理する、2 つのコールバック関数があります。

I2C スレーブの書き込み
~~~~~~~~~~~~~~~~~~~~~~

:cpp:member:`i2c_slave_event_callbacks_t::on_request` コールバックを登録すると、I2C スレーブの書き込みイベントを受け取れます。そのあと、要求イベントが起きたタスクの中で ``i2c_slave_write`` を呼び、データを送信できます。

データを送信する簡単な例:

.. code:: c

    // Prepare a callback function
    static bool i2c_slave_request_cb(i2c_slave_dev_handle_t i2c_slave, const i2c_slave_request_event_data_t *evt_data, void *arg)
    {
        i2c_slave_event_t evt = I2C_SLAVE_EVT_TX;
        BaseType_t xTaskWoken = 0;
        xQueueSendFromISR(context->event_queue, &evt, &xTaskWoken);
        return xTaskWoken;
    }

    // Register callback in a task
    i2c_slave_event_callbacks_t cbs = {
        .on_request = i2c_slave_request_cb,
    };
    ESP_ERROR_CHECK(i2c_slave_register_event_callbacks(context.handle, &cbs, &context));

    // Wait for request event and send data in a task
    static void i2c_slave_task(void *arg)
    {
        uint8_t buffer_size = 64;
        uint32_t write_len;
        uint8_t *data_buffer;

        while (true) {
            i2c_slave_event_t evt;
            if (xQueueReceive(context->event_queue, &evt, 10) == pdTRUE) {
                ESP_ERROR_CHECK(i2c_slave_write(handle, data_buffer, buffer_size, &write_len, 1000));
            }
        }
        vTaskDelete(NULL);
    }

.. only:: not esp32

    I2C スレーブの TX FIFO をリセットする
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    状況によっては、スレーブが用意したデータより、マスターが実際に読むデータの方が少ないことがあります。たとえば、スレーブが 16 バイトのデータを用意しても、マスターが 8 バイトしか読まない場合、残りの 8 バイトは TX FIFO に残ります。次のトランザクションのために新しいデータを用意するには、:cpp:func:`i2c_slave_reset_tx_fifo` で TX FIFO をクリアできます。

    .. note::

        データの整合性を保つため、マスターが読み出しトランザクションを完了したあとに、この関数を呼ぶことを推奨します。

    簡単な例:

    .. code:: c

        // First write, data may not be completely read by master
        ESP_ERROR_CHECK(i2c_slave_write(handle, data_buffer_1, buffer_size_1, &write_len_1, 1000));

        // Wait for the next master read transaction, here we simply use a delay for demonstration
        vTaskDelay(pdMS_TO_TICKS(10));

        // Clear remaining data in TX FIFO
        ESP_ERROR_CHECK(i2c_slave_reset_tx_fifo(handle));

        // Second write, new data will be sent normally
        ESP_ERROR_CHECK(i2c_slave_write(handle, data_buffer_2, buffer_size_2, &write_len_2, 1000));

I2C スレーブの読み出し
~~~~~~~~~~~~~~~~~~~~~~

書き込みイベントと同様に、:cpp:member:`i2c_slave_event_callbacks_t::on_receive` コールバックを登録すると、I2C スレーブの読み出しイベントを受け取れます。そのあと、要求イベントが起きたタスクの中でデータを保存し、必要な処理を行えます。

データを受信する簡単な例:

.. code:: c

    // Prepare a callback function
    static bool i2c_slave_receive_cb(i2c_slave_dev_handle_t i2c_slave, const i2c_slave_rx_done_event_data_t *evt_data, void *arg)
    {
        i2c_slave_event_t evt = I2C_SLAVE_EVT_RX;
        BaseType_t xTaskWoken = 0;
        // You can get data and length via i2c_slave_rx_done_event_data_t
        xQueueSendFromISR(context->event_queue, &evt, &xTaskWoken);
        return xTaskWoken;
    }

    // Register callback in a task
    i2c_slave_event_callbacks_t cbs = {
        .on_receive = i2c_slave_receive_cb,
    };
    ESP_ERROR_CHECK(i2c_slave_register_event_callbacks(context.handle, &cbs, &context));

イベントコールバックの登録
^^^^^^^^^^^^^^^^^^^^^^^^^^

I2C マスターのコールバック
~~~~~~~~~~~~~~~~~~~~~~~~~~

I2C マスターバスが割り込みを発生させると、特定のイベントが生成され、CPU へ通知されます。それらのイベントが起きたときに呼びたい関数がある場合は、:cpp:func:`i2c_master_register_event_callbacks` を呼んで、その関数を ISR（Interrupt Service Routine、割り込みサービスルーチン）へ接続できます。登録したコールバック関数は割り込みコンテキストで呼ばれるため、コールバック関数がブロックしないようにしてください（たとえば、関数内からは ``ISR`` 接尾辞の付いた FreeRTOS API だけを呼ぶようにします）。コールバック関数はブール値を返す必要があります。これにより、優先度の高いタスクが起床したかどうかを ISR に伝えます。

I2C マスターのイベントコールバックは、:cpp:type:`i2c_master_event_callbacks_t` に列挙されています。

I2C は同期式の通信プロトコルですが、上のコールバックを登録すると非同期の動作にも対応できます。この場合、I2C の API はノンブロッキングのインターフェースになります。ただし、同一バス上で非同期動作を採用できるデバイスは 1 つだけです。

.. important::

    I2C マスターの非同期トランザクションは、まだ実験的な機能です（非同期トランザクションが非常に大きいと、メモリの問題が起きるためです）。

- :cpp:member:`i2c_master_event_callbacks_t::on_trans_done` は、マスターの「トランザクション完了」イベント用のコールバック関数を設定します。関数のプロトタイプは :cpp:type:`i2c_master_callback_t` で宣言されています。

I2C スレーブのコールバック
~~~~~~~~~~~~~~~~~~~~~~~~~~

I2C スレーブバスが割り込みを発生させると、特定のイベントが生成され、CPU へ通知されます。それらのイベントが起きたときに呼びたい関数がある場合は、:cpp:func:`i2c_slave_register_event_callbacks` を呼んで、その関数を ISR（Interrupt Service Routine、割り込みサービスルーチン）へ接続できます。登録したコールバック関数は割り込みコンテキストで呼ばれるため、コールバック関数がブロックしないようにしてください（たとえば、関数内からは ``ISR`` 接尾辞の付いた FreeRTOS API だけを呼ぶようにします）。コールバック関数の戻り値はブール値であり、優先度の高いタスクが起床したかどうかを呼び出し元に伝えます。

I2C スレーブのイベントコールバックは、:cpp:type:`i2c_slave_event_callbacks_t` に列挙されています。

.. list::

    - :cpp:member:`i2c_slave_event_callbacks_t::on_request` は、要求イベント用のコールバック関数を設定します。
    - :cpp:member:`i2c_slave_event_callbacks_t::on_receive` は、受信イベント用のコールバック関数を設定します。関数のプロトタイプは :cpp:type:`i2c_slave_received_callback_t` で宣言されています。

.. _i2c-power-management:

電源管理
^^^^^^^^

.. only:: SOC_I2C_SUPPORT_APB

    電源管理が有効なとき（``CONFIG_PM_ENABLE`` がオンのとき）、システムはライトスリープモードに入る前に、I2C FIFO のクロック源を調整または停止します。その結果、I2C 信号が変化し、無効なデータの送受信につながることがあります。

    ただし、ドライバーは :cpp:enumerator:`ESP_PM_APB_FREQ_MAX` 型の電源管理ロックを取得し、システムが APB 周波数を変えるのを防げます。クロック源として :cpp:enumerator:`I2C_CLK_SRC_APB` を選んだ I2C バスを作成すると、ドライバーは I2C の操作の開始時に電源管理ロックを取得し、操作の終了時にロックを自動的に解放します。

.. only:: SOC_I2C_SUPPORT_REF_TICK

    コントローラーのクロック源に :cpp:enumerator:`I2C_CLK_SRC_REF_TICK` を選ぶと、ドライバーはそのクロック源へ電源管理ロックを設定しません。クロック源が十分な分解能を提供し続ける限り、低消費電力のアプリケーションにより適しています。

.. only:: SOC_I2C_SUPPORT_XTAL

    コントローラーのクロック源に :cpp:enumerator:`I2C_CLK_SRC_XTAL` を選ぶと、ドライバーはそのクロック源へ電源管理ロックを設定しません。クロック源が十分な分解能を提供し続ける限り、低消費電力のアプリケーションにより適しています。

.. _i2c-iram-safe:

IRAM セーフ
^^^^^^^^^^^

既定では、フラッシュの書き込みや消去などでキャッシュが無効になると、I2C の割り込みは延期されます。そのため、イベントコールバック関数が時間どおりに実行されず、リアルタイムのアプリケーションでは望ましくありません。

次のことを行う Kconfig オプション、ISR を IRAM セーフにする （``CONFIG_I2C_ISR_IRAM_SAFE``） があります。

1. キャッシュが無効なときも、割り込みを処理できるようにします。
2. ISR が使うすべての関数を IRAM に配置します。
3. ドライバーオブジェクトを DRAM に配置します（誤って PSRAM へマップされた場合に備えます）。

これにより、キャッシュが無効な間も割り込みを実行できますが、IRAM の使用量は増えます。

.. _i2c-thread-safety:

スレッドセーフ
^^^^^^^^^^^^^^

ファクトリ関数 :cpp:func:`i2c_new_master_bus` と :cpp:func:`i2c_new_slave_device` は、ドライバーによってスレッドセーフであることが保証されています。追加のロックで保護しなくても、異なる RTOS タスクからこれらの関数を呼べます。

I2C マスターの操作関数も、バス操作のセマフォによってスレッドセーフであることが保証されています。

- :cpp:func:`i2c_master_transmit`
- :cpp:func:`i2c_master_multi_buffer_transmit`
- :cpp:func:`i2c_master_transmit_receive`
- :cpp:func:`i2c_master_receive`
- :cpp:func:`i2c_master_probe`

I2C スレーブの操作関数も、バス操作のセマフォによってスレッドセーフであることが保証されています。

- :cpp:func:`i2c_slave_write`

そのほかの関数は、スレッドセーフであることは保証されていません。ミューテックスで保護せずに、異なるタスクから呼ぶことは避けてください。

.. _i2c-kconfig-options:

Kconfig オプション
^^^^^^^^^^^^^^^^^^

- ISR を IRAM セーフにする （``CONFIG_I2C_ISR_IRAM_SAFE``） は、キャッシュが無効なときに既定の ISR ハンドラーが動作できるかを制御します。詳細は :ref:`i2c-iram-safe` も参照してください。
- デバッグログを有効にする （``CONFIG_I2C_ENABLE_DEBUG_LOG``） は、ファームウェアのバイナリサイズが増える代わりに、デバッグログを有効にします。

アプリケーション例
------------------

- :example:`peripherals/i2c/i2c_basic` は、I2C マスタードライバーを初期化し、MPU9250 センサーからデータを読む基本的な手順を示します。

- :example:`peripherals/i2c/i2c_eeprom` は、I2C マスターモードを使って、接続された EEPROM からデータを読み書きする方法を示します。

- :example:`peripherals/i2c/i2c_tools` は、I2C 関連のアプリケーションを開発するために I2C Tools を使う方法を示します。I2C バスの設定、デバイスのスキャン、レジスタの読み取りと設定、レジスタの検査を行うコマンドラインツールを提供します。

- :example:`peripherals/i2c/i2c_slave_network_sensor` は、I2C 関連のアプリケーションを開発するために I2C スレーブを使う方法を示します。I2C スレーブをネットワークセンサーとして動作させ、イベントコールバックでデータを送受信する方法を示します。

- :example:`peripherals/i2c/i2c_u8g2` は、I2C マスターモードで U8G2 ライブラリと接続し、OLED ディスプレイを制御する方法を示します。

- :example:`peripherals/i2c/i2c_tps55288` は、I2C マスターから TPS55288 のバックブーストコンバータを制御し、コンソールで電圧、電流制限、出力の有効化を設定する方法を示します。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/i2c.html>`_

.. only:: SOC_I2C_SUPPORT_SLAVE

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/i2c.html>`_
