ストレージ
============

:link_to_translation:`en:[English]`

FatFs
-------

``esp_vfs_fat_sdmmc_unmount()`` は非推奨になりました。代わりに :cpp:func:`esp_vfs_fat_sdcard_unmount()` を使えます。この API は以前の ESP-IDF バージョンでも非推奨でしたが、非推奨の警告も移行ガイドもありませんでした。ESP-IDF v5.1 以降、この ``esp_vfs_fat_sdmmc_unmount()`` API を呼び出すと、非推奨の警告が出ます。


SPI_FLASH
-----------

- :cpp:func:`spi_flash_get_counters` は非推奨です。代わりに :cpp:func:`esp_flash_get_counters` を使ってください。
- :cpp:func:`spi_flash_dump_counters` は非推奨です。代わりに :cpp:func:`esp_flash_dump_counters` を使ってください。
- :cpp:func:`spi_flash_reset_counters` は非推奨です。代わりに :cpp:func:`esp_flash_reset_counters` を使ってください。
