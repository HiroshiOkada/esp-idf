ESP-BLE-MESH
============

:link_to_translation:`en:[English]`

.. note::

  現在の ESP-BLE-MESH v1.1 関連のコードはプレビュー版です。そのため、コードに含まれる Mesh Protocol v1.1 関連の構造体、マクロ、API は変更されることがあります。

ESP-BLE-MESH のさまざまな機能を使うと、照明やセンサーなど、いくつかの用途向けに、管理されたフラッディング方式のメッシュネットワークを構築できます。

ESP32 が ESP-BLE-MESH ネットワークに参加して動作するには、まずプロビジョニングが必要です。プロビジョニングにより、未プロビジョニングデバイスである ESP32 は ESP-BLE-MESH ネットワークに参加して ESP-BLE-MESH ノードになり、電波の届く範囲の内側にあるノードとも、範囲の外側にあるノードとも通信します。

ESP-BLE-MESH ノードのほかに、ESP-BLE-MESH ネットワーク内には、ESP-BLE-MESH プロビジョナーとして動作する ESP32 もあります。プロビジョナーは、未プロビジョニングデバイスを ESP-BLE-MESH ノードとしてプロビジョニングし、さまざまな機能をノードに設定できます。

ESP32 と ESP-BLE-MESH を使い始めるには、:ref:`getting-started-with-ble-mesh` の節を参照してください。ソフトウェア実装の詳細を含む ESP-BLE-MESH のアーキテクチャについては、:doc:`../../api-guides/esp-ble-mesh/ble-mesh-architecture` の節を参照してください。


アプリケーション例とデモ
------------------------------

:ref:`esp-ble-mesh-examples` と :ref:`esp-ble-mesh-demo-videos` の節を参照してください。


API リファレンス
--------------------

ESP-BLE-MESH の API は、次の部分に分かれています。

* `ESP-BLE-MESH の定義`_
* `ESP-BLE-MESH コア API リファレンス`_
* `ESP-BLE-MESH モデル API リファレンス`_
* `ESP-BLE-MESH (v1.1) コア API リファレンス`_


ESP-BLE-MESH の定義
------------------------

この節にあるヘッダーファイルは 1 つだけです。ESP-BLE-MESH の次の項目を列挙します。

* すべてのモデルの ID と、関連するメッセージオペコード
* モデル、エレメント、Composition Data の構造体
* ESP-BLE-MESH のノードとプロビジョナーがプロビジョニングに使う構造体
* メッセージの送受信に使う構造体
* イベントの種類と、関連するイベントパラメータ

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_


ESP-BLE-MESH コア API リファレンス
-----------------------------------------------

この節には、ESP-BLE-MESH のコアに関する API があります。ESP-BLE-MESH スタックの初期化、プロビジョニング、メッセージの送信や公開などに使えます。

この API リファレンスは、次の 6 つの構成要素を扱います。

* `ESP-BLE-MESH スタックの初期化`_
* `ローカルデータ情報の読み取り`_
* `低消費電力動作 (更新中)`_
* `メッセージの送信と公開、ローカル AppKey の追加など`_
* `ESP-BLE-MESH ノードとプロビジョナーのプロビジョニング`_
* `ESP-BLE-MESH GATT プロキシサーバー`_


ESP-BLE-MESH スタックの初期化
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_


ローカルデータ情報の読み取り
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_

BLE との共存

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_

低消費電力動作 (更新中)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_


メッセージの送信と公開、ローカル AppKey の追加など
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_


ESP-BLE-MESH ノードとプロビジョナーのプロビジョニング
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_


ESP-BLE-MESH GATT プロキシサーバー
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_


ESP-BLE-MESH モデル API リファレンス
-----------------------------------------

この節には、ESP-BLE-MESH のモデルに関する API、イベントの種類、イベントパラメータなどがあります。

モデルは、次の 6 つに分類されます。

* `Configuration クライアント/サーバー モデル`_
* `Health クライアント/サーバー モデル`_
* `Generic クライアント/サーバー モデル`_
* `Sensor クライアント/サーバー モデル`_
* `Time and Scenes クライアント/サーバー モデル`_
* `Lighting クライアント/サーバー モデル`_


.. note::

    サーバーモデルに関する定義は更新中であり、まもなく公開されます。


Configuration クライアント/サーバー モデル
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_


Health クライアント/サーバー モデル
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_


Generic クライアント/サーバー モデル
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_


Sensor クライアント/サーバー モデル
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_


Time and Scenes クライアント/サーバー モデル
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_


Lighting クライアント/サーバー モデル
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_


ESP-BLE-MESH (v1.1) コア API リファレンス
--------------------------------------------------

.. note::

  この節はプレビュー版です。そのため、関連する構造体、マクロ、API は変更されることがあります。

この節には、ESP-BLE-MESH v1.1 のコアに関する API、イベントの種類、イベントパラメータなどがあります。

この API リファレンスは、次の 10 個の構成要素を扱います。

* `リモートプロビジョニング`_
* `ダイレクテッドフォワーディング`_
* `サブネットブリッジの設定`_
* `Mesh プライベートビーコン`_
* `オンデマンドプライベートプロキシ`_
* `SAR の設定`_
* `Solicitation PDU RPL の設定`_
* `オペコードアグリゲーター`_
* `大規模 Composition Data`_
* `Composition とメタデータ`_


リモートプロビジョニング
^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_


ダイレクテッドフォワーディング
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_

サブネットブリッジの設定
^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_

Mesh プライベートビーコン
^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_

オンデマンドプライベートプロキシ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_

SAR の設定
^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_

Solicitation PDU RPL の設定
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_

オペコードアグリゲーター
^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_

大規模 Composition Data
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_

Composition とメタデータ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_

デバイスファームウェア更新

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_

デバイスファームウェアスロット

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp-ble-mesh.html>`_
