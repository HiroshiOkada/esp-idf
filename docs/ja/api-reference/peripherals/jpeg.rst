JPEG エンコーダーとデコーダー
=============================

:link_to_translation:`en:[English]`

はじめに
--------

JPEG はデジタル画像、特にデジタル写真でよく使われる可逆性のない圧縮方式です。圧縮レベルは画像サイズと圧縮品質の変化に応じて変わります。JPEG は一般に、画質の目に見える劣化をほとんど伴わずに約 10:1 の圧縮を達成します。

{IDF_TARGET_NAME} の JPEG コーデックは JPEG ベースライン標準に基づく画像コーデックで、画像の圧縮および伸長により、画像伝送に必要な帯域や画像保存に必要な容量を削減し、高解像度画像の処理を可能にします。ただし、コーデックエンジンは一度にエンコーダーまたはデコーダーのどちらか一方としてしか動作できない点に注意してください。

JPEG コーデックのハードウェア機能の詳細は、{IDF_TARGET_NAME} テクニカルリファレンスマニュアルの `JPEG codec <{IDF_TARGET_TRM_EN_URL}#jpegcodec>`__ 節を参照してください。

機能の概要
----------

この文書では次の節を扱います。

-  :ref:`jpeg-resource-allocation` - 適切な設定で JPEG リソースを割り当てる方法を説明します。動作が終わったリソースを解放する方法も含みます。
-  :ref:`jpeg-finite-state-machine` - JPEG のワークフローを説明します。jpeg ドライバーが内部リソースをどう使い、ソフトウェア処理がどう進むかを紹介します。
-  :ref:`jpeg-decoder-engine` - JPEG デコーダーエンジンの動作を説明します。デコーダーエンジン関数で画像をデコードする方法（jpg 形式から raw 形式へ）を紹介します。
-  :ref:`jpeg-encoder-engine` - JPEG エンコーダーエンジンの動作を説明します。エンコーダーエンジン関数で画像をエンコードする方法（raw 形式から jpg 形式へ）を紹介します。
-  :ref:`jpeg-performance-overview` - エンコーダーとデコーダーの性能を説明します。
-  :ref:`jpeg-pixel-storage-layout` - 本 JPEG デコーダーとエンコーダーで必要な色空間の並びの概要を説明します。
-  :ref:`jpeg-thread-safety` - ドライバーがスレッドセーフであることを保証する API を列挙します。
-  :ref:`jpeg-power-management` - 消費電力の観点から JPEG ドライバーがどう影響を受けるかを説明します。
-  :ref:`jpeg-flash-encryption` - フラッシュ／PSRAM 暗号化が有効なときに JPEG コーデックを正しく使う方法を説明します。
-  :ref:`jpeg-kconfig-options` - ドライバーに異なる効果をもたらす対応 Kconfig オプションを列挙します。

.. _jpeg-resource-allocation:

リソースの割り当て
^^^^^^^^^^^^^^^^^^

JPEG デコーダーエンジンのインストール
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

JPEG デコーダーエンジンには、:cpp:type:`jpeg_decode_engine_cfg_t` で指定する設定が必要です。

:cpp:type:`jpeg_decode_engine_cfg_t` の設定を指定したら、:cpp:func:`jpeg_new_decoder_engine` を呼んで JPEG デコーダーエンジルを割り当て、初期化できます。正常に動作すると、この関数は JPEG デコーダーハンドルを返します。次のコードを参考にできます。

.. code:: c

    jpeg_decoder_handle_t decoder_engine;

    jpeg_decode_engine_cfg_t decode_eng_cfg = {
        .intr_priority = 0,
        .timeout_ms = 40,
    };

    ESP_ERROR_CHECK(jpeg_new_decoder_engine(&decode_eng_cfg, &decoder_engine));


JPEG デコーダーエンジンのアンインストール
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

以前インストールした JPEG エンジンが不要になった場合は、:cpp:func:`jpeg_del_decoder_engine` を呼んでリソースを解放し、基盤ハードウェアを解放することを推奨します。

.. code:: c

    ESP_ERROR_CHECK(jpeg_del_decoder_engine(decoder_engine));

JPEG エンコーダーエンジンのインストール
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

JPEG エンコーダーエンジンには、:cpp:type:`jpeg_encode_engine_cfg_t` で指定する設定が必要です。

:cpp:type:`jpeg_encode_engine_cfg_t` の設定を指定したら、:cpp:func:`jpeg_new_encoder_engine` を呼んで JPEG エンコーダーエンジルを割り当て、初期化できます。正常に動作すると、この関数は JPEG エンコーダーハンドルを返します。次のコードを参考にできます。

.. code:: c

    jpeg_encoder_handle_t encoder_engine;

    jpeg_encode_engine_cfg_t encode_eng_cfg = {
        .intr_priority = 0,
        .timeout_ms = 40,
    };

    ESP_ERROR_CHECK(jpeg_new_encoder_engine(&encode_eng_cfg, &encoder_engine));

JPEG エンコーダーエンジンのアンインストール
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

以前インストールした JPEG エンジンが不要になった場合は、:cpp:func:`jpeg_del_encoder_engine` を呼んでリソースを解放し、基盤ハードウェアを解放することを推奨します。

.. code:: c

    ESP_ERROR_CHECK(jpeg_del_encoder_engine(encoder_engine));

.. _jpeg-finite-state-machine:

有限状態機械
^^^^^^^^^^^^

JPEG ドライバーのハードウェアリソースの使い方と処理ワークフローを次の図に示します。

.. figure:: ../../../_static/diagrams/jpeg/jpeg_workflow.png
    :align: center
    :alt: JPEG 有限状態機械

    JPEG 有限状態機械

.. _jpeg-decoder-engine:

JPEG デコーダーエンジン
^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`jpeg_new_decoder_engine` で JPEG デコーダードライバーをインストールした後、{IDF_TARGET_NAME} は :cpp:func:`jpeg_decoder_process` により JPEG 画像のデコードの準備ができます。:cpp:func:`jpeg_decoder_process` は、:cpp:type:`jpeg_decode_cfg_t` という設定可能なパラメータにより、さまざまな種類の画像のデコードに柔軟に対応します。

さらに、JPEG デコーダー API には、指定した画像の基本情報を取得するヘルパー関数があります。:cpp:func:`jpeg_decoder_get_info` を呼ぶと、:cpp:func:`jpeg_decoder_get_info` という画像情報構造体が返されます。画像の基本情報が既に分かっている場合、この関数を呼ぶ必要はありません。

本ドライバーが対応する形式変換を下表に示します。

.. list-table::
    :header-rows: 1
    :widths: 50 50
    :align: center

    * - 圧縮済み画像の形式
      - 伸長後の形式
    * - YUV444
      - RGB565/RGB888
    * - YUV422
      - RGB565/RGB888
    * - YUV420
      - RGB565/RGB888
    * - GRAY
      - GRAY

全体として、次のコードを参考にできます。このコードは 1080×1920 の画像をデコードします。

.. code:: c

    jpeg_decode_cfg_t decode_cfg_rgb = {
        .output_format = JPEG_DECODE_OUT_FORMAT_RGB888,
        .rgb_order = JPEG_DEC_RGB_ELEMENT_ORDER_BGR,
    };

    size_t rx_buffer_size;

    jpeg_decode_memory_alloc_cfg_t rx_mem_cfg = {
        .buffer_direction = JPEG_DEC_ALLOC_OUTPUT_BUFFER,
    };

    const uint8_t *bit_stream = embedded_jpeg_start;
    uint8_t *out_buf = (uint8_t*)jpeg_alloc_decoder_mem(1920 * 1088 * 3, &rx_mem_cfg, &rx_buffer_size);

    jpeg_decode_picture_info_t header_info;
    ESP_ERROR_CHECK(jpeg_decoder_get_info(bit_stream, bit_stream_size, &header_info));
    uint32_t out_size = 0;
    ESP_ERROR_CHECK(jpeg_decoder_process(decoder_engine, &decode_cfg_rgb, bit_stream, bit_stream_size, out_buf, &out_size));


このドライバーをより正確に使うためのヒントをいくつか示します。

1. 上記コードでは、出力バッファ ``out_buf`` がドライバーのアライメント要件を満たすようにしてください。アライメントされたサイズとアドレスのバッファ割り当てに :cpp:func:`jpeg_alloc_decoder_mem` ヘルパー関数を使えます。

2. ``bit_stream`` の内容は、:cpp:func:`jpeg_decoder_process` が戻るまで変更しないでください。この入力バッファは、フラッシュにマップされた組み込みデータなど、呼び出し全体を通じて読み取り可能な任意のメモリ領域から直接供給できます。

3. ソース JPEG が YUV420 または YUV422 サンプリングを使う場合、デコード後の出力寸法は 16 ピクセル境界までパディングされることがあります。例えば、可視画像サイズが 1080×1920 の場合、デコーダーは 1088×1920 ピクセル分の出力バッファサイズを要求することがあります。これは JPEG のブロックレイアウトに起因するため、可視の幅と高さだけでなく、パディング後の画像に十分な出力バッファメモリを用意してください。

.. _jpeg-encoder-engine:

JPEG エンコーダーエンジン
^^^^^^^^^^^^^^^^^^^^^^^^^

:cpp:func:`jpeg_new_encoder_engine` で JPEG エンコーダードライバーをインストールした後、{IDF_TARGET_NAME} は :cpp:func:`jpeg_encoder_process` により JPEG 画像のエンコードの準備ができます。:cpp:func:`jpeg_encoder_process` は、:cpp:type:`jpeg_encode_cfg_t` という設定可能なパラメータにより、さまざまな種類の画像の処理に柔軟に対応します。

本ドライバーが対応する形式変換を下表に示します。

.. list-table::
    :header-rows: 1
    :widths: 50 50
    :align: center

    * - 元画像の形式
      - ダウンサンプリング方式
    * - RGB565/RGB888
      - YUV444/YUV422/YUV420
    * - GRAY
      - GRAY


次は、組み込み raw バッファから 1280×720 の画像をエンコードするコード例です。

.. code:: c

    size_t raw_size_720p = EXAMPLE_WIDTH * EXAMPLE_HEIGHT * 3; /* 1280x720 bgr24 frame */
    jpeg_encode_cfg_t enc_config = {
        .src_type = JPEG_ENCODE_IN_FORMAT_RGB888,
        .sub_sample = JPEG_DOWN_SAMPLING_YUV422,
        .image_quality = 80,
        .width = 1280,
        .height = 720,
        .pixel_reverse = false, // Whether to reverse the pixel order of the input image, or pixel order detail please refer to technical reference manual
    };

    jpeg_encode_memory_alloc_cfg_t rx_mem_cfg = {
        .buffer_direction = JPEG_ENC_ALLOC_OUTPUT_BUFFER,
    };
    size_t jpg_buffer_size = 0;
    uint8_t *jpg_buf_720p = (uint8_t*)jpeg_alloc_encoder_mem(raw_size_720p / 10, &rx_mem_cfg, &jpg_buffer_size);
    if (jpg_buf_720p == NULL) {
        ESP_LOGE(TAG, "alloc jpg_buf_720p error");
        return;
    }

    /* The current JPEG encoder input path expects BGR24-style raw bytes for
     * JPEG_ENCODE_IN_FORMAT_RGB888. The embedded asset can be read directly
     * from flash as long as it remains valid until this call returns. */
    ESP_ERROR_CHECK(jpeg_encoder_process(jpeg_handle, &enc_config, embedded_bgr24_start, raw_size_720p, jpg_buf_720p, jpg_buffer_size, &jpg_size_720p));

このドライバーをより正確に使うためのヒントをいくつか示します。

1. 上記コードでは、出力バッファ ``jpg_buf_720p`` は :cpp:func:`jpeg_alloc_encoder_mem` の呼び出しで割り当てる必要があります。JPEG ビットストリームバッファはドライバーのアライメント要件を満たす必要があるためです。

2. ``embedded_bgr24_start`` が指す内容は、:cpp:func:`jpeg_encoder_process` が戻るまで変更しないでください。この入力バッファは、フラッシュにマップされた組み込みデータなど、呼び出し全体を通じて読み取り可能な別のメモリ領域から供給できます。

3. :cpp:enumerator:`JPEG_ENCODE_IN_FORMAT_RGB888` では、現在のドライバーは raw 入力バイトを BGR24 形式のレイアウトで期待します。RGB24 の raw データを与えると、エンコードされた JPEG で赤と青のチャネルが入れ替わります。

4. 圧縮比は選択した ``image_quality`` と画像内容自体に依存します。一般に ``image_quality`` を高くすると画質は向上しますが、圧縮比は小さくなります。画像内容について具体的な指針を示すのは難しいため、本ドキュメントの範囲外です。一般にベースライン JPEG の圧縮比は 40:1 から 10:1 程度の範囲で変わります。実際の状況を考慮してください。

.. _jpeg-performance-overview:

性能の概要
^^^^^^^^^^

この節ではデコーダーとエンコーダーのいくらかの計測値を示します。下表のデータは、ランダムに選んだ画像断片を 50 回デコードまたはエンコードしたときの平均値です。すべてのテストは CPU 周波数 360 MHz、SPI RAM クロック周波数 200 MHz で実施しました。本テストでは JPEG 関連コードのみを実行し、他のモジュール（USB カメラなど）は関与しません。

デコーダーとエンコーダーともに CPU への関与は大きくありません。ヘッダー解析だけが CPU リソースを使います。DCT、量子化、ハフマン符号化／復号など JPEG 圧縮に関する計算はすべてハードウェアで行われます。

JPEG デコーダーの性能
~~~~~~~~~~~~~~~~~~~~~

.. only:: esp32p4

  .. list-table::
      :header-rows: 1
      :widths: 25 25 25 25 25
      :align: center

      * - JPEG Height
        - JPEG Width
        - Pixel Format in [#]_
        - Pixel Format out [#]_
        - Performance (fps)
      * - 1080
        - 1920
        - YUV422
        - RGB888/RGB565
        - 48
      * - 720
        - 1280
        - YUV422
        - RGB888/RGB565
        - 109
      * - 480
        - 800
        - YUV422
        - RGB888/RGB565
        - 253
      * - 480
        - 640
        - YUV422
        - RGB888/RGB565
        - 307
      * - 480
        - 320
        - YUV422
        - RGB888/RGB565
        - 571
      * - 720
        - 1280
        - GRAY
        - GRAY
        - 161

  .. [#] Format of the already compressed image
  .. [#] Format after decompressing

.. only:: esp32s31

  .. list-table::
      :header-rows: 1
      :widths: 25 25 25 25 25
      :align: center

      * - JPEG Height
        - JPEG Width
        - Pixel Format in [#]_
        - Pixel Format out [#]_
        - Performance (fps)
      * - 1080
        - 1920
        - YUV422
        - RGB888/RGB565
        - 28
      * - 720
        - 1280
        - YUV422
        - RGB888/RGB565
        - 62
      * - 480
        - 800
        - YUV422
        - RGB888/RGB565
        - 138
      * - 480
        - 320
        - YUV422
        - RGB888/RGB565
        - 286
      * - 720
        - 1280
        - GRAY
        - GRAY
        - 96

  .. [#] Format of the already compressed image
  .. [#] Format after decompressing

JPEG エンコーダーの性能
~~~~~~~~~~~~~~~~~~~~~~~

.. only:: esp32p4

  .. list-table::
      :header-rows: 1
      :widths: 25 25 25 25 25
      :align: center

      * - JPEG Height
        - JPEG Width
        - Pixel Format in [#]_
        - Pixel Format out [#]_
        - Performance (fps)
      * - 1080
        - 1920
        - RGB888
        - YUV422
        - 26
      * - 1080
        - 1920
        - RGB565
        - YUV422
        - 36
      * - 1080
        - 1920
        - RGB565
        - YUV420
        - 40
      * - 1080
        - 1920
        - RGB565
        - YUV444
        - 24
      * - 1080
        - 1920
        - RGB888
        - YUV422
        - 26
      * - 720
        - 1280
        - RGB565
        - YUV420
        - 88
      * - 720
        - 1280
        - RGB565
        - YUV444
        - 55
      * - 720
        - 1280
        - RGB565
        - YUV422
        - 81
      * - 480
        - 800
        - RGB888
        - YUV420
        - 142
      * - 640
        - 800
        - RGB888
        - YUV420
        - 174
      * - 480
        - 320
        - RGB888
        - YUV420
        - 315
      * - 720
        - 1280
        - GRAY
        - GRAY
        - 163

  .. [#] Format of Original Image
  .. [#] Down sampling method

.. only:: esp32s31

  .. list-table::
      :header-rows: 1
      :widths: 25 25 25 25 25
      :align: center

      * - JPEG Height
        - JPEG Width
        - Pixel Format in [#]_
        - Pixel Format out [#]_
        - Performance (fps)
      * - 1080
        - 1920
        - RGB888
        - YUV422
        - 21
      * - 1080
        - 1920
        - RGB565
        - YUV422
        - 21
      * - 1080
        - 1920
        - RGB565
        - YUV420
        - 25
      * - 720
        - 1280
        - RGB565
        - YUV420
        - 62
      * - 720
        - 1280
        - RGB565
        - YUV422
        - 47
      * - 480
        - 800
        - RGB888
        - YUV444
        - 74
      * - 480
        - 800
        - RGB888
        - YUV422
        - 108
      * - 480
        - 800
        - RGB888
        - YUV420
        - 126
      * - 480
        - 320
        - RGB888
        - YUV444
        - 173
      * - 480
        - 320
        - RGB888
        - YUV422
        - 241
      * - 480
        - 320
        - RGB888
        - YUV420
        - 273
      * - 720
        - 1280
        - GRAY
        - GRAY
        - 92

  .. [#] Format of Original Image
  .. [#] Down sampling method

.. _jpeg-pixel-storage-layout:

異なるカラーフォーマットのピクセル格納レイアウト
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

本ガイドで説明するエンコーダーとデコーダーは同じ非圧縮 raw 画像形式（RGB、YUV）を使います。したがって、この節ではエンコーダーとデコーダーを分けて説明しません。以下の形式のピクセルレイアウトは、エンコーダーの入力方向とデコーダーの出力方向（対応している場合）に適用されます。具体的なピクセルレイアウトを次の図に示します。

RGB888
~~~~~~

次の図では、各小さなブロックは 1 ビットを意味します。

.. figure:: ../../../_static/diagrams/jpeg/rgb888.png
    :align: center
    :alt: RGB888 ピクセル順

    RGB888 ピクセル順

RGB888 では、:cpp:member:`jpeg_decode_cfg_t::rgb_order` によりピクセルを ``RGB`` 順に設定できます。

.. figure:: ../../../_static/diagrams/jpeg/rgb888_bigendian.png
    :align: center
    :alt: RGB888 ピクセル（ビッグエンディアン）順

    RGB888 ピクセル（ビッグエンディアン）順

RGB565
~~~~~~

次の図では、各小さなブロックは 1 ビットを意味します。

.. figure:: ../../../_static/diagrams/jpeg/rgb565.png
    :align: center
    :alt: RGB565 ピクセル順

    RGB565 ピクセル順

RGB565 では、:cpp:member:`jpeg_decode_cfg_t::rgb_order` によりピクセルを ``RGB`` 順に設定できます。

.. figure:: ../../../_static/diagrams/jpeg/rgb565_bigendian.png
    :align: center
    :alt: RGB565 ピクセル（ビッグエンディアン）順

    RGB565 ピクセル（ビッグエンディアン）順

YUV444
~~~~~~

次の図では、各小さなブロックは 1 バイトを意味します。

.. figure:: ../../../_static/diagrams/jpeg/yuv444.png
    :align: center
    :alt: YUV444 ピクセル順

    YUV444 ピクセル順

YUV422
~~~~~~

次の図では、各小さなブロックは 1 バイトを意味します。

.. figure:: ../../../_static/diagrams/jpeg/yuv422.png
    :align: center
    :alt: YUV422 ピクセル順

    YUV422 ピクセル順

YUV420
~~~~~~

次の図では、各小さなブロックは 1 バイトを意味します。

.. figure:: ../../../_static/diagrams/jpeg/yuv420.png
    :align: center
    :alt: YUV420 ピクセル順

    YUV420 ピクセル順

.. _jpeg-thread-safety:

スレッドセーフ
^^^^^^^^^^^^^^

ファクトリ関数 :cpp:func:`jpeg_new_decoder_engine`、:cpp:func:`jpeg_decoder_get_info`、:cpp:func:`jpeg_decoder_process`、:cpp:func:`jpeg_del_decoder_engine` は、ドライバーによりスレッドセーフが保証されています。つまり、追加のロック保護なしに異なる RTOS タスクから呼び出せます。

.. _jpeg-power-management:

電源管理
^^^^^^^^

電源管理が有効なとき（``CONFIG_PM_ENABLE`` がオンのとき）、システムはライトスリープに入るために JPEG のソースクロックを調整または停止する必要があり、JPEG デコーダーまたはエンコーダーの処理が変わる可能性があります。これによりハードウェア計算で予期しない動作が起こることがあります。このような問題を防ぐため、JPEG エンコーダーまたはデコーダーの動作中はライトスリープへの移行が無効になります。

ユーザーが JPEG でデコードまたはエンコードしているとき（:cpp:func:`jpeg_encoder_process` または :cpp:func:`jpeg_decoder_process` を呼んでいるとき）、ドライバーは電源管理ロックを :cpp:enumerator:`esp_pm_lock_type_t::ESP_PM_CPU_FREQ_MAX` に設定して取得することを保証します。エンコードまたはデコードが終わると、ドライバーはロックを解放し、システムはライトスリープに入れます。

.. _jpeg-flash-encryption:

暗号化環境での使用
^^^^^^^^^^^^^^^^^^

JPEG コーデックは 2D-DMA 経由でデータを移動し、JPEG コーデックは**暗号化されたデータを処理できません** 。したがって、PSRAM 暗号化が有効な場合、JPEG の入出力バッファは暗号化されていないメモリ領域に置く必要があります。そうでないとエンコード／デコードは失敗します。

暗号化シナリオをサポートするため、ドライバーは次を行います。

- ``CONFIG_SPIRAM_ENC_EXEMPT`` が有効なとき、:cpp:func:`jpeg_alloc_decoder_mem` と :cpp:func:`jpeg_alloc_encoder_mem` は暗号化されていない PSRAM 領域（``MALLOC_CAP_SPIRAM_NO_ENC``）から自動的にバッファを割り当てます。
- 割り当てられたバッファは、2D-DMA が要求するキャッシュラインアライメントとバイトアライメントの両方を満たします。

使用時は次に注意してください。

1. 正しいアライメントとメモリ領域を保証するため、常に :cpp:func:`jpeg_alloc_encoder_mem` / :cpp:func:`jpeg_alloc_decoder_mem` 経由でバッファを割り当てることを推奨します。

2. 暗号化されていない領域のサイズは ``CONFIG_SPIRAM_ENC_EXEMPT_SIZE`` で決まります。JPEG バッファサイズは画像解像度に依存し自動では予測できないため、実際に処理する最大画像に応じて設定してください。領域が不足すると割り当ては失敗し、``CONFIG_SPIRAM_ENC_EXEMPT_SIZE`` を拡大するよう示すエラーログが出力されます。また、この値を実際の PSRAM サイズ以上にしてはなりません。そうすると暗号化されていない領域は無効になります。

.. _jpeg-kconfig-options:

Kconfig オプション
^^^^^^^^^^^^^^^^^^

- ``CONFIG_JPEG_ENABLE_DEBUG_LOG`` は、ファームウェアのバイナリサイズが増える代わりにデバッグログを有効にするために使います。

メンテナ向け注記
----------------

JPEG ドライバーのハードウェアリソースの使い方と依存関係を次の図に示します。

.. figure:: ../../../_static/diagrams/jpeg/jpeg_drv_file_structure.png
    :align: center
    :alt: JPEG ドライバーファイル構成

    JPEG ドライバーファイル構成

アプリケーション例
------------------

- :example:`peripherals/jpeg/jpeg_decode` は、JPEG ハードウェアデコーダーで組み込み JPEG を解析し RGB888 にデコードし、raw 出力を UART 経由で base64 ストリームし、pytest で結果を検証する方法を示します。

- :example:`peripherals/jpeg/jpeg_encode` は、JPEG ハードウェアエンコーダーで組み込み 720p raw 画像をエンコードし、JPEG を UART 経由で base64 ストリームし、pytest で結果を検証する方法を示します。


API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/jpeg.html>`_
