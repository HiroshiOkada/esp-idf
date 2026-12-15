プロトコル
============

:link_to_translation:`en:[English]`

HTTPS サーバー
----------------

証明書選択フック
~~~~~~~~~~~~~~~~~~

ESP HTTPS サーバーで証明書選択フックを有効にするには、``CONFIG_ESP_TLS_SERVER_CERT_SELECT_HOOK`` ではなく、``CONFIG_ESP_HTTPS_SERVER_CERT_SELECT_HOOK`` を有効にする必要があります。

新しい ``CONFIG_ESP_HTTPS_SERVER_CERT_SELECT_HOOK`` オプションは、``CONFIG_ESP_TLS_SERVER_CERT_SELECT_HOOK`` を自動的に選択します。
