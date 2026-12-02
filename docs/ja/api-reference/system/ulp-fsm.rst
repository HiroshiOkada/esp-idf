ULP FSM コプロセッサのプログラミング
====================================

:link_to_translation:`en:[English]`

超低消費電力（ULP）コプロセッサは、メインプロセッサがディープスリープモードにある間に ADC、温度センサー、外部 I2C センサーを使って計測を行うよう設計された、単純な有限状態マシン （FSM） です。ULP コプロセッサは ``RTC_SLOW_MEM`` メモリ領域、および ``RTC_CNTL``、``RTC_IO``、``SARADC`` 周辺機器のレジスタにアクセスできます。ULP コプロセッサは 32 ビット固定幅の命令、32 ビットメモリアドレッシング、4 本の汎用 16 ビットレジスタを使用します。ESP-IDF ではこのコプロセッサを ``ULP FSM`` と呼びます。

.. only:: esp32s2 or esp32s3

    {IDF_TARGET_NAME} には、RISC-V 命令セットアーキテクチャに基づく 2 種類目の ULP コプロセッサがあります。``ULP RISC-V`` の詳細は、:doc:`ULP RISC-V コプロセッサ <ulp-risc-v>` を参照してください。

ツールチェーンのインストール
----------------------------

ULP FSM コプロセッサのコードはアセンブリで記述し、`binutils-esp32ulp ツールチェーン`_ でコンパイルします。

:doc:`はじめに <../../../get-started/index>` に従って CMake ビルドシステム付きの ESP-IDF を既にセットアップ済みであれば、ULP FSM 用ツールチェーンはインストール済みです。

ULP FSM のプログラミング
------------------------

ULP FSM はサポートされる命令セットを使ってプログラムできます。代替として、メイン CPU 上の C マクロで ULP FSM コプロセッサをプログラムすることもできます。次のセクションでこれら 2 つの方法を説明します。

- `{IDF_TARGET_NAME} ULP 命令セットリファレンス（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ulp_instruction_set.html>`_

.. toctree::
   :maxdepth: 1

   マクロを使ったプログラミング （レガシー） <ulp_macros>

ULP コードのコンパイル
----------------------

ULP FSM コードをコンポーネントの一部としてコンパイルするには、次の手順が必要です。

1. アセンブリで書いた ULP FSM コードを、``.S`` 拡張子の 1 つ以上のファイルに追加します。これらのファイルはコンポーネントディレクトリ内の別ディレクトリ、例えば ``ulp/`` に置きます。

.. note::

    コンポーネントを登録するとき （``idf_component_register`` 経由）、このディレクトリは ``SRC_DIRS`` 引数に追加しないでください。ESP-IDF ビルドシステムは ``SRC_DIRS`` 内のファイルを拡張子に基づいてコンパイルします。``.S`` ファイルには ``{IDF_TARGET_TOOLCHAIN_PREFIX}-as`` アセンブラが使われます。これは ULP FSM 用アセンブリには望ましくないため、ULP FSM アセンブリファイルは別ディレクトリに置くのが最も簡単な方法です。同じ理由で ULP FSM アセンブリソースを ``SRCS`` にも追加しないでください。ULP FSM アセンブリソースの正しい追加方法は下記の手順を参照してください。

2. 登録後、コンポーネントの ``CMakeLists.txt`` から ``ulp_embed_binary`` を呼び出します。例::

    ...
    idf_component_register()

    set(ulp_app_name ulp_${COMPONENT_NAME})
    set(ulp_s_sources ulp/ulp_assembly_source_file.S)
    set(ulp_exp_dep_srcs "ulp_c_source_file.c")

    ulp_embed_binary(${ulp_app_name} "${ulp_s_sources}" "${ulp_exp_dep_srcs}" TYPE fsm)

``ulp_embed_binary`` の第 1 引数は ULP FSM バイナリ名です。ここで指定した名前は、ELF ファイル、マップファイル、ヘッダーファイル、リンカーエクスポートファイルなど、他の生成物でも使われます。第 2 引数は ULP FSM アセンブリソースファイルです。第 3 引数は、生成されるヘッダーファイルをインクルードするコンポーネントのソースファイル一覧です。依存関係を正しくビルドし、これらのファイルのいずれより前にヘッダーが生成されるようにするために必要です。最後に第 4 引数 ``TYPE`` は省略可能ですが、menuconfig の ``ULP Coprocessor types`` で ``CONFIG_ULP_COPROC_TYPE_FSM`` と ``CONFIG_ULP_COPROC_TYPE_RISCV`` の両方が選ばれている場合は、FSM ツールチェーンでコンパイルするために ``TYPE fsm`` を指定する必要があります。ULP アプリケーション用の生成ヘッダーの考え方は、下記のセクションを参照してください。

ULP コード内の変数には、生成ヘッダーで ``ulp_`` （既定値） がプレフィックスとして付きます。

複数の ULP プログラムを埋め込む必要がある場合は、変数名の衝突を避けるためにカスタムプレフィックスを追加できます。

.. code-block:: cmake

    idf_component_register()

    set(ulp_app_name ulp_${COMPONENT_NAME})
    set(ulp_sources "ulp/ulp_c_source_file.c" "ulp/ulp_assembly_source_file.S")
    set(ulp_exp_dep_srcs "ulp_c_source_file.c")

    ulp_embed_binary(${ulp_app_name} "${ulp_sources}" "${ulp_exp_dep_srcs}" PREFIX "ULP::")

追加の PREFIX 引数は C スタイル （``ulp2_`` など） または C++ スタイル （``ULP::`` など） にできます。

3. 通常どおりアプリケーションをビルドします （例： ``idf.py app``）。

    ビルドシステムは ULP FSM プログラムをビルドする際、次の手順を実行します。

    1. **各アセンブリファイル （foo.S） を C プリプロセッサに通す。** この手順で、コンポーネントのビルドディレクトリにプリプロセス済みアセンブリ （foo.ulp.S） が生成されます。依存ファイル （foo.ulp.d） も生成されます。

    2. **プリプロセス済みアセンブリをアセンブラに通す。** オブジェクト （foo.ulp.o） とリスティング （foo.ulp.lst） が生成されます。リスティングはデバッグ用で、以降のビルドでは使われません。

    3. **リンカスクリプトテンプレートを C プリプロセッサに通す。** テンプレートは ``components/ulp/subproject/components/ulp_fsm/ld`` にあります。

    4. **オブジェクトファイルを出力 ELF** （``ulp_app_name.elf``） **にリンクする。** この段階で生成されるマップファイル （``ulp_app_name.map``） はデバッグに役立ちます。

    5. **ELF の内容をバイナリ** （``ulp_app_name.bin``） **にダンプする。** アプリケーションに埋め込めます。

    6. **``esp32ulp-elf-nm`` で ELF 内のグローバルシンボル一覧** （``ulp_app_name.sym``） **を生成する。**

    7. **LD エクスポートスクリプトとヘッダー** （``ulp_app_name.ld`` および ``ulp_app_name.h``） **を作成する。** ``ulp_app_name.sym`` のシンボルを含みます。``esp32ulp_mapgen.py`` で行います。

    8. **生成バイナリを、アプリケーションに埋め込むバイナリ一覧に追加する。**

ULP FSM プログラム変数へのアクセス
-----------------------------------

ULP FSM プログラムで定義したグローバルシンボルは、メインプログラム内で使えます。

例えば ULP FSM プログラムは ``measurement_count`` 変数を定義し、ディープスリープからチップをウェイクアップする前に行う ADC 計測回数を示せます。

::

                            .global measurement_count
    measurement_count:      .long 0

                            // later, use measurement_count
                            move r3, measurement_count
                            ld r3, r3, 0

メインプログラムは ULP プログラム開始前にこの変数を初期化する必要があります。ビルドシステムは、ULP プログラムのグローバルシンボルを定義する ``${ULP_APP_NAME}.h`` と ``${ULP_APP_NAME}.ld`` を生成することでこれを可能にします。ULP プログラムで定義された各グローバルシンボルはこれらのファイルに含まれ、``ulp_`` がプレフィックスされます。

ヘッダーファイルにはシンボルの宣言があります。

::

    extern uint32_t ulp_measurement_count;

すべてのシンボル （変数、配列、関数）は ``uint32_t`` として宣言されます。関数と配列では、シンボルのアドレスを取り、適切な型にキャストしてください。

生成されたリンカスクリプトは RTC_SLOW_MEM 内のシンボル位置を定義します。

::

    PROVIDE ( ulp_measurement_count = 0x50000060 );

メインプログラムから ULP プログラムの変数にアクセスするには、``include`` で生成ヘッダーをインクルードします。ULP プログラムの変数を通常の変数のようにアクセスできます。

::

    #include "ulp_app_name.h"

    // later
    void init_ulp_vars() {
        ulp_measurement_count = 64;
    }

.. only:: esp32

    ULP FSM プログラムは RTC メモリの各 32 ビットワードの下位 16 ビットしか使えません。レジスタが 16 ビットで、ワードの上位部分をロードする命令がないためです。同様に ULP のストア命令はレジスタ値を RTC メモリの 32 ビットワードの下位 16 ビットに書き込みます。上位 16 ビットはストア命令のアドレスに依存する値で書き込まれるため、ULP コプロセッサが書いた変数をメインアプリケーションが読むときは上位 16 ビットをマスクする必要があります。例：

::

    printf("Last measurement value: %d\n", ulp_last_measurement & UINT16_MAX);

ULP FSM プログラムの起動
------------------------

ULP FSM プログラムを実行するには、メインアプリケーションが :cpp:func:`ulp_load_binary` で ULP プログラムを RTC メモリにロードし、:cpp:func:`ulp_run` で起動する必要があります。

ULP を使うには menuconfig で ``Enable Ultra Low Power (ULP) Coprocessor`` オプションを有効にする必要があります。FSM タイプを選ぶには、menuconfig の ``ULP Coprocessor types`` で ``CONFIG_ULP_COPROC_TYPE_FSM`` を選択してください。ULP 用メモリを確保するには、``RTC slow memory reserved for coprocessor`` オプションを ULP のコードとデータを格納できる十分な大きさに設定してください。アプリケーションコンポーネントに複数の ULP プログラムがある場合、RTC メモリは最大のものを保持できるサイズにする必要があります。

各 ULP プログラムはバイナリ blob として ESP-IDF アプリケーションに埋め込まれます。アプリケーションは次のように参照してロードできます （ULP_APP_NAME を ``ulp_app_name`` と定義した場合）。

::

    extern const uint8_t bin_start[] asm("_binary_ulp_app_name_bin_start");
    extern const uint8_t bin_end[]   asm("_binary_ulp_app_name_bin_end");

    void start_ulp_program() {
        ESP_ERROR_CHECK( ulp_load_binary(
            0 // load address, set to 0 when using default linker scripts
            bin_start,
            (bin_end - bin_start) / sizeof(uint32_t)) );
    }

プログラムを RTC メモリにロードしたら、エントリポイントのアドレスを ``ulp_run`` に渡して起動します。

::

    ESP_ERROR_CHECK( ulp_run(&ulp_entry - RTC_SLOW_MEM) );

エントリポイントシンボルの宣言は、前述の ``${ULP_APP_NAME}.h`` から来ます。ULP FSM アプリケーションのアセンブリソースでは、このシンボルを ``.global`` とマークする必要があります。

::

            .global entry
    entry:
            // code starts here

.. only:: esp32

    ESP32 の ULP プログラムの流れ
    -----------------------------

    ESP32 の ULP コプロセッサはタイマーで起動します。タイマーは :cpp:func:`ulp_run` 呼び出し後に開始されます。タイマーは RTC_SLOW_CLK ティック数をカウントします （既定では内部 150 kHz RC 発振器）。ティック数は ``SENS_ULP_CP_SLEEP_CYCx_REG`` レジスタ （x = 0..4） で設定します。初めて ULP を起動するときは ``SENS_ULP_CP_SLEEP_CYC0_REG`` でティック数を設定します。その後 ULP プログラムは ``sleep`` 命令で別の ``SENS_ULP_CP_SLEEP_CYCx_REG`` を選べます。

    アプリケーションは ``ulp_set_wakeup_period`` で ULP タイマー周期 （SENS_ULP_CP_SLEEP_CYCx_REG、x = 0..4） を設定できます。

    選ばれた ``SENS_ULP_CP_SLEEP_CYCx_REG`` に設定したティック数だけカウントすると、ULP コプロセッサが起動し、:cpp:func:`ulp_run` で設定したエントリポイントからプログラムを実行します。

    プログラムは ``halt`` 命令または不正命令に遭遇するまで実行されます。停止すると ULP コプロセッサは電源を切り、タイマーが再び開始されます。

    タイマーを無効にする （実質的に ULP プログラムの再実行を防ぐ） には、``RTC_CNTL_STATE0_REG`` の ``RTC_CNTL_ULP_CP_SLP_TIMER_EN`` ビットをクリアします。ULP コードとメインプログラムの両方から行えます。


.. only:: esp32s2 or esp32s3

    {IDF_TARGET_NAME} の ULP プログラムの流れ
    -----------------------------------------

    {IDF_TARGET_NAME} の ULP コプロセッサはタイマーで起動します。タイマーは :cpp:func:`ulp_run` 呼び出し後に開始されます。タイマーは RTC_SLOW_CLK ティック数をカウントします （既定では内部 90 kHz RC 発振器）。ティック数は ``RTC_CNTL_ULP_CP_TIMER_1_REG`` で設定します。

    アプリケーションは :cpp:func:`ulp_set_wakeup_period` で ULP タイマー周期を設定できます。

    ``RTC_CNTL_ULP_CP_TIMER_1_REG`` に設定したティック数だけカウントすると、ULP コプロセッサが起動し、:cpp:func:`ulp_run` で設定したエントリポイントからプログラムを実行します。

    プログラムは ``halt`` 命令または不正命令に遭遇するまで実行されます。停止すると ULP コプロセッサは電源を切り、タイマーが再び開始されます。

    タイマーを無効にするには、``RTC_CNTL_ULP_CP_TIMER_REG`` の ``RTC_CNTL_ULP_CP_SLP_TIMER_EN`` ビットをクリアします。ULP コードとメインプログラムの両方から行えます。

アプリケーション例
------------------

* :example:`system/ulp/ulp_fsm/ulp` は、メイン CPU が他のコードを実行しているかディープスリープ中に、ULP FSM コプロセッサで IO のパルスをカウントし、ウェイクアップ時にパルス数を NVS に保存する方法を示します。

.. only:: esp32 or esp32s3

    * :example:`system/ulp/ulp_fsm/ulp_adc` は、ディープスリープ中に ULP FSM コプロセッサで特定 ADC チャネルの入力電圧を定期的に測定し、設定したしきい値と比較し、電圧が範囲外ならシステムをウェイクアップする方法を示します。

.. only:: esp32s2 or esp32s3

    * :example:`system/ulp/ulp_fsm_riscv_combined/counter` は、同一アプリケーション内で ULP FSM と ULP RISC-V コプロセッサを順に使い、FSM で 0 から 100、RISC-V で 100 から 500 までカウントし、カウント完了まで HP コアをスリープさせる方法を示します。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ulp-fsm.html>`_

.. _binutils-esp32ulp toolchain: https://github.com/espressif/binutils-gdb
.. _binutils-esp32ulp ツールチェーン: https://github.com/espressif/binutils-gdb
