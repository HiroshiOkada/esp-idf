ULP RISC-V コプロセッサのプログラミング
=======================================

:link_to_translation:`en:[English]`

ULP RISC-V コプロセッサは {IDF_TARGET_NAME} に搭載される ULP の一種です。ULP FSM と同様、メイン CPU が低消費電力モードの間にセンサー読み取りなどのタスクを実行できます。ULP FSM と ULP RISC-V の主な違いは、後者が標準 GNU ツールで C からプログラムできることです。ULP RISC-V コプロセッサは ``RTC_SLOW_MEM`` メモリ領域、および ``RTC_CNTL``、``RTC_IO``、``SARADC`` 周辺機器のレジスタにアクセスできます。RISC-V プロセッサは 32 ビット固定小数点マシンです。命令セットは RV32IMC に基づき、ハードウェア乗除算と圧縮命令を含みます。

ULP RISC-V ツールチェーンのインストール
-----------------------------------------

ULP RISC-V コプロセッサのコードは C で記述します （アセンブリも可能）。GCC ベースの RISC-V ツールチェーンでコンパイルします。

:doc:`はじめに <../../../get-started/index>` に従って CMake ビルドシステム付きの ESP-IDF を既にセットアップ済みであれば、ツールチェーンはインストール済みです。

.. note::

    ESP-IDF の以前のバージョンでは、RISC-V ツールチェーンのプレフィックスが異なり、``riscv-none-embed-gcc`` でした。

ULP RISC-V 向けコードのコンパイル
----------------------------------

ULP RISC-V コードは ESP-IDF プロジェクトと一緒に別バイナリとしてコンパイルされ、自動的にメインプロジェクトのバイナリに埋め込まれます。方法は 2 つあります。

``ulp_embed_binary`` の使用
^^^^^^^^^^^^^^^^^^^^^^^^^^^

1. C またはアセンブリ （``.S`` 拡張子） で書いた ULP RISC-V コードを、コンポーネント内の専用ディレクトリ、例えば ``ulp/`` に置きます。

2. コンポーネントの ``CMakeLists.txt`` で登録したあと、``ulp_embed_binary`` を呼び出します。例は次のとおりです。

.. code-block:: cmake

    idf_component_register()

    set(ulp_app_name ulp_${COMPONENT_NAME})
    set(ulp_sources "ulp/ulp_c_source_file.c" "ulp/ulp_assembly_source_file.S")
    set(ulp_exp_dep_srcs "ulp_c_source_file.c")

    ulp_embed_binary(${ulp_app_name} "${ulp_sources}" "${ulp_exp_dep_srcs}" TYPE riscv)

``ulp_embed_binary`` の第 1 引数は ULP バイナリ名です。ここで指定した名前は ELF、マップ、ヘッダー、リンカーエクスポートなど他の生成物でも使われます。第 2 引数は ULP ソースファイルです。第 3 引数は生成ヘッダーをインクルードするコンポーネントソースの一覧です。依存関係を正しくビルドし、これらのファイルより前にヘッダーが生成されるために必要です。第 4 引数 ``TYPE`` は省略可能ですが、menuconfig の ``ULP Coprocessor types`` で ``CONFIG_ULP_COPROC_TYPE_FSM`` と ``CONFIG_ULP_COPROC_TYPE_RISCV`` の両方が選ばれている場合は、RISC-V ツールチェーンでコンパイルするために ``TYPE riscv`` を指定する必要があります。ULP アプリケーション用の生成ヘッダーの考え方は下記を参照してください。

ULP コード内の変数には、生成ヘッダーで ``ulp_`` （既定値） がプレフィックスされます。

複数の ULP プログラムを埋め込む場合は、変数名の衝突を避けるためにカスタムプレフィックスを追加できます。

.. code-block:: cmake

    idf_component_register()

    set(ulp_app_name ulp_${COMPONENT_NAME})
    set(ulp_sources "ulp/ulp_c_source_file.c" "ulp/ulp_assembly_source_file.S")
    set(ulp_exp_dep_srcs "ulp_c_source_file.c")

    ulp_embed_binary(${ulp_app_name} "${ulp_sources}" "${ulp_exp_dep_srcs}" PREFIX "ULP::")

追加の PREFIX 引数は C スタイル （``ulp2_`` など） または C++ スタイル （``ULP::`` など） にできます。

カスタム CMake プロジェクトの使用
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ULP RISC-V 用にカスタム CMake プロジェクトを作ることもできます。ビルド過程をより細かく制御でき、通常の CMake プロジェクトと同様にコンパイルオプションの設定や外部ライブラリのリンクなどが可能です。

コンポーネントの ``CMakeLists.txt`` で ULP プロジェクトを外部プロジェクトとして追加します。

.. code-block:: cmake

    ulp_add_project("ULP_APP_NAME" "${CMAKE_SOURCE_DIR}/PATH_TO_DIR_WITH_ULP_PROJECT_FILE/")

ULP プロジェクトファイルと ``CMakeLists.txt`` を含むフォルダを、``ulp_add_project`` に渡したパスに作成します。``CMakeLists.txt`` は次のようになります。

.. code-block:: cmake

    cmake_minimum_required(VERSION 3.22)

    # Project/target name is passed from the main project to allow IDF to have a dependency on this target
    # as well as embed the binary into the main app
    project(${ULP_APP_NAME})
    add_executable(${ULP_APP_NAME} main.c)

    # Import the ULP project helper functions
    include(IDFULPProject)

    # Apply default compile options
    ulp_apply_default_options(${ULP_APP_NAME})

    # Apply default sources provided by the IDF ULP component
    ulp_apply_default_sources(${ULP_APP_NAME})

    # Add targets for building the binary, as well as the linkerscript which exports ULP shared variables to the main app
    ulp_add_build_binary_targets(${ULP_APP_NAME})

    # Everything below this line is optional and can be used to customize the build process

    # Create a custom library
    set(lib_path "${CMAKE_CURRENT_LIST_DIR}/lib")
    add_library(custom_lib STATIC "${lib_path}/lib_src.c")
    target_include_directories(custom_lib PUBLIC "${lib_path}/")

    # Link the library
    target_link_libraries(${ULP_APP_NAME} PRIVATE custom_lib)

    # Set custom compile flags
    target_compile_options(${ULP_APP_NAME} PRIVATE -msave-restore)

プロジェクトのビルド
^^^^^^^^^^^^^^^^^^^^

プロジェクトをコンパイルしてビルドする手順：

1. ``CONFIG_ULP_COPROC_ENABLED`` を有効にし、``CONFIG_ULP_COPROC_TYPE_RISCV`` を選択してください。``CONFIG_ULP_COPROC_RESERVE_MEM`` オプションは ULP 用の RTC メモリを確保します。ULP RISC-V のコードとデータの両方を格納できる十分な値に設定する必要があります。アプリケーションコンポーネントに複数の ULP プログラムがある場合、RTC メモリは最大のものを保持できるサイズにしてください。

2. 通常どおりアプリケーションをビルドします （例： ``idf.py app``）。

ビルド中、ULP プログラムは次の手順でビルドされます。

    1. **各ソースファイルを C コンパイラとアセンブラに通す。** 処理したソースに応じ、コンポーネントのビルドディレクトリに ``.obj.c`` または ``.obj.S`` が生成されます。

    2. **リンカスクリプトテンプレートを C プリプロセッサに通す。** テンプレートは ``components/ulp/subproject/components/ulp_riscv/ld`` にあります。

    3. **オブジェクトファイルを出力 ELF** （``ulp_app_name.elf``） **にリンクする。** この段階のマップファイル ``ulp_app_name.map`` はデバッグに役立ちます。

    4. **ELF をバイナリ** （``ulp_app_name.bin``） **にダンプする。** アプリケーションに埋め込めます。

    5. **``riscv32-esp-elf-nm`` で ELF 内のグローバルシンボル一覧** （``ulp_app_name.sym``） **を生成する。**

    6. **LD エクスポートスクリプトとヘッダー** ``ulp_app_name.ld`` **および** ``ulp_app_name.h`` **を作成する。** ``ulp_app_name.sym`` のシンボルを含みます。``esp32ulp_mapgen.py`` で行います。

    7. **生成バイナリをアプリケーションに埋め込むバイナリ一覧に追加する。**


.. _ulp-riscv-access-variables:

ULP RISC-V プログラム変数へのアクセス
---------------------------------------

ULP RISC-V プログラムで定義したグローバルシンボルはメインプログラム内で使えます。

例えば ULP RISC-V プログラムは ``measurement_count`` を定義し、ディープスリープからウェイクアップする前に行う ADC 計測回数を示せます。

.. code-block:: c

    volatile int measurement_count;

    int some_function()
    {
        //read the measurement count for later use.
        int temp = measurement_count;

        ...do something.
    }

メインプログラムは、ビルドシステムが ``${ULP_APP_NAME}.h`` と ``${ULP_APP_NAME}.ld`` を生成して ULP RISC-V のグローバルシンボルを定義することで、グローバル変数にアクセスできます。ULP RISC-V で定義された各グローバルシンボルはこれらのファイルに含まれ、``ulp_`` がプレフィックスされます。

ヘッダーファイルにはシンボル宣言があります。

.. code-block:: c

    extern uint32_t ulp_measurement_count;

すべてのシンボル （変数、関数）は ``uint32_t`` として宣言されます。配列は ``uint32_t [SIZE]`` です。関数ではシンボルのアドレスを取り、適切な型にキャストしてください。

メインプログラムから ULP RISC-V の変数にアクセスするには ``include`` で生成ヘッダーをインクルードします。通常の変数としてアクセスできます。

.. code-block:: c

    #include "ulp_app_name.h"

    void init_ulp_vars() {
        ulp_measurement_count = 64;
    }

.. note::

    - ULP RISC-V プログラムのグローバルスコープで宣言された変数は、バイナリの ``.bss`` または ``.data`` セクションにあります。ULP RISC-V バイナリのロードと実行時にこれらのセクションは初期化されます。初回の ULP RISC-V 実行前にメイン CPU 上のメインプログラムからこれらの変数にアクセスすると、未定義動作になる場合があります。

    - ``ulp_`` プレフィックスは既定値です。複数の ULP プログラムで名前衝突を避けるには、``ulp_embed_binary`` で使うプレフィックスを指定できます。

相互排他
^^^^^^^^

メインプログラムと ULP で共有する変数にアクセスするとき相互排他が必要なら、ULP RISC-V ロック API で実現できます。

 * :cpp:func:`ulp_riscv_lock_acquire`
 * :cpp:func:`ulp_riscv_lock_release`

ULP には相互排他を支援するハードウェア命令がないため、ロック API はソフトウェアアルゴリズム （`Peterson のアルゴリズム <https://en.wikipedia.org/wiki/Peterson%27s_algorithm>`_） で実現します。

ロックはメインプログラムの単一スレッドからだけ呼ぶことを想定しており、複数スレッドから同時に使っても相互排他は提供されません。

ULP RISC-V プログラムの起動
-----------------------------

ULP RISC-V プログラムを実行するには、メインアプリケーションが :cpp:func:`ulp_riscv_load_binary` で ULP プログラムを RTC メモリにロードし、:cpp:func:`ulp_riscv_run` で起動する必要があります。

ULP RISC-V を使うには menuconfig で ``CONFIG_ULP_COPROC_ENABLED`` と ``CONFIG_ULP_COPROC_TYPE_RISCV`` を有効にする必要があります。ULP 用メモリを確保するには、``RTC slow memory reserved for coprocessor`` オプションを ULP RISC-V のコードとデータを格納できる十分な大きさに設定してください。アプリケーションコンポーネントに複数の ULP プログラムがある場合、RTC メモリは最大のものを保持できるサイズにしてください。

各 ULP RISC-V プログラムはバイナリ blob として ESP-IDF アプリケーションに埋め込まれます。アプリケーションは次のように参照してロードできます （ULP_APP_NAME を ``ulp_app_name`` と定義した場合）。

.. code-block:: c

    extern const uint8_t bin_start[] asm("_binary_ulp_app_name_bin_start");
    extern const uint8_t bin_end[]   asm("_binary_ulp_app_name_bin_end");

    void start_ulp_program() {
        ESP_ERROR_CHECK( ulp_riscv_load_binary( bin_start,
            (bin_end - bin_start)) );
    }

プログラムを RTC メモリにロードしたら、:cpp:func:`ulp_riscv_run` で起動できます。

.. code-block:: c

    ESP_ERROR_CHECK( ulp_riscv_run() );

ULP RISC-V プログラムの流れ
---------------------------

{IDF_TARGET_RTC_CLK_FRE:default="150 kHz", esp32s2="90 kHz", esp32s3="136 kHz"}

ULP RISC-V コプロセッサはタイマーで起動します。タイマーは :cpp:func:`ulp_riscv_run` 呼び出し後に開始されます。タイマーは RTC_SLOW_CLK ティック数をカウントします （既定では内部 {IDF_TARGET_RTC_CLK_FRE} RC 発振器）。ティック数は ``RTC_CNTL_ULP_CP_TIMER_1_REG`` で設定します。ULP 起動時は ``RTC_CNTL_ULP_CP_TIMER_1_REG`` でティック数を設定します。

アプリケーションは :cpp:func:`ulp_set_wakeup_period` で ULP タイマー周期 （RTC_CNTL_ULP_CP_TIMER_1_REG） を設定できます。

``RTC_CNTL_ULP_CP_TIMER_1_REG`` に設定したティック数だけカウントすると、ULP RISC-V コプロセッサが起動し、:cpp:func:`ulp_riscv_run` で設定したエントリポイントからプログラムを実行します。

プログラムは、レジスタ ``RTC_CNTL_COCPU_CTRL_REG`` のフィールド ``RTC_CNTL_COCPU_DONE`` が書き込まれるか、不正なプロセッサ状態によるトラップが発生するまで実行されます。停止すると ULP RISC-V コプロセッサは電源を切り、タイマーが再開されます。

タイマーを無効にする （ULP プログラムの再実行を防ぐ） には、``RTC_CNTL_ULP_CP_TIMER_REG`` の ``RTC_CNTL_ULP_CP_SLP_TIMER_EN`` ビットをクリアしてください。ULP コードとメインプログラムの両方から行えます。

ULP RISC-V の周辺機器サポート
------------------------------

ULP RISC-V コプロセッサの能力を高めるため、低消費電力 （RTC） ドメインで動作する周辺機器にアクセスできます。メイン CPU がスリープ中、ULP RISC-V はこれらの周辺機器とやり取りでき、ウェイクアップ条件を満たすとメイン CPU をウェイクアップできます。次の周辺機器がサポートされています。

RTC I2C
^^^^^^^^

RTC I2C コントローラは RTC ドメインで I2C マスター機能を提供します。ULP RISC-V コプロセッサはこのコントローラで I2C スレーブの読み書きができます。RTC I2C を使うには、メインコアで ULP RISC-V コアを初期化してスリープに入る前に、:cpp:func:`ulp_riscv_i2c_master_init` を呼んでください。

RTC I2C コントローラを初期化したら、読み書きの前に :cpp:func:`ulp_riscv_i2c_master_set_slave_addr` で I2C スレーブアドレスを設定する必要があります。

.. note::

    RTC I2C 周辺機器は 2 種類の I2C トランザクションを発行します。

    - **READ**: [start] → デバイスアドレス書き込み → サブレジスタアドレス書き込み → [repeated start] → デバイスアドレス書き込み → N バイト読み取り → [stop]
    - **WRITE**: [start] → デバイスアドレス書き込み → サブレジスタアドレス書き込み → [repeated start] → デバイスアドレス書き込み → N バイト書き込み → [stop]

    どちらの場合もサブレジスタアドレスの送信が必須で、無効にできません。周辺機器は常にスレーブのサブレジスタアドレスを :cpp:func:`ulp_riscv_i2c_master_set_slave_reg_addr` で設定することを期待します。明示的に設定しない場合、``SENS_SAR_I2C_CTRL_REG[18:11]`` の値が以降のトランザクションのサブレジスタアドレスとして使われます。

    この挙動により RTC I2C 周辺機器は次と互換性がありません。

    - 読み書きトランザクションの前にサブレジスタアドレスの書き込みを期待しないデバイス。
    - 16 ビット以上のレジスタアドレスを必要とするデバイス （8 ビットアドレッシングのみサポート）。

.. note::

    メイン CPU と ULP RISC-V コアが RTC I2C 周辺機器に同時アクセスする際、ハードウェアによる原子性保護はありません。両コアが同時にアクセスしないよう注意してください。

RTC I2C ベースの ULP RISC-V プログラムが期待どおり動かない場合、次の基本チェックがデバッグに役立ちます。

 * SDA/SCL ピン選択の誤り：SDA は GPIO1 または GPIO3 のみ、SCL は GPIO0 または GPIO2 のみに設定できます。ピン設定が正しいか確認してください。

 * I2C タイミングパラメータの誤り：RTC I2C バスのタイミング設定は I2C 標準バス仕様に制限されます。標準仕様に違反するタイミングはエラーになります。詳細は `標準 I2C バス仕様 <https://en.wikipedia.org/wiki/I%C2%B2C>`_ を参照してください。

 * I2C スレーブがサブレジスタアドレスの設定を不要とする場合、RTC I2C と互換性がないことがあります。上記の注記を参照してください。

 * メイン CPU 実行時に RTC ドライバが ``Write Failed!`` または ``Read Failed!`` をログ出力する場合は、次を確認してください。

        * I2C スレーブが Espressif SoC の標準 I2C マスターで正しく動作するか。スレーブ本体の問題を除外できます。
        * RTC I2C 割り込みステータスログに ``TIMEOUT`` または ``ACK`` エラーがある場合、I2C デバイスが RTC I2C コントローラの ``START`` 条件に応答しなかった可能性があります。スレーブの配線や状態を確認してください。
        * RTC I2C 割り込みログにエラーがない場合、スレーブからのデータ受信がドライバより遅い可能性があります。RTC I2C コントローラには TX/RX FIFO がなく、割り込みステータスのポーリングによる 1 バイト単位の送受信に依存します。初期化時の SCL 低周期・高周期を調整して SCL を可能な限り高速にすると多少緩和できます。

* その他のデバッグ方法として、スリープを有効にせず、**ULP RISC-V コードが干渉しない** 状態で **メイン CPU だけ** で RTC I2C コントローラが動作することを確認してください。これが RTC I2C の基本構成です。ULP やスリープモードによる問題を除外できます。

ULP RISC-V の割り込み処理
--------------------------

ULP RISC-V コアは、特定の内部・外部イベントからの割り込み処理をサポートします。ULP RISC-V コアが処理できる割り込みソースは次のとおりです。

.. list-table:: ULP RISC-V 割り込みソース
    :widths: 10 5 5
    :header-rows: 1

    * - 割り込みソース
      - 種別
      - IRQ
    * - 内部タイマー割り込み
      - Internal
      - 0
    * - EBREAK、ECALL、不正命令
      - Internal
      - 1
    * - アンアラインメモリアクセス
      - Internal
      - 2
    * - RTC 周辺機器ソース
      - External
      - 31

割り込み処理は 32 ビットレジスタ Q0–Q3 とカスタム R 型命令で有効化します。詳細は *{IDF_TARGET_NAME} 技術リファレンスマニュアル* > *ULP Coprocessor* > *ULP-RISC-V* > *ULP-RISC-V Interrupts* [`PDF <{IDF_TARGET_TRM_EN_URL}>`__] を参照してください。

すべての割り込みは起動時にグローバルに有効です。割り込みが発生するとプロセッサは IRQ ベクタへジャンプします。IRQ ベクタはレジスタコンテキストの保存と、グローバル割り込みディスパッチャの呼び出しを行います。ULP RISC-V ドライバは *weak* な割り込みディスパッチャ :cpp:func:`_ulp_riscv_interrupt_handler` を実装し、すべての割り込みの中央処理点となります。このグローバルディスパッチャは :cpp:func:`ulp_riscv_intr_alloc` で割り当てた各ハンドラを呼び出します。

現時点では ULP RISC-V の割り込み処理は完全ではありません。内部割り込みソースのハンドリングは未サポートです。RTC 周辺機器ソースのうち、ソフトウェアトリガー割り込みと RTC IO トリガー割り込みの 2 つがサポートされています。ULP RISC-V はネストした割り込みをサポートしません。カスタム処理が必要な場合は、独自の :cpp:func:`_ulp_riscv_interrupt_handler` を定義して既定のグローバルディスパッチャを上書きできます。

ULP RISC-V プログラムのデバッグ
--------------------------------

ULP RISC-V をプログラムするとき、期待どおり動かない原因を特定するのは難しい場合があります。コアが単純なため、JTAG や ``printf`` などの標準的なデバッグ手段は使えません。

参考として、次の方法が役立つ場合があります。

 * 共有変数でプログラム状態を共有する：:ref:`ulp-riscv-access-variables` で述べたように、メイン CPU と ULP コアは RTC メモリ上のグローバル変数に容易にアクセスできます。ULP から状態を書き、メイン CPU から読むことで ULP 側の動きを把握できます。欠点はメイン CPU を起きさせる必要があることで、常に可能とは限りません。メイン CPU を起きたままにすると、電源ドメインが切られたときだけ起きる問題が隠れる場合もあります。

 * ビットバンク UART ドライバで出力する：ULP RISC-V コンポーネントには低速度のビットバンク UART TX ドライバがあり、メイン CPU の状態に依存せず情報を出力できます。使い方は :example:`system/ulp/ulp_riscv/uart_print` を参照してください。

 * トラップ信号：ULP RISC-V には不正命令など特定条件下で発火するハードウェアトラップがあり、ウェイクアップ原因 :cpp:enumerator:`ESP_SLEEP_WAKEUP_COCPU_TRAP_TRIG` でメイン CPU をウェイクアップします。

アプリケーション例
------------------

* :example:`system/ulp/ulp_riscv/gpio` は、ULP RISC-V コプロセッサで GPIO ピンを監視し、状態が変わったらメイン CPU をウェイクアップする方法を示します。

* :example:`system/ulp/ulp_riscv/uart_print` は、開発ボード上の ULP RISC-V コプロセッサが UART TX ラインをビットバンクし、メイン CPU がディープスリープ中でも ULP RISC-V から直接ログ出力できる方法を示します。

.. only:: esp32s2

    * :example:`system/ulp/ulp_riscv/ds18b20_onewire` は、ULP RISC-V コプロセッサで 1-Wire 経由の DS18B20 から温度を読み、設定上限を超えたらディープスリープからメイン CPU をウェイクアップする方法を示します。

* :example:`system/ulp/ulp_riscv/i2c` は、ディープスリープ中に ULP RISC-V コプロセッサから RTC I2C を使い、BMP180 の温度・気圧を周期的に測定し、しきい値を超えたらメイン CPU をウェイクアップする方法を示します。

* :example:`system/ulp/ulp_riscv/interrupts` は、ULP RISC-V コプロセッサがソフトウェアおよび RTC IO トリガー割り込みを登録・処理し、ソフトウェア割り込みをカウントし、しきい値到達またはボタン押下でディープスリープからメインプロセッサをウェイクアップする方法を示します。

* :example:`system/ulp/ulp_riscv/adc` は、ULP RISC-V コプロセッサで入力電圧を定期的に測定し、しきい値を超えたらディープスリープからシステムをウェイクアップする方法を示します。

* :example:`system/ulp/ulp_riscv/gpio_interrupt` は、ULP RISC-V コプロセッサが RTC IO 割り込みでウェイクアップし、GPIO0 を入力として使い、コプロセッサの設定と実行後にウェイクアップピンが Low になるまでディープスリープに入る方法を示します。

* :example:`system/ulp/ulp_riscv/touch` は、ULP RISC-V コプロセッサでタッチパッドセンサーを周期的にスキャン・読み取り、タッチパッドがアクティブになったらメイン CPU をウェイクアップする方法を示します。

.. only:: esp32s2 or esp32s3

    * :example:`system/ulp/ulp_fsm_riscv_combined/counter` は、同一アプリケーション内で ULP FSM と ULP RISC-V を順に使い、FSM で 0 から 100、RISC-V で 100 から 500 までカウントし、完了まで HP コアをスリープさせる方法を示します。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ulp-risc-v.html>`_
