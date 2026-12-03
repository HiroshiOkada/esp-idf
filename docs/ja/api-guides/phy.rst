PHY
==================

:link_to_translation:`en:[English]`

マルチアンテナ
--------------------------

マルチアンテナの原理と構成
+++++++++++++++++++++++++++++++++++++++++++++++

マルチアンテナ機能は、主にチップ内アンテナモジュールからの信号を特定の IO ピンへルーティングし、IO ピン経由で外部アンテナスイッチを制御して指定アンテナを選択することを含みます。最大 16 本のアンテナをサポートします。

マルチアンテナの構成は次の図のとおりです。

.. code-block:: none

                         ___________________________________________________________________________
                    ____|____                          _________                                    |
                   |PHY      |--antenna_select[0] --> |         |                                   |
                ___|Antenna 0|--antenna_select[1] --> |         |                                   |
               /   |Module   |--antenna_select[2] --> |         |                               ____|____
              /    |_________|--antenna_select[3] --> | IO MUX  |--GPIO[x0] --> ant_sel_in[0]--|         | --- antenna 0
    RX/TX ___/          |                             | And     |--GPIO[x1] --> ant_sel_in[1]--| Antenna | --- antenna 1
             \      ____|____                         | GPIO    |--GPIO[x2] --> ant_sel_in[2]--| Switch  | ...  ...
              \    |PHY      |--antenna_select[0] --> | Matrix  |--GPIO[x3] --> ant_sel_in[3]--|_________| --- antenna 15
               \___|Antenna 1|--antenna_select[1] --> |         |
                   |Module   |--antenna_select[2] --> |         |
                   |_________|--antenna_select[3] --> |_________|

{IDF_TARGET_NAME} のマルチアンテナは、主に次の 3 部分で構成されます。チップ内の PHY アンテナモジュール、IO MUX と GPIO マトリックス、外部アンテナスイッチです。

1. PHY アンテナモジュール:

    - 各アンテナモジュールは送信（TX）または受信（RX）モードで動作でき、ソフトウェアで送受信に使うモジュールを選択できます。
    - 各モジュールは最大 4 本のアンテナ選択信号 ``antenna_select[3:0]`` を出力でき、ソフトウェアで設定し、個別に任意の IO ピンへマップできます。
    - モジュール動作中、IO ピンの論理レベルは設定された信号値に対応します。

2. IO MUX と GPIO マトリックス:

    - 内部の 4 本のアンテナ信号を特定の IO ピンへルーティングします。

3. 外部アンテナスイッチ:

    - 一般に多路選択器で、``ant_sel_in[x]`` ピンの論理レベルに応じて動作アンテナを選びます。例として ``ant_sel_in[3:0]`` が ``0b1011`` ならアンテナ 11 を選択します。

マルチアンテナの使用手順
++++++++++++++++++++++++++++++

1. ハードウェア回路設計と外部アンテナスイッチに基づき、アンテナ切替制御に使う IO ピンを決めます。

2. アンテナ選択信号を指定 IO ピンへ出力するよう設定します。

    - API :cpp:func:`esp_phy_set_ant_gpio()` で ``antenna_selects[3:0]`` 信号を ``GPIO[x3:x0]`` に接続します。``GPIO[x0]`` が ``antenna_select[0]`` に接続されている場合、``gpio_config->gpio_cfg[x0].gpio_select`` を 1 にし、``gpio_config->gpio_cfg[x0].gpio_num`` を ``GPIO[x0]`` にします。

3. 内部アンテナの動作モードと出力信号を設定します。

    - API :cpp:func:`esp_phy_set_ant()` で送受信に使う内部アンテナモジュール 0 または 1 を設定し、各モジュール動作時の出力信号値を設定します。
    - 現時点では ``ESP_PHY_ANT_MODE_AUTO`` モードの使用は推奨しません。

マルチアンテナ設定の参考例
+++++++++++++++++++++++++++++++++++++++++++++++

一般的に、次の手順でマルチアンテナを設定できます。

- ``antenna_selects`` をどの GPIO に接続するか設定します。例として 4 本のアンテナをサポートし、GPIO20/GPIO21 が ``antenna_select[0]/antenna_select[1]`` に接続されている場合、設定は次のとおりです。

.. code-block:: c

    esp_phy_ant_gpio_config_t ant_gpio_config = {
        .gpio_cfg[0] = { .gpio_select = 1, .gpio_num = 20 },
        .gpio_cfg[1] = { .gpio_select = 1, .gpio_num = 21 }
    };

- どのアンテナを有効にし、有効アンテナを送受信にどう使うか設定します。例としてアンテナ 1 と 3 を有効にし、受信はより良いアンテナを自動選択、アンテナ 1 を既定受信アンテナ、送信は常にアンテナ 3 とする場合、設定は次のとおりです。

.. code-block:: c

    esp_phy_ant_config_t config = {
        .rx_ant_mode = ESP_PHY_ANT_MODE_AUTO,
        .rx_ant_default = ESP_PHY_ANT_ANT0,
        .tx_ant_mode = ESP_PHY_ANT_MODE_ANT1,
        .enabled_ant0 = 1,
        .enabled_ant1 = 3
    };

注意事項
++++++++++++++++++++++++++

1. アンテナスイッチによっては ``ant_sel_in[3:0]`` の無効な入力値があり、外部スイッチ経由で {IDF_TARGET_NAME} がサポートできるアンテナ数は 16 未満になることがあります。例として ESP32-WROOM-DA は RTC6603SP をアンテナスイッチに使い 2 本のみサポートします。2 本の選択入力はアクティブハイで 2 本の GPIO に接続されます。``0b01`` でアンテナ 0、``0b10`` でアンテナ 1 です。``0b00`` と ``0b11`` は無効です。

2. 最大 16 本をサポートしますが、同時に送受信で有効にできるのは最大 2 本です。

3. 現時点では ``ESP_PHY_ANT_MODE_AUTO`` の使用は推奨しません。主な制限は次のとおりです。

    - 送信データ用の ``ESP_PHY_ANT_MODE_AUTO`` 型アルゴリズムでは、受信アンテナモードが ``ESP_PHY_ANT_MODE_AUTO`` のときのみ送信アンテナを ``ESP_PHY_ANT_MODE_AUTO`` に設定できます。
    - 受信または送信アンテナモードが ``ESP_PHY_ANT_MODE_AUTO`` のとき、RF 信号劣化を検出すると頻繁にアンテナ切替が起こることがあります。RF が不安定だと切替が多くなり、全体の RF 性能が期待どおりにならないことがあります。

マルチアンテナの推奨利用シナリオ
++++++++++++++++++++++++++++++++++++++++++++++++++

1. アプリケーションは指定アンテナを選択するか、収集情報に基づく独自のアンテナ選択アルゴリズムを実装できます。アンテナ選択アルゴリズムの設計は IDF サンプル :idf_file:`examples/phy/antenna/README.md` を参照してください。

2. 送受信のアンテナモードを ``ESP_PHY_ANT_MODE_ANT0`` または ``ESP_PHY_ANT_MODE_ANT1`` に設定します。

アプリケーション例
--------------------

.. only:: esp32c3 or esp32s3

    - :example:`phy/cert_test` は、{IDF_TARGET_NAME} で認証テスト API を使う方法を示します。プロジェクト設定のほか、RF、Wi-Fi、Bluetooth 認証テストの実行を含みます。

- :example:`phy/antenna` は、{IDF_TARGET_NAME} でマルチアンテナのソフトウェア切替を使う方法を示します。
