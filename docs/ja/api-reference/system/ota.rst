====================
OTA 更新（無線経由）
====================

:link_to_translation:`en:[English]`

OTA 処理の概要
--------------

OTA 更新の仕組みにより、通常のファームウェアが動作している間に受け取ったデータに基づいて、機器自身を更新できます（たとえば Wi-Fi、Bluetooth、Ethernet 経由です）。

次のモードは、特定のパーティションの OTA 更新に対応します。

- **安全な更新モード。** 特定のパーティションの更新処理は、途中で電源が切れてもチップが動作を続け、現在のアプリケーションを起動できるように設計されています。次のパーティションがこのモードに対応します。

  - アプリケーション。OTA には、機器の :doc:`../../api-guides/partition-tables` に、少なくとも 2 つの OTA アプリ用スロットパーティション（つまり ``ota_0`` と ``ota_1``）と、OTA データパーティションを設定する必要があります。OTA の操作関数は、現在起動用に選ばれていない方の OTA アプリスロットへ、新しいアプリのファームウェアイメージを書き込みます。イメージの検証が終わると、OTA データパーティションが更新され、次の起動ではこのイメージを使うように指定されます。

- **安全ではない更新モード。** 更新処理は中断に弱く、更新中の電源断で現在のアプリケーションを読み込めなくなることがあります。回復できない状態になる可能性もあります。一時パーティションが新しいイメージを受け取り、ダウンロードが完了すると、イメージは最終的な宛先のパーティションへコピーされます。この最後のコピーの途中で中断すると、問題が起きることがあります。次のパーティションがこのモードに対応します。

  - ブートローダー。
  - パーティションテーブル。
  - NVS や FAT など、その他のデータパーティション。

.. _ota_data_partition:

OTA データパーティション
------------------------

OTA の関数を使うプロジェクトでは、:doc:`../../api-guides/partition-tables` に OTA データパーティション（タイプ ``data``、サブタイプ ``ota``）を含める必要があります。

工場出荷時の起動設定では、OTA データパーティションにデータを入れないでください（全バイトが 0xFF に消去された状態です）。この場合、ESP-IDF の第 2 段階ブートローダーは、パーティションテーブルに factory アプリがあれば、それを起動します。factory アプリがパーティションテーブルにない場合は、最初に使える OTA スロット（通常は ``ota_0``）を起動します。

最初の OTA 更新のあと、OTA データパーティションは、次に起動する OTA アプリスロットのパーティションを指定するよう更新されます。

OTA データパーティションのサイズは、フラッシュの 2 セクタ（0x2000 バイト）です。書き込み中に電源が落ちても問題が起きにくくするためです。各セクタは独立に消去され、同じデータが書き込まれます。2 つのセクタの内容が一致しない場合は、カウンタフィールドを使い、どちらがより新しく書き込まれたかを判断します。

.. _app_rollback:

アプリのロールバック
--------------------

アプリケーションのロールバックの主な目的は、更新のあとも機器を動作させ続けることです。新しいアプリケーションに重大なエラーがある場合、以前動作していたアプリケーションへ戻せます。

アプリケーションのロールバックは、``CONFIG_BOOTLOADER_APP_ROLLBACK`` により既定で有効です。このオプションを無効にすると、失敗した OTA 更新のあとの自動回復の経路がなくなり、以下で説明する確認モードの選択も使えません。

アプリケーションのロールバックには、2 つの確認モードがあります。どちらのモードもロールバックを有効にし、新しい OTA アプリケーションを ``ESP_OTA_IMG_PENDING_VERIFY`` 状態で開始します。違いは、アプリケーションを確認するタイミングだけです。

* **システムの起動中にアプリを自動で確認する** （``CONFIG_BOOTLOADER_APP_ROLLBACK_CONFIRM_ON_STARTUP``） が既定です。ESP-IDF は、IDF コンポーネントの初期化が完了したあと、``app_main`` を呼ぶ直前に、アプリケーションを有効と印付けします。
* **アプリケーションが確認の時点を決める** （``CONFIG_BOOTLOADER_APP_ROLLBACK_CONFIRM_BY_APP``） では、アプリケーションが更新を明示的に確認するか拒否するまで、保留のままです。アプリケーションのコードは、最初の起動を検出し、自己テストを実行し、確認する時点を自分で選べます。

これらの確認モードを切り替えても、ブートローダーのロールバック動作は変わりません。変わるのは、アプリケーション内で確認する時点だけです。そのため、自動確認とアプリケーションによる確認を切り替えるときに、ロールバックに対応したブートローダーを再ビルドしたり更新したりする必要はありません。

選択した確認の時点より前に、アプリケーションがリセットしたり、クラッシュしたり、電源を失ったりすると、次の起動でブートローダーは以前動作していたアプリケーションへロールバックします。ロールバックが有効で、OTA 更新がアプリケーションの新しいバージョンを提供したとき、次の 3 つのいずれかが起こります。

* アプリケーションが正常に動作し、:cpp:func:`esp_ota_mark_app_valid_cancel_rollback` が実行中のアプリケーションに ``ESP_OTA_IMG_VALID`` 状態を付けます。このアプリケーションの起動に制限はありません。
* アプリケーションに重大なエラーがあり、これ以上の処理ができないため、以前のアプリケーションへのロールバックが必要です。:cpp:func:`esp_ota_mark_app_invalid_rollback_and_reboot` は、実行中のアプリケーションに ``ESP_OTA_IMG_INVALID`` 状態を付けてリセットします。ブートローダーはこのアプリケーションを起動対象に選ばず、以前動作していたアプリケーションを起動します。
* アプリケーションが確認される前にリセットが起きると、アプリケーションはロールバックされます。

次のコードは、アプリケーションが確認を制御する場合 （``CONFIG_BOOTLOADER_APP_ROLLBACK_CONFIRM_BY_APP``） を示します。OTA 更新後の最初の起動で、アプリケーションは ``ESP_OTA_IMG_PENDING_VERIFY`` 状態を見て診断を実行します。診断が成功したら、:cpp:func:`esp_ota_mark_app_valid_cancel_rollback` を呼び、動作することを確認します。診断が失敗したら、:cpp:func:`esp_ota_mark_app_invalid_rollback_and_reboot` を呼び、以前動作していたアプリケーションへロールバックします。

アボート、再起動、電源断などのエラーにより、アプリケーションが起動できない、またはこのコードを実行できない場合、ブートローダーは次の起動の試行でこのアプリケーションを ``ESP_OTA_IMG_ABORTED`` と印付けし、以前動作していたアプリケーションへロールバックします。

.. code:: c

    const esp_partition_t *running = esp_ota_get_running_partition();
    esp_ota_img_states_t ota_state;
    if (esp_ota_get_state_partition(running, &ota_state) == ESP_OK) {
        if (ota_state == ESP_OTA_IMG_PENDING_VERIFY) {
            // run diagnostic function ...
            bool diagnostic_is_ok = diagnostic();
            if (diagnostic_is_ok) {
                ESP_LOGI(TAG, "Diagnostics completed successfully! Continuing execution ...");
                esp_ota_mark_app_valid_cancel_rollback();
            } else {
                ESP_LOGE(TAG, "Diagnostics failed! Start rollback to the previous version ...");
                esp_ota_mark_app_invalid_rollback_and_reboot();
            }
        }
    }

上のコード片を組み込んだ例は、:example:`system/ota/native_ota_example` を参照してください。

.. note::

  状態は、アプリケーションのバイナリイメージではなく、``otadata`` パーティションに書き込まれます。このパーティションには ``ota_seq`` カウンタがあり、起動時にアプリケーションを選ぶスロット（``ota_0``、``ota_1``、...）を指します。

アプリの OTA 状態
^^^^^^^^^^^^^^^^^

状態は、起動するアプリを選ぶ処理を制御します。

.. list-table::
    :header-rows: 1
    :widths: 32 68

    * - 状態
      - ブートローダーが起動アプリを選ぶときの制限
    * - ``ESP_OTA_IMG_VALID``
      - 制限はありません。起動対象として選ばれます。
    * - ``ESP_OTA_IMG_UNDEFINED``
      - 制限はありません。起動対象として選ばれます。
    * - ``ESP_OTA_IMG_INVALID``
      - 起動対象として選ばれません。
    * - ``ESP_OTA_IMG_ABORTED``
      - 起動対象として選ばれません。
    * - ``ESP_OTA_IMG_NEW``
      - アプリケーションのロールバックが有効なとき、1 回だけ選ばれます。ブートローダーの中で、状態は直ちに ``ESP_OTA_IMG_PENDING_VERIFY`` へ変わります。
    * - ``ESP_OTA_IMG_PENDING_VERIFY``
      - アプリケーションのロールバックが有効なとき、起動対象として選ばれず、状態は ``ESP_OTA_IMG_ABORTED`` へ変わります。

アプリケーションのロールバックを無効にした場合、:cpp:func:`esp_ota_mark_app_valid_cancel_rollback` と :cpp:func:`esp_ota_mark_app_invalid_rollback_and_reboot` の使用は任意であり、``ESP_OTA_IMG_NEW`` と ``ESP_OTA_IMG_PENDING_VERIFY`` の状態は使われません。ロールバックを無効にすると、失敗した OTA 更新のあとの自動回復の経路がなくなるため、量産機器では強く非推奨です。

アプリケーションが確認を制御する場合、アプリケーションは新しいアプリケーションの最初の起動を追跡できます。:cpp:func:`esp_ota_mark_app_valid_cancel_rollback` を呼んで動作を確認する必要があります。確認しないと、再起動時にロールバックされます。そのため、新しいアプリケーションが確認の時点まで成功裏に到達できる機会は 1 回だけです。

.. _ota_rollback:

ロールバックの処理
^^^^^^^^^^^^^^^^^^

アプリケーションが確認を制御する処理は、次のとおりです。

* 新しいアプリケーションのダウンロードが成功し、:cpp:func:`esp_ota_set_boot_partition` 関数がそのパーティションを起動可能にして、状態を ``ESP_OTA_IMG_NEW`` にします。この状態は、アプリケーションが新しく、最初の起動を監視する必要があることを意味します。
* :cpp:func:`esp_restart` で再起動します。
* ブートローダーは ``ESP_OTA_IMG_PENDING_VERIFY`` 状態を確認し、その状態なら ``ESP_OTA_IMG_ABORTED`` を書き込みます。
* ブートローダーは、状態が ``ESP_OTA_IMG_INVALID`` でも ``ESP_OTA_IMG_ABORTED`` でもない新しいアプリケーションを、起動対象として選びます。
* ブートローダーは、選んだアプリケーションが ``ESP_OTA_IMG_NEW`` 状態かを確認し、その状態なら ``ESP_OTA_IMG_PENDING_VERIFY`` を書き込みます。この状態は、アプリケーションが動作の確認を必要とすることを意味します。確認されないまま再起動すると、この状態は ``ESP_OTA_IMG_ABORTED`` で上書きされ（上記を参照）、このアプリケーションは二度と起動できなくなります。つまり、以前動作していたアプリケーションへロールバックします。
* 新しいアプリケーションが起動し、自己テストを実行します。
* 自己テストが成功したら、アプリケーションは動作の確認を待っている（``ESP_OTA_IMG_PENDING_VERIFY`` 状態）ため、:cpp:func:`esp_ota_mark_app_valid_cancel_rollback` 関数を呼ぶ必要があります。
* 自己テストが失敗したら、:cpp:func:`esp_ota_mark_app_invalid_rollback_and_reboot` 関数を呼び、以前動作していたアプリケーションへロールバックします。無効なアプリケーションには ``ESP_OTA_IMG_INVALID`` 状態が設定されます。
* アプリケーションが確認されていない場合、状態は ``ESP_OTA_IMG_PENDING_VERIFY`` のままです。次の起動で ``ESP_OTA_IMG_ABORTED`` へ変わり、このアプリケーションの再起動を防ぎます。以前動作していたアプリケーションへロールバックします。

実行中のアプリケーションが ``ESP_OTA_IMG_INVALID`` を設定したあと、実行を続ける必要があるときは、:cpp:func:`esp_ota_mark_app_invalid_rollback` を呼びます。たとえば、失敗をログに残したり、ペリフェラルを止めたりしてから :cpp:func:`esp_restart` を呼ぶ場合です。その次の起動で、ブートローダーは以前動作していたアプリケーションを選びます。:cpp:func:`esp_ota_mark_app_invalid_rollback_and_reboot` は :cpp:func:`esp_ota_mark_app_invalid_rollback` を呼び、成功すれば :cpp:func:`esp_restart` を呼びます。

次の図は、アプリケーションが確認を制御するときの、OTA イメージの状態の移り変わりを示します。

.. mermaid::

    flowchart TD
        SET["esp_ota_set_boot_partition()"] -->|"アプリケーションのロールバックが有効"| NEW["ESP_OTA_IMG_NEW"]
        NEW -->|"最初の起動: ブートローダーがこのイメージを選び、PENDING_VERIFY を書き込む"| PEND["ESP_OTA_IMG_PENDING_VERIFY"]
        PEND -->|"esp_ota_mark_app_valid_cancel_rollback()"| VALID["ESP_OTA_IMG_VALID<br/>以降の起動ではこのイメージが選ばれます"]
        PEND -->|"esp_ota_mark_app_invalid_rollback()<br/>または esp_ota_mark_app_invalid_rollback_and_reboot()"| INV["ESP_OTA_IMG_INVALID"]
        PEND -->|"確認前のリセット、クラッシュ、または電源断"| ABRT["ESP_OTA_IMG_ABORTED<br/>次の起動時にブートローダーが書き込みます"]
        INV -->|"次の起動: ブートローダーはこのイメージを選びません"| PREV["以前動作していたアプリケーションが起動します"]
        ABRT -->|"ブートローダーはこのイメージを選びません"| PREV

.. _ota_auto_confirm:

OTA の自動確認
^^^^^^^^^^^^^^

自動確認は、既定の確認モードです。``app_main`` に到達すれば OTA 更新を有効とみなしてよいときに使います。アプリケーションが定義した時点で更新を確認する必要がある場合は、アプリケーションが確認を制御するモードを選んでください。

このモードでは、ESP-IDF はシステムの起動の終盤、IDF コンポーネントの初期化が完了したあと、``app_main`` を呼ぶ直前に :cpp:func:`esp_ota_mark_app_valid_cancel_rollback` を呼びます。この時点への到達は、最初の起動の成功として扱われます。この時点より前に起動が失敗すると、アプリケーションは未確認のままになり、次の起動でブートローダーは以前動作していたアプリケーションを選びます。

自動確認は、``app_main`` の中で行うアプリケーション固有の初期化や診断を検証しません。また、アプリケーションのコードが実行される前に、OTA の状態を ``ESP_OTA_IMG_VALID`` へ変えます。そのため、アプリケーションのコードから :cpp:func:`esp_ota_get_state_partition` を呼んでも、新しいアプリケーションの最初の起動かどうかを判断できません。

最初の起動を検出するには、アプリケーションが確認を制御するモードを選び、``ESP_OTA_IMG_PENDING_VERIFY`` を確認し、自己テストを実行したうえで、:cpp:func:`esp_ota_mark_app_valid_cancel_rollback` または :cpp:func:`esp_ota_mark_app_invalid_rollback_and_reboot` を呼びます。あるいは、アプリケーションが最後に実行したアプリケーションイメージを示す、独自の永続的な印を保持することもできます。

.. note::

    自動確認は、アンチロールバックと併用できません。アンチロールバックを使うアプリケーションは、アプリケーションが定義した時点で、新しいバージョンを明示的に確認する必要があります。

予期しないリセット
^^^^^^^^^^^^^^^^^^

新しいアプリケーションの最初の起動のときに電源断や予期しないクラッシュが起きると、アプリケーションはロールバックされます。

推奨事項: 電源断によるロールバックを防ぐため、自己テストの手順はできるだけ早く実行してください。

ロールバックできるのは ``OTA`` パーティションだけです。factory パーティションはロールバックされません。

無効または中断されたアプリの起動
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

以前 ``ESP_OTA_IMG_INVALID`` または ``ESP_OTA_IMG_ABORTED`` に設定されたアプリケーションも、起動できます。

* 最後に無効になったアプリケーションパーティションを、:cpp:func:`esp_ota_get_last_invalid_partition` で取得します。
* 取得したパーティションを :cpp:func:`esp_ota_set_boot_partition` へ渡します。これにより ``otadata`` が更新されます。
* :cpp:func:`esp_restart` で再起動します。ブートローダーは、指定したアプリケーションを起動します。

アプリケーションの起動時に自己テストを実行すべきかを判断するには、:cpp:func:`esp_ota_get_state_partition` 関数を呼びます。結果が ``ESP_OTA_IMG_PENDING_VERIFY`` なら、自己テストと、その後の動作の確認が必要です。

状態が設定される場所
^^^^^^^^^^^^^^^^^^^^

状態がどこで設定されるかの簡単な説明です。

* ``ESP_OTA_IMG_VALID`` 状態は、:cpp:func:`esp_ota_mark_app_valid_cancel_rollback` 関数が設定します。
* ``ESP_OTA_IMG_UNDEFINED`` 状態は、アプリケーションのロールバックが無効なときに :cpp:func:`esp_ota_set_boot_partition` が設定します。
* ``ESP_OTA_IMG_NEW`` 状態は、アプリケーションのロールバックが有効なときに :cpp:func:`esp_ota_set_boot_partition` が設定します。
* ``ESP_OTA_IMG_INVALID`` 状態は、:cpp:func:`esp_ota_mark_app_invalid_rollback` または :cpp:func:`esp_ota_mark_app_invalid_rollback_and_reboot` 関数が設定します。
* ``ESP_OTA_IMG_ABORTED`` 状態は、アプリケーションのロールバックが有効なときに、確認前にアプリケーションが再起動すると設定されます。
* ``ESP_OTA_IMG_PENDING_VERIFY`` 状態は、アプリケーションのロールバックが有効で、選ばれたアプリケーションが ``ESP_OTA_IMG_NEW`` 状態のときに、ブートローダーが設定します。

.. _anti-rollback:

アンチロールバック
------------------

{IDF_TARGET_SECURE_VERSION_EFUSE_BITS:default = "16", esp32 = "32", esp32c2 = "4", esp32c5 = "9"}

アンチロールバックは、チップの eFuse にプログラムされたものより低いセキュリティバージョンのアプリケーションへのロールバックを防ぎます。

この機能は、``CONFIG_BOOTLOADER_APP_ANTI_ROLLBACK`` オプションを設定すると動作します。ブートローダーが起動可能なアプリケーションを選ぶとき、チップ上とアプリケーションイメージ内のセキュリティバージョンを追加で確認します。起動するファームウェアのバージョンは、チップ内のバージョン以上である必要があります。

アンチロールバックは、アプリケーションが確認を制御する方式を使います。この場合、ロールバックできるのは、セキュリティバージョンがチップ内のバージョン以上のアプリケーションだけです。


典型的なアンチロールバックの手順
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- 以前のセキュリティバージョンの脆弱性を取り除いた、新しいファームウェアをリリースします。
- 開発者がこのファームウェアの動作を確認したあと、セキュリティバージョンを上げて、新しいファームウェアをリリースできます。
- 新しいアプリケーションをダウンロードします。
- 起動可能にするには、:cpp:func:`esp_ota_set_boot_partition` 関数を実行します。新しいアプリケーションのセキュリティバージョンがチップ内のバージョンより小さい場合、新しいアプリケーションは消去されます。新しいファームウェアへの更新はできません。
- 再起動します。
- ブートローダーは、セキュリティバージョンがチップ内のバージョン以上のアプリケーションを選びます。otadata が初期状態で、シリアル経由で読み込まれたファームウェアのセキュアバージョンがチップより高い場合、ブートローダーは eFuse のセキュアバージョンを直ちに更新します。
- 新しいアプリケーションが起動します。アプリケーションは動作の診断を行い、成功したら :cpp:func:`esp_ota_mark_app_valid_cancel_rollback` 関数を呼び、実行中のアプリケーションに ``ESP_OTA_IMG_VALID`` 状態を付け、チップ上のセキュアバージョンを更新します。:cpp:func:`esp_ota_mark_app_invalid_rollback` または :cpp:func:`esp_ota_mark_app_invalid_rollback_and_reboot` を呼んでも、起動できるアプリが機器にないため、ロールバックできないことがあります。その場合は ``ESP_ERR_OTA_ROLLBACK_FAILED`` エラーを返し、``ESP_OTA_IMG_PENDING_VERIFY`` 状態のままになります。
- 実行中のアプリが ``ESP_OTA_IMG_VALID`` 状態であれば、次のアプリの更新ができます。

推奨事項:

サーバー上のアプリのセキュリティバージョンが、実行中のアプリより低いときに、ダウンロードと消去のオーバーヘッドを避けたい場合は、イメージの最初のパッケージから ``new_app_info.secure_version`` を取得し、eFuse のセキュアバージョンと比較します。``esp_efuse_check_secure_version(new_app_info.secure_version)`` 関数の結果が真ならダウンロードを続け、そうでなければ中止します。

.. code-block:: c

    ....
    bool image_header_was_checked = false;
    while (1) {
        int data_read = esp_http_client_read(client, ota_write_data, BUFFSIZE);
        ...
        if (data_read > 0) {
            if (image_header_was_checked == false) {
                esp_app_desc_t new_app_info;
                if (data_read > sizeof(esp_image_header_t) + sizeof(esp_image_segment_header_t) + sizeof(esp_app_desc_t)) {
                    // check current version with downloading
                    if (esp_efuse_check_secure_version(new_app_info.secure_version) == false) {
                      ESP_LOGE(TAG, "This a new app can not be downloaded due to a secure version is lower than stored in efuse.");
                      http_cleanup(client);
                      task_fatal_error();
                    }

                    image_header_was_checked = true;

                    esp_ota_begin(update_partition, OTA_SIZE_UNKNOWN, &update_handle);
                }
            }
            esp_ota_write( update_handle, (const void *)ota_write_data, data_read);
        }
    }
    ...

制限:

.. list::

    - ``secure_version`` フィールドのビット数は {IDF_TARGET_SECURE_VERSION_EFUSE_BITS} ビットに限られます。つまり、アンチロールバックを実行できるのは {IDF_TARGET_SECURE_VERSION_EFUSE_BITS} 回だけです。``CONFIG_BOOTLOADER_APP_SEC_VER_SIZE_EFUSE_FIELD`` オプションで、この eFuse フィールドの長さを短くできます。
    :esp32: - アンチロールバックが機能するのは、eFuse のエンコード方式が ``NONE`` のときだけです。
    - factory パーティションと test パーティションは、アンチロールバックの仕組みに対応していません。そのため、パーティションテーブルには、SubType が ``factory`` または ``test`` のパーティションを含めないでください。
    :TARGET_SUPPORT_ESP_TEE: - `TEE のアンチロールバック <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/tee/tee-ota.html#tee-anti-rollback>`__ 機能を有効にすると、``secure_version`` の eFuse フィールドの上位 3 ビットは TEE のセキュアバージョン用に予約され、アプリケーションが使えるビットは 3 つ減ります。

``security_version``:

- アプリケーションイメージでは、``esp_app_desc`` 構造体に格納されます。値は ``CONFIG_BOOTLOADER_APP_SECURE_VERSION`` で設定します。

.. only:: esp32

  - ESP32 では、eFuse の ``EFUSE_BLK3_RDATA4_REG`` に格納されます（eFuse のビットを 1 にプログラムすると、0 に戻すことはできません）。このレジスタでセットされているビットの数が、アプリの ``security_version`` です。


.. _secure-ota-updates:

Secure Boot を使わない安全な OTA 更新
--------------------------------------

署名された OTA 更新の検証は、ハードウェアの Secure Boot を有効にしなくても実行できます。``CONFIG_SECURE_SIGNED_APPS_NO_SECURE_BOOT`` と ``CONFIG_SECURE_SIGNED_ON_UPDATE_NO_SECURE_BOOT`` を設定すると、これを実現できます。

.. only:: esp32

  詳細は、`署名付きアプリの検証 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/secure-boot-v1.html#signed-app-verify>`__ を参照してください。

.. _secure-signed-data-partition:

署名付きデータパーティションの更新
----------------------------------

データパーティションのイメージは、アプリケーションイメージと同じ Secure Boot v2 の署名の仕組みで検証できます。OTA 更新のとき、サブタイプが ``ESP_PARTITION_SUBTYPE_DATA_UNDEFINED`` のデータパーティションを検証するには、``CONFIG_APP_UPDATE_SECURE_SIGNED_DATA_PARTITION`` を有効にします。

データパーティションのイメージは、次のように署名します。

.. code-block:: bash

    idf.py secure-sign-data --keyfile PRIVATE_SIGNING_KEY --output signed_data.bin data.bin

署名鍵は、アプリケーションの署名に使う鍵と一致している必要があり、その公開鍵のダイジェストが eFuse にプログラムされている必要があります。署名済みイメージの形式は、データ本体（4 KB へパディング）に 4 KB の署名ブロックを加えたものです（`署名ブロックの形式 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/secure-boot-v2.html#signature-block-format>`__ を参照）。

完全な例は、:example:`system/ota/partitions_ota` を参照してください。

OTA 性能の調整
--------------

- 書き込み操作の間に、逐次消去（既定の仕組み）ではなく更新パーティションを一度に消去すると、ファームウェア更新全体の時間を短縮できることがあります。有効にするには、:cpp:type:`esp_https_ota_config_t` 構造体の :cpp:member:`esp_https_ota_config_t::bulk_flash_erase` を true に設定します。消去するパーティションが大きすぎると、タスクウォッチドッグが動作することがあります。その場合は、ウォッチドッグのタイムアウトを長くすることを推奨します。

  .. code-block:: c

      esp_https_ota_config_t ota_config = {
          .bulk_flash_erase = true,
      }

- :cpp:member:`esp_https_ota_config_t::http_config::buffer_size` の調整も、OTA の性能改善に役立ちます。
- :cpp:type:`esp_https_ota_config_t` には :cpp:member:`esp_https_ota_config_t::buffer_caps` メンバーがあり、OTA バッファ用のメモリを割り当てるときのメモリ種別を指定できます。この値を MALLOC_CAP_INTERNAL にすると、SPIRAM が有効なときの OTA 性能が改善することがあります。
- ネットワーク性能の最適化は、`実行速度を最大化する <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/performance/speed.html#improving-network-speed>`__ の **ネットワーク速度の改善** の節を参照してください。


OTA ツール ``otatool.py``
-------------------------

``app_update`` コンポーネントは、ターゲット機器上で OTA パーティションに関する操作を行うツール :component_file:`app_update/otatool.py` を提供します。このツールでは、次の操作ができます。

  - otadata パーティションの内容を読む（read_otadata）
  - otadata パーティションを消去し、実質的に機器を factory アプリへ戻す（erase_otadata）
  - OTA パーティションを切り替える（switch_ota_partition）
  - OTA パーティションを消去する（erase_ota_partition）
  - OTA パーティションへ書き込む（write_ota_partition）
  - OTA パーティションの内容を読む（read_ota_partition）

このツールは、別の Python スクリプトからインポートして使うことも、プログラムから操作したい利用者のためにシェルスクリプトから呼び出すこともできます。それぞれ、ツールの Python API とコマンドラインインターフェースがこれを可能にします。

Python API
^^^^^^^^^^

何よりも先に、``otatool`` モジュールをインポートしてください。

.. code-block:: python

  import sys
  import os

  idf_path = os.environ["IDF_PATH"]  # get value of IDF_PATH from environment
  otatool_dir = os.path.join(idf_path, "components", "app_update")  # otatool.py lives in $IDF_PATH/components/app_update

  sys.path.append(otatool_dir)  # this enables Python to find otatool module
  from otatool import *  # import all names inside otatool module

ツールの Python API を使う出発点は、``OtatoolTarget`` オブジェクトを作ることです。

.. code-block:: python

  # Create a parttool.py target device connected on serial port /dev/ttyUSB1
  target = OtatoolTarget("/dev/ttyUSB1")

作成したオブジェクトで、ターゲット機器に対する操作を実行できます。

.. code-block:: python

  # Erase otadata, resetting the device to factory app
  target.erase_otadata()

  # Erase contents of OTA app slot 0
  target.erase_ota_partition(0)

  # Switch boot partition to that of app slot 1
  target.switch_ota_partition(1)

  # Read OTA partition 'ota_3' and save contents to a file named 'ota_3.bin'
  target.read_ota_partition("ota_3", "ota_3.bin")

操作対象の OTA パーティションは、アプリスロット番号またはパーティション名で指定します。

Python API の詳細は、ツールの docstring にあります。

コマンドラインインターフェース
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

``otatool.py`` のコマンドラインインターフェースは、次の構造です。

.. code-block:: bash

  otatool.py [command-args] [subcommand] [subcommand-args]

  - command-args - メインコマンドの実行に必要な引数です。主にターゲット機器に関するものです
  - subcommand - 実行する操作です
  - subcommand-args - 選んだ操作に固有の引数です

.. code-block:: bash

  # Erase otadata, resetting the device to factory app
  otatool.py --port "/dev/ttyUSB1" erase_otadata

  # Erase contents of OTA app slot 0
  otatool.py --port "/dev/ttyUSB1" erase_ota_partition --slot 0

  # Switch boot partition to that of app slot 1
  otatool.py --port "/dev/ttyUSB1" switch_ota_partition --slot 1

  # Read OTA partition 'ota_3' and save contents to a file named 'ota_3.bin'
  otatool.py --port "/dev/ttyUSB1" read_ota_partition --name=ota_3 --output=ota_3.bin


``--help`` を引数に指定すると、詳細を表示できます。

.. code-block:: bash

  # Display possible subcommands and show main command argument descriptions
  otatool.py --help

  # Show descriptions for specific subcommand arguments
  otatool.py [subcommand] --help


関連項目
--------

* :doc:`../../api-guides/partition-tables`
* `パーティション API <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/partition.html>`__
* `SPI フラッシュ <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/spi_flash/index.html>`__
* :doc:`esp_https_ota`

アプリケーションの例
--------------------

- :example:`system/ota/native_ota_example` は、``app_update`` コンポーネントの API を使い、{IDF_TARGET_NAME} でネイティブの無線経由（OTA）更新を行う方法を示します。対応する SoC は、:example_file:`system/ota/native_ota_example/README.md` を参照してください。

- :example:`system/ota/otatool` は、OTA ツールを使い、OTA パーティションの読み出し、書き込み、消去、起動パーティションの切り替え、factory パーティションへの切り替えを行う方法を示します。詳細は :example_file:`system/ota/otatool/README.md` を参照してください。

OTA 失敗時のデバッグ
--------------------

.. figure:: ../../../_static/how-to-debug-when-OTA-fails-en.png
    :align: center
    :scale: 100%
    :alt: OTA が失敗したときのデバッグ方法（クリックすると拡大します）
    :figclass: align-center

    OTA が失敗したときのデバッグ方法（クリックすると拡大します）

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ota.html>`__
