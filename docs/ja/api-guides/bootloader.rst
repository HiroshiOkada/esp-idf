ブートローダー
==============

:link_to_translation:`en:[English]`

ESP-IDF の第 2 段階ブートローダーは、次の処理を行います。

1. 内部モジュールの最小限の初期設定をします。
2. 設定されている場合、英語版の `フラッシュ暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/flash-encryption.html>`_ と英語版の `Secure Boot <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/secure-boot-v2.html>`_ の機能を初期化します。
3. パーティションテーブルと ota_data（存在する場合）に基づいて、起動するアプリケーションパーティションを選びます。
4. このイメージを RAM（IRAM と DRAM）へ読み込み、読み込んだイメージへ制御を渡します。

ESP-IDF の第 2 段階ブートローダーは、フラッシュのアドレス {IDF_TARGET_CONFIG_BOOTLOADER_OFFSET_IN_FLASH} にあります。

ESP-IDF の第 2 段階ブートローダーを含む起動処理の全体は、英語版の `起動の流れ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/startup.html>`_ を参照してください。

.. _bootloader-compatibility:

ブートローダーの互換性
----------------------

リリースされたら、英語版の `新しいバージョンの ESP-IDF <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/versions.html>`_ へ更新することを推奨します。OTA（無線経由）の更新処理は、現場で新しいアプリを書き込めますが、新しいブートローダーは書き込めません。そのため、ブートローダーは、より新しいバージョンの ESP-IDF でビルドされたアプリを起動できます。

ブートローダーは、より古いバージョンの ESP-IDF のアプリを起動できません。既存製品の ESP-IDF を手動で更新し、アプリを古いバージョンへ戻す必要がある場合は、古い ESP-IDF のブートローダーバイナリも引き続き使ってください。

.. note::

    量産中の既存製品に対する OTA 更新を試験する場合は、量産で配布されているものと同じ ESP-IDF のブートローダーバイナリを必ず使って試験してください。

.. only:: esp32

    ESP-IDF V2.1 より前
    ^^^^^^^^^^^^^^^^^^^

    非常に古いバージョンの ESP-IDF（ESP-IDF V2.1 より前）でビルドされたブートローダーは、新しいバージョンと比べて、行うハードウェア設定が少ないです。これらの初期の ESP-IDF バージョンのブートローダーを使い、新しいアプリをビルドする場合は、設定オプション ``CONFIG_APP_COMPATIBLE_PRE_V2_1_BOOTLOADERS`` を有効にしてください。

    ESP-IDF V3.1 より前
    ^^^^^^^^^^^^^^^^^^^

    V3.1 より前の ESP-IDF でビルドされたブートローダーは、パーティションテーブルのバイナリにある MD5 チェックサムに対応していません。これらの ESP-IDF バージョンのブートローダーを使い、新しいアプリをビルドする場合は、設定オプション ``CONFIG_APP_COMPATIBLE_PRE_V3_1_BOOTLOADERS`` を有効にしてください。

    ESP-IDF V5.1 より前
    ^^^^^^^^^^^^^^^^^^^

    V5.1 より前の ESP-IDF でビルドされたブートローダーは、``CONFIG_ESP_SYSTEM_ESP32_SRAM1_REGION_AS_IRAM`` に対応していません。これらの ESP-IDF バージョンのブートローダーを使い、新しいアプリをビルドする場合は、このオプションを使わないでください。


SPI フラッシュの設定
^^^^^^^^^^^^^^^^^^^^

各 ESP-IDF アプリケーションまたはブートローダーの .bin ファイルには、``CONFIG_ESPTOOLPY_FLASHMODE``、``CONFIG_ESPTOOLPY_FLASHFREQ``、``CONFIG_ESPTOOLPY_FLASHSIZE`` を埋め込んだヘッダーがあります。これらは、起動時に SPI フラッシュを設定するために使われます。

英語版の `第 1 段階ブートローダー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/startup.html#first-stage-bootloader>`_ は、フラッシュから英語版の `第 2 段階ブートローダー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/startup.html#second-stage-bootloader>`_ のヘッダー情報を読み、その情報を使ってフラッシュから第 2 段階ブートローダーの残りを読み込みます。ただし、この時点のシステムクロックは設定値より低く、すべてのフラッシュモードに対応しているわけではありません。第 2 段階ブートローダーが動作を始めると、現在選択されているアプリバイナリのヘッダーから読んだ値でフラッシュを設定し直します。第 2 段階ブートローダー自身のヘッダーの値は使いません。これにより、OTA 更新で、使用中の SPI フラッシュ設定を変更できます。

.. only:: esp32

    ESP-IDF V4.0 より前のブートローダーは、ブートローダー自身のヘッダーを使って SPI フラッシュを設定していたため、更新でこれらの値を変更できませんでした。古いブートローダーとの互換性を保つため、アプリは起動時に、アプリのヘッダーにある設定を使ってフラッシュ設定を初期化し直します。

ログレベル
----------

ブートローダーの既定のログレベルは "Info" です。``CONFIG_BOOTLOADER_LOG_LEVEL`` オプションを設定すると、このレベルを上げたり下げたりできます。このログレベルは、アプリで使うログレベルとは別です（:doc:`/api-reference/system/log` を参照）。

ブートローダーのログを少なくすると、プロジェクト全体の起動時間をわずかに短縮できます。

工場出荷状態へのリセット
------------------------

更新に問題が起きたとき、動作が確認されている状態へデバイスを戻す手段があると便利なことがあります。

元の「工場出荷時」のデバイス設定へ戻し、ユーザー設定を消去するには、ブートローダーの設定項目 ``CONFIG_BOOTLOADER_FACTORY_RESET`` を設定します。

工場出荷状態へのリセットには、次の 2 つの方法があります。

- 1 つ以上のデータパーティションを消去します。``CONFIG_BOOTLOADER_DATA_FACTORY_RESET`` オプションで、工場出荷状態へのリセットを実行したときに消去するデータパーティションを指定できます。

  パーティション名は、読みやすくするための任意の空白を含む、カンマ区切りのリストで指定できます。例: ``nvs, phy_init, nvs_custom``。

  オプションで指定するパーティション名は、パーティションテーブルにある名前と同じにしてください。type が "app" のパーティションは、ここでは指定できません。

- "factory" アプリパーティションから起動します。``CONFIG_BOOTLOADER_OTA_DATA_ERASE`` オプションを有効にすると、工場出荷状態へのリセットのあと、デバイスは既定の "factory" アプリパーティションから起動します（パーティションテーブルに factory アプリパーティションがない場合は、代わりに既定の ota アプリパーティションが選ばれます）。このリセット処理では、現在選択されている OTA パーティションスロットを保持する OTA データパーティションを消去します。"factory" アプリパーティションのスロット（存在する場合）は OTA では更新されないため、ここへ戻すと「動作が確認されている」ファームウェアアプリケーションへ戻せます。

これらの設定オプションは、どちらか一方だけでも、両方でも、独立して有効にできます。

さらに、次の設定オプションがリセットの条件を制御します。

- ``CONFIG_BOOTLOADER_NUM_PIN_FACTORY_RESET`` - 工場出荷状態へのリセットを起動する入力 GPIO 番号です。リセット時に、この GPIO を Low または High（設定可能）にすると、リセットが起動します。

- ``CONFIG_BOOTLOADER_HOLD_TIME_GPIO`` - リセット／テストモードのための GPIO の保持時間です（既定は 5 秒）。リセット後、この時間だけ GPIO を保持し続けると、工場出荷状態へのリセット、またはテストパーティションの起動（該当する場合）が実行されます。

- ``CONFIG_BOOTLOADER_FACTORY_RESET_PIN_LEVEL`` - 工場出荷状態へのリセットを、GPIO の High と Low のどちらで起動するかを設定します。GPIO に内部プルアップがある場合、ピンをサンプルする前にプルアップが有効になります。ピンの内部プルアップの詳細は、{IDF_TARGET_NAME} のデータシートを参照してください。

.. only:: SOC_RTC_FAST_MEM_SUPPORTED

    アプリケーションが工場出荷状態へのリセットが起きたかを知る必要がある場合は、関数 :cpp:func:`bootloader_common_get_rtc_retain_mem_factory_reset_state` を呼べます。

    - 状態が true として読めた場合、関数はその状態を返し、工場出荷状態へのリセットが起きたことを示します。その後、関数は次回の判定のために状態を false へ戻します。
    - 状態が false として読めた場合、関数はその状態を返し、工場出荷状態へのリセットが起きていないか、この状態を保存しているメモリが無効であることを示します。

    この機能は、RTC FAST メモリの一部を予約します（``CONFIG_BOOTLOADER_SKIP_VALIDATE_IN_DEEP_SLEEP`` 機能と同じサイズです）。

.. only:: not SOC_RTC_FAST_MEM_SUPPORTED

    アプリケーションが、工場出荷状態へのリセットが起きたかを知る必要があることがあります。{IDF_TARGET_NAME} チップには RTC FAST メモリがないため、それを検出する API はありません。代わりの方法として、工場出荷状態へのリセットが起きたときにブートローダーが消去する NVS パーティションが必要です（このパーティションを ``CONFIG_BOOTLOADER_DATA_FACTORY_RESET`` に追加します）。この NVS パーティションに、アプリケーション側で増やす "factory_reset_state" トークンを作ります。"factory_reset_state" が 0 なら、工場出荷状態へのリセットが起きています。

.. _bootloader_boot_from_test_firmware:

テストファームウェアから起動する
--------------------------------

量産でのテスト用に特別なファームウェアアプリを書き、必要なときにこのファームウェアを起動できます。プロジェクトのパーティションテーブルには、このテストアプリ専用のアプリパーティションエントリが必要です。type は ``app``、subtype は ``test`` です（:doc:`/api-guides/partition-tables` を参照）。

専用のテストアプリファームウェアを実装するには、テストアプリ用に完全に別の ESP-IDF プロジェクトを作ります（ESP-IDF の各プロジェクトがビルドするのは 1 つのアプリだけです）。テストアプリはメインプロジェクトとは独立して開発および試験でき、量産テストのときに、メインプロジェクトのテストアプリパーティションのアドレスへ書き込むコンパイル済み .bin ファイルとして組み込めます。

メインプロジェクトのブートローダーでこの機能に対応するには、設定項目 ``CONFIG_BOOTLOADER_APP_TEST`` を設定し、次の 3 項目を設定します。

- ``CONFIG_BOOTLOADER_NUM_PIN_APP_TEST`` - テストパーティションを起動する GPIO 番号です。選んだ GPIO は、内部プルアップを有効にした入力として設定されます。リセット時に、この GPIO を Low または High（設定可能）にすると、起動が始まります。

  GPIO 入力を離し、デバイスを再起動すると、factory パーティションまたはいずれかの OTA アプリパーティションスロットを起動する、既定の起動シーケンスが再び有効になります。

- ``CONFIG_BOOTLOADER_HOLD_TIME_GPIO`` - リセット／テストモードのための GPIO の保持時間です（既定は 5 秒）。リセット後、この時間だけ GPIO を保持し続けると、工場出荷状態へのリセット、またはテストパーティションの起動（該当する場合）が実行されます。

- ``CONFIG_BOOTLOADER_APP_TEST_PIN_LEVEL`` - テストパーティションの起動を、GPIO の High と Low のどちらで始めるかを設定します。GPIO に内部プルアップがある場合、ピンをサンプルする前にプルアップが有効になります。ピンの内部プルアップの詳細は、{IDF_TARGET_NAME} のデータシートを参照してください。

ロールバック
------------

ロールバックとアンチロールバックの機能は、ブートローダーでも設定する必要があります。

英語版の `OTA API リファレンス <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ota.html>`_ にある、`アプリのロールバック <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ota.html#app-rollback>`_ と `アンチロールバック <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ota.html#anti-rollback>`_ の節を参照してください。

.. _bootloader-watchdog:

ウォッチドッグ
--------------

チップには、2 つのグループのウォッチドッグタイマーがあります。Main System Watchdog Timer (MWDT_WDT) と RTC Watchdog Timer (RTC_WDT) です。チップの電源が入ると、両方のウォッチドッグタイマーグループが有効になります。ただし、ブートローダーの中では両方とも無効になります。``CONFIG_BOOTLOADER_WDT_ENABLE`` が設定されている場合（既定の動作です）、RTC_WDT は再度有効になります。ブートローダーが有効になってから、ユーザーの main 関数が呼ばれるまでの時間を追跡します。この場合、RTC_WDT は動作し続け、9 秒以内にアプリケーションが正常に起動しないと、チップを自動でリセットします。この機能は、起動時の不安定な電源によるハングアップを防ぐのに特に役立ちます。

- タイムアウト時間は、``CONFIG_BOOTLOADER_WDT_TIME_MS`` を設定してブートローダーを再コンパイルすると調整できます。
- ブートローダー内の RTC ウォッチドッグは、``CONFIG_BOOTLOADER_WDT_ENABLE`` 設定を無効にしてブートローダーを再コンパイルすると無効にできます。これは推奨しません。
- アプリケーションで RTC_WDT がどのように使われるかは、英語版の `アプリケーションのハードウェアウォッチドッグタイマー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/wdts.html#app-hardware-watchdog-timers>`_ を参照してください。

.. _bootloader-size:

ブートローダーのサイズ
----------------------

{IDF_TARGET_MAX_BOOTLOADER_SIZE:default = "80 KB (0x14000 bytes)", esp32 = "48 KB (0xC000 bytes)", esp32s2, esp32s3, esp32c2, esp32c3, esp32c6, esp32h2, esp32h21, esp32p4 = "64 KB (0x10000 bytes)"}
{IDF_TARGET_MAX_PARTITION_TABLE_OFFSET:default = "0x11000", esp32 = "0xE000", esp32c5, esp32h4, esp32s31 = "0x17000", esp32c61 = "0x15000", esp32p4 = "0x13000"}
.. 上の値は次のように計算しています:
    フラッシュ先頭の 0x1000 + IDF_TARGET_MAX_BOOTLOADER_SIZE + 署名セクタ 0x1000 // esp32
    フラッシュ先頭の 0x0 + IDF_TARGET_MAX_BOOTLOADER_SIZE + 署名セクタ 0x1000 // esp32s2, esp32s3, esp32c2, esp32c3, esp32c6, esp32c61, esp32h2, esp32h21
    フラッシュ先頭の 0x2000 + IDF_TARGET_MAX_BOOTLOADER_SIZE + 署名セクタ 0x1000 // Key Manager に対応するターゲット: esp32c5, esp32h4, esp32p4, esp32s31

英語版の `フラッシュ暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/flash-encryption.html>`_ や Secure Boot など、追加のブートローダー機能を有効にするとき、特に ``CONFIG_BOOTLOADER_LOG_LEVEL`` を高いレベルに設定するときは、ブートローダーの .bin ファイルのサイズを監視することが重要です。

既定の ``CONFIG_PARTITION_TABLE_OFFSET`` の値 0x8000 を使う場合、サイズの上限は {IDF_TARGET_CONFIG_PARTITION_TABLE_OFFSET} バイトです。

ブートローダーのバイナリが大きすぎると、ブートローダーのビルドは "Bootloader binary size [..] is too large for partition table offset" というエラーで失敗します。それでもブートローダーのバイナリを書き込むと、{IDF_TARGET_NAME} は起動に失敗し、パーティションテーブルが無効であるか、ブートローダーのチェックサムが無効であるというエラーが記録されます。

回避する選択肢は次のとおりです。

- ブートローダーのコンパイラ最適化 （``CONFIG_BOOTLOADER_COMPILER_OPTIMIZATION``） を変更している場合は、"Size" に戻します。
- ブートローダーのログレベル （``CONFIG_BOOTLOADER_LOG_LEVEL``） を下げます。ログレベルを Warning、Error、または None にすると、最終的なバイナリサイズは大きく減ります（デバッグは難しくなることがあります）。
- ``CONFIG_PARTITION_TABLE_OFFSET`` を 0x8000 より大きい値に設定し、パーティションテーブルをフラッシュのより後ろに置きます。これでブートローダーに使える領域が増えます。:doc:`パーティションテーブル </api-guides/partition-tables>` の CSV ファイルに明示的なパーティションオフセットがある場合は、どのパーティションのオフセットも ``CONFIG_PARTITION_TABLE_OFFSET + 0x1000`` より低くならないように変更する必要があります（ESP-IDF に付属する既定のパーティション CSV ファイルも含まれます）。

Secure Boot V2 が有効な場合、ブートローダーは検証のために最初に固定サイズのバッファへ読み込まれるため、絶対的なバイナリサイズの上限 {IDF_TARGET_MAX_BOOTLOADER_SIZE}（4 KB の署名を除く）もあります。

ディープスリープからの高速起動
------------------------------

ブートローダーには ``CONFIG_BOOTLOADER_SKIP_VALIDATE_IN_DEEP_SLEEP`` オプションがあり、ディープスリープからの復帰時間を短縮できます（消費電力の削減に役立ちます）。このオプションは、``CONFIG_SECURE_BOOT`` オプションが無効なとき、または Secure Boot と一緒に ``CONFIG_SECURE_BOOT_INSECURE`` が有効なときに使えます。時間の短縮は、イメージの検証を省略することで実現します。

.. only:: SOC_RTC_FAST_MEM_SUPPORTED

    最初の起動時に、ブートローダーは起動するアプリケーションのアドレスを RTC FAST メモリへ保存します。ディープスリープから復帰したあと、このアドレスを使ってチェックなしでアプリケーションを再び起動するため、読み込みが大幅に速くなります。

.. only:: not SOC_RTC_FAST_MEM_SUPPORTED

    {IDF_TARGET_NAME} には RTC メモリがないため、実行中のパーティションをそこに保存できません。代わりに、正しいアプリケーションを選ぶためにパーティションテーブル全体を読みます。復帰時には、選ばれたアプリケーションがチェックなしで読み込まれるため、読み込みが大幅に速くなります。

カスタムブートローダー
----------------------

現在のブートローダーの実装では、プロジェクトがそれを拡張したり変更したりできます。方法は、フックを実装する方法と、上書きする方法の 2 つです。どちらも ESP-IDF の例の :example:`custom_bootloader` フォルダにあります。

* :example:`custom_bootloader/bootloader_hooks` は、ブートローダーの初期化へフックを接続する方法を示します。
* :example:`custom_bootloader/bootloader_override` は、ブートローダーの実装を上書きする方法を示します。

ブートローダーの領域では、ブートローダー内での実行に明示的に対応している場合を除き、ほかのコンポーネントのドライバーや関数は使えません。必要な機能は、プロジェクトの `bootloader_components` ディレクトリに置いてください（サイズが増えることに注意してください）。ブートローダーで使えるコンポーネントの例:

* :example:`storage/nvs/nvs_bootloader`

ブートローダーが大きくなりすぎると、既定でオフセット 0x8000 に書き込まれるパーティションテーブルと衝突することがあります。パーティションテーブルのオフセット （``CONFIG_PARTITION_TABLE_OFFSET``） の値を大きくし、パーティションテーブルをフラッシュのより後ろに置いてください。これでブートローダーに使える領域が増えます。

.. only:: SOC_RECOVERY_BOOTLOADER_SUPPORTED

    リカバリブートローダー
    ----------------------

    {IDF_TARGET_NAME} には、OTA 更新中のデバイスのセキュリティと信頼性を高めるため、ROM ブートローダーに実装されたリカバリブートローダーとアンチロールバックブートローダーの機能があります。

    リカバリブートローダーの機能により、ブートローダー自体を安全に OTA 更新できます。eFuse フィールド ``ESP_EFUSE_RECOVERY_BOOTLOADER_FLASH_SECTOR`` が設定されていると、リカバリブートローダーのフラッシュアドレス（セクタ単位）を指定します。{IDF_TARGET_CONFIG_BOOTLOADER_OFFSET_IN_FLASH} にあるプライマリブートローダーの読み込みに失敗すると、ROM ブートローダーはこのアドレスからリカバリブートローダーを読み込もうとします。

    - eFuse は、``espefuse`` を使うか、ユーザーアプリケーションで :cpp:func:`esp_efuse_set_recovery_bootloader_offset()` を呼ぶことで設定できます。
    - アドレスは ``CONFIG_BOOTLOADER_RECOVERY_OFFSET`` で設定できます。この値は、フラッシュのセクタサイズ（0x1000 バイト）の倍数である必要があります。この Kconfig オプションは、リカバリブートローダーが既存のパーティションと重ならないようにします。
    - eFuse フィールドは、オフセットをセクタ単位で保存します。最大値 ``0xFFF`` に設定すると、この機能は無効になります。
    - ``CONFIG_BOOTLOADER_RECOVERY_OFFSET`` にあるリカバリブートローダーのイメージは、既定では書き込まれません。OTA 更新処理の一部として書き込めます。

    次の例は、プライマリブートローダーの読み込みに失敗し、代わりにリカバリブートローダーが読み込まれたときのブートローダーのログです。

    .. code-block:: none

        ESP-ROM:esp32c5-eco2-20250121
        Build:Jan 21 2025
        rst:0x1 (POWERON),boot:0x18 (SPI_FAST_FLASH_BOOT)
        invalid header: 0xffffffff
        invalid header: 0xffffffff
        invalid header: 0xffffffff
        PRIMARY - FAIL
        Loading RECOVERY Bootloader...
        SPI mode:DIO, clock div:1
        load:0x408556b0,len:0x17cc
        load:0x4084bba0,len:0xdac
        load:0x4084e5a0,len:0x3140
        entry 0x4084bbaa

        I (46) boot: ESP-IDF v6.0-dev-172-g12c5d730097-dirty 2nd stage bootloader
        I (46) boot: compile time May 22 2025 12:41:59
        I (47) boot: chip revision: v1.0
        I (48) boot: efuse block revision: v0.1
        I (52) boot.esp32c5: SPI Speed      : 80MHz
        I (55) boot.esp32c5: SPI Mode       : DIO
        I (59) boot.esp32c5: SPI Flash Size : 4MB
        I (63) boot: Enabling RNG early entropy source...
        I (67) boot: Partition Table:
        ...

    .. only:: SOC_BOOTLOADER_ANTI_ROLLBACK_SUPPORTED

        アンチロールバック機能
        ^^^^^^^^^^^^^^^^^^^^^^

        アンチロールバック機能は、脆弱性がある可能性のある古いブートローダーのバージョンへダウングレードすることを防ぎます。ブートローダーのヘッダーには、``CONFIG_BOOTLOADER_SECURE_VERSION`` で定義されるセキュリティバージョンが含まれます。``EFUSE_BOOTLOADER_ANTI_ROLLBACK_EN`` が設定されていると、ROM ブートローダーはこのバージョンを ``EFUSE_BOOTLOADER_ANTI_ROLLBACK_SECURE_VERSION`` に保存された値と比較します。eFuse の値以上のバージョンを持つブートローダーだけが起動を許可されます。

        - ``EFUSE_BOOTLOADER_ANTI_ROLLBACK_SECURE_VERSION_UPDATE_IN_ROM`` が設定されていると、ROM ブートローダーは eFuse のセキュアバージョンを更新できます。
        - セキュアバージョンの値は、新しいブートローダーのバージョンが配布されるにつれて増加し、減らすことはできません。
        - ROM ブートローダーで eFuse のセキュアバージョンが更新されない場合、アプリケーションは :cpp:func:`esp_efuse_write_field_blob` 関数を使って更新できます。

    関連する eFuse
    ^^^^^^^^^^^^^^

    .. list::

        - ``EFUSE_RECOVERY_BOOTLOADER_FLASH_SECTOR`` （12 ビット）: リカバリブートローダーのフラッシュセクタアドレスです。既定値は 0（無効）です。ほかの値を設定すると有効になり、0xFFF にすると恒久的に無効になります。
        :SOC_BOOTLOADER_ANTI_ROLLBACK_SUPPORTED: - ``EFUSE_BOOTLOADER_ANTI_ROLLBACK_EN`` （1 ビット）: ROM ブートローダーでのアンチロールバック確認を有効にします。
        :SOC_BOOTLOADER_ANTI_ROLLBACK_SUPPORTED: - ``EFUSE_BOOTLOADER_ANTI_ROLLBACK_SECURE_VERSION`` （4 ビット）: アンチロールバック保護のセキュアバージョンです。ビットがセットされるにつれて値は増加します。0x0、0x1、0x3、0x7、0xF の順です。
        :SOC_BOOTLOADER_ANTI_ROLLBACK_SUPPORTED: - ``EFUSE_BOOTLOADER_ANTI_ROLLBACK_SECURE_VERSION_UPDATE_IN_ROM`` （1 ビット）: ROM ブートローダーが eFuse のセキュアバージョンを更新することを許可します。

    .. note::

        これらの機能を使い、OTA 更新中のデバイスのセキュリティと信頼性を高めてください。eFuse のプログラミングは慎重に計画してください。これらの設定は恒久的で、将来の更新戦略に影響することがあります。
