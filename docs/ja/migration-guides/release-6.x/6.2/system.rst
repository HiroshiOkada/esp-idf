システム
============

:link_to_translation:`en:[English]`

リセット理由
----------------

``soc/reset_reasons.h`` は、``soc_reset_reason_t`` を CPU / コア / システム / チップに分類する ``soc_reset_level_t`` と ``soc_reset_get_level()`` を公開するようになりました。

TRM がシステムリセット （System Reset） に分類する電源グリッチのリセットコードは、``RESET_REASON_SYS_PWR_GLITCH`` に改名されました。例外は ESP32-H4 の 2 番目のコード ``0x19`` で、名前は ``RESET_REASON_SYS_RTC_PWR_GLITCH`` です。以前の名前は、非推奨のマクロとして残っています。

ESP32-C61 では、リセットコード ``0x19`` は ``ESP_RST_BROWNOUT`` ではなく ``ESP_RST_PWR_GLITCH`` を報告するようになりました。``ESP_RST_BROWNOUT`` との比較を更新してください。

``CONFIG_ESP_PHY_REDUCE_TX_POWER`` を有効にすると、ESP32-C5 と ESP32-S31 では、電源グリッチによるリセットのあとにも PHY の TX 電力が下がるようになりました。以前の TX 電力を保つには、このオプションを無効にしてください。

FreeRTOS
------------

従来の ``port_start_app_hook`` は非推奨であり、ESP-IDF v7.0 で削除されます。以前の実行順序を保つには、優先度 ``999`` の ``ESP_PRE_SCHEDULER_HANDLER_REGISTER`` ハンドラーへ置き換えてください。

.. code-block:: c

    #include "esp_private/esp_sys_event_app_init.h"

    ESP_PRE_SCHEDULER_HANDLER_REGISTER(port_start_app_hook, 999)
    {
        // Port-specific startup behavior
        return ESP_OK;
    }

スリープ
------------

スリープと低消費電力のコード （``esp_sleep.h``、ライトスリープとディープスリープ、スリープリテンションなど） は、``esp_hw_support`` コンポーネントから新しい ``esp_sleep`` コンポーネントへ移りました。API は変わっておらず、``esp_hw_support`` は ``esp_sleep`` を公開依存として列挙しているため、既存のプロジェクトを更新する必要はありません。スリープ API を使う新しいコンポーネントは、``REQUIRES`` または ``PRIV_REQUIRES`` に ``esp_sleep`` を追加してください。

スリープの Kconfig オプション （``CONFIG_ESP_SLEEP_*``） の名前はそのままですが、メニューは *Component config* > *Hardware Settings* > *Sleep Config* （コンポーネント設定 > ハードウェア設定 > スリープ設定） から *Component config* > *Sleep Config* （コンポーネント設定 > スリープ設定） へ移りました。

OTA 更新
------------

アプリケーションのロールバックが既定で有効
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

:ref:`app_rollback` は、自動確認 （``CONFIG_BOOTLOADER_APP_ROLLBACK_CONFIRM_ON_STARTUP``） を使う形で、既定で有効になりました。以前は、ロールバック （``CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE``） は既定で無効であり、アプリケーション自身が :cpp:func:`esp_ota_mark_app_valid_cancel_rollback` を呼ぶ必要がありました。

新しい既定は、新規プロジェクトと、設定が ``sdkconfig.defaults`` から導かれるすべてのプロジェクトに適用されます。固定され、コミット済みの ``sdkconfig`` ファイルを持つプロジェクトにも適用されます。ただし、そのファイルがすでに明示的なロールバック設定を記録している場合は除きます。

- ``CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE=y`` は、``CONFIG_BOOTLOADER_APP_ROLLBACK_CONFIRM_BY_APP`` へ自動的に移行されます。以前の、アプリケーションが明示的に確認する動作はそのままです。
- ロールバックを以前の既定 （無効） のままにしていたプロジェクトには、移行の元になる非推奨オプションがありません。そのため新しい既定を採用し、新規プロジェクトと同じく、自動確認付きのロールバックになります。

アプリケーションのロールバックを無効のままにする必要があるプロジェクトは、``CONFIG_BOOTLOADER_APP_ROLLBACK`` （*Bootloader config* > *Application Rollback* > *Enable application rollback*、ブートローダー設定 > アプリケーションのロールバック > アプリケーションのロールバックを有効にする） を明示的に無効にしてください。

既存のブートローダーを持つ機器への影響
""""""""""""""""""""""""""""""""""""""""""

アプリケーションのロールバックは、第 2 段階ブートローダーとアプリケーションが共同で実現します。ロールバック非対応のブートローダーがすでに配備されている機器では、アプリケーション側で有効にするだけでは足りません。

そのような機器では、ロールバックを有効にしてビルドしたアプリケーションへ更新しても、この安全網は戻りません。ブートローダーが OTA 状態を ``ESP_OTA_IMG_NEW`` から ``ESP_OTA_IMG_PENDING_VERIFY`` へ移さないため、更新後の最初の起動でクラッシュしても検出されず、機器は以前動作していたアプリケーションへロールバックしません。アプリケーションは起動時にこの状況を検出し、OTA 状態の整合を保つためにアプリケーションを有効と印付けしますが、これ自体はロールバックの保護にはなりません。

すでに現場にある機器でこの安全網を得るには、ブートローダー自体をロールバック対応でビルドし直し、再フラッシュする必要があります。

コードサイズへの影響
""""""""""""""""""""""""

自動確認付きのアプリケーションのロールバックを既定で有効にすると、以前の既定 （ロールバック無効） と比べて、コードが少し増えます。ESP32 向けの :example:`system/ota/native_ota_example` で測ると、ブートローダーは約 80 バイト、アプリケーションは約 350 バイト増えます。正確な数値は、ターゲットとアプリケーションの設定によって異なります。

SPIRAM DMA 予約プール
-------------------------

``CONFIG_SPIRAM_MALLOC_RESERVE_INTERNAL`` を有効にすると、予約プールのケーパビリティの優先度が変わりました。

- **変更前**: ``MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL`` は中優先度、``MALLOC_CAP_DEFAULT`` は低優先度。
- **変更後**: ``MALLOC_CAP_DMA`` だけが中優先度、``MALLOC_CAP_DEFAULT | MALLOC_CAP_INTERNAL`` は低優先度。

``heap_caps_malloc(MALLOC_CAP_INTERNAL)`` は、予約プールを優先して使わなくなりました。明示的な ``MALLOC_CAP_DMA`` の要求は、引き続き予約プールを使います。

``CONFIG_SPIRAM_MALLOC_ALWAYSINTERNAL`` が 0 でないとき、``malloc()`` が内部メモリを先に試す処理は、``MALLOC_CAP_DEFAULT`` を低優先度でのみ提供するヒープ （予約プール、および一部のターゲットでは RTC RAM と SPM） をスキップするようになりました。これらのヒープは、PSRAM を使い切ったあとにだけ使われます。

外部 BSS のリンカスキーム
--------------------------

``esp_system`` は、Wi-Fi なしのビルドでも ``extram_bss`` を提供するようになりました。回避策としてプロジェクトやコンポーネントに ``[scheme:extram_bss]`` を追加していた場合は、その定義を削除してください。それを使うマッピングは残してください。同じ名前の定義が 2 つあると、``ldgen`` はビルドを止めます。

スキームの配置規則が異なる場合は、新しい名前を付け、そのマッピングを更新してください。

ソフトウェアリセット
------------------------

シャットダウンハンドラーが 1 つ、または複数の合計で、``CONFIG_ESP_SYSTEM_SHUTDOWN_HANDLER_TIMEOUT_MS`` （既定は 30 秒） より長くブロックすると、RTC ウォッチドッグがチップをリセットし、リセット理由は ``ESP_RST_WDT`` になります。0 に設定すると、以前の動作を保てます。戻らないハンドラーがあっても、チップはリセットされません。

時間内に終わるハンドラーは、これまでどおりです。最終リセットに向けて RTC ウォッチドッグは 1 秒に再設定され、リセット理由は ``ESP_RST_SW`` のままです。

``CONFIG_BOOTLOADER_WDT_DISABLE_IN_USER_CODE`` が有効な場合、アプリケーションはすでに RTC ウォッチドッグを所有しています。シャットダウンのタイムアウトは、シャットダウンの期間について、その設定を置き換えます。RTC ウォッチドッグへ給餌し続けるタスクは、それでもリセットを防げます。
