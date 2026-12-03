RF キャリブレーション
=====================

:link_to_translation:`en:[English]`

{IDF_TARGET_NAME} の RF キャリブレーション動作は、次の 2 つの設定オプションで共同決定されます。

1. PHY キャリブレーションモード（``CONFIG_ESP_PHY_CALIBRATION_MODE``）: 部分キャリブレーション、フルキャリブレーション、またはキャリブレーションなしを選択します。

2. PHY キャリブレーションデータの保存（``CONFIG_ESP_PHY_CALIBRATION_AND_DATA_STORAGE``）: RF 初期化時に NVS 内の PHY キャリブレーションデータを自動的に読み込み・保存するかどうかを制御します。

RF キャリブレーション設定
-------------------------

``CONFIG_ESP_PHY_CALIBRATION_AND_DATA_STORAGE`` は、RF 初期化時に NVS 内の PHY キャリブレーションデータを自動的に使うかどうかを制御します。

- このオプションが有効な場合、システムは NVS からキャリブレーションデータを読み込み、通常起動時のキャリブレーション方法は ``CONFIG_ESP_PHY_CALIBRATION_MODE`` で決まります。ディープスリープからの復帰時は、設定された方法に関係なくキャリブレーションは選択されません。NVS のキャリブレーションデータが欠落または無効な場合、システムはフルキャリブレーションに切り替え、新しいデータを NVS に保存しようとします。
- このオプションが無効な場合、``CONFIG_ESP_PHY_CALIBRATION_MODE`` は設定できず、システムは NVS キャリブレーションデータを自動的に読み込んだり保存したりせず、常にフルキャリブレーションを実行します。

NVS へのキャリブレーションデータ保存が有効な場合は、Wi-Fi または Bluetooth®/Bluetooth Low Energy を初期化する前に :cpp:func:`nvs_flash_init` を呼んでください。そうでなければキャリブレーションデータを読み込めず保存もできず、システムはフルキャリブレーションにフォールバックします。

部分キャリブレーション
----------------------

現行バージョンでは、部分キャリブレーションとフルキャリブレーションは機能的に同等です。既定ではフルキャリブレーションが選ばれます。

フルキャリブレーション
----------------------

フルキャリブレーションは ``CONFIG_ESP_PHY_CALIBRATION_MODE`` の既定オプションです。次の条件でも強制されます。

1. ``CONFIG_ESP_PHY_CALIBRATION_AND_DATA_STORAGE`` が無効。

2. NVS が初期化されていない、またはキャリブレーションデータを含む NVS パーティションまたは ``phy`` 名前空間が存在しない。

3. キャリブレーションデータを含む NVS パーティションが消去された。

4. ハードウェア MAC アドレスが変更された。

5. PHY ライブラリが使うキャリブレーションデータ形式のバージョンが変更された。

6. NVS から読み込んだ RF キャリブレーションデータの長さが無効、検証に失敗、または古い。

``CONFIG_ESP_PHY_CALIBRATION_AND_DATA_STORAGE`` が有効で NVS データの読み込みに失敗した場合、システムはフルキャリブレーションを行い、新しいデータの保存を試みます。NVS データの読み込みに成功した場合、PHY ライブラリがキャリブレーションデータの検証失敗または古さを報告したときのみ更新されます。

フルキャリブレーションを強制するには、次のいずれかを使います。

1. パーティション内の全データ消去が許容できる場合は、NVS パーティションを消去する。

2. 条件に応じて（例: 診断モードのオプション）、Wi-Fi と Bluetooth®/Bluetooth Low Energy を初期化する前に :cpp:func:`esp_phy_erase_cal_data_in_nvs` を呼ぶ。この場合、消去されるのは NVS パーティションの PHY 名前空間のみです。

キャリブレーションなし
----------------------

キャリブレーションなしは、ディープスリープから復帰したデバイス向けのみを想定しています。``CONFIG_ESP_PHY_CALIBRATION_AND_DATA_STORAGE`` が有効な場合、ディープスリープ復帰後にシステムは自動的にキャリブレーション方法をキャリブレーションなしに変更します。``CONFIG_ESP_PHY_CALIBRATION_MODE`` を手動で変える必要はありません。NVS から有効なキャリブレーションデータを読み込めない場合でも、システムはフルキャリブレーションにフォールバックします。

``CONFIG_ESP_PHY_CALIBRATION_MODE`` をキャリブレーションなしに設定しないでください。選ばれていて NVS のキャリブレーションデータが有効な場合、通常のコールドブート時にも RF キャリブレーションがスキップされ、RF 性能に問題が出ることがあります。

設定のまとめ
------------

現行バージョンでは、部分キャリブレーションとフルキャリブレーションは機能的に同等です。以下のまとめの PARTIAL、FULL、NONE は PHY ライブラリに渡されるキャリブレーションモードを示します。

- ``CONFIG_ESP_PHY_CALIBRATION_AND_DATA_STORAGE`` 有効で FULL を選択:

  - 有効な NVS キャリブレーションデータでの通常起動: FULL。
  - 有効な NVS キャリブレーションデータでのディープスリープ復帰: NONE。
  - 無効な NVS キャリブレーションデータまたは読み込み失敗: FULL の後、新しいキャリブレーションデータの保存を試みる。

- ``CONFIG_ESP_PHY_CALIBRATION_AND_DATA_STORAGE`` 有効で PARTIAL を選択: 現行バージョンでは FULL 選択時と同じ動作です。

- ``CONFIG_ESP_PHY_CALIBRATION_AND_DATA_STORAGE`` 有効で NONE を選択:

  - 有効な NVS キャリブレーションデータでの通常起動: NONE。
  - 有効な NVS キャリブレーションデータでのディープスリープ復帰: NONE。
  - 無効な NVS キャリブレーションデータまたは読み込み失敗: FULL の後、新しいキャリブレーションデータの保存を試みる。

- ``CONFIG_ESP_PHY_CALIBRATION_AND_DATA_STORAGE`` 無効:

  - ``CONFIG_ESP_PHY_CALIBRATION_MODE`` は設定できず、その値は無視されます。
  - すべての場合で FULL を使用します。
  - NVS キャリブレーションデータは自動的に読み込み・保存されません。
  - ディープスリープ復帰後も FULL を使用します。

PHY 初期化データ
----------------

PHY 初期化データは RF キャリブレーションに使われます。取得方法は 2 つあります。

1 つは、ヘッダーファイル :idf_file:`components/esp_phy/{IDF_TARGET_PATH_NAME}/include/phy_init_data.h` にある既定の初期化データを使う方法です。コンパイル後にアプリケーションバイナリに埋め込まれ、読み取り専用メモリ（DROM）に格納されます。既定の初期化データを使うには、``menuconfig`` で PHY 初期化データをパーティションに格納（``CONFIG_ESP_PHY_INIT_DATA_IN_PARTITION``）を無効にしてください。

もう 1 つは、初期化データを PHY データパーティションに保存する方法です。既定のパーティションテーブルには PHY データパーティションが含まれます。カスタムパーティションテーブルを使う場合は、カスタムパーティションテーブルに PHY データパーティション（type: ``data``、subtype: ``phy``）が含まれることを確認してください。既定でもカスタムでも、初期化データをパーティションに保存する場合はそこへフラッシュする必要があり、そうでなければ実行時エラーになります。パーティションに保存した初期化データを使うには、``menuconfig`` で PHY 初期化データをパーティションに格納（``CONFIG_ESP_PHY_INIT_DATA_IN_PARTITION``）を有効にしてください。

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/RF_calibration.html>`_

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/RF_calibration.html>`_
