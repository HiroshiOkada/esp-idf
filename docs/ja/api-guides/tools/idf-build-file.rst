スタンドアロンファイルのビルド - ``build-file``
************************************************

:link_to_translation:`en:[English]`

.. warning::

   この機能は実験的であり、将来のリリースで変更される可能性があります。

``idf.py build-file`` コマンドは、完全な ESP-IDF プロジェクト構造を作らずにスタンドアロンの C ソースファイルをビルドできます。手早い試作、小さな例、テストに便利です。

内部では、キャッシュディレクトリにコンテナプロジェクトを自動生成し、ソースファイル内のオプション YAML フロントマターから設定と依存を抽出してビルドします。

使用方法
=========

.. code-block:: bash

    idf.py build-file <source_file>

このコマンドは他の ``idf.py`` コマンドと組み合わせ可能です。例：

.. code-block:: bash

    idf.py build-file example.c flash monitor
    idf.py -p /dev/ttyUSB0 build-file example.c flash monitor

フロントマター
===============

ソースファイルにはブロックコメント内にオプションの YAML フロントマターを含められます。フロントマターはマーカーとして ``idf-build-file:`` で始まります。

.. code-block:: c

    /*
     idf-build-file:
       config:
         - CONFIG_IDF_TARGET=esp32s3
         - CONFIG_SPIRAM=y
       dependencies:
         - log
         - vfs
         - "espressif/button>=4.0"
         - protocol_examples_common:
             path: ${IDF_PATH}/examples/common_components/protocol_examples_common
     */

    #include <stdio.h>
    #include "esp_log.h"

    void app_main(void)
    {
        ESP_LOGI("app", "Hello!");
    }

フロントマターのフィールド
--------------------------

``config``
^^^^^^^^^^

``sdkconfig`` オプションのリストです。生成されたコンテナプロジェクトの ``sdkconfig.defaults`` に書き込まれます。文字列値（``CONFIG_IDF_TARGET`` など）は自動で引用符付きになります。

.. code-block:: yaml

    config:
      - CONFIG_IDF_TARGET=esp32s3
      - CONFIG_SPIRAM=y

``compile_options``
^^^^^^^^^^^^^^^^^^^

ソースファイルのコンパイル時に適用する追加コンパイラオプションのリストです。警告フラグやプリプロセッサ定義など。

.. code-block:: yaml

    compile_options:
      - -Wconversion
      - -DBUFFER_SIZE=1024

``dependencies``
^^^^^^^^^^^^^^^^

コンポーネント依存のリストです。組み込みコンポーネント（``/`` を含まない名前）は生成 CMakeLists の ``PRIV_REQUIRES`` に追加されます。その他の依存は :doc:`idf_component.yml <idf-component-manager>` と同じ構文で、生成される ``idf_component.yml`` に追加されます。マネージドコンポーネント、パスベースのコンポーネントなど、IDF コンポーネントマネージャーがサポートする形式を含みます。

.. code-block:: yaml

    dependencies:
      - log
      - vfs
      - "espressif/button>=4.0"
      - protocol_examples_common:
          path: ${IDF_PATH}/examples/common_components/protocol_examples_common

キャッシュ
===========

コンテナプロジェクトはシステムの一時ディレクトリに保存され、高速な増分ビルドのために再利用されます。OS は再起動時に自動削除する場合があります。キャッシュを破棄して完全再ビルドするには ``idf.py build-file --clean-cache file.c`` を実行します。

例
========

フロントマターなしの最小例：

.. code-block:: c

    #include <stdio.h>

    void app_main(void)
    {
        printf("Hello world!\n");
    }

ビルドとフラッシュ：

.. code-block:: bash

    idf.py build-file hello.c flash monitor

``protocol_examples_common`` で Wi-Fi に接続するより完全な例：

.. code-block:: c

    /*
     idf-build-file:
       config:
         - CONFIG_IDF_TARGET=esp32s3
         - CONFIG_EXAMPLE_CONNECT_WIFI=y
         - CONFIG_EXAMPLE_WIFI_SSID=myssid
         - CONFIG_EXAMPLE_WIFI_PASSWORD=mypassword
       dependencies:
         - log
         - nvs_flash
         - esp_netif
         - esp_event
         - protocol_examples_common:
             path: ${IDF_PATH}/examples/common_components/protocol_examples_common
     */

    #include "esp_log.h"
    #include "esp_netif.h"
    #include "protocol_examples_common.h"
    #include "esp_event.h"
    #include "nvs_flash.h"

    static const char *TAG = "wifi_test";

    void app_main(void)
    {
        ESP_ERROR_CHECK(nvs_flash_init());
        ESP_ERROR_CHECK(esp_netif_init());
        ESP_ERROR_CHECK(esp_event_loop_create_default());
        ESP_ERROR_CHECK(example_connect());

        ESP_LOGI(TAG, "Connected to Wi-Fi!");
    }

.. code-block:: bash

    idf.py build-file wifi_test.c flash monitor
