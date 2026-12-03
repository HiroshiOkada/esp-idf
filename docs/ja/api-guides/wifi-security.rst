Wi-Fi セキュリティ
==================

:link_to_translation:`en:[English]`

{IDF_TARGET_NAME} の Wi-Fi セキュリティ機能
-------------------------------------------

- 保護マネジメントフレーム（PMF）のサポート
- WPA3-Personal のサポート
- Opportunistic Wireless Encryption（OWE）のサポート

従来のセキュリティ方式（WEP/WPA-TKIP/WPA2-CCMP）に加え、{IDF_TARGET_NAME} Wi-Fi は Protected Management Frames（PMF）、Wi-Fi Protected Access 3、Opportunistic Wireless Encryption に基づく Enhanced Open™ など最新プロトコルをサポートします。WPA3 はプライバシーと従来モードへの既知攻撃への耐性を高めます。Enhanced Open™ は認証なしのオープン（公共）無線ネットワークに接続するユーザーのセキュリティとプライバシーを高めます。

.. _Protected Management Frames (PMF):

保護マネジメントフレーム（PMF）
---------------------------------

概要
++++++++++++

Wi-Fi では、ビーコン、プローブ、認証／解除認証、関連付け／関連付け解除などのマネジメントフレームが非 AP ステーションによって AP のスキャンと接続に使われます。データフレームと異なり、これらは暗号化されずに送信されます。

攻撃者は盗聴とパケット注入で、適切なタイミングに偽の認証／解除認証や関連付け／関連付け解除フレームを送り、サービス拒否（DoS）や中間者攻撃などを仕掛けられます。

PMF はユニキャストマネジメントフレームの暗号化とブロードキャストマネジメントフレームの整合性チェックにより、解除認証、関連付け解除、ロバストマネジメントフレームなどを保護します。また、偽の関連付け／認証フレームで既に接続済みクライアントを切断しない Secure Association（SA）ティアダウン機構も提供します。

ステーション側と AP 側の両方で PMF 設定モードは 3 種類あります。

 - PMF オプション
 - PMF 必須
 - PMF 無効

API と使い方
++++++++++++

{IDF_TARGET_NAME} はステーションと SoftAP の両モードで PMF をサポートします。どちらも既定は PMF オプションです。さらに高いセキュリティには、:cpp:func:`esp_wifi_set_config` API 使用時に ``pmf_cfg`` の ``required`` フラグを設定して PMF 必須を有効にできます。PMF 対応デバイスにのみ接続し、それ以外は拒否します。PMF オプションは :cpp:func:`esp_wifi_disable_pmf_config` API で無効化できます。WPA3 または WPA2/WPA3 混合モードで SoftAP を起動している場合、PMF を無効化しようとするとエラーになります。

.. attention::

    ``pmf_cfg`` の ``capable`` フラグは非推奨で、内部では常に ``true`` に設定されます。可能な限り PMF の追加セキュリティ利益を得るためです。

Wi-Fi Enterprise
---------------------------------

概要
++++++++++++++

Wi-Fi Enterprise はエンタープライズ無線ネットワーク向けの安全な認証機構を提供します。IEEE 802.1X に基づき、アクセスポイント（AP）に接続する前に RADIUS サーバーでネットワークユーザーを認証します。使う拡張認証プロトコル（EAP）方式により、ユーザー資格情報（ユーザー名とパスワード）、デジタル証明書、またはその両方に依存します。

{IDF_TARGET_NAME} がステーションとして Enterprise AP に接続する際、認証要求を開始します。AP は設定された RADIUS サーバーへ要求を転送し、選択した EAP 方式と設定パラメータに基づきステーションを検証します。

.. note::

  {IDF_TARGET_NAME} はステーションモードでのみ Wi-Fi Enterprise をサポートします。

WPA2-Enterprise と WPA3-Enterprise
++++++++++++++++++++++++++++++++++++++

{IDF_TARGET_NAME} は **WPA2-Enterprise** と **WPA3-Enterprise** の両方をサポートします。

**WPA2-Enterprise** は 802.1X/EAP で認証し、安全な資格情報または証明書に依存します。安全な接続のため AP とステーションは適切な暗号スイートを交渉・合意します。{IDF_TARGET_NAME} は次をサポートします。

- 802.1X/EAP（WPA）AKM 方式
- AES-CCM 暗号スイート
- ``USE_MBEDTLS_CRYPTO`` フラグ有効時に mbedtls がサポートする追加暗号スイート

**WPA3-Enterprise** は PMF 必須と、すべての WPA3 接続でのサーバー証明書検証必須により WPA2-Enterprise を強化します。

WPA3-Enterprise には **192 ビット最小強度のセキュリティプロトコル** （「Suite B」）を使う追加のセキュアモードもあります。暗号強度の一貫したベースラインを保証します。

- WPA3-Enterprise 192 ビットモードは :c:macro:`SOC_WIFI_GCMP_SUPPORT` を持つモジュールでのみサポートされます。
- WPA3-Enterprise 192 ビットモードを有効にするには、Suite B 192 ビット対応（``CONFIG_ESP_WIFI_SUITE_B_192``）を設定してください。

サポートされる EAP 方式
+++++++++++++++++++++++++

{IDF_TARGET_NAME} は Enterprise 認証向けに複数の EAP 方式をサポートします。方式により SSID、Identity、ユーザー名／パスワード、CA 証明書、クライアント証明書の組み合わせが異なります。

サポートされる EAP 方式は次のとおりです。

- **EAP-TLS**

  証明書ベースで SSID と EAP identity が必要です。クライアント証明書で認証します。

- **PEAP**

  保護 EAP 方式でユーザー名とパスワードが必要です。トンネル内のフェーズ 2 は EAP-MSCHAPv2（``ESP_EAP_PHASE2_MSCHAPV2``）または EAP-GTC（``ESP_EAP_PHASE2_GTC``）です。EAP-GTC は ``esp_eap_client_set_password()`` で設定した静的パスワードを送り、トークンや OTP の入力は促しません。

- **EAP-TTLS**

  資格情報ベース方式です。サーバー認証は必須で、ユーザー認証はフェーズ 2 方式により任意です。通常ユーザー名とパスワードが必要です。サポートされるフェーズ 2 方式は次のとおりです。

  - PAP: Password Authentication Protocol
  - CHAP: Challenge Handshake Authentication Protocol
  - MSCHAP
  - MSCHAP-V2
  - EAP-GTC: Generic Token Card（トンネル内）。ESP-IDF は ``esp_eap_client_set_password()`` の静的パスワードを送信します

- **EAP-FAST**

  Protected Access Credentials（PAC）に基づく認証方式で identity とパスワードが必要です。EAP-FAST を使うには ESP WiFi mbedTLS TLS クライアント（``CONFIG_ESP_WIFI_MBEDTLS_TLS_CLIENT``）を **無効** にする必要があります。

``esp_eap_client_set_phase2_method()`` は EAP-PEAP と EAP-TTLS のフェーズ 2 方式を選択します。

例
++++++++++

- :example:`wifi/wifi_eap_fast`

  EAP-FAST で {IDF_TARGET_NAME} を AP に接続する方法を示します。CA 証明書のインストール、資格情報設定、Enterprise モードの有効化、AP への接続を含みます。

- :example:`wifi/wifi_enterprise`

  EAP-TLS、EAP-PEAP、EAP-TTLS で {IDF_TARGET_NAME} を接続する方法を示します。OpenSSL で証明書を生成しサンプルを実行する詳細は :example_file:`wifi/wifi_enterprise/README.md` を参照してください。


WPA3-Personal
-------------

概要
++++++++++++

Wi-Fi Protected Access-3（WPA3）は Wi-Fi アクセスセキュリティの強化セットで、現行 WPA2 標準に取って代わることを意図しています。攻撃タイプへの耐性を大きく高める新機能を含みます。WPA2-Personal に対する改善点は次のとおりです。

  - WPA3 は Simultaneous Authentication of Equals（SAE）を使います。これは Diffie-Hellman 鍵交換に基づくパスワード認証鍵合意方式です。WPA2 と異なり、オフライン辞書攻撃（4-way ハンドシェイクをキャプチャし追加のネットワーク操作なしに共有パスワードを推測する攻撃）に耐性があります。
  - MIC 鍵回収攻撃など単純な攻撃に弱い TKIP など古いプロトコルを禁止します。
  - Disassoc や Deauth を含むユニキャストおよびマルチキャストのロバストマネジメントフレームを保護する PMF を必須とします。攻撃者は偽の Assoc を AP へ、Deauth/Disassoc をステーションへ送って確立済み WPA3 セッションを妨害できません。
  - 前方秘匿性を提供し、データ送信後にパスワードが漏れてもキャプチャデータは復号できません。

{IDF_TARGET_NAME} ステーションは次の Wi-Fi CERTIFIED WPA3™ 追加機能もサポートします。

 - **Transition Disable** : WPA3 は、ネットワーク内の一部 AP が最強セキュリティモードをサポートしない場合でも接続できるようクライアント向けトランジションモードを定義します。クライアント実装は通常、プロファイルを既定でトランジションモードに設定しますが、アクティブダウングレード攻撃（攻撃者が弱いモードを使わせ脆弱性を突く）の対象になり得ます。WPA3 は Transition Disable で、ネットワークが高セキュリティモードを完全サポートしていると示した後、クライアントがトランジションモードから「のみ」モードへ移行できるようにしてこの攻撃を緩和します。{IDF_TARGET_NAME} ステーションでは :cpp:type:`wifi_sta_config_t` の :cpp:type:`transition_disable` を有効にしてください。

 - **SAE PUBLIC-KEY（PK）** : 小規模公共ネットワークではパスワードが複数ユーザーで共有されるため、攻撃者がパスワードを知り Evil Twin 攻撃を仕掛けやすいことがあります。SAE-PK 拡張で防ぎます。SAE-PK 認証交換は通常の SAE と非常に似ており、AP からクライアントへ送るデジタル署名が追加されます。クライアントはパスワードフィンガープリントに基づき AP が主張する公開鍵を検証し、公開鍵で署名を検証します。攻撃者がパスワードを知っていても有効な署名を生成する秘密鍵は持たないため、クライアントは Evil Twin から保護されます。{IDF_TARGET_NAME} ステーションで SAE PK を有効にするには SAE 公開鍵（``CONFIG_ESP_WIFI_ENABLE_SAE_PK``）と :cpp:type:`wifi_sta_config_t` の :cpp:type:`sae_pk_mode` を設定してください。

 - **SAE PWE 方式**: {IDF_TARGET_NAME} ステーションと SoftAP は SAE Password Element 導出方式 `Hunting And Pecking` と `Hash to Element（H2E）` をサポートします。H2E は Hunt and Peck より反復が少なく計算効率が高く、サイドチャネル攻撃も緩和します。ステーションは :cpp:type:`wifi_sta_config_t`、SoftAP は :cpp:type:`wifi_ap_config_t` の :cpp:type:`sae_pwe_h2e` で設定できます。:cpp:enumerator:`WPA3_SAE_PWE_BOTH` で Hunt and Peck と H2E の両方を有効にできます。

詳細は Wi-Fi Alliance 公式サイトの `Security <https://www.wi-fi.org/discover-wi-fi/security>`_ を参照してください。

{IDF_TARGET_NAME} で WPA3 Personal を設定
+++++++++++++++++++++++++++++++++++++++++++++++

ステーション向け WPA3 SAE 有効化（``CONFIG_ESP_WIFI_ENABLE_WPA3_SAE``）で WPA3 を有効／無効にできます。既定は有効です。無効にすると {IDF_TARGET_NAME} は WPA3 接続を確立できません。Wi-Fi コンポーネントでは SoftAP 向け WPA3 SAE サポート（``CONFIG_ESP_WIFI_SOFTAP_SAE_SUPPORT``）も提供されます。WPA3 では PMF が必須のため、ステーションと SoftAP とも既定で PMF オプションです。PMF 必須は Wi-Fi 設定で行えます。WPA3 SoftAP では PMF 必須が必須で、ユーザーが指定しなければ暗黙に NVS に設定・保存されます。

`Protected Management Frames (PMF)`_ でこのモードの設定方法を参照してください。

WPA3-Personal ステーションに必要な設定をすべて行えば、アプリ開発者は AP の下位セキュリティモードを意識する必要はありません。WPA3-Personal はセキュリティ面で最高のプロトコルなので、利用可能なら自動的に接続に選ばれます。例として AP が WPA2 と WPA3 の両方をアドバタイズする WPA3 トランジションモードでも、上記設定があればステーションは WPA3 を選びます。

WPA3-Personal SoftAP に必要な設定を行った後、アプリ開発者は :cpp:type:`wifi_ap_config_t` の `authmode` に ``WIFI_AUTH_WPA3_PSK`` を設定して WPA3 セキュリティで AP を起動する必要があります。``WIFI_AUTH_WPA2_WPA3_PSK`` 混合モードも使えます。

SoftAP の SAE サポート（``CONFIG_ESP_WIFI_SOFTAP_SAE_SUPPORT``）を有効にするとバイナリサイズは約 6.5 KB 増えます。

Wi-Fi Enhanced Open™
---------------------

概要
++++++++++++

Enhanced Open™ は、ユーザー認証が望ましくない、または資格情報配布が現実的でないオープン（公共）無線ネットワーク、特に認証なしの公開 WLAN でセキュリティとプライバシーを提供します。各ユーザーにはユニークな個別暗号鍵が与えられ、ユーザーデバイスと Wi-Fi ネットワーク間のデータ交換を保護します。PMF はアクセスポイントとユーザーデバイス間のマネジメントトラフィックも保護します。Enhanced Open™ は Opportunistic Wireless Encryption（OWE）標準に基づきます。OWE トランジションモードは、暗号化なしオープン WLAN から OWE WLAN へエンドユーザー体験を損なわず移行できます。

.. note::

  {IDF_TARGET_NAME} はステーションモードで OWE トランジションモードと OWE のみの両ネットワーク向けに Wi-Fi Enhanced Open™ をサポートします。SoftAP モードでは **OWE のみ** をサポートし、**OWE トランジションモードはサポートしません**。


{IDF_TARGET_NAME} で OWE を設定
++++++++++++++++++++++++++++++++++++++

ステーションモード:

ステーション向け WPA3 OWE 有効化（``CONFIG_ESP_WIFI_ENABLE_WPA3_OWE_STA``）と :cpp:type:`wifi_sta_config_t` の :cpp:type:`owe_enabled` で OWE を有効にできます。OWE トランジションモードでは上記に加え、:cpp:type:`wifi_scan_threshold_t` の `authmode` を ``WIFI_AUTH_OPEN`` に設定してください。


SoftAP モード:

menuconfig で SoftAP 向け WPA3 OWE 有効化（``CONFIG_ESP_WIFI_ENABLE_WPA3_OWE_SOFTAP``）を有効にし、:cpp:type:`wifi_ap_config_t` の `authmode` を ``WIFI_AUTH_OWE`` に設定してください。SoftAP は OWE トランジションモードをサポートしません。``WIFI_AUTH_OWE`` のみ設定してください。

WiFi プライバシー強化
--------------------------

Wi-Fi ネットワーク接続に使う MAC アドレスは暗号化されず送信され、固有で固定のため、捕獲・追跡され得ます。{IDF_TARGET_NAME} は MAC ランダム化、シーケンス番号ランダム化、GAS ダイアログトークンとベンダーシーケンス番号の多様化を含む WiFi Privacy Enhancements をサポートし、スキャンや接続時の一貫した追跡を防ぎます。

この機能を使うには menuconfig で WiFi プライバシー強化有効化（``CONFIG_ESP_WIFI_PRIVACY_ENHANCEMENTS_ENABLED``）を有効にしてください。

{IDF_TARGET_NAME} は未接続時に STA ランダム MAC を定期的にローテーションします。menuconfig の STA ランダム MAC 自動リセット間隔（``CONFIG_ESP_WIFI_RMAC_AUTO_RESET_INTERVAL``）（有効範囲: 1〜24 時間、既定 12）。

.. note::

   STA ランダム MAC 自動リセット間隔（``CONFIG_ESP_WIFI_RMAC_AUTO_RESET_INTERVAL``）は、ステーションがどの AP にも接続していないときだけ新しいランダム MAC を生成・設定します。接続中は接続を切らず同じランダム MAC を使います。接続中に定期タイマーが満了した場合、次の切断時にタイマーが再武装されます。

   WiFi プライバシー強化は Wi-Fi Mesh または ESP-NOW 有効時はサポートされず動作しません。


{IDF_TARGET_NAME} は次の条件でスキャン時のプライバシー強化をサポートします。

  - menuconfig で WiFi プライバシー強化有効化（``CONFIG_ESP_WIFI_PRIVACY_ENHANCEMENTS_ENABLED``）を有効にする
  - scan_type が :cpp:enumerator:`WIFI_SCAN_TYPE_ACTIVE`
  - ステーションがどの AP にも接続していない

{IDF_TARGET_NAME} は次の条件で接続時のプライバシー強化をサポートします。

  - menuconfig で WiFi プライバシー強化有効化（``CONFIG_ESP_WIFI_PRIVACY_ENHANCEMENTS_ENABLED``）を有効にする
  - :cpp:func:`esp_wifi_set_config` で新しい Wi-Fi 設定を行う


MAC アドレス取得には :cpp:func:`esp_wifi_get_mac` を使用してください。


.. only:: SOC_WIFI_NAN_SUPPORT

    NAN（Wi-Fi Aware\ :sup:`TM`）セキュリティ
    ---------------------------------------------

    概要
    ++++++++++++

    Wi-Fi Aware\ :sup:`TM` （NAN、Neighbor Awareness Networking）は AP なしでデバイスがサービスを発見し NAN Data Path（NDP）を確立できます。既定では NDP はオープン Wi-Fi と同様に平文でデータを運びます。NAN Security は NDP ハンドシェイク中に Publisher と Subscriber 間でペアワイズ鍵（ND-PMK）を導出し、以降のユニキャストデータフレームを暗号化して NDP を保護します。

    {IDF_TARGET_NAME} は 2 つの NAN Security 機構をサポートします。どちらも暗号化 NDP を生成しますが、鍵材料の供給方法が異なります。

    - **パスフレーズ／PMK ベース（NCS-SK-128）** — 両ピアが帯域外でパスフレーズ（または生の 32 バイト PMK）を共有します。スタックが ND-PMK を導出します。WPA2/WPA3-Personal の事前共有鍵相当ですが NAN 向けです。
    - **ペアリングベース（NCS-PK-PASN-128）** — 事前共有秘密はありません。NAN Pairing プロトコル（PASN ベース）で NPK/NIK を交渉し、ブートストラップ方式（PIN コードなど）で任意認証します。NPK/NIK をキャッシュして以降の NDP に再利用できます。

    パスフレーズ／PMK ベースのセキュリティ（NCS-SK-128）
    ++++++++++++++++++++++++++++++++++++++++++++

    最も単純な NAN Security モードで、スタンドアロン ESP-IDF で利用可能です（外部コンポーネント不要）。両ピアが同じ秘密、パスフレーズまたは生 32 バイト PMK を対応する Publish/Subscribe サービスに設定します。スタックが資格情報ごとに ND-PMK と ND-PMKID を導出し、空中で SCID リストをアドバタイズします。Subscriber は Publisher の SCID リストをローカル資格情報と照合します。

    セキュリティは :cpp:type:`wifi_nan_publish_cfg_t`/ :cpp:type:`wifi_nan_subscribe_cfg_t` でサービスごとに設定します。

    - サービスをセキュアとするには ``security_reqd = 1`` を設定します。
    - ``security_cfg`` を、1 つ以上の :cpp:type:`wifi_nan_credential_t` エントリ（パスフレーズまたは PMK、各 ``csid`` で暗号スイート ID にバインド）を持つ :cpp:type:`wifi_nan_discovery_security_params_t` へ向けます。
    - 任意で ``group_data_prot`` （ND-GTK グループデータ保護）を有効にします。

    1 サービスに最大 :c:macro:`ESP_WIFI_NAN_MAX_CREDS_PER_SVC` 資格情報を付けられるため、異なるパスフレーズ／PMK で複数ピアとサービスを共有できます。両ピアが対応サービスに少なくとも 1 つ一致する資格情報を設定しないと NDP 交渉は失敗します。

    .. warning::

      グループマネジメントフレーム保護（BIP、IGTKSA/BIGTKSA）は **デバイス全体** でありサービス単位ではありません。:cpp:func:`esp_wifi_nan_sync_start` で NAN 開始時に :cpp:type:`wifi_nan_sync_config_t` の ``group_mgmt_prot`` フィールドで有効にする必要があります。IGTK/BIGTK インストール、CSIA 能力構築、NDP 交渉はすべてそのデバイス全体の値に依存するため、:cpp:type:`wifi_nan_discovery_security_params_t` のサービス単位 ``group_mgmt_prot`` ビットだけ設定してもグループマネジメントフレーム保護なしで動作します。サービス単位 ``group_mgmt_prot`` ビットは予約され独立した効果はありません。

    .. note::

      現在サポートされているのは ``WIFI_NAN_CSID_NCS_SK_128`` のみです。NAN Security には :ref:`CONFIG_ESP_WIFI_NAN_SECURITY` と :ref:`CONFIG_ESP_WIFI_MBEDTLS_CRYPTO` が必要です。

    ペアリングベースのセキュリティ（NCS-PK-PASN-128）
    +++++++++++++++++++++++++++++++++++++++++

    NAN Pairing は事前共有秘密なしで 2 デバイス間に長期信頼関係（NPK/NIK）を確立し、PIN コードなどのブートストラップ方式を使えます。交渉した NPK/NIK はキャッシュ（NVS 永続化可）でき、以降の NDP はペアリングハンドシェイクを繰り返さずに保護されます。

    ペアリングは :cpp:type:`wifi_nan_publish_cfg_t`/ :cpp:type:`wifi_nan_subscribe_cfg_t` の ``pairing`` フィールドで設定し、:cpp:type:`wifi_nan_pairing_cfg_t` （ペアリング set-up/verification の有効化、NPK/NIK キャッシュ、ブートストラップ方式ビットマップ、カムバック遅延）を指します。

    .. note::

      NAN Pairing（``WIFI_NAN_CSID_NCS_PK_PASN_128``）には :ref:`CONFIG_ESP_WIFI_NAN_PAIRING` と **Wi-Fi Aware** 外部コンポーネント（``espressif/wifi_aware``）が必要です。**スタンドアロン ESP-IDF では使えません**。プロジェクトへのコンポーネント追加は :doc:`/api-guides/wifi-driver/wifi-modes` を参照してください。

    アプリケーション例
    +++++++++++++++++++

    - :example:`wifi/wifi_aware/nan_console` は ``publish`` と ``subscribe`` コンソールコマンドで NAN Security を公開します。``-p``/``--passphrase`` または ``-k``/``--pmk`` を指定するとそのサービスはセキュアになり、オープンサービスはセキュリティ引数不要です。全コマンドリファレンスはサンプル README を参照してください。
