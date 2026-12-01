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

日本語版にあるのは、このホームページと「はじめに」です。API リファレンス、API ガイド、ハードウェア、セキュリティ、移行ガイド、ライブラリは英語版を参照してください。

.. image:: ../_static/get-started.png
   :alt: はじめに
   :target: get-started/index.html

`はじめに <get-started/index.html>`_

.. image:: ../_static/api-reference.png
   :alt: API リファレンス
   :target: https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/index.html

`API リファレンス <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/index.html>`__

.. image:: ../_static/api-guides.png
   :alt: API ガイド
   :target: https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/index.html

`API ガイド <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/index.html>`__


.. toctree::
   :hidden:

   get-started/index
   versions
   resources
   about
   copyright
   languages
