超低消費電力（ULP）コプロセッサ
===============================

:link_to_translation:`en:[English]`

超低消費電力（Ultra Low Power、ULP）コプロセッサは、メイン CPU がディープスリープモードのときにタスクを実行するよう設計されており、アプリケーションの消費電力を抑え、バッテリー駆動時の動作時間を延ばすのに役立ちます。ULP コプロセッサはセンサーの監視、周辺機器の制御、メイン CPU の計算能力を必要としないその他の処理を行えます。また、センサー値があらかじめ定めたしきい値を超えるなど、特定の条件が満たされたときにメイン CPU をウェイクアップすることもできます。

.. only:: not SOC_ULP_SUPPORTED

    .. note:: {IDF_TARGET_NAME} では ULP コプロセッサはサポートされていません。

.. only:: SOC_ULP_SUPPORTED

    チップ上の ULP コプロセッサには、次のタイプのうち 1 つ以上が含まれる場合がありますが、同時に動作できるのは 1 つのみです。

    - **ULP FSM**：有限状態マシン（FSM）ベースの ULP コプロセッサです。単純なタスク向けで、このタイプ向けアプリケーションはアセンブリ言語または C マクロで記述する必要があります。ESP32、ESP32-S2、ESP32-S3 でサポートされています。
    - **ULP RISC-V**：RISC-V ベースの ULP コプロセッサです。計算能力と柔軟性が高く、C で記述するより複雑なアプリケーションに適しています。ESP32-S2 と ESP32-S3 でサポートされています。
    - **ULP LP Core**：**ULP RISC-V** タイプの利点に加え、拡張メモリアクセス、より広範な周辺機器アクセス、デバッグモジュール、割り込みコントローラなどの機能を備えた RISC-V ベースの ULP コプロセッサです。システム全体がアクティブなときでも動作できます。ESP32-C5、ESP32-C6、ESP32-P4、ESP32-S31、および今後のチップでサポートされる予定です。詳細は `ULP LP Core コプロセッサのプログラミング（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ulp-lp-core.html>`_ を参照してください。

    注：ESP32-S2 や ESP32-S3 のように、**ULP FSM** と **ULP RISC-V** の両方をサポートするチップでは、コンパイル時に menuconfig で両方を有効にし、実行時にどちらを使うか選べます。

    .. toctree::
        :maxdepth: 1

        :SOC_ULP_FSM_SUPPORTED: ulp-fsm
        :SOC_RISCV_COPROC_SUPPORTED: ulp-risc-v

    本 API セクションのコード例は、ESP-IDF サンプルの :example:`system/ulp` ディレクトリにあります。
