削除または非推奨となったコンポーネント
========================================

:link_to_translation:`en:[English]`

ESP コンポーネントレジストリへ移動したコンポーネント
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

次のコンポーネントは ESP-IDF から削除され、`ESP コンポーネントレジストリ <https://components.espressif.com/>`_ へ移動しました。

* `libsodium <https://components.espressif.com/component/espressif/libsodium>`_
* `cbor <https://components.espressif.com/component/espressif/cbor>`_
* `jsmn <https://components.espressif.com/component/espressif/jsmn>`_
* `esp_modem <https://components.espressif.com/component/espressif/esp_modem>`_
* `nghttp <https://components.espressif.com/component/espressif/nghttp>`_
* `mdns <https://components.espressif.com/component/espressif/mdns>`_
* `esp_websocket_client <https://components.espressif.com/component/espressif/esp_websocket_client>`_
* `asio <https://components.espressif.com/component/espressif/asio>`_
* `freemodbus <https://components.espressif.com/component/espressif/esp-modbus>`_
* `sh2lib <https://components.espressif.com/component/espressif/sh2lib>`_
* `expat <https://components.espressif.com/component/espressif/expat>`_
* `coap <https://components.espressif.com/component/espressif/coap>`_
* `esp-cryptoauthlib <https://components.espressif.com/component/espressif/esp-cryptoauthlib>`_
* `qrcode <https://components.espressif.com/component/espressif/qrcode>`_
* `tjpgd <https://components.espressif.com/component/espressif/esp_jpeg>`_
* `esp_serial_slave_link <https://components.espressif.com/components/espressif/esp_serial_slave_link>`_
* `tinyusb <https://components.espressif.com/components/espressif/esp_tinyusb>`_

.. note::

    以前 ``nghttp`` コンポーネントの一部だった HTTP パーサー機能は、現在は :component:`http_parser <http_parser>` コンポーネントの一部です。

これらのコンポーネントは、``idf.py add-dependency`` コマンドでインストールできます。

たとえば、libsodium コンポーネントを正確なバージョン X.Y でインストールするには、``idf.py add-dependency libsodium==X.Y`` を実行してください。

`semver <https://semver.org/>`_ の規則に従い、X.Y と互換性のある最新バージョンの libsodium コンポーネントをインストールするには、``idf.py add-dependency libsodium~X.Y`` を実行してください。

各コンポーネントの利用可能なバージョンを確認するには、https://components.espressif.com を開き、名前でコンポーネントを検索し、コンポーネントのページに記載されているバージョンを確認してください。

非推奨となったコンポーネント
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

次のコンポーネントは、ESP-IDF v4.x で非推奨となったため削除されました。

* ``tcpip_adapter``。代わりに :doc:`ESP-NETIF </api-reference/network/esp_netif>` コンポーネントを使ってください。:ref:`tcpip-adapter` に従ってください。

.. note::

    OpenSSL-API コンポーネントは、サポートされなくなりました。ESP コンポーネントレジストリにもありません。:doc:`ESP-TLS </api-reference/protocols/esp_tls>` または :component:`mbedtls` API を直接使ってください。

.. note::

    ``esp_adc_cal`` コンポーネントは、サポートされなくなりました。新しい ADC キャリブレーションドライバーは ``esp_adc`` コンポーネントにあります。レガシーの ADC キャリブレーションドライバーは ``esp_adc`` コンポーネントへ移動しました。レガシーの ``esp_adc_cal`` ドライバー API を使うには、CMakeLists.txt のコンポーネント要件の一覧に ``esp_adc`` コンポーネントを追加してください。詳細は、:doc:`ペリフェラルの移行ガイド </migration-guides/release-5.x/5.0/peripherals>` も確認してください。

リファクタリングの後、ターゲットのコンポーネントは不要になり、削除されました。

 * ``esp32``
 * ``esp32s2``
 * ``esp32s3``
 * ``esp32c2``
 * ``esp32c3``
 * ``esp32h2``
