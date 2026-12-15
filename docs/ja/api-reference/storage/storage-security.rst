ストレージのセキュリティ
========================

:link_to_translation:`en:[English]`

利用可能なリソースの概要
------------------------

データのプライバシーには、`フラッシュ暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/flash-encryption.html>`__ 機能を使います。この仕組みは現在 FATFS と LittleFS で使われており、パーティション API に基づく新しいストレージ実装にも推奨されます。
NVS ストレージは独自の :doc:`NVS 暗号化 <nvs_encryption>` 実装を使います。

システム全体のセキュリティに焦点を当てたワークフローは、`セキュリティ機能の有効化ワークフロー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/security-features-enablement-workflows.html>`__ に記載されています。
複数の保護されたストレージコンポーネントを 1 つのプロジェクトで組み合わせるワークフローは、:example:`フラッシュ暗号化の例 <security/flash_encryption>` で示されています。

.. list-table:: 関連するストレージセキュリティの例
    :widths: 25 75
    :header-rows: 0

    * - **リンク**
      - **説明**
    * - :example:`nvs_encryption_hmac <security/nvs_encryption_hmac>`
      - HMAC ベースの暗号化キー保護方式による NVS 暗号化を示します。
    * - :example:`flash_encryption <security/flash_encryption>`
      - NVS 暗号化、FATFS 暗号化、およびパーティション API 経由の暗号化カスタムデータアクセスの共存を示す統合例を提供します。開発時と量産時の両方に関するセキュリティ関連のワークフローも含まれます。
