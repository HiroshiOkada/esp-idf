ESP-IDF プログラミングガイド
=============================

.. attention::

    **This fork exists only to write and publish Japanese documentation.**
    It is not an official Espressif tree, and it is not for firmware features, bugfixes, or releases.

    **このフォークは、日本語ドキュメントを書き、公開するためだけにあります。**
    Espressif の公式ツリーではなく、ファームウェアの機能追加、不具合修正、リリースのためのものではありません。

:link_to_translation:`en:[English]`

.. only:: fast_build

    .. warning::

        このプレビューには関数 API のドキュメントは含まれません。完全なドキュメントを生成するには、MR に docs_full ラベルを追加してください。

これは Espressif の IoT 開発フレームワーク (`esp-idf <https://github.com/espressif/esp-idf>`_) のドキュメントです。ESP-IDF は `ESP32、ESP32-S、ESP32-C、ESP32-H、ESP32-P シリーズ SoC <https://www.espressif.com/en/products/socs>`_ の公式開発フレームワークです。

.. only:: html

    このドキュメントは {IDF_TARGET_NAME} SoC で ESP-IDF を使う手順を説明します。別の SoC に切り替えるには、左上のドロップダウンからターゲットを選んでください。

.. only:: latex

    このドキュメントは {IDF_TARGET_NAME} SoC で ESP-IDF を使う手順を説明します。

.. only:: esp32c2

    .. important::

        {IDF_TARGET_NAME} シリーズには現在 ESP8684 のみが含まれます。本文中の {IDF_TARGET_NAME} は ESP8684 を指します。

日本語版にあるのは、このホームページ、「はじめに」、ハードウェアリファレンス、ESP32-S3 で使う API ガイド（ビルドシステム、起動、エラー処理、メモリ、コアダンプ、パーティション、ブートローダー、パニックハンドラー、外部 RAM、JTAG、Kconfig、トレース、ツール、低消費電力、パフォーマンス、Wi-Fi、lwIP、USB コンソール）、日常的に開く API リファレンス（UART、SPI、SPI フラッシュ、I2C、I2S、ADC、LCD、GPIO、タイマ、TWAI、カメラ、パルスカウンタ、温度センサー、Wi-Fi、ESP-NETIF、ストレージ、プロトコル、プロビジョニング、FreeRTOS、ヒープ、ログ、スリープ、電力管理、ULP、eFuse、HMAC、RSA デジタル署名、OTA、コンソール）、セキュリティの概要（フラッシュ暗号化、セキュアブート、脆弱性）、OpenThread、および ESP-IDF 5.0 から 6.2 までの移行ガイドです。Bluetooth LE のガイド、Bluedroid と NimBLE の API、ESP-BLE-MESH、BluFi も含みます。Bluetooth Classic は ESP32-S3 では使えないため、目次には入れていません。他チップの eFuse 表と電源管理の表も含みます。ビルドシステム v2、貢献ガイドも含みます。LE Audio は ESP32-S3 では使えないため、目次には入れていません。ESP-TEE は ESP32-S3 では使えないため、目次には入れていません。

.. image:: ../_static/get-started.png
   :alt: はじめに
   :target: get-started/index.html

`はじめに <get-started/index.html>`_

.. image:: ../_static/api-reference.png
   :alt: API リファレンス
   :target: api-reference/index.html

`API リファレンス <api-reference/index.html>`_

.. image:: ../_static/api-guides.png
   :alt: API ガイド
   :target: api-guides/index.html

`API ガイド <api-guides/index.html>`_


.. toctree::
   :hidden:

   get-started/index
   hw-reference/index
   api-guides/index
   api-reference/index
   security/index
   migration-guides/index
   libraries-and-frameworks/index
   contribute/index
   versions
   resources
   about
   copyright
   languages
