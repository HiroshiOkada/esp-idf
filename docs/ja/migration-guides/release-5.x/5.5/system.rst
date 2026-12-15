システム
==========

:link_to_translation:`en:[English]`

時刻
------

* ``{IDF_TARGET_NAME}/rtc.h`` は非推奨です。代わりに ``esp_rtc_time.h`` をインクルードしてください。

ログ
------

この ESP-IDF バージョンでは、機能を強化した、任意で使えるロギング実装として **Log V2** が導入されています。**Log V1** と完全な互換性があり、プロジェクトは変更せずに **Log V1** を使い続けられます。**Log V2** は、Kconfig オプション ``CONFIG_LOG_VERSION`` で有効にできます。今後の ESP-IDF バージョンでは、**Log V2** が既定になる可能性があります。

**要点**

- ログ処理を集約し、書式を動的に整形でき、柔軟性が高まります。
- スタックと IRAM の使用量はわずかに増えますが、バイナリサイズは小さくなります（測定値は `ロギングライブラリ <../../../api-reference/system/log.rst>`_ を参照してください）。
- **Log V2** 固有の機能（動的な書式整形や、実行コンテキストの検出など）は、**Log V1** との後方互換性がありません。

``esp_log_write`` （または ``esp_log_writev``）関数を使っている場合は、ネストした呼び出しを 1 段減らすため、``esp_log`` （または ``esp_log_va``）に置き換えてください。

ログハンドラー（``esp_log``）は内部での書式整形に対応しているため、書式を手動で組み立てる必要はありません。次のコードは、``ESP_LOG_LEVEL_LOCAL`` を使うと簡潔にできます。

.. code-block:: c

    #if ESP_LOG_VERSION == 2
        ESP_LOG_LEVEL_LOCAL(ESP_LOG_ERROR, OT_PLAT_LOG_TAG, format, args);
    #else
        if (LOG_LOCAL_LEVEL >= ESP_LOG_ERROR) {
            esp_log(ESP_LOG_CONFIG_INIT(ESP_LOG_ERROR), OT_PLAT_LOG_TAG, LOG_COLOR_E "E(%lu) %s:", esp_log_timestamp(), OT_PLAT_LOG_TAG);
            esp_log_va(ESP_LOG_CONFIG_INIT(ESP_LOG_ERROR), OT_PLAT_LOG_TAG, format, args);
            esp_log(ESP_LOG_CONFIG_INIT(ESP_LOG_ERROR), OT_PLAT_LOG_TAG, LOG_RESET_COLOR "\n");
        }
    #endif

事前暗号化 OTA
----------------

``pre_encrypted_ota`` の例は、`idf-extra-components <https://github.com/espressif/idf-extra-components/tree/master/esp_encrypted_img/examples/pre_encrypted_ota>`__ リポジトリへ移されました。
