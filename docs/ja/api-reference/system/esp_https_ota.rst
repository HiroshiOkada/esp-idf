=============
ESP HTTPS OTA
=============

:link_to_translation:`en:[English]`

概要
----

``esp_https_ota`` は、HTTPS 経由でファームウェアを更新するための、手順をまとめた API です。既存の OTA API の上に置かれた抽象層です。

    .. code-block:: c

        esp_err_t do_firmware_upgrade()
        {
            esp_http_client_config_t config = {
                .url = CONFIG_FIRMWARE_UPGRADE_URL,
                .cert_pem = (char *)server_cert_pem_start,
            };
            esp_https_ota_config_t ota_config = {
                .http_config = &config,
            };
            esp_err_t ret = esp_https_ota(&ota_config);
            if (ret == ESP_OK) {
                esp_restart();
            } else {
                return ESP_FAIL;
            }
            return ESP_OK;
        }


サーバーの検証
--------------

サーバー検証の詳細は、`ESP-TLS: TLS サーバーの検証 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/protocols/esp_tls.html#esp_tls_server_verification>`__ を参照してください。PEM 形式のルート証明書を、:cpp:member:`esp_http_client_config_t::cert_pem` メンバーへ渡します。

.. note::

    検証には、証明書チェーンの中間証明書ではなく、サーバーエンドポイントの **ルート** 証明書を使ってください。ルート証明書は有効期間が最も長く、通常は長期間変わりません。``ESP x509 Certificate Bundle`` 機能による検証もでき、:cpp:member:`esp_http_client_config_t::crt_bundle_attach` メンバーを使います。この機能は、信頼されたルート証明書の大部分を含みます。

HTTPS 経由の部分的なイメージダウンロード
----------------------------------------

部分的なイメージダウンロードを使うには、次が必要です。

* **コンポーネントの設定を有効にします。** menuconfig で、OTA の部分的な HTTP ダウンロードを有効にする （``CONFIG_ESP_HTTPS_OTA_ENABLE_PARTIAL_DOWNLOAD``） を有効にしてください（``Component config`` → ``ESP HTTPS OTA`` → ``Enable partial HTTP download for OTA``）。

* **アプリケーションで機能を有効にします。** :cpp:struct:`esp_https_ota_config_t` 設定構造体の ``partial_http_download`` フィールドを設定します。

この設定を有効にすると、ファームウェアイメージは、指定したサイズごとの複数の HTTP リクエストでダウンロードされます。各リクエストの最大コンテンツ長は、``max_http_request_size`` に必要な値を入れて指定します。

このオプションは、AWS S3 のようなサービスからイメージを取得するときに有用です。この設定を有効にしないと、mbedTLS の受信バッファサイズ （``CONFIG_MBEDTLS_SSL_IN_CONTENT_LEN``） を小さい値にはできません。

mbedTLS の受信バッファサイズの既定値は 16 KB です。``partial_http_download`` と、4 KB の ``max_http_request_size`` を組み合わせると、mbedTLS の受信バッファを 4 KB まで減らせます。この設定では、およそ 12 KB のメモリ節約が見込まれます。

.. note::

    サーバーがチャンク転送エンコーディングを使う場合、コンテンツの全長が事前に分からないため、部分ダウンロードはできません。

OTA の再開
----------

OTA の再開を使うには、:cpp:struct:`esp_https_ota_config_t` の ``ota_resumption`` 設定を有効にします。有効にすると、以前失敗した OTA イメージのダウンロードを、最初からやり直さず、途中の状態から再開できます。実装には、HTTP の部分範囲リクエストを使います。

イメージのダウンロードを再開する位置を指定するには、:cpp:struct:`esp_https_ota_config_t` の ``ota_image_bytes_written`` フィールドを設定します。この値は、前回の OTA で OTA パーティションへすでに書き込んだバイト数です。

参考として、:example:`system/ota/advanced_https_ota` が OTA の再開を示します。この例では、途中までの OTA の状態を NVS に保存します。これにより、最後に保存した状態からダウンロードを途切れなく続けられます。

署名の検証
----------

セキュリティを高めるため、OTA ファームウェアイメージの署名を検証できます。詳細は :ref:`Secure Boot を使わない安全な OTA 更新 <secure-ota-updates>` を参照してください。

.. _ota_updates_pre-encrypted-firmware:

事前暗号化ファームウェアによる OTA 更新
----------------------------------------

事前暗号化ファームウェアは、`フラッシュ暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/flash-encryption.html>`__ とは完全に独立した仕組みです。主な理由は次のとおりです。

 * フラッシュ暗号化では、機器ごとに固有で、内部で生成する暗号鍵の使用が推奨されます。そのため、OTA 更新サーバー上でファームウェアを事前に暗号化することは現実的ではありません。

 * フラッシュ暗号化はフラッシュのオフセットに依存し、オフセットが違うと異なる暗号文を生成します。そのため、``ota_0`` や ``ota_1`` のようなパーティションスロットごとに、異なる OTA 更新イメージを管理することが難しくなります。

 * フラッシュ暗号化を有効にしていない機器でも、OTA で送るファームウェアイメージ自体は暗号化したままにしたい、という要件があり得ます。

事前暗号化ファームウェアの配布では、サーバーから機器までの **転送中**、下位の通信路のセキュリティとは別に、ファームウェアイメージが暗号化されたままになります。機器では、まず事前暗号化のソフトウェア層が、ネットワーク経由で受け取ったファームウェアを復号します。そのあと、プラットフォームのフラッシュ暗号化が有効なら、その内容を再暗号化してからフラッシュへ書き込みます。

設計
^^^^

事前暗号化ファームウェアは、OTA サーバーから機器までの **転送中**、下位の通信路のセキュリティとは別に、ファームウェアイメージを暗号化したままにする **転送のセキュリティの仕組み** です。この方法は、`フラッシュ暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/flash-encryption.html>`__ と、次の点で異なります。

* **鍵の管理**: 内部で生成する機器固有の鍵ではなく、外部で管理する暗号鍵を使います
* **フラッシュオフセットへの非依存**: フラッシュパーティションの位置（``ota_0``、``ota_1`` など）にかかわらず、同じ暗号文を生成します
* **転送時の保護**: 機器上の保存のセキュリティではなく、ファームウェア配布中の暗号化による保護を提供します

**セキュリティ上の重要な注意**: 事前暗号化ファームウェアだけでは、機器レベルのセキュリティにはなりません。受信後、ファームウェアは機器上で復号され、その機器のフラッシュ暗号化の設定に従って保存されます。機器レベルのセキュリティには、フラッシュ暗号化を別途有効にする必要があります。

この処理は `esp_encrypted_img <https://github.com/espressif/idf-extra-components/tree/master/esp_encrypted_img>`__ コンポーネントが担当します。復号コールバック（:cpp:member:`esp_https_ota_config_t::decrypt_cb`）を通じて、OTA 更新の枠組みと統合します。

イメージ形式、鍵の生成、実装の詳細は、`esp_encrypted_img コンポーネントのドキュメント <https://github.com/espressif/idf-extra-components/tree/master/esp_encrypted_img>`__ を参照してください。

OTA のシステムイベント
----------------------

ESP HTTPS OTA には複数のイベントがあり、そのイベントが起きたときに :cpp:func:`esp_event_handler_register` で登録したハンドラーを、`esp_event <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_event.html>`__ から呼び出せます。これにより、ESP HTTPS OTA のイベントを処理できます。

:cpp:enum:`esp_https_ota_event_t` には、ESP HTTPS OTA で OTA 更新を実行するときに起こり得るイベントがすべて含まれます。

イベントハンドラーの例
^^^^^^^^^^^^^^^^^^^^^^

    .. code-block:: c

        /* Event handler for catching system events */
        static void event_handler(void* arg, esp_event_base_t event_base,
                                int32_t event_id, void* event_data)
        {
            if (event_base == ESP_HTTPS_OTA_EVENT) {
                switch (event_id) {
                    case ESP_HTTPS_OTA_START:
                        ESP_LOGI(TAG, "OTA started");
                        break;
                    case ESP_HTTPS_OTA_CONNECTED:
                        ESP_LOGI(TAG, "Connected to server");
                        break;
                    case ESP_HTTPS_OTA_GET_IMG_DESC:
                        ESP_LOGI(TAG, "Reading Image Description");
                        break;
                    case ESP_HTTPS_OTA_VERIFY_CHIP_ID:
                        ESP_LOGI(TAG, "Verifying chip id of new image: %d", *(esp_chip_id_t *)event_data);
                        break;
                    case ESP_HTTPS_OTA_VERIFY_CHIP_REVISION:
                        ESP_LOGI(TAG, "Verifying chip revision of new image: %d", *(uint16_t *)event_data);
                        break;
                    case ESP_HTTPS_OTA_DECRYPT_CB:
                        ESP_LOGI(TAG, "Callback to decrypt function");
                        break;
                    case ESP_HTTPS_OTA_WRITE_FLASH:
                        ESP_LOGD(TAG, "Writing to flash: %d written", *(int *)event_data);
                        break;
                    case ESP_HTTPS_OTA_UPDATE_BOOT_PARTITION:
                        ESP_LOGI(TAG, "Boot partition updated. Next Partition: %d", *(esp_partition_subtype_t *)event_data);
                        break;
                    case ESP_HTTPS_OTA_FINISH:
                        ESP_LOGI(TAG, "OTA finish");
                        break;
                    case ESP_HTTPS_OTA_ABORT:
                        ESP_LOGI(TAG, "OTA abort");
                        break;
                }
            }
        }

システムイベントループで、ESP HTTPS OTA の各イベントに期待されるデータ型は次のとおりです。

    - ESP_HTTPS_OTA_START                     : ``NULL``
    - ESP_HTTPS_OTA_CONNECTED                 : ``NULL``
    - ESP_HTTPS_OTA_GET_IMG_DESC              : ``NULL``
    - ESP_HTTPS_OTA_VERIFY_CHIP_ID            : ``esp_chip_id_t``
    - ESP_HTTPS_OTA_VERIFY_CHIP_REVISION      : ``uint16_t``
    - ESP_HTTPS_OTA_DECRYPT_CB                : ``NULL``
    - ESP_HTTPS_OTA_WRITE_FLASH               : ``int``
    - ESP_HTTPS_OTA_UPDATE_BOOT_PARTITION     : ``esp_partition_subtype_t``
    - ESP_HTTPS_OTA_FINISH                    : ``NULL``
    - ESP_HTTPS_OTA_ABORT                     : ``NULL``

アプリケーションの例
--------------------

- :example:`system/ota/advanced_https_ota` は、``esp_https_ota`` コンポーネントの API を使い、{IDF_TARGET_NAME} で高度な HTTPS OTA 更新を使う方法を示します。対応する SoC は、:example_file:`system/ota/advanced_https_ota/README.md` を参照してください。

- :example:`system/ota/partitions_ota` は、``esp_https_ota`` コンポーネントの API を使い、アプリ、ブートローダー、パーティションテーブル、ストレージなど、各種パーティションの OTA 更新を行う方法を示します。

- :example:`system/ota/simple_ota_example` は、``esp_https_ota`` コンポーネントの API を使い、{IDF_TARGET_NAME} 上の Ethernet や Wi-Fi Station など、特定のネットワークインターフェース経由でファームウェアを更新する方法を示します。対応する SoC は、:example_file:`system/ota/simple_ota_example/README.md` を参照してください。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_https_ota.html>`__
