概要
====

:link_to_translation:`en:[English]`


Bluetooth\ :sup:`®` 無線技術は、信頼性、低消費電力、コスト効率で知られる短距離通信の規格です。主に次の 2 種類に分かれます。

- **Bluetooth Classic:** 連続した高スループットのデータストリーミング向けに最適化されており、音声伝送などの用途に適しています。
- **Bluetooth Low Energy（Bluetooth LE）:** 低消費電力で断続的なデータ伝送向けに設計されており、センサーやウェアラブルなどの機器に適しています。

.. only:: esp32

   {IDF_TARGET_NAME} はデュアルモードの Bluetooth に対応しており、Bluetooth Classic と Bluetooth LE の両方の機能を使えます。


チップの Bluetooth 対応
-----------------------

次の表は、ESP-IDF で Bluetooth に対応する ESP チップと、対応する Bluetooth の種類をまとめたものです（Y は対応、N は非対応）。

.. list-table::
    :header-rows: 1

    * - チップシリーズ
      - Bluetooth Classic（BR/EDR）
      - Bluetooth LE
    * - ESP32
      - Y
      - Y
    * - ESP32-S3
      - N
      - Y
    * - ESP32-C2
      - N
      - Y
    * - ESP32-C3
      - N
      - Y
    * - ESP32-C5
      - N
      - Y
    * - ESP32-C6
      - N
      - Y
    * - ESP32-C61
      - N
      - Y
    * - ESP32-H2
      - N
      - Y


Bluetooth プロトコルスタック
----------------------------

Bluetooth プロトコルスタックは、階層型の通信アーキテクチャです。Bluetooth デバイスが互いを発見し、接続を確立し、データを交換し、安全で信頼性のある通信を行う方法を定義します。図 :ref:`bluetooth-core-system-architecture` に示すとおり、スタックは主にコントローラスタックとホストスタックの 2 つからなり、HCI（Host Controller Interface）を介して通信します。

.. _bluetooth-core-system-architecture:

.. figure:: ../../../_static/bluetooth-core-system-architecture.png
    :align: center
    :width: 80%
    :alt: Bluetooth コアシステムのアーキテクチャ

    Bluetooth コアシステムのアーキテクチャ（出典: Bluetooth Core Specification）


**コントローラスタック**

コントローラスタックは、ハードウェアレベルの動作と下位のリンク制御を扱います。次の要素を含みます。

- **PHY（物理層）:** 2.4 GHz の ISM バンドで、Bluetooth 信号の送信と受信を扱います。

- **Baseband（ベースバンド）:** 周波数ホッピング、パケットのフォーマット、誤り訂正など、下位のタイミングと制御を扱います。

- **Link Controller（リンクコントローラ）:** デバイスの接続と切断の状態機械、フロー制御、再送を扱います。

- **Link Manager（リンクマネージャ）:** リンクの確立、認証、暗号化、電力制御を扱います。

- **Device Manager（デバイスマネージャ）:** デバイスの状態を管理し、ページングと問い合わせを処理し、セキュリティのために保存したリンクキーを管理します。


**ホストスタック**

ホストスタックは、アプリケーションとのやり取りのための上位プロトコルを実装します。次の要素を含みます。

- **L2CAP（論理リンク制御および適応プロトコル）:** データの分割、再構成、多重化を扱います。

- **SMP（セキュリティマネージャプロトコル）:** 認証、暗号化、安全なペアリングを扱います。

- **GAP（汎用アクセスプロファイル）:** デバイスの発見と接続の確立を扱い、Bluetooth デバイスのロールとモードを定義します。

- **ATT/GATT（属性プロトコル／汎用属性プロファイル）:** サービスとキャラクタリスティックを通じて、属性に基づくデータ交換を実装します。主に Bluetooth LE で使います。

- **SDP（サービス発見プロトコル）:** デバイスが利用可能なサービスを公開し、探索できるようにします。主に Bluetooth Classic で使います。


.. only:: esp32

   Bluetooth のホストとコントローラは、同じデバイスに実装することも、別々のデバイスに実装することもできます。{IDF_TARGET_NAME} はどちらの方式にも対応します。図 :ref:`bt-host-controller-structure` は、典型的なアプリケーション構成を示します。

   .. _bt-host-controller-structure:

   .. figure:: ../../../_static/bt-host-controller-structure.png
       :align: center
       :width: 70%
       :alt: {IDF_TARGET_NAME} の Bluetooth ホストとコントローラの構成

       {IDF_TARGET_NAME} の Bluetooth ホストとコントローラの構成


   - **シナリオ 1（ESP-IDF の既定）**

     Bluetooth ホストとして Bluedroid を使い、VHCI（ソフトウェアで実装した仮想 HCI）がホストとコントローラの通信を仲介します。Bluedroid とコントローラはどちらも同じデバイス（つまり {IDF_TARGET_NAME} チップ）上で動作するため、外部のホストデバイスは不要です。

   - **シナリオ 2（コントローラのみのモード）**

     {IDF_TARGET_NAME} は Bluetooth コントローラとしてのみ動作します。外部のホストデバイス（BlueZ を載せた Linux PC や、Bluedroid を載せた Android デバイスなど）が Bluetooth の処理を管理します。

   - **シナリオ 3（試験／認証）**

     シナリオ 2 と似ていますが、Bluetooth 認定機関（BQB）によるコントローラの試験または認証に使います。{IDF_TARGET_NAME} チップは、UART 経由で試験ツールに接続します。


Bluetooth の動作環境
--------------------

ESP-IDF の Bluetooth 実装は FreeRTOS 環境で動作し、Bluetooth のタスクは機能と優先度に応じて割り当てられます。コントローラタスクはリアルタイム性が求められるため最も高い優先度を持ちます。ただし、CPU コア間の処理を調整する一部のプロセス間通信（IPC）タスクは除きます。

.. only:: esp32

   {IDF_TARGET_NAME} はデュアルコアの FreeRTOS 上で動作します。コントローラタスクの優先度は、2 つの CPU コア間の通信を管理する IPC タスクに次いで最も高くなります。既定の Bluetooth ホストである Bluedroid は、BTC、BTU、HCI の 3 つのタスクからなります。


Bluedroid
---------

.. only:: SOC_BT_CLASSIC_SUPPORTED

   ESP-Bluedroid は、Android の Bluedroid スタックを改変したもので、Bluetooth Classic と Bluetooth LE の両方に対応します。次の 2 つの層からなります。

.. only:: not SOC_BT_CLASSIC_SUPPORTED

   ESP-Bluedroid は、Android の Bluedroid スタックを改変したものです。{IDF_TARGET_NAME} では、Bluetooth LE のみに対応します。次の 2 つの層からなります。

- **Bluetooth 上位層（BTU）:** 中核プロトコル（L2CAP、GATT、SMP など）を実装します。
- **Bluetooth トランスポートコントローラ層（BTC）:** アプリケーションレベルの API を提供し、プロファイルを管理します。

.. only:: SOC_BT_CLASSIC_SUPPORTED

   **用途:** Bluetooth Classic と Bluetooth LE の両方が必要なアプリケーションに推奨します。


OS への適応
^^^^^^^^^^^

Bluedroid は、システム関連の機能を適応させることで FreeRTOS と統合します。

- **タイマー（Alarm）:** FreeRTOS のタイマーを Alarm として包み、特定のタスクを起動するタイマーを開始するために使います。

- **タスク（Thread）:** POSIX のスレッドの代わりに FreeRTOS のタスクを使い、FreeRTOS のキューでタスクを起動します（ウェイクアップします）。

- **Future Await/Ready（セマフォ）:** ``xSemaphoreTake`` を ``future_await`` として、``xSemaphoreGive`` を ``future_ready`` として包みます。これらの関数は、同じタスクのコンテキストから呼び出さないでください。

- **アロケータ（malloc/free）:** 標準ライブラリの ``malloc/free`` を、メモリを確保（malloc）または解放する ``Allocator`` 関数として包みます。


Bluedroid のディレクトリ構成
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ESP-IDF のディレクトリ *component/bt/host/bluedroid* には、次のサブフォルダがあります。


.. code-block:: text

    ├── api
    ├── bta
    ├── btc
    ├── common/include/common
    ├── config
    ├── device
    ├── external/sbc
    ├── hci
    ├── main
    ├── stack
    └── Kconfig.in


各サブフォルダの詳細は、次の表のとおりです。

.. list-table:: ESP-IDF の *component/bt/host/bluedroid* の説明
    :header-rows: 1
    :widths: 20 80

    * - **サブフォルダ**
      - **説明**
    * - *api*
      - API のディレクトリです。コントローラに関連するものを除く、すべての API を含みます。
    * - *bta*
      - Bluetooth 適応層です。ホスト内の一部の下位プロトコルのインターフェースに合わせます。
    * - *btc*
      - Bluetooth 制御層です。ホスト内の上位プロトコル（プロファイルを含む）とその他の処理を制御します。
    * - *common*
      - プロトコルスタックの共通ヘッダーファイルです。
    * - *config*
      - プロトコルスタックの一部のパラメータを設定します。
    * - *device*
      - コントローラのデバイス制御に関する処理です。たとえば、コントローラが処理する基本的な HCI コマンドのセットなどです。
    * - *external*
      - Bluetooth 自体には直接関係しませんが、利用するコードです。たとえば、SBC コーデックのソフトウェアなどです。
    * - *hci*
      - HCI 層のプロトコルです。
    * - *main*
      - メインプログラムです（主に処理の開始と停止を行います）。
    * - *stack*
      - ホスト内の下位プロトコルスタックです（GAP、ATT、GATT、SDP、SMP など）。
    * - *Kconfig.in*
      - Menuconfig のファイルです。
