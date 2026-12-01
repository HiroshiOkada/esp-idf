JTAG デバッグ
=============

:link_to_translation:`en:[English]`

このドキュメントでは、{IDF_TARGET_NAME} 向けに OpenOCD をインストールし、GDB でデバッグする手順を説明します。

.. note::

    JTAG や OpenOCD を用意しなくても、``idf.py monitor`` で {IDF_TARGET_NAME} をデバッグできます。詳細は `IDF Monitor <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-monitor.html>`_ と ``CONFIG_ESP_SYSTEM_GDBSTUB_RUNTIME`` を参照してください。

.. highlight:: none

このドキュメントの構成は次のとおりです。

:ref:`jtag-debugging-introduction`
    このガイドの目的を説明します。
:ref:`jtag-debugging-how-it-works`
    {IDF_TARGET_NAME}、JTAG インターフェース、OpenOCD、GDB がどのようにつながり、協調して {IDF_TARGET_NAME} のデバッグを可能にするかを説明します。
:ref:`jtag-debugging-selecting-jtag-adapter`
    JTAG アダプタのハードウェアを選ぶ基準と、選択肢です。
:ref:`jtag-debugging-setup-openocd`
    OpenOCD をインストールし、インストールできたことを確認する手順です。
:ref:`jtag-debugging-configuring-target`
    OpenOCD の設定と JTAG アダプタのハードウェア設定です。この 2 つでデバッグ対象が構成されます。
:ref:`jtag-debugging-launching-debugger`
    GDB のデバッグセッションを、`Eclipse でデバッガーを使う（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/using-debugger.html#jtag-debugging-using-debugger-eclipse>`_ と `コマンドラインでデバッガーを使う（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/using-debugger.html#jtag-debugging-using-debugger-command-line>`_ から始める手順です。
:ref:`jtag-debugging-examples`
    GDB に慣れていない場合は、この節を確認してください。`Eclipse のデバッグ例（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/debugging-examples.html#jtag-debugging-examples-eclipse>`_ と `コマンドラインのデバッグ例（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/debugging-examples.html#jtag-debugging-examples-command-line>`_ の例があります。
:ref:`jtag-debugging-building-openocd`
    ソースからビルドする場合の、OpenOCD のビルド手順への参照です。
:ref:`jtag-debugging-semihosting`
    セミホスティング機能の紹介です。
:ref:`jtag-debugging-tips-and-quirks`
    OpenOCD と GDB を使った {IDF_TARGET_NAME} の JTAG デバッグに関する、ヒントと注意点のまとめです。


.. include:: {IDF_TARGET_PATH_NAME}.inc
   :start-after: devkit-defs
   :end-before: ---


.. _jtag-debugging-introduction:

はじめに
--------

.. only:: esp32

    ESP32 には強力な Xtensa コアが 2 つあり、プログラムの構成を幅広く選べます。ESP-IDF に付属する FreeRTOS は、マルチコアのプリエンプティブスケジューリングに対応しているため、ソフトウェアを直感的に書けます。

    書きやすい反面、適切なツールがないとデバッグは難しくなります。2 つのスレッドが原因の不具合で、しかも 2 つの CPU コア上で同時に動いている場合、``printf()`` だけで原因を特定するには長い時間がかかることがあります。このような問題は、デバッグポートでプロセッサにつないだデバッガーを使うと、的確に、そして多くの場合より速く切り分けられます。

Espressif は、{IDF_TARGET_NAME} プロセッサと、ほとんどの {IDF_TARGET_NAME} アプリケーションの基盤であるマルチコア FreeRTOS に対応するよう、OpenOCD を移植しています。あわせて、OpenOCD が標準では対応していない機能を補うツールも用意しています。

このドキュメントでは、Linux、Windows、macOS で {IDF_TARGET_NAME} 向けの OpenOCD をインストールし、GDB でデバッグする手順を説明します。OS ごとのインストール手順を除き、ソフトウェアのユーザーインターフェースと操作手順は、対応しているすべての OS で同じです。

.. note::

    このドキュメントのスクリーンショットは、Ubuntu 16.04 LTS 上の Eclipse Neon 3 で撮ったものです。Windows、macOS、Linux のどれを使うか、また Eclipse のリリースによって、画面の見た目が少し異なることがあります。

.. _jtag-debugging-how-it-works:

動作の仕組み
------------

OpenOCD を使い、JTAG（Joint Test Action Group）インターフェース経由で {IDF_TARGET_NAME} をデバッグする主要なソフトウェアとハードウェアを、下の図の "Debugging With JTAG"（JTAG によるデバッグ）に示します。含まれるのは、{IDF_TARGET_TOOLCHAIN_PREFIX}-gdb デバッガー、オンチップデバッガーの OpenOCD、{IDF_TARGET_NAME} ターゲットに接続する JTAG アダプタです。

.. figure:: ../../../_static/jtag-debugging-overview.jpg
    :align: center
    :alt: JTAG デバッグの概要図
    :figclass: align-center

    JTAG デバッグの概要図

同様に、"Application Loading and Monitoring"（アプリケーションの書き込みとモニター）は、アプリケーションをコンパイルしてビルドし、{IDF_TARGET_NAME} へ書き込むための主要なソフトウェアとハードウェアを示します。{IDF_TARGET_NAME} からの診断メッセージをモニターする手段もここに含まれます。

"Debugging With JTAG" と "Application Loading and Monitoring" は、`Eclipse <https://www.eclipse.org/>`_ IDE にまとめて組み込まれています。コードの記述、コンパイル、書き込み、デバッグをすばやく切り替えられます。Eclipse IDE（と、統合されたデバッグ用ソフトウェア）は、Windows、Linux、macOS で使えます。好みに応じて、Eclipse を使わず、デバッガーと ``idf.py build`` をターミナルやコマンドラインから直接使うこともできます。

.. only:: esp32 or esp32s2

    |devkit-name-with-link| を使う場合、PC から {IDF_TARGET_NAME} への接続は、実質的に USB ケーブル 1 本で済みます。これを可能にしているのが FT2232H チップです。FT2232H は 2 つの USB チャネルを提供し、一方を JTAG に、もう一方を UART 接続に使います。

.. only:: SOC_USB_SERIAL_JTAG_SUPPORTED

    PC から {IDF_TARGET_NAME} への接続は、実質的に USB ケーブル 1 本で済みます。これを可能にしているのは {IDF_TARGET_NAME} チップ自身です。チップは 2 つの USB チャネルを提供し、一方を JTAG に、もう一方を USB ターミナル接続に使います。USB ケーブルは、USB-UART チップを経由したシリアルの RxD/TxD ではなく、{IDF_TARGET_NAME} の USB の D+ ピンと D- ピンへ接続します。正しい接続は、あとの :ref:`jtag-debugging-configuring-target` で説明します。

.. only:: esp32c3

    .. note::

        {IDF_TARGET_NAME} に実装された USB インターフェース経由のデバッグには、リビジョン 0.3 以降のチップが必要です。リビジョン 0.1 と 0.2 では、ほかのデバッグ方法（たとえば ESP-Prog）を使ってください。チップのリビジョンを確かめるいちばん簡単な方法は、起動ログの先頭にある ``boot: chip revision: v0.3`` というメッセージを見ることです。詳細は `SoC エラッタ <https://www.espressif.com/sites/default/files/documentation/esp32-c3_errata_en.pdf>`_ を参照してください。

.. _jtag-debugging-selecting-jtag-adapter:

JTAG アダプタの選択
-------------------

.. only:: esp32 or esp32s2

    JTAG デバッグを始めるいちばん手早く便利な方法は、|devkit-name-with-link| を使うことです。この開発ボードのどの版にも、JTAG インターフェースがすでに内蔵されています。外付けの JTAG アダプタや、JTAG を {IDF_TARGET_NAME} へつなぐ追加の配線やケーブルは不要です。|devkit-name| は、20 MHz のクロックで動作する FT2232H の JTAG インターフェースを使っています。外付けアダプタでこの速度を出すのは困難です。

.. only:: SOC_USB_SERIAL_JTAG_SUPPORTED

    JTAG デバッグを始めるいちばん手早く便利な方法は、{IDF_TARGET_NAME} の USB の D+ ピンと D- ピンへ USB ケーブルをつなぐことです。外付けの JTAG アダプタや、JTAG を {IDF_TARGET_NAME} へつなぐ追加の配線やケーブルは不要です。

別の JTAG アダプタを使う場合は、{IDF_TARGET_NAME} の電圧レベルと OpenOCD の両方に対応したものを選んでください。{IDF_TARGET_NAME} の JTAG ポートは業界標準の JTAG ポートですが、TRST ピンはありません。TRST は不要です。JTAG の I/O ピンはすべて VDD_3P3_RTC ピンから給電されます（通常は 3.3 V 電源です）。そのため JTAG アダプタは、その電圧範囲の JTAG ピンで動作できる必要があります。

ソフトウェアの側では、OpenOCD は多くの JTAG アダプタに対応しています。対応アダプタの一覧（残念ながら少し不完全です）は https://openocd.org/doc/html/Debug-Adapter-Hardware.html にあります。このページには SWD 対応のアダプタも載っています。{IDF_TARGET_NAME} は SWD に対応していない点に注意してください。特定の製品系列に固定された JTAG アダプタ、たとえば STM32 ファミリ向けの ST-LINK デバッグアダプタは動作しません。

動作する JTAG 接続に最低限必要な信号は、TDI、TDO、TCK、TMS、GND です。一部の JTAG デバッガーでは、動作電圧を決めるために、{IDF_TARGET_NAME} の電源ラインを Vtar などと呼ばれるラインへつなぐ必要もあります。SRST は、任意で {IDF_TARGET_NAME} の CH_PD へ接続できます。ただし現時点では、OpenOCD のこの信号への対応はごく限られています。

`ESP-Prog <https://docs.espressif.com/projects/espressif-esp-iot-solution/en/latest/hw-reference/ESP-Prog_guide.html>`_ は、{IDF_TARGET_NAME} の JTAG ピンへ接続してデバッグに使う外付けボードの例です。

.. _jtag-debugging-setup-openocd:

OpenOCD のセットアップ
----------------------

.. highlight:: bash

:doc:`はじめに <../../get-started/index>` に従い、CMake ビルドシステムで ESP-IDF をすでにセットアップしている場合、OpenOCD はインストール済みです。ターミナルで :ref:`Windows の環境を有効にする <get-started-set-up-env>`、または :ref:`Linux か macOS の環境を有効にする <get-started-set-up-env-linux-macos>` の手順を終えると、OpenOCD を実行できるはずです。次のコマンドで確認してください。

.. code-block:: none

    openocd --version

.. highlight:: none

出力は次のようになります（バージョンは、ここに示したものより新しい場合があります）。

.. code-block:: none

    Open On-Chip Debugger v0.12.0-esp32-20240318 (2024-03-18-18:25)
    Licensed under GNU GPL v2
    For bug reports, read
            http://openocd.org/doc/doxygen/bugs.html

``OPENOCD_SCRIPTS`` 環境変数の値を表示し、OpenOCD が設定スクリプトの場所を認識しているかも確認できます。Linux と macOS では ``echo $OPENOCD_SCRIPTS`` と入力し、Windows では ``echo %OPENOCD_SCRIPTS%`` と入力します。有効なパスが表示されれば、OpenOCD は正しくセットアップされています。

これらの手順がうまくいかない場合は、入門ガイドの :ref:`インストール <get-started-how-to-get-esp-idf>` の節に戻ってください。

.. note::

    ソースから OpenOCD をビルドすることもできます。詳細は :ref:`jtag-debugging-building-openocd` の節を参照してください。

.. _jtag-debugging-configuring-target:

{IDF_TARGET_NAME} ターゲットの設定
----------------------------------

OpenOCD をインストールしたら、{IDF_TARGET_NAME} ターゲット（JTAG インターフェース付きの {IDF_TARGET_NAME} ボード）の設定に進めます。ターゲットの設定は、次の 3 つの手順に分かれます。

* :ref:`jtag-debugging-configure-and-connect-JTAG-interface`
* :ref:`jtag-debugging-run-openocd`
* :ref:`jtag-upload-app-debug`

.. _jtag-debugging-configure-and-connect-JTAG-interface:

JTAG インターフェースの設定と接続
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

この手順は、使う JTAG と {IDF_TARGET_NAME} ボードによって異なります（下の 2 つの場合を参照してください）。

.. toctree::
    :maxdepth: 1

    :esp32: FT2232H による JTAG（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/configure-ft2232h-jtag.html>
    :esp32s2: FT2232H による JTAG（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/configure-ft2232h-jtag.html>
    :SOC_USB_SERIAL_JTAG_SUPPORTED: configure-builtin-jtag
    その他の JTAG アダプタ（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/configure-other-jtag.html>


.. _jtag-debugging-run-openocd:

OpenOCD の実行
^^^^^^^^^^^^^^

ターゲットを設定してコンピューターへ接続したら、OpenOCD を起動できます。

.. highlight:: bash

ターミナルを開き、入門ガイドの :ref:`Windows の環境を有効にする <get-started-set-up-env>`、:ref:`Linux または macOS の環境を有効にする <get-started-set-up-env-linux-macos>` の節のとおり、ESP-IDF を使える状態にします。特定のボード向けに OpenOCD を実行するには、そのボードの設定を渡す必要があります。ビルド済みプロジェクトの既定の設定は、``build/project_description.json`` ファイルの ``debug_arguments_openocd`` フィールドにあります。OpenOCD の実行例を次に示します（このコマンドは Windows、Linux、macOS で動作します）。

.. include:: {IDF_TARGET_PATH_NAME}.inc
   :start-after: run-openocd
   :end-before: ---

{IDF_TARGET_FTDI_CONFIG:default="Not Updated!", esp32s3="board/esp32s3-ftdi.cfg", esp32c3="board/esp32c3-ftdi.cfg", esp32c6="board/esp32c6-ftdi.cfg", esp32h2="board/esp32h2-ftdi.cfg", esp32h21="board/esp32h21-ftdi.cfg", esp32h4="board/esp32h4-ftdi.cfg", esp32p4="board/esp32p4-ftdi.cfg", esp32c5="board/esp32c5-ftdi.cfg", esp32c61="board/esp32c61-ftdi.cfg", esp32s31="board/esp32s31-ftdi.cfg}

.. note::

    上で ``-f`` のあとに指定しているファイルは、|run-openocd-device-name| 向けのものです。使うハードウェアによっては、別のファイルを指定する必要があります。案内は `特定のターゲット向けの OpenOCD 設定（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/tips-and-quirks.html#jtag-debugging-tip-openocd-configure-target>`_ を参照してください。

    .. only:: SOC_USB_SERIAL_JTAG_SUPPORTED

        たとえば ``{IDF_TARGET_FTDI_CONFIG}`` は、JTAG 接続に FT2232H または FT232H を使ったカスタムボードや、ESP-Prog で使えます。

.. highlight:: none

次のような出力になるはずです（このログは |run-openocd-device-name| のものです）。

.. include:: {IDF_TARGET_PATH_NAME}.inc
   :start-after: run-openocd-output
   :end-before: ---

* 権限の問題を示すエラーが出た場合は、``~/esp/openocd-esp32`` ディレクトリにある OpenOCD の README の "Permissions delegation" の節を参照してください。
* 設定ファイルが見つからないエラーの場合、たとえば |run-openocd-cfg-file-err| と表示されたら、``OPENOCD_SCRIPTS`` 環境変数が正しく設定されているか確認してください。OpenOCD は、``-f`` オプションのあとに指定したファイルを探すときにこの変数を使います。詳細は :ref:`jtag-debugging-setup-openocd` の節を参照してください。指定したパスに、そのファイルが実際にあるかも確認してください。
* JTAG のエラー（たとえば ``...all ones`` や ``...all zeroes`` ）が出た場合は、JTAG の接続を確認してください。{IDF_TARGET_NAME} のピン以外の信号が JTAG につながっていないか、電源がすべて正しく入っているかも確認してください。

.. _jtag-upload-app-debug:

デバッグ用アプリケーションの書き込み
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

通常どおりアプリケーションをビルドし、{IDF_TARGET_NAME} へ書き込みます。手順は :ref:`最初のプロジェクトをビルドする <get-started-build>` を参照してください。

別の方法として、OpenOCD から JTAG 経由で、次のようなコマンドを使い、アプリケーションイメージをフラッシュへ書き込むこともできます。

.. include:: {IDF_TARGET_PATH_NAME}.inc
   :start-after: run-openocd-upload
   :end-before: ---

OpenOCD の書き込みコマンド ``program_esp`` の形式は次のとおりです。

``program_esp <image_file> <offset> [verify] [reset] [exit] [compress] [encrypt] [no_clock_boost] [restore_clock] [no_skip_loaded] [force]``

 - ``image_file`` - プログラムのイメージファイルへのパスです。
 - ``offset`` - イメージを書き込む、フラッシュバンク内のオフセットです。
 - ``verify`` - 省略可能です。書き込み後にフラッシュの内容を検証します。
 - ``reset`` - 省略可能です。書き込み後にターゲットをリセットします。
 - ``exit`` - 省略可能です。最後に OpenOCD を終了します。
 - ``compress`` - 省略可能です。書き込む前にイメージファイルを圧縮します。
 - ``encrypt`` - 省略可能です。フラッシュへ書き込む前にバイナリを暗号化します。``idf.py encrypted-flash`` と同じ機能です。
 - ``no_clock_boost`` - 省略可能です。書き込む前に、ターゲットのクロック周波数を可能な最大値へ上げる処理を無効にします。クロックブーストは既定で有効です。
 - ``restore_clock`` - 省略可能です。書き込み後に、クロック周波数を最初の値へ戻します。既定では無効です。
 - ``no_skip_loaded`` - 省略可能です。書き込む前に、バイナリがすでに読み込まれているかを確認しません。既定では無効です。
 - ``force`` - 省略可能です。イメージファイルから検出したチップの種類とリビジョンの範囲について、ターゲットとの互換性チェックを無効にします。チェックは既定で有効です。

別の方法: ``program_esp_bins`` を使う
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ESP-IDF のプロジェクトで作業しやすくするため、OpenOCD には別のコマンド ``program_esp_bins`` があります。ESP-IDF のビルドで生成される ``flasher_args.json`` からビルド設定を読み、1 つのコマンドで複数のバイナリを書き込めます。

この方法が特に便利なのは、次の点です。

* ビルド出力から、すべてのバイナリファイルと、フラッシュ上のアドレスを自動的に読みます。
* プロジェクトの設定に基づき、暗号化されたパーティションを自動的に扱います。
* 各バイナリ（ブートローダー、パーティションテーブル、アプリケーションなど）のアドレスを、手で指定する必要がありません。

基本的な使い方は次のとおりです。

.. code-block:: bash

    openocd -f board/esp32-wrover-kit-3.3v.cfg -c "program_esp_bins build flasher_args.json verify exit"

コマンドの形式
""""""""""""""

OpenOCD の書き込みコマンド ``program_esp_bins`` の形式は次のとおりです。

``program_esp_bins <build_dir> <json_file> [verify] [reset] [exit] [compress] [no_clock_boost] [restore_clock] [no_skip_loaded] [force]``

 - ``build_dir`` - ``flasher_args.json`` があるビルドディレクトリへのパスです。
 - ``json_file`` - フラッシュ設定が入った JSON ファイルの名前です（通常は ``flasher_args.json`` ）。
 - その他の省略可能なパラメーターは、``program_esp`` コマンドと同じように動作します。詳細は :ref:`jtag-upload-app-debug` の節を参照してください。

アプリケーションのデバッグを始める準備ができました。下の節の手順に進んでください。

.. _jtag-debugging-launching-debugger:

デバッガーの起動
----------------

{IDF_TARGET_NAME} のツールチェーンには、GNU Debugger（略して GDB）が含まれます。ほかのツールチェーンのプログラムとともに、ファイル名 {IDF_TARGET_TOOLCHAIN_PREFIX}-gdb で提供されます。GDB は、ターミナルのコマンドラインから直接起動して操作できます。IDE（Eclipse や Visual Studio Code など）から起動し、ターミナルへコマンドを打つ代わりに GUI で操作することもできます。

デバッガーの使い方は、次のリンクで説明しています。

* `Eclipse でデバッガーを使う（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/using-debugger.html#jtag-debugging-using-debugger-eclipse>`_
* `コマンドラインでデバッガーを使う（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/using-debugger.html#jtag-debugging-using-debugger-command-line>`_
* `Configuration for Visual Studio Code Debug <https://docs.espressif.com/projects/vscode-esp-idf-extension/en/latest/debugproject.html>`__

まず `コマンドラインでデバッガーを使う（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/using-debugger.html#jtag-debugging-using-debugger-command-line>`_ でデバッガーが動作することを確認し、そのあと `Eclipse でデバッガーを使う（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/using-debugger.html#jtag-debugging-using-debugger-eclipse>`_ へ進むことをおすすめします。


.. _jtag-debugging-examples:

デバッグの例
------------

この節は、GDB に慣れていない人向けです。:example:`get-started/blink` にある簡単なアプリケーションを使い、`Eclipse のデバッグ例（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/debugging-examples.html#jtag-debugging-examples-eclipse>`_ のデバッグセッションを示します。次の操作を扱います。

1. `コード、コールスタック、スレッドを移動する（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/debugging-examples.html#jtag-debugging-examples-eclipse-01>`_
2. `ブレークポイントを設定し、解除する（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/debugging-examples.html#jtag-debugging-examples-eclipse-02>`_
3. `ターゲットを手動で停止する（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/debugging-examples.html#jtag-debugging-examples-eclipse-03>`_
4. `コードをステップ実行する（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/debugging-examples.html#jtag-debugging-examples-eclipse-04>`_
5. `メモリを確認し、設定する（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/debugging-examples.html#jtag-debugging-examples-eclipse-05>`_
6. `プログラムの変数を監視し、設定する（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/debugging-examples.html#jtag-debugging-examples-eclipse-06>`_
7. `条件付きブレークポイントを設定する（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/debugging-examples.html#jtag-debugging-examples-eclipse-07>`_

同じような操作を、`コマンドラインのデバッグ例（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/debugging-examples.html#jtag-debugging-examples-command-line>`_ から GDB で行う例もあります。

.. note::

    現在、`FreeRTOS オブジェクトのデバッグ（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/debugging-examples.html#jtag-debugging-examples-command-line-08>`_ は、コマンドラインのデバッグだけで使えます。


例へ進む前に、{IDF_TARGET_NAME} ターゲットをセットアップし、:example:`get-started/blink` を書き込んでください。


.. _jtag-debugging-building-openocd:

ソースから OpenOCD をビルドする
-------------------------------

このドキュメントの例では、:ref:`jtag-debugging-setup-openocd` の節で説明した、ビルド済みの OpenOCD バイナリを使います。

独自の要件のためにソースから OpenOCD をビルドする必要がある場合は、`OpenOCD のビルドワークフロー <https://github.com/espressif/openocd-esp32/blob/master/.github/workflows/build_openocd.yml>`_ を参照してください。各プラットフォーム（Windows、Linux、macOS）向けに OpenOCD をビルドする方法が示されています。

.. _jtag-debugging-semihosting:

セミホスティング
----------------

セミホスティングは、ターゲットの {IDF_TARGET_NAME} 上で動くコードが、デバッガー接続を通じてホスト PC と通信する仕組みです。たとえば、デバッグメッセージを表示したり、ファイルを読み書きしたりできます。

.. toctree::
    :maxdepth: 1

    セミホスティング（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/semihosting.html>

.. _jtag-debugging-tips-and-quirks:

ヒントと注意点
--------------

この節では、このガイドの各所から参照しているヒントと注意点へのリンクをまとめています。

.. toctree::
    :maxdepth: 2

    ヒントと注意点（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/tips-and-quirks.html>

関連ドキュメント
----------------

.. toctree::
    :hidden:

    :maxdepth: 1

    デバッガーの使い方（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/using-debugger.html>
    デバッグの例（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/debugging-examples.html>
    セミホスティング（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/semihosting.html>
    ヒントと注意点（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/tips-and-quirks.html>

- `デバッガーの使い方（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/using-debugger.html>`_
- `デバッグの例（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/debugging-examples.html>`_
- `セミホスティング（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/semihosting.html>`_
- `ヒントと注意点（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/jtag-debugging/tips-and-quirks.html>`_
- `トレース（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tracing/index.html>`_
- `ESP-Prog ボードの紹介 <https://docs.espressif.com/projects/espressif-esp-iot-solution/en/latest/hw-reference/ESP-Prog_guide.html>`__
