.. include:: {IDF_TARGET_PATH_NAME}.inc
   :start-after: devkit-defs
   :end-before: ---


{IDF_TARGET_NAME} の内蔵 JTAG インターフェースの設定
====================================================

:link_to_translation:`en:[English]`

{IDF_TARGET_JTAG_PIN_Dneg:default="Not Updated!", esp32c3="GPIO18", esp32c6="GPIO12", esp32s3="GPIO19", esp32h2="GPIO26", esp32p4="GPIO24", esp32c5="GPIO13", esp32c61="GPIO12", esp32h4="GPIO13", esp32h21="GPIO17", esp32s31="GPIO33"}
{IDF_TARGET_JTAG_PIN_Dpos:default="Not Updated!", esp32c3="GPIO19", esp32c6="GPIO13", esp32s3="GPIO20", esp32h2="GPIO27", esp32p4="GPIO25", esp32c5="GPIO14", esp32c61="GPIO13", esp32h4="GPIO14", esp32h21="GPIO18", esp32s31="GPIO34"}

{IDF_TARGET_NAME} には JTAG 回路が内蔵されているため、追加のチップなしでデバッグできます。必要なのは、D+ ピンと D- ピンへつなぐ USB ケーブルだけです。USB Serial JTAG コネクタが外に出ていない開発キットでは、USB ブレークアウトケーブルを使えます。必要な接続は、次の節に示します。

ハードウェアの設定
^^^^^^^^^^^^^^^^^^

.. list-table:: {IDF_TARGET_NAME} のピンと USB 信号
    :widths: 25 75
    :header-rows: 1

    * - {IDF_TARGET_NAME} のピン
      - USB 信号
    * - {IDF_TARGET_JTAG_PIN_Dneg}
      - D-
    * - {IDF_TARGET_JTAG_PIN_Dpos}
      - D+
    * - 5V
      - V_BUS
    * - GND
      - グラウンド

USB 通信に使う {IDF_TARGET_NAME} のピンが、JTAG の動作を妨げるほかのハードウェアにつながっていないことを確認してください。

USB ドライバーの設定
^^^^^^^^^^^^^^^^^^^^

JTAG 通信は、対応しているすべてのプラットフォームで使えるはずです。Windows と Linux では、次の追加手順が必要です。

Windows
"""""""

Windows では ``LIBUSB_ERROR_NOT_FOUND`` というエラーが出ることがあります。解消するには、次のいずれかの方法でドライバーをインストールしてください。

- :doc:`Espressif Installation Manager（EIM） <../../get-started/windows-setup>` のグラフィカルユーザーインターフェース（GUI）で、``Manage Installations`` の下にある ``Open Dashboard`` をクリックし、続けて ``Install Drivers`` をクリックします。

    .. figure:: ../../../_static/jtag-debugging-install-usb-drivers-eim.png
      :align: center
      :alt: EIM の GUI でドライバーをインストールする
      :figclass: align-center

      EIM の GUI でドライバーをインストールする

- PowerShell から次のコマンドを実行し、EIM のコマンドラインインターフェースでドライバーをインストールします。

    .. code-block:: bash

      eim install-drivers

- PowerShell から次のコマンドを実行し、`idf-env <https://github.com/espressif/idf-env>`_ でドライバーをインストールします。

    .. code-block:: bash

      Invoke-WebRequest 'https://dl.espressif.com/dl/idf-env/idf-env.exe' -OutFile .\idf-env.exe; .\idf-env.exe driver install --espressif

Linux
"""""

Linux では、OpenOCD の udev ルールを追加する必要があります。次の `udev ルールファイル <https://github.com/espressif/openocd-esp32/blob/master/contrib/60-openocd.rules>`_ を ``/etc/udev/rules.d`` ディレクトリに置いてください。
