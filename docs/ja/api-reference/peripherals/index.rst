*************
周辺機能 API
*************

:link_to_translation:`en:[English]`

UART、SPI、I2C、I2S、LEDC、ADC、RMT、SDMMC、SD SPI、SPI フラッシュ、LCD、タッチセンサー、パルスカウンタ、温度センサー、汎用タイマ、MCPWM、専用 GPIO、TWAI、GPIO、HMAC、RSA デジタル署名、および ESP32-S3 の LCD_CAM を使うカメラコントローラーを日本語にしています。アナログコンパレータ、DAC、ETM、ECDSA、Key Manager、JPEG、ISP、I3C、パラレル IO、PPA、SDIO スレーブ、LP I2S、VAD、CORDIC、BitScrambler、SM2、SM3、LDO のように、ESP32-S3 にそのハードウェアがないページも日本語にしています。該当しない ``only`` の節は、このターゲットでは表示されません。USB Serial/JTAG と USB OTG のコンソールは API ガイド側にあります。USB デバイススタックと USB ホストの説明は esp-usb のドキュメントです。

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
   アナログコンパレータ <ana_cmpr>
   非同期色変換 <async_color_convert>
   非同期 CRC <async_crc>
   BitScrambler <bitscrambler>
   CORDIC <cordic>
   DAC <dac>
   ECDSA デジタル署名 <ecdsa>
   イベントタスクマトリクス <etm>
   I3C マスター <i3c_master>
   ISP <isp>
   JPEG <jpeg>
   Key Manager <key_manager>
   LDO レギュレータ <ldo_regulator>
   LP I2S <lp_i2s>
   パラレル IO <parlio/index>
   PPA <ppa>
   SDIO スレーブ <sdio_slave>
   SM2 <sm2>
   SM3 <sm3>
   音声活動検出 <vad>
   USB Serial/JTAG コンソール <../../api-guides/usb-serial-jtag-console>
   USB OTG コンソール <../../api-guides/usb-otg-console>
   USB デバイススタック <https://docs.espressif.com/projects/esp-usb/en/latest/{IDF_TARGET_PATH_NAME}/usb_device.html>
   USB ホスト <https://docs.espressif.com/projects/esp-usb/en/latest/{IDF_TARGET_PATH_NAME}/usb_host.html>
   英語版の周辺機能 API <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/index.html>

この API のコード例は、ESP-IDF の :example:`peripherals` ディレクトリにあります。
