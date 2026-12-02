SoC 機能マクロ
=====================

:link_to_translation:`en:[English]`

ESP チップのモデルによって搭載するハードウェアモジュールは異なります。同じ種類のモジュールでも、チップ間で微妙な差がある場合があります。ESP-IDF は、チップ間の差分を記述する小さな「データベース」を提供します（共通部分ではなく差分のみを記述している点に注意してください）。この「データベース」の内容は **soc/soc_caps.h** ファイル内のマクロとして定義され、**SoC 機能マクロ** と呼ばれます。アプリケーションでは、条件コンパイルディレクティブ（``#if`` など）と組み合わせて、実際にコンパイルされるコードを制御できます。

.. note::

    **soc/soc_caps.h** の内容は現時点では不安定であり、将来大きく変更される可能性があることに注意してください。

SoC 機能マクロの利用
---------------------------

SoC 機能マクロには、次のマクロ関数を介して間接的にアクセスすることを推奨します。

.. list-table::
    :widths: 30 60 80
    :header-rows: 1

    * - マクロ関数
      - 説明
      - 例
    * - :c:macro:`SOC_IS`
      - チップモデルを判定します
      - ``#if SOC_IS(ESP32)`` はチップが ESP32 かどうかを確認します
    * - :c:macro:`SOC_HAS`
      - チップが特定のハードウェアモジュールまたは機能を持つかを確認します
      - ``#if SOC_HAS(DAC)`` はチップが DAC モジュールを持つかを確認します


API リファレンス
-----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/soc_caps.html>`_

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/soc_caps.html>`_
