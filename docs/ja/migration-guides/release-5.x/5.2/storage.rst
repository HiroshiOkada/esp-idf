ストレージ
============

:link_to_translation:`en:[English]`

NVS 暗号化
------------

- HMAC ペリフェラルを持つ SoC （``SOC_HMAC_SUPPORTED`` ）では、:doc:`../../../security/flash-encryption` を有効にしても、:doc:`../../../api-reference/storage/nvs_encryption` は自動では有効にならなくなりました。
- NVS 暗号化を明示的に有効にし、必要な方式（フラッシュ暗号化ベース、または HMAC ペリフェラルベース）を選ぶ必要があります。フラッシュ暗号化が有効でなくても、HMAC ペリフェラルベースの方式（``CONFIG_NVS_SEC_KEY_PROTECTION_SCHEME``）を選べます。
- HMAC ペリフェラルを持たない SoC では、フラッシュ暗号化を有効にすると、引き続き NVS 暗号化が自動で有効になります。
