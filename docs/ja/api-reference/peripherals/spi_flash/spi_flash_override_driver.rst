既定のチップドライバーの上書き
================================

:link_to_translation:`en:[English]`

.. warning::

    SPI フラッシュチップドライバーのカスタマイズは「上級者向け」機能とみなされます。ユーザーは自己責任でのみ行ってください（下記の注意を参照）。

    SPI フラッシュドライバーの初期化（:cpp:func:`esp_flash_init`）中に、ドライバーが既定のチップドライバーリストを反復し、現在接続されているフラッシュチップを正しくサポートできるチップドライバーを決定するチップ検出ステップがあります。既定のチップドライバーは ESP-IDF が提供するため、ESP-IDF の各バージョンとともに更新されます。ただし ESP-IDF は独自のチップドライバーのカスタマイズも許可しています。

チップドライバーをカスタマイズする際の注意点:

    1. 非公開の ESP-IDF 関数に依存する必要がある場合があり、ESP-IDF バージョン間でわずかに変更される可能性があります。一方でそれらの変更はドライバーに有用なバグ修正になることも、破壊的変更（コードが壊れる）になることもあります。
    2. ほかのチップドライバーへの ESP-IDF のバグ修正は、カスタムチップドライバーに自動適用されません。
    3. フラッシュの保護が適切に処理されないと、ランダムな信頼性の問題が発生する可能性があります。
    4. より多くのチップをサポートする新しい ESP-IDF バージョンに更新する場合、新しいチップドライバーをカスタムチップドライバーリストに手動で追加する必要があります。さもないとドライバーは提供したカスタムリスト内のドライバーのみを検索します。


カスタムチップドライバーの作成と ESP-IDF 既定ドライバーリストの上書き手順
--------------------------------------------------------------------------

ブートローダーフラッシュドライバー
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ESP チップが正常に起動できるようブートローダードライバーを実装する場合は、この部分を注意深く読んでください。誤ったコードは ESP チップの起動失敗やランダムな問題の原因になります。ブートローダーの問題は OTA では修正できません。変更を加える前に以下を十分に理解してください。

現時点でブートローダーで上書きする部分は 2 つあります。``bootloader_flash_unlock`` と ``bootloader_flash_qe_support_list`` （およびそのサイズ）です。以下のセクションを参照してください。

すべてのコマンドが正常に送信され認識されることを確認してください。フラッシュが未知のコマンドを受け取ると、黙って無視して保護を再有効化せずに動作を続けることがあります。これにより誤書き込み、誤消去、ロックの問題につながる可能性があります。

ブートローダーフラッシュドライバー関数はすべてブートローダー用コンポーネントに置かれ、``bootloader_components`` の下に配置する必要があります。例: :example:`storage/custom_flash_driver/bootloader_components/`。``bootloader_components`` 下のコンポーネントのみがブートローダーのコンポーネントリストに自動追加されます。

コンポーネントの ``CMakeLists.txt`` にはわずかな違いがあります。カスタマイズしたフラッシュ関数は既存の weak 関数を上書きすることで有効になります。ブートローダーにリンクするには、``CMakeLists.txt`` で上書き関数に対してリンカ引数 ``-u`` を使います。:example_file:`storage/custom_flash_driver/bootloader_components/bootloader_flash/CMakeLists.txt` を参照してください。

ブートローダーフラッシュのアンロック
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

``bootloader_flash_unlock`` 関数はフラッシュ書き込み保護を解除するために使われます。つまりフラッシュが誤ってロックされた場合、IDF がアンロックできるようにします。既定では、アンロック関数は QE ビットを除き、ステータスレジスタとコンフィギュレーションレジスタのすべてのビットをクリアします。

QE ビットは変更しないでください。さもないと QUAD モードでチップが動作しません。

下記の既定ケースを確認してください。フラッシュの動作が異なる場合は修正が必要です。

``components/bootloader_support/bootloader_flash/src/bootloader_flash.c`` の ``bootloader_flash_unlock_default`` をカスタムコンポーネントフォルダ内のファイルにコピーしてから修正することから始められます。関数は ``bootloader_flash_unlock`` にリネームして IDF ブートローダー関数を上書きします。例: :example_file:`storage/custom_flash_driver/bootloader_components/bootloader_flash/bootloader_flash_unlock_custom.c`。

その後、``bootloader_flash_unlock`` の実装が IDF 既定のものの代わりにリンクされます。IDF 既定は weak シンボルとして宣言されています。IDF 第 2 ステージブートローダーが起動するとき、``bootloader_flash_unlock`` の実装が実行されます。関数が本当にリンクされているか確認するには ``CONFIG_BOOTLOADER_LOG_LEVEL_DEBUG`` を有効にすると ``Using overridden bootloader_flash_unlock`` ログが表示されます。

既定関数には 3 つの一般的な動作が含まれます。まず確認してください。

- ケース 1（**既定**）: フラッシュチップの QE ビットがステータスレジスタ 2 の bit 1 にあり、コマンド 01H（WRSR）の後の 2 バイト目で書き込まれる場合。これは既定の動作と一致するため、追加の作業は不要です。
- ケース 2: フラッシュチップの QE ビットがステータスレジスタ 2 の bit 1 にあり、コマンド 31H で書き込まれる場合（ケース 1 の 01H + 2 バイト書き込みには対応せず）。この場合、チップ ID を :cpp:func:`is_qe_bit_in_bit1_at_reg2` 関数に追加します。例:

.. code-block:: c

    IRAM_ATTR bool is_qe_bit_in_bit1_at_reg2(const esp_rom_spiflash_chip_t* chip)
    {
        bool ret = true;
        switch (chip->device_id) {
        /****GD series***/
        case 0xC84016:
        case 0xC84017:
        case 0xC84018:
            break;
        /**** your flash series ****/
        case /*your flash ID*/:
            break;
        default:
            ret = false;
        }
        return ret;
    }

- ケース 3: フラッシュチップの QE ビットがステータスレジスタ 1 の bit 6 にあり、コマンド 01H で書き込める場合。チップ ID を :cpp:func:`is_qe_bit_in_bit6_at_reg1` 関数に追加する必要があります。例:

.. code-block:: c

    IRAM_ATTR bool is_qe_bit_in_bit6_at_reg1(const esp_rom_spiflash_chip_t* chip)
    {
        bool ret = true;
        switch (chip->device_id) {
        /***ISSI series***/
        case 0x9D4016:
        case 0x9D4017:
            break;

        /***MXIC series***/
        case 0xC22016:
        case 0xC22017:
            break;

        /****your flash series***/
        case /*your flash ID*/:
            break;
        default:
            ret = false;
        }
        return ret;
    }

- ケース 4: 上記 3 ケースでカバーできない場合は、``bootloader_flash_unlock`` 関数に別の ``if`` ブロックと対応する動作関数を追加してください。``if`` ブロック内の判定関数は ``is_qe_bit_in_bit_x_at_reg_x_`` のような名前にすることを推奨します（x は動作を表す）。例は :example_file:`storage/custom_flash_driver/bootloader_components/bootloader_flash/bootloader_flash_unlock_custom.c` を参照してください。

ブートローダーフラッシュ Quad モードサポート
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ポインタ ``bootloader_flash_qe_support_list`` は、ブートローダー内で反復し、フラッシュチップを QUAD モードで動作させる正しい動作を選ぶために使われます。フラッシュを QUAD モードで動作させるには、フラッシュステータスレジスタの QE ビットを有効にする必要があります。QUAD モードでフラッシュチップを使う場合はこの部分を読み、必要な変更を実装してください。

* ケース 1: QE ビットがステータスレジスタ 2 の bit 1 にありコマンド 31H で書き込まれる場合、これは既定の動作のため何もする必要はありません。
* ケース 2: QE ビットの位置が異なる、または別のコマンドが必要な場合。独自のサポートを追加してください。

独自のサポートを追加するには、`flash_qio_mode.c <https://github.com/espressif/esp-idf/blob/master/components/bootloader_support/bootloader_flash/src/flash_qio_mode.c>`_ から ``bootloader_flash_qe_support_list_user`` 関数をファイルにコピーし、``bootloader_flash_qe_support_list`` にリネームします。対応する ``bootloader_flash_qe_list_count`` も定義してください。

フラッシュチップの名前、ID、レジスタ書き込み関数などを ``bootloader_flash_qio_support_list`` に追加します。``bootloader_read_status_8b_rdsr`` など既存の関数を再利用できます。

既存の関数だけでは不十分な場合は、``bootloader_execute_flash_command`` を使って独自の関数（``bootloader_read_status_otp_mode_8b`` や ``bootloader_write_status_otp_mode_8b`` など）を定義できます。例は `bootloader_flash_custom.c <https://github.com/espressif/esp-flash-drivers/tree/main/esp_flash_nor/bootloader_flash_driver/bootloader_flash_custom.c>`_ を参照してください。

まとめると:

.. code-block:: c

    const DRAM_ATTR bootloader_qio_info_t bootloader_flash_qe_support_list_user[] = {
        /*   Manufacturer,   mfg_id, flash_id, id mask, Read Status,                Write Status,               QIE Bit */
        { "MXIC",        0xC2,   0x2000, 0xFF00,    bootloader_read_status_8b_rdsr,        bootloader_write_status_8b_wrsr,       6 },
        { "ISSI",        0x9D,   0x4000, 0xCF00,    bootloader_read_status_8b_rdsr,        bootloader_write_status_8b_wrsr,       6 },
        { "WinBond",     0xEF,   0x4000, 0xFF00,    bootloader_read_status_16b_rdsr_rdsr2, bootloader_write_status_16b_wrsr,      9 },
        { "GD",          0xC8,   0x4000, 0xFFFF,    bootloader_read_status_16b_rdsr_rdsr2, bootloader_write_status_16b_wrsr,      9 },
        { "XM25QU64A",   0x20,   0x3817, 0xFFFF,    bootloader_read_status_8b_xmc25qu64a,  bootloader_write_status_8b_xmc25qu64a, 6 },
        { "TH",          0xCD,   0x6000, 0xFF00,    bootloader_read_status_16b_rdsr_rdsr2, bootloader_write_status_16b_wrsr,      9 },
        { "EON",         0x1C,   0x7000, 0xFF00,    bootloader_read_status_otp_mode_8b,    bootloader_write_status_otp_mode_8b,   6 },

        /* Final entry is default entry, if no other IDs have matched

            This approach works for chips including:
            GigaDevice (mfg ID 0xC8, flash IDs including 4016),
            FM25Q32 (QOUT mode only, mfg ID 0xA1, flash IDs including 4016)
            BY25Q32 (mfg ID 0x68, flash IDs including 4016)
        */
        { NULL,          0xFF,    0xFFFF, 0xFFFF,   bootloader_read_status_8b_rdsr2,       bootloader_write_status_8b_wrsr2,      1 },
    };
    const DRAM_ATTR bootloader_qio_info_t* bootloader_flash_qe_support_list = bootloader_flash_qe_support_list_user;
    uint8_t DRAM_ATTR bootloader_flash_qe_list_count = (sizeof(bootloader_flash_qe_support_list_user) / sizeof(bootloader_qio_info_t));

アプリケーションフラッシュドライバー
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

汎用フラッシュドライバー
~~~~~~~~~~~~~~~~~~~~~~~~

アプリケーションのフラッシュドライバーはデータの読み書き、消去、保存に使われます。OTA などの高度な機能もサポートします。以下は特定のフラッシュモデル向けにドライバーをカスタマイズする手順です。

- ステップ 1: `default_registered_chips` の最後の項目は `generic chip driver <https://github.com/espressif/esp-idf/blob/master/components/spi_flash/spi_flash_chip_generic.c>`_ であるべきです。フラッシュチップが上記のどのチップドライバーとも一致しない場合、汎用ドライバーが使われます。フラッシュと汎用ドライバーの動作の差異（異なるコマンド、ダミーサイクル、データバイト、ステータスレジスタなど）を確認してください。
- ステップ 2: 汎用ドライバーと異なる点があれば、独自のチップドライバーを実装する必要があります。``spi_flash_chip_<vendor>.c`` という新しいファイルを作成し、特定の動作を実装します。出発点として ``esp_flash_chip_generic`` 構造体をコピーします。``esp_flash_chips/spi_flash_chip_generic.h`` をインクルードしてください。例は `esp_flash_nor <https://github.com/espressif/esp-flash-drivers/tree/main/esp_flash_nor/>`_ です。

  .. note::

      チップドライバーのヘッダーファイルは ``esp_flash_chips/`` ディレクトリ（例: ``components/spi_flash/include/esp_flash_chips/``）にあります。これらは **半公開** で、カスタムチップドライバーを実装する上級者向けですが、**安定 API とはみなされず**、予告なく変更される可能性があります。

- ステップ 3: 差異のある関数を実装し、``spi_flash_chip_t`` からそれらを指します。フラッシュの動作が汎用と同じ部分はカスタマイズせず汎用ドライバー関数を保持してください。異なる部分だけ実装します。例:

.. important::

    サスペンド対応フラッシュ（``CONFIG_SPI_FLASH_AUTO_SUSPEND`` の有効化）は、フラッシュハードウェア設計の違いにより慎重かつ体系的にテストする必要があります。量産でサスペンド機能を使う場合は、`Espressif の営業チーム <https://www.espressif.com/en/contact-us/sales-questions>`_ に連絡してください。

.. code-block:: c

    const DRAM_ATTR spi_flash_chip_t esp_flash_chip_eon = {
        .name = chip_name,
        .timeout = &spi_flash_chip_generic_timeout,  /*<! default behavior*/
        .probe = spi_flash_chip_eon_probe,   /*<! EON specific */
        .reset = spi_flash_chip_generic_reset,
        .detect_size = spi_flash_chip_generic_detect_size,
        .erase_chip = spi_flash_chip_generic_erase_chip,
        .erase_sector = spi_flash_chip_generic_erase_sector,
        .erase_block = spi_flash_chip_generic_erase_block,
        .sector_size = 4 * 1024,
        .block_erase_size = 64 * 1024,

        .get_chip_write_protect = spi_flash_chip_generic_get_write_protect,
        .set_chip_write_protect = spi_flash_chip_generic_set_write_protect,

        .num_protectable_regions = 0,
        .protectable_regions = NULL,
        .get_protected_regions = NULL,
        .set_protected_regions = NULL,

        .read = spi_flash_chip_generic_read,
        .write = spi_flash_chip_generic_write,
        .program_page = spi_flash_chip_generic_page_program,
        .page_size = 256,
        .write_encrypted = spi_flash_chip_generic_write_encrypted,

        .wait_idle = spi_flash_chip_generic_wait_idle,
        .set_io_mode = spi_flash_chip_eon_set_io_mode,
        .get_io_mode = spi_flash_chip_eon_get_io_mode,

        .read_reg = spi_flash_chip_generic_read_reg,
        .yield = spi_flash_chip_generic_yield,
        .sus_setup = spi_flash_chip_eon_suspend_cmd_conf,
        .get_chip_caps = spi_flash_chip_eon_get_caps,
    };

.. note::

    - 独自のフラッシュチップドライバーを書くとき、``spi_flash_chip_***(vendor)_get_caps`` 経由でフラッシュチップの能力を設定し、関数ポインタ ``get_chip_caps`` を ``spi_flash_chip_***_get_caps`` 関数に向けることで保護できます。手順は次のとおりです。

        1. フラッシュのデータシートを確認し、フラッシュチップが ``spi_flash_caps_t`` に列挙された能力を持つか確認してください。
        2. ``spi_flash_chip_***(vendor)_get_caps`` という関数を書きます。下の例を参考にしてください（フラッシュが ``suspend`` と ``read unique id`` をサポートする場合）。
        3. ポインタ ``get_chip_caps`` （``spi_flash_chip_t`` 内）を ``spi_flash_chip_***_get_caps`` に向けます。

        .. code-block:: c

            spi_flash_caps_t spi_flash_chip_***(vendor)_get_caps(esp_flash_t *chip)
            {
                spi_flash_caps_t caps_flags = 0;
                // 32-bit address flash is not supported
                caps_flags |= SPI_FLAHS_CHIP_CAP_SUSPEND;
                // Read flash unique id
                caps_flags |= SPI_FLASH_CHIP_CAP_UNIQUE_ID;
                return caps_flags;
            }

        .. code-block:: c

            const spi_flash_chip_t esp_flash_chip_eon = {
                // Other function pointers
                .get_chip_caps = spi_flash_chip_eon_get_caps,
            };

    - 実装例は :example:`storage/custom_flash_driver` も参照できます。この例は既定のチップドライバーリストを上書きする方法を示します。

- ステップ 4: ヘッダーファイル（例: ``spi_flash_chip_<vendor>.h``）を作成し、構造体を ``extern`` で宣言して、他のコンポーネントやソースから再利用できるようにします。すべてのチップドライバー（ソースとヘッダー）をチップドライバーコンポーネントにまとめます。コンポーネントの ``CMakeLists.txt`` にインクルードパスとソースファイルを追加します。

- ステップ 5: ``linker.lf`` は、キャッシュ無効時に使うすべてのチップドライバーを内部 RAM に置くために使われます。詳細は `リンカスクリプト生成 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/linker-script-generation.html>`_ を参照してください。追加したすべてのソースファイルがこのファイルでカバーされていることを確認してください。

- ステップ 6: プロジェクトに新しいコンポーネント（例: ``custom_chip_driver``）を追加します。``custom_chip_driver/chip_drivers.c`` の ``default_registered_chips`` にチップオブジェクトを列挙します。次に ``CONFIG_SPI_FLASH_OVERRIDE_CHIP_DRIVER_LIST`` 設定オプションを有効にします。これにより ESP-IDF が提供する既定のチップドライバーリスト（``default_registered_chips``）のコンパイルとリンクが防止され、代わりにリンカーが同じ名前の構造体（``default_registered_chips``）をユーザーが提供するものから検索します。:example_file:`storage/custom_flash_driver/components/custom_chip_driver/chip_drivers.c` を参照できます。

- ステップ 7: プロジェクトをビルドすると、新しいフラッシュドライバーが使用されていることがわかります。

ハイパフォーマンスフラッシュ実装
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ハイパフォーマンスモードは 80 MHz を超える周波数で動作します。フラッシュのデータシートの *DC Characteristics* セクションを確認し、80 MHz を超える周波数に到達できるアプローチを特定してください。一部の動作は `high performance file <https://github.com/espressif/esp-idf/blob/master/components/spi_flash/spi_flash_hpm_enable.c>`_ に既に定義されています。フラッシュが指定された動作を満たす場合は、``bootloader_flash_unlock`` セクションで紹介したようにリストを拡張してください。フラッシュの動作が異なる場合は新しい動作を追加し、動作テーブル ``spi_flash_hpm_enable_list`` を上書きしてください。

.. important::

    80 MHz を超える周波数に設定したフラッシュは、厳しいタイミング要件のため慎重にテストする必要があります。量産でハイパフォーマンスモード機能を使う場合は、`Espressif の営業チーム <https://www.espressif.com/en/contact-us/sales-questions>`_ に連絡してください。

例
---

:example:`storage/custom_flash_driver` を参照してください。`external component <https://github.com/espressif/esp-flash-drivers/tree/main/esp_flash_nor>`_ を使ってカスタムフラッシュのサポートとカスタムドライバーの実装を追加する一方、本ドキュメントは主に IDF ドライバーの上書き方法の説明に焦点を当てています。
