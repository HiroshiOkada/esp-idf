*******************
外部 RAM のサポート
*******************

:link_to_translation:`en:[English]`

.. toctree::
    :maxdepth: 1

はじめに
========

{IDF_TARGET_PSRAM_VADDR_SIZE:default="Value not updated", esp32="4 MB", esp32s2="10.5 MB", esp32s3="32 MB", esp32p4="64 MB"}

{IDF_TARGET_NAME} には、チップ上のほかの回路と同じダイにある、数百キロバイトの内部 RAM があります。用途によっては足りないことがあるため、{IDF_TARGET_NAME} は外部 PSRAM（擬似スタティック RAM）メモリ用に、最大 {IDF_TARGET_PSRAM_VADDR_SIZE} の仮想アドレスを使えます。外部メモリはメモリマップに組み込まれ、いくつかの制限のもとで、内部データ RAM と同じように使えます。

.. only:: esp32s3

    {IDF_TARGET_PSRAM_VADDR_SIZE} の仮想アドレスは、フラッシュの命令と rodata と共有されます。

ハードウェア
============

{IDF_TARGET_NAME} は、SPI フラッシュチップと並列に接続された PSRAM に対応しています。{IDF_TARGET_NAME} は数種類の RAM チップに対応できますが、現在の ESP-IDF が対応しているのは Espressif ブランドの PSRAM チップ（ESP-PSRAM32、ESP-PSRAM64 など）だけです。

.. note::

    .. only:: esp32

        PSRAM チップには 1.8 V のものと 3.3 V のものがあります。PSRAM チップの動作電圧は、フラッシュ部品の動作電圧と一致している必要があります。動作電圧は、PSRAM チップと {IDF_TARGET_NAME} デバイスのデータシートを参照してください。1.8 V の PSRAM チップの場合は、起動時に MTDI ピンを High にするか、VDD_SIO レベルを常に 1.8 V にするよう {IDF_TARGET_NAME} の eFuse をプログラムしてください。これを行わないと、PSRAM やフラッシュチップを損傷することがあります。

    .. only:: esp32s2 or esp32s3

        PSRAM チップには 1.8 V のものと 3.3 V のものがあります。PSRAM チップの動作電圧は、フラッシュ部品の動作電圧と一致している必要があります。動作電圧は、PSRAM チップと {IDF_TARGET_NAME} デバイスのデータシートを参照してください。1.8 V の PSRAM チップの場合は、起動時に GPIO45 のストラップピンを High にするか、VDD_SPI レベルを常に 1.8 V にするよう {IDF_TARGET_NAME} の eFuse をプログラムしてください。これを行わないと、PSRAM やフラッシュチップを損傷することがあります。

    .. only:: esp32p4

        PSRAM チップには 1.8 V のものと 3.3 V のものがあります。動作電圧は、PSRAM チップと {IDF_TARGET_NAME} デバイスのデータシートを参照してください。

        既定では、PSRAM はオンチップの LDO2 から給電されます。``CONFIG_ESP_LDO_CHAN_PSRAM_DOMAIN`` で、LDO チャンネルを切り替えられます。この値を -1 にすると外部電源を使い、オンチップの LDO は使われません。既定では、LDO に接続された PSRAM の電圧は、使用する Espressif モジュールに基づいて正しい電圧に設定されます。Espressif モジュールを使わない場合でも、``CONFIG_ESP_LDO_VOLTAGE_PSRAM_DOMAIN`` で LDO の出力電圧を選べます。外部電源を使う場合、このオプションはありません。

.. note::

    Espressif は、互換性のある PSRAM とフラッシュを統合し、製品の PCB にそのまま実装できるモジュールと、システムインパッケージのチップの両方を製造しています。詳細は Espressif の Web サイトを参照してください。カスタムの PSRAM チップを使う場合、ESP-IDF SDK はそれに対応していないことがあります。

SoC またはモジュールのピンを外部 PSRAM チップへ接続する具体的な方法は、SoC またはモジュールのデータシートを参照してください。

.. _external_ram_config:


外部 RAM を設定する
===================

.. note::

    ``SPI RAM`` の設定オプションは、ビルドに ``esp_psram`` コンポーネントが含まれている場合にだけ使えます。プロジェクトに ``SPI RAM`` を含めるには、``idf_component_register`` でコンポーネントを登録するときに、``REQUIRES`` または ``PRIV_REQUIRES`` の依存関係として ``esp_psram`` コンポーネントを追加してください。

ESP-IDF は、アプリケーションでの外部 RAM の使用に完全に対応しています。起動時に外部 RAM が初期化されると、ESP-IDF は外部 RAM をいくつかの方法で組み込むように設定できます。

.. list::

    * :ref:`external_ram_config_memory_map`
    * :ref:`external_ram_config_capability_allocator`
    * :ref:`external_ram_config_malloc` （既定）
    * :ref:`external_ram_config_bss`
    * :ref:`external_ram_config_noinit`
    :SOC_SPIRAM_XIP_SUPPORTED: * :ref:`external_ram_config_xip`

.. _external_ram_config_memory_map:


{IDF_TARGET_NAME} のメモリマップへ RAM を組み込む
-------------------------------------------------

``CONFIG_SPIRAM_USE`` から ``Integrate RAM into memory map`` を選ぶと、このオプションを選択できます。

これは、外部 RAM を組み込むための最も基本的なオプションです。多くの場合、より高度な別のオプションが必要になります。

ESP-IDF の起動中に、外部 RAM はデータの仮想アドレス空間へマップされます。アドレス空間は動的に割り当てられます。長さは、PSRAM のサイズと、利用可能なデータの仮想アドレス空間のサイズのうち、小さい方になります。

アプリケーションは、この領域へのポインタを作ることで、外部メモリにデータを手動で置けます。したがって、アプリケーションが外部メモリを使う場合、外部 RAM の管理はすべてアプリケーションの責任です。バッファの使用を調整したり、破壊を防いだりします。

PSRAM へのアクセスは、ESP-IDF のヒープメモリアロケータで行うことを推奨します（次の章を参照）。

.. _external_ram_config_capability_allocator:


外部 RAM を機能アロケータへ追加する
------------------------------------

``CONFIG_SPIRAM_USE`` から ``Add RAM to heap_caps allocator (malloc() stays internal by default)`` を選ぶと、このオプションを選択できます。

有効にすると、メモリはデータの仮想アドレス空間へマップされ、``MALLOC_CAP_SPIRAM`` を使って :doc:`機能に基づくヒープメモリアロケータ </api-reference/system/mem_alloc>` にも追加されます。このメモリには ``MALLOC_CAP_DEFAULT`` の印も付くため、``heap_caps_malloc(size, MALLOC_CAP_DEFAULT)`` のような呼び出しが PSRAM のポインタを返すことはあります。

外部 RAM から明示的にメモリを割り当てるには、プログラムが ``heap_caps_malloc(size, MALLOC_CAP_SPIRAM)`` を呼びます。使い終わったメモリは、通常の ``free()`` 関数で解放できます。

このモードでは、標準の ``malloc()`` は別の既定の割り当て方針を使うため、既定では外部 RAM から割り当てません。

.. _external_ram_config_malloc:


malloc() で外部 RAM を提供する
------------------------------

``CONFIG_SPIRAM_USE`` から ``Make RAM allocatable using malloc() as well`` を選ぶと、このオプションを選択できます。これは既定のオプションです。

この場合、メモリは前のオプションで説明したように機能アロケータへ追加されます。それに加えて、標準の ``malloc()`` 関数が返せる RAM のプールにも追加されます。

これにより、``heap_caps_malloc(..., MALLOC_CAP_SPIRAM)`` を使うようにコードを書き換えなくても、どのアプリケーションでも外部 RAM を使えます。

追加の設定項目 ``CONFIG_SPIRAM_MALLOC_ALWAYSINTERNAL`` で、1 回の割り当てが外部メモリを優先するサイズのしきい値を設定できます。

- しきい値以下のサイズを割り当てるときは、アロケータはまず内部メモリを試します。
- しきい値より大きいサイズを割り当てるときは、アロケータはまず外部メモリを試します。

優先する内部メモリまたは外部メモリの適切なブロックがない場合、アロケータはもう一方の種類のメモリを試します。

一部のバッファは内部メモリにしか割り当てられないため、2 つ目の設定項目 ``CONFIG_SPIRAM_MALLOC_RESERVE_INTERNAL`` は、起動時（PSRAM の初期化後の ``main_task`` 内）に、DMA に使える内部メモリのプールを予約します。プールは通常の内部ヒープから malloc され、別のヒーププールとして再登録されます。

予約されたプールは、ヒープ機能の優先度の仕組みを使います。

- **中程度の優先度** — ``MALLOC_CAP_DMA``: 明示的な DMA の ``heap_caps_malloc()`` 要求は、このプールから優先的に満たされます。
- **低い優先度** — ``MALLOC_CAP_DEFAULT | MALLOC_CAP_INTERNAL``: 汎用の、または内部メモリに割り当てられる確保は、より高い優先度で一致する機能を持つほかのヒープを使い切ったあとでのみ、このプールを使えます。

``malloc()`` は、内部メモリを先に試すとき、``MALLOC_CAP_DEFAULT`` を低い優先度でしか提供しないヒープを飛ばします（``CONFIG_SPIRAM_MALLOC_ALWAYSINTERNAL`` を参照）。そのため、通常の条件ではこのプールから割り当てません。外部 RAM を含むほかのメモリをすべて使い切ったあとでのみ、このプールへフォールバックします。

.. _external_ram_config_bss:

.bss セグメントを外部メモリに置けるようにする
----------------------------------------------

``CONFIG_SPIRAM_ALLOW_BSS_SEG_EXTERNAL_MEMORY`` にチェックを入れると、このオプションを有効にできます。

有効にすると、PSRAM がマップされるデータの仮想アドレス空間の領域が、lwIP、net80211、libpp、wpa_supplicant、bluedroid の ESP-IDF ライブラリの、ゼロ初期化データ（BSS セグメント）の保存に使われます。

マクロ ``EXT_RAM_BSS_ATTR`` を、ゼロ以外の値で初期化されていない静的宣言に適用すると、内部 BSS セグメントから外部 RAM へ追加のデータを移せます。

リンカフラグメントスキーム ``extram_bss`` を使うと、コンポーネントまたはライブラリの BSS セクションを外部 RAM に置くこともできます。

このオプションは、BSS セグメントが使う内部の静的メモリを減らします。

残りの外部 RAM も、上に示した方法で機能ヒープアロケータへ追加できます。

.. _external_ram_config_noinit:

.noinit セグメントを外部メモリに置けるようにする
------------------------------------------------

``CONFIG_SPIRAM_ALLOW_NOINIT_SEG_EXTERNAL_MEMORY`` にチェックを入れると、このオプションを有効にできます。有効にすると、PSRAM がマップされるデータの仮想アドレス空間の領域が、初期化されないデータの保存に使われます。このセグメントに置かれた値は、起動時や再起動時でも初期化も変更もされません。

マクロ ``EXT_RAM_NOINIT_ATTR`` を適用すると、データを内部の NOINIT セグメントから外部 RAM へ移せます。残りの外部 RAM は、上に示した方法 :ref:`external_ram_config_capability_allocator` で、機能ヒープアロケータへ引き続き追加できます。

.. only:: SOC_SPIRAM_XIP_SUPPORTED

    .. only:: esp32s2 or esp32s3

        フラッシュ内の命令を PSRAM へ移す
        ----------------------------------

        ``CONFIG_SPIRAM_FETCH_INSTRUCTIONS`` オプションを使うと、フラッシュの ``.text`` セクション（命令用）を PSRAM に置けます。

        ``CONFIG_SPIRAM_FETCH_INSTRUCTIONS`` オプションを有効にすると、次のようになります。

        - システムの起動時に、フラッシュの ``.text`` セクションの命令が PSRAM へ移されます。

        - それらの命令に対応する仮想メモリ範囲も、PSRAM へ再マップされます。

        フラッシュ内の読み取り専用データを PSRAM へ移す
        ------------------------------------------------

        ``CONFIG_SPIRAM_RODATA`` オプションを使うと、フラッシュの ``.rodata`` セクション（読み取り専用データ用）を PSRAM に置けます。

        ``CONFIG_SPIRAM_RODATA`` オプションを有効にすると、次のようになります。

        - システムの起動時に、フラッシュの ``.rodata`` セクションの内容が PSRAM へ移されます。

        - それらの rodata に対応する仮想メモリ範囲も、PSRAM へ再マップされます。

        .. _external_ram_config_xip:

        PSRAM からの Execute In Place (XiP)
        ------------------------------------

        ``CONFIG_SPIRAM_XIP_FROM_PSRAM`` は、``CONFIG_SPIRAM_FETCH_INSTRUCTIONS`` と ``CONFIG_SPIRAM_RODATA`` の両方を選ぶための補助オプションです。

        PSRAM からの XiP の利点は、次のとおりです。

        - PSRAM のアクセス速度はフラッシュのアクセスより速いことがあり、アプリケーション全体の性能が良くなることがあります。たとえば、PSRAM が Octal モード（8 線 PSRAM）で 80 MHz に設定されている場合、80 MHz に設定された Quad フラッシュ（4 線フラッシュ）より高速です。

        - SPI1 のフラッシュ操作中にキャッシュが無効にならないため、SPI1 のフラッシュ操作中のコード実行性能が最適化されます。この期間にアクセスされる可能性のある ISR、ISR コールバック、データは、内部 RAM に置く必要がありません。そのため、内部 RAM の使用量を最適化できます。この機能は、スループットの高いペリフェラルを扱うアプリケーションで、SPI1 のフラッシュ操作中の性能を高めるのに役立ちます。

        :example:`system/xip_from_psram` は、PSRAM からの XiP の使い方を示します。内部 RAM の使用量を最適化し、ユーザーの呼び出しによるフラッシュ操作（フラッシュの消去、読み出し、書き込みなど）の間にキャッシュが無効になることを避けます。

    .. only:: not (esp32s2 or esp32s3)

        .. _external_ram_config_xip:

        PSRAM からの Execute In Place (XiP)
        ------------------------------------

        ``CONFIG_SPIRAM_XIP_FROM_PSRAM`` オプションは、PSRAM からの Execute In Place (XiP) 機能を有効にします。このオプションを使うと、通常はフラッシュに置かれるセクション、つまり命令用の ``.text`` と読み取り専用データ用の ``.rodata`` が、PSRAM に読み込まれます。

        このオプションを有効にすると、SPI1 のフラッシュ操作中にキャッシュが無効になりません。そのため、SPI1 のフラッシュ操作中に実行する必要があるコードを、内部 RAM に置く必要はありません。

        .. only:: SOC_MMU_PER_EXT_MEM_TARGET

            {IDF_TARGET_NAME} のフラッシュと PSRAM は 2 つの別々の SPI バスを使うため、フラッシュの内容を PSRAM へ移すと、実際には PSRAM の MSPI バスの負荷が増えます。したがって、性能への正確な影響は、アプリが PSRAM をどう使うかによります。

            PSRAM バスは、フラッシュバスより高い速度で動作できます。たとえば、PSRAM が 200 MHz で動作する HEX（ESP32P4 上の 16 線 PSRAM）の場合、80 MHz で動作する Quad フラッシュ（4 線フラッシュ）より大幅に高速です。

            以前フラッシュに保存されていた命令とデータが頻繁にアクセスされない場合、このオプションを有効にすると性能が向上することがあります。このオプションがシステムにどう影響するかを評価するため、性能プロファイリングを行うことを推奨します。

制限
====

外部 RAM の使用には、次の制限があります。

.. list::

    - フラッシュキャッシュが無効なとき（たとえばフラッシュへ書き込んでいるとき）、外部 RAM にもアクセスできなくなります。外部 RAM からの読み出しや外部 RAM への書き込みは、不正なキャッシュアクセス例外になります。ESP-IDF が既定でタスクスタックを外部 RAM に割り当てないのは、これが理由でもあります（下記を参照）。

    :esp32s2: - 外部 RAM は、DMA トランザクション記述子の保存場所としても、読み書きする DMA 転送のバッファとしても使えません。そのため、外部 RAM が有効なときは、DMA と組み合わせて使うバッファを ``heap_caps_malloc(size, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL)`` で割り当て、標準の ``free()`` 呼び出しで解放してください。{IDF_TARGET_NAME} には外部 RAM との DMA を行うハードウェアサポートがありますが、ESP-IDF ではまだ対応していません。

    :esp32s3: - {IDF_TARGET_NAME} には外部 RAM との DMA を行うハードウェアサポートがありますが、制限はまだあります。

        :esp32s3: - DMA トランザクション記述子は PSRAM に置けません。
        :esp32s3: - DMA が外部 RAM にアクセスする帯域は非常に限られています。特に、コアが同時に外部 RAM へアクセスしようとしているときは限られます。
        :esp32s3: - Octal PSRAM では、``CONFIG_SPIRAM_SPEED`` を 120 MHz に設定できます。帯域は改善します。ただし、このオプションにはまだ制限があります。詳細は英語版の `対応しているすべての PSRAM のモードと速度 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/flash_psram_config.html#flash-psram-combination>`_ を参照してください。

    - 外部 RAM は、外部フラッシュと同じキャッシュ領域を使います。そのため、外部 RAM 内の頻繁にアクセスされる変数は、内部 RAM とほぼ同じ速さで読み書きできます。ただし、大きなデータの塊（32 KB を超えるもの）にアクセスすると、キャッシュが足りなくなり、速度は外部 RAM のアクセス速度まで落ちます。さらに、大きなデータの塊へのアクセスは、キャッシュされたフラッシュを「押し出す」ことがあり、その後のコード実行が遅くなることがあります。

    - 一般に、外部 RAM はタスクスタックのメモリとしては使われません。:cpp:func:`xTaskCreate` および同様の関数は、スタックとタスク TCB のために常に内部メモリを割り当てます。タスクスタックは、任意で外部 RAM に置けます。下記の :ref:`task-stack-in-external-ram` を参照してください。

.. _task-stack-in-external-ram:

外部 RAM へのタスクスタックの配置
---------------------------------

タスクスタックを外部 RAM に置く方法は、3 つあります。

1. **タスクごとに明示する** – ``MALLOC_CAP_SPIRAM`` を指定して :cpp:func:`xTaskCreateWithCaps` を使います。``CONFIG_FREERTOS_TASK_CREATE_ALLOW_EXT_MEM`` が必要です。

2. **タスクごとに静的に確保する** – 呼び出し側が用意した外部 RAM 上のバッファを指定して :cpp:func:`xTaskCreateStatic` を使います。``CONFIG_FREERTOS_TASK_CREATE_ALLOW_EXT_MEM`` が必要です。

3. **全体の既定を自動にする** – ``CONFIG_FREERTOS_PLACE_TASK_STACKS_IN_EXT_RAM`` を有効にします。設定すると、:cpp:func:`xTaskCreate` / :cpp:func:`xTaskCreatePinnedToCore` のすべての呼び出しは、まず PSRAM からスタックを割り当て、PSRAM を使い切ると内部 RAM へフォールバックします。TCB は常に内部 DRAM に置かれます。


``CONFIG_FREERTOS_PLACE_TASK_STACKS_IN_EXT_RAM`` が有効なとき、さらに次の制限が適用されます。

- **フラッシュ操作** – CPU キャッシュを一時的に無効にするコードパス（フラッシュの消去や書き込み、NVS、OTA）は、スタックが内部 RAM にあるタスクで実行するか、専用の内部 RAM タスクでフラッシュ操作を実行する `espressif/esp_flash_dispatcher <https://components.espressif.com/components/espressif/esp_flash_dispatcher>`__ コンポーネントへ回す必要があります。
- **ディープスリープ** – PSRAM 上のスタックを持つタスクから :cpp:func:`esp_deep_sleep_start` を呼ぶと、エラーが記録されたうえで処理は続行されます。スリープへの移行中にキャッシュが無効になると、クラッシュする可能性が高くなります。代わりに :cpp:func:`esp_deep_sleep_try_to_start` を使ってください。PSRAM 上のスタックを持つタスクから呼ばれると、:c:macro:`ESP_ERR_NOT_ALLOWED` をきれいに返します。ディープスリープが必要な場合は、スタックが内部 RAM にあるタスクから起動してください。
- **ライトスリープ** – PSRAM 上のスタックを持つタスクから :cpp:func:`esp_light_sleep_start` を直接呼ぶことも、:c:macro:`ESP_ERR_NOT_ALLOWED` で拒否されます。Tickless idle のライトスリープ（自動ライトスリープ）は安全です。アイドルタスクから開始され、アイドルタスクのスタックは常に内部 RAM にあるためです。PSRAM 上のスタックを持つタスクは、単にブロックし、復帰後に通常どおり再開します。
- **pthread** – :cpp:func:`pthread_create` は :cpp:func:`xTaskCreate` に委譲するため、このオプションがオンのときは pthread のスタックも PSRAM へ移ります。

動作する実例は、:example:`system/freertos/psram_stack` の例を参照してください。

初期化の失敗
============

既定では、外部 RAM の初期化に失敗すると、ESP-IDF の起動は中止されます。設定項目 ``CONFIG_SPIRAM_IGNORE_NOTFOUND`` を有効にすると、これを無効にできます。

.. only:: esp32 or esp32s2

    ``CONFIG_SPIRAM_ALLOW_BSS_SEG_EXTERNAL_MEMORY`` が有効な場合、失敗を無視するオプションは使えません。リンカがリンク時に、シンボルを外部メモリアドレスへ割り当てているためです。


.. only:: not esp32

    暗号化
    ======

    外部 RAM に保存されたデータに対して、自動暗号化を有効にできます。有効にすると、キャッシュ経由で読み書きされるデータは、外部メモリの暗号化ハードウェアによって自動的に暗号化または復号されます。

    この機能は、フラッシュ暗号化が有効なときは常に有効です。有効にする方法と仕組みは、英語版の `フラッシュ暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/flash-encryption.html>`_ を参照してください。

    .. only:: SOC_PSRAM_ENCRYPTION_PAGE_CONFIGURABLE

        {IDF_TARGET_NAME} では、PSRAM の暗号化を MMU ページ単位で制御でき、個々の PSRAM ページを選択的に暗号化するか、暗号化しないままにできます。ただし、既定の設定では、フラッシュ暗号化が有効なとき、すべての PSRAM ページが暗号化されます。

        暗号化しない PSRAM 領域を予約する
        ----------------------------------

        ``CONFIG_SPIRAM_ENC_EXEMPT`` を有効にすると、PSRAM の上端（最も高い物理アドレス。サイズは ``CONFIG_SPIRAM_ENC_EXEMPT_SIZE`` で KB 単位に指定し、MMU のページサイズへ切り上げられます）に、暗号化なしでマップされる領域が予約されます。この領域は、``MALLOC_CAP_SPIRAM_NO_ENC`` 機能からのみ到達できる、別のヒーププールとして登録されます。残りの PSRAM（およびフラッシュ）は暗号化されたままです。

        .. warning::

            ``MALLOC_CAP_SPIRAM_NO_ENC`` で割り当てたメモリは、PSRAM 上に平文で保存され、PSRAM インターフェースへ物理的にアクセスできる攻撃者から観測できます。TLS の状態、鍵、その他の秘密を、この領域に置かないでください。

        典型的な用途: PSRAM の暗号化は、一部の DMA エンジン（たとえば 2D-DMA）が満たせないアライメント制約をバッファに課します。そのようなエンジンから DMA アクセスする必要があるバッファは、この暗号化されない領域から割り当てられます。

        .. code-block:: c

            #if CONFIG_SPIRAM_ENC_EXEMPT
            uint32_t caps = MALLOC_CAP_SPIRAM_NO_ENC;
            #else
            uint32_t caps = MALLOC_CAP_SPIRAM;
            #endif
            uint8_t *buf = heap_caps_malloc(buf_size, caps);

        ``MALLOC_CAP_SPIRAM_NO_ENC`` は、明示的に要求する必要があります。``MALLOC_CAP_SPIRAM`` や ``MALLOC_CAP_DEFAULT`` とは意図的に組み合わせていないため、通常の SPIRAM やヒープの割り当てが、誤って暗号化されない領域に入ることはありません。

        バッファが暗号化されない切り出し領域から割り当てられたことを、あとから確認するには（たとえば、暗号化された PSRAM へフォールバックした可能性のある ``heap_caps_malloc_prefer()`` 呼び出しのあと）、``esp_psram_ptr_is_no_enc()`` を使います。

    .. only:: SOC_PSRAM_ENCRYPTION_SEPARATE_KEY

        {IDF_TARGET_NAME} では、PSRAM の暗号化に独立した暗号鍵を使えます。PSRAM の暗号鍵がプログラムされていない場合、フラッシュの暗号鍵が PSRAM の暗号鍵として使われます。


.. only:: esp32

    .. include:: inc/external-ram-esp32-notes.rst

.. _ESP32 シリーズ SoC エラッタ: https://www.espressif.com/sites/default/files/documentation/eco_and_workarounds_for_bugs_in_esp32_en.pdf
.. _ESP32 チップリビジョン v3.0 ユーザーガイド: https://www.espressif.com/sites/default/files/documentation/ESP32_ECO_V3_User_Guide__EN.pdf
