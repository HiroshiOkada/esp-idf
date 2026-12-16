よくある質問
============

:link_to_translation:`en:[English]`

この文書は、ESP-BLE-MESH を使った開発でよくある質問をまとめ、7 つの節に分けています。

* :ref:`ble-mesh-faq-provisioner-development`
* :ref:`ble-mesh-faq-node-development`
* :ref:`ble-mesh-faq-ble-mesh-and-wi-fi-coexistence`
* :ref:`ble-mesh-faq-fast-provisioning`
* :ref:`ble-mesh-faq-log-help`
* :ref:`ble-mesh-faq-example-help`
* :ref:`ble-mesh-faq-others`

利用者は、各節を参照して質問への答えをすばやく見つけられます。この文書は、さまざまな経路で集めたフィードバックに基づいて更新されます。


.. _ble-mesh-faq-provisioner-development:

1. プロビジョナーの開発
-----------------------

一般に、プロビジョナーは未プロビジョニングデバイスをプロビジョニングし、メッシュネットワークを形成するために使います。プロビジョニングのあと、未プロビジョニングデバイスの役割はノードの役割に変わります。

1.1 未プロビジョニングデバイスが ESP-BLE-MESH ネットワークに参加する流れは何ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    デバイスがプロビジョナーを経由して ESP-BLE-MESH ネットワークに参加するには、プロビジョニングと設定の 2 つの段階があります。

    - プロビジョニングの段階では、ユニキャストアドレスの割り当てや NetKey の追加などをデバイスに対して行います。プロビジョニングにより、デバイスは ESP-BLE-MESH ネットワークに参加し、その役割は未プロビジョニングデバイスからノードへ変わります。

    - 設定の段階では、ノードへ AppKey を追加し、AppKey を対応するモデルへバインドします。設定中には任意の項目もあり、ノードへのサブスクリプションアドレスの追加や、パブリケーション情報の設定などが含まれます。設定により、ノードは実際にプロビジョナーへメッセージを送り、プロビジョナーからメッセージを受信できるようになります。

1.2 プロビジョナーがノードの状態を変更するには、どのような条件を満たす必要がありますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    - ノードのサーバーモデルに対応するクライアントモデルが必要です。
    - メッセージの暗号化に使う NetKey と AppKey を、ノードとプロビジョナーの両方が持っている必要があります。
    - ノードが持つアドレスを知っている必要があります。ユニキャストアドレスでも、サブスクリプションアドレスでもかまいません。

1.3 NetKey と AppKey はどのように使いますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    - NetKey は、Network Layer のメッセージの暗号化に使います。同じ NetKey を持つノードは同じサブネットに属するとみなされ、異なる NetKey を持つノードは互いに通信できません。
    - AppKey は、Upper Transport Layer のメッセージの暗号化に使います。クライアントモデルとサーバーモデルが異なる AppKey にバインドされていると、通信は成立しません。

1.4 プロビジョナーの NetKey または AppKey はどのように生成しますか？固定の NetKey または AppKey を使えますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    - API :cpp:func:`esp_ble_mesh_provisioner_add_local_net_key` を使うと、固定値または乱数の NetKey を追加できます。
    - API :cpp:func:`esp_ble_mesh_provisioner_add_local_app_key` を使うと、固定値または乱数の AppKey を追加できます。

1.5 プロビジョナーのユニキャストアドレスは固定ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    :cpp:type:`esp_ble_mesh_prov_t` の :code:`prov_unicast_addr` の値は、プロビジョナーのユニキャストアドレスを設定するために使います。初期化中に一度だけ設定でき、その後は変更できません。

1.6 プロビジョナーのアドレスは、ノードが状態を報告するメッセージの宛先アドレスになれますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    プロビジョナーのユニキャストアドレスは、初期化中に一度だけ設定でき、その後は変更できません。理論上は、ノードが状態を報告するメッセージの宛先アドレスになれます。ただし、ノードがプロビジョナーのユニキャストアドレスを知っている必要があります。プロビジョナーは自身のユニキャストアドレスを送信元アドレスとしてノードへメッセージを送るため、ノードは設定中にプロビジョナーのユニキャストアドレスを知ることができます。

    サブスクリプションアドレスも使えます。プロビジョナーはグループアドレスまたは仮想アドレスを購読し、ノードはそのサブスクリプションアドレスへメッセージを送ります。

1.7 プロビジョナーが最初に ESP-BLE-MESH ネットワークへプロビジョニングするノードのユニキャストアドレスは固定ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    :cpp:type:`esp_ble_mesh_prov_t` の :code:`prov_start_address` の値は、プロビジョナーが未プロビジョニングデバイスをプロビジョニングするときの開始アドレス、つまり最初にプロビジョニングするノードのユニキャストアドレスを設定するために使います。初期化中に一度だけ設定でき、その後は変更できません。

1.8 モバイルアプリが最初にプロビジョニングするノードのユニキャストアドレスは固定ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ユニキャストアドレスはアプリが決めます。現在、その多くは固定です。

1.9 プロビジョナーが現在プロビジョニングしている未プロビジョニングデバイスがどれかを知るには、どうしますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    :cpp:type:`esp_ble_mesh_prov_t` の :code:`prov_attention` の値は、プロビジョニング中にプロビジョナーが未プロビジョニングデバイスへ設定するために使います。初期化中に一度だけ設定でき、その後は変更できません。未プロビジョニングデバイスがメッシュネットワークへ参加するとき、ライトを点滅させるなどの特定の方法で表示し、自身がプロビジョニング中であることをプロビジョナーへ知らせられます。

1.10 プロビジョニング中にデバイスを認証する方法は何通りありますか？ :example:`提供されているサンプル <bluetooth/esp_ble_mesh>` では、どの方法が使われていますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    認証方法は、No OOB、Static OOB、Output OOB、Input OOB の 4 つです。提供されているサンプルでは、No OOB が使われています。

1.11 ネットワークへプロビジョニングされる前に、未プロビジョニングデバイスのアドバタイジングパケットにはどのような情報を載せられますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    - Device UUID
    - OOB Info
    - URL Hash（任意）

1.12 そのような情報は、デバイスの識別に使えますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    たとえば、各未プロビジョニングデバイスは一意の Device UUID を持ち、デバイスの識別に使えます。

1.13 プロビジョナーがプロビジョニングしたノードに複数のエレメントが含まれる場合、ユニキャストアドレスはどのように割り当てられますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    - プロビジョナーは、ノードのプライマリエレメントにユニキャストアドレスを割り当て、残りのエレメントのユニキャストアドレスは 1 つずつ増やします。
    - たとえば、未プロビジョニングデバイスにプライマリエレメント、2 番目のエレメント、3 番目のエレメントの 3 つのエレメントがあるとします。プロビジョニング後、ノードのプライマリエレメントのアドレスは 0x0002、2 番目のエレメントのアドレスは 0x0003、3 番目のエレメントのアドレスは 0x0004 になります。

1.14 プロビジョナーは、Configuration Client Model を通じてノードの :ref:`Composition Data <ble-mesh-terminology-composition>` をどのように取得し、解析できますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    - プロビジョナーは、:ref:`Configuration Client Model <ble-mesh-terminology-foundation-models>` の API :cpp:func:`esp_ble_mesh_config_client_set_state` を使い、パラメーター :cpp:type:`esp_ble_mesh_cfg_client_get_state_t` の :code:`comp_data_get` を適切に設定することで、ノードの Composition Data を取得できます。
    - 利用者は、次のコードを参照して Composition Data を解析できます。

    .. code:: c

        #include <stdio.h>
        #include <string.h>
        #include <stdint.h>

        //test date: 0C001A0001000800030000010501000000800100001003103F002A00
        //0C00 1A00 0100 0800 0300 0001 05 01 0000 0080 0100 0010 0310 3F002A00

        // CID is 0x000C
        // PID is 0x001A
        // VID is 0x0001
        // CRPL is 0x0008
        // Features is 0x0003 – Relay and Friend features.
        // Loc is “front” – 0x0100
        // NumS is 5
        // NumV is 1
        // The Bluetooth SIG Models supported are: 0x0000, 0x8000, 0x0001, 0x1000, 0x1003
        // The Vendor Models supported are: Company Identifier 0x003F and Model Identifier 0x002A

        typedef struct {
            int16_t cid;
            int16_t pid;
            int16_t vid;
            int16_t crpl;
            int16_t features;
            int16_t all_models;
            uint8_t sig_models;
            uint8_t vnd_models;
        } esp_ble_mesh_composition_head;

        typedef struct {
            uint16_t model_id;
            uint16_t vendor_id;
        } tsModel;

        typedef struct {
            // reserve space for up to 20 SIG models
            uint16_t SIG_models[20];
            uint8_t numSIGModels;

            // reserve space for up to 4 vendor models
            tsModel Vendor_models[4];
            uint8_t numVendorModels;
        } esp_ble_mesh_composition_decode;

        int decode_comp_data(esp_ble_mesh_composition_head *head, esp_ble_mesh_composition_decode *data, uint8_t *mystr, int size)
        {
            int pos_sig_base;
            int pos_vnd_base;
            int i;

            memcpy(head, mystr, sizeof(*head));

            if(size < sizeof(*head) + head->sig_models * 2 + head->vnd_models * 4) {
                return -1;
            }

            pos_sig_base = sizeof(*head) - 1;

            for(i = 1; i < head->sig_models * 2; i = i + 2) {
                data->SIG_models[i/2] = mystr[i + pos_sig_base] | (mystr[i + pos_sig_base + 1] << 8);
                printf("%d: %4.4x\n", i/2, data->SIG_models[i/2]);
            }

            pos_vnd_base = head->sig_models * 2 + pos_sig_base;

            for(i = 1; i < head->vnd_models * 2; i = i + 2) {
                data->Vendor_models[i/2].model_id = mystr[i + pos_vnd_base] | (mystr[i + pos_vnd_base + 1] << 8);
                printf("%d: %4.4x\n", i/2, data->Vendor_models[i/2].model_id);

                data->Vendor_models[i/2].vendor_id = mystr[i + pos_vnd_base + 2] | (mystr[i + pos_vnd_base + 3] << 8);
                printf("%d: %4.4x\n", i/2, data->Vendor_models[i/2].vendor_id);
            }

            return 0;
        }

        void app_main(void)
        {
            esp_ble_mesh_composition_head head = {0};
            esp_ble_mesh_composition_decode data = {0};
            uint8_t mystr[] = { 0x0C, 0x00, 0x1A, 0x00,
                                0x01, 0x00, 0x08, 0x00,
                                0x03, 0x00, 0x00, 0x01,
                                0x05, 0x01, 0x00, 0x00,
                                0x00, 0x80, 0x01, 0x00,
                                0x00, 0x10, 0x03, 0x10,
                                0x3F, 0x00, 0x2A, 0x00};
            int ret;

            ret = decode_comp_data(&head, &data, mystr, sizeof(mystr));
            if (ret == -1) {
                printf("decode_comp_data error");
            }
        }

1.15 取得した Composition Data を使って、プロビジョナーはノードをさらにどのように設定できますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    プロビジョナーは、:ref:`Configuration Client Model <ble-mesh-terminology-foundation-models>` の API :cpp:func:`esp_ble_mesh_config_client_set_state` を呼び出して、次の設定を行います。

    - パラメーター :cpp:type:`esp_ble_mesh_cfg_client_set_state_t` の :code:`app_key_add` を適切に設定し、ノードへ AppKey を追加します。
    - パラメーター :cpp:type:`esp_ble_mesh_cfg_client_set_state_t` の :code:`model_sub_add` を適切に設定し、ノードのモデルへサブスクリプションアドレスを追加します。
    - パラメーター :cpp:type:`esp_ble_mesh_cfg_client_set_state_t` の :code:`model_pub_set` を適切に設定し、ノードのモデルへパブリケーション情報を設定します。

1.16 ノードは、自身に対応する設定を追加できますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    この方法は、試験期間のような特別な場合に使えます。

    - 次の例は、ノードが自身のモデルへ新しいグループアドレスを追加する様子を示します。

    .. code:: c

        esp_err_t example_add_fast_prov_group_address(uint16_t model_id, uint16_t group_addr)
        {
            const esp_ble_mesh_comp_t *comp = NULL;
            esp_ble_mesh_elem_t *element = NULL;
            esp_ble_mesh_model_t *model = NULL;
            int i, j;

            if (!ESP_BLE_MESH_ADDR_IS_GROUP(group_addr)) {
                return ESP_ERR_INVALID_ARG;
            }

            comp = esp_ble_mesh_get_composition_data();
            if (!comp) {
                return ESP_FAIL;
            }

            for (i = 0; i < comp->element_count; i++) {
                element = &comp->elements[i];
                model = esp_ble_mesh_find_sig_model(element, model_id);
                if (!model) {
                    continue;
                }
                for (j = 0; j < ARRAY_SIZE(model->groups); j++) {
                    if (model->groups[j] == group_addr) {
                        break;
                    }
                }
                if (j != ARRAY_SIZE(model->groups)) {
                    ESP_LOGW(TAG, "%s: Group address already exists, element index: %d", __func__, i);
                    continue;
                }
                for (j = 0; j < ARRAY_SIZE(model->groups); j++) {
                    if (model->groups[j] == ESP_BLE_MESH_ADDR_UNASSIGNED) {
                        model->groups[j] = group_addr;
                        break;
                    }
                }
                if (j == ARRAY_SIZE(model->groups)) {
                    ESP_LOGE(TAG, "%s: Model is full of group addresses, element index: %d", __func__, i);
                }
            }

            return ESP_OK;
        }

.. note::

    ノードの NVS ストレージが有効でも、この方法で追加したグループアドレスとバインドした AppKey は、現在のところデバイスの電源を切ったときに NVS へ保存されません。これらの設定情報は、Configuration Client Model によって設定された場合にのみ保存できます。

1.17 プロビジョナーは、グループ化によってノードをどのように制御しますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ESP-BLE-MESH ネットワークでグループ制御を実装するには、一般にグループアドレスを使う方法と仮想アドレスを使う方法の 2 つがあります。ここでは、青いライトのデバイス 5 台と赤いライトのデバイス 5 台の、合計 10 台のデバイスがあるとします。

    - 方法 1: 青いライト 5 台が 1 つのグループアドレスを購読し、赤いライト 5 台が別のグループアドレスを購読します。異なるグループアドレスへメッセージを送ることで、プロビジョナーはグループ制御を実現できます。

    - 方法 2: 青いライト 5 台が 1 つの仮想アドレスを購読し、赤いライト 5 台が別の仮想アドレスを購読します。異なる仮想アドレスへメッセージを送ることで、プロビジョナーはグループ制御を実現できます。

1.18 プロビジョナーは、ノードを複数のサブネットへどのように追加しますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    プロビジョナーは、設定中に複数の NetKey をノードへ追加できます。同じ NetKey を共有するノードは、同じサブネットに属します。プロビジョナーは、異なる NetKey を使うことで、異なるサブネット上のノードと通信できます。

1.19 プロビジョナーは、メッシュネットワーク内のノードがオフラインかどうかをどのように知りますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ノードのオフラインは、通常、停電やその他の理由により、そのノードがメッシュネットワーク内の他のノードと適切に通信できない状態と定義されます。

    ESP-BLE-MESH ネットワークでは、ノードとノードの間に接続はありません。ノードはアドバタイジングチャネルを通じて互いに通信します。

    プロビジョナーがノードのオフラインを検出する方法の例を、次に示します。

    - ノードは、ハートビートメッセージをプロビジョナーへ定期的に送れます。一定期間ハートビートメッセージをプロビジョナーが受信できなかった場合、そのノードはオフラインとみなされます。

.. note::

    ハートビートメッセージは単一のパケット（11 バイト未満）になるように設計してください。そうすると、送受信がより効率的になります。

1.20 プロビジョナーがネットワークからノードを削除するとき、どのような操作を行う必要がありますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    通常、プロビジョナーがメッシュネットワークからノードを削除しようとするときの手順には、主に 3 つの段階があります。

    - まず、プロビジョナーは削除が必要なノードを「ブラックリスト」へ追加します。

    - 次に、プロビジョナーは :ref:`Key Refresh 手順 <ble-mesh-terminology-network-management>` を実行します。

    - 最後に、ノードはノードリセット手順を実行し、自身を未プロビジョニングデバイスへ切り替えます。

1.21 Key Refresh 手順において、プロビジョナーはノードが持つ NetKey をどのように更新しますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    - プロビジョナーは、:ref:`Configuration Client Model <ble-mesh-terminology-foundation-models>` の API :cpp:func:`esp_ble_mesh_config_client_set_state` を使い、パラメーター :cpp:type:`esp_ble_mesh_cfg_client_set_state_t` の :code:`net_key_update` を適切に設定することで、ノードの NetKey を更新します。

    - プロビジョナーは、:ref:`Configuration Client Model <ble-mesh-terminology-foundation-models>` の API :cpp:func:`esp_ble_mesh_config_client_set_state` を使い、パラメーター :cpp:type:`esp_ble_mesh_cfg_client_set_state_t` の :code:`app_key_update` を適切に設定することで、ノードの AppKey を更新します。

1.22 プロビジョナーは、メッシュネットワーク内のノードをどのように管理しますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ESP-BLE-MESH は、サンプルの中で :cpp:func:`esp_ble_mesh_store_node_info` など、基本的なノード管理に関連する複数の関数を実装しています。ESP-BLE-MESH は、ノードのローカル名を設定する API :cpp:func:`esp_ble_mesh_provisioner_set_node_name` と、ノードのローカル名を取得する API :cpp:func:`esp_ble_mesh_provisioner_get_node_name` も提供します。

1.23 プロビジョナーがノードのサーバーモデルを制御しようとするとき、何が必要ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    プロビジョナーは、ノードのサーバーモデルを制御する前に、対応するクライアントモデルを含まなければなりません。

    プロビジョナーは、自身のローカルな NetKey と AppKey を追加しなければなりません。

    - プロビジョナーは、API :cpp:func:`esp_ble_mesh_provisioner_add_local_net_key` を呼び出して NetKey を追加します。

    - プロビジョナーは、API :cpp:func:`esp_ble_mesh_provisioner_add_local_app_key` を呼び出して AppKey を追加します。

    プロビジョナーは、自身のクライアントモデルを設定しなければなりません。

    - プロビジョナーは、API :cpp:func:`esp_ble_mesh_provisioner_bind_app_key_to_local_model` を呼び出して、AppKey を自身のクライアントモデルへバインドします。

1.24 プロビジョナーは、ノードのサーバーモデルをどのように制御しますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ESP-BLE-MESH は、SIG が定義したすべてのクライアントモデルに対応しています。プロビジョナーは、これらのクライアントモデルを使ってノードのサーバーモデルを制御できます。クライアントモデルは 6 つの分類に分かれ、各分類には対応する関数があります。

    - Configuration Client Model

        - API :cpp:func:`esp_ble_mesh_config_client_get_state` を使うと、Configuration Server Model の :cpp:type:`esp_ble_mesh_cfg_client_get_state_t` の値を取得できます。
        - API :cpp:func:`esp_ble_mesh_config_client_set_state` を使うと、Configuration Server Model の :cpp:type:`esp_ble_mesh_cfg_client_set_state_t` の値を設定できます。

    - Health Client Model

        - API :cpp:func:`esp_ble_mesh_health_client_get_state` を使うと、Health Server Model の :cpp:type:`esp_ble_mesh_health_client_get_state_t` の値を取得できます。
        - API :cpp:func:`esp_ble_mesh_health_client_set_state` を使うと、Health Server Model の :cpp:type:`esp_ble_mesh_health_client_set_state_t` の値を設定できます。

    - Generic Client Models

        - API :cpp:func:`esp_ble_mesh_generic_client_get_state` を使うと、Generic Server Models の :cpp:type:`esp_ble_mesh_generic_client_get_state_t` の値を取得できます。
        - API :cpp:func:`esp_ble_mesh_generic_client_set_state` を使うと、Generic Server Models の :cpp:type:`esp_ble_mesh_generic_client_set_state_t` の値を設定できます。

    - Lighting Client Models

        - API :cpp:func:`esp_ble_mesh_light_client_get_state` を使うと、Lighting Server Models の :cpp:type:`esp_ble_mesh_light_client_get_state_t` の値を取得できます。
        - API :cpp:func:`esp_ble_mesh_light_client_set_state` を使うと、Lighting Server Models の :cpp:type:`esp_ble_mesh_light_client_set_state_t` の値を設定できます。

    - Sensor Client Models

        - API :cpp:func:`esp_ble_mesh_sensor_client_get_state` を使うと、Sensor Server Model の :cpp:type:`esp_ble_mesh_sensor_client_get_state_t` の値を取得できます。
        - API :cpp:func:`esp_ble_mesh_sensor_client_set_state` を使うと、Sensor Server Model の :cpp:type:`esp_ble_mesh_sensor_client_set_state_t` の値を設定できます。

    - Time and Scenes Client Models
        - API :cpp:func:`esp_ble_mesh_time_scene_client_get_state` を使うと、Time and Scenes Server Models の :cpp:type:`esp_ble_mesh_time_scene_client_get_state_t` の値を取得できます。
        - API :cpp:func:`esp_ble_mesh_time_scene_client_set_state` を使うと、Time and Scenes Server Models の :cpp:type:`esp_ble_mesh_time_scene_client_set_state_t` の値を設定できます。


.. _ble-mesh-faq-node-development:

2. ノードの開発
---------------

2.1 ノードには、どのような種類のモデルが含まれますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    - ESP-BLE-MESH では、ノードはいずれも一連のモデルで構成され、各モデルはノードの一部の機能を実装します。

    - モデルには、クライアントモデルとサーバーモデルの 2 種類があります。クライアントモデルは、サーバーモデルの状態を取得し、設定できます。

    - モデルは、SIG モデルとベンダーモデルにも分けられます。SIG モデルの動作はすべて公式に定義され、ベンダーモデルの動作は利用者が定義します。

2.2 各モデルに対応するメッセージの形式は固定ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    - opcode とペイロードからなるメッセージは、opcode によって区別されます。

    - モデルに対応するメッセージの種類と形式はどちらも固定です。つまり、モデル間で伝送されるメッセージは固定です。

2.3 ノードのモデルでメッセージを送るには、どの関数を使えますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    - クライアントモデルでは、API :cpp:func:`esp_ble_mesh_client_model_send_msg` を使ってメッセージを送れます。

    - サーバーモデルでは、API :cpp:func:`esp_ble_mesh_server_model_send_msg` を使ってメッセージを送れます。

    - パブリケーションでは、API :cpp:func:`esp_ble_mesh_model_publish` を呼び出してメッセージをパブリッシュします。

2.4 パケット損失なしにメッセージを伝送するには、どうしますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    利用者がパケット損失なしにメッセージを伝送したい場合は、Acknowledged メッセージが必要です。対応する応答を待つ既定の時間は、``CONFIG_BLE_MESH_CLIENT_MSG_TIMEOUT`` で設定されます。送信側がタイマーの期限まで応答を待つと、対応するタイムアウトイベントが発生します。

.. note::

    応答のタイムアウトは、API :cpp:func:`esp_ble_mesh_client_model_send_msg` で設定できます。パラメーター :code:`msg_timeout` を **0** に設定すると、既定値（4 秒）が適用されます。

2.5 Unacknowledged メッセージを送るには、どうしますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    クライアントモデルでは、API :cpp:func:`esp_ble_mesh_client_model_send_msg` のパラメーター :code:`need_rsp` を :code:`false` に設定して、Unacknowledged メッセージを送れます。

    サーバーモデルでは、API :cpp:func:`esp_ble_mesh_server_model_send_msg` で送られるメッセージは、常に Unacknowledged メッセージです。

2.6 モデルへサブスクリプションアドレスを追加するには、どうしますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    サブスクリプションアドレスは、Configuration Client Model を通じて追加できます。

2.7 モデルが送信するメッセージと、パブリッシュするメッセージの違いは何ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    API :cpp:func:`esp_ble_mesh_client_model_send_msg` または :cpp:func:`esp_ble_mesh_server_model_send_msg` を呼び出して送るメッセージは、Network Transmit の状態が決める期間にわたって送信されます。

    API :cpp:func:`esp_ble_mesh_model_publish` を呼び出してパブリッシュするメッセージは、Model Publication の状態に従ってパブリッシュされます。メッセージのパブリケーションは、一般に周期的か、決まった回数です。パブリケーションの周期と回数は Model Publication の状態によって制御され、Configuration Client Model を通じて設定できます。

2.8 セグメント化されていないメッセージを送るとき、何バイトを載せられますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    セグメント化されていないメッセージのペイロード長の合計（利用者が設定できる部分）は 11 オクテットです。したがって、メッセージの opcode が 2 オクテットであれば、メッセージは 9 オクテットの有効な情報を載せられます。ベンダーメッセージは opcode が 3 オクテットであるため、残りのペイロード長は 8 オクテットです。

2.9 ノードの :ref:`リレー <ble-mesh-terminology-Features>` 機能は、いつ有効にすべきですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    メッシュネットワーク内で検出されたノードが疎らなときは、すべてのノードのリレー機能を有効にできます。

    密なメッシュネットワークでは、いくつかのノードのリレー機能だけを有効にする選択もできます。

    メッシュネットワークの規模が不明な場合は、リレー機能を既定で有効にできます。

2.10 ノードの :ref:`プロキシ <ble-mesh-terminology-Features>` 機能は、いつ有効にすべきですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    未プロビジョニングデバイスをスマートフォンでプロビジョニングする想定であれば、プロキシ機能を有効にしてください。現在、ほぼすべてのスマートフォンは、アドバタイジングベアラで ESP-BLE-MESH のパケットを送ることに対応していないためです。未プロビジョニングデバイスのプロビジョニングに成功してプロキシノードになると、スマートフォンとは GATT ベアラで通信し、メッシュネットワーク内の他のノードとはアドバタイジングベアラで通信します。

2.11 プロキシフィルターは、どのように使いますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    プロキシフィルターは、プロキシクライアント（たとえばスマートフォン）とプロキシサーバー（たとえばノード）の間で交換される Network PDU の数を減らすために使います。プロキシフィルターにより、プロキシクライアントは、特定の宛先アドレスを持つメッシュメッセージだけをプロキシサーバーから受信するよう、明示的に要求できます。

2.12 メッセージは、いつリレーノードによって中継できますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    メッセージを中継する必要がある場合は、次の条件を満たす必要があります。

    - メッセージがメッシュネットワーク内にあります。

    - メッセージが、そのノードのユニキャストアドレス宛ではありません。

    - メッセージ内の TTL の値が 1 より大きいです。

2.13 メッセージが複数のセグメントに分割されている場合、他のリレーノードはセグメントの 1 つを受信した時点で中継すべきですか？それとも、メッセージを完全に受信するまで待つべきですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    リレーノードは、すべてのセグメントを受信するまで待つのではなく、セグメントの 1 つを受信した時点でそのセグメントを転送します。

2.14 :ref:`低消費電力 <ble-mesh-terminology-Features>` 機能を使って消費電力を下げる原理は何ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    - 受信のために無線がオンになっている間、デバイスはエネルギーを消費します。ノードの低消費電力機能を有効にすると、ほとんどの時間、無線はオフになります。

    - 低消費電力ノードとフレンドノードの連携も必要です。これにより、低消費電力ノードは常時受信しなくても、適切な頻度、またはより低い頻度でメッセージを受信できます。

    - 低消費電力ノード向けの新しいメッセージがあると、そのフレンドノードがメッセージを保存します。低消費電力ノードは、一定の間隔でフレンドノードをポーリングし、新しいメッセージがあるかを確認できます。

2.15 電源を切って再び入れたあと、ネットワーク上の通信を続けるにはどうしますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ``menuconfig`` で :code:`Store ESP-BLE-MESH Node configuration persistently` を有効にしてください。

2.16 ノードの自己テスト結果を送出するには、どうしますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ノードが Health Server Model を通じて、自己テストの結果を定期的にパブリッシュすることを推奨します。

2.17 ノード間で情報を伝送するには、どうしますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ノード間で情報を伝送する応用例の 1 つは、煙警報器が高い煙濃度を検出したときに、噴霧ノードが作動する場合です。実装には 2 つの方法があります。

    - 方法 1 では、噴霧ノードがグループアドレスを購読します。煙警報器が高い煙濃度を検出すると、噴霧ノードが購読しているグループアドレスを宛先アドレスとするメッセージをパブリッシュします。

    - 方法 2 では、プロビジョナーが噴霧ノードのユニキャストアドレスを煙警報器へ設定できます。高い煙濃度を検出すると、煙警報器は噴霧ノードのユニキャストアドレスを宛先アドレスとして、噴霧ノードへメッセージを送れます。

2.18 ノードの通信にゲートウェイは必須ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    - 状況 1: ノードがメッシュネットワークの内部だけで通信します。この状況では、ゲートウェイは不要です。ESP-BLE-MESH ネットワークはフラッディングネットワークであり、ネットワーク内のメッセージに固定の経路はなく、ノードは互いに自由に通信できます。

    - 状況 2: 帰宅前に一部のノードをオンにするなど、ノードを遠隔から制御したい場合は、ゲートウェイが必要です。

2.19 IV Update 手順は、いつ実行されますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ノードの下位層が、送信したメッセージのシーケンス番号が臨界値に達したことを検出すると、IV Update 手順が実行されます。

2.20 IV Update 手順は、どのように実行しますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ノードは、Secure Network Beacon を使って IV Update 手順を実行できます。


.. _ble-mesh-faq-ble-mesh-and-wi-fi-coexistence:

3. ESP-BLE-MESH と Wi-Fi の共存
-------------------------------

3.1 ESP-BLE-MESH と共存するとき、Wi-Fi はどのモードに対応しますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    現在、共存に対応しているのは Wi-Fi ステーションモードだけです。

3.2 Wi-Fi と ESP-BLE-MESH が共存するとき、Wi-Fi のスループットが非常に低いのはなぜですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    .. only:: esp32

        PSRAM を搭載していない `ESP32-DevKitC <https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-devkitc/index.html>`__ ボードは正常に動作しますが、PSRAM がないためスループットは低くなります。Bluetooth と Wi-Fi が共存する場合、PSRAM を搭載した ESP32-DevKitC のスループットは 1 Mbps を超える値で安定できます。

    PSRAM に対応するには、menuconfig のいくつかの設定を有効にする必要があります。

        - ``{IDF_TARGET_NAME}-specific`` > ``Support for external,SPI-connected RAM`` > ``Try to allocate memories of Wi-Fi and LWIP...``
        - ``Bluetooth`` > ``Bluedroid Enable`` > ``BT/BLE will first malloc the memory from the PSRAM``
        - ``Bluetooth`` > ``Bluedroid Enable`` > ``Use dynamic memory allocation in BT/BLE stack``
        - ``Bluetooth`` > ``Bluetooth controller`` > ``BLE full scan feature supported``
        - ``Wi-Fi`` > ``Software controls Wi-Fi/Bluetooth coexistence`` > ``Wi-Fi``


.. _ble-mesh-faq-fast-provisioning:

4. 高速プロビジョニング
-----------------------

4.1 高速プロビジョニングは、なぜ必要ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    通常、未プロビジョニングデバイスが数台であれば、利用者は 1 台ずつプロビジョニングできます。しかし、未プロビジョニングデバイスが多数（たとえば 100 台）になると、1 台ずつのプロビジョニングには膨大な時間がかかります。高速プロビジョニングを使うと、100 台の未プロビジョニングデバイスを約 50 秒でプロビジョニングできます。

4.2 高速プロビジョニング中に EspBleMesh アプリが長く待つのは、なぜですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    アプリが 1 台のプロキシノードをプロビジョニングしたあと、高速プロビジョニングの間はそのアプリから切断され、すべてのノードのプロビジョニングが終わるとアプリへ再接続します。

4.3 アプリに表示されるノードアドレスの数が、既存のノードアドレスの数より多いのはなぜですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    高速プロビジョニングの処理が終わるたび、次の処理を始める前に、アプリ内のノードアドレスを消去する必要があります。そうしないと、ノードアドレスの数が正しくなくなります。

4.4 EspBleMesh アプリに入力した **count** の値は、何に使いますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    **count** の値は、アプリがプロビジョニングしたプロキシノードへ渡され、Proxy のアドバタイズをいつ前倒しで開始するかを決めるために使います。

4.5 :example:`fast_prov_server <bluetooth/esp_ble_mesh/fast_provisioning/fast_prov_server>` サンプルを実行しているノードの Configuration Client Model は、いつ動作を開始しますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    Temporary Provisioner の機能が有効になると、Configuration Client Model は動作を開始します。

4.6 Temporary Provisioner の機能は、常に有効のままですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ノードがライトをオン／オフするためのメッセージを受信すると、すべてのノードは Temporary Provisioner の機能を無効にし、ノードになります。


.. _ble-mesh-faq-log-help:

5. ログのヘルプ
---------------

ESP-BLE-MESH スタックの末尾にエラーや警告が表示されたとき、その意味を確認できます。

5.1 警告 ``ran out of retransmit attempts`` の意味は何ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ノードがセグメント化されたメッセージを送信したとき、何らかの理由で受信側が完全なメッセージを受信しないことがあります。その場合、ノードはメッセージを再送します。再送回数が現在の上限である 4 に達すると、この警告が表示されます。

5.2 警告 ``Duplicate found in Network Message Cache`` の意味は何ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ノードはメッセージを受信すると、ネットワークキャッシュに保存されているメッセージと比較します。キャッシュ内に同じものが見つかった場合、つまり以前に受信済みである場合、そのメッセージは破棄されます。

5.3 警告 ``Incomplete timer expired`` の意味は何ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ノードが一定期間（たとえば 10 秒）の間に、セグメント化されたメッセージのすべてのセグメントを受信しないと、Incomplete タイマーが期限切れになり、この警告が表示されます。

5.4 警告 ``No matching TX context for ack`` の意味は何ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ノードがセグメントの ack を受信し、その ack に関連する、自身が送信したセグメント化メッセージが見つからないと、この警告が表示されます。

5.5 警告 ``No free slots for new incoming segmented messages`` の意味は何ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ノードに新しいセグメント化メッセージを受信する空きがないと、この警告が表示されます。利用者は、``CONFIG_BLE_MESH_RX_SEG_MSG_COUNT`` の設定によって空きを増やせます。

5.6 エラー ``Model not bound to Appkey 0x0000`` の意味は何ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ノードがモデルを使ってメッセージを送り、そのモデルが AppKey Index 0x0000 の AppKey にバインドされていないと、このエラーが表示されます。

5.7 エラー ``Busy sending message to DST xxxx`` の意味は何ですか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    このエラーは、ノードのクライアントモデルが対象ノードへメッセージを送信済みで、現在応答を待っていることを意味します。同じユニキャストアドレスを持つ同じノードへ、利用者はメッセージを送れません。対応する応答を受信するか、タイマーが期限切れになったあと、別のメッセージを送れます。


.. _ble-mesh-faq-example-help:

6. サンプルのヘルプ
-------------------

6.1 ESP-BLE-MESH のコールバック関数は、どのように分類されますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    - API :cpp:func:`esp_ble_mesh_register_prov_callback` は、プロビジョニングとネットワーキングに関連するイベントを処理するコールバック関数を登録するために使います。
    - API :cpp:func:`esp_ble_mesh_register_config_client_callback` は、Configuration Client Model に関連するイベントを処理するコールバック関数を登録するために使います。
    - API :cpp:func:`esp_ble_mesh_register_config_server_callback` は、Configuration Server Model に関連するイベントを処理するコールバック関数を登録するために使います。
    - API :cpp:func:`esp_ble_mesh_register_health_client_callback` は、Health Client Model に関連するイベントを処理するコールバック関数を登録するために使います。
    - API :cpp:func:`esp_ble_mesh_register_health_server_callback` は、Health Server Model に関連するイベントを処理するコールバック関数を登録するために使います。
    - API :cpp:func:`esp_ble_mesh_register_generic_client_callback` は、Generic Client Models に関連するイベントを処理するコールバック関数を登録するために使います。
    - API :cpp:func:`esp_ble_mesh_register_light_client_callback` は、Lighting Client Models に関連するイベントを処理するコールバック関数を登録するために使います。
    - API :cpp:func:`esp_ble_mesh_register_sensor_client_callback` は、Sensor Client Model に関連するイベントを処理するコールバック関数を登録するために使います。
    - API :cpp:func:`esp_ble_mesh_register_time_scene_client_callback` は、Time and Scenes Client Models に関連するイベントを処理するコールバック関数を登録するために使います。
    - API :cpp:func:`esp_ble_mesh_register_custom_model_callback` は、ベンダーモデルと未実装のサーバーモデルに関連するイベントを処理するコールバック関数を登録するために使います。


.. _ble-mesh-faq-others:

7. その他
---------

7.1 メッセージコンテキストを出力するには、どうしますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    サンプルは :cpp:func:`ESP_LOG_BUFFER_HEX` を使ってメッセージコンテキストを出力し、ESP-BLE-MESH プロトコルスタックは :cpp:func:`bt_hex` を使います。

7.2 {IDF_TARGET_NAME} を再起動するには、どの API を使えますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    API :cpp:func:`esp_restart` です。

7.3 タスクのスタックの残り容量を監視するには、どうしますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    API :cpp:func:`vTaskList` を使うと、タスクスタックの残り容量を定期的に出力できます。

7.4 Menuconfig の出力レベルを変えずに、ログレベルを変えるにはどうしますか？
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    API :cpp:func:`esp_log_level_set` を使うと、menuconfig で変更する代わりに、ログの出力レベルを変更できます。
