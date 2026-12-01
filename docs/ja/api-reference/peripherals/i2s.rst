Inter-IC Sound（I2S）
=====================

:link_to_translation:`en:[English]`

{IDF_TARGET_I2S_NUM:default="one", esp32="two", esp32s3="two", esp32p4="three", esp32s31="two"}
{IDF_TARGET_I2S_STD_TDM:default="standard and TDM", esp32="standard", esp32s2="standard"}

はじめに
--------

I2S（Inter-IC Sound）は、2 つのデジタルオーディオ機器の間でオーディオデータを送るために、通常使われる同期式のシリアル通信プロトコルです。

.. only:: SOC_LP_I2S_SUPPORTED

    .. note::

        LP I2S のドキュメントは、`低消費電力 Inter-IC Sound <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/lp_i2s.html>`_ を参照してください。

{IDF_TARGET_NAME} には、I2S ペリフェラルが {IDF_TARGET_I2S_NUM} 個あります。これらのペリフェラルは、I2S ドライバーを通してサンプルデータを入出力するように設定できます。

{IDF_TARGET_I2S_STD_TDM} モードで通信する I2S バスは、次の信号線で構成されます。

- **MCLK:** マスタークロック線です。スレーブ側の要件に応じたオプションの信号で、主に I2S スレーブデバイスへ基準クロックを供給するために使います。
- **BCLK:** ビットクロック線です。データ線のビットクロックです。
- **WS:** ワード（スロット）選択線です。PDM モード以外では、通常、左右のチャネルを識別するために使います。
- **DIN/DOUT:** シリアルデータの入力線と出力線です。DIN と DOUT を同じ GPIO に設定すると、データは内部でループバックします。

.. only:: SOC_I2S_SUPPORTS_PDM_TX or SOC_I2S_SUPPORTS_PDM_RX

    PDM モードで通信する I2S バスは、次の信号線で構成されます。

    - **CLK:** PDM のクロック線です。
    - **DIN/DOUT:** シリアルデータの入力線と出力線です。

各 I2S コントローラーには、I2S ドライバーで設定できる次の機能があります。

- システムマスターまたはスレーブとして動作します
- 送信側または受信側として動作できます
- DMA コントローラーにより、CPU がサンプルを 1 つずつコピーしなくても、データを連続してサンプリングできます

.. only:: SOC_I2S_HW_VERSION_1

    各コントローラーは、RX または TX のシンプレックス通信に対応します。RX と TX のチャネルはクロックを共有するため、同じ設定で組み合わせたときだけ全二重通信を構成できます。

.. only:: SOC_I2S_HW_VERSION_2

    各コントローラーには、独立した RX チャネルと TX チャネルがあります。そのため、別々の GPIO ピンを使い、異なるクロックとスロット設定で動作できます。ただし、1 つのコントローラー上では TX チャネルと RX チャネルの内部 MCLK は別でも、出力する MCLK 信号はどちらか一方のチャネルにしか接続できません。チャネルごとに独立した MCLK 出力が必要な場合は、別々の I2S コントローラーに割り当ててください。

I2S のクロック
--------------

クロック源
^^^^^^^^^^

.. list::

    - :cpp:enumerator:`i2s_clock_src_t::I2S_CLK_SRC_DEFAULT`: 既定のクロック源です。実際のソースクロックはチップによって異なります。詳細は、チップのテクニカルリファレンスマニュアルを参照してください。
    :SOC_I2S_SUPPORTS_PLL_F160M: - :cpp:enumerator:`i2s_clock_src_t::I2S_CLK_SRC_PLL_160M`: 160 MHz の PLL クロックです。
    :SOC_I2S_SUPPORTS_PLL_F120M: - :cpp:enumerator:`i2s_clock_src_t::I2S_CLK_SRC_PLL_120M`: 120 MHz の PLL クロックです。
    :SOC_I2S_SUPPORTS_PLL_F96M: - :cpp:enumerator:`i2s_clock_src_t::I2S_CLK_SRC_PLL_96M`: 96 MHz の PLL クロックです。
    :SOC_I2S_SUPPORTS_PLL_F240M: - :cpp:enumerator:`i2s_clock_src_t::I2S_CLK_SRC_PLL_240M`: 240 MHz の PLL クロックです。
    :SOC_I2S_SUPPORTS_APLL: - :cpp:enumerator:`i2s_clock_src_t::I2S_CLK_SRC_APLL`: オーディオ PLL クロックです。サンプルレートに合わせて周波数を設定できるため、高いサンプルレートの用途で精度が高くなります。I2S は、共有できる固定モード、または排他的な調整可能モードで APLL を使えます。
    :SOC_I2S_SUPPORTS_RC_FAST: - :cpp:enumerator:`i2s_clock_src_t::I2S_CLK_SRC_RC_FAST`: RC_FAST クロック源です。
    :SOC_I2S_SUPPORTS_EXTERNAL: - :cpp:enumerator:`i2s_clock_src_t::I2S_CLK_SRC_EXTERNAL`: 外部クロック源です。

.. only:: SOC_I2S_SUPPORTS_APLL

    .. _i2s-apll-access-mode:

    APLL のアクセスモード
    ^^^^^^^^^^^^^^^^^^^^^

    :cpp:enumerator:`i2s_clock_src_t::I2S_CLK_SRC_APLL` を選んだあと、STD、TDM、PDM TX、PDM RX のクロック設定構造体にある ``flags.clk_src_fixed`` で、APLL のアクセスモードを選びます。

    - ``false`` （既定）: APLL を調整可能モードで排他的に使います。クロックを再設定するとき、または :cpp:func:`i2s_channel_tune_rate` のときに、I2S が APLL の周波数を調整して、より細かいクロック分周を得られます。その間、ほかのペリフェラルは APLL を取得できません。全二重の 2 つのチャネルは、調整可能な APLL を共有できます。詳細は :ref:`i2s-full-duplex-adjustable-apll` を参照してください。
    - ``true``: APLL を固定モードで使います。複数のペリフェラル、または互いに無関係な I2S チャネルで共有できます。APLL を初めて使い、まだ設定されていないときは、I2S がサンプルレートに応じた適切な APLL 周波数を選びます。APLL がすでに設定されているときは、I2S は既存の周波数を再利用し、自分の分周器を調整します。既存の周波数から有効な I2S クロックを作れない場合、設定は失敗します。

    .. note::

        互いに無関係な 2 つのシンプレックスチャネル、または別々の I2S コントローラーは、調整可能な APLL を同時に使えません。PDM チャネルは、チャネルごとの排他的な調整可能アクセスを維持し、全二重の APLL 管理には加わりません。APLL をほかのペリフェラル、または互いに無関係な I2S チャネルと共有する必要がある場合は、``flags.clk_src_fixed`` を ``true`` にしてください。

クロックの用語
^^^^^^^^^^^^^^

- **サンプルレート**: 1 つのスロットについて、1 秒あたりにサンプリングするデータの数です。
- **SCLK**: ソースクロックの周波数です。クロック源の周波数を指します。
- **MCLK**: マスタークロックの周波数です。BCLK はこのクロックから生成されます。MCLK 信号は通常、基準クロックとして使われ、I2S のマスターとスレーブの間で BCLK と WS を同期させるために、多くの場合必要です。
- **BCLK**: ビットクロックの周波数です。このクロックの 1 ティックは、データピン上の 1 データビットに対応します。:cpp:member:`i2s_std_slot_config_t::slot_bit_width` で設定するスロットのビット幅は、BCLK のティック数と等しく、1 スロットには 8/16/24/32 ティックの BCLK があります。
- **LRCK** / **WS**: 左右クロック、またはワード選択クロックです。PDM 以外のモードでは、その周波数はサンプルレートと等しくなります。

.. note::

    通常、MCLK は ``sample rate`` と BCLK の両方の整数倍である必要があります。:cpp:member:`i2s_std_clk_config_t::mclk_multiple` は、MCLK が ``sample rate`` の何倍であるかを示します。多くの場合、``I2S_MCLK_MULTIPLE_256`` で足ります。ただし ``slot_bit_width`` を ``I2S_SLOT_BIT_WIDTH_24BIT`` にするときは、MCLK を BCLK の整数倍に保つため、:cpp:member:`i2s_std_clk_config_t::mclk_multiple` を 3 で割り切れる倍数（``I2S_MCLK_MULTIPLE_384`` など）にしてください。そうしないと、WS が不正確になります。

.. _i2s-clock-jitter:

クロックの精度とジッタ
^^^^^^^^^^^^^^^^^^^^^^

I2S は、ソースクロックを分周して MCLK、BCLK、WS を作ります。ソースクロックを整数で割って目標の MCLK を作れないとき、ハードウェアは分数分周を使い、時間平均の周波数が目標に近づくようにします。隣り合うクロック周期が異なる分周値を使うことがあり、出力エッジの間隔が周期的に変動します。これが分周器に起因するクロックジッタです。測定した平均サンプルレートが正確でも、周期単位の変動は、高品質なクロックを必要とするオーディオコーデックに影響することがあります。

分周器に起因するジッタを減らすには、次の方法を使います。

- MCLK、BCLK、サンプルレートが整数比になる ``mclk_multiple`` を選びます。たとえば 24 ビットのスロットでは、通常、MCLK とサンプルレートの倍率として :cpp:enumerator:`i2s_mclk_multiple_t::I2S_MCLK_MULTIPLE_384` を使います。
- 目標周波数に近く、整数分周できるソースクロックを選びます。

.. only:: SOC_I2S_SUPPORTS_APLL

    既定の ``flags.clk_src_fixed = false`` で APLL を使うと、調整可能モードが選ばれます。ドライバーは初期化時とクロックの再設定時に APLL の周波数を調整し、整数分周を優先して、分周器に起因するジッタを抑えます。ただしこのモードでは、I2S が APLL を排他的に取得するため、ほかのペリフェラルや、互いに無関係な I2S チャネルは同時に APLL を使えません。

    APLL を共有するために ``flags.clk_src_fixed`` を ``true`` （固定モード）にすると、その後のクロック再設定では、通常、I2S の分周器だけを調整します。既存の APLL 周波数から整数分周で新しいサンプルレートを作れない場合は、分数分周になり、ジッタが増えることがあります。両方のモードの詳しい規則は、:ref:`i2s-apll-access-mode` を参照してください。

.. note::

    これらの方法が主に減らすのは、クロック分周によって入るジッタです。ソースクロック自体の位相ノイズや、外部回路によって入る信号品質の問題は取り除けません。

.. only:: esp32

    .. note::

        ESP32 では、MCLK ピンに GPIO0、GPIO1、または GPIO3 を使ってください。ほかのクロックピン（BCLK や WS など）には、有効な任意の GPIO を使えます。GPIO0 はストラッピングピンなので、ほかの機能には通常使わないでください。

.. _i2s-communication-mode:

I2S の通信モード
----------------

すべてのモードの概要
^^^^^^^^^^^^^^^^^^^^

{IDF_TARGET_NAME} の I2S は、次の通信モードに対応します。

.. list::

    - **標準（STD）モード**: すべての I2S ポートで使えます。
    :SOC_I2S_SUPPORTS_TDM: - **TDM モード**: すべての I2S ポートで使えます。
    :SOC_I2S_SUPPORTS_PDM: - **PDM モード**: すべての I2S ポートで、生の PDM データを送受信できます。
    :SOC_I2S_SUPPORTS_PCM2PDM: - **PCM から PDM**: I2S0 の TX 方向だけが、送信前に PCM データを PDM へ変換できます。
    :SOC_I2S_SUPPORTS_PDM2PCM: - **PDM から PCM**: I2S0 の RX 方向だけが、受信した PDM データを PCM へ変換できます。

.. only:: SOC_I2S_SUPPORTS_PDM and not SOC_I2S_SUPPORTS_PDM2PCM

    .. note::

        このチップの RX 方向には PDM から PCM への変換器がないため、読めるのは生の PDM データだけです。PCM 形式が必要な場合は、ソフトウェアで変換してください。

標準モード
^^^^^^^^^^

標準モードには、常に 2 つのサウンドチャネル、つまり左チャネルと右チャネルがあり、これらを「スロット」と呼びます。これらのスロットは、8/16/24/32 ビット幅のサンプルデータに対応します。スロットの通信形式には、主に次のものがあります。

- **Philips 形式**: データ信号は WS 信号に対して 1 ビットずれ、WS 信号のデューティ比は 50% です。

.. wavedrom:: /../_static/diagrams/i2s/std_philips.json

- **MSB 形式**: Philips 形式とほぼ同じですが、データのずれはありません。

.. wavedrom:: /../_static/diagrams/i2s/std_msb.json

- **PCM ショート形式**: データは 1 ビットずれ、同時に WS 信号は 1 BCLK 周期だけ続くパルスになります。

.. wavedrom:: /../_static/diagrams/i2s/std_pcm.json


.. only:: SOC_I2S_SUPPORTS_PDM

    PDM モード
    ^^^^^^^^^^

    PDM（Pulse-density Modulation、パルス密度変調）は、1 ビット分解能のオーバーサンプリングでアナログ信号をデジタル化します。アナログ信号をパルスの密度で表し、パルス密度が高いほど、対応するアナログ量は大きくなります。PDM のタイミング図は次のとおりです。

    .. wavedrom:: /../_static/diagrams/i2s/pdm.json

    PDM 形式のデータは、次の手順で PCM 形式へ変換できます。

    1. ローパスフィルタ: アナログ波形を復元します。通常は FIR フィルタです。
    2. ダウンサンプリング: PDM のサンプルレートを、期待する PCM のサンプルレートまで下げます。通常は、一定個数のサンプルごとに 1 サンプルを残して間引きます。
    3. ハイパスフィルタ: アナログ波形の DC オフセットを取り除きます。
    4. 増幅: 変換後の PCM 形式データの最終的なゲインを調整します。係数を掛けるだけで行えます。

    ``PCM-to-PDM`` 変換器を持つ I2S ポートでは、データを送るときに、ハードウェアが PCM 形式を PDM 形式へ変換できます。
    ``PDM-to-PCM`` 変換器を持つ I2S ポートでは、データを受けるときに、ハードウェアが PDM 形式を PCM 形式へ変換できます。
    ハードウェアに上記の変換器がない場合、PDM モードで読み書きできるのは生の PDM 形式データだけです。生の PDM データを PCM 形式へ変換するソフトウェアフィルタを用意してください。

    .. note::

        PDM モードでは、生の PDM と PCM 形式のどちらを使う場合も、データの単位幅は常に 16 ビットです。たとえば生の PDM 形式でデータを送るとき、バッファ内のデータは次のように並びます。CH0 0x1234、CH1 0x5678、CH0 0x9abc、CH1 0xdef0 です。RX 方向も同様です。

    .. only:: SOC_I2S_SUPPORTS_PDM_TX

        生の PDM 形式での PDM TX モード
        ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

        生の PDM 形式で PDM TX モードを使うには、:cpp:member:`i2s_pdm_tx_slot_config_t::data_fmt` を :cpp:enumerator:`i2s_pdm_data_fmt_t::I2S_PDM_DATA_FMT_RAW` に設定します。:cpp:member:`i2s_pdm_tx_clk_config_t::sample_rate_hz` の設定には注意してください。PDM のサンプルレートは通常 MHz の範囲で、典型的には 1.024 MHz から 6.144 MHz です。必要に応じて調整してください。

        生の PDM 形式のスロット設定には、:c:macro:`I2S_PDM_TX_SLOT_RAW_FMT_DEFAULT_CONFIG` や :c:macro:`I2S_PDM_TX_SLOT_RAW_FMT_DAC_DEFAULT_CONFIG` のようなヘルパーマクロを使えます。

        .. only:: SOC_I2S_SUPPORTS_PCM2PDM

            PCM 形式の PDM TX モード（PCM から PDM への変換器付き）
            ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

            {IDF_TARGET_NAME} は ``I2S0`` で PCM から PDM への変換に対応します。PDM TX モードで PCM 形式のデータを送るには、:cpp:member:`i2s_pdm_tx_slot_config_t::data_fmt` を :cpp:enumerator:`i2s_pdm_data_fmt_t::I2S_PDM_DATA_FMT_PCM` に設定します。:cpp:member:`i2s_pdm_tx_clk_config_t::sample_rate_hz` の設定には注意してください。PCM のサンプルレートは通常 100 kHz 未満で、典型的には 16 kHz から 48 kHz です。必要に応じて設定してください。

            PCM から PDM への変換器には、アップサンプリングのパラメータ、つまり :cpp:member:`i2s_pdm_tx_clk_config_t::up_sample_fp` と :cpp:member:`i2s_pdm_tx_clk_config_t::up_sample_fs` を設定できます。アップサンプリング率は ``up_sample_rate = i2s_pdm_tx_clk_config_t::up_sample_fp / i2s_pdm_tx_clk_config_t::up_sample_fs`` で計算できます。PCM から PDM への変換器には、2 つのアップサンプリングモードがあります。CLK ピン上の PDM クロックと、ドライバーに設定した PCM サンプルレートの関係は、次のとおりです。

            - **クロック周波数を固定**: このモードでは、アップサンプリング率がサンプルレートに応じて変わります。``fp = 960``、``fs = (PCM)sample_rate / 100`` にすると、CLK ピン上の PDM クロック周波数は ``128 * 48 KHz = 6.144 MHz`` に固定されます。
            - **アップサンプリング率を固定**: このモードでは、アップサンプリング率を 2 に固定します。``fp = 960``、``fs = 480`` にすると、CLK ピン上の PDM クロック周波数は ``128 * (PCM)sample_rate`` になります。

            PCM 形式のスロット設定には、:c:macro:`I2S_PDM_TX_SLOT_PCM_FMT_DEFAULT_CONFIG` や :c:macro:`I2S_PDM_TX_SLOT_PCM_FMT_DAC_DEFAULT_CONFIG` のようなヘルパーマクロを使えます。

    .. only:: SOC_I2S_SUPPORTS_PDM_RX

        生の PDM 形式での PDM RX モード
        ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

        生の PDM 形式で PDM RX モードを使うには、:cpp:member:`i2s_pdm_rx_slot_config_t::data_fmt` を :cpp:enumerator:`i2s_pdm_data_fmt_t::I2S_PDM_DATA_FMT_RAW` に設定します。:cpp:member:`i2s_pdm_rx_clk_config_t::sample_rate_hz` の設定には注意してください。PDM のサンプルレートは通常数 MHz で、典型的には 1.024 MHz から 6.144 MHz です。必要に応じて設定してください。

        生の PDM 形式のスロット設定には、ヘルパーマクロ :c:macro:`I2S_PDM_RX_SLOT_RAW_FMT_DEFAULT_CONFIG` を使えます。

        .. only:: SOC_I2S_SUPPORTS_PDM2PCM

            PCM 形式の PDM RX モード（PDM から PCM への変換器付き）
            ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

            {IDF_TARGET_NAME} は ``I2S0`` で PDM から PCM への変換に対応します。PDM RX モードで PCM 形式のデータを受けるには、:cpp:member:`i2s_pdm_rx_slot_config_t::data_fmt` を :cpp:enumerator:`i2s_pdm_data_fmt_t::I2S_PDM_DATA_FMT_PCM` に設定します。:cpp:member:`i2s_pdm_rx_clk_config_t::sample_rate_hz` の設定には注意してください。PCM のサンプルレートは通常 100 kHz 未満で、典型的には 16 kHz から 48 kHz です。必要に応じて設定してください。

            PDM から PCM への変換器には、ダウンサンプリングのパラメータ :cpp:member:`i2s_pdm_rx_clk_config_t::dn_sample_mode` を設定できます。PDM から PCM への変換器には 2 つのダウンサンプリングモードがあり、CLK ピン上の PDM クロックと、ドライバーに設定した PCM サンプルレートの関係は、次のとおりです。

            - :cpp:enumerator:`i2s_pdm_dsr_t::I2S_PDM_DSR_8S`: このモードでは、CLK ピン上の PDM クロック周波数は ``(PCM) sample_rate * 64`` です。
            - :cpp:enumerator:`i2s_pdm_dsr_t::I2S_PDM_DSR_16S`: このモードでは、CLK ピン上の PDM クロック周波数は ``(PCM) sample_rate * 128`` です。

            PCM 形式のスロット設定には、:c:macro:`I2S_PDM_RX_SLOT_PCM_FMT_DEFAULT_CONFIG` のようなヘルパーマクロを使えます。


.. only:: SOC_I2S_SUPPORTS_TDM

    TDM モード
    ^^^^^^^^^^

    TDM（Time Division Multiplexing、時分割多重）モードは、最大 16 スロットに対応します。これらのスロットは :cpp:member:`i2s_tdm_slot_config_t::slot_mask` で有効にします。

    .. only:: not esp32c3 or esp32c6 or esp32s3

        有効なスロット数にかかわらず、任意のデータビット幅に対応します。つまり 1 フレームには、最大で ``32 bit-width * 16 slots = 512 bit`` のデータを載せられます。

    .. only:: esp32c3 or esp32c6 or esp32s3

        ただしハードウェアの制限により、スロットを 32 ビット幅にすると最大 4 スロット、16 ビット幅では 8 スロット、8 ビット幅では 16 スロットまでです。TDM のスロット通信形式は標準モードとほぼ同じですが、いくつか小さな違いがあります。

    - **Philips 形式**: データ信号は WS 信号に対して 1 ビットずれます。1 フレームに含まれるスロット数にかかわらず、WS 信号のデューティ比は常に 50% です。

    .. wavedrom:: /../_static/diagrams/i2s/tdm_philips.json

    - **MSB 形式**: Philips 形式とほぼ同じですが、データのずれはありません。

    .. wavedrom:: /../_static/diagrams/i2s/tdm_msb.json

    - **PCM ショート形式**: データは 1 ビットずれ、WS 信号はフレームごとに 1 BCLK 周期だけ続くパルスになります。

    .. wavedrom:: /../_static/diagrams/i2s/tdm_pcm_short.json

    - **PCM ロング形式**: データは 1 ビットずれ、WS 信号はフレームごとに 1 スロット分のビット幅だけ続きます。たとえば、有効なスロットが 4 つのときは WS のデューティ比が 25%、5 つのときは 20% になります。

    .. wavedrom:: /../_static/diagrams/i2s/tdm_pcm_long.json

機能の概要
----------

I2S ドライバーは、次の機能を提供します。

リソース管理
^^^^^^^^^^^^

I2S ドライバーのリソースには、3 つのレベルがあります。

- プラットフォームレベル: 現在のターゲットにある、すべての I2S コントローラーのリソースです。
- コントローラーレベル: 1 つの I2S コントローラー内のリソースです。
- チャネルレベル: 1 つの I2S コントローラーにある、TX または RX チャネルのリソースです。

公開 API は、すべてチャネルレベルの API です。チャネルハンドル :cpp:type:`i2s_chan_handle_t` を使うと、ほかの 2 つのレベルを意識せずに、特定のチャネルのリソースを管理できます。上の 2 つのレベルのリソースは非公開で、ドライバーが自動的に管理します。:cpp:func:`i2s_new_channel` を呼ぶとチャネルハンドルを割り当てられ、:cpp:func:`i2s_del_channel` を呼ぶと削除できます。

電源管理
^^^^^^^^

電源管理が有効なとき（``CONFIG_PM_ENABLE`` がオンのとき）、システムはライトスリープに入る前に I2S のソースクロックを調整するか停止します。その結果、I2S の信号が変わり、無効なデータを送信または受信することがあります。

I2S ドライバーは、:cpp:func:`i2s_channel_enable` でチャネルを有効にしたときに電源管理ロックを取得し、:cpp:func:`i2s_channel_disable` でチャネルを無効にしたときに解放します。

ロックの種類は、クロック源と DMA バッファの配置先によって決まります。

- DMA バッファを PSRAM に置く場合、ロックの種類は :cpp:enumerator:`esp_pm_lock_type_t::ESP_PM_CPU_FREQ_MAX` です。
- 選んだ PLL クロック源が、そのターゲットで DFS（動的周波数スケーリング）の間に安定しない場合、ロックの種類は :cpp:enumerator:`esp_pm_lock_type_t::ESP_PM_APB_FREQ_MAX` です。
- それ以外の場合、ロックの種類は :cpp:enumerator:`esp_pm_lock_type_t::ESP_PM_NO_LIGHT_SLEEP` です。

.. only:: SOC_I2S_SUPPORT_SLEEP_RETENTION

    スリープ時の保持
    """"""""""""""""

    {IDF_TARGET_NAME} は、**ライトスリープ** に入る前に I2S のレジスタコンテキストを保持し、復帰したあとに復元できます。そのため、ライトスリープ中にペリフェラルの電源が切れても、I2S ドライバーを初期化し直す必要はありません。

    この機能は、フラグ :cpp:member:`i2s_chan_config_t::allow_pd` を設定すると有効になります。ライトスリープ中にシステムが I2S の電源を落とすことを許可し、同時に I2S のレジスタコンテキストを保存します。メモリを余分に使う代わりに、消費電力をさらに減らせます。

有限状態機械
^^^^^^^^^^^^

I2S チャネルには ``registered``、``ready``、``running`` の 3 つの状態があります。関係は次の図のとおりです。

.. figure:: ../../../_static/diagrams/i2s/i2s_state_machine.png
    :align: center
    :alt: I2S の有限状態機械

    I2S の有限状態機械

図中の ``<mode>`` は、対応する I2S の通信モードに置き換わります。たとえば標準の 2 スロットモードでは ``std`` です。通信モードの詳細は、:ref:`i2s-communication-mode` の節を参照してください。

データの転送
^^^^^^^^^^^^

I2S ペリフェラルのデータの転送（送信と受信）は、DMA で実現します。データを転送する前に、:cpp:func:`i2s_channel_enable` を呼んで対象のチャネルを有効にしてください。送信または受信したデータが 1 つの DMA バッファのサイズに達すると、``I2S_OUT_EOF`` または ``I2S_IN_SUC_EOF`` 割り込みが発生します。DMA バッファのサイズは :cpp:member:`i2s_chan_config_t::dma_frame_num` とは等しくありません。ここでの 1 フレームは、WS が 1 周する間にサンプリングされたデータすべてを指します。したがって ``dma_buffer_size = dma_frame_num * slot_num * slot_bit_width / 8`` です。データを送信するときは、:cpp:func:`i2s_channel_write` を呼んでデータを渡せます。この関数は、ソースバッファから DMA の TX バッファへデータをコピーし、送信が終わるまで待ちます。その後、送信バイト数が指定したサイズに達するまで繰り返します。データを受信するときは、:cpp:func:`i2s_channel_read` が、DMA バッファのアドレスを含むメッセージキューの受信を待ちます。DMA の RX バッファから宛先バッファへデータをコピーできます。

:cpp:func:`i2s_channel_write` と :cpp:func:`i2s_channel_read` は、どちらもブロッキング関数です。ソースバッファ全体の送信、または宛先バッファ全体の読み込みが終わるまで待ち続けます。最大ブロック時間を超えると、エラーコード ``ESP_ERR_TIMEOUT`` を返します。データを非同期に送受信するには、:cpp:func:`i2s_channel_register_event_callback` でコールバックを登録します。コールバック関数の中では、2 つのブロッキング関数を使わずに、DMA バッファへ直接アクセスできます。ただし、これは割り込みコールバックです。コールバックの中で複雑な処理を追加したり、浮動小数点演算を実行したり、再入可能でない関数を呼んだりしないでください。

:cpp:member:`i2s_chan_config_t::dma_burst_size` は、DMA のバーストサイズをバイト単位で設定します。``0`` （:c:macro:`I2S_CHANNEL_DEFAULT_CONFIG` が使う値）にすると、ドライバーの既定値である 32 バイトが適用されます。0 以外の値は、チップの GDMA が対応する 2 の累乗でなければなりません。DMA のバーストサイズを設定できないチップでは、このフィールドは無視されます。

.. only:: SOC_PSRAM_DMA_CAPABLE

    内部 RAM の使用量を減らすには、:cpp:member:`i2s_chan_config_t::dma_buffer_in_psram` を設定し、ドライバーが所有する DMA バッファを PSRAM に割り当てます。DMA ディスクリプタは内部 RAM に残ります。PSRAM DMA を使えないとき、または割り当てに失敗したときは、ドライバーはエラーを返します。内部 RAM へはフォールバックしません。`CONFIG_I2S_ISR_IRAM_SAFE <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/kconfig-reference.html#config-i2s-isr-iram-safe>`_ が有効なとき、TX の自動クリアは PSRAM の DMA バッファと併用できず、キャッシュが無効な間、コールバックは DMA バッファにアクセスしてはいけません。

.. only:: SOC_I2S_SUPPORTS_BT_DEST

    {IDF_TARGET_NAME} では、:cpp:func:`i2s_new_channel` を呼ぶときに、:cpp:member:`i2s_chan_config_t::tx_destination` と :cpp:member:`i2s_chan_config_t::rx_destination` で、TX と RX のデータ経路を別々に選べます。各方向では **DMA** または **Bluetooth** のどちらかを選べます。

    - **:cpp:enumerator:`i2s_destination_t::I2S_DESTINATION_DMA` （既定）**: TX/RX のデータ経路に **DMA** を使います。上で説明した仕組みと同じです。
    - **:cpp:enumerator:`i2s_destination_t::I2S_DESTINATION_BT`**: TX/RX のデータ経路に **Bluetooth** を使います。DMA バッファに依存する一般的な操作（:cpp:func:`i2s_channel_write`、:cpp:func:`i2s_channel_read`、:cpp:func:`i2s_channel_preload_data`、:cpp:func:`i2s_channel_clear_data`、:cpp:func:`i2s_channel_register_event_callback` など）は、その方向では使えません。Bluetooth の経路を選べるのは **I2S0** だけです。

    Bluetooth スタックおよびオーディオリンクとの統合については、`ESP-IDF Bluetooth API リファレンス <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/index.html>`_ を参照してください。

設定
^^^^

対応する関数（:func:`i2s_channel_init_std_mode`、:func:`i2s_channel_init_pdm_rx_mode`、:func:`i2s_channel_init_pdm_tx_mode`、または :func:`i2s_channel_init_tdm_mode`）を呼ぶと、チャネルを特定のモードで初期化できます。初期化のあとで設定を更新する場合は、まず :cpp:func:`i2s_channel_disable` を呼んでチャネルが停止していることを確認し、そのあと :cpp:func:`i2s_channel_reconfig_std_slot`、:cpp:func:`i2s_channel_reconfig_std_clock`、:cpp:func:`i2s_channel_reconfig_std_gpio` のような対応する ``reconfig`` 関数を呼びます。

高度な API
^^^^^^^^^^

高品質なオーディオの要件を満たすため、次の高度な API があります。

- :cpp:func:`i2s_channel_preload_data`: オーディオデータを I2S の内部キャッシュへあらかじめ読み込みます。TX チャネルは有効になった直後にデータを送れるようになり、最初の音声出力の遅延が減ります。
- :cpp:func:`i2s_channel_clear_data`: チャネルが無効（``READY`` 状態）のとき、チャネル内部の DMA バッファにあるデータをすべて手動で消去し、ソフトウェアのバッファキューの状態をリセットします。自動クリアを有効にしなくても、残ったデータや、以前にプリロードしたデータを消したいときに便利です。
- :cpp:func:`i2s_channel_tune_rate`: 実行中にオーディオのレートを動的に微調整し、オーディオデータの生成側と消費側の速度を合わせます。レートのずれによって中間バッファのデータがたまりすぎたり、不足したりするのを防げます。

.. only:: SOC_I2S_SUPPORTS_TX_SYNC_CNT

    - :cpp:func:`i2s_channel_get_sync_count`: :cpp:type:`i2s_sync_count_t` を通して TX の同期カウンタを読みます。TX FIFO の同期に対応しているときは、``diff_count`` も返ります。この API は、引数 ``reset`` でカウンタを能動的にクリアすることもできます。

.. only:: SOC_I2S_SUPPORTS_TX_FIFO_SYNC

    TX FIFO の同期
    """"""""""""""

    {IDF_TARGET_NAME} は I2S の TX FIFO 同期に対応します。ETM を通して ``I2S_ETM_TASK_SYNC_FIFO`` タスクを周期的に起動し、TX FIFO の実際のデータ数と期待値の差を確認できます。複数の I2S TX ポート、または外部のタイミング源を同期させたいときに便利です。

    TX FIFO の同期に関係する API は、次のとおりです。

    - :cpp:func:`i2s_channel_get_sync_count`: :cpp:type:`i2s_sync_count_t` を通して TX の同期カウンタを読みます。TX FIFO の同期に対応しているときは、``diff_count`` も ``I2S_TX_FIFO_CNT - I2S_TX_FIFO_IDEAL_CNT`` として返ります。
    - :cpp:func:`i2s_channel_config_tx_fifo_sync`: 期待するカウント、自動補充のしきい値、手動補充のしきい値、ハードウェア補充モードを設定します。TX チャネルの動作中にも呼べますが、そのときは TX FIFO の同期を無効にしておく必要があります。
    - :cpp:func:`i2s_channel_enable_tx_fifo_sync`: TX FIFO の同期を有効または無効にします。有効にすると、ハードウェアによる自動的なデータ補充と、手動処理用の割り込みが同時に有効になります。無効にすると、両方とも無効になります。TX FIFO の同期を有効にすると、TX FIFO/BCLK の同期カウンタがリセットされます。この API は、:cpp:func:`i2s_channel_config_tx_fifo_sync` のあとに呼んでください。
    - :cpp:func:`i2s_channel_register_event_callback`: 手動補充しきい値の割り込みコールバックを登録します。``diff_count`` が手動補充のしきい値を超えると、ドライバーは ISR の中でこのコールバックを呼び、:cpp:type:`i2s_sync_event_data_t` を通して ``diff_count`` を渡します。コールバックの登録が更新するのはハンドラーだけです。TX 同期割り込みの有効と無効は、:cpp:func:`i2s_channel_enable_tx_fifo_sync` が制御します。

    典型的な手順は、次のとおりです。

    1. I2S の TX チャネルを作成し、初期化します。
    2. :cpp:func:`i2s_channel_config_tx_fifo_sync` を呼び、:cpp:type:`i2s_tx_fifo_sync_config_t` を設定します。``ideal_cnt`` は、ETM の同期確認のたびに期待する、送信済みデータ単位の数です。この手順は TX チャネルの動作中にも行えますが、再設定の前に TX FIFO の同期を無効にしてください。``auto_suppl_thresh`` はハードウェアによる自動補充のしきい値で、``manual_suppl_thresh`` より小さくする必要があります。``manual_suppl_thresh`` は、手動処理のコールバックを起動するしきい値です。差が自動補充のしきい値を超え、まだ手動補充のしきい値に達していないときは、ハードウェアが対応する量のデータを自動的に補充または削除し、``ideal_cnt`` に同期させます。
    3. 大きな同期ずれを処理するには、:cpp:func:`i2s_channel_register_event_callback` を呼んでコールバックを登録します。
    4. :cpp:func:`i2s_channel_enable_tx_fifo_sync` の ``enable`` を ``true`` にして呼び、ハードウェアによる自動補充と手動割り込みを同時に有効にします。この呼び出しは TX FIFO/BCLK の同期カウンタをリセットするため、最初の ETM 同期確認は新しいカウント区間を使います。
    5. :cpp:func:`i2s_new_etm_task` を呼んで ``I2S_ETM_TASK_SYNC_FIFO`` タスクを作成し、外部の ETM イベントをこのタスクへ接続します。
    6. ETM チャネルと I2S の TX チャネルを有効にし、ETM イベントが周期的に同期確認を起動するようにします。

    次の例は、GPTimer のアラームイベントで I2S の TX FIFO 同期確認を起動し、手動補充しきい値の割り込みで ``diff_count`` を取得する方法を示します。

    .. code-block:: c

        #include "driver/i2s_common.h"
        #include "driver/i2s_etm.h"
        #include "driver/gptimer.h"
        #include "esp_etm.h"

        /* Assume the I2S TX channel, GPTimer, and ETM channel have been created and initialized */
        i2s_chan_handle_t tx_handle;
        gptimer_handle_t timer;
        esp_etm_channel_handle_t etm_channel;

        static bool IRAM_ATTR i2s_tx_sync_callback(i2s_chan_handle_t handle,
                                                   const i2s_sync_event_data_t *event,
                                                   void *user_ctx)
        {
            // Applications can use event->diff_count to adjust the data source, choose a compensation policy, or report it to upper layers.
            return false;
        }

        i2s_tx_fifo_sync_config_t sync_cfg = {
            .ideal_cnt = 1000,
            .manual_suppl_thresh = 64,
            .auto_suppl_thresh = 32,
            .suppl_mode = I2S_TX_FIFO_SYNC_SUPPL_MODE_LAST_DATA,
        };
        i2s_event_callbacks_t cbs = {
            .on_tx_sync_evt = i2s_tx_sync_callback,
        };
        i2s_channel_config_tx_fifo_sync(tx_handle, &sync_cfg);
        i2s_channel_register_event_callback(tx_handle, &cbs, NULL);
        i2s_channel_enable_tx_fifo_sync(tx_handle, true);

        i2s_etm_task_config_t i2s_task_cfg = {
            .task_type = I2S_ETM_TASK_SYNC_FIFO,
        };
        esp_etm_task_handle_t i2s_sync_task = NULL;
        i2s_new_etm_task(tx_handle, &i2s_task_cfg, &i2s_sync_task);

        gptimer_etm_event_config_t timer_event_cfg = {
            .event_type = GPTIMER_ETM_EVENT_ALARM_MATCH,
        };
        esp_etm_event_handle_t timer_event = NULL;
        gptimer_new_etm_event(timer, &timer_event_cfg, &timer_event);

        esp_etm_channel_connect(etm_channel, timer_event, i2s_sync_task);
        esp_etm_channel_enable(etm_channel);

    .. note::

        ``I2S_ETM_TASK_SYNC_FIFO`` が起動したあと、ハードウェアは TX FIFO/BCLK の同期カウンタを自動的にクリアします。一部だけ更新された設定で同期確認が走らないようにするには、TX FIFO の同期を再設定する前に、:cpp:func:`i2s_channel_enable_tx_fifo_sync` の ``enable`` を ``false`` にして呼んでください。再設定の間も ETM のイベント源が起動し得る場合は、必要に応じて ETM チャネルを無効にするか、イベント源を一時停止してください。

.. _i2s-iram-safe:

IRAM セーフ
^^^^^^^^^^^

既定では、フラッシュの書き込みや消去などでキャッシュが無効になると、I2S の割り込みは延期されます。そのため EOF 割り込みが時間どおりに実行されません。

リアルタイムアプリケーションでこの事態を避けるには、Kconfig オプション ``CONFIG_I2S_ISR_IRAM_SAFE`` を有効にします。有効にすると、次のようになります。

1. キャッシュが無効なときも、割り込みの処理を続けます。

2. ドライバーのオブジェクトを DRAM に配置します（誤って PSRAM へリンクされた場合に備えます）。

これにより、キャッシュが無効な間も割り込みを実行できます。その代わり、IRAM の使用量が増えます。

スレッドセーフ
^^^^^^^^^^^^^^

公開されている I2S の API は、すべてドライバーによってスレッドセーフであることが保証されています。追加のロックで保護しなくても、異なる RTOS タスクから呼べます。I2S ドライバーはミューテックスでスレッドセーフを確保しているため、これらの API を ISR の中で使うことはできません。

Kconfig オプション
^^^^^^^^^^^^^^^^^^

- ``CONFIG_I2S_ISR_IRAM_SAFE`` は、キャッシュが無効なときも既定の ISR ハンドラーが動作するかどうかを制御します。詳細は :ref:`i2s-iram-safe` を参照してください。
- ``CONFIG_I2S_ENABLE_DEBUG_LOG`` は、デバッグログの出力を有効にします。このオプションを有効にすると、ファームウェアのバイナリサイズが増えます。

アプリケーション例
------------------

I2S ドライバーの例は、ディレクトリ :example:`peripherals/i2s` にあります。各モードの簡単な使い方は、次のとおりです。

標準 TX/RX の使い方
^^^^^^^^^^^^^^^^^^^

- :example:`peripherals/i2s/wav_player` は、{IDF_TARGET_NAME} 上で、組み込まれた WAV ファイルを I2S の標準 TX から ES8311 または ES8389 コーデックの DAC へ再生する方法を示します。
- :example:`peripherals/i2s/i2s_basic/i2s_std` は、{IDF_TARGET_NAME} 上で、I2S の標準モードをシンプレックスまたは全二重で使う方法を示します。
- :example:`peripherals/i2s/mic_recorder` は、ES8389 コーデックに接続したアナログマイクから、I2S の標準インターフェースを通して音声を録音する方法を示します。

標準モードでは、次のヘルパーマクロで、異なるスロット通信形式を生成できます。上で説明したとおり、標準モードには 3 つの形式があり、対応するヘルパーマクロは次のとおりです。

- :c:macro:`I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG`
- :c:macro:`I2S_STD_PCM_SLOT_DEFAULT_CONFIG`
- :c:macro:`I2S_STD_MSB_SLOT_DEFAULT_CONFIG`

.. note::

    標準モードのスロット用ヘルパーマクロは、引数 ``bits_per_sample`` に従って :cpp:member:`i2s_std_slot_config_t::ws_width` を設定します。ヘルパーマクロを使ったあとで :cpp:member:`i2s_std_slot_config_t::slot_bit_width` を手動で変えた場合は、必要に応じて :cpp:member:`i2s_std_slot_config_t::ws_width` も更新してください。Philips 形式と MSB 形式では、WS のデューティ比を 50% に保つため、``ws_width`` をスロットのビット幅にしてください。PCM ショート形式では、``ws_width`` を 1 BCLK のままにしてください。

クロック設定のヘルパーマクロは、次のとおりです。

- :c:macro:`I2S_STD_CLK_DEFAULT_CONFIG`

STD の API については、:ref:`i2s-api-reference-i2s_std` を参照してください。詳細は :component_file:`esp_driver_i2s/include/driver/i2s_std.h` を参照してください。

STD TX モード
~~~~~~~~~~~~~

16 ビットのデータ幅を例にします。``uint16_t`` の書き込みバッファ内のデータが次のとおりだとします。

+--------+--------+--------+--------+--------+--------+--------+--------+--------+
|データ 0|データ 1|データ 2|データ 3|データ 4|データ 5|データ 6|データ 7|  ...   |
+========+========+========+========+========+========+========+========+========+
| 0x0001 | 0x0002 | 0x0003 | 0x0004 | 0x0005 | 0x0006 | 0x0007 | 0x0008 |  ...   |
+--------+--------+--------+--------+--------+--------+--------+--------+--------+

次の表は、:cpp:member:`i2s_std_slot_config_t::slot_mode` と :cpp:member:`i2s_std_slot_config_t::slot_mask` の組み合わせごとに、信号線上に現れる実際のデータを示します。

.. only:: esp32

    +----------------+-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |    ビット幅    | スロット  |  マスク   | WS ロー  | WS ハイ  | WS ロー  | WS ハイ  | WS ロー  | WS ハイ  | WS ロー  | WS ハイ  |
    +================+===========+===========+==========+==========+==========+==========+==========+==========+==========+==========+
    |                | モノラル  |    左     | 0x0002   | 0x0000   | 0x0001   | 0x0000   | 0x0004   | 0x0000   | 0x0003   | 0x0000   |
    |   16 ビット    |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                |           |    右     | 0x0000   | 0x0002   | 0x0000   | 0x0001   | 0x0000   | 0x0004   | 0x0000   | 0x0003   |
    |                |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                |           |   両方    | 0x0002   | 0x0002   | 0x0001   | 0x0001   | 0x0004   | 0x0004   | 0x0003   | 0x0003   |
    |                +-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                | ステレオ  |    左     | 0x0001   | 0x0001   | 0x0003   | 0x0003   | 0x0005   | 0x0005   | 0x0007   | 0x0007   |
    |                |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                |           |    右     | 0x0002   | 0x0002   | 0x0004   | 0x0004   | 0x0006   | 0x0006   | 0x0008   | 0x0008   |
    |                |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                |           |   両方    | 0x0001   | 0x0002   | 0x0003   | 0x0004   | 0x0005   | 0x0006   | 0x0007   | 0x0008   |
    +----------------+-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+

    .. note::

        データが 32 ビット幅のときも同様です。ただし 8 ビット幅と 24 ビット幅には注意してください。8 ビット幅では、書き込みバッファは引き続き ``uint16_t`` （2 バイト境界）を使い、上位 8 ビットだけが有効で、下位 8 ビットは捨てられます。24 ビット幅では、バッファは ``uint32_t`` （4 バイト境界）を使い、上位 24 ビットだけが有効で、下位 8 ビットは捨てられます。

        さらに、8 ビットと 16 ビットのモノラルモードでは、信号線上の実際のデータの順序が入れ替わります。正しいデータ順を得るには、書き込みバッファで 2 バイトごとにデータを入れ替えてください。

.. only:: esp32s2

    +----------------+-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |    ビット幅    | スロット  |  マスク   | WS ロー  | WS ハイ  | WS ロー  | WS ハイ  | WS ロー  | WS ハイ  | WS ロー  | WS ハイ  |
    +================+===========+===========+==========+==========+==========+==========+==========+==========+==========+==========+
    |                | モノラル  |    左     | 0x0001   | 0x0000   | 0x0002   | 0x0000   | 0x0003   | 0x0000   | 0x0004   | 0x0000   |
    |   16 ビット    |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                |           |    右     | 0x0000   | 0x0001   | 0x0000   | 0x0002   | 0x0000   | 0x0003   | 0x0000   | 0x0004   |
    |                |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                |           |   両方    | 0x0001   | 0x0001   | 0x0002   | 0x0002   | 0x0003   | 0x0003   | 0x0004   | 0x0004   |
    |                +-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                | ステレオ  |    左     | 0x0001   | 0x0001   | 0x0003   | 0x0003   | 0x0005   | 0x0005   | 0x0007   | 0x0007   |
    |                |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                |           |    右     | 0x0002   | 0x0002   | 0x0004   | 0x0004   | 0x0006   | 0x0006   | 0x0008   | 0x0008   |
    |                |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                |           |   両方    | 0x0001   | 0x0002   | 0x0003   | 0x0004   | 0x0005   | 0x0006   | 0x0007   | 0x0008   |
    +----------------+-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+

    .. note::

        8 ビット幅と 32 ビット幅も同様で、バッファの型は ``uint8_t`` と ``uint32_t`` が適しています。特にデータ幅が 24 ビットのときは、データバッファを 3 バイト境界にしてください（3 バイトが 1 スロットの 24 ビットデータを表します）。さらに、:cpp:member:`i2s_chan_config_t::dma_frame_num`、:cpp:member:`i2s_std_clk_config_t::mclk_multiple`、書き込みバッファのサイズは ``3`` の倍数にしてください。そうしないと、信号線上のデータまたはサンプルレートが不正確になります。

.. only:: not (esp32 or esp32s2)

    +----------------+-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |    ビット幅    | スロット  |  マスク   | WS ロー  | WS ハイ  | WS ロー  | WS ハイ  | WS ロー  | WS ハイ  | WS ロー  | WS ハイ  |
    +================+===========+===========+==========+==========+==========+==========+==========+==========+==========+==========+
    |                | モノラル  |    左     | 0x0001   | 0x0000   | 0x0002   | 0x0000   | 0x0003   | 0x0000   | 0x0004   | 0x0000   |
    |   16 ビット    |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                |           |    右     | 0x0000   | 0x0001   | 0x0000   | 0x0002   | 0x0000   | 0x0003   | 0x0000   | 0x0004   |
    |                |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                |           |   両方    | 0x0001   | 0x0001   | 0x0002   | 0x0002   | 0x0003   | 0x0003   | 0x0004   | 0x0004   |
    |                +-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                | ステレオ  |    左     | 0x0001   | 0x0000   | 0x0003   | 0x0000   | 0x0005   | 0x0000   | 0x0007   | 0x0000   |
    |                |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                |           |    右     | 0x0000   | 0x0002   | 0x0000   | 0x0004   | 0x0000   | 0x0006   | 0x0000   | 0x0008   |
    |                |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                |           |   両方    | 0x0001   | 0x0002   | 0x0003   | 0x0004   | 0x0005   | 0x0006   | 0x0007   | 0x0008   |
    +----------------+-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+

    .. note::

        8 ビット幅と 32 ビット幅も同様で、バッファの型は ``uint8_t`` と ``uint32_t`` が適しています。特にデータ幅が 24 ビットのときは、データバッファを 3 バイト境界にしてください（3 バイトが 1 スロットの 24 ビットデータを表します）。さらに、:cpp:member:`i2s_chan_config_t::dma_frame_num`、:cpp:member:`i2s_std_clk_config_t::mclk_multiple`、書き込みバッファのサイズは ``3`` の倍数にしてください。そうしないと、信号線上のデータまたはサンプルレートが不正確になります。

.. code-block:: c

    #include "driver/i2s_std.h"
    #include "driver/gpio.h"

    i2s_chan_handle_t tx_handle;
    /* Get the default channel configuration by the helper macro.
     * This helper macro is defined in `i2s_common.h` and shared by all the I2S communication modes.
     * It can help to specify the I2S role and port ID */
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_MASTER);
    /* Allocate a new TX channel and get the handle of this channel */
    i2s_new_channel(&chan_cfg, &tx_handle, NULL);

    /* Setting the configurations, the slot configuration and clock configuration can be generated by the macros
     * These two helper macros are defined in `i2s_std.h` which can only be used in STD mode.
     * They can help to specify the slot and clock configurations for initialization or updating */
    i2s_std_config_t std_cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(48000),
        .slot_cfg = I2S_STD_MSB_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_STEREO),
        .gpio_cfg = {
            .mclk = I2S_GPIO_UNUSED,
            .bclk = GPIO_NUM_4,
            .ws = GPIO_NUM_5,
            .dout = GPIO_NUM_18,
            .din = I2S_GPIO_UNUSED,
            .invert_flags = {
                .mclk_inv = false,
                .bclk_inv = false,
                .ws_inv = false,
            },
        },
    };
    /* Initialize the channel */
    i2s_channel_init_std_mode(tx_handle, &std_cfg);

    /* Before writing data, start the TX channel first */
    i2s_channel_enable(tx_handle);
    i2s_channel_write(tx_handle, src_buf, bytes_to_write, bytes_written, ticks_to_wait);

    /* If the configurations of slot or clock need to be updated,
     * stop the channel first and then update it */
    // i2s_channel_disable(tx_handle);
    // std_cfg.slot_cfg.slot_mode = I2S_SLOT_MODE_MONO; // Default is stereo
    // i2s_channel_reconfig_std_slot(tx_handle, &std_cfg.slot_cfg);
    // std_cfg.clk_cfg.sample_rate_hz = 96000;
    // i2s_channel_reconfig_std_clock(tx_handle, &std_cfg.clk_cfg);

    /* Have to stop the channel before deleting it */
    i2s_channel_disable(tx_handle);
    /* If the handle is not needed any more, delete it to release the channel resources */
    i2s_del_channel(tx_handle);

STD RX モード
~~~~~~~~~~~~~

16 ビットのデータ幅を例にします。信号線上のデータが次のとおりだとします。

+--------+--------+--------+--------+--------+--------+--------+--------+--------+
|WS ロー |WS ハイ |WS ロー |WS ハイ |WS ロー |WS ハイ |WS ロー |WS ハイ |  ...   |
+========+========+========+========+========+========+========+========+========+
| 0x0001 | 0x0002 | 0x0003 | 0x0004 | 0x0005 | 0x0006 | 0x0007 | 0x0008 |  ...   |
+--------+--------+--------+--------+--------+--------+--------+--------+--------+

次の表は、:cpp:member:`i2s_std_slot_config_t::slot_mode` と :cpp:member:`i2s_std_slot_config_t::slot_mask` の組み合わせごとに、バッファへ受信されるデータを示します。

.. only:: esp32

    +----------------+-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |    ビット幅    | スロット  |  マスク   | データ 0 | データ 1 | データ 2 | データ 3 | データ 4 | データ 5 | データ 6 | データ 7 |
    +================+===========+===========+==========+==========+==========+==========+==========+==========+==========+==========+
    |                | モノラル  |    左     | 0x0001   | 0x0000   | 0x0005   | 0x0003   | 0x0009   | 0x0007   | 0x000d   | 0x000b   |
    |                |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |   16 ビット    |           |    右     | 0x0002   | 0x0000   | 0x0006   | 0x0004   | 0x000a   | 0x0008   | 0x000e   | 0x000c   |
    |                +-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                | ステレオ  |   任意    | 0x0001   | 0x0002   | 0x0003   | 0x0004   | 0x0005   | 0x0006   | 0x0007   | 0x0008   |
    +----------------+-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+

    .. note::

        ESP32 の受信は、少し複雑です。まず、データ幅が 8 ビットまたは 24 ビットのときも、受信データは 2 バイトまたは 4 バイト境界のままです。有効なデータは、2 バイトごとの上位 8 ビット、および 4 バイトごとの上位 24 ビットに入ります。たとえば 8 ビット幅で信号線上のデータが ``0x5A`` のとき、受信データは ``0x5A00`` になります。信号線上のデータが ``0x00 005A`` のときは ``0x0000 5A00`` になります。次に、8 ビットまたは 16 ビットのモノラルでは、バッファ内のデータが 2 個ごとに入れ替わるため、正しい順序へ手動で戻す必要があることがあります。

.. only:: esp32s2

    +----------------+-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |    ビット幅    | スロット  |  マスク   | データ 0 | データ 1 | データ 2 | データ 3 | データ 4 | データ 5 | データ 6 | データ 7 |
    +================+===========+===========+==========+==========+==========+==========+==========+==========+==========+==========+
    |                | モノラル  |    左     | 0x0001   | 0x0003   | 0x0005   | 0x0007   | 0x0009   | 0x000b   | 0x000d   | 0x000f   |
    |                |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |   16 ビット    |           |    右     | 0x0002   | 0x0004   | 0x0006   | 0x0008   | 0x000a   | 0x000c   | 0x000e   | 0x0010   |
    |                +-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                | ステレオ  |   任意    | 0x0001   | 0x0002   | 0x0003   | 0x0004   | 0x0005   | 0x0006   | 0x0007   | 0x0008   |
    +----------------+-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+

    .. note::

        8 ビット、24 ビット、32 ビットも 16 ビットと同様で、受信バッファ内のデータビット幅は、信号線上のデータビット幅と等しくなります。さらに、24 ビット幅を使うときは、:cpp:member:`i2s_chan_config_t::dma_frame_num`、:cpp:member:`i2s_std_clk_config_t::mclk_multiple`、受信バッファのサイズを ``3`` の倍数にしてください。そうしないと、信号線上のデータまたはサンプルレートが不正確になります。

.. only:: not (esp32 or esp32s2)

    +----------------+-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |    ビット幅    | スロット  |  マスク   | データ 0 | データ 1 | データ 2 | データ 3 | データ 4 | データ 5 | データ 6 | データ 7 |
    +================+===========+===========+==========+==========+==========+==========+==========+==========+==========+==========+
    |                | モノラル  |    左     | 0x0001   | 0x0003   | 0x0005   | 0x0007   | 0x0009   | 0x000b   | 0x000d   | 0x000f   |
    |                |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |   16 ビット    |           |    右     | 0x0002   | 0x0004   | 0x0006   | 0x0008   | 0x000a   | 0x000c   | 0x000e   | 0x0010   |
    |                +-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
    |                | ステレオ  |   任意    | 0x0001   | 0x0002   | 0x0003   | 0x0004   | 0x0005   | 0x0006   | 0x0007   | 0x0008   |
    +----------------+-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+

    .. note::

        8 ビット、24 ビット、32 ビットも 16 ビットと同様で、受信バッファ内のデータビット幅は、信号線上のデータビット幅と等しくなります。さらに、24 ビット幅を使うときは、:cpp:member:`i2s_chan_config_t::dma_frame_num`、:cpp:member:`i2s_std_clk_config_t::mclk_multiple`、受信バッファのサイズを ``3`` の倍数にしてください。そうしないと、信号線上のデータまたはサンプルレートが不正確になります。

.. code-block:: c

    #include "driver/i2s_std.h"
    #include "driver/gpio.h"

    i2s_chan_handle_t rx_handle;
    /* Get the default channel configuration by helper macro.
     * This helper macro is defined in `i2s_common.h` and shared by all the I2S communication modes.
     * It can help to specify the I2S role and port ID */
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_MASTER);
    /* Allocate a new RX channel and get the handle of this channel */
    i2s_new_channel(&chan_cfg, NULL, &rx_handle);

    /* Setting the configurations, the slot configuration and clock configuration can be generated by the macros
     * These two helper macros are defined in `i2s_std.h` which can only be used in STD mode.
     * They can help to specify the slot and clock configurations for initialization or updating */
    i2s_std_config_t std_cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(48000),
        .slot_cfg = I2S_STD_MSB_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_STEREO),
        .gpio_cfg = {
            .mclk = I2S_GPIO_UNUSED,
            .bclk = GPIO_NUM_4,
            .ws = GPIO_NUM_5,
            .dout = I2S_GPIO_UNUSED,
            .din = GPIO_NUM_19,
            .invert_flags = {
                .mclk_inv = false,
                .bclk_inv = false,
                .ws_inv = false,
            },
        },
    };
    /* Initialize the channel */
    i2s_channel_init_std_mode(rx_handle, &std_cfg);

    /* Before reading data, start the RX channel first */
    i2s_channel_enable(rx_handle);
    i2s_channel_read(rx_handle, desc_buf, bytes_to_read, bytes_read, ticks_to_wait);

    /* Have to stop the channel before deleting it */
    i2s_channel_disable(rx_handle);
    /* If the handle is not needed any more, delete it to release the channel resources */
    i2s_del_channel(rx_handle);

.. only:: SOC_I2S_SUPPORTS_PDM_TX

    PDM TX の使い方
    ^^^^^^^^^^^^^^^

    - :example:`peripherals/i2s/i2s_basic/i2s_pdm` は、{IDF_TARGET_NAME} 上で PDM TX モードを使う方法を示します。必要なハードウェアの接続と設定も含みます。

    TX チャネルの PDM モードでは、スロット設定のヘルパーマクロは次のとおりです。

    - :c:macro:`I2S_PDM_TX_SLOT_DEFAULT_CONFIG`

    クロック設定のヘルパーマクロは、次のとおりです。

    - :c:macro:`I2S_PDM_TX_CLK_DEFAULT_CONFIG`

    PDM TX の API については、:ref:`i2s-api-reference-i2s_pdm` を参照してください。詳細は :component_file:`esp_driver_i2s/include/driver/i2s_pdm.h` を参照してください。

    PDM のデータ幅は 16 ビットに固定されています。``int16_t`` の書き込みバッファ内のデータが次のとおりだとします。

    +--------+--------+--------+--------+--------+--------+--------+--------+--------+
    |データ 0|データ 1|データ 2|データ 3|データ 4|データ 5|データ 6|データ 7|  ...   |
    +========+========+========+========+========+========+========+========+========+
    | 0x0001 | 0x0002 | 0x0003 | 0x0004 | 0x0005 | 0x0006 | 0x0007 | 0x0008 |  ...   |
    +--------+--------+--------+--------+--------+--------+--------+--------+--------+

    .. only:: esp32

        次の表は、:cpp:member:`i2s_pdm_tx_slot_config_t::slot_mode` と :cpp:member:`i2s_pdm_tx_slot_config_t::slot_mask` の組み合わせごとに、信号線上に現れる実際のデータを示します（理解しやすいように、信号線上の PDM 形式は PCM 形式へ変換して示しています）。

        +-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
        | スロット  |  マスク   |    左    |    右    |    左    |    右    |    左    |    右    |    左    |    右    |
        +===========+===========+==========+==========+==========+==========+==========+==========+==========+==========+
        | モノラル  |    左     | 0x0001   | 0x0000   | 0x0002   | 0x0000   | 0x0003   | 0x0000   | 0x0004   | 0x0000   |
        |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
        |           |    右     | 0x0000   | 0x0001   | 0x0000   | 0x0002   | 0x0000   | 0x0003   | 0x0000   | 0x0004   |
        |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
        |           |   両方    | 0x0001   | 0x0001   | 0x0002   | 0x0002   | 0x0003   | 0x0003   | 0x0004   | 0x0004   |
        +-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
        | ステレオ  |    左     | 0x0001   | 0x0001   | 0x0003   | 0x0003   | 0x0005   | 0x0005   | 0x0007   | 0x0007   |
        |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
        |           |    右     | 0x0002   | 0x0002   | 0x0004   | 0x0004   | 0x0006   | 0x0006   | 0x0008   | 0x0008   |
        |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
        |           |   両方    | 0x0001   | 0x0002   | 0x0003   | 0x0004   | 0x0005   | 0x0006   | 0x0007   | 0x0008   |
        +-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+

    .. only:: not esp32

        次の表は、:cpp:member:`i2s_pdm_tx_slot_config_t::slot_mode` と :cpp:member:`i2s_pdm_tx_slot_config_t::line_mode` の組み合わせごとに、信号線上に現れる実際のデータを示します（理解しやすいように、信号線上の PDM 形式は PCM 形式へ変換して示しています）。

        +----------------+-----------+------+--------+--------+--------+--------+--------+--------+--------+--------+
        |  ラインモード  | スロット  |ライン|   左   |   右   |   左   |   右   |   左   |   右   |   左   |   右   |
        +================+===========+======+========+========+========+========+========+========+========+========+
        |                | モノラル  | dout | 0x0001 | 0x0000 | 0x0002 | 0x0000 | 0x0003 | 0x0000 | 0x0004 | 0x0000 |
        | 1 線コーデック +-----------+------+--------+--------+--------+--------+--------+--------+--------+--------+
        |                | ステレオ  | dout | 0x0001 | 0x0002 | 0x0003 | 0x0004 | 0x0005 | 0x0006 | 0x0007 | 0x0008 |
        +----------------+-----------+------+--------+--------+--------+--------+--------+--------+--------+--------+
        |    1 線 DAC    | モノラル  | dout | 0x0001 | 0x0001 | 0x0002 | 0x0002 | 0x0003 | 0x0003 | 0x0004 | 0x0004 |
        +----------------+-----------+------+--------+--------+--------+--------+--------+--------+--------+--------+
        |                | モノラル  | dout | 0x0002 | 0x0002 | 0x0004 | 0x0004 | 0x0006 | 0x0006 | 0x0008 | 0x0008 |
        |                |           +------+--------+--------+--------+--------+--------+--------+--------+--------+
        |                |           | dout2| 0x0000 | 0x0000 | 0x0000 | 0x0000 | 0x0000 | 0x0000 | 0x0000 | 0x0000 |
        |    2 線 DAC    +-----------+------+--------+--------+--------+--------+--------+--------+--------+--------+
        |                | ステレオ  | dout | 0x0002 | 0x0002 | 0x0004 | 0x0004 | 0x0006 | 0x0006 | 0x0008 | 0x0008 |
        |                |           +------+--------+--------+--------+--------+--------+--------+--------+--------+
        |                |           | dout2| 0x0001 | 0x0001 | 0x0003 | 0x0003 | 0x0005 | 0x0005 | 0x0007 | 0x0007 |
        +----------------+-----------+------+--------+--------+--------+--------+--------+--------+--------+--------+

        .. note::

            PDM TX モードには 3 つのラインモード、つまり ``I2S_PDM_TX_ONE_LINE_CODEC``、``I2S_PDM_TX_ONE_LINE_DAC``、``I2S_PDM_TX_TWO_LINE_DAC`` があります。1 線コーデックは、クロック信号を必要とする PDM コーデック向けです。PDM コーデックは、クロックのレベルで左右のスロットを区別できます。残りの 2 つのモードは、ローパスフィルタを通してパワーアンプを直接駆動するために使います。クロック信号は不要なため、左右のスロットを区別する信号線が 2 本あります。さらに、1 線コーデックのモノラルモードでは、GPIO 設定のクロック反転フラグを設定すると、スロットを右へ強制的に切り替えられます。


    .. code-block:: c

        #include "driver/i2s_pdm.h"
        #include "driver/gpio.h"

        /* Allocate an I2S TX channel */
        i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
        i2s_new_channel(&chan_cfg, &tx_handle, NULL);

        /* Init the channel into PDM TX mode */
        i2s_pdm_tx_config_t pdm_tx_cfg = {
            .clk_cfg = I2S_PDM_TX_CLK_DEFAULT_CONFIG(36000),
            .slot_cfg = I2S_PDM_TX_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO),
            .gpio_cfg = {
                .clk = GPIO_NUM_5,
                .dout = GPIO_NUM_18,
                .invert_flags = {
                    .clk_inv = false,
                },
            },
        };
        i2s_channel_init_pdm_tx_mode(tx_handle, &pdm_tx_cfg);

        ...


.. only:: SOC_I2S_SUPPORTS_PDM_RX

    PDM RX の使い方
    ^^^^^^^^^^^^^^^

    - :example:`peripherals/i2s/mic_recorder` は、PDM のデジタル MEMS マイク（I2S の PDM RX モード）または ES8389 コーデック経由のアナログマイクから音声を録音し、録音した PCM データをコンソールへ流す方法を示します。ホスト PC 上で ``.wav`` ファイルを再構成できます。
    - :example:`peripherals/i2s/i2s_basic/i2s_pdm` は、{IDF_TARGET_NAME} 上で PDM RX モードを使う方法を示します。必要なハードウェアの接続と設定も含みます。

    RX チャネルの PDM モードでは、スロット設定のヘルパーマクロは次のとおりです。

    - :c:macro:`I2S_PDM_RX_SLOT_RAW_FMT_DEFAULT_CONFIG` は、生の PDM 形式データを受信するための既定の設定をいくつか提供します。

    .. only:: SOC_I2S_SUPPORTS_PDM2PCM

        - :c:macro:`I2S_PDM_RX_SLOT_PCM_FMT_DEFAULT_CONFIG` は、変換後の PCM 形式データを受信するための既定の設定をいくつか提供します。

    クロック設定のヘルパーマクロは、次のとおりです。

    - :c:macro:`I2S_PDM_RX_CLK_DEFAULT_CONFIG`

    PDM RX の API については、:ref:`i2s-api-reference-i2s_pdm` を参照してください。詳細は :component_file:`esp_driver_i2s/include/driver/i2s_pdm.h` を参照してください。

    PDM のデータ幅は 16 ビットに固定されています。信号線上のデータ（理解しやすいように、信号線上の PDM 形式は PCM 形式へ変換しています）が次のとおりだとします。

    +--------+--------+--------+--------+--------+--------+--------+--------+--------+
    |   左   |   右   |   左   |   右   |   左   |   右   |   左   |   右   |  ...   |
    +========+========+========+========+========+========+========+========+========+
    | 0x0001 | 0x0002 | 0x0003 | 0x0004 | 0x0005 | 0x0006 | 0x0007 | 0x0008 |  ...   |
    +--------+--------+--------+--------+--------+--------+--------+--------+--------+

    次の表は、:cpp:member:`i2s_pdm_rx_slot_config_t::slot_mode` と :cpp:member:`i2s_pdm_rx_slot_config_t::slot_mask` の組み合わせごとに、``int16_t`` バッファへ受信されるデータを示します。

    .. only:: esp32

        +-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
        | スロット  |  マスク   | データ 0 | データ 1 | データ 2 | データ 3 | データ 4 | データ 5 | データ 6 | データ 7 |
        +===========+===========+==========+==========+==========+==========+==========+==========+==========+==========+
        | モノラル  |    左     | 0x0001   | 0x0003   | 0x0005   | 0x0007   | 0x0009   | 0x000b   | 0x000d   | 0x000f   |
        |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
        |           |    右     | 0x0002   | 0x0004   | 0x0006   | 0x0008   | 0x000a   | 0x000c   | 0x000e   | 0x0010   |
        +-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
        | ステレオ  |   両方    | 0x0001   | 0x0002   | 0x0003   | 0x0004   | 0x0005   | 0x0006   | 0x0007   | 0x0008   |
        +-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+

    .. only:: esp32s3

        +-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
        | スロット  |  マスク   | データ 0 | データ 1 | データ 2 | データ 3 | データ 4 | データ 5 | データ 6 | データ 7 |
        +===========+===========+==========+==========+==========+==========+==========+==========+==========+==========+
        | モノラル  |    左     | 0x0001   | 0x0003   | 0x0005   | 0x0007   | 0x0009   | 0x000b   | 0x000d   | 0x000f   |
        |           +-----------+----------+----------+----------+----------+----------+----------+----------+----------+
        |           |    右     | 0x0002   | 0x0004   | 0x0006   | 0x0008   | 0x000a   | 0x000c   | 0x000e   | 0x0010   |
        +-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+
        | ステレオ  |   両方    | 0x0002   | 0x0001   | 0x0004   | 0x0003   | 0x0006   | 0x0005   | 0x0008   | 0x0007   |
        +-----------+-----------+----------+----------+----------+----------+----------+----------+----------+----------+

        .. note::

            ステレオモードでは、右スロットが先に受信されます。バッファ内の左右のスロットを入れ替えるには、:cpp:member:`i2s_pdm_rx_gpio_config_t::invert_flags::clk_inv` を設定してクロック信号を強制的に反転してください。

            特に ESP32-S3 は、PDM RX モードで最大 4 本のデータ線に対応し、各データ線には 2 つの PDM マイク（左右のスロット）を接続できます。つまり ESP32-S3 の PDM RX は、最大 8 個の PDM マイクに対応します。複数のデータ線を有効にするには、まず :cpp:member:`i2s_pdm_rx_gpio_config_t::slot_mask` のビットを設定して対応するスロットを有効にし、そのあと :cpp:type:`i2s_pdm_rx_gpio_config_t` でデータの GPIO を設定します。

    .. code-block:: c

        #include "driver/i2s_pdm.h"
        #include "driver/gpio.h"

        i2s_chan_handle_t rx_handle;

        /* Allocate an I2S RX channel */
        i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
        i2s_new_channel(&chan_cfg, NULL, &rx_handle);

        /* Init the channel into PDM RX mode */
        i2s_pdm_rx_config_t pdm_rx_cfg = {
            .clk_cfg = I2S_PDM_RX_CLK_DEFAULT_CONFIG(36000),
            // If PDM-to-PCM converter is not supported, please use raw PDM format
            // .slot_cfg = I2S_PDM_RX_SLOT_RAW_FMT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO),
            .slot_cfg = I2S_PDM_RX_SLOT_PCM_FMT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO),
            .gpio_cfg = {
                .clk = GPIO_NUM_5,
                .din = GPIO_NUM_19,
                .invert_flags = {
                    .clk_inv = false,
                },
            },
        };
        i2s_channel_init_pdm_rx_mode(rx_handle, &pdm_rx_cfg);

        ...


.. only:: SOC_I2S_SUPPORTS_TDM

    TDM の TX/RX の使い方
    ^^^^^^^^^^^^^^^^^^^^^

    - :example:`peripherals/i2s/i2s_codec/i2s_es7210_tdm` は、{IDF_TARGET_NAME} 上で I2S の TDM モードを使い、ES7210 コーデックに接続した 4 つのマイクを録音し、録音した音声を ``wav`` 形式で SD カードへ保存する方法を示します。
    - :example:`peripherals/i2s/i2s_basic/i2s_tdm` は、{IDF_TARGET_NAME} 上で、TDM モードをシンプレックスまたは全二重で使う方法を示します。

    TDM モードでは、次のヘルパーマクロで、異なるスロット通信形式を生成できます。上で説明したとおり、TDM モードには 4 つの形式があり、対応するヘルパーマクロは次のとおりです。

    - :c:macro:`I2S_TDM_PHILIPS_SLOT_DEFAULT_CONFIG`
    - :c:macro:`I2S_TDM_MSB_SLOT_DEFAULT_CONFIG`
    - :c:macro:`I2S_TDM_PCM_SHORT_SLOT_DEFAULT_CONFIG`
    - :c:macro:`I2S_TDM_PCM_LONG_SLOT_DEFAULT_CONFIG`

    .. note::

        TDM の Philips 形式と MSB 形式のスロット用ヘルパーマクロは、既定で ``I2S_TDM_AUTO_WS_WIDTH`` を使い、WS 幅をフレーム幅の半分にします。:cpp:member:`i2s_tdm_slot_config_t::ws_width` を手動で変える場合は、設定した WS 幅が、選んだ形式の期待するタイミングと一致するようにしてください。

    クロック設定のヘルパーマクロは、次のとおりです。

    - :c:macro:`I2S_TDM_CLK_DEFAULT_CONFIG`

    TDM の API については、:ref:`i2s-api-reference-i2s_tdm` を参照してください。詳細は :component_file:`esp_driver_i2s/include/driver/i2s_tdm.h` を参照してください。

    .. note::

        ハードウェアの制限により、スレーブとしてクロックを設定するときは、:cpp:member:`i2s_tdm_clk_config_t::bclk_div` を 8 より小さくしないでください。このフィールドを大きくすると、スレーブから送られるデータの遅れを減らせます。サンプルレートが高い場合、データが 1 BCLK を超えて遅れ、データの位置がずれることがあります。:cpp:member:`i2s_tdm_clk_config_t::bclk_div` を少しずつ大きくして修正してください。

        :cpp:member:`i2s_tdm_clk_config_t::bclk_div` は MCLK を BCLK で割った値なので、大きくすると MCLK の周波数も上がります。そのため、ソースクロックから分周できないほど MCLK が高くなると、クロックの計算が失敗することがあります。:cpp:member:`i2s_tdm_clk_config_t::bclk_div` は、大きいほどよいとは限りません。

    TDM TX モード
    ~~~~~~~~~~~~~

    .. code-block:: c

        #include "driver/i2s_tdm.h"
        #include "driver/gpio.h"

        /* Allocate an I2S TX channel */
        i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_MASTER);
        i2s_new_channel(&chan_cfg, &tx_handle, NULL);

        /* Init the channel into TDM mode */
        i2s_tdm_config_t tdm_cfg = {
            .clk_cfg = I2S_TDM_CLK_DEFAULT_CONFIG(44100),
            .slot_cfg = I2S_TDM_MSB_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO,
                        I2S_TDM_SLOT0 | I2S_TDM_SLOT1 | I2S_TDM_SLOT2 | I2S_TDM_SLOT3),
            .gpio_cfg = {
                .mclk = I2S_GPIO_UNUSED,
                .bclk = GPIO_NUM_4,
                .ws = GPIO_NUM_5,
                .dout = GPIO_NUM_18,
                .din = I2S_GPIO_UNUSED,
                .invert_flags = {
                    .mclk_inv = false,
                    .bclk_inv = false,
                    .ws_inv = false,
                },
            },
        };
        i2s_channel_init_tdm_mode(tx_handle, &tdm_cfg);

        ...

    TDM RX モード
    ~~~~~~~~~~~~~

    .. code-block:: c

        #include "driver/i2s_tdm.h"
        #include "driver/gpio.h"

        /* Set the channel mode to TDM */
        i2s_chan_config_t chan_cfg = I2S_CHANNEL_CONFIG(I2S_ROLE_MASTER, I2S_COMM_MODE_TDM, &i2s_pin);
        i2s_new_channel(&chan_cfg, NULL, &rx_handle);

        /* Init the channel into TDM mode */
        i2s_tdm_config_t tdm_cfg = {
            .clk_cfg = I2S_TDM_CLK_DEFAULT_CONFIG(44100),
            .slot_cfg = I2S_TDM_MSB_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO,
                        I2S_TDM_SLOT0 | I2S_TDM_SLOT1 | I2S_TDM_SLOT2 | I2S_TDM_SLOT3),
            .gpio_cfg = {
                .mclk = I2S_GPIO_UNUSED,
                .bclk = GPIO_NUM_4,
                .ws = GPIO_NUM_5,
                .dout = I2S_GPIO_UNUSED,
                .din = GPIO_NUM_18,
                .invert_flags = {
                    .mclk_inv = false,
                    .bclk_inv = false,
                    .ws_inv = false,
                },
            },
        };
        i2s_channel_init_tdm_mode(rx_handle, &tdm_cfg);
        ...

全二重
^^^^^^

全二重モードでは、1 つの I2S ポートに TX チャネルと RX チャネルを同時に登録し、チャネルは BCLK と WS の信号を共有します。現在、{IDF_TARGET_I2S_STD_TDM} の通信モードは、次の方法で全二重モードに対応します。PDM の全二重には対応しません。PDM の TX と RX ではクロックが異なるためです。

1 つのハンドルが表せるのは 1 つのチャネルだけです。そのため、TX と RX の両方について、スロットとクロックを 1 つずつ設定する必要があります。

.. note::

    全二重モードでは、BCLK と WS を生成するマスターとして動作できるのは、一方のチャネルだけです。対になる両方のハンドルを ``I2S_ROLE_MASTER`` に設定すると、あとから初期化したハンドルが自動的に ``I2S_ROLE_SLAVE`` へ切り替わります。

全二重チャネルの組を割り当てる方法は、2 つあります。

1. :cpp:func:`i2s_new_channel` を 1 回呼んで、TX と RX の両方のハンドルを割り当てます。

.. code-block:: c

    #include "driver/i2s_std.h"
    #include "driver/gpio.h"

    i2s_chan_handle_t tx_handle;
    i2s_chan_handle_t rx_handle;

    /* Allocate a pair of I2S channel */
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_MASTER);
    /* Allocate for TX and RX channel at the same time, then they will work in full-duplex mode */
    i2s_new_channel(&chan_cfg, &tx_handle, &rx_handle);

    /* Set the configurations for both channels. BCLK/WS and frame timing must match in full-duplex mode. */
    i2s_std_config_t std_cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(32000),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO),
        .gpio_cfg = {
            .mclk = I2S_GPIO_UNUSED,
            .bclk = GPIO_NUM_4,
            .ws = GPIO_NUM_5,
            .dout = GPIO_NUM_18,
            .din = GPIO_NUM_19,
            .invert_flags = {
                .mclk_inv = false,
                .bclk_inv = false,
                .ws_inv = false,
            },
        },
    };
    i2s_channel_init_std_mode(tx_handle, &std_cfg);
    i2s_channel_init_std_mode(rx_handle, &std_cfg);

    i2s_channel_enable(tx_handle);
    i2s_channel_enable(rx_handle);

    ...

2. TX と RX のハンドルを別々に割り当て、互換性のある設定で初期化します。

.. code-block:: c

    #include "driver/i2s_std.h"
    #include "driver/gpio.h"

    i2s_chan_handle_t tx_handle;
    i2s_chan_handle_t rx_handle;

    /* Allocate a pair of I2S channels on a same port */
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
    /* Allocate for TX and RX channel separately, they are not full-duplex yet */
    ESP_ERROR_CHECK(i2s_new_channel(&chan_cfg, &tx_handle, NULL));

    /* Set compatible configurations for both channels, then they will constitute in full-duplex mode automatically */
    i2s_std_config_t std_cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(32000),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO),
        .gpio_cfg = {
            .mclk = I2S_GPIO_UNUSED,
            .bclk = GPIO_NUM_4,
            .ws = GPIO_NUM_5,
            .dout = GPIO_NUM_18,
            .din = GPIO_NUM_19,
            .invert_flags = {
                .mclk_inv = false,
                .bclk_inv = false,
                .ws_inv = false,
            },
        },
    };
    ESP_ERROR_CHECK(i2s_channel_init_std_mode(tx_handle, &std_cfg));
    ESP_ERROR_CHECK(i2s_channel_enable(tx_handle));
    // ...
    ESP_ERROR_CHECK(i2s_new_channel(&chan_cfg, NULL, &rx_handle));
    ESP_ERROR_CHECK(i2s_channel_init_std_mode(rx_handle, &std_cfg));
    ESP_ERROR_CHECK(i2s_channel_enable(rx_handle));

    ...

.. only:: SOC_I2S_HW_VERSION_2

    TX と RX のチャネルを別々に割り当てた場合（上の 2 番目の方法）、全二重を構成するために設定を完全に同じにする必要はありません。次の条件を満たせば、ドライバーは BCLK と WS の信号線を共有させます。

    - 両方のチャネルが、同じ有効な ``bclk`` ピンと ``ws`` ピンを使っている
    - 両方のチャネルが、同じ BCLK/WS の反転設定を使っている
    - 両方のチャネルが、同じフレームタイミング、つまり同じ ``sample_rate_hz`` と、フレームあたり同じ総ビット数（``total_slot * slot_bit_width``）を生成する

    クロック源、外部クロック周波数（``ext_clk_freq_hz``）、および ``mclk`` ピン、``mclk_multiple``、MCLK の反転設定を含む MCLK 関連の設定は、全二重を構成する条件には使いません。スロットの並び自体が異なってもかまいません。たとえば STD チャネルと TDM チャネル、または 2 スロット/32 ビットのチャネルと 4 スロット/16 ビットのチャネルの組でも、フレームあたりのビット数が同じなら全二重を構成できます。全二重チャネルの組が確立したら、対になるチャネルのハンドルは、:cpp:func:`i2s_channel_get_info` が返す :cpp:type:`i2s_chan_info_t`::pair_chan から取得できます。

.. only:: SOC_I2S_SUPPORTS_APLL

    .. _i2s-full-duplex-adjustable-apll:

    全二重での調整可能な APLL
    ~~~~~~~~~~~~~~~~~~~~~~~~~

    全二重の STD/TDM の両方のチャネルが、調整可能モードの APLL を使う場合、ドライバーはそれらを一体として管理し、両方のチャネルは同じ APLL 周波数を使います。

    - APLL の周波数はマスターが決めます。マスターを初期化するとき、クロックを再設定するとき、またはレートを調整するときに、ドライバーはマスターが整数分周を使ってクロックジッタを減らすように APLL の周波数を調整し、スレーブの分周器も自動的に更新します。スレーブ側で追加の操作は不要です。
    - スレーブを初期化するとき、またはクロックを再設定するときは、ドライバーは可能な限り現在の APLL 周波数を維持します。現在の周波数ではスレーブが必要とする MCLK を供給できないときだけ、ドライバーは APLL の周波数を調整します。そのときもマスターの整数分周は維持します。
    - 両方を満たす APLL 周波数が存在しない場合、初期化またはクロックの再設定は失敗します。

.. only:: SOC_I2S_HW_VERSION_1

    シンプレックスモード
    ^^^^^^^^^^^^^^^^^^^^

    シンプレックスモードでチャネルハンドルを割り当てるには、チャネルごとに :cpp:func:`i2s_new_channel` を呼んでください。{IDF_TARGET_NAME} では TX/RX チャネルのクロックと GPIO ピンが独立していないため、シンプレックスモードでは、同じ I2S ポート上に TX チャネルと RX チャネルを共存させられません。

    .. code-block:: c

        #include "driver/i2s_std.h"
        #include "driver/gpio.h"

        i2s_chan_handle_t tx_handle;
        i2s_chan_handle_t rx_handle;

        i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_MASTER);
        ESP_ERROR_CHECK(i2s_new_channel(&chan_cfg, &tx_handle, NULL));
        i2s_std_config_t std_tx_cfg = {
            .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(48000),
            .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO),
            .gpio_cfg = {
                .mclk = GPIO_NUM_0,
                .bclk = GPIO_NUM_4,
                .ws = GPIO_NUM_5,
                .dout = GPIO_NUM_18,
                .din = I2S_GPIO_UNUSED,
                .invert_flags = {
                    .mclk_inv = false,
                    .bclk_inv = false,
                    .ws_inv = false,
                },
            },
        };
        /* Initialize the channel */
        ESP_ERROR_CHECK(i2s_channel_init_std_mode(tx_handle, &std_tx_cfg));
        ESP_ERROR_CHECK(i2s_channel_enable(tx_handle));

        /* RX channel will be registered on another I2S, if no other available I2S unit found
         * it will return ESP_ERR_NOT_FOUND */
        ESP_ERROR_CHECK(i2s_new_channel(&chan_cfg, NULL, &rx_handle));
        i2s_std_config_t std_rx_cfg = {
            .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(16000),
            .slot_cfg = I2S_STD_MSB_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_STEREO),
            .gpio_cfg = {
                .mclk = I2S_GPIO_UNUSED,
                .bclk = GPIO_NUM_6,
                .ws = GPIO_NUM_7,
                .dout = I2S_GPIO_UNUSED,
                .din = GPIO_NUM_19,
                .invert_flags = {
                    .mclk_inv = false,
                    .bclk_inv = false,
                    .ws_inv = false,
                },
            },
        };
        ESP_ERROR_CHECK(i2s_channel_init_std_mode(rx_handle, &std_rx_cfg));
        ESP_ERROR_CHECK(i2s_channel_enable(rx_handle));


.. only:: SOC_I2S_HW_VERSION_2

    シンプレックスモード
    ^^^^^^^^^^^^^^^^^^^^

    シンプレックスモードでチャネルを割り当てるには、チャネルごとに :cpp:func:`i2s_new_channel` を呼んでください。{IDF_TARGET_NAME} では TX/RX チャネルのクロックと GPIO ピンが独立しているため、異なるモードとクロックで設定でき、シンプレックスモードでも同じ I2S ポート上に共存できます。同じ I2S ポートに PDM TX のシンプレックスと PDM RX のシンプレックスを登録すると、PDM の双方向通信を実現できます。ただしこの方法では、PDM の TX と RX が異なるクロックで動作することがあるため、GPIO ピンとクロックの設定には注意してください。

    次の例はシンプレックスモードの使い方です。TX チャネルと RX チャネルの内部 MCLK 信号は別でも、同じコントローラーに属する場合、出力する MCLK を結び付けられるのはどちらか一方だけです。両方のチャネルが MCLK を初期化した場合、MCLK はあとから初期化したチャネルに結び付きます。

    .. code-block:: c

        #include "driver/i2s_std.h"
        #include "driver/gpio.h"

        i2s_chan_handle_t tx_handle;
        i2s_chan_handle_t rx_handle;
        i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
        ESP_ERROR_CHECK(i2s_new_channel(&chan_cfg, &tx_handle, NULL));
        i2s_std_config_t std_tx_cfg = {
            .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(48000),
            .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO),
            .gpio_cfg = {
                .mclk = GPIO_NUM_0,
                .bclk = GPIO_NUM_4,
                .ws = GPIO_NUM_5,
                .dout = GPIO_NUM_18,
                .din = I2S_GPIO_UNUSED,
                .invert_flags = {
                    .mclk_inv = false,
                    .bclk_inv = false,
                    .ws_inv = false,
                },
            },
        };
        /* Initialize the channel */
        ESP_ERROR_CHECK(i2s_channel_init_std_mode(tx_handle, &std_tx_cfg));
        ESP_ERROR_CHECK(i2s_channel_enable(tx_handle));

        /* RX channel will be registered on another I2S, if no other available I2S unit found
         * it will return ESP_ERR_NOT_FOUND */
        ESP_ERROR_CHECK(i2s_new_channel(&chan_cfg, NULL, &rx_handle)); // Both RX and TX channel will be registered on I2S0, but they can work with different configurations.
        i2s_std_config_t std_rx_cfg = {
            .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(16000),
            .slot_cfg = I2S_STD_MSB_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_STEREO),
            .gpio_cfg = {
                .mclk = I2S_GPIO_UNUSED,
                .bclk = GPIO_NUM_6,
                .ws = GPIO_NUM_7,
                .dout = I2S_GPIO_UNUSED,
                .din = GPIO_NUM_19,
                .invert_flags = {
                    .mclk_inv = false,
                    .bclk_inv = false,
                    .ws_inv = false,
                },
            },
        };
        ESP_ERROR_CHECK(i2s_channel_init_std_mode(rx_handle, &std_rx_cfg));
        ESP_ERROR_CHECK(i2s_channel_enable(rx_handle));

.. only:: SOC_I2S_SUPPORTS_ETM

    I2S ETM の使い方
    ^^^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} は I2S の ETM（Event Task Matrix、イベントタスクマトリクス）に対応します。I2S の ETM イベントでほかの ETM タスクを起動したり、I2S の ETM タスクで開始と停止を制御したりできます。

    I2S の ETM API は ``driver/i2s_etm.h`` にあります。次の例は、ETM を通して GPIO で I2S チャネルの開始と停止を制御する方法を示します。

    .. code-block:: c

        #include "driver/i2s_etm.h"
        // ...
        i2s_chan_handle_t tx_handle;
        // Initialize I2S channel
        // ......
        int ctrl_gpio = 4;
        // Initialize GPIO
        // ......
        /* Register GPIO ETM events */
        gpio_etm_event_config_t gpio_event_cfg = {
            .edges = {GPIO_ETM_EVENT_EDGE_POS, GPIO_ETM_EVENT_EDGE_NEG},
        };
        esp_etm_event_handle_t gpio_pos_event_handle;
        esp_etm_event_handle_t gpio_neg_event_handle;
        gpio_new_etm_event(&gpio_event_cfg, &gpio_pos_event_handle, &gpio_neg_event_handle);
        gpio_etm_event_bind_gpio(gpio_pos_event_handle, ctrl_gpio);
        gpio_etm_event_bind_gpio(gpio_neg_event_handle, ctrl_gpio);
        /* Register I2S ETM tasks */
        i2s_etm_task_config_t i2s_start_task_cfg = {
            .task_type = I2S_ETM_TASK_START,
        };
        esp_etm_task_handle_t i2s_start_task_handle;
        i2s_new_etm_task(tx_handle, &i2s_start_task_cfg, &i2s_start_task_handle);
        i2s_etm_task_config_t i2s_stop_task_cfg = {
            .task_type = I2S_ETM_TASK_STOP,
        };
        esp_etm_task_handle_t i2s_stop_task_handle;
        i2s_new_etm_task(tx_handle, &i2s_stop_task_cfg, &i2s_stop_task_handle);
        /* Bind GPIO events to I2S ETM tasks */
        esp_etm_channel_config_t etm_config = {};
        esp_etm_channel_handle_t i2s_etm_start_chan = NULL;
        esp_etm_channel_handle_t i2s_etm_stop_chan = NULL;
        esp_etm_new_channel(&etm_config, &i2s_etm_start_chan);
        esp_etm_new_channel(&etm_config, &i2s_etm_stop_chan);
        esp_etm_channel_connect(i2s_etm_start_chan, gpio_pos_event_handle, i2s_start_task_handle);
        esp_etm_channel_connect(i2s_etm_stop_chan, gpio_neg_event_handle, i2s_stop_task_handle);
        esp_etm_channel_enable(i2s_etm_start_chan);
        esp_etm_channel_enable(i2s_etm_stop_chan);
        /* Enable I2S channel first before starting I2S channel */
        i2s_channel_enable(tx_handle);
        // (Optional) Able to load the data into the internal DMA buffer here,
        // but tx_channel does not start yet, will timeout when the internal buffer is full
        // i2s_channel_write(tx_handle, data, data_size, NULL, 0);
        /* Start I2S channel by setting the GPIO to high */
        gpio_set_level(ctrl_gpio, 1);
        // Write data ......
        // i2s_channel_write(tx_handle, data, data_size, NULL, 1000);
        /* Stop I2S channel by setting the GPIO to low */
        gpio_set_level(ctrl_gpio, 0);

        /* Free resources */
        i2s_channel_disable(tx_handle);
        esp_etm_channel_disable(i2s_etm_start_chan);
        esp_etm_channel_disable(i2s_etm_stop_chan);
        esp_etm_del_event(gpio_pos_event_handle);
        esp_etm_del_event(gpio_neg_event_handle);
        esp_etm_del_task(i2s_start_task_handle);
        esp_etm_del_task(i2s_stop_task_handle);
        esp_etm_del_channel(i2s_etm_start_chan);
        esp_etm_del_channel(i2s_etm_stop_chan);
        // De-initialize I2S and GPIO
        // ......

アプリケーションノート
----------------------

データの欠落を防ぐ
^^^^^^^^^^^^^^^^^^

高いサンプルレートが必要なアプリケーションでは、大量のデータのスループットによってデータが欠落することがあります。ISR のコールバック関数を登録し、イベントキューを受け取ることで、データの欠落イベントを受け取れます。

    .. code-block:: c

        static IRAM_ATTR bool i2s_rx_queue_overflow_callback(i2s_chan_handle_t handle, i2s_event_data_t *event, void *user_ctx)
        {
            // handle RX queue overflow event ...
            return false;
        }

        i2s_event_callbacks_t cbs = {
            .on_recv = NULL,
            .on_recv_q_ovf = i2s_rx_queue_overflow_callback,
            .on_sent = NULL,
            .on_send_q_ovf = NULL,
        };
        TEST_ESP_OK(i2s_channel_register_event_callback(rx_handle, &cbs, NULL));

データの欠落を防ぐには、次の手順に従ってください。

1. 割り込み間隔を決めます。一般に、データの欠落が起きるときは、間隔が大きいほどよく、割り込みの回数を減らせます。つまり、DMA バッファのサイズが最大値 4092 を超えない範囲で、``dma_frame_num`` をできるだけ大きくします。関係は次のとおりです::

    interrupt_interval(unit: sec) = dma_frame_num / sample_rate
    dma_buffer_size = dma_frame_num * slot_num * data_bit_width / 8 <= 4092

2. ``dma_desc_num`` を決めます。``dma_desc_num`` は、``i2s_channel_read`` のポーリング周期の最大時間から決まります。受信したデータは、2 回の ``i2s_channel_read`` の間にすべて格納される想定です。この周期は、タイマーまたは GPIO 信号の出力で測定できます。関係は次のとおりです::

    dma_desc_num > polling_cycle / interrupt_interval

3. 受信バッファのサイズを決めます。``i2s_channel_read`` でユーザーが渡す受信バッファは、すべての DMA バッファのデータを収められる必要があります。つまり、すべての DMA バッファの合計サイズより大きくしてください::

    recv_buffer_size > dma_desc_num * dma_buffer_size

たとえば、I2S アプリケーションで次の値が分かっているとします::

    sample_rate = 144000 Hz
    data_bit_width = 32 bits
    slot_num = 2
    polling_cycle = 10 ms

このとき、パラメータ ``dma_frame_num``、``dma_desc_num``、``recv_buf_size`` は、次のように計算できます::

    dma_frame_num * slot_num * data_bit_width / 8 = dma_buffer_size <= 4092
    dma_frame_num <= 511
    interrupt_interval = dma_frame_num / sample_rate = 511 / 144000 = 0.003549 s = 3.549 ms
    dma_desc_num > polling_cycle / interrupt_interval = cell(10 / 3.549) = cell(2.818) = 3
    recv_buffer_size > dma_desc_num * dma_buffer_size = 3 * 4092 = 12276 bytes


API リファレンス
----------------

.. _i2s-api-reference-i2s_std:

標準モード
^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/i2s.html>`_

.. only:: SOC_I2S_SUPPORTS_PDM

    .. _i2s-api-reference-i2s_pdm:

    PDM モード
    ^^^^^^^^^^

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/i2s.html>`_

.. only:: SOC_I2S_SUPPORTS_TDM

    .. _i2s-api-reference-i2s_tdm:

    TDM モード
    ^^^^^^^^^^

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/i2s.html>`_

.. _i2s-api-reference-i2s_driver:

I2S ドライバー
^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/i2s.html>`_

.. _i2s-api-reference-i2s_types:

I2S の型
^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/i2s.html>`_
