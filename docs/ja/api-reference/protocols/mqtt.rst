ESP-MQTT
========

:link_to_translation:`en:[English]`

概要
----

ESP-MQTT は、軽量なパブリッシュ／サブスクライブ型のメッセージングプロトコルである `MQTT <https://mqtt.org/>`__ のクライアント実装です。現在の ESP-MQTT は `MQTT v5.0 <https://docs.oasis-open.org/mqtt/mqtt/v5.0/os/mqtt-v5.0-os.html>`__ に対応しています。

ESP-IDF コンポーネント ``ESP-MQTT`` は、バージョン v6.0 以降、ESP-IDF から別のリポジトリへ移されています。

* `GitHub 上の esp-mqtt コンポーネント <https://github.com/espressif/esp-mqtt>`__

プロジェクトへ ESP-MQTT コンポーネントを追加するには、``idf.py add-dependency espressif/mqtt`` を実行してください。

公開ドキュメント
----------------

ドキュメントは、次のリンクにあります。

* `esp-mqtt のドキュメント <https://docs.espressif.com/projects/esp-mqtt/en/latest/>`__

アプリケーション例
------------------

ESP-IDF には、2 つの参考例があります。

- TLS 上の MQTT（証明書バンドル）: :example:`protocols/mqtt`

  - ブローカーの検証には、ESP-IDF の証明書バンドルを使います（既定です）。
  - 既定のブローカー URI は ``mqtts://test.mosquitto.org:8886`` です（Let's Encrypt のチェーン）。
  - 別の設定では Mosquitto の CA を固定し、``mqtts://test.mosquitto.org:8883`` を使います。

- TLS 上の MQTT 5.0（証明書バンドル）: :example:`protocols/mqtt5`

  - MQTT v5.0 を、TLS および証明書バンドルによる検証とともに使います。
  - 既定のブローカー URI は ``mqtts://test.mosquitto.org:8886`` です。

TCP、WS/WSS、相互認証など、その他のトランスポート方式については、`espressif/mqtt コンポーネントのリポジトリ <https://components.espressif.com/components/espressif/mqtt>`__ にある例を参照してください。
