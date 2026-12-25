:orphan:

プロファイルとプロトコル
========================

:link_to_translation:`en:[English]`

Bluetooth では、プロファイルとプロトコルの役割が異なります。

- **プロファイル**: デバイスの発見、オーディオのストリーミング、音声通話、シリアル通信など、アプリケーションの機能と手順を定義します。通常は 1 つ以上のプロトコルの上に実装します。
- **プロトコル**: データ転送、プロトコルの多重化、サービス発見、オーディオ転送など、通信の仕組みを提供します。

プロファイル
------------

次の表は、ESP-Bluedroid が対応する Bluetooth Classic のプロファイルです。

.. list-table::
    :header-rows: 1

    * - プロファイル
      - 対応ロール
      - 主な機能
      - API
    * - GAP
      - —
      - デバイスの発見、接続の確立、セキュリティ管理
      - :doc:`GAP API </api-reference/bluetooth/esp_gap_bt>`
    * - A2DP
      - Source, Sink
      - オーディオのストリーミング
      - :doc:`A2DP API </api-reference/bluetooth/esp_a2dp>`
    * - AVRCP
      - Controller, Target
      - メディアの遠隔制御
      - :doc:`AVRCP API </api-reference/bluetooth/esp_avrc>`
    * - HFP
      - Audio Gateway （AG）、Hands-Free Unit （HF）
      - ハンズフリー音声通信
      - :doc:`HFP Client API </api-reference/bluetooth/esp_hf_client>` 、:doc:`HFP AG API </api-reference/bluetooth/esp_hf_ag>`
    * - SPP
      - Server, Client
      - シリアルデータ通信
      - :doc:`SPP API </api-reference/bluetooth/esp_spp>`
    * - HID Device
      - Device
      - キーボードやマウスなどの HID デバイスとして動作します
      - :doc:`HID Device API </api-reference/bluetooth/esp_hidd>`
    * - HID Host
      - Host
      - リモートの HID デバイスに接続します
      - :doc:`HID Host API </api-reference/bluetooth/esp_hidh>`
    * - PAN
      - PAN User （PANU）、Group Network （GN）、Network Access Point （NAP）
      - Bluetooth 上の IP ネットワーキング
      - :doc:`PAN API </api-reference/bluetooth/esp_pan>`
    * - OPP
      - Server, Client
      - オブジェクトプッシュ
      - :doc:`OPP API </api-reference/bluetooth/esp_opp>`

プロトコル
----------

上記のプロファイルが使う主なプロトコルは次のとおりです。

**コアプロトコル**

- **L2CAP （Logical Link Control and Adaptation Protocol）**: 上位層プロトコルを多重化し、Bluetooth Classic リンク上で通信チャネルを提供します。:doc:`L2CAP API </api-reference/bluetooth/esp_l2cap_bt>` を参照してください。
- **SDP （Service Discovery Protocol）**: クライアントがリモートの SDP サーバーからサービスと属性を発見できるようにします。:doc:`SDP API </api-reference/bluetooth/esp_sdp>` を参照してください。

**オーディオとメディア**

- **AVDTP （Audio/Video Distribution Transport Protocol）**: L2CAP 上で A2DP のオーディオを転送します。
- **AVCTP （Audio/Video Control Transport Protocol）**: 制御チャネル上の L2CAP で AVRCP コマンドを転送します。ESP-Bluedroid は AVCTP のブラウジングチャネルを有効にしません。
- **SCO/eSCO （Synchronous Connection-Oriented または Extended Synchronous Connection-Oriented）**: HFP のオーディオを運びます。L2CAP は経由しません。

**データとネットワーキングのプロトコル**

- **RFCOMM**: SPP と HFP のシグナリング向けに、L2CAP 上でシリアル通信に似た接続を提供します。
- **BNEP （Bluetooth Network Encapsulation Protocol）**: PAN 向けに、L2CAP 上でネットワークパケットを運びます。
- **OBEX （Object Exchange Protocol）**: オブジェクトを転送します。OPP は RFCOMM または L2CAP 上の OBEX を使えます。AVRCP のカバーアートは、L2CAP 上の OBEX を使います。
