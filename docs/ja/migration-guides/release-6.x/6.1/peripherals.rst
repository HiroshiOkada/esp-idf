周辺機能
============

:link_to_translation:`en:[English]`

LCD
-------

- :cpp:member:`esp_lcd_dpi_panel_event_callbacks_t::on_refresh_done` コールバックは非推奨になりました。フレームバッファを安全に再利用できる時点を知るには、:cpp:member:`esp_lcd_dpi_panel_event_callbacks_t::on_frame_buf_complete` を使ってください。
- MIPI DSI DPI パネルの VSYNC タイミングイベントは、:cpp:member:`esp_lcd_dpi_panel_event_callbacks_t::on_vsync` で報告されるようになりました。

SPI フラッシュ
------------------

- ヘッダーファイル ``bootloader_flash_priv.h`` は非推奨です。内容は 2 つのヘッダーに分かれました。

  - ``bootloader_flash_override.h`` は、カスタムのフラッシュチップ対応向けのユーティリティ API です。``bootloader_execute_flash_command``、``bootloader_flash_read_sfdp``、ステータスレジスタの読み書きヘルパーなどです。このヘッダーは安定した API とはみなされませんが、アプリケーションとカスタムのブートローダーコンポーネントからは引き続き使えます。
  - ``esp_private/bootloader_flash_internal.h`` は、ESP-IDF 内部の API です。``bootloader_mmap``、``bootloader_munmap``、``bootloader_flash_read`` などです。これらは予告なく変わることがあります。

  非推奨の ``bootloader_flash_priv.h`` は、両方のヘッダーを引き続きインクルードするため、このヘッダーが削除されるまで既存のコードはコンパイルできます。

UART
--------

UART ウェイクアップ API の更新
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ESP-IDF v6.1 では、従来の UART ウェイクアップ API である :cpp:func:`uart_set_wakeup_threshold` と :cpp:func:`uart_get_wakeup_threshold` が非推奨と印付けされ、将来のバージョンで削除されます。これらの API は、RXD エッジしきい値のウェイクアップモード （モード 0） だけに対応します。

新しい統一 API :cpp:func:`uart_wakeup_setup` は、より柔軟な設定方法を提供し、複数のウェイクアップモードに対応します。

- **モード 0 （UART_WK_MODE_ACTIVE_THRESH）** - アクティブエッジしきい値ウェイクアップ （従来の API の機能に対応します）
- **モード 1 （UART_WK_MODE_FIFO_THRESH）** - RX FIFO しきい値ウェイクアップ
- **モード 2 （UART_WK_MODE_START_BIT）** - スタートビット検出ウェイクアップ
- **モード 3 （UART_WK_MODE_CHAR_SEQ）** - 文字シーケンス検出ウェイクアップ

**移行例:**

以前のコード:

.. code-block:: c

    // Set wakeup threshold
    ESP_ERROR_CHECK(uart_set_wakeup_threshold(UART_NUM_0, 3));
    ESP_ERROR_CHECK(esp_sleep_enable_uart_wakeup(UART_NUM_0));

    // Get wakeup threshold
    int threshold;
    ESP_ERROR_CHECK(uart_get_wakeup_threshold(UART_NUM_0, &threshold));

新しいコード:

.. code-block:: c

    #include "driver/uart_wakeup.h"

    // Configure active edge threshold wakeup mode (corresponds to legacy API functionality)
    uart_wakeup_cfg_t wakeup_cfg = {
        .wakeup_mode = UART_WK_MODE_ACTIVE_THRESH,
        .rx_edge_threshold = 3,  // Corresponds to the wakeup_threshold parameter of the legacy API
    };
    ESP_ERROR_CHECK(uart_wakeup_setup(UART_NUM_0, &wakeup_cfg));
    ESP_ERROR_CHECK(esp_sleep_enable_uart_wakeup(UART_NUM_0));

    // Note: The new API does not have a direct corresponding get function
    // If you need to get the current configuration, you should save the configuration value yourself

主な変更
^^^^^^^^^^^^

1. **API の置き換え**:
   - :cpp:func:`uart_set_wakeup_threshold` → :cpp:func:`uart_wakeup_setup`
   - :cpp:func:`uart_get_wakeup_threshold` → 削除

2. **設定方法**:
   - 従来の API は、単純な整数パラメータを使います
   - 新しい API は :cpp:type:`uart_wakeup_cfg_t` 構造体を使い、複数のウェイクアップモードに対応します

3. **ヘッダーファイル**:
   - 新しい API は、``driver/uart_wakeup.h`` ヘッダーファイルのインクルードが必要です

4. **機能の拡張**:
   - 新しい API は複数のウェイクアップモードに対応し、チップの能力に応じて選べます
   - 各ウェイクアップモードが使えるかどうかは、チップの SoC 能力 （``SOC_UART_WAKEUP_SUPPORT_XXX_MODE`` マクロで判定します） によります

注意事項
^^^^^^^^^^^^

- 従来の API はモード 0 （アクティブエッジしきい値ウェイクアップ） だけに対応します。移行するときは、``wakeup_mode = UART_WK_MODE_ACTIVE_THRESH`` を設定するだけで済みます
- 新しい API の ``rx_edge_threshold`` パラメータは、従来の API の ``wakeup_threshold`` パラメータと同じ意味です
- 実行時に現在のウェイクアップ設定を取得する必要がある場合は、:cpp:func:`uart_wakeup_setup` を呼ぶときに設定値を保存することを推奨します
- チップによって対応するウェイクアップモードが異なることがあります。:ref:`UART ウェイクアップ （ライトスリープのみ） <uart_wakeup_light_sleep>` の節を参照してください。
