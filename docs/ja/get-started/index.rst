***********
はじめに
***********

:link_to_translation:`en:[English]`

.. README.md の手順とこのページの内容は揃えてください。

このドキュメントは、Espressif の {IDF_TARGET_NAME} を載せたハードウェア向けに開発環境を用意するためのものです。そのあと、簡単なサンプルで ESP-IDF（Espressif IoT Development Framework）のメニュー設定、ビルド、{IDF_TARGET_NAME} ボードへの書き込みを行います。

.. include-build-file:: inc/version-note.inc

概要
====

{IDF_TARGET_NAME} は、次の機能を統合した SoC です。

.. only:: esp32

    * Wi-Fi（2.4 GHz 帯）
    * Bluetooth
    * 高性能な Xtensa® 32 ビット LX6 デュアル CPU コア
    * 超低消費電力コプロセッサ
    * 複数の周辺機能

.. only:: esp32s2

    * Wi-Fi（2.4 GHz 帯）
    * 高性能な Xtensa® 32 ビット LX7 シングルコア CPU
    * RISC-V または FSM で動く超低消費電力コプロセッサ
    * 複数の周辺機能
    * 内蔵のセキュリティ用ハードウェア
    * USB OTG インターフェース

.. only:: esp32s3

    * Wi-Fi（2.4 GHz 帯）
    * Bluetooth Low Energy
    * 高性能な Xtensa® 32 ビット LX7 デュアル CPU コア
    * RISC-V または FSM で動く超低消費電力コプロセッサ
    * 複数の周辺機能
    * 内蔵のセキュリティ用ハードウェア
    * USB OTG インターフェース
    * USB Serial/JTAG コントローラー

.. only:: esp32s31

    * Wi-Fi 6（2.4 GHz 帯）
    * Bluetooth® 5.4（LE）
    * Bluetooth® Classic
    * 802.15.4 Thread/Zigbee
    * 高性能な 32 ビット RISC-V デュアルコア
    * 複数の周辺機能
    * 内蔵のセキュリティ用ハードウェア
    * USB 2.0 High-Speed OTG インターフェース
    * USB Serial/JTAG コントローラー
    * Ethernet MAC インターフェース

.. only:: esp32c3

    * Wi-Fi（2.4 GHz 帯）
    * Bluetooth Low Energy
    * 高性能な 32 ビット RISC-V シングルコア
    * 複数の周辺機能
    * 内蔵のセキュリティ用ハードウェア

.. only:: esp32c2

    * Wi-Fi（2.4 GHz 帯）
    * Bluetooth Low Energy
    * 高性能な 32 ビット RISC-V シングルコア
    * 複数の周辺機能
    * 単純で量産向けの IoT アプリケーションを想定

.. only:: esp32c5

    * Wi-Fi 6（2.4 GHz と 5 GHz のデュアルバンド）
    * Bluetooth Low Energy
    * 802.15.4 Thread/Zigbee
    * 高性能な 32 ビット RISC-V シングルコア
    * 複数の周辺機能
    * 内蔵のセキュリティ用ハードウェア

.. only:: esp32c6

    * Wi-Fi 6（2.4 GHz 帯）
    * Bluetooth Low Energy
    * 802.15.4 Thread/Zigbee
    * 高性能な 32 ビット RISC-V シングルコア
    * 複数の周辺機能
    * 内蔵のセキュリティ用ハードウェア

.. only:: esp32c61

    * Wi-Fi 6（2.4 GHz 帯）
    * Bluetooth Low Energy
    * 高性能な 32 ビット RISC-V シングルコア
    * 複数の周辺機能
    * 内蔵のセキュリティ用ハードウェア

.. only:: esp32h2

    * Bluetooth Low Energy
    * 802.15.4 Thread/Zigbee
    * 高性能な 32 ビット RISC-V シングルコア
    * 複数の周辺機能
    * 内蔵のセキュリティ用ハードウェア

.. only:: esp32p4

    * RISC-V デュアルコアの高性能 MCU
    * 画像処理と音声処理
    * 単精度 FPU と AI 拡張
    * MIPI、USB、SDIO、Ethernet などの周辺機能
    * 内蔵のセキュリティ用ハードウェア


.. only:: esp32p4

    40 nm プロセスで製造された {IDF_TARGET_NAME} は、電力効率、セキュリティ、信頼性に優れ、さまざまな用途と消費電力の要件に対応します。

    .. important::

        {IDF_TARGET_NAME} には Wi-Fi も Bluetooth も内蔵されていません。Wi-Fi や Bluetooth を使うには、ESP32-C5 や ESP32-C6 のような外付けの無線 SoC を接続します。詳細は英語版の `Wi-Fi 拡張 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/wifi-expansion.html>`_ を参照してください。

.. only:: not esp32p4

    40 nm プロセスで製造された {IDF_TARGET_NAME} は、電力効率、RF 性能、セキュリティ、信頼性に優れ、さまざまな用途と消費電力の要件に対応します。


Espressif は、{IDF_TARGET_NAME} シリーズでアイデアを形にするための基本的なハードウェアとソフトウェアを提供しています。Espressif の開発フレームワークは、Wi-Fi、Bluetooth、電源管理、その他のシステム機能を使う IoT アプリケーションの開発を想定しています。

必要なもの
==========

ハードウェア
~~~~~~~~~~~~

* **{IDF_TARGET_NAME}** ボード
* **USB ケーブル** - USB A / micro USB B
* Windows、Linux、または macOS の **コンピューター**

.. note:: 一部の開発ボードは USB Type-C です。ボードに合ったケーブルを用意してください。

下に挙げる {IDF_TARGET_NAME} の公式開発ボードをお持ちの場合は、リンク先でハードウェアの詳細を確認できます。

.. only:: esp32

    .. toctree::
        :maxdepth: 1

        ESP32-DevKitC <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-devkitc/index.html>
        ESP32-DevKitM-1 <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-devkitm-1/index.html>
        ESP32-Ethernet-Kit <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-ethernet-kit/index.html>
        ESP32-PICO-KIT-1 <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-pico-kit-1/index.html>
        ESP32-PICO-DevKitM-2 <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-pico-devkitm-2/index.html>
        ESP32-LCDKit <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-lcdkit/index.html>

.. only:: esp32s2

    .. toctree::
        :maxdepth: 1

        ESP32-S2-DevKitM-1 <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s2/esp32-s2-devkitm-1/index.html>
        ESP32-S2-DevKitC-1 <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s2/esp32-s2-devkitc-1/index.html>

.. only:: esp32c3

    .. toctree::
        :maxdepth: 1

        ESP32-C3-DevKitM-1 <https://docs.espressif.com/projects/espressif-esp-dev-kits/en/latest/esp32c3/esp32-c3-devkitm-1/index.html>
        ESP32-C3-DevKitC-02 <https://docs.espressif.com/projects/espressif-esp-dev-kits/en/latest/esp32c3/esp32-c3-devkitc-02/index.html>
        ESP32-C3-LCDkit <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32c3/esp32-c3-lcdkit/index.html>

.. only:: esp32s3

    .. toctree::
        :maxdepth: 1

        ESP32-S3-DevKitC-1 <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/index.html>
        ESP32-S3-DevKitM-1 <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitm-1/index.html>
        ESP32-S3-USB-OTG <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-usb-otg/index.html>
        ESP32-S3-LCD-EV-Board <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-lcd-ev-board/index.html>
        ESP-VoCat <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp-vocat/index.html>
        ESP-DualKey <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp-dualkey/index.html>

.. only:: esp32s31

    .. toctree::
        :maxdepth: 1

        ESP32-S31-Function-CoreBoard-1 <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s31/esp32-s31-function-coreboard-1/index.html>
        ESP32-S31-Korvo-1 <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s31/esp32-s31-korvo-1/index.html>

.. only:: esp32c2

    .. toctree::
        :maxdepth: 1

        ESP8684-DevKitM-1 <https://docs.espressif.com/projects/espressif-esp-dev-kits/en/latest/esp8684/esp8684-devkitm-1/index.html>
        ESP8684-DevKitC-02 <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32c2/esp8684-devkitc-02/index.html>

.. only:: esp32c5

    .. toctree::
        :maxdepth: 1

        ESP32-C5-DevKitC-1 <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32c5/esp32-c5-devkitc-1/index.html>

.. only:: esp32c6

    .. toctree::
        :maxdepth: 1

        ESP32-C6-DevKitC-1 <https://docs.espressif.com/projects/espressif-esp-dev-kits/en/latest/esp32c6/esp32-c6-devkitc-1/index.html>
        ESP32-C6-DevKitM-1 <https://docs.espressif.com/projects/espressif-esp-dev-kits/en/latest/esp32c6/esp32-c6-devkitm-1/index.html>

.. only:: esp32c61

    .. toctree::
        :maxdepth: 1

        ESP32-C61-DevKitC-1 <https://docs.espressif.com/projects/espressif-esp-dev-kits/en/latest/esp32c61/esp32-c61-devkitc-1/index.html>


.. only:: esp32p4

    .. toctree::
        :maxdepth: 1

        ESP32-P4-Function-EV-Board <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32p4/esp32-p4-function-ev-board/index.html>
        ESP32-P4-EYE <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32p4/esp32-p4-eye/index.html>

.. _get-started-get-prerequisites:

ソフトウェア
~~~~~~~~~~~~

**{IDF_TARGET_NAME}** で ESP-IDF を使うには、次のソフトウェアが必要です。

    * {IDF_TARGET_NAME} 向けにコードをコンパイルする **ツールチェーン**
    * **ビルドツール** - {IDF_TARGET_NAME} 向けの **アプリケーション** をビルドする CMake と Ninja
    * {IDF_TARGET_NAME} 向けの API（ライブラリとソースコード）と、**ツールチェーン** を操作するスクリプトを含む **ESP-IDF**

.. figure:: ../../_static/what-you-need.png
    :align: center
    :alt: {IDF_TARGET_NAME} 向けアプリケーションの開発
    :figclass: align-center


作業の流れ
==========

ESP-IDF を始める手順は、大きく二つに分かれます。

1. **セットアップ** — 前提条件と ESP-IDF をインストールする（`インストール`_ を参照）
2. **開発** — プロジェクトの作成、設定、ビルド、書き込み、モニター（`最初のプロジェクトをビルドする`_ を参照）

どこから始めるか迷う場合は、:doc:`workflow-overview` で全体の流れを図で確認できます。

.. toctree::
    :maxdepth: 1
    :hidden:

    workflow-overview


.. _get-started-step-by-step:
.. _get-started-how-to-get-esp-idf:
.. _get-started-set-up-tools:

インストール
============

ESP-IDF、ビルドツール、ツールチェーンは、各 OS 向けの ESP-IDF Installation Manager（EIM）でインストールします。

EIM には二つの入れ方があります。

- **グラフィカルユーザーインターフェース（GUI）**: 多くの利用者向けの画面です。
- **コマンドラインインターフェース（CLI）**: CI/CD や自動インストール向けです。

.. toctree::
    :maxdepth: 1

    windows-setup
    linux-setup
    macos-setup

.. _get-started-build:

最初のプロジェクトをビルドする
==============================

ESP-IDF をインストールしたら、IDE またはコマンドラインで最初のプロジェクトをビルドできます。


IDE でビルドする
~~~~~~~~~~~~~~~~

EIM で入れた ESP-IDF は、次の IDE からグラフィカルに使えます。

- Eclipse CDT ベースの `Espressif-IDE <https://docs.espressif.com/projects/espressif-ide/en/latest/>`_

    IDF Eclipse プラグイン、必要な Eclipse CDT プラグイン、Eclipse プラットフォームのサードパーティプラグインが含まれ、ESP-IDF アプリケーションをビルドできます。
- `ESP-IDF Extension for VS Code <https://docs.espressif.com/projects/vscode-esp-idf-extension/en/latest/index.html>`_ を入れた Visual Studio Code

    Visual Studio Code 上で ESP-IDF アプリケーションの開発、ビルド、書き込み、モニターができます。

これらの IDE の準備と使い方は、上の各ドキュメントを参照してください。


コマンドラインでビルドする
~~~~~~~~~~~~~~~~~~~~~~~~~~

新しいプロジェクトを作り、ビルドし、{IDF_TARGET_NAME} に書き込み、デバイスの出力をコマンドラインでモニターするには、お使いの OS の手順に進んでください。

.. toctree::
    :maxdepth: 1

    windows-start-project
    linux-macos-start-project

.. note::

    ESP-IDF をまだインストールしていない場合は、:ref:`get-started-step-by-step` に戻って必要なソフトウェアを入れてから先へ進んでください。


ESP-IDF をアンインストールする
==============================

EIM で入れた ESP-IDF と関連ツールは、GUI または CLI から削除できます。

.. toctree::
    :maxdepth: 1

    uninstall


関連ドキュメント
================

* `ESP-IDF Installation Manager（EIM）のドキュメント <https://docs.espressif.com/projects/idf-im-ui/en/latest/>`_
* `Espressif-IDE（ESP-IDF Eclipse Plugin）の GitHub リポジトリ <https://github.com/espressif/idf-eclipse-plugin/tree/master>`_
* `ESP-IDF Extension for VS Code の GitHub リポジトリ <https://github.com/espressif/vscode-esp-idf-extension/tree/master>`_

.. _安定版: https://docs.espressif.com/projects/esp-idf/en/stable/
