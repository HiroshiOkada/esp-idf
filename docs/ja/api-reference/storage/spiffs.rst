=======================
SPIFFS ファイルシステム
=======================

:link_to_translation:`en:[English]`

概要
----

SPIFFS は、組み込みターゲット上の SPI NOR フラッシュデバイス向けのファイルシステムです。ウェアレベリング、ファイルシステムの整合性検査などに対応しています。

注意事項
--------

 - 現在、SPIFFS はディレクトリに対応しておらず、フラットな構造になります。SPIFFS を ``/spiffs`` にマウントしているとき、パス ``/spiffs/tmp/myfile.txt`` でファイルを作ると、ディレクトリ ``/spiffs/tmp`` の中の ``myfile.txt`` ではなく、SPIFFS 内に ``/tmp/myfile.txt`` という名前のファイルが作られます。
 - リアルタイム性のあるスタックではありません。ある書き込み操作が、別の書き込みよりはるかに長くかかることがあります。
 - 現時点では、不良ブロックの検出も処理も行いません。
 - SPIFFS が安定して使えるのは、割り当てられたパーティション容量のおよそ 75% だけです。
 - ファイルシステムの空きが尽きてくると、ガベージコレクタはファイルシステムを複数回走査して空き領域を探します。必要な容量によっては、書き込み関数の呼び出し 1 回あたり数秒かかることがあります。これは SPIFFS の設計によるもので、この問題は何度も報告されています（たとえば `こちら <https://github.com/espressif/esp-idf/issues/1737>`_ や、公式の `SPIFFS の GitHub リポジトリ <https://github.com/pellepl/spiffs/issues/>`_）。`SPIFFS の設定 <https://github.com/pellepl/spiffs/wiki/Configure-spiffs>`_ で、問題を部分的に緩和できます。
 - ガベージコレクタがファイルシステム全体を複数回（既定では通常 10 回）走査して領域を回収しようとするとき、1 回の走査で、空きがあればブロックを 1 つ解放します。したがって、ガベージコレクタに設定された最大実行回数が n（`SPIFFS の設定 <https://github.com/pellepl/spiffs/wiki/Configure-spiffs>`_ にある SPIFFS_GC_MAX_RUNS オプションで設定します）のとき、データの書き込みに使える領域はブロックサイズの n 倍になります。ブロックサイズの n 倍を超えるデータを書き込もうとすると、書き込みは失敗してエラーを返すことがあります。
 - ファイルシステム操作の途中で電源が切れると、SPIFFS が破損することがあります。その場合でも、``esp_spiffs_check`` 関数でファイルシステムを復旧できることがあります。詳細は公式 SPIFFS の `FAQ <https://github.com/pellepl/spiffs/wiki/FAQ>`_ を参照してください。

ツール
------

.. _spiffs-generator:

``spiffsgen.py``
^^^^^^^^^^^^^^^^

:component_file:`spiffsgen.py<spiffs/spiffsgen.py>` は、ホスト上のフォルダの内容からファイルシステムイメージを作るための、書き込み専用の Python による SPIFFS 実装です。``spiffsgen.py`` を使うには、ターミナルを開いて次を実行します::

    python spiffsgen.py <image_size> <base_dir> <output_file>

必要な引数は次のとおりです。

- **image_size**: 作成した SPIFFS イメージを書き込むパーティションのサイズです。
- **base_dir**: SPIFFS イメージを作る対象のディレクトリです。
- **output_file**: SPIFFS イメージの出力ファイルです。

イメージ生成を制御する他の引数もあります。これらの引数の説明は、ツールのヘルプにあります::

    python spiffsgen.py --help

これらの任意引数は、とりうる SPIFFS のビルド設定に対応します。正しいイメージを生成するには、SPIFFS のビルドに使った引数および設定と同じものを使ってください。目安として、ヘルプの出力には、引数がどの SPIFFS ビルド設定に対応するかが示されます。これらの引数を指定しない場合は、ヘルプの出力に示された既定値が使われます。

イメージを作成したあと、``esptool`` または ``parttool.py`` で書き込めます。

コマンドラインやスクリプトから ``spiffsgen.py`` を手動で単体実行するほかに、ビルドシステムから ``spiffs_create_partition_image`` を呼んで ``spiffsgen.py`` を直接起動することもできます::

    spiffs_create_partition_image(<partition> <base_dir> [FLASH_IN_PROJECT] [DEPENDS dep dep dep...])

ビルド設定がツールへ自動的に渡されるため、生成されたイメージがそのビルドで有効であることが保証され、より便利です。たとえば、単体で呼び出すときは **image_size** が必要ですが、``spiffs_create_partition_image`` を使うときは **partition** の名前だけで済みます。イメージサイズは、プロジェクトのパーティションテーブルから自動的に取得されます。

``spiffs_create_partition_image`` は、いずれかのコンポーネントの ``CMakeLists.txt`` から呼ぶ必要があります。

任意で ``FLASH_IN_PROJECT`` を指定すると、``idf.py flash`` のときに、アプリのバイナリやパーティションテーブルなどと一緒にイメージを自動で書き込めます。たとえば次のとおりです::

    spiffs_create_partition_image(my_spiffs_partition my_folder FLASH_IN_PROJECT)

``FLASH_IN_PROJECT`` または ``SPIFFS_IMAGE_FLASH_IN_PROJECT`` を指定しない場合でもイメージは生成されますが、``esptool``、``parttool.py``、またはカスタムのビルドシステムターゲットで手動で書き込む必要があります。

ベースディレクトリの内容そのものがビルド時に生成される場合があります。イメージを生成する前に実行すべきターゲットを指定するには、``DEPENDS`` または ``SPIFFS_IMAGE_DEPENDS`` を使えます::

    add_custom_target(dep COMMAND ...)

    spiffs_create_partition_image(my_spiffs_partition my_folder DEPENDS dep)

例は :example:`storage/spiffsgen` を参照してください。この例は、ビルド中にホスト上のフォルダから SPIFFS イメージを自動で作るため、SPIFFS イメージ生成ツールを使う方法を示します。

``mkspiffs``
^^^^^^^^^^^^

SPIFFS パーティションイメージを作るもう 1 つのツールが `mkspiffs <https://github.com/igrr/mkspiffs>`_ です。``spiffsgen.py`` と同様に、指定したフォルダからイメージを作り、そのイメージを ``esptool`` で書き込めます。

そのためには、次のパラメータが必要です。

- **Block Size**: 4096（SPI フラッシュの標準）
- **Page Size**: 256（SPI フラッシュの標準）
- **Image Size**: パーティションのサイズ（バイト）。パーティションテーブルから取得できます
- **Partition Offset**: パーティションの開始アドレス。パーティションテーブルから取得できます

フォルダを 1 メガバイトのイメージへまとめるには、次を実行します::

    mkspiffs -c [src_folder] -b 4096 -p 256 -s 0x100000 spiffs.bin

イメージをオフセット 0x110000 の位置へ {IDF_TARGET_NAME} に書き込むには、次を実行します::

    esptool --chip {IDF_TARGET_PATH_NAME} --port [port] --baud [baud] write-flash -z 0x110000 spiffs.bin

.. note::

    ``esptool`` の ``write-flash`` コマンドは、``--spi-connection <CLK>,<Q>,<D>,<HD>,<CS>`` オプションを使い、`SPIFFS のデータを外部 SPI フラッシュチップへ書き込む <https://docs.espressif.com/projects/esptool/en/latest/esptool/advanced-options.html#custom-spi-pin-configuration>`_ ように設定できます。外部フラッシュへ割り当てた GPIO ピンを指定します。たとえば ``esptool write-flash --spi-connection 6,7,8,9,11 -z 0x110000 spiffs.bin`` です。

使う SPIFFS ツールの選び方
~~~~~~~~~~~~~~~~~~~~~~~~~~

上の 2 つのツールの機能はよく似ています。用途によって、どちらを選ぶとよいかの理由があります。

次の場合は ``spiffsgen.py`` を使います。

1. ビルド中に SPIFFS イメージを作るだけの場合です。``spiffsgen.py`` はビルドシステム自身から関数やコマンドを提供するため、とても簡単です。
2. ホストに C/C++ コンパイラがない場合です。``spiffsgen.py`` はコンパイルを必要としません。

次の場合は ``mkspiffs`` を使います。

1. イメージの生成に加え、SPIFFS イメージを展開する必要がある場合です。現時点では ``spiffsgen.py`` ではできません。
2. Python インタプリタがなく、ホストのコンパイラがある環境の場合です。そうでなければ、コンパイル済みの ``mkspiffs`` バイナリでも作業できます。ただし ``mkspiffs`` にはビルドシステムとの統合がないため、対応する作業はユーザーが行います。ビルド中に ``mkspiffs`` をコンパイルする（コンパイル済みバイナリを使わない場合）、出力ファイルのビルドルールやターゲットを作る、ツールへ適切なパラメータを渡す、などです。

関連項目
--------

- :doc:`パーティションテーブル <../../api-guides/partition-tables>`


アプリケーションの例
--------------------

SPIFFS の使用例は :example:`storage/spiffs` ディレクトリにあります。この例は SPIFFS パーティションを初期化してマウントし、POSIX と C ライブラリの API でデータを書き込み、読み出します。詳細は、例のディレクトリにある README.md を参照してください。

高レベル API リファレンス
-------------------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/spiffs.html>`_
