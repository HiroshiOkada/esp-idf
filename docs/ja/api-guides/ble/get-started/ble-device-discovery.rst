デバイス検出
============

:link_to_translation:`en:[English]`

このドキュメントは、Bluetooth Low Energy （Bluetooth LE）の入門（Getting Started）シリーズの 2 番目のチュートリアルです。アドバタイズとスキャンに関する基本概念を含め、Bluetooth LE のデバイス検出の流れを短く概観します。そのあと、NimBLE ホスト層スタックに基づく :example:`NimBLE_Beacon <bluetooth/ble_get_started/nimble/NimBLE_Beacon>` サンプルを使い、Bluetooth LE アドバタイズのコード実装を紹介します。


学習目標
--------

- アドバタイズの基本概念を理解します
- スキャンの基本概念を理解します
- :example:`NimBLE_Beacon <bluetooth/ble_get_started/nimble/NimBLE_Beacon>` サンプルのコード構成を学びます


アドバタイズとスキャンは、接続を確立する前のデバイス検出の段階で、Bluetooth LE デバイスが取る状態です。まずは、アドバタイズに関する基本概念を確認しましょう。


アドバタイズの基本概念
----------------------

アドバタイズとは、デバイスが Bluetooth アンテナからアドバタイズパケットを送り出す処理です。アドバタイザーは、周囲に受信側がいるか、受信側がいつアンテナを有効にするかを知りません。そのため、いずれかのデバイスが応答するまで、アドバタイズパケットを定期的に送る必要があります。この過程で、アドバタイザーは次の点を検討します。

1. アドバタイズパケットはどこへ送りますか？（Where?）
2. アドバタイズパケットの間隔はどのくらいにしますか？（When?）
3. アドバタイズパケットには、どのような情報を含めますか？（What?）


アドバタイズパケットはどこへ送りますか
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Bluetooth の無線周波数帯
########################

1 つ目の問いは、アドバタイズパケットをどの無線周波数帯で送るかです。答えは Bluetooth Core Specification にあります。2.4 GHz の ISM 帯です。この帯域は世界中で使える免許不要の無線周波数帯で、軍事用途などのために特定の国が管理しているものではなく、いずれの組織にも使用料を支払う必要がありません。そのため、入手しやすく、利用コストもかかりません。その反面、2.4 GHz の ISM 帯は非常に混雑しており、2.4 GHz の Wi-Fi など、他の無線通信プロトコルと干渉することがあります。


Bluetooth チャネル
##################

Bluetooth Classic と同様に、Bluetooth SIG はデータ衝突への対策として、Bluetooth LE でも Adaptive Frequency Hopping （AFH）を採用しています。この技術は RF チャネルの混雑を評価し、周波数ホッピングで混んでいるチャネルを避けて、通信品質を高めます。ただし Bluetooth Classic とは異なり、Bluetooth LE は 2.4 GHz の ISM 帯を 40 個の RF チャネルに分割します。各チャネルの帯域幅は 2 MHz で、2402 MHz から 2480 MHz までです。Bluetooth Classic は、帯域幅 1 MHz の RF チャネルを 79 個使います。

Bluetooth Core Specification 4.2 では、RF チャネルは次の 2 種類に分類されます。

.. list-table::
    :align: center
    :widths: 30 20 20 30
    :header-rows: 1

    *   -   種類
        -   数
        -   インデックス
        -   用途
    *   -   アドバタイズチャネル
        -   3
        -   37-39
        -   アドバタイズパケットとスキャンレスポンスパケットの送信に使います
    *   -   データチャネル
        -   37
        -   0-36
        -   データチャネルパケットの送信に使います

アドバタイズ中、アドバタイザーは 3 つのアドバタイズチャネル（37-39）でアドバタイズパケットを送ります。3 つのチャネルすべてへの送信が終わると、その回のアドバタイズは完了し、アドバタイザーは次のアドバタイズ間隔で同じ処理を繰り返します。


拡張アドバタイズ機能
####################

Bluetooth Core Specification 4.2 では、アドバタイズパケットは最大 31 バイトに制限され、アドバタイズでできることが制約されます。アドバタイズの能力を高めるため、Bluetooth 5.0 では拡張アドバタイズ（Extended Advertising）機能が導入されました。この機能は、アドバタイズパケットを次のように分けます。

.. list-table::
    :align: center
    :widths: 40 20 20 20
    :header-rows: 1

    *   -   種類
        -   略称
        -   1 パケットあたりの最大ペイロードサイズ（バイト）
        -   ペイロードの最大合計サイズ（バイト）
    *   -   プライマリアドバタイズパケット
        -   Legacy ADV
        -   31
        -   31
    *   -   拡張アドバタイズパケット
        -   Extended ADV
        -   254
        -   1650

拡張アドバタイズパケットは `ADV_EXT_IND` と `AUX_ADV_IND` からなり、それぞれプライマリアドバタイズチャネルとセカンダリアドバタイズチャネルで送信されます。プライマリアドバタイズチャネルはチャネル 37-39 に対応し、セカンダリアドバタイズチャネルはチャネル 0-36 に対応します。受信側は常にプライマリアドバタイズチャネルでアドバタイズデータを受信するため、アドバタイザーはプライマリアドバタイズチャネルで `ADV_EXT_IND` を送り、セカンダリアドバタイズチャネルで `AUX_ADV_IND` を送る必要があります。`ADV_EXT_IND` は、`AUX_ADV_IND` が送信されるセカンダリアドバタイズチャネルを示します。この仕組みにより、受信側はまずプライマリアドバタイズチャネルで `ADV_EXT_IND` を受信し、次に指定されたセカンダリアドバタイズチャネルへ移って `AUX_ADV_IND` を受信することで、拡張アドバタイズパケット全体を取得できます。

.. list-table::
    :align: center
    :widths: 30 40 30
    :header-rows: 1

    *   -   種類
        -   チャネル
        -   用途
    *   -   プライマリアドバタイズチャネル
        -   37-39
        -   拡張アドバタイズパケットの `ADV_EXT_IND` を送信します
    *   -   セカンダリアドバタイズチャネル
        -   0-36
        -   拡張アドバタイズパケットの `AUX_ADV_IND` を送信します


アドバタイズ間隔はどのくらいにしますか
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

アドバタイズ間隔
################

2 つ目の問いは、アドバタイズパケットを送る周期です。Bluetooth 規格は、このパラメータをアドバタイズ間隔（Advertising Interval）として明確に定義しています。アドバタイズ間隔は 20 ms から 10.24 s までで、刻み幅は 0.625 ms です。

アドバタイズ間隔の選択は、アドバタイザーの発見されやすさと、デバイスの消費電力の両方に影響します。間隔が長すぎると、受信側がアドバタイズパケットを受信する確率が非常に低くなり、アドバタイザーは発見されにくくなります。逆に間隔が短すぎると、頻繁なアドバタイズで電力を多く消費します。そのためアドバタイザーは、発見されやすさと消費電力のバランスを取り、アプリケーションの要件に合わせて最も適切なアドバタイズ間隔を選ぶ必要があります。

同じ空間に、同じアドバタイズ間隔のアドバタイザーが 2 台いると、パケット衝突が起きることがあります。つまり、両方のアドバタイザーが同じ時刻に同じチャネルへアドバタイズデータを送る、ということです。アドバタイズは受信を伴わない一方向の処理なので、アドバタイザーはパケット衝突が起きたかどうかを知ることができません。このような衝突の可能性を下げるため、アドバタイザーは各アドバタイズイベントのあとに 0 から 10 ms のランダムな遅延を加える必要があります。


アドバタイズパケットには、どのような情報を含めますか
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

アドバタイズパケットの構造
^^^^^^^^^^^^^^^^^^^^^^^^^^

3 つ目の問いは、アドバタイズパケットに含まれる情報です。Bluetooth Core Specification 4.2 は、次の図のようにアドバタイズパケットの形式を定義しています。


.. _adv_packet_structure:

.. figure:: ../../../../_static/ble/ble-4.2-adv-packet-structure.png
    :align: center
    :scale: 35%
    :alt: アドバタイズパケットの構造

    Bluetooth Core Specification 4.2 におけるアドバタイズパケットの構造


順に見ていきます。アドバタイズパケットの外側は、次の 4 つの部分からなります。

.. list-table::
    :align: center
    :widths: 10 40 10 40
    :header-rows: 1

    *   -   番号
        -   名前
        -   バイト数
        -   機能
    *   -   1
        -   プリアンブル（Preamble）
        -   1
        -   デバイスのクロック同期に使う特別なビット列
    *   -   2
        -   アクセスアドレス（Access Address）
        -   4
        -   アドバタイズパケットのアドレスを示します
    *   -   3
        -   プロトコルデータユニット（Protocol Data Unit、PDU）
        -   2-39
        -   実際のデータが格納される領域
    *   -   4
        -   巡回冗長検査（Cyclic Redundancy Check、CRC）
        -   3
        -   巡回冗長検査に使います

アドバタイズパケットは Bluetooth パケットの一種で、その性質は PDU のタイプによって決まります。ここから PDU を詳しく見ます。


PDU
###

PDU 区間は、実際のデータが格納される場所です。構造は次のとおりです。

.. list-table::
    :align: center
    :widths: 10 50 40
    :header-rows: 1

    *   -   番号
        -   名前
        -   バイト数
    *   -   1
        -   ヘッダー（Header）
        -   2
    *   -   2
        -   ペイロード（Payload）
        -   0-37


PDU ヘッダー
############

PDU ヘッダーにはさまざまな情報が含まれ、6 つの部分に分けられます。

.. list-table::
    :align: center
    :widths: 10 40 10 40
    :header-rows: 1

    *   -   番号
        -   名前
        -   ビット数
        -   備考
    *   -   1
        -   PDU タイプ（PDU Type）
        -   4
        -
    *   -   2
        -   将来の使用のために予約、**RFU**
        -   1
        -
    *   -   3
        -   チャネル選択ビット、**ChSel**
        -   1
        -   アドバタイザーが *LE Channel Selection Algorithm #2* に対応しているかを示します
    *   -   4
        -   送信アドレス、**TxAdd**
        -   1
        -   0/1 はパブリックアドレス／ランダムアドレスを示します
    *   -   5
        -   受信アドレス、**RxAdd**
        -   1
        -   0/1 はパブリックアドレス／ランダムアドレスを示します
    *   -   6
        -   ペイロード長（Payload Length）
        -   8
        -

PDU Type ビットは、デバイスのアドバタイズの振る舞いを表します。Bluetooth プロトコルには、次の 3 組のアドバタイズの振る舞いがあります。

- *コネクタブル* （Connectable）と *ノンコネクタブル* （Non-connectable）:
    - 他のデバイスからの接続要求を受け付けるかどうかです。
- *スキャナブル* （Scannable）と *ノンスキャナブル* （Non-scannable）:
    - 他のデバイスからのスキャンリクエストを受け付けるかどうかです。
- *アンダイレクテッド* （Undirected）と *ダイレクテッド* （Directed）:
    - アドバタイズパケットを特定のデバイスへ送るかどうかです。

これらの振る舞いを組み合わせると、よく使われる 4 種類のアドバタイズになり、それぞれ異なる PDU タイプに対応します。

.. list-table::
    :align: center
    :widths: 10 10 10 30 40
    :header-rows: 1

    *   -   コネクタブルか
        -   スキャナブルか
        -   アンダイレクテッドか
        -   PDU タイプ
        -   用途
    *   -   Y
        -   Y
        -   Y
        -   `ADV_IND`
        -   最も一般的なアドバタイズタイプです
    *   -   Y
        -   N
        -   N
        -   `ADV_DIRECT_IND`
        -   既知のデバイスへの再接続によく使います
    *   -   N
        -   N
        -   Y
        -   `ADV_NONCONN_IND`
        -   ビーコンデバイスが、接続せずにデータをアドバタイズするために使います
    *   -   N
        -   Y
        -   Y
        -   `ADV_SCAN_IND`
        -   パケット長が足りないとき、ビーコンがスキャンレスポンスで追加データをアドバタイズするために使います


PDU ペイロード
##############

PDU ペイロードは、次の 2 つの部分に分かれます。

.. list-table::
    :align: center
    :widths: 10 50 10 30
    :header-rows: 1

    *   -   番号
        -   名前
        -   バイト数
        -   備考
    *   -   1
        -   アドバタイズアドレス、**AdvA**
        -   6
        -   アドバタイザーの 48 ビット Bluetooth アドレス
    *   -   2
        -   アドバタイズデータ、**AdvData**
        -   0-31
        -   複数のアドバタイズデータ構造からなります

アドバタイズアドレスは、次のいずれかです。

.. list-table::
    :align: center
    :widths: 40 60
    :header-rows: 1

    *   -   種類
        -   説明
    *   -   パブリックアドレス
        -   世界で一意の固定デバイスアドレスです。製造者は IEEE に登録し、費用を支払う必要があります
    *   -   ランダムアドレス
        -   ランダムに生成したアドレスです

ランダムアドレスは、さらに次の 2 種類に分かれます。

.. list-table::
    :align: center
    :widths: 40 60
    :header-rows: 1

    *   -   種類
        -   説明
    *   -   ランダムスタティックアドレス
        -   ファームウェアに固定するか、起動時にランダム生成できますが、動作中に変更してはなりません。パブリックアドレスの代わりとしてよく使います
    *   -   ランダムプライベートアドレス
        -   デバイスの追跡を防ぐため、定期的に変化します

ランダムプライベートアドレスを使って信頼できるデバイスと通信する場合は、Identity Resolving Key （IRK）でランダムアドレスを生成します。同じ IRK を持つデバイスは、アドレスを解決して本当のアドレスを取得できます。ランダムプライベートアドレスには、次の 2 種類があります。

.. list-table::
    :align: center
    :widths: 40 60
    :header-rows: 1

    *   -   種類
        -   説明
    *   -   リゾルバブルランダムプライベートアドレス
        -   IRK で解決し、デバイスの本当のアドレスを取得できます
    *   -   ノンリゾルバブルランダムプライベートアドレス
        -   完全にランダムで、ほとんど使われません。解決できず、追跡防止だけを目的とします

アドバタイズデータを見てみましょう。アドバタイズデータ構造の形式は、次のように定義されています。

.. list-table::
    :align: center
    :widths: 10 40 20 30
    :header-rows: 1

    *   -   番号
        -   名前
        -   バイト数
        -   備考
    *   -   1
        -   AD Length
        -   1
        -
    *   -   2
        -   AD Type
        -   n
        -   ほとんどのタイプは 1 バイトです
    *   -   3
        -   AD Data
        -   (AD Length - n)
        -


アドバタイズの手順
^^^^^^^^^^^^^^^^^^

パブリックアドレスでのアドバタイズ
##################################

パブリックアドレスでアドバタイズする場合は、``esp_ble_adv_params_t`` の ``own_addr_type`` を ``BLE_ADDR_TYPE_PUBLIC`` に設定します。アドバタイズ処理のフローチャートは次のとおりです（*クリックすると拡大します*）。


.. seqdiag::
    :caption: パブリックアドレスでのアドバタイズ
    :align: center
    :scale: 200%

    seqdiag adv-public-addr {
        activation = none;
        edge_length = 160;
        span_height = 20;
        default_shape = roundedbox;
        default_fontsize = 14;

        "Input\n[Advertiser]";
        "API\n[Advertiser]";
        "LLM\n[Advertiser]";
        "LLM\n[Scanner]";
        "API\n[Scanner]";
        "Output\n[Scanner]";

        "Input\n[Advertiser]" -> "API\n[Advertiser]" [label="calls\n esp_ble_gap_set_device_name"];
        "Input\n[Advertiser]" -> "API\n[Advertiser]" [label="calls\n esp_ble_gap_config_adv_data"];
        "API\n[Advertiser]" -> "LLM\n[Advertiser]" [label="sends config adv data HCI command to LL layer"];
        "API\n[Advertiser]" <- "LLM\n[Advertiser]" [label="returns set adv data event"];
        "Input\n[Advertiser]" <- "API\n[Advertiser]" [label="returns\n esp_gap_ble_adv_data_set_complete_evt"];
        "Input\n[Advertiser]" -> "API\n[Advertiser]" [label="calls\n esp_ble_gap_start_advertising to start advertising; sets the own_addr_type parameter to ble_addr_type_public"];
        "API\n[Advertiser]" -> "LLM\n[Advertiser]" [label="sends start adv HCI command to LL layer"];
        "API\n[Advertiser]" <- "LLM\n[Advertiser]" [label="returns start adv event"];
        "LLM\n[Advertiser]" -> "LLM\n[Scanner]" [label="advertising event"];
        "LLM\n[Advertiser]" -> "LLM\n[Scanner]" [label="advertising event"];
        "Input\n[Advertiser]" <- "API\n[Advertiser]" [label="returns\n esp_gap_ble_adv_start_complete_evt"];
        "LLM\n[Scanner]" -> "API\n[Scanner]";
        "API\n[Scanner]" -> "Output\n[Scanner]" [label="esp_gap_ble_scan_result_evt"];
    }


リゾルバブルランダムプライベートアドレスでのアドバタイズ
########################################################

リゾルバブルランダムプライベートアドレスでアドバタイズする場合、下位のプロトコルスタックは、リゾルバブルランダムプライベートアドレスがタイムアウトしたときにアドバタイズアドレスを更新します。デフォルトのタイムアウトは 15 分です。タイムアウト時間は、menuconfig の ``BT_BLE_RPA_TIMEOUT`` オプションで設定できます。``esp_ble_adv_params_t`` の ``own_addr_type`` は、``BLE_ADDR_TYPE_RPA_PUBLIC`` または ``BLE_ADDR_TYPE_RPA_RANDOM`` に設定します。アドバタイズ処理のフローチャートは次のとおりです（*クリックすると拡大します*）。


.. seqdiag::
    :caption: リゾルバブルランダムプライベートアドレスでのアドバタイズ
    :align: center
    :scale: 200%

    seqdiag adv-resolvable-addr {
        activation = none;
        edge_length = 160;
        span_height = 20;
        default_shape = roundedbox;
        default_fontsize = 14;

        "Input\n[Advertiser]";
        "API\n[Advertiser]";
        "LLM\n[Advertiser]";
        "LLM\n[Scanner]";
        "API\n[Scanner]";
        "Output\n[Scanner]";

        "Input\n[Advertiser]" -> "API\n[Advertiser]" [label="calls\n esp_ble_gap_set_device_name"];
        "Input\n[Advertiser]" -> "API\n[Advertiser]" [label="calls\n esp_ble_gap_config_local_privacy"];
        "Input\n[Advertiser]" -> "API\n[Advertiser]" [label="calls\n esp_ble_gap_config_adv_data"];
        "API\n[Advertiser]" -> "LLM\n[Advertiser]" [label="sends config adv data HCI command to LL layer"];
        "API\n[Advertiser]" <- "LLM\n[Advertiser]" [label="returns set adv data event"];
        "Input\n[Advertiser]" <- "API\n[Advertiser]" [label="returns\n esp_gap_ble_adv_data_set_complete_evt"];
        "Input\n[Advertiser]" -> "API\n[Advertiser]" [label="calls\n esp_ble_gap_start_advertising to start advertising; sets the own_addr_type parameter to ble_addr_type_rpa_public or ble_addr_type_rpa_random"];
        "API\n[Advertiser]" -> "LLM\n[Advertiser]" [label="sends start adv HCI command to LL layer"];
        "API\n[Advertiser]" <- "LLM\n[Advertiser]" [label="returns start adv event"];
        "LLM\n[Advertiser]" -> "LLM\n[Scanner]" [label="advertising event"];
        "LLM\n[Advertiser]" -> "LLM\n[Scanner]" [label="advertising event"];
        "Input\n[Advertiser]" <- "API\n[Advertiser]" [label="returns\n esp_gap_ble_adv_start_complete_evt"];
        "LLM\n[Scanner]" -> "API\n[Scanner]";
        "API\n[Scanner]" -> "Output\n[Scanner]" [label="esp_gap_ble_scan_result_evt"];
    }


.. note::

   リゾルバブルランダムプライベートアドレスでアドバタイズする場合は、``esp_ble_gap_config_local_privacy`` イベントが返ってからアドバタイズを開始します。``own_addr_type`` は ``BLE_ADDR_TYPE_RPA_PUBLIC`` または ``BLE_ADDR_TYPE_RPA_RANDOM`` に設定します。

   ``BLE_ADDR_TYPE_RPA_RANDOM`` を使うには、``esp_ble_gap_set_rand_addr`` API でランダムスタティックアドレスを設定する必要があります。``BLE_ADDR_TYPE_RPA_PUBLIC`` では、この手順は不要です。

   ``BLE_ADDR_TYPE_RPA_PUBLIC`` の動作は次のとおりです。コントローラーは、リゾルビングリストにあるローカルの Identity Resolving Key （IRK）に基づいて、Resolvable Random Private Address （RPA）を生成します。リゾルビングリストに一致するエントリがない場合は、パブリックアドレスを使います。

   ``BLE_ADDR_TYPE_RPA_RANDOM`` では、リゾルビングリストに一致するエントリがない場合、ランダムスタティックアドレスを使います。


ランダムスタティックアドレスでのアドバタイズ
############################################

リゾルバブルランダムプライベートアドレスでのアドバタイズと同様に、ランダムスタティックアドレスでアドバタイズする場合も、``esp_ble_adv_params_t`` の ``own_addr_type`` を ``BLE_ADDR_TYPE_RANDOM`` に設定します。アドバタイズ処理のフローチャートは次のとおりです（*クリックすると拡大します*）。


.. seqdiag::
    :caption: ランダムスタティックアドレスでのアドバタイズ
    :align: center
    :scale: 200%

    seqdiag adv-random-addr {
        activation = none;
        edge_length = 160;
        span_height = 20;
        default_shape = roundedbox;
        default_fontsize = 14;

        "Input\n[Advertiser]";
        "API\n[Advertiser]";
        "LLM\n[Advertiser]";
        "LLM\n[Scanner]";
        "API\n[Scanner]";
        "Output\n[Scanner]";

        "Input\n[Advertiser]" -> "API\n[Advertiser]" [label="calls\n esp_ble_gap_set_device_name"];
        "Input\n[Advertiser]" -> "API\n[Advertiser]" [label="calls\n esp_ble_gap_set_rand_addr"];
        "API\n[Advertiser]" -> "LLM\n[Advertiser]" [label="sends set rand address HCI command to LL layer"];
        "API\n[Advertiser]" <- "LLM\n[Advertiser]" [label="returns set rand address event"];
        "Input\n[Advertiser]" <- "API\n[Advertiser]" [label="returns\n esp_gap_ble_set_static_rand_addr_evt"];
        "API\n[Advertiser]" -> "LLM\n[Advertiser]" [label="sends config adv data HCI command to LL layer"];
        "Input\n[Advertiser]" -> "API\n[Advertiser]" [label="calls\n esp_ble_gap_config_adv_data"];
        "API\n[Advertiser]" <- "LLM\n[Advertiser]" [label="return set adv data event"];
        "Input\n[Advertiser]" <- "API\n[Advertiser]" [label="calls\n esp_gap_ble_adv_data_set_complete_evt"];
        "Input\n[Advertiser]" -> "API\n[Advertiser]" [label="calls\n esp_ble_gap_start_advertising to start advertising; sets the own_addr_type parameter to ble_addr_type_random"];
        "API\n[Advertiser]" -> "LLM\n[Advertiser]" [label="sends start adv HCI command to LL layer"];
        "LLM\n[Advertiser]" -> "LLM\n[Scanner]" [label="advertising event"];
        "LLM\n[Advertiser]" -> "LLM\n[Scanner]" [label="advertising event"];
        "API\n[Advertiser]" <- "LLM\n[Advertiser]" [label="returns start adv event"];
        "Input\n[Advertiser]" <- "API\n[Advertiser]" [label="returns\n esp_gap_ble_adv_start_complete_evt"];
        "LLM\n[Scanner]" -> "API\n[Scanner]";
        "API\n[Scanner]" -> "Output\n[Scanner]" [label="esp_gap_ble_scan_result_evt"];
    }


スキャンの基本概念
^^^^^^^^^^^^^^^^^^

アドバタイズの処理と同様に、スキャンにも次の 3 つの問いがあります。

1. どこをスキャンしますか？（Where?）
2. いつ、どのくらいの時間スキャンしますか？（When?）
3. スキャン中に何をしますか？（What?）

Bluetooth LE 4.2 のデバイスでは、アドバタイザーはアドバタイズチャネル、つまりチャネル 37-39 だけでデータを送ります。Bluetooth LE 5.0 のデバイスでは、アドバタイザーが拡張アドバタイズを有効にしている場合、プライマリアドバタイズチャネルで `ADV_EXT_IND` を送り、セカンダリアドバタイズチャネルで `AUX_ADV_IND` を送ります。したがって、Bluetooth LE 4.2 のデバイスでは、スキャナーはアドバタイズチャネルでアドバタイズデータを受信するだけで済みます。Bluetooth LE 5.0 のデバイスでは、スキャナーはまずプライマリアドバタイズチャネルで `ADV_EXT_IND` を受信し、それがセカンダリチャネルを示していれば、対応するセカンダリチャネルへ移って `AUX_ADV_IND` を受信する必要があります。


スキャンウィンドウとスキャン間隔
################################

2 つ目の問いは、スキャンウィンドウ（Scan Window）とスキャン間隔（Scan Interval）の概念を指します。

- **スキャンウィンドウ**: スキャナーが 1 つの RF チャネルでパケットを継続して受信する時間です。たとえばスキャンウィンドウを 50 ms にすると、スキャナーは各 RF チャネルを 50 ms 連続してスキャンします。

- **スキャン間隔**: 連続する 2 つのスキャンウィンドウの開始時刻の間隔です。したがって、スキャン間隔は常にスキャンウィンドウ以上です。

次の図は、スキャナーが時間軸上でアドバタイズパケットを受信する様子です。スキャナーのスキャン間隔は 100 ms、スキャンウィンドウは 50 ms です。アドバタイザーのアドバタイズ間隔は 50 ms で、アドバタイズパケットの送信時間は説明のためのものです。図のとおり、最初のスキャンウィンドウはチャネル 37 に対応し、スキャナーはアドバタイザーがチャネル 37 で送った最初のアドバタイズパケットを受信します。その後も同じパターンが続きます。

.. figure:: ../../../../_static/ble/ble-advertise-and-scan-sequence.png
    :align: center
    :scale: 30%
    :alt: アドバタイズとスキャンのタイミング図

    アドバタイズとスキャンのタイミング図


.. _scan_request_and_scan_response:

スキャンリクエストとスキャンレスポンス
######################################

ここまでの説明では、アドバタイズの処理中はアドバタイザーが送信するだけで、スキャナーは受信するだけに見えるかもしれません。しかし、スキャンの振る舞いには次の 2 種類があります。

- **パッシブスキャン**:
    - スキャナーはアドバタイズパケットを受信するだけです。
- **アクティブスキャン**:
    - アドバタイズパケットを受信したあと、スキャナーはスキャナブルなアドバタイザーへスキャンリクエストを送ります。

スキャナブルなアドバタイザーはスキャンリクエストを受信すると、スキャンレスポンスパケットを送り、関心を持ったスキャナーへさらに多くのアドバタイズ情報を提供します。スキャンレスポンスパケットの構造はアドバタイズパケットと同じで、違いは PDU ヘッダー内の PDU タイプです。

アドバタイザーがスキャナブルなアドバタイズモードで動作し、スキャナーがアクティブスキャンモードで動作する場合、両者の間のデータ送信タイミングはより複雑になります。スキャナーは、スキャンウィンドウが終わったあと、短時間 TX モードに切り替えてスキャンリクエストを送り、すぐに RX モードへ戻って、届くかもしれないスキャンレスポンスを受信します。アドバタイザーは、各アドバタイズのあと、短時間 RX モードに切り替えてスキャンリクエストを待ち、受信したら TX モードに切り替えてスキャンレスポンスを送ります。

.. figure:: ../../../../_static/ble/ble-advertiser-rx-scan-request.png
    :align: center
    :scale: 30%
    :alt: スキャンリクエストの受信とスキャンレスポンスの送信

    スキャンリクエストの受信とスキャンレスポンスの送信


実習
----

アドバタイズとスキャンの関連概念を学んだところで、:example:`NimBLE_Beacon <bluetooth/ble_get_started/nimble/NimBLE_Beacon>` サンプルを使って知識を実践し、簡単なビーコンデバイスを作りましょう。


前提条件
^^^^^^^^

1. {IDF_TARGET_NAME} 開発ボード
2. ESP-IDF の開発環境
3. スマートフォンにインストールした **nRF Connect for Mobile** アプリ

ESP-IDF の開発環境をまだセットアップしていない場合は、:doc:`はじめに <../../../get-started/index>` を参照してください。


実際に試してみましょう
^^^^^^^^^^^^^^^^^^^^^^


ビルドと書き込み
################

このチュートリアルの参照サンプルは :example:`NimBLE_Beacon <bluetooth/ble_get_started/nimble/NimBLE_Beacon>` です。

次のコマンドで、サンプルのディレクトリへ移動できます。

.. code-block:: shell

    $ cd <ESP-IDF Path>/examples/bluetooth/ble_get_started/nimble/NimBLE_Beacon

`<ESP-IDF Path>` は、手元の ESP-IDF フォルダのパスに置き換えてください。その後、VSCode またはお好みの IDE で NimBLE_Beacon プロジェクトを開けます。たとえば、コマンドラインでサンプルのディレクトリへ移動したあと、次のコマンドで VSCode からプロジェクトを開けます。

.. code-block:: shell

    $ code .

次に、コマンドラインで ESP-IDF 環境に入り、ターゲットチップを設定します。

.. code-block:: shell

    $ idf.py set-target <chip-name>

次のようなメッセージが表示されます。

.. code-block:: shell

    ...
    -- Configuring done
    -- Generating done
    -- Build files have been written to ...

これらのメッセージは、チップの設定が完了したことを示します。次に、開発ボードをコンピュータに接続し、次のコマンドを実行してファームウェアをビルドし、ボードへ書き込み、{IDF_TARGET_NAME} 開発ボードのシリアル出力を監視します。

.. code-block:: shell

    $ idf.py flash monitor

次のようなメッセージが表示されます。

.. code-block:: shell

    ...
    main_task: Returned from app_main()

表示が終わるまで待ってください。


ビーコンデバイスの情報を確認します
##################################

.. _nimble_beacon_details:

スマートフォンで **nRF Connect for Mobile** アプリを開き、**SCANNER** タブへ移動して、下に引いて更新します。下の図のように、NimBLE_Beacon デバイスを見つけます。

.. figure:: ../../../../_static/ble/ble-scan-list-nimble-beacon.jpg
    :align: center
    :scale: 30%
    :alt: NimBLE Beacon

    NimBLE Beacon デバイスを見つける

デバイス一覧が長い場合は、デバイス名のキーワード NimBLE で絞り込み、NimBLE_Beacon デバイスをすばやく見つけることをおすすめします。

NimBLE Beacon デバイスには、Espressif の Web サイトを含む豊富な情報が入っています（これはビーコンのアドバタイズ機能を示す例です）。右下の **RAW** ボタンをクリックすると、次のようにアドバタイズパケットの生データを確認できます。

.. figure:: ../../../../_static/ble/ble-adv-packet-raw-data.jpg
    :align: center
    :scale: 30%
    :alt: アドバタイズパケットの生データ

    アドバタイズパケットの生データ

**Details** の表は、アドバタイズデータパケットとスキャンレスポンスデータパケットに含まれる、すべてのアドバタイズデータ構造をまとめたものです。

.. list-table::
    :align: center
    :widths: 30 10 10 30 20
    :header-rows: 1

    *   -   名前
        -   長さ
        -   タイプ
        -   Raw Data
        -   解決された情報
    *   -   Flags
        -   2 バイト
        -   `0x01`
        -   `0x06`
        -   ジェネラルディスカバラブル、BR/EDR 非対応
    *   -   Complete Local Device Name
        -   14 バイト
        -   `0x09`
        -   `0x4E696D424C455F426561636F6E`
        -   NimBLE_Beacon
    *   -   TX Power Level
        -   2 バイト
        -   `0x0A`
        -   `0x09`
        -   9 dBm
    *   -   Appearance
        -   3 バイト
        -   `0x19`
        -   `0x0002`
        -   Generic Tag（汎用カテゴリ）
    *   -   LE Role
        -   2 バイト
        -   `0x1C`
        -   `0x00`
        -   ペリフェラルロールのみ対応
    *   -   LE Bluetooth Device Address
        -   8 バイト
        -   `0x1B`
        -   `0x46F506BDF5F000`
        -   `F0:F5:BD:06:F5:46`
    *   -   URI
        -   17 バイト
        -   `0x24`
        -   `0x172F2F6573707265737369662E636F6D`
        -   `https://espressif.com`

最初の 5 つのアドバタイズデータ構造の合計長は 28 バイトで、アドバタイズデータパケットに残る空きは 3 バイトだけです。これでは最後の 2 つのデータ構造を収められません。そのため、最後の 2 つのアドバタイズデータ構造は、スキャンレスポンスデータパケットに置く必要があります。

Device Appearance の Raw Data は `0x0002` ですが、コードでは Generic Tag の定義は `0x0200` です。また、デバイスアドレスの Raw Data は、最後のバイト（`0x00`）を除いて、並びが完全に逆に見えます。これは、Bluetooth LE の無線パケットがリトルエンディアンの送信順に従い、下位バイトを先頭に置くためです。

また、**nRF Connect for Mobile** アプリには、このデバイスへ接続するための **CONNECT** ボタンがありません。ビーコンデバイスは本質的にノンコネクタブルなので、これは想定どおりです。ここからコードの詳細に入り、このようなビーコンデバイスがどのように実装されているかを見ましょう。


コードの説明
------------


プロジェクト構成の概要
^^^^^^^^^^^^^^^^^^^^^^

.. _nimble_beacon_project_structure:

:example:`NimBLE_Beacon <bluetooth/ble_get_started/nimble/NimBLE_Beacon>` のルートディレクトリは、おおよそ次の部分に分かれます。

- `README*.md`
    - プロジェクトのドキュメント
- `sdkconfig.defaults*`
    - チップごとの開発ボード向けデフォルト設定
- `CMakeLists.txt`
    - ESP-IDF のビルド環境を取り込むために使います
- `main`
    - ソースコード、ヘッダーファイル、ビルド設定を含むメインのプロジェクトフォルダ


プログラムの動作の概要
^^^^^^^^^^^^^^^^^^^^^^

.. _nimble_beacon_program_behavior:

コードの詳細に入る前に、プログラムの動作を大づかみに把握しましょう。

まず、プログラムで使う各モジュールを初期化します。主なものは NVS Flash、NimBLE ホストスタック、GAP サービスです。

NimBLE ホストスタックが Bluetooth コントローラーと同期したあと、使える Bluetooth アドレスがあることを確認し、アンダイレクテッド、ノンコネクタブル、かつスキャナブルなアドバタイズを開始します。

デバイスは、再起動するまでアドバタイズモードを続けます。


エントリ関数
^^^^^^^^^^^^

.. _nimble_beacon_entry_point:

他のプロジェクトと同様に、アプリケーションのエントリ関数は `main/main.c` ファイルの `app_main` 関数です。通常、この関数で各モジュールを初期化します。このサンプルでは、主に次のことを行います。

1. NVS Flash と NimBLE ホストスタックを初期化します
2. GAP サービスを初期化します
3. NimBLE ホストスタック用の FreeRTOS タスクを開始します

{IDF_TARGET_NAME} の Bluetooth スタックは、関連する設定を NVS Flash に保存します。そのため、Bluetooth スタックを初期化する前に、`nvs_flash_init` API を呼び出して NVS Flash を初期化する必要があります。場合によっては、初期化の前に `nvs_flash_erase` API を呼び出して NVS Flash を消去する必要があります。

.. code-block:: C

    void app_main(void) {
        ...

        /* NVS flash initialization */
        ret = nvs_flash_init();
        if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
            ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
            ESP_ERROR_CHECK(nvs_flash_erase());
            ret = nvs_flash_init();
        }
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "failed to initialize nvs flash, error code: %d ", ret);
            return;
        }

        ...
    }

次に、`nimble_port_init` API を呼び出して、NimBLE ホストスタックを初期化できます。

.. code-block:: C

    void app_main(void) {
        ...

        /* NimBLE host stack initialization */
        ret = nimble_port_init();
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "failed to initialize nimble stack, error code: %d ",
                    ret);
            return;
        }

        ...
    }

その後、`gap.c` ファイルで定義された `gap_init` 関数を呼び出し、GAP サービスを初期化して、デバイス名とアピアランスを設定します。

.. code-block:: C

    void app_main(void) {
        ...

        /* GAP service initialization */
        rc = gap_init();
        if (rc != 0) {
            ESP_LOGE(TAG, "failed to initialize GAP service, error code: %d", rc);
            return;
        }

        ...
    }

次に、NimBLE ホストスタックを設定します。主に、スタックがリセットされたときと同期が完了したときのコールバックを含む、いくつかのコールバック関数を設定し、その設定を保存します。

.. code-block:: C

    static void nimble_host_config_init(void) {
        /* Set host callbacks */
        ble_hs_cfg.reset_cb = on_stack_reset;
        ble_hs_cfg.sync_cb = on_stack_sync;
        ble_hs_cfg.store_status_cb = ble_store_util_status_rr;

        /* Store host configuration */
        ble_store_config_init();
    }

    void app_main(void) {
        ...

        /* NimBLE host configuration initialization */
        nimble_host_config_init();

        ...
    }

最後に、NimBLE ホストスタック用の FreeRTOS スレッドを開始します。

.. code-block:: C

    static void nimble_host_task(void *param) {
        /* Task entry log */
        ESP_LOGI(TAG, "nimble host task has been started!");

        /* This function won't return until nimble_port_stop() is executed */
        nimble_port_run();

        /* Clean up at exit */
        vTaskDelete(NULL);
    }

    void app_main(void) {
        ...

        /* Start NimBLE host task thread and return */
        xTaskCreate(nimble_host_task, "NimBLE Host", 4*1024, NULL, 5, NULL);

        ...
    }


アドバタイズの開始
^^^^^^^^^^^^^^^^^^

.. _nimble_beacon_start_advertising:

NimBLE ホストスタックでアプリケーションを開発するときのプログラミングモデルは、イベント駆動です。

たとえば、NimBLE ホストスタックが Bluetooth コントローラーと同期すると、同期完了イベントが発生し、`ble_hs_cfg.sync_cb` 関数が呼び出されます。コールバック関数を設定するとき、関数ポインタを `on_stack_sync` 関数へ向けます。同期完了時に実際に呼ばれるのは、この関数です。

`on_stack_sync` 関数では、`adv_init` 関数を呼び出してアドバタイズ処理を初期化します。`adv_init` では、まず `ble_hs_util_ensure_addr` API を呼び出し、使える Bluetooth アドレスがあることを確認します。次に `ble_hs_id_infer_auto` API を呼び出し、最適な Bluetooth アドレスタイプを取得します。

.. code-block:: C

    static void on_stack_sync(void) {
        /* On stack sync, do advertising initialization */
        adv_init();
    }

    void adv_init(void) {
        ...

        /* Make sure we have proper BT identity address set */
        rc = ble_hs_util_ensure_addr(0);
        if (rc != 0) {
            ESP_LOGE(TAG, "device does not have any available bt address!");
            return;
        }

        /* Figure out BT address to use while advertising */
        rc = ble_hs_id_infer_auto(0, &own_addr_type);
        if (rc != 0) {
            ESP_LOGE(TAG, "failed to infer address type, error code: %d", rc);
            return;
        }

        ...
    }

次に、NimBLE スタックのメモリ空間から Bluetooth アドレスのデータをローカルの `addr_val` 配列へコピーし、その後の利用に備えます。

.. code-block:: C

    void adv_init(void) {
        ...

        /* Copy device address to addr_val */
        rc = ble_hs_id_copy_addr(own_addr_type, addr_val, NULL);
        if (rc != 0) {
            ESP_LOGE(TAG, "failed to copy device address, error code: %d", rc);
            return;
        }
        format_addr(addr_str, addr_val);
        ESP_LOGI(TAG, "device address: %s", addr_str);

        ...
    }

最後に、`start_advertising` 関数を呼び出してアドバタイズを開始します。`start_advertising` 関数の中では、まずアドバタイズフラグ、完全なデバイス名、送信電力レベル、デバイスのアピアランス、LE ロールを含むアドバタイズデータ構造を、次のようにアドバタイズパケットへ入れます。

.. code-block:: C

    static void start_advertising(void) {
        /* Local variables */
        int rc = 0;
        const char *name;
        struct ble_hs_adv_fields adv_fields = {0};

        ...

        /* Set advertising flags */
        adv_fields.flags = BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP;

        /* Set device name */
        name = ble_svc_gap_device_name();
        adv_fields.name = (uint8_t *)name;
        adv_fields.name_len = strlen(name);
        adv_fields.name_is_complete = 1;

        /* Set device tx power */
        adv_fields.tx_pwr_lvl = BLE_HS_ADV_TX_PWR_LVL_AUTO;
        adv_fields.tx_pwr_lvl_is_present = 1;

        /* Set device appearance */
        adv_fields.appearance = BLE_GAP_APPEARANCE_GENERIC_TAG;
        adv_fields.appearance_is_present = 1;

        /* Set device LE role */
        adv_fields.le_role = BLE_GAP_LE_ROLE_PERIPHERAL;
        adv_fields.le_role_is_present = 1;

        /* Set advertiement fields */
        rc = ble_gap_adv_set_fields(&adv_fields);
        if (rc != 0) {
            ESP_LOGE(TAG, "failed to set advertising data, error code: %d", rc);
            return;
        }

        ...
    }

`ble_hs_adv_fields` 構造体には、よく使うアドバタイズデータのタイプがあらかじめ定義されています。データの設定が終わったら、対応する `is_present` フィールドを 1 にするか、対応する長さフィールド（len）に 0 以外の値を代入すると、そのアドバタイズデータ構造を有効にできます。たとえば上のコードでは、`adv_fields.tx_pwr_lvl = BLE_HS_ADV_TX_PWR_LVL_AUTO;` でデバイスの送信電力を設定し、`adv_fields.tx_pwr_lvl_is_present = 1;` でそのアドバタイズデータ構造を有効にしています。送信電力だけを設定して、対応する `is_present` フィールドを設定しないと、そのアドバタイズデータ構造は無効になります。同様に、`adv_fields.name = (uint8_t *)name;` でデバイス名を設定し、`adv_fields.name_len = strlen(name);` で名前の長さを設定すると、デバイス名がアドバタイズデータ構造としてアドバタイズパケットに追加されます。デバイス名だけを設定して長さを指定しない場合も、そのアドバタイズデータ構造は無効になります。

最後に、`ble_gap_adv_set_fields` API を呼び出し、アドバタイズパケット内のアドバタイズデータ構造の設定を確定します。

同じ方法で、デバイスアドレスと URI を、次のようにスキャンレスポンスパケットへ入れられます。

.. code-block:: C

    static void start_advertising(void) {
        ...

        struct ble_hs_adv_fields rsp_fields = {0};

        ...

        /* Set device address */
        rsp_fields.device_addr = addr_val;
        rsp_fields.device_addr_type = own_addr_type;
        rsp_fields.device_addr_is_present = 1;

        /* Set URI */
        rsp_fields.uri = esp_uri;
        rsp_fields.uri_len = sizeof(esp_uri);

        /* Set scan response fields */
        rc = ble_gap_adv_rsp_set_fields(&rsp_fields);
        if (rc != 0) {
            ESP_LOGE(TAG, "failed to set scan response data, error code: %d", rc);
            return;
        }

        ...
    }

最後に、アドバタイズパラメータを設定し、`ble_gap_adv_start` API を呼び出してアドバタイズを開始します。

.. code-block:: C

    static void start_advertising(void) {
        ...

        struct ble_gap_adv_params adv_params = {0};

        ...

        /* Set non-connectable and general discoverable mode to be a beacon */
        adv_params.conn_mode = BLE_GAP_CONN_MODE_NON;
        adv_params.disc_mode = BLE_GAP_DISC_MODE_GEN;

        /* Start advertising */
        rc = ble_gap_adv_start(own_addr_type, NULL, BLE_HS_FOREVER, &adv_params,
                            NULL, NULL);
        if (rc != 0) {
            ESP_LOGE(TAG, "failed to start advertising, error code: %d", rc);
            return;
        }
        ESP_LOGI(TAG, "advertising started!");
    }


まとめ
------

このチュートリアルでは、アドバタイズとスキャンの基本概念を学び、:example:`NimBLE_Beacon <bluetooth/ble_get_started/nimble/NimBLE_Beacon>` サンプルを通して、NimBLE ホストスタックで Bluetooth LE のビーコンデバイスを作る方法を身につけました。

サンプル内のデータを変更し、**nRF Connect for Mobile** アプリでの変化を観察してみてください。たとえば、`adv_fields` や `rsp_fields` 構造体を変更して、入れるアドバタイズデータ構造を変えたり、アドバタイズパケットとスキャンレスポンスパケットの間でアドバタイズデータ構造を入れ替えたりできます。ただし、アドバタイズパケットとスキャンレスポンスパケットのどちらも、アドバタイズデータの最大サイズは 31 バイトです。アドバタイズデータ構造のサイズがこの上限を超えると、`ble_gap_adv_start` API の呼び出しは失敗します。
