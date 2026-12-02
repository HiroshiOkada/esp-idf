エラーコードとヘルパー関数
===========================

:link_to_translation:`en:[English]`

この章では、ESP-IDF でよく使われるエラーコードの定義と、エラー処理に関するいくつかのヘルパー関数を説明します。

ESP-IDF におけるエラーコード全般については、英語版の `エラー処理 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/error-handling.html>`_ を参照してください。

ESP-IDF で定義されているエラーコードの一覧は、英語版の `エラーコードリファレンス <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/error-codes.html>`_ を参照してください。

.. _registering-error-codes:

エラーコードの登録
------------------

ESP-IDF は、ビルド時にすべてのコンポーネントからエラーコード定義を自動的に集める、合成可能なエラーコード登録システムを使います。これにより、:cpp:func:`esp_err_to_name` および :cpp:func:`esp_err_to_name_r` は、中央レジストリを手動で保守しなくても、プロジェクト全体で定義されたエラーコードを参照できます。

仕組み
^^^^^^

エラーコードは、リンク時に ``.esp_err_msg_tbl`` というリンカセクションを使って登録されます。コンポーネントのヘッダーファイルでエラーコードを定義する場合は、ビルドシステムにそのヘッダーを登録する必要があります。ビルドシステムは次の処理を行います。

1. ビルド時にエラーコード定義を抽出する
2. それらを ``.esp_err_msg_tbl`` セクションへ配置する C コードを生成する
3. 自動的にアプリケーションへリンクする

リンカは、すべてのコンポーネントのエラーコードエントリを単一の配列に集め、実行時に :cpp:func:`esp_err_to_name` が検索します。

コンポーネントのエラーコードを登録する
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

コンポーネントからエラーコードを登録するには、コンポーネントの ``CMakeLists.txt`` に次の行を追加します。

.. code-block:: cmake

    idf_define_esp_err_codes(HEADERS include/my_component.h)

``include/my_component.h`` は、エラーコード定義を含むヘッダーファイルへのパスに置き換えてください。複数のヘッダーを指定できます。

.. code-block:: cmake

    idf_define_esp_err_codes(HEADERS
        include/my_api.h
        include/my_driver.h
    )

ビルドシステムはこれらのヘッダーを自動的に処理し、エラーコードのパターン（通常は ``ESP_ERR_`` などで始まる）に一致する ``#define`` ディレクティブを登録します。

例
^^

コンポーネントのヘッダーファイル ``include/my_component.h`` に次のように書きます。

.. code-block:: c

    #pragma once

    #include "esp_err.h"

    #define ESP_ERR_MY_COMPONENT_BASE    0x7000
    #define ESP_ERR_MY_COMPONENT_INIT    (ESP_ERR_MY_COMPONENT_BASE + 1)  /*!< Component initialization failed */
    #define ESP_ERR_MY_COMPONENT_BUSY    (ESP_ERR_MY_COMPONENT_BASE + 2)  /*!< Component is busy */

コンポーネントの ``CMakeLists.txt`` には次を書きます。

.. code-block:: cmake

    idf_component_register(SRCS "my_component.c"
                          INCLUDE_DIRS "include"
                          PRIV_REQUIRES esp_common)

    # Register error codes
    idf_define_esp_err_codes(HEADERS include/my_component.h)

プロジェクトをビルドした後、``esp_err_to_name(ESP_ERR_MY_COMPONENT_INIT)`` を呼ぶと、文字列 ``"ESP_ERR_MY_COMPONENT_INIT"`` が返ります。

.. note::

    ほとんどの ESP-IDF コンポーネントは、すでにエラーコードが登録されています。独自のカスタムコンポーネント向け、または既存コンポーネントに追加した新しいエラーコード向けにだけ、``idf_define_esp_err_codes()`` を追加すれば足ります。

.. _esp-check-api-ref:

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_err.html>`_

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_err.html>`_
