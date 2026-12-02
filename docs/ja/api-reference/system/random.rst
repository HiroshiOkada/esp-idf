乱数の生成
==========

:link_to_translation:`en:[English]`

{IDF_TARGET_RF_NAME: default="Wi-Fi or Bluetooth", esp32s2="Wi-Fi", esp32h2="Bluetooth or 802.15.4 Thread/Zigbee", esp32h4="Bluetooth or 802.15.4 Thread/Zigbee", esp32c6="Wi-Fi or Bluetooth or 802.15.4 Thread/Zigbee", esp32c5="Wi-Fi or Bluetooth or 802.15.4 Thread/Zigbee", esp32s31="Wi-Fi or Bluetooth or 802.15.4 Thread/Zigbee"}
{IDF_TARGET_RF_IS: default="are", esp32s2="is"}

{IDF_TARGET_NAME} にはハードウェア乱数生成器（RNG）が内蔵されています。API :cpp:func:`esp_random` および :cpp:func:`esp_fill_random` を使って乱数値を取得できます。

乱数生成器の RNG_DATA_REG レジスタからシステムが読み取る 32 ビット値は、それぞれ真の乱数です。これらの真の乱数は、システム内の熱ノイズと非同期クロックの不一致に基づいて生成されます。

.. only:: SOC_WIFI_SUPPORTED or SOC_IEEE802154_SUPPORTED or SOC_BT_SUPPORTED

    - ノイズは高速 ADC、SAR ADC、またはその両方から来ます。高速 ADC または SAR ADC が有効なとき、生成されたビットストリームは XOR 論理ゲートを経由して乱数生成器へランダムシードとして供給されます。

.. only:: esp32p4

    - 熱ノイズは、BUF_CELL で実装されたリングオシレータ（BUF_CHAIN）が生成するカウント値と、SAR ADC エントロピーソースの両方から来ます。どちらも乱数生成のエントロピーソースとして働きます。

.. only:: esp32s31

    - 熱ノイズは、BUF_CELL で実装されたリングオシレータ（BUF_CHAIN）、RFADC、SAR ADC、40 MHz クロックなど複数のエントロピーソースから来ます。それらの出力は継続的に CRC32 計算で処理され、乱数生成器へ供給されます。

.. only:: not esp32

    - RC_FAST_CLK は非同期クロックソースであり、回路のメタスタビリティを導入して RNG エントロピーを高めます。詳細は :ref:`secondary entropy` 節を参照してください。

次の図は、{IDF_TARGET_NAME} における RNG のノイズソースを示します。

.. only:: SOC_WIFI_SUPPORTED or SOC_IEEE802154_SUPPORTED or SOC_BT_SUPPORTED

    .. image:: /../_static/esp_rng_noise_source_rf_available.svg
        :align: center

.. only:: not SOC_WIFI_SUPPORTED and not SOC_IEEE802154_SUPPORTED and not SOC_BT_SUPPORTED

    .. image:: /../_static/esp_rng_noise_source_rf_unavailable.svg
        :align: center

ハードウェア RNG は、次の条件のいずれか 1 つ以上が満たされている限り、真の乱数を生成し続けます。

.. list::

    :SOC_WIFI_SUPPORTED or SOC_IEEE802154_SUPPORTED or SOC_BT_SUPPORTED: - RF サブシステムが有効、つまり {IDF_TARGET_RF_NAME} {IDF_TARGET_RF_IS} 有効です。有効なとき、RF サブシステムは内部で高速 ADC を有効にし、エントロピーソースとして使えます。高速 ADC は、それぞれの RF サブシステムがアクティブなとき（例：スリープモードでないとき）にだけ利用可能な場合があります。詳細は :ref:`enabling RF subsystem` 節を参照してください。
    - 内部エントロピーソース SAR ADC が :cpp:func:`bootloader_random_enable` の呼び出しで有効化され、:cpp:func:`bootloader_random_disable` によりまだ無効化されていない。
    - ESP-IDF の :ref:`second-stage-bootloader` が実行中である。ESP-IDF ブートローダーの既定実装は、起動時に :cpp:func:`bootloader_random_enable` を呼び、アプリケーション実行前に :cpp:func:`bootloader_random_disable` を呼ぶためです。

これらの条件のいずれかが真のとき、物理ノイズのサンプルが内部ハードウェア RNG 状態へ継続的にミックスされ、エントロピーが供給されます。詳細は **{IDF_TARGET_NAME} Technical Reference Manual** > **Random Number Generator (RNG)** [`PDF <{IDF_TARGET_TRM_EN_URL}#rng>`__] 章を参照してください。

上記の条件がいずれも満たされない場合、RNG の出力は疑似乱数のみとみなすべきです。

.. only:: SOC_WIFI_SUPPORTED or SOC_IEEE802154_SUPPORTED or SOC_BT_SUPPORTED

    .. _enabling RF subsystem:

    RF サブシステムの有効化
    -----------------------

    RF サブシステムは、次のいずれかの API で有効化できます。

    .. list::

        :SOC_WIFI_SUPPORTED: - Wi-Fi: :cpp:func:`esp_wifi_start`
        :SOC_BT_SUPPORTED: - Bluetooth（NimBLE）: :cpp:func:`nimble_port_init()` （内部で :cpp:func:`esp_bt_controller_enable()` を呼びます）
        :SOC_BT_SUPPORTED: - Bluetooth（Bluedroid）: :cpp:func:`esp_bt_controller_enable()`
        :SOC_IEEE802154_SUPPORTED: - Thread/Zigbee: :cpp:func:`esp_openthread_init`

起動時
------

起動時、ESP-IDF ブートローダーは一時的に非 RF の内部エントロピーソース（内部基準電圧ノイズを使う SAR ADC）を有効にし、初回ブート時の鍵生成向けエントロピーを供給します。

.. only:: not SOC_WIFI_SUPPORTED and not SOC_IEEE802154_SUPPORTED and not SOC_BT_SUPPORTED

    {IDF_TARGET_NAME} では高速 ADC は利用できません。そのため、非 RF の内部エントロピーソース（SAR ADC）は、アプリケーション起動時に既定で有効のままです。

.. only:: SOC_WIFI_SUPPORTED or SOC_IEEE802154_SUPPORTED or SOC_BT_SUPPORTED

    ただしアプリケーションの実行が始まると、通常は {IDF_TARGET_RF_NAME} {IDF_TARGET_RF_IS} 初期化されるか、内部エントロピーソースが再び有効化されるまで、利用できるのは疑似乱数のみです。

    アプリケーション起動中に一時的にエントロピーソースを再有効化する場合、または {IDF_TARGET_RF_NAME} を使わないアプリケーションでは、:cpp:func:`bootloader_random_enable` を呼び出して内部エントロピーソースを再び有効にしてください。次の機能のいずれかを使う前に、:cpp:func:`bootloader_random_disable` を呼び出してエントロピーソースを再び無効にする必要があります。

    .. list::

        - ADC
        :esp32: - I2S
        :SOC_WIFI_SUPPORTED or SOC_IEEE802154_SUPPORTED or SOC_BT_SUPPORTED: - {IDF_TARGET_RF_NAME}

.. note::

    ESP-IDF セカンドステージブートローダーがブート処理中に有効にするエントロピーソースは、内部 RNG 状態にエントロピーでシードします。しかし内部ハードウェア RNG 状態は、連続した真の乱数ストリームを供給するには十分なサイズではありません。そのため、真の乱数が必要なときは常に連続的なエントロピーソースを有効にする必要があります。

.. note::

    真の乱数源が必要だがハードウェアエントロピーソースを恒久的に有効にできないアプリケーションでは、mbedTLS の CTR-DRBG や HMAC-DRBG などの強力なソフトウェア DRBG 実装の利用を検討してください。初期シードはハードウェア RNG の真の乱数から得ます。

.. only:: not esp32

    .. _secondary entropy:

    セカンダリエントロピー
    ----------------------

    {IDF_TARGET_NAME} の RNG には、非同期 8 MHz 内部オシレータのサンプリングに基づくセカンダリエントロピーソースがあります（詳細は Technical Reference Manual を参照）。このエントロピーソースは ESP-IDF では常に有効で、ハードウェアにより RNG 状態へ継続的にミックスされます。テストでは、このセカンダリエントロピーソースだけでも、メインエントロピーソースを有効にしない状態で `Dieharder`_ 乱数テストスイートを通過しました（テスト入力は、連続リセットする {IDF_TARGET_NAME} からの短いサンプルを連結して作成）。ただし現時点では、上記のとおりメインエントロピーソースも有効なときにのみ真の乱数が生成されることが保証されています。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/random.html>`_

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/random.html>`_

``getrandom()``
---------------

移植を容易にするため、Linux の ``getrandom()`` 関数互換版も提供しています。

.. code-block:: c

    #include <sys/random.h>

    ssize_t getrandom(void *buf, size_t buflen, unsigned int flags);

この関数は内部で :cpp:func:`esp_fill_random` を呼び出して実装されています。

``flags`` 引数は無視されます。この関数は常に非ブロッキングですが、乱数の強度は上記と同じ条件に依存します。

``buf`` 引数が NULL の場合は -1（``errno`` は ``EFAULT``）を返し、それ以外の場合は ``buflen`` を返します。

``getentropy()``
----------------

移植を容易にするため、Linux の ``getentropy()`` 関数互換版も提供しています。

.. code-block:: c

    #include <unistd.h>

    int getentropy(void *buffer, size_t length);

この関数は内部で :cpp:func:`getrandom` を呼び出して実装されています。

乱数の強度は上記と同じ条件に依存します。

成功時は 0 を返し、失敗時は -1 で ``errno`` は次のように設定されます。

    - ``buffer`` 引数が NULL の場合は ``EFAULT``。
    - ``length`` が 256 を超える場合は ``EIO``。

.. _Dieharder: https://webhome.phy.duke.edu/~rgb/General/dieharder.php
