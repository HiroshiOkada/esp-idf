セキュリティ
================

:link_to_translation:`en:[English]`

メモリ保護
--------------

**ESP-IDF v6.2** 以降、ESP32-C5、ESP32-C6、ESP32-C61、ESP32-H2、ESP32-P4 では、第 2 段階ブートローダーは RISC-V の PMP エントリを設定もロックもしなくなりました。PMP 設定の全体は、起動の早い段階でアプリケーションがプログラムし、ロックします。

ブートローダーがロックした PMP エントリは、次の CPU リセットまで再設定できません。配備済みの機器のブートローダーは通常更新されないため、古いブートローダーがロックしたエントリが、より新しいバージョンの ESP-IDF でビルドしたアプリケーションが期待する PMP の配置と衝突することがあります。その結果、起動に失敗するか、メモリ保護が通知なしに無効になります。

ESP-IDF でビルドしたアプリケーションは影響を受けません。起動中、アプリケーションのコードが走る前に、PMP 設定の全体を自らプログラムしてロックするためです。

ESP-IDF の第 2 段階ブートローダーから起動するカスタム （ESP-IDF 以外） のアプリケーションは、引き渡しの時点で PMP エントリが事前に設定済み、またはロック済みであると仮定しないでください。以前は、ブートローダーが ROM やペリフェラルのアドレス空間などを覆うエントリを設定してロックしていました。そのようなアプリケーションは、いまは自らの PMP 設定をプログラムする必要があります。


``bootloader_support`` から分離されたイメージ検証
-----------------------------------------------------

イメージ検証とセキュアブートの署名検査は、
``bootloader_support`` から新しい ``esp_image_verify`` コンポーネントへ移りました。``bootloader_support`` は ``mbedtls`` に依存しなくなりました。

- ``bootloader_support`` を介して間接的に ``mbedtls`` または ``app_update`` を得ていたコンポーネントは、``PRIV_REQUIRES`` / ``REQUIRES`` でそれらの依存を明示的に宣言する必要があります。
- :cpp:func:`bootloader_common_get_sha256_of_partition` は非推奨です。代わりに :cpp:func:`esp_partition_get_sha256` を使ってください。
- ``esp_image_verify`` コンポーネントを含まないビルド （OTA も署名付きイメージの機能もない場合） では、:cpp:func:`esp_partition_get_sha256` または上記の非推奨関数を呼ぶと、``esp_image_get_metadata`` / ``bootloader_sha256_flash_contents`` への未定義参照でリンク時に失敗します。``esp_image_verify`` （または、それを含み OTA API を提供する ``app_update``） を、呼び出すコンポーネントの ``PRIV_REQUIRES``、またはプロジェクトの ``COMPONENTS`` リストへ追加してください。
- ``CONFIG_SECURE_SIGNED_ON_UPDATE_NO_SECURE_BOOT`` を有効にするビルドは、実行中のアプリの署名を検証する起動時チェックを提供する ``esp_image_verify`` コンポーネントを含める必要があります。
  OTA を使うアプリは ``app_update`` を通じて自動的にこれを得ます。コンポーネントグラフを削るアプリ （たとえば ``MINIMAL_BUILD``） は、``esp_image_verify`` （または ``app_update``） を ``PRIV_REQUIRES`` のリストかプロジェクトの ``COMPONENTS`` へ追加する必要があります。そのようなビルドは、設定したチェックを黙って飛ばす代わりに、``#error`` で失敗します。
- Kconfig オプション ``CONFIG_SECURE_SIGNED_DATA_PARTITION`` は ``CONFIG_APP_UPDATE_SECURE_SIGNED_DATA_PARTITION`` に改名されました （古い名前は ``sdkconfig.rename`` 経由で引き続き受け付けられます）。
