書き込みのトラブルシューティング
================================

:link_to_translation:`en:[English]`

接続に失敗する
--------------

{IDF_TARGET_STRAP_GPIO:default="[NEEDS TO BE UPDATED]", esp32="GPIO0", esp32s2="GPIO0", esp32s3="GPIO0", esp32c2="GPIO9", esp32c3="GPIO9", esp32c6="GPIO9", esp32h2="GPIO9", esp32p4="GPIO35", esp32c5="GPIO28", esp32c61="GPIO9", esp32s31="GPIO61"}

示されたコマンドを実行して "Failed to connect" のようなエラーが出る理由はいくつかあります。その一つは、ビルドシステムがチップのリセット、第 1 段階（ROM）ブートローダーとの通信、ファームウェアの書き込みに呼ぶユーティリティ ``esptool`` 側の問題です。まず下に書く手動リセットを試してください。解消しない場合は `esptool のトラブルシューティング <https://docs.espressif.com/projects/esptool/en/latest/esp32/troubleshooting.html>`_ に詳しい原因があります。

``esptool`` は USB-UART ブリッジ（FTDI や CP210x など）の DTR と RTS を操作して {IDF_TARGET_NAME} を自動的にリセットします（詳細は :doc:`establish-serial-connection`）。DTR と RTS は {IDF_TARGET_NAME} の ``{IDF_TARGET_STRAP_GPIO}`` と ``CHIP_PU`` (EN)につながっているため、これらの電圧が変わると {IDF_TARGET_NAME} はファームウェアダウンロードモードで起動します。例として、ESP32 DevKitC の `回路図 <https://dl.espressif.com/dl/schematics/esp32_devkitc_v4-sch-20180607a.pdf>`_ を参照してください。

通常、`Espressif 公式の開発ボード <https://www.espressif.com/en/products/devkits>`_ では問題は起きません。次の場合、``esptool`` はハードウェアを自動リセットできません。

- DTR と RTS が ``{IDF_TARGET_STRAP_GPIO}`` と ``CHIP_PU`` につながっていない
- DTR と RTS の配線が異なる
- そのようなシリアル制御線がない

ハードウェアによっては、{IDF_TARGET_NAME} ボードを手動でファームウェアダウンロードモード（リセット）に入れられます。

- Espressif 製の開発ボードでは、各ボードの入門ガイドまたはユーザーガイドに手順があります。たとえば ESP-IDF の開発ボードを手動リセットするには、``Boot`` ボタン（``{IDF_TARGET_STRAP_GPIO}`` ）を押したまま ``EN`` ボタン（``CHIP_PU`` ）を押します。
- それ以外のハードウェアでは、``{IDF_TARGET_STRAP_GPIO}`` を Low に引いてみてください。
