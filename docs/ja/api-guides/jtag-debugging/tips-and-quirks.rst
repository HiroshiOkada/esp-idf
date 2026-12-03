ヒントと注意点
--------------

:link_to_translation:`en:[English]`

この節では、このガイドの各所から参照しているヒントと注意点をまとめています。

.. _jtag-debugging-tip-breakpoints:

利用可能なブレークポイントとウォッチポイント
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. only:: CONFIG_IDF_TARGET_ARCH_XTENSA

    {IDF_TARGET_NAME} のデバッガーは、ハードウェア実装のブレークポイントを {IDF_TARGET_SOC_CPU_BREAKPOINTS_NUM} 個、ソフトウェアブレークポイントを 64 個サポートします。ハードウェアブレークポイントは {IDF_TARGET_NAME} チップのロジックで実装され、フラッシュまたは IRAM のプログラム領域のどこにでも設定できます。さらに OpenOCD には 2 種類のソフトウェアブレークポイント（フラッシュ最大 32、IRAM 最大 32）があります。現時点では GDB はフラッシュ内のソフトウェアブレークポイントを設定できません。この制限が解消されるまで、それらのブレークポイントは OpenOCD によりハードウェアブレークポイントとしてエミュレートする必要があります（詳細は下記の :ref:`jtag-debugging-tip-where-breakpoints` を参照）。{IDF_TARGET_NAME} はウォッチポイントを {IDF_TARGET_SOC_CPU_WATCHPOINTS_NUM} 個サポートするため、GDB の ``watch myVariable`` で {IDF_TARGET_SOC_CPU_WATCHPOINTS_NUM} 個の変数の変更または読み取りを監視できます。menuconfig のスタック終端のウォッチポイント（``CONFIG_FREERTOS_WATCHPOINT_END_OF_STACK``）は最後のウォッチポイントを使うため、OpenOCD/GDB 内でも使おうとすると期待どおりの結果にならないことがあります。詳細は menuconfig のヘルプを参照してください。

.. only:: CONFIG_IDF_TARGET_ARCH_RISCV

    {IDF_TARGET_NAME} のデバッガーは、ハードウェア実装のブレークポイントを {IDF_TARGET_SOC_CPU_BREAKPOINTS_NUM} 個、ソフトウェアブレークポイントを無制限にサポートします。ハードウェアブレークポイントは {IDF_TARGET_NAME} チップのロジックで実装され、フラッシュまたは IRAM のプログラム領域のどこにでも設定できます。さらに OpenOCD には 2 種類のソフトウェアブレークポイント（フラッシュ最大 32、IRAM 無制限）があります。現時点では GDB はフラッシュ内のソフトウェアブレークポイントを設定できません。この制限が解消されるまで、それらのブレークポイントは OpenOCD によりハードウェアブレークポイントとしてエミュレートする必要があります（詳細は下記の :ref:`jtag-debugging-tip-where-breakpoints` を参照）。{IDF_TARGET_NAME} はウォッチポイントを {IDF_TARGET_SOC_CPU_WATCHPOINTS_NUM} 個サポートするため、GDB の ``watch myVariable`` で {IDF_TARGET_SOC_CPU_WATCHPOINTS_NUM} 個の変数の変更または読み取りを監視できます。menuconfig のスタック終端のウォッチポイント（``CONFIG_FREERTOS_WATCHPOINT_END_OF_STACK``）は最後のウォッチポイントを使うため、OpenOCD/GDB 内でも使おうとすると期待どおりの結果にならないことがあります。詳細は menuconfig のヘルプを参照してください。

.. _jtag-debugging-tip-where-breakpoints:

ブレークポイントについてほかに知っておくべきこと
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ソフトウェアフラッシュブレークポイントの一部をハードウェアでエミュレートするということは、フラッシュ内の関数に対して ``hb myFunction`` が呼ばれたとき、利用可能なら純粋なハードウェアブレークポイントを使い、そうでなければ 32 個のソフトウェアフラッシュブレークポイントのうち 1 つが使われる、ということです。``b myFunction`` 系のコマンドも同様です。この場合 GDB がブレークポイントの種類を自分で決めます。``myFunction`` が書き込み可能領域（IRAM）にあるときはソフトウェア IRAM ブレークポイントが使われ、そうでなければ ``hb`` と同様にハードウェアまたはソフトウェアフラッシュブレークポイントが使われます。


.. _jtag-debugging-tip-flash-mappings:

フラッシュマッピングとソフトウェアフラッシュブレークポイント
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

フラッシュ内のソフトウェアブレークポイントを設定／解除するには、OpenOCD がフラッシュアドレスを知る必要があります。{IDF_TARGET_NAME} アドレス空間からフラッシュアドレスへの変換には、フラッシュ上のプログラムコード領域のマッピングを使います。これらのマッピングは、プログラムのバイナリ（コードとデータセグメント）の前に付くイメージヘッダーに保持され、フラッシュへ書き込まれる各アプリケーションイメージごとに異なります。ソフトウェアフラッシュブレークポイントをサポートするには、OpenOCD がデバッグ対象アプリケーションイメージがフラッシュ上のどこにあるかを知っている必要があります。既定では OpenOCD は 0x8000 のパーティションテーブルを読み、最初に見つかったアプリケーションイメージのマッピングを使いますが、パーティションテーブルが標準位置にない、またはファクトリー用と OTA 用が複数あるなど、うまくいかない場合があります。あらゆるデバッグシナリオをカバーするため、OpenOCD はデバッグするアプリケーションイメージの任意の位置を設定する特別なコマンドをサポートしています。形式は次のとおりです。

``esp appimage_offset <offset>``

オフセットは 16 進数で指定します。既定の動作に戻すにはオフセットに ``-1`` を指定します。

.. note::

    GDB は OpenOCD 接続時にメモリマップを一度だけ要求するため、このコマンドは TCL 設定ファイルのいずれかで指定するか、OpenOCD のコマンドラインで渡す必要があります。後者の場合、コマンドラインは次のような形になります。

    .. highlight:: bash

    .. include:: {IDF_TARGET_PATH_NAME}.inc
        :start-after: run-openocd-appimage-offset
        :end-before: ---

    別の方法として、OpenOCD の telnet セッションでコマンドを実行してから GDB を接続できますが、やや手間がかかります。

.. _jtag-debugging-tip-why-next-works-as-step:

``next`` でステップするとサブルーチン呼び出しを飛ばせないのはなぜか
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

``next`` でコードをステップすると、GDB は内部的にサブルーチン呼び出しを飛ばすため、先のコードにブレークポイントを置きます。{IDF_TARGET_SOC_CPU_BREAKPOINTS_NUM} 個のブレークポイントがすでにすべて設定されていると、この機能は動作しません。その場合はブレークポイントを削除して 1 つ空きを作ってください。ブレークポイントがすべて使われているとき、``next`` は ``step`` と同様に動作し、デバッガーはサブルーチン呼び出しの中へ入ります。


.. _jtag-debugging-tip-code-options:

コンパイル時の OpenOCD 向けサポートオプション
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ESP-IDF には、コンパイル時に設定できる OpenOCD デバッグ向けのサポートオプションがあります。

* OpenOCD 対応（``CONFIG_ESP_DEBUG_OCDAWARE``）は既定で有効です。パニックまたは未処理例外が発生し、JTAG デバッガーが接続されている（OpenOCD が動作している）とき、ESP-IDF はデバッガーで停止します。

* スタック終端のウォッチポイント（``CONFIG_FREERTOS_WATCHPOINT_END_OF_STACK``）（既定では無効）は、任意のタスクスタックの終端にウォッチポイント index 1（2 つのうち 2 番目）を設定します。タスクスタックオーバーフローをデバッグするいちばん正確な方法です。リンク先の説明を参照してください。

詳細は :ref:`Windows のプロジェクト設定 <get-started-configure>`、 :ref:`Linux または macOS のプロジェクト設定 <get-started-configure-linux-macos>` の menuconfig を参照してください。

.. _jtag-debugging-tip-freertos-support:

FreeRTOS のサポート
^^^^^^^^^^^^^^^^^^^

OpenOCD は ESP-IDF FreeRTOS を明示的にサポートしています。GDB は FreeRTOS タスクをスレッドとして表示できます。``i threads`` で一覧表示し、``thread n`` で特定のタスクへ切り替えます（``n`` はスレッド番号）。FreeRTOS 検出はターゲット設定で無効にできます。詳細は :ref:`jtag-debugging-tip-openocd-configure-target` を参照してください。

GDB には FreeRTOS 向け Python 拡張があります。ESP-IDF はシステム要件を満たすとき、``idf.py gdb`` 実行時にこのモジュールを GDB へ自動読み込みします。詳細は :ref:`jtag-debugging-examples-command-line-08` を参照してください。

.. only:: esp32

    .. _jtag-debugging-tip-code-flash-voltage:

    OpenOCD の設定で SPI フラッシュ電圧を設定する理由
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ESP32 の MTDI ピンは JTAG 通信用 4 ピンのひとつであると同時に、ブートストラップピンのひとつです。電源投入時、ESP32 は MTDI の論理レベルをサンプリングし、外部 SPI フラッシュチップへ給電する内部電圧レギュレータを設定します。電源投入時の MTDI が Low なら 3.3 V、High なら 1.8 V です。MTDI にはプルアップが必要か、使用する SPI チップの種類に応じて内部の弱いプルダウンに依存します（詳細は `ESP32 Series Datasheet <https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf>`_）。JTAG を接続すると、ブートストラップ用のプルアップ／プルダウンが上書きされます。

    この問題に対処するため、OpenOCD のボード設定ファイル（ESP-WROVER-KIT なら例として ``board\esp32-wrover-kit-3.3v.cfg``）は ``ESP32_FLASH_VOLTAGE`` パラメーターで ``TDO`` 線のアイドル状態を指定した論理レベルにし、フラッシュ電圧の誤りによる起動失敗の可能性を下げます。

    JTAG に接続した ESP32 モジュールの SPI フラッシュ電源電圧を仕様で確認し、それに合わせて ``ESP32_FLASH_VOLTAGE`` を設定してください。多くの WROOM モジュールは 3.3 V フラッシュです。ESP32-WROVER-B より前の WROVER は 1.8 V、ESP32-WROVER-B と -E は 3.3 V フラッシュです。

    .. _jtag-debugging-tip-optimize-jtag-speed:

.. only:: not esp32

    .. _jtag-debugging-tip-optimize-jtag-speed:

JTAG 速度の最適化
^^^^^^^^^^^^^^^^^

より高いデータレートとドロップパケット数の最小化のため、JTAG クロック周波数を可能な限り高く、かつ JTAG が安定動作する設定にすることをおすすめします。次のヒントを参考にしてください。

1.  CPU が 80 MHz で動作するとき JTAG クロックの上限は 20 MHz、160 MHz または 240 MHz のときは 26 MHz です。
2.  JTAG アダプタや接続ケーブルの長さによっては、20 MHz または 26 MHz より下げる必要がある場合があります。
3.  DSR/DIR エラーが出た場合（OpenOCD が物理メモリのないアドレス範囲を読もうとしていることとは無関係な場合）は、周波数を下げてください。
4.  ESP-WROVER-KIT は 20 MHz または 26 MHz で安定動作します。

.. only:: SOC_DEBUG_HAVE_OCD_STUB_BINS

    .. _jtag-debugging-tip-improve-debugging-speed:

    デバッグ速度の改善
    ^^^^^^^^^^^^^^^^^^^

    OCD スタブバイナリの組み込み（``CONFIG_ESP_DEBUG_INCLUDE_OCD_STUB_BINS``）を有効にすると 12 KB の RAM を確保し、事前ビルド済みスタブバイナリを RAM に埋め込みます。実行時にスタブを読み込む必要がなくなり、全体のデバッグ速度が向上します。フラッシュブレークポイント利用時にブレークポイントの追加／削除レイテンシを減らすのに特に有効です。ただし RAM 使用量が増え、ほかのタスクで使えるメモリが減る点に注意してください。

    .. _jtag-debugging-tip-debugger-startup-commands:

.. only:: not SOC_DEBUG_HAVE_OCD_STUB_BINS

    .. _jtag-debugging-tip-debugger-startup-commands:

デバッガーの起動コマンドの意味
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

起動時、デバッガーはチップをリセットし、特定のコード行で停止させる一連のコマンドを発行します。下記のシーケンスはユーザー定義で、最も都合のよい行からデバッグを開始します。

* ``set remote hardware-watchpoint-limit {IDF_TARGET_SOC_CPU_WATCHPOINTS_NUM}`` — GDB がチップがサポートするハードウェアウォッチポイントのみを使うよう制限します（{IDF_TARGET_NAME} では {IDF_TARGET_SOC_CPU_WATCHPOINTS_NUM} 個）。詳細は https://sourceware.org/gdb/onlinedocs/gdb/Remote-Configuration.html を参照してください。
* ``mon reset halt`` — チップをリセットし CPU を停止したままにします。フラッシュサポートを有効にするにはメモリ保護を無効にする必要があるため、ターゲットはリセットする必要があります。リセットが望ましくない場合は、OpenOCD コマンドラインの先頭に ``-c 'set ESP_FLASH_SIZE 0'`` を追加してフラッシュサポートを無効にできます（:ref:`jtag-debugging-tip-openocd-config-vars`）。または メモリ保護の無効化（``CONFIG_ESP_SYSTEM_MEMPROT``） でメモリ保護を無効にします。
* ``maintenance flush register-cache`` — monitor（``mon``）コマンドは GDB にターゲット状態の変化を通知できません。GDB は ``mon reset halt`` 前のスタックが有効だと仮定します。リセット後はターゲット状態が変わるため、``maintenance flush register-cache`` で GDB に新しい状態を取得させます。
* ``thb app_main`` — ``app_main`` に一時ハードウェアブレークポイントを挿入します。別の関数名が必要ならここを変更します。
* ``c`` — プログラムを再開します。``app_main`` に挿入したブレークポイントで停止します。


.. _jtag-debugging-tip-openocd-configure-target:

特定ターゲット向け OpenOCD の設定
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

OpenOCD の設定ファイル（``*.cfg``）にはいくつか種類があります。すべて OpenOCD 配布物の ``share/openocd/scripts`` （またはソースリポジトリの ``tcl/scripts``）のサブディレクトリにあります。本ガイドでは ``board``、``interface``、``target`` が重要です。

* ``interface`` 設定ファイルは JTAG アダプタを記述します。例は ESP-Prog や J-Link です。
* ``target`` 設定ファイルは特定チップ、場合によってはモジュールを記述します。
* ``board`` 設定ファイルは内蔵 JTAG アダプタ付き開発ボード向けです。アダプタ選択の ``interface`` とチップ選択の ``target`` を含みます。

{IDF_TARGET_NAME} で利用できる設定ファイルは次のとおりです。

.. include:: {IDF_TARGET_PATH_NAME}.inc
    :start-after: openocd-cfg-files
    :end-before: ---


定義済み設定ファイル付きボードを使う場合、OpenOCD にはそのファイルを 1 つの ``-f`` 引数で渡すだけで足ります。

ここに載っていないボードでは、interface 設定ファイルと target 設定ファイルの両方を指定する必要があります。

カスタム設定ファイル
""""""""""""""""""""

OpenOCD 設定ファイルは TCL で書かれ、カスタマイズとスクリプティングの選択肢が豊富です。標準的でないデバッグ状況に有用です。TCL スクリプトの参照は `OpenOCD Manual`_ を参照してください。

.. _jtag-debugging-tip-openocd-config-vars:

OpenOCD の設定変数
""""""""""""""""""

ESP 向け target 設定ファイルを include する前に、任意で次の変数を設定できます。カスタム設定ファイルまたはコマンドラインから行えます。

TCL で変数を設定する構文：

.. code-block:: tcl

    set VARIABLE_NAME value

コマンドラインから設定する場合（ボード向けの正しい .cfg 名に置き換えてください）：

.. code-block:: bash

    openocd -c 'set VARIABLE_NAME value' -f board/esp-xxxxx-kit.cfg

ESP 向け設定ファイルを include する**前**に変数を設定することが重要です。さもないと効果がありません。``-c`` オプションを繰り返して複数変数を設定できます。

.. list-table:: よく使う ESP 関連 OpenOCD 変数
    :widths: 25 75
    :header-rows: 1

    * - 変数
      - 説明
    * - ``ESP_RTOS``
      - ``none`` にすると RTOS サポートを無効にします。GDB でスレッド一覧が使えなくなります。FreeRTOS 本体をデバッグし、スケジューラコードをステップするときに有用です。
    * - ``ESP_FLASH_SIZE``
      - ``0`` にするとフラッシュブレークポイントサポートを無効にします。``0`` のとき、GDB 接続時にターゲットはリセットされません。
    * - ``ESP_SEMIHOST_BASEDIR``
      - セミホスティング関数の既定ディレクトリとなるホスト上のパスを設定します。
    * - ``ESP_ONLYCPU``
      - マルチコアターゲットで ``1`` にすると単一コアのデバッグのみ有効にします。

.. include:: {IDF_TARGET_PATH_NAME}.inc
    :start-after: openocd-target-specific-config-vars
    :end-before: ---

.. _jtag-debugging-tip-reset-by-debugger:

デバッガーによる {IDF_TARGET_NAME} のリセット
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

GDB で ``mon reset`` または ``mon reset halt`` と入力するとボードをリセットできます。


.. _jtag-debugging-tip-jtag-pins-reconfigured:

JTAG ピンをほかの用途に使えるか
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. only:: SOC_USB_SERIAL_JTAG_SUPPORTED

    {IDF_TARGET_NAME} には USB シリアル／JTAG コントローラがあり、デバッグに使えます。既定では {IDF_TARGET_NAME} の JTAG インターフェースは内蔵 USB SERIAL/JTAG に接続されています。詳細は :doc:`{IDF_TARGET_NAME} の内蔵 JTAG インターフェースの設定 <../jtag-debugging/configure-builtin-jtag>` を参照してください。

    USB シリアル／JTAG コントローラでデバッグするとき、|jtag-gpio-list| はほかの用途に使えます。

    ただし eFuse を書き込んで USB JTAG インターフェースを GPIO に切り替えた場合、|jtag-gpio-list| は JTAG デバッグに使えます。その機能の間はほかの用途には使えません。

JTAG の動作は、{IDF_TARGET_NAME} モジュールと JTAG アダプタ以外のハードウェアが JTAG ピンに接続されていると妨げられることがあります。{IDF_TARGET_NAME} の JTAG は次のピンを使います。

.. include:: {IDF_TARGET_PATH_NAME}.inc
    :start-after: jtag-pins
    :end-before: ---

ユーザーアプリケーションが JTAG ピンの設定を変更すると、JTAG 通信は失敗しやすくなります。OpenOCD が正しく初期化され（SoC のすべての CPU コアを検出）、プログラム実行中に同期が失われ DTR/DIR エラーが大量に出る場合、アプリケーションが JTAG ピンを別用途に再設定しているか、Vtar が必要な JTAG アダプタへ Vtar を接続し忘れている可能性があります。

.. only:: esp32

    .. highlight:: none

    デュアルコア {IDF_TARGET_NAME} で、アプリケーションが MTDO ピンを入力に再設定したあと GDB が報告するエラー列の例：

        cpu0: xtensa_resume (line 431): DSR (FFFFFFFF) indicates target still busy!
        cpu0: xtensa_resume (line 431): DSR (FFFFFFFF) indicates DIR instruction generated an exception!
        cpu0: xtensa_resume (line 431): DSR (FFFFFFFF) indicates DIR instruction generated an overrun!
        cpu1: xtensa_resume (line 431): DSR (FFFFFFFF) indicates target still busy!
        cpu1: xtensa_resume (line 431): DSR (FFFFFFFF) indicates DIR instruction generated an exception!
        cpu1: xtensa_resume (line 431): DSR (FFFFFFFF) indicates DIR instruction generated an overrun!

.. _jtag-debugging-security-features:

フラッシュ暗号化またはセキュアブート時の JTAG
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

既定では、フラッシュ暗号化および／またはセキュアブートを有効にすると JTAG デバッグは無効になります。初回起動時、ブートローダーは他の機能を有効にすると同時に JTAG を恒久的に無効にする eFuse ビットを書き込みます。

.. only:: SOC_HMAC_SUPPORTED

    JTAG が恒久的に無効になると、JTAG アクセスのために再有効化できません。ただし JTAG をソフト無効にする選択肢はあります。ソフト無効化とソフト無効化された JTAG の再有効化の詳細は `JTAG 有効化のための HMAC（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/secure-boot-v2.html#hmac-for-enabling-jtag>`_ を参照してください。

プロジェクト設定のセキュアブート時の JTAG 許可（``CONFIG_SECURE_BOOT_ALLOW_JTAG``）は、この時点でも JTAG を有効にしたままにし、物理セキュリティはすべて取り除きますがデバッグは可能です（名前はセキュアブートを示しますが、フラッシュ暗号化のみの場合にも適用できます）。

ただし、OpenOCD は :ref:`ソフトウェアブレークポイント <jtag-debugging-tip-where-breakpoints>` を設定するためにフラッシュの自動読み書きを試みることがあります。ソフトウェアブレークポイントを設定すると署名付きアプリのダイジェストが変わり、署名が無効になります。つまりセキュアブートが有効でソフトウェアブレークポイントを設定したあとリセットすると、起動時の署名検証が失敗します。

JTAG 利用中にソフトウェアブレークポイントを無効にするには、OpenOCD コマンドラインの先頭に ``-c 'set ESP_FLASH_SIZE 0'`` を追加します（:ref:`jtag-debugging-tip-openocd-config-vars`）。

.. note::

   同じ理由で、このオプションが有効でソフトウェアブレークポイントが設定されていると、ESP-IDF アプリのブートローダーによるアプリ署名検証が失敗することがあります。

.. only:: esp32

    JTAG と ESP32-WROOM-32 AT ファームウェアの互換性の問題
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    ESP32-WROOM シリーズのモジュールには AT ファームウェアがプリフラッシュされています。このファームウェアは GPIO12〜GPIO15 を SPI スレーブインターフェースとして設定するため、JTAG は使えません。

    JTAG を使えるようにするには、GPIO12〜GPIO15 を JTAG 専用に使わない新しいファームウェアをビルドし、モジュールへ書き込んでください。:ref:`jtag-debugging-tip-jtag-pins-reconfigured` も参照してください。

.. _jtag-debugging-tip-reporting-issues:

OpenOCD／GDB の問題の報告
^^^^^^^^^^^^^^^^^^^^^^^^^

OpenOCD または GDB 自体の問題で、Web 上の資料で解決策が見つからない場合は、https://github.com/espressif/openocd-esp32/issues の OpenOCD issue トラッカーで issue を開いてください。

1.  issue 報告に設定の詳細を含めてください。

    a. JTAG アダプタの種類と、デバッグ対象のチップ／モジュール。
    b. デバッグ対象アプリケーションのビルドと書き込みに使った ESP-IDF のリリース。
    c. デバッグに使った OS の詳細。
    d. OS は PC 上でネイティブか、仮想マシン上か。

2.  観察した問題を代表する簡単な例を作成し、再現手順を記述してください。Wi-Fi スタックがもたらす非決定的な挙動の影響を受けにくいため、一度発生した問題は再現しやすくなります。

.. highlight:: bash

3.  起動コマンドに追加パラメーターを付けて、デバッグセッションのログを用意してください。

    OpenOCD:

    .. include:: {IDF_TARGET_PATH_NAME}.inc
        :start-after: run-openocd-d3
        :end-before: ---

    この方法でファイルへログすると、ターミナルには情報が表示されません。デバッグレベル ``-d3`` では出力量が多いため、ログを残すのは有用です。画面でもログを見たい場合は別のコマンドを使います。

    .. include:: {IDF_TARGET_PATH_NAME}.inc
        :start-after: run-openocd-d3-tee
        :end-before: ---

    デバッガー:

    .. include:: {IDF_TARGET_PATH_NAME}.inc
        :start-after: run-gdb-remotelog
        :end-before: ---

    任意で ``gdbinit`` ファイルに ``remotelogfile gdb_log.txt`` コマンドを追加できます。


4.  ``openocd_log.txt`` と ``gdb_log.txt`` の両方を issue 報告に添付してください。


.. _OpenOCD Manual: https://openocd.org/doc/html/index.html
