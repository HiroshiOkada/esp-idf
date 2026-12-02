クロックツリー
==============

:link_to_translation:`en:[English]`

{IDF_TARGET_RC_FAST_VAGUE_FREQ: default="17.5", esp32="8", esp32s2="8", esp32h2="8", esp32h21="20", esp32h4="20"}

{IDF_TARGET_RC_FAST_ADJUSTED_FREQ: default="17.5", esp32="8.5", esp32s2="8.5", esp32h2="8.5", esp32h21="20", esp32h4="20"}

{IDF_TARGET_XTAL_FREQ: default="40", esp32="2 ~ 40", esp32c2="40/26", esp32h2="32", esp32c5="48", esp32h21="32", esp32h4="32"}

{IDF_TARGET_RC_SLOW_VAGUE_FREQ: default="136", esp32="150", esp32s2="90", esp32h21="600", esp32h4="600"}

{IDF_TARGET_OSC_SLOW_PIN: default="GPIO0", esp32c2="pin0 (when its frequency is no more than 136 kHz)", "esp32c6="GPIO0", esp32h2="GPIO13", esp32h21="GPIO11", esp32h4="GPIO5"}

{IDF_TARGET_NAME} のクロックサブシステムは、複数のルートクロックからシステム／モジュールクロックを供給・分配します。クロックツリードライバーはシステムクロックの基本機能と、モジュールクロック間の複雑な関係を維持します。

本文はルートクロックとモジュールクロックの概要から始め、ユーザーが使えるクロックツリー API を続けて説明します。これらの API でモジュールクロックの動作周波数を問い合わせ、周波数調整をサポートするモジュールクロックを構成できます。

はじめに
--------

この節では、{IDF_TARGET_NAME} がサポートするルートクロックとモジュールクロックの定義を列挙します。これらはドライバー構成でよく使われ、ペリフェラルに適切なソースクロックを選ぶ助けになります。

ルートクロック
^^^^^^^^^^^^^^

ルートクロックは信頼できるクロック信号を生成します。これらの信号は各種ゲート、マルチプレクサ、分周器、倍周器を経て、CPU コア、Wi-Fi、Bluetooth、RTC、ペリフェラルなど各機能モジュールのクロック源になります。

{IDF_TARGET_NAME} のルートクロックは :cpp:type:`soc_root_clk_t` に列挙されています。

    .. list::

        - 内部 {IDF_TARGET_RC_FAST_VAGUE_FREQ} MHz RC 発振器（RC_FAST）

            この RC 発振器は、およそ {IDF_TARGET_RC_FAST_ADJUSTED_FREQ} MHz のクロック信号を ``RC_FAST_CLK`` として出力します。

            .. only:: SOC_CLK_RC_FAST_D256_SUPPORTED

                およそ {IDF_TARGET_RC_FAST_ADJUSTED_FREQ} MHz の出力は設定可能な分周器にも入り、既定では入力を 256 分周して ``RC_FAST_D256_CLK`` を生成します。

                ``RC_FAST_CLK`` の正確な周波数は、実行時に ``RC_FAST_D256_CLK`` で校正することで求められます。

            .. only:: not SOC_CLK_RC_FAST_D256_SUPPORTED and SOC_CLK_RC_FAST_SUPPORT_CALIBRATION

                ``RC_FAST_CLK`` の正確な周波数は、実行時の校正で求められます。

            .. only:: not SOC_CLK_RC_FAST_SUPPORT_CALIBRATION

                ``RC_FAST_CLK`` の正確な周波数は実行時校正では求められませんが、クロック信号を GPIO へ出力し、オシロスコープやロジアナライザで周波数を測ることは可能です。

        - 外部 {IDF_TARGET_XTAL_FREQ} MHz 水晶（XTAL）

        - 内部 {IDF_TARGET_RC_SLOW_VAGUE_FREQ} kHz RC 発振器（RC_SLOW）

            この RC 発振器は、およそ {IDF_TARGET_RC_SLOW_VAGUE_FREQ} kHz のクロック信号を ``RC_SLOW_CLK`` として出力します。正確な周波数は実行時の校正で求められます。

        .. only:: SOC_CLK_XTAL32K_SUPPORTED

            - 外部 32 kHz 水晶 - 任意（XTAL32K）

                .. only:: esp32

                    ``XTAL32K_CLK`` のクロック源は、``32K_XP`` と ``32K_XN`` ピンに接続した 32 kHz 水晶、または外部回路が生成する 32 kHz クロック信号のいずれかです。外部信号を使う場合は ``32K_XN`` ピンへ接続し、``32K_XP`` と GND の間に 1 nF コンデンサを置く必要があります。この場合 ``32K_XP`` は GPIO として使えません。

                .. only:: esp32p4 or esp32s31

                    ``XTAL32K_CLK`` のクロック源は、``XTAL_32K_P`` と ``XTAL_32K_N`` ピンに接続した 32 kHz 水晶です。

                .. only:: not esp32 and not esp32p4 and not esp32s31

                     ``XTAL32K_CLK`` のクロック源は、``XTAL_32K_P`` と ``XTAL_32K_N`` ピンに接続した 32 kHz 水晶、または外部回路が生成する 32 kHz クロック信号のいずれかです。外部信号を使う場合は ``XTAL_32K_P`` ピンへ接続する必要があります。

                ``XTAL32K_CLK`` の正確な周波数も校正で求められます。

        .. only:: SOC_CLK_OSC_SLOW_SUPPORTED

            - 外部スロークロック - 任意（OSC_SLOW）

                外部回路が生成するクロック信号を {IDF_TARGET_OSC_SLOW_PIN} に接続すると ``RTC_SLOW_CLK`` のクロック源になります。このクロックも校正で正確な周波数を求められます。

一般に、RC 発振器回路から得られる信号は、水晶に比べ周波数精度が低く、環境の影響を受けやすくなります。{IDF_TARGET_NAME} は ``RTC_SLOW_CLK`` に複数のクロック源オプションを用意しており、システム時刻の精度要件と消費電力に応じて選択できます。詳細は :ref:`rtc-clock-source-choice` を参照してください。

モジュールクロック
^^^^^^^^^^^^^^^^^^

{IDF_TARGET_NAME} で利用できるモジュールクロックは :cpp:type:`soc_module_clk_t` に列挙され、各モジュールクロックには固有の ID があります。ドキュメント化された列挙値を確認すると、各クロックの詳細がわかります。

API の使い方
------------

クロックツリードライバーは、モジュールクロックの周波数を取得する統合 API :cpp:func:`esp_clk_tree_src_get_freq_hz` を提供します。クロック名 :cpp:enum:`soc_module_clk_t` と、返却周波数の精度 :cpp:enum:`esp_clk_tree_src_freq_precision_t` を指定すれば、いつでもクロック周波数を取得できます。

周波数構成をサポートするモジュールクロックには :cpp:func:`esp_clk_tree_src_set_freq_hz` で周波数を要求します。ハードウェア分周や量子化の制約により、実周波数は期待値とわずかに異なることがあります。関数の出力パラメータで実際に設定された周波数を取得してください。

.. only:: SOC_CLK_APLL_SUPPORTED

    APLL リソース管理
    ^^^^^^^^^^^^^^^^^

    APLL は複数のペリフェラルが共有するシステムクロック源です。ペリフェラルドライバーが APLL を取得するとき、周波数調整が必要かを宣言します。クロックツリーは現在の利用状況に応じて次のモードを切り替えます。

    - **アイドルモード**：現在どのペリフェラルも APLL を使っていません。:cpp:func:`esp_clk_tree_src_set_freq_hz` で周波数を事前構成できます。クロックツリーは計算された周波数と構成パラメータを保持し、最初のペリフェラルが APLL を取得したときにハードウェアへ適用します。最初の取得者が APLL が固定モードか可変モードかを決めます。
    - **固定モード**：既定の共有モードで、APLL 周波数を調整する必要のない複数ペリフェラルが同時利用できます。APLL に有効な構成がまだないとき、最初に成功した周波数設定が共有周波数になります。構成が有効になったあとは、現在の実周波数と一致する冪等な要求だけが受け付けられ、ほかの周波数の要求は :c:macro:`ESP_ERR_INVALID_STATE` を返します。APLL が固定モードのときは可変モードでの取得は拒否されます。
    - **可変モード**：排他モードで、APLL 周波数の調整を必要とするペリフェラルは 1 つのみです。所有者は :cpp:func:`esp_clk_tree_src_set_freq_hz` で APLL 周波数を変更できます。所有者が APLL を解放するまで、固定・可変いずれの取得要求も失敗します。

最後のユーザーが APLL を解放すると、クロックツリーは APLL の電源を切り、現在の周波数構成をクリアし、アイドルモードに戻します。その後の取得者は再び固定または可変モードを選べます。

    .. note::

        関連するペリフェラルドライバーを初期化する前に、アプリケーション初期化の早い段階で APLL を事前構成してください。複数ペリフェラルが共通のソース周波数を使いやすくなります。ペリフェラルドライバー初期化後に :cpp:func:`esp_clk_tree_src_set_freq_hz` で APLL を手動調整しないでください。そうすると、ペリフェラルの実動作クロックがドライバー構成と一致しなくなることがあります。

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/clk_tree.html>`_
