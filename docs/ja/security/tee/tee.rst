:orphan:

ESP-TEE: ユーザーガイド
=======================

:link_to_translation:`en:[English]`

ESP-TEE （Espressif Trusted Execution Environment、トラステッド実行環境） は、専用ハードウェアの上に構築されたセキュリティフレームワークです。保護された情報やサービスにアクセスできるのは、認可された当事者またはアプリケーションだけであることを保証します。
有効にすると、ESP-TEE は FreeRTOS ベースの ESP-IDF アプリケーションと並行して動作します。この場合、実行環境は次のように分かれます。

- **TEE**: 保護された、信頼できる実行環境です。ESP-TEE が管理します。

- **REE**: 保護されていないリッチ実行環境 （Rich Execution Environment） です。ESP-IDF のユーザーアプリケーションが動作します。

ESP-TEE の利用例の一つは、外部の相手とのチャレンジレスポンスプロトコルでの認証に使う暗号鍵を、TEE 内に安全に保管することです。ESP-TEE は、安全な通信を可能にすることでデータを保護することもできます。

ESP-TEE は、次のような主要なセキュアサービスを提供します。

- :doc:`セキュアストレージ <tee-sec-storage>`

  ESP-TEE はセキュアストレージを提供し、機密データを暗号化された外部フラッシュのパーティションに保存します。このパーティションには、REE からはまったくアクセスできません。署名や暗号化のための、安全な鍵管理と暗号操作にも対応します。

- :doc:`アテステーション <tee-attestation>`

  アテステーション （構成証明） は、暗号学的に保護されたトークンを通じて、デバイスが自身の身元とセキュリティ状態を主張できる仕組みです。ESP-TEE は、あらかじめ定められた JSON 形式でこのトークンを生成し、ECDSA 方式で署名します。

- :doc:`Over-the-Air 更新 （OTA） <tee-ota>`

  ESP-TEE は安全な TEE OTA 更新の仕組みに対応しており、通常の動作中に受け取ったデータ （たとえば Wi-Fi や Bluetooth 経由） を使って、デバイスが TEE ファームウェアを更新できます。この仕組みには、更新のロールバックへの対応も含まれます。

詳細は :ref:`セキュアサービス <tee-secure-services>` の節を参照してください。

保護の範囲
----------

:doc:`セキュアブート <../secure-boot-v2>` 機能は、認証されたソフトウェアだけがデバイス上で実行されることを保証します。有効にすると、ビルドの過程で、署名された REE イメージとあわせて署名された TEE イメージが生成されます。署名方式と鍵は、両方のアプリケーションで同じです。

セキュアブートは、:doc:`アプリケーションの起動フロー <../../api-guides/startup>` に関わるすべての可変なソフトウェアエンティティ、つまり第 2 段階ブートローダー、TEE、REE アプリケーションを検証することで、堅牢な信頼の連鎖を確立します。署名検証は、起動時と OTA 更新の両方で行われます。セキュアブートが起動時のセキュリティを保証するのに対し、ESP-TEE は TEE 内のセキュリティ資産を守ることで実行時のセキュリティを提供します。

さらに、アテステーションサービスは要求に応じて、動作中のすべてのソフトウェアの署名とファームウェアハッシュを検証し、不正な変更に対する継続的な保護を保証します。

:doc:`フラッシュ暗号化 <../flash-encryption>` 機能は、{IDF_TARGET_NAME} のオフチップのフラッシュメモリの内容を暗号化し、物理的な読み出しから内容が復元されるのを防ぎます。フラッシュ暗号化鍵はハードウェア内に安全に格納され、TEE と REE のどちらからもアクセスできません。

.. figure:: ../../../_static/esp_tee/esp_tee_secure_boot.png
    :align: center
    :alt: {IDF_TARGET_NAME} のセキュアブート付き ESP-TEE の起動フロー
    :figclass: align-center

    {IDF_TARGET_NAME} のセキュアブート付き ESP-TEE の起動フロー

.. important::

    すべての量産デバイスで、ESP-TEE とあわせてセキュアブートとフラッシュ暗号化の両方を有効にすることを強く推奨します。

アーキテクチャ: 簡略な概要
--------------------------

ESP-TEE は、信頼の起点 （Root of Trust、RoT） を中心とした安全な実行環境を提供します。RoT は、システムまたはデバイスがセキュリティのうえで暗黙に信頼する一連の機能です。

**不変の RoT** は、次の構成要素からなります。

- 第 1 段階ブートローダー （BootROM）
- 分離用ハードウェア
- 暗号ハードウェア （AES、SHA）
- eFuse

**更新可能な RoT** は、第 2 段階ブートローダーと TEE ファームウェアからなります。TEE ファームウェアは、安全な構成、初期化、割り込み処理、例外管理を担い、暗号操作のセキュアサービスに加え、セキュアストレージやアテステーションなどの機能を提供します。

個々の構成要素とアーキテクチャの詳細は、:ref:`詳細なアーキテクチャ <tee-detailed-architecture>` の節を参照してください。

.. _tee-memory-allocation:

メモリの割り当て
----------------

ESP-TEE はメモリを TEE と REE の別々の領域に分け、内部 SRAM と外部フラッシュメモリの一部を TEE に割り当てます。この分離により、TEE 内の機密データと操作が守られ、REE からの不正なアクセスを防ぎます。

.. _tee-internal-memory:

内部メモリ（SRAM）
^^^^^^^^^^^^^^^^^^

内部メモリは、「ESP-TEE (Trusted Execution Environment)」 （トラステッド実行環境） メニューの「Memory Configuration」 （メモリ構成） の節にある Kconfig オプションに基づいて TEE に割り当てられます。残りのメモリはすべて REE に割り当てられます。

.. warning::

    上記の値の変更は自己責任で行ってください。ビルドの失敗や実行時の障害を引き起こすことがあります。

TEE と REE はそれぞれ独立したヒープアロケーターを持ち、各自のアプリケーションに割り当てられたメモリの中で動作します。

.. _tee-external-memory:

外部メモリ（フラッシュ）
^^^^^^^^^^^^^^^^^^^^^^^^

外部フラッシュの指定されたパーティションは TEE 用に予約され、コードの XIP （eXecute-In-Place、その場で実行）、セキュアストレージ、OTA データなどの機能を支えます。パーティションテーブルには、タイプ ``app``、サブタイプ ``tee_0`` の TEE アプリ用スロットを少なくとも 1 つ含め、サイズは 192 KB 以上にする必要があります。

パーティションテーブルの例を次に示します::

  # ESP-IDF Partition Table
  # Name,         Type, SubType,     Offset,   Size, Flags
  tee_0,          app,  tee_0,       0x10000,  192K,
  secure_storage, data, nvs,         0x40000,  64K,
  factory,        app,  factory,     0x50000,  1M,
  nvs,            data, nvs,         0x150000, 24K,
  phy_init,       data, phy,         0x156000, 4K,

.. important::

    最後の TEE 関連パーティションの次のパーティションは、設定された MMU のページサイズにアラインされている必要があります。ユーザーアプリケーション （REE） イメージを検証するときに、セキュアブートの検証が失敗しないようにするため、このアラインメントが必要です。

.. note::

    ESP-TEE におけるフラッシュメモリ保護の既定の方針と範囲の詳細は、詳細ガイドの :ref:`フラッシュ保護 - 仮想アクセスと物理アクセス <tee-flash-prot-scope>` の節を参照してください。

.. _tee-secure-services:

セキュアサービス
----------------

TEE が REE に公開する機能は、すべてセキュアサービスとして実装されます。REE は、インターフェース API の :cpp:func:`esp_tee_service_call` と :cpp:func:`esp_tee_service_call_with_noniram_intr_disabled` を通じて、これらのセキュアサービスを呼び出せます。セキュアサービスは、TEE または REE の割り込みによってプリエンプトされることがあります。

.. note::

    TEE は現在マルチタスクに対応していないため、セキュアサービスコールは逐次的に処理され、後続の呼び出しは現在のサービスが完了するまで保留されます。

ESP-TEE に対応するチップのセキュアサービスの一覧は、``components/esp_tee/scripts/<chip>/sec_srv_tbl_default.yml`` にあります。ESP32-S3 にはこの表がありません。セキュアサービスには次の種類があります。

- **コアのセキュアサービス**: TEE ファームウェアに組み込まれたサービスです。割り込みの設定や eFuse へのアクセスなど、REE への定型的な機能を提供します。

- **オプションのセキュアサービス**: TEE の機能を拡張する、設定可能なサービスです。必要に応じて有効または無効にでき、アテステーションなどが該当します。

- **カスタムのセキュアサービス**: ユーザーアプリケーションが必要とする、ユーザー定義のセキュアサービスです。詳細は :ref:`カスタムのセキュアサービスの追加 <custom-secure-services>` の節と :example:`tee_basic <security/tee/tee_basic>` の例を参照してください。

使い方
------

#. **ESP-TEE を有効にする**: :ref:`プロジェクト構成 <project-configuration-guide>` メニューで「ESP-TEE (Trusted Execution Environment)」 （トラステッド実行環境） へ進み、``CONFIG_SECURE_ENABLE_TEE`` を設定します。

#. **TEE のログを設定する**:

   - ``CONFIG_SECURE_TEE_DEBUG_MODE`` を設定し、TEE のログを有効にします。

   - ``CONFIG_SECURE_TEE_LOG_LEVEL`` を設定し、ログの詳細度を選びます。

#. **TEE のメモリ領域を設定する**:

   - ``CONFIG_SECURE_TEE_IRAM_SIZE`` を設定し、TEE の IRAM サイズを構成します

   - ``CONFIG_SECURE_TEE_DRAM_SIZE`` を設定し、TEE の DRAM サイズを構成します

   - ``CONFIG_SECURE_TEE_STACK_SIZE`` と ``CONFIG_SECURE_TEE_INTR_STACK_SIZE`` を設定し、予約された DRAM から TEE のタスクスタックと割り込みスタックを構成します

#. **パーティションテーブルを設定する**:

   - ``CONFIG_PARTITION_TABLE_TYPE`` で、単純な定義済みパーティションテーブルのいずれか、*Single factory app, no OTA, TEE* （OTA なしの単一ファクトリーアプリ、TEE） または *Two OTA definitions, TEE* （2 つの OTA 定義、TEE） を選びます

   - あるいは *Custom partition table CSV* （カスタムパーティションテーブル CSV） を選び、:ref:`外部メモリ（フラッシュ） <tee-external-memory>` の節の指針に従って独自のレイアウトを定義します。

.. _tee-versioning:

ファームウェアのバージョン
--------------------------

TEE ファームウェアは、ESP-IDF のバージョンとは独立した自身のバージョンを、アプリケーション記述子 （:cpp:type:`esp_app_desc_t` ） の ``version`` フィールドに持ちます。このバージョンは TEE の起動ログに出力され、:doc:`アテステーション <tee-attestation>` トークンを通じて報告されます。

バージョンは :component_file:`esp_tee/version.cmake` と :component_file:`esp_tee/include/esp_tee_version.h` で定義され、``<major>.<minor>.<patch>~v<IDF major>.<IDF minor>.<IDF patch>`` の形式です （たとえば ``1.4.0~v6.3.0`` ）。TEE のバージョンは TEE のソースを識別し、接尾辞はビルドに使った ESP-IDF のリリースを識別します。

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - TEE のバージョン
     - ESP-IDF のリリース系列
   * - ``1.0.x``
     - v5.5
   * - ``1.1.x``
     - v6.0
   * - ``1.2.x``
     - v6.1
   * - ``1.3.x``
     - v6.2
   * - ``1.4.x``
     - v6.3

.. note::

    TEE ファームウェアのバージョンは、:ref:`TEE のアンチロールバック <tee-anti-rollback>` で使う TEE の *セキュアバージョン* とは別のものです。

再現可能なビルドとコードハッシュ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

TEE バイナリは、REE アプリケーションの設定にかかわらず再現可能にビルドされます。同じ ESP-IDF のリリース、ターゲット、TEE の設定であれば、常にバイト単位で同一の ``esp_tee.bin`` が生成されます。

コンパイルされた TEE のコードを変えるオプション （たとえばコンパイラーの最適化レベルとアサーションのレベル、ログの詳細度、セキュアブート） は TEE の設定の一部であり、したがってイメージとそのコードハッシュが変わります。

イメージには、パッケージングのメタデータ （フラッシュのモード、周波数、サイズ、チップリビジョンの範囲、バージョン文字列、ESP-IDF のバージョン、ELF ダイジェスト） が引き続き埋め込まれます。そのため、コンパイルされたコードが変わらなくても、このメタデータが変わるとイメージ全体の SHA-256 は変わります。

**コードハッシュ** は、イメージヘッダー、アプリ記述子、チェックサム、付加されたダイジェストを除き、イメージのセグメントだけを対象とするため、コンパイルされたコードを識別します。ビルド済みイメージから :component_file:`esp_tee/scripts/esp_tee_code_hash/esp_tee_code_hash.py` で計算でき、デバイスがアテステーショントークンで報告します （:doc:`アテステーション <tee-attestation>` を参照）。

.. _tee-limitations:

制限
----

- TEE 内のマルチタスクはサポートされていません。セキュアサービスコールは順番に処理され、新しい要求は進行中の呼び出しが完了するまで保留のままです。
- TEE がフラッシュへアクセスしているあいだ、同時のフラッシュアクセスを防ぐため、スケジューラは停止し、IRAM にない割り込みはすべて無効になります。
- 次の機能は、まだサポートされていません。

  .. list::

      - :doc:`ライトスリープとディープスリープのモード <../../api-reference/system/sleep_modes>`
      :SOC_SPIRAM_SUPPORTED: - :doc:`外部 RAM （PSRAM） <../../api-guides/external-ram>`

- 次のペリフェラルは TEE 用に予約されており、REE からはアクセスできません。

  .. list::

      - Memory Monitor
      - Debug Assistant （領域の監視）
      - RISC-V Trace Encoder （``CONFIG_ESP_RISCV_TRACE_ENABLE`` を参照）
      :SOC_KEY_MANAGER_SUPPORT_KEY_DEPLOYMENT: - Key Manager と Hardware Unique Key （HUK）

アプリケーション例
------------------

:example:`security/tee` ディレクトリに例があり、各種の ESP-TEE セキュアサービスを紹介します。より詳しい情報は、各例の中の ``README.md`` ファイルを参照してください。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは、ESP-TEE に対応するチップの英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/security/tee/tee.html>`_
