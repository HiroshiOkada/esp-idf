アプリケーション起動の流れ
============================

:link_to_translation:`en:[English]`

本ノートでは、ESP-IDF アプリケーションの ``app_main`` 関数が呼ばれるまでに起こる各種ステップを説明します。

起動プロセスの高レベルの流れは次のとおりです。

.. list::

    1. :ref:`first-stage-bootloader` が第 2 段階ブートローダーイメージをフラッシュオフセット {IDF_TARGET_CONFIG_BOOTLOADER_OFFSET_IN_FLASH} から RAM（IRAM と DRAM）へ読み込みます。

    2. :ref:`second-stage-bootloader` がパーティションテーブルとメインアプリイメージをフラッシュから読み込みます。メインアプリには RAM セグメントと、フラッシュキャッシュ経由でマップされる読み取り専用セグメントの両方が含まれます。

    :SOC_HP_CPU_HAS_MULTIPLE_CORES: 3. :ref:`application-startup` が実行されます。この時点で第 2 CPU と RTOS スケジューラが起動し、``main_task`` を実行して ``app_main`` の実行につながります。

    :not SOC_HP_CPU_HAS_MULTIPLE_CORES: 3. :ref:`application-startup` が実行されます。この時点で RTOS スケジューラが起動し、``main_task`` を実行して ``app_main`` の実行につながります。

以下の各節で、このプロセスを詳しく説明します。

.. _first-stage-bootloader:

第 1 段階（ROM）ブートローダー
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. only:: SOC_HP_CPU_HAS_MULTIPLE_CORES

    SoC リセット後、PRO CPU は直ちにリセットベクタコードを実行し始め、APP CPU はリセット状態で保持されます。起動中、PRO CPU がすべての初期化を行います。APP CPU のリセットは、アプリケーション起動コードの ``call_start_cpu0`` 関数で解除されます。リセットベクタコードは {IDF_TARGET_NAME} チップのマスク ROM にあり、変更できません。

.. only:: not SOC_HP_CPU_HAS_MULTIPLE_CORES

    SoC リセット後、CPU は直ちに初期化のために動作を開始します。リセットベクタコードは {IDF_TARGET_NAME} チップのマスク ROM にあり、変更できません。

リセットベクタから呼ばれる起動コードは、ブートストラップピンの状態を ``GPIO_STRAP_REG`` レジスタで確認してブートモードを決定します。リセット理由に応じて次が行われます。

.. list::

    :ESP_ROM_SUPPORT_DEEP_SLEEP_WAKEUP_STUB: #. ディープスリープからのリセット: ``RTC_CNTL_STORE6_REG`` の値が非ゼロで、``RTC_CNTL_STORE7_REG`` の RTC メモリ CRC が有効な場合、``RTC_CNTL_STORE6_REG`` をエントリポイントアドレスとして即ジャンプします。``RTC_CNTL_STORE6_REG`` がゼロ、または ``RTC_CNTL_STORE7_REG`` に無効な CRC がある、または ``RTC_CNTL_STORE6_REG`` 経由で呼ばれたコードが return した場合は、電源投入リセットと同様にブートを続行します。**注**: この時点でカスタムコードを実行するには、ディープスリープスタブ機構が用意されています。:doc:`ディープスリープスタブ <deep-sleep-stub>` のドキュメントを参照してください。

    #. 電源投入リセット、ソフトウェア SoC リセット、ウォッチドッグ SoC リセット: ``GPIO_STRAP_REG`` を確認し、カスタムブートモード（UART ダウンロードモードなど）が要求されているかを調べます。該当する場合、このカスタムローダーモードが ROM から実行されます。それ以外はソフトウェア CPU リセットによるものとみなしてブートを続行します。SoC ブートモードとその実行方法は {IDF_TARGET_NAME} データシートを参照してください。

    #. ソフトウェア CPU リセットとウォッチドッグ CPU リセット: eFuse 値に基づいて SPI フラッシュを設定し、フラッシュからコードの読み込みを試みます。このステップは次の段落で詳しく説明します。

.. note::

    - 通常のブートモードではこのとき RTC ウォッチドッグが有効になり、処理が中断または停止するとウォッチドッグが SoC を自動リセットしてブートを繰り返します。ストラップ GPIO の状態が変わっていると、SoC が新しいブートモードに入ることがあります。
    - チップのライフサイクル中に複数の Engineering Change Order（ECO）が行われることがあります。ROM の動作に影響しない変更（デジタルロジック修正、アナログ回路調整、製造プロセス最適化などに限定）であれば、ROM ファームウェアは通常変更されません。そのため、ブートログに出力される ROM バージョン番号は、実際のチップリビジョン番号より低くなることがあります。

.. only:: esp32

    第 2 段階ブートローダーのバイナリイメージは、フラッシュアドレス {IDF_TARGET_CONFIG_BOOTLOADER_OFFSET_IN_FLASH} から読み込まれます。英語版の `Secure Boot v1 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/secure-boot-v1.html>`_ を使っている場合、フラッシュの最初の 4 kB セクタはセキュアブート IV とブートローダーイメージのダイジェスト用です。それ以外ではこのセクタは未使用です。

.. only:: esp32s2

    第 2 段階ブートローダーのバイナリイメージは、フラッシュアドレス {IDF_TARGET_CONFIG_BOOTLOADER_OFFSET_IN_FLASH} から読み込まれます。このアドレスより前の 4 kB フラッシュセクタは未使用です。

.. only:: SOC_KEY_MANAGER_SUPPORTED

    第 2 段階ブートローダーのバイナリイメージは、フラッシュアドレス {IDF_TARGET_CONFIG_BOOTLOADER_OFFSET_IN_FLASH} から読み込まれます。このアドレスより前の 8 kB フラッシュセクタは、フラッシュ暗号化（AES-XTS）用のキーマネージャー向けに予約されています。

.. only:: not (esp32 or esp32s2 or SOC_KEY_MANAGER_SUPPORTED)

    第 2 段階ブートローダーのバイナリイメージは、オフセット {IDF_TARGET_CONFIG_BOOTLOADER_OFFSET_IN_FLASH} のフラッシュ先頭から読み込まれます。

.. TODO: describe application binary image format, describe optional flash configuration commands.

.. _second-stage-bootloader:

第 2 段階ブートローダー
^^^^^^^^^^^^^^^^^^^^^^^

ESP-IDF では、フラッシュオフセット {IDF_TARGET_CONFIG_BOOTLOADER_OFFSET_IN_FLASH} にあるバイナリイメージが第 2 段階ブートローダーです。第 2 段階ブートローダーのソースコードは ESP-IDF の :idf:`components/bootloader` にあります。第 2 段階ブートローダーは ESP-IDF でフラッシュレイアウトの柔軟性（パーティションテーブルの使用）を持たせ、フラッシュ暗号化、セキュアブート、OTA に関連する各種フローを可能にするために使われます。

第 1 段階（ROM）ブートローダーが第 2 段階ブートローダーの検査と読み込みを終えると、バイナリイメージヘッダー内の第 2 段階ブートローダーのエントリポイントへジャンプします。

第 2 段階ブートローダーは、既定ではオフセット {IDF_TARGET_CONFIG_PARTITION_TABLE_OFFSET} （``CONFIG_PARTITION_TABLE_OFFSET`` で設定可能）にあるパーティションテーブルを読みます。詳細は :doc:`パーティションテーブル <partition-tables>` を参照してください。ブートローダーは factory アプリパーティションと OTA アプリパーティションを探します。パーティションテーブルに OTA アプリパーティションがある場合、ブートローダーは ``otadata`` パーティションを参照してどれを起動するか決めます。詳細は英語版の `OTA <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ota.html>`_ を参照してください。

ESP-IDF ブートローダーで利用できる設定オプションの完全な説明は、:doc:`ブートローダー <bootloader>` を参照してください。

選択したパーティションについて、第 2 段階ブートローダーはフラッシュからバイナリイメージを 1 セグメントずつ読みます。

- 内部 :ref:`iram` または :ref:`dram` のロードアドレスを持つセグメントについては、内容をフラッシュからロードアドレスへコピーします。
- :ref:`drom` または :ref:`irom` 領域にロードアドレスがあるセグメントについては、フラッシュ MMU を設定してフラッシュからロードアドレスへの正しいマッピングを提供します。

.. only:: esp32

    第 2 段階ブートローダーは PRO CPU と APP CPU の両方に対してフラッシュ MMU を設定しますが、有効にするのは PRO CPU だけです。これは第 2 段階ブートローダーコードが APP CPU キャッシュが使うメモリ領域に読み込まれるためです。APP CPU 用キャッシュの有効化はアプリケーションに委ねられます。

すべてのセグメントの処理が終わる（コードが読み込まれ、フラッシュ MMU が設定される）と、第 2 段階ブートローダーはアプリケーションの整合性を検証し、バイナリイメージヘッダー内のアプリケーションエントリポイントへジャンプします。

.. _application-startup:

アプリケーション起動
^^^^^^^^^^^^^^^^^^^^

アプリケーション起動は、アプリの実行開始後から ``app_main`` が main タスク内で動き始めるまでのすべてをカバーします。これは 3 段階に分かれます。

- ハードウェアと基本 C ランタイム環境のポート初期化。
- ソフトウェアサービスと FreeRTOS のシステム初期化。
- main タスクの実行と ``app_main`` の呼び出し。

.. note::

   ESP-IDF アプリ初期化の全段階を理解する必要はしばしばありません。アプリケーション開発者の視点だけを知りたい場合は、:ref:`app-main-task` へ進んでください。

ポート初期化
------------

ESP-IDF アプリケーションのエントリポイントは :idf_file:`components/esp_system/port/cpu_start.c` の ``call_start_cpu0`` です。この関数は第 2 段階ブートローダーが実行し、return しません。

このポート層初期化関数は、基本 C ランタイム環境（CRT）を初期化し、SoC 内部ハードウェアの初期設定を行います。

.. list::

   - アプリ用に CPU 例外を再設定（アプリの割り込みハンドラー実行を許可し、:doc:`致命的なエラー <fatal-errors>` をアプリ向け設定どおり処理。ROM の簡易ハンドラーより複雑）
   - ``CONFIG_BOOTLOADER_WDT_ENABLE`` が設定されていなければ RTC ウォッチドッグタイマーを無効化
   - 内部メモリ（data と bss）を初期化
   - MMU キャッシュの設定を完了
   :SOC_SPIRAM_SUPPORTED: - 設定されていれば PSRAM を有効化
   - CPU クロックをプロジェクトで設定した周波数に設定
   :SOC_MEMPROT_SUPPORTED: - 設定されていればメモリ保護を初期化
   :esp32: - アプリヘッダー設定に基づきメイン SPI フラッシュを再設定（ESP-IDF V4.0 以前のブートローダー版との互換に必要。:ref:`bootloader-compatibility` を参照）
   :SOC_HP_CPU_HAS_MULTIPLE_CORES: - マルチコア実行に設定されていれば、他コアを起動し、同様のポート層初期化関数 ``call_start_cpu1`` 内でそちらの初期化完了も待機

.. only:: SOC_HP_CPU_HAS_MULTIPLE_CORES

    ``call_start_cpu0`` の実行が終わると、システム層初期化関数 ``start_cpu0`` （:idf_file:`components/esp_system/startup.c`）を呼びます。他のコアもポート層初期化を完了し、同ファイルの ``start_other_cores`` を呼びます。

.. only:: not SOC_HP_CPU_HAS_MULTIPLE_CORES

    ``call_start_cpu0`` の実行が終わると、システム層初期化関数 ``start_cpu0`` （:idf_file:`components/esp_system/startup.c`）を呼びます。

システム初期化
--------------

メインのシステム初期化関数は ``start_cpu0`` です。既定では weak リンクされ ``start_cpu0_default`` に結び付けられます。つまり、この関数をオーバーライドして追加の初期化ステップを入れられます。

主なシステム初期化段階には次が含まれます。

.. list::

   - 既定ログレベルが許す場合、このアプリケーションの情報（プロジェクト名、:ref:`app-version` など）をログ出力
   - ヒープアロケータを初期化（この時点までは割り当ては静的またはスタック上のみ）
   - esp_libc コンポーネントの syscall と時刻関数を初期化
   - ブラウンアウト検出器を設定
   - ``CONFIG_ESP_CONSOLE_UART`` のシリアルコンソール設定に従い libc の stdin、stdout、stderr を設定
   :esp32: - セキュリティ関連チェックを実行（この構成で焼くべき eFuse の焼成を含む。``CONFIG_SECURE_UART_ROM_DL_MODE`` による ESP32 V3 の ROM ダウンロードモード無効化、``CONFIG_ESP32_DISABLE_BASIC_ROM_CONSOLE`` を含む）
   :not esp32: - セキュリティ関連チェックを実行（この構成で焼くべき eFuse の焼成を含む。``CONFIG_SECURE_UART_ROM_DL_MODE`` による ROM ダウンロードモードの恒久的制限を含む）
   - SPI フラッシュ API サポートを初期化
   - グローバル C++ コンストラクタと ``__attribute__((constructor))`` 付き C 関数を呼び出し

二次システム初期化では個々のコンポーネントを初期化できます。コンポーネントの初期化関数が ``ESP_SYSTEM_INIT_FN`` マクロで注釈されていれば、二次初期化の一部として呼ばれます。コンポーネント初期化関数には望ましい初期化順を保証する優先度が割り当てられます。優先度は :component_file:`esp_system/system_init_fn.txt` とソース内の ``ESP_SYSTEM_INIT_FN`` 定義で照合されます。

.. _app-main-task:

main タスクの実行
-----------------

他のすべてのコンポーネントの初期化後、main タスクが作成され FreeRTOS スケジューラが動き始めます。

スケジューラ起動後に必要な追加初期化を行ったあと、main タスクはファームウェア内のアプリケーション提供関数 ``app_main`` を実行します。

``app_main`` を実行する main タスクは、固定の RTOS 優先度（最小より 1 つ高い）と ``CONFIG_ESP_MAIN_TASK_STACK_SIZE`` で設定可能なスタックサイズを持ちます。

.. only:: SOC_HP_CPU_HAS_MULTIPLE_CORES

   main タスクのコアアフィニティも設定可能です。``CONFIG_ESP_MAIN_TASK_AFFINITY``。

通常の FreeRTOS タスク（または組み込み C の ``main``）と異なり、``app_main`` タスクは return できます。return するとタスクはクリーンアップされ、他の RTOS タスクが通常どおりスケジュールされながらシステムは動作を続けます。したがって ``app_main`` は、他のアプリタスクを作成して return する関数としても、メインアプリケーションタスクそのものとしても実装できます。

.. only:: SOC_HP_CPU_HAS_MULTIPLE_CORES

    第 2 コアの起動
    ----------------

    APP CPU では、同様だがより単純な起動プロセスが行われます。

    システム初期化の実行中、PRO CPU 上のコードが APP CPU のエントリポイントを設定し、APP CPU のリセットを解除し、APP CPU 上のコードが起動したことを示すグローバルフラグが立つまで待ちます。完了後、APP CPU は :idf_file:`components/esp_system/port/cpu_start.c` の ``call_start_cpu1`` へジャンプします。

    PRO CPU が ``start_cpu0`` で初期化している間、APP CPU は ``start_cpu_other_cores`` を実行します。``start_cpu0`` と同様に weak リンクされ、既定は ``start_cpu_other_cores_default`` ですが、アプリケーションで別関数に置き換えられます。

    ``start_cpu_other_cores_default`` はコア固有のシステム初期化を行い、PRO CPU が FreeRTOS スケジューラを起動するまで待ち、その後 ``esp_startup_start_app_other_cores`` を実行します。これも weak リンクで、既定は ``esp_startup_start_app_other_cores_default`` です。

    既定の ``esp_startup_start_app_other_cores_default`` は何もせずビジーループで待機し、PRO CPU のスケジューラが割り込みを発行して APP CPU の RTOS スケジューラを起動するまで待ちます。
