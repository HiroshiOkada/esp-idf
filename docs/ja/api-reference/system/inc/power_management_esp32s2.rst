
.. flat-table::
    :widths: 1 3 3

    * - 最大 CPU 周波数設定
      - ロックの取得
      - CPU および APB 周波数
    * - :rspan:`2` 240
      - ``ESP_PM_CPU_FREQ_MAX`` を取得
      -
        - CPU: 240 MHz
        - APB: 80 MHz
    * - ``ESP_PM_APB_FREQ_MAX`` を取得、``ESP_PM_CPU_FREQ_MAX`` は未取得
      -
        - CPU: 80 MHz
        - APB: 80 MHz
    * - なし
      - :cpp:func:`esp_pm_configure` で両周波数の最小値を設定
    * - :rspan:`2` 160
      - ``ESP_PM_CPU_FREQ_MAX`` を取得
      -
        - CPU: 160 MHz
        - APB: 80 MHz
    * - ``ESP_PM_APB_FREQ_MAX`` を取得、``ESP_PM_CPU_FREQ_MAX`` は未取得
      -
        - CPU: 80 MHz
        - APB: 80 MHz
    * - なし
      - :cpp:func:`esp_pm_configure` で両周波数の最小値を設定
    * - :rspan:`1` 80
      - ``ESP_PM_CPU_FREQ_MAX`` または ``ESP_PM_APB_FREQ_MAX`` のいずれかを取得
      -
        - CPU: 80 MHz
        - APB: 80 MHz
    * - なし
      - :cpp:func:`esp_pm_configure` で両周波数の最小値を設定
