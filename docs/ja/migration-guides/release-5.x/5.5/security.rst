セキュリティ
==============

:link_to_translation:`en:[English]`

.. only:: SOC_SHA_SUPPORTED

    Mbed TLS
    ----------

    **ESP-IDF v5.5** 以降、SHA のサブ関数 API である :cpp:func:`esp_sha_block` と :cpp:func:`esp_sha_dma` の使い方が変わりました。

    以前は、これらの API が内部で SHA モードを設定していました。更新されたバージョンでは、呼び出す前に SHA モードを明示的に設定する必要があります。

    たとえば **SHA-256** アルゴリズムを使うときは、引数 ``SHA2_256`` を渡して、先に :cpp:func:`esp_sha_set_mode` を呼び出してください。

    .. code-block:: c

        esp_sha_set_mode(SHA2_256);
