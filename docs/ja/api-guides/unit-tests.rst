{IDF_TARGET_NAME} でのユニットテスト
====================================

:link_to_translation:`en:[English]`

ESP-IDF はソフトウェアをテストする次の方法を提供します。

- {IDF_TARGET_PATH_NAME} 上で動作する中央ユニットテストアプリケーションを使うターゲットベースのテスト。`Unity <https://www.throwtheswitch.org/unity>`_ ユニットテストフレームワークを使用します。コンポーネントの ``test`` サブディレクトリに配置してコンポーネントに統合できます。本文書は主にこのターゲットベースのテストを扱います。

- モックでハードウェアの一部を抽象化する Linux ホストベースのユニットテスト。現在 Linux ホストテストはまだ開発中で、IDF コンポーネントのごく一部のみサポートします。ホスト上で IDF アプリを実行する詳細は、英語版の `ホストマシン上でアプリケーションを実行する <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/host-apps.html>`_ を参照してください。

通常のテストケース
------------------

ユニットテストはコンポーネントの ``test`` サブディレクトリに置きます。テストは C で書き、1 つの C ソースファイルに複数のテストケースを含められます。テストファイル名は "test" で始まります。

各テストファイルには ``unity.h`` とテスト対象 C モジュールのヘッダーをインクルードします。

テストは C ファイル内の関数として次の形式で追加します。

.. code-block:: c

    TEST_CASE("test name", "[module name]")
    {
            // Add test here
    }

- 第 1 引数はテストの説明的な名前です。
- 第 2 引数は角括弧内の識別子です。関連テストや特定属性のテストをグループ化するために使います。

.. note::
    各テストケースに ``UNITY_BEGIN()`` と ``​UNITY_END()`` を含む main を追加する必要はありません。``unity_platform.c`` が自動的に ``UNITY_BEGIN()`` を実行しテストケースを走らせ、``​UNITY_END()`` を呼びます。

``test`` サブディレクトリには :ref:`コンポーネント CMakeLists.txt <component-directories>` が必要です。テスト自体がコンポーネント（テストコンポーネント）だからです。ESP-IDF は ``unity`` コンポーネントの Unity フレームワークを使います。各テストコンポーネントは ``REQUIRES`` で ``unity`` をコンポーネント要件に指定する必要があります。通常、コンポーネントは :ref:`ソースを手動リスト <cmake-file-globbing>` しますが、コンポーネントテストでは要件が緩和され、``idf_component_register`` の ``SRC_DIRS`` の使用が推奨されます。

``test`` サブディレクトリの最小 ``CMakeLists.txt`` は次を含みます。

.. code:: cmake

    idf_component_register(SRC_DIRS "."
                           INCLUDE_DIRS "."
                           REQUIRES unity)

Unity でのテスト記述の詳細は http://www.throwtheswitch.org/unity を参照してください。


マルチデバイステストケース
--------------------------

通常のテストケースは 1 台の DUT（Device Under Test）で実行されます。しかし GPIO、SPI など通信が必要なコンポーネントは、通信相手の別デバイスが必要で通常テストでは検証できません。マルチデバイステストでは複数のテスト関数を書き、複数 DUT で実行します。

マルチデバイステストケースの例:

.. code-block:: c

    void gpio_master_test()
    {
        gpio_config_t slave_config = {
                .pin_bit_mask = 1 << MASTER_GPIO_PIN,
                .mode = GPIO_MODE_INPUT,
        };
        gpio_config(&slave_config);
        unity_wait_for_signal("output high level");
        TEST_ASSERT(gpio_get_level(MASTER_GPIO_PIN) == 1);
    }

    void gpio_slave_test()
    {
        gpio_config_t master_config = {
                .pin_bit_mask = 1 << SLAVE_GPIO_PIN,
                .mode = GPIO_MODE_OUTPUT,
        };
        gpio_config(&master_config);
        gpio_set_level(SLAVE_GPIO_PIN, 1);
        unity_send_signal("output high level");
    }

    TEST_CASE_MULTIPLE_DEVICES("gpio multiple devices test example", "[driver]", gpio_master_test, gpio_slave_test);

``TEST_CASE_MULTIPLE_DEVICES`` マクロでマルチデバイステストケースを宣言します。

- 第 1 引数はテストケース名。
- 第 2 引数はテストケースの説明。
- 第 3 引数以降、最大 5 つのテスト関数を定義でき、各関数が各 DUT で実行するテストのエントリポイントになります。

異なる DUT でのテスト実行には DUT 間の同期が必要なことがあります。UART 同期には ``unity_wait_for_signal`` と ``unity_send_signal`` を提供します。上記の例では、スレーブがマスタがレベルを設定した後に GPIO レベルを取得します。DUT の UART コンソールがプロンプトを出し、ユーザー操作が必要です。

DUT1（master）コンソール::

    Waiting for signal: [output high level]!
    Please press "Enter" key to once any board send this signal.

DUT2（slave）コンソール::

    Send signal: [output high level]!

DUT2 からシグナルが送られると、DUT1 で Enter を押す必要があります。すると DUT1 は ``unity_wait_for_signal`` からブロック解除され、GPIO レベルの変更を開始します。


マルチステージテストケース
--------------------------

通常のテストケースはリセットなしで終了することが期待されます（リセット発生の確認のみ必要な場合もあります）。特定の種類のリセット後に特定テストを走らせたいことがあります。たとえばディープスリープ復帰後のリセット理由が正しいかをテストしたい場合、まずディープスリープリセットを作り、その後リセット理由を確認する必要があります。これをサポートするため、マルチステージテストケースでテスト関数の集合を定義できます。

::

    static void trigger_deepsleep(void)
    {
        esp_sleep_enable_timer_wakeup(2000);
        esp_deep_sleep_start();
    }

    void check_deepsleep_reset_reason()
    {
        soc_reset_reason_t reason = esp_rom_get_reset_reason(0);
        TEST_ASSERT(reason == RESET_REASON_CORE_DEEP_SLEEP);
    }

    TEST_CASE_MULTIPLE_STAGES("reset reason check for deepsleep", "[{IDF_TARGET_PATH_NAME}]", trigger_deepsleep, check_deepsleep_reset_reason);

マルチステージテストケースはテスト関数のグループをユーザーに提示します。実行にはユーザー操作（ケース選択、ステージ選択）が必要です。

ターゲット別のテスト
--------------------

一部のテスト（特にハードウェア関連）はすべてのターゲットで実行できません。指定ターゲットでのみユニットテストを走らせる手順を以下に示します。

1. テストコードを ``!(TEMPORARY_)DISABLED_FOR_TARGETS()`` マクロで囲み、元のテストファイルに置くか、機能ごとにファイル分割します（すべてコンパイラで処理されること）。例::

      #if !TEMPORARY_DISABLED_FOR_TARGETS(ESP32, ESP8266)
      TEST_CASE("a test that is not ready for esp32 and esp8266 yet", "[]")
      {
      }
      #endif //!TEMPORARY_DISABLED_FOR_TARGETS(ESP32, ESP8266)

指定ターゲットでコンパイルしたいテストは、無効リストのターゲットを変更します。``soc_caps.h`` で説明できる一般概念でテスト無効化を制御することが推奨されます。そうしても一部のテストが未準備なら両方を使います（後で ``!(TEMPORARY_)DISABLED_FOR_TARGETS()`` を削除）。例::

      #if SOC_SDIO_SLAVE_SUPPORTED
      #if !TEMPORARY_DISABLED_FOR_TARGETS(ESP64)
      TEST_CASE("a sdio slave tests that is not ready for esp64 yet", "[sdio_slave]")
      {
          //available for esp32 now, and will be available for esp64 in the future
      }
      #endif //!TEMPORARY_DISABLED_FOR_TARGETS(ESP64)
      #endif //SOC_SDIO_SLAVE_SUPPORTED

2. 確実にサポートされないテストコード（ペリフェラルがまったくないなど）は ``DISABLED_FOR_TARGETS``、一時的またはランナー不足などで無効にする場合は ``TEMPORARY_DISABLED_FOR_TARGETS`` を使います。

非推奨になったターゲット別無効化の旧方法（明らかな欠点あり）:

- ``test/target`` フォルダにテストコードを置き CMakeLists.txt でターゲットフォルダを選ぶ方法は使わないでください。実装よりテストコードの再利用が多いためです。``test/esp32`` に置いて esp32s2 でビルドしないと、esp32s3 で再有効化するときにコード整理が困難になります。

- テスト項目の無効化に ``CONFIG_IDF_TARGET_xxx`` マクロをもう使わないでください。無効テストの追跡と再有効化が困難になります。ホワイトリスト ``#if CONFIG_IDF_TARGET_xxx`` よりブラックリスト ``#if !disabled`` が推奨されます。将来新ターゲット追加時に黙って無効化されません。ただしテスト実装では実装コードを選ぶために ``#if CONFIG_IDF_TARGET_xxx`` は許容されます。

  - テスト項目: 一部ターゲットで実行し他ではスキップ。例: SD 1-bit、SD 4-bit、SDSPI の 3 項目。SD ホストのない ESP32-S2 では SDSPI のみ有効。

  - テスト実装: 常に実行されるが方法が異なる。例: ESP8266 に SDIO PKT_LEN レジスタがない。テスト工程でスレーブから長さを得る場合、``#if CONFIG_IDF_TARGET_`` で保護した別実装で異なる読み取りができます。

    ただし ``#else`` マクロは避けてください。新ターゲット追加時にビルド段階で失敗し、メンテナーが実装を明示的に選ぶ必要があります。

ユニットテストアプリのビルド
----------------------------

esp-idf トップレベル README のセットアップ手順に従います。``IDF_PATH`` 環境変数が esp-idf トップディレクトリを指していることを確認します。

テストアプリディレクトリへ移動して設定とビルドします。

* ``idf.py menuconfig`` — ユニットテストアプリを設定。
* ``idf.py build`` — ユニットテストアプリをビルド。

ビルド完了後、チップへの書き込み手順が表示されます。``idf.py flash`` でビルド出力をすべて書き込めます。

ユニットテストの実行
--------------------

.. note::

    CI や連続実行には pytest ベースの `pytest-embedded <https://github.com/espressif/pytest-embedded>`_ フレームワークの利用を推奨します。詳細は `Pytest-embedded Docs <https://docs.espressif.com/projects/pytest-embedded/en/latest/>`_ と英語版の `pytest を使った ESP-IDF テスト <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/contribute/esp-idf-tests-with-pytest.html>`_ を参照してください。


フラッシュ後 {IDF_TARGET_NAME} をリセットするとユニットテストアプリが起動します。

アイドル時に Enter を押すと、利用可能なすべてのテストを含むテストメニューが表示されます。

::

    Here's the test menu, pick your combo:
    (1)     "esp_ota_begin() verifies arguments" [ota]
    (2)     "esp_ota_get_next_update_partition logic" [ota]
    (3)     "Verify bootloader image in flash" [bootloader_support]
    (4)     "Verify unit test app image" [bootloader_support]
    (5)     "can use new and delete" [cxx]
    (6)     "can call virtual functions" [cxx]
    (7)     "can use static initializers for non-POD types" [cxx]
    (8)     "can use std::vector" [cxx]
    (9)     "static initialization guards work as expected" [cxx]
    (10)    "global initializers run in the correct order" [cxx]
    (11)    "before scheduler has started, static initializers work correctly" [cxx]
    (12)    "adc2 work with wifi" [adc]
    (13)    "gpio master/slave test example" [ignore][misc][test_env=UT_T2_1][multi_device]
            (1)     "gpio_master_test"
            (2)     "gpio_slave_test"
    (14)    "SPI Master clockdiv calculation routines" [spi]
    (15)    "SPI Master test" [spi][ignore]
    (16)    "SPI Master test, interaction of multiple devs" [spi][ignore]
    (17)    "SPI Master no response when switch from host1 (SPI2) to host2 (SPI3)" [spi]
    (18)    "SPI Master DMA test, TX and RX in different regions" [spi]
    (19)    "SPI Master DMA test: length, start, not aligned" [spi]
    (20)    "reset reason check for deepsleep" [{IDF_TARGET_PATH_NAME}][test_env=UT_T2_1][multi_stage]
            (1)     "trigger_deepsleep"
            (2)     "check_deepsleep_reset_reason"

通常ケースはケース名と説明を表示します。マスタ/スレーブケースはサブメニュー（登録されたテスト関数名）も表示します。

テストケースは次のいずれかで実行できます。

- 引用符で囲んだテストケース名で単一ケースを実行
- テストケース番号で単一ケースを実行
- 角括弧のモジュール名でそのモジュールのすべてのケースを実行
- アスタリスクですべてのケースを実行

``[multi_device]`` と ``[multi_stage]`` タグは、マルチデバイス/マルチステージかをランナーに伝えます。``TEST_CASE_MULTIPLE_STAGES`` と ``TEST_CASE_MULTIPLE_DEVICES`` マクロが自動追加します。

マルチデバイステストケースを選ぶとサブメニューが表示されます。

::

    Running gpio master/slave test example...
    gpio master/slave test example
            (1)     "gpio_master_test"
            (2)     "gpio_slave_test"

DUT で実行するテストを選ぶ番号を入力します。

マルチステージテストケースも同様にサブメニューを表示します。

::

    Running reset reason check for deepsleep...
    reset reason check for deepsleep
            (1)     "trigger_deepsleep"
            (2)     "check_deepsleep_reset_reason"

初回は ``1`` を入力して第 1 ステージ（ディープスリープ起動）を実行します。DUT 再起動後に同じケースを選び ``2`` で第 2 ステージを実行します。最終ステージが成功し、それ以前のすべてのステージがリセットを起こした場合のみ合格です。

プロジェクト構造と自動化ワークフロー
------------------------------------

アプリケーションの構造とテストの出発点として `Github ESP Test Template <https://github.com/espressif/gh-esp-test-template>`_ プロジェクトが有用です。シミュレーションと実機の両方でのテスト設定と実行、GitHub CI ワークフローの例を示します。

より複雑なプロジェクトでは、コンポーネントごとに個別の test-apps に分割することが多いです。この場合 `IDF Build Apps <https://github.com/espressif/idf-build-apps>`_ でプロジェクト内のすべての test-app の検出とビルドを自動化できます。


.. _cache-compensated-timer:

キャッシュ補正タイマーによるコード計測
--------------------------------------

外部メモリ（SPI フラッシュ、SPI RAM など）の命令とデータは CPU の統合命令/データキャッシュ経由でアクセスされます。コードやデータがキャッシュにあるとアクセスは非常に高速（キャッシュヒット）です。

キャッシュにない場合、外部メモリから取得する必要があり（キャッシュミス）、CPU はストールサイクルを実行して待ちます。外部メモリアクセスは大幅に遅いため、実行速度はキャッシュヒット/ミス数に依存して変動します。

ビルドごとにコードとデータの配置が変わり、キャッシュアクセスに有利な配置（ミス最小化）もあります。技術的には実行速度に影響しますが、デバイス動作で平均化されるため通常は無視できます。

ベンチマーク（特にマイクロベンチマーク）ではキャッシュの影響が関係することがあります。実行間やビルド間で計測時間にばらつきが出ることがあります。ばらつきを減らす手法の一つは、計測対象のコード/データを IRAM/DRAM に配置することです。CPU は IRAM/DRAM に直接アクセスできキャッシュを介しません。ただし IRAM/DRAM サイズは限られるため常に可能とは限りません。

キャッシュ補正タイマーは IRAM/DRAM 配置の代替です。プロセッサ内部イベントカウンタでキャッシュミス時の待ち時間を算出し、壁時計時間から差し引きます。

  .. code-block:: c

    // Start the timer
    ccomp_timer_start();

    // Function to time
    func_code_to_time();

    // Stop the timer, and return the elapsed time in microseconds relative to
    // ccomp_timer_start
    int64_t t = ccomp_timer_stop();


制限として、計測するタスクはコアにピン留めする必要があります。コアごとに独立したイベントカウンタがあるためです。たとえばあるコアで ``ccomp_timer_start`` 後にスリープし、別コアで再開して ``ccomp_timer_stop`` すると無効になります。

.. _mocks:

モック
------

.. note::
    現在モックは Linux ホスト実行時に一部コンポーネントでのみ可能です。将来、IDF の主要コンポーネントをモック可能にする予定です。{IDF_TARGET_NAME} 上でのモックも含みます。

組み込みユニットテストの大きな問題はハードウェアへの強い依存です。特に上位層コンポーネントを {IDF_TARGET_NAME} 上で直接テストするのは次の理由で困難です。

- 下位コンポーネント/ハードウェア設定によるテスト信頼性の低下
- 下位の制限によるエッジケーステストの困難
- 多数の依存による挙動変化で根本原因特定が困難

テスト対象コンポーネントの依存をソフトウェア上で完全に差し替え（モック）できます。ESP-IDF は `CMock <https://www.throwtheswitch.org/cmock>`_ をコンポーネントとして統合し、CMake 関数で IDF コンポーネント全体（または一部）をモックできます。

理想はテスト対象のすべての依存をモックし、テスト環境がテスト対象とのすべての相互作用を完全制御できることです。すべてのモックが複雑/煩雑な場合は次の選択肢があります。

.. list::
    - テストにより多くの「実」IDF コードを含める。動作するが「実」コードへの依存が増え、失敗原因がテスト対象か実 IDF か判別しにくくなります。
    - テスト対象の設計を見直し、依存を減らすためコンポーネント分割を検討。負担に感じますがユニットテストが設計弱点を露わにし、将来の保守にも役立ちます。

CMock の動作とモックの作成・使用は ``cmock/CMock/docs/CMock_Summary.md`` を参照してください。

要件
^^^^^^

CMock によるモックにはホストに ``Ruby`` が必要です。現在モックは Linux ターゲットのみのため、後者の要件も満たす必要があります。

- ESP-IDF 要件を含む ESP-IDF のインストール
- システムパッケージ要件（``libbsd``、``libbsd-dev``）
- 十分新しい Linux または macOS と GCC
- アプリが依存するコンポーネントは Linux ターゲット（Linux/POSIX シミュレータ）でサポートされているか、モック可能である必要があります

Linux ターゲットで動くアプリは、アプリルート ``CMakeLists.txt`` で ``COMPONENTS`` を ``main`` に設定します。

.. code-block:: cmake

  set(COMPONENTS main)


これにより便宜上 ESP-IDF の全コンポーネントが自動組み込みされるのを防ぎます。

モックの作成
^^^^^^^^^^^^

モックコンポーネントが ESP-IDF に既にあれば、必要機能を満たせばすぐ使えます。`Linux モック対応（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/host-apps.html#component-linux-mock-support>`_ で既存モックを確認し、:ref:`adjustments_for_mocks` でモックコンポーネントを使います。

まだ無い場合はコンポーネントモックを作成します。元コンポーネントと同じ名前のコンポーネントを作成し、ビルドシステムに後から発見させます（:ref:`同名の複数コンポーネント <cmake-components-same-name>` 参照）。

コンポーネントモックでは次を指定します。

.. list::
    - モック生成対象関数を提供するヘッダー
    - 上記ヘッダーのインクルードパス
    - モックコンポーネントの依存（ヘッダーが他コンポーネントのファイルをインクルードする場合などに必要）

これらは IDF ビルド関数 ``idf_component_mock`` で指定します。``idf_component_get_property`` とタグ ``COMPONENT_OVERRIDEN_DIR`` で元コンポーネントディレクトリにアクセスし、``idf_component_mock`` でモック部分を登録します。

.. code:: none

    idf_component_get_property(original_component_dir <original-component-name> COMPONENT_OVERRIDEN_DIR)
    ...
    idf_component_mock(INCLUDE_DIRS "${original_component_dir}/include"
        REQUIRES freertos
        MOCK_HEADER_FILES ${original_component_dir}/include/header_containing_functions_to_mock.h)

コンポーネントモックには CMock 設定用 ``mock_config.yaml`` を含む別 ``mock`` ディレクトリが必要です。単純な ``mock_config.yaml`` の例:

  .. code-block:: yaml

    :cmock:
      :plugins:
        - expect
        - expect_any_args

CMock 設定 yaml の詳細は ``cmock/CMock/docs/CMock_Summary.md`` を参照してください。

コンポーネントモックは元を完全にモックする必要はありません。テストプロジェクトの依存と他コードから元コンポーネントへの依存がモックで満たされれば部分モックで十分です。IDF の ``tools/mocks`` の多くは部分モックです。

モック例は IDF の :idf:`tools/mocks` にあります。CMock で依存をモックしてテストする例（非網羅）:

- :component_file:`NVS Page クラスのユニットテスト <nvs_flash/host_test/nvs_page_test/README.md>`。
- :component_file:`esp_event のユニットテスト <esp_event/host_test/esp_event_unit_test/main/esp_event_test.cpp>`。

.. _adjustments_for_mocks:

ユニットテストでの調整
^^^^^^^^^^^^^^^^^^^^^^

ユニットテストは CMake に依存コンポーネントのモック（元をモックで上書き）を指示する必要があります。プロジェクト ``components`` にモックを置くか、ルート ``CMakeLists.txt`` に次の行でモックディレクトリを追加します。

  .. code:: cmake

    list(APPEND EXTRA_COMPONENT_DIRS "<mock_component_dir>")

どちらも ESP-IDF の既存コンポーネントをモックで上書きします。後者は IDF 提供モックを使う場合に便利です。

例として ``esp_event`` ホストユニットテストと :component_file:`esp_event/host_test/esp_event_unit_test/CMakeLists.txt` を参照してください。

アプリケーション例
--------------------

:example:`system/unit_test` は Unity でカスタムコンポーネントにユニットテストを追加する方法を {IDF_TARGET_NAME} 開発環境で示し、アサーション、テスト登録、``UNITY_BEGIN()`` と ``UNITY_END()`` マクロの使用を紹介します。

関連ドキュメント
----------------

- `VS Code での Unity によるユニットテスト <https://docs.espressif.com/projects/vscode-esp-idf-extension/en/latest/additionalfeatures/unit-testing.html>`__
