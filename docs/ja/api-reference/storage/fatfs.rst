==============================
FAT ファイルシステムのサポート
==============================

:link_to_translation:`en:[English]`

ESP-IDF は、`FatFs <http://elm-chan.org/fsw/ff/00index_e.html>`__ ライブラリを使い、FatFs コンポーネントを通じて FAT ファイルシステムを扱います。FAT ファイルシステムのボリュームをマウントしたあと、VFS 層が標準 C ライブラリと POSIX のファイル API を公開します。

.. note::

    FatFs という言葉は曖昧です。ファイルシステム自体、上流のライブラリ、ESP-IDF のコンポーネントのいずれも指すことがあるためです。この文書では、区別のため次の用語を使います。

    - **FAT ファイルシステム**: ディスク上の FAT 形式（FAT12/FAT16/FAT32）と exFAT（:ref:`任意の exFAT サポート <fatfs-optional-exfat-support>` を参照）。
    - **FatFs ライブラリ**: ESP-IDF が使う上流の `FatFs ライブラリ <http://elm-chan.org/fsw/ff/00index_e.html>`__。
    - **FatFs コンポーネント**: FatFs ライブラリを包む ESP-IDF の統合層（マウントの補助関数、ラッパー、関連 API）で、:component:`fatfs` にあります。

    この文書に関係する他の用語は、:ref:`用語集 <fatfs-glossary>` の節で説明します。

.. _fatfs-mount-and-use:

FatFs のマウントと使用
----------------------

FatFs コンポーネントは、VFS 層を通じてファイルシステムをマウントする便宜的なラッパーを提供します。ほとんどの用途では、ファイルシステムを手動でマウントするのではなく、これらのラッパーを使ってください。手動の手順は、:ref:`FAT ファイルシステムパーティションを手動でマウントする <fatfs-manual-mount>` を参照してください。

一般的なマウントの手順は次のとおりです。

#. マウントパス（たとえば ``"/spiflash"`` や ``"/sdcard"``）を選び、``esp_vfs_fat_mount_config_t`` を設定します。
#. :component_file:`fatfs/vfs/esp_vfs_fat.h` の便宜的な補助関数でボリュームをマウントします。

    - ウェアレベリング付きの SPI フラッシュパーティションには、:cpp:func:`esp_vfs_fat_spiflash_mount_rw_wl` を使います。
    - ウェアレベリングを **使わない** 読み取り専用の SPI フラッシュパーティションには、:cpp:func:`esp_vfs_fat_spiflash_mount_ro` を使います。
    - SD カードには、:cpp:func:`esp_vfs_fat_sdmmc_mount` または :cpp:func:`esp_vfs_fat_sdspi_mount` を使います。

#. マウントパス以下のパスに対して、標準のファイル API（``stdio.h`` または POSIX）を使います。
#. 開いているファイルを閉じ、対応するアンマウント用の補助関数を呼びます。

.. _fatfs-read-only-mount:

読み取り専用マウント
--------------------

``esp_vfs_fat_mount_config_t.read_only`` を ``true`` にすると、どの FAT ファイルシステムも読み取り専用モードでマウントできます。このフラグを設定すると、下位のストレージの種類にかかわらず、VFS 層はすべての書き込み操作（書き込みのための ``open``、``mkdir``、``unlink``、``rename``、``truncate`` など）を拒否し、``errno`` を ``EROFS`` にします。

書き込みアクセスが不要なときに、ファイルシステムの整合性を守るのに有用です。たとえば、ウェアレベリングされた SPI フラッシュパーティションから、設定やアセットのデータを読む場合です。

.. code-block:: c

    esp_vfs_fat_mount_config_t mount_config = {
        .format_if_mount_failed = false,
        .max_files = 5,
        .read_only = true,
    };
    wl_handle_t wl_handle;
    esp_err_t err = esp_vfs_fat_spiflash_mount_rw_wl("/data", "storage",
                                                     &mount_config, &wl_handle);

    // Reading works normally
    FILE *f = fopen("/data/config.json", "r");  // OK

    // All write operations are rejected at the VFS level
    FILE *w = fopen("/data/new.txt", "w");      // Returns NULL, errno == EROFS
    mkdir("/data/subdir", 0755);                 // Returns -1, errno == EROFS

``read_only`` フラグは、すべてのマウント用補助関数で動作します。

- :cpp:func:`esp_vfs_fat_spiflash_mount_rw_wl`: ウェアレベリングされた SPI フラッシュ（読み取り専用でも、WL のメタデータは保持されます）。
- :cpp:func:`esp_vfs_fat_spiflash_mount_ro`: 生の読み取り専用 SPI フラッシュ。
- :cpp:func:`esp_vfs_fat_sdmmc_mount` / :cpp:func:`esp_vfs_fat_sdspi_mount`: SD カード。
- :cpp:func:`esp_vfs_fat_bdl_mount`: ブロックデバイス層。

.. note::

    ``read_only`` フラグを強制するのは VFS 層であり、FatFs ライブラリ自身ではありません。POSIX や stdio の書き込み操作がファイルシステムへ届かないようにしますが、ディスク上のファイルシステムの状態やメタデータは変更しません。下位のストレージドライバー（たとえばウェアレベリング）は、通常どおり初期化されたままです。

    ``read_only = true`` でマウントすることは、:cpp:func:`esp_vfs_fat_spiflash_mount_ro` とは別です。後者はウェアレベリングを完全に省き、生のフラッシュパーティションへ直接アクセスします。WL でフォーマットされたパーティションを正しく解釈するためウェアレベリング層は有効にしたいが、アプリケーションにはファイルシステムを変更させたくない場合は、:cpp:func:`esp_vfs_fat_spiflash_mount_rw_wl` と ``read_only = true`` を組み合わせて使ってください。

.. _fatfs-configuration-options:

設定オプション
--------------

FatFs コンポーネントには、次の設定オプションがあります。

* ``CONFIG_FATFS_LONG_FILENAMES`` - FatFs ライブラリが長いファイル名（LFN）をどう扱うかを選びます。``CONFIG_FATFS_LFN_NONE`` は LFN を無効にし、名前を `8.3 形式 <https://en.wikipedia.org/wiki/8.3_filename>`__ （SFN のみ）に制限します。``CONFIG_FATFS_LFN_HEAP`` は LFN を有効にし、LFN の作業バッファをヒープに置きます（既定）。``CONFIG_FATFS_LFN_STACK`` は LFN を有効にし、LFN の作業バッファをスタックに置きます。詳細は `FatFs のファイル名 <http://elm-chan.org/fsw/ff/doc/filename.html>`__ を参照してください。
* ``CONFIG_FATFS_HEAP_CAPS`` - VFS ラッパーがセクタウィンドウと長いファイル名のバッファを割り当てるときに使う、ヒープのケーパビリティを選びます。``CONFIG_FATFS_USE_DYN_BUFFERS`` または ``CONFIG_FATFS_LFN_HEAP`` が有効なときに表示されます。呼び出し側は、それらのバッファをすべて渡すか、1 つも渡さないかのどちらかです。渡されない場合、ラッパーがすべて割り当て、インスタンスと一緒に解放します。``CONFIG_FATFS_HEAP_CAPS_DEFAULT`` は、他の FatFs の割り当てと同じ配置を使い、それが選ばれているときは DMA 対応メモリも含みます。``CONFIG_FATFS_HEAP_CAPS_INTERNAL`` は内部 RAM を使います。``CONFIG_FATFS_HEAP_CAPS_SPIRAM`` は外部 RAM を優先し、失敗したら内部 RAM へ戻ります。後者の 2 つは、DMA アライメントを要求しません。
* ``CONFIG_FATFS_VOLUME_COUNT`` - 論理的な FatFs ボリュームの数を設定します。この値を増やすと、ベースラインのメモリ使用量が増えることがあります。
* ``CONFIG_FATFS_ALLOC_PREFER_EXTRAM`` - 有効にすると、FatFs ライブラリは内部バッファを割り当てるとき外部 RAM を優先します。外部 RAM の割り当てに失敗すると、内部 RAM へ戻ります。頻繁に通る I/O 経路では、性能コストが目立つことがあります。性能を優先するなら無効にし、内部 RAM の使用量を減らすなら有効にしてください。
* ``CONFIG_FATFS_ALLOC_PREFER_ALIGNED_WORK_BUFFERS`` - 有効にすると、FatFs ライブラリは、SDMMC 転送で余分なコピーを避けるため、まず DMA に対応しキャッシュラインに揃ったメモリへ、ヒープの作業バッファを割り当てようとします。PSRAM と SDMMC DMA を使うターゲット（たとえば ESP32-P4）で有用です。このオプションと ``CONFIG_FATFS_ALLOC_PREFER_EXTRAM`` の両方が有効な場合、FatFs ライブラリは DMA 対応 RAM、外部 RAM、内部 RAM の順に試します。
* ``CONFIG_FATFS_USE_DYN_BUFFERS`` - 有効にすると、FatFs ライブラリはインスタンスのバッファを個別に割り当て、マウントした各ボリュームの論理セクタサイズに合わせてサイズを決めます。複数の FatFs インスタンスが異なる論理セクタサイズを使うときに有用で、メモリ使用量を減らせます。無効にすると、すべてのインスタンスが、設定された論理セクタサイズのうち最大のものに合わせたバッファを使います。
* ``CONFIG_FATFS_PER_FILE_CACHE`` - 有効にすると、開いているファイルごとに別のキャッシュバッファを使います。I/O 性能は向上しますが、複数のファイルを開くと RAM 使用量が増えます。無効にすると、単一の共有キャッシュを使い、RAM 使用量は減りますが、ストレージの読み書きが増えることがあります。
* ``CONFIG_FATFS_USE_FASTSEEK`` - 有効にすると、POSIX の :cpp:func:`lseek` が速くなります。高速シークは、書き込みモードで開いたファイルでは動作しません。高速シークを使うには、ファイルを読み取り専用で開くか、いったん閉じて読み取り専用で開き直してください。
* ``CONFIG_FATFS_FAST_SEEK_BUFFER_SIZE`` - ``CONFIG_FATFS_USE_FASTSEEK`` が有効なときに、高速シークが使う CLMT（Cluster Link Map Table）バッファのサイズを設定します。バッファを大きくすると、大きなファイルでのシークの挙動が改善することがありますが、RAM をより多く使います。
* ``CONFIG_FATFS_VFS_FSTAT_BLKSIZE`` - VFS 経由で使う、stdio のファイルバッファの既定のブロックサイズを設定します。このオプションが主に関係するのは stdio ベースの I/O（たとえば ``fread`` / ``fgets``）であり、POSIX の ``read`` / ``write`` を直接使う経路の主な調整項目ではありません。値を大きくするとバッファ付き読み出しのスループットが向上することがありますが、ヒープ使用量が増えます。
* ``CONFIG_FATFS_IMMEDIATE_FSYNC`` - 有効にすると、FatFs ライブラリは :cpp:func:`write`、:cpp:func:`pwrite`、:cpp:func:`link`、:cpp:func:`truncate`、:cpp:func:`ftruncate` の各呼び出しのあと、自動的に :cpp:func:`f_sync` を呼びます。ファイルの一貫性と、サイズ報告の正確さは向上しますが、ディスク操作が頻繁になるため性能は低下します。
* ``CONFIG_FATFS_LINK_LOCK`` - 有効にすると、:cpp:func:`link` 関数の API がスレッドセーフであることを保証します。無効にすると、小さなファイル操作を頻繁に行うアプリケーション（たとえばファイルへのログ出力）に有利なことがあります。無効なとき、:cpp:func:`link` が行うコピーはアトミックではありません。その場合、同じボリューム上の大きなファイルに対して別のタスクから :cpp:func:`link` を使っても、スレッドセーフである保証はありません。
* 関連する他のオプションには、``CONFIG_FATFS_FS_LOCK``、``CONFIG_FATFS_TIMEOUT_MS``、``CONFIG_FATFS_CHOOSE_CODEPAGE`` （特にコードサイズへの影響がある ``CONFIG_FATFS_CODEPAGE_DYNAMIC``）があります。さらに ``CONFIG_FATFS_SECTOR_SIZE``、``CONFIG_FATFS_MAX_LFN``、``CONFIG_FATFS_API_ENCODING``、``CONFIG_FATFS_USE_STRFUNC_CHOICE`` もあります。

次のオプションは、FatFs ライブラリが空き領域を計算し報告する方法を制御します。

* ``CONFIG_FATFS_DONT_TRUST_FREE_CLUSTER_CNT`` - 1 にすると、FatFs ライブラリは空きクラスタ数を無視します。既定値は 0 です。
* ``CONFIG_FATFS_DONT_TRUST_LAST_ALLOC`` - 1 にすると、FatFs ライブラリは最後の割り当て番号を無視します。既定値は 0 です。

.. note::

    これらのオプションを 1 にすると :cpp:func:`f_getfree` の正確さは向上しますが、たとえば FAT 全体の走査が必要になるなど、性能は低下します。

POSIX 標準との違い
------------------

#. :cpp:func:`link`: FAT ファイルシステムはハードリンクに対応していないため、:cpp:func:`link` はファイルの内容をコピーします。これは FAT ファイルシステムのボリューム上のファイルにだけ適用されます。
#. :cpp:func:`unlink`: ``CONFIG_FATFS_FS_LOCK`` が有効な場合、開いているファイルの削除は ``EBUSY`` で失敗します。無効な場合、動作は未定義であり、ファイルシステムを破損することがあります。
#. ``.`` と ``..`` は、カレントディレクトリと親ディレクトリへの参照としては使えません。

.. _fatfs-formatting:

FAT ファイルシステムのフォーマット
----------------------------------

フォーマットは、対象ボリュームに新しい FAT ファイルシステムを作り、そのボリューム上の既存のディレクトリ構造とファイルデータを消去します。初回のプロビジョニング、または ``FR_NO_FILESYSTEM`` からの回復に使います。

マウント時に自動フォーマットするには、マウント用補助関数を呼ぶ前に、``esp_vfs_fat_mount_config_t.format_if_mount_failed`` を ``true`` にします。最初の起動時にボリュームが空である前提のときに有用です。この方法でフォーマットが走ると、マウント設定が新しいファイルシステムのレイアウトも制御します。

* ``allocation_unit_size`` は、:cpp:func:`f_mkfs` が使うクラスタサイズを設定します。値を大きくするとスループットが向上することがありますが、小さなファイルが多いと無駄になる領域が増えます。
* ``use_one_fat`` は、FAT を 2 つではなく 1 つ作ります。いくらか領域を節約できますが、冗長性は下がります。

初期化のあと明示的にフォーマットするには、ストレージの種類に合った補助関数を使います。

* ウェアレベリング付きの SPI フラッシュパーティションには、:cpp:func:`esp_vfs_fat_spiflash_format_rw_wl` または :cpp:func:`esp_vfs_fat_spiflash_format_cfg_rw_wl` を使います。
* SD カードには、:cpp:func:`esp_vfs_fat_sdcard_format` または :cpp:func:`esp_vfs_fat_sdcard_format_cfg` を使います。

SPI フラッシュのフォーマット用補助関数は、ファイルシステムが現在マウントされているかどうかにかかわらず呼べます。SD カードのフォーマット用補助関数は、先にカード（ファイルシステム自体ではない）がマウントされている必要があります。

:cpp:func:`esp_vfs_fat_spiflash_mount_ro` でマウントした読み取り専用の SPI フラッシュパーティションは、ターゲット上で再フォーマットできません。読み取り専用パーティションへデータを入れるには、ホスト上で :ref:`FatFs パーティション生成ツール <fatfs-partition-generator>` を使ってイメージを生成してください。

.. _fatfs-partition-generator:

FatFs パーティション生成ツール
------------------------------

ESP-IDF は FatFs パーティション生成ツール :component_file:`wl_fatfsgen.py <fatfs/wl_fatfsgen.py>` を提供し、ビルドシステムへ統合しています。

このツールを使うと、ホスト上でファイルシステムイメージを作り、指定したホスト上のフォルダから中身を入れられます。

このスクリプトは、パーティション生成ツール（:component_file:`fatfsgen.py <fatfs/fatfsgen.py>`）を基にしています。FatFs パーティションの生成に加え、``wl_fatfsgen.py`` はウェアレベリングを初期化するため、通常は書き込み可能な SPI フラッシュのファイルシステムに使います。SD カードのイメージと、読み取り専用の SPI フラッシュイメージには、代わりに ``fatfsgen.py`` を使ってください。

このツールは、短いファイル名と長いファイル名、FAT12、FAT16 に対応します。長いファイル名は 255 文字までで、ファイル名の中に複数のピリオド（``.``）を含められますが、パスの中には含められません。追加で次の文字も含められます。``+``、``,``、``;``、``=``、``[``、``]`` です。

FatFs パーティション生成ツールと解析ツールの詳しい説明は、`ホスト上での FAT パーティションの生成と解析 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/fatfsgen.html>`__ にあります。

FatFs パーティション生成ツールとビルドシステムの統合
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

CMake のビルドシステムから ``fatfs_create_spiflash_image`` を呼ぶと、FatFs 生成ツールを直接起動できます。

.. code-block:: none

    fatfs_create_spiflash_image(<partition> <base_dir> [optional arguments])

ウェアレベリングに対応しない **読み取り専用** パーティションを生成するには、``fatfs_create_rawflash_image`` を使います。

.. code-block:: none

    fatfs_create_rawflash_image(<partition> <base_dir> [optional arguments])

``fatfs_create_spiflash_image`` または ``fatfs_create_rawflash_image`` は、プロジェクトの ``CMakeLists.txt`` から呼びます。

関数の引数は次のとおりです。

#. partition - パーティションテーブルで定義されたパーティションの名前（たとえば :example_file:`storage/fatfs/fatfsgen/partitions_example.csv`）。

#. base_dir - FAT ファイルシステムのパーティションへ符号化し、任意でターゲットへ書き込むディレクトリです。パーティションテーブルが適切なパーティションサイズを定義していることを確認してください。

#. フラグ ``FLASH_IN_PROJECT`` - ``idf.py flash -p <PORT>`` を実行したとき、アプリのバイナリ、パーティションテーブル、その他の出力と一緒に、イメージを自動で書き込みます。``FLASH_IN_PROJECT`` を指定しなくてもイメージは生成されますが、``esptool`` またはカスタムのビルドシステムターゲットで手動で書き込む必要があります。
#. フラグ ``PRESERVE_TIME`` - ソースフォルダのタイムスタンプを、ターゲットイメージに保持します。このフラグがないと、ツールはすべてのタイムスタンプを FatFs ライブラリの既定の初期時刻（1980 年 1 月 1 日）に設定します。

#. フラグ ``ONE_FAT`` - FAT（File Allocation Table）を 2 つではなく 1 つ持つ FAT ファイルシステムボリュームを生成します。FAT ファイルシステムボリュームの空き領域は、``1 つの FAT が使う論理セクタ数 * 論理セクタサイズ`` だけ増えますが、破損のリスクも増えます。

例:

.. code-block:: none

    fatfs_create_spiflash_image(my_fatfs_partition my_folder FLASH_IN_PROJECT)

生成されるイメージのセクタサイズは、``CONFIG_FATFS_SECTOR_SIZE`` で設定します。ウェアレベリングに対応するイメージ（``fatfs_create_spiflash_image``）は、512 バイトまたは 4096 バイトを使えます。ウェアレベリングのない読み取り専用イメージ（``fatfs_create_rawflash_image``）は、1024 バイトまたは 2048 バイトも使えます。FatFs がマウントできるのは、セクタサイズが 512 と ``CONFIG_WL_SECTOR_SIZE`` の大きい方を超えないイメージだけです。そのため、1024 と 2048 の選択肢は、``CONFIG_WL_SECTOR_SIZE`` が 4096 のときにだけ使えます。同じ理由で、``CONFIG_WL_SECTOR_SIZE`` が 512 のときは、4096 バイトのイメージをマウントできません。

``base_dir`` 内のファイル名またはディレクトリ名に、FAT が許可しない文字（制御文字、および ``\ / : * ? " < > |``）が含まれる場合、または長い名前が 255 文字を超える場合、生成ツールはエラーで停止します。長いファイル名のサポート（``CONFIG_FATFS_LONG_FILENAMES``）がない場合、名前は 8.3 形式にも収まる必要があり、``+ , ; = [ ]`` や空白を含んではならず、ドットは 1 つだけ（名前と拡張子の間）です。長いファイル名のサポートがある場合、8.3 形式に収まらない名前や、これらの文字を含む名前は、長い名前として保存されます。

SD カード用のイメージを生成する場合、ESP-IDF は現在、そのイメージをカードへ直接書き込むホスト側の手順を提供していません。イメージの配置には、``dd`` など、他のホスト側ツールを使ってください。

プロジェクトの例は、:example:`storage/fatfs/fatfsgen` を参照してください。

.. _fatfs-partition-analyzer:

FatFs パーティション解析ツール
------------------------------

:component_file:`fatfsparse.py <fatfs/fatfsparse.py>` ツールは、:component_file:`fatfsgen.py <fatfs/fatfsgen.py>` と逆の操作を行います。FAT ファイルシステムのイメージから、ホスト上のフォルダ構造を再構成します。

使い方

.. code-block:: none

    ./fatfsparse.py [-h] [--wl-layer {detect,enabled,disabled}] [--verbose] fatfs_image.img

``--verbose`` オプションは、ツールがフォルダ構造を生成する前に、FAT ファイルシステムイメージのブートセクタから詳しい情報を表示します。

.. _fatfs-minimum-partition-size:

サイズの要件と制限
------------------

FatFs コンポーネントは、FAT12、FAT16、FAT32 のファイルシステムタイプに対応し、任意で exFAT にも対応できます（:ref:`任意の exFAT サポート <fatfs-optional-exfat-support>` を参照）。

ファイルシステムのタイプは、ボリューム上のクラスタ数によって決まります。

.. math::

    cluster\_count = data\_logical\_sectors / logical\_sectors\_per\_cluster

したがって、最小パーティションサイズは、FAT のメタデータと、少なくとも 1 つのデータクラスタが必要とする論理セクタ数に依存します。以下で使う用語は、:ref:`用語集 <fatfs-glossary>` を参照してください。

.. _fatfs-minimum-partition-size-raw:

生の FAT ファイルシステムのサイズ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

生の FAT ファイルシステムに必要なサイズは、FAT ファイルシステムのメタデータとデータ領域の合計です。

.. math::

    fatfs\_size = (reserved + fats + root\_dir + data) × logical\_sector\_size

ここで、

* ``reserved`` は、予約された論理セクタの数です
* ``fats`` は、すべての FAT のコピーが占める論理セクタの総数です
* ``root_dir`` は、FAT12/FAT16 でルートディレクトリが占める論理セクタの数です
* ``data`` は、データ領域の論理セクタの数です

FAT 領域は、選んだ FAT のタイプとクラスタ数に依存します。

.. list-table::
   :widths: 18 25 57
   :header-rows: 1

   * - FAT のタイプ
     - クラスタ数
     - FAT のサイズ
   * - FAT12
     - ``<= 4085``
     - 各 FAT エントリは 12 ビットを使うため、FAT のコピー 1 つには ``ceil(((cluster_count + 2) × 3 / 2) / logical_sector_size)`` 個の論理セクタが必要です。
   * - FAT16
     - ``4085 < cluster_count < 65526``
     - 各 FAT エントリは 16 ビットを使うため、FAT のコピー 1 つには ``ceil(((cluster_count + 2) × 2) / logical_sector_size)`` 個の論理セクタが必要です。
   * - FAT32
     - ``>= 65526``
     - 各 FAT エントリは 32 ビットを使うため、FAT のコピー 1 つには ``ceil(((cluster_count + 2) × 4) / logical_sector_size)`` 個の論理セクタが必要です。
   * - exFAT
     - ``16 .. 0x7FFFFFFD``
     - 各 FAT エントリは 32 ビットを使うため、FAT のコピー 1 つには ``ceil(((cluster_count + 2) × 4) / logical_sector_size)`` 個の論理セクタが必要です。

FAT12 と FAT16 では、ルートディレクトリはデータ領域の外にあるため、次のようになります。

.. math::

    root\_dir = ceil((root\_dir\_entries × 32) / logical\_sector\_size)

FAT32 では、ルートディレクトリはデータ領域に格納されるため、上の式では ``root_dir = 0`` です。

exFAT は、異なるメタデータの配置を使います。FAT 領域に加え、アロケーションビットマップとアップケーステーブルが必要で、ルートディレクトリはデータ領域に格納されます。そのため、上の FAT12/FAT16 のルートディレクトリの式は exFAT には当てはまりません。

exFAT のサポートを有効にした場合、exFAT ボリュームの最小サイズは論理セクタ 4096 個で、クラスタ数の最大値は ``0x7FFFFFFD`` です。

実際には、次のようになります。

* パーティションサイズを増やすと、データの論理セクタが増え、使えるストレージ容量が増えます。
* 小さな FAT12/FAT16 ボリュームでは、ルートディレクトリは論理セクタ 1 つを占めることがあります。より大きいものでは、論理セクタ 4 つを占めることがあります。
* FAT12、FAT16、FAT32 の既定のレイアウトは、FAT を 2 つ使います。``use_one_fat = true`` と比べると、FAT のコピーが 1 つ余分に必要とする論理セクタが加わります。exFAT は FAT を 1 つ使います。
* ウェアレベリングがなく、論理セクタサイズが 512 バイトの読み取り専用パーティションでは、実用上の最小パーティションサイズは 2 KB です。この最小レイアウトは論理セクタ 4 つを使います。予約セクタ 1 つ、FAT セクタ 1 つ、ルートディレクトリセクタ 1 つ、データセクタ 1 つです。

この最小の生のレイアウトが関係するのは、SD カードや、読み取り専用の生のフラッシュパーティションのようなメディアです。

.. _fatfs-minimum-partition-size-wl:

ウェアレベリング付きの FAT ファイルシステム
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ウェアレベリング付きのフラッシュパーティションでは、合計サイズは :ref:`生の FAT ファイルシステムのサイズ <fatfs-minimum-partition-size-raw>` に、ウェアレベリングのメタデータ領域を加えたものです。

.. math::

    partition\_size = wl\_metadata\_flash\_sectors × flash\_sector\_size + fatfs\_size

ここで、

* ``wl_metadata_flash_sectors`` は、ウェアレベリングのメタデータ用に予約するフラッシュセクタの数です
* ``flash_sector_size`` は、SPI フラッシュの消去セクタサイズです。ほぼすべての ESP ボードで 4096 バイトです
* ``fatfs_size`` は、:ref:`生の FAT ファイルシステムのサイズ <fatfs-minimum-partition-size-raw>` で定義した、生の FAT ファイルシステムのサイズです

対応する最小パーティションサイズは、WL の設定に依存します。

.. list-table::
   :widths: 28 18 54
   :header-rows: 1

   * - 条件
     - 最小サイズ
     - 注記
   * - ``CONFIG_WL_SECTOR_SIZE = 4096``
     - 32 KB
     - 最小レイアウトは、ウェアレベリング層が予約するフラッシュセクタ 4 つと、生の FAT ファイルシステムの最小レイアウトである論理セクタ 4 つからなります。この設定では、論理セクタサイズとフラッシュセクタサイズはどちらも 4096 バイトです。
   * - ``CONFIG_WL_SECTOR_SIZE = 512`` かつ WL の性能モード
     - 20 KB
     - 生の FAT ファイルシステムには、同じ最小レイアウトである論理セクタ 4 つが引き続き必要です。ウェアレベリング層は、メタデータを 4096 バイトのフラッシュセクタに保持します。
   * - ``CONFIG_WL_SECTOR_SIZE = 512`` かつ WL の安全モード
     - 28 KB
     - 上と同じ生の FAT の最小構成に加え、ウェアレベリング層が予約するフラッシュセクタが 2 つ追加されます。

詳細は、`ファイルシステムに関する考慮事項 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/file-system-considerations.html>`__ を参照してください。

.. note::

    ウェアレベリング層は、管理するストレージ領域全体へ書き込みと消去のサイクルを分散することで、下位のフラッシュを保護します。そのため効果は、その領域の大きさに比例します。小さなパーティションは摩耗の分散が制限され、保護が大幅に弱くなることがあるため、使用は強く非推奨です。詳細は :doc:`ウェアレベリング <wear-levelling>` を参照してください。

最適化
------

適切な設定オプションとファイルシステムのレイアウトを選ぶことで、優先したい項目に合わせて FatFs の挙動を調整できます。

挙動に影響する主な変数は、次のとおりです。

* バッファの配置とサイズ（``CONFIG_FATFS_ALLOC_PREFER_ALIGNED_WORK_BUFFERS``、``CONFIG_FATFS_ALLOC_PREFER_EXTRAM``、``CONFIG_FATFS_USE_DYN_BUFFERS``、``CONFIG_FATFS_PER_FILE_CACHE``、およびアプリケーションの I/O バッファサイズ）。
* ウェアレベリングの論理セクタサイズとモード（``CONFIG_WL_SECTOR_SIZE_*`` と ``CONFIG_WL_SECTOR_MODE_*``）。
* 同期の戦略（``CONFIG_FATFS_IMMEDIATE_FSYNC``）。
* ワークロードのパターン（トランザクションサイズ、逐次アクセスかランダムアクセスか、読み出しと書き込みの比）。

I/O 性能の最適化
^^^^^^^^^^^^^^^^

スループットを重視するワークロードでは、次のようにします。

* 一貫性の要件で必要でない限り、``CONFIG_FATFS_IMMEDIATE_FSYNC`` は無効のままにします。
* ピーク速度を最優先するなら、``CONFIG_FATFS_ALLOC_PREFER_EXTRAM`` を無効にし、バッファを内部 RAM に置きます。
* 小さい操作を何度も行うより、読み書きのトランザクションサイズを大きくします。
* 可能なら、トランザクションサイズを有効なセクタサイズに揃えます（たとえば 512 B や 4096 B）。必要なら書き込みをパディングし、セクタの途中までのオーバーヘッドを減らします。
* ウェアレベリング付きの SPI フラッシュでは、RAM の予算が許すなら ``CONFIG_WL_SECTOR_SIZE_4096`` を優先します。一般により効率的です。
* 512 バイトの WL セクタを使う場合、フラッシュセクタの消去中により高い電源断のリスクをアプリケーションが受け入れられるなら、``CONFIG_WL_SECTOR_MODE_PERF`` を使います。
* 可能なら、頻繁に通る経路では ``fread`` / ``fwrite`` より POSIX の ``read`` / ``write`` を優先します。速度についてのより広い指針は、`実行速度を最大化する <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/performance/speed.html>`__ を参照してください。
* SDMMC DMA のターゲット（たとえば PSRAM 付きの ESP32-P4）では、``CONFIG_FATFS_ALLOC_PREFER_ALIGNED_WORK_BUFFERS`` を有効にし、余分なバッファコピーを減らします。
* 後方への長いシークが多い、読み出し中心のワークロードでは、``CONFIG_FATFS_USE_FASTSEEK`` を有効にします。

.. note::

    性能を最適化した状況で何を期待できるかの基準は、:example:`storage/perf_benchmark` を参照してください。

メモリ使用量の最適化
^^^^^^^^^^^^^^^^^^^^

* RAM 使用量を減らすことを優先するなら、``CONFIG_FATFS_PER_FILE_CACHE`` を無効にし、単一の共有キャッシュを使います。
* ``esp_vfs_fat_mount_config_t.max_files`` （:ref:`FatFs のマウントと使用 <fatfs-mount-and-use>` を参照）は、実用上できるだけ小さくします。同時に開くファイルが増えるほど、RAM 使用量が増えます。
* ``CONFIG_FATFS_PER_FILE_CACHE`` が有効な場合は、ファイルごとのキャッシュサイズを減らすため ``CONFIG_WL_SECTOR_SIZE_512`` を優先します。
* ``CONFIG_FATFS_PER_FILE_CACHE`` が無効な場合は、``CONFIG_WL_SECTOR_SIZE_4096`` の方がよいトレードオフになることがあります。
* 外部 RAM に対応するターゲットでは、``CONFIG_FATFS_ALLOC_PREFER_EXTRAM`` を有効にすると内部 RAM の圧迫を減らせますが、I/O 性能は低下します。
* SFN（8.3）のファイル名で足りる場合は、``CONFIG_FATFS_LONG_FILENAMES = CONFIG_FATFS_LFN_NONE`` を検討してください。
* 長いファイル名が必要な場合は、``CONFIG_FATFS_MAX_LFN`` を、要件を満たす最小の値まで下げます。
* ``CONFIG_FATFS_USE_DYN_BUFFERS`` を有効にすると、マウントした各ボリュームが、実際のセクタサイズに合わせたバッファを使います。

ストレージ効率の最適化
^^^^^^^^^^^^^^^^^^^^^^

使えるファイルシステム容量を最大化するには、次のようにします。

* 生成する読み取り専用イメージでは、``fatfs_create_spiflash_image`` の ``ONE_FAT`` オプション（:ref:`FatFs パーティション生成ツール <fatfs-partition-generator>` を参照）を検討し、FAT を 2 つではなく 1 つにします。
* オーバーヘッドを最小にすることを優先するなら、``CONFIG_WL_SECTOR_SIZE_512`` を検討します。セクタが小さい方が、一部のレイアウトでは使えるストレージ効率が向上します。
* パーティションには余裕を持たせてサイズを決めてください。非常に小さいパーティションは、メタデータとウェアレベリングのオーバーヘッドの割合が高くなります。
* 可能なら長いファイル名は短くします。長い名前は、追加のディレクトリエントリを消費します。
* 読み取り専用のデータでは、適切な場合、ウェアレベリングのない生の FAT パーティションを検討します。

高度な操作
----------

ESP-IDF が直接対応していないストレージメディアを使うとき、または FatFs ライブラリの低レベル関数へアクセスする必要があるときは、手動のマウントが必要になることがあります。

.. _fatfs-optional-exfat-support:

任意の exFAT サポート
^^^^^^^^^^^^^^^^^^^^^

上流の FatFs ライブラリには任意の exFAT サポートが含まれますが、ESP-IDF は既定では有効にしません。

プロジェクトが exFAT を必要とする場合は、:component:`fatfs` コンポーネント内の FatFs の設定を手動で変更し、その結果の設定をビルドと検証の流れへ組み込む必要があります。ESP-IDF は、exFAT 向けの専用の menuconfig オプションや、標準の高レベルな有効化手順を提供していません。

exFAT を有効にする前に、製品、配布形態、対象市場に適用され得るライセンスや、その他の知的財産上の考慮事項を確認してください。

アーキテクチャの概要
^^^^^^^^^^^^^^^^^^^^

次の図は、FatFs の層構造と、他の ESP-IDF コンポーネントとの関係を示します。

.. code-block:: none

    +---------------------------------------------------------------+
    |              Newlib/Picolib (C Standard Library)              |
    |           fopen, fread, fwrite, fclose, fseek, etc.           |
    +---------------------------------------------------------------+
    |                  VFS (Virtual File System)                    |
    |  POSIX API: open, read, write, close, lseek, stat, etc.       |
    +---------------------------------------------------------------+
    |                       FatFs Library                           |
    |       f_mount, f_open, f_read, f_write, f_close, f_mkfs       |
    +---------------------------------------------------------------+
    |                      Disk I/O Layer                           |
    |  ff_diskio_register, disk_read, disk_write, disk_ioctl, etc.  |
    +-------------------------------+-------------------------------+
    |   Wear Leveling  (optional)   |                               |
    |  wl_mount, wl_read, wl_write  |        SD/MMC Driver          |
    +-------------------------------+                               |
    |         esp_partition         |   sdmmc_read/write_sectors    |
    |    esp_partition_read/write   |                               |
    +-------------------------------+-------------------------------+
    |           SPI Flash           |           SD Card             |
    +-------------------------------+-------------------------------+

.. _fatfs-manual-mount:

FAT ファイルシステムパーティションを手動でマウントする
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

FAT ファイルシステムパーティションを手動でマウントするときは、:ref:`FatFs のマウントと使用 <fatfs-mount-and-use>` で説明した便宜的なラッパーと同じ一般的な流れに従います。ファイルシステムを FatFs ライブラリへ登録し、そのあと VFS を通じてマウントします。

#. :cpp:func:`esp_vfs_fat_register` を呼んで、ファイルシステムを VFS へ登録します。これにより ``FATFS`` 構造体が割り当てられ、VFS と FatFs ライブラリの間のインターフェースが用意されます。次を指定します。

    - ファイルシステムをマウントするパスの接頭辞（たとえば ``"/sdcard"`` や ``"/spiflash"``）。
    - FatFs のドライブ番号。
    - ``FATFS`` 構造体へのポインタを受け取る変数。

#. 手順 1 で使ったドライブ番号のディスク I/O ドライバーを、:cpp:func:`ff_diskio_register` を呼んで登録します。

#. :cpp:func:`esp_vfs_fat_register` へ渡したドライブ番号のファイルシステムを、:cpp:func:`f_mount` を呼んでマウントします。

   対象の論理ドライブにファイルシステムがない場合、:cpp:func:`f_mount` は ``FR_NO_FILESYSTEM`` で失敗します。その場合は :cpp:func:`f_mkfs` でドライブ上に新しい FAT ファイルシステムを作り、そのあと :cpp:func:`f_mount` を再び呼びます。

   SD カードでは、先に :cpp:func:`f_fdisk` でパーティションテーブルを作ります。詳細は `FatFs のドキュメント <http://elm-chan.org/fsw/ff/doc/mount.html>`__ を参照してください。

アンマウントするには、次の一般的な手順に従います。

#. 同じドライブ番号と、NULL の ``FATFS*`` 引数で :cpp:func:`f_mount` を呼び、ファイルシステムをアンマウントします。

#. 同じドライブ番号と、NULL の ``ff_diskio_impl_t*`` 引数で :cpp:func:`ff_diskio_register` を呼び、ディスク I/O ドライバーの登録を解除します。

#. マウントパスを指定して :cpp:func:`esp_vfs_fat_unregister_path` を呼び、VFS の登録を外し、マウント手順の手順 1 で割り当てた ``FATFS`` 構造体を解放します。

FatFs ライブラリが提供する低レベル関数を呼ぶときは、マウントポイントの接頭辞を付けないパスを使います。たとえば ``"/hello.txt"`` を使います。

.. _fatfs-instances:

マウントせずに FAT ファイルシステムのインスタンスを使う
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

マウント関数は 3 つの層から作られており、各層は `ブロックデバイス層 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/blockdev.html>`__ のデバイスに対して直接使えます。

- :cpp:func:`esp_vfs_fat_init` / :cpp:func:`esp_vfs_fat_deinit` は、呼び出し側が用意したメモリ上に FAT ファイルシステムのインスタンスを初期化します。用意するのは :cpp:type:`esp_vfs_fat_ctx_t` と、:cpp:type:`esp_vfs_fat_resources_t` が示すリソースです。これらは静的領域、ヒープ、またはインスタンスより長く存続する他のメモリに置けます。
- :cpp:func:`esp_vfs_fat_create` / :cpp:func:`esp_vfs_fat_destroy` は、そのメモリをヒープから割り当てたあと、上の関数を呼びます。
- :cpp:func:`esp_vfs_fat_mount` / :cpp:func:`esp_vfs_fat_unmount` は、さらにインスタンスを VFS へ登録します。:cpp:func:`esp_vfs_fat_bdl_mount` / :cpp:func:`esp_vfs_fat_bdl_unmount` は同等です。

初期化したインスタンスは、VFS へ登録する前でも、登録しなくても使えます。:cpp:func:`esp_vfs_fat_get_fs` は :cpp:type:`esp_vfs_fs_t` を値で返します。操作テーブル、それらへ渡すコンテキスト、``ESP_VFS_FLAG_READONLY_FS`` のような VFS フラグを保持します。この記述子は :cpp:func:`esp_vfs_register_fs_instance` で登録するか、呼び出しを転送する別のファイルシステムが保持できます。たとえば、オーバーレイファイルシステムは上位と下位の FAT インスタンスの記述子を保持し、自分自身だけを登録できます。そのようなファイルシステムは、保持する記述子の ``flags`` を尊重する責任があります。VFS がフラグを強制するのは、登録されたエントリに対してだけだからです。

リソースは次のとおりです。

- ``files``: :cpp:type:`esp_vfs_fat_file_t` の配列で、同時に開く可能性のあるファイルごとに 1 つです。必須です。
- ``sector_buffers``: ボリュームウィンドウと、ファイルスロットごとに 1 つのセクタバッファで、サイズは :c:macro:`ESP_VFS_FAT_SECTOR_BUFFERS_SIZE` バイトです。``CONFIG_FATFS_USE_DYN_BUFFERS`` が有効なときだけ使います。無効な場合、バッファはコンテキストとファイルスロットの一部です。サイズはブロックデバイスのセクタサイズに依存し、:cpp:func:`esp_vfs_fat_get_sector_size` がそれを返します。:c:macro:`ESP_VFS_FAT_MAX_SECTOR_SIZE` は、静的割り当てのための上限です。メモリは、ブロックデバイスのアライメントと DMA の要件を満たす必要があります。
- ``lfn_buffer``: 長いファイル名の作業バッファで、:c:macro:`ESP_VFS_FAT_LFN_BUFFER_SIZE` バイト、2 バイト境界に揃えます。``CONFIG_FATFS_LFN_HEAP`` が選ばれているときだけ使います。

この設定が使うバッファはすべて渡すか、すべて NULL のままにします。バッファが NULL の場合、VFS ラッパーは ``CONFIG_FATFS_HEAP_CAPS`` を使って割り当てます。ボリュームウィンドウと LFN バッファはインスタンスの存続中、各ファイルのセクタウィンドウはそのファイルが開いている間だけです。呼び出し側が渡したバッファは、呼び出し側のものであり続けます。インスタンスのロックと FatFs ボリュームのミューテックスは、インスタンスの初期化時に常にヒープから割り当てられ、終了処理のときに解放されます。呼び出し側がバッファを渡した場合、ファイル I/O はヒープを使いません。高速シークのテーブル（``CONFIG_FATFS_USE_FASTSEEK`` を参照）は、各 :cpp:type:`esp_vfs_fat_file_t` の一部です。

.. code-block:: c

    #define MAX_FILES 4

    static esp_vfs_fat_ctx_t s_fat;
    static esp_vfs_fat_file_t s_fat_files[MAX_FILES];
    static uint8_t s_sector_buffers[ESP_VFS_FAT_SECTOR_BUFFERS_SIZE(MAX_FILES, ESP_VFS_FAT_MAX_SECTOR_SIZE)] __attribute__((aligned(4)));
    static uint16_t s_lfn_buffer[(ESP_VFS_FAT_LFN_BUFFER_SIZE + 1) / 2];

    const esp_vfs_fat_resources_t res = {
        .files = s_fat_files,
        .max_files = MAX_FILES,
        .sector_buffers = s_sector_buffers,
        .sector_buffers_size = sizeof(s_sector_buffers),
        .lfn_buffer = s_lfn_buffer,
        .lfn_buffer_size = sizeof(s_lfn_buffer),
    };
    esp_vfs_fat_mount_config_t cfg = VFS_FAT_MOUNT_DEFAULT_CONFIG();
    ESP_ERROR_CHECK(esp_vfs_fat_init(&s_fat, &res, bdl, &cfg));
    ESP_ERROR_CHECK(esp_vfs_register_fs_instance("/data", esp_vfs_fat_get_fs(&s_fat)));
    /* ... */
    ESP_ERROR_CHECK(esp_vfs_unregister_fs("/data"));
    ESP_ERROR_CHECK(esp_vfs_fat_deinit(&s_fat));

マウントパスを持たないインスタンスを調べるには、:cpp:func:`esp_vfs_fat_ctx_info`、:cpp:func:`esp_vfs_fat_ctx_create_contiguous_file`、:cpp:func:`esp_vfs_fat_ctx_test_contiguous_file` を使います。

注記:

- :cpp:type:`esp_vfs_fat_ctx_t` と :cpp:type:`esp_vfs_fat_file_t` の内容は非公開です。型が完全なのは割り当てられるようにするためだけであり、FatFs コンポーネントの外から ``priv`` メンバーへアクセスすると、非推奨の警告が出ます。
- インスタンスはブロックデバイスの所有権を取りません。デバイスを解放するのは、:cpp:func:`esp_vfs_fat_deinit` のあとだけにしてください。
- 1 つのブロックデバイスが同時に背後に置けるインスタンスは 1 つだけです。
- マウントの有無にかかわらず、すべてのインスタンスは FatFs ボリュームを 1 つ使うため、``CONFIG_FATFS_VOLUME_COUNT`` がインスタンス数の上限になります。
- リソースをすべて渡した場合、初期化が割り当てるのはインスタンスのロックと FatFs ボリュームのミューテックスだけで、フォーマット、オープン、読み出し、書き込み、シーク、ファイルのクローズはメモリを割り当てません。フォーマットは、作業領域としてボリュームウィンドウを使います。ディレクトリの走査、名前変更、切り詰め、連続ファイルの関数、および VFS への登録は、引き続き割り当てを行います。
- インスタンスが VFS に登録されている間、または別のファイルシステムから参照されている間は、:cpp:func:`esp_vfs_fat_deinit` を呼ばないでください。

.. _fatfs-diskio-layer:

FatFs のディスク I/O 層
^^^^^^^^^^^^^^^^^^^^^^^

FatFs は、実行時にディスク I/O ドライバーを登録する API を提供します。これらの API は、メディア固有のアクセス関数と FatFs ライブラリの間のインターフェースを形成します。

ディスク I/O 層は、メディアへのアクセス関数を提供するために :cpp:struct:`ff_diskio_impl_t` を使います。この構造体を :cpp:func:`ff_diskio_register` へ渡します。

ESP-IDF は、対応するストレージメディア向けの便宜的なラッパーを提供します。次を含みます。

    - ウェアレベリング付きの SPI フラッシュパーティションには、:cpp:func:`ff_diskio_register_wl_partition` を使います。
    - ウェアレベリングを **使わない** 読み取り専用の SPI フラッシュパーティションには、:cpp:func:`ff_diskio_register_raw_partition` を使います。
    - SDMMC と SPI のどちらで接続した SD カードにも、:cpp:func:`ff_diskio_register_sdmmc` を使います。

API リファレンスは、:ref:`ディスク I/O の API リファレンス <fatfs-diskio-api-reference>` を参照してください。

.. _fatfs-glossary:

用語集
------

.. list-table::
   :widths: 20 80
   :header-rows: 1

   * - 用語
     - 説明
   * - VFS
     - 仮想ファイルシステムです。ESP-IDF が提供する抽象層で、アプリケーションは統一された POSIX と ``stdio.h`` のインターフェースを通じて、異なる下位ファイルシステムへアクセスできます。
   * - 論理セクタ
     - FatFs とディスク I/O 層に提示される論理ブロックサイズです。ウェアレベリングされた SPI フラッシュでは、WL のセクタサイズです。読み取り専用の生の SPI フラッシュパーティションでは、イメージのセクタサイズであり、``fatfs_create_rawflash_image`` でイメージを生成するときの ``CONFIG_FATFS_SECTOR_SIZE`` で設定します。SD カードでは、通常 512 バイトです。
   * - WL セクタ
     - ウェアレベリング層が FatFs へ公開する論理セクタサイズです。``CONFIG_WL_SECTOR_SIZE`` に応じて、512 バイトまたは 4096 バイトです。
   * - フラッシュセクタ
     - フラッシュチップが使う、下位の SPI フラッシュの消去単位です。ほぼすべての ESP ボードで 4096 バイトです。ウェアレベリングを 512 バイトセクタに設定している場合、FatFs に提示される WL セクタサイズとは異なることがあります。
   * - クラスタ
     - FAT の最小の論理割り当て単位で、1 つ以上の連続した論理セクタからなります。
   * - FAT
     - ファイルアロケーションテーブルです。各クラスタの使用状況と、ファイルのデータブロック間の連結関係を記録します。
   * - ウェアレベリング
     - 書き込み操作を記憶セル全体へ均等に分散し、特定のブロックが頻繁な消去で早く劣化するのを防ぐことで、フラッシュメモリの寿命を延ばす手法です。
   * - ドライブ番号
     - FatFs が異なる論理ドライブを識別するために使う番号（0 から 9）で、それぞれが独立したファイルシステムインスタンスに対応します。
   * - マウント
     - ファイルシステムを指定したパスに関連付け、アプリケーションがそのパスを通じてファイルシステムの内容へアクセスできるようにする処理です。
   * - SFN/LFN
     - 短いファイル名（8.3 形式）と長いファイル名（最大 255 文字）です。

.. _fatfs-application-examples:

アプリケーションの例
--------------------

- :example:`storage/fatfs/getting_started` は、FatFs で SPI フラッシュに永続データを保存するために必要な最小の準備を示します。ファイルシステムのマウント、ファイルを開くこと、基本的な読み書き、ファイルシステムのアンマウントを含みます。

- :example:`storage/fatfs/fs_operations` は、高度な FatFs の操作を示します。ファイルの読み書き、ファイルとディレクトリの作成、移動、削除、およびファイルの詳細の検査を含みます。

- :example:`storage/fatfs/ext_flash` は、FatFs でフォーマットした外部 SPI フラッシュを操作する方法を示します。SPI バスの初期化、フラッシュチップの設定、パーティションとしての登録、読み書きを含みます。

.. _fatfs-high-level-api-reference:

高レベル API リファレンス
-------------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/fatfs.html>`__

.. _fatfs-diskio-api-reference:

ディスク I/O の API リファレンス
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/fatfs.html>`__
