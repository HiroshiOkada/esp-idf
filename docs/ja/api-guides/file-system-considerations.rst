ファイルシステムの考慮事項
==========================

:link_to_translation:`en:[English]`

本章は、アプリケーションに最適なファイルシステムを選ぶ手助けをします。ESP-IDF がサポートするファイルシステムの、実装詳細の比較やすべての仕様の説明ではなく、典型的なユースケースで重要な特定の機能と特性を示します。各ファイルシステムの技術詳細は、それぞれのドキュメントを参照してください。

現在 ESP-IDF フレームワークは 3 つのファイルシステムをサポートします。ESP-IDF はマウント/アンマウントを統一した方法で扱う API を提供します。ファイルとディレクトリへのアクセスは C/POSIX 標準ファイル API で実装されるため、すべてのアプリケーションが下層ファイルシステムに関係なく同じインターフェースを使えます。

- :ref:`FatFS <fatfs-fs-section>`
- :ref:`SPIFFS <spiffs-fs-section>`
- :ref:`LittleFS <littlefs-fs-section>`

これらはすべて、各種ラッパーと変更を通じて ESP-IDF に接続されたサードパーティライブラリに基づいています。

ESP-IDF は、キーで関連値にアクセスするシンプルなデータ保存向けに NVS ライブラリ API も提供します。フル機能のファイルシステムではありませんが、設定データ、キャリブレーションデータなどの保存に適した選択です。詳細は :ref:`NVS ライブラリ <nvs-fs-section>` を参照してください。

上述ファイルシステムの最も重要な特性と機能を次の表にまとめます。

.. list-table::
    :widths: 20 40 40 40
    :header-rows: 1

    * -
      - FatFS
      - SPIFFS
      - LittleFS
    * - 機能
      - * MS FAT12、FAT16、FAT32、オプションで exFAT を実装
        * 汎用ファイルシステム。多くの HW プラットフォームと広く互換
        * ドキュメントが充実
        * スレッドセーフ
      - * 組み込み向け NOR フラッシュ向けに開発、低 RAM 使用
        * 静的ウェアレベリングを実装
        * ドキュメントは限定的、継続開発なし
        * スレッドセーフ
      - * フェイルセーフ設計。独自ウェアレベリング。FS サイズに依存しない固定 RAM
        * ドキュメントが充実
        * スレッドセーフ
    * - ストレージ単位と制限
      - * クラスタ（1～128 セクタ）
        * サポートセクタサイズ: 512 B、4096 B
        * FAT12: クラスタ 512 B～8 kB、最大 4085 クラスタ
        * FAT16: クラスタ 512 B～64 kB、最大 65525 クラスタ
        * FAT32: クラスタ 512 B～32 kB、最大 268435455 クラスタ
      - * 論理ページ、論理ブロック（ページの集合）
        * 典型: ページ = 256 B、ブロック = 64 kB
      - * ブロック、メタデータペア
        * 典型ブロックサイズ: 4 kB
    * - ウェアレベリング
      - 任意（SPI フラッシュ用）
      - 組み込み
      - 組み込み
    * - 最小パーティションサイズ
      - * WL 有効時 8 セクタ（4 FatFS セクタ + WL セクタ 4、WL セクタ = 4096 B）
        * さらに少なくとも 4 セクタ
        * 実数は WL 設定（Safe、Perf）による
      - * 論理ブロック 6 個
        * ブロックあたり 8 ページ
      - 規定なし。理論上 2 ブロック
    * - 最大パーティションサイズ
      - * FAT12: 8 kB クラスタで約 32 MB
        * FAT16: 64 kB クラスタで約 4 GB（理論）
        * FAT32: 32 kB クラスタで約 8 TB（理論）
      - 絶対最大は未定。ブロックあたり 1024 ページ超は非推奨
      - 規定なし。理論上約 2 GB
    * - ディレクトリサポート
      - * あり（共通 FAT ディレクトリ最大 65536 エントリ）
        * 制限:
            * FAT12: ルート最大 224 ファイル
            * FAT16: ルート最大 512 ファイル
            * FAT32: ルートも通常のディレクトリ
      - なし
      - あり
    * - 停電保護
      - なし
      - 部分的（:ref:`spiffs-fs-section` 参照）
      - あり（組み込み）
    * - 暗号化サポート
      - あり
      - なし
      - あり
    * - サポートターゲット
      - * SPI フラッシュ（NOR）
        * SD カード
      - SPI フラッシュ（NOR）
      - * SPI フラッシュ（NOR）
        * SD カード（IDF >= v5.0）

各種設定とパラメータでのファイルシステム性能比較は、ストレージ性能ベンチマーク例 :example:`storage/perf_benchmark` を参照してください。


.. _fatfs-fs-section:

FatFS
---------

最もサポートが広いファイルシステムで、一般的なアプリケーション（ファイル/ディレクトリ操作、データ保存、ログなど）に推奨されます。特定 FAT 種別を自動解決し、PC など他プラットフォームと広く互換します。パーティション暗号化、読み取り専用モード、SPI フラッシュ向け任意ウェアレベリング（SD カードは内蔵 WL）をサポートし、ホスト側補助ツール（生成・解析、Python スクリプト）を備えます。SDMMC アクセスをサポートします。最大の弱点は突然の停電に対する耐性の低さです。この影響を緩和するため、ESP-IDF FatFS 既定設定では FAT テーブルを 2 部保持します。:cpp:member:`esp_vfs_fat_mount_config_t::use_one_fat` フラグで無効化できます（2-FAT 処理は FatFS ライブラリが完全に扱います）。関連例も参照してください。

**関連ドキュメント:**

- `FatFS ソースサイト <http://elm-chan.org/fsw/ff/>`_
- `FAT テーブルサイズ制限 <https://en.wikipedia.org/wiki/Design_of_the_FAT_file_system#Size_limits>`_ の詳細
- 英語版の `ESP-IDF での FatFS <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/fatfs.html#using-fatfs-in-esp-idf>`_ （:ref:`Using FatFS in ESP-IDF <fatfs-mount-and-use>`）
- ESP-IDF FatFS ツール: 英語版の `パーティションジェネレーター <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/fatfs.html#partition-generator>`_ と英語版の `パーティションアナライザー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/fatfs.html#partition-analyzer>`_

**例:**

* :example:`storage/sd_card` は FAT ファイルシステムを使う SD カードへのアクセスを示します。
* :example:`storage/fatfs/ext_flash` は FAT ファイルシステムを使う外部フラッシュへのアクセスを示します。


.. _spiffs-fs-section:

SPIFFS
----------------------

SPIFFS は一定の停電安全性（修復関数 :cpp:func:`esp_spiffs_check` を参照）と組み込みウェアレベリングを提供するファイルシステムです。専用パーティションサイズの約 70% を超えるとガベージコレクタ実装のため遅くなり、ディレクトリもサポートしません。少数（場合により大容量）のファイルだけに依存し、高い一貫性が必要なアプリケーションに有用です。一般に SPIFFS は FatFS より RAM リソースが少なく、最大 128 MB のフラッシュチップをサポートします。SPIFFS はもはや開発・保守されていないため、プロジェクトにおける利点が他のファイルシステムを本当に上回るか慎重に検討してください。

**関連ドキュメント:**

* 英語版の `SPIFFS ファイルシステム <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/spiffs.html>`_
* 英語版の `SPIFFS イメージ生成ツール <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/spiffs.html#tools-for-generating-spiffs-images>`_

**例:**

* :example:`storage/spiffs` は {IDF_TARGET_NAME} チップでの SPIFFS の使い方を示します。


.. _littlefs-fs-section:

LittleFS
----------------------

LittleFS はマイコンと組み込みデバイス向けのブロックベースファイルシステムです。高い停電耐性、動的ウェアレベリング、非常に低い RAM 要件を提供します。設定可能な制限と統合 SD/MMC カードサポートもあります。汎用アプリケーション向けの推奨選択です。欠点は他プラットフォームとネイティブ互換でないこと（FatFS と異なる）だけです。

LittleFS は `ESP Component Registry <https://components.espressif.com/>`_ の外部コンポーネントとして利用できます。プロジェクトへの組み込みは `LittleFS component page <https://components.espressif.com/components/joltwallet/littlefs>`_ を参照してください。

**関連ドキュメント:**

* `LittleFS プロジェクトホーム（ソース、ドキュメント） <https://github.com/littlefs-project/littlefs>`_
* `LittleFS 補助ツールと関連プロジェクト <https://github.com/littlefs-project/littlefs?tab=readme-ov-file#related-projects>`_
* `ESP-IDF 向け LittleFS ポート <https://github.com/joltwallet/esp_littlefs>`_
* `ESP-IDF LittleFS コンポーネント <https://components.espressif.com/components/joltwallet/littlefs>`_

**例:**

* :example:`storage/littlefs` は {IDF_TARGET_NAME} チップでの LittleFS の使い方を示します。

.. _nvs-fs-section:

NVS ライブラリ
---------------

不揮発性ストレージ（NVS）は、多数のキーと値のペアを扱うアプリケーション、たとえばアプリケーションシステム設定に有用です。利便性のためキー空間は名前空間に分割され、各名前空間は別のストレージ領域です。64 ビット整数までの基本データ型に加え、NVS はヌル終端文字列と任意長のバイナリデータ（blob）をサポートします。

機能には次が含まれます。

* 設計上のフラッシュウェアレベリング。
* 突然の停電保護（データは原子更新が保証されるよう格納）。
* 暗号化サポート（AES-XTS）。
* 製造時データ準備とオフライン解析の両方向けツール。

NVS 関連コード開発時の注意点:

* 推奨用途は頻繁に変わらない設定データの保存です。
* NVS はログなど頻繁で大きなデータ更新には不向きです。小さな更新と低頻度書き込みに最適です。もう一つの制限はフラッシュページ消去サイクル数（NOR フラッシュで通常約 100,000）です。
* 更新頻度が大きく異なるデータ群を保存する場合は、グループごとに別 NVS フラッシュパーティションを使うことを推奨します。ウェアレベリングの管理が容易になり、データ破損リスクが下がります。
* 既定 NVS パーティション（"nvs" ラベル）は Wi-Fi、Bluetooth など他の ESP-IDF コンポーネントが使います。競合を避けるためアプリデータ用に別パーティションを使うことを推奨します。
* NVS ストレージの割り当て単位はフラッシュの 1 ページ（4,096 バイト）です。各 NVS パーティションが正常動作するには少なくとも 3 ページ必要です。1 ページは常に予約されデータ保存に使われません。
* 既存データの書き込みまたは更新前に、旧データと新データの両方を格納できる十分な空きが NVS パーティションに必要です。NVS ライブラリは部分更新をサポートしません。フラッシュページ境界をまたぐ大きな BLOB では特に書き込み時間とオーバーヘッドが増えます。
* NVS ライブラリは仕格外の電源環境（バッテリーやソーラーなど）ではデータ一貫性を保証できません。フラッシュデータの誤解釈で NVS パーティションが破損する可能性があります。工場設定の読み取り専用データパーティションに基づく復旧コードを含めるべきです。
* 初期化済み NVS ライブラリは RAM フットプリントを残し、フラッシュパーティション全体サイズとキャッシュキー数に線形にスケールします。

**読み取り専用 NVS パーティション:**

* 読み取り専用パーティションはランタイムで変更すべきでないデータの保存に使えます。アプリケーションが変更してはいけないファームウェアや設定データに有用です。
* NVS パーティションはパーティションテーブル CSV で ``readonly`` フラグを付けられます。読み取り専用 NVS パーティションは 1 ページ（4 KiB/``0x1000``）と同じくらい小さくできますが、標準読み書き NVS パーティションでは不可能です。
* サイズ ``0x1000`` と ``0x2000`` のパーティションは常に読み取り専用、``0x3000`` 以上は常に読み書き可能です（コード上では読み取り専用モードで開けます）。

**関連ドキュメント:**

- API と NVS 詳細は、英語版の `NVS ドキュメント <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/nvs_flash.html>`_ を参照してください。
- 量産時は、英語版の `NVS パーティションジェネレーターユーティリティ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/nvs_partition_gen.html>`_ を使えます。
- オフライン NVS パーティション解析には、英語版の `NVS パーティションパーサーユーティリティ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/nvs_partition_parse.html>`_ を使えます。
- 読み取り専用 NVS の詳細は、英語版の `Read-only NVS <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/nvs_flash.html#read-only-nvs>`_ （:ref:`Read-only NVS <read-only-nvs>`）を参照してください。

**例:**

- :example:`storage/nvs/nvs_rw_value` は NVS で単一の整数値の読み書きを示します。
- :example:`storage/nvs/nvs_rw_blob` は NVS で blob の読み書きを示します。
- :example:`storage/nvs/nvs_statistics` は NVS 使用統計（空き/使用/利用可能/合計エントリ数、名前空間数）の取得と解釈を示します。
- :example:`storage/nvs/nvs_iteration` は特定（または任意）NVS データ型のエントリ反復と情報取得を示します。
- :example:`security/nvs_encryption_hmac` は eFuse に焼いた HMAC キーから暗号化キーを導出する HMAC ペリフェラルを使った NVS 暗号化を示します。
- :example:`security/flash_encryption` は NVS パーティション作成と使用を含むフラッシュ暗号化ワークフローを示します。


ファイル扱いの設計上の考慮事項
------------------------------

アプリケーションに信頼性の高いストレージ機能を組み込む際の推奨事項:

* 可能な限り C 標準ライブラリファイル API（ISO または POSIX）を使います。上位インターフェースにより、ファイルシステム変更時の修正を最小化できます。ESP-IDF がサポートするすべてのファイルシステムは C STDLIB 呼び出しの下層として動作するため、FS 詳細はアプリからほぼ透過的です。システムごとに固有なのは主にフォーマット、マウント、診断/修復機能です。
* ファイルシステム依存コードは分離し、ラッパーで最小変更の更新を可能にします。
* アプリケーションファイルストレージの合理的な構造を設計します。
    * 可能なら負荷を分散します。意味のある数のディレクトリ/サブディレクトリを使います（FAT12 はルートに 224 レコードまで）。
    * ファイル数や巨大ファイルの使いすぎを避けます（後者は通常前者より問題になりにくい）。各ファイルは内部「データベース」の 1 レコードに相当し、オーバーヘッドがデータより大きくなることがあります。FS リソース枯渇とアプリ失敗は組み込みでは急速に起きます。
    * SPI フラッシュへの書き込み/消去回数に注意します（FatFS では書き込みごとに領域全体の消去が伴うことがあります）。NOR フラッシュはセクタあたり通常 100,000 回以上の消去に耐え、ウェアレベリングが寿命を延ばします。最小限に収めたパーティションを満杯にすると WL が効かなくなり、フラッシュは急速に劣化します。約 500 ms 間隔の書き込みプロジェクトは数日で ESP32 フラッシュを破壊し得ます。
    * 余裕のあるパーティションサイズを検討します。余分なフラッシュ容量への投資は、現場トラブル対応より安いことが多いです。
    * ファイルシステムの選択は慎重に。NVS は多数アイテム保存の設計ではなく、生産データ保存には不向きです（NVS パーティション推奨最大は約 128 kB）。


パーティションの暗号化
----------------------

{IDF_TARGET_NAME} ベースのチップは、メイン SPI フラッシュ内の各種パーティション内容を暗号化する機能を提供します。必要な情報は英語版の `フラッシュ暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/flash-encryption.html>`_ と英語版の `NVS 暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/nvs_encryption.html>`_ にあります。どちらも AES 系アルゴリズムを使い、フラッシュ暗号化はハードウェア駆動でソフトウェアから透過的、NVS 暗号化は mbedTLS によるソフトウェア機能です（mbedTLS はチップで AES ハードウェアアクセラレータを使える場合があります）。NVS 暗号化には鍵用の専用暗号化パーティションが必要で Flash Encryption 設計と NVS 内部構造は互換でないため、フラッシュ暗号化の有効化が前提です。両機能は別々に提供されます。

{IDF_TARGET_NAME} チップのストレージセキュリティ方式と設計に基づく、主ドキュメントで自明でないいくつかの含意:

* フラッシュ暗号化はメイン SPI フラッシュにのみ適用されます（キャッシュモジュール設計のため、透過的暗号化 API はこのキャッシュ上で動作します）。したがって外部フラッシュパーティションはネイティブなフラッシュ暗号化では暗号化できません。
* 外部パーティション暗号化は、適切なドライバ API に独自の暗号化/復号コードを実装して展開できます。独自 SPI フラッシュドライバー（:example:`storage/custom_flash_driver` 参照）を実装するか、たとえば独自の :ref:`FatFS disk IO layer <fatfs-diskio-layer>` を提供するなどドライバスタックの上位をカスタマイズします。
