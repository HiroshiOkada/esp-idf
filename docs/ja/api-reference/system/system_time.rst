システム時刻
============

:link_to_translation:`en:[English]`

概要
--------

{IDF_TARGET_NAME} は、システム時刻の維持のために 2 つのハードウェアタイマーを使用します。アプリケーションの目的とシステム時刻の精度要件に応じて、ハードウェアタイマーの一方または両方でシステム時刻を維持できます。2 つのハードウェアタイマーは次のとおりです。

- **RTC タイマー**: 各種スリープモードで時刻を維持でき、電源投入リセットを除くあらゆるリセットをまたいで時刻を保持できます（電源投入リセットは RTC タイマーをリセットします）。周波数偏差は `RTC タイマーのクロックソース`_ に依存し、精度への影響はスリープモード時のみで、その場合の時間分解能は 6.6667 μs です。

- **高分解能タイマー**: スリープモードでは利用できず、リセット後も保持されませんが、より高い精度があります。このタイマーは APB_CLK クロックソース（通常 80 MHz）を使用し、周波数偏差は ±10 ppm 未満です。時間は 1 μs 分解能で測定されます。

システム時刻の維持に使用できるハードウェアタイマーの組み合わせは次のとおりです。

- RTC と高分解能タイマー（既定）
- RTC
- 高分解能タイマー
- なし

最高精度が得られるため、既定のオプションを使用することを推奨します。ただし、``CONFIG_LIBC_TIME_SYSCALL`` 設定オプションで別の設定を選ぶこともできます。


.. _rtc-clock-source-choice:

RTC タイマーのクロックソース
----------------------------

RTC タイマーには次のクロックソースがあります。

.. list::

    - ``Internal 90–150 kHz (depending on chip) RC oscillator`` （既定）: ディープスリープ時の消費電流が最も低く、外部部品に依存しません。ただし、このクロックソースの周波数安定性は温度変動の影響を受けるため、ディープスリープおよびライトスリープの両方で時刻が drift することがあります。

    :not esp32c2: - ``External 32 kHz crystal``: 外部水晶ピンに 32 kHz 水晶を接続する必要があります。このソースはわずかにディープスリープ電流が大きくなる（1 μA 増）代わりに、より良い周波数安定性を提供します。接続するピンについては `データシート <{IDF_TARGET_DATASHEET_EN_URL}>`__ を参照してください。

    :not esp32p4 and not esp32s31: - ``External 32 kHz oscillator``: 外部回路で生成した 32 kHz クロックを使用できます。外部クロック信号は外部オシレータピンに接続する必要があります。入力振幅は、デジタル回路が論理 High と Low を正しく区別できるようにする必要があります。テスト結果では 1.7 V が High と Low のしきい値であることが示されています。したがって、入力波形のピーク値が 1.7 V を超え、最小値が 1.7 V 未満であることを確認してください。ピン接続の詳細は `データシート <{IDF_TARGET_DATASHEET_EN_URL}>`__ を参照してください。

    :esp32 or esp32s2 or esp32s3 or esp32c2 or esp32c3: - ``Internal 8.5–17.5 MHz oscillator (depending on chip), divided by 256``: 外部部品を必要とせず、``Internal 90–150 kHz RC oscillator`` より周波数安定性が良い代わりに、ディープスリープ電流が大きくなります（5 μA 増）。

選択は、スリープモードにおけるシステム時刻の精度と消費電力の要件によります。RTC クロックソースを変更するには、プロジェクト設定で ``CONFIG_RTC_CLK_SRC`` を設定します。

外部水晶または外部オシレータの配線要件の詳細は、`Hardware Design Guidelines <https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/{IDF_TARGET_PATH_NAME}>`_ を参照してください。

RTC タイマークロックソースの選択
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

次の場合は、既定の **内部 RC オシレータ** を使用します。

- バッテリー駆動やエネルギー制約のあるデバイスでは、スリープ時の消費電流を最小化することが重要です。
- スリープモード中の高精度な時刻は不要です。1 時間あたり数秒程度の時刻 drift は許容できます。
- 外部部品とハードウェア構成を最小化することが優先されます。
- 動作温度が比較的安定しています（周波数変動を抑えられます）。
- Bluetooth LE の省電力を使わない、または接続なしのレガシーアドバタイズ／スキャンのみを使います。

次の場合は **外部 32 kHz 水晶** または **外部 32 kHz オシレータ** を使用します。

- ディープスリープおよびライトスリープ中の正確な時刻維持が必要です。
- スリープ電流のわずかな増加（通常数 μA）は電力予算内に収まります。
- 設計上、外部部品の追加が許容されます。
- 動作温度が大きく変動する可能性があります。
- Bluetooth LE の省電力が有効で、接続が必要です。

一部のチップでは **内部オシレータ** オプションが提供され、内部 RC オシレータと外部 32 kHz 水晶／オシレータの中間的なトレードオフです。外部部品を必要とせず、内部 RC より周波数安定性が良い代わりに、スリープ電流が大きくなります。Bluetooth LE を使用する場合は、内部オシレータが Bluetooth LE のスリープクロック精度要件を満たすか検証してください（下記参照）。

多くの設計では、スリープ中の RTC タイマー周波数安定性の大幅な改善と時刻 drift の低減に対し、追加のスリープ電流は妥当なトレードオフです。

**Bluetooth LE** では、スリープクロック精度が 500 PPM 以内である必要があります。RTC クロックソースはこの要件を満たさないことがあり、接続確立の失敗、予期しないタイムアウト、または Espressif 以外のピアデバイスとの非互換につながることがあります。

.. only:: SOC_BLE_SUPPORTED

    Bluetooth LE のクロック構成と消費電力の詳細な比較は、英語版の `Low Power Mode in Bluetooth LE <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/low-power-mode/low-power-mode-ble.html>`_ を参照してください。


現在時刻の取得
----------------

現在時刻を取得するには、POSIX 関数 ``gettimeofday()`` を使用します。さらに、次の標準 C ライブラリ関数で時刻を取得し操作できます。

.. code-block:: bash

    gettimeofday
    time
    asctime
    clock
    ctime
    difftime
    gmtime
    localtime
    mktime
    strftime
    adjtime*

スムーズな時刻調整を止め、現在時刻を直ちに更新するには、POSIX 関数 ``settimeofday()`` を使用します。

1 秒分解能で時刻を取得する必要がある場合は、次のコードスニペットを使用します。

.. code-block:: c

    time_t now;
    char strftime_buf[64];
    struct tm timeinfo;

    time(&now);
    // Set timezone to China Standard Time
    setenv("TZ", "CST-8", 1);
    tzset();

    localtime_r(&now, &timeinfo);
    strftime(strftime_buf, sizeof(strftime_buf), "%c", &timeinfo);
    ESP_LOGI(TAG, "The current date/time in Shanghai is: %s", strftime_buf);

1 マイクロ秒分解能で時刻を取得する必要がある場合は、次のコードスニペットを使用します。

.. code-block:: c

    struct timeval tv_now;
    gettimeofday(&tv_now, NULL);
    int64_t time_us = (int64_t)tv_now.tv_sec * 1000000L + (int64_t)tv_now.tv_usec;

.. _system-time-sntp-sync:

SNTP による時刻同期
-------------------------

現在時刻を設定するには、POSIX 関数 ``settimeofday()`` と ``adjtime()`` を使用できます。これらは内部的に lwIP SNTP ライブラリで、NTP サーバーから応答を受信したときに現在時刻を設定するために使われます。lwIP SNTP ライブラリから独立してこれらの関数を使用することもできます。

一部の lwIP API（SNTP 関数を含む）はスレッドセーフではないため、SNTP モジュールとやり取りするときは :doc:`esp_netif コンポーネント <../network/esp_netif>` の使用を推奨します。

特定の SNTP サーバーを初期化して SNTP サービスを開始するには、サーバー名を指定して既定の SNTP サーバー構成を作成し、:cpp:func:`esp_netif_sntp_init()` を呼んでサーバーを登録し SNTP サービスを開始します。

.. code-block:: c

    esp_sntp_config_t config = ESP_NETIF_SNTP_DEFAULT_CONFIG("pool.ntp.org");
    esp_netif_sntp_init(&config);

このコードは、SNTP サーバーから応答を受信すると自動的に時刻同期を行います。時刻が同期されるまで待ちたい場合は、:cpp:func:`esp_netif_sntp_sync_wait()` を使用できます。アプリケーションは、時刻が同期されたときに投稿されるイベント（``NETIF_SNTP_EVENT``、ID ``NETIF_SNTP_TIME_SYNC``）を購読することもできます。イベントデータは、同期された ``timeval`` を含む :cpp:type:`esp_netif_sntp_time_sync_t` へのポインタです。

.. code-block:: c

    if (esp_netif_sntp_sync_wait(pdMS_TO_TICKS(10000)) != ESP_OK) {
        printf("Failed to update system time within 10s timeout");
    }

複数の NTP サーバーを設定する場合（または DHCP 提供の NTP サーバーなどの高度な設定を使う場合）は、:doc:`esp_netif <../network/esp_netif>` ドキュメント内の :ref:`esp_netif-sntp-api` の詳細説明を参照してください。

lwIP SNTP ライブラリは、次のいずれかの同期モードで動作できます。

- :cpp:enumerator:`SNTP_SYNC_MODE_IMMED` （既定）: ``settimeofday()`` を使用した SNTP サーバーからの応答受信後、直ちにシステム時刻を更新します。
- :cpp:enumerator:`SNTP_SYNC_MODE_SMOOTH`: ``adjtime()`` で時刻誤差を段階的に減らすことで、スムーズに時刻を更新します。SNTP 応答時刻とシステム時刻の差が 35 分以上の場合は、``settimeofday()`` で直ちにシステム時刻を更新します。

:cpp:enumerator:`SNTP_SYNC_MODE_SMOOTH` モードを選ぶ場合は、SNTP 構成構造体で :cpp:member:`esp_sntp_config::smooth` を ``true`` に設定してください。そうでなければ（既定でも）:cpp:enumerator:`SNTP_SYNC_MODE_IMMED` モードが使用されます。

時刻が同期されたときに呼ばれるコールバック関数を設定するには、構成構造体の :cpp:member:`esp_sntp_config::sync_cb` フィールドを使用します。

この初期化コードを持つアプリケーションは、定期的に時刻を同期します。同期周期は ``CONFIG_LWIP_SNTP_UPDATE_DELAY`` （既定は 1 時間）で決まります。変数を変更するには、プロジェクト設定で ``CONFIG_LWIP_SNTP_UPDATE_DELAY`` を設定します。

lwIP SNTP ライブラリに基づく時刻同期の実装例は、:example:`protocols/sntp` ディレクトリにあります。

lwIP API を直接使用することも可能ですが、スレッドセーフに注意する必要があります。スレッドセーフな API は次のとおりです。

- :cpp:func:`sntp_set_time_sync_notification_cb` は、時刻同期プロセスを通知するコールバック関数を設定できます。
- :cpp:func:`sntp_get_sync_status` と :cpp:func:`sntp_set_sync_status` は、時刻同期ステータスの取得／設定に使えます。
- :cpp:func:`sntp_set_sync_mode` は同期モードを設定できます。
- :cpp:func:`esp_sntp_setoperatingmode` は動作モードの設定、:cpp:enumerator:`ESP_SNTP_OPMODE_POLL` と :cpp:func:`esp_sntp_init` は SNTP モジュールの初期化に使えます。
- :cpp:func:`esp_sntp_setservername` は SNTP サーバーを 1 台構成します。


タイムゾーン
------------

ローカルタイムゾーンを設定するには、次の POSIX 関数を使用します。

1. デバイスの場所に基づき、``setenv()`` で ``TZ`` 環境変数を正しい値に設定します。時刻文字列の形式は `GNU libc ドキュメント <https://www.gnu.org/software/libc/manual/html_node/TZ-Variable.html>`_ で説明されているものと同じです（実装は異なります）。
2. 新しいタイムゾーン用に C ライブラリのランタイムデータを更新するため ``tzset()`` を呼び出します。

これらの手順が完了したら、標準 C ライブラリ関数 ``localtime()`` を呼び出すと、タイムゾーンオフセットと夏時間を考慮した正しいローカル時刻が返ります。


2036 年および 2038 年のオーバーフロー問題
-----------------------------------------

SNTP/NTP の 2036 年オーバーフロー
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

SNTP/NTP タイムスタンプは 64 ビット符号なし固定小数点数で表され、上位 32 ビットが整数部、下位 32 ビットが小数部です。64 ビット符号なし固定小数点数は、1900 年 1 月 1 日 00:00 からの秒数を表すため、SNTP/NTP 時刻は 2036 年にオーバーフローします。

この問題に対処するため、慣例により SNTP/NTP タイムスタンプの有効期間は、整数部の最上位ビット（慣例ではビット 0）を使って 1968 年から 2104 年の時間範囲を示すことで延長されています（詳細は `RFC2030 <https://www.rfc-editor.org/rfc/rfc2030>`_ を参照）。この慣例は lwIP ライブラリの SNTP モジュールで実装されています。したがって ESP-IDF の SNTP 関連関数は 2104 年まで将来対応です。


Unix 時刻の 2038 年オーバーフロー
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Unix 時刻（型 ``time_t``）は以前は 32 ビット符号付き整数で表され、2038 年にオーバーフローしていました（`Y2K38 問題 <https://en.wikipedia.org/wiki/Year_2038_problem>`_）。Y2K38 問題に対処するため、ESP-IDF は v5.0 リリースから ``time_t`` を 64 ビット符号付き整数で表し、``time_t`` のオーバーフローをさらに約 2920 億年先まで先送りしています。


API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/system_time.html>`_
