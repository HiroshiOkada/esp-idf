.. _app_trace-system-behaviour-analysis-with-segger-systemview:

SEGGER SystemView によるシステム動作分析
========================================

:link_to_translation:`en:[English]`

SEGGER SystemView はリアルタイム記録・可視化ツールで、アプリケーションの実行時動作（タスクスケジューリング、ISR、システムイベント）を分析できます。:doc:`esp_trace <index>` モデルでは、SystemView は **エンコーダ** として提供されます。FreeRTOS とアプリケーションイベントを SystemView プロトコルに整形し、データは :doc:`トランスポート <transports>` （通常は JTAG 経由の apptrace、リアルタイム表示には UART）でホストへ運ばれます。

公式ツールは `SystemView <https://www.segger.com/products/development-tools/systemview/>`_ を参照してください。

SystemView の有効化
-------------------

SystemView サポートはマネージドコンポーネント ``espressif/esp_sysview`` が提供します。SystemView メニューは次の後にのみ表示されます。

1. ``idf_component.yml`` でコンポーネント依存を追加する。

   .. code-block:: yaml

       dependencies:
         espressif/esp_sysview: ^1

2. ``CONFIG_ESP_TRACE_LIB_EXTERNAL`` を有効にする。

その後、SystemView 構成オプションが利用可能になります。これらのオプションでタイムスタンプソース（``CONFIG_ESP_TRACE_TIMESTAMP_SOURCE``）の選択、SystemView イベント収集の個別有効／無効（``CONFIG_SEGGER_SYSVIEW_EVT_XXX``）、UART 送信先使用時にトレースする CPU の選択ができます。

.. note::

    構成オプションの完全で最新の一覧とホスト側セットアップについては、コンポーネント README: `esp_sysview <https://components.espressif.com/components/espressif/esp_sysview>`_ を参照してください。

UART インターフェースでリアルタイムにトレースするには、まず ``CONFIG_APPTRACE_DESTINATION`` で UART を選択します。次に SystemView 構成で Pro または App CPU を選択します。

OpenOCD SystemView トレーシングコマンドオプション
-------------------------------------------------

JTAG 経由でトレースする場合、データは専用の OpenOCD コマンドで収集されます。OpenOCD／JTAG のセットアップは :doc:`JTAG デバッグ </api-guides/jtag-debugging/index>` を参照してください。

コマンドの使い方:

``esp sysview [start <options>] | [stop] | [status]``

サブコマンド:

``start``
    トレーシングを開始します（連続ストリーミング）。
``stop``
    トレーシングを停止します。
``status``
    トレーシング状態を取得します。

start コマンドの構文:

  ``start <outfile1> [outfile2] [poll_period [trace_size [stop_tmo]]]``

``outfile1``
    PRO CPU のデータを保存するファイルパス。形式は ``file://path/to/file`` である必要があります。
``outfile2``
    APP CPU のデータを保存するファイルパス。形式は ``file://path/to/file`` である必要があります。
``poll_period``
    利用可能なトレースデータのポーリング周期（ms）。0 より大きいとコマンドは非ブロックモードで実行されます。既定は 1 ms。
``trace_size``
    収集するデータの最大サイズ（バイト）。指定量を受信したらトレーシングは停止します。既定は -1（トレースサイズによる停止トリガーは無効）。
``stop_tmo``
    アイドルタイムアウト（秒）。指定時間データがないとトレーシングは停止します。既定は -1（この停止トリガーを無効化）。

.. note::

    ``poll_period`` が 0 の場合、トレーシングが停止するまで OpenOCD の telnet コマンドラインは利用できません。ボードをリセットするか OpenOCD ウィンドウ（telnet セッションのウィンドウではない）で Ctrl+C を押して手動停止する必要があります。別の方法として ``trace_size`` を設定し、このサイズのデータが収集されるまで待ちます。その時点でトレーシングは自動停止します。

コマンド使用例:

.. highlight:: none

::

    esp sysview start file://pro-cpu.SVDat file://app-cpu.SVDat

トレースデータは非ブロックモードで取得・保存されます。停止するには OpenOCD の telnet プロンプトで ``esp sysview stop`` を入力し、必要なら OpenOCD ウィンドウで Ctrl+C を押します。

マルチコア SystemView トレーシングコマンド
""""""""""""""""""""""""""""""""""""""""""

マルチコアトレーシングをサポートする SystemView 3.60 以降では ``esp sysview_mcore`` コマンドを使用します。このコマンドは ``esp sysview`` と同じですが、公式 SEGGER SystemView マルチコア形式を使います。すべてのコアのトレースデータは同一ファイルに保存され、SystemView v3.60 以降で開けます。

コマンド使用例:

::

    esp sysview_mcore start file://heap_log_mcore.SVDat

詳細な構文とオプションは上記の ``esp sysview`` コマンドを参照してください。``esp sysview_mcore`` は同じパラメータを受け付けます。

データの可視化
--------------

トレースデータを収集したら、専用ツールで結果を可視化しプログラムの動作を調査します。

.. only:: SOC_HP_CPU_HAS_MULTIPLE_CORES

    **マルチコアトレーシング**

    SystemView 3.60 以降は複数コアからのトレーシングをサポートします。マルチコアトレーシングでは ``esp sysview_mcore`` コマンドで SystemView マルチコア形式と互換の単一ファイルを生成します。このコマンドは SystemView 3.60+ のマルチコア可視化用に直接読み込める単一トレースファイルを作成します。

    **注:** SystemView 3.60 より前のバージョンはマルチコアトレーシングをサポートしません。古いバージョンでは、デュアルコアモードで JTAG インターフェースから {IDF_TARGET_NAME} をトレースすると 2 つの別ファイルが生成されます。PRO CPU 用と APP CPU 用です。それぞれをツールの別インスタンスに読み込めます。UART 経由のトレースでは、SystemView 構成でトレースする CPU（Pro または App）を選択します。

    古い SystemView バージョンでは、各コアを別インスタンスで分析するのは不便な場合があります。代替として、複数トレースファイルを読み込める Eclipse プラグイン *Impulse* を使い、1 つのビューで両コアのイベントを調査できます。このプラグインは無償版 SystemView の 1,000,000 イベント制限もありません。

1 コアのデータを Impulse でインストール・構成・可視化する手順は `こちら <https://mcuoneclipse.com/2016/07/31/impulse-segger-systemview-in-eclipse/>`_ にあります。

.. note::

    ESP-IDF は SystemView の FreeRTOS イベント ID に独自のマッピングを使うため、ユーザーは元のマッピングファイル ``$SYSVIEW_INSTALL_DIR/Description/SYSVIEW_FreeRTOS.txt`` を ``$IDF_PATH/tools/esp_app_trace/SYSVIEW_FreeRTOS.txt`` に置き換える必要があります。また、上記リンクで SystemView シリアライザを構成するときは、その ESP-IDF 固有ファイルの内容を使ってください。

.. only:: SOC_HP_CPU_HAS_MULTIPLE_CORES

    デュアルコアトレース向け Impulse の構成
    """""""""""""""""""""""""""""""""""""""

    Impulse をインストールし、各コアのトレースファイルを別タブで読み込めることを確認したら、特別な Multi Adapter ポートを追加して両ファイルを 1 ビューに読み込めます。Eclipse で次の手順を行います。

    1. ``Signal Ports`` ビューを開きます。``Windows`` > ``Show View`` > ``Other menu`` へ行き、Impulse フォルダの ``Signal Ports`` ビューを見つけてダブルクリックします。
    2. ``Signal Ports`` ビューで ``Ports`` を右クリックし ``Add`` > ``New Multi Adapter Port`` を選択します。
    3. 開いたダイアログで ``Add`` をクリックし ``New Pipe/File`` を選択します。
    4. 開いたダイアログで Serializer に ``SystemView Serializer`` を選び、PRO CPU トレースファイルのパスを設定して ``OK`` をクリックします。
    5. 手順 3〜4 を APP CPU トレースファイルでも繰り返します。
    6. 作成したポートをダブルクリックします。このポート用のビューが開きます。
    7. ``Start/Stop Streaming`` ボタンをクリックします。データが読み込まれます。
    8. ``Zoom Out``、``Zoom In``、``Zoom Fit`` ボタンでデータを調査します。
    9. 測定カーソルなどの設定は `Impulse ドキュメント <https://toem.de/index.php/products/impulse>`_ を参照してください。

    .. note::

        可視化に問題がある場合（データが表示されない、ズームの挙動がおかしいなど）、現在のシグナル階層を削除して必要なファイルまたはポートをダブルクリックしてみてください。Eclipse が新しいシグナル階層の作成を求めます。

アプリケーション例
------------------

- :example:`system/tracing/sysview_tracing` は SEGGER SystemView で FreeRTOS タスクとシステムイベントをトレースする方法を示します。
- :example:`system/tracing/sysview_tracing_heap_log` は SystemView イベントと併せたヒープ割り当てトレーシングを示します。
