*************
周辺機能 API
*************

:link_to_translation:`en:[English]`

UART、SPI、I2C、I2S、LEDC、ADC、RMT、SDMMC、SD SPI、SPI フラッシュ、LCD、タッチセンサー、パルスカウンタ、温度センサー、汎用タイマ、MCPWM、専用 GPIO、TWAI、GPIO、HMAC、RSA デジタル署名、および ESP32-S3 の LCD_CAM を使うカメラコントローラーを日本語にしています。USB Serial/JTAG と USB OTG のコンソールは API ガイド側にあります。USB デバイススタックと USB ホストの説明は esp-usb のドキュメントです。ここにない周辺機能は英語版を参照してください。

.. toctree::
   :maxdepth: 1

   GPIO <gpio>
   UART <uart>
   SPI マスター <spi_master>
   SPI スレーブ <spi_slave>
   SPI スレーブ半二重 <spi_slave_hd>
   SPI の機能 <spi_features>
   SPI フラッシュ <spi_flash/index>
   TWAI <twai>
   I2C <i2c>
   I2S <i2s>
   LEDC <ledc>
   ADC <adc/index>
   RMT <rmt>
   SD/MMC ホスト <sdmmc_host>
   SD SPI ホスト <sdspi_host>
   SD SPI の共有 <sdspi_share>
   SD のプルアップ <sd_pullup_requirements>
   LCD <lcd/index>
   静電容量式タッチセンサー <cap_touch_sens>
   パルスカウンタ <pcnt>
   温度センサー <temp_sensor>
   汎用タイマ <gptimer>
   MCPWM <mcpwm/index>
   専用 GPIO <dedic_gpio>
   非同期メモリコピー <async_memcpy>
   UHCI <uhci>
   シグマデルタ変調 <sdm>
   クロックツリー <clk_tree>
   カメラコントローラー <camera_driver>
   HMAC <hmac>
   RSA デジタル署名 <ds>
   USB Serial/JTAG コンソール <../../api-guides/usb-serial-jtag-console>
   USB OTG コンソール <../../api-guides/usb-otg-console>
   USB デバイススタック <https://docs.espressif.com/projects/esp-usb/en/latest/{IDF_TARGET_PATH_NAME}/usb_device.html>
   USB ホスト <https://docs.espressif.com/projects/esp-usb/en/latest/{IDF_TARGET_PATH_NAME}/usb_host.html>
   英語版の周辺機能 API <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/index.html>

この API のコード例は、ESP-IDF の :example:`peripherals` ディレクトリにあります。
