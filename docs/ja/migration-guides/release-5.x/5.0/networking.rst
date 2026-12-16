ネットワーク
==============

:link_to_translation:`en:[English]`

Wi-Fi
*******

コールバック関数型 ``esp_now_recv_cb_t``
--------------------------------------------

以前、``esp_now_recv_cb_t`` の第 1 パラメータの型は ``const uint8_t *mac_addr`` であり、ESP-NOW のピアデバイスのアドレスだけが含まれていました。

これは変更されました。第 1 パラメータの型は ``esp_now_recv_info_t`` になり、メンバー ``src_addr``、``des_addr``、``rx_ctrl`` を持ちます。そのため、次の更新が必要です。

    - ESP-NOW の受信コールバック関数を定義し直します。

    - ``src_addr`` は、元の ``mac_addr`` の代わりに使えます。

    - ``des_addr`` は ESP-NOW パケットの宛先 MAC アドレスであり、ユニキャストアドレスまたはブロードキャストアドレスです。``des_addr`` を使うと、ユニキャストとブロードキャストの ESP-NOW パケットを区別できます。ESP-NOW に暗号化ポリシーが設定されていても、ブロードキャストの ESP-NOW パケットは暗号化されないことがあります。

    - ``rx_ctrl`` は ESP-NOW パケットの受信制御情報であり、パケットについてより多くの情報を提供します。

ESP-NOW の例を参照してください。:example_file:`wifi/espnow/main/espnow_example_main.c`

イーサネット
**************

``esp_eth_ioctl()`` API
-------------------------

以前、:cpp:func:`esp_eth_ioctl` API には次の問題がありました。

    - 第 3 パラメータ（型は ``void *``）は、場合によって ``int``／``bool`` 型の引数（ポインタではない値）を入力として受け取っていました。しかし、これらの場合は適切に文書化されていませんでした。
    - 第 3 パラメータとして ``int``／``bool`` 型の引数を渡すには、下のコード片のように、コンパイラの警告を防ぐために引数を ``void *`` 型へ「不自然に」キャストする必要がありました。このキャストは、:cpp:func:`esp_eth_ioctl` 関数の誤用につながることがありました。

.. code-block:: c

    esp_eth_ioctl(eth_handle, ETH_CMD_S_FLOW_CTRL, (void *)true);

そのため、:cpp:func:`esp_eth_ioctl` の使い方は統一されました。第 3 パラメータへの引数は、:cpp:func:`esp_eth_ioctl` がデータを格納する、または読み出す特定のデータ型へのポインタとして渡す必要があります。下のコード片は、:cpp:func:`esp_eth_ioctl` の使い方を示します。

イーサネットの設定を行う使用例:

.. code-block:: c

    eth_duplex_t new_duplex_mode = ETH_DUPLEX_HALF;
    esp_eth_ioctl(eth_handle, ETH_CMD_S_DUPLEX_MODE, &new_duplex_mode);

イーサネットの設定を取得する使用例:

.. code-block:: c

    eth_duplex_t duplex_mode;
    esp_eth_ioctl(eth_handle, ETH_CMD_G_DUPLEX_MODE, &duplex_mode);

KSZ8041/81 と LAN8720 のドライバー更新
----------------------------------------

KSZ8041/81 と LAN8720 のドライバーは、関連する製品ファミリの、より多くのデバイス（世代）をサポートするように更新されました。ドライバーは、特定のチップ番号と、そのチップをドライバーがサポートできるかを認識できます。

その結果、特定の「チップ番号」向けの関数呼び出しは、次のように汎用の関数に置き換えられました。

* ``esp_eth_phy_new_ksz8041()`` と ``esp_eth_phy_new_ksz8081()`` は削除されました。代わりに :cpp:func:`esp_eth_phy_new_ksz80xx` を使ってください。
* ``esp_eth_phy_new_lan8720()`` は削除されました。代わりに :cpp:func:`esp_eth_phy_new_lan87xx` を使ってください。


ESP NETIF Glue のイベントハンドラー
-------------------------------------

``esp_eth_set_default_handlers()`` と ``esp_eth_clear_default_handlers()`` 関数は削除されました。イーサネット向けの既定の IP 層ハンドラーの登録は、自動的に処理されるようになりました。イーサネット／IP のイベントハンドラーを登録する前に、イーサネットドライバーとネットワークインターフェースを完全に初期化するという提案にすでに従っている場合は、影響を受ける関数を削除する以外の作業は不要です。そうでない場合は、ユーザーのイベントハンドラーを登録した直後に、イーサネットドライバーを起動できます。

PHY アドレスの自動検出
------------------------

イーサネット PHY アドレスの自動検出関数 ``esp_eth_detect_phy_addr()`` は :cpp:func:`esp_eth_phy_802_3_detect_phy_addr` に改名され、ヘッダーでの宣言は :component_file:`esp_eth/include/esp_eth_phy_802_3.h` へ移されました。


SPI イーサネットモジュールの初期化
------------------------------------

SPI イーサネットモジュールの初期化は、簡略化されました。以前は、SPI イーサネット MAC をインスタンス化する前に、:cpp:func:`spi_bus_add_device` を使って SPI デバイスを手動で割り当てる必要がありました。

SPI デバイスは内部で割り当てられるため、:cpp:func:`spi_bus_add_device` を呼び出す必要はなくなりました。その結果、:cpp:class:`eth_dm9051_config_t`、:cpp:class:`eth_w5500_config_t`、:cpp:class:`eth_ksz8851snl_config_t` の設定構造体は、SPI デバイス設定用のメンバーを含むように更新されました（たとえば、PCB 設計に依存し得る SPI のタイミングを細かく調整できます）。同様に、``ETH_DM9051_DEFAULT_CONFIG``、``ETH_W5500_DEFAULT_CONFIG``、``ETH_KSZ8851SNL_DEFAULT_CONFIG`` の設定初期化マクロは、新しい入力パラメータを受け取るように更新されました。SPI イーサネットモジュールの初期化例は、:doc:`イーサネット API リファレンスガイド <../../../api-reference/network/esp_eth>` を参照してください。

イーサネットドライバー
------------------------

MAC インスタンスを作成する API（`esp_eth_mac_new_*()`）は、1 つの共通設定ではなく、2 つのパラメータを受け取るように作り直されました。現在、設定には次のものが含まれます。

* ベンダー固有の MAC 設定
* イーサネットドライバーの MAC 設定

これは、内蔵イーサネット MAC の :cpp:func:`esp_eth_mac_new_esp32()` にも、:cpp:func:`esp_eth_mac_new_ksz8851snl()`、:cpp:func:`esp_eth_mac_new_dm9051()`、:cpp:func:`esp_eth_mac_new_w5500()` のような外部 MAC デバイスにも当てはまります。

.. _tcpip-adapter:

TCP/IP アダプター
*******************

TCP/IP アダプターは、v4.1 より前の ESP-IDF で使われていた、ネットワークインターフェースの抽象化コンポーネントです。この節では、``tcpip_adapter`` API から後継の :doc:`/api-reference/network/esp_netif` への移行の概要を示します。


ネットワーク接続コードの更新
--------------------------------


ネットワークスタックの初期化
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ``tcpip_adapter_init()`` を ``esp_netif_init()`` に置き換えるだけで構いません。ただし、``esp_netif_init()`` 関数は標準のエラーコードを返すようになった点に注意してください。詳細は :doc:`/api-reference/network/esp_netif` を参照してください。
- ネットワークスタックの初期化を解除する ``esp_netif_deinit()`` 関数が用意されています。
- ``#include "tcpip_adapter.h"`` も ``#include "esp_netif.h"`` に置き換えてください。


ネットワークインターフェースの作成
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

以前、TCP/IP アダプターは、次のネットワークインターフェースを静的に定義していました。

- Wi-Fi ステーション
- Wi-Fi アクセスポイント
- イーサネット

これは変更されました。:doc:`/api-reference/network/esp_netif` が TCP/IP スタックに接続できるよう、ネットワークインターフェースのインスタンスは明示的に構築する必要があります。たとえば、TCP/IP スタックとイベントループを初期化したあと、Wi-Fi の初期化コードでは ``esp_netif_create_default_wifi_sta();`` または ``esp_netif_create_default_wifi_ap();`` を明示的に呼び出す必要があります。

これら 3 つのインターフェースの初期化コードの例を参照してください。

- Wi-Fi ステーション: :example_file:`wifi/getting_started/station/main/station_example_main.c`
- Wi-Fi アクセスポイント: :example_file:`wifi/getting_started/softAP/main/softap_example_main.c`
- イーサネット: :example_file:`ethernet/basic/main/ethernet_example_main.c`

その他の ``tcpip_adapter`` API の置き換え
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

``tcpip_adapter`` の関数には、すべて対応する ``esp-netif`` の関数があります。次の節に分けられた ``esp_netif.h`` を参照してください。

*  :component_file:`セッター／ゲッター <esp_netif/include/esp_netif.h#L241>`
*  :component_file:`DHCP <esp_netif/include/esp_netif.h#L387>`
*  :component_file:`DNS <esp_netif/include/esp_netif.h#L516>`
*  :component_file:`IP アドレス <esp_netif/include/esp_netif.h#L568>`

ソフトウェアアクセスポイント（softAP）にアソシエートしている Wi-Fi ステーションの一覧を取得するために使われていた TCP/IP アダプター API ``tcpip_adapter_get_sta_list()`` は、Wi-Fi コンポーネントへ移され、:cpp:func:`esp_wifi_ap_get_sta_list_with_ip()` に改名されました。これは、ESP-NETIF API :cpp:func:`esp_netif_dhcps_get_clients_by_mac()` の特殊な場合です。後者は、DHCP サーバーがどのネットワークインターフェース上で動作していても、そのサーバーに接続しているクライアントの一覧をより一般的に提供できます。

既定のイベントハンドラー
^^^^^^^^^^^^^^^^^^^^^^^^^^

イベントハンドラーは、``tcpip_adapter`` から適切なドライバーのコードへ移されました。すべてのイベントは同じ方法で扱うため、アプリケーションコードの観点では変更はありません。IP 関連のイベントハンドラーでは、アプリケーションコードは通常、lwIP の構造体ではなく、``esp-netif`` 固有の構造体の形式で IP アドレスを受け取る点に注意してください。ただし、両方の構造体はバイナリ互換です。


アドレスを表示する推奨の方法は、次のとおりです。

.. code-block:: c

    ESP_LOGI(TAG, "got ip:" IPSTR, IP2STR(&event->ip_info.ip));

次の書き方の代わりに、上記を使ってください。

.. code-block:: c

    ESP_LOGI(TAG, "got ip:%s", ip4addr_ntoa(&event->ip_info.ip));

``ip4addr_ntoa()`` は lwIP の API です。そのため esp-netif は、代替として ``esp_ip4addr_ntoa()`` を提供します。ただし、一般には上記の ``IP2STR()`` を使う方法を推奨します。

IP アドレス
^^^^^^^^^^^^^

``esp-netif`` が定義する IP 構造体を使うことを推奨します。既定の互換性が有効であれば、lwIP の構造体も引き続き動作する点に注意してください。

*  :component_file:`esp-netif の IP アドレス定義 <esp_netif/include/esp_netif_ip_addr.h#L96>`
