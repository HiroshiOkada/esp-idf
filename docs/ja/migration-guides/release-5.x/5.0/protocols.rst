プロトコル
============

:link_to_translation:`en:[English]`

.. _migration_guide_mbedtls:

Mbed TLS
----------

ESP-IDF v5.0 では、`Mbed TLS <https://github.com/Mbed-TLS/mbedtls>`_ が v2.x から v3.1.0 に更新されました。

Mbed TLS をバージョン 2.x からバージョン 3.0 以降へ移行する詳細は、`公式ガイド <https://github.com/espressif/mbedtls/blob/9bb5effc3298265f829878825d9bd38478e67514/docs/3.0-migration-guide.md>`__ を参照してください。

破壊的変更（概要）
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

構造体のフィールドの大半がプライベートになりました
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- 公開ヘッダーで宣言された構造体（``struct`` 型）のフィールドへの直接アクセスは、サポートされなくなりました。
- フィールドへアクセスするには、適切なアクセサ関数（getter／setter）を使う必要があります。一時的な回避策として、``MBEDTLS_PRIVATE`` マクロを使う方法があります（**推奨しません**）。
- 詳細は、`公式ガイド <https://github.com/espressif/mbedtls/blob/9bb5effc3298265f829878825d9bd38478e67514/docs/3.0-migration-guide.md#most-structure-fields-are-now-private>`__ を参照してください。


SSL
^^^^^
- TLS 1.0、1.1、および DTLS 1.0 のサポートは削除されました。
- SSL 3.0 のサポートは削除されました。

暗号モジュールから削除された非推奨関数
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- MD、SHA、RIPEMD、RNG、HMAC の各モジュールに関連する関数 ``mbedtls_*_ret()`` は、末尾に ``_ret`` が付いていない対応する関数を置き換えるように改名され、戻り値も更新されました。
- 詳細は、`公式ガイド <https://github.com/espressif/mbedtls/blob/9bb5effc3298265f829878825d9bd38478e67514/docs/3.0-migration-guide.md#deprecated-functions-were-removed-from-hashing-modules>`__ を参照してください。


非推奨の設定オプション
^^^^^^^^^^^^^^^^^^^^^^^^^

次に示すのは、この更新で非推奨になった重要な設定オプションの一部です。これらに関連する設定、およびこれらに依存する設定も非推奨になりました。

- ``MBEDTLS_SSL_PROTO_SSL3``: SSL 3.0 のサポート
- ``MBEDTLS_SSL_PROTO_TLS1``: TLS 1.0 のサポート
- ``MBEDTLS_SSL_PROTO_TLS1_1``: TLS 1.1 のサポート
- ``MBEDTLS_SSL_PROTO_DTLS``: DTLS 1.1 のサポート（現在サポートされるのは DTLS 1.2 だけです）
- ``MBEDTLS_DES_C``: 3DES 暗号スイートのサポート
- ``MBEDTLS_RC4_MODE``: RC4 ベースの暗号スイートのサポート

.. note::

  この一覧に含まれるのは、``idf.py menuconfig`` で設定できる主要なオプションだけです。非推奨オプションの詳細は、`公式ガイド <https://github.com/espressif/mbedtls/blob/9bb5effc3298265f829878825d9bd38478e67514/docs/3.0-migration-guide.md#most-structure-fields-are-now-private>`__ を参照してください。


その他
-------------

無効化された Diffie-Hellman 鍵交換モード
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

セキュリティ上のリスクのため、Diffie-Hellman 鍵交換モードは既定で無効になりました（警告文は `こちら <https://github.com/espressif/mbedtls/blob/9bb5effc3298265f829878825d9bd38478e67514/include/mbedtls/dhm.h#L20>`__ を参照してください）。関連する設定を次に示します。

- ``MBEDTLS_DHM_C``: Diffie-Hellman-Merkle モジュールのサポート
- ``MBEDTLS_KEY_EXCHANGE_DHE_PSK``: Diffie-Hellman PSK（事前共有鍵）の TLS 認証モードのサポート
- ``MBEDTLS_KEY_EXCHANGE_DHE_RSA``: プレフィックス ``TLS-DHE-RSA-WITH-`` を持つ暗号スイートのサポート

.. note::

  ハンドシェイクの最初の手順（つまり ``client_hello``）では、サーバーはクライアントが提示する一覧から暗号を選びます。上記の変更により DHE_PSK／DHE_RSA の暗号は無効になったため、サーバーは代替の暗号へフォールバックします。まれに、他の暗号をどれもサポートしていない場合、ハンドシェイクは失敗します。サーバーがサポートする暗号の一覧を得るには、クライアント側から特定の暗号を指定して、サーバーへの接続を試みる必要があります。``sslscan`` など、これに役立つユーティリティがいくつかあります。

X509 ライブラリからの ``certs`` モジュールの削除
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- ``mbedtls/certs.h`` ヘッダーは、mbedtls 3.1 では利用できません。ほとんどのアプリケーションでは、インクルードの一覧から安全に削除できます。

``esp_crt_bundle_set`` API の破壊的変更
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- :cpp:func:`esp_crt_bundle_set()` API には、``bundle_size`` という追加の引数が 1 つ必要になりました。この API の戻り値の型も、``void`` から :cpp:type:`esp_err_t` に変わりました。

``esp_ds_rsa_sign`` API の破壊的変更
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- :cpp:func:`esp_ds_rsa_sign()` API に必要な引数は 1 つ減りました。引数 ``mode`` は不要になりました。

HTTPS サーバー
----------------

破壊的変更（概要）
~~~~~~~~~~~~~~~~~~~~~~~~~~

:cpp:type:`httpd_ssl_config_t` 構造体で、異なる証明書を保持する変数の名前が更新されました。

.. list::
    * :cpp:member:`httpd_ssl_config::servercert` 変数は、``cacert_pem`` 変数の役割を引き継ぎます。
    * :cpp:member:`httpd_ssl_config::servercert_len` 変数は、``cacert_len`` 変数の役割を引き継ぎます。
    * :cpp:member:`httpd_ssl_config::cacert_pem` 変数は、``client_verify_cert_pem`` 変数の役割を引き継ぎます。
    * :cpp:member:`httpd_ssl_config::cacert_len` 変数は、``client_verify_cert_len`` 変数の役割を引き継ぎます。

:cpp:func:`httpd_ssl_stop` API の戻り値の型は、``void`` から :cpp:type:`esp_err_t` に変わりました。

ESP HTTPS OTA
---------------

破壊的変更（概要）
~~~~~~~~~~~~~~~~~~~~~~~~~~

- 関数 :cpp:func:`esp_https_ota` は、引数として :cpp:type:`esp_http_client_config_t` へのポインタではなく、:cpp:type:`esp_https_ota_config_t` へのポインタが必要になりました。


ESP-TLS
--------------

破壊的変更（概要）
~~~~~~~~~~~~~~~~~~~~~~~~~~

``esp_tls_t`` 構造体がプライベートになりました
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:type:`esp_tls_t` は完全にプライベートになりました。内部構造に直接アクセスすることはできません。ESP-TLS ハンドルから取得する必要のあるデータは、対応する getter／setter 関数を通じて取得できます。特定の getter／setter 関数が必要な場合は、ESP-IDF に `Issue <https://github.com/espressif/esp-idf/issues>`__ を作成してください。


新しく追加された getter／setter 関数の一覧は、次のとおりです。

.. list::

    * :cpp:func:`esp_tls_get_ssl_context` - ESP-TLS ハンドルから、下位の SSL スタックの SSL コンテキストを取得します。

非推奨関数と推奨される代替
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

次の表は、削除された非推奨関数と、ESP-IDF v5.0 以降で使う代替をまとめたものです。

.. list-table::
   :widths: 50 50
   :header-rows: 1

   * - 非推奨の関数
     - 代替
   * - ``esp_tls_conn_new()``
     - :cpp:func:`esp_tls_conn_new_sync`
   * - ``esp_tls_conn_delete()``
     - :cpp:func:`esp_tls_conn_destroy`

- 関数 :cpp:func:`esp_tls_conn_http_new` は非推奨になりました。代わりに :cpp:func:`esp_tls_conn_http_new_sync` （または、その非同期版の :cpp:func:`esp_tls_conn_http_new_async`）を使ってください。代替関数には追加のパラメータ :cpp:type:`esp_tls_t` が必要で、:cpp:func:`esp_tls_init` 関数を使って初期化する必要があります。

HTTP サーバー
---------------

破壊的変更（概要）
~~~~~~~~~~~~~~~~~~~~~~~~~~

- ``http_server.h`` ヘッダーは、``esp_http_server`` では利用できません。代わりに ``esp_http_server.h`` を使ってください。

ESP HTTP クライアント
-----------------------

破壊的変更（概要）
~~~~~~~~~~~~~~~~~~~~~~~~~~

- 関数 :cpp:func:`esp_http_client_read` と :cpp:func:`esp_http_client_fetch_headers` は、タイムアウトエラーに対して追加の戻り値 ``-ESP_ERR_HTTP_EAGAIN`` を返すようになりました。これは、データが準備できる前に呼び出しがタイムアウトした場合です。


TCP トランスポート
--------------------

破壊的変更（概要）
~~~~~~~~~~~~~~~~~~~~~~~~~~

- 関数 :cpp:func:`esp_transport_read` は、接続のタイムアウトでは ``0`` を、その他のエラーでは ``< 0`` を返すようになりました。取り得る戻り値は、すべて :cpp:enum:`esp_tcp_transport_err_t` を参照してください。


MQTT クライアント
-------------------

破壊的変更（概要）
~~~~~~~~~~~~~~~~~~~~~~~~~~

- :cpp:type:`esp_mqtt_client_config_t` のフィールドは、すべてサブ構造体にグループ化されました。

よく使われる設定を次に示します。

- ブローカーアドレスは、:cpp:member:`esp_mqtt_client_config_t::broker::address::uri` で設定するようになりました。
- ブローカーの検証に関するセキュリティ設定は、:cpp:member:`esp_mqtt_client_config_t::broker::verification` にあります。
- クライアントのユーザー名は、:cpp:member:`esp_mqtt_client_config_t::credentials::username` で設定します。

- :cpp:type:`esp_mqtt_client_config_t` は、``user_context`` フィールドをサポートしなくなりました。イベントハンドラーを登録するには、代わりに :cpp:func:`esp_mqtt_client_register_event` を使ってください。最後の引数 ``event_handler_arg`` で、ユーザーコンテキストをハンドラーに渡せます。


ESP-Modbus
------------

破壊的変更（概要）
~~~~~~~~~~~~~~~~~~~~~~~~~~

ESP-IDF コンポーネント ``freemodbus`` は ESP-IDF から削除され、別コンポーネントとしてサポートされています。``ESP-Modbus`` コンポーネントの追加情報は、別のリポジトリにあります。

* `GitHub 上の ESP-Modbus コンポーネント <https://www.github.com/espressif/esp-modbus>`__

新しいアプリケーションの ``main`` コンポーネントフォルダには、次の例のように、コンポーネントマネージャーのマニフェストファイル ``idf_component.yml`` を含めてください。

.. code-block:: text

  dependencies:
    espressif/esp-modbus:
      version: "^1.0"

``esp-modbus`` コンポーネントは、`ESP コンポーネントレジストリ <https://components.espressif.com/component/espressif/esp-modbus>`__ にあります。コンポーネントマネージャーのセットアップ方法については、`コンポーネントマネージャーのドキュメント <https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-guides/tools/idf-component-manager.html>`__ を参照してください。

新しい ``esp-modbus`` コンポーネントを使う、ESP-IDF の v4.x リリースを対象とするアプリケーションでは、コンポーネントマネージャーのマニフェストファイル ``idf_component.yml`` を追加すれば、新しいコンポーネントを取り込めます。ただし、レガシーの ``freemodbus`` コンポーネントはビルドから除外してください。これは、プロジェクトの ``CMakeLists.txt`` に次の文を書くことで行えます。

.. code-block:: cmake

  set(EXCLUDE_COMPONENTS freemodbus)
