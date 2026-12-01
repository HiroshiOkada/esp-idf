SPI フラッシュと外部 SPI RAM の設定
====================================

:link_to_translation:`en:[English]`

このページは、SPI フラッシュと外部 SPI RAM を設定するためのガイドです。対応している周波数とモードの組み合わせ、およびエラー処理についても説明します。

用語
----

.. list-table::
    :header-rows: 1
    :widths: 20 80
    :align: center

    * - 用語
      - 定義
    * - **SPI**
      - Serial Peripheral Interface
    * - **MSPI**
      - Memory SPI Peripheral。メモリ専用の SPI ペリフェラル
    * - **SDR**
      - Single Data Transfer Rate (SDR)。STR (Single Transfer Rate) とも呼ばれます
    * - **DDR**
      - Double Data Transfer Rate (DDR)。DTR (Double Transfer Rate) とも呼ばれます
    * - **ラインモード**
      - SPI トランザクションのデータフェーズで、データの転送に使う信号の数です。たとえば 4-bit-mode では、データフェーズの速度はクロックサイクルあたり 4 ビットになります。
    * - **FxRx**
      - F はフラッシュ、R は PSRAM、x はラインモードを表します。たとえば F4R4 は、Quad フラッシュと Quad PSRAM を備えた {IDF_TARGET_NAME} を表します。

.. note::

    {IDF_TARGET_NAME} では、MSPI は SPI0/1 を指します。SPI0 と SPI1 は共通の SPI バスを共有します。メインのフラッシュと PSRAM は MSPI ペリフェラルに接続されます。CPU はキャッシュ経由でそれらにアクセスします。


.. _flash-psram-configuration:

フラッシュと PSRAM の設定方法
-----------------------------

設定メニューを開くには、``idf.py menuconfig`` を使います。

フラッシュを設定する
^^^^^^^^^^^^^^^^^^^^

フラッシュ関連の設定は、``Serial flasher config`` メニューの下にあります。

1. ボードで使っているフラッシュの種類です。Octal フラッシュの場合は ``CONFIG_ESPTOOLPY_OCT_FLASH`` を選びます。Quad フラッシュの場合は、この設定のチェックを外します。
2. フラッシュのラインモードです。``CONFIG_ESPTOOLPY_FLASHMODE`` でラインモードを選びます。ラインモードが高いほど、SPI の速度は速くなります。ラインモードについては、上の用語を参照してください。
3. フラッシュのサンプルモードです。``CONFIG_ESPTOOLPY_FLASH_SAMPLE_MODE`` でサンプルモードを選びます。DDR モードは SDR モードより高速です。SDR モードと DDR モードについては、上の用語を参照してください。
4. フラッシュの速度です。``CONFIG_ESPTOOLPY_FLASHFREQ`` でフラッシュの周波数を選びます。
5. フラッシュのサイズです。メガバイト単位のフラッシュサイズを、``CONFIG_ESPTOOLPY_FLASHSIZE`` で選びます。

PSRAM を設定する
^^^^^^^^^^^^^^^^

PSRAM を有効にするには、``CONFIG_SPIRAM`` を有効にします。関連する設定オプションが表示されるようになります。

1. ボードで使っている PSRAM の種類です。Quad または Octal の PSRAM を、``CONFIG_SPIRAM_MODE`` で選びます。
2. PSRAM の速度です。``CONFIG_SPIRAM_SPEED`` で PSRAM の周波数を選びます。

.. note::

    フラッシュと PSRAM の設定 1 は、実際のハードウェアに合わせて選んでください。

    上の残りの設定については、次の点に注意してください。

    - フラッシュと PSRAM は、同じ内部クロックを共有します。
    - Quad フラッシュが対応しているのは STR モードだけです。Octal フラッシュは、フラッシュのモデルとベンダーにより、OPI モードで STR と DTR のどちらか、または両方に対応していることがあります。
    - Quad PSRAM が対応しているのは STR モードだけです。Octal PSRAM が対応しているのは DTR モードだけです。

    そのため、フラッシュの設定 2、3、4 と、PSRAM の設定 2 を設定するときには、いくつかの制限があります。:ref:`対応しているすべてのモードと速度 <flash-psram-combination>` を参照してください。

.. note::

    Octal フラッシュを搭載したボードが、第 2 段階ブートローダーより前にリセットする場合は、:ref:`エラー処理の章 <flash-psram-error>` を参照してください。


.. _flash-psram-combination:

対応しているすべてのモードと速度
--------------------------------

.. note::

    MSPI の DDR モードでは、データは立ち上がりエッジと立ち下がりエッジの両方でサンプルされます。たとえば、フラッシュを 80 MHz かつ DDR モードに設定すると、フラッシュの最終的な速度は 160 MHz になります。これは、フラッシュを 120 MHz かつ STR モードに設定した場合より高速です。

.. important::

    120 MHz の DDR モードは実験的な機能です。次の場合にだけ表示されます。

    - ``CONFIG_IDF_EXPERIMENTAL_FEATURES`` が有効である

    上の手順を行うと、120 MHz のオプションが表示されます。

    リスク:

    チップが特定の温度で電源投入されたあと、温度が 20 ℃ を超えて上昇または下降すると、PSRAM やフラッシュへのアクセスが不規則にクラッシュします。フラッシュアクセスのクラッシュは、プログラムのクラッシュにつながります。

    20 ℃ は、完全に正確な数値ではありません。この値はチップによって変わることがあります。

.. note::

    PSRAM を 120M で動作させるには、位相点の校正アルゴリズムが必要です。位相点の設定は、起動時の温度に関係します。チップの動作中に温度が大きく上昇または下降すると、PSRAM で読み書きエラーが起きることがあります。この問題を解決するには、``CONFIG_SPIRAM_TIMING_TUNING_POINT_VIA_TEMPERATURE_SENSOR`` で、温度の値に基づく PSRAM 位相点の動的調整を有効にできます。これにより、``CONFIG_SPIRAM_TIMING_MEASURE_TEMPERATURE_INTERVAL_SECOND`` 秒ごとに温度を測定し、それに合わせて PSRAM の位相点を調整するタスクが作られます。

F8R8 のハードウェア
^^^^^^^^^^^^^^^^^^^

.. list-table::
    :header-rows: 1
    :widths: 20 30 20 30
    :align: center

    * - グループ
      - フラッシュのモード
      - グループ
      - PSRAM のモード
    * - A
      - 120 MHz DDR
      - A
      - 120 MHz DDR
    * - A
      - 120 MHz SDR
      - A
      -
    * - B
      - 80 MHz DDR
      - B
      - 80 MHz DDR
    * - C
      - 80 MHz SDR
      - C
      - 40 MHz DDR
    * - C
      - 40 MHz DDR
      - C
      -
    * - C
      - < 40 MHz
      - C
      -
    * - D
      -
      - D
      - 無効

1. グループ A のフラッシュモードは、グループ A または D の PSRAM モードと組み合わせて動作します。
2. グループ B または C のフラッシュモードは、グループ B、C、または D の PSRAM モードと組み合わせて動作します。


F4R8 のハードウェア
^^^^^^^^^^^^^^^^^^^

.. list-table::
    :header-rows: 1
    :widths: 20 30 20 30
    :align: center

    * - グループ
      - フラッシュのモード
      - グループ
      - PSRAM のモード
    * - A
      - 120 MHz SDR
      - A
      - 120 MHz DDR
    * - B
      - 80 MHz SDR
      - B
      - 80 MHz DDR
    * - C
      - 40 MHz SDR
      - C
      - 40 MHz DDR
    * - C
      - 20 MHz SDR
      - C
      -
    * - D
      -
      - D
      - 無効

1. グループ A のフラッシュモードは、グループ A または D の PSRAM モードと組み合わせて動作します。
2. グループ B または C のフラッシュモードは、グループ B、C、または D の PSRAM モードと組み合わせて動作します。


F4R4 のハードウェア
^^^^^^^^^^^^^^^^^^^

.. list-table::
    :header-rows: 1
    :widths: 20 30 20 30
    :align: center

    * - グループ
      - フラッシュのモード
      - グループ
      - PSRAM のモード
    * - A
      - 120 MHz
      - A
      - 120 MHz
    * - B
      - 80 MHz
      - B
      - 80 MHz
    * - C
      - 40 MHz
      - C
      - 40 MHz
    * - C
      - 20 MHz
      - C
      -
    * - D
      -
      - D
      - 無効

1. グループ A のフラッシュモードは、グループ A、C、または D の PSRAM と組み合わせて動作します。
2. グループ B のフラッシュモードは、グループ B、C、または D の PSRAM と組み合わせて動作します。
3. グループ C のフラッシュモードは、グループ A、B、C、または D の PSRAM と組み合わせて動作します。


.. _flash-psram-error:

エラー処理
----------

1. Octal フラッシュを搭載したボードが、第 2 段階ブートローダーより前にリセットする場合:

    .. code-block:: c

        ESP-ROM:esp32s3-20210327
        Build:Mar 27 2021
        rst:0x7 (TG0WDT_SYS_RST),boot:0x18 (SPI_FAST_FLASH_BOOT)
        Saved PC:0x400454d5
        SPIWP:0xee
        mode:DOUT, clock div:1
        load:0x3fcd0108,len:0x171c
        ets_loader.c 78

   必要な eFuse が正しく焼かれていない可能性があります。``idf.py efuse-summary`` を使って、チップの eFuse ビットを確認してください。

   第 1 段階（ROM）ブートローダーは、フラッシュを既定のモード（SPI モード）へリセットするために、eFuse ビット ``FLASH_TYPE`` に依存します。このビットが焼かれておらず、フラッシュが OPI モードで動作している場合、第 1 段階（ROM）ブートローダーはフラッシュから読み込めず、後続のイメージをロードできないことがあります。

2. ``CONFIG_ESPTOOLPY_OCT_FLASH`` を有効にし、次のエラーログが出る場合:

    .. code-block:: c

        Octal flash option selected, but EFUSE not configured!

   これは、次のいずれかを意味します。

   - Quad フラッシュを搭載したボードを使っている
   - Octal フラッシュを搭載したボードを使っているが、eFuse ビット ``FLASH_TYPE`` が焼かれていない。Espressif はモジュール製造時にこのビットを焼くことを保証していますが、モジュールをほかの製造者が作った場合は、こうなることがあります。


eFuse ビットを焼く方法は、次のとおりです。

.. code-block:: shell

    idf.py -p PORT efuse-burn --do-not-confirm FLASH_TYPE 1

.. note::

    この手順は元に戻せません。ハードウェアが実際に Octal フラッシュを使っているかを、必ず確認してください。
