VDDBAT 低電圧保護
=================

:link_to_translation:`en:[English]`

.. contents::
    :local:
    :depth: 2

概要
----

リチウム電池の過放電は、回復不能な容量低下を引き起こします。{IDF_TARGET_NAME} では、VDDBAT 低電圧保護ドライバーが VDDBAT 電圧が固定しきい値を下回ったことを検出し、コールバックでアプリケーションに通知します。アプリケーションはイベントを処理し、バッテリーが再充電され VDDBAT しきい値以上に回復するまでディープスリープに入ります。

.. note::

    VDDBAT 低電圧保護ドライバーは低電圧を報告するだけです。自らディープスリープに入ったり、周辺機器を停止したり、チップをリセットしたりはしません。

ドライバーの概要
----------------

VDDBAT 低電圧保護ドライバーを使う前に、検出がどのように確定されるか、2 つの状態取得関数がそれぞれ何を表すかを理解しておく必要があります。

.. _vddbat-protect-principle:

動作原理
^^^^^^^^

低電圧保護は、VDDBAT をおよそ 2.96 V のしきい値と比較します。ハードウェアフィルタがコンパレータをデバウンスしてから、ドライバーが安定した低電圧を報告します。

- VDDBAT がしきい値未満のあいだはフィルタがカウントアップし、しきい値以上のあいだはカウントダウンします。
- :cpp:member:`vddbat_protect_config_t::under_volt_filter_ticks` に達すると低電圧が確定し、ドライバーが登録済みコールバックを呼び出します。
- :cpp:member:`vddbat_protect_config_t::up_volt_filter_ticks` に戻ると回復が確定します。このイベントはチップをディープスリープからウェイクアップできます。

2 つの値の差がフィルタのヒステリシスです。``under_volt_filter_ticks`` を大きくすると、RF 送信のバーストなどによる一時的な電圧低下を長く無視し、反応は遅くなります。アプリケーションで特別な要件がなければ :c:macro:`VDDBAT_PROTECT_DEFAULT_CONFIG` を使ってください。

.. _vddbat-protect-state:

低電圧状態
^^^^^^^^^^

状態を返す関数は 2 つあり、意味が異なります。

- :cpp:func:`esp_vddbat_is_under_volt` は、ハードウェアフィルタの低電圧フラグをライブで返します。低電圧が確定した瞬間から回復が確定するまで ``true`` を返します。ディープスリープに入る前など、VDDBAT が現在も低いかを確認するときに使います。
- :cpp:func:`esp_vddbat_get_state` は、割り込みハンドラーが最後に観測した状態を :cpp:type:`esp_vddbat_state_t` で返します。コールバックが呼ばれたときに :cpp:enumerator:`ESP_VDDBAT_STATE_UNDER_VOLTAGE` になり、:cpp:func:`esp_vddbat_protect_enable` が呼ばれると :cpp:enumerator:`ESP_VDDBAT_STATE_NORMAL` に戻ります。電圧の変化に自動では追従しません。

クイックスタート
----------------

この節では VDDBAT 低電圧保護ドライバーの使い方を示します。典型的な流れは、menuconfig で低電圧保護を選び、ドライバーをインストールし、コールバックを登録して検出を有効にすることです。低電圧が発生したらタスクからディープスリープに入り、VDDBAT が回復したらウェイクアップします。

.. _vddbat-protect-kconfig:

保護モードの設定
^^^^^^^^^^^^^^^^

既定の ``CONFIG_ESP_BROWNOUT_DET`` の代わりに ``CONFIG_ESP_VDDBAT_UNDER_VOLT_PROTECT`` を選びます。VDDBAT が低下してもチップはリセットされず、このドライバーが低電圧を報告します。ブートローダーによるブラウンアウト設定も無効になります。

.. _vddbat-protect-resource:

ドライバーのインストール
^^^^^^^^^^^^^^^^^^^^^^^^

:c:macro:`VDDBAT_PROTECT_DEFAULT_CONFIG` と :cpp:func:`esp_vddbat_protect_install` で保護をインストールします。:cpp:type:`vddbat_protect_config_t` のフィルタフィールドは API リファレンスで説明しています。

ハンドルは同時に 1 つだけ存在できます。アンインストール前に再度インストールすると :c:macro:`ESP_ERR_INVALID_STATE` が返ります。

インストール時にフィルタを設定し、割り込みを確保し、VDDBAT_VGOOD をアナログリセット経路から外します。検出はまだ有効化されていません。:ref:`vddbat-protect-enable` を参照してください。

.. code:: c

    vddbat_protect_config_t config = VDDBAT_PROTECT_DEFAULT_CONFIG();
    vddbat_protect_handle_t protect = NULL;
    ESP_ERROR_CHECK(esp_vddbat_protect_install(&config, &protect));

.. _vddbat-protect-callback:

イベントコールバックの登録
^^^^^^^^^^^^^^^^^^^^^^^^^^

保護を有効にする前に、:cpp:func:`esp_vddbat_protect_register_callbacks` でコールバックを登録します。コールバックは :cpp:type:`vddbat_protect_event_callbacks_t` にまとめられます。

- :cpp:member:`vddbat_protect_event_callbacks_t::on_under_volt`: 低電圧が確定したときに 1 回呼ばれます。プロトタイプは :cpp:type:`esp_vddbat_under_volt_cb_t` です。

コールバックは割り込みハンドラー内で実行されるため、ブロックしてはならず、直接ディープスリープに入ってはいけません。典型的には、シャットダウン処理を行うタスクをウェイクアップするだけにし、より高優先度のタスクがウェイクアップされたかどうかを返します。登録時に渡した ``user_arg`` がコールバックに渡されます。

コールバックから戻ったあとも検出は有効のままです。この 1 回をアプリケーションが処理するまで、さらなる報告を止めるにはコールバックから :cpp:func:`esp_vddbat_protect_disable` を呼び出してください。

.. code:: c

    static IRAM_ATTR bool under_volt_isr_cb(vddbat_protect_handle_t handle, void *user_arg)
    {
        BaseType_t task_woken = pdFALSE;

        // Stop further reports until the task has handled this one
        esp_vddbat_protect_disable(handle);
        xSemaphoreGiveFromISR((SemaphoreHandle_t)user_arg, &task_woken);
        return task_woken == pdTRUE;
    }

    vddbat_protect_event_callbacks_t cbs = {
        .on_under_volt = under_volt_isr_cb,
    };
    ESP_ERROR_CHECK(esp_vddbat_protect_register_callbacks(protect, &cbs, under_volt_sem));

.. _vddbat-protect-enable:

検出の有効化と無効化
^^^^^^^^^^^^^^^^^^^^

:cpp:func:`esp_vddbat_protect_enable` はフィルタカウンタと保留中のイベントをクリアし、低電圧検出を開始します。先にコールバックを登録していないと :c:macro:`ESP_ERR_INVALID_STATE` が返ります。

起動時に保護は自動では有効になりません。チップ起動から :cpp:func:`esp_vddbat_protect_enable` が呼ばれるまで低電圧保護がないため、アプリケーションの早い段階でインストールと有効化を行ってください。有効化時点で VDDBAT がすでにしきい値未満であれば、フィルタが低電圧を確定した時点でコールバックが呼ばれます。

:cpp:func:`esp_vddbat_protect_disable` は検出を停止します。割り込みハンドラー、ハンドル、コールバックは残るため、VDDBAT が回復したあとなど、あとで :cpp:func:`esp_vddbat_protect_enable` を再度呼んで検出を再有効化できます。

.. code:: c

    ESP_ERROR_CHECK(esp_vddbat_protect_enable(protect));

.. _vddbat-protect-deep-sleep:

ディープスリープへの移行
^^^^^^^^^^^^^^^^^^^^^^^^

低電圧が発生したら、消費電力を抑えバッテリーを保護するためチップはディープスリープに入り、バッテリーがしきい値を上回って再充電されたらウェイクアップする必要があります。フィルタの回復イベントは、ディープスリープのウェイクアップ源 :cpp:enumerator:`ESP_SLEEP_WAKEUP_VDDBAT_UP_VOLT` として利用できます。

次の手順はタスクで行い、コールバック内では行わないでください。

1. :cpp:func:`esp_vddbat_prepare_deep_sleep` を呼び出します。この関数は VDDBAT 回復ウェイクアップを有効にし、低電圧イベントをクリアします。VDDBAT がすでに回復している場合はウェイクアップ源を無効にし :c:macro:`ESP_ERR_INVALID_STATE` を返します。その場合はディープスリープに入らないでください。チップをウェイクアップする回復イベントが残りません。
2. データ保存やフラッシュ書き込みの停止など、その他のスリープ前処理を完了します。
3. :cpp:func:`esp_deep_sleep_try_to_start` を呼び出します。ディープスリープ移行中にウェイクアップイベント（VDDBAT 回復を含む）が来ると、スリープは拒否され関数から戻ります。
4. 関数が戻ったら、:cpp:func:`esp_sleep_disable_wakeup_source` で VDDBAT ウェイクアップ源を無効にし、:cpp:func:`esp_vddbat_is_under_volt` を再確認します。VDDBAT がまだ低ければ再試行します。

.. code:: c

    static void under_volt_handler(vddbat_protect_handle_t protect)
    {
        while (esp_vddbat_is_under_volt(protect)) {
            if (esp_vddbat_prepare_deep_sleep(protect) != ESP_OK) {
                break;  // VDDBAT already recovered
            }
            esp_deep_sleep_try_to_start();
            // Only reached if the sleep was rejected
            esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_VDDBAT_UP_VOLT);
            if (!esp_vddbat_is_under_volt(protect)) {
                break;
            }
            vTaskDelay(pdMS_TO_TICKS(100));
        }
        // Disabled in the callback, arm it again now that VDDBAT recovered
        ESP_ERROR_CHECK(esp_vddbat_protect_enable(protect));
    }

ディープスリープからウェイクアップするとチップは再起動します。ウェイクアップ原因が VDDBAT 回復なら、:cpp:func:`esp_sleep_get_wakeup_causes` の戻り値に ``BIT(ESP_SLEEP_WAKEUP_VDDBAT_UP_VOLT)`` が含まれます。

ドライバーのアンインストール
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`esp_vddbat_protect_uninstall` は割り込みとハンドルを解放し、VDDBAT_VGOOD をアナログリセット経路に再接続します。先に保護を無効にしていないと :c:macro:`ESP_ERR_INVALID_STATE` が返ります。

.. code:: c

    ESP_ERROR_CHECK(esp_vddbat_protect_disable(protect));
    ESP_ERROR_CHECK(esp_vddbat_protect_uninstall(protect));

アプリケーション例
^^^^^^^^^^^^^^^^^^

- :example:`lowpower/vddbat` は VDDBAT 低電圧保護をインストールし、低電圧が報告されたらタスクからディープスリープに入り、VDDBAT が回復したらチップをウェイクアップします。

詳細
----

.. _vddbat-protect-thread-safety:

スレッドセーフ
^^^^^^^^^^^^^^

:cpp:func:`esp_vddbat_protect_disable` は低電圧コールバックから呼び出せます。その他の関数はタスクコンテキストから呼び出す必要があります。

ドライバーはタスク間の並行呼び出しを保護しません。異なるタスクから同時に呼び出さないでください。

.. _vddbat-protect-limitations:

制限事項
^^^^^^^^

- リチウム電池保護検出器はブラウンアウト検出器と同じコンパレータを共有するため、両方を同時に有効にできません。つまり本番環境でリチウム電池用とその他の電源用に同一ファームウェアバイナリを共有することはできません。
- ブラウンアウトリセットと VDDBAT 低電圧保護は相互に排他的です。VDDBAT 保護を選ぶと、VDDBAT 低下時にハードウェアでチップはリセットされなくなるため、低電圧処理はアプリケーションの責任になります。
- チップ起動から :cpp:func:`esp_vddbat_protect_enable` までの間は低電圧保護がありません。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/vddbat_protect.html>`_
