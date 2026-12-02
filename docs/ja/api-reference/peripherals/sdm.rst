シグマデルタ変調（SDM）
=======================

:link_to_translation:`en:[English]`

はじめに
--------

{IDF_TARGET_NAME} には 2 次のシグマデルタ変調器があり、複数チャネルへ独立した PDM パルスを生成できます。利用可能なハードウェアチャネル数は TRM を参照してください。[1]_

デルタシグマ変調はアナログ電圧信号をパルス周波数、すなわちパルス密度へ変換します。これはパルス密度変調（PDM）と理解できます（|wiki_ref|_ を参照）。

一般に、シグマデルタ変調チャネルは次のような用途に使えます。

-  LED の調光
-  能動 RC ローパスフィルタにより、簡易 DAC（8 ビット）
-  ハーフブリッジまたはフルブリッジ回路と LC ローパスフィルタにより、クラス D アンプ

機能の概要
----------

このドキュメントの以下の節では、SDM チャネルをインストールして使う典型的な手順を説明します。

- :ref:`sdm-resource-allocation` - SDM チャネルの初期化と構成、作業終了後のリソース回収の方法を説明します。
- :ref:`sdm-enable-and-disable-channel` - チャネルの有効化と無効化の方法を説明します。
- :ref:`sdm-set-equivalent-duty-cycle` - PDM パルスの等価デューティ比の設定方法を説明します。
- :ref:`sdm-power-management` - ソースクロックの選択が消費電力に与える影響を説明します。
- :ref:`sdm-iram-safe` - キャッシュが無効でも動作する想定の関数を列挙します。
- :ref:`sdm-thread-safety` - ドライバーがスレッドセーフを保証する API を列挙します。
- :ref:`sdm-kconfig-options` - ドライバの挙動に影響する Kconfig オプションを列挙します。

.. _sdm-resource-allocation:

リソースの割り当て
^^^^^^^^^^^^^^^^^^

ESP-IDF では、SDM チャネルの情報と属性は特定のデータ構造で管理・アクセスし、そのデータ構造は :cpp:type:`sdm_channel_handle_t` と呼びます。各チャネルは、シグマデルタ変調でハードウェア生成されたバイナリ信号を出力できます。ドライバーは利用可能なチャネルをすべてプールで管理するため、GPIO へ固定チャネルを手動割り当てする必要はありません。

SDM チャネルをインストールするには :cpp:func:`sdm_new_channel` を呼び、チャネルハンドルを取得します。チャネル固有の設定は :cpp:type:`sdm_config_t` 構造体で渡します。

- :cpp:member:`sdm_config_t::gpio_num` は PDM パルスを出力する GPIO を設定します。
- :cpp:member:`sdm_config_t::clk_src` は SDM モジュールのソースクロックを選択します。すべてのチャネルは同じクロック源を選ぶ必要があります。
- :cpp:member:`sdm_config_t::sample_rate_hz` は SDM モジュールのサンプルレートを設定します。サンプルレートを高くすると SNR（信号対雑音比）が改善し、フィルタ後に元信号を復元しやすくなります。
- :cpp:member:`sdm_config_t::invert_out` は出力信号を反転するかどうかを設定します。

:cpp:func:`sdm_new_channel` は、メモリ不足、無効な引数などさまざまな理由で失敗することがあります。特に空きチャネルがないとき（すべてのハードウェア SDM チャネルが使用中）は :c:macro:`ESP_ERR_NOT_FOUND` が返されます。

以前作成した SDM チャネルが不要になったら :cpp:func:`sdm_del_channel` で回収してください。下層の HW チャネルをほかの用途に使えるようになります。SDM チャネルハンドルを削除する前に、あらかじめ :cpp:func:`sdm_channel_disable` で無効化するか、:cpp:func:`sdm_channel_enable` によりまだ有効化されていないことを確認してください。

サンプルレート 1 MHz の SDM チャネルを作成する
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code:: c

    sdm_channel_handle_t chan = NULL;
    sdm_config_t config = {
        .clk_src = SDM_CLK_SRC_DEFAULT,
        .sample_rate_hz = 1 * 1000 * 1000,
        .gpio_num = 0,
    };
   ESP_ERROR_CHECK(sdm_new_channel(&config, &chan));

.. _sdm-enable-and-disable-channel:

チャネルの有効化と無効化
^^^^^^^^^^^^^^^^^^^^^^^^

SDM チャネルへさらに IO 制御を行う前に、まず :cpp:func:`sdm_channel_enable` で有効化してください。内部では次を行います。

* チャネル状態を **init** から **enable** へ切り替えます。
* 特定のクロック源（APB クロックなど）が選ばれているときは、適切な電源管理ロックを取得します。詳細は :ref:`sdm-power-management` を参照してください。

一方、:cpp:func:`sdm_channel_disable` は逆の処理を行い、チャネルを **init** 状態に戻して電源管理ロックを解放します。

.. _sdm-set-equivalent-duty-cycle:

パルス密度の設定
^^^^^^^^^^^^^^^^

出力 PDM 信号では、パルス密度がローパスフィルタで復元されるアナログ出力電圧を決めます。チャネルから復元されるアナログ電圧は ``Vout = VDD_IO / 256 * duty + VDD_IO / 2`` で計算されます。:cpp:func:`sdm_channel_set_pulse_density` の量子化された ``density`` 入力パラメータの範囲は -128 から 127（符号付き 8 ビット整数）です。``density`` の値に応じて出力信号のデューティ比が変わります。例えば 0 を設定すると、出力のデューティはおよそ 50% になります。

.. _sdm-power-management:

電源管理
^^^^^^^^

電源管理が有効なとき（``CONFIG_PM_ENABLE`` がオンのとき）、システムはライトスリープに入る前に APB 周波数を調整するため、シグマデルタ変調器のサンプルレートが変わる可能性があります。

ただし、ドライバーは :cpp:enumerator:`ESP_PM_APB_FREQ_MAX` 型の電源管理ロックを取得することで、APB 周波数の変更を防げます。:cpp:enumerator:`SDM_CLK_SRC_APB` をクロック源に選んだ SDM チャネルインスタンスを作成するとき、:cpp:func:`sdm_channel_enable` で有効化するときにロックが取得されることが保証されます。同様に、:cpp:func:`sdm_channel_disable` でそのチャネルを無効化するときにロックが解放されます。

.. _sdm-iram-safe:

IRAM セーフ
^^^^^^^^^^^

Kconfig オプション ``CONFIG_SDM_CTRL_FUNC_IN_IRAM`` により、よく使う IO 制御関数を IRAM に置けます。キャッシュが無効でもこれらの関数を実行できます。対象の IO 制御関数は次のとおりです。

- :cpp:func:`sdm_channel_set_pulse_density`

.. _sdm-thread-safety:

スレッドセーフ
^^^^^^^^^^^^^^

ドライバーはクリティカルセクションでレジスタ操作の原子性を保ちます。ドライバーハンドル内の主要メンバもクリティカルセクションで保護されます。内部状態機械はアトミック命令でスレッドセーフを確保し、状態チェックで特定の無効な同時操作（``enable`` と ``delete`` の競合など）を防ぎます。したがって SDM ドライバー API は追加ロックなしでマルチスレッド環境で使えます。

次の関数は割り込みコンテキストでも使えます。

.. list::

    - :cpp:func:`sdm_channel_set_pulse_density`

.. _sdm-kconfig-options:

Kconfig オプション
^^^^^^^^^^^^^^^^^^

- ``CONFIG_SDM_CTRL_FUNC_IN_IRAM`` は SDM チャネル制御関数の配置先（IRAM または Flash）を制御します。詳細は :ref:`sdm-iram-safe` を参照してください。
- ``CONFIG_SDM_ENABLE_DEBUG_LOG`` はデバッグログ出力を有効にします。有効にするとファームウェアのバイナリサイズが増えます。

.. _convert_to_analog_signal:

アナログ信号への変換（任意）
----------------------------

一般に、シグマデルタ信号を LED に接続して明るさを調整するときは、目が光強度の変化に対して独自のローパスフィルタを持つため、あいだにフィルタを入れなくても構いません。ただし実電圧を測ったりアナログ波形を観察したりするには、アナログローパスフィルタを設計する必要があります。また、電圧損失を抑え、より良い分離を得るため、受動フィルタより能動フィルタの使用を推奨します。

例として、次の `Sallen-Key topology Low Pass Filter`_ を参考にできます。

.. figure:: ../../../_static/typical_sallenkey_LP_filter.png
    :align: center
    :alt: Sallen-Key Low Pass Filter
    :figclass: align-center

    Sallen-Key ローパスフィルタ

（フィルタ前後の波形は :example_file:`peripherals/sigma_delta/sdm_dac/README.md` を参照してください。）

アプリケーション例
------------------

* :example:`peripherals/sigma_delta/sdm_dac` は、シグマデルタドライバーを 8 ビット DAC として使い、100 Hz の正弦波を出力する方法を示します。
* :example:`peripherals/sigma_delta/sdm_led` は、シグマデルタドライバーで LED または LCD バックライトの明るさを制御する方法を示します。

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/sdm.html>`_

.. [1]
   ESP チップシリーズによって SDM チャネル数は異なることがあります。詳細は **{IDF_TARGET_NAME} テクニカルリファレンスマニュアル** の `GPIO and IOMUX <{IDF_TARGET_TRM_EN_URL}#iomuxgpio>`__ を参照してください。ドライバーはそれ以上のチャネル申請自体は拒みませんが、利用可能なハードウェアリソースを使い切るとエラーを返します。リソース割り当て（:cpp:func:`sdm_new_channel` など）のときは必ず戻り値を確認してください。

.. _Sallen-Key topology Low Pass Filter: https://en.wikipedia.org/wiki/Sallen%E2%80%93Key_topology

.. |wiki_ref| replace:: Wikipedia の Delta-sigma modulation
.. _wiki_ref: https://en.wikipedia.org/wiki/Delta-sigma_modulation
