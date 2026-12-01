セキュリティとローミング
========================

:link_to_translation:`en:[English]`


サポートされる Wi-Fi セキュリティモード
---------------------------------------

{IDF_TARGET_NAME} は次の Wi-Fi セキュリティモードをサポートしています。詳細な構成と使用方法については、英語版の `Wi-Fi セキュリティ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-security.html>`_ を参照してください。

- Open
- WEP
- WPA-Personal
- WPA2-Personal
- WPA3-Personal
- Wi-Fi Enterprise


Wi-Fi Easy Connect™ (DPP)
--------------------------

Wi-Fi Easy Connect\ :sup:`TM` （Device Provisioning Protocol）は、Wi-Fi デバイスを構成するための安全で標準化されたプロビジョニングプロトコルです。詳しくは、英語版の `esp_dpp <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_dpp.html>`_ を参照してください。


WPS Enrollee
------------

{IDF_TARGET_NAME} は、Wi-Fi モード :cpp:enumerator:`WIFI_MODE_STA` または :cpp:enumerator:`WIFI_MODE_APSTA` で WPS enrollee 機能をサポートします。現在、{IDF_TARGET_NAME} がサポートする WPS enrollee タイプは PBC と PIN です。


Wireless Network Management
---------------------------

Wireless Network Management により、クライアントデバイスは RF 環境に関連する情報を含むネットワークトポロジに関する情報を交換できます。これにより各クライアントがネットワークを認識し、無線ネットワーク全体の性能向上を促進します。これは 802.11v 仕様の一部です。また、クライアントが Network assisted Roaming をサポートできるようにします。

- Network assisted Roaming: WLAN が関連付けられたクライアントへメッセージを送り、クライアントがより良いリンクメトリクスを持つ AP と関連付けられるようにします。ロードバランシングと、接続状態の悪いクライアントの誘導の両方に有用です。

現在の 802.11v 実装では、BSS transition management フレームのサポートを含みます。

Radio Resource Measurement
--------------------------

Radio Resource Measurement（802.11k）は、ネットワーク内でのトラフィック分配方法を改善することを目的としています。WLAN では通常、各デバイスは最も強い信号を提供する AP に接続します。加入者の数と地理的分布によっては、ある AP に過剰な需要が集中し他が過小利用されることがあり、ネットワーク全体の性能低下につながります。802.11k に準拠したネットワークでは、最も強い AP が満杯の場合、より低利用の AP へ移動できます。信号は弱くても、ネットワークリソースをより効率的に使うため全体のスループットは大きくなります。

現在の 802.11k 実装では、beacon measurement report、link measurement report、neighbor request のサポートを含みます。

これらの API のセットアップと使用については、ESP-IDF サンプル :idf_file:`examples/wifi/roaming/README.md` を参照してください。サンプルコードは API の使い方の例示のみであり、アプリケーションは必要に応じて独自のアルゴリズムとケースを定義すべきです。

Fast BSS Transition
-------------------

Fast BSS transition（802.11r FT）は、移動中の無線デバイスが連続的な接続を保ち、ある Basic Service Set（BSS。ベースステーション、すなわち AP とも呼ばれます）から別の BSS へ、**802.11i の 4 ウェイハンドシェイクを避けて**、高速かつ安全に、ほぼシームレスに切り替えるための標準です。802.11r は、セキュリティ鍵ネゴシエーションプロトコルを再定義し、鍵ネゴシエーションと無線リソース要求を並行して行えるようにします。サーバーから導出された鍵が無線ネットワークにキャッシュされ、妥当な数の将来の接続がキャッシュ鍵に基づいて確立でき、802.1X プロセスを回避できます。


{IDF_TARGET_NAME} ステーションは、WPA2-PSK、WPA2-Enterprise（FT-EAP）、WPA3 SAE-EXT（FT-SAE-EXT）ネットワーク向けの FT をサポートします。{IDF_TARGET_NAME} ステーションは FT over the air プロトコルのみをサポートすることに留意してください。

Enable 802.11R (Fast Transition) Support （``CONFIG_ESP_WIFI_11R_SUPPORT``）の構成オプションと、:cpp:type:`wifi_sta_config_t` の構成パラメータ :cpp:type:`ft_enabled` により、ステーションの 802.11r サポートを有効にできます。詳細は ESP-IDF サンプル :idf_file:`examples/wifi/roaming/README.md` を参照してください。

.. only:: SOC_WIFI_FTM_SUPPORT

    Wi-Fi Location
    --------------

    Wi-Fi Location は、AP を超えたデバイス位置データの精度を向上させ、ジオフェンシング、ネットワーク管理、ナビゲーションなどの新しいアプリケーションとサービスの作成を可能にします。AP に対するデバイス位置を決定するプロトコルの一つに Fine Timing Measurement があり、Wi-Fi フレームの往復時間（Time-of-Flight）を計算します。

    Fine Timing Measurement (FTM)
    +++++++++++++++++++++++++++++

    FTM は Wi-Fi Round Trip Time（Wi-Fi RTT）、すなわち Wi-Fi 信号がデバイス間を往復する時間を測定するために使用されます。Wi-Fi RTT を用いると、``RTT * c / 2`` （c は光速）の単純な式でデバイス間距離を算出できます。

    FTM は、デバイス間で送受信されるフレームの到着時または出発時に Wi-Fi インターフェースハードウェアが付与するタイムスタンプを使用します。FTM Initiator（多くはステーションデバイス）と呼ばれる一方のエンティティが FTM Responder（ステーションまたは AP）を発見し、FTM 手順の開始をネゴシエーションします。手順はバーストで送られる複数の Action フレームとその ACK を用いてタイムスタンプデータを収集します。FTM Initiator は最終的にデータを集約し、平均 Round-Trip-Time を計算します。

    {IDF_TARGET_NAME} は次の構成で FTM をサポートします。

    - ステーションモードで {IDF_TARGET_NAME} を FTM Initiator として使用。
    - AP モードで {IDF_TARGET_NAME} を FTM Responder として使用。

.. only:: esp32c6

   {IDF_TARGET_NAME} の ECO1 以前のバージョンは FTM Initiator モードをサポートしません。

.. attention::

    RTT を用いた距離測定は正確ではなく、RF 干渉、マルチパス、アンテナの向き、キャリブレーション不足などが誤差を大きくします。より良い結果のため、ステーションと AP として ESP32 チップシリーズの 2 台間で FTM を実行することを推奨します。

    FTM のセットアップと実行手順については、ESP-IDF サンプル :idf_file:`examples/wifi/ftm/README.md` を参照してください。
