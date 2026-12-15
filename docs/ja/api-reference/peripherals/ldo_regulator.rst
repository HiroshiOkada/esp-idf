低ドロップアウト電圧レギュレータ（LDO）
========================================

:link_to_translation:`en:[English]`

{IDF_TARGET_SOC_GP_LDO_NUM_UNITS:default="0"}

はじめに
--------

{IDF_TARGET_NAME} チップには {IDF_TARGET_SOC_GP_LDO_NUM_UNITS} チャネルの低ドロップアウト電圧レギュレータ（LDO）が内部に統合されています。各チャネルの電圧はプログラム可能です。ハードウェアリファレンス設計では、これらの LDO 出力の一部は内部フラッシュや PSRAM の電源に使われ、残りの LDO は外部デバイスに供給できます。

.. note::

    まずマニュアルを読み、必要な電流がチップ仕様を超えないことを確認してください。

機能概要
--------

LDO ドライバーの説明は次の節に分かれています。

- :ref:`ldo-channel-acquisition` — LDO チャネルの種類と LDO チャネルリソースの取得方法。
- :ref:`ldo-adjust-voltage` — LDO チャネル電圧の調整方法。

.. _ldo-channel-acquisition:

LDO チャネルの取得
^^^^^^^^^^^^^^^^^^

LDO チャネルは固定電圧と可変電圧の 2 種類に分類できます。固定電圧チャネルは複数の利用者が同時に使えます（ソフトウェアでは、変数に不変参照を複数持てます）。可変電圧チャネルは同時に 1 利用者のみです（ソフトウェアでは、可変参照を複数持たせたり、可変と不変参照を共存させたりしません）。

ドライバーでは LDO チャネルは :cpp:type:`esp_ldo_channel_handle_t` で表されます。:cpp:func:`esp_ldo_acquire_channel` で LDO チャネルリソースを要求します。取得成功すると LDO チャネルのハンドルが返り、以降の電圧調整に使えます。チャネル申請時は :cpp:type:`esp_ldo_channel_config_t` でチャネル ID、希望出力電圧、電圧を動的に調整できるかどうかなどの基本情報を指定します。

- :cpp:member:`esp_ldo_channel_config_t::chan_id` — LDO チャネルはラベルで一意に識別され、チャネルを区別するために使います。回路図とチップデータシートに基づいて決めてください。例えば ``LDO_VO3`` というラベルのチャネルは ID ``3`` に対応します。
- :cpp:member:`esp_ldo_channel_config_t::voltage_mv` — LDO チャネルの希望出力電圧（ミリボルト）。
- :cpp:member:`esp_ldo_channel_config_t::ldo_extra_flags::adjustable` — LDO チャネル出力電圧を動的に調整できるかどうか。`true` に設定した場合のみ :cpp:func:`esp_ldo_channel_adjust_voltage` で出力電圧を動的に調整できます。

固定電圧 LDO チャネルは複数利用者の同時利用を許すため、ドライバー内部で参照カウンタを保持します。最後の利用者がリソースを解放するとチャネルは自動的に閉じます。リソース解放は :cpp:func:`esp_ldo_release_channel` です。取得と解放は使用のあいだで対になるようにしてください。

.. _ldo-adjust-voltage:

LDO 電圧の調整
^^^^^^^^^^^^^^

:cpp:func:`esp_ldo_channel_adjust_voltage` は実行時に LDO チャネルの出力電圧を調整します。可変電圧チャネルにのみ使えます。固定電圧チャネルで使うとエラーになります。

また、ハードウェアの制約により LDO チャネル電圧にはおよそ 50〜100 mV の偏差があり得ます。精密なアナログ制御のために LDO 出力電圧だけに依存しないでください。

アプリケーション例
------------------

.. list::

    :SOC_MIPI_DSI_SUPPORTED: * 内部 LDO チャネルで MIPI DPHY に電源を供給: :example:`peripherals/lcd/mipi_dsi`

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/ldo_regulator.html>`_
