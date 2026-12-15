Parallel IO
===========

:link_to_translation:`en:[English]`

はじめに
--------

[`Parallel IO Peripheral <{IDF_TARGET_TRM_EN_URL}#parlio>`__] は、LED マトリクス、LCD ディスプレイ、プリンター、カメラなどの外部デバイスに接続できる汎用パラレルインターフェースです。このペリフェラルには独立した TX ユニットと RX ユニットがあり、各ユニットは最大 8 または 16 本のデータ信号と 1 または 2 本のクロック信号を持てます。

Parallel IO ペリフェラルの TX ドライバーと RX ドライバーは独立に設計されており、``driver/parlio_tx.h`` または ``driver/parlio_rx.h`` をインクルードして使います。

.. toctree::
    :maxdepth: 1

    parlio_tx
    parlio_rx

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/parlio/index.html>`_
