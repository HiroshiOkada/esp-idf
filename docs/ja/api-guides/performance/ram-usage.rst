RAM 使用量を最小化する
======================

:link_to_translation:`en:[English]`

{IDF_TARGET_STATIC_MEANS_HEAP:default="Wi-Fi library, Bluetooth controller", esp32s2="Wi-Fi library", esp32c6="Wi-Fi library, Bluetooth controller, IEEE 802.15.4 library", esp32c61="Wi-Fi library, Bluetooth controller", esp32h2="Bluetooth controller, IEEE 802.15.4 library", esp32h21="Bluetooth controller, IEEE 802.15.4 library", esp32h4="Bluetooth controller, IEEE 802.15.4 library"}

場合によっては、ファームウェアアプリケーションが使える RAM が少なくなるか、完全に尽きることがあります。その場合は、ファームウェアアプリケーションのメモリ使用量を調整する必要があります。

一般に、ファームウェアは、異常な状況や将来の更新による RAM 使用量の変化に備えて、内部 RAM の空きにいくらかの余裕を残すことを目標にしてください。

背景
----

ESP-IDF の RAM 使用量を最適化する前に、{IDF_TARGET_NAME} のメモリの種類の基本、C における静的メモリ使用量と動的メモリ使用量の違い、ESP-IDF がスタックとヒープを使う方法を理解する必要があります。これらの情報は、すべて :doc:`/api-reference/system/mem_alloc` にあります。

静的メモリ使用量を測定する
--------------------------

:ref:`idf.py` ツールを使うと、アプリケーションの静的メモリ使用量に関するレポートを生成できます。:ref:`idf.py-size` を参照してください。

動的メモリ使用量を測定する
--------------------------

ESP-IDF には、実行時に空きヒープを測定するための一連のヒープ API があります。英語版の `ヒープメモリのデバッグ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/heap_debug.html>`__ を参照してください。

.. note::

   組み込みシステムでは、RAM の合計使用量と並んで、ヒープの断片化が重大な問題になることがあります。ヒープ測定 API は、最大の空きブロックを測る方法を提供します。この値を空きバイトの合計と一緒に監視すると、ヒープの断片化が問題になりつつあるかを、すばやく把握できます。

静的メモリ使用量を減らす
------------------------

- アプリケーションの静的メモリ使用量を減らすと、実行時にヒープとして使える RAM の量が増えます。その逆も同じです。
- 一般に、静的メモリ使用量を最小にするには、``.data`` と ``.bss`` のサイズを監視する必要があります。そのためのツールは :ref:`idf.py-size` を参照してください。
- ESP-IDF 内部の関数は、C の静的 RAM を多用しません。多くの場合（{IDF_TARGET_STATIC_MEANS_HEAP} など）でも、静的バッファはヒープから割り当てられます。ただし、割り当ては機能の初期化中に一度だけ行われ、機能の初期化を終了すると解放されます。この方法は、アプリケーションの寿命の各段階で、空きメモリをできるだけ使えるようにするために採られています。

静的メモリの使用を最小にするには、次のようにします。

.. list::

   - 定数データは RAM ではなくフラッシュメモリに置けます。そのため、構造体、バッファ、その他の変数は ``const`` として宣言することを推奨します。この方法では、ファームウェアの関数が、変更可能なポインタ引数の代わりに ``const *`` 引数を受け取るよう、変更が必要になることがあります。これらの変更は、一部の関数のスタック使用量を減らすことにも役立ちます。
   :SOC_BT_SUPPORTED: - Bluedroid を使う場合、オプション ``CONFIG_BT_BLE_DYNAMIC_ENV_MEMORY`` を設定すると、Bluedroid は初期化時にメモリを割り当て、初期化の終了時に解放します。ピーク時のメモリ使用量が必ず減るわけではありませんが、静的なメモリ使用量から実行時のメモリ使用量へ変わります。
   - OpenThread を使う場合、オプション ``CONFIG_OPENTHREAD_PLATFORM_MSGPOOL_MANAGEMENT`` を有効にすると、OpenThread はメッセージプールのバッファを PSRAM から割り当て、静的メモリの使用が減ります。
   - アプリケーションが、``exit()`` による C++ の静的オブジェクトのデストラクタ実行に依存しない場合、``CONFIG_COMPILER_CXX_STATIC_DESTRUCTORS`` を無効にすると、それらは登録されなくなり、静的 RAM を最大およそ 420 バイト節約できます。節約量が C ライブラリと ``atexit()`` のほかの呼び出し元にどう依存するかは、:ref:`cplusplus_static_destructors` を参照してください。

.. _optimize-stack-sizes:

スタックサイズを決める
----------------------

FreeRTOS では、タスクスタックは通常ヒープから割り当てられます。各タスクのスタックサイズは固定で、:cpp:func:`xTaskCreate` の引数として渡します。各タスクは、割り当てられたスタックサイズまで使えますが、それを超えると、それ以外は正しいプログラムがスタックオーバーフローまたはヒープ破壊でクラッシュします。

そのため、各タスクスタックの最適なサイズを決めること、各タスクスタックに必要なサイズを最小にすること、タスクスタックの数全体を最小にすることは、いずれも RAM 使用量を大きく減らせます。

スタックオーバーフロー検出の設定
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. only:: SOC_ASSIST_DEBUG_SUPPORTED

   ハードウェアスタックガード
   ~~~~~~~~~~~~~~~~~~~~~~~~~~

   ハードウェアスタックガードは、スタックオーバーフローを検出する信頼できる方法です。この方法は、ハードウェアの Debug Assistant モジュールを使い、CPU のスタックポインタレジスタを監視します。スタックポインタレジスタが現在のスタックの境界を超えると、直ちにパニックが起きます（詳細は :ref:`Hardware-Stack-Guard` を参照）。ハードウェアスタックガードは、``CONFIG_ESP_SYSTEM_HW_STACK_GUARD`` オプションで有効にできます。

スタック終端のウォッチポイント
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

スタック終端のウォッチポイント機能は、現在のスタックの終端に CPU ウォッチポイントを置きます。そのワードが上書きされると（スタックオーバーフローなど）、直ちにパニックが起きます。スタック終端のウォッチポイントは、``CONFIG_FREERTOS_WATCHPOINT_END_OF_STACK`` オプションで有効にできますが、デバッガのウォッチポイントがすでに使われていない場合にだけ使えます。

スタックカナリアバイト
~~~~~~~~~~~~~~~~~~~~~~

スタックカナリアバイト機能は、各タスクのスタックの終端に一連のマジックバイトを追加し、コンテキストスイッチのたびに、それらのマジックバイトが変化したかを確認します。マジックバイトが上書きされると、パニックが起きます。スタックカナリアバイトは、``CONFIG_FREERTOS_CHECK_STACKOVERFLOW`` オプションで有効にできます。

.. note::

   スタック終端のウォッチポイントまたはスタックカナリアバイトを使う場合、スタックオーバーフローでスタックポインタがウォッチポイントやカナリアバイトを飛び越え、代わりに RAM の別の領域を壊すことがあります。そのため、これらの方法ではすべてのスタックオーバーフローを検出できるわけではありません。

   .. only:: SOC_ASSIST_DEBUG_SUPPORTED

      推奨され、既定でもあるオプションは ``CONFIG_ESP_SYSTEM_HW_STACK_GUARD`` です。この欠点を避けられます。

実行時にスタックサイズを決める方法
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- :cpp:func:`uxTaskGetStackHighWaterMark` は、タスクの生存期間を通じた最小の空きスタックメモリをバイト単位で返します。タスクが使わずに残しているスタックメモリの量を、よく示します。{IDF_TARGET_NAME} では、この関数はバイト単位の値を返します（標準の FreeRTOS ドキュメントに書かれているワード単位ではありません）。

  - :cpp:func:`uxTaskGetStackHighWaterMark` を呼ぶ最も簡単な時点は、タスク自身の中です。タスクがスタック使用量のピークに達したあと、``uxTaskGetStackHighWaterMark(NULL)`` を呼んで、現在のタスクのハイウォーターマークを取得します。たとえばメインループがあるなら、取りうる状態をすべて通してメインループを何度か実行してから、:cpp:func:`uxTaskGetStackHighWaterMark` を呼びます。
  - 多くの場合、ここで返った値のほぼ全体をタスクの合計スタックサイズから差し引けます。ただし、実行時にスタック使用量が予期せず少し増えることに備え、いくらかの安全余裕を残してください。

- :cpp:func:`uxTaskGetSystemState` を呼ぶと、システム内のすべてのタスクの要約が得られます。各タスクのスタックハイウォーターマークの値も含まれます。


スタックサイズを減らす
----------------------

- スタックを多く使う関数を避けます。文字列整形関数（``printf()`` など）は、特にスタックを多く使います。これらを一度も呼ばないタスクは、通常、スタックサイズを減らせます。

  - :ref:`picolibc-instead-of-newlib` を使うと、``printf()`` 呼び出しのスタック使用量が大きく減ります。
  - :ref:`newlib-nano-formatting` を有効にすると、``printf()`` やほかの C 文字列整形関数を呼ぶタスクのスタック使用量が減ります。

- 大きな変数をスタックに割り当てないようにします。C では、自動変数（つまり C の宣言の既定のスコープ）として割り当てた大きな構造体や配列は、スタック上の領域を使います。これらのサイズを最小にするには、静的に割り当てるか、必要なときだけヒープから動的に割り当ててメモリを節約できないかを検討してください。
- 深い再帰関数呼び出しを避けます。個々の再帰呼び出しは、呼ばれるたびにスタック使用量を大きく増やすとは限りません。ただし、各関数がスタック上の大きな変数を含むと、オーバーヘッドがかなり高くなることがあります。

.. only:: SOC_SPIRAM_SUPPORTED

   アプリケーションが外部 RAM を使う場合、``CONFIG_FREERTOS_PLACE_TASK_STACKS_IN_EXT_RAM`` を有効にすると、:cpp:func:`xTaskCreate` または :cpp:func:`xTaskCreatePinnedToCore` が作るタスクスタックを PSRAM へ移し、内部 RAM の使用量を減らせます。このオプションには、フラッシュキャッシュが無効なあいだに動くタスクに対する制限があります。詳細は :ref:`task-stack-in-external-ram` を参照してください。

タスク数を減らす
^^^^^^^^^^^^^^^^

タスクをまとめます。特定のタスクが一度も作られなければ、そのタスクのスタックも割り当てられないため、RAM 使用量が大きく減ります。不要なタスクは、別のタスクとまとめられるなら、通常は削除できます。アプリケーションでは、次の場合にタスクをまとめるか削除できることが一般的です。

- タスクが行う処理を、順番に呼ばれる複数の関数として構成できる。
- タスクが行う処理を、より小さなジョブとして構成し、ワーカータスクが実行できるよう（FreeRTOS のキューなどで）直列化できる。

内部タスクのスタックサイズ
^^^^^^^^^^^^^^^^^^^^^^^^^^

ESP-IDF は、内部管理やオペレーティングシステムの機能のために、多数の内部タスクを割り当てます。起動処理のあいだに作られるものもあれば、特定の機能が初期化されたときの実行時に作られるものもあります。

これらのタスクの既定のスタックサイズは、一般的な使い方のすべてを許すよう、通常は余裕を持って大きく設定されています。スタックサイズの多くは設定でき、タスクの実際の実行時スタック使用量に合わせて減らせることがあります。

.. important::

   内部タスクのスタックサイズを小さくしすぎると、ESP-IDF は予測できない形でクラッシュします。根本原因がタスクのスタックオーバーフローであっても、デバッグ時にそれが常に明らかとは限りません。内部スタックサイズを減らすのは、減らすとしても慎重に行い、負荷がかかった状態のハイウォーターマークの空きをよく見てください。内部タスクのスタックサイズを減らしたときに起きる問題を報告する場合は、必ず次の情報と、使っている具体的な構成を含めてください。

.. list::

   - `app_main タスク <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/startup.html#app-main-task>`__ のスタックサイズは ``CONFIG_ESP_MAIN_TASK_STACK_SIZE`` です。
   - コールバックを実行する英語版の `ESP タイマー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_timer.html>`__ のシステムタスクのスタックサイズは ``CONFIG_ESP_TIMER_TASK_STACK_SIZE`` です。
   - FreeRTOS のタイマーコールバックを処理する FreeRTOS Timer Task のスタックサイズは ``CONFIG_FREERTOS_TIMER_TASK_STACK_DEPTH`` です。
   - 既定のシステムイベントループのコールバックを実行する英語版の `イベントループ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/esp_event.html>`__ のシステムタスクのスタックサイズは ``CONFIG_ESP_SYSTEM_EVENT_TASK_STACK_SIZE`` です。
   - 英語版の `lwIP <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/lwip.html>`__ の TCP/IP タスクのスタックサイズは ``CONFIG_LWIP_TCPIP_TASK_STACK_SIZE`` です。
   :SOC_BT_SUPPORTED: - `Bluetooth API（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/index.html>`__ のタスクスタックサイズは ``CONFIG_BT_BTC_TASK_STACK_SIZE``、``CONFIG_BT_BTU_TASK_STACK_SIZE`` です。
   :SOC_BT_SUPPORTED: - `NimBLE（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/nimble/index.html>`__ のタスクスタックサイズは ``CONFIG_BT_NIMBLE_HOST_TASK_STACK_SIZE`` です。
   - Ethernet ドライバーは、MAC が Ethernet フレームを受信するためのタスクを作ります。既定の構成 ``ETH_MAC_DEFAULT_CONFIG`` を使う場合、タスクのスタックサイズは 4 KB です。Ethernet MAC を初期化するときに、独自の :cpp:class:`eth_mac_config_t` 構造体を渡すと、この設定を変更できます。
   - FreeRTOS のアイドルタスクのスタックサイズは、``CONFIG_FREERTOS_IDLE_TASK_STACKSIZE`` で設定します。
   - ``mDNS`` を使うときの RAM 使用量の最適化方法は、`RAM 使用量を最小化する <https://docs.espressif.com/projects/esp-protocols/mdns/docs/latest/en/index.html#minimizing-ram-usage>`__ を確認してください。

.. note::

   ESP タイマーのような組み込みのシステム機能を除き、ファームウェアが ESP-IDF の機能を初期化しなければ、対応するタスクは作られません。その場合、スタック使用量はゼロであり、そのタスクのスタックサイズ設定は関係ありません。

ヒープ使用量を減らす
--------------------

実行時のヒープ使用量の解析に役立つ関数は、英語版の `ヒープメモリのデバッグ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/heap_debug.html>`__ を参照してください。

通常、ヒープ使用量の最適化は、使用状況を解析し、使われていない ``malloc()`` の呼び出しを取り除くこと、対応するサイズを減らすこと、または以前に割り当てたバッファをより早く解放することで行います。

実行時のヒープ使用量を減らせる ESP-IDF の設定オプションがいくつかあります。

.. list::

   - lwIP のドキュメントには、英語版の `RAM 使用量を最小にする <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/lwip.html#lwip-ram-usage>`__ を設定する節があります。
   :SOC_WIFI_SUPPORTED: - 英語版の `Wi-Fi のバッファ使用量 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-driver/wifi-performance-and-power-save.html#wifi-buffer-usage>`__ は、静的バッファの数を減らすか、使用中の動的バッファの最大数を減らして、性能が下がる可能性と引き換えにメモリ使用量を最小にするオプションを説明しています。静的な Wi-Fi バッファも、Wi-Fi の初期化時にはヒープから割り当てられ、Wi-Fi の初期化を終了すると解放されます。
   :esp32: - Ethernet ドライバーは、初期化時に内蔵 Ethernet MAC 用の DMA バッファを割り当てます。設定オプションは ``CONFIG_ETH_DMA_BUFFER_SIZE``、``CONFIG_ETH_DMA_RX_BUFFER_NUM``、``CONFIG_ETH_DMA_TX_BUFFER_NUM`` です。
   - ヒープメモリの使用量を減らすために使える Mbed TLS の設定オプションがいくつかあります。詳細は英語版の `ヒープ使用量を減らす <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/protocols/mbedtls.html#reducing-ram-usage-mbedtls>`__ を参照してください。
   :esp32: - シングルコアモードに限って、``CONFIG_ESP32_IRAM_AS_8BIT_ACCESSIBLE_MEMORY`` を有効にすると、IRAM をバイトアクセス可能なメモリとして通常のヒープへ追加できます。このオプションには性能上のペナルティと、実行可能なデータが原因のセキュリティ上の問題のリスクがあります。このオプションを有効にすると、このメモリから割り当てる特定のバッファを優先する別のオプションを設定できます。``CONFIG_MBEDTLS_MEM_ALLOC_MODE``、NimBLE （``CONFIG_BT_NIMBLE_MEM_ALLOC_MODE``） です。
   :esp32: - Bluetooth LE を使う場合は、``CONFIG_BTDM_CTRL_BLE_MAX_CONN`` を減らします。
   :esp32: - Bluetooth Classic を使う場合は、``CONFIG_BTDM_CTRL_BR_EDR_MAX_ACL_CONN`` を減らします。
   :CONFIG_IDF_TARGET_ARCH_RISCV and not esp32c2 and not esp32c3: - ``CONFIG_COMPILER_CXX_ATOMIC_LOCK_POLICY`` を有効にすると、libstdc++ はミューテックスベースの実装ではなく、ロックフリーな ``std::shared_ptr`` の参照カウントを使います。各コントロールブロックに埋め込まれたミューテックスを避け、``shared_ptr`` あたり約 88 バイトのヒープを節約します。GCC と picolibc では、同じオプションが ``libstdc++_atomic_lock_policy`` も選択します。すべての C++ オブジェクトファイルとリンクするライブラリは、同じ設定を使う必要があります。ABI の詳細は設定のヘルプを参照してください。

.. note::

   既定から変更すると、実行時のヒープ使用量が増える設定オプションがほかにもあります。それらのオプションは上には挙げていませんが、設定項目のヘルプテキストに、メモリへの影響がある場合は書いてあります。

.. _optimize-iram-usage:

IRAM の使用量を最適化する
-------------------------

.. only:: not esp32

   実行時にヒープとして使える DRAM は、静的な IRAM 使用量によっても減ります。そのため、使える DRAM を増やす一つの方法は、IRAM 使用量を減らすことです。

アプリが使える量より多くの静的 IRAM を割り当てると、アプリのビルドは失敗し、``section '.iram0.text' will not fit in region 'iram0_0_seg'``、``IRAM0 segment data does not fit``、``region 'iram0_0_seg' overflowed by 84-bytes`` のようなリンカエラーが表示されます。これが起きた場合は、アプリケーションをリンクできるように、静的 IRAM 使用量を減らす方法を見つける必要があります。

ファームウェアバイナリの IRAM 使用量を解析するには、:ref:`idf.py-size` を使います。ファームウェアのリンクに失敗した場合の解析手順は、英語版の `リンカが失敗したときのサイズ表示 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-size.html#idf-size-linker-failed>`__ にあります。

次のオプションは、一部の ESP-IDF 機能の IRAM 使用量を減らします。

.. list::

    - ``CONFIG_FREERTOS_IN_IRAM`` が有効なら無効にすると、FreeRTOS 関数は IRAM ではなくフラッシュに置かれます。既定では、IRAM を節約するため、FreeRTOS 関数はすでにフラッシュに置かれています。
    - ``CONFIG_RINGBUF_IN_IRAM`` が有効なら無効にすると、リングバッファ関数は IRAM ではなくフラッシュに置かれます。既定では、IRAM を節約するため、リングバッファ関数はすでにフラッシュに置かれています。
    - ``CONFIG_RINGBUF_PLACE_ISR_FUNCTIONS_INTO_FLASH`` を有効にします。ISR のリングバッファ関数を IRAM の割り込みコンテキストから使う場合、たとえば ``CONFIG_UART_ISR_IN_IRAM`` が有効な場合、このオプションは安全ではありません。該当する ESP-IDF ドライバーでは、そのドライバーをインストールする実行時にエラーになることがあります。
    :SOC_WIFI_SUPPORTED: - Wi-Fi のオプション ``CONFIG_ESP_WIFI_IRAM_OPT`` と ``CONFIG_ESP_WIFI_RX_IRAM_OPT`` の一方または両方を無効にすると、Wi-Fi の性能と引き換えに、使える IRAM が空きます。
    :CONFIG_ESP_ROM_HAS_SPI_FLASH: - ``CONFIG_SPI_FLASH_ROM_IMPL`` を有効にすると、いくらかの IRAM が空きますが、esp_flash の不具合修正と新しいフラッシュチップのサポートが使えなくなります。詳細は英語版の `SPI フラッシュ API の ESP-IDF 版とチップ ROM 版 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/spi_flash_idf_vs_rom.html>`__ を参照してください。
    :esp32: - アプリケーションが PSRAM を使い、ESP32 rev. 3（ECO3）を対象とする場合、``CONFIG_ESP32_REV_MIN`` を ``3`` に設定すると、PSRAM の不具合回避が無効になり、10 KB 以上の IRAM を節約できます。
    - ``CONFIG_ESP_EVENT_POST_FROM_IRAM_ISR`` を無効にすると、英語版の `IRAM セーフな割り込みハンドラー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/spi_flash_concurrency.html#iram-safe-interrupt-handlers>`__ から ``esp_event`` イベントをポストできなくなりますが、いくらかの IRAM を節約できます。
    :SOC_GPSPI_SUPPORTED: - ``CONFIG_SPI_MASTER_ISR_IN_IRAM`` を無効にすると、フラッシュへの書き込み中に spi_master の割り込みを処理できなくなり、それ以外にも spi_master の性能が下がることがありますが、いくらかの IRAM を節約できます。
    :SOC_GPSPI_SUPPORTED: - ``CONFIG_SPI_SLAVE_ISR_IN_IRAM`` を無効にすると、フラッシュへの書き込み中に spi_slave の割り込みを処理できなくなり、いくらかの IRAM を節約できます。
    - ``CONFIG_HAL_DEFAULT_ASSERTION_LEVEL`` を設定して HAL コンポーネントのアサーションを無効にすると、いくらかの IRAM を節約できます。特に、``HAL_ASSERT`` を多く呼び、IRAM に置かれる HAL コードで効果があります。
    - sdkconfig メニューの ``Auto-detect Flash chips`` を参照し、不要なフラッシュドライバーを無効にすると、いくらかの IRAM を節約できます。
    :SOC_GPSPI_SUPPORTED: - ``CONFIG_HEAP_PLACE_FUNCTION_INTO_FLASH`` を有効にします。``CONFIG_SPI_MASTER_ISR_IN_IRAM`` が有効でなく、ヒープ関数を ISR から誤って使っていないなら、このオプションはすべての構成で安全に有効にできます。
    :esp32c2: - ``CONFIG_BT_RELEASE_IRAM`` を有効にします。``esp_bt_mem_release`` が呼ばれたとき、BT の text セクションを解放し、BT の data、bss、text を大きな空きヒープ領域へまとめます。次の再起動まで Bluetooth は使えなくなりますが、約 22 KB 以上の IRAM を節約できます。
    - キャッシュが無効なあいだに動く ISR（つまり IRAM ISR）が libc のロック API を使わないなら、``CONFIG_LIBC_LOCKS_PLACE_IN_IRAM`` を無効にします。
    :CONFIG_ESP_ROM_HAS_SUBOPTIMAL_NEWLIB_ON_MISALIGNED_MEMORY: - ``CONFIG_LIBC_OPTIMIZED_MISALIGNED_ACCESS`` を無効にすると、性能が下がる代わりに、約 1000 バイトの IRAM を節約できます。
    :SOC_SPIRAM_SUPPORTED: - ``CONFIG_ESP_EVENT_LOOP_IN_EXT_RAM`` を有効にすると、``esp_event`` はイベントループ関連の割り当てを、内部 RAM ではなく外部 RAM に置きます。
    :not CONFIG_ESP_ROM_HAS_VPRINTF_FUNC: - **Log V2** を使う場合、``CONFIG_LOG_API_CONSTRAINED_ENV_SAFE`` を無効にすると、``esp_rom_vprintf`` が IRAM から取り除かれ、約 1.2 KB を節約できます。これにより、``ESP_LOGx`` は、ISR の中やキャッシュが無効なときに、ROM ベースの出力へ安全にフォールバックしなくなります。制約のある環境のログには、``ESP_DRAM_LOGx`` を明示的に使ってください。詳細は :doc:`/api-reference/system/log` を参照してください。

.. only:: esp32

   SRAM1 を IRAM として使う
   ^^^^^^^^^^^^^^^^^^^^^^^^

   SRAM1 メモリ領域は通常 DRAM に使いますが、``CONFIG_ESP_SYSTEM_ESP32_SRAM1_REGION_AS_IRAM`` を使うと、その一部を IRAM に使えます。以前は、このメモリは ESP-IDF の第 2 ステージブートローダーが DRAM データ（たとえば ``.bss``）用に予約し、そのあとヒープへ追加していました。このオプションが導入されたあと、ブートローダーの DRAM サイズは、通常実際に必要な値に近いところまで減らされました。

   このオプションを使うには、ESP-IDF が、新しい SRAM1 領域もイメージセグメントの有効なロードアドレスだと認識できる必要があります。第 2 ステージブートローダーがこのオプションが存在するより前にコンパイルされていると、ブートローダーは、この新しく拡張された IRAM 領域にコードを置いたアプリをロードできません。典型的には、アプリだけを更新する OTA 更新で、これが起きます。

   IRAM セクションが無効な領域に置かれると、起動処理のあいだに検出され、起動は失敗します。

   .. code-block:: text

      E (204) esp_image: Segment 5 0x400845f8-0x400a126c invalid: bad load address range

   .. warning::

      ``CONFIG_ESP_SYSTEM_ESP32_SRAM1_REGION_AS_IRAM`` を付けてコンパイルしたアプリは、この設定オプションが導入されるより前にコンパイルされた第 2 ステージブートローダーと一緒に使うと、起動に失敗することがあります。古いブートローダーを使い、OTA で更新する場合は、更新を配信する前に注意深くテストしてください。

   静的 IRAM に使われずに残ったメモリは、ヒープへ追加されます。


.. only:: SOC_SPI_MEM_SUPPORT_AUTO_SUSPEND

    フラッシュのサスペンド機能
    ^^^^^^^^^^^^^^^^^^^^^^^^^^

    SPI フラッシュドライバー API と、それに基づくほかの API（NVS、パーティション API など）を使うとき、キャッシュは無効になります。この期間に実行されるコードは、内部 RAM に置かれている必要があります。英語版の `フラッシュの同時実行の制約 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/spi_flash_concurrency.html#concurrency-constraints-flash>`__ を参照してください。そのため、内部 RAM にない割り込みハンドラーは実行されません。

    これを実現するため、ESP-IDF のドライバーには通常、次の 2 つの選択肢があります。

    - ドライバー内部の ISR ハンドラーを内部 RAM に置く。
    - 一部の制御関数を内部 RAM に置く。

    ユーザーの ISR コールバックと、関係する変数も、割り込みコンテキストで使うなら内部 RAM に置く必要があります。

    追加のコードを IRAM に置くと、IRAM の使用はさらに厳しくなります。そのため、``CONFIG_SPI_FLASH_AUTO_SUSPEND`` があり、上のような IRAM 使用を緩和できます。この機能を有効にすると、SPI フラッシュドライバー API と、SPI フラッシュドライバーに基づく API を使うときに、キャッシュは無効になりません。そのため、フラッシュ内のコードとデータは、いくらかの小さな遅延はあっても、通常どおり実行またはアクセスできます。この機能の詳細は、英語版の `フラッシュの自動サスペンド <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/spi_flash_concurrency.html#auto-suspend>`__ を参照してください。

    ``CONFIG_SPI_FLASH_AUTO_SUSPEND`` を有効にすると、フラッシュドライバーの IRAM 使用量を減らせます。より詳しくは、英語版の `フラッシュドライバーの内部メモリ節約 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/index.html#internal-memory-saving-for-flash-driver>`__ を参照してください。

    フラッシュのサスペンド機能の使い方と、それに伴う応答時間の遅延については、例 :example:`system/flash_suspend` も参照してください。


.. only:: esp32

    C ライブラリをフラッシュに置く
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ECO3 より古い ESP32 リビジョン向けにコンパイルする場合（``CONFIG_ESP32_REV_MIN``）、PSRAM キャッシュの不具合回避（``CONFIG_SPIRAM_CACHE_WORKAROUND``）オプションが有効になり、通常は ROM にある C ライブラリ関数が回避策付きで再コンパイルされ、代わりに IRAM に置かれます。ほとんどのアプリケーションでは、C ライブラリ関数の多くをフラッシュへ移して IRAM を取り戻しても安全です。対応するオプションには次のものがあります。

    .. list::

        - ``CONFIG_SPIRAM_CACHE_LIBJMP_IN_IRAM``: 関数 ``longjmp`` と ``setjump`` に影響します。
        - ``CONFIG_SPIRAM_CACHE_LIBMATH_IN_IRAM``: 関数 ``abs``、``div``、``labs``、``ldiv``、``quorem``、``fpclassify``、``nan`` に影響します。
        - ``CONFIG_SPIRAM_CACHE_LIBNUMPARSER_IN_IRAM``: 関数 ``utoa``、``itoa``、``atoi``、``atol``、``strtol``、``strtoul`` に影響します。
        - ``CONFIG_SPIRAM_CACHE_LIBIO_IN_IRAM``: 関数 ``wcrtomb``、``fvwrite``、``wbuf``、``wsetup``、``fputwc``、``wctomb_r``、``ungetc``、``makebuf``、``fflush``、``refill``、``sccl`` に影響します。
        - ``CONFIG_SPIRAM_CACHE_LIBTIME_IN_IRAM``: 関数 ``asctime``、``asctime_r``、``ctime``、``ctime_r``、``lcltime``、``lcltime_r``、``gmtime``、``gmtime_r``、``strftime``、``mktime``、``tzset_r``、``tzset``、``time``、``gettzinfo``、``systimes``、``month_lengths``、``timelocal``、``tzvars``、``tzlock``、``tzcalc_limits``、``strptime`` に影響します。
        - ``CONFIG_SPIRAM_CACHE_LIBCHAR_IN_IRAM``: 関数 ``ctype_``、``toupper``、``tolower``、``toascii``、``strupr``、``bzero``、``isalnum``、``isalpha``、``isascii``、``isblank``、``iscntrl``、``isdigit``、``isgraph``、``islower``、``isprint``、``ispunct``、``isspace``、``isupper`` に影響します。
        - ``CONFIG_SPIRAM_CACHE_LIBMEM_IN_IRAM``: 関数 ``memccpy``、``memchr``、``memmove``、``memrchr`` に影響します。
        - ``CONFIG_SPIRAM_CACHE_LIBSTR_IN_IRAM``: 関数 ``strcasecmp``、``strcasestr``、``strchr``、``strcoll``、``strcpy``、``strcspn``、``strdup``、``strdup_r``、``strlcat``、``strlcpy``、``strlen``、``strlwr``、``strncasecmp``、``strncat``、``strncmp``、``strncpy``、``strndup``、``strndup_r``、``strrchr``、``strsep``、``strspn``、``strstr``、``strtok_r``、``strupr`` に影響します。
        - ``CONFIG_SPIRAM_CACHE_LIBRAND_IN_IRAM``: 関数 ``srand``、``rand``、``rand_r`` に影響します。
        - ``CONFIG_SPIRAM_CACHE_LIBENV_IN_IRAM``: 関数 ``environ``、``envlock``、``getenv_r`` に影響します。
        - ``CONFIG_SPIRAM_CACHE_LIBFILE_IN_IRAM``: 関数 ``lock``、``isatty``、``fclose``、``open``、``close``、``creat``、``read``、``rshift``、``sbrk``、``stdio``、``syssbrk``、``sysclose``、``sysopen``、``creat``、``sysread``、``syswrite``、``impure``、``fwalk``、``findfp`` に影響します。
        - ``CONFIG_SPIRAM_CACHE_LIBMISC_IN_IRAM``: 関数 ``raise`` と ``system`` に影響します。

    節約できる IRAM の正確な量は、アプリケーションが実際に使う C ライブラリコードの量によります。加えて、次のオプションを使うと、C ライブラリコードのさらに多くをフラッシュへ移せますが、性能が下がることがあります。キャッシュが無効なとき、:c:macro:`ESP_INTR_FLAG_IRAM` フラグを付けて割り当てた割り込みから、フラッシュに置いた C ライブラリ関数を使わないように注意してください。詳細は英語版の `IRAM セーフな割り込みハンドラー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/spi_flash_concurrency.html#iram-safe-interrupt-handlers>`__ を参照してください。これらの理由から、関数 ``itoa``、``memcmp``、``memcpy``、``memset``、``strcat``、``strcmp``、``strlen`` は常に IRAM に置かれます。

.. note::

    頻繁に呼ばれる関数を IRAM からフラッシュへ移すと、実行時間が増えることがあります。

.. note::

    通常は性能のために一部の機能を IRAM へ移し、IRAM 使用量を増やす設定オプションがほかにもあります。既定では、それらは行いません。それらはここには挙げていません。これらのオプションを有効にしたときの IRAM サイズへの影響は、通常、設定項目のヘルプテキストに書いてあります。


.. only:: esp32s2 or esp32s3 or esp32p4

   キャッシュサイズを変更する
   ^^^^^^^^^^^^^^^^^^^^^^^^^^

   {IDF_TARGET_NAME} で使える RAM メモリのサイズは、キャッシュのサイズに依存します。下に挙げる Kconfig オプションでキャッシュサイズを小さくすると、使える RAM が増えます。

   .. list::

      :esp32s2: - ``CONFIG_ESP32S2_INSTRUCTION_CACHE_SIZE``
      :esp32s2: - ``CONFIG_ESP32S2_DATA_CACHE_SIZE``
      :esp32s3: - ``CONFIG_ESP32S3_INSTRUCTION_CACHE_SIZE``
      :esp32s3: - ``CONFIG_ESP32S3_DATA_CACHE_SIZE``
      :esp32p4: - ``CONFIG_CACHE_L2_CACHE_SIZE``
