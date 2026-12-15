ULP LP Core コプロセッサのプログラミング
========================================

:link_to_translation:`en:[English]`

ULP LP core（Low-power core）コプロセッサは {IDF_TARGET_NAME} に搭載される ULP の一種です。超低消費電力でありながら、メイン CPU が低消費電力モードの間も電源を入れたままにできます。これにより LP core コプロセッサは、メイン CPU がスリープ中に GPIO やセンサー読み取りなどのタスクを処理でき、システム全体の消費電力を大きく削減できます。

ULP LP core コプロセッサの主な機能は次のとおりです。

* 乗除算（M）、アトミック（A）、圧縮（C）拡張を備えた RV32I（32 ビット RISC-V ISA）プロセッサ。
* 割り込みコントローラ。
* JTAG による外部デバッグをサポートするデバッグモジュール。
* システム全体がアクティブなとき、High-power（HP）SRAM とすべての周辺機器にアクセス可能。
* HP システムがスリープ中、Low-power（LP）SRAM と LP 周辺機器にアクセス可能。

.. only:: SOC_LP_CORE_HAS_PMP

    サポート対象では、LP core に RISC-V Physical Memory Protection（PMP）があります。``CONFIG_ULP_LP_CORE_MEMPROT`` を有効にすると、LP core 起動時に deny-by-default レイアウトが適用されます。LP RAM は実行可能領域（コードと読み取り専用データ）と読み書き可能領域（書き込み可能データ、スタック、共有メモリ）に分割され、LP 周辺機器のアドレス空間は読み書き可能です。``CONFIG_ULP_HP_UART_CONSOLE_PRINT`` 使用時は HP UART MMIO を覆うオプション領域があります。``CONFIG_ULP_COPROC_RUN_FROM_HP_MEM`` と同時には使えません。許可領域外のアドレスは load、store、または命令アクセスフォルトを引き起こします。

ULP LP Core 向けコードのコンパイル
----------------------------------

ULP LP core のコードは ESP-IDF プロジェクトと一緒に別バイナリとしてコンパイルされ、自動的にメインプロジェクトのバイナリに埋め込まれます。方法は 2 つあります。

``ulp_embed_binary`` の使用
~~~~~~~~~~~~~~~~~~~~~~~~~~~

1. C またはアセンブリ（``.S`` 拡張子）で書いた ULP LP core コードを、コンポーネント内の専用ディレクトリ（例: ``ulp/``）に置きます。

2. ``CMakeLists.txt`` でコンポーネントを登録したあと、``ulp_embed_binary`` 関数を呼び出します。例は次のとおりです。

.. code-block:: cmake

    idf_component_register()

    set(ulp_app_name ulp_${COMPONENT_NAME})
    set(ulp_sources "ulp/ulp_c_source_file.c" "ulp/ulp_assembly_source_file.S")
    set(ulp_exp_dep_srcs "ulp_c_source_file.c")

    ulp_embed_binary(${ulp_app_name} "${ulp_sources}" "${ulp_exp_dep_srcs}")

``ulp_embed_binary`` の第 1 引数は ULP バイナリ名です。ここで指定した名前は ELF、マップ、ヘッダー、リンカーエクスポートなど他の生成物でも使われます。第 2 引数は ULP ソースファイルです。第 3 引数は、生成されるヘッダーをインクルードするコンポーネントソースファイルの一覧です。依存関係を正しくビルドし、これらのファイルより前にヘッダーが生成されるために必要です。ULP アプリケーション用の生成ヘッダーの考え方は下記を参照してください。

ULP コード内の変数には、生成ヘッダーで ``ulp_`` （既定値）がプレフィックスされます。

複数の ULP プログラムを埋め込む場合は、変数名の衝突を避けるためにカスタムプレフィックスを追加できます。

.. code-block:: cmake

    idf_component_register()

    set(ulp_app_name ulp_${COMPONENT_NAME})
    set(ulp_sources "ulp/ulp_c_source_file.c" "ulp/ulp_assembly_source_file.S")
    set(ulp_exp_dep_srcs "ulp_c_source_file.c")

    ulp_embed_binary(${ulp_app_name} "${ulp_sources}" "${ulp_exp_dep_srcs}" PREFIX "ULP::")

追加の PREFIX 引数は C スタイル（``ulp2_`` など）または C++ スタイル（``ULP::`` など）にできます。

カスタム CMake プロジェクトの使用
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

LP core 用にカスタム CMake プロジェクトを作ることもできます。ビルド過程をより細かく制御でき、通常の CMake プロジェクトと同様にコンパイルオプションの設定や外部ライブラリのリンクなどが可能です。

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
~~~~~~~~~~~~~~~~~~~~

プロジェクトをコンパイル・ビルドする手順は次のとおりです。

1. ``CONFIG_ULP_COPROC_ENABLED`` を有効にし、``CONFIG_ULP_COPROC_TYPE_LP_CORE`` を選択します。``CONFIG_ULP_COPROC_RESERVE_MEM`` は ULP 用に RTC メモリを予約し、ULP LP core のコードとデータの両方を格納できる十分な値に設定する必要があります。アプリケーションコンポーネントに複数の ULP プログラムがある場合、RTC メモリサイズは最大のものを収容できる必要があります。

2. 通常どおりアプリケーションをビルドします（例: ``idf.py app``）。

ビルド中、ULP プログラムは次の手順で構築されます。

    1. **各ソースファイルを C コンパイラとアセンブラに通す。** このステップで、処理したソースに応じてコンポーネントビルドディレクトリに ``.obj.c`` または ``.obj.S`` オブジェクトファイルが生成されます。

    2. ** リンカースクリプトテンプレートを C プリプロセッサに通す。** テンプレートは ``components/ulp/subproject/components/lp_core/ld`` にあります。

    3. ** オブジェクトファイルを出力 ELF ファイル** （``ulp_app_name.elf``）**にリンクする。** この段階で生成されるマップファイル ``ulp_app_name.map`` はデバッグに役立ちます。

    4. **ELF の内容をバイナリ** （``ulp_app_name.bin``）**にダンプし** 、アプリケーションに埋め込めるようにする。

    5. ``riscv32-esp-elf-nm`` で ELF 内のグローバルシンボル一覧（``ulp_app_name.sym``）**を生成する。**

    6. ``ulp_app_name.sym`` のシンボルを含む LD エクスポートスクリプトとヘッダー ``ulp_app_name.ld`` および ``ulp_app_name.h`` ** を作成する。** ``esp32ulp_mapgen.py`` ユーティリティで行います。

    7. ** 生成バイナリを、アプリケーションに埋め込むバイナリ一覧に追加する。**


.. _ulp-lp-core-access-variables:

ULP LP Core プログラム変数へのアクセス
--------------------------------------

ULP LP core プログラムで定義したグローバルシンボルはメインプログラム内で使用できます。

例えば ULP LP core プログラムは ``measurement_count`` 変数を定義し、ディープスリープからチップをウェイクアップする前に必要な GPIO 測定回数を表せます。

.. code-block:: c

    volatile int measurement_count;

    int some_function()
    {
        //read the measurement count for later use.
        int temp = measurement_count;

        ...do something.
    }

ビルドシステムが ``${ULP_APP_NAME}.h`` と ``${ULP_APP_NAME}.ld`` を生成し、ULP LP core プログラム内のグローバルシンボルを定義するため、メインプログラムから ULP LP core のグローバル変数にアクセスできます。ULP LP core プログラムで定義した各グローバルシンボルはこれらのファイルに含まれ、``ulp_`` がプレフィックスされます。

ヘッダーファイルにはシンボルの宣言があります。

.. code-block:: c

    extern uint32_t ulp_measurement_count;

すべてのシンボル（変数、関数）は ``uint32_t`` として宣言されます。配列は ``uint32_t [SIZE]`` です。関数の場合はシンボルのアドレスを取り、適切な型にキャストしてください。

メインプログラムから ULP LP core の変数にアクセスするには、生成ヘッダーを ``include`` でインクルードします。ULP LP core の変数を通常の変数のように扱えます。

.. code-block:: c

    #include "ulp_app_name.h"

    void init_ulp_vars() {
        ulp_measurement_count = 64;
    }

.. note::

    - LP core プログラムのグローバルスコープで宣言した変数は、バイナリの ``.bss`` または ``.data`` セクションに置かれます。これらのセクションは LP core バイナリの読み込みと実行時に初期化されます。初回の LP core 実行前に HP-Core 上のメインプログラムからこれらの変数にアクセスすると未定義動作になることがあります。

    - ``ulp_`` プレフィックスは既定値です。複数 ULP プログラムの名前衝突を避けるため、``ulp_embed_binary`` で使用するプレフィックスを指定できます。


ULP LP Core プログラムの起動
----------------------------

ULP LP core プログラムを実行するには、メインアプリケーションが :cpp:func:`ulp_lp_core_load_binary` で ULP プログラムを RTC メモリに読み込み、:cpp:func:`ulp_lp_core_run` で起動する必要があります。

各 ULP LP core プログラムはバイナリ blob として ESP-IDF アプリケーションに埋め込まれます。アプリケーションは次のように blob を参照して読み込めます（ULP_APP_NAME が ``ulp_app_name`` と定義されている場合）。

.. code-block:: c

    extern const uint8_t bin_start[] asm("_binary_ulp_app_name_bin_start");
    extern const uint8_t bin_end[]   asm("_binary_ulp_app_name_bin_end");

    void start_ulp_program() {
        ESP_ERROR_CHECK( ulp_lp_core_load_binary( bin_start,
            (bin_end - bin_start)) );
    }

プログラムが LP メモリに読み込まれたら、:cpp:func:`ulp_lp_core_run` を呼んで設定と起動を行います。

.. code-block:: c

    ulp_lp_core_cfg_t cfg = {
        .wakeup_source = ULP_LP_CORE_WAKEUP_SOURCE_LP_TIMER, // LP core will be woken up periodically by LP timer
        .lp_timer_sleep_duration_us = 10000,
    };

    ESP_ERROR_CHECK( ulp_lp_core_run(&cfg) );

HP メモリから LP Core を実行
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

``CONFIG_ULP_COPROC_RUN_FROM_HP_MEM`` を有効にすると、LP core アプリケーションの大部分を LP RAM ではなく予約 HP SRAM に配置できます。LP RAM に収まらない大きなアプリケーション向けで、LP リセットとハンドラコードは LP メモリに残せます。

このオプション有効時、``CONFIG_ULP_COPROC_RESERVE_HP_MEM_BYTES`` が HP SRAM 先頭付近に LP core バイナリ用のウィンドウを予約します。:cpp:func:`ulp_lp_core_load_binary` 実行中、LP メモリセグメントは予約 LP 領域に読み込まれ、HP メモリウィンドウにマップされたデータ・コードセグメントは予約 HP SRAM 領域にコピーされます。

重要な制限として、ディープスリープ中は HP SRAM が電源オフになるため LP core は動作を継続できません。HP システムに電源が入っている間だけ LP core を動かす場合にこのモードを使い、ディープスリープ用途では既定の LP メモリのみモードを維持してください。

``CONFIG_ULP_LP_CORE_MEMPROT`` はこの HP メモリモードと同時には有効にできません。

ULP LP Core プログラムの流れ
----------------------------

ULP LP core コプロセッサの起動方法は :cpp:type:`ulp_lp_core_cfg_t` で選んだウェイクアップ源によります。最も一般的な用途は、ULP が周期的にウェイクアップし、測定を行ったあとメイン CPU を起こすか再びスリープに戻ることです。

ULP のウェイクアップ源は次のとおりです。
    * :c:macro:`ULP_LP_CORE_WAKEUP_SOURCE_HP_CPU` - HP CPU により LP core をウェイクアップできます。
    * :c:macro:`ULP_LP_CORE_WAKEUP_SOURCE_LP_TIMER` - LP タイマーにより LP core をウェイクアップできます。
    * :c:macro:`ULP_LP_CORE_WAKEUP_SOURCE_ETM` - ETM イベントにより LP core をウェイクアップできます。
    * :c:macro:`ULP_LP_CORE_WAKEUP_SOURCE_LP_IO` - LP IO レベル変化により LP core をウェイクアップできます。
    * :c:macro:`ULP_LP_CORE_WAKEUP_SOURCE_LP_UART` - LP UART がモードに応じたウェイクアップデータを受信したとき LP core をウェイクアップできます。

ULP がウェイクアップすると、次の手順をたどります。

.. list::

    :CONFIG_ESP_ROM_HAS_LP_ROM: #. :cpp:member:`ulp_lp_core_cfg_t::skip_lp_rom_boot` が指定されていない限り、ROM 起動コードを実行し LP RAM のエントリポイントへジャンプします。ROM 起動コードは LP UART を初期化し、ブートメッセージを出力します。
    #. 割り込みなどシステム機能を初期化
    #. ユーザーコード ``main()`` を呼び出し
    #. ``main()`` から戻る
    #. ``lp_timer_sleep_duration_us`` が指定されていれば、次のウェイクアップアラームを設定
    #. :cpp:func:`ulp_lp_core_halt` を呼び出し


ULP LP Core 周辺機器サポート
----------------------------

ULP LP core コプロセッサの能力を高めるため、低消費電力ドメインで動作する周辺機器にアクセスできます。メイン CPU がスリープ中でもこれらの周辺機器とやり取りでき、ウェイクアップ条件を満たせばメイン CPU を起こせます。サポートする周辺機器は次のとおりです。

.. list::

    * LP IO
    :SOC_LP_CORE_SUPPORT_I2C: * LP I2C
    :SOC_ULP_LP_UART_SUPPORTED: * LP UART
    :SOC_LP_SPI_SUPPORTED: * LP SPI
    :SOC_LP_MAILBOX_SUPPORTED: * LP Mailbox

.. only:: CONFIG_ESP_ROM_HAS_LP_ROM

    ULP LP Core ROM
    ---------------

    ULP LP core ROM は LP-ROM にある小さなプリビルトコードで、変更できません。メイン CPU が実行するブートローダ ROM コードと同様、ULP LP core コプロセッサ起動時に実行されます。ROM コードは ULP LP core コプロセッサを初期化し、ユーザープログラムへジャンプします。LP UART が初期化されていればブートメッセージも出力します。

    :cpp:member:`ulp_lp_core_cfg_t::skip_lp_rom_boot` が true のとき ROM コードは実行されません。ULP をできるだけ早くウェイクアップさせたいときに有用で、初期化と出力のオーバーヘッドを避けられます。

    上記の起動コードに加え、ROM コードは次の関数とインターフェースも提供します。

    * :component_file:`ROM.ld Interface <esp_rom/{IDF_TARGET_PATH_NAME}/ld/{IDF_TARGET_PATH_NAME}lp.rom.ld>`
    * :component_file:`newlib.ld Interface <esp_rom/{IDF_TARGET_PATH_NAME}/ld/{IDF_TARGET_PATH_NAME}lp.rom.newlib.ld>`

    これらの関数は LP-ROM に常に存在するため、プログラムで使うと ULP アプリケーションの RAM 使用量を減らせます。


ULP LP Core 割り込み
--------------------

LP core コプロセッサは様々な源からの割り込みを処理するよう設定できます。例として LP IO の Low/High や LP タイマー割り込みがあります。割り込みハンドラーを登録するには、IDF が提供する weak ハンドラーのいずれかをオーバーライドします。ハンドラーの一覧は :component_file:`ulp_lp_core_interrupts.h <ulp/subproject/components/lp_core/include/ulp_lp_core_interrupts.h>` にあります。特定ターゲットで利用できる割り込みの詳細は **{IDF_TARGET_NAME} Technical Reference Manual** [`PDF <{IDF_TARGET_TRM_EN_URL}#ulp>`__] を参照してください。

例えば LP IO 割り込みのハンドラーをオーバーライドするには、ULP LP core コードで次の関数を定義します。

.. code-block:: c

    void LP_CORE_ISR_ATTR ulp_lp_core_lp_io_intr_handler(void)
    {
        // Handle the interrupt and clear the interrupt source
    }

:c:macro:`LP_CORE_ISR_ATTR` は割り込みハンドラー関数を定義するマクロです。割り込みハンドラー呼び出し時にレジスタが正しく保存・復元されることを保証します。

処理したい割り込み源の割り込み関連レジスタを設定するほか、LP core 割り込みコントローラで割り込みをグローバルに有効にする必要があります。:cpp:func:`ulp_lp_core_intr_enable` で行えます。

ULP LP Core クロック設定
------------------------

{IDF_TARGET_XTAL_FREQ:default="Not updated", esp32c5="48 MHz", esp32p4="40 MHz", esp32s31="40 MHz"}

ULP LP Core のクロック源はシステムクロック ``LP_FAST_CLK`` に基づきます。詳細は `TRM <{IDF_TARGET_TRM_EN_URL}>`__ > ``Reset and Clock`` を参照してください。

.. only:: SOC_CLK_LP_FAST_SUPPORT_XTAL

    {IDF_TARGET_NAME} では ``LP_FAST_CLK`` が外部 {IDF_TARGET_XTAL_FREQ} クリスタル（XTAL）をクロック源として使えます。既定の ``RTC_FAST_CLOCK`` （およそ 20 MHz）より高い周波数で ULP LP Core を動かせます。ただしトレードオフがあります。通常このクロックはスリープ中に電源を切って消費電力を抑えますが、XTAL を源に選ぶとスリープ中も電源が入ったままになり、消費電力は増えます。HP Core がアクティブな間だけ LP Core をコプロセッサとして使う予定なら、XTAL を選ぶと LP Core の性能と周波数安定性を高められます。

    この機能を有効にするには、``CONFIG_RTC_FAST_CLK_SRC`` を ``CONFIG_RTC_FAST_CLK_SRC_XTAL`` に設定します。


ULP LP Core アプリケーションのデバッグ
--------------------------------------

LP core をプログラミングするとき、期待どおりに動かない理由を突き止めるのが難しいことがあります。LP core プログラムのデバッグに役立つ戦略をいくつか示します。

.. only:: SOC_ULP_LP_UART_SUPPORTED

    * LP UART で出力: LP core は LP UART ペリフェラルにアクセスでき、メイン CPU のスリープ状態に関係なく情報を出力できます。ドライバーの使い方の例は :example:`system/ulp/lp_core/lp_uart/lp_uart_print` を参照してください。

* ``CONFIG_ULP_HP_UART_CONSOLE_PRINT`` で :cpp:func:`lp_core_printf` を HP-Core コンソール UART にルーティングします。接続済みの HP-Core コンソール UART に LP core の情報を簡単に出力できます。この方法の欠点はメイン CPU が起きている必要があることと、LP と HP コア間に同期がないため出力が交錯する可能性があることです。

* 共有変数でプログラム状態を共有: :ref:`ulp-lp-core-access-variables` で説明したように、メイン CPU と ULP core は RTC メモリ内のグローバル変数に容易にアクセスできます。ULP からその変数に状態を書き、メイン CPU から読むと ULP core 上で何が起きているか把握しやすくなります。この方法の欠点はメイン CPU が起きている必要があることです。常にそうとは限りません。メイン CPU を起きたままにすると、特定の電源ドメインがオフのときだけ現れる問題を隠してしまう場合もあります。

.. only:: SOC_ULP_LP_UART_SUPPORTED

    * Panic ハンドラー: LP core には例外検出時に LP UART で LP core レジスタ状態をダンプできる panic ハンドラーがあります。panic ハンドラーを有効にするには ``CONFIG_ULP_PANIC_OUTPUT_ENABLE`` オプションを ``y`` に設定します。LP core アプリケーションの LP-RAM 使用量を減らすため無効のままにできます。panic ダンプからバックトレースを復元するには ``idf.py monitor`` を使えます。

.. warning::

    1 つのプロジェクトで複数の ULP アプリケーションを使うと、バックトレースのデコードが正しく動かないことがあります。その場合は正しい ULP ELF ファイルを指定して esp-idf-monitor_ ツールを直接使うことを推奨します。

    .. code-block:: bash

        python -m esp_idf_monitor --toolchain-prefix riscv32-esp-elf- --target {IDF_TARGET_PATH_NAME} --decode-panic backtrace PATH_TO_ULP_ELF_FILE


GDB と OpenOCD による ULP LP Core アプリケーションのデバッグ
-------------------------------------------------------------

HP コアと同様に GDB と OpenOCD で LP core 上のコードをデバッグできますが、特有の点と制限があります。

デバッグセッション
~~~~~~~~~~~~~~~~~~

LP core デバッグ用の専用設定ファイルで OpenOCD を起動し、専用の ``gdbinit`` ファイルで GDB を起動します。

.. code-block:: bash

    openocd -f board/{IDF_TARGET_PATH_NAME}-lpcore-builtin.cfg
    riscv32-esp-elf-gdb -x gdbinit <path to main program ELF>

以下はインラインコメント付きの ``gdbinit`` の内容です。詳細は次の節を参照してください。

.. code-block:: bash

    # connect to target
    target extended-remote :3333
    # reset chip
    mon reset halt
    maintenance flush register-cache
    # add symbols and debugging info for ULP program
    add-symbol <path to ULP program ELF>
    # temporary HW breakpoint to setup breakpoints
    # if you need more than HW supports
    thb main
    commands
    # set breakpoints here
    # At this moment ULP program is loaded into RAM and when there are
    # no free HW breakpoints slots available GDB will set SW ones
    b func1
    b func2
    b func3
    # resume execution
    c
    end
    # start main program after reset
    c

LP Core デバッグの要点
~~~~~~~~~~~~~~~~~~~~~~

.. list::

    #. デバッグを容易にするため、ULP アプリの ``CMakeLists.txt`` に ``-O0`` コンパイルオプションを追加する必要がある場合があります。方法は :example:`system/ulp/lp_core/debugging/` を参照してください。
    :not esp32p4 and not esp32s31: #. LP core がサポートする HW 例外は限定的なため、例えばアドレス `0x0` への書き込みは HP core 上のコードのように panic を起こしません。LP core アプリケーションで undefined behavior sanitizer を有効にするとある程度は克服でき、`ubsan` が一部のエラーを検出するのに役立ちます。ただしコードサイズが大きく増え、アプリケーションが RTC RAM に収まらなくなることがあります。ULP アプリで `ubsan` を有効にするには ``CMakeLists.txt`` に ``-fsanitize=undefined -fno-sanitize=shift-base`` を追加します。方法は :example:`system/ulp/lp_core/debugging/` を参照してください。
    #. LP core 上のプログラムをデバッグするには、デバッグ情報とシンボルを GDB に読み込む必要があります。GDB コマンドラインまたは ``gdbinit`` で行えます。上記の節を参照してください。
    #. 起動時に LP core アプリケーションは RAM に読み込まれるため、その前に設定した SW ブレークポイントはすべて上書きされます。LP core アプリケーションのブレークポイントを設定する最適なタイミングは、LP core プログラムが `main` 関数に到達したときです。
    #. IDE を使う場合、上記 ``gdbinit`` に示すブレークポイントアクションやコマンドの設定に対応していないことがあります。その場合はデバッグセッション開始前にすべてのブレークポイントをプリセットし、``main`` 以外は無効にします。プログラムが ``main`` で停止したら残りのブレークポイントを有効にし、手動で実行を再開してください。

制限事項
~~~~~~~~

#. 現在、HP または LP コアのいずれかがスリープモードに入るとデバッグはサポートされません。利用できるデバッグシナリオが制限されます。
#. LP core デバッグ時は OpenOCD の FreeRTOS サポートが無効になるため、システム上のタスクは見えません。代わりに HP と LP コアを表す複数のスレッドが表示されます。

.. code-block:: bash

    (gdb) info thread
        Id   Target Id                                                          Frame
        1    Thread 1 "{IDF_TARGET_PATH_NAME}.cpu0" (Name: {IDF_TARGET_PATH_NAME}.cpu0, state: debug-request) 0x40803772 in esp_cpu_wait_for_intr ()
            at /home/user/projects/esp/esp-idf/components/esp_hw_support/cpu.c:64
      * 2    Thread 2 "{IDF_TARGET_PATH_NAME}.cpu1" (Name: {IDF_TARGET_PATH_NAME}.cpu1, state: breakpoint)    do_things (max=1000000000)
            at /home/user/projects/esp/esp-idf/examples/system/ulp/lp_core/debugging/main/lp_core/main.c:21

#. GDB で HW ブレークポイントを設定すると両コアに設定されるため、利用可能な HW ブレークポイント数は LP core がサポートする数（{IDF_TARGET_NAME} では {IDF_TARGET_SOC_CPU_BREAKPOINTS_NUM}）に制限されます。
#. OpenOCD のフラッシュサポートは無効です。LP core アプリケーションは完全に RAM から実行され GDB は SW ブレークポイントを使えるため問題ありません。HP core 上のコードが使うフラッシュ内の関数（例: `app_main`）にブレークポイントを置く場合は、``hb`` と ``thb`` GDB コマンドで明示的に HW ブレークポイントを要求してください。
#. メインと ULP プログラムは別バイナリとしてリンクされるため、同じ名前のグローバルシンボル（関数や変数）を持てます。関数名でブレークポイントを設定すると GDB はその関数のすべてのインスタンスに適用します。一方の関数がフラッシュにあると問題になることがあります。LP core デバッグ時 OpenOCD は現在フラッシュをサポートしません。その場合はソース行または関数のメモリアドレスでブレークポイントを設定してください。

カスタムリンカースクリプトの使用
--------------------------------

既定の LP core リンカースクリプトは **base** 、**layout** 、**checks** の 3 部から組み立てられ、ビルド時に連結して C プリプロセッサに通します。この分割は ESP-IDF と LP Core アプリケーションの間の安定したインターフェースを定義します。ESP-IDF がブートクリティカルな不変条件を持ち、LP Core アプリケーションがメモリマップとセクション配置を持ち、双方が独立に進化します。

- ** base** 部 — ``ENTRY``、割り込みベクトルテーブル、HP/LP 共有メモリセクション、既定スタック先頭（``__stack_top``）、使用可能ウィンドウの境界、および下記のセクション境界マクロを定義します。この部は置き換えません。
- ** layout** 部 — ウィンドウ内のメモリ領域とセクション配置を宣言します。マクロを組み合わせるためブートコードを再実装しません。LP Core アプリケーションが置き換える部です。
- ** checks** 部 — 既定の ``__stack_size`` （layout が ``_lp_data_end`` をマークしたあと、``_lp_data_end`` と ``__stack_top`` の間の空き領域として計算）と、リンク時 ``ASSERT`` （リセットベクトル配置の正しさ、イメージと予約メモリの適合、スタックが境界内に収まること）を提供します。チェック失敗時は不明瞭なリンカーエラーではなく明確なメッセージでビルドが失敗します。

カスタム layout が使うのは次のみです。

- ``LP_CORE_USER_MEMORY_REGION_START``/``LP_CORE_USER_MEMORY_REGION_END`` — 空き LP-RAM ウィンドウの境界。この内側にだけ領域を宣言しセクションを配置します。
- ``LP_CORE_TEXT_START(region)`` — 最初に組み立て、``LP_CORE_USER_MEMORY_REGION_START`` から始まる領域へ。リセットベクトルと早期ハンドラをブートオフセットに配置します。
- ``LP_CORE_TEXT_END()`` — 最後の実行可能セクションの後に組み立てます。
- ``LP_CORE_DATA_START()``/``LP_CORE_DATA_END()`` — 書き込み可能データの前後に組み立てます。``LP_CORE_DATA_END()`` は書き込み可能データの終端（``_lp_data_end``）をマークし、base がスタックのサイズと境界チェックに使うため、layout はこれを組み立てる（または ``_lp_data_end`` を自ら割り当てる）必要があります。

マクロは layout 向けの設定依存処理を担うため、有効な設定に関わらず同じ方法で組み立てます。ベクトルテーブルと HP/LP 共有メモリセクションは base 部が提供し、カスタム layout は宣言・配置しません。スタックウィンドウも layout 向けに提供されます。``__stack_top`` は（base 部で）ウィンドウ先頭が既定で、``__stack_size`` は（``_lp_data_end`` が分かった checks 部で） ``_lp_data_end`` と ``__stack_top`` の間の空きすべてが既定です。どちらも weak 既定のため、ウィンドウ先頭に領域を確保したい layout（スタックガードバンドなど）はいずれも上書きできます。

LP Core アプリケーション独自の layout に置き換えるには、``ulp_embed_binary`` （または ``ulp_add_project``）に ``LINKER_LAYOUT`` オプションを渡します。

.. code-block:: cmake

    ulp_embed_binary(${ulp_app_name} "${ulp_sources}" "${ulp_exp_dep_srcs}"
                     LINKER_LAYOUT "${CMAKE_CURRENT_LIST_DIR}/ulp/custom_layout.ld")

最小のカスタム layout はウィンドウ上に 1 領域を宣言し、セクション境界マクロを組み立てます。

.. code-block:: none

    PROVIDE(_my_marker = 0xCAFEBABE);

    MEMORY
    {
        lp_ram(RWX) : ORIGIN = LP_CORE_USER_MEMORY_REGION_START, LENGTH = LP_CORE_USER_MEMORY_REGION_END - LP_CORE_USER_MEMORY_REGION_START
    }

    SECTIONS
    {
        LP_CORE_TEXT_START(lp_ram)                    /* LP core reset vector at the boot offset */
        .text   ALIGN(4) : { *(.text) *(.text*) } > lp_ram
        .rodata ALIGN(4) : { *(.rodata) *(.rodata*) } > lp_ram
        LP_CORE_TEXT_END()
        LP_CORE_DATA_START()
        .data   ALIGN(4) : { *(.data) *(.data*) *(.sdata) *(.sdata*) } > lp_ram
        .bss    ALIGN(4) : { *(.bss) *(.bss*) *(.sbss) *(.sbss*) } > lp_ram
        LP_CORE_DATA_END()
    }

共有メモリとスタックウィンドウは base 部由来のため layout は宣言せず、``LP_CORE_DATA_END()`` でデータ終端だけをマークします。

完全な制御のため（例: 固定アドレスにコードやデータをピンして LP RAM を複数領域に再分割）— LP Core アプリケーションは独自の領域マップを宣言し、2 つのウィンドウシンボルからすべてのアドレスを導出しつつセクション境界マクロを組み立てます。概要は次のとおりです。

.. code-block:: none

    PROVIDE(_my_marker = 0xCAFEBABE);
    _fixed_addr = LP_CORE_USER_MEMORY_REGION_START + 0x1780;

    MEMORY
    {
        text(RWX) :         ORIGIN = LP_CORE_USER_MEMORY_REGION_START, LENGTH = _fixed_addr - LP_CORE_USER_MEMORY_REGION_START
        fixed_region(RWX) : ORIGIN = _fixed_addr, LENGTH = 0x100
        data(RW) :          ORIGIN = _fixed_addr + 0x100, LENGTH = LP_CORE_USER_MEMORY_REGION_END - (_fixed_addr + 0x100)
    }

    SECTIONS
    {
        LP_CORE_TEXT_START(text)                     /* LP core reset vector, placed in the application's text region */

        .text   ALIGN(4) : { *(.text) *(.text*) } > text
        .rodata ALIGN(4) : { *(.rodata) *(.rodata*) } > text
        LP_CORE_TEXT_END()

        . = ORIGIN(fixed_region);                    /* jump to a non-contiguous fixed address */
        .fixed_region ALIGN(4) : { KEEP(*(.fixed_region .fixed_region.*)) } > fixed_region

        . = ORIGIN(data);
        LP_CORE_DATA_START()
        .data ALIGN(4) : { *(.data) *(.data*) *(.sdata) *(.sdata*) } > data
        .bss  ALIGN(4) : { *(.bss) *(.bss*) *(.sbss) *(.sbss*) } > data
        LP_CORE_DATA_END()
    }

layout はスタックを自分で管理することもできます。例えばスタックオーバーフローガードバンドをロード可能イメージ外に置くには、データ終端にマーカーを付け、スタックウィンドウを明示的に設定します。

.. code-block:: none

    .stack_guard (NOLOAD) : { . += 0x8; _guard = .; . += 0x4; } > lp_ram
    LP_CORE_DATA_END()                               /* marks _lp_data_end */
    __stack_top  = ORIGIN(lp_ram) + LENGTH(lp_ram);  /* stack starts at the top of the region ... */
    __stack_size = __stack_top - _lp_data_end;       /* ... and grows down over the remaining space */

checks はスタックが下のデータに食い込まず、上の共有領域をはみ出さないことを確認します。

リンク時チェックは不正な layout を明示的なメッセージ付きのビルド失敗にします（例: リセットベクトルの誤配置、予約メモリ超過のイメージ、データと重なるスタック）。存在しない ``LINKER_LAYOUT`` パスは設定時に拒否されます。``LINKER_LAYOUT`` オプションは LP-core ULP タイプのみサポートされ、FSM とクラシック RISC-V ULP タイプでは拒否されます。


アプリケーション例
------------------

.. list::

    - :example:`system/ulp/lp_core/gpio` はメイン CPU がディープスリープ中に GPIO をポーリングします。
    :SOC_LP_CORE_SUPPORT_I2C: - :example:`system/ulp/lp_core/lp_i2c` はメイン CPU がディープスリープ中に外部 I2C 照度センサー（BH1750）を読み取り、しきい値を満たすとメイン CPU をウェイクアップします。
    :SOC_ULP_LP_UART_SUPPORTED: - :example:`system/ulp/lp_core/lp_uart/lp_uart_echo` はシリアルコンソールに書き込まれたデータを読み取りエコーします。LP core 上で動作する LP UART ドライバーの使用例です。
    :SOC_ULP_LP_UART_SUPPORTED: - :example:`system/ulp/lp_core/lp_uart/lp_uart_print` は LP core 上のプログラムから各種メッセージを出力する方法を示します。
    :SOC_ULP_LP_UART_SUPPORTED: - :example:`system/ulp/lp_core/lp_uart/lp_uart_char_seq_wakeup` は LP UART 固有の文字列ウェイクアップモードでウェイクアップをトリガーする方法を示します。
    :SOC_LP_MAILBOX_SUPPORTED: - :example:`system/ulp/lp_core/lp_mailbox` は HP と LP コア間の同期・非同期通信にメールボックスを使う方法を示します。ターゲットにより、ハードウェアメールボックスコントローラ（利用可能な場合）または割り込みのみの実装を使うことがあります。
    - :example:`system/ulp/lp_core/interrupt` は LP core に割り込みハンドラーを登録し、メイン CPU がトリガーした割り込みを受信する方法を示します。
    - :example:`system/ulp/lp_core/gpio_intr_pulse_counter` はメイン CPU がディープスリープ中に GPIO 割り込みでパルスをカウントする方法を示します。
    - :example:`system/ulp/lp_core/build_system/` は ULP アプリ用のカスタム ``CMakeLists.txt`` を含める方法を示します。
    - :example:`system/ulp/lp_core/debugging` は GDB と OpenOCD で LP core 上のコードをデバッグする方法を示します。

API リファレンス
----------------

メイン CPU API リファレンス
~~~~~~~~~~~~~~~~~~~~~~~~~~~

LP Core API リファレンス
~~~~~~~~~~~~~~~~~~~~~~~~

.. _esp-idf-monitor: https://github.com/espressif/esp-idf-monitor

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ulp-lp-core.html>`_
