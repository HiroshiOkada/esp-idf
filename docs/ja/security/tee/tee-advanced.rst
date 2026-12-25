:orphan:

ESP-TEE: 高度なトピック
=======================

:link_to_translation:`en:[English]`

.. _tee-detailed-architecture:

詳細なアーキテクチャ
--------------------

{IDF_TARGET_NAME} 上の ESP-TEE フレームワークは、RISC-V アーキテクチャが本来持つ機能と、Espressif 独自のハードウェアペリフェラル （次に示します） を使い、システムの分離を保証して安全な実行環境を実現します。

- RISC-V CPU が本来持つ機能

  * マシン （M） とユーザー （U） の特権レベル
  * PMP （物理メモリ保護、Physical Memory Protection）
  * PMA （物理メモリ属性、Physical Memory Attributes）

- Espressif 独自のハードウェア

  * APM （アクセス許可管理、Access Permission Management） ペリフェラル

これらの構成要素をあわせることで、{IDF_TARGET_NAME} SoC はチップのハードウェアリソース （内部メモリ、外部メモリ、ペリフェラル） とソフトウェアリソースを、マシン （M） モードとユーザー （U） モードの 2 つのモードへ割り当てられます。CPU はこれらのモードを切り替えられ、TEE はより高い特権の M モードで、REE はより低い特権の U モードで動作します。

    .. figure:: ../../../_static/esp_tee/esp_tee_arch.png
        :align: center
        :scale: 90%
        :alt: {IDF_TARGET_NAME} の ESP-TEE アーキテクチャ
        :figclass: align-center

        {IDF_TARGET_NAME} の ESP-TEE アーキテクチャ

起動フロー
^^^^^^^^^^

ESP-TEE を有効にすると、:doc:`アプリケーションの起動フロー <../../api-guides/startup>` は少し変わります。リセット後、第 2 段階ブートローダーは起動デバイスから TEE イメージとアプリケーションイメージの両方を読み込みます。その後、制御は TEE へ渡されます。TEE はメモリ、割り込み、ペリフェラルのアクセス設定を構成してから、U モードの REE へ切り替えてアプリケーションイメージを実行します。

    .. figure:: ../../../_static/esp_tee/esp_tee_boot_seq.png
        :align: center
        :scale: 65%
        :alt: {IDF_TARGET_NAME} の ESP-TEE の起動シーケンス
        :figclass: align-center

        {IDF_TARGET_NAME} の ESP-TEE の起動シーケンス

分離: ハードウェア
^^^^^^^^^^^^^^^^^^

RISC-V: 特権レベル
~~~~~~~~~~~~~~~~~~

RISC-V アーキテクチャでは、各ハードウェアハート （hart） は特定の特権レベルで動作します。特権レベルは、1 つ以上の制御状態レジスタ （CSR） 内のモードとして定義されます。これらの特権レベルは保護の手段として働き、ソフトウェアスタック内の異なる構成要素を分離します。現在の特権モードで許可されていない操作の実行や資産へのアクセスを試みると、例外が発生します。M モードは最も高い特権を持ち、M モードで動作するコードはマシン実装への低水準のアクセスを持つため、通常は本質的に信頼されます。

詳細は `RISC-V Instruction Set Manual Volume II: Privileged Architecture, Version 1.10 <https://docs.riscv.org/reference/isa/v1.10/_attachments/riscv-privileged.pdf>`_ を参照してください。

物理メモリ保護（PMP）と物理メモリ属性（PMA）チェッカー
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

{IDF_TARGET_NAME} 向けの ESP-TEE フレームワークは、物理メモリ保護 （PMP） や物理メモリ属性 （PMA） チェッカーなど、RISC-V アーキテクチャの機能を活用し、TEE と REE のコンテキストにおけるシステムメモリ （内部 SRAM と外部フラッシュ） へのアクセスを管理します。

PMP ユニットにより、M モードのソフトウェアは必要なメモリ領域のアクセス特権 （読み出し、書き込み、実行） を設定できます。この仕組みは、システムの既定の方針に従い、TEE と REE のあいだでリソースを分離し、安全なアクセス制御を保証します。

PMAC ユニットは、設定可能なメモリタイプや、必要なメモリ領域向けにカスタマイズできる属性など、追加の許可検査を提供してセキュリティを高めます。

詳細は *{IDF_TARGET_NAME} Technical Reference Manual* の *Physical Memory Protection* と *Physical Memory Attribute (PMA) Checker* [`PDF <{IDF_TARGET_TRM_EN_URL}#riscvcpu>`__] を参照してください。

アクセス許可管理（APM）
~~~~~~~~~~~~~~~~~~~~~~~

アクセス許可管理 （APM） モジュールは、システムメモリとペリフェラルの両方について TEE と REE の分離を強制するために設計された、{IDF_TARGET_NAME} のハードウェアペリフェラルです。主に 2 つの構成要素からなり、TEE コントローラーと APM コントローラーがそれぞれ専用のレジスタを持ちます。TEE 関連のレジスタは、各マスター （メモリにアクセスするマスターとして動作する HP CPU や DMA など） のセキュリティモードを設定するために使います。APM 関連のレジスタは、各セキュリティモードのアクセス許可とアクセスアドレス範囲を指定するために使います。

APM は、PMP と PMA の仕組みでは不足する領域で、システムの分離を強化します。PMP／PMA のエントリ数には限りがあり、これらの仕組みでは低電力コアや GDMA などの他のマスターによるアクセスを制御できません。

詳細は *{IDF_TARGET_NAME} Technical Reference Manual* の *Permission Control (PMS)* [`PDF <{IDF_TARGET_TRM_EN_URL}#permctrl>`__] を参照してください。

.. note::

    {IDF_TARGET_NAME} では、アクセス許可管理 （APM） と物理メモリ保護 （PMP） が、あわせて許可制御 （PMS） の役割を果たします。

分離: 対象
^^^^^^^^^^

内部メモリ（SRAM）
~~~~~~~~~~~~~~~~~~

HP SRAM の末尾の領域は TEE 用に予約され、TEE のコード実行と、スタックやヒープを含む実行時データの格納に割り当てられます。SRAM 内のすべてのメモリ領域の許可は PMP が管理し、TEE が設定します。

REE のメモリは IRAM （テキスト: 読み出し／実行） と DRAM （データ: 読み出し／書き込み） に分割され、その境界は PMP が制御します。
一方、TEE のメモリは IRAM と DRAM に分割され、その境界は PMA が強制します。

    .. figure:: ../../../_static/esp_tee/esp_tee_memory_layout.png
        :align: center
        :scale: 80%
        :alt: {IDF_TARGET_NAME} の ESP-TEE のメモリマップ
        :figclass: align-center

        {IDF_TARGET_NAME} の ESP-TEE のメモリマップ

外部メモリ（フラッシュ）
~~~~~~~~~~~~~~~~~~~~~~~~

外部フラッシュの指定されたパーティションは TEE 用に予約され、XIP による TEE のコード実行、セキュアストレージ、OTA データなど、さまざまな用途に使われます。PMS はこれらのパーティションを不正なアクセスから保護します。APM モジュールが MMU と SPI1 コントローラーのレジスタを保護し、PMP がキャッシュを保護します。

.. figure:: ../../../_static/esp_tee/esp_tee_flash_layout.png
    :align: center
    :scale: 80%
    :alt: {IDF_TARGET_NAME} の ESP-TEE のフラッシュメモリマップ
    :figclass: align-center

    {IDF_TARGET_NAME} の ESP-TEE のフラッシュメモリマップ

.. _tee-flash-prot-scope:

**フラッシュ保護 - 仮想アクセスと物理アクセス**

フラッシュメモリ保護の主なインターフェースは、フラッシュメモリへの仮想アクセスを提供する SPI0 に接続されたキャッシュと、物理アクセスを提供する SPI1 コントローラーです。既定では、キャッシュと MMU レジスタは PMS によって保護され、REE から TEE 関連のフラッシュパーティションへの仮想アクセスはできません。

:doc:`フラッシュ暗号化 <../flash-encryption>` が有効な場合でも、REE は SPI1 経由で TEE のフラッシュ領域にアクセスできますが、読み出しは暗号化されたデータを返します。REE も TEE もフラッシュ暗号化鍵へ直接アクセスできないため、攻撃者が直接読み出して TEE の内容を推測することは防げます。

さらに :ref:`セキュアブート <secure_boot-guide>` が有効なら、TEE ファームウェアへの不正な変更は起動時に検出され、署名検証は失敗します。したがって、フラッシュ暗号化とセキュアブートの組み合わせは、ほとんどのアプリケーションに適した堅牢な保護を提供します。
ただし、TEE ファームウェアの完全性は保護されますが、他の TEE パーティション （たとえば :doc:`セキュアストレージ <tee-sec-storage>` や :ref:`TEE OTA データ <tee-ota-data-partition>` ） は、直接書き込みによって変更できる点に注意してください。

より強い分離が必要な場合は ``CONFIG_SECURE_TEE_EXT_FLASH_MEMPROT_SPI1`` を有効にできます。これにより、REE から SPI1 経由で TEE のフラッシュ領域へアクセスすることは完全にブロックされます。この設定では、SPI フラッシュの読み出し、書き込み、消去はすべて TEE へのサービスコール経由になります。セキュリティは高まりますが、性能上のオーバーヘッドがいくらか生じます。

次の表は、:doc:`../../api-reference/storage/partition` を使い、1 MB のパーティションを 256 バイト単位で読み書きしたおよその時間です。ESP-TEE と ``CONFIG_SECURE_TEE_EXT_FLASH_MEMPROT_SPI1`` の設定が与える影響を示します。

.. list-table:: フラッシュ保護: 性能への影響
   :header-rows: 1

   * - 条件
     - 読み出し (ms)
     - 読み出し Δ (ms)
     - 読み出し Δ (%)
     - 書き込み (ms)
     - 書き込み Δ (ms)
     - 書き込み Δ (%)
   * - ESP-TEE 無効
     - 262.01
     - —
     - —
     - 3394.23
     - —
     - —
   * - ESP-TEE 有効
     - 279.86
     - +17.85
     - +6.81%
     - 3415.64
     - +21.41
     - +0.63%
   * - ESP-TEE + SPI1 保護
     - 359.73
     - +97.72
     - +37.33%
     - 3778.65
     - +384.42
     - +11.32%

ペリフェラル
~~~~~~~~~~~~

次のペリフェラルは APM モジュールで保護され、TEE だけがアクセスできます。REE からこれらのペリフェラルへ直接アクセスすると、例外が発生します。REE からのアクセスがシステムのセキュリティを損なったり、セキュアストレージやアテステーションなどのセキュアサービスを妨げたりする可能性があるため、これらのペリフェラルが保護対象に選ばれています。

.. list::

    - アクセス許可管理 （APM） ペリフェラル
    - 割り込みコントローラー
    - TEE のセキュアストレージが使う eFuse キーブロック （リリースモード）
    - ブラウンアウト検出器
    - スーパーウォッチドッグタイマー （SWDT）
    - Memory Monitor
    - RISC-V Trace Encoder
    :SOC_KEY_MANAGER_SUPPORT_KEY_DEPLOYMENT: - Key Manager と Hardware Unique Key （HUK） モジュール
    :SOC_AES_SUPPORTED: - AES アクセラレータ
    :SOC_SHA_SUPPORTED: - SHA アクセラレータ
    :SOC_ECC_SUPPORTED: - ECC アクセラレータ
    :SOC_HMAC_SUPPORTED: - ハッシュベースのメッセージ認証符号 （HMAC） モジュール

.. note::

    次のペリフェラルは、今後のリリースで保護される予定です。

    .. list::

        :SOC_MPI_SUPPORTED: - MPI アクセラレータ （RSA）
        :SOC_ECDSA_SUPPORTED: - ECDSA アクセラレータ
        :SOC_DIG_SIGN_SUPPORTED: - デジタル署名モジュール

ファームウェア
^^^^^^^^^^^^^^

TEE ファームウェアは、主に内部のセキュア SRAM から読み込まれて実行されます。ただし SRAM の容量には限りがあるため、TEE ファームウェアの一部は、REE からのアクセスが保護された専用の外部フラッシュパーティションに格納され、そこから実行されます。このファームウェアは、システムを安全に構成し、内部メモリと外部メモリ、およびペリフェラルの分離と保護を保証します。

システムの初期化
~~~~~~~~~~~~~~~~

TEE は、SoC のリソースについて次のような安全な初期化を行います。

    * TEE のベクタテーブル、指定されたセキュア割り込み、および REE へ委譲する割り込みの設定
    * TEE と REE の分離境界を、次の設定によって構成します。

        - 内部メモリ （命令／DRAM） と外部メモリ （フラッシュ） 向けの RISC-V PMP／PMA
        - ペリフェラル （AES、SHA、eFuse、MMU など） 向けの APM

    * TEE のヒープの登録

割り込み
~~~~~~~~

TEE と REE はそれぞれ独自のベクタテーブルを持ち、セキュア割り込み専用の割り込みピンが 1 つあります。TEE の割り込みは、常に REE の割り込みより高い優先度が与えられます。TEE ファームウェアは、セキュアでペリフェラル固有の割り込みハンドラーを登録する API を提供します。

割り込みの状態に応じて、割り込みは現在の実行環境のベクタテーブル内で処理されるか、特権の切り替えを引き起こして、もう一方の環境のベクタテーブルへ処理が移されます。割り込み処理には、次の表に示す 4 つの場合が考えられます。

もう一方の実行環境で割り込みが処理されると、実行は割り込みが最初に発生した環境へ戻ります。

.. list-table::
   :header-rows: 1
   :widths: 43 57

   * - 場合
     - 説明
   * - TEE で動作中の TEE 割り込み
     - M モード例外ハンドラーで TEE 内にトラップします
   * - REE で動作中の REE 割り込み
     - U モード例外ハンドラーで REE 内にトラップします
   * - REE で動作中の TEE 割り込み
     - M モード例外ハンドラーで TEE 内にトラップし、処理後に REE へ戻ります
   * - TEE で動作中の REE 割り込み
     - M モード例外ハンドラーで TEE 内にトラップし、REE の U モード例外ハンドラーへジャンプして、処理後に TEE へ戻ります

.. seqdiag::
    :caption: ESP-TEE: REE 内で発生する TEE 割り込みの処理
    :align: center

    seqdiag esp_tee_m_u_intr {
        activation = none;
        node_width = 120;
        node_height = 80;
        edge_length = 500;
        default_shape = roundedbox;
        default_fontsize = 12;

        REE  [label = "REE\n（ユーザーモード）"];
        TEE  [label = "TEE\n（マシンモード）"];

        === REE 内の TEE 割り込み ===
        REE -> REE[label = "REE ソフトウェアの\n実行"];
        REE -> TEE [label = "TEE 割り込み", rightnote = "M モードの\n例外ハンドラーへジャンプ"];
        TEE -> TEE [rightnote = "U モードのコンテキストを保存\nM モードの\n割り込みスタックへ切り替え"];
        TEE -> TEE [label = "サービスルーチン"];
        TEE -> REE [label = "REE へ戻る", rightnote = "U モードのコンテキストを復元\n（mret 命令）"];
        REE -> REE[label = "REE ソフトウェアの\n実行"];
    }


.. figure:: ../../../_static/esp_tee/esp_tee_intr_handling.png
    :align: center
    :alt: ESP-TEE: 割り込み処理
    :figclass: align-center

    ESP-TEE: TEE 内で発生する REE 割り込みの処理


セキュアサービス
----------------

実行フロー
^^^^^^^^^^

セキュアサービスコールのインターフェースにより、REE アプリケーションは信頼された （TEE の） 操作を要求でき、セキュアサービスのディスパッチャー関数が起動します。ディスパッチャーは入力パラメータを解析し、呼び出すサービスを特定して、適切なサービスハンドラーへ要求を転送します。

ディスパッチャーは TEE への入口として、セキュアサービスコールを管理します。要求を受け取ると、入力引数を処理し、要求されたサービスを実行します。

セキュアサービスが完了すると、ディスパッチャーは復帰処理を行い、特権を切り替えて、元の呼び出し位置で REE に制御を戻します。特権レベルは、セキュアサービスディスパッチャーの前処理と後処理の一部として切り替わります。

.. seqdiag::
    :caption: ESP-TEE: セキュアサービスコールのトレース
    :align: center

    seqdiag esp_tee_ss_call_trace {
        activation = none;
        node_width = 120;
        node_height = 80;
        edge_length = 500;
        default_shape = roundedbox;
        default_fontsize = 12;


        REE  [label = "REE\n（ユーザーモード）"];
        TEE  [label = "TEE\n（マシンモード）"];

        === セキュアサービスコールのインターフェース ===
        REE -> REE[label = "REE ソフトウェアの\n実行"];
        REE -> TEE [label = "セキュアサービスコール", rightnote = "（ecall 命令）\nM モード例外ハンドラーへジャンプ"];
        TEE -> TEE [leftnote = "U モードのコンテキストを保存\nM モードのスタックへ切り替え\nU モード割り込みの委譲を無効化"];
        TEE -> TEE [label = "セキュアサービスの\n実行"];
        TEE -> REE [label = "REE へ戻る", rightnote = "U モードのコンテキストを復元\nU モード割り込みの委譲を有効化\n（mret 命令）"];
        REE -> REE[label = "REE ソフトウェアの\n実行"];
    }

セキュアサービスコールのインターフェース API :cpp:func:`esp_tee_service_call` の呼び出し規約は、次のとおりです。

.. list-table:: セキュアサービスの呼び出し規約
   :widths: 15 20 40
   :header-rows: 1

   * - **引数**
     - **型**
     - **説明**
   * - ``arg0``
     - ``uint8_t``
     - 入力: セキュアサービスへ渡す入力引数の数
   * - ``arg1``
     - ``tee_secure_service_t``
     - 入力: セキュアサービスの ID
   * - ``arg2`` - ``arg9``
     - ``uint32_t``
     - 入力: セキュアサービスへの引数
   * - ``val``
     - ``uint32_t``
     - 出力: セキュアサービスからの戻り値

.. note::

    - API の IRAM セーフな変種である :cpp:func:`esp_tee_service_call_with_noniram_intr_disabled` は、実行環境を切り替える前にスケジューラーを停止し、IRAM に常駐しない割り込みをすべて無効にします。

    - これは、SPI1 バス経由のフラッシュアクセスのようにフラッシュキャッシュが無効になる操作のあいだ、複数の主体がフラッシュへ同時にアクセスするのを防ぐために不可欠です。


.. _custom-secure-services:

カスタムのセキュアサービスの追加
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

カスタムのサービスコールで ESP-TEE フレームワークを拡張するには、次の手順に従います。

1. カスタムのサービスコールテーブルを作成する
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

カスタムのサービスコールを定義するコンポーネントを用意し、そのコンポーネント内に ``.yml`` ファイルを作成します。

.. code-block:: bash

   touch <path/to/yml/file>/custom_srvcall.yml

カスタムのサービスコールのエントリを、次の形式で ``.yml`` ファイルへ追加します。

.. code-block:: yaml

  secure_services:
  - family: <api_family>
    entries:
      - id: <service_call_number>
        type: custom
        function: <function_name>
        args: <arguments_count>

**記述例**

.. code-block:: yaml

  secure_services:
    - family: example
      entries:
        - id: 300
          type: custom
          function: example_sec_serv_aes_op
          args: 5


- ``300``: 一意のサービスコール番号
- ``custom``: カスタムのサービスコール種別
- ``example_sec_serv_aes_op``: 関数名
- ``5``: 引数の数

カスタムのサービスコール番号が、``components/esp_tee/scripts/<chip>/sec_srv_tbl_default.yml`` の既定のサービスコールテーブルと衝突しないようにしてください。ESP32-S3 にはこの表がありません。ESP-TEE フレームワークは、カスタムのサービスコールテーブルを既定のテーブルとあわせて解析し、アプリケーションで使う関連ヘッダーファイルを生成します。

2. サービスコールの実装を定義する
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

TEE 内に、カスタムのサービスコールに対応する関数を定義します。REE が関連付けられた番号でサービスを呼び出すたびに、この関数が実行されます。

**実装例**

.. code-block:: c

   int _ss_custom_sec_srv_op(void *arg)
   {
       // Perform the intended task
       return 0;
   }

関数名は、名前の前に接頭辞 ``_ss_`` を付け、``.yml`` ファイルで指定した名前と一致している必要があります。

参考として、既定のサービスコール関数はすべて :component_file:`このファイル <esp_tee/subproject/main/core/esp_secure_services.c>` で定義されています。

3. ビルドシステムの変更
~~~~~~~~~~~~~~~~~~~~~~~

**カスタムコンポーネント側**

カスタムのサービスコールを定義するコンポーネントに、CMake ファイル （たとえば ``custom_sec_srv.cmake`` ） を用意します。次の設定を追加します。

#. サービスコールテーブルを既定のテーブルへ追加します

   .. code-block:: cmake

     idf_build_set_property(CUSTOM_SECURE_SERVICE_YAML ${CMAKE_CURRENT_LIST_DIR}/custom_srvcall.yml APPEND)

#. ``esp_tee`` サブプロジェクトが使えるように、カスタムコンポーネントのディレクトリと名前を設定します

   .. code-block:: cmake

     get_filename_component(directory "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE DIRECTORY)
     idf_build_set_property(CUSTOM_SECURE_SERVICE_COMPONENT_DIR ${directory} APPEND)

     get_filename_component(name ${CMAKE_CURRENT_LIST_DIR} NAME)
     idf_build_set_property(CUSTOM_SECURE_SERVICE_COMPONENT ${name} APPEND)

#. カスタムコンポーネントの ``CMakeLists.txt`` を定義します

   .. code-block:: cmake

      idf_build_get_property(esp_tee_build ESP_TEE_BUILD)

      if(esp_tee_build)
      ## Headers, sources and dependent components for the TEE-build
      else()
      ## Headers, sources and dependent components for the REE-build
      endif()

      idf_component_register(...)

**プロジェクト側**

プロジェクトの最上位の ``CMakeLists.txt`` を変更し、``project()`` コマンドを呼び出す前に ``custom_sec_srv.cmake`` ファイルをインクルードします。

.. code-block:: cmake

  include(<path/to/component>/custom_sec_srv.cmake)

  project(your_project_name)

.. note::

    詳細は :example:`tee_basic <security/tee/tee_basic>` の例を参照してください。

ユニットテスト
--------------

ESP-TEE フレームワークは、ターゲット上で専用のユニットテストを実行するために、:doc:`ESP-IDF の pytest <../../contribute/esp-idf-tests-with-pytest>` フレームワークを使います。テストアプリケーションには、次に挙げるモジュールを対象とするテストケースが含まれ、``components`` ディレクトリの :component:`esp_tee/test_apps` にあります。

- セキュアサービスコールのインターフェース
- 割り込みと例外処理
- 特権違反
- 暗号操作
- TEE OTA 更新
- セキュアストレージ
- アテステーション

テストをローカルで実行する手順は、:ref:`こちら <run_the_tests_locally>` を参照してください。たとえば、利用可能なすべての ``sdkconfig`` ファイルを使って {IDF_TARGET_NAME} 向けの TEE テストスイートを実行する場合 （ESP-IDF のセットアップが済んでいる前提です）、次の手順を実行します。

.. code-block:: bash

  $ cd components/esp_tee/test_apps/tee_test_fw
  $ idf.py build
  $ pytest --target <target>
