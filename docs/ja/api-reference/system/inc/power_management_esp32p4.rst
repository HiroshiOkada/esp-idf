.. flat-table::
    :widths: 1 3 3

    * - 最大 CPU 周波数設定
      - ロックの取得
      - CPU および APB 周波数
    * - :rspan:`2` 360
      - ``ESP_PM_CPU_FREQ_MAX`` を取得
      -
        - CPU: 360 MHz
        - APB: 90 MHz
    * - ``ESP_PM_APB_FREQ_MAX`` を取得、``ESP_PM_CPU_FREQ_MAX`` は未取得
      -
        - CPU: 90 MHz
        - APB: 90 MHz
    * - なし
      - :cpp:func:`esp_pm_configure` で両周波数の最小値を設定
