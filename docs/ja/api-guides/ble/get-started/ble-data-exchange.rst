データ交換
==========

:link_to_translation:`en:[English]`

このドキュメントは、Bluetooth Low Energy （Bluetooth LE）の入門（Getting Started）シリーズの 4 番目のチュートリアルです。Bluetooth LE の接続におけるデータ交換の手順を短く概観します。そのあと、NimBLE ホスト層スタックに基づく :example:`NimBLE_GATT_Server <bluetooth/ble_get_started/nimble/NimBLE_GATT_Server>` サンプルを使い、GATT サーバーのコード実装を紹介します。


学習目標
--------

- キャラクタリスティックデータとサービスのデータ構造の詳細を理解します
- GATT における各種のデータアクセス操作を学びます
- :example:`NimBLE_GATT_Server <bluetooth/ble_get_started/nimble/NimBLE_GATT_Server>` サンプルのコード構成を学びます


GATT のキャラクタリスティックデータとサービス
---------------------------------------------

GATT サービスは、Bluetooth LE の接続において 2 つのデバイスがデータを交換するための基盤であり、最小のデータ単位は属性です。:ref:`データの表現と交換 <gatt_att_introduction>` の節では、ATT 層の属性と、GATT 層のキャラクタリスティックデータ、サービス、仕様を短く紹介しました。以下では、属性に基づくデータ構造の詳細を説明します。


属性
^^^^

属性は、次の 4 つの部分から構成されます。

.. list-table::
    :align: center
    :widths: 10 30 60
    :header-rows: 1

    *   -   番号
        -   名前
        -   説明
    *   -   1
        -   ハンドル
        -   :ref:`属性テーブル <attribute_table>` における属性のインデックスを表す、16 ビットの符号なし整数
    *   -   2
        -   タイプ
        -   ATT の属性は、種類を区別するために UUID （Universally Unique Identifier）を使います
    *   -   3
        -   アクセス許可
        -   暗号化や認可が必要か、読み取り可能か、書き込み可能かを示します
    *   -   4
        -   値
        -   実際のユーザーデータ、または別の属性のメタデータ

Bluetooth LE の UUID には、次の 2 種類があります。

1. SIG が定義する 16 ビット UUID
2. 製造者がカスタマイズする 128 ビット UUID

よく使われるキャラクタリスティックとサービスの UUID は、SIG の `Assigned Numbers <https://www.bluetooth.com/specifications/assigned-numbers/>`_ 標準文書で提供されています。例は次のとおりです。

.. list-table::
    :align: center
    :widths: 20 60 20
    :header-rows: 1

    *   -   分類
        -   タイプ名
        -   UUID
    *   -   サービス
        -   Blood Pressure Service
        -   `0x1810`
    *   -   サービス
        -   Common Audio Service
        -   `0x1853`
    *   -   キャラクタリスティックデータ
        -   Age
        -   `0x2A80`
    *   -   キャラクタリスティックデータ
        -   Appearance
        -   `0x2A01`

実際には、これらのサービスとキャラクタリスティックデータの定義も SIG が提供しています。たとえば Heart Rate Measurement の値には、フラグフィールドと心拍数の測定フィールドを含める必要があり、消費エネルギー、RR 間隔、送信間隔などのフィールドを含めることもあります。したがって、SIG のこれらの定義により、異なる製造者の Bluetooth LE デバイスが互いのサービスやキャラクタリスティックデータを認識でき、製造者を越えた通信が可能になります。

製造者がカスタマイズした 128 ビット UUID は、独自のサービスやデータキャラクタリスティックに使います。このサンプルの LED キャラクタリスティックの UUID は `0x00001525-1212-EFDE-1523-785FEABCD123` です。


キャラクタリスティックデータ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. _characteristic_attributes:

キャラクタリスティックデータの項目は、通常、次の属性から構成されます。

.. list-table::
    :align: center
    :widths: 10 30 30 30
    :header-rows: 1

    *   -   番号
        -   種類
        -   機能
        -   備考
    *   -   1
        -   キャラクタリスティック宣言
        -   キャラクタリスティック値のプロパティ、ハンドル、UUID の情報を含みます
        -   UUID は 0x2803 で、読み取り専用です
    *   -   2
        -   キャラクタリスティック値
        -   ユーザーデータ
        -   UUID がキャラクタリスティックの種類を識別します
    *   -   3
        -   キャラクタリスティックディスクリプタ
        -   キャラクタリスティックデータへの追加の説明
        -   任意の属性です


キャラクタリスティック宣言とキャラクタリスティック値の関係
##########################################################

Heart Rate Measurement を例に、キャラクタリスティック宣言とキャラクタリスティック値の関係を次に示します。

下の表は属性テーブルで、Heart Rate Measurement キャラクタリスティックの 2 つの属性を含みます。まず、ハンドル 0 の属性を見ます。UUID は `0x2803`、アクセス許可は読み取り専用なので、これはキャラクタリスティック宣言属性です。属性値では、読み書きのプロパティが読み取り専用で、ハンドルは 1 を指しています。これは、ハンドル 1 の属性がこのキャラクタリスティックの値属性であることを示します。UUID は `0x2A37` なので、このキャラクタリスティックの種類は Heart Rate Measurement です。

次に、ハンドル 1 の属性を見ます。UUID は `0x2A37`、アクセス許可も読み取り専用で、キャラクタリスティック宣言属性の値と直接対応しています。この属性の値はフラグビットと測定値からなり、Heart Rate Measurement のキャラクタリスティックデータに関する SIG の仕様に合っています。

.. list-table::
    :align: center
    :widths: 12 16 18 28 26
    :header-rows: 1

    *   -   ハンドル
        -   UUID
        -   アクセス許可
        -   値
        -   属性の種類
    *   -   0
        -   `0x2803`
        -   読み取り専用
        -   | プロパティ = 読み取り専用
            | ハンドル = 1
            | UUID = `0x2A37`
        -   キャラクタリスティック宣言
    *   -   1
        -   `0x2A37`
        -   読み取り専用
        -   | フラグ
            | 測定値
        -   キャラクタリスティック値


キャラクタリスティックディスクリプタ
####################################

キャラクタリスティックディスクリプタは、キャラクタリスティックデータについての補足情報を提供します。最も一般的なものは、Client Characteristic Configuration Descriptor （CCCD）です。キャラクタリスティックがサーバー起点の :ref:`データ操作 <gatt_data_operation>` （通知またはインディケーション）に対応する場合は、CCCD で関連情報を記述する必要があります。これは読み書き可能な属性で、GATT クライアントがサーバーに対して、通知またはインディケーションを有効にするかどうかを伝えます。この値への書き込みは、サブスクライブまたはサブスクライブ解除とも呼ばれます。

CCCD の UUID は `0x2902` で、属性値に含まれる情報は 2 ビットだけです。最初のビットは通知が有効かどうかを示し、2 番目のビットはインディケーションが有効かどうかを示します。CCCD を属性テーブルに追加し、Heart Rate Measurement のキャラクタリスティックデータにインディケーションのアクセス許可を与えると、属性テーブルにおける Heart Rate Measurement のキャラクタリスティックデータの完全な形は、次のようになります。

.. list-table::
    :align: center
    :widths: 12 16 18 30 24
    :header-rows: 1

    *   -   ハンドル
        -   UUID
        -   アクセス許可
        -   値
        -   属性の種類
    *   -   0
        -   `0x2803`
        -   読み取り専用
        -   | プロパティ = 読み取り／インディケーション
            | ハンドル = 1
            | UUID = `0x2A37`
        -   キャラクタリスティック宣言
    *   -   1
        -   `0x2A37`
        -   読み取り／インディケーション
        -   | フラグ
            | 測定値
        -   キャラクタリスティック値
    *   -   2
        -   `0x2902`
        -   読み取り／書き込み
        -   | 通知の状態
            | インディケーションの状態
        -   キャラクタリスティックディスクリプタ


サービス
^^^^^^^^

サービスのデータ構造は、大きく次の 2 つの部分に分けられます。

.. list-table::
    :align: center
    :widths: 20 80
    :header-rows: 1

    *   -   番号
        -   名前
    *   -   1
        -   サービス宣言属性
    *   -   2
        -   キャラクタリスティック定義属性

:ref:`キャラクタリスティックデータ <characteristic_attributes>` で挙げた 3 種類のキャラクタリスティックデータ属性は、キャラクタリスティック定義属性に属します。本質的に、サービスのデータ構造は、いくつかのキャラクタリスティックデータ属性に、サービス宣言属性を加えたものです。

サービス宣言属性の UUID は 0x2800 で、読み取り専用です。値には、サービスの種類を識別する UUID が入ります。たとえば Heart Rate Service の UUID は `0x180D` なので、そのサービス宣言属性は次のように表せます。

.. list-table::
    :align: center
    :widths: 10 20 20 20 30
    :header-rows: 1

    *   -   ハンドル
        -   UUID
        -   アクセス許可
        -   値
        -   属性の種類
    *   -   0
        -   `0x2800`
        -   読み取り専用
        -   `0x180D`
        -   サービス宣言


属性の例
^^^^^^^^

.. _attribute_table:

次に示すのは、GATT サーバーで取り得る属性テーブルの例で、:example:`NimBLE_GATT_Server <bluetooth/ble_get_started/nimble/NimBLE_GATT_Server>` を使って説明します。サンプルには Heart Rate Service と Automation IO Service の 2 つのサービスがあります。前者は Heart Rate Measurement キャラクタリスティックを含み、後者は LED キャラクタリスティックを含みます。GATT サーバーの完全な属性テーブルは、次のとおりです。

.. list-table::
    :align: center
    :widths: 10 36 18 22 14
    :header-rows: 1

    *   -   ハンドル
        -   UUID
        -   アクセス許可
        -   値
        -   属性の種類
    *   -   0
        -   `0x2800`
        -   読み取り専用
        -   UUID = `0x180D`
        -   サービス宣言
    *   -   1
        -   `0x2803`
        -   読み取り専用
        -   | プロパティ = 読み取り／インディケーション
            | ハンドル = 2
            | UUID = `0x2A37`
        -   キャラクタリスティック宣言
    *   -   2
        -   `0x2A37`
        -   読み取り／インディケーション
        -   | フラグ
            | 測定値
        -   キャラクタリスティック値
    *   -   3
        -   `0x2902`
        -   読み取り／書き込み
        -   | 通知の状態
            | インディケーションの状態
        -   キャラクタリスティックディスクリプタ
    *   -   4
        -   `0x2800`
        -   読み取り専用
        -   UUID = `0x1815`
        -   サービス宣言
    *   -   5
        -   `0x2803`
        -   読み取り専用
        -   | プロパティ = 書き込み専用
            | ハンドル = 6
            | UUID = `0x00001525-1212-EFDE-1523-785FEABCD123`
        -   キャラクタリスティック宣言
    *   -   6
        -   `0x00001525-1212-EFDE-1523-785FEABCD123`
        -   書き込み専用
        -   LED の状態
        -   キャラクタリスティック値

GATT クライアントが GATT サーバーと初めて通信するとき、サーバーの属性テーブルからメタデータを取得し、利用できるサービスとキャラクタリスティックを発見します。この処理を *サービスディスカバリ* （Service Discovery）と呼びます。


GATT のデータ操作
-----------------

.. _gatt_data_operation:

データ操作とは、GATT サーバー上のキャラクタリスティックデータへアクセスする操作のことで、主に次の 2 種類に分類できます。

1. クライアントが開始する操作
2. サーバーが開始する操作


クライアントが開始する操作
^^^^^^^^^^^^^^^^^^^^^^^^^^

クライアントが開始する操作には、次の 3 種類があります。

- **読み取り** （Read）
    - GATT サーバーから、特定のキャラクタリスティックの現在の値を取得する、直接的な操作です。
- **書き込み** （Write）
    - 標準の書き込み操作では、クライアントの書き込み要求とデータを受信したときに、GATT サーバーからの確認が必要です。
- **応答なし書き込み** （Write without response）
    - サーバーの確認応答を必要としない、もう 1 つの書き込み操作です。


サーバーが開始する操作
^^^^^^^^^^^^^^^^^^^^^^

サーバーが開始する操作は、次の 2 種類に分かれます。

- **通知** （Notify）
    - GATT サーバーがクライアントへ能動的にデータを送り、確認応答を必要としません。
- **インディケーション** （Indicate）
    - 通知と似ていますが、クライアントからの確認が必要です。そのため、インディケーションは通知より遅くなります。

通知もインディケーションもサーバーが開始しますが、これらの操作の前提は、クライアントが通知またはインディケーションを有効にしていることです。したがって、GATT のデータ交換は、本質的にはクライアントのデータ要求から始まります。


実習
----

GATT のデータ交換に関する知識を押さえたところで、:example:`NimBLE_GATT_Server <bluetooth/ble_get_started/nimble/NimBLE_GATT_Server>` のサンプルコードと組み合わせ、NimBLE プロトコルスタックを使って簡単な GATT サーバーを作り、知識を実践しましょう。


前提条件
^^^^^^^^

1. {IDF_TARGET_NAME} 開発ボード
2. ESP-IDF の開発環境
3. スマートフォンにインストールした nRF Connect for Mobile アプリケーション

ESP-IDF の開発環境のセットアップが完了していない場合は、:doc:`はじめに <../../../get-started/index>` を参照してください。


実際に試してみましょう
^^^^^^^^^^^^^^^^^^^^^^

:ref:`Bluetooth LE の導入：実際に試してみましょう <nimble_gatt_server_practice>` を参照してください。


コードの説明
------------


プロジェクト構成の概要
^^^^^^^^^^^^^^^^^^^^^^

:example:`NimBLE_GATT_Server <bluetooth/ble_get_started/nimble/NimBLE_GATT_Server>` のルートディレクトリ構成は、:ref:`NimBLE_Connection <nimble_connection_project_structure>` と同じです。さらに、`main` フォルダには、GATT サービスと、シミュレートした心拍数の生成に関するソースコードが含まれます。


プログラムの動作の概要
^^^^^^^^^^^^^^^^^^^^^^

このサンプルのプログラムの動作は、おおむね :ref:`NimBLE_Connection <nimble_connection_project_structure>` と一致しています。違いとして、このサンプルでは GATT サービスを追加し、対応するコールバック関数で GATT キャラクタリスティックデータへのアクセスを処理します。


エントリ関数
^^^^^^^^^^^^

.. _nimble_gatt_server_entry_point:

:ref:`NimBLE_Connection <nimble_connection_entry_point>` を基に、`gatt_svc_init` 関数を呼び出して GATT サービスを初期化する処理が追加されています。また、NimBLE のスレッドに加え、新しい `heart_rate_task` スレッドが導入されています。このスレッドは、シミュレートした心拍数の測定データをランダムに生成し、インディケーションを処理します。関連するコードは次のとおりです。

.. code-block:: C

    static void heart_rate_task(void *param) {
        /* Task entry log */
        ESP_LOGI(TAG, "heart rate task has been started!");

        /* Loop forever */
        while (1) {
            /* Update heart rate value every 1 second */
            update_heart_rate();
            ESP_LOGI(TAG, "heart rate updated to %d", get_heart_rate());

            /* Send heart rate indication if enabled */
            send_heart_rate_indication();

            /* Sleep */
            vTaskDelay(HEART_RATE_TASK_PERIOD);
        }

        /* Clean up at exit */
        vTaskDelete(NULL);
    }

    void app_main(void) {
        ...

        xTaskCreate(heart_rate_task, "Heart Rate", 4*1024, NULL, 5, NULL);
        return;
    }

`heart_rate_task` スレッドは 1 Hz で動作します。`HEART_RATE_TASK_PERIOD` が 1000 ms と定義されているためです。実行のたびに、スレッドは `update_heart_rate` 関数を呼び出して新しい心拍数の測定値をランダムに生成し、その後 `send_heart_rate_indication` を呼び出してインディケーションを処理します。


GATT サービスの初期化
^^^^^^^^^^^^^^^^^^^^^

`gatt_svc.c` ファイルには、次のような GATT サービスの初期化関数があります。

.. code-block:: C

    int gatt_svc_init(void) {
        /* Local variables */
        int rc;

        /* 1. GATT service initialization */
        ble_svc_gatt_init();

        /* 2. Update GATT services counter */
        rc = ble_gatts_count_cfg(gatt_svr_svcs);
        if (rc != 0) {
            return rc;
        }

        /* 3. Add GATT services */
        rc = ble_gatts_add_svcs(gatt_svr_svcs);
        if (rc != 0) {
            return rc;
        }

        return 0;
    }

この関数は、まず `ble_svc_gatt_init` API を呼び出して GATT Service を初期化します。ここで注意が必要なのは、この GATT Service が UUID `0x1801` を持つ特別なサービスである点です。GATT サーバーは、サービスが変化したとき（GATT サービスが追加または削除されたとき）に、このサービスを使ってクライアントへ通知します。その場合、クライアントはサービス情報を更新するため、サービスディスカバリの処理を再実行します。

次に、この関数は `ble_gatts_count_cfg` と `ble_gatts_add_svcs` の API を呼び出し、`gatt_svr_svcs` サービス表で定義されたサービスとキャラクタリスティックデータを GATT サーバーへ追加します。


GATT サービス表
^^^^^^^^^^^^^^^

`gatt_svr_svcs` サービス表は、このサンプルにおける重要なデータ構造で、使用するすべてのサービスとキャラクタリスティックデータを定義します。関連するコードは次のとおりです。

.. code-block:: C

    /* Heart rate service */
    static const ble_uuid16_t heart_rate_svc_uuid = BLE_UUID16_INIT(0x180D);

    ...

    static uint16_t heart_rate_chr_val_handle;
    static const ble_uuid16_t heart_rate_chr_uuid = BLE_UUID16_INIT(0x2A37);

    static uint16_t heart_rate_chr_conn_handle = 0;

    ...

    /* Automation IO service */
    static const ble_uuid16_t auto_io_svc_uuid = BLE_UUID16_INIT(0x1815);
    static uint16_t led_chr_val_handle;
    static const ble_uuid128_t led_chr_uuid =
        BLE_UUID128_INIT(0x23, 0xd1, 0xbc, 0xea, 0x5f, 0x78, 0x23, 0x15, 0xde, 0xef,
                        0x12, 0x12, 0x25, 0x15, 0x00, 0x00);

    /* GATT services table */
    static const struct ble_gatt_svc_def gatt_svr_svcs[] = {
        /* Heart rate service */
        {.type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = &heart_rate_svc_uuid.u,
        .characteristics =
            (struct ble_gatt_chr_def[]){
                {/* Heart rate characteristic */
                .uuid = &heart_rate_chr_uuid.u,
                .access_cb = heart_rate_chr_access,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_INDICATE,
                .val_handle = &heart_rate_chr_val_handle},
                {
                    0, /* No more characteristics in this service. */
                }}},

        /* Automation IO service */
        {
            .type = BLE_GATT_SVC_TYPE_PRIMARY,
            .uuid = &auto_io_svc_uuid.u,
            .characteristics =
                (struct ble_gatt_chr_def[]){/* LED characteristic */
                                            {.uuid = &led_chr_uuid.u,
                                            .access_cb = led_chr_access,
                                            .flags = BLE_GATT_CHR_F_WRITE,
                                            .val_handle = &led_chr_val_handle},
                                            {0}},
        },

        {
            0, /* No more services. */
        },
    };

NimBLE プロトコルスタックが提供するマクロ `BLE_UUID16_INIT` と `BLE_UUID128_INIT` を使うと、16 ビットと 128 ビットの UUID を生データから `ble_uuid16_t` 型と `ble_uuid128_t` 型の変数へ、簡単に変換できます。

`gatt_svr_svcs` は、`ble_gatt_svc_def` 型の構造体の配列です。`ble_gatt_svc_def` 構造体はサービスを定義し、主要なフィールドは `type`、`uuid`、`characteristics` です。`type` フィールドは、サービスがプライマリかセカンダリかを示します。このサンプルのサービスはすべてプライマリです。`uuid` フィールドは、サービスの UUID を表します。`characteristics` フィールドは `ble_gatt_chr_def` 構造体の配列で、そのサービスに関連するキャラクタリスティックを格納します。

`ble_gatt_chr_def` 構造体はキャラクタリスティックを定義し、主要なフィールドは `uuid`、`access_cb`、`flags`、`val_handle` です。`uuid` フィールドはキャラクタリスティックの UUID です。`access_cb` フィールドは、そのキャラクタリスティックのアクセスコールバック関数を指します。`flags` フィールドは、キャラクタリスティックデータのアクセス許可を示します。`val_handle` フィールドは、キャラクタリスティック値の変数ハンドルのアドレスを指します。

キャラクタリスティックに `BLE_GATT_CHR_F_INDICATE` フラグを設定すると、NimBLE プロトコルスタックが CCCD を自動的に追加するため、ディスクリプタを手動で追加する必要はありません。

変数名から、`gatt_svr_svcs` が :ref:`属性テーブル <attribute_table>` にあるプロパティ定義をすべて実装していることが分かります。さらに、Heart Rate Measurement キャラクタリスティックへのアクセスは `heart_rate_chr_access` コールバック関数で管理し、LED キャラクタリスティックへのアクセスは `led_chr_access` コールバック関数で管理します。


キャラクタリスティックデータへのアクセス管理
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^


LED のアクセス管理
##################

LED キャラクタリスティックデータへのアクセスは、`led_chr_access` コールバック関数で管理します。関連するコードは次のとおりです。

.. code-block:: C

    static int led_chr_access(uint16_t conn_handle, uint16_t attr_handle,
                            struct ble_gatt_access_ctxt *ctxt, void *arg) {
        /* Local variables */
        int rc;

        /* Handle access events */
        /* Note: LED characteristic is write only */
        switch (ctxt->op) {

        /* Write characteristic event */
        case BLE_GATT_ACCESS_OP_WRITE_CHR:
            /* Verify connection handle */
            if (conn_handle != BLE_HS_CONN_HANDLE_NONE) {
                ESP_LOGI(TAG, "characteristic write; conn_handle=%d attr_handle=%d",
                        conn_handle, attr_handle);
            } else {
                ESP_LOGI(TAG,
                        "characteristic write by nimble stack; attr_handle=%d",
                        attr_handle);
            }

            /* Verify attribute handle */
            if (attr_handle == led_chr_val_handle) {
                /* Verify access buffer length */
                if (ctxt->om->om_len == 1) {
                    /* Turn the LED on or off according to the operation bit */
                    if (ctxt->om->om_data[0]) {
                        led_on();
                        ESP_LOGI(TAG, "led turned on!");
                    } else {
                        led_off();
                        ESP_LOGI(TAG, "led turned off!");
                    }
                } else {
                    goto error;
                }
                return rc;
            }
            goto error;

        /* Unknown event */
        default:
            goto error;
        }

    error:
        ESP_LOGE(TAG,
                "unexpected access operation to led characteristic, opcode: %d",
                ctxt->op);
        return BLE_ATT_ERR_UNLIKELY;
    }

GATT クライアントが LED キャラクタリスティックデータへのアクセスを開始すると、NimBLE プロトコルスタックは `led_chr_access` コールバック関数を呼び出し、ハンドル情報とアクセスコンテキストを渡します。`ble_gatt_access_ctxt` の `op` フィールドは、異なるアクセスイベントを識別するために使います。LED は書き込み専用のキャラクタリスティックなので、`BLE_GATT_ACCESS_OP_WRITE_CHR` イベントだけを処理します。

この処理分岐では、まず属性ハンドルを検証し、クライアントが LED キャラクタリスティックへアクセスしていることを確認します。次に、`ble_gatt_access_ctxt` の `om` フィールドに基づいて、アクセスデータの長さを確認します。最後に、`om_data` のデータが 1 と等しいかどうかで、LED を点灯または消灯します。

それ以外のアクセスイベントが起きた場合は想定外とみなし、エラー分岐へ進んで戻ります。


心拍数測定の読み取りアクセス管理
################################

心拍数測定は、読み取り可能でインディケーションも可能なキャラクタリスティックです。クライアントが開始する心拍数測定値の読み取りアクセスは、`heart_rate_chr_access` コールバック関数で管理します。関連するコードは次のとおりです。

.. code-block:: C

    static int heart_rate_chr_access(uint16_t conn_handle, uint16_t attr_handle,
                                    struct ble_gatt_access_ctxt *ctxt, void *arg) {
        /* Local variables */
        int rc;

        /* Handle access events */
        /* Note: Heart rate characteristic is read only */
        switch (ctxt->op) {

        /* Read characteristic event */
        case BLE_GATT_ACCESS_OP_READ_CHR:
            /* Verify connection handle */
            if (conn_handle != BLE_HS_CONN_HANDLE_NONE) {
                ESP_LOGI(TAG, "characteristic read; conn_handle=%d attr_handle=%d",
                        conn_handle, attr_handle);
            } else {
                ESP_LOGI(TAG, "characteristic read by nimble stack; attr_handle=%d",
                        attr_handle);
            }

            /* Verify attribute handle */
            if (attr_handle == heart_rate_chr_val_handle) {
                /* Update access buffer value */
                heart_rate_chr_val[1] = get_heart_rate();
                rc = os_mbuf_append(ctxt->om, &heart_rate_chr_val,
                                    sizeof(heart_rate_chr_val));
                return rc == 0 ? 0 : BLE_ATT_ERR_INSUFFICIENT_RES;
            }
            goto error;

        /* Unknown event */
        default:
            goto error;
        }

    error:
        ESP_LOGE(
            TAG,
            "unexpected access operation to heart rate characteristic, opcode: %d",
            ctxt->op);
        return BLE_ATT_ERR_UNLIKELY;
    }

LED のアクセス管理と同様に、`ble_gatt_access_ctxt` アクセスコンテキストの `op` フィールドを使ってアクセスイベントを判定し、`BLE_GATT_ACCESS_OP_READ_CHR` イベントを処理します。

この処理分岐では、まず属性ハンドルを検証し、クライアントが心拍数測定の属性へアクセスしていることを確認します。次に `get_heart_rate` 関数を呼び出して最新の心拍数測定値を取得し、`heart_rate_chr_val` 配列の測定値の領域へ格納します。最後に、`heart_rate_chr_val` のデータを `ble_gatt_access_ctxt` アクセスコンテキストの `om` フィールドへコピーします。現在のコールバック関数が終わったあと、NimBLE プロトコルスタックはこのフィールドのデータをクライアントへ送るため、Heart Rate Measurement キャラクタリスティック値の読み取りアクセスが実現します。


心拍数測定のインディケーション
##############################

クライアントが心拍数測定のインディケーションを有効にすると、処理の流れは少し複雑になります。まず、心拍数測定のインディケーションの有効化または無効化は、GAP 層におけるサブスクライブまたはサブスクライブ解除のイベントです。そのため、`gap_event_handler` コールバック関数に、サブスクライブイベントの処理分岐を追加する必要があります。次のとおりです。

.. code-block:: C

    static int gap_event_handler(struct ble_gap_event *event, void *arg) {
        ...

        /* Subscribe event */
        case BLE_GAP_EVENT_SUBSCRIBE:
            /* Print subscription info to log */
            ESP_LOGI(TAG,
                    "subscribe event; conn_handle=%d attr_handle=%d "
                    "reason=%d prevn=%d curn=%d previ=%d curi=%d",
                    event->subscribe.conn_handle, event->subscribe.attr_handle,
                    event->subscribe.reason, event->subscribe.prev_notify,
                    event->subscribe.cur_notify, event->subscribe.prev_indicate,
                    event->subscribe.cur_indicate);

            /* GATT subscribe event callback */
            gatt_svr_subscribe_cb(event);
            return rc;
    }

サブスクライブイベントは `BLE_GAP_EVENT_SUBSCRIBE` で表されます。この処理分岐では、サブスクライブイベントを直接は処理せず、`gatt_svr_subscribe_cb` コールバック関数を呼び出して処理します。これは、ソフトウェアの階層的な設計思想を反映しています。サブスクライブイベントは、キャラクタリスティックデータを送る GATT サーバーの振る舞いに影響し、GAP 層とは直接関係しないため、GATT 層へ渡して処理するべきだからです。

次に、`gatt_svr_subscribe_cb` コールバック関数で行う処理を見ます。

.. code-block:: C

    void gatt_svr_subscribe_cb(struct ble_gap_event *event) {
        /* Check connection handle */
        if (event->subscribe.conn_handle != BLE_HS_CONN_HANDLE_NONE) {
            ESP_LOGI(TAG, "subscribe event; conn_handle=%d attr_handle=%d",
                    event->subscribe.conn_handle, event->subscribe.attr_handle);
        } else {
            ESP_LOGI(TAG, "subscribe by nimble stack; attr_handle=%d",
                    event->subscribe.attr_handle);
        }

        /* Check attribute handle */
        if (event->subscribe.attr_handle == heart_rate_chr_val_handle) {
            /* Update heart rate subscription status */
            heart_rate_chr_conn_handle = event->subscribe.conn_handle;
            heart_rate_chr_conn_handle_inited = true;
            heart_rate_ind_status = event->subscribe.cur_indicate;
        }
    }

このサンプルでのコールバック処理はとても単純です。サブスクライブイベントの属性ハンドルが、心拍数測定の属性ハンドルに対応するかを確認します。対応する場合は、該当する接続ハンドルを保存し、クライアントが要求したインディケーションの状態を更新します。

:ref:`エントリ関数 <nimble_gatt_server_entry_point>` で述べたとおり、`send_heart_rate_indication` 関数は `heart_rate_task` スレッドから 1 Hz の頻度で呼び出されます。この関数の実装は次のとおりです。

.. code-block:: C

    void send_heart_rate_indication(void) {
        if (heart_rate_ind_status && heart_rate_chr_conn_handle_inited) {
            ble_gatts_indicate(heart_rate_chr_conn_handle,
                            heart_rate_chr_val_handle);
            ESP_LOGI(TAG, "heart rate indication sent!");
        }
    }

`ble_gatts_indicate` 関数は、インディケーションを送るために NimBLE プロトコルスタックが提供する API です。つまり、心拍数測定のインディケーション状態が真で、対応する接続ハンドルが利用できるとき、`send_heart_rate_indication` 関数を呼び出すと、心拍数測定値が GATT クライアントへ送られます。

まとめると、GATT クライアントが心拍数測定をサブスクライブすると、`gap_event_handler` がサブスクライブイベントを受信し、`gatt_svr_subscribe_cb` コールバック関数へ渡します。この関数が、心拍数測定のサブスクライブ状態を更新します。`heart_rate_task` スレッドは毎秒サブスクライブ状態を確認し、状態が真であれば、心拍数測定値をクライアントへ送ります。

まとめ
------

このチュートリアルでは、サービス表を使って GATT サービスと対応するキャラクタリスティックデータを作る方法を学び、読み取り、書き込み、サブスクライブを含む、GATT キャラクタリスティックデータへのアクセス管理を身につけました。:example:`NimBLE_GATT_Server <bluetooth/ble_get_started/nimble/NimBLE_GATT_Server>` サンプルを基に、より複雑な GATT サービスアプリケーションを構築できます。
