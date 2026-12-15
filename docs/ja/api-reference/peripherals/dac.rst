デジタルアナログコンバータ（DAC）
==================================

:link_to_translation:`en:[English]`

{IDF_TARGET_DAC_CH_1: default = "Not Updated!", esp32 = "GPIO25", esp32s2 = "GPIO17"}
{IDF_TARGET_DAC_CH_2: default = "Not Updated!", esp32 = "GPIO26", esp32s2 = "GPIO18"}
{IDF_TARGET_DAC_REF_PIN: default = "Not Updated!", esp32 = "VDD3P3_RTC", esp32s2 = "VDD3P3_RTC_IO"}

概要
----

{IDF_TARGET_NAME} には 2 つの 8 ビット DAC（デジタルアナログコンバータ）チャネルがあり、それぞれ {IDF_TARGET_DAC_CH_1}（チャネル 1）と {IDF_TARGET_DAC_CH_2}（チャネル 2）に接続されています。各 DAC チャネルは、デジタル値 0〜255 をアナログ電圧 0〜Vref に変換できます。ここでの基準電圧 Vref はピン {IDF_TARGET_DAC_REF_PIN} から入力され、理想的には電源 VDD と等しくなります。出力電圧は次のように計算できます::

    out_voltage = Vref * digi_val / 255

DAC ペリフェラルは、次の方法でアナログ信号を出力できます。

1. 電圧を直接出力します。DAC チャネルは指定した電圧を出し続けます。
2. DMA で連続したアナログ信号を出力します。DAC は、指定した周波数でバッファ内のデータを変換します。
3. コサイン波生成器でコサイン波を出力します。DAC チャネルは、指定した周波数と振幅のコサイン波を出力できます。

ほかのアナログ出力の選択肢は :doc:`シグマデルタ変調 <sdm>` と :doc:`LED コントロール <ledc>` を参照してください。どちらのモジュールも高周波の PWM/PDM 出力を作り、ハードウェアのローパスフィルタを通すと、より低い周波数のアナログ出力を生成できます。

機能の概要
----------

リソース管理
^^^^^^^^^^^^

{IDF_TARGET_NAME} の DAC には 2 つのチャネルがあります。チャネルは別々のソフトウェアリソースを持ち、用途に応じて :cpp:type:`dac_oneshot_handle_t`、:cpp:type:`dac_cosine_handle_t`、または :cpp:type:`dac_continuous_handle_t` で管理します。同じ DAC チャネルに異なるモードを登録することはできません。

直接の電圧出力（ワンショット／直接モード）
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

グループ内の DAC チャネルは、:cpp:func:`dac_oneshot_output_code` が呼ばれると（ISR からも呼べます）デジタルコードをアナログ出力へ変換します。アナログ出力は、次の変換が始まるまで DAC チャネルに保持されます。変換を始めるには、まず :cpp:func:`dac_oneshot_new_channel` で登録して DAC チャネルを有効にする必要があります。

連続波形の出力（連続／DMA モード）
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

DAC チャネルは DMA 経由でデジタルデータを連続変換できます。DAC データを書く方法は 3 つあります。

    1. 通常の書き込み（同期）: データを一度に送信し、すべてのデータが DMA バッファへ載るまでブロックします。これ以上データが入力されないあいだ、電圧は最後の変換値のままです。音声のような長い信号の転送によく使います。連続変換するには、:cpp:func:`dac_continuous_new_channels` を呼んで連続チャネルハンドルを割り当て、:cpp:func:`dac_continuous_enable` を呼んで DMA 変換を有効にします。それから :cpp:func:`dac_continuous_write` で同期的にデータを書けます。例は :example:`peripherals/dac/dac_continuous/dac_audio` を参照してください。
    2. 周期的な書き込み: データの一塊を、ブロックせずに周期的に変換できます。データが DMA バッファへ載ったあとは、追加の操作は不要です。ただしサンプル数はディスクリプタの数と DMA バッファサイズで制限されます。繰り返す必要のある短い信号、たとえば正弦波の転送によく使います。周期的な書き込みをするには、DAC 連続モードを有効にしたあと :cpp:func:`dac_continuous_write_cyclically` を呼びます。例は :example:`peripherals/dac/dac_continuous/signal_generator` を参照してください。
    3. 非同期の書き込み: イベントコールバックに基づいてデータを非同期に送信できます。非同期モードを使うには :cpp:member:`dac_event_callbacks_t::on_convert_done` を登録しなければなりません。コールバックでは :cpp:type:`dac_event_data_t` を受け取れ、DMA バッファのアドレスと長さが入っているため、バッファへ直接データを載せられます。非同期書き込みを使うには、有効にする前に :cpp:func:`dac_continuous_register_event_callback` で :cpp:member:`dac_event_callbacks_t::on_convert_done` を登録し、それから :cpp:func:`dac_continuous_start_async_writing` で非同期書き込みを開始します。非同期書き込みが始まると、コールバック関数は継続的に呼ばれます。:cpp:func:`dac_continuous_write_asynchronously` を、別タスクからか、コールバックの中から直接呼んでデータを載せてください。例は :example:`peripherals/dac/dac_continuous/dac_audio` を参照してください。

書き込み API の長さ引数はサンプル数を数えます。8 ビット DAC では ``uint8_t`` の配列を、10/12 ビット DAC では ``uint16_t`` の配列を渡します。:cpp:member:`dac_continuous_config_t::buf_size` と :cpp:type:`dac_event_data_t` の DMA フィールドはバイト単位です。

次の図は、DAC 連続ドライバーのライフサイクルと、各 API に伴う状態遷移を示します。

.. mermaid::

    flowchart TD
        NC(["Idle (Initial State)"]) -->|"new_channels()"| REG[Registered]
        REG -->|"del_channels()"| NC
        REG -->|"enable()"| EN[Enabled]
        EN -->|"disable()"| REG

        EN -->|"start_async_writing()"| ASYNC[Async Writing]
        ASYNC -->|"stop_async_writing()"| EN

        EN -->|"write_cyclically()"| CYCLIC[Cyclic Writing]
        CYCLIC -->|"stop_cyclically()"| EN

        EN -->|"write()"| SYNC[Sync Writing]
        SYNC -->|"write()"| SYNC
        SYNC -->|"on transmission complete"| EN

        subgraph REG_APIS [Registered State APIs]
            REGCB["register_event_callbacks()"]
        end

        subgraph ASYNC_APIS [Async Writing State APIs]
            AWRITE["write_asynchronously()"]
        end

        REG -. can call .-> REGCB
        ASYNC -. when receiving a callback .-> AWRITE

.. note::

    - 簡潔にするため、図の関数名からは接頭辞 ``dac_continuous_`` を省いています。
    - 後方互換のため、周期書き込みを抜けるために :cpp:func:`dac_continuous_stop_cyclically` を呼ぶことは任意です。Enabled 状態から離れる API は、進行中の周期変換を自動的に止めます。ただし :cpp:func:`dac_continuous_stop_cyclically` を明示的に呼ぶことを推奨します。
    - 同期書き込みに明示的な終了は不要です。Enabled 状態から離れる API は、進行中の同期書き込みを直ちに止めます（まだ変換されていないデータは破棄されます）。

.. only:: esp32

    ESP32 では、DAC デジタルコントローラを内部で I2S0 に接続し、その DMA を連続変換に使えます。DAC の変換に必要なのは 8 ビットデータだけですが、I2S の通信形式に合わせるため、左へ 8 ビットシフトした値（つまり 16 ビットスロットの上位 8 ビット）でなければなりません。既定では、ドライバーがデータを自動的に 16 ビット幅へ拡張します。手動で拡張するには、menuconfig で ``CONFIG_DAC_DMA_AUTO_16BIT_ALIGN`` を無効にしてください。このオプションを無効にすると、書き込み長の引数 ``cnt`` はサンプルではなくバイトを数えます。

    DAC デジタルコントローラのクロックも I2S0 から来るため、選べるクロック源は 2 つです。

    - :cpp:enumerator:`dac_continuous_digi_clk_src_t::DAC_DIGI_CLK_SRC_PLL_160M` は 19.6 kHz から数 MHz の周波数に対応します。既定のクロックであり、:cpp:enumerator:`dac_continuous_digi_clk_src_t::DAC_DIGI_CLK_SRC_DEFAULT` でも選べます。
    - :cpp:enumerator:`dac_continuous_digi_clk_src_t::DAC_DIGI_CLK_SRC_APLL` は 648 Hz から数 MHz の周波数に対応します。ただしほかのペリフェラルが占有していることがあり、必要な周波数を出せないことがあります。その場合、このクロック源を使えるのは、APLL を目標の DAC DMA 周波数へ正しく分周できるときだけです。

.. only:: esp32s2

    ESP32-S2 では、DAC デジタルコントローラを内部で SPI3 に接続し、その DMA を連続変換に使えます。

    DAC デジタルコントローラのクロック源には次があります。

    - :cpp:enumerator:`dac_continuous_digi_clk_src_t::DAC_DIGI_CLK_SRC_APB` は 77 Hz から数 MHz の周波数に対応します。既定のクロックであり、:cpp:enumerator:`dac_continuous_digi_clk_src_t::DAC_DIGI_CLK_SRC_DEFAULT` でも選べます。
    - :cpp:enumerator:`dac_continuous_digi_clk_src_t::DAC_DIGI_CLK_SRC_APLL` は 6 Hz から数 MHz の周波数に対応します。ただしほかのペリフェラルが占有していることがあり、必要な周波数を出せないことがあります。その場合、このクロック源を使えるのは、APLL を目標の DAC DMA 周波数へ正しく分周できるときだけです。


コサイン波の出力（コサインモード）
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

DAC ペリフェラルにはコサイン波生成器があり、チャネル上にコサイン波を生成できます。周波数、振幅、位相を指定できます。コサイン波を出力するには、:cpp:func:`dac_cosine_new_channel` で DAC をコサインモードとして取得し、:cpp:func:`dac_cosine_start` でコサイン波生成器を開始します。

現在、コサイン波生成器のクロック源は ``RTC_FAST`` だけです。:cpp:enumerator:`dac_cosine_clk_src_t::DAC_COSINE_CLK_SRC_RTC_FAST` で選べます。これは既定のクロック源でもあり、:cpp:enumerator:`dac_cosine_clk_src_t::DAC_COSINE_CLK_SRC_RTC_DEFAULT` と同じです。

電力管理
^^^^^^^^

電力管理が有効なとき（``CONFIG_PM_ENABLE`` がオン）、システムは Light-sleep に入る前に DAC のクロック源を調整または停止します。DAC 信号への影響により、誤ったデータ変換が起きることがあります。

連続モードで DAC ドライバーを使うとき、電力管理ロックを取得することで、DMA またはコサインモードでシステムがクロック源を変更または停止するのを防げます。クロック源が APB から生成されるとき、ロック種別は :cpp:enumerator:`esp_pm_lock_type_t::ESP_PM_APB_FREQ_MAX` になります。クロック源が APLL のとき（DMA モードのみ）、:cpp:enumerator:`esp_pm_lock_type_t::ESP_PM_NO_LIGHT_SLEEP` になります。DAC が変換しているあいだ（DMA またはコサイン波生成器が動作しているあいだ）、ドライバーは :cpp:func:`dac_continuous_enable` を呼んだあと電力管理ロックを取得することを保証します。同様に、:cpp:func:`dac_continuous_disable` が呼ばれるとロックを解放します。

.. _dac-iram-safe:

IRAM セーフ
^^^^^^^^^^^

既定では、フラッシュの書き込みや消去などでキャッシュが無効になると、DAC の DMA 割り込みは延期されます。そのため DMA EOF 割り込みは時間どおりに実行されません。

リアルタイムアプリケーションでこれを避けるには、Kconfig オプション ``CONFIG_DAC_ISR_IRAM_SAFE`` を有効にします。これは次を行います。

1. キャッシュが無効なときでも割り込みを処理できるようにします。

2. ドライバーオブジェクトを DRAM に置きます（誤って PSRAM にリンクされた場合に備えます）。

これによりキャッシュが無効なあいだも割り込みを実行できますが、IRAM の消費が増えます。

スレッド安全性
^^^^^^^^^^^^^^

公開されているすべての DAC API は、ドライバーによってスレッドセーフであることが保証されます。追加のロックで保護しなくても、異なる RTOS タスクから呼べます。DAC ドライバーはスレッド安全性のためにミューテックスを使うため、:cpp:func:`dac_oneshot_output_code` 以外の API は ISR から使えません。

Kconfig オプション
^^^^^^^^^^^^^^^^^^

- ``CONFIG_DAC_ISR_IRAM_SAFE`` は、キャッシュが無効なときに既定の ISR ハンドラが動作できるかを制御します。詳細は :ref:`dac-iram-safe` を参照してください。
- ``CONFIG_DAC_ENABLE_DEBUG_LOG`` はデバッグログ出力を有効にします。このオプションを有効にすると、ファームウェアバイナリのサイズが増えます。

.. only:: esp32

    - ``CONFIG_DAC_DMA_AUTO_16BIT_ALIGN`` は、I2S DMA 形式に合わせるため、ドライバー内で 8 ビットデータを 16 ビットデータへ自動拡張します。

アプリケーションの例
--------------------

- :example:`peripherals/dac/dac_continuous/signal_generator` は、{IDF_TARGET_NAME} で DAC ドライバーを使い、DMA 転送とタイマ割り込みの 2 通りで連続電圧を出力する方法を示します。正弦波、三角波、のこぎり波、方形波などの波形を生成します。
- :example:`peripherals/dac/dac_continuous/dac_audio` は、{IDF_TARGET_NAME} で DAC ドライバーを使い、バッファに格納した音声を再生する方法を示します。スピーカーまたはイヤホンから 1 秒ごとに再生します。
- :example:`peripherals/dac/dac_cosine_wave` は、{IDF_TARGET_NAME} ボードで DAC ドライバーを使い、両方のチャネルにコサイン波を出力する方法を示します。オシロスコープ、または内部の ADC チャネルで監視できます。
- :example:`peripherals/dac/dac_oneshot` は、{IDF_TARGET_NAME} で DAC ドライバーを使い、500 ms ごとに階段状に上昇し、定期的に 0 へ戻る電圧を出力する方法を示します。出力は ADC、または任意のオシロスコープで監視します。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/dac.html>`_
