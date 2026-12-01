==================
ESP32-S3-DevKitM-1
==================

:link_to_translation:`en:[English]`

このユーザーガイドは、ESP32-S3-DevKitM-1 の使い始めと、ボードの詳しい情報をまとめたものです。

ESP32-S3-DevKitM-1 は入門向けの開発ボードです。小型であることから名付けられた ESP32-S3-MINI-1 または ESP32-S3-MINI-1U を搭載します。Wi-Fi と Bluetooth® Low Energy の機能をまとめています。

モジュールの I/O ピンのほとんどは、ボード両側のピンヘッダに出ています。ジャンパワイヤで周辺機器をつなぐことも、ブレッドボードに載せることもできます。

.. figure:: ../../../_static/esp32-s3-devkitm-1-v1-isometric.png
    :align: center
    :scale: 70%
    :alt: ESP32-S3-MINI-1 モジュールを搭載した ESP32-S3-DevKitM-1
    :figclass: align-center

    ESP32-S3-MINI-1 モジュールを搭載した ESP32-S3-DevKitM-1


この文書は、次の節からなります。

- `はじめに`_: ボードの概要と、ハードウェアおよびソフトウェアの準備。
- `ハードウェアリファレンス`_: ボードのハードウェアの詳細。
- `関連文書`_: 関連する資料へのリンク。


はじめに
========

ESP32-S3-DevKitM-1 の簡単な紹介と、最初のハードウェア準備、ファームウェアの書き込み手順です。


部品の説明
----------

.. _user-guide-s3-devkitm-1-v1-board-front:

.. figure:: ../../../_static/ESP32-S3-DevKitM-1_v1-annotated-photo.png
    :align: center
    :alt: ESP32-S3-DevKitM-1 の表面
    :figclass: align-center

    ESP32-S3-DevKitM-1 の表面

主要な部品を、ESP32-S3-MINI-1/1U モジュールから反時計回りに説明します。

.. list-table::
   :widths: 30 70
   :header-rows: 1

   * - 主要部品
     - 説明
   * - ESP32-S3-MINI-1/1U
     - ESP32-S3-MINI-1 と ESP32-S3-MINI-1U は、周辺機能の多い汎用の Wi-Fi と Bluetooth Low Energy のコンボモジュールです。ESP32-S3-MINI-1 は PCB アンテナ付きです。ESP32-S3-MINI-1U は外付けアンテナ用コネクタ付きです。中心は 8 MB フラッシュを内蔵した ESP32-S3FN8 です。フラッシュはモジュールではなくチップに封止されているため、ESP32-S3-MINI-1/1U のパッケージは小さくなります。
   * - 5 V から 3.3 V の LDO
     - 5 V を 3.3 V に変換する電源レギュレータです。
   * - ピンヘッダ
     - 使える GPIO（フラッシュ用 SPI バスを除く）は、接続と書き込みのためボードのピンヘッダに出ています。詳細は :ref:`user-guide-s3-devkitm-1-v1-header-blocks` を参照してください。
   * - USB-UART ポート
     - Micro-USB ポートです。ボードへの給電、チップへの書き込み、オンボードの USB-UART ブリッジを介した通信に使います。
   * - Boot ボタン
     - ダウンロードボタンです。**Boot** を押したまま **Reset** を押すと、シリアルポート経由でファームウェアを書き込むダウンロードモードに入ります。
   * - Reset ボタン
     - 押すと ESP32-S3 が再起動します。
   * - ESP32-S3 USB ポート
     - ESP32-S3 のフルスピード USB OTG インターフェースで、USB 1.1 に準拠します。ボードへの給電、チップへの書き込み、USB 1.1 による通信、JTAG デバッグに使います。
   * - USB-UART ブリッジ
     - 単一の USB-UART ブリッジチップで、転送速度は最大 3 Mbps です。
   * - RGB LED
     - GPIO48 で駆動するアドレス指定可能な RGB LED です。
   * - 3.3 V 電源 LED
     - USB 電源がボードにつながると点灯します。


アプリケーション開発を始める
----------------------------

電源を入れる前に、ボードに目立つ損傷がないことを確認してください。


必要なハードウェア
^^^^^^^^^^^^^^^^^^

- ESP32-S3-DevKitM-1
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

下のブロック図は、ESP32-S3-DevKitM-1 の部品と、その接続です。

.. figure:: ../../../_static/ESP32-S3-DevKitM-1_v1_SystemBlock.png
    :align: center
    :scale: 70%
    :alt: ESP32-S3-DevKitM-1（クリックで拡大）
    :figclass: align-center

    ESP32-S3-DevKitM-1（クリックで拡大）


電源の選択肢
^^^^^^^^^^^^

ボードへ電源を供給する方法は、次の 3 つで、同時には使えません。

- USB-UART ポートと ESP32-S3 USB ポート（どちらか、または両方）。既定の給電方法です（推奨）
- 5V ピンと G（GND）ピン
- 3V3 ピンと G（GND）ピン


.. _user-guide-s3-devkitm-1-v1-header-blocks:

ピンヘッダ
----------

下の 2 つの表は、ボードの両側（J1 と J3）のピンの **名前** と **機能** です。ピン名は :ref:`user-guide-s3-devkitm-1-v1-board-front` にあります。番号は `ボードの回路図 <https://dl.espressif.com/dl/schematics/SCH_ESP32-S3-DEVKITM-1_V1_20210310A.pdf>`_ （PDF）と同じです。


J1
^^^

===  ====  ==========  ===================================
No.  Name  Type [#]_    Function
===  ====  ==========  ===================================
1    3V3   P           3.3 V power supply
2    0     I/O/T       RTC_GPIO0, GPIO0
3    1     I/O/T       RTC_GPIO1, GPIO1, TOUCH1, ADC1_CH0
4    2     I/O/T       RTC_GPIO2, GPIO2, TOUCH2, ADC1_CH1
5    3     I/O/T       RTC_GPIO3, GPIO3, TOUCH3, ADC1_CH2
6    4     I/O/T       RTC_GPIO4, GPIO4, TOUCH4, ADC1_CH3
7    5     I/O/T       RTC_GPIO5, GPIO5, TOUCH5, ADC1_CH4
8    6     I/O/T       RTC_GPIO6, GPIO6, TOUCH6, ADC1_CH5
9    7     I/O/T       RTC_GPIO7, GPIO7, TOUCH7, ADC1_CH6
10   8     I/O/T       RTC_GPIO8, GPIO8, TOUCH8, ADC1_CH7, SUBSPICS1
11   9     I/O/T       RTC_GPIO9, GPIO9, TOUCH9, ADC1_CH8, FSPIHD, SUBSPIHD
12   10    I/O/T       RTC_GPIO10, GPIO10, TOUCH10, ADC1_CH9, FSPICS0, FSPIIO4, SUBSPICS0
13   11    I/O/T       RTC_GPIO11, GPIO11, TOUCH11, ADC2_CH0, FSPID, FSPIIO5, SUBSPID
14   12    I/O/T       RTC_GPIO12, GPIO12, TOUCH12, ADC2_CH1, FSPICLK, FSPIIO6, SUBSPICLK
15   13    I/O/T       RTC_GPIO13, GPIO13, TOUCH13, ADC2_CH2, FSPIQ, FSPIIO7, SUBSPIQ
16   14    I/O/T       RTC_GPIO14, GPIO14, TOUCH14, ADC2_CH3, FSPIWP, FSPIDQS, SUBSPIWP
17   15    I/O/T       RTC_GPIO15, GPIO15, U0RTS, ADC2_CH4, XTAL_32K_P
18   16    I/O/T       RTC_GPIO16, GPIO16, U0CTS, ADC2_CH5, XTAL_32K_N
19   17    I/O/T       RTC_GPIO17, GPIO17, U1TXD, ADC2_CH6
20   18    I/O/T       RTC_GPIO18, GPIO18, U1RXD, ADC2_CH7, CLK_OUT3
21   5V    P           5 V power supply
22   G     G           Ground
===  ====  ==========  ===================================


J3
^^^

===  ====  =====  ====================================
No.  Name  Type   Function
===  ====  =====  ====================================
1    G     G      Ground
2    RST   I      EN
3    46    I/O/T  GPIO46
4    45    I/O/T  GPIO45
5    RX    I/O/T  U0RXD, GPIO44, CLK_OUT2
6    TX    I/O/T  U0TXD, GPIO43, CLK_OUT1
7    42    I/O/T  MTMS, GPIO42
8    41    I/O/T  MTDI, GPIO41, CLK_OUT1
9    40    I/O/T  MTDO, GPIO40, CLK_OUT2
10   39    I/O/T  MTCK, GPIO39, CLK_OUT3, SUBSPICS1
11   38    I/O/T  GPIO38, FSPIWP, SUBSPIWP
12   37    I/O/T  SPIDQS, GPIO37, FSPIQ, SUBSPIQ
13   36    I/O/T  SPIIO7, GPIO36, FSPICLK, SUBSPICLK
14   35    I/O/T  SPIIO6, GPIO35, FSPID, SUBSPID
15   34    I/O/T  SPIIO5, GPIO34, FSPICS0, SUBSPICS0
16   33    I/O/T  SPIIO4, GPIO33, FSPIHD, SUBSPIHD
17   26    I/O/T  SPICS1, GPIO26
18   21    I/O/T  RTC_GPIO21, GPIO21
19   20    I/O/T  RTC_GPIO20, GPIO20, U1CTS, ADC2_CH9, CLK_OUT1, USB_D+
20   19    I/O/T  RTC_GPIO19, GPIO19, U1RTS, ADC2_CH8, CLK_OUT2, USB_D-
21   48    I/O/T  SPICLK_N, GPIO48, SUBSPICLK_N_DIFF, RGB LED
22   47    I/O/T  SPICLK_P, GPIO47, SUBSPICLK_P_DIFF
===  ====  =====  ====================================

.. [#] P: 電源、I: 入力、O: 出力、T: ハイインピーダンス。


機能名の説明は、`ESP32-S3 データシート <https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf>`_ （PDF）を参照してください。


ピン配置
^^^^^^^^

.. figure:: ../../../_static/ESP32-S3_DevKitM-1_pinlayout.jpg
    :align: center
    :scale: 50%
    :alt: ESP32-S3-DevKitM-1（クリックで拡大）
    :figclass: align-center

    ESP32-S3-DevKitM-1 のピン配置（クリックで拡大）


ハードウェアリビジョンの詳細
============================

このボードの最初のリビジョンです。


関連文書
========

- `ESP32-S3 データシート <https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf>`_ （PDF）
- `ESP32-S3-MINI-1 と ESP32-S3-MINI-1U のデータシート <https://www.espressif.com/sites/default/files/documentation/esp32-s3-mini-1_mini-1u_datasheet_en.pdf>`_ （PDF）
- `ESP32-S3-DevKitM-1 回路図 <https://dl.espressif.com/dl/schematics/SCH_ESP32-S3-DEVKITM-1_V1_20210310A.pdf>`_ （PDF）
- `ESP32-S3-DevKitM-1 の PCB レイアウト <https://dl.espressif.com/dl/schematics/PCB_ESP32-S3-DevKitM-1_V1_20210310AC.pdf>`_ （PDF）
- `ESP32-S3-DevKitM-1 の外形寸法 <https://dl.espressif.com/dl/schematics/DXF_ESP32-S3-DevKitM-1_V1_20210310AC.pdf>`_ （PDF）
- `ESP32-S3-DevKitM-1 の外形寸法のソースファイル <https://dl.espressif.com/dl/schematics/DXF_ESP32-S3-DevKitM-1_V1_20210310AC.dxf>`_ （DXF）。オンラインの `Autodesk Viewer <https://viewer.autodesk.com/>`_ で開けます

ボードの設計資料がさらに必要な場合は、`sales@espressif.com <sales@espressif.com>`_ へ連絡してください。
