IDF フロントエンド - ``idf.py``
***********************************

:link_to_translation:`en:[English]`

``idf.py`` コマンドラインツールは、プロジェクトのビルド、デプロイ、デバッグなどを容易に管理するフロントエンドを提供します。次のような複数のツールを扱います。

- CMake_ — プロジェクトのビルド構成
- Ninja_ — プロジェクトのビルド
- `esptool`_ — ターゲットへのフラッシュ

:ref:`Windows でのプロジェクト設定 <get-started-configure>`、:ref:`Linux または macOS <get-started-configure-linux-macos>` では、``idf.py`` でプロジェクトを設定・ビルド・フラッシュする手順を簡潔に説明しています。

.. important::

  ``idf.py`` は ESP-IDF プロジェクトディレクトリ、つまり ``CMakeLists.txt`` を含むディレクトリで実行してください。``Makefile`` を含む旧形式プロジェクトは ``idf.py`` と互換性がありません。

コマンド
========

新規プロジェクトの開始: ``create-project``
--------------------------------------------

.. code-block:: bash

    idf.py create-project <project name>

このコマンドは新しい ESP-IDF プロジェクトを作成します。``--path`` オプションで作成先フォルダを指定できます。``--cpp`` を渡すと ``app_main`` を C リンクのまま C++ ソースファイル（<project name>.cpp）を作成し、``.c`` ファイルの代わりにします。

作成されるプロジェクトは、:doc:`CMake ベースのビルドシステム v2 </api-guides/build-system-v2/index>` を使います。

新規コンポーネントの作成: ``create-component``
----------------------------------------------

.. code-block:: bash

    idf.py create-component <component name>

このコマンドはビルドに必要な最小ファイルセットを持つ新しいコンポーネントを作成します。``-C`` オプションでコンポーネントの作成ディレクトリを指定できます。コンポーネントの詳細は :ref:`コンポーネント CMakeLists ファイル <component-directories>` を参照してください。

.. _selecting-idf-target:

ターゲットチップの選択: ``set-target``
--------------------------------------

ESP-IDF は複数ターゲット（チップ）をサポートします。お使いの ESP-IDF バージョンでサポートされるターゲットの一覧は ``idf.py --list-targets`` で確認できます。

.. code-block:: bash

    idf.py set-target <target>

このコマンドは現在のプロジェクトターゲットを設定します。

.. important::

    ``idf.py set-target`` はビルドディレクトリをクリアし、``sdkconfig`` を最初から再生成します。古い ``sdkconfig`` は ``sdkconfig.old`` として保存されます。

.. note::

    ``idf.py set-target`` コマンドの動作は次と同等です。

    1. ビルドディレクトリのクリア（``idf.py fullclean``）
    2. sdkconfig ファイルの削除（``mv sdkconfig sdkconfig.old``）
    3. 新しいターゲットでのプロジェクト設定（``idf.py -DIDF_TARGET=esp32 reconfigure``）

``IDF_TARGET`` は環境変数（例: ``export IDF_TARGET=esp32s2``）または CMake 変数（例: CMake または ``idf.py`` への ``-DIDF_TARGET=esp32s2``）として渡すこともできます。主に一種類のチップを扱う場合、環境変数の設定が便利です。

プロジェクトの ``IDF_TARGET`` 既定値を指定するには、``sdkconfig.defaults`` に ``CONFIG_IDF_TARGET`` を追加します（例: ``CONFIG_IDF_TARGET="esp32s2"``）。他の方法（環境変数、CMake 変数、``idf.py set-target``）で ``IDF_TARGET`` が指定されない場合、この値が使われます。

いずれの方法でもターゲットが設定されていない場合、ビルドシステムは ``esp32`` を既定にします。

グラフィカル設定ツールの起動: ``menuconfig``
--------------------------------------------

.. code-block:: bash

  idf.py menuconfig

プロジェクトのビルド: ``build``
-------------------------------

.. code-block:: bash

  idf.py build

このコマンドはカレントディレクトリのプロジェクトをビルドします。複数ステップを含む場合があります。

  - 必要ならビルドディレクトリを作成します。既定のサブディレクトリは ``build`` ですが、``-B`` で変更できます。
  - 必要に応じて CMake_ を実行し、プロジェクトを設定してメインビルドツール用のビルドファイルを生成します。
  - メインビルドツール（Ninja_ または `GNU Make`）を実行します。既定では自動検出されますが、``idf.py`` に ``-G`` を渡して明示指定できます。

ビルドは増分です。前回ビルド以降にソースや設定が変わっていなければ、何も行われません。

``app``、``bootloader``、``partition-table`` 引数で、アプリ・ブートローダ・パーティションテーブルのみをビルドすることもできます。

ビルド出力の削除: ``clean``
---------------------------

.. code-block:: bash

  idf.py clean

このコマンドはビルドディレクトリからプロジェクトのビルド出力ファイルを削除します。次回ビルドで完全再ビルドされます。ビルドフォルダ内の CMake 設定出力は削除しません。

ビルド内容の完全削除: ``fullclean``
-----------------------------------

.. code-block:: bash

  idf.py fullclean

このコマンドはビルドディレクトリの内容をすべて削除し、CMake 設定出力も含みます。次回ビルドでは CMake が最初から設定します。ビルドディレクトリ内の**すべての**ファイルを再帰的に削除するため注意してください。プロジェクト設定は削除されません。

.. _flash-with-idf-py:

プロジェクトのフラッシュ: ``flash``
-----------------------------------

.. code-block:: bash

    idf.py flash

必要なら自動でビルドしてからターゲットにフラッシュします。``-p`` と ``-b`` でシリアルポート名とフラッシャボーレートを設定できます。

.. note::

    環境変数 ``ESPPORT`` と ``ESPBAUD`` で ``-p`` と ``-b`` の既定値を設定できます。コマンドラインで指定すると既定を上書きします。

``idf.py`` は内部で ``esptool`` の ``write-flash`` を使います。``--extra-args`` でフラッシュ書き込みの追加引数を渡せます。たとえば `外部 SPI フラッシュチップへの書き込み <https://docs.espressif.com/projects/esptool/en/latest/esptool/advanced-options.html#custom-spi-pin-configuration>`_ には ``idf.py flash --extra-args="--spi-connection <CLK>,<Q>,<D>,<HD>,<CS>"`` を使います。利用可能な引数の一覧は ``esptool write-flash --help`` または `esptool ドキュメント <https://docs.espressif.com/projects/esptool/en/latest/esptool/index.html>`_ を参照してください。

``build`` と同様、``app``、``bootloader``、``partition-table`` で該当部分のみフラッシュできます。

既定では、以前フラッシュしたバイナリがあると ``idf.py flash`` は高速再フラッシュ（変更セクタのみ）を試みます。ビルドディレクトリに ``*_flashed.bin`` があると、変更領域のみ書き込むよう ``esptool`` を設定します。開発中の繰り返しフラッシュが速くなります。フラッシュ上のファイルは検証され、不一致ならフルフラッシュに切り替わります。

``*_flashed.bin`` がない場合、``idf.py flash`` はデバイスフラッシュを先に確認し、既にあるファイルはスキップします（``idf.py flash -a`` や ``--all`` 使用時は除く）。

フラッシュ成功のたび、ビルドシステムはフラッシュしたファイルのコピーを ``_flashed`` 接尾辞付きでビルドディレクトリに保存します（例: ``bootloader_flashed.bin``）。次回 ``idf.py flash`` の高速再フラッシュに自動使用されます。

高速再フラッシュはバイナリ変更の最小化 （``CONFIG_APP_BUILD_MINIMIZE_BINARY_CHANGES``）の有無に関係なく動作します。このオプションを有効にするとアプリバイナリのレイアウトを変え、変更を局所化して再フラッシュ効率をさらに上げられます。アプリバイナリが大きくなる場合があり、本番ビルドでは推奨されません。

フルフラッシュ
^^^^^^^^^^^^^^

.. code-block:: bash

    idf.py flash -a

    idf.py flash --all

``-a`` または ``--all`` は常にフルフラッシュです（変更セクタのみではなくバイナリ全体）。フラッシュ消去後、空フラッシュの新デバイスへフラッシュする場合、または以前のバイナリに依存したくない場合に使います。

フラッシュ内容信頼モード
^^^^^^^^^^^^^^^^^^^^^^^^

.. code-block:: bash

    idf.py flash -t

    idf.py flash --trust-flash-content

高速再フラッシュ時、``-t`` または ``--trust-flash-content`` は再フラッシュ不要なファイルの MD5 検証をスキップして高速化します（例: 前回フラッシュ以降 ``bootloader.bin`` が変わっていない場合）。前回 ``idf.py flash`` 以降デバイスフラッシュが改ざんされていないと確信できる場合のみ使用してください。

.. _merging-binaries:

バイナリのマージ: ``merge-bin``
-------------------------------

.. code-block:: bash

  idf.py merge-bin [-o output-file] [-f format] [<format-specific-options>]

ESP-IDF なしで別マシンへ転送してフラッシュする場合など、``idf.py build`` の複数ファイルの代わりに 1 ファイルがあると便利なことがあります。

``idf.py merge-bin`` はプロジェクト設定に従いブートローダ、パーティションテーブル、アプリその他パーティションをマージし、ビルドフォルダに ``merged-binary.[bin|hex]`` を作成します。

バイナリ（raw）、IntelHex（hex）、UF2（uf2）形式で出力できます。

uf2 バイナリは :ref:`idf.py uf2 <generate-uf2-binary>` でも生成できます。``idf.py uf2`` は ``idf.py merge-bin -f uf2`` と機能的に同等ですが、``idf.py merge-bin`` は上記形式へのマージでより多くのオプションがあります。

使用例:

.. code-block:: bash

  idf.py merge-bin -o my-merged-binary.bin -f raw

形式固有のオプションは次のとおりです。

- raw 形式のみ:

  - ``--flash-offset`` : 指定オフセットへフラッシュするマージバイナリを作成します（既定 0x0 ではなく）。
  - ``--pad-to-size`` : 設定時、最終バイナリを FF バイトでパディングし、フラッシュ全体をイメージで埋めてフラッシュ時にチップ全体を書き換えます。

- uf2 形式のみ:

  - ``--md5-disable`` : 各ブロック末尾の MD5 チェックサムを無効にします。`tinyuf2 <https://github.com/adafruit/tinyuf2>`__ との統合などに有用です。

.. _probe-boards:

接続中のボードの一覧: ``probe-boards``
--------------------------------------

.. code-block:: bash

    idf.py probe-boards

このコマンドは、コンピュータに接続されている Espressif のボードを一覧します。各ボードについて、チップ、MAC アドレス、および到達するすべての方法を示します。``-p`` に渡せるシリアルポートと、デバッガが使える PAD JTAG アダプタ （チップの JTAG ピンに接続） です。同じチップにつながる接続は 1 つのボードの下にまとめて表示され、PAD JTAG アダプタの制限は後述します。このコマンドは、プロジェクトなしで、どのディレクトリからでも動作します。

.. warning::

    プローブはチップをリセットします。唯一の例外は、すでにダウンロードモードにある USB-OTG ポート上のチップです。そのチップはダウンロードモードのままです。

出力例:

.. code-block:: none

    2 board(s) identified.

    esp32     MAC 24:6f:28:aa:bb:cc
      UART    /dev/ttyUSB1               USB 1-1.4
      JTAG                               USB 1-1.4

    esp32c6   MAC f0:f5:bd:01:86:20
      USJ     /dev/ttyACM0

接続の種類は ``USJ`` （USB-Serial/JTAG） 、``UART`` 、``OTG`` 、または ``JTAG`` （PAD JTAG アダプタ） です。ボードに識別された接続が複数あるとき、JSON 出力でも常にこの順で並びます。チップにつながらなかったポートは、理由とともに ``Unidentified:`` の下に一覧されます。

既定では、Espressif のデバイスと既知の USB-UART ブリッジだけが開かれます。Bluetooth のシリアルポートなど、その他のポートは数えるだけです。``--all`` はそれらを一覧し、``--probe-all`` はそれらもプローブします。

その他のオプション:

- ``-p PORT``: このポートだけをプローブします。ESP-Prog のような PAD JTAG アダプタの UART チャネルである場合、そのアダプタの JTAG チャネルもスキャンします。
- ``--target-filter TARGET``: このチップのボードだけを表示します。たとえば ``esp32c6`` です。
- ``--connect-attempts N``: シリアルポートごとの接続試行回数です。既定は 2 です。
- ``--no-jtag``: PAD JTAG アダプタのスキャンを省略します。
- ``--json``: IDE やスクリプト向けに、レポートを JSON で出力します。

PAD JTAG アダプタについては、OpenOCD の ``esp_detect_config.py`` スクリプトを使い、FT2232 ベースのアダプタ （ESP-Prog や ESP-WROVER-KIT 上のものなど） だけが識別されます。そのようなアダプタの JTAG チャネルは、シリアルポートとしては開かれません。例外は Windows で、EEPROM のシリアル番号がない FT2232 の JTAG チャネルが、WinUSB ではなく FTDI のシリアルドライバを使う場合です。そのドライバは、COM ポートがどのチャネルに属するかを区別しないため、両方のチャネルがシリアルポートとしてプローブされます。

デバッグセッションなど、別の OpenOCD インスタンスが動いている場合、アダプタとその UART チャネルはスキャンされません。ただし、デバッグ中のチップが自身の USB ポートや別の USB-UART ブリッジでも接続されている場合は、引き続きプローブされ、したがってリセットされます。

Linux では、``-p`` がそれらのうち 1 つだけを指定していても、OpenOCD は接続中のすべての FT2232 アダプタの JTAG チャネルからシリアルドライバを切り離します。そのチャネルの ``/dev/ttyUSB`` ポートは、アダプタを挿し直すと戻ります。たとえば 2 つのシリアルポートとして使う FT2232 ケーブルでは、``--no-jtag`` を使って残してください。

PAD JTAG アダプタの JTAG スキャンが識別するのはチップの型だけで、個々のチップではありません。そのため、アダプタの UART チャネルと JTAG チャネルが同じチップ型を報告するときは、2 つの異なるチップへ配線されていても、JTAG チャネルはその UART チャネルのボードに表示されます。UART チャネルがどのチップにも届かない場合、または別の型のチップに届く場合、同じチップが別のボードに一覧されていても、JTAG チャネルは単独のボードとして表示されます。

エラー解決のヒント
==============================

``idf.py`` はエラー解決のヒントを提示します。ヒントデータベースは :idf_file:`tools/idf_py_actions/hints.yml` にあります。さらに ESP-IDF コンポーネントまたはプロジェクトコンポーネントルートの ``hints.yml`` からコンポーネント固有ヒントを読み込みます。エラーに一致するヒントがあれば表示されます。menuconfig ターゲットは現時点で自動ヒントの対象外です。

不要な場合は ``idf.py`` の ``--no-hints`` でヒントをオフにできます。

重要な注意事項
===============

複数の ``idf.py`` コマンドを 1 行にまとめられます。例: ``idf.py -p COM4 clean flash monitor`` はクリーン後にビルド・フラッシュし、シリアルモニターを起動します。

同一呼び出し内の複数コマンドの順序は重要ではありません。ビルド後フラッシュなど正しい順序で自動実行されます。

``idf.py`` が未知のコマンドはビルドシステムターゲットとして実行を試みます。

``idf.py`` は bash、zsh、fish 向けに `シェル自動補完 <https://click.palletsprojects.com/shell-completion/>`_ をサポートします。

``idf.py`` の自動補完は ``export`` コマンドで有効化します（:ref:`Windows の環境セットアップ <get-started-set-up-env>`、:ref:`Linux または macOS <get-started-set-up-env-linux-macos>`）。TAB キーで補完します。``idf.py -`` と入力して TAB でオプションを補完できます。

PowerShell 向け自動補完は将来予定です。

PowerShell は ``-`` で始まる未引用引数を最初の ``.`` で 2 つに分割します（`PowerShell issue #6291 <https://github.com/PowerShell/PowerShell/issues/6291>`__ 参照）。例: ``idf.py -DSDKCONFIG=build/sdkconfig.prod build`` は ``-DSDKCONFIG=build/sdkconfig`` と ``.prod`` を渡します。回避するには引用符 ``"-DSDKCONFIG=build/sdkconfig.prod"``、または ``-D`` の後にスペース ``-D SDKCONFIG=build/sdkconfig.prod`` を使います。

高度なコマンド
=================

ドキュメントを開く: ``docs``
--------------------------------

.. code-block:: bash

  idf.py docs

このコマンドはブラウザでプロジェクトターゲットと ESP-IDF バージョンのドキュメントを開きます。

サイズの表示: ``size``
----------------------

.. code-block:: bash

  idf.py size

このコマンドは占有 RAM・フラッシュ、セクション（``.bss`` など）サイズを含むアプリサイズ情報を表示します。

.. code-block:: bash

  idf.py size-components

同様に、プロジェクトで使う各コンポーネントの同じ情報を表示します。

.. code-block:: bash

  idf.py size-files

プロジェクト内のソースファイルごとのサイズ情報を表示します。

オプション
^^^^^^^^^^

- ``--format`` で出力形式を指定します（``text``、``csv``、``json2``、``tree``、``raw``、既定 ``text``）。
- ``--output-file`` で標準出力の代わりに出力するファイル名を任意指定できます。

プロジェクトの再設定: ``reconfigure``
--------------------------------------

.. code-block:: bash

  idf.py reconfigure

このコマンドは必要でなくても CMake_ を再実行します。通常は不要ですが、ソースツリーへのファイル追加・削除後や CMake キャッシュ変数変更後に有用です。例: ``idf.py -DNAME='VALUE' reconfigure`` で CMake キャッシュの ``NAME`` を ``VALUE`` に設定できます。

Python バイトコードのクリーン: ``python-clean``
-----------------------------------------------

.. code-block:: bash

  idf.py python-clean

このコマンドは ESP-IDF ディレクトリから生成された Python バイトコードを削除します。ESP-IDF や Python 版を切り替えると問題になることがあるため、Python 版変更後の実行を推奨します。

.. _generate-uf2-binary:

UF2 バイナリの生成: ``uf2``
---------------------------

.. code-block:: bash

  idf.py uf2

このコマンドはビルドディレクトリに UF2（`USB Flashing Format <https://github.com/microsoft/uf2>`_) バイナリ ``uf2.bin`` を生成します。フラッシュに必要なブートローダ、アプリ、パーティションテーブルを含みます。

この UF2 ファイルは `ESP USB Bridge <https://github.com/espressif/esp-usb-bridge>`_ を実行する別 ESP が公開する USB マスストレージへコピーでき、ブリッジ MCU がターゲット MCU をフラッシュします。エクスプローラーで見えるドライブへコピー（ドラッグアンドドロップ）するだけです。

アプリのみの UF2（ブートローダとパーティションテーブルなし）は ``uf2-app`` を使います。

``idf.py uf2`` は :ref:`上記 <merging-binaries>` の ``idf.py merge-bin -f uf2`` と機能的に同等ですが、``idf.py merge-bin`` は uf2 以外の形式にもより柔軟なオプションがあります。

.. code-block:: bash

  idf.py uf2-app

Otadata パーティションの読み取り: ``read-otadata``
--------------------------------------------------

.. code-block:: bash

  idf.py read-otadata

このコマンドは、現在選択されている OTA アプリスロット情報を格納する ``otadata`` パーティションの内容を表示します。``otadata`` の詳細は :doc:`/api-reference/system/ota` を参照してください。

ESP-IDF MCP サーバー
--------------------

ESP-IDF MCP（Model Context Protocol）サーバーは AI と ESP-IDF プロジェクトを統合します。MCP サーバーは標準化プロトコルで AI アシスタントがプロジェクトと対話するためのツールとリソースを提供します。自然言語で「ターゲットを esp32 に設定」「このプロジェクトをビルド」などと指示できます。

MCP サーバーの起動
^^^^^^^^^^^^^^^^^^

AI アシスタントで MCP サーバーを使うには、エージェントまたは IDE でサーバー起動を設定します。方法は 2 つです。

1. ``eim run`` の使用（推奨）: ESP-IDF Installation Manager（EIM）で ESP-IDF 環境が有効な新プロセスを起動します。EIM 0.8.1 以降で、**ESP-IDF は EIM インストーラ経由である必要があります**。最も簡単で、先にシェルで ESP-IDF を有効化する必要はありません。

.. code-block:: bash

  eim run "idf.py mcp-server"

2. ``idf.py`` を直接使用: ESP-IDF 環境が有効なシェルから ``idf.py mcp-server`` を実行します。任意のディレクトリから起動できます。``idf.py -C <project_dir> mcp-server`` または ``IDF_MCP_WORKSPACE_FOLDER`` で既定プロジェクトを設定します。起動時にプロジェクト未設定の場合は、各ツール呼び出しでプロジェクトディレクトリを明示します。

.. code-block:: bash

  idf.py mcp-server

.. note::

    MCP サーバーには ``mcp`` 機能のインストールが必要です。EIM インストーラでインストールしてください。機能のインストール方法は `EIM documentation > CLI Configuration - Global features <https://docs.espressif.com/projects/idf-im-ui/en/latest/cli_configuration.html#global-features-all-versions>`_ を参照してください。

.. note::

    ``mcp-server`` は MCP JSON-RPC トランスポートに stdout を使います。このコマンド使用時 ``idf.py`` は通常の情報メッセージ（``Executing action:`` など）を表示しません。stdout を汚さないため、他の ``idf.py`` コマンドと組み合わせられません。

利用可能なツールとリソース
^^^^^^^^^^^^^^^^^^^^^^^^^^

MCP サーバーは次のツールを提供します。

- ``set target``: ESP-IDF ターゲットを設定（esp32、esp32s3、esp32c6 など）
- ``build project``: 現在のターゲットで ESP-IDF プロジェクトをビルド
- ``flash project``: ビルド済みプロジェクトを接続デバイスへフラッシュ（ポート名で指定）
- ``clean project``: ビルド成果物をクリーン
- ``create project``: サンプルテンプレートから新規 ESP-IDF プロジェクトを作成（プロジェクトがなくても可）
- ``monitor device``: フラッシュ済みデバイスでスクリプト化されたシリアルモニターセッションを実行し期待出力を待つ。:ref:`mcp-monitor-device` を参照

プロジェクトツールは任意の ``project_dir`` 引数を受け付けます。省略時は起動時に設定したディレクトリ（``-C`` または ``IDF_MCP_WORKSPACE_FOLDER``）を対象にします。複数プロジェクトや起動時未設定の場合は AI に明示的なプロジェクトディレクトリの使用を指示できます。``create project`` と ``monitor device`` は例外です。前者は新プロジェクトの親 ``path`` を取り、後者はプロジェクトディレクトリではなくデバイスと通信します。

MCP サーバーは次のリソースも提供します。

- ``project://config``: 現在のプロジェクト設定を取得
- ``project://status``: 現在のビルド状態と成果物を取得
- ``project://devices``: 接続デバイス一覧を取得

.. _mcp-monitor-device:

デバイスのモニタリング
^^^^^^^^^^^^^^^^^^^^^^

``monitor device`` ツールで AI アシスタントはフラッシュ済みデバイスの出力を観察できます。例: 「フラッシュして 30 秒以内に ``Minimum free heap size`` が出力されるか確認」。アシスタントは出力を待ち、結果を報告します。

完全なシリアルログはファイルに保存されます。短いステータス以上の詳細が必要ならログ検索を依頼してください。

IDE と AI エージェントへの ESP-IDF MCP サーバー追加
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Cursor IDE
~~~~~~~~~~

Cursor の ``mcp.json`` に ESP-IDF MCP サーバー設定を追加します。

.. code-block:: json

  {
    "mcpServers": {
      "esp-idf-eim": {
        "command": "eim",
        "args": [
          "run",
          "idf.py mcp-server"
        ],
        "env": {
          "IDF_MCP_WORKSPACE_FOLDER": "${workspaceFolder}"
        }
      }
    }
  }

Cursor IDE で ESP-IDF MCP サーバーを使うには ESP-IDF プロジェクトフォルダを開き AI チャットを使います。AI アシスタントは ESP-IDF 固有ツールでビルド、フラッシュ、管理を支援します。

``IDF_MCP_WORKSPACE_FOLDER`` は ESP-IDF プロジェクトがあるディレクトリを MCP サーバーに伝え、正しいプロジェクト文脈で設定・ビルドファイルにアクセスし、適切な場所でビルドやフラッシュを行えます。

Claude Desktop
~~~~~~~~~~~~~~

Claude CLI で ESP-IDF MCP サーバーを追加します。

``eim`` 使用時（事前の ESP-IDF 有効化不要）:

.. code-block:: bash

  claude mcp add --transport stdio esp-idf-eim -- eim run "idf.py mcp-server"

``idf.py`` 使用時（有効化済み ESP-IDF 環境で実行）:

.. code-block:: bash

  claude mcp add --transport stdio esp-idf -- idf.py mcp-server

ESP-IDF プロジェクトディレクトリで ``claude`` を実行して AI アシスタントとチャットします。


設定プリセット: ``--preset``
================================

ESP-IDF は `CMake presets`_ で複数ビルド設定の管理を簡素化します。ビルドディレクトリ、キャッシュ変数、その他 CMake 設定を指定する再利用可能なプロファイルを定義できます。

.. code-block:: bash

  idf.py --preset <preset-name> build

指定した設定プリセットでプロジェクトをビルドします。プリセットはビルドディレクトリ、CMake キャッシュ変数（``SDKCONFIG`` パス含む）、ジェネレータ設定などを定義します。

プリセット定義ファイル
----------------------

プロジェクトルートに ``CMakePresets.json`` または ``CMakeUserPresets.json`` を置き **configuration presets** を定義します。例:

.. code-block:: json

  {
      "version": 3,
      "configurePresets": [
          {
              "name": "default",
              "binaryDir": "build/default",
              "displayName": "Default Configuration",
              "cacheVariables": {
                  "SDKCONFIG": "./build/default/sdkconfig"
              }
          },
          {
              "name": "production",
              "binaryDir": "build/production",
              "displayName": "Production Build",
              "cacheVariables": {
                  "SDKCONFIG_DEFAULTS": "sdkconfig.defaults.prod_common;sdkconfig.defaults.production",
                  "SDKCONFIG": "./build/production/sdkconfig"
              }
          }
      ]
  }

.. note::

    ``version`` フィールドは CMake Presets の JSON スキーマバージョンです。本例は ESP-IDF がサポートする最小 CMake バージョンに合わせ ``3`` です。より新しい CMake では ``version`` を増やせます。`CMake Presets`_ を参照してください。

**現在の制限**

- ESP-IDF は現時点でプリセット継承の ``inherits`` フィールドをサポートしません。継承を含むプリセットは警告を表示します。

自動プリセット選択
------------------

プリセット未指定で ``CMakePresets.json`` がある場合、``idf.py`` は自動選択します。

1. ``default`` という名前があればそれを使用します。
2. なければファイル内の最初のプリセットを選択します。

.. note::

    環境変数 ``IDF_PRESET`` で既定プリセット名を設定できます（例: ``export IDF_PRESET=production``）。コマンドライン引数が環境変数より優先されます。

**SDKCONFIG ファイルの配置**

既定では ``sdkconfig`` はプロジェクトルートに作成されます。CMake プリセット使用時は ``SDKCONFIG`` キャッシュ変数でカスタム配置を指定できます。

完全な例は :example_file:`Multiple Build Configurations Example <build_system/cmake/multi_config/README.md>` を参照してください。

.. _idf_py_global_options:

グローバルオプション
====================

ルートレベルオプション一覧は ``idf.py --help`` です。サブコマンド固有オプションは ``idf.py <command> --help`` （例: ``idf.py monitor --help``）です。有用なオプションの例:

- ``-C <dir>`` でカレントワーキングディレクトリ以外をプロジェクトディレクトリにできます。
- ``-B <dir>`` で既定の ``build`` サブディレクトリ以外をビルドディレクトリにできます。
- ``--ccache`` は CCache_ インストール時、ソースコンパイルで CCache_ を有効化し、ビルド時間を大幅短縮できる場合があります。

.. important::

    古い CCache_ バージョンは一部プラットフォームで不具合があるため、期待どおり再ビルドされない場合は CCache_ を無効にして再ビルドしてください。恒久有効化は環境変数 ``IDF_CCACHE_ENABLE`` を非ゼロに設定します。

- ``--configdep`` または ``--no-configdep`` で ``esp-idf-configdep`` による再ビルド最適化を有効/無効にします。このツールはコンパイラ生成依存ファイルを後処理し、``sdkconfig.h`` 変更による不要再ビルドを減らします。少数の設定オプションが頻繁に変わる場合に特に有用です。既定で有効です。恒久設定は ``IDF_CONFIGDEP_ENABLE`` を ``1`` または ``0`` にします。

- ``-v`` で ``idf.py`` とビルドシステムの詳細ビルド出力を得られます。
- ``--cmake-warn-uninitialized`` （``-w``）で CMake がプロジェクトディレクトリ内の未初期化変数警告のみ表示します。CMake 内部の変数警告のみで、他のビルド警告は制御しません。このオプションは、``idf.py`` が CMake を実行するとき、たとえば ``idf.py -w reconfigure`` のときに効きます。CMake 4.4 より古い場合、その CMake 実行にだけ適用されます。CMake 4.4 以降では、ビルドディレクトリの CMake キャッシュに残り、ビルドが後から始める CMake 実行でも警告が出ます。``PATH`` 上の CMake が 4.4 以降の場合、``-w`` なしでプロジェクトを設定またはビルドする次の ``idf.py`` コマンド、たとえば ``idf.py build`` は、警告を止めるために CMake を再び実行します。``warnings.uninitialized`` を ``true`` にする CMake プリセットも、``-w`` と同じ効果があります。恒久有効化は ``IDF_CMAKE_WARN_UNINITIALIZED`` を非ゼロにします。
- ``--no-hints`` でエラー解決ヒントと出力キャプチャを無効にします。

``@file`` 経由での引数渡し
--------------------------

``@`` 付きファイルで複数引数を ``idf.py`` に渡せます。ファイル内の引数は改行またはスペース区切りで、idf.py コマンドラインと同じ順序で展開されます。

例として `custom_flash.txt` があるとします。

.. code-block:: bash

  flash --baud 115200

実行: ``idf.py "@custom_flash.txt" monitor``

ファイル引数は追加のコマンドライン引数と組み合わせられ、複数の ``@`` ファイルも同時に使えます。例: ``idf.py "@custom_flash.txt" "@another_config.txt" monitor``

``@filename`` による設定プロファイルファイル作成の例は、Multiple Build Configurations Example の `Create configuration profile files <profile_file_>`_ 節を参照してください。

``idf.py`` の拡張
==================

``idf.py`` は、プロジェクトとビルド参加コンポーネントの拡張ファイル、およびエントリポイントを公開する外部 Python パッケージによる追加サブコマンド、グローバルオプション、コールバックで拡張できます。

- **ビルド参加コンポーネントから**: プロジェクトルート、または ``CMakeLists.txt`` に登録されたコンポーネントルートに ``idf_ext.py`` を置きます。コンポーネント拡張はプロジェクト設定後に検出されます。新コマンドを有効にするには ``idf.py build`` または ``idf.py reconfigure`` を実行してください。
- **Python エントリポイントから**: インストール済みパッケージは ``idf_extension`` グループのエントリポイントで拡張を提供できます。パッケージインストールのみでよく、プロジェクトビルドは不要です。

セキュリティのため、コンポーネント拡張は信頼できるソースからのみ読み込まれます。

- ESP-IDF 組み込みコンポーネント（``IDF_PATH/components`` 下）。
- プロジェクトコンポーネント（プロジェクト自身の ``components/``）。
- プロジェクトトップレベル ``CMakeLists.txt`` の ``EXTRA_COMPONENT_DIRS`` に列挙されたユーザー定義コンポーネント。
- ESP Component Registry（``https://components.espressif.com/``）の Espressif コンポーネント。信頼されるのは ``espressif/`` 名前空間のみです。
- ``IDF_TOOLS_PATH/root_managed_components/`` にダウンロードされた IDF 管理コンポーネント。信頼されるのは ``espressif/`` 名前空間のみです。

その他のソース（``git``、ローカル ``path``、``override_path`` 解決コンポーネントなど）の拡張は警告付きでスキップされます。すべてのコンポーネントから読み込むには ``IDF_EXTENSION_ALLOW_UNTRUSTED=1`` を設定してください。

.. important::

   拡張はコア ``idf.py`` コマンドと同名のサブコマンドやオプションを定義してはいけません。カスタムアクションとオプションは名前衝突をチェックし、既定の上書きはできず警告が出ます。Python エントリポイントは一意の識別子を使い、重複名は警告付きで無視されます。

拡張ファイルの例
----------------

拡張ファイルは ``action_extensions`` 関数を定義し、追加アクション/オプションを返します。コンポーネントベース（``idf_ext.py``）とパッケージベース（``<package_name>_ext.py``）で同じ構造です。

.. code-block:: python

  from typing import Any
  import click

  def action_extensions(base_actions: dict, project_path: str) -> dict:
      def hello_test(subcommand_name: str, ctx: click.Context, global_args: dict, **action_args: Any) -> None:
          message = action_args.get('message')
          print(f"Running action: {subcommand_name}. Message: {message}")

      def global_callback_detail(ctx: click.Context, global_args: dict, tasks: list) -> None:
          if getattr(global_args, 'detail', False):
              print(f"About to execute {len(tasks)} task(s): {[t.name for t in tasks]}")

      return {
          "version": "1",
          "global_options": [
              {
                  "names": ["--detail", "-d"],
                  "is_flag": True,
                  "help": "Enable detailed output",
              }
          ],
          "global_action_callbacks": [global_callback_detail],
          "actions": {
              "hello": {
                  "callback": hello_test,
                  "short_help": "Hello from component",
                  "help": "Test command from component extension",
                  "options": [
                      {
                          "names": ["--message", "-m"],
                          "help": "Custom message to display",
                          "default": "Hi there!",
                          "type": str,
                      }
                  ]
              },
          },
      }


拡張 API リファレンス
---------------------

``action_extensions`` 関数は ``base_actions`` （登録済み全コマンド）と ``project_path`` （プロジェクト絶対パス）を受け取り、最大 4 キーの辞書を返します。

- ``version``: 拡張インターフェースバージョンの文字列。現在 API バージョンは ``1``。**必須** です。
- ``global_options``: 全コマンドで使えるグローバルオプションのリスト。各オプションは ``names``、``help``、``type``、``is_flag``、``scope`` などのフィールドを持つ辞書です。
- ``global_action_callbacks``: 任意タスク実行前に一度呼ばれる関数のリスト。各関数は次の 3 引数を受け取ります。

   - ``ctx`` — `click context`_
   - ``global_args`` — 利用可能なすべてのグローバル引数
   - ``tasks`` — 実行予定タスクのリスト。タスクは ``idf.py`` で使うアクション/サブコマンドを指します

- ``actions``: 新しいサブコマンドの辞書。各アクションに ``callback`` があり、``options``、``arguments``、``dependencies`` などを含められます。各コールバックは 3〜4 引数を受け取ります。

   - ``subcommand_name`` — コマンド名（複数コマンドが同じコールバックを共有する場合に有用）
   - ``ctx`` — `click context`_
   - ``global_args`` — 利用可能なすべてのグローバル引数
   - ``**action_args`` — （任意）アクションに渡された引数

基本的な使用例
--------------

1) プロジェクトコンポーネントから拡張を提供

  プロジェクトルートまたは登録コンポーネント（例: ``components/my_component/idf_ext.py``）に ``idf_ext.py`` を作成します。上記の拡張ファイル例を実装として使えます。

  ``idf.py build`` または ``idf.py reconfigure`` で新コマンドを読み込み、``idf.py --help`` で拡張を確認します。

2) Python パッケージエントリポイント経由で拡張を提供

  上記例を ``<package_name>_ext.py`` に実装し、``idf_extension`` エントリポイントグループで ``action_extensions`` を公開します。``pyproject.toml`` の例:

  .. code-block:: TOML

    [project]
    name = "my_comp"
    version = "0.1.0"

    [project.entry-points.idf_extension]
    my_pkg_ext = "my_component.my_ext:action_extensions"


  ``idf.py`` と同じ Python 環境にパッケージをインストールします（例: パッケージディレクトリで ``pip install -e .``）。一意のモジュール名（``<package_name>_ext.py``）を推奨します。インストール後 ``idf.py --help`` に新拡張が表示されます。

.. _cmake: https://cmake.org
.. _ninja: https://ninja-build.org
.. _esptool: https://github.com/espressif/esptool/#readme
.. _CCache: https://ccache.dev/
.. _click context: https://click.palletsprojects.com/en/stable/api/#context
.. _CMake presets: https://cmake.org/cmake/help/latest/manual/cmake-presets.7.html
.. _profile_file: https://github.com/espressif/esp-idf/tree/release/v5.5/examples/build_system/cmake/multi_config#create-configuration-profile-files-via-filename
