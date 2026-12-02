SD SPI ホストドライバー
=======================

:link_to_translation:`en:[English]`

概要
----

SD SPI ホストドライバーは、SPI ホストを利用する SPI マスタードライバーを使って、1 枚以上の SD カードと通信できます。各カードは SD SPI デバイス経由でアクセスされ、:cpp:func:`sdspi_host_init_device` で SPI バスにデバイスを接続したときに返る SD SPI ハンドル :cpp:type:`sdspi_dev_handle_t` で表されます。SPI バスは事前に :cpp:func:`spi_bus_initialize` で初期化されている必要があります。

.. only:: esp32

    このドライバーの命名パターンは :doc:`sdmmc_host` との類似性から採用されています。同様に、両ドライバーの API もよく似ています。

    SPI モードで SD カードにアクセスする SD SPI ドライバーはスループットは低くなりますが、ピン選択の柔軟性が高まります。GPIO マトリックスの助けを借りれば、SPI 周辺機能の信号を {IDF_TARGET_NAME} の任意のピンにルーティングできます。一方、SD 1 ビット／4 ビットモードでカードにアクセスする SDMMC ホストドライバー（:doc:`sdmmc_host` 参照）を使うと、専用 IO_MUX ピンへのルーティングが必要ですが、より高いスループットが得られます。

基盤となる :doc:`spi_master` の SD SPI ホストドライバーにより、SPI バスは SD カードとほかの SPI デバイス間で共有できます。SPI マスタードライバーが各タスクからの排他アクセスを扱います。

SD SPI ドライバーはソフトウェア制御の CS 信号を使います。

使い方
------

まず、マクロ :c:macro:`SDSPI_DEVICE_CONFIG_DEFAULT` で SD SPI デバイスを初期化する構造体 :cpp:type:`sdspi_device_config_t` を初期化します。このマクロは既定のピンマッピングも埋めます。それは SDMMC ホストドライバーと同じです。構造体のホストとピンを望む値に変更し、``sdspi_host_init_device`` を呼んで SD SPI デバイスを初期化しバスに接続します。

次に、マクロ :c:macro:`SDSPI_HOST_DEFAULT` で上位層（SD／SDIO／MMC ドライバー）の状態と設定を保持する :cpp:type:`sdmmc_host_t` 構造体を初期化します。構造体の ``slot`` パラメータを、``sdspi_host_init_device`` から返された SD SPI デバイスハンドルに変更します。:cpp:type:`sdmmc_host_t` を渡して ``sdmmc_card_init`` を呼び、SD カードをプローブして初期化します。

これで SD／SDIO／MMC ドライバーの関数でカードにアクセスできます。

その他の詳細
------------

多くのアプリケーションで通常使うのは次の API 関数だけです。

- :cpp:func:`sdspi_host_init`
- :cpp:func:`sdspi_host_init_device`
- :cpp:func:`sdspi_host_remove_device`
- :cpp:func:`sdspi_host_deinit`

ほかの関数の多くは、:cpp:type:`sdmmc_host_t` 構造体内の関数ポインタ経由でプロトコル層の SD／SDIO／MMC ドライバーが使います。詳細は `ストレージ sdmmc（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/sdmmc.html>`_ を参照してください。

.. note::

    SPI 経由の SD は SPI ドライバーの制限により、:c:macro:`SDMMC_FREQ_DEFAULT` を超える速度はサポートされません。

.. warning::

    SD カードとほかの SPI デバイスで SPI バスを共有する場合、制限があります。:doc:`sdspi_share` を参照してください。

.. todo

..    The SD SPI API reference could use more detail such as:
..    - Configuration. What are some key points of concern regarding slot configuration.
..    - Which function/how is a transaction done?
..    - Are there code snippets or corresponding application examples?

関連ドキュメント
----------------

.. toctree::
   :maxdepth: 1

   sdspi_share


API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/sdspi_host.html>`_
