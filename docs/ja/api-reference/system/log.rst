ロギングライブラリ
====================

:link_to_translation:`en:[English]`

概要
------

ESP-IDF には、柔軟なロギングシステムがあります。設定できる版は **Log V1** と **Log V2** の 2 つで、``CONFIG_LOG_VERSION`` で選びます。この文書では、それぞれの機能、設定、使い方、性能の比較を説明します。

- **Log V1** （既定）: 簡潔さのために作られた、もともとの実装です。早期ログと DRAM ログに向いていますが、フラッシュの使用量は多く、柔軟性に欠けます。
- **Log V2**: 柔軟性を高め、フラッシュの使用量を減らし、ログの書式整形を一か所にまとめた実装です。スタックは少し多く使います。

**Log V2** は **Log V1** と後方互換です。**Log V1** で書いたプロジェクトは、変更せずに **Log V2** へ切り替えられます。一方、Log V2 固有の機能を使ったプロジェクトは、互換性の制約により **Log V1** へ戻せません。

**Log V1** の機能
^^^^^^^^^^^^^^^^^^^

- 書式は ``format`` 引数に含まれ、コンパイル時にフラッシュへ入ります。
- ESP_LOG と比べて、早期ログと DRAM ログが高速です。
- 実装は単純ですが、次の制限があります。

  - 重複した書式項目のため、バイナリサイズが大きくなります。
  - カスタムのログ書式に対応していないため、柔軟性がありません。
  - ビルドエラーが、マクロ内の誤った引数番号を指します。

**Log V2** の機能
^^^^^^^^^^^^^^^^^^^

- 書式整形を、単一の関数 :cpp:func:`esp_log` に集約します。
- ユーザーが定義した書式文字列だけを保持するため、バイナリサイズが小さくなります。
- タイムスタンプは、出力に必要で、かつログレベルがログ出力を許可しているときだけ取得します。
- ログ出力をカスタマイズできます。

  - 色、タイムスタンプ、タグを、全体、ファイル単位、メッセージ単位で無効または有効にできます。
  - 書式整形なしでログを出力できます（バイナリログに有用です）。
  - ブートローダーとアプリケーションで、別々のログ設定を適用できます。

- ``format`` 引数は動的にでき、変数として設定できます。ログメッセージの組み立てが、より柔軟になります。
- ブートローダー、ISR、起動コード、制約のある環境にわたって、ログのハンドラーが統一されています。
- 欠点は次のとおりです。

  - スタックとメモリを多く消費します。
  - ログハンドラーは **Log V1** よりわずかに遅いです。ただし、UART 経由などでデータを転送する時間に比べれば、その差は無視できます。

ログレベル
------------

ログレベルは、アプリケーションとブートローダーで別々に設定します。この分離により、それぞれに Kconfig オプションで異なるログ設定を適用できます。たとえば、ブートローダーでは簡潔なログを有効にし、アプリケーションでは詳細なデバッグを有効にできます。ブートローダー専用の Kconfig オプションを使うと、メインアプリケーションとは独立してブートローダーのログレベルを設定できます。

詳細度のレベルは、次の 6 つです。

- **Verbose** - 非常に詳細で頻度の高いデバッグメッセージです。内部状態を含むことが多く、出力があふれることがあります。（最も高い）
- **Debug** - デバッグを助ける詳細な診断メッセージです（変数の値やポインタのアドレスなど）。
- **Info** - システムの通常動作を説明する、一般的な情報メッセージです。
- **Warning** - 問題を起こし得るものの、処理または緩和済みのイベントです。
- **Error** - 介入なしにはソフトウェアが回復できない、重大なエラーです。
- **None** - ログを出力しません。ログを完全に無効にするときに使います。（最も低い）

ログレベルの設定
------------------

ログレベルの設定は、どのログをバイナリに含め、実行時にどれを表示するかを制御します。設定は次の 2 種類です。

- **ログレベル**: 実行時に表示するログレベルを指定します。ブートローダーの **ログレベル** は ``CONFIG_BOOTLOADER_LOG_LEVEL`` で、アプリケーションの **ログレベル** は ``CONFIG_LOG_DEFAULT_LEVEL`` で設定します。現在のログレベルは、関数 ``esp_log_get_default_level`` で取得できます。

- **最大ログレベル**: バイナリに含めるログレベルを決めます。このレベルより詳細なログは、コンパイル時に破棄され、最終イメージから除かれます。**ログレベル** より高く設定でき、追加のログをバイナリに含めて、必要になったときに :cpp:func:`esp_log_level_set` でデバッグ用に有効にできます。``CONFIG_LOG_MAXIMUM_LEVEL`` オプションは、アプリケーションでこの機能を有効にします。ブートローダーはこの機能に対応していません。ブートローダーでは、**最大ログレベル** は常に **ログレベル** と同じです。

アプリケーションの例: **ログレベル** を **Warning** に、**最大ログレベル** を **Debug** にすると、バイナリには **Error**、**Warning**、**Info**、**Debug** のログメッセージが含まれます。ただし実行時には、:cpp:func:`esp_log_level_set` でログレベルを明示的に変えない限り、**Error** と **Warning** のログメッセージだけが出力されます。ログレベルは、必要に応じて上げることも下げることもできます。

``Maximum Log Level`` の設定
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

``LOG_LOCAL_LEVEL`` の定義を使うと、Kconfig オプションを変えずに、特定のソースファイルまたはコンポーネントの **最大ログレベル** を上書きできます。実質的に **最大ログレベル** をローカルに設定し、バイナリに含めるログを選んだり除外したりします。

この方法は、**最大ログレベル** を全体では上げずに、コードの特定の箇所だけ詳細なログが必要なときに特に有用です。バイナリサイズへの不要な影響を避けられます。

- ソースファイルの **最大ログレベル** を変えます（ヘッダーファイルには追加しないでください。ヘッダーファイルは一度だけ取り込まれる方式のため、機能しないことがあります）。``esp_log.h`` をインクルードする前に、:cpp:type:`esp_log_level_t` の値のいずれかで ``LOG_LOCAL_LEVEL`` を定義します。これで、そのソースファイルについて、どのログメッセージをバイナリに含めるかを制御できます。

    .. code-block:: c

        // in a my_file.c file
        #define LOG_LOCAL_LEVEL ESP_LOG_VERBOSE
        #include "esp_log.h"

- コンポーネント全体の **最大ログレベル** を変えるには、そのコンポーネントの `CMakeLists.txt` で ``LOG_LOCAL_LEVEL`` を定義します。指定したログレベルがコンポーネント内のすべてのソースファイルに適用され、どのログメッセージをバイナリに含めるかを制御できます。

    .. code-block:: cmake

        # in a component's CMakeLists.txt file
        target_compile_definitions(${COMPONENT_LIB} PUBLIC "-DLOG_LOCAL_LEVEL=ESP_LOG_VERBOSE")

実行時の **ログレベル** の設定
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

実行時にログレベルを変えられるのは、アプリケーションだけです。ブートローダーはこの機能に対応していません。

既定では、起動時に **ログレベル** までのすべてのログレベルが有効です。関数 :cpp:func:`esp_log_level_set` で、**ログレベル** を全体またはモジュール単位に設定できます。モジュールはタグで識別します。タグは、人が読める ASCII のゼロ終端文字列です。この機能は ``CONFIG_LOG_DYNAMIC_LEVEL_CONTROL`` に依存し、既定で有効です。不要な場合は無効にすると、コードサイズを減らし、性能を改善できます。

例: すべてのコンポーネントのログレベルを ``ERROR`` にします（全体の設定）。

.. code-block:: c

   esp_log_level_set("*", ESP_LOG_ERROR);

モジュール（タグ）ごとのログ出力の調整は、``CONFIG_LOG_TAG_LEVEL_IMPL`` に依存し、既定で有効です。不要な場合は無効にすると、コードサイズを減らし、性能を改善できます。

例: Wi-Fi コンポーネントだけ、ログレベルを ``WARNING`` にします（モジュール固有の設定）。

.. code-block:: c

   esp_log_level_set("wifi", ESP_LOG_WARN);

ロギングライブラリの使い方
----------------------------

ロギング機能を使う各 C ファイルで、``TAG`` 変数を定義します。

.. code-block:: c

    // #define LOG_LOCAL_LEVEL ESP_LOG_VERBOSE // Optional: Increase log level that will be included in binary (only for this file)
    #include "esp_log.h"
    static const char* TAG = "MyModule";
    // ...
    ESP_LOGI(TAG, "Baud rate error %.1f%%. Requested: %d baud, actual: %d baud", error * 100, baud_req, baud_real);
    ESP_EARLY_LOGW(TAG, "Early log message %d", i++);
    ESP_DRAM_LOGE(DRAM_STR("TAG_IN_DRAM"), "DRAM log message %d", i++); // Use DRAM_STR macro to put in DRAM if needed

.. code-block:: bash

    I (112500) MyModule: Baud rate error 1.5%. Requested: 115200 baud, actual: 116928 baud
    W (112500) MyModule: Early log message 1
    E TAG_IN_DRAM: DRAM log message 2

.. note::

    ``TAG`` 変数は、フラッシュメモリに置かれた文字列リテラルを指します。同じ ``TAG`` 文字列を 1 つのビルド単位（翻訳単位）の中で複数回使うと、コンパイラとリンカーは通常、**文字列プーリング** と呼ばれる処理で、フラッシュ上の 1 つのコピーにまとめます。一方、同じ ``TAG`` 文字列を別のコンポーネントや翻訳単位で使うと、グローバルなリンカー最適化を適用しない限り、コンポーネントまたは単位ごとにフラッシュ上のコピーを持ちます。

ロギングライブラリには、一般的なログから、早期起動や制約のある環境まで、さまざまな用途のマクロがあります。適切なマクロを選び、それに合わせてプログラムを構成すると、性能を最適化し、安定した動作を確保しやすくなります。可能な限り、制約のある環境ではログを出さないようにプログラムを構成することを推奨します。

- Verbose: :c:macro:`ESP_LOGV`、:c:macro:`ESP_EARLY_LOGV`、:c:macro:`ESP_DRAM_LOGV`。
- Debug: :c:macro:`ESP_LOGD`、:c:macro:`ESP_EARLY_LOGD`、:c:macro:`ESP_DRAM_LOGD`。
- Info: :c:macro:`ESP_LOGI`、:c:macro:`ESP_EARLY_LOGI`、:c:macro:`ESP_DRAM_LOGI`。
- Warning: :c:macro:`ESP_LOGW`、:c:macro:`ESP_EARLY_LOGW`、:c:macro:`ESP_DRAM_LOGW`。
- Error: :c:macro:`ESP_LOGE`、:c:macro:`ESP_EARLY_LOGE`、:c:macro:`ESP_DRAM_LOGE`。

マクロには、次の 3 つのグループがあります。

- **ESP_LOGx**: 通常動作中の、ほとんどの用途に適した標準のロギングマクロです。制約のない環境でログを出すアプリケーションコードで使います。ISR、早期起動、フラッシュキャッシュが無効なときには使わないでください。これらのマクロの特徴は、Newlib ライブラリの `vprintf` 関数を使ってログを整形し、出力することです。

- **ESP_EARLY_LOGx**: ヒープアロケータやシステムコールが初期化される前の、早期起動時の制約のある環境向けです。重要な起動コードや、割り込みが無効なクリティカルセクションでよく使います。これらのマクロの特徴は、ROM の `printf` 関数を使うこと、タイムスタンプを常にマイクロ秒で出力すること、モジュールごとのログ詳細度の設定に対応していないことです。

- **ESP_DRAM_LOGx**: 割り込みが無効なとき、またはフラッシュキャッシュにアクセスできないときにログを出す、制約のある環境向けです。性能に影響するため、控えめに使ってください。他のロギングマクロが安定して動かないクリティカルセクションや割り込みルーチンに適しています。これらのマクロの特徴は、ROM の `printf` 関数を使うこと、タイムスタンプを出力しないこと、キャッシュが無効でもアクセスできるよう ``format`` 引数を DRAM に置くこと、モジュールごとのログ詳細度の設定に対応していないことです。

.. Note::
    タグを DRAM に置くには、**DRAM_STR("my_tag")** マクロを使います。フラッシュキャッシュが無効なときにもタグへアクセスできるようにするために必要です。

**Log V1** と **Log V2** の違いは、**Log V2** ではこれらのマクロからのログがすべて単一のハンドラーを通ることです。このハンドラーは、制約のある環境（早期起動、割り込み無効、フラッシュキャッシュにアクセスできない、など）を自動的に検出し、適切な印刷関数を動的に選びます。さまざまな実行時コンテキストで、効率よくログを出せます。

ログの書式
------------

- **Log V1**: 色の書式を全体で無効にすることだけに対応しています。タイムスタンプやタグなど、他の書式オプションは常に有効です。

- **Log V2**:

  - 書式を完全にカスタマイズできます。色、タグ、タイムスタンプの書式を、全体、ファイル単位、モジュール単位、さらには個々のログメッセージで無効にできます。
  - ログ出力をより細かく制御でき、特定の用途や環境に合わせやすくなります。

.. code-block:: c

    // #define ESP_LOG_COLOR_DISABLED     (1)  /* For Log v2 only */
    // #define ESP_LOG_TIMESTAMP_DISABLED (1)  /* For Log v2 only */
    #include "esp_log.h"
    static const char* TAG = "boot";
    // ...
    ESP_LOGI(TAG, "chip revision: v%d.%d", major, minor);

.. code-block:: none

    I (56) boot: chip revision: v3.0

        level name                            |end of line
           |                                  |
     [0;32mI (56) boot: chip revision: v3.0[0m
    |_____|  |___||____||_________________||_|
    |start   |    |tag  |                  |end color
    |color   |          |user string
             |timestamp

ロギングシステムは、アプリケーションとブートローダーの両方に適用できる、次の書式オプションに対応しています。

- **色**: ログを見やすくするため、色コードを全体に追加します。``CONFIG_LOG_COLORS`` で制御し、既定では無効です。ESP-IDF のモニタツール（`idf.py monitor`）は、**レベル名** からログレベルを判別し、標準の IDF 配色を適用できるためです。

  - **Log V2** では、``CONFIG_LOG_COLORS_SUPPORT`` オプションにより、全体の色が無効でも、特定のログ、ファイル、コンポーネントへ実行時に色出力を追加できます。特定の範囲で色を有効にするには、``ESP_LOG_COLOR_DISABLED`` を使います。

  .. note::

    IDF Monitor が自動で色付けするには、上で説明したログメッセージの書式が必要です。最低限必要な書式は、ログレベル名のあとにタイムスタンプが続き、各ログメッセージが改行文字で終わることです。たとえば ``I (56): Log message\n`` です。タイムスタンプを無効にするなど、この書式に従わない場合、ログの自動色付けは動作しません。その場合は、menuconfig で ``CONFIG_LOG_COLORS`` を有効にすることを推奨します。もう 1 つの制限として、複数行のログメッセージでは、最初の行だけが正しく色付けされます。

- **レベル名**: ログの詳細度を示す 1 文字（I、W、E、D、V）で、各メッセージの先頭に表示されます。特に色が無効なときにログレベルを識別するのに有用で、ESP-IDF のモニタツールが利用します。

- **タイムスタンプ**: ログメッセージにタイムスタンプを全体で追加します。``CONFIG_LOG_TIMESTAMP_SOURCE`` で制御します。

  - **None**: タイムスタンプなしです。タイミングが重要でないログ解析やデバッグに有用です。処理能力とメモリを節約します。**Log V2** だけで使えます。
  - **起動からのミリ秒** `(18532)` （既定）: RTOS のティック数にティック周期を掛けて求めます。
  - **システム時刻（HH:MM:SS.sss）** `(14:31:18.532)`: 時、分、秒、ミリ秒で時刻を表示します。
  - **システム時刻（YY-MM-DD HH:MM:SS.sss）** `(2023-08-15 14:31:18.532)`: 上と同様で、日付も含みます。
  - **ミリ秒単位の Unix 時刻** `(1692099078532)`: Unix 時刻をミリ秒で表示します。
  - **Log V2** では、``CONFIG_LOG_TIMESTAMP_SUPPORT`` オプションにより、全体のタイムスタンプが無効でも、特定のログ、ファイル、コンポーネントへ実行時にタイムスタンプ出力を追加できます。特定の範囲で **起動からのミリ秒** のタイムスタンプを有効にするには、``ESP_LOG_TIMESTAMP_DISABLED`` を使います。

- **タグ**: 出力元モジュールの、ユーザー定義の識別子を表示します。

  - **Log V2** では、タグをマクロへ ``NULL`` として渡せます。その場合、タグは印刷されず、コンポーネントごとのログレベル検査も動作しません。

- **行末**: ログメッセージの末尾に改行文字を追加します。

次のオプションは **Log V2** だけに適用され、用意されたログマクロと一緒に使います。これらの定義は、``LOG_LOCAL_LEVEL`` と同じ方法で設定できます。有効範囲は、定義した場所（ファイル、コンポーネント、全体など）によります。

- **ESP_LOG_CONSTRAINED_ENV**:

  - ``1`` と定義すると、ログハンドラー :cpp:func:`esp_log` に、指定した範囲に適した安全な printf 関数を使わせます。

- **ESP_LOG_FORMATTING_DISABLED**:

  - 既定: ``0`` （色、タイムスタンプ、タグ、行末などの書式項目をすべて有効にします）。
  - ``1`` と定義すると、指定した範囲の書式項目をすべて無効にします。

- **ESP_LOG_COLOR_DISABLED**: ``CONFIG_LOG_COLORS_SUPPORT`` を有効にする必要があります。

  - 全体の色（``CONFIG_LOG_COLORS``）が無効な場合、``0`` と定義すると、指定した範囲の色出力を有効にします。
  - 全体の色（``CONFIG_LOG_COLORS``）が有効な場合、``1`` と定義すると、指定した範囲の色出力を無効にします。

- **ESP_LOG_TIMESTAMP_DISABLED**: ``CONFIG_LOG_TIMESTAMP_SUPPORT`` を有効にする必要があります。

  - 全体のタイムスタンプ（``CONFIG_LOG_TIMESTAMP_SOURCE``）が無効な場合、``0`` と定義すると、指定した範囲のティックのタイムスタンプ出力を有効にします。
  - 全体のタイムスタンプ（``CONFIG_LOG_TIMESTAMP_SOURCE``）が有効な場合、``1`` と定義すると、指定した範囲のティックのタイムスタンプ出力を無効にします。

- **ESP_LOG_MODE_BINARY_EN**: ``CONFIG_LOG_MODE_BINARY`` または ``CONFIG_BOOTLOADER_LOG_MODE_BINARY`` を有効にする必要があります。

  - 通常の用途では、``ESP_LOG_MODE_BINARY_EN`` を ``0`` にしても意味がありません。ログは引き続きバイナリモードで送られるためです。ただし、書式文字列はフラッシュから削除されず、引数の解析が実行時に行われます。この設定は、デバッグやテストなどの特定の場面で有用なことがあります。
  - テキストのログモードが有効なときに ``ESP_LOG_MODE_BINARY_EN`` を ``1`` にしても、効果はありません。この場合、``ESP_LOG_MODE_BINARY_EN`` は抑止され、自動的に ``0`` と定義されます。

ログごとの書式
^^^^^^^^^^^^^^^^

上の定義は、用意されたログマクロとそのまま組み合わせて使えます。より柔軟にしたい場合や、温度などの値に応じてログレベルを変えるなど、実行時に設定を変えたい場合は、別のマクロを使います。この場合、ログはコンパイル時のログレベル検査を通らないため、バイナリから破棄できません。

次の例は、個々のログメッセージの書式を調整する方法を示します。

.. code-block:: c

    #include "esp_log.h"
    esp_log_config_t configs = {
        .opts = {
            .log_level = ESP_LOG_INFO,                 // Set log level
            .constrained_env = false,                  // Specify constrained environment
            .require_formatting = true,                // Enable formatting
            .dis_color = ESP_LOG_COLOR_DISABLED,       // Use global color setting
            .dis_timestamp = ESP_LOG_TIMESTAMP_DISABLED, // Use global timestamp setting
            .reserved = 0,                             // Reserved for future use
        }
    };
    // ...
    if (temperature > 55) {
        configs.opts.log_level = ESP_LOG_WARN;
    }
    // Similar to ESP_LOGx macros but allows applying custom configurations
    // If the configs var is constant, the compiler can exclude the log during compilation
    // if it is below the maximum log level, otherwise not.
    ESP_LOG_LEVEL_LOCAL(configs, TAG, "Temp = %dC", temperature);

    // Note: The following calls bypass compile-time log level checks,
    // they cannot be discarded from the binary
    esp_log(configs, TAG, "Temp = %dC", temperature);
    ESP_LOG_LEVEL(configs, TAG, "Temp = %dC", temperature);

ログレベルの制御
------------------

実行時にログレベルを変えられるのは、アプリケーションだけです。ブートローダーはこの機能に対応していません。

ロギングライブラリでは、関数 :cpp:func:`esp_log_level_set` を使い、実行時にモジュール（タグ）ごとのログ出力を調整できます。この機能は、制約のない環境（**ESP_LOGx** マクロ）にだけ適用されます。制約のある環境（**ESP_EARLY_LOGx** や **ESP_DRAM_LOGx** など）のログハンドラーは、ロックを持たず軽量である必要があるため、動的なログレベルに対応していません。

.. code-block:: c

   // Set log level to ERROR for all components (global setting)
   esp_log_level_set("*", ESP_LOG_ERROR);

   // Set log level to WARNING for the WiFi component (module-specific setting)
   esp_log_level_set("wifi", ESP_LOG_WARN);

   // Set log level to INFO for the DHCP client (module-specific setting)
   esp_log_level_set("dhcpc", ESP_LOG_INFO);

実行時に、全体またはモジュール（タグ）ごとにログレベルを変える機能は、次の 3 つの設定で制御します。

- **動的ログレベル制御** （``CONFIG_LOG_DYNAMIC_LEVEL_CONTROL``、既定で有効）: :cpp:func:`esp_log_level_set` による実行時のログレベル変更を有効にします。柔軟性は増しますが、メモリと性能のオーバーヘッドが加わります。バイナリサイズが問題で、動的なログレベル変更が不要な場合は、特に ``CONFIG_LOG_TAG_LEVEL_IMPL`` が **None** のときに、このオプションを無効にしてプログラムサイズを最小にすることを検討してください。

  アプリケーションが動的なログレベル調整を必要としない場合、このオプションを無効にすると、次のように効率が改善します。

  - メモリ消費が減ります。

    - **IRAM**: 約 260 バイト
    - **DRAM**: 約 264 バイト
    - **フラッシュ**: 約 1 KB

  - ログ処理の性能が、最大で 10 倍になります。

- **タグ単位の検査** （``CONFIG_LOG_TAG_LEVEL_IMPL``、既定は **Cache + Linked List**）: タグごとのログレベル検査をどう行うかを決めます。メモリ使用量と検索速度に影響します。

  - **None**: タグごとのログレベル検査を完全に無効にします。オーバーヘッドは減りますが、実行時の柔軟性はなくなります。

  - **Linked List**: リンクリストだけを使う実装（キャッシュなし）で、タグごとのログレベル設定を有効にします。この方法は、リンクリスト内のすべてのタグを検索してログレベルを決めるため、タグが多いと検索が遅くなることがありますが、**Cache** の方式よりメモリ消費は少なくなります。リンクリスト方式は、適切なログレベルを識別するため、ログタグの文字列を完全に比較します。**Cache** とは異なり、タグのポインタ比較に依存しないため、動的なタグ定義に適しています。メモリの節約を優先する場合、特定のモジュールのログを有効または無効にしたい場合、変数として定義したタグを使いたい場合に、このオプションを選んでください。このオプションを選ぶと、**動的ログレベル制御** が自動的に有効になります。リンクリストのエントリは、新しいタグに出会ったときの ``ESP_LOGx`` マクロの実行中に、ヒープ上へ割り当てられます。

  - **Cache + Linked List** （既定）: ログタグのレベル検査で、キャッシュと **リンクリスト** を組み合わせたハイブリッドモードです。このハイブリッド方式は、速度とメモリ使用量のバランスを取ります。キャッシュは、最近アクセスしたログタグと対応するログレベルを保持し、頻繁に使うタグの検索を速くします。キャッシュ方式はタグのポインタを比較するため、文字列の完全比較より高速です。あまり使わないタグについては、**リンクリスト** でログレベルを検索します。キャッシュ内のタグポインタ比較に依存するため、動的なタグ定義を使うと正しく動作しないことがあります。動的に定義したタグには向いていません。このハイブリッド方式は、よく使うタグにはキャッシュの速度を、あまり使わないタグにはリンクリストのメモリ効率を活かし、ログレベル取得の効率を改善します。このオプションを選ぶと、**動的ログレベル制御** が自動的に有効になります。

    メモリ使用量と検索性能のバランスを取る、いくつかのキャッシュ設定があります。これらの設定は、ログタグのレベルをどう保存し、どうアクセスするかを決めます。``CONFIG_LOG_TAG_LEVEL_CACHE_IMPL`` です。

    - **Array**: 並べ替えのない単純な実装です。簡潔さを優先する、メモリの少ないアプリケーションに適しています。

    - **Binary Min-Heap** （既定）: 自動的な並べ替えにより、高速な検索に最適化した実装です。十分なメモリがある高性能なアプリケーションに適しています。**キャッシュサイズ** （``CONFIG_LOG_TAG_LEVEL_IMPL_CACHE_SIZE``）が容量を定義し、既定は 31 エントリです。

    キャッシュサイズを大きくすると、頻繁にアクセスするログタグの検索性能は上がりますが、メモリ消費が増えます。小さくするとメモリは節約できますが、あまり使わないログタグが、より頻繁に追い出されることがあります。

- **マスターログレベル** （``CONFIG_LOG_MASTER_LEVEL``、既定で無効）: 特定のデバッグ場面向けの、任意の設定です。タイムスタンプとタグキャッシュの検索より前に行われる、グローバルな「マスター」ログレベル検査を有効にします。多数のログをコンパイルしておき、ログ出力が不要なときの性能への影響を抑えつつ、実行時に選択して有効または無効にするのに有用です。

  よくある用途は、時間的に厳しい処理や CPU 負荷の高い処理のあいだ一時的にログを無効にし、あとで再び有効にすることです。

  .. note:: **Log V1** では、コンパイルされたログの数に応じて、プログラムサイズが大幅に増えることがあります。**Log V2** では、検査がログハンドラーの中に統合されているため、影響はわずかです。

  有効にすると、マスターログレベルの既定は ``CONFIG_LOG_DEFAULT_LEVEL`` になり、実行時に :cpp:func:`esp_log_set_level_master` で調整できます。このグローバルな検査は、``esp_log_get_default_level`` より優先されます。

  次の抜粋は、動作を示します。**マスターログレベル** を ``ESP_LOG_NONE`` にすると、すべてのログが全体で無効になります。この時点では、:cpp:func:`esp_log_level_set` はログに影響しません。**マスターログレベル** をより高いレベルに調整したあと、ログは :cpp:func:`esp_log_level_set` の設定どおりに印刷されます。

  .. code-block:: c

      // Master logging level is CONFIG_LOG_DEFAULT_LEVEL at start-up and = ESP_LOG_INFO
      ESP_LOGI("lib_name", "Message for print");          // Prints an INFO message
      esp_log_level_set("lib_name", ESP_LOG_WARN);        // Enables WARN logs for lib_name

      // Disables all logs globally. esp_log_level_set has no effect at the moment
      esp_log_set_level_master(ESP_LOG_NONE);

      ESP_LOGW("lib_name", "Message for print");          // No print, Master logging level blocks it
      esp_log_level_set("lib_name", ESP_LOG_INFO);        // Enables INFO logs for lib_name
      ESP_LOGI("lib_name", "Message for print");          // No print, Master logging level blocks it

      // Enables all INFO logs globally
      esp_log_set_level_master(ESP_LOG_INFO);

      ESP_LOGI("lib_name", "Message for print");          // Prints an INFO message

.. note::

    タグによってログが無効でも、処理には約 10.9 マイクロ秒かかります。このオーバーヘッドを減らすには、**マスターログレベル** を使うか、**タグ単位の検査** を無効にすることを検討してください。

バッファのログ出力
--------------------

ロギングシステムには、バッファデータをログに出すマクロがあります。これらのマクロはブートローダーとアプリケーションの両方で使え、ログの版には依存しません。使えるマクロは次のとおりです。

- :c:macro:`ESP_LOG_BUFFER_HEX` と :c:macro:`ESP_LOG_BUFFER_HEX_LEVEL`: 16 進バイトのバッファをログに出します。データは 1 行 16 バイトで分割されます。:c:macro:`ESP_LOG_BUFFER_HEX` は ``Info`` ログレベル専用です。

  .. code-block:: c

    #include "esp_log_buffer.h"
    uint8_t buffer[] = {
        0x54, 0x68, 0x65, 0x20, 0x77, 0x61, 0x79, 0x20,
        0x74, 0x6f, 0x20, 0x67, 0x65, 0x74, 0x20, 0x73,
        0x74, 0x61, 0x72, 0x74, 0x65, 0x64, 0x20, 0x69,
        0x73, 0x20, 0x61, 0x6e, 0x64, 0x20, 0x66
    };
    ESP_LOG_BUFFER_HEX_LEVEL(TAG, buffer, sizeof(buffer), ESP_LOG_DEBUG);

  .. code-block:: none

    I (954) MyModule: 54 68 65 20 77 61 79 20 74 6f 20 67 65 74 20 73
    I (964) MyModule: 74 61 72 74 65 64 20 69 73 20 61 6e 64 20 66

- :c:macro:`ESP_LOG_BUFFER_CHAR` と :c:macro:`ESP_LOG_BUFFER_CHAR_LEVEL`: 印刷可能な文字のバッファをログに出します。各行は最大 16 文字です。:c:macro:`ESP_LOG_BUFFER_CHAR` は ``Info`` ログレベル専用です。

  .. code-block:: c

    #include "esp_log_buffer.h"
    char buffer[] = "The quick brown fox jumps over the lazy dog.";
    ESP_LOG_BUFFER_CHAR_LEVEL(TAG, buffer, sizeof(buffer), ESP_LOG_WARN);

  .. code-block:: none

    I (980) MyModule: The quick brown
    I (985) MyModule: fox jumps over
    I (990) MyModule: the lazy dog.

- :c:macro:`ESP_LOG_BUFFER_HEXDUMP`: 整形された 16 進ダンプの形式でバッファをダンプし、メモリアドレスと対応する ASCII 値の両方を表示します。生のメモリ内容のデバッグに特に有用です。

  .. code-block:: c

    #include "esp_log_buffer.h"
    uint8_t buffer[] = {
        0x54, 0x68, 0x65, 0x20, 0x77, 0x61, 0x79, 0x20,
        0x74, 0x6f, 0x20, 0x67, 0x65, 0x74, 0x20, 0x73,
        0x74, 0x61, 0x72, 0x74, 0x65, 0x64, 0x20, 0x69
    };
    ESP_LOG_BUFFER_HEXDUMP(TAG, buffer, sizeof(buffer), ESP_LOG_INFO);

  .. code-block:: none

    I (1013) MyModule: 0x3ffb5bc0   54 68 65 20 77 61 79 20  74 6f 20 67 65 74 20 73  |The way to get s|
    I (1024) MyModule: 0x3ffb5bd0   74 61 72 74 65 64 20 69  73 20 74 6f 20 71 75 69  |tarted is to qui|

出力の行数は、バッファのサイズによります。

バイナリログ
--------------

バイナリログは **Log V2** だけで使える機能で、ログをテキストの代わりにバイナリ形式で送信できます。Kconfig オプションにより、**ブートローダー** （``CONFIG_BOOTLOADER_LOG_MODE_BINARY``）と **アプリケーション** （``CONFIG_LOG_MODE_BINARY``）で別々に設定します。

既定では、**Log V2** を有効にすると、ロギングシステムは **テキストモード** を使います。バイナリログを有効にすると、ログの書式文字列をフラッシュから除き、そのアドレスだけを送るため、フラッシュメモリの使用量が減ります。さらに ``printf`` 関数を使わないため、スタック使用量とフラッシュ消費の両方が減ります。

この機能は :c:macro:`ESP_LOG_ATTR_STR` マクロを導入します。書式文字列を ``.noload`` セクションへ移し、最終的なバイナリイメージから実質的に取り除きます。アサーションやユーザー定義のログメッセージにもこの仕組みを使い、フラッシュ使用量をさらに減らせます。

利点は次のとおりです。

- アプリケーションに応じて、**フラッシュサイズ** がおよそ **10% – 35%** 減ります。プログラムのログが多いほど、削減の余地は大きくなります。
- ログの書式整形に ``vprintf`` のような関数が不要になるため、**スタック使用量** を抑えられます。
- コンパクトなバイナリデータを送るため、**ログ送信のオーバーヘッド** が減ります。

バイナリログは、フラッシュサイズの最適化と効率的なログが重要な、**リソースに制約のある** 環境で特に有益です。

バイナリログの処理の流れ
--------------------------

バイナリログは、主に次の 2 つの部分からなります。

1.  :ref:`チップ側 <chip-side>`: ログデータをエンコードして送信します。

    - エンコード処理
    - 引数型のエンコード
    - 実行時の引数型エンコード

2.  :ref:`ホスト側 <host-side>`: `esp-idf-monitor ツール <https://github.com/espressif/esp-idf-monitor>`_ を使ってデータを受信し、デコードします。``idf.py monitor`` コマンドは、バイナリログを自動的にデコードします。

    - バイナリログのパケットを検出します。
    - パケットのフィールド（ログレベル、書式、タグ、タイムスタンプ、引数）を取り出します。
    - アドレスが次のどちらを参照するかを判定します。

        - **ELF ファイル** （検索が必要）
        - **埋め込み文字列** （パケットに含まれる）

    - 書式文字列と、与えられた引数の配列を使って引数をデコードします。
    - 書式文字列とデコードした引数を組み合わせ、最終的なログメッセージを再構成します。
    - 端末の色付けを適用します。

.. _chip-side:

チップ側
^^^^^^^^^^

エンコード処理
""""""""""""""""

バイナリログは、構造化されたパケットとして送信されます。文字列は、ELF ファイルに存在すればアドレスとして送られます。実行時に生成された文字列には、埋め込み文字列形式を使い、文字列をホストへ送ります。

パケットの構造は次のとおりです。

.. code-block:: none

    [0]  - Message Type (1: bootloader, 2: application, ...)
    [1]  - Control Byte (log level, version, time_64bits flag)
    [2]  - Length (10-bit, max 1023 bytes)
    [3-6]  - Format Address (if present in ELF) or embedded string
    [7-10] - Tag Address (if present in ELF) or embedded string
    [11-14] - Timestamp (32-bit if timestamp does not exceed 32 bits. [11-18] - occupied if timestamp takes 64 bits, time_64bits flag is set in Control Byte)
    [...] - Arguments (optional). It is an array of arguments: 32-bit, 64-bit, pointers, and embedded string/data.
    [15] - CRC8 checksum

文字列が ELF ファイルにない場合は、埋め込み文字列形式を使います。構造は次のとおりです。

.. code-block:: none

    [0] - Embedded Identifier (0xFF - 0xFC)
    [0,1] - (10-bit) Negative Length of the string = 1 - len(str)
    [...] - String Content

.. note::

    パケット構造のマルチバイトフィールドは、すべてビッグエンディアンです。

引数型のエンコード
""""""""""""""""""""

書式文字列は最終バイナリから除かれるため、チップは引数の型を識別し、ホストへ正しく送る必要があります。これは :c:macro:`ESP_LOG_ARGS_TYPE` マクロで行います。このマクロは `_Generic` 機能を使い、コンパイル時にユーザー引数を **32 ビット**、**64 ビット**、**ポインタ** の 3 種類に分類します。このマクロは実行時に **引数型の配列** を生成し、ユーザー引数より前に ``esp_log`` へ渡します。これにより、次が保証されます。

- チップは、正しいサイズとオフセットでデータを送信します。
- ホスト側ツールは、ログメッセージを正確に再構成します。

実行時の動作
""""""""""""""

``esp_log`` 関数は、まず与えられた設定で **バイナリログ** が有効かを検査します。有効なら、``va_list`` から **引数型の配列** を取り出します。一方、バイナリログのフラグが設定されて **いない** 場合、前処理された引数型の配列はありません。この場合、バイナリログのハンドラーは、実行時に書式文字列から **引数の型を取り出します**。

この実行時の取り出しは、``ESP_LOG_ATTR_STR(format) ESP_LOG_ARGS(__VA_ARGS__)`` を明示的に使うより非効率です。後者は、コンパイル時に引数型の配列を生成し、書式文字列をフラッシュから除きます。それでもこの仕組みにより、**サードパーティのライブラリがバイナリログに対応していなくても**、ログは正しく出力されます。

バッファログの特別な処理
^^^^^^^^^^^^^^^^^^^^^^^^^^

バイナリログは、次のようなバッファログ関数に対応しています。

- :c:macro:`ESP_LOG_BUFFER_HEX_LEVEL`
- :c:macro:`ESP_LOG_BUFFER_CHAR_LEVEL`
- :c:macro:`ESP_LOG_BUFFER_HEXDUMP`

このような場合、バイナリログのハンドラーは、書式アドレスが定義済みの定数（``ESP_BUFFER_HEX_FORMAT`` など）と一致するかを検査します。一致すれば、ハンドラーは書式文字列の送信を省き、代わりに **生のバッファデータを直接送信します**。

.. _host-side:

ホスト側（モニタツール）
^^^^^^^^^^^^^^^^^^^^^^^^^^

**ホスト側** では、`esp-idf-monitor ツール <https://github.com/espressif/esp-idf-monitor>`_ がバイナリログを自動的にデコードします。モニタツールが、正しいバージョンの ELF ファイルで動作することが重要です。**ブートローダー** と **アプリケーション** はそれぞれ独自の ELF ファイルを持ち、``idf.py monitor`` の呼び出し時にツールが自動的に選びます。

**ELF アドレス** を受信すると、モニタツールは対応する ``message type`` バイトを使い、**ELF ファイルから文字列を取得します**。**アドレスが 0xFF で始まる** 場合（範囲: ``0xFF - 0xFC``）、それは **埋め込み文字列** であり、長さは **10 ビット** でエンコードされています。

すべての要素を取得したあと、整形して端末へ出力します。

性能と測定
------------

タスク内でログを使う場合、ログ処理に十分なメモリを確保するため、タスクのスタックは少なくとも 2 KB にしてください。

次の測定は、ログコンポーネント内のテストを既定設定で行ったものです（最大ログレベルと既定のログレベルは INFO、色のサポートは無効、マスターログなし、タイムスタンプは有効）。複数のチップで測定しています。

- ログ API の性能測定
- ログ API のスタック使用量

``esp_rom_printf`` と ``esp_rom_vprintf`` は、似た結果になります。同様に、``vprintf`` と ``printf`` も同等の結果になります。そのため、各組のうち一方だけを下の表に載せています。

.. list-table:: スタック使用量（バイト）
   :header-rows: 1

   * - 関数
     - ESP32
     - ESP32C2
     - ESP32C3
   * - esp_rom_printf
     - 128
     - 192
     - 192
   * - ESP_EARLY_LOGI V1
     - 128
     - 192
     - 192
   * - ESP_EARLY_LOGI V2
     - 336
     - 324
     - 324
   * - ESP_DRAM_LOGI V1
     - 128
     - 192
     - 192
   * - ESP_DRAM_LOGI V2
     - 336
     - 324
     - 324
   * - vprintf
     - 1168
     - 384
     - 1344
   * - ESP_LOGI V1
     - 1184
     - 384
     - 1344
   * - ESP_LOGI V2
     - 1152
     - 592
     - 1504

**Log V1** と **Log V2** のスタック使用量の差は、無視できる程度です。

.. list-table:: 性能（出力なし、単位はマイクロ秒）
   :header-rows: 1

   * - 関数
     - ESP32
     - ESP32C2
     - ESP32C3
   * - esp_rom_printf
     - 1
     - 2
     - 1
   * - ESP_EARLY_LOGI V1
     - 15
     - 24
     - 14
   * - ESP_EARLY_LOGI V2
     - 28
     - 36
     - 25
   * - ESP_DRAM_LOGI V1
     - 6
     - 9
     - 5
   * - ESP_DRAM_LOGI V2
     - 19
     - 22
     - 14
   * - vprintf
     - 15
     - 9
     - 7
   * - ESP_LOGI V1
     - 27
     - 16
     - 12
   * - ESP_LOGI V2
     - 77
     - 54
     - 40

UART へのログ出力を測定すると、**Log V1** と **Log V2** の性能の数値はほぼ同じです。**Log V2** が加える処理オーバーヘッドのわずかな差は、UART 経由でログを送る時間に比べれば無視できます。そのため、ほとんどの実際の用途では、**Log V2** へ切り替えたときの性能への影響は気づきません。

**メモリ使用量（バイト）**

次の測定は、ESP32 向け ``esp_timer`` の例を既定設定で行ったものです。最大ログレベルと既定のログレベルは INFO、色のサポートは無効、タイムスタンプは有効です。**Log V2** オプションを有効にしたあと例を再ビルドし、次のコマンドでメモリ使用量の差を比較しました。

.. code-block:: bash

  idf.py size --diff ~/esp/logv2/build_v1

.. list-table::
   :header-rows: 1

   * - 版
     - IRAM
     - DRAM
     - フラッシュのコード
     - フラッシュのデータ
     - アプリケーションのバイナリサイズ
   * - Log V2
     - +1772
     - –36
     - –956
     - –1172
     - 181104 (–384)


.. list-table::
   :header-rows: 1
   :align: center

   * - 版
     - ブートローダーのバイナリサイズ
   * - Log V2
     - 26272 (+160)

**Log V2** を有効にすると、IRAM の使用量は増えますが、アプリケーションのバイナリサイズ全体、フラッシュのコード、データの使用量は減ります。

.. only:: not CONFIG_ESP_ROM_HAS_VPRINTF_FUNC

    Log V2 の IRAM 使用量を減らす
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    **Log V2** で IRAM が増える主な原因は、{IDF_TARGET_NAME} 上で IRAM にコンパイルされる ``esp_rom_vprintf`` （約 1.2 KB）です。この関数は、インライン関数 ``esp_log_vprintf()`` の中で、制約のある環境（ISR、キャッシュ無効）のフォールバック用フォーマッタとして参照されます。

    IRAM と DRAM が同じメモリプールを共有するチップでは、使えるヒープも同じ量（約 1.2 KB）だけ減ります。

    このコストをなくすには、``CONFIG_LOG_API_CONSTRAINED_ENV_SAFE`` （既定で有効）を無効にします。無効にすると、次のようになります。

    - ``ESP_DRAM_LOGx`` と ``ESP_EARLY_LOGx`` は、``esp_rom_printf()`` （本物の ROM 関数であり、IRAM のコストはゼロ）へ直接展開され、``esp_log()`` の処理経路を完全に迂回します。
    - 制約のある環境での通常の ``ESP_LOGx`` 呼び出しは、標準の ``vprintf`` 関数を使います。``vprintf`` がフラッシュ上にある場合、そのような呼び出しはクラッシュすることがあります。キャッシュを無効にした状態、または ISR から動かす必要のあるログには、``ESP_DRAM_LOGx`` を使ってください。
    - ``esp_rom_vprintf`` は参照されなくなるため、リンカーがバイナリから除外します。

    有効なときは、もともとの **Log V2** の動作が保たれます。制約のある環境のログはすべて ``esp_log()`` を通り、early ログと DRAM ログのフォーマッタとして ``esp_rom_vprintf`` を使います。

JTAG 経由でホストへログを送る
-------------------------------

既定では、ロギングライブラリは vprintf に似た関数を使い、整形した出力を専用の UART へ書き込みます。簡単な API を呼ぶと、ログ出力をすべて JTAG へ振り向けることができ、ログの記録が数倍速くなります。詳細は、英語版の `ホストへのログ出力 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tracing/transports.html#app-trace-logging-to-host>`_ を参照してください。

スレッドセーフティ
--------------------

制約のある環境からのログ（または **ESP_EARLY_LOGx** と **ESP_DRAM_LOGx**）は、ロック機構を使いません。他のタスクが並行してログを出していると、まれにログが壊れることがあります。このリスクを最小にするには、可能な限り汎用マクロを使うことを推奨します。

汎用マクロ（**ESP_LOGx**）は、ログ出力中にロックを取得してスレッドセーフを確保します。**Log V2** では、書式整形のための複数の ``vprintf`` 呼び出しのあいだ、``flockfile`` による追加の保護があります。

ログは、UART へ送る前にまずメモリバッファへ書き込まれ、異なるタスク間でもスレッドセーフな操作になります。信頼できるログ出力を保つため、必要な場合を除き、制約のある環境からログを出さないでください。

カスタムメッセージ処理
------------------------

:cpp:func:`esp_log_set_handler` を使うと、V1 と V2 の通常のログを検査、エンコード、転送、または抑制できます。アプリケーション全体で 1 つのコールバックと、呼び出し側が所有するコンテキストを登録します。レベルのフィルタリングは、コールバックより前に実行されます。

たとえば、通常のコンソール出力を保ったまま、警告とエラーをあとで診断するために保存できます。

.. code-block:: c

    static bool handle_log(esp_log_msg_t *message, void *ctx)
    {
        esp_log_level_t level = message->config.opts.log_level;
        if (level == ESP_LOG_WARN || level == ESP_LOG_ERROR) {
            save_diagnostic(message, ctx);
        }
        return true;
    }

ここで ``save_diagnostic()`` は、メッセージをエンコードして保存するアプリケーションコードです。``ctx`` はその出力状態を保持します。その状態の準備ができてから、初期化中にコールバックを登録します。

.. code-block:: c

    ESP_ERROR_CHECK(esp_log_set_handler(handle_log, diagnostics_ctx, NULL));

- 処理のあと標準の出力を続けるには、``true`` を返します。
- メッセージを自分で保存した場合も破棄した場合も、標準の出力をせずに終えるには、``false`` を返します。
- コールバックに NULL を渡すと、標準の出力に戻ります。

完全な例は :example:`system/log/log_handler` を参照してください。警告とエラーはあるファイルへ、センサーのメッセージは別のファイルへコピーされ、別のコンポーネントが自身の監査メッセージを消費します。書式整形、ファイルの準備、後始末は、その例で示されています。

ハンドラーの組み合わせ
^^^^^^^^^^^^^^^^^^^^^^^^

別のコールバックを登録すると、それまで有効だったコールバックが置き換わります。既存の動作を拡張するには、新しいコンテキスト内の ``esp_log_handler_t`` フィールドへのポインタを ``previous`` として渡します。ライブラリは、新しいコールバックが実行される前に、そのフィールドを埋めます。コールバックは、選んだメッセージを消費して ``false`` を返すか、保存した関数を保存したコンテキストで明示的に呼び、その結果を返せます。前の関数がなければ、標準の出力のために ``true`` を返します。

こうしてアプリケーションが所有するチェーンができます。最後に登録したラッパーが最初に実行されます。``true`` を返すだけでは、前のハンドラーは呼ばれません。ラッパーを外すときは、保存した組を逆順に戻します。

メッセージのデータと生存期間
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

タグとレベルは :cpp:type:`esp_log_msg_t` から直接得られます。コンソール行の解析は不要です。V1 では、標準マクロが接頭辞と改行を書式と引数に含めます。V2 のテキストモードでは、メタデータは分離されています。タイムスタンプを使う前に ``timestamp_valid`` を確認してください。バイナリモードでは、書式が ELF 上だけのアドレスであることがあり、読める printf 文字列として扱ってはいけません。

メッセージとそのデータは、コールバックの間だけ借りている状態です。別のハンドラーや標準出力も必要とする引数を読むときは、``va_copy()`` を使ってください。非同期に出力する場合は、戻る前に必要なデータをエンコードまたはコピーしてください。

通常のタスクコンテキストから登録してください。コールバックは、ログを出しているタスクの中で同期的に実行され、異なるタスクで同時に実行されることがあります。**置き換えは、古い呼び出しの終了を待ちません。** 保存したハンドラー経由の呼び出しを含め、それらを使う呼び出しがすべて終わるまで、コンテキストと出力用リソースを生かしておいてください。コンポーネント間でチェーンの変更を調整してください。

Early、DRAM、ブートローダー、および再帰的に出されたログは、ハンドラーを通さず、標準の出力を使います。Log V2 は制約のあるコンテキストも検出し、ハンドラーを迂回します。Log V1 は実行時のコンテキスト検査を行いません。通常のログは、通常の実行コンテキストだけで使ってください。再帰の迂回は現在のタスクにだけ影響します。出力関数は、再帰的にログを出してはいけません。標準のテキスト出力は引き続き :cpp:func:`esp_log_set_vprintf` を使います。バイナリ出力は既存の経路のままです。

アプリケーションの例
----------------------

ロギングライブラリは、ほとんどの ESP-IDF コンポーネントと例で使われています。ログ機能の実演は、ESP-IDF の :idf:`examples` ディレクトリを確認してください。ログを扱う、特に関連の深い例は次のとおりです。

* :example:`system/ota`
* :example:`storage/sd_card`
* :example:`protocols/https_request`

API リファレンス
------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/log.html>`_
