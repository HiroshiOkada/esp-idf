システム
==========

:link_to_translation:`en:[English]`

FreeRTOS
----------

.. only:: SOC_SPIRAM_SUPPORTED

    動的メモリ割り当て
    ^^^^^^^^^^^^^^^^^^^^

    以前、FreeRTOS は動的メモリの割り当てに、関数 ``malloc()`` を使うのが一般的でした。そのため、アプリケーションが ``malloc()`` による外部 RAM からの割り当てを許可している場合（``CONFIG_SPIRAM_USE`` オプションを ``CONFIG_SPIRAM_USE_MALLOC`` に設定している場合）、FreeRTOS が外部 RAM から動的メモリを割り当てることがあり、その位置はヒープアロケータが決めていました。

    .. note::

        タスク向けの動的メモリ割り当て（最も多くのメモリを消費しやすい部分）は、上記の場合の例外でした。FreeRTOS は別のメモリ割り当て関数を使い、タスク用の動的メモリが常に内部 RAM に置かれるようにしていました。

    キューやセマフォなどの FreeRTOS オブジェクトを外部 RAM に置くと、キャッシュが無効な間（SPI フラッシュの書き込み中など）にそれらのオブジェクトへアクセスした場合に問題になります。キャッシュアクセスエラーの原因になります（詳細は :doc:`致命的なエラー </api-guides/fatal-errors>` を参照してください）。

    そのため、FreeRTOS は動的メモリの割り当てに、常に内部メモリ（つまり DRAM）を使うように更新されました。FreeRTOS の作成関数（たとえば :cpp:func:`xTaskCreate` や :cpp:func:`xQueueCreate`）を呼び出すと、それらのタスクやオブジェクトに割り当てられるメモリは内部メモリから確保されます（詳細は :ref:`freertos-heap` を参照してください）。

    .. warning::

        以前 ``CONFIG_SPIRAM_USE`` に頼って FreeRTOS オブジェクトを外部メモリへ置いていた場合、FreeRTOS オブジェクトは内部メモリに割り当てられるようになるため、この変更で内部メモリの使用量が増えます。

    FreeRTOS のタスクやオブジェクトを外部メモリに置くには、明示的に行う必要があります。次の方法を使えます。

    - ``...CreateWithCaps()`` 形式の API（:cpp:func:`xTaskCreateWithCaps` や :cpp:func:`xQueueCreateWithCaps` など）を使って、タスクやオブジェクトを割り当てます（詳細は :ref:`freertos-idf-additional-api` を参照してください）。
    - :cpp:func:`heap_caps_malloc` でそれらのオブジェクト用の外部メモリを手動で割り当て、そのメモリから ``...CreateStatic()`` のいずれかの FreeRTOS 関数を使ってオブジェクトを作成します。

電源管理
----------

* ``esp_pm_config_esp32xx_t`` は非推奨です。代わりに ``esp_pm_config_t`` を使ってください。
* ``esp32xx/pm.h`` は非推奨です。代わりに ``esp_pm.h`` を使ってください。
