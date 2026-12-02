高優先度割り込み
================

:link_to_translation:`en:[English]`

.. toctree::
   :maxdepth: 1

Xtensa アーキテクチャは 32 個の割り込みをサポートし、レベル 1 から 7 までの 7 つの優先度レベルに分かれています。レベル 7 はマスク不能割り込み（NMI）です。これに加え、各種例外があります。{IDF_TARGET_NAME} では、英語版の `割り込み割り当て <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/intr_alloc.html>`_ により、割り込みマルチプレクサ経由でほとんどの割り込みソースをこれらの割り込みへルーティングできます。通常、割り込みは C で記述されますが、ESP-IDF では高優先度割り込みをアセンブリで記述でき、非常に低い割り込みレイテンシを実現できます。

割り込み優先度
--------------

.. only:: esp32

  .. list-table::
      :header-rows: 1
      :widths: 20 30 50
      :align: center

      * - 優先度レベル
        - シンボル
        - 備考
      * - 1
        - N/A
        - 例外と低優先度割り込み。ESP-IDF が処理。
      * - 2-3
        - N/A
        - 中優先度割り込み。ESP-IDF が処理。
      * - 4
        - xt_highint4
        - 高優先度割り込み。自由に使用可能。 [1]_
      * - 5
        - xt_highint5
        - 通常 ESP-IDF のデバッグロジックが使用。 [1]_
      * - NMI
        - xt_nmi
        - マスク不能割り込み。自由に使用可能。
      * - dbg
        - xt_debugexception
        - デバッグ例外。たとえば BREAK 命令で呼ばれる。 [2]_

  .. [1] ESP-IDF のデバッグロジックは ``CONFIG_ESP_SYSTEM_CHECK_INT_LEVEL`` で ``xt_highint4`` または ``xt_highint5`` 上で動作するよう設定できます。Bluetooth の割り込みは ``CONFIG_BTDM_CTRL_HLI`` を有効にすると優先度レベル 4 で動作するよう設定できます。``CONFIG_BTDM_CTRL_HLI`` が有効な場合、ESP-IDF のデバッグロジックは優先度レベル 5 の割り込み上で動作する必要があります。
  .. [2] ``CONFIG_BTDM_CTRL_HLI`` が有効な場合、``xt_debugexception`` は ESP32 ECO3 の `ライブロック問題 <https://www.espressif.com/sites/default/files/documentation/eco_and_workarounds_for_bugs_in_esp32_en.pdf>`_ を修正するために使われます。

.. only:: not esp32

  .. list-table::
      :header-rows: 1
      :widths: 20 30 50
      :align: center

      * - 優先度レベル
        - シンボル
        - 備考
      * - 1
        - N/A
        - 例外と低優先度割り込み。ESP-IDF が処理。
      * - 2-3
        - N/A
        - 中優先度割り込み。ESP-IDF が処理。
      * - 4
        - xt_highint4
        - 通常 ESP-IDF のデバッグロジックが使用。
      * - 5
        - xt_highint5
        - 高優先度割り込み。自由に使用可能。
      * - NMI
        - xt_nmi
        - マスク不能割り込み。自由に使用可能。
      * - dbg
        - xt_debugexception
        - デバッグ例外。たとえば BREAK 命令で呼ばれる。

これらのシンボルを使うには、接尾辞 ``.S`` のアセンブリファイルを作成し、名前付きシンボルを定義します。次のとおりです。

.. code-block:: none

        .section .iram1,"ax"
        .global     xt_highint4
        .type       xt_highint4,@function
        .align      4
    xt_highint5:
        ... your code here
        rsr     a0, EXCSAVE_5
        rfi     5

実際の例は :component_file:`esp_system/port/soc/{IDF_TARGET_PATH_NAME}/highint_hdl.S` を参照してください。パニックハンドラー割り込みがそこで実装されています。


注意事項
--------

- 高優先度割り込みから C コードを呼び出してはいけません。これらの割り込みはクリティカルセクションから実行されるため、ターゲットがクラッシュする可能性があります。パニックハンドラー割り込みは通常の C コードを呼びますが、パニックハンドラーは戻らない（つまりパニック後にアプリケーションは続行しない）ため、C の実行フローを壊しても問題ありません。

.. only:: esp32

  ``CONFIG_BTDM_CTRL_HLI`` が有効な場合、C コードも高優先度割り込みから呼ばれます。これは追加の保護により可能です。

- アセンブリコードが確実にリンクされるようにしてください。自由使用シンボルは weak 宣言のため、シンボルを含むファイルがリンクから捨てられることがあります。ユーザーファイルから定義または参照されるのが ``xt_*`` 自由使用シンボルだけだと起こります。これを避けるには、``xt_*`` シンボルを含むアセンブリファイルで別のシンボルを定義します。

.. code-block:: none

  .global ld_include_my_isr_file
  ld_include_my_isr_file:

ここでは ``ld_include_my_isr_file`` ですが、プロジェクト内のどこにも定義されていない名前であれば何でも構いません。

次に、コンポーネントの ``CMakeLists.txt`` で、この名前を ld コマンドライン引数の未解決シンボルとして追加します。

.. code-block:: none

  target_link_libraries(${COMPONENT_TARGET} "-u ld_include_my_isr_file")

これによりリンカーは ``ld_include_my_isr_file`` を定義するファイルを常に含め、ISR が常にリンクされます。

- 高優先度割り込みは :cpp:func:`esp_intr_alloc` および関連関数でルーティングと処理ができます。ただし、:cpp:func:`esp_intr_alloc` へのハンドラーとハンドラー引数は NULL である必要があります。

- 理論上、中優先度割り込みも同様に処理できます。ESP-IDF はまだこれをサポートしていません。

- Xtensa 命令セットアーキテクチャ（ISA）の確認は `Xtensa ISA Summary <https://www.cadence.com/content/dam/cadence-www/global/en_US/documents/tools/ip/tensilica-ip/isa-summary.pdf>`_ を参照してください。

Xtensa ベースのターゲットでカスタム NMI ハンドラーを実装する例は :example:`system/nmi_isr` を参照してください。
