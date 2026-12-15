Himem
=====

:link_to_translation:`en:[English]`

概要
----

4 MiB 以下の外部メモリでは、MMU は「ユニティマッピング」を使うように構成されます。各 CPU アドレスが外部 SPI RAM のアドレスへ 1 対 1 で対応するため、外部メモリへ透過的にアクセスできます。ただし外部メモリのアドレス空間は 4 MiB に限られるため、完全に透過的に使えるのは 4 MiB 以下の SPI RAM チップだけです。

ESP32 は、4 MiB 以上の SPI RAM チップを使うこともできます。ただし、これらのチップ上のメモリにはバンク切り替えが必要です。ESP-IDF は、このバンク切り替えを制御する **Himem API** を提供します。具体的には、Himem API は 4 MiB のアドレス切り替えマッピングの中にある特定の 32 K バンクを実行時に切り替え、4 MiB を超える外部メモリへアクセスできるようにします。

使い方
------

Himem API を使うには、menuconfig で ``CONFIG_SPIRAM_BANKSWITCH_ENABLE`` を有効にし、``CONFIG_SPIRAM_BANKSWITCH_RESERVE`` でこの用途に予約するバンク数を設定します。これにより ``malloc()`` のような関数が割り当てる外部メモリの量は減りますが、残りのメモリを予約したバンクへマップするために Himem API を使えます。

Himem API は、バンク切り替え方式をおおよそ抽象化したものです。アドレス空間の 1 つ以上のバンク（API では region と呼びます）と、その範囲へマップするメモリの 1 つ以上のバンクを要求できます。

アプリケーションの例
--------------------

- :example:`system/himem` は、{IDF_TARGET_NAME} で Himem API を使い、8 MiB の PSRAM チップの上位 4 MiB をメモリテストする方法を示します。アドレス空間の割り当て、物理メモリの割り当て、割り当てたアドレス空間への切り替えを説明します。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/himem.html>`_
