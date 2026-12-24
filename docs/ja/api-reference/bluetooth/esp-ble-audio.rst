:orphan:

ESP-BLE-AUDIO
=============

:link_to_translation:`en:[English]`

ESP-BLE-AUDIO は Bluetooth LE Audio の API を提供し、Bluetooth Core Specification の LE Audio アーキテクチャを使って BLE 上で時刻同期したオーディオを可能にします。アプリケーションは、補聴器、ヘッドセット、スピーカー、ブロードキャストのソース/シンクを含む、ユニキャスト （1 対 1） とブロードキャストのオーディオのシナリオを実装できます。

LE Audio スタックは、**Bluetooth Core** と **LC3** コーデックの上に構築されます。**generic audio framework** には、Common Audio Profile (CAP)、Common Audio Service (CAS)、および下のプロファイルとサービスが含まれます。**用途別プロファイル** （HAP、GMAP、TMAP、PBP） は、generic framework の上にあります。LE Audio は、:doc:`esp-ble-iso` が対応する LE アイソクロナスチャネル (CIS/BIS) の上で動作します。

概念の背景とアーキテクチャの詳細は、:doc:`Bluetooth LE Audio のドキュメント <../../api-guides/esp-ble-audio/ble-audio-index>`、特に :doc:`ESP-BLE-AUDIO のアーキテクチャ <../../api-guides/esp-ble-audio/ble-audio-architecture-lea>` を参照してください。

.. warning::

    これは **プレビューリリース** です。ESP-BLE-AUDIO の API、データ構造、設定パラメータは、今後のリリースで変わることがあります。型の名前変更や再構成、関数シグネチャの変更、フィールドの削除などの破壊的変更は、事前の通知なく入ることがあります。

**Generic audio framework**

* **Common Audio Profile (CAP)** — 単一または複数のデバイスにわたるオーディオ手順を調整する、最上位のプロファイル。
* **Common Audio Service (CAS)** — CAP に付随する GATT サービス。協調セットのメンバー通知に使います。
* **Basic Audio Profile (BAP)** — ユニキャストとブロードキャストのストリーム設定、コーデック構成、ストリーム制御。
* **Published Audio Capabilities Service (PACS)** — オーディオ能力の広告と交渉。
* **Audio Stream Control Service (ASCS)** — BAP Unicast Server 上のシンク/ソースのオーディオエンドポイントを公開します。Unicast Client がストリームを構成し、制御するために使います。
* **Broadcast Audio Scan Service (BASS)** — Broadcast Assistant が、低消費電力の Scan Delegator から BIS スキャンを肩代わりできるようにします。
* **Volume Control Profile (VCP)** — 音量制御 (VCS、VOCS、AICS)。
* **Volume Offset Control Service (VOCS)** — 出力ごとの音量オフセット。
* **Audio Input Control Service (AICS)** — オーディオ入力 （マイク） の状態とゲイン。
* **Microphone Control Profile (MICP)** — マイクのミュートとゲイン (MICS)。
* **Coordinated Set Identification Profile (CSIP)** — 協調セット （例: 左右のイヤホン） のセットメンバー識別。
* **Media Control Profile (MCP)** — メディア制御 (MCS)。
* **Media Control Service (MCS)** — メディア制御サービス。
* **Call Control Profile (CCP)** — 通話/電話の制御 (TBS)。
* **Telephone Bearer Service (TBS)** — 電話ベアラと通話中の制御。
* **Media Proxy** — メディアプロキシサービス （Zephyr 実装のコンポーネントであり、Bluetooth SIG の仕様ではありません）。

**用途別プロファイル**

* **Hearing Access Profile (HAP)** — 補聴器のプリセットとプリセット制御。
* **Gaming Audio Profile (GMAP)** — ゲームオーディオ （例: Unicast Game Gateway/Terminal、Broadcast Game Sender/Receiver）。
* **Telephony and Media Audio Profile (TMAP)** — 電話とメディアオーディオの用途向けの相互運用構成。
* **Public Broadcast Profile (PBP)** — 公開ブロードキャストストリームの発見と購読。

アプリケーション例
------------------

* **BAP (Basic Audio Profile)**

  * :example:`bluetooth/esp_ble_audio/bap/broadcast_assistant` は、ブロードキャストソースをスキャンし、BASS 経由で Scan Delegator へ追加する BAP Broadcast Assistant として動作する方法を示します。
  * :example:`bluetooth/esp_ble_audio/bap/broadcast_sink` は、ブロードキャストソースに同期し、BIS のオーディオストリームを受け取る BAP Broadcast Sink として動作する方法を示します。
  * :example:`bluetooth/esp_ble_audio/bap/broadcast_source` は、BIG を作成し、BIS でブロードキャストオーディオを送る BAP Broadcast Source として動作する方法を示します。
  * :example:`bluetooth/esp_ble_audio/bap/unicast_client` は、ユニキャストサーバーを発見して接続し、BAP ユニキャストストリームを確立する方法を示します。
  * :example:`bluetooth/esp_ble_audio/bap/unicast_server` は、ユニキャスト接続を広告して受け入れ、BAP ユニキャストストリームを提供する方法を示します。

* **CAP (Common Audio Profile)**

  * :example:`bluetooth/esp_ble_audio/cap/acceptor` は、ユニキャストとブロードキャストの流れで CAP Acceptor として動作する方法を示します。
  * :example:`bluetooth/esp_ble_audio/cap/initiator` は、ユニキャストとブロードキャストの流れで CAP Initiator として動作する方法を示します。
  * :example:`bluetooth/esp_ble_audio/cap/handover` は、ユニキャストとブロードキャストの流れの間で CAP のハンドオーバーを行う方法を示します。

* **PBP (Public Broadcast Profile)**

  * :example:`bluetooth/esp_ble_audio/pbp/pbk` は、暗号化されていない高品質の公開ブロードキャストを発見し、BIS データを受け取る PBP Public Broadcast Sink (PBK) の役割を示します。
  * :example:`bluetooth/esp_ble_audio/pbp/pbs` は、暗号化されていない高品質の公開ブロードキャストを広告し、BIS で合成データを送る PBP Public Broadcast Source (PBS) の役割を示します。

* **TMAP (Telephony and Media Audio Profile)**

  * :example:`bluetooth/esp_ble_audio/tmap/bmr` は、BMS からブロードキャストオーディオを受け取る TMAP Broadcast Media Receiver (BMR) の役割を示します。
  * :example:`bluetooth/esp_ble_audio/tmap/bms` は、ブロードキャストオーディオを送る TMAP Broadcast Media Sender (BMS) の役割を示します。
  * :example:`bluetooth/esp_ble_audio/tmap/central` は、TMAP の Call Gateway (CG) と Unicast Media Sender (UMS) の役割を示します。
  * :example:`bluetooth/esp_ble_audio/tmap/peripheral` は、TMAP の Call Terminal (CT) と Unicast Media Receiver (UMR) の役割を示します。

API リファレンス
----------------

ESP-BLE-AUDIO の API は、次の部分に分かれます。

* `定義 <ESP-BLE-AUDIO の定義_>`_

  * `一般的な定義`_
  * `LC3 コーデックの定義`_
  * `MCS の定義`_
  * `BAP LC3 プリセットの定義`_
  * `GMAP LC3 プリセットの定義`_

* `API <ESP-BLE-AUDIO API_>`_

  * `共通 API`_
  * `コーデック API`_
  * `Common Audio Profile (CAP)`_
  * `Call Control Profile (CCP)`_
  * `Basic Audio Profile (BAP)`_
  * `Published Audio Capabilities (PACS)`_
  * `Gaming Audio Profile (GMAP)`_
  * `Volume Control Profile (VCP)`_
  * `Volume Offset Control Service (VOCS)`_
  * `Audio Input Control Service (AICS)`_
  * `Microphone Control Profile (MICP)`_
  * `Hearing Access Profile (HAP)`_
  * `Coordinated Set Identification Profile (CSIP)`_
  * `Telephone Bearer Service (TBS)`_
  * `Media Control Client (MCC)`_
  * `Media Proxy`_
  * `Telephony and Media Audio Profile (TMAP)`_
  * `Public Broadcast Profile (PBP)`_

ESP-BLE-AUDIO の定義
--------------------

この節には、LE Audio 全体で使う共通の定義、定数、型があります。


一般的な定義
^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


LC3 コーデックの定義
^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


MCS の定義
^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


BAP LC3 プリセットの定義
^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


GMAP LC3 プリセットの定義
^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


ESP-BLE-AUDIO API
-----------------

この節には、LE Audio の API があります。共通ヘルパー、コーデック、Common Audio Profile (CAP)、Call Control Profile (CCP)、およびすべてのプロファイル/サービス API です。


共通 API
^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


コーデック API
^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


Common Audio Profile (CAP)
^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


Call Control Profile (CCP)
^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


Basic Audio Profile (BAP)
^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


Published Audio Capabilities (PACS)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


Gaming Audio Profile (GMAP)
^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


Volume Control Profile (VCP)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


Volume Offset Control Service (VOCS)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


Audio Input Control Service (AICS)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


Microphone Control Profile (MICP)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


Hearing Access Profile (HAP)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


Coordinated Set Identification Profile (CSIP)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


Telephone Bearer Service (TBS)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


Media Control Client (MCC)
^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


Media Proxy
^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


Telephony and Media Audio Profile (TMAP)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_


Public Broadcast Profile (PBP)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/bluetooth/esp-ble-audio.html>`_
