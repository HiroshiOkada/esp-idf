{IDF_TARGET_FEATURES:default="[NEEDS TO BE UPDATED]", esp32="WiFi/BT/BLE, silicon revision 1, 2 MB external flash", esp32s2="WiFi, silicon revision 0, 2 MB external flash", esp32s3="This is esp32s3 chip with 2 CPU core(s), WiFi/BLE, silicon revision 0, 2 MB external flash", esp32c2="WiFi/BLE, silicon revision 0, 2 MB embedded flash", esp32c3="WiFi/BLE, silicon revision 0, 2 MB external flash", esp32c6="WiFi/BLE, 802.15.4 (Zigbee/Thread), silicon revision v0.0, 2 MB external flash", esp32h2="BLE, 802.15.4 (Zigbee/Thread), silicon revision v0.1, 2 MB external flash", esp32p4="silicon revision v0.0, 2 MB external flash", esp32c5="WiFi/BLE, 802.15.4 (Zigbee/Thread), silicon revision v1.0, 2 MB external flash", esp32c61="WiFi/BLE, silicon revision v1.0, 2 MB external flash", esp32s31="WiFi/BT/BLE, 802.15.4 (Zigbee/Thread), silicon revision v0.0, 2 MB external flash"}

{IDF_TARGET_HEAP_SIZE:default="[NEEDS TO BE UPDATED]", esp32="298968", esp32s2="253900", esp32s3="390684", esp32c2="203888", esp32c3="337332", esp32c6="473816", esp32h2="268256", esp32p4="618848", esp32c5="348724", esp32c61="272868", esp32s31="480544"}

プロジェクトをビルドする
========================

次のコマンドでプロジェクトをビルドします。

.. code-block:: batch

    idf.py build

このコマンドはアプリケーションとすべての ESP-IDF コンポーネントをコンパイルし、ブートローダー、パーティションテーブル、アプリケーションのバイナリを生成します。

.. code-block:: none

    $ idf.py build
    Executing action: all (aliases: build)
    Running cmake in directory /path/to/hello_world/build
    Executing "cmake -G Ninja -B /path/to/hello_world/build -DPYTHON_DEPS_CHECKED=1 -DPYTHON=/home/user/.espressif/python_env/idf6.3_py3.14_env/bin/python -DESP_PLATFORM=1 -Wno-uninitialized -DCCACHE_ENABLE=False -DCONFIGDEP_ENABLE=True /path/to/hello_world"...
    -- IDF_TARGET not set, using default target: esp32
    -- Found Git: /usr/bin/git (found version "2.56.1")
    -- Minimal build - ON

    ... (more lines of build system output)

    [381/382] Generating binary image from built executable
    esptool v5.7.0
    Creating ESP32 image...
    Merged 3 ELF sections.
    Successfully created ESP32 image.
    Generated /path/to/hello_world/build/hello_world.bin
    [382/382] cd /path/to/hello_world/build && /home/user/.espressif/python_env/idf6.3_py3.14_env/bin/python /path/to/esp-idf/components/partition_table/check_sizes.py --offset 0x8000 partition --type app /path/to/hello_world/build/partition_table/partition-table.bin /path/to/hello_world/build/hello_world.bin
    hello_world.bin binary size 0x1e6c0 bytes. Smallest app partition is 0x100000 bytes. 0xe1940 bytes (88%) free.

    Project build complete. To flash, run:
     idf.py flash
    or
     idf.py -p PORT flash
    or
     python -m esptool --chip esp32 -b 460800 --before default-reset --after hard-reset write-flash --flash-mode dio --flash-size 2MB --flash-freq 40m 0x1000 build/bootloader/bootloader.bin 0x8000 build/partition_table/partition-table.bin 0x10000 build/hello_world.bin
    or from the "/path/to/hello_world/build" directory
     python -m esptool --chip esp32 -b 460800 --before default-reset --after hard-reset write-flash "@flash_args"

エラーがなければ、ビルドはファームウェアのバイナリ .bin ファイルを生成して終わります。


デバイスに書き込む
==================

前の手順でビルドした {IDF_TARGET_NAME} 向けバイナリを書き込むには、次を実行します。

.. code-block:: bash

    idf.py -p PORT flash

``PORT`` は {IDF_TARGET_NAME} ボードの USB ポート名に置き換えます。``PORT`` を指定しない場合、`idf.py <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/build-system.html#idf-py>`_ は使える USB ポートへ自動的に接続しようとします。

``idf.py`` の引数は、英語版の `idf.py <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/build-system.html#idf-py>`_ を参照してください。

.. note::

    ``flash`` はプロジェクトのビルドと書き込みをまとめて行うため、先に ``idf.py build`` を実行する必要はありません。

書き込みで問題が出た場合は、下の「補足」を見てください。詳しくは :doc:`flashing-troubleshooting` と :doc:`establish-serial-connection` も参照できます。

通常の動作
~~~~~~~~~~

書き込み中は、次のようなログが出ます。

.. include:: {IDF_TARGET_PATH_NAME}_output_log.inc
   :start-after: output_log

書き込みの最後まで問題がなければ、ボードは再起動して "hello_world" アプリケーションを開始します。

``idf.py`` の代わりに Eclipse または VS Code を使う場合は、`Eclipse プラグイン <https://github.com/espressif/idf-eclipse-plugin/blob/master/README.md>`_ と `VS Code 拡張 <https://github.com/espressif/vscode-esp-idf-extension/blob/master/docs/tutorial/install.md>`_ を参照してください。

出力をモニターする
==================

"hello_world" が動いているか確認するには、``idf.py -p PORT monitor`` と入力します（PORT はシリアルポート名に置き換えてください）。

このコマンドは `IDF Monitor <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-monitor.html>`_ を起動します。

.. code-block:: bash

    $ idf.py -p <PORT> monitor
    Running idf_monitor in directory [...]/esp/hello_world/build
    Executing "python [...]/esp-idf/tools/idf_monitor.py -b 115200 [...]/esp/hello_world/build/hello_world.elf"...
    --- idf_monitor on <PORT> 115200 ---
    --- Quit: Ctrl+] | Menu: Ctrl+T | Help: Ctrl+T followed by Ctrl+H ---
    ets Jun  8 2016 00:22:57

    rst:0x1 (POWERON_RESET),boot:0x13 (SPI_FAST_FLASH_BOOT)
    ets Jun  8 2016 00:22:57
    ...

起動時の診断ログが流れたあと、アプリケーションが出力した "Hello world!" が表示されます。

.. code-block:: none

        ...
        Hello world!
        Restarting in 10 seconds...
        This is {IDF_TARGET_PATH_NAME} chip with {IDF_TARGET_SOC_CPU_CORES_NUM} CPU core(s), {IDF_TARGET_FEATURES}
    Minimum free heap size: {IDF_TARGET_HEAP_SIZE} bytes
        Restarting in 9 seconds...
        Restarting in 8 seconds...
        Restarting in 7 seconds...

IDF Monitor を終了するには ``Ctrl+]`` を押します。

.. only:: esp32 or esp32c2

    書き込みの直後に IDF Monitor が失敗する、または上のメッセージの代わりに下のような文字化けが出る場合、ボードは 26 MHz の水晶を使っている可能性があります。多くの開発ボードは 40 MHz なので、ESP-IDF の既定もこの周波数です。

    .. figure:: ../../_static/get-started-garbled-output.png
        :align: center
        :alt: 文字化けした出力
        :figclass: align-center

    その場合は次のようにします。

    1. モニターを終了します。
    2. ``menuconfig`` に戻ります。
    3. ``CONFIG_XTAL_FREQ`` を 26 MHz にします。
    4. アプリケーションを再度 ``ビルドして書き込み`` ます。

    現在の ESP-IDF で {IDF_TARGET_NAME} が対応するメイン水晶の周波数は次のとおりです。

    .. list::

        :SOC_XTAL_SUPPORT_26M: - 26 MHz
        :SOC_XTAL_SUPPORT_32M: - 32 MHz
        :SOC_XTAL_SUPPORT_40M: - 40 MHz

.. note::

    ビルド、書き込み、モニターは次の一つのコマンドにまとめられます::

        idf.py -p PORT flash monitor

関連情報:

- ショートカットと IDF Monitor の詳細は `IDF Monitor <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-monitor.html>`_
- ``idf.py`` のコマンドとオプションは英語版の `idf.py <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/build-system.html#idf-py>`_

**これで {IDF_TARGET_NAME} を始める準備は整いました。**

ほかの :idf:`サンプル <examples>` を試すか、自分のアプリケーションの開発に進めます。

.. important::

    必要なハードウェアが {IDF_TARGET_NAME} にないため、一部のサンプルは {IDF_TARGET_NAME} に対応していません。

    サンプルをビルドする前に、README の ``Supported Targets`` 表を確認してください。表に {IDF_TARGET_NAME} が含まれるか、表自体がなければ、そのサンプルは {IDF_TARGET_NAME} で動作します。


補足
====

権限が拒否される
~~~~~~~~~~~~~~~~

一部の Linux ディストリビューションでは、{IDF_TARGET_NAME} への書き込み時に ``Could not open port <PORT>: Permission denied: '<PORT>'`` のようなエラーが出ます。:ref:`現在のユーザーを dialout や uucp などのグループに追加する <linux-dialout-group>` と解消できます。

Python の互換性
~~~~~~~~~~~~~~~

ESP-IDF は Python 3.11 以降に対応しています。この条件を満たす新しい OS への更新を推奨します。`ソース <https://www.python.org/downloads/>`_ から Python を入れる方法や、`pyenv <https://github.com/pyenv/pyenv>`_ のようなバージョン管理も使えます。

.. only:: esp32 or esp32s2 or esp32s3

    ..
        上の行にターゲットを追加するときは、windows-start-project.rst と linux-macos-start-project.rst の同じリストも更新してください。


    Board Support Package から始める
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    一部の開発ボードでは `Board Support Package（BSP） <https://github.com/espressif/esp-bsp>`_ を使うと、数個の関数呼び出しでボードを初期化でき、試作を早められます。

    BSP は通常、開発ボード上のハードウェア部品に対応します。ピン配置と初期化関数に加え、センサー、ディスプレイ、オーディオコーデックなどの外部部品向けドライバーも含みます。

    BSP は `IDF Component Manager <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-component-manager.html>`_ で配布され、`ESP Component Registry <https://components.espressif.com>`_ にあります。

    .. only:: esp32

        **プロジェクトに ESP-WROVER-KIT の BSP を追加する例:**

        .. code-block:: bash

            idf.py add-dependency esp_wrover_kit

    .. only:: esp32s2

        **プロジェクトに ESP32-S2-Kaluga-Kit の BSP を追加する例:**

        .. code-block:: bash

            idf.py add-dependency esp32_s2_kaluga_kit

    .. only:: esp32s3

        **プロジェクトに ESP-BOX の BSP を追加する例:**

        .. code-block:: bash

            idf.py add-dependency esp-box

    BSP の使用例は `BSP の examples ディレクトリ <https://github.com/espressif/esp-bsp/tree/master/examples>`_ にあります。

フラッシュの消去
~~~~~~~~~~~~~~~~

フラッシュを消去することもできます。フラッシュ全体を消すには次を実行します。

.. code-block:: bash

    idf.py -p PORT erase-flash

OTA データがある場合にそれを消すには、次を実行します。

.. code-block:: bash

    idf.py -p PORT erase-otadata

消去には時間がかかることがあります。実行中はデバイスを外さないでください。


関連ドキュメント
================

* :doc:`establish-serial-connection`
* `IDF Monitor <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-monitor.html>`_

.. toctree::
    :hidden:
    :maxdepth: 1

    establish-serial-connection
    flashing-troubleshooting
