ネットワーク
==============

:link_to_translation:`en:[English]`

イーサネット
**************

``esp_eth_phy_802_3_reset_hw()`` API の変更
---------------------------------------------

この変更は、:component_file:`esp_eth/src/phy/esp_eth_phy_802_3.c` の共通関数を基に独自のイーサネット PHY ドライバーを保守している場合にのみ適用されます。:cpp:func:`esp_eth_phy_802_3_reset_hw` API が受け取る引数は 1 つになり、初期化時に定義された内部タイミング設定でイーサネット PHY をリセットします。以前は、リセットピンをアサートする時間を指定する ``reset_assert_us`` 引数が必要でした。この引数は削除されました。

使用例:

.. code-block:: c

    esp_eth_phy_802_3_reset_hw(phy_802_3);

削除された RMII クロックの Kconfig オプション
-----------------------------------------------

`components/esp_eth` から、次の RMII クロックの Kconfig オプションが削除されました。クロック設定は、EMAC の設定構造体だけで行うようになりました。

**削除されたオプション**:
- `ETH_PHY_INTERFACE_RMII`、`ETH_RMII_CLK_INPUT`、`ETH_RMII_CLK_OUTPUT`
- `ETH_RMII_CLK_IN_GPIO`、`ETH_RMII_CLK_OUTPUT_GPIO0`、`ETH_RMII_CLK_OUT_GPIO`

**移行**:

.. code-block:: c

    // Before: Configuration via Kconfig
    // CONFIG_ETH_RMII_CLK_INPUT=y

    // After: Explicit configuration in code
    eth_esp32_emac_config_t emac_config = ETH_ESP32_EMAC_DEFAULT_CONFIG();
    emac_config.clock_config.rmii.clock_mode = EMAC_CLK_OUT;  // or EMAC_CLK_EXT_IN
    emac_config.clock_config.rmii.clock_gpio = 0;  // GPIO0 for ESP32

**影響**: ``ETH_ESP32_EMAC_DEFAULT_CONFIG()`` を使うアプリケーションは、引き続き動作します。カスタムのクロック設定は、EMAC の設定構造体で明示的に行うか、`Ethernet Init コンポーネント <https://components.espressif.com/components/espressif/ethernet_init>`_ を使ってください。

イーサネット PHY とイーサネット SPI モジュールのドライバーは ESP-IDF から外部リポジトリへ移されました
-------------------------------------------------------------------------------------------------------

イーサネット PHY とイーサネット SPI モジュールのドライバーは ESP-IDF から削除され、`esp-eth-drivers <https://github.com/espressif/esp-eth-drivers>`_ リポジトリへ移行されました。これらのドライバーを使う場合は、プロジェクトのコンポーネントとして利用する必要があります。ドライバーは `ESP コンポーネントレジストリ <https://components.espressif.com/>`_ で提供されています。

**削除された API**:
- :cpp:func:`esp_eth_phy_new_ip101`
- :cpp:func:`esp_eth_phy_new_lan87xx`
- :cpp:func:`esp_eth_phy_new_rtl8201`
- :cpp:func:`esp_eth_phy_new_dp83848`
- :cpp:func:`esp_eth_phy_new_ksz80xx`
- :cpp:func:`esp_eth_mac_new_dm9051`
- :cpp:func:`esp_eth_phy_new_dm9051`
- :cpp:func:`esp_eth_mac_new_ksz8851snl`
- :cpp:func:`esp_eth_phy_new_ksz8851snl`
- :cpp:func:`esp_eth_mac_new_w5500`
- :cpp:func:`esp_eth_phy_new_w5500`

**影響**: 以前は ESP-IDF に含まれていたイーサネット PHY とイーサネット SPI モジュールのドライバーを使うアプリケーションは、動作しなくなります。

**移行**:

`idf.py add-dependency` を使って `IDF コンポーネントマネージャー <https://components.espressif.com/>`_ からドライバーコンポーネントをプロジェクトへ追加し、`esp_eth_phy_xxxx.h` と `esp_eth_mac_xxxx.h` をインクルードするか、`Ethernet Init コンポーネント <https://components.espressif.com/components/espressif/ethernet_init>`_ を使ってください。

PTP API の変更
----------------

イーサネットの `esp_eth_ioctl` にあった PTP の設定コマンドと制御コマンドは削除されました。

**削除された ioctl コマンド**:
- :cpp:enumerator:`eth_mac_esp_io_cmd_t::ETH_MAC_ESP_CMD_PTP_ENABLE`
- :cpp:enumerator:`eth_mac_esp_io_cmd_t::ETH_MAC_ESP_CMD_S_PTP_TIME`
- :cpp:enumerator:`eth_mac_esp_io_cmd_t::ETH_MAC_ESP_CMD_G_PTP_TIME`
- :cpp:enumerator:`eth_mac_esp_io_cmd_t::ETH_MAC_ESP_CMD_ADJ_PTP_FREQ`
- :cpp:enumerator:`eth_mac_esp_io_cmd_t::ETH_MAC_ESP_CMD_ADJ_PTP_TIME`
- :cpp:enumerator:`eth_mac_esp_io_cmd_t::ETH_MAC_ESP_CMD_S_TARGET_TIME`
- :cpp:enumerator:`eth_mac_esp_io_cmd_t::ETH_MAC_ESP_CMD_S_TARGET_CB`

**影響**: 削除された ioctl コマンドを使うアプリケーションは、動作しなくなります。

**移行**:

代わりに、新しい PTP API を使ってください。


ESP-NETIF
***********

削除された非推奨の :cpp:func:`esp_netif_next`
-----------------------------------------------

非推奨の反復ヘルパー :cpp:func:`esp_netif_next` は、:doc:`/api-reference/network/esp_netif` から削除されました。この API は、反復中にインターフェースのリストも TCP/IP コンテキストもロックしないため、本質的に安全ではありませんでした。

次のいずれかの方法を使ってください。

- 自身が完全に制御しているコンテキストでのみ :cpp:func:`esp_netif_next_unsafe` を直接呼び出すか、TCP/IP コンテキスト内で安全に実行するために :cpp:func:`esp_netif_tcpip_exec` の中で呼び出します。
- 手動で反復せず、述語を指定した :cpp:func:`esp_netif_find_if` で特定のインターフェースを検索します。

移行
~~~~~~

変更前:

.. code-block:: c

    esp_netif_t *it = NULL;
    while ((it = esp_netif_next(it)) != NULL) {
        // use "it"
    }

変更後（制御しているコンテキストで、安全でない反復を行う場合）:

.. code-block:: c

    esp_netif_t *it = NULL;
    while ((it = esp_netif_next_unsafe(it)) != NULL) {
        // use "it"
    }

推奨（TCP/IP コンテキスト内で反復する場合）:

.. code-block:: c

    static esp_err_t iterate_netifs(void *ctx)
    {
        esp_netif_t *it = NULL;
        while ((it = esp_netif_next_unsafe(it)) != NULL) {
            // use "it"
        }
        return ESP_OK;
    }

    // Execute iteration safely in TCP/IP context
    ESP_ERROR_CHECK(esp_netif_tcpip_exec(iterate_netifs, NULL));

代替（述語で検索する場合）:

.. code-block:: c

    static bool match_by_key(void *ctx, esp_netif_t *netif)
    {
        const char *wanted = (const char *)ctx;
        const char *key = esp_netif_get_ifkey(netif);
        return key && strcmp(key, wanted) == 0;
    }

    esp_netif_t *target = esp_netif_find_if(match_by_key, (void *)"WIFI_STA_DEF");
    if (target) {
        // use "target"
    }

DHCP サーバーの DNS オプションの動作
--------------------------------------

``LWIP_DHCPS_ADD_DNS`` マクロは削除されました。

以前は、SoftAP 上で DHCP サーバーを動かすとき、DNS を通知するオプションが設定されていなければ、サーバーの IP アドレスが DNS サーバーとして自動的に通知されていました。

**現在の動作:**

このリリース以降、DHCP サーバーが DHCP オファーに DNS 情報を含めるのは、:cpp:func:`esp_netif_dhcps_option` に ``ESP_NETIF_DOMAIN_NAME_SERVER`` オプションを指定して明示的に設定した場合だけです。その場合、SoftAP インターフェースに現在設定されているメインの DNS アドレスとバックアップの DNS アドレスのいずれか、または両方がクライアントへ送られます。

このオプションが有効でない場合は、DHCP サーバー自身の IP アドレスが DNS サーバーとして送られ、以前の既定の動作が保たれます。

**移行:**

アプリケーションがカスタムの DNS 設定に依存する場合は、次を行ってください。

1. :cpp:func:`esp_netif_dhcps_option` に ``ESP_NETIF_DOMAIN_NAME_SERVER`` オプションを指定し、DHCP サーバーが DHCP オファーに DNS 情報を含めるようにします。
2. :cpp:func:`esp_netif_set_dns_info` を使い、SoftAP インターフェースに 1 つ以上の DNS サーバーアドレスを設定します。
3. DNS 情報をまったく送らない場合も :cpp:func:`esp_netif_dhcps_option` を設定しますが、:cpp:func:`esp_netif_set_dns_info` で DNS サーバーアドレスを ``0.0.0.0`` にします。

これにより、次のことができます。

- SoftAP の IP アドレスを通知して、以前の動作を再現できます。
- 公開リゾルバなどのカスタム DNS サーバーを提供できます。
- DNS サーバーを ``0.0.0.0`` に設定して、DNS 情報を完全に抑止できます。


LWIP
******

lwIP の TCP/IP スレッド名は「tiT」から「tcpip」に変更されました。


SNTP ヘッダーファイルの削除
-----------------------------

非推奨のヘッダーファイル ``sntp.h`` は、IDF v6.0 で削除されました。SNTP の機能を使うアプリケーションは、``sntp.h`` の代わりに ``esp_sntp.h`` をインクルードしてください。

Ping API の削除
-----------------

非推奨の ping API とヘッダーは、IDF v6.0 で削除されました。

- ヘッダーファイル ``esp_ping.h`` は削除されました。
- ヘッダーファイル ``ping.h`` は削除されました。
- 関数 ``ping_init()``、``ping_deinit()``、``esp_ping_set_target()``、``esp_ping_get_target()``、``esp_ping_result()`` は削除されました。

アプリケーションは、``ping/ping_sock.h`` のソケットベースの ping API を使ってください。

.. code-block:: c

    #include "ping/ping_sock.h"
    // Create ping session
    esp_ping_config_t config = ESP_PING_DEFAULT_CONFIG();
    config.target_addr = target_ip;
    esp_ping_callbacks_t cbs = {
        .on_ping_success = on_ping_success,
        .on_ping_timeout = on_ping_timeout,
        .on_ping_end = on_ping_end,
    };
    esp_ping_handle_t ping;
    esp_ping_new_session(&config, &cbs, &ping);
    esp_ping_start(ping);

完全な例は、:example:`protocols/icmp_echo` を参照してください。
