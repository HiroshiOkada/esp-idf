プロトコル
============

:link_to_translation:`en:[English]`

ESP HTTPS OTA
---------------

破壊的変更（概要）
~~~~~~~~~~~~~~~~~~~~

- HTTP ヘッダーにイメージ長があり、:cpp:member:`esp_https_ota_config_t::bulk_flash_erase` が true に設定されている場合は、フラッシュ全体を消去せず、イメージ長に合わせたサイズだけを消去します。
