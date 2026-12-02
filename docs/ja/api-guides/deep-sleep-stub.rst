ディープスリープウェイクスタブ
==============================

:link_to_translation:`en:[English]`

はじめに
--------

ディープスリープモードからのウェイクアップ時間は、ROM と RAM の両方が電源断されるため、ライトスリープやモデムスリープよりはるかに長く、CPU は SPI ブートにさらに時間が必要です。ただし {IDF_TARGET_NAME} はディープスリープ復帰時に「ディープスリープウェイクスタブ」を実行することをサポートします。この関数はチップがウェイクアップしてすぐ、通常の初期化・ブートローダー・ESP-IDF コードが実行される前に動きます。

具体的にはディープスリープからの復帰後、{IDF_TARGET_NAME} は部分初期化を開始します。その後 RTC fast メモリを CRC で検証し、検証に成功するとウェイクスタブコードが実行されます。

{IDF_TARGET_NAME} はディープスリープから起きた直後なので、ほとんどのペリフェラルはリセット状態です。SPI フラッシュはマップされていません。したがってウェイクスタブコードが呼べるのは ROM に実装された関数か RTC fast メモリに読み込まれた関数だけです。RTC fast メモリはディープスリープ中も内容を保持します。

以上より、ウェイクスタブ機能を使うとディープスリープからの復帰直後に、フル起動を待たずに一部のコードを素早く実行できます。ただしスタブのサイズは RTC fast メモリのサイズに制限されます。

.. only:: SOC_RTC_SLOW_MEM_SUPPORTED

    {IDF_TARGET_NAME} は RTC fast メモリと RTC slow メモリを含む RTC メモリをサポートします。ウェイクスタブコードは RTC fast メモリに読み込み、コードが使うデータは RTC fast または RTC slow メモリに格納します。

.. only:: not SOC_RTC_SLOW_MEM_SUPPORTED

    {IDF_TARGET_NAME} は RTC fast メモリのみをサポートします。ウェイクスタブコードとそれが使うデータは RTC fast メモリに読み込む必要があります。

以下では、アプリケーションでウェイクスタブコードを実装する方法を説明します。

ウェイクスタブの実装
--------------------

esp-idf におけるウェイクスタブは関数 :cpp:func:`esp_wake_deep_sleep()` で実現されます。SoC がディープスリープから復帰するたびにこの関数が実行されます。この関数は既定の :cpp:func:`esp_default_wake_deep_sleep()` に弱リンクされているため、アプリケーションに ``esp_wake_deep_sleep()`` という名前の関数があると、esp-idf の既定版 :cpp:func:`esp_default_wake_deep_sleep()` は上書きされます。

アプリケーションで :cpp:func:`esp_wake_deep_sleep()` を実装することはディープスリープ機能利用の必須条件ではありません。SoC 復帰直後に特定の動作を入れたい場合にのみ必要になります。

カスタムウェイクスタブを開発する場合、最初に既定関数 :cpp:func:`esp_default_wake_deep_sleep()` を呼ぶ必要があります。

また、:cpp:func:`esp_set_deep_sleep_wake_stub()` をランタイムで呼ぶことで、異なるウェイクスタブを切り替えられます。

アプリケーションでのウェイクスタブ実装には次のステップが含まれます。

.. list::

    - ウェイクスタブコードを RTC fast メモリへ読み込む
    :SOC_RTC_SLOW_MEM_SUPPORTED: - データを RTC メモリへ読み込む
    :not SOC_RTC_SLOW_MEM_SUPPORTED: - データを RTC fast メモリへ読み込む

ウェイクスタブコードを RTC Fast メモリへ読み込む
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ウェイクスタブコードが呼べるのは ROM 上か RTC fast メモリに読み込まれた関数だけです。その他の RAM 領域は未初期化でランダムデータです。ウェイクスタブは一時保存に他の RAM を使えますが、ディープスリープへ戻るか esp-idf を起動すると内容は上書きされます。

ウェイクスタブコードはメイン esp-idf アプリケーションの一部です。通常の esp-idf 実行中、関数はウェイクスタブコードを呼んだり RTC メモリにアクセスしたりでき、アプリケーションの通常の一部として扱えます。

ウェイクスタブコードは RTC fast メモリ上に置く必要があります。次の 2 通りで実現できます。

- 属性 ``RTC_IRAM_ATTR`` を使い :cpp:func:`esp_wake_deep_sleep()` を RTC fast メモリへ配置します。

.. code:: c

    void RTC_IRAM_ATTR esp_wake_deep_sleep(void) {
        esp_default_wake_deep_sleep();
        // Add additional functionality here
    }

第 1 の方法は短く単純なコード、または「通常」と「RTC」の両方を含むソースファイル向けです。

- 関数 :cpp:func:`esp_wake_deep_sleep()` を ``rtc_wake_stub`` で始まる任意のソースファイルに置きます。``rtc_wake_stub*`` という名前のファイルは、リンカにより内容が自動的に RTC fast メモリへ配置されます。

第 2 の方法は RTC fast メモリに長いコードを書く場合に適しています。

.. only:: SOC_RTC_SLOW_MEM_SUPPORTED

    ウェイクスタブデータを RTC メモリへ読み込む
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    RTC メモリにはウェイクスタブコードが使う読み取り専用データを含める必要があります。RTC メモリ上のデータは SoC が再起動するたびに初期化されますが、ディープスリープからの復帰時はディープスリープに入る前に保持されていたデータが維持されます。ウェイクスタブが使うデータは RTC fast メモリまたは RTC slow メモリ上に常駐する必要があります。

    データは次の 2 通りで指定できます。

    - 属性 ``RTC_DATA_ATTR`` と ``RTC_RODATA_ATTR`` でそれぞれ書き込み可能データと読み取り専用データを指定します。

    .. code:: c

        RTC_DATA_ATTR int wake_count;

        void RTC_IRAM_ATTR esp_wake_deep_sleep(void) {
            esp_default_wake_deep_sleep();
            static RTC_RODATA_ATTR const char fmt_str[] = "Wake count %d\n";
            esp_rom_printf(fmt_str, wake_count++);
        }

    ``RTC_DATA_ATTR`` と ``RTC_RODATA_ATTR`` でマークしたデータの配置先 RTC メモリ領域は、menuconfig オプション ``CONFIG_{IDF_TARGET_CFG_PREFIX}_RTCDATA_IN_FAST_MEM`` で設定できます。このオプションで slow メモリ領域を ULP プログラム用に残せます。有効にすると ``RTC_DATA_ATTR`` と ``RTC_RODATA_ATTR`` のデータは RTC fast メモリセグメントへ置かれ、無効時は RTC slow メモリ（既定）へ行きます。このオプションは RTC fast メモリが PRO_CPU のみアクセスできるため ``CONFIG_FREERTOS_UNICORE`` に依存します。

    .. only:: esp32

        RTC fast メモリは PRO_CPU のみアクセスできるため、このオプションは ``CONFIG_FREERTOS_UNICORE`` に依存します。

        属性 ``RTC_FAST_ATTR`` と ``RTC_SLOW_ATTR`` で、それぞれ RTC fast メモリと RTC slow メモリへ強制配置するデータを指定できます。``RTC_FAST_ATTR`` のデータへのアクセスは PRO_CPU のみ許可されます。

    .. only:: esp32s2 or esp32s3

        属性 ``RTC_FAST_ATTR`` と ``RTC_SLOW_ATTR`` で、それぞれ RTC fast メモリと RTC slow メモリへ強制配置するデータを指定できます。


.. only:: not SOC_RTC_SLOW_MEM_SUPPORTED

    ウェイクスタブデータを RTC Fast メモリへ読み込む
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ウェイクスタブコードが使うデータは RTC fast メモリ上に常駐する必要があります。

    データは次の 2 通りで指定できます。

    - ``RTC_DATA_ATTR`` と ``RTC_RODATA_ATTR`` でそれぞれ書き込み可能データと読み取り専用データを指定します。

    .. code:: c

        RTC_DATA_ATTR int wake_count;

        void RTC_IRAM_ATTR esp_wake_deep_sleep(void) {
            esp_default_wake_deep_sleep();
            static RTC_RODATA_ATTR const char fmt_str[] = "Wake count %d\n";
            esp_rom_printf(fmt_str, wake_count++);
        }

    属性 ``RTC_FAST_ATTR`` と ``RTC_SLOW_ATTR`` はそれぞれ RTC fast メモリと RTC slow メモリへ強制配置しますが、{IDF_TARGET_NAME} は RTC fast メモリのみのため、両属性ともこの領域にマップされます。

ただし、この方法で使う文字列定数は配列として宣言し、上記の例のように ``RTC_RODATA_ATTR`` を付ける必要があります。

- データを ``rtc_wake_stub`` で始まる任意のソースファイルに置きます。例は :example_file:`system/deep_sleep_wake_stub/main/rtc_wake_stub_example.c` を参照してください。

.. code:: c

    if (s_count >= s_max_count) {
        // Reset s_count
        s_count = 0;

        // Set the default wake stub.
        // There is a default version of this function provided in esp-idf.
        esp_default_wake_deep_sleep();

        // Return from the wake stub function to continue
        // booting the firmware.
        return;
    }

第 2 の方法は文字列やより複雑なコードを含める場合に適しています。

ウェイクアップ時間短縮のため Kconfig オプション ``CONFIG_BOOTLOADER_SKIP_VALIDATE_IN_DEEP_SLEEP`` を有効にできます。詳細は :doc:`ディープスリープからの高速起動 <bootloader>` を参照してください。

上記の関数はすべて :component_file:`esp_sleep/include/esp_sleep.h` で宣言されています。

アプリケーション例
------------------

.. only:: SOC_RTC_FAST_MEM_SUPPORTED

    - :example:`system/deep_sleep_wake_stub` は、{IDF_TARGET_NAME} でディープスリープウェイクスタブを使い、ウェイクアップ直後にスリープに戻る前に（ウェイクスタブコードで）素早くタスクを実行する方法を示します。

ディープスリープ復帰からウェイクスタブ実行までの時間測定
--------------------------------------------------------

一部の低電力シナリオでは、{IDF_TARGET_NAME} チップがディープスリープから復帰してウェイクスタブ関数を実行するまでの時間を測定したいことがあります。

本節ではこのウェイクアップ時間を測る 2 つの方法を説明します。

方法 1: CPU サイクルカウントで推定
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

この方法は CPU 内部のサイクルカウンタでウェイクアップ時間を推定します。スタブの先頭（``esp_deep_sleep_wake_stub_fn_t`` 型の関数）で現在の CPU サイクルカウントを読み、動作中の CPU 周波数に基づいて時間に変換します。

参考例: :example:`system/deep_sleep_wake_stub`。

実行後、次のようなログが表示されます。

.. code-block:: bash

    Enabling timer wakeup, 10s
    Entering deep sleep
    ESP-ROM:esp32c3-api1-20210207
    Build:Feb  7 2021
    rst:0x5 (DSLEEP),boot:0xc (SPI_FAST_FLASH_BOOT)
    wake stub: wakeup count is 1, wakeup cause is 8, wakeup cost 12734 us
    wake stub: going to deep sleep
    ESP-ROM:esp32c3-api1-20210207
    Build:Feb  7 2021
    rst:0x5 (DSLEEP),boot:0xc (SPI_FAST_FLASH_BOOT)

``wakeup cost 12734 us`` がディープスリープ復帰からウェイクスタブ実行までの時間です。

利点:

- 外部ハードウェア不要
- 実装が容易

制限:

- 測定時間に初期化フローの一部が含まれる可能性がある
- 超精密なタイミング解析には不向き

方法 2: GPIO ピンとロジアナライザー
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

1 つの GPIO ピンをウェイクアップソースに、別の GPIO ピンをウェイクスタブ実行開始の合図に使えます。ロジアナライザーでこれら GPIO 遷移のタイミングを観測すると、復帰からスタブ実行までの正確な測定が得られます。

下のスクリーンショットでは GPIO4 がウェイクアップソース、GPIO5 がウェイクスタブ実行開始を示します。GPIO4 の High から GPIO5 の High までの時間が、復帰からスタブ実行までの時間です。

.. figure:: ../../_static/deep-sleep-stub-logic-analyzer-result.png
    :align: center
    :alt: Time from Wake-up to Stub Execution
    :width: 100%

    復帰からスタブ実行までの時間

``2.657ms`` がディープスリープ復帰からウェイクスタブ実行までの時間です。

利点:

- 高精度
- ハードウェアタイミング検証に有用

制限:

- 外部機器（ロジアナライザーまたはオシロスコープ）が必要
- カスタムボードではテスト配線が必要な場合がある

推奨
^^^^

- 手早い推定やソフトウェアのみのテストには方法 1 で十分です。
- 精密検証とハードウェアレベルのタイミングには方法 2 を推奨します。
