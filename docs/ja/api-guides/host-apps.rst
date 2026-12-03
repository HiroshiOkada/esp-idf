ホスト上で ESP-IDF アプリケーションを実行する
=============================================

:link_to_translation:`en:[English]`

.. note::

    ホスト上で ESP-IDF アプリケーションを実行する機能は現在も実験的であり、API の安定性は保証されません。ただし、`ESP-IDF GitHub リポジトリ <https://github.com/espressif/esp-idf>`_ または `ESP32 フォーラム <https://esp32.com/>`_ からのユーザーフィードバックは大歓迎であり、ESP-IDF ホストベースアプリケーションの将来の設計に影響する可能性があります。

本ドキュメントは、Linux 上で ESP-IDF アプリケーションを実行する方法の概要と、典型的に Linux 上で実行できる ESP-IDF アプリケーションの種類を説明します。

はじめに
--------

通常、ESP-IDF アプリケーションはホストマシン上でビルド（クロスコンパイル）され、ESP チップへアップロード（フラッシュ）して実行され、UART/USB ポート経由でホストがモニタします。しかし ESP チップ上での実行は、さまざまな開発／利用／テストシナリオで制限になることがあります。

そのため、ESP-IDF アプリケーションを同じ Linux ホストマシン内で完全にビルド・実行することも可能です（以下「ホスト上で実行」と呼びます）。ホスト上で ESP-IDF アプリケーションを実行する利点は次のとおりです。

- ターゲットへアップロードする必要がない。
- ESP チップ上の実行と比べてホストマシン上では高速。
- ホストマシン以外の特定ハードウェアは不要。
- ソフトウェアテストの自動化とセットアップが容易。
- Valgrind などコードとランタイム分析用のツールが豊富。

多くの ESP-IDF コンポーネントはチップ固有のハードウェアに依存します。ホスト上で実行するときは、これらのハードウェア依存をモックまたはシミュレートする必要があります。ESP-IDF は現在、次のモックとシミュレーションアプローチをサポートしています。

1. `FreeRTOS POSIX/Linux シミュレータ <https://www.freertos.org/FreeRTOS-simulator-for-Linux.html>`_ を使い、FreeRTOS スケジューリングをシミュレートする。その上で他の API もホスト実行時にシミュレートまたは実装する。
2. `CMock <https://www.throwtheswitch.org/cmock>`_ を使い、すべての依存をモックしてコードを完全に分離して実行する。

名前にもかかわらず、FreeRTOS POSIX/Linux シミュレータは現在 macOS でも動作します。ホストマシン上での ESP-IDF アプリケーション実行はしばしばテストに使われます。しかし環境のシミュレーションと依存のモックはターゲットデバイスを完全には表現しません。ターゲットデバイス上のテストも依然として必要で、通常は統合とシステムテストにより重点を置きます。

.. note::

    ホスト上でアプリケーションを実行する別の方法として QEMU シミュレータがあります。ただし ESP-IDF アプリケーション向けの QEMU 開発はまだ進行中で、まだ文書化されていません。

CMock ベースのアプローチ
^^^^^^^^^^^^^^^^^^^^^^^^

本アプローチは `CMock <https://www.throwtheswitch.org/cmock>`_ フレームワークで、不足するハードウェアとソフトウェアの依存を解決します。ホスト上で動作する CMock ベースのアプリケーションは、必要なコードだけをコンパイルする（多くの場合モック化された依存のみでシステム全体ではない）という利点があります。モックの概要と ESP-IDF での設定・使用方法は :ref:`mocks` を参照してください。


POSIX/Linux シミュレータアプローチ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

FreeRTOS Linux シミュレータは ESP-IDF でプレビューターゲットとして利用できます。本シミュレータは各 FreeRTOS タスクを POSIX スレッド（pthread）として実行し、ESP-IDF コンポーネントをホスト上で動かし、ホスト実行時に ESP-IDF アプリケーションからアクセス可能にします。現在、すべてのコンポーネントが Linux をサポートしているわけではありません。さらに Linux 向けに移植された各コンポーネントの機能は、チップターゲット向けビルド時と比べて限定または異なる場合があります。目的のコンポーネントが Linux をサポートしているかは :ref:`component-linux-mock-support` を参照してください。

**スケジューリングモデル**

Linux シミュレータは *協調的プリエンプション* を使います。専用のスケジューラスレッドが ``configTICK_RATE_HZ`` で設定したレートでティックカウントを進め、pthread のブロック／アンブロックでタスクを切り替えます。タスクが FreeRTOS カーネルと相互作用したときだけコンテキストスイッチが起こるため、実ハードウェアのように命令レベルでプリエンプティブではありません。その結果:

.. list::
    - FreeRTOS API を一切呼ばずビジーループするタスクはプリエンプトされません。クリティカルセクションの出入り、yield、ブロックする可能性のある API（``vTaskDelay()``、``xQueueReceive()`` など）のように FreeRTOS カーネルと相互作用したときだけプリエンプションが起こります。
    - タイミングの粒度はティック周期（例: 100 Hz で 10 ms）に限定されます。
    - クリティカルセクションは割り込み無効化ではなくミューテックスで保護されます。

**制限事項**

.. list::
    - FreeRTOS API で作成されていないスレッドから、ブロックまたは yield する可能性のある FreeRTOS プリミティブ（キュー、セマフォ、タスク通知、``vTaskDelay()`` など）を呼ぶことはサポートされません。ただしクリティカルセクション（``taskENTER_CRITICAL`` / ``taskEXIT_CRITICAL``）は任意のスレッドから使えます。

ESP-IDF FreeRTOS モックコンポーネント（``tools/mocks/freertos``）を使う場合、これらの制限は当てはまりませんが、そのモックはスケジューリングを行いません。

.. only:: not esp32p4 and not esp32h4 and not esp32s31

    .. note::

        FreeRTOS POSIX/Linux シミュレータは :ref:`amazon_smp_freertos` を使うよう構成できます。ただしシミュレーションは依然としてシングルコアモード（``configNUM_CORES = 1``）で動作します。Amazon SMP FreeRTOS のサポートは、主に Amazon SMP FreeRTOS 向けに書かれた ESP-IDF アプリケーションとの API 互換性維持のためです。

モック使用の要件
----------------

.. include:: inc/linux-host-requirements.rst

モックを使う場合は ``Ruby`` も必要です。

ビルドと実行
------------

Linux 上でアプリケーションをビルドするには、ターゲットを ``linux`` に設定してからビルド・実行します。

.. code-block:: bash

  idf.py --preview set-target linux
  idf.py build
  idf.py monitor

別の Linux システム向けクロスコンパイル
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

既定ではアプリケーションはホストコンパイラでホストシステム向けにビルドされます。別の Linux システム（CPU アーキテクチャが異なる組み込み Linux デバイスなど）向けにビルドするには、``CMAKE_TOOLCHAIN_FILE`` でそのシステム用の CMake ツールチェーンファイルを渡します。

.. code-block:: bash

  idf.py --preview -DIDF_TARGET=linux -DCMAKE_TOOLCHAIN_FILE=/path/to/toolchain.cmake build

ツールチェーンファイルは ``CMAKE_TOOLCHAIN_FILE`` 環境変数でも設定できます。ツールチェーンファイルは通常ターゲットシステムの SDK（Yocto や Buildroot で生成された SDK など）が提供します。

次に注意してください。

- 上記要件のライブラリはターゲットシステムで利用可能である必要があり、通常ツールチェーンファイルが指定する sysroot 内にあります。
- クロスコンパイルしたアプリケーションは ``idf.py monitor`` では実行できません。ターゲットシステムにコピーしてそこで実行してください。
- ツールチェーンファイルを変更する場合は、先に ``idf.py fullclean`` を実行してください。

.. _host-apps-networking:

Linux ターゲット上のネットワーク
----------------------------------

``linux`` ターゲット向けビルドでは、ネットワークは 2 通りの方法で動作できます。

- **ホストソケット**: アプリケーションは Linux BSD ソケット API を使います。ESP-NETIF と関連コンポーネントはスタブ化される場合があります。:example:`protocols/sockets/tcp_client` を参照。
- **lwIP スタック**: ESP-IDF の lwIP スタックがコンパイルされ、FreeRTOS シミュレータ上で実行されます。ソケット API はホスト TCP/IP スタックではなく lwIP を呼び出します。TAP インターフェースで lwIP をホストネットワークにブリッジできます。:ref:`lwip-on-linux` と :example:`protocols/sockets/udp_client` を参照。

トラブルシューティング
----------------------

アプリケーションはホスト向けにコンパイルされるため、ホストで利用可能なすべてのツールでデバッグできます。例として Linux では `GDB <https://man7.org/linux/man-pages/man1/gdb.1.html>`_ と `Valgrind <https://linux.die.net/man/1/valgrind>`_ があります。デバッガが接続されていない場合、セグメンテーション違反と Abort シグナルハンドラーがカスタマイズされ、追加情報をユーザーに表示し ESP-IDF ツールとの互換性を高めます。

.. note::

  次の機能はデバッガでアプリケーションを実行する代替にはなりません。ログだけが収集される CI/CD で Linux 上でテストバッテリが走る場合など、追加情報を与えることを目的としています。多くの場合、実際の問題を追跡するにはデバッガを接続して再現する必要があります。デバッガの方が便利なことも多く、例えばアドレスを行番号に変換する必要がありません。

セグメンテーション違反
^^^^^^^^^^^^^^^^^^^^^^

Linux 上で、アプリケーションはセグメンテーション違反に遭遇するとエラーメッセージと簡易バックトレースを出力します。この情報でソースコード上の問題が発生した行を見つけられます。以下は Hello-World アプリケーションでのセグメンテーション違反の例です。

.. code-block::

  ...
  Hello world!
  ERROR: Segmentation Fault, here's your backtrace:
  path/to/esp-idf/examples/get-started/hello_world/build/hello_world.elf(+0x2d1b)[0x55d3f636ad1b]
  /lib/x86_64-linux-gnu/libc.so.6(+0x3c050)[0x7f49f0e00050]
  path/to/esp-idf/examples/get-started/hello_world/build/hello_world.elf(+0x6198)[0x55d3f636e198]
  path/to/esp-idf/examples/get-started/hello_world/build/hello_world.elf(+0x5909)[0x55d3f636d909]
  path/to/esp-idf/examples/get-started/hello_world/build/hello_world.elf(+0x2c93)[0x55d3f636ac93]
  path/to/esp-idf/examples/get-started/hello_world/build/hello_world.elf(+0x484e)[0x55d3f636c84e]
  /lib/x86_64-linux-gnu/libc.so.6(+0x89134)[0x7f49f0e4d134]
  /lib/x86_64-linux-gnu/libc.so.6(+0x1097dc)[0x7f49f0ecd7dc]

アドレス（``+0x...``）は相対バイナリアドレスであり、ソースコードの行番号へ変換する必要があります（下記参照）。

さらに、バックトレースはシグナルハンドラーから作成されるため、上から 2 つのスタックフレームは関心がありません。3 行目が問題が発生した最上位のスタックフレームです。

.. code-block::

  path/to/esp-idf/examples/get-started/hello_world/build/hello_world.elf(+0x6198)[0x55d3f636e198]

ソースコードの実際の行を取得するには、ファイル名と相対アドレス（この例では ``+0x6198``）を指定して ``addr2line`` を呼び出します。

.. code-block::

  $ addr2line -e path/to/esp-idf/examples/get-started/hello_world/build/hello_world.elf +0x6198
  path/to/esp-idf/components/esp_hw_support/port/linux/chip_info.c:13

ここからはホストで利用できる高度なデバッグツールで問題をさらに追跡してください。``addr2line`` の呼び出し方法は `addr2line マニュアルページ <https://linux.die.net/man/1/addr2line>`_ を参照してください。

アボート
^^^^^^^^

``abort()`` が呼ばれると、次の行が出力されます。

.. code-block::

  ERROR: Aborted

.. _component-linux-mock-support:

コンポーネントの Linux／モックサポート概要
------------------------------------------

ここでの「Yes」は、完全な実装またはモックを意味するとは限りません。部分的な実装またはモックを意味することもあります。通常、テストアプリケーションをビルド・実行するのに十分な機能が提供されるところまで実装またはモック化されます。

.. list-table::
   :header-rows: 1
   :widths: 20 10 10

   * - コンポーネント
     - モック
     - シミュレーション
   * - cmock
     - No
     - Yes
   * - driver
     - Yes
     - No
   * - esp_app_format
     - No
     - Yes
   * - esp_common
     - No
     - Yes
   * - esp_event
     - Yes
     - Yes
   * - esp_http_client
     - No
     - Yes
   * - esp_http_server
     - No
     - Yes
   * - esp_https_server
     - No
     - Yes
   * - esp_hw_support
     - Yes
     - Yes
   * - esp_netif
     - Yes
     - Yes
   * - esp_netif_stack
     - No
     - Yes
   * - esp_partition
     - Yes
     - Yes
   * - esp_rom
     - No
     - Yes
   * - esp_system
     - No
     - Yes
   * - esp_timer
     - Yes
     - No
   * - esp_tls
     - Yes
     - Yes
   * - fatfs
     - No
     - Yes
   * - freertos
     - Yes
     - Yes
   * - hal
     - No
     - Yes
   * - heap
     - No
     - Yes
   * - http_parser
     - Yes
     - Yes
   * - json
     - No
     - Yes
   * - linux
     - No
     - Yes
   * - log
     - No
     - Yes
   * - lwip
     - Yes
     - Yes
   * - mbedtls
     - No
     - Yes
   * - mqtt
     - No
     - Yes
   * - nvs_flash
     - No
     - Yes
   * - partition_table
     - No
     - Yes
   * - protobuf-c
     - No
     - Yes
   * - pthread
     - No
     - Yes
   * - soc
     - No
     - Yes
   * - spiffs
     - No
     - Yes
   * - spi_flash
     - Yes
     - No
   * - tcp_transport
     - Yes
     - No
   * - unity
     - No
     - Yes
