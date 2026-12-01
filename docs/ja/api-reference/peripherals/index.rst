*************
周辺機能 API
*************

:link_to_translation:`en:[English]`

GPIO と、ESP32-S3 の LCD_CAM を使うカメラコントローラーを日本語にしています。USB Serial/JTAG と USB OTG のコンソールは API ガイド側にあります。USB デバイススタックと USB ホストの説明は esp-usb のドキュメントです。その他の周辺機能は英語版を参照してください。

.. toctree::
   :maxdepth: 1

   GPIO <gpio>
   カメラコントローラー <camera_driver>
   USB Serial/JTAG コンソール <../../api-guides/usb-serial-jtag-console>
   USB OTG コンソール <../../api-guides/usb-otg-console>
   USB デバイススタック <https://docs.espressif.com/projects/esp-usb/en/latest/{IDF_TARGET_PATH_NAME}/usb_device.html>
   USB ホスト <https://docs.espressif.com/projects/esp-usb/en/latest/{IDF_TARGET_PATH_NAME}/usb_host.html>
   英語版の周辺機能 API <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/index.html>

この API のコード例は、ESP-IDF の :example:`peripherals` ディレクトリにあります。
