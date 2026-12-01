その他のシステム API
======================

:link_to_translation:`en:[English]`

{IDF_TARGET_BASE_MAC_BLOCK: default="BLK1", esp32="BLK0"}
{IDF_TARGET_CPU_RESET_DES: default="the CPU is reset", esp32="both CPUs are reset", esp32s3="both CPUs are reset", esp32p4="both CPUs are reset", esp32h4="both CPUs are reset"}

ソフトウェアリセット
----------------------

チップをソフトウェアリセットするには、:cpp:func:`esp_restart` 関数を使います。この関数を呼び出すと、プログラムの実行が停止し、{IDF_TARGET_CPU_RESET_DES}、ブートローダーがアプリケーションを読み込んで、実行が再開されます。

さらに、:cpp:func:`esp_register_shutdown_handler` 関数で、再起動（:cpp:func:`esp_restart` がトリガーする再起動）の前に自動的に呼ばれるルーチンを登録できます。これは POSIX 関数 ``atexit`` の機能に似ています。

シャットダウンハンドラーが 1 つ、または複数の合計で、``CONFIG_ESP_SYSTEM_SHUTDOWN_HANDLER_TIMEOUT_MS`` （既定は 30 秒）より長くブロックすると、RTC ウォッチドッグがチップをリセットし、:cpp:func:`esp_reset_reason` は ``ESP_RST_WDT`` を報告します。この保護を無効にするには、オプションを 0 にします。時間内に戻るハンドラーへの影響はありません。最終リセットに向けて RTC ウォッチドッグは 1 秒に再設定され、リセット理由は ``ESP_RST_SW`` のままです。``CONFIG_ESP_SLEEP_ENABLE_RTC_WDT_IN_SLEEP`` を有効にしない限り、ライトスリープはこのウォッチドッグを一時停止します。

``CONFIG_BOOTLOADER_WDT_DISABLE_IN_USER_CODE`` が有効な場合、このタイムアウトは、シャットダウンの期間について、アプリケーションの RTC ウォッチドッグ設定を置き換えます。RTC ウォッチドッグへ給餌し続けるタスクは、それでもリセットを防げます。

リセット理由
--------------

ESP-IDF のアプリケーションは、さまざまな理由で起動または再起動します。最後のリセット理由を取得するには、:cpp:func:`esp_reset_reason` 関数を呼びます。考えられるリセット理由の一覧は、:cpp:type:`esp_reset_reason_t` の説明を参照してください。

ヒープメモリ
--------------

ヒープメモリに関する関数は、次の 2 つです。

* :cpp:func:`esp_get_free_heap_size` は、現在の空きヒープメモリのサイズを返します。
* :cpp:func:`esp_get_minimum_free_heap_size` は、これまでに利用できた空きヒープメモリの最小サイズを返します（アプリケーションの生存期間における、空きヒープメモリの最小サイズです）。

ESP-IDF は、能力の異なる複数のヒープに対応しています。この節の関数が返すのは、``malloc`` 系の関数で割り当てられるヒープメモリのサイズです。ヒープメモリの詳細は、:doc:`Heap Memory Allocation <mem_alloc>` を参照してください。

.. _MAC-Address-Allocation:

MAC アドレス
--------------

これらの API は、対応するさまざまなネットワークインターフェース（Wi-Fi、Bluetooth、Ethernet など）の MAC アドレスを問い合わせ、カスタマイズできます。

特定のネットワークインターフェース（Wi-Fi、Bluetooth、Ethernet など）の MAC アドレスを取得するには、関数 :cpp:func:`esp_read_mac` を呼びます。

ESP-IDF では、各種ネットワークインターフェースの MAC アドレスは、単一の **ベース MAC アドレス** から計算します。既定では、Espressif のベース MAC アドレスを使います。このベース MAC アドレスは、製造時に工場で {IDF_TARGET_NAME} の eFuse へ書き込まれています。

.. only:: esp32p4

    .. list-table::
        :widths: 20 80
        :header-rows: 1

        * - インターフェース
          - MAC アドレス（ユニバーサル管理 1 個、既定）
        * - Ethernet
          - base_mac

    .. note::

        ESP32-P4 では、``CONFIG_{IDF_TARGET_CFG_PREFIX}_UNIVERSAL_MAC_ADDRESSES`` は、ユニバーサル管理 MAC アドレス 1 個に固定されています。

.. only:: (not esp32s2) and (not esp32p4) and (not esp32h2) and (not esp32h21) and (not esp32h4) and (not esp32s31)

    .. list-table::
        :widths: 20 40 40
        :header-rows: 1

        * - インターフェース
          - MAC アドレス（ユニバーサル管理 4 個、既定）
          - MAC アドレス（ユニバーサル管理 2 個）
        * - Wi-Fi ステーション
          - base_mac
          - base_mac
        * - Wi-Fi SoftAP
          - base_mac、最終オクテットに +1
          - :ref:`ローカル MAC <local-mac-addresses>` （Wi-Fi ステーションの MAC から導出）
        * - Bluetooth
          - base_mac、最終オクテットに +2
          - base_mac、最終オクテットに +1
        * - Ethernet
          - base_mac、最終オクテットに +3
          - :ref:`ローカル MAC <local-mac-addresses>` （Bluetooth の MAC から導出）

    .. note::

        設定 （``CONFIG_{IDF_TARGET_CFG_PREFIX}_UNIVERSAL_MAC_ADDRESSES``） は、Espressif が提供するユニバーサル管理 MAC アドレスの数を設定します。

.. only:: esp32s31

    .. list-table::
        :widths: 20 40 40
        :header-rows: 1

        * - インターフェース
          - MAC アドレス（ユニバーサル管理 2 個、既定）
          - MAC アドレス（ユニバーサル管理 4 個）
        * - Wi-Fi ステーション
          - base_mac
          - base_mac
        * - Wi-Fi SoftAP
          - :ref:`ローカル MAC <local-mac-addresses>` （Wi-Fi ステーションの MAC から導出）
          - base_mac、最終オクテットに +1
        * - Bluetooth
          - base_mac、最終オクテットに +1
          - base_mac、最終オクテットに +2
        * - Ethernet
          - :ref:`ローカル MAC <local-mac-addresses>` （Bluetooth の MAC から導出）
          - base_mac、最終オクテットに +3

    .. note::

        {IDF_TARGET_NAME} が eFuse で提供するユニバーサル管理 MAC アドレスは 2 個だけなので、``CONFIG_{IDF_TARGET_CFG_PREFIX}_UNIVERSAL_MAC_ADDRESSES`` の既定は 2 です。「Four」オプションは、顧客が用意したカスタムのベース MAC 範囲を使うときにだけ使えます（:ref:`カスタムのベース MAC <MAC-Address-Allocation>` を参照）。その場合、デバイスごとにユニバーサル管理 MAC アドレスが 4 個割り当てられます。既定の Espressif eFuse ベース MAC で「Four」を使うと、SoftAP と Ethernet が、このチップに割り当てられていないグローバル MAC スロット（base+1 / +3）を消費し、Bluetooth の MAC と衝突することがあります。

.. only:: esp32h2 or esp32h21 or esp32h4

    .. list-table::
        :widths: 20 80
        :header-rows: 1

        * - インターフェース
          - MAC アドレス（ユニバーサル管理 1 個、既定）
        * - IEEE 802.15.4
          - base_mac と MAC_EXT から導出した EUI-64（base_mac[0:2] ‖ MAC_EXT ‖ base_mac[3:5]。MAC_EXT の既定値は ff:fe）
        * - Bluetooth
          - base_mac

    .. note::

        {IDF_TARGET_NAME} は、eFuse にユニバーサル管理 MAC アドレスを 1 個（MAC_FACTORY）と、IEEE 802.15.4 の EUI-64 を作るための MAC_EXT フィールドを提供します。``CONFIG_{IDF_TARGET_CFG_PREFIX}_UNIVERSAL_MAC_ADDRESSES`` は 1 に固定されています。Bluetooth はベース MAC をそのまま再利用します。{IDF_TARGET_NAME} には Wi-Fi がないため、2 個目のユニバーサル MAC スロットは不要で、BT のオフセットは適用されません。

.. only:: esp32s2

    .. list-table::
        :widths: 20 40 40
        :header-rows: 1

        * - インターフェース
          - MAC アドレス（ユニバーサル管理 2 個、既定）
          - MAC アドレス（ユニバーサル管理 1 個）
        * - Wi-Fi ステーション
          - base_mac
          - base_mac
        * - Wi-Fi SoftAP
          - base_mac、最終オクテットに +1
          - :ref:`ローカル MAC <local-mac-addresses>` （Wi-Fi ステーションの MAC から導出）
        * - Ethernet
          - :ref:`ローカル MAC <local-mac-addresses>` （Wi-Fi SoftAP の MAC から導出）
          - :ref:`ローカル MAC <local-mac-addresses>` （base_mac の最終オクテットに +1 して導出。非推奨。）

    .. note::

        設定 （``CONFIG_{IDF_TARGET_CFG_PREFIX}_UNIVERSAL_MAC_ADDRESSES``） は、Espressif が提供するユニバーサル管理 MAC アドレスの数を設定します。

.. only:: not SOC_EMAC_SUPPORTED

    .. note::

      {IDF_TARGET_NAME} には内蔵の Ethernet MAC がありませんが、Ethernet の MAC アドレスを計算することはできます。ただし、この MAC アドレスは、SPI-Ethernet デバイスのような外部イーサネットインターフェースでだけ使えます。英語版の `イーサネット <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_eth.html>`_ を参照してください。

インターフェースごとのカスタム MAC
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ベース MAC アドレスから生成されない、カスタムの MAC アドレスを定義する必要があることがあります。インターフェースのカスタム MAC アドレスを設定するには、:cpp:func:`esp_iface_mac_addr_set` 関数を使います。この関数は、ベース MAC アドレスによって設定済み（または未設定）のインターフェースの MAC アドレスを上書きできます。特定のインターフェースに MAC アドレスを設定したあと、ベース MAC アドレスを変更しても、そのインターフェースには影響しません。

カスタムのベース MAC
^^^^^^^^^^^^^^^^^^^^^^

既定のベース MAC は、Espressif が eFuse {IDF_TARGET_BASE_MAC_BLOCK} にあらかじめ書き込んでいます。代わりにカスタムのベース MAC を設定するには、ネットワークインターフェースを初期化する前、または :cpp:func:`esp_read_mac` 関数を呼ぶ前に、引数 ``ESP_MAC_BASE`` を付けて :cpp:func:`esp_iface_mac_addr_set` を呼ぶか、:cpp:func:`esp_base_mac_addr_set` を呼びます。カスタムの MAC アドレスは、対応している任意の記憶装置（フラッシュ、NVS など）に保存できます。

カスタムのベース MAC アドレスは、導出される MAC アドレスが重ならないように割り当ててください。上の表に基づき、オプション ``CONFIG_{IDF_TARGET_CFG_PREFIX}_UNIVERSAL_MAC_ADDRESSES`` を設定すると、カスタムのベース MAC から導出できる有効なユニバーサル MAC アドレスの数を指定できます。

.. note::

    ネットワークの初期化後に、:cpp:func:`esp_netif_set_mac` 関数を呼んで、ネットワークインターフェースが使う特定の MAC を設定することもできます。ただし、変更前に元の MAC アドレスがネットワーク上へ短時間現れる可能性を避けるため、ここで説明するベース MAC の方法を使うことを推奨します。


eFuse 内のカスタム MAC アドレス
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

eFuse からカスタム MAC アドレスを読むとき、ESP-IDF はヘルパー関数 :cpp:func:`esp_efuse_mac_get_custom` を提供します。引数 ``ESP_MAC_EFUSE_CUSTOM`` を付けて :cpp:func:`esp_read_mac` を使うこともできます。これは eFuse BLK3 から MAC アドレスを読み込みます。:cpp:func:`esp_efuse_mac_get_custom` 関数は、カスタムのベース MAC アドレスが次の形式で格納されていると仮定します。

.. only:: esp32

    .. list-table::
        :widths: 20 15 20 45
        :header-rows: 1

        * - フィールド
          - ビット数
          - ビットの範囲
          - 注記
        * - バージョン
          - 8
          - 191:184
          - 0: 無効、それ以外: 有効
        * - 予約
          - 128
          - 183:56
          -
        * - MAC アドレス
          - 48
          - 55:8
          -
        * - MAC アドレスの CRC
          - 8
          - 7:0
          - CRC-8-CCITT、多項式 0x07

    .. note::

        3/4 コーディングスキームが有効な場合、このブロックの eFuse フィールドはすべて同時に焼かなければなりません。

.. only:: not esp32

    .. list-table::
        :widths: 30 30 30
        :header-rows: 1

        * - フィールド
          - ビット数
          - ビットの範囲
        * - MAC アドレス
          - 48
          - 200:248

    .. note::

        eFuse BLK3 は書き込み時に RS コーディングを使います。つまり、このブロックの eFuse フィールドはすべて同時に焼かなければなりません。

カスタムの eFuse MAC アドレスを取得したあと（:cpp:func:`esp_efuse_mac_get_custom` または :cpp:func:`esp_read_mac` を使用）、それをベース MAC アドレスとして設定する必要があります。方法は次の 2 つです。

1. 古い API を使う: :cpp:func:`esp_base_mac_addr_set` を呼びます。
2. 新しい API を使う: 引数 ``ESP_MAC_BASE`` を付けて :cpp:func:`esp_iface_mac_addr_set` を呼びます。


.. _local-mac-addresses:

ローカル MAC アドレスとユニバーサル MAC アドレス
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

{IDF_TARGET_NAME} には、すべての内部インターフェースに十分な、有効な Espressif のユニバーサル管理 MAC アドレスが、あらかじめ書き込まれています。上の表は、ベース MAC アドレスに従って、特定のインターフェースの MAC アドレスをどう計算し、導出するかを示します。

カスタムの MAC アドレス方式を使うと、すべてのインターフェースにユニバーサル管理 MAC アドレスを割り当てられないことがあります。その場合は、ローカル管理 MAC アドレスが割り当てられます。これらのアドレスは、単一のローカルネットワーク上だけで使うことを想定しています。

ローカル管理 MAC アドレスとユニバーサル管理 MAC アドレスの定義は、`こちらの記事 <https://en.wikipedia.org/wiki/MAC_address#Universal_vs._local_(U/L_bit)>`_ を参照してください。

関数 :cpp:func:`esp_derive_local_mac` は、ユニバーサル MAC アドレスからローカル MAC アドレスを導出するために、内部で呼ばれます。手順は次のとおりです。

1. ユニバーサル MAC アドレスの最初のオクテットで U/L ビット（ビット値 0x2）をセットし、ローカル MAC アドレスを作ります。
2. 与えられたユニバーサル MAC アドレスですでにこのビットがセットされている場合（つまり、与えられた「ユニバーサル」MAC アドレスが、実際にはすでにローカル MAC アドレスだった場合）、ローカル MAC アドレスの最初のオクテットを 0x4 と XOR します。

チップのバージョン
--------------------

:cpp:func:`esp_chip_info` 関数は、:cpp:class:`esp_chip_info_t` 構造体にチップの情報を埋めます。これには、チップのリビジョン、CPU コア数、チップで有効な機能のビットマスクが含まれます。

.. _idf-version-h:

SDK のバージョン
------------------

:cpp:func:`esp_get_idf_version` は、アプリケーションのコンパイルに使った ESP-IDF のバージョンを表す文字列を返します。これは、ビルドシステムの ``IDF_VER`` 変数で得られる値と同じです。バージョン文字列は、通常 ``git describe`` の出力の形式です。

ビルド時にバージョンを取得するには、追加のバージョンマクロがあります。ESP-IDF のバージョンに応じて、プログラムの一部を有効または無効にするときに使えます。

* :c:macro:`ESP_IDF_VERSION_MAJOR`、:c:macro:`ESP_IDF_VERSION_MINOR`、:c:macro:`ESP_IDF_VERSION_PATCH` は、メジャー、マイナー、パッチのバージョンを表す整数として定義されます。

* バージョン検査を実装するときは、:c:macro:`ESP_IDF_VERSION_VAL` と :c:macro:`ESP_IDF_VERSION` を使えます。

  .. code-block:: c

      #include "esp_idf_version.h"

      #if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(4, 0, 0)
          // enable functionality present in ESP-IDF v4.0
      #endif


デバッグ用ヘルパー
--------------------

``esp_debug_helpers.h`` のデバッグ用ヘルパー API は、実行時のデバッグとスタックバックトレースの出力のためのユーティリティを提供します。

- :cpp:func:`esp_backtrace_print` は、現在のスタックバックトレースを印刷します。
- :cpp:func:`esp_backtrace_print_all_tasks` は、すべてのタスクのバックトレースを印刷します。
- :cpp:func:`esp_backtrace_get_start` と :cpp:func:`esp_backtrace_get_next_frame` は、バックトレースフレームを手動でたどることを可能にします。

これらの API は、クラッシュ、ウォッチドッグのタイムアウト、予期しない制御フローを診断するときに有用です。


.. _app-version:

アプリケーションのバージョン
------------------------------

アプリケーションのバージョンは、:cpp:class:`esp_app_desc_t` 構造体に格納されます。DROM セクタにあり、バイナリファイルの先頭からのオフセットは固定です。この構造体は、:cpp:class:`esp_image_header_t` と :cpp:class:`esp_image_segment_header_t` 構造体のあとにあります。version フィールドの型は文字列で、最大長は 32 文字です。

プロジェクトでバージョンを手動設定するには、プロジェクトの ``CMakeLists.txt`` で ``PROJECT_VER`` 変数を設定します。アプリケーションの ``CMakeLists.txt`` では、``project.cmake`` をインクルードする前に ``set(PROJECT_VER "0.1.0.1")`` を置きます。

``CONFIG_APP_PROJECT_VER_FROM_CONFIG`` オプションが設定されている場合は、``CONFIG_APP_PROJECT_VER`` の値を使います。そうでない場合、プロジェクトで ``PROJECT_VER`` 変数が設定されていなければ、``$(PROJECT_PATH)/version.txt`` ファイル（存在する場合）から取得するか、git コマンド ``git describe`` を使って取得します。どちらも使えない場合、``PROJECT_VER`` は "1" に設定されます。アプリケーションは、:cpp:func:`esp_app_get_description` または :cpp:func:`esp_ota_get_partition_description` 関数を呼んで、これを利用できます。

アプリケーションの例
----------------------

- :example:`system/base_mac_address` は、{IDF_TARGET_NAME} 上の各ネットワークインターフェースについて、不揮発性メモリからベース MAC アドレスを取得、設定、導出する方法を示します。eFuse ブロックまたは外部ストレージのいずれかを使います。

API リファレンス
------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/misc_system_api.html>`_
