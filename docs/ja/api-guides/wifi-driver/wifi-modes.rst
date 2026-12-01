Wi-Fi モード
=============

:link_to_translation:`en:[English]`

.. _wifi-ap-general-scenario:

{IDF_TARGET_NAME} Wi-Fi AP 一般的なシナリオ
--------------------------------------------

以下は AP モードにおける小さなシナリオを含む「大きなシナリオ」です。

 .. seqdiag::
    :caption: AP モードにおける Wi-Fi イベントシナリオの例
    :align: center

    seqdiag sample-scenarios-soft-ap-mode {
        activation = none;
        node_width = 80;
        node_height = 60;
        edge_length = 140;
        span_height = 5;
        default_shape = roundedbox;
        default_fontsize = 12;

        MAIN_TASK  [label = "Main\ntask"];
        APP_TASK   [label = "App\ntask"];
        EVENT_TASK [label = "Event\ntask"];
        LwIP_TASK  [label = "LwIP\ntask"];
        WIFI_TASK  [label = "Wi-Fi\ntask"];

        === 1. 初期化フェーズ ===
        MAIN_TASK  ->  LwIP_TASK   [label="1.1> LwIP の作成 / 初期化"];
        MAIN_TASK  ->  EVENT_TASK  [label="1.2> イベントの作成 / 初期化"];
        MAIN_TASK  ->  WIFI_TASK   [label="1.3> Wi-Fi の作成 / 初期化"];
        MAIN_TASK  ->  APP_TASK    [label="1.4> アプリタスクの作成"];
        === 2. 構成フェーズ ===
        MAIN_TASK  ->  WIFI_TASK   [label="2> Wi-Fi の構成"];
        === 3. 開始フェーズ ===
        MAIN_TASK  ->  WIFI_TASK   [label="3.1> Wi-Fi の開始"];
        EVENT_TASK <-  WIFI_TASK   [label="3.2> WIFI_EVENT_AP_START"];
        APP_TASK   <-  EVENT_TASK  [label="3.3> WIFI_EVENT_AP_START"];
        === 4. 接続フェーズ ===
        EVENT_TASK <-  WIFI_TASK   [label="4.1> WIFI_EVENT_AP_STACONNECTED"];
        APP_TASK   <- EVENT_TASK   [label="4.2> WIFI_EVENT_AP_STACONNECTED"];
        === 5. 切断フェーズ ===
        EVENT_TASK <-  WIFI_TASK   [label="5.1> WIFI_EVENT_AP_STADISCONNECTED"];
        APP_TASK   <-  EVENT_TASK  [label="5.2> WIFI_EVENT_AP_STADISCONNECTED"];
        APP_TASK   ->  APP_TASK    [label="5.3> 切断処理"];
        === 6. 終了フェーズ ===
        APP_TASK   ->  WIFI_TASK   [label="6.1> Wi-Fi の切断"];
        APP_TASK   ->  WIFI_TASK   [label="6.2> Wi-Fi の停止"];
        APP_TASK   ->  WIFI_TASK   [label="6.3> Wi-Fi の終了"];
    }


Wi-Fi スニファーモード
----------------------

Wi-Fi スニファーモードは :cpp:func:`esp_wifi_set_promiscuous` によって有効にできます。スニファーモードが有効な場合、次のパケットをアプリケーションへ **ダンプできます**。

 - 802.11 管理フレーム。
 - 802.11 データフレーム。MPDU、AMPDU、AMSDU を含みます。
 - 802.11 MIMO フレーム。MIMO フレームについては、スニファーはフレーム長のみをダンプします。
 - 802.11 制御フレーム。
 - 802.11 CRC エラーフレーム。

次のパケットはアプリケーションへ **ダンプされません**。

 - その他の 802.11 エラーフレーム。

スニファーが **ダンプできる** フレームについて、アプリケーションは :cpp:func:`esp_wifi_set_promiscuous_filter()` および :cpp:func:`esp_wifi_set_promiscuous_ctrl_filter()` を用いて、どの種類のパケットをアプリケーションへフィルタするかを追加で決定できます。既定では、すべての 802.11 データフレームと管理フレームがアプリケーションへフィルタされます。802.11 制御フレームをフィルタしたい場合は、:cpp:func:`esp_wifi_set_promiscuous_filter()` の filter パラメータに ``WIFI_PROMIS_FILTER_MASK_CTRL`` 型を含める必要があります。制御フレームをさらに区別したい場合は、:cpp:func:`esp_wifi_set_promiscuous_ctrl_filter()` を呼び出してください。

Wi-Fi スニファーモードは、:cpp:enumerator:`WIFI_MODE_NULL`、:cpp:enumerator:`WIFI_MODE_STA`、:cpp:enumerator:`WIFI_MODE_AP`、または :cpp:enumerator:`WIFI_MODE_APSTA` のいずれかの Wi-Fi モードで有効にできます。つまり、ステーションが AP に接続しているとき、または AP が Wi-Fi 接続を持っているときに、スニファーモードはアクティブになります。スニファーはステーションまたは AP の Wi-Fi 接続のスループットに **大きな影響** を与えることに留意してください。一般に、ステーション / AP の Wi-Fi 接続で大量のトラフィックが発生していない場合にのみ、スニファーを有効にすべきです。

スニファーについてもう一つ留意すべき点は、コールバック :cpp:type:`wifi_promiscuous_cb_t` です。コールバックは Wi-Fi ドライバータスク内で直接呼び出されるため、アプリケーションがフィルタされた各パケットについて多くの処理を行う場合は、コールバック内でイベントをアプリケーションタスクへポストし、実際の処理をアプリケーションタスクへ先送りすることを推奨します。


.. only:: SOC_WIFI_NAN_SUPPORT

    Wi-Fi Aware\ :sup:`TM` (NAN)
    ----------------------------

    Wi-Fi Aware\ :sup:`TM`、すなわち NAN（Neighbor Awareness Networking）は、Wi-Fi デバイスが近傍のサービスを発見できるようにするプロトコルです。NAN はデバイス間の直接通信を用い、インターネット接続や AP 接続を必要としません。

    近傍の複数の NAN デバイスは NAN クラスタを形成し、相互に通信できます。クラスタ内の NAN デバイスはクロックを同期し、チャネル 6 で定期的に相互にリッスンします。デバイスはサービスディスカバリプロトコルを用いて、NAN クラスタ内でサービスを広告（Publish）したり検索（Subscribe）したりできます。サービスのマッチングはサービス名と、任意のマッチングフィルタによって行われます。サブスクライバがパブリッシャとマッチしたら、メッセージ（Follow-up）を送信するか、パブリッシャとのデータパス（NDP）を確立できます。NDP のセットアップ後、両デバイスは IPv6 アドレスを取得し、通信に利用できます。

    既定では NAN データパスは暗号化されません。NAN Security（暗号化 NDP）は、パスフレーズ / PMK ベース（NCS-SK-128）またはペアリングベース（NCS-PK-PASN-128）の資格情報を用いて、サービスごとに有効にできます。詳細は、英語版の `Wi-Fi セキュリティ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-security.html>`_ を参照してください。

    .. note::

        パスフレーズまたは PMK に基づく NAN Security（``WIFI_NAN_CSID_NCS_SK_128``）はスタンドアロン ESP-IDF で利用でき、:ref:`CONFIG_ESP_WIFI_NAN_SECURITY` が必要です。

        NAN ペアリング（``WIFI_NAN_CSID_NCS_PK_PASN_128``）には、:ref:`CONFIG_ESP_WIFI_NAN_PAIRING` と **Wi-Fi Aware** 外部コンポーネントが必要です。これはスタンドアロン ESP-IDF に **同梱されていません**。プロジェクトの ``idf_component.yml`` に次のように記載し、`ESP Component Registry <https://components.espressif.com/components/espressif/wifi_aware/>`__ から追加してください。

        .. code-block:: yaml

            dependencies:
              espressif/wifi_aware: "*"

    NAN はスタンドアロンモードで動作します。STA または AP インターフェースとの共存はサポートされません。NAN は Discovery および Datapath 用に STA や AP とは別のインターフェースを使用します。

    NAN パブリッシャとサブスクライバのセットアップについては、ESP-IDF サンプル :idf_file:`examples/wifi/wifi_aware/nan_publisher/README.md` および :idf_file:`examples/wifi/wifi_aware/nan_subscriber/README.md` を参照してください。


    Unsynchronized Service Discovery (USD)
    --------------------------------------

    Unsynchronized Service Discovery（USD）は、デバイス間の同期を必要とせず、RF 環境に新たに入ってきたデバイスで公開されたサービスを、他のデバイスが発見するためのメカニズムです。

    USD は、Publish および Follow-up メッセージの SDEA にある Service Info フィールドを用いて、サービス固有の情報を伝えます。

    NAN-USD パブリッシャとサブスクライバのセットアップについては、ESP-IDF サンプル :idf_file:`examples/wifi/wifi_aware/usd_publisher/README.md` および :idf_file:`examples/wifi/wifi_aware/usd_subscriber/README.md` を参照してください。
