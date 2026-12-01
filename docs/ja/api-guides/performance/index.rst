パフォーマンス
==============

:link_to_translation:`en:[English]`

ESP-IDF の既定の設定は、性能、リソースの使用量、使える機能のバランスを取ったものです。

次のガイドは、性能の特定の面に合わせてファームウェアを最適化する方法を説明します。使える機能を絞ったり、実行速度と RAM 使用量のように、一方を優先して他方を譲ったりすることが普通です。

性能を最適化するには
----------------------

1. アプリケーションで性能が重要な点を決めます。たとえば、あるネットワーク操作の応答時間、起動時間の上限、周辺機能のデータスループットです。
2. その性能を測る方法を見つけます。下のガイドにいくつかの方法があります。
3. コードとプロジェクトの設定を変え、新しい測定値を以前の測定値と比べます。
4. 手順 1 で決めた要件を満たすまで、手順 3 を繰り返します。

ガイド
------

速度、サイズ、RAM 使用量の詳しい手順は英語版を参照してください。

.. toctree::
   :maxdepth: 1

   速度（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/performance/speed.html>
   サイズ（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/performance/size.html>
   RAM 使用量（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/performance/ram-usage.html>
