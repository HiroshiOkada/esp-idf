LCD
===

:link_to_translation:`en:[English]`

はじめに
--------

ESP チップは、市販の一般的な LCD が必要とする、さまざまなタイミングを生成できます。SPI LCD、I2C LCD、パラレル LCD（Intel 8080）、RGB/SRGB LCD、MIPI DSI LCD などです。``esp_lcd`` コンポーネントは、これらを統一した方法で扱う抽象ドライバーフレームワークを提供します。

一般的な LCD は、主に 2 つのプレーンで構成されます。

* **制御プレーン**: LCD デバイスコントローラの内部レジスタを読み書きするプレーンです。ホストは、LCD の電源を初期化したり、ガンマ補正を行ったりするときに、通常このプレーンを使います。
* **データプレーン**: ピクセルデータを LCD デバイスへ送るプレーンです。

機能の概要
----------

``esp_lcd`` では、データプレーンと制御プレーンのどちらも :cpp:type:`esp_lcd_panel_handle_t` 型で表します。

LCD によっては、この 2 つのプレーンが 1 つにまとまっていることがあります。この構成では、ピクセルデータは制御プレーン経由で送られ、データプレーンと同じような働きをします。SPI LCD や I2C LCD では、このまとめ方が一般的です。

制御プレーンを別に持たない LCD もあります。たとえば一部の RGB LCD は、電源投入後に必要な初期化を自動で実行します。その場合、ホストが行うのは、データプレーン経由でピクセルデータを送り続けることだけです。複数のインターフェースに同時対応する LCD では、RGB モードを有効にするために、ホストが制御プレーン（SPI インターフェースに基づくコマンドなど）から特定のコマンドを送ります。

この文書では、LCD の種類ごとに、ここまで述べた制御プレーンとデータプレーンを作る方法を説明します。

.. toctree::
    :maxdepth: 1

    spi_lcd
    I2C LCD（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/lcd/i2c_lcd.html>
    i80_lcd
    rgb_lcd
    MIPI DSI LCD（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/lcd/dsi_lcd.html>
    パラレル LCD（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/lcd/parl_lcd.html>

.. note::

    ESP-IDF が最初から提供する LCD デバイスコントローラのドライバーは、ST7789 など一部だけです。ほかのドライバーは `ESP コンポーネントレジストリ <https://components.espressif.com/components?q=esp_lcd>`__ にあります。

LCD 制御パネルの操作
--------------------

* :cpp:func:`esp_lcd_panel_reset` は、LCD 制御パネルをリセットできます。
* :cpp:func:`esp_lcd_panel_init` は、制御パネルの基本的な初期化を行います。メーカー固有の初期化をさらに行う場合は、:ref:`steps_add_manufacture_init` を参照してください。
* :cpp:func:`esp_lcd_panel_swap_xy` と :cpp:func:`esp_lcd_panel_mirror` を組み合わせると、LCD 画面の回転やミラーができます。
* :cpp:func:`esp_lcd_panel_disp_on_off` は、フレームバッファから LCD 画面への出力経路を断つことで、画面の表示をオンまたはオフにします。これは LCD のバックライトを制御するものではありません。バックライトの制御は ``esp_lcd`` ドライバーの範囲外です。
* :cpp:func:`esp_lcd_panel_disp_sleep` は、スリープモードに入ることで LCD 画面の消費電力を下げます。内部のフレームバッファは保持されます。

LCD データパネルの操作
----------------------

* :cpp:func:`esp_lcd_panel_reset` は、LCD データパネルをリセットできます。
* :cpp:func:`esp_lcd_panel_init` は、データパネルの基本的な初期化を行います。
* :cpp:func:`esp_lcd_panel_draw_bitmap` は、ユーザーの描画バッファを LCD 画面へ転送する関数です。転送先の描画ウィンドウを設定できます。描画バッファは 1 次元配列で、各行のあいだにストライドがないことを想定しています。
* :cpp:func:`esp_lcd_panel_draw_bitmap_2d` は、ユーザーの描画バッファを LCD 画面へ転送する関数です。転送元と転送先の描画ウィンドウを設定できます。描画バッファは 2 次元配列、または各行のあいだにストライドがない 1 次元配列にできます。

フレームバッファの高度なデバッグ
--------------------------------

高度なデバッグでは、ESP-IDF は GDB セッションで ``idf-drivers-gdb`` Python パッケージを読み込めます。このパッケージは ``framebuffer_display`` コマンドを提供し、ターゲットの LCD フレームバッファメモリを読み取って、ホスト側に描画します。

パネルに期待した画像が出ないとき、フレームバッファの内容がすでに誤っているのか、問題が LCD インターフェースのタイミング、GPIO の配線、パネルの初期化、色フォーマットの設定にあるのかを確認するのに役立ちます。

インストール手順、対応しているピクセルフォーマット、コマンドの構文、例、トラブルシューティングは、`idf-drivers-gdb パッケージのドキュメント <https://pypi.org/project/idf-drivers-gdb/>`__ を参照してください。

.. _steps_add_manufacture_init:

メーカー固有の初期化を追加する手順
----------------------------------

ESP-IDF の LCD コントローラードライバー（st7789 など）は、:cpp:func:`esp_lcd_panel_init` で基本的な初期化だけを行い、ほとんどの設定は既定値のままです。一部の LCD モジュールは、正常に表示する前に、メーカー固有の設定をまとめて行う必要があります。これらの設定には、通常、ガンマや電源電圧などが含まれます。メーカー固有の初期化を追加する場合は、次の手順に従ってください。

.. code:: c

    esp_lcd_panel_reset(panel_handle);
    esp_lcd_panel_init(panel_handle);
    // set extra configurations e.g., gamma control
    // with the underlying IO handle
    // please consult your manufacturer for special commands and corresponding values
    esp_lcd_panel_io_tx_param(io_handle, GAMMA_CMD, (uint8_t[]) {
           GAMMA_ARRAY
        }, N);
    // turn on the display
    esp_lcd_panel_disp_on_off(panel_handle, true);

アプリケーション例
------------------

.. list::

    * :example:`peripherals/lcd/tjpgd` は、JPEG 画像をデコードして SPI インターフェースの LCD に表示し、画像を定期的に回転する方法を示します。
    :SOC_GPSPI_SUPPORTED: * :example:`peripherals/lcd/spi_lcd_touch` は、同じ SPI バス上の LCD とタッチパネルを駆動し、LVGL ライブラリで簡単な GUI を表示する方法を示します。
    :SOC_LCD_I80_SUPPORTED: * :example:`peripherals/lcd/i80_controller` は、LVGL ライブラリを ``esp_lcd`` ドライバー層へ移植して GUI を作る方法を示します。
    :SOC_LCD_RGB_SUPPORTED: * :example:`peripherals/lcd/rgb_panel` は、RGB パネルドライバーをインストールし、LVGL ライブラリを基に画面へ散布図を表示する方法を示します。
    :SOC_I2C_SUPPORTED: * :example:`peripherals/lcd/i2c_oled` は、``esp_lcd`` コンポーネントの SSD1306 パネルドライバーを使い、LVGL ライブラリの移植を助け、OLED 画面にスクロールする文字を表示する方法を示します。
    :SOC_MIPI_DSI_SUPPORTED: * :example:`peripherals/lcd/mipi_dsi` は、MIPI DSI LCD ドライバーをインストールする一般的な手順を示し、画面に LVGL ウィジェットを表示します。
    :SOC_MIPI_DSI_SUPPORTED: * :example:`peripherals/lcd/dsi_hdmi_bridge` は、MIPI DSI から HDMI へのブリッジ経由で HDMI ディスプレイを駆動し、全画面の LVGL UI を表示する方法を示します。
    :SOC_PARLIO_LCD_SUPPORTED: * :example:`peripherals/lcd/parlio_simulate` は、パラレル IO 周辺機能を使って SPI または I80 インターフェースの LCD を駆動する方法を示します。


API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/lcd/index.html>`_
