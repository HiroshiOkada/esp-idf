ブロックデバイス層
==================

:link_to_translation:`en:[English]`

概要
----

ブロックデバイス層 （BDL）は、ストレージ向けコンポーネントが専用アダプタなしでデータをやり取りできる C インターフェースを定義します。各ブロックデバイスは、デバイスのフラグ、ジオメトリ情報、および ``components/esp_blockdev/include/esp_blockdev.h`` で定義された一連の操作へアクセスできる :cpp:type:`esp_blockdev_handle_t` ハンドルの形でこのインターフェースを公開します。上位のコードはそのメタデータを調べ、利用可能なコールバックを呼び出して I/O 操作を実行できます。

統一インターフェースにより、複数の汎用コンポーネントを連鎖させた BDL スタックでストレージ用途を実現できます。ドライバは物理デバイスへのアクセスを表すハンドルを提供します。ミドルウェアコンポーネントはそのハンドルを消費し、動作を拡張 （例: デバイス上の領域を分割する、ウェアレベリング能力を追加する） して、次の層へ新しいハンドルを公開します。チェーン最上位のファイルシステムなどは純粋なデバイス消費者です。このモデルでは、各層が下記のインターフェース契約を守る限り、ファイルシステム、ミドルウェア、物理ドライバを組み合わせて使えます。

.. blockdiag::
    :caption: ブロックデバイス層スタックの例
    :align: center

    blockdiag blockdev-stack {
        default_fontsize = 14;
        node_height = 60;
        orientation = portrait;
        default_group_color = none;

        nvs [label = "NVS\n(nvs_flash)"];
        fatfs [label = "FATFS\n(fatfs)"];
        littlefs [label = "LittleFS\n(esp_littlefs)"];
        consumer [label = "Block device\nconsumers", shape = ellipse];

        wl [label = "Wear Levelling\n(wear_levelling)"];
        middleware_1 [label = "Block device\nmiddleware", shape = ellipse];

        nvs_part [label = "NVS Partition\n(esp_partition)"];
        littlefs_part [label = "LittleFS Partition\n(esp_partition)"];
        fat_part [label = "FAT Partition\n(esp_partition)"];
        middleware_2 [label = "Block device\nmiddleware", shape = ellipse];

        spi [label = "Flash\n(spi_flash)"];
        provider [label = "Block device\nprovider", shape = ellipse];

        d1 [shape = none, width = 1, height = 1];
        d2 [shape = none, width = 1, height = 1];
        d3 [shape = none, width = 1, height = 1];

        nvs -> nvs_part -> spi;
        fatfs -> wl -> fat_part -> spi;
        littlefs -> littlefs_part -> spi;

        consumer -> middleware_1 -> middleware_2 -> provider;

        group { orientation = landscape; fatfs; littlefs; nvs; }
        group { orientation = landscape; wl; }
        group { orientation = landscape; fat_part; littlefs_part; nvs_part; }
        group { orientation = landscape; d3; spi; }
    }


ブロックデバイスの使用
----------------------

ハンドル
^^^^^^^^

ブロックデバイスには :cpp:type:`esp_blockdev_handle_t` 経由でアクセスします。ハンドルは、``<component>_get_blockdev()`` の規則に従い、所有コンポーネントから返され、デバイスが不要になったら、デバイス自身の ``release`` 操作 ``dev->ops->release(dev)`` で解放する必要があります。ハンドルは不透明として扱い、``components/esp_blockdev/include/esp_blockdev.h`` の公開 API だけを使い、参照するメモリを移動または変更しないでください。

ジオメトリとフラグ
^^^^^^^^^^^^^^^^^^

各デバイスは、容量と最小の読み取り、書き込み、消去の粒度を報告する :cpp:type:`esp_blockdev_geometry_t` 構造体を公開します。オプションの推奨サイズはパフォーマンスのヒントですが、必須値に対する整列チェックの代わりにはなりません。付随する :cpp:type:`esp_blockdev_flags_t` 構造体は、読み取り専用メディア、暗号化、書き込み前の消去が必要かどうかなどの性質を示します。ミドルウェアは見かけのジオメトリサイズを変更できますが、作成時に下位層が要件を満たすことを確認し、下位デバイスが正しくだけアクセスされるようにする必要があります。

操作
^^^^

:cpp:type:`esp_blockdev_ops_t` 構造体は、読み取り、書き込み、消去、同期、ioctl、解放のコールバックを定義します。コールバックを呼ぶ前に、指定したポインタが ``NULL`` でないことを確認してください。``NULL`` ポインタは、その操作がサポートされていないことを示します。呼び出し側はジオメトリデータを使って整列と境界を検証し、NAND 系メディアへの書き込み前に消去を発行するなど、フラグに基づく要件を守る責任があります。

典型的なフロー
^^^^^^^^^^^^^^

1. ドライバまたはミドルウェアプロバイダからハンドルを得る。
2. ジオメトリとフラグを調べ、必要な整列、利用可能な容量、特別な扱いを決める。
3. プロバイダが公開する操作テーブル経由で読み取り、書き込み、消去、同期要求を発行する。
4. すべての操作が完了したら、上位コンポーネントへハンドルを渡すか、解放する。

例
^^

.. code-block:: c

   esp_blockdev_handle_t dev = my_component_get_blockdev();
   const esp_blockdev_geometry_t *geometry = dev->geometry;
   if (dev->ops->read && (sizeof(buffer) % geometry->read_size) == 0) {
       ESP_ERROR_CHECK(dev->ops->read(dev, buffer, sizeof(buffer), 0, sizeof(buffer)));
   }
   if (dev->ops->release) {
       ESP_ERROR_CHECK(dev->ops->release(dev));
   }

命名規則
^^^^^^^^

BDL のスタックは複数の所有レベルにまたがり、各レベルには動詞の組がちょうど 1 つあります。コード、ログ、ドキュメントでこれらを一貫して使ってください。これらの操作に、同義語の ``acquire`` 、``obtain`` 、``build`` 、``construct`` 、``assemble`` 、``tear down`` は使わないでください。

.. list-table::
   :header-rows: 1
   :widths: 25 20 20 35

   * - レベル
     - 作成
     - 破棄
     - 例
   * - 単一の BDL ハンドル
     - ``get``
     - ``release``
     - ``wl_get_blockdev()`` 、``dev->ops->release(dev)``
   * - 自分で媒体を割り当てる単一の BDL ハンドル
     - ``create``
     - ``release``
     - ``esp_blockdev_memory_create_with_heap_caps()``
   * - スタックに結び付いたコンシューマ
     - コンシューマ自身の動詞
     - 対応する相手
     - ``esp_vfs_fat_bdl_mount()`` / ``esp_vfs_fat_bdl_unmount()``
   * - アプリケーションが所有するスタック
     - ``create``
     - ``destroy``
     - ``bdl_stack_create()`` / ``bdl_stack_destroy()``

``get`` は、パーティション、フラッシュチップ、SD カード、呼び出し側が渡したバッファ、親デバイスの領域など、すでに存在する媒体を呼び出しが適合させるときに使います。その場合、媒体はハンドルより長く残り、ハンドルはその見え方にすぎません。``create`` は、呼び出し自身が裏付けの記憶域を割り当てるときに使います。そのため、ハンドルを解放するとデータも捨てられます。

``release`` は常にちょうど 1 つのハンドルを指し、``destroy`` は常にスタック全体を指すので、この 2 つは入れ替えられません。スタック作成関数の中では、``unwind`` が、それまでに作った層を解放するエラー経路の名前です。途中まで作ったスタックに作用するため、完成したスタックを前提とする ``destroy`` とは別です。

コンシューマは自分の領域の用語を保ち、BDL はそれを上書きしません。ファイルシステムは mount と unmount を使い、NVS は初期化と非初期化を使います。必要なのは、コンシューマの組が対称であることだけです。

スタックの層では、最下層を **provider** 、両方向に BDL のリンクを持つ層を **middleware** 、最上層を **consumer** と呼びます。作成は下から上へ進み、破棄は上から下へ進みます。

:example:`storage/bdl/basic` は、内部 SPI フラッシュ上のこのスタックです。VFS FatFS が BDL のコンシューマです。``esp_vfs_fat_bdl_mount()`` はウェアレベリングのハンドルを取り、ボリュームを VFS へ登録します。その層は、自分自身のブロックデバイスハンドルを上へ公開しません。ウェアレベリングが BDL のミドルウェアです。パーティションのハンドルが BDL のプロバイダです。

.. mermaid::

    flowchart TB
        app["Application<br/>POSIX calls on /spiflash"]
        vfs["BDL consumer<br/>VFS FatFS<br/>esp_vfs_fat_bdl_mount()<br/>no block-device handle upward"]
        wl["BDL middleware<br/>wear levelling<br/>wl_get_blockdev()"]
        part["BDL provider<br/>partition<br/>esp_partition_get_blockdev()"]
        flash["storage partition<br/>internal SPI flash"]
        app --> vfs
        vfs -->|"consumes the wear-levelling handle"| wl
        wl -->|"consumes the partition handle"| part
        part --> flash

契約
----

フラグ （:cpp:type:`esp_blockdev_flags_t`）
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* フラグはデバイス作成時に一度だけ初期化し、ハンドルの存続期間中は不変に保つ必要があります。
* ``read_only`` では、書き込み、消去、状態を変える ioctl コマンドは :c:macro:`ESP_ERR_INVALID_STATE` などのエラーで失敗する必要があります。
* ``encrypted`` はメディア上のデータが暗号化されていることを示します。上位層は平文の可視性や透過的なマッピングを前提にしてはいけません。
* ``erase_before_write`` は、書き込みが成功するには対象範囲の事前消去が必要であることを呼び出し側に伝えます。消去を挟まず同じ範囲へ複数回書き込むと、動作は未定義ですが、おそらくデータ破損になります。
* ``and_type_write`` は NAND/NOR 型の動作を示します。プログラムはビットをクリアするだけ （1→0） で、実質 ``既存ビット & 新ビット`` として保存されます。すでに 0 のビットは、書き込み要求が 1 を供給しても 0 のままです。復元するには先に消去が必要です。
* ``default_val_after_erase`` は、消去後の領域が ``0x00`` か ``0xFF`` として読まれるかを識別し、ミドルウェアがセンチネル値を一貫させられます。

ジオメトリ （:cpp:type:`esp_blockdev_geometry_t`）
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* ``disk_size`` はバイト単位の総アクセス可能容量です。終了オフセットがこの値を超える要求は拒否する必要があります。
* ``read_size``、``write_size``、``erase_size`` はバイト単位の必須整列単位です。オフセットと長さは、操作実行前に対応するサイズに整列している必要があります。
* 推奨サイズは呼び出し側が守るとスループットが上がりますが、最小整列チェックの代わりにはなりません。実装は必須粒度を満たす要求は受け付ける必要があります。
* ユーザーが同一の下位デバイスの読み書き版と読み取り専用版を見る場合、``read_only`` フラグを除きジオメトリは同一である必要があります。特に、読み取り専用版と読み書き版で ``read_size``、``write_size``、``erase_size`` は一致すべきです。``recommended_*`` 値も一致が期待され、明確な利点がある場合のみ異なり （その場合は文書化すべきです）。

操作 （:cpp:type:`esp_blockdev_ops_t`）
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

``read(dev_handle, dst_buf, dst_buf_size, src_addr, data_read_len)``
  * 動作: 成功時にちょうど ``data_read_len`` バイトを ``dst_buf`` にコピーします。
  * 前提条件: ``dst_buf`` が有効で、``src_addr`` と ``data_read_len`` が ``read_size`` に整列し、``src_addr + data_read_len <= disk_size``、``data_read_len <= dst_buf_size`` です。
  * 事後条件: コピー成功時は :c:macro:`ESP_OK` を返し、失敗時は関連する ``ESP_ERR_*`` コードを伝播します。

``write(dev_handle, src_buf, dst_addr, data_write_len)``
  * 前提条件: デバイスが ``read_only`` でないこと。``src_buf`` が少なくとも ``data_write_len`` バイトをカバーすること。オフセットと長さが ``write_size`` に整列し ``disk_size`` 内にあること。
  * 動作: ``erase_before_write`` が設定されているとき、呼び出し側は事前に ``erase`` を発行する必要があります。``and_type_write`` が設定されているとき、ハードウェアは既存内容とのビット単位 AND を適用するため、保存結果は ``旧値 & 新値`` になります。以前の書き込みでクリアされたビットは、先に範囲を消去しない限りクリアされたままです。
  * 事後条件: 要求範囲がデバイスに受け入れられたら :c:macro:`ESP_OK` を返します （``sync`` 実行までデータは中間バッファにある場合があります）。整列不正、範囲外、読み取り専用の試みは :c:macro:`ESP_ERR_INVALID_ARG` または :c:macro:`ESP_ERR_INVALID_STATE` を返すべきで、実装は範囲が部分的に更新された状態を残さないようにする必要があります。
  * 注: ``and_type_write`` のデバイスでは書き込みは既存内容に依存するため、書き込み直後に同じ （または重なる） 範囲を読むには、キャッシュが完全にマージされた値を反映させるために先に ``sync`` が必要な場合があります。

``erase(dev_handle, start_addr, erase_len)``
  * 前提条件: デバイスが消去を許可すること。``start_addr`` と ``erase_len`` が ``erase_size`` に整列し、範囲が ``disk_size`` 内にあること。
  * 事後条件: 成功時、範囲は ``default_val_after_erase`` として読み戻せます。整列不正または範囲外の要求は :c:macro:`ESP_ERR_INVALID_ARG` を返すべきです。ハードウェア障害はドライバ固有の ``ESP_ERR_*`` で伝播されることが期待されます。

``sync(dev_handle)``
  * 保留中の書き込みをフラッシュします。このコールバックを省略するデバイスは書き込みスルー意味論で動作します。
  * 事後条件: 以前報告された書き込みはすべて （下位デバイスを含む） 安定ストレージに到達してから :c:macro:`ESP_OK` が返ります。タイムアウトや転送の問題は :c:macro:`ESP_ERR_TIMEOUT` または別の関連 ``ESP_ERR_*`` として表面化すべきです。

``ioctl(dev_handle, cmd, args)``
  * コマンド識別子 ``0x00–0x7F`` は ESP-IDF システム用に予約されています。``0x80–0xFF`` はユーザー定義拡張用です。
  * 各コマンドは独自のペイロードレイアウトを定義します。``args`` は ``void *`` のため、ラッパーは理解できるコマンドについてだけバッファを検証または再解釈でき、それ以外はペイロードを不透明として扱う必要があります。
  * コマンドを処理できないラッパーは、可能ならスタック内の次のデバイスへ変更なく転送すべきです。未認識コマンドで :c:macro:`ESP_ERR_NOT_SUPPORTED` を返すのは最下位デバイスのみが期待されます。
  * スタックに非透過的なアドレスマッピングがある場合、生アドレスを埋め込むコマンドの転送は本質的に危険です。中間層は不透明ペイロードを翻訳できないため、動作は未定義で、通常は失敗します。そのようなコマンドは明示的にブロックするか、スタック構成ではサポート外として文書化すべきです。

``release(dev_handle)``
  * デバイスリソースを解放するオプションのデストラクタです。繰り返し呼び出しても成功するか、:c:macro:`ESP_ERR_INVALID_STATE` のような無害なエラーを返す冪等である必要があります。

エラー処理
^^^^^^^^^^

コールバックは成功時に :c:macro:`ESP_OK` を返し、呼び出し側が障害を診断できるよう ``ESP_ERR_*`` コードは変更せず伝播すべきです。ミドルウェアとアプリケーションは、スタック内でマスクするのではなく下位デバイスからのエラーを伝播することが期待されます。NULL 関数ポインタは「操作非サポート」として扱ってください。

検証
^^^^

実装には、整列チェック、フラグ駆動の動作 （読み取り専用、書き込み前消去、NAND 型書き込み）、スタックデバイスを通したエラー伝播をカバーするテストを含めるべきです。下位ハンドルをラップするミドルウェアは、スタック全体でハンドルのライフタイム管理が一貫していることも検証する必要があります。

.. _blockdev-ioctl-management:

ioctl コマンド管理
------------------

ioctl コマンド空間 （``0x00``–``0xFF``） は ESP-IDF プロジェクト内のすべてのコンポーネントで共有されます。統合時の黙った衝突を防ぐため、ブロックデバイス層はビルド時のオーバーラップチェッカーを提供し、コンポーネントツリー全体のコマンド予約を検証します。

コマンド範囲
^^^^^^^^^^^^

=============  ====================================  ==============================
範囲           ベースマクロ                            目的
=============  ====================================  ==============================
``0x00–0x7F``  ``ESP_BLOCKDEV_CMD_SYSTEM_BASE``       ESP-IDF system commands
``0x80–0xFF``  ``ESP_BLOCKDEV_CMD_USER_BASE``         User / component extensions
=============  ====================================  ==============================

予約マクロ
^^^^^^^^^^

コンポーネントは次のマクロ （``esp_blockdev.h`` で定義） を使って ioctl コマンド割り当てを宣言します。

.. code-block:: c

   // Reserve an inclusive range of command values
   ESP_BLOCKDEV_RESERVE_CMD_RANGE(component, start, end);

   // Reserve exactly one command value (shorthand for start == end)
   ESP_BLOCKDEV_RESERVE_CMD(component, start);

``start`` と ``end`` は両方とも含む範囲で、次を満たす必要があります。

* ``0 <= start <= end <= 255``

例
""

.. code-block:: c

   #include "esp_blockdev.h"

   /* Reserve system commands 0x0A – 0x14 for nand_flash */
   ESP_BLOCKDEV_RESERVE_CMD_RANGE(nand_flash,
       ESP_BLOCKDEV_CMD_SYSTEM_BASE + 10,
       ESP_BLOCKDEV_CMD_SYSTEM_BASE + 20);

   /* Reserve a single user command for sdcard */
   ESP_BLOCKDEV_RESERVE_CMD(sdcard, ESP_BLOCKDEV_CMD_USER_BASE + 1);

定義ファイルの登録
^^^^^^^^^^^^^^^^^^

ioctl 定義を所有する各コンポーネントは、予約マクロを含む 1 つ以上のファイルをビルドシステムに登録する必要があります。コンポーネントの ``CMakeLists.txt`` で行います。

.. code-block:: cmake

   idf_build_set_property(
       ESP_BLOCKDEV_IOCTL_DEF_FILES
       "${CMAKE_CURRENT_LIST_DIR}/include/my_ioctl_defs.h"
       APPEND
   )

``esp_blockdev`` コンポーネント自身もヘッダーを登録するため、コアコマンド （``ESP_BLOCKDEV_CMD_MARK_DELETED``、``ESP_BLOCKDEV_CMD_ERASE_CONTENTS``） は常にチェックされます。

オーバーラップまたは無効な範囲が検出されると、衝突するコンポーネント名、16 進範囲、ソースファイルパスを示す診断付きでビルドが失敗します。
- :example:`storage/bdl/advanced/fatfs_ext_flash_jrnl` （``fatfs_ext_flash_jrnl_bdl``） は外部 NOR をジャーナルします。``esp_flash`` → 汎用パーティション → ウェアレベリング → ``esp_jrnl`` → FatFS です。

.. note::

    隣接する範囲は有効です。例えば ``0x10 – 0x1F`` と ``0x20 – 0x2F`` は **重複しません** 。

- :example:`storage/bdl/advanced/fatfs_sdmmc_gpart_jrnl` （``fatfs_sdmmc_gpart_jrnl_bdl``） は SD カードの 1 スライスをジャーナルします。SDMMC → 汎用パーティション → ``esp_jrnl`` → FatFS です。

.. _blockdev-apis:

- :example:`storage/bdl/advanced/fatfs_sdmmc_jrnl` （``fatfs_sdmmc_jrnl_bdl``） は SD カード全体をジャーナルします。``sdmmc_get_blockdev()`` → ``esp_jrnl_get_blockdev()`` → FatFS です。

アプリケーションの例
--------------------

- :example:`storage/bdl/basic` （``fatfs_wl_bdl``） は、内部 SPI フラッシュ上の読み書き可能な FAT ボリューム向けの基本的な BDL スタックを示します。``esp_partition`` → ウェアレベリング → ``esp_vfs_fat_bdl_mount()`` 経由の FatFS です。
- :example:`storage/bdl/fatfs_sdmmc` （``fatfs_sdmmc_bdl``） は、SD カード全体に FatFS をマウントします。``sdmmc_get_blockdev()`` → ``esp_vfs_fat_bdl_mount()`` です。
- :example:`storage/bdl/advanced/fatfs_ext_flash` （``fatfs_ext_flash_bdl``） は、外部 NOR に FatFS を置きます。``esp_flash_get_blockdev()`` → 汎用パーティション → ウェアレベリング → FatFS です。チップが 1 MiB より小さいときは、スライスはチップ全体です。
- :example:`storage/bdl/fatfs_sdmmc_gpart` （``fatfs_sdmmc_gpart_bdl``） は、SD カードの 1 スライスに FatFS をマウントします。``sdmmc_get_blockdev()`` → ``esp_blockdev_generic_partition_get()`` → ``esp_vfs_fat_bdl_mount()`` です。
- :example:`storage/bdl/advanced/nvs_ext_flash` （``nvs_ext_flash_bdl``） は、外部 NOR の 24 KB スライスに NVS を置きます。``esp_flash_get_blockdev()`` → ``esp_blockdev_generic_partition_get()`` → ``nvs_flash_init_partition_bdl()`` です。
- :example:`storage/bdl/nvs_partition` （``nvs_partition_bdl``） は、パーティションのブロックデバイスから NVS を初期化します。``esp_partition_get_blockdev()`` → ``nvs_flash_init_partition_bdl()`` です。
- :example:`storage/generic_partition_bdl` は、ブロックデバイス層だけを使って実行時に生ブロックデバイスをパーティション分割する方法を示します。MBR パーティションテーブルをディスク全体の BDL （SPI フラッシュデータパーティションまたは SD/eMMC カード） に書き込み、汎用パーティション BDL スライスに FATFS と LittleFS をマウントします。
- :example:`storage/bdl/advanced/fatfs_wl_jrnl` （``fatfs_wl_jrnl_bdl``） は、基本スタックにジャーナルを加えたものです。``esp_partition`` → ウェアレベリング → ``esp_jrnl`` → FatFS です。

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/blockdev.html>`_
