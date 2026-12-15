周辺機能
==========

:link_to_translation:`en:[English]`

ドライバー
------------

他のコンポーネントからドライバーへの依存をより細かい粒度で制御するため、``driver`` コンポーネント配下にあった元のペリフェラルドライバーは、個別のコンポーネントに分割されました。

- `esp_driver_gptimer` - 汎用タイマーのドライバー
- `esp_driver_pcnt` - パルスカウンタのドライバー
- `esp_driver_gpio` - GPIO のドライバー
- `esp_driver_spi` - GPSPI のドライバー
- `esp_driver_mcpwm` - モータ制御 PWM のドライバー
- `esp_driver_sdmmc` - SDMMC のドライバー
- `esp_driver_sdspi` - SDSPI のドライバー
- `esp_driver_sdio` - SDIO のドライバー
- `esp_driver_ana_cmpr` - アナログコンパレータのドライバー
- `esp_driver_i2s` - I2S のドライバー
- `esp_driver_dac` - DAC のドライバー
- `esp_driver_rmt` - RMT のドライバー
- `esp_driver_tsens` - 温度センサーのドライバー
- `esp_driver_sdm` - シグマデルタ変調器のドライバー
- `esp_driver_i2c` - I2C のドライバー
- `esp_driver_uart` - UART のドライバー
- `esp_driver_ledc` - LEDC のドライバー
- `esp_driver_parlio` - パラレル IO のドライバー
- `esp_driver_usb_serial_jtag` - USB_SERIAL_JTAG のドライバー

互換性のため、元の ``driver`` コンポーネントは、これらの `esp_driver_xyz` コンポーネントを公開依存関係として登録することで、引き続きすべてをまとめたコンポーネントとして扱われます。つまり、既存プロジェクトの CMake ファイルを変更する必要はありませんが、プロジェクトが依存する特定のペリフェラルドライバーを指定できるようになりました。

以前は、メモリ空間における一部のドライバー関数のリンク位置を指定するために **linker.lf** を使っていたかもしれません。しかし、ドライバーファイルの場所が移動したため、**linker.lf** ファイルをそれに合わせて変更する必要があります。例えば、次のエントリを含む linker.lf ファイルは次のとおりです。

.. code-block:: none

    [mapping:my_mapping_scheme]
    archive: libdriver.a
    entries:
        gpio (noflash)

次のように変更してください。

.. code-block:: none

    [mapping:my_mapping_scheme]
    archive: libesp_driver_gpio.a
    entries:
        gpio (noflash)


セキュアエレメント
--------------------

ATECC608A セキュアエレメントのインターフェース例は、GitHub 上の `ESP Cryptoauthlib リポジトリ <https://github.com/espressif/esp-cryptoauthlib/tree/master/examples/atecc608_ecdsa>`_ へ移動しました。

この例は、ESP コンポーネントレジストリの `esp-cryptoauthlib <https://components.espressif.com/component/espressif/esp-cryptoauthlib>`_ の一部でもあります。

I2S
-----

DMA バッファの二次ポインタは使い方が煩雑なため、コールバックイベント :cpp:type:`i2s_event_data_t` の ``data`` フィールドは非推奨になりました。代わりに、新しく追加された一次ポインタ ``dma_buf`` を使ってください。
