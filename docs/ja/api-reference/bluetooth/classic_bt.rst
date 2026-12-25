:orphan:

Bluetooth\ :sup:`®` クラシック
==============================

:link_to_translation:`en:[English]`

**Bluetooth Classic** は、オーディオのストリーミング、デバイス間の通信、シリアルポートプロファイル経由のデータ交換のための API を提供します。ワイヤレスオーディオ、リモート制御、データ伝送などの用途向けに、複数の Bluetooth プロファイルに対応しています。

使い方の概念、設定の指針、アプリケーション例は、:doc:`Bluetooth Classic の API ガイド <../../api-guides/classic-bt/index>` を参照してください。

Bluetooth Classic API の主な機能は次のとおりです。

- デバイスの検出、データ転送、サービス検出 （**GAP**、**L2CAP**、**SDP**）
- シリアルデータ通信 （**SPP**）
- オブジェクトプッシュ （**OPP**）
- 高品質なオーディオストリーミング （**A2DP**）
- メディア再生制御 （**AVRCP**）
- ハンズフリー通話のサポート （**HFP**）
- 入力デバイスの接続 （**HID Host** と **HID Device** のロール）
- パーソナルエリアネットワーキング （**PAN**）

----

ESP-IDF のクラシック Bluetooth API は、次の部分に分かれています。

**コアプロファイルとプロトコル**

- :doc:`Bluetooth GAP <esp_gap_bt>`

  **汎用アクセスプロファイル （GAP）:** デバイスの検出、ペアリング、セキュリティ管理

- :doc:`Bluetooth L2CAP <esp_l2cap_bt>`

  **論理リンク制御およびアダプテーションプロトコル （L2CAP）:** データの多重化とチャネル管理

- :doc:`Bluetooth SDP <esp_sdp>`

  **サービス検出プロトコル （SDP）:** リモートデバイスのサービスと属性の検出

**通信プロファイル**

- :doc:`Bluetooth SPP <esp_spp>`

  **シリアルポートプロファイル （SPP）:** Bluetooth 上でシリアル通信チャネルをエミュレートし、データを交換します。

- :doc:`Bluetooth OPP <esp_opp>`

  **オブジェクトプッシュプロファイル （OPP）:** vCard やファイルなどのオブジェクトを Bluetooth デバイス間で送信します。

**オーディオおよびメディアのプロファイル**

- :doc:`Bluetooth A2DP <esp_a2dp>`

  **高度オーディオ配信プロファイル （A2DP）:** 高品質なオーディオストリーミング （ソースとシンク）

- :doc:`Bluetooth AVRCP <esp_avrc>`

  **オーディオ/ビデオ遠隔制御プロファイル （AVRCP）:** パススルーコマンド、音量制御、メディアのメタデータ、カバーアートを含むメディア再生制御

**ハンズフリープロファイル （HFP）**

- :doc:`Bluetooth HFP 定義 <esp_hf_defs>`: HFP の各ロールが共有する中核の定義
- :doc:`Bluetooth HFP クライアント <esp_hf_client>`: ハンズフリーユニットのロールを実装します （例: ヘッドセット、カーキット）。
- :doc:`Bluetooth HFP AG <esp_hf_ag>`: オーディオゲートウェイのロールを実装します （例: 携帯電話）。

**ヒューマンインターフェイスデバイス （HID）**

- :doc:`Bluetooth HID デバイス <esp_hidd>`: キーボード、マウス、ゲームコントローラー向けの Device ロールを実装します。
- :doc:`Bluetooth HID ホスト <esp_hidh>`: リモートの HID デバイスに接続する Host ロールを実装します。

**パーソナルエリアネットワーキング （PAN）**

- :doc:`Bluetooth PAN <esp_pan>`: PANU、NAP、GN の各ロールによる BNEP ベースのネットワーキング

各部分には通常、**概要**、**アプリケーション例**、**API リファレンス** が含まれ、目的、主な機能、使用例、詳細な API ドキュメントを扱います。


.. toctree::
   :maxdepth: 1
   :hidden:

   Bluetooth GAP <esp_gap_bt>
   Bluetooth L2CAP <esp_l2cap_bt>
   Bluetooth SDP <esp_sdp>
   Bluetooth SPP <esp_spp>
   Bluetooth OPP <esp_opp>
   Bluetooth A2DP <esp_a2dp>
   Bluetooth AVRCP <esp_avrc>
   Bluetooth HFP 定義 <esp_hf_defs>
   Bluetooth HFP クライアント <esp_hf_client>
   Bluetooth HFP AG <esp_hf_ag>
   Bluetooth HID デバイス <esp_hidd>
   Bluetooth HID ホスト <esp_hidh>
   Bluetooth PAN <esp_pan>
