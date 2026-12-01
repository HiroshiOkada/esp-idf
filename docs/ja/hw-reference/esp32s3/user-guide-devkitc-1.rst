=======================
ESP32-S3-DevKitC-1 v1.1
=======================

:link_to_translation:`en:[English]`

古い版: :doc:`user-guide-devkitc-1-v1.0`

このユーザーガイドは、ESP32-S3-DevKitC-1 の使い始めと、ボードの詳しい情報をまとめたものです。

ESP32-S3-DevKitC-1 は入門向けの開発ボードです。ESP32-S3-WROOM-1、ESP32-S3-WROOM-1U、または ESP32-S3-WROOM-2 を搭載します。これらは、Wi-Fi と Bluetooth® Low Energy の機能をまとめた汎用 MCU モジュールです。

モジュールの I/O ピンのほとんどは、ボード両側のピンヘッダに出ています。ジャンパワイヤで周辺機器をつなぐことも、ブレッドボードに載せることもできます。

.. figure:: ../../../_static/esp32-s3-devkitc-1-v1.1-isometric.png
    :align: center
    :alt: ESP32-S3-WROOM-1 モジュールを搭載した ESP32-S3-DevKitC-1

    ESP32-S3-WROOM-1 モジュールを搭載した ESP32-S3-DevKitC-1


この文書は、次の節からなります。

- `はじめに`_: ボードの概要と、ハードウェアおよびソフトウェアの準備。
- `ハードウェアリファレンス`_: ボードのハードウェアの詳細。
- `ハードウェアリビジョンの詳細`_: 改版履歴、既知の問題、以前の版のユーザーガイド。
- `関連文書`_: 関連する資料へのリンク。


はじめに
========

ESP32-S3-DevKitC-1 の簡単な紹介と、最初のハードウェア準備、ファームウェアの書き込み手順です。


部品の説明
----------

.. _user-guide-s3-devkitc-1-v1.1-board-front:

.. figure:: ../../../_static/ESP32-S3-DevKitC-1_v2-annotated-photo.png
    :align: center
    :alt: ESP32-S3-DevKitC-1 の表面

    ESP32-S3-DevKitC-1 の表面

主要な部品を、反時計回りに説明します。

.. list-table::
   :widths: 30 70
   :header-rows: 1

   * - 主要部品
     - 説明
   * - ESP32-S3-WROOM-1/1U/2
     - ESP32-S3-WROOM-1、ESP32-S3-WROOM-1U、ESP32-S3-WROOM-2 は、周辺機能の多い汎用の Wi-Fi + Bluetooth Low Energy MCU モジュールです。ニューラルネットワーク計算と信号処理を加速します。ESP32-S3-WROOM-1 と ESP32-S3-WROOM-2 は PCB アンテナ付きです。ESP32-S3-WROOM-1U は外付けアンテナ用コネクタ付きです。
   * - 5 V から 3.3 V の LDO
     - 5 V を 3.3 V に変換する電源レギュレータです。
   * - ピンヘッダ
     - 使える GPIO（フラッシュ用 SPI バスを除く）は、接続と書き込みのためボードのピンヘッダに出ています。詳細は :ref:`user-guide-s3-devkitc-1-v1.1-header-blocks` を参照してください。
   * - USB-UART ポート
     - Micro-USB ポートです。ボードへの給電、チップへの書き込み、オンボードの USB-UART ブリッジを介した通信に使います。
   * - Boot ボタン
     - ダウンロードボタンです。**Boot** を押したまま **Reset** を押すと、シリアルポート経由でファームウェアを書き込むダウンロードモードに入ります。
   * - Reset ボタン
     - 押すとシステムが再起動します。
   * - USB ポート
     - ESP32-S3 のフルスピード USB OTG インターフェースで、USB 1.1 に準拠します。ボードへの給電、チップへの書き込み、USB 1.1 による通信、JTAG デバッグに使います。
   * - USB-UART ブリッジ
     - 単一の USB-UART ブリッジチップで、転送速度は最大 3 Mbps です。
   * - RGB LED
     - GPIO38 で駆動するアドレス指定可能な RGB LED です。
   * - 3.3 V 電源 LED
     - USB 電源がボードにつながると点灯します。

.. note::

    Octal SPI フラッシュまたは PSRAM を内蔵した ESP32-S3-WROOM-1/1U を載せたボードと、ESP32-S3-WROOM-2 を載せたボードでは、GPIO35、GPIO36、GPIO37 は ESP32-S3 と SPI フラッシュまたは PSRAM の内部通信に使われます。外部からは使えません。


アプリケーション開発を始める
----------------------------

電源を入れる前に、ボードに目立つ損傷がないことを確認してください。


必要なハードウェア
^^^^^^^^^^^^^^^^^^

- ESP32-S3-DevKitC-1
- USB 2.0 ケーブル（Standard-A から Micro-B）
- Windows、Linux、または macOS のコンピュータ

.. note::

  適切な USB ケーブルを使ってください。充電専用のケーブルには必要なデータ線がなく、ボードの書き込みに使えません。


ハードウェアの準備
^^^^^^^^^^^^^^^^^^

**USB-UART ポート** または **ESP32-S3 USB ポート** で、ボードをコンピュータへ接続します。以降では、既定で **USB-UART ポート** を使います。


ソフトウェアの準備
^^^^^^^^^^^^^^^^^^

:doc:`../../get-started/index` に進んでください。:ref:`get-started-step-by-step` の節で開発環境を準備し、アプリケーション例をボードへ書き込めます。


内容と梱包
----------

注文情報
^^^^^^^^

開発ボードには、下の表のような品種があります。

.. list-table::
   :widths: 28 29 19 17 15
   :header-rows: 1

   * - 注文コード
     - 搭載モジュール
     - フラッシュ
     - PSRAM
     - SPI 電圧
   * - ESP32-S3-DevKitC-1-N8
     - ESP32-S3-WROOM-1-N8
     - 8 MB QD
     - —
     - 3.3 V
   * - ESP32-S3-DevKitC-1-N8R2
     - ESP32-S3-WROOM-1-N8R2
     - 8 MB QD
     - 2 MB QD
     - 3.3 V
   * - ESP32-S3-DevKitC-1-N8R8
     - ESP32-S3-WROOM-1-N8R8
     - 8 MB QD
     - 8 MB OT
     - 3.3 V
   * - ESP32-S3-DevKitC-1-N16R8V
     - ESP32-S3-WROOM-2-N16R8V
     - 16 MB OT
     - 8 MB OT
     - 1.8 V
   * - ESP32-S3-DevKitC-1-N32R8V
     - ESP32-S3-WROOM-2-N32R8V
     - 32 MB OT
     - 8 MB OT
     - 1.8 V
   * - ESP32-S3-DevKitC-1U-N8
     - ESP32-S3-WROOM-1U-N8
     - 8 MB QD
     - —
     - 3.3 V
   * - ESP32-S3-DevKitC-1U-N8R2
     - ESP32-S3-WROOM-1U-N8R2
     - 8 MB QD
     - 2 MB QD
     - 3.3 V
   * - ESP32-S3-DevKitC-1U-N8R8
     - ESP32-S3-WROOM-1U-N8R8
     - 8 MB QD
     - 8 MB OT
     - 3.3 V

.. note::

  上の表で、QD は Quad SPI、OT は Octal SPI です。


小口注文
^^^^^^^^

少数のサンプルを注文すると、ボードは静電気防止袋、または販売店に応じた個装で届きます。

小口注文は https://www.espressif.com/en/contact-us/get-samples を参照してください。


大口注文
^^^^^^^^

まとめて注文すると、ボードは大きな段ボール箱で届きます。

大口注文は https://www.espressif.com/en/contact-us/sales-questions を参照してください。


ハードウェアリファレンス
========================

ブロック図
----------

下のブロック図は、ESP32-S3-DevKitC-1 の部品と、その接続です。

.. figure:: ../../../_static/ESP32-S3-DevKitC-1_v2-SystemBlock.png
    :align: center
    :scale: 70%
    :alt: ESP32-S3-DevKitC-1（クリックで拡大）

    ESP32-S3-DevKitC-1（クリックで拡大）


電源の選択肢
^^^^^^^^^^^^

ボードへ電源を供給する方法は、次の 3 つで、同時には使えません。

- USB-UART ポートと ESP32-S3 USB ポート（どちらか、または両方）。既定の給電方法です（推奨）
- 5V ピンと G（GND）ピン
- 3V3 ピンと G（GND）ピン


.. _user-guide-s3-devkitc-1-v1.1-header-blocks:

ピンヘッダ
----------

下の 2 つの表は、ボードの両側（J1 と J3）のピンの **名前** と **機能** です。ピン名は :ref:`user-guide-s3-devkitc-1-v1.1-board-front` にあります。番号は `ボードの回路図 <https://dl.espressif.com/dl/schematics/SCH_ESP32-S3-DevKitC-1_V1.1_20220413.pdf>`_ （PDF）と同じです。


J1
^^^

===  ====  ==========  ===================================
No.  Name  Type [#]_    Function
===  ====  ==========  ===================================
1    3V3   P           3.3 V power supply
2    3V3   P           3.3 V power supply
3    RST   I           EN
4    4     I/O/T       RTC_GPIO4, GPIO4, TOUCH4, ADC1_CH3
5    5     I/O/T       RTC_GPIO5, GPIO5, TOUCH5, ADC1_CH4
6    6     I/O/T       RTC_GPIO6, GPIO6, TOUCH6, ADC1_CH5
7    7     I/O/T       RTC_GPIO7, GPIO7, TOUCH7, ADC1_CH6
8    15    I/O/T       RTC_GPIO15, GPIO15, U0RTS, ADC2_CH4, XTAL_32K_P
9    16    I/O/T       RTC_GPIO16, GPIO16, U0CTS, ADC2_CH5, XTAL_32K_N
10   17    I/O/T       RTC_GPIO17, GPIO17, U1TXD, ADC2_CH6
11   18    I/O/T       RTC_GPIO18, GPIO18, U1RXD, ADC2_CH7, CLK_OUT3
12   8     I/O/T       RTC_GPIO8, GPIO8, TOUCH8, ADC1_CH7, SUBSPICS1
13   3     I/O/T       RTC_GPIO3, GPIO3, TOUCH3, ADC1_CH2
14   46    I/O/T       GPIO46
15   9     I/O/T       RTC_GPIO9, GPIO9, TOUCH9, ADC1_CH8, FSPIHD, SUBSPIHD
16   10    I/O/T       RTC_GPIO10, GPIO10, TOUCH10, ADC1_CH9, FSPICS0, FSPIIO4, SUBSPICS0
17   11    I/O/T       RTC_GPIO11, GPIO11, TOUCH11, ADC2_CH0, FSPID, FSPIIO5, SUBSPID
18   12    I/O/T       RTC_GPIO12, GPIO12, TOUCH12, ADC2_CH1, FSPICLK, FSPIIO6, SUBSPICLK
19   13    I/O/T       RTC_GPIO13, GPIO13, TOUCH13, ADC2_CH2, FSPIQ, FSPIIO7, SUBSPIQ
20   14    I/O/T       RTC_GPIO14, GPIO14, TOUCH14, ADC2_CH3, FSPIWP, FSPIDQS, SUBSPIWP
21   5V    P           5 V power supply
22   G     G           Ground
===  ====  ==========  ===================================


J3
^^^

===  ====  =====  ====================================
No.  Name  Type   Function
===  ====  =====  ====================================
1    G     G      Ground
2    TX    I/O/T  U0TXD, GPIO43, CLK_OUT1
3    RX    I/O/T  U0RXD, GPIO44, CLK_OUT2
4    1     I/O/T  RTC_GPIO1, GPIO1, TOUCH1, ADC1_CH0
5    2     I/O/T  RTC_GPIO2, GPIO2, TOUCH2, ADC1_CH1
6    42    I/O/T  MTMS, GPIO42
7    41    I/O/T  MTDI, GPIO41, CLK_OUT1
8    40    I/O/T  MTDO, GPIO40, CLK_OUT2
9    39    I/O/T  MTCK, GPIO39, CLK_OUT3, SUBSPICS1
10   38    I/O/T  GPIO38, FSPIWP, SUBSPIWP, RGB LED
11   37    I/O/T  SPIDQS, GPIO37, FSPIQ, SUBSPIQ
12   36    I/O/T  SPIIO7, GPIO36, FSPICLK, SUBSPICLK
13   35    I/O/T  SPIIO6, GPIO35, FSPID, SUBSPID
14   0     I/O/T  RTC_GPIO0, GPIO0
15   45    I/O/T  GPIO45
16   48    I/O/T  GPIO48, SPICLK_N, SUBSPICLK_N_DIFF
17   47    I/O/T  GPIO47, SPICLK_P, SUBSPICLK_P_DIFF
18   21    I/O/T  RTC_GPIO21, GPIO21
19   20    I/O/T  RTC_GPIO20, GPIO20, U1CTS, ADC2_CH9, CLK_OUT1, USB_D+
20   19    I/O/T  RTC_GPIO19, GPIO19, U1RTS, ADC2_CH8, CLK_OUT2, USB_D-
21   G     G      Ground
22   G     G      Ground
===  ====  =====  ====================================

.. [#] P: 電源、I: 入力、O: 出力、T: ハイインピーダンス。


機能名の説明は、`ESP32-S3 シリーズのデータシート <https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf>`_ （PDF）を参照してください。


ピン配置
^^^^^^^^

.. figure:: ../../../_static/ESP32-S3_DevKitC-1_pinlayout_v1.1.jpg
    :align: center
    :scale: 50%
    :alt: ESP32-S3-DevKitC-1（クリックで拡大）

    ESP32-S3-DevKitC-1 のピン配置（クリックで拡大）


ハードウェアリビジョンの詳細
============================

:doc:`最初のリリース <user-guide-devkitc-1-v1.0>`

.. note::

   ESP32-S3-DevKitC-1 の最初の版と v1.1 は、どちらも市場にあります。主な違いは RGB LED の GPIO です。最初の版は GPIO48、v1.1 は GPIO38 です。


関連文書
========

- `ESP32-S3 データシート <https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf>`_ （PDF）
- `ESP32-S3-WROOM-1 と ESP32-S3-WROOM-1U のデータシート <https://www.espressif.com/sites/default/files/documentation/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf>`_ （PDF）
- `ESP32-S3-WROOM-2 データシート <https://www.espressif.com/sites/default/files/documentation/esp32-s3-wroom-2_datasheet_en.pdf>`_ （PDF）
- `ESP32-S3-DevKitC-1 回路図 <https://dl.espressif.com/dl/schematics/SCH_ESP32-S3-DevKitC-1_V1.1_20221130.pdf>`_ （PDF）
- `ESP32-S3-DevKitC-1 の PCB レイアウト <https://dl.espressif.com/dl/schematics/PCB_ESP32-S3-DevKitC-1_V1.1_20220429.pdf>`_ （PDF）
- `ESP32-S3-DevKitC-1 の外形寸法 <https://dl.espressif.com/dl/schematics/esp_idf/DXF_ESP32-S3-DevKitC-1_V1.1_20220429.pdf>`_ （PDF）
- `ESP32-S3-DevKitC-1 の外形寸法のソースファイル <https://dl.espressif.com/dl/schematics/esp_idf/DXF_ESP32-S3-DevKitC-1_V1.1_20220429.dxf>`_ （DXF）。オンラインの `Autodesk Viewer <https://viewer.autodesk.com/>`_ で開けます

ボードの設計資料がさらに必要な場合は、`sales@espressif.com <sales@espressif.com>`_ へ連絡してください。

.. toctree::
    :hidden:

    user-guide-devkitc-1-v1.0
