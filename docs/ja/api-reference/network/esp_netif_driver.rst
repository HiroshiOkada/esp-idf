ESP-NETIF 開発者マニュアル
============================

:link_to_translation:`en:[English]`

:ref:`esp-netif structure` の図に示すとおり、ESP-NETIF は I/O ドライバーと TCP/IP スタックの仲介役です。本マニュアルでは、この両側のカスタマイズ、すなわち :ref:`esp_netif_custom_driver` を実装する必要がある場合、または :ref:`esp_netif_tcpip_stack` を採用する必要がある場合について説明します。


.. _esp_netif_custom_driver:

ESP-NETIF カスタム I/O ドライバー
---------------------------------

本節では、ESP-NETIF 接続機能を備えた新しい I/O ドライバーを実装する手順を概説します。

慣例として、I/O ドライバーは ESP-NETIF ドライバーとして自身を登録する必要があり、ESP-NETIF コンポーネントへの依存を持ち、データパス関数、post-attach コールバック、および多くの場合はドライバーのライフサイクル遷移に基づくネットワークインターフェースの動作を定義する既定のイベントハンドラーも提供する責任があります。


パケット入出力
^^^^^^^^^^^^^^

:ref:`esp-netif structure` の図に示すとおり、ESP-NETIF と接続するためには、パケットデータパス用に次の 3 つの API 関数を定義する必要があります。

* :cpp:func:`esp_netif_transmit()`
* :cpp:func:`esp_netif_free_rx_buffer()`
* :cpp:func:`esp_netif_receive()`

送信および受信バッファ解放用の最初の 2 関数はコールバックとして提供されます。つまり、ESP-NETIF（およびその下位の TCP/IP スタック）から呼び出され、I/O ドライバーが実装を提供します。

一方、受信関数は I/O ドライバーから呼び出されます。ドライバーのコードは、新しいデータ受信イベントで単に :cpp:func:`esp_netif_receive()` を呼び出します。


Post Attach コールバック
^^^^^^^^^^^^^^^^^^^^^^^^

ネットワークインターフェース初期化の最終段階では、次の API を呼び出して ESP-NETIF インスタンスを I/O ドライバーへ接続します。

.. code:: c

    esp_err_t esp_netif_attach(esp_netif_t *esp_netif, esp_netif_iodriver_handle driver_handle);

``esp_netif_iodriver_handle`` はドライバーオブジェクトへのポインタ、すなわち ``struct esp_netif_driver_base_s`` から派生した構造体であると想定されます。そのため、I/O ドライバー構造体の最初のメンバーは、次へのポインタを持つこのベース構造体でなければなりません。

* post-attach 関数コールバック
* 関連する ESP-NETIF インスタンス

その結果、I/O ドライバーは次のとおり構造体のインスタンスを作成する必要があります。

.. code:: c

    typedef struct my_netif_driver_s {
            esp_netif_driver_base_t base;           /*!< base structure reserved as esp-netif driver */
            driver_impl             *h;             /*!< handle of driver implementation */
        } my_netif_driver_t;

``my_netif_driver_t::base.post_attach`` の実際の値と、実際のドライバーハンドル ``my_netif_driver_t::h`` を設定します。

:cpp:func:`esp_netif_attach()` が初期化コードから呼び出されると、I/O ドライバーの post-attach コールバックが実行され、ESP-NETIF と I/O ドライバーインスタンス間でコールバックが相互登録されます。通常、ドライバーは post-attach コールバック内でも起動されます。単純な post-attach コールバックの例を以下に示します。

.. code:: c

    static esp_err_t my_post_attach_start(esp_netif_t * esp_netif, void * args)
    {
        my_netif_driver_t *driver = args;
        const esp_netif_driver_ifconfig_t driver_ifconfig = {
                .driver_free_rx_buffer = my_free_rx_buf,
                .transmit = my_transmit,
                .handle = driver->driver_impl
        };
        driver->base.netif = esp_netif;
        ESP_ERROR_CHECK(esp_netif_set_driver_config(esp_netif, &driver_ifconfig));
        my_driver_start(driver->driver_impl);
        return ESP_OK;
    }


既定のハンドラー
^^^^^^^^^^^^^^^^

I/O ドライバーは通常、I/O ドライバーの状態遷移に基づき、関連するネットワークインターフェースのライフサイクル動作の既定定義も提供します。例えば、*ドライバー開始* ``->`` *ネットワーク開始* などです。

そのような既定ハンドラーの例を以下に示します。

.. code:: c

    esp_err_t my_driver_netif_set_default_handlers(my_netif_driver_t *driver, esp_netif_t * esp_netif)
    {
        driver_set_event_handler(driver->driver_impl, esp_netif_action_start, MY_DRV_EVENT_START, esp_netif);
        driver_set_event_handler(driver->driver_impl, esp_netif_action_stop, MY_DRV_EVENT_STOP, esp_netif);
        return ESP_OK;
    }


ネットワークスタック接続
------------------------

送信および受信バッファ解放用のパケットデータパス関数（I/O ドライバーで定義）は、ESP-NETIF、とくに TCP/IP スタック接続層から呼び出されます。

ESP-IDF は、Wi-Fi ステーションや Ethernet など、最も一般的なネットワークインターフェース向けに複数のネットワークスタック構成を提供しています。これらの構成は :component_file:`esp_netif/include/esp_netif_defaults.h` で定義されており、ほとんどのネットワークドライバーには十分です。

場合によっては、たとえば特定のパケットプールで :component_file:`esp_netif/lwip/netif/wlanif.c` を更新する必要がある場合のように、カスタム lwIP ベースのインターフェースを定義したいことがあります。その場合は、lwIP への明示的な依存を定義し、関連する lwIP 構成構造体のために :component_file:`esp_netif/include/lwip/esp_netif_net_stack.h` をインクルードする必要があります。


.. _esp_netif_tcpip_stack:

ESP-NETIF カスタム TCP/IP スタック
-----------------------------------

BSD API を実装していれば、ESP-IDF でカスタム TCP/IP スタックを使用できます。汎用の ESP-NETIF 機能を使いながら独自の TCP/IP スタックのサポートを追加できるため、アプリケーションコードは lwIP の場合と同じままにできます。

この場合は、ESP-NETIF コンポーネントの構成メニューで ``ESP_NETIF_PROVIDE_CUSTOM_IMPLEMENTATION`` を選択してください。このオプションは ESP-NETIF 関数の lwIP 実装を無効にし、型と API の宣言のみを含むヘッダーファイルを提供します。必要な実装はカスタムコンポーネントで提供する必要があります。これらの関数のダミー実装の例として :component_file:`esp_netif/loopback/esp_netif_loopback.c` を参照できます。

lwIP なしで ESP-IDF をビルドすることも可能です。:idf_file:`components/esp_netif_stack/README.md` を参照してください。

API リファレンス
----------------

次の API リファレンスは、ESP-NETIF とのこれらのネットワークスタックのやり取りを概説します。

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_netif_driver.html>`_
