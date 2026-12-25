:orphan:

概要
====

:link_to_translation:`en:[English]`

このドキュメントでは、ESP-IDF の Bluetooth Classic （BR/EDR） を紹介し、アプリケーションの要件に基づいてプロファイルとサンプルを選べるようにします。

Bluetooth Classic （BR/EDR） は、オーディオのストリーミング、音声通話、シリアルデータ通信などの用途でよく使われます。Bluetooth Classic と Bluetooth LE の概要比較、対応チップ、ESP-IDF におけるホストとコントローラの関係については、:doc:`Bluetooth のアーキテクチャ <../bt-architecture/overview>` を参照してください。

ESP-Bluedroid は、ESP-IDF が提供するホスト実装のうち、Bluetooth Classic に対応する唯一のものです。Bluetooth LE にも対応します。Bluetooth Classic は既定で無効です。ESP Bluetooth コントローラを使う場合、そのモードに ``BR/EDR`` を含める必要があります。

.. only:: SOC_ORCA_BREDR_CONTROLLER

   任意の BR/EDR コントローラ機能を変更するには、``menuconfig`` で設定します。:doc:`BR/EDR コントローラの機能設定 <esp-bredr-controller-kconfig>` を参照してください。

プロファイルはアプリケーションの機能と手順を定義し、プロトコルはそれを実現するために必要な通信の仕組みを提供します。プロファイルは通常、1 つ以上のプロトコルを使って実装します。ESP-Bluedroid が対応する Bluetooth Classic のプロファイルとプロトコル、各プロファイルが対応するロール、対応する API については、:doc:`プロファイルとプロトコル <profiles-protocols>` を参照してください。

アプリケーションの選択
----------------------

アプリケーションに応じて、プロファイルとサンプルを選びます。

- **オーディオのストリーミング**: A2DP を使います。ESP-Bluedroid は A2DP と一緒に AVRCP を有効にし、AVRCP だけを有効にすることはできません。AVRCP はメディア制御を提供します。:example:`A2DP Source <bluetooth/bluedroid/classic_bt/a2dp_source>` と :example:`A2DP Sink <bluetooth/bluedroid/classic_bt/a2dp_sink_stream>` のサンプルを参照してください。
- **音声通話**: デバイスのロールに応じて、HFP Client （HF） または HFP AG を使います。:example:`HFP Client <bluetooth/bluedroid/classic_bt/hfp_hf>` と :example:`HFP AG <bluetooth/bluedroid/classic_bt/hfp_ag>` のサンプルを参照してください。
- **シリアルデータ通信**: SPP を使います。Initiator と Acceptor のサンプルは、それぞれ Client ロールと Server ロールを示します。:example:`SPP Initiator <bluetooth/bluedroid/classic_bt/bt_spp_initiator>` と :example:`SPP Acceptor <bluetooth/bluedroid/classic_bt/bt_spp_acceptor>` のサンプルを参照してください。
- **ヒューマンインターフェースデバイス**: Device ロールには HID Device を、Host ロールには HID Host を使います。:example:`HID Mouse Device <bluetooth/bluedroid/classic_bt/bt_hid_mouse_device>` と :example:`HID Host <bluetooth/esp_hid_host>` のサンプルを参照してください。ESP HID Host のサンプルは、Bluetooth Classic、Bluetooth LE、デュアルモードの動作に対応しています。
- **パーソナルエリアネットワーキング**: ネットワークのロールに応じて、PANU、GN、または NAP を使います。:example:`PANU <bluetooth/bluedroid/classic_bt/bt_pan_panu>` 、:example:`GN <bluetooth/bluedroid/classic_bt/bt_pan_gn>` 、:example:`NAP <bluetooth/bluedroid/classic_bt/bt_pan_nap>` のサンプルを参照してください。
- **オブジェクトプッシュ**: オブジェクトの送信には OPP Client を、受信には OPP Server を使います。:example:`OPP Client <bluetooth/bluedroid/classic_bt/bt_opp_client>` と :example:`OPP Server <bluetooth/bluedroid/classic_bt/bt_opp_server>` のサンプルを参照してください。

その他の Bluetooth Classic のサンプルについては、:example:`Bluetooth Classic のサンプル <bluetooth/bluedroid/classic_bt>` を参照してください。これらのサンプルには、必要な Bluetooth の設定が含まれています。

次のステップ
------------

- :doc:`プロファイルとプロトコル <profiles-protocols>`: 対応する Bluetooth Classic のプロファイルとプロトコル、各プロファイルが対応するロール、およびその API。
- :doc:`Bluetooth Classic API <../../api-reference/bluetooth/classic_bt>`: Bluetooth Classic のプロファイルとプロトコル。
- :doc:`Bluetooth 共通 API <../../api-reference/bluetooth/bt_common>`: Bluetooth Classic と Bluetooth LE で共有する初期化、有効化と無効化、デバイス管理。
- :doc:`コントローラインターフェース API <../../api-reference/bluetooth/controller_vhci>` と :example:`Controller HCI UART のサンプル <bluetooth/hci/controller_hci_uart>`: ホストが別のデバイス上で動作する、コントローラのみの用途。
