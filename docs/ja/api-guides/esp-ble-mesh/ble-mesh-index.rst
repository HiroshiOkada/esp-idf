************
ESP-BLE-MESH
************

:link_to_translation:`en:[English]`

Bluetooth® メッシュネットワーキングは、デバイス同士の多対多（m:m）通信を可能にし、大規模なデバイスネットワークの構築に最適化されています。

デバイスは、送信元デバイスの直接の電波範囲外にある他のデバイスへデータを中継できます。これにより、メッシュネットワークは非常に広い物理的な範囲に広がり、多数のデバイスを含められます。ビルオートメーション、センサーネットワーク、その他、数十台、数百台、あるいは数千台のデバイスが互いに確実かつ安全に通信する必要がある IoT ソリューションに適しています。

Bluetooth メッシュは無線通信技術ではなく、ネットワーキング技術です。この技術は、無線通信プロトコルスタックである Bluetooth Low Energy（BLE）に依存します。

ESP-BLE-MESH の実装は Zephyr Bluetooth Mesh スタックの上に構築されており、デバイスのプロビジョニングとノードの制御に対応しています。Proxy、Relay、Low Power、Friend などのノード機能にも対応しています。

実装の情報は :doc:`ble-mesh-architecture` を、対応する API の情報は :doc:`ESP-BLE-MESH API リファレンス <../../api-reference/bluetooth/esp-ble-mesh>` を参照してください。

ESP-BLE-MESH は最新の Mesh Profile v1.0.1 に基づいて実装および認証されています。ESP-BLE-MESH の認証の詳細は `こちら <https://launchstudio.bluetooth.com/ListingDetails/94304>`_ を参照してください。

.. only:: SOC_WIFI_MESH_SUPPORT

    .. note::

      {IDF_TARGET_NAME} 向けの Wi-Fi ベースのメッシュ実装をお探しの場合は、Espressif の別製品 ESP-WIFI-MESH を確認してください。詳細とドキュメントは :doc:`ESP-WIFI-MESH <../../api-reference/network/esp-wifi-mesh>` を参照してください。


.. _getting-started-with-ble-mesh:

はじめに
========

この節では、Espressif の {IDF_TARGET_NAME} チップを搭載したハードウェアで ESP-BLE-MESH を使い始める手順を説明します。

ここでは、3 つのノードからなる小さな ESP-BLE-MESH ネットワークの設定と操作を示します。デバイスのプロビジョニングとノードの設定を行い、その後、特定のノード上の Generic OnOff Server Model へオン／オフのコマンドを送ります。

ESP-IDF を初めて使う場合は、最初に最上位の ESP-IDF :doc:`../../get-started/index` のドキュメントに従って、開発環境の準備、ビルド、書き込み、サンプルアプリケーションの実行を行ってください。


必要なもの
----------

ハードウェア:

* {IDF_TARGET_NAME} ボード 3 枚。:ref:`選択肢 <get-started-ble-mesh-check-hardware>` を参照してください。
* ボードを接続する USB ケーブル。
* ESP-IDF をセットアップしたコンピューター。
* Android または iOS を搭載したスマートフォンまたはタブレット。

ソフトウェア:

* {IDF_TARGET_NAME} ボードへ書き込むサンプルアプリケーション :example:`bluetooth/esp_ble_mesh/onoff_models/onoff_server` のコード。
* モバイルアプリ: Android または iOS 向けの **nRF Mesh**。必要に応じて、次のアプリも使えます。

    - `EspBleMesh <https://github.com/EspressifApp/EspBLEMeshForAndroid/releases/tag/v1.0.0>`_ Android アプリ
    - Silicon Labs の Android または iOS アプリ

インストール手順
----------------

インストール手順を順に説明します。


.. _get-started-ble-mesh-check-hardware:

手順 1. ハードウェアの確認
""""""""""""""""""""""""""

ESP-BLE-MESH では、`ESP32-DevKitC`_ と `ESP-WROVER-KIT`_ の両方の開発ボードに対応しています。menuconfig で使うボードを選べます。:code:`idf.py menuconfig` > ``Example Configuration`` > ``Board selection for ESP-BLE-MESH``

.. note::

  `ESP32-DevKitC`_ を使う場合は、GPIO ピン 25、26、27 に RGB LED を接続してください。


手順 2. ソフトウェアの設定
""""""""""""""""""""""""""

:example:`bluetooth/esp_ble_mesh/onoff_models/onoff_server` のサンプルディレクトリに入り、:code:`idf.py menuconfig` を実行してボードを選択し、その後 :code:`idf.py build` を実行してサンプルをビルドします。

手順 3. アプリケーションをノードへ書き込む
""""""""""""""""""""""""""""""""""""""""""

:example:`bluetooth/esp_ble_mesh/onoff_models/onoff_server` のサンプルのビルドに成功したら、:code:`idf.py flash` を実行して、生成された同じバイナリファイルを 3 枚の開発ボードそれぞれへ書き込めます。

ボードの電源を入れると、各ボードの RGB LED は **緑** になるはずです。

.. figure:: ../../../_static/ble-mesh-device-power-on.png
    :align: center

    ESP-BLE-MESH デバイスの電源投入

手順 4. ノードをプロビジョニングする
""""""""""""""""""""""""""""""""""""

この節では、**nRF Mesh Android** アプリを使って、未プロビジョニングデバイスをプロビジョニングする方法を示します。iOS 版は App Store から入手できます。

4.1 スキャン
^^^^^^^^^^^^

Scanner は、通信範囲内の未プロビジョニングデバイスを探すアプリの機能です。アプリを開き、下部の **Scanner** を押すと検索が始まります。しばらくすると、3 台の未プロビジョニングデバイスが表示されるはずです。

.. figure:: ../../../_static/ble-mesh-scanner.png
    :align: center
    :height: 370

    nRF Mesh - Scanner

4.2 識別
^^^^^^^^

未プロビジョニングデバイスをどれか選ぶと、アプリはそのデバイスとの接続を試みます。Bluetooth LE の接続が確立し（接続できるまで何度か試す必要があることがあります）、適切な ESP-BLE-MESH GATT Service が見つかると、画面に **IDENTIFY** ボタンが表示されます。IDENTIFY 操作は、どのデバイスがプロビジョニングされるかを利用者に知らせるために使えます。

.. note::
    IDENTIFY 操作では、デバイス側の連携も必要です。そうすると、どのデバイスがプロビジョニング中かを確認できます。現在、**IDENTIFY** ボタンを押しても、シリアルモニターのログ以外にデバイス上の変化は見えません。

**IDENTIFY** ボタンを押すと、**PROVISION** ボタンが表示されます。

.. figure:: ../../../_static/ble-mesh-identify-provision.png
    :align: center
    :height: 370

    nRF Mesh - IDENTIFY - PROVISION

4.3 プロビジョニング
^^^^^^^^^^^^^^^^^^^^

次に、アプリは未プロビジョニングデバイスのプロビジョニングを試みます。プロビジョニングに成功すると、ボード上の RGB LED は消灯し、アプリは次の手順を実行します。

#. ノードとの接続を切断します
#. ノードへの再接続を試みます
#. 接続に成功し、ESP-BLE-MESH GATT Service を検出します
#. ノードの Composition Data を取得し、AppKey を追加します

すべての手順が終わると、ノードは適切に設定されています。**OK** を押すと、ユニキャストアドレスが割り当てられ、ノードの Composition Data が正常にデコードされたことを確認できます。

.. figure:: ../../../_static/ble-mesh-config-complete.png
    :align: center
    :height: 370

    nRF Mesh - 設定完了

手順 2 で、アプリがノードへの再接続に失敗することがあります。この場合、**OK** を押すと、ノードにはユニキャストアドレスだけが割り当てられ、Composition Data は取得されていません。右上の **CONNECT** を押し、画面に表示された、先ほどプロビジョニングしたノードを選んで接続を試みてください。

.. figure:: ../../../_static/ble-mesh-initial-config-fail.png
    :align: center
    :height: 370

    nRF Mesh - 初期設定の失敗

接続に成功すると、Composition Data の取得と AppKey の追加に使うボタンがアプリに表示されます。

.. figure:: ../../../_static/ble-mesh-reconnect-initial-config.png
    :align: center
    :height: 370

    nRF Mesh - 再接続 - 初期設定

アプリでプロビジョニングしたのが 2 台目または 3 台目のデバイスである場合、**CONNECT** を押すと画面に 2 台または 3 台のノードが表示されます。このときは、接続するデバイスをどれか選べます。接続に成功したらメイン画面に戻り、設定が必要なノードを選んでください。

3 台のデバイスが表示される例を次に示します。

* 左の図は、3 台目のデバイスのプロビジョニングには成功したものの、アプリがそのデバイスへの接続に失敗した状態です。3 台目のノードへ再接続しようとすると、アプリには 3 台のノードが表示されます。
* 右の図は、いずれかのノードへの接続に成功したあと、アプリが 3 台のノードの情報を表示している状態です。1 台目と 2 台目の Composition Data は取得済みですが、3 台目にはユニキャストアドレスだけが割り当てられており、Composition Data は不明です。

.. figure:: ../../../_static/ble-mesh-reconnect-three.png
    :align: center
    :height: 370

    nRF Mesh - 再接続 - 3 台のノード

4.4 設定
^^^^^^^^

プロビジョニングと初期設定が終わると、ノードの設定を始められます。たとえば、エレメント内の各モデルへ AppKey をバインドしたり、パブリケーション情報を設定したりします。

次の例は、Primary Element 内の Generic OnOff Server Model に AppKey をバインドする方法です。

.. figure:: ../../../_static/ble-mesh-model-bind-appkey.png
    :align: center
    :height: 370

    nRF Mesh - モデルへの AppKey のバインド

.. note::

    Configuration Server Model は Upper Transport Layer のメッセージを DevKey だけで暗号化するため、AppKey をバインドする必要はありません。

手順 5. ネットワークを操作する
""""""""""""""""""""""""""""""

3 つのエレメント内のすべての Generic OnOff Server Model に適切な AppKey をバインドしたあと、アプリで RGB LED をオン／オフできます。

:example:`bluetooth/esp_ble_mesh/onoff_models/onoff_server` のサンプルでは、1 つ目の Generic OnOff Server Model が **赤**、2 つ目が **緑**、3 つ目が **青** を制御します。

.. figure:: ../../../_static/ble-mesh-generic-onoff.png
    :align: center
    :height: 370

    nRF Mesh - Generic OnOff の制御

次のスクリーンショットは、ボードごとに異なる色が点灯している様子です。

.. figure:: ../../../_static/ble-mesh-three-nodes-on.png
    :align: center

    点灯した 3 台の ESP-BLE-MESH ノード

.. note::
  **nRF Mesh** の iOS アプリ（バージョン 1.0.4）では、ノードに複数のエレメントがある場合、アプリが正しく動作しません。2 つ目または 3 つ目の Generic OnOff Server Model をオン／オフしようとすると、アプリが送るメッセージの宛先は Primary Element 内の 1 つ目の Generic OnOff Server Model になります。


.. _esp-ble-mesh-examples:

サンプル
========

.. only:: esp32 or esp32c3 or esp32c6 or esp32h2 or esp32s3

    - :example:`bluetooth/esp_ble_mesh/onoff_models/onoff_server` は、Configuration Server model と Generic OnOff Server model を使った ESP-BLE-MESH の使い方を示します。

    - :example:`bluetooth/esp_ble_mesh/onoff_models/onoff_client` は、Configuration Server model と Generic OnOff Client model も含むノードの中で、Generic OnOff Client model がどのように動作するかを示します。

    - :example:`bluetooth/esp_ble_mesh/provisioner` は、デバイスが ESP-BLE-MESH のプロビジョナーとして他のデバイスをプロビジョニングする方法を示します。プロビジョナーには Configuration Client model と Generic OnOff Client model が含まれます。

    - :example:`bluetooth/esp_ble_mesh/fast_provisioning/fast_prov_client` と :example:`bluetooth/esp_ble_mesh/fast_provisioning/fast_prov_server` は、高速プロビジョニングの実行方法を示します。最大 100 台のデバイスを 60 秒でプロビジョニングできます。

    - :example:`bluetooth/esp_ble_mesh/sensor_models/sensor_client` と :example:`bluetooth/esp_ble_mesh/sensor_models/sensor_server` は、プロビジョナーに Sensor Client model を、未プロビジョニングデバイスに Sensor Server model と Sensor Setup Server model を作る方法を示します。

    - :example:`bluetooth/esp_ble_mesh/vendor_models/vendor_client` と :example:`bluetooth/esp_ble_mesh/vendor_models/vendor_server` は、プロビジョナーに Vendor Client model を、未プロビジョニングデバイスに Vendor Server model を作る方法を示します。

    .. only:: not esp32h2

        - :example:`bluetooth/esp_ble_mesh/wifi_coexist` は、Wi-Fi と ESP-BLE-MESH の共存機能を示し、両方の技術を同時に使えるようにします。

    - :example:`bluetooth/esp_ble_mesh/remote_provisioning/rpr_client`、:example:`bluetooth/esp_ble_mesh/remote_provisioning/rpr_server`、:example:`bluetooth/esp_ble_mesh/remote_provisioning/unprov_dev` は、Mesh Protocol v1.1 で導入されたリモートプロビジョニング機能を示します。

    - :example:`bluetooth/esp_ble_mesh/remote_provisioning/rpr_client` と :example:`bluetooth/esp_ble_mesh/remote_provisioning/rpr_server` は、Mesh Protocol v1.1 で導入された指向性転送機能を示します。経路上のノードだけが指向メッセージを転送し、他のノードは積極的には参加しません。

.. _esp-ble-mesh-demo-videos:

デモ動画
========

* `ESP-BLE-MESH アプリを使った Espressif の高速プロビジョニング <https://dl.espressif.com/BLE/public/ESP32_BLE_Mesh_Fast_Provision.mp4>`_
* `Espressif の ESP-BLE-MESH と Wi-Fi の共存 <https://dl.espressif.com/BLE/public/ESP_BLE_MESH_WIFI_Coexistence.mp4>`_


よくある質問
============

* :ref:`ble-mesh-faq-provisioner-development`
* :ref:`ble-mesh-faq-node-development`
* :ref:`ble-mesh-faq-ble-mesh-and-wi-fi-coexistence`
* :ref:`ble-mesh-faq-fast-provisioning`
* :ref:`ble-mesh-faq-log-help`
* :ref:`ble-mesh-faq-example-help`
* :ref:`ble-mesh-faq-others`


関連ドキュメント
================

.. toctree::
    :maxdepth: 1

    ble-mesh-feature-list
    ble-mesh-architecture
    ble-mesh-faq
    ble-mesh-terminology


Bluetooth SIG のドキュメント
----------------------------

- `BLE Mesh コア仕様 <https://www.bluetooth.org/docman/handlers/downloaddoc.ashx?doc_id=429633>`_
- `BLE Mesh Protocol v1.1 仕様 <https://www.bluetooth.com/specifications/specs/mesh-protocol/>`_
- `BLE Mesh モデル仕様 <https://www.bluetooth.org/docman/handlers/downloaddoc.ashx?doc_id=429634>`_
- `BLE Mesh Model v1.1 仕様 <https://www.bluetooth.com/specifications/specs/mesh-model-1-1/>`_
- `Bluetooth メッシュ入門 パート 1 <https://www.bluetooth.com/blog/an-intro-to-bluetooth-mesh-part1>`_ / `パート 2 <https://www.bluetooth.com/blog/an-intro-to-bluetooth-mesh-part2>`__
- `Bluetooth メッシュネットワーキングの基本概念 パート 1 <https://www.bluetooth.com/blog/the-fundamental-concepts-of-bluetooth-mesh-networking-part-1>`_ / `パート 2 <https://www.bluetooth.com/blog/the-fundamental-concepts-of-bluetooth-mesh-networking-part-2>`__
- `Bluetooth メッシュネットワーキング: Friendship <https://www.bluetooth.com/blog/bluetooth-mesh-networking-series-friendship>`_
- `Bluetooth メッシュネットワークにおけるデバイスの管理 <https://www.bluetooth.com/blog/management-of-devices-bluetooth-mesh-network>`_
- `Bluetooth メッシュのセキュリティ概要 <https://www.bluetooth.com/blog/bluetooth-mesh-security-overview>`_
- `Bluetooth メッシュネットワークのプロビジョニング パート 1 <https://www.bluetooth.com/blog/provisioning-a-bluetooth-mesh-network-part-1>`_ / `パート 2 <https://www.bluetooth.com/blog/provisioning-a-bluetooth-mesh-network-part-2>`__


.. _ESP32-DevKitC: https://www.espressif.com/en/products/devkits/esp32-devkitc/overview
.. _ESP-WROVER-KIT: https://www.espressif.com/en/products/hardware/esp-wrover-kit/overview
