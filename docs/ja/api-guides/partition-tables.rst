パーティションテーブル
======================

:link_to_translation:`en:[English]`

概要
----

1 つの {IDF_TARGET_NAME} のフラッシュには、複数のアプリに加え、校正データ、ファイルシステム、パラメータ保存など、さまざまな種類のデータを置けます。そのため、フラッシュの 既定のオフセット （``CONFIG_PARTITION_TABLE_OFFSET``） である 0x8000 に、パーティションテーブルを書き込みます。

パーティションテーブルの長さは 0xC00 バイトで、エントリは最大 95 個です。実行時にパーティションテーブルの整合性を確認するための MD5 チェックサムが、テーブルデータのうしろに付きます。したがって、パーティションテーブルはフラッシュの 1 セクタ全体を占めます。セクタサイズは 0x1000（4 KB）です。このため、そのうしろのパーティションは、少なくとも（既定のオフセット （``CONFIG_PARTITION_TABLE_OFFSET``））+ 0x1000 に置く必要があります。

パーティションテーブルの各エントリには、名前（ラベル）、種類（app、data、またはそれ以外）、サブタイプ、およびそのパーティションを読み込むフラッシュ上のオフセットがあります。

パーティションテーブルを使ういちばん簡単な方法は、プロジェクトの設定メニュー（``idf.py menuconfig``）を開き、``CONFIG_PARTITION_TABLE_TYPE`` の下にある定義済みの簡単なテーブルから 1 つを選ぶことです。

* "Single factory app, no OTA"
* "Factory app, two OTA definitions"

どちらの場合も、factory アプリはオフセット 0x10000 に書き込まれます。``idf.py partition-table`` を実行すると、パーティションテーブルの要約が出力されます。

組み込みのパーティションテーブル
--------------------------------

"Single factory app, no OTA" の設定で出力される要約は、次のとおりです。

.. code-block:: none

    # ESP-IDF Partition Table
    # Name,   Type, SubType, Offset,  Size, Flags
    nvs,      data, nvs,     0x9000,  0x6000,
    phy_init, data, phy,     0xf000,  0x1000,
    factory,  app,  factory, 0x10000, 1M,

* フラッシュのオフセット 0x10000（64 KB）にあるのが、"factory" というラベルのアプリです。ブートローダーは、既定でこのアプリを実行します。
* パーティションテーブルには、NVS ライブラリ用のパーティションと PHY の初期化データを置く、2 つのデータ領域もあります。

"Factory app, two OTA definitions" の設定で出力される要約は、次のとおりです。

.. code-block:: none

    # ESP-IDF Partition Table
    # Name,   Type, SubType, Offset,  Size, Flags
    nvs,      data, nvs,     0x9000,  0x4000,
    otadata,  data, ota,     0xd000,  0x2000,
    phy_init, data, phy,     0xf000,  0x1000,
    factory,  app,  factory, 0x10000,  1M,
    ota_0,    app,  ota_0,   0x110000, 1M,
    ota_1,    app,  ota_1,   0x210000, 1M,

* アプリのパーティション定義は 3 つになります。0x10000 にある factory アプリと、その次の 2 つの OTA アプリは、種類がすべて "app" で、サブタイプが異なります。
* OTA 更新のデータを保持する "otadata" スロットも追加されます。ブートローダーは、どのアプリを実行するかを決めるためにこのデータを参照します。"ota data" が空なら、factory アプリを実行します。

カスタムテーブルを作る
----------------------

``menuconfig`` で "Custom partition table CSV" を選ぶと、パーティションテーブルに使う CSV ファイルの名前（プロジェクトディレクトリ内）も指定できます。CSV ファイルには、必要なテーブル定義をいくつでも書けます。

CSV の形式は、上の要約で出力される形式と同じです。ただし、CSV ではすべてのフィールドが必須ではありません。たとえば、OTA のパーティションテーブルの「入力」CSV は次のとおりです。

.. code-block:: none

    # Name,   Type, SubType,  Offset,   Size,  Flags
    nvs,      data, nvs,      0x9000,  0x4000
    otadata,  data, ota,      0xd000,  0x2000
    phy_init, data, phy,      0xf000,  0x1000
    factory,  app,  factory,  0x10000,  1M
    ota_0,    app,  ota_0,    ,         1M
    ota_1,    app,  ota_1,    ,         1M
    nvs_key,  data, nvs_keys, ,        0x1000

* フィールド間の空白は無視されます。``#`` で始まる行（コメント）も無視されます。
* CSV ファイルのコメント以外の各行が、1 つのパーティション定義です。
* ``CONFIG_PARTITION_TABLE_OFFSET`` の値を変える場合は、新しいパーティションテーブルの位置と重ならないように、CSV ファイル内の固定の ``Offset`` も更新してください。``Offset`` フィールドを空のままにすると、``gen_esp32part.py`` が、現在のパーティションテーブルのオフセットとアライメントの要件から、正しいオフセットを自動で計算します。

ブートローダーとパーティションテーブルのパーティションを含む CSV の例です。

.. code-block:: none

    # ESP-IDF Partition Table
    # Name,           Type,            SubType,  Offset,  Size,     Flags
    bootloader,       bootloader,      primary,  N/A,     N/A,
    partition_table,  partition_table, primary,  N/A,     N/A,
    nvs,              data,            nvs,      ,        0x6000,
    phy_init,         data,            phy,      ,        0x1000,
    factory,          app,             factory,  ,        1M,
    recoveryBloader,  bootloader,      recovery, N/A,     N/A,

``gen_esp32part.py`` は、選択された Kconfig オプションに基づいて、各 ``N/A`` を適切な値に置き換えます。ブートローダーのオフセットには {IDF_TARGET_CONFIG_BOOTLOADER_OFFSET_IN_FLASH} を、パーティションテーブルのオフセットには ``CONFIG_PARTITION_TABLE_OFFSET`` を使います。

Name フィールド
~~~~~~~~~~~~~~~

Name フィールドには、意味の分かる名前を自由に付けられます。{IDF_TARGET_NAME} にとって、この名前に特別な意味はありません。名前の最大長は、終端の NULL を含めて 16 バイトです。最大長を超える名前は切り詰められます。

Type フィールド
~~~~~~~~~~~~~~~

パーティションの type フィールドは、名前、または 0 から 254 の数値（16 進数なら 0x00 から 0xFE）で指定できます。0x00 から 0x3F は、ESP-IDF の中核機能のために予約されています。

- ``app`` (0x00)
- ``data`` (0x01)
- ``bootloader`` (0x02)。既定では、このパーティションは ESP-IDF のどの CSV パーティションテーブルファイルにも含まれません。必須ではなく、システムの動作にも影響しないためです。ブートローダーの OTA 更新とフラッシュのパーティション分割でだけ役立ちます。CSV ファイルにこのパーティションがなくても、OTA は実行できます。
- ``partition_table`` (0x03)。既定では、このパーティションも ESP-IDF のどの CSV パーティションテーブルファイルにも含まれません。
- 0x40 から 0xFE は、**カスタムのパーティションタイプ** 用に予約されています。ESP-IDF がまだ対応していない形式でデータを保存する必要がある場合は、この範囲の値を使ってください。

``app`` パーティションと ``data`` パーティションの列挙定義は、:cpp:type:`esp_partition_type_t` を参照してください。

C++ で書く場合、アプリケーションが定義したパーティションタイプを指定するには、整数を :cpp:type:`esp_partition_type_t` へキャストしてから、英語版の `パーティション API <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/partition.html#api-reference-partition-table>`_ で使います。例:

.. code-block:: none

    static const esp_partition_type_t APP_PARTITION_TYPE_A = (esp_partition_type_t)0x40;

ブートローダーは、``app`` (0x00) と ``data`` (0x01) 以外のパーティションタイプを無視します。

SubType フィールド
~~~~~~~~~~~~~~~~~~

{IDF_TARGET_ESP_PHY_REF:default = "``CONFIG_ESP_PHY_INIT_DATA_IN_PARTITION``", esp32p4, esp32c5, esp32c61="NOT UPDATED YET"}

8 ビットの SubType フィールドの意味は、パーティションタイプごとに決まります。現在の ESP-IDF が SubType フィールドの意味を定義しているのは、``app`` と ``data`` のパーティションタイプだけです。

ESP-IDF が定義するサブタイプの完全な一覧は、列挙型 :cpp:type:`esp_partition_subtype_t` を参照してください。主なものは次のとおりです。

.. only:: not esp32c6

  * type が ``app`` のとき、SubType フィールドには ``factory`` (0x00)、``ota_0`` (0x10) ... ``ota_15`` (0x1F)、または ``test`` (0x20) を指定できます。

.. only:: esp32c6

  * type が ``app`` のとき、SubType フィールドには ``factory`` (0x00)、``ota_0`` (0x10) から ``ota_15`` (0x1F)、または ``test`` (0x20) を指定できます。さらに、英語版の `ESP-TEE <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/tee/tee.html>`_ の機能を有効にすると、TEE 専用のサブタイプ ``tee_0`` (0x30) と ``tee_1`` (0x31) が使えます。

    - ``factory`` (0x00) は、既定のアプリパーティションです。ブートローダーは factory アプリを実行します。ただし、type が data/ota のパーティションがある場合は、そのパーティションを読んで、どの OTA イメージを起動するかを決めます。

        - OTA が factory パーティションを更新することはありません。
        - OTA プロジェクトでフラッシュの使用量を抑えたい場合は、factory パーティションを外し、代わりに ``ota_0`` を使えます。

    - ``ota_0`` (0x10) ... ``ota_15`` (0x1F) は、OTA アプリのスロットです。英語版の `OTA <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ota.html>`_ を使うとき、OTA データパーティションが、ブートローダーが起動するアプリスロットを決めます。OTA を使うアプリケーションには、OTA アプリのスロットが少なくとも 2 つ（``ota_0`` と ``ota_1``）必要です。詳細は英語版の `OTA のドキュメント <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ota.html>`_ を参照してください。
    - ``test`` (0x20) は、工場でのテスト手順のために予約されたサブタイプです。ほかに有効なアプリパーティションがない場合の、フォールバックの起動パーティションになります。起動のたびに GPIO 入力を読み、GPIO が Low に保持されているときにこのパーティションを起動するよう、ブートローダーを設定することもできます。英語版の `テストファームウェアから起動する <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/bootloader.html#bootloader-boot-from-test-firmware>`_ を参照してください。

    .. only:: esp32c6

      - ``tee_0`` (0x30) と ``tee_1`` (0x31) は、TEE アプリのスロットです。英語版の `TEE OTA <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/tee/tee-ota.html>`_ を使うとき、TEE OTA データパーティションが、ブートローダーが起動する TEE アプリスロットを決めます。TEE OTA を使う場合、パーティションテーブルにはこの 2 つの TEE アプリスロットが必要です。詳細は英語版の `TEE OTA のドキュメント <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/tee/tee-ota.html>`_ を参照してください。

* type が ``bootloader`` のとき、SubType フィールドには次を指定できます。

    - ``primary`` (0x00)。これは第 2 段階ブートローダーで、フラッシュメモリの {IDF_TARGET_CONFIG_BOOTLOADER_OFFSET_IN_FLASH} 番地にあります。ツールがこのサブタイプの適切なサイズとオフセットを自動で決めるため、指定したサイズやオフセットは無視されます。これらのフィールドは空のままにするか、プレースホルダとして ``N/A`` を使ってください。
    - ``ota`` (0x01)。これは、ブートローダーの OTA 更新機能が新しいイメージをダウンロードするために使う、一時的なブートローダーパーティションです。ツールはこのサブタイプのサイズを無視するため、空のままにするか ``N/A`` を使えます。オフセットだけを指定するか、空のままにして、それまでに使ったパーティションのオフセットからツールに計算させることができます。
    - ``recovery`` (0x02)。これは、ブートローダーの OTA 更新を安全に行うためのリカバリブートローダーパーティションです。``gen_esp32part.py`` がこのパーティションのアドレスとサイズを自動で決めるため、これらのフィールドは空のままにするか、プレースホルダとして ``N/A`` を使えます。アドレスは、Kconfig オプションで定義される eFuse フィールドと一致している必要があります。通常のブートローダーの読み込みに失敗すると、第 1 段階（ROM）ブートローダーは、eFuse フィールドが示すアドレスのリカバリパーティションを読み込もうとします。

    bootloader 型のサイズは、``gen_esp32part.py`` が指定された ``--offset`` （パーティションテーブルのオフセット）と ``--primary-partition-offset`` 引数から計算します。具体的には、ブートローダーのサイズは（``CONFIG_PARTITION_TABLE_OFFSET`` - {IDF_TARGET_CONFIG_BOOTLOADER_OFFSET_IN_FLASH}）です。この計算されたサイズは、ブートローダーのすべてのサブタイプに適用されます。

* type が ``partition_table`` のとき、SubType フィールドには次を指定できます。

    - ``primary`` (0x00)。これはプライマリのパーティションテーブルで、フラッシュメモリの ``CONFIG_PARTITION_TABLE_OFFSET`` 番地にあります。ツールがこのサブタイプの適切なサイズとオフセットを自動で決めるため、指定したサイズやオフセットは無視されます。これらのフィールドは空のままにするか、プレースホルダとして ``N/A`` を使ってください。
    - ``ota`` (0x01)。パーティションテーブルの OTA 更新機能が新しいイメージをダウンロードするために使う、一時的なパーティションテーブルのパーティションです。ツールはこのサブタイプのサイズを無視するため、空のままにするか ``N/A`` を使えます。オフセットを指定するか、空のままにすると、それまでに割り当てたパーティションのオフセットからツールが計算します。

    ``partition_table`` 型のサイズは ``0x1000`` に固定され、``partition_table`` のすべてのサブタイプに共通です。

* type が ``data`` のとき、subtype フィールドには ``ota`` (0x00)、``phy`` (0x01)、``nvs`` (0x02)、``nvs_keys`` (0x04)、またはコンポーネント固有のほかのサブタイプの範囲を指定できます（:cpp:type:`サブタイプの列挙 <esp_partition_subtype_t>` を参照）。

    - ``ota`` (0) は、現在選択されている OTA アプリスロットの情報を保存する `OTA データパーティション <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ota.html#ota-data-partition>`_ です。このパーティションのサイズは 0x2000 バイトにしてください。詳細は英語版の `OTA のドキュメント <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ota.html#ota-data-partition>`_ を参照してください。
    - ``phy`` (1) は、PHY の初期化データを保存するためのものです。ファームウェアに埋め込まず、デバイスごとに PHY を設定できます。

        - 既定の設定では phy パーティションは使われず、PHY の初期化データはアプリ自体にコンパイルされます。そのため、領域を節約するために、このパーティションをパーティションテーブルから外せます。
        - このパーティションから PHY データを読み込むには、プロジェクトの設定メニュー（``idf.py menuconfig``）を開き、{IDF_TARGET_ESP_PHY_REF} オプションを有効にしてください。デバイスへ phy の初期化データも書き込む必要があります。ESP-IDF のビルドシステムは、これを自動では行いません。
    - ``nvs`` (2) は、英語版の `不揮発性ストレージ（NVS）API <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/nvs_flash.html>`_ 用です。

        - NVS は、デバイスごとの PHY 校正データ（初期化データとは別のものです）を保存するために使われます。

        .. only:: SOC_WIFI_SUPPORTED

            - :doc:`esp_wifi_set_storage(WIFI_STORAGE_FLASH) <../api-reference/network/esp_wifi>` 初期化関数を使う場合、NVS は Wi-Fi データの保存に使われます。

        - NVS API は、ほかのアプリケーションデータにも使えます。
        - プロジェクトには、少なくとも 0x3000 バイトの NVS パーティションを含めることを強く推奨します。
        - NVS API で大量のデータを保存する場合は、NVS パーティションのサイズを既定の 0x6000 バイトより大きくしてください。
        - NVS で工場出荷時の設定を保存する場合は、これらの設定を別の読み取り専用 NVS パーティションに置くことを推奨します。読み取り専用 NVS パーティションの最小サイズは 0x1000 バイトです。詳細は英語版の `読み取り専用 NVS <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/nvs_flash.html#read-only-nvs>`_ を参照してください。ESP-IDF には、工場出荷時の設定を入れた NVS パーティションを生成し、アプリケーションと一緒に書き込むための、英語版の `NVS パーティション生成ユーティリティ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/nvs_partition_gen.html>`_ があります。
    - ``nvs_keys`` (4) は、NVS 鍵パーティション用です。詳細は英語版の `不揮発性ストレージ（NVS）API <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/nvs_flash.html>`_ を参照してください。

        - NVS 暗号化の機能を有効にしたとき、NVS の暗号鍵を保存するために使います。
        - このパーティションのサイズは 4096 バイト（パーティションの最小サイズ）にしてください。

    .. only:: esp32c6

            - ``tee_ota`` (0x90) は、現在選択されている TEE OTA アプリスロットの情報を保存する英語版の `TEE OTA データパーティション <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/tee/tee-ota.html#tee-ota-data-partition>`_ です。このパーティションのサイズは 0x2000 バイトにしてください。詳細は英語版の `TEE OTA のドキュメント <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/tee/tee-ota.html>`_ を参照してください。

    - ESP-IDF がデータ保存に対応している、定義済みの data サブタイプはほかにもあります。

        - ``coredump`` (0x03) は、カスタムのパーティションテーブル CSV ファイルを使うときにコアダンプを保存するためのものです。詳細は英語版の `コアダンプ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/core_dump.html>`_ を参照してください。
        - ``efuse`` (0x05) は、英語版の `仮想 eFuse <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/efuse.html#virtual-efuses>`_ で eFuse ビットをエミュレートするためのものです。
        - ``undefined`` (0x06) は、サブタイプを指定していない（空の）データパーティションに暗黙に使われます。明示的に undefined とマークすることもできます。
        - ``fat`` (0x81) は、英語版の `FAT ファイルシステム <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/fatfs.html>`_ 用です。
        - ``spiffs`` (0x82) は、英語版の `SPIFFS <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/spiffs.html>`_ 用です。
        - ``littlefs`` (0x83) は、`LittleFS ファイルシステム <https://github.com/littlefs-project/littlefs>`_ 用です。詳細は :example:`storage/littlefs` の例を参照してください。

.. Comment: ``esphttpd`` (0x80) は、対応するドキュメントの節がなく、ユーザーが明示的に使うべきかどうかも不明なため、一覧に加えていません。

    ``data`` 型のその他のサブタイプは、将来の ESP-IDF のために予約されています。

* パーティションタイプがアプリケーション定義の値（範囲 0x40 から 0xFE）の場合、``subtype`` フィールドにはアプリケーションが選んだ任意の値（範囲 0x00 から 0xFE）を指定できます。

    C++ で書く場合、アプリケーションが定義したサブタイプの値を英語版の `パーティション API <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/partition.html#api-reference-partition-table>`_ で使うには、:cpp:type:`esp_partition_subtype_t` 型へキャストする必要があります。

追加のパーティションサブタイプ
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

コンポーネントは、``EXTRA_PARTITION_SUBTYPES`` プロパティを設定して、新しいパーティションサブタイプを定義できます。このプロパティは CMake のリストで、各エントリは ``<type>, <subtype>, <value>`` 形式のカンマ区切り文字列です。ビルドシステムはこのプロパティを使って追加のサブタイプを加え、:cpp:type:`esp_partition_subtype_t` に ``ESP_PARTITION_SUBTYPE_<type>_<subtype>`` という名前のフィールドを作ります。プロジェクトはこのサブタイプを使ってパーティションテーブルの CSV ファイルにパーティションを定義し、:cpp:type:`esp_partition_subtype_t` の新しいフィールドを使えます。

.. _partition-offset-and-size:

オフセットとサイズ
~~~~~~~~~~~~~~~~~~

.. list::

    - オフセットは、SPI フラッシュ上のパーティションアドレスです。セクタサイズは 0x1000（4 KB）なので、オフセットは 4 KB の倍数である必要があります。
    - CSV ファイルでオフセットが空のパーティションは、直前のパーティションのうしろから始まります。最初のパーティションの場合は、パーティションテーブルのうしろから始まります。
    - type が ``app`` のパーティションは、0x10000（64 KB）に揃えたオフセットに置く必要があります。オフセットフィールドを空にすると、``gen_esp32part.py`` がパーティションを自動で揃えます。``app`` パーティションに揃っていないオフセットを指定すると、ツールはエラーを返します。
    - type が ``app`` のパーティションのサイズは、フラッシュのセクタサイズ（4 KB）に揃える必要があります。``app`` パーティションに揃っていないサイズを指定すると、ツールはエラーを返します。
    :SOC_SECURE_BOOT_V1: - Secure Boot V1 が有効な場合、type が ``app`` のパーティションのサイズは 0x10000（64 KB）境界に揃える必要があります。
    :SOC_SECURE_BOOT_V1: - ``bootloader`` のオフセットとサイズは、Secure Boot V1 オプションの影響を受けません。Secure Boot V1 の有効・無効にかかわらず、ブートローダーのサイズは同じで、セキュアダイジェストは含みません。セキュアダイジェストはフラッシュのオフセット 0x0 に書き込まれ、1 セクタ（4096 バイト）を占めます。
    - サイズとオフセットは、10 進数、接頭辞 0x の付いた 16 進数、または倍率 K もしくは M（1024 バイトと 1024*1024 バイト）で指定できます。
    - ``bootloader`` 型と ``partition_table`` 型では、CSV ファイルのサイズとオフセットに ``N/A`` を指定すると、これらの値はツールが自動で決め、手動では定義できません。これには、``gen_esp32part.py`` の ``--offset`` 引数と ``--primary-partition-offset`` 引数の設定が必要です。

.. note::

    パーティションテーブル内のパーティションを、テーブル自体の任意の配置（``CONFIG_PARTITION_TABLE_OFFSET``）に対して相対的に機能させたい場合は、すべてのパーティションについて CSV ファイルのオフセットフィールドを空にしてください。同様に、パーティションテーブルのオフセットを変えると、空のパーティションオフセットはそれに合わせて変わることがあり、固定オフセットはパーティションテーブルと衝突してエラーになることがあります。

フラグ
~~~~~~

現在対応しているフラグは、``encrypted`` と ``readonly`` の 2 つです。

    - ``encrypted`` フラグを設定すると、英語版の `フラッシュ暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/flash-encryption.html>`_ が有効な場合に、そのパーティションは暗号化されます。

    .. note::

        次のタイプのパーティションは、このフラグの設定にかかわらず、常に暗号化されます。

        .. list::

            - ``app``
            - ``bootloader``
            - ``partition_table``
            - type が ``data`` で subtype が ``ota``
            - type が ``data`` で subtype が ``nvs_keys``

    - ``readonly`` フラグを設定すると、そのパーティションは読み取り専用になります。このフラグに対応しているのは、``ota`` と ``coredump`` 以外のサブタイプを持つ ``data`` 型のパーティションだけです。工場出荷時データパーティションのように、デバイス固有の重要な設定データを含むパーティションへの、誤った書き込みを防げます。

    .. note::

        C のファイル I/O API で、書き込みモード（``w``、``w+``、``a``、``a+``、``r+``）のいずれかでファイルを開く（``fopen``）と、失敗して ``NULL`` が返ります。``O_RDONLY`` 以外のフラグを付けた ``open`` は失敗して ``-1`` を返し、グローバル変数 ``errno`` には ``EROFS`` が設定されます。書き込みまたは消去を行うほかの POSIX システムコール関数も同様です。読み取り専用パーティション上の NVS に対して、読み書きモードでハンドルを開くと失敗し、:c:macro:`ESP_ERR_NOT_ALLOWED` エラーコードが返ります。``esp_partition`` や ``spi_flash`` などの下位 API で読み取り専用パーティションへ書き込むと、:c:macro:`ESP_ERR_NOT_ALLOWED` エラーコードになります。

複数のフラグは、コロンで区切って指定できます。例: ``encrypted:readonly``。

バイナリのパーティションテーブルを生成する
------------------------------------------

{IDF_TARGET_NAME} に書き込むパーティションテーブルは、CSV ではなくバイナリ形式です。CSV とバイナリ形式の変換には、ツール :component_file:`partition_table/gen_esp32part.py` を使います。

プロジェクトの設定（``idf.py menuconfig``）でパーティションテーブルの CSV 名を設定し、その後プロジェクトをビルドするか ``idf.py partition-table`` を実行すると、この変換はビルド処理の一部として行われます。

CSV をバイナリへ手動で変換するには、次を実行します。

.. code-block:: none

    python gen_esp32part.py input_partitions.csv binary_partitions.bin

バイナリ形式を CSV へ手動で戻すには、次を実行します。

.. code-block:: none

    python gen_esp32part.py binary_partitions.bin input_partitions.csv

バイナリのパーティションテーブルの内容を標準出力へ表示するには、次を実行します（``idf.py partition-table`` の実行時に表示される要約は、この方法で生成されます）。

.. code-block:: none

    python gen_esp32part.py binary_partitions.bin

パーティションサイズの確認
--------------------------

ESP-IDF のビルドシステムは、生成されたバイナリが利用可能なパーティションの空きに収まるかを自動で確認し、バイナリが大きすぎる場合はエラーで失敗します。

現在、この確認は次のバイナリに対して行われます。

* ブートローダーのバイナリは、パーティションテーブルより前の領域に収まる必要があります（英語版の `ブートローダーのサイズ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/bootloader.html#bootloader-size>`_ を参照）。
* アプリのバイナリは、type が "app" のパーティションの少なくとも 1 つに収まる必要があります。どの app パーティションにも収まらない場合、ビルドは失敗します。一部の app パーティションにだけ収まる場合は、その旨の警告が出力されます。

.. note::

    サイズ確認がエラーを返した場合、ビルド処理は失敗しますが、バイナリファイル自体は生成され、書き込みもできます（空き容量に対して大きすぎると、動作しないことがあります）。

MD5 チェックサム
~~~~~~~~~~~~~~~~

パーティションテーブルのバイナリ形式には、パーティションテーブルに基づいて計算された MD5 チェックサムが含まれます。このチェックサムは、起動時にパーティションテーブルの整合性を確認するために使われます。

.. only:: esp32

    MD5 チェックサムの生成は、``gen_esp32part.py`` の ``--disable-md5sum`` オプション、または ``CONFIG_PARTITION_TABLE_MD5`` オプションで無効にできます。これは、たとえば MD5 チェックサムを処理できない ESP-IDF v3.1 より前のブートローダーを使う （``CONFIG_APP_COMPATIBLE_PRE_V3_1_BOOTLOADERS``） 場合に役立ちます。そのブートローダーでは、起動がエラーメッセージ ``invalid magic number 0xebeb`` で失敗します。

.. only:: not esp32

    MD5 チェックサムの生成は、``gen_esp32part.py`` の ``--disable-md5sum`` オプション、または ``CONFIG_PARTITION_TABLE_MD5`` オプションで無効にできます。


パーティションテーブルを書き込む
--------------------------------

* ``idf.py partition-table-flash``: esptool でパーティションテーブルを書き込みます。
* ``idf.py flash``: パーティションテーブルを含むすべてを書き込みます。

手動で書き込むコマンドも、``idf.py partition-table`` の出力の一部として表示されます。

.. note::

    パーティションテーブルを更新しても、古いパーティションテーブルに従って保存されたデータは消去されません。フラッシュ全体を消去するには、``idf.py erase-flash`` （または ``esptool erase-flash``）を使えます。


パーティションツール（``parttool.py``）
---------------------------------------

コンポーネント `partition_table` は、ターゲットデバイスでパーティション関連の操作を行うツール :component_file:`parttool.py <partition_table/parttool.py>` を提供します。このツールでは、次の操作ができます。

    - パーティションを読み、内容をファイルへ保存する（read_partition）
    - ファイルの内容をパーティションへ書き込む（write_partition）
    - パーティションを消去する（erase_partition）
    - 指定したパーティションの名前、オフセット、サイズ、フラグ（"encrypted"）などの情報を取得する（get_partition_info）

このツールは、別の Python スクリプトから import して使うことも、プログラムから操作したいユーザーがシェルスクリプトから呼び出すこともできます。前者はツールの Python API、後者はコマンドラインインターフェースで行います。

Python API
~~~~~~~~~~

まず、`parttool` モジュールを import してください。

.. code-block:: python

    import sys
    import os

    idf_path = os.environ["IDF_PATH"]  # get value of IDF_PATH from environment
    parttool_dir = os.path.join(idf_path, "components", "partition_table")  # parttool.py lives in $IDF_PATH/components/partition_table

    sys.path.append(parttool_dir)  # this enables Python to find parttool module
    from parttool import *  # import all names inside parttool module

このツールの Python API を使う起点は、`ParttoolTarget` オブジェクトを作ることです。

.. code-block:: python

    # Create a parttool.py target device connected on serial port /dev/ttyUSB1
    target = ParttoolTarget("/dev/ttyUSB1")

作成したオブジェクトで、ターゲットデバイスに対する操作を行えます。

.. code-block:: python

    # Erase partition with name 'storage'
  target.erase_partition(PartitionName("storage"))

    # Read partition with type 'data' and subtype 'spiffs' and save to file 'spiffs.bin'
    target.read_partition(PartitionType("data", "spiffs"), "spiffs.bin")

    # Write to partition 'factory' the contents of a file named 'factory.bin'
    target.write_partition(PartitionName("factory"), "factory.bin")

    # Print the size of default boot partition
    storage = target.get_partition_info(PARTITION_BOOT_DEFAULT)
    print(storage.size)

操作するパーティションは、`PartitionName`、`PartitionType`、または PARTITION_BOOT_DEFAULT で指定します。名前のとおり、特定の名前のパーティション、type と subtype の組み合わせ、または既定の起動パーティションを指すために使えます。

Python API の詳細は、ツールの docstring にあります。

コマンドラインインターフェース
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

`parttool.py` のコマンドラインインターフェースは、次の構造です。

.. code-block:: bash

    parttool.py [command-args] [subcommand] [subcommand-args]

    - command-args - These are arguments that are needed for executing the main command (parttool.py), mostly pertaining to the target device
    - subcommand - This is the operation to be performed
    - subcommand-args - These are arguments that are specific to the chosen operation

.. code-block:: bash

    # Erase partition with name 'storage'
    parttool.py --port "/dev/ttyUSB1" erase_partition --partition-name=storage

    # Read partition with type 'data' and subtype 'spiffs' and save to file 'spiffs.bin'
    parttool.py --port "/dev/ttyUSB1" read_partition --partition-type=data --partition-subtype=spiffs --output "spiffs.bin"

    # Write to partition 'factory' the contents of a file named 'factory.bin'
    parttool.py --port "/dev/ttyUSB1" write_partition --partition-name=factory --input "factory.bin"

    # Print the size of default boot partition
    parttool.py --port "/dev/ttyUSB1" get_partition_info --partition-boot-default --info size

.. note::

    デバイスで ``Flash Encryption`` または ``Secure Boot`` がすでに有効な場合、``erase_partition`` や ``write_partition`` のようにフラッシュの内容を変更するコマンドを使うと、エラーになります。このエラーは、書き込みの前に最初に呼ばれる ``esptool`` の消去コマンドが生成します。デバイスをブリックするのを防ぐ安全対策です。

    .. code-block:: none

        A fatal error occurred: Active security features detected, erasing flash is disabled as a safety measure. Use --force to override, please use with caution, otherwise it may brick your device!

    これを回避するには、``esptool`` に ``--force`` フラグを渡す必要があります。``parttool.py`` には、このフラグを ``esptool`` へ渡すための ``--esptool-erase-args`` 引数があります。

    .. code-block:: bash

        # Erase partition with name 'storage'
        # If Flash Encryption or Secure Boot are enabled then add "--esptool-erase-args=force"
        parttool.py --port "/dev/ttyUSB1" --esptool-erase-args=force erase_partition --partition-name=storage

        # Write to partition 'factory' the contents of a file named 'factory.bin'
        # If Flash Encryption or Secure Boot are enabled then add "--esptool-erase-args=force"
        parttool.py --port "/dev/ttyUSB1" --esptool-erase-args=force write_partition --partition-name=factory --input "factory.bin"

詳細は、引数に `--help` を指定すると得られます。

.. code-block:: bash

    # Display possible subcommands and show main command argument descriptions
    parttool.py --help

    # Show descriptions for specific subcommand arguments
    parttool.py [subcommand] --help

.. _secure boot: security/secure-boot-v1.rst
