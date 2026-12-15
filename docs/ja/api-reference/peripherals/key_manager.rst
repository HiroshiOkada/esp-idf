.. _key-manager:

Key Manager
===========

:link_to_translation:`en:[English]`

{IDF_TARGET_NAME} の Key Manager ペリフェラルは、暗号鍵の **鍵の展開（デプロイ）と復元** をハードウェアで支援します。暗号鍵をフラッシュ、RAM、eFuse に平文の鍵素材を保存せずにプロビジョニングし、利用できます。

Key Manager は、長期の暗号鍵を安全に扱う必要があるアプリケーション向けです。

.. only:: esp32p4

  .. note::

        Key Manager ペリフェラルは ESP32-P4 チップ リビジョン v3.0 以降でのみサポートされます。

.. only:: esp32c5

    .. note::

        Key Manager ペリフェラルは ESP32-C5 チップ リビジョン v1.2 以降でのみサポートされます。

Key Manager の性質は次のとおりです。

- ** デバイス一意性**

  鍵は、チップごとに一意の Hardware Unique Key（HUK）に暗号的に束縛されます。

- ** 平文鍵の非保存**

  鍵素材はソフトウェアからアクセス可能なメモリには一切露出しません。

- ** 柔軟な鍵ライフサイクル**

  鍵は展開、復元、または新しい鍵への置き換えができ、鍵ごとに eFuse を再プログラムする必要はありません。

- ** 物理抽出への耐性**

  フラッシュや eFuse の内容を読んでも、利用可能な鍵素材は得られません。

Hardware Unique Key（HUK）
--------------------------

Hardware Unique Key（HUK）は、ハードウェア HUK ペリフェラル内で完全に生成されるデバイス固有の一意鍵です。SRAM Physical Unclonable Function（PUF）を使って生成され、Key Manager で展開した鍵の鍵復元情報に保存された HUK 復元情報を使って再構成されます。HUK ペリフェラルの詳細は **{IDF_TARGET_NAME} Technical Reference Manual** > **Chapter Key Manager** [`PDF <{IDF_TARGET_TRM_EN_URL}>`__] > **HUK Generator** を参照してください。

HUK は Key Manager 経由で展開するすべての鍵の信頼の根となります。

鍵の展開と鍵の復元
------------------

Key Manager は 2 つの明確なフェーズで動作します。

- ** 鍵の展開**

  暗号鍵がチップ内で生成されるか、安全に導入され、HUK に束縛されます。通常は製造時、初回起動時、またはアプリケーション実行中に一時的または永続的な鍵を生成するときに行います。

- ** 鍵の復元**

  以降の起動では、Key Manager で展開した永続鍵は、以前生成した鍵復元情報を使って復元され、鍵の値は露出しません。

展開時、Key Manager は :cpp:type:`esp_key_mgr_key_recovery_info_t` と呼ばれるデータ構造を生成します。永続鍵の場合、アプリケーションは後の起動で鍵を復元できるよう、これを不揮発ストレージ（例: フラッシュ）に保存する必要があります。

サポートする鍵の種類
--------------------

Key Manager は次の鍵タイプを管理できます。

.. list::

    :SOC_KEY_MANAGER_ECDSA_KEY_DEPLOY: - ECDSA
    :SOC_KEY_MANAGER_FE_KEY_DEPLOY: - Flash Encryption（XTS-AES）
    :SOC_KEY_MANAGER_HMAC_KEY_DEPLOY: - HMAC
    :SOC_KEY_MANAGER_DS_KEY_DEPLOY: - Digital Signature ペリフェラル
    :SOC_KEY_MANAGER_FE_KEY_DEPLOY: - PSRAM Encryption

各鍵は :cpp:type:`esp_key_mgr_key_purpose_t` に関連付けられ、ハードウェアペリフェラルが鍵をどう使えるかを定義します。

鍵展開モード
------------

Key Manager は、プロビジョニングとセキュリティ要件に応じた複数の鍵展開モードを提供します。

Random Deploy モード
^^^^^^^^^^^^^^^^^^^^

このモードでは、Key Manager が内部でランダムな秘密鍵を生成します。

- 鍵の値はアプリケーションソフトウェアには一切知られません。
- 外部の鍵素材は不要です。
- 鍵のバックアップやエクスポートが不要な用途向けです。

AES Deploy モード
^^^^^^^^^^^^^^^^^

このモードでは、ユーザー指定の秘密鍵を安全に展開します。

- 鍵はチップに送る前に暗号化されます。
- 展開プロセスを保護する補助鍵素材を使います。
- 鍵の値を事前に決める必要がある工場プロビジョニング向けです。

ECDH0 Deploy モード
^^^^^^^^^^^^^^^^^^^

このモードでは、楕円曲線 Diffie-Hellman（ECDH）で秘密鍵を協議します。

- 最終的な秘密鍵は送信されません。
- 展開は信頼できないチャネル上でも行えます。
- 高セキュリティのプロビジョニング環境向けです。

ECDH1 Deploy モード
^^^^^^^^^^^^^^^^^^^

このモードは ECDH0 Deploy モードと類似し、製造ワークフロー向けの追加の柔軟性があります。

- 補助復元データを使った協議型鍵展開をサポート
- 補助情報の置き換えで展開済み鍵を更新可能
- 制御された信頼前提の大規模製造向け

各展開モードの詳細は **{IDF_TARGET_NAME} Technical Reference Manual** > **Chapter Key Manager** [`PDF <{IDF_TARGET_TRM_EN_URL}>`__] > **Section Key Manager** を参照してください。

典型的なワークフロー
--------------------

初回起動または製造時
^^^^^^^^^^^^^^^^^^^^

典型的なプロビジョニングの流れは次のとおりです。

1. Hardware Unique Key（HUK）の生成
2. 適切な展開モードで必要な暗号鍵を展開
3. 生成した ``key_recovery_info`` を不揮発ストレージに保存
4. 必要なら関連するセキュリティ設定 eFuse をロック

この処理は通常、デバイスごとに 1 回行います。

通常の起動
^^^^^^^^^^

通常の起動時は次のとおりです。

1. アプリケーションは、Key Manager で展開した鍵について、以前生成して保存した ``key_recovery_info`` を提供します。
2. HUK はハードウェアにより自動的に再構成されます。
3. Key Manager が内部で展開鍵を復元します。
4. 暗号ペリフェラルが復元された鍵を利用できます。

セキュリティ上の考慮事項
------------------------

Key Manager を使うアプリケーションは次を考慮してください。

- Key Manager で展開した鍵の ``key_recovery_info`` を不正な改ざんや紛失から保護する。
- 鍵展開成功後に Key Manager 関連のセキュリティ eFuse をロックし、同一タイプの鍵の再展開を防ぐ。
- Flash Encryption がすでに有効なときに、意図しない場合は新しい XTS-AES 鍵を展開しない。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/key_manager.html>`_

例
--

Key Manager による鍵展開と、展開した鍵を使った署名操作の例は :example:`security/key_manager` を参照してください。

この例では次を示します。

- Key Manager の初期化
- AES 展開モードによる鍵の展開
- Key Manager で展開した鍵を使った PSA インターフェースによる署名
