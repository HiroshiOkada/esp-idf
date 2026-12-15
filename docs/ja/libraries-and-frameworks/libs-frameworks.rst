Espressif のフレームワーク
==========================
:link_to_translation:`en:[English]`

ここでは、Espressif 公式のライブラリとフレームワークの一覧を掲載しています。

Espressif Advanced Development Framework
----------------------------------------

ESP-ADF は、次のようなオーディオアプリケーション向けの包括的なフレームワークです。

* CODEC の HAL
* 音楽プレーヤーとレコーダー
* オーディオ処理
* Bluetooth スピーカー
* インターネットラジオ
* ハンズフリー機器
* 音声認識

このフレームワークは GitHub で入手できます。`ESP-ADF <https://github.com/espressif/esp-adf>`_。

ESP-CSI
-------

ESP-CSI は、Wi-Fi のチャネル状態情報 （CSI） を使って人体の存在を検出する実験的な実装です。

詳細は `ESP-CSI <https://github.com/espressif/esp-csi>`_ プロジェクトを参照してください。

Espressif DSP Library
---------------------

このライブラリは、デジタル信号処理アプリケーション向けに最適化されたアルゴリズムを提供します。次をサポートしています。

* 行列積
* 内積
* FFT （高速フーリエ変換）
* IIR （無限インパルス応答）
* FIR （有限インパルス応答）
* ベクトル数学演算

このライブラリは Github で入手できます。`ESP-DSP library <https://github.com/espressif/esp-dsp>`_。

ESP-WIFI-MESH Development Framework
-----------------------------------

このフレームワークは ESP-WIFI-MESH プロトコルに基づき、次の機能を備えています。

* 高速なネットワーク構成
* 安定したアップグレード
* 効率的なデバッグ
* LAN 制御
* さまざまなアプリケーションデモ

このフレームワークは Github で入手できます。`ESP-MDF <https://github.com/espressif/esp-mdf>`_。

ESP-WHO
-------

ESP-WHO は、ESP32 とカメラを使った顔検出・顔認識フレームワークです。

このフレームワークは Github で入手できます。`ESP-WHO <https://github.com/espressif/esp-who>`_。

ESP RainMaker
-------------

`ESP RainMaker <https://rainmaker.espressif.com/>`_ は、AIoT 開発を加速するための完全なソリューションです。ESP RainMaker を使うと、ファームウェアから音声アシスタント、スマートフォンアプリ、クラウドバックエンドとの連携まで、AIoT デバイスを構築できます。

このプロジェクトは Github で入手できます。`ESP RainMaker on GitHub <https://github.com/espressif/esp-rainmaker>`_。

ESP-IoT-Solution
----------------

`ESP-IoT-Solution <https://docs.espressif.com/projects/espressif-esp-iot-solution/en/latest/>`_ には、IoT システム開発でよく使うデバイスドライバーとコードフレームワークが含まれます。ESP-IoT-Solution 内のデバイスドライバーとコードフレームワークは個別のコンポーネントとして整理され、ESP-IDF プロジェクトへ容易に統合できます。

ESP-IoT-Solution には次が含まれます。

* センサー、ディスプレイ、オーディオ、GUI、入力、アクチュエーターなどのデバイスドライバー
* 低消費電力、セキュリティ、ストレージなどのフレームワークとドキュメント
* 実用的な観点からの Espressif オープンソースソリューションのガイド

このソリューションは Github で入手できます。`ESP-IoT-Solution on GitHub <https://github.com/espressif/esp-iot-solution>`_。


ESP-Protocols
-------------

`ESP-Protocols <https://github.com/espressif/esp-protocols>`_ リポジトリには、ESP-IDF 向けプロトコルコンポーネントのコレクションが含まれます。ESP-Protocols 内のコードは個別のコンポーネントに分かれており、ESP-IDF プロジェクトへ容易に統合できます。さらに、各コンポーネントは `ESP Component Registry <https://components.espressif.com/>`_ でも入手できます。

ESP-Protocols のコンポーネント:

* `esp_modem <https://components.espressif.com/component/espressif/esp_modem>`_ は、AT コマンドまたは PPP プロトコルで GSM/LTE モデムと接続します。`esp_modem documentation <https://docs.espressif.com/projects/esp-protocols/esp_modem/docs/latest/index.html>`_ を参照してください。

* `mdns <https://components.espressif.com/component/espressif/mdns>`_ （mDNS）は、ローカルネットワークのサービスとホストの発見に使うマルチキャスト UDP サービスです。`mdns documentation <https://docs.espressif.com/projects/esp-protocols/mdns/docs/latest/en/index.html>`_ を参照してください。

* `esp_websocket_client <https://components.espressif.com/component/espressif/esp_websocket_client>`_ は、ESP32 向け WebSocket プロトコルクライアント実装を含む ESP-IDF 用マネージドコンポーネントです。`esp_websocket_client documentation <https://docs.espressif.com/projects/esp-protocols/esp_websocket_client/docs/latest/index.html>`_ を参照してください。WebSocket プロトコルクライアントの詳細は `WebSocket_protocol_client <https://datatracker.ietf.org/doc/html/rfc6455>`_ を参照してください。

* `asio <https://components.espressif.com/component/espressif/asio>`_ はクロスプラットフォーム C++ ライブラリです。https://think-async.com/Asio/ を参照してください。モダンな C++ アプローチで一貫した非同期モデルを提供します。`asio documentation <https://docs.espressif.com/projects/esp-protocols/asio/docs/latest/index.html>`_ を参照してください。

* `esp_wifi_remote <https://components.espressif.com/component/espressif/esp_wifi_remote>`_ は、指定したトランスポートインターフェースでターゲットデバイスに接続された外部の Wi-Fi 対応 ESP32 チップセットの標準 Wi-Fi API とネットワーク機能を提供する Wi-Fi 通信ライブラリです。:doc:`../api-guides/wifi-expansion` を参照してください。

* `esp-extconn <https://components.espressif.com/component/espressif/esp-extconn>`_ は、内蔵無線機能を持たない ESP チップ向けに外部の無線接続 （Wi-Fi と Bluetooth） を提供する Wi-Fi 通信ライブラリです。:doc:`../api-guides/wifi-expansion` を参照してください。

ESP-BSP
-------

`ESP-BSP <https://github.com/espressif/esp-bsp>`_ リポジトリには、Espressif 製およびサードパーティ製の各種開発ボード向けボードサポートパッケージ （BSP） が含まれます。BSP はサポート対象ボードで素早く始められるよう助けます。通常、ピン配置の定義や、対象ボード向けに周辺機器を初期化するヘルパー関数を含みます。さらに、BSP には開発ボード上のセンサー、ディスプレイ、オーディオコーデックなど外部チップ用ドライバーも含まれます。

ESP-IDF-CXX
-----------

`ESP-IDF-CXX <https://github.com/espressif/esp-idf-cxx>`_ には、ESP-IDF の一部に対する C++ ラッパーが含まれます。重点は使いやすさ、安全性、リソースの自動管理です。実行時のエラー検査をコンパイル時に移し、実行時の失敗を防ぎます。ESP-Timer、I2C、SPI、GPIO など ESP-IDF の周辺機器や機能向け C++ クラスがあります。ESP-IDF-CXX は `ESP Component Registry <https://components.espressif.com/components/espressif/esp-idf-cxx>`__ のコンポーネントとして入手できます。詳細はプロジェクトの `README.md <https://github.com/espressif/esp-idf-cxx/blob/main/README.md>`_ を確認してください。
