ストレージ
============

:link_to_translation:`en:[English]`

パーティション API の新しいコンポーネント
-------------------------------------------

破壊的変更: パーティション API のコードは、すべて新しいコンポーネント :component:`esp_partition` へ移されました。影響を受ける関数とデータ型の完全な一覧は、ヘッダーファイル :component_file:`esp_partition.h <esp_partition/include/esp_partition.h>` を参照してください。

これらの API 関数とデータ型は、以前は :component:`spi_flash` コンポーネントの一部でした。そのため、既存のアプリケーションが ``spi_flash`` に依存していると、esp_partition_* の API やデータ型を直接使う場合にビルドが失敗することがあります（たとえば、``#include "esp_partition.h"`` がある行の ``fatal error: esp_partition.h: No such file or directory``）。このような問題が起きた場合は、プロジェクトの CMakeLists.txt ファイルを次のように更新してください。

元の依存関係の設定:

.. code-block:: cmake

   idf_component_register(...
                          REQUIRES spi_flash)

更新後の依存関係の設定:

.. code-block:: cmake

   idf_component_register(...
                          REQUIRES spi_flash esp_partition)

.. note::

   プロジェクトに応じて、該当する ``REQUIRES`` または ``PRIV_REQUIRES`` の節を更新してください。上記のコード片は一例です。

問題が解決しない場合はお知らせください。コードの移行を支援します。


SDMMC/SDSPI
-------------

SDMMC／SDSPI インターフェース上の SD カードの周波数は、``sdmmc_host_t.max_freq_khz`` を通じて、``SDMMC_FREQ_PROBING`` （400 kHz）、``SDMMC_FREQ_DEFAULT`` （20 MHz）、``SDMMC_FREQ_HIGHSPEED`` （40 MHz）だけでなく、特定の値に設定できるようになりました。以前は、上記のいずれでもないカスタム周波数を指定した場合でも、それ以下で最も近い値が選ばれていました。

現在、下位のドライバーは、列挙項目の選択ではなく、利用できる周波数分周器から得られる、最も近い適切な値を計算します。既存のアプリケーションコードを変えなくても、SD カードとの通信で問題が起きることがあります。このような問題が起きた場合は、うまく動作する値が見つかるまで、希望する値の前後で別の周波数を試し続けてください。計算され、実際に適用された周波数の値を確認するには、``void sdmmc_card_print_info(FILE* stream, const sdmmc_card_t* card)`` 関数を使ってください。

FatFs
-------

FatFs は v0.14 に更新されました。その結果、``f_mkfs()`` の関数シグネチャが変わりました。新しいシグネチャは ``FRESULT f_mkfs (const TCHAR* path, const MKFS_PARM* opt, void* work, UINT len);`` であり、第 2 引数に ``MKFS_PARM`` 構造体を使います。

パーティションテーブル
------------------------

パーティションテーブル生成ツールは、境界に揃っていないパーティションをサポートしなくなりました。パーティションテーブルを生成するとき、``ESP-IDF`` は、オフセットが 4 KB に揃うパーティションだけを受け付けます。この変更が影響するのは、新しいパーティションテーブルの生成だけです。すでに存在するパーティションへの読み書きは、変わりません。


VFS
-----

``esp_vfs_semihost_register()`` の関数シグネチャは、次のように変わりました。

- 新しいシグネチャは ``esp_err_t esp_vfs_semihost_register(const char* base_path);`` です。
- 古いシグネチャの ``host_path`` パラメータはなくなりました。代わりに、ホスト上のフルパスの設定には OpenOCD コマンド ``ESP_SEMIHOST_BASEDIR`` を使ってください。

関数シグネチャの変更
^^^^^^^^^^^^^^^^^^^^^^^^^^

次の関数は、``void`` または ``nvs_iterator_t`` ではなく ``esp_err_t`` を返すようになりました。以前は、パラメータが無効なときや内部で問題が起きたとき、これらの関数は ``assert()`` するか、``nullptr`` を返していました。``esp_err_t`` が返ることで、より適切なエラー報告が得られます。

- :cpp:func:`nvs_entry_find`
- :cpp:func:`nvs_entry_next`
- :cpp:func:`nvs_entry_info`

戻り値の型が ``esp_err_t`` に変わったため、``nvs_entry_find()`` と ``nvs_entry_next()`` の使い方は変わります。どちらの関数も、イテレーターを返すのではなく、パラメータ経由でイテレーターを変更するようになりました。

NVS パーティションを走査する、以前のプログラミングパターンは次のとおりでした。

.. code-block:: c

    nvs_iterator_t it = nvs_entry_find(<nvs_partition_name>, <namespace>, NVS_TYPE_ANY);
    while (it != NULL) {
            nvs_entry_info_t info;
            nvs_entry_info(it, &info);
            it = nvs_entry_next(it);
            printf("key '%s', type '%d'", info.key, info.type);
    };

NVS パーティションを走査する、新しいプログラミングパターンは次のとおりです。

.. code-block:: c

    nvs_iterator_t it = nullptr;
    esp_err_t res = nvs_entry_find(<nvs_partition_name>, <namespace>, NVS_TYPE_ANY, &it);
    while(res == ESP_OK) {
        nvs_entry_info_t info;
        nvs_entry_info(it, &info); // Can omit error check if parameters are guaranteed to be non-NULL
        printf("key '%s', type '%d'", info.key, info.type);
        res = nvs_entry_next(&it);
    }
    nvs_release_iterator(it);

イテレーターの有効性
^^^^^^^^^^^^^^^^^^^^^^

関数シグネチャが変わったため、パラメータに誤りがあると、``nvs_entry_find()`` から無効なイテレーターを得ることがあります。したがって、``nvs_entry_find()`` を使う前にイテレーターを ``NULL`` へ初期化することが重要です。そうすれば、``nvs_release_iterator()`` を呼ぶ前の複雑なエラーチェックを避けられます。良い例は、上記のプログラミングパターンです。


削除された SDSPI の非推奨 API
-------------------------------

構造体 ``sdspi_slot_config_t`` と関数 ``sdspi_host_init_slot()`` は削除され、それぞれ構造体 ``sdspi_device_config_t`` と関数 ``sdspi_host_init_device()`` に置き換えられました。

ROM SPI フラッシュ
^^^^^^^^^^^^^^^^^^^^

v5.0 より前のバージョンでは、ROM の SPI フラッシュ関数は ``esp32**/rom/spi_flash.h`` 経由でインクルードされていました。そのため、異なる ESP チップに対応するよう書かれたコードには、ターゲットごとの ROM ヘッダーが並んでいることがありました。さらに、すべての API をすべての ESP チップで使えるわけではありませんでした。

現在、共通の API は ``esp_rom_spiflash.h`` に抜き出されています。これは破壊的変更ではありませんが、ESP チップ間の相互互換性を高めるため、このヘッダーの関数だけを使うことを強く推奨します（つまり、``esp_rom_spiflash`` で始まり、``esp_rom_spiflash.h`` からインクルードされる関数です）。

ROM の SPI フラッシュ API を分かりやすくするため、次の関数も改名されました。

- ``esp_rom_spiflash_lock()`` は ``esp_rom_spiflash_set_bp()`` に改名されました。
- ``esp_rom_spiflash_unlock()`` は ``esp_rom_spiflash_clear_bp()`` に改名されました。

SPI フラッシュドライバー
^^^^^^^^^^^^^^^^^^^^^^^^^^

``esp_flash_speed_t`` の ``enum`` 型は、非推奨になりました。代わりに、実際のクロック周波数の値を、フラッシュの設定構造体へ直接渡せます。次の例は、80 MHz のフラッシュ周波数を設定する方法を示します。

.. code-block:: c

    esp_flash_spi_device_config_t dev_cfg = {
        // Other members
        .freq_mhz = 80,
        // Other members
    };

レガシー SPI フラッシュドライバー
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

SPI フラッシュドライバーをより安定させるため、レガシーの SPI フラッシュドライバーは v5.0 で削除されました。レガシーの SPI フラッシュドライバーとは、v3.0 以降の既定の spi_flash ドライバーと、v4.0 以降に設定オプション ``CONFIG_SPI_FLASH_USE_LEGACY_IMPL`` を有効にした SPI フラッシュドライバーのことです。ここでの主要な破壊的変更は、レガシーの spi_flash ドライバーが v5.0 以降サポートされないことです。そのため、レガシードライバーの API と ``CONFIG_SPI_FLASH_USE_LEGACY_IMPL`` 設定オプションは、どちらも削除されました。代わりに、新しい spi_flash ドライバーの API を使ってください。

.. list-table::
    :widths: 50 50
    :header-rows: 1

    * - 削除された項目
      - 代替
    * - ``spi_flash_erase_sector()``
      - ``esp_flash_erase_region()``
    * - ``spi_flash_erase_range()``
      - ``esp_flash_erase_region()``
    * - ``spi_flash_write()``
      - ``esp_flash_write()``
    * - ``spi_flash_read()``
      - ``esp_flash_read()``
    * - ``spi_flash_write_encrypted()``
      - ``esp_flash_write_encrypted()``
    * - ``spi_flash_read_encrypted()``
      - ``esp_flash_read_encrypted()``

.. note::

    プレフィックス ``esp_flash`` を持つ新しい関数は、追加の ``esp_flash_t*`` パラメータを受け取ります。NULL を設定するだけで構いません。これにより、関数はメインフラッシュ（``esp_flash_default_chip``）を対象に動作します。

システム関数が公開されなくなったため、``esp_spi_flash.h`` ヘッダーは非推奨です。フラッシュメモリのマッピング API を使うには、代わりに ``spi_flash_mmap.h`` をインクルードしてください。
