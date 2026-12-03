モジュールの消費電流測定
========================

:link_to_translation:`en:[English]`

{IDF_TARGET_SOC_BOOT_PIN:default="Not updated", esp32="IO0", esp32s2="IO0", esp32s3="IO0", esp32c3="IO9", esp32c2="IO9", "esp32c6"="IO9", "esp32h2"="IO9", "esp32p4"="IO35", "esp32c5"="IO28", "esp32c61"="IO9", "esp32s31"="IO61"}

Deep-sleep モード、:doc:`その他の省電力モード </api-reference/system/sleep_modes>`、アクティブモードでの `モジュール <https://www.espressif.com/en/products/modules>`__ 消費電流を把握したい場合、電力消費に敏感なアプリケーション開発に役立ちます。本節では、そのようなアプリケーションを動かすモジュールの消費電流の測定方法を紹介します。


測定に関する注意
----------------

開発ボードは使えるか？
^^^^^^^^^^^^^^^^^^^^^^

.. only:: esp32c6

    {IDF_TARGET_NAME} では、`ESP32-C6-DevKitC-1 <https://docs.espressif.com/projects/espressif-esp-dev-kits/en/latest/esp32c6/esp32-c6-devkitc-1/index.html>`__ や `ESP32-C6-DevKitM-1 <https://docs.espressif.com/projects/espressif-esp-dev-kits/en/latest/esp32c6/esp32-c6-devkitm-1/index.html>`__ などの開発ボードで、ヘッダーからモジュール電流を測定でき、対応モジュールの消費電流を測れます。

.. only:: esp32h2

    {IDF_TARGET_NAME} では、`ESP32-H2-DevKitM-1 <https://docs.espressif.com/projects/espressif-esp-dev-kits/en/latest/esp32h2/esp32-h2-devkitm-1/index.html>`__ などの開発ボードで、ヘッダーからモジュール電流を測定でき、対応モジュールの消費電流を測れます。

.. only:: esp32c5

    {IDF_TARGET_NAME} では、`ESP32-C5-DevKitC-1 <https://docs.espressif.com/projects/espressif-esp-dev-kits/en/latest/esp32c5/esp32-c5-devkitc-1/index.html>`__ などの開発ボードで、ヘッダーからモジュール電流を測定でき、対応モジュールの消費電流を測れます。

.. only:: esp32c61

    {IDF_TARGET_NAME} では、`ESP32-C61-DevKitC-1 <https://docs.espressif.com/projects/espressif-esp-dev-kits/en/latest/esp32c61/esp32-c61-devkitc-1/index.html>`__ などの開発ボードで、ヘッダーからモジュール電流を測定でき、対応モジュールの消費電流を測れます。

.. only:: esp32c6 or esp32h2 or esp32c5 or esp32c61

    このような開発ボードでは、:example:`deep_sleep <system/deep_sleep>` 例をチップにフラッシュして Deep-sleep モードの消費電流を測れます。次の方法で {IDF_TARGET_NAME} チップ搭載の素子モジュールの電流も測定できます。

.. only:: esp32 or esp32s2 or esp32s3 or esp32c2 or esp32c3 or esp32p4 or esp32s31

    {IDF_TARGET_NAME} では、:example:`deep_sleep <system/deep_sleep>` 例をフラッシュしてもボード上の一部回路がまだ電力を消費するため、開発ボードを直接使って対応モジュールの消費電流を測ることは推奨しません。モジュールの電流を測るにはモジュールへの電源回路を切り離す必要があり、不便で測定コストも増えます。


適切な電流計の選び方
^^^^^^^^^^^^^^^^^^^^

:example:`deep_sleep <system/deep_sleep>` 例では、モジュールは 20 秒ごとにウェイクアップします。Deep-sleep モードではモジュール電流は数マイクロアンペア（μA）程度ですが、アクティブモードではミリアンペア（mA）オーダーです。この広いダイナミックレンジでは正確な測定が難しくなります。通常の電流計では測定レンジを十分速く動的に切り替えられません。

.. note::
    :example:`deep_sleep <system/deep_sleep>` 例は、対応チップでは既定で GPIO/EXT0/EXT1 ウェイクアップソースを有効にします。これらのソース用ピンでは内部プルアップ／プルダウンが有効のまま残り、漏れ電流を生じ、測定された Deep-sleep 電流がチップデータシートの Deep-sleep 値より高くなることがあります。データシート値に近づけるには、例の構成でこれらのウェイクアップソースを無効にし（``idf.py menuconfig`` など）、タイマーウェイクアップのみ、または意図的に試すウェイクアップソースのみを残してください。

さらに通常の電流計は内部抵抗が比較的大きく、電圧降下が大きくなります。供給電圧が最小必要電圧を下回るとモジュールが不安定になることがあります。

そのため Deep-sleep モードの電流測定に適した電流計は、内部抵抗が低く、理想的には電流レンジを動的に切り替えることです。推奨は `Joulescope 電流計 <https://www.joulescope.com/>`__ と `Nordic Power Profiler Kit II <https://www.nordicsemi.com/Products/Development-hardware/Power-Profiler-Kit-2.?lang=en>`__ です。


Joulescope 電流計
"""""""""""""""""

Joulescope 電流計は高速サンプリングと急速なダイナミック電流レンジ切り替えを組み合わせ、急激に変動する消費電流を持つデバイスでも正確で途切れのない電流・エネルギー測定を提供します。Joulescope はアンペアからナノアンペアまで 9 桁オーダーの電流を正確に測定します。この広いレンジで正確な電流測定が可能です。Joulescope の 1 A 時の総電圧降下は 25 mV で、モジュールを正常動作させたままにできます。これらの特性から、Deep-sleep モードとウェイクアップモードの切り替えを測るのに適しています。

Joulescope には表示画面がありません。測定モジュールの電流波形を表示するには PC に接続する必要があります。手順はメーカー提供のドキュメントに従ってください。


Nordic Power Profiler Kit II
""""""""""""""""""""""""""""

Nordic Power Profiler Kit II は高ダイナミックレンジの高度なアナログ測定部を持ちます。低消費電力組み込みアプリケーションで典型的な、数マイクロアンペアから 1 A までの範囲全体で正確な消費電力測定ができます。分解能は測定レンジにより 100 nA から 1 mA まで変わり、低消費電力最適化システムでよく見られる小さなスパイクを検出するのに十分な精度があります。


ハードウェア接続
----------------

素子モジュールの消費電力を測るには、`ESP-Prog <https://docs.espressif.com/projects/espressif-esp-dev-kits/en/latest/other/esp-prog/user_guide.html>`__ で :example:`deep_sleep <system/deep_sleep>` 例をモジュールにフラッシュし測定中に給電する、適切な電流計（ここでは Joulescope）、コンピュータ、必要なジャンパ線付きの素子モジュールが必要です。接続は次の図を参照してください。

.. figure:: /../_static/hardware_connection_power_measure.png
    :align: center
    :scale: 80%
    :alt: ハードウェア接続（クリックで拡大）

    ハードウェア接続（クリックで拡大）

測定対象モジュールの **UART TX**、**UART RX**、**SPI Boot**、**Enable**、**Ground** ピンを ESP-Prog の対応ピンに接続し、ESP-Prog の **VPROG** ピンを Joulescope の **IN+** 端子に、Joulescope の **OUT+** 端子を測定モジュールの **Power supply (3V3)** ピンに接続します。モジュールごとのピン名は下記一覧を参照してください。

.. list-table:: {IDF_TARGET_NAME} チップベースのモジュールのピン名
    :header-rows: 1
    :widths: 50 50
    :align: center

    * - モジュールピンの機能
      - ピン名

    * - UART TX
      - TXD0

    * - UART RX
      - RXD0

    * - SPI Boot
      - {IDF_TARGET_SOC_BOOT_PIN}

    * - Enable
      - EN

    * - Power Supply
      - 3V3

    * - Ground
      - GND

.. only:: esp32

    ESP32 チップベースのモジュールでは、UART TX と UART RX のピン名は U0TXD と U0RXD の場合もあります。

.. only:: esp32c2

    ESP32-C2 チップベースのモジュールでは、UART TX と UART RX のピン名は TXD と RXD の場合もあります。

.. only:: esp32c3

    ESP32-C3 チップベースのモジュールでは、UART TX と UART RX のピン名は TXD と RXD、TX と RX、TX0 と RX0 の場合もあります。

ピン名の詳細は `各モジュールのデータシート <https://www.espressif.com/en/support/download/documents/modules>`__ を参照してください。


測定手順
--------

測定例として ESP32-S3-WROOM-1 を使用します。他モジュールも同様に測定できます。各モードでのチップ消費電流の詳細は、対応する `チップデータシート <https://www.espressif.com/en/support/download/documents/chips?keys=&field_download_document_type_tid%5B%5D=510>`__ の Current Consumption 小節を参照してください。

Deep-sleep モードの電流は次の手順で測定できます。

- 前述のハードウェア接続に従って機器を接続します。

- :example:`deep_sleep <system/deep_sleep>` 例をモジュールにフラッシュします。詳細は Linux または macOS では :doc:`Linux および macOS でプロジェクトを開始する </get-started/linux-macos-start-project>`、Windows では :doc:`Windows でプロジェクトを開始する </get-started/windows-start-project>` を参照してください。

.. only:: esp32 or esp32s2 or esp32s3

    ``idf.py menuconfig`` で例を構成するときは、ベース電流を下げるため ``Example Configuration`` で ``Enable touch wake up`` を無効にしてください。

.. only:: esp32

    GPIO12 に外部抵抗があるモジュール（ESP32-WROVER-E/IE など）では、Deep-sleep に入る前に :cpp:func:`rtc_gpio_isolate` を呼ぶべきです。GPIO12 ピンを外部回路から切り離し、消費電流をさらに最小化するためです。他のモジュールでは本関数を呼ぶ必要はなく、そうすると異常な結果になることがあります。

- 既定ではモジュールは 20 秒ごとにウェイクアップします（例のコードを変更してタイミングを変えられます）。例が期待どおり動作するかは ``idf.py -p PORT monitor`` でモニタできます（PORT はシリアルポート名に置き換えてください）。

- Joulescope ソフトウェアを開き、下図のような電流波形を確認します。

波形から、Deep-sleep モードでのモジュール電流は 8.14 μA であることがわかります。アクティブモードでは約 23.88 mA です。波形は Deep-sleep モードでの平均消費電力 26.85 μW、アクティブモードでの平均 78.32 mW も示します。

.. figure:: /../_static/current_measure_waveform.png
    :align: center
    :scale: 100%
    :alt: ESP32-S3-WROOM-1 の電流波形（クリックで拡大）

    ESP32-S3-WROOM-1 の電流波形（クリックで拡大）

下図は 1 サイクルの総消費電力 6.37 mW を示します。

.. figure:: /../_static/power_measure_waveform.png
    :align: center
    :scale: 100%
    :alt: ESP32-S3-WROOM-1 の消費電力（クリックで拡大）

    ESP32-S3-WROOM-1 の消費電力（クリックで拡大）

これらの各モードの消費電力を参考に、アプリケーションの消費電力を見積もり、適切な電源を選べます。
