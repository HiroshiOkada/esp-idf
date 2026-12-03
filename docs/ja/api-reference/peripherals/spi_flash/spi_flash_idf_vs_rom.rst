SPI フラッシュ API の ESP-IDF 版とチップ ROM 版
=================================================

:link_to_translation:`en:[English]`

.. toctree::
   :maxdepth: 1

チップ ROM 内に SPI フラッシュドライバーのセットがあり、``CONFIG_SPI_FLASH_ROM_IMPL`` を有効にすると使用できます。ESP-IDF の SPI フラッシュドライバーコードの大部分は内部 RAM にあるため、このオプションを有効にすると内部 RAM の使用量を一部削減できます。このオプションを有効にすると、ESP-IDF で行った SPI フラッシュドライバーの一部の機能やバグ修正がチップ ROM 版に含まれていない場合があることに注意してください。


ESP-IDF がサポートするがチップ ROM がサポートしない機能
--------------------------------------------------------

.. list::

    - オクタルフラッシュチップのサポート。詳細は :ref:`oct-flash-doc` を参照してください。
    - フラッシュチップ上の 32 ビットアドレスのサポート。この機能はオプションです。詳細は :ref:`32-bit-flash-doc` を読んでください。
    - TH フラッシュチップのサポート。
    - Kconfig オプション ``CONFIG_SPI_FLASH_CHECK_ERASE_TIMEOUT_DISABLED``。
    - ``CONFIG_SPI_FLASH_VERIFY_WRITE`` を有効にすると、不良な書き込みの検出に役立ちます。
    - ``CONFIG_SPI_FLASH_LOG_FAILED_WRITE`` を有効にすると、不良な書き込みを出力します。
    - ``CONFIG_SPI_FLASH_WARN_SETTING_ZERO_TO_ONE`` を有効にすると、ゼロからワンへの書き込みをチェックします。
    - ``CONFIG_SPI_FLASH_DANGEROUS_WRITE`` を有効にすると、ブートローダー、パーティションテーブル、アプリケーション自体など、保護された特定領域へのフラッシュプログラミングをチェックします。
    - ``CONFIG_SPI_FLASH_ENABLE_COUNTERS`` を有効にすると、ESP-IDF SPI フラッシュドライバー API のパフォーマンスデータを収集します。
    - ``CONFIG_SPI_FLASH_AUTO_SUSPEND`` を有効にすると、短いフラッシュ操作が発生したときに長いフラッシュ操作を自動的にサスペンドまたはレジュームします。この機能はオプションです。制限については :ref:`auto-suspend-intro` を読んでください。
    - ``CONFIG_ESP_SLEEP_SET_FLASH_DPD`` を有効にすると、スリープ中にフラッシュを deep power-down（DPD）モードに入れ、消費電力を下げられます。この機能はオプションです。制限については :ref:`deep-power-down-mode` を読んでください。
    :ESP_ROM_HAS_SPI_FLASH_MMAP and SOC_SPIRAM_XIP_SUPPORTED and not esp32s3: - ``CONFIG_SPIRAM_XIP_FROM_PSRAM`` を有効にすると、外部 PSRAM を命令キャッシュおよび読み取り専用データキャッシュとして使用できます。ROM 内の一部の関数はこの用法をサポートしておらず、これらの関数の ESP-IDF 版が提供されます。
    :esp32s3: - ``CONFIG_SPIRAM_FETCH_INSTRUCTIONS`` および ``CONFIG_SPIRAM_RODATA`` を有効にすると、外部 PSRAM を命令キャッシュおよび読み取り専用データキャッシュとして使用できます。ROM 内の一部の関数はこの用法をサポートしておらず、これらの関数の ESP-IDF 版が提供されます。

ESP-IDF で導入されたがチップ ROM にないバグ修正
-----------------------------------------------

.. list::

    - 256 MBit を超えるフラッシュチップの物理サイズを正しく検出。（コミット ID: b4964279d44f73cce7cfd5cf684567fbdfd6fd9e）
    :esp32c3: - SPI1 CS セットアップタイミングを改善。さもないと ZB32Q128 で問題が発生する可能性があります。（コミット ID: 08f1bbe0c75382f1702e40c941e93314285105d4）
    :esp32s3: - 8 ライン PSRAM 有効時に 4 ラインのフラッシュ暗号化が正常に動作しない問題を修正。（コミット ID: 683d92bc884e0f2a7eebea40a551cf05f0c28256）
    :esp32s2: - フラッシュ上の読み取り専用データにマップできる仮想アドレス範囲が 4 MB のみだった問題を修正。
    :esp32s3: - 命令にマップできる仮想アドレス範囲が 128 KB のみだった問題を修正。
    :esp32s3: - フラッシュ上の読み取り専用データにマップできる仮想アドレス範囲が 16 MB のみだった問題を修正。
    :esp32c3: - 命令にマップできる仮想アドレス範囲が 128 KB のみだった問題を修正。
    :esp32c2: - 命令にマップできる仮想アドレス範囲が最大 128 KB だった問題を修正。
    - 消去・書き込み関数で合計が 32 ビット境界をオーバーフローしたときに、アドレス範囲がチェックから漏れる問題を修正。
