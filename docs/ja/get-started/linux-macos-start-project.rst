**********************************************************
コマンドラインから Linux と macOS でプロジェクトを始める
**********************************************************

:link_to_translation:`en:[English]`

このガイドでは、Linux と macOS で {IDF_TARGET_NAME} の新しいプロジェクトを作り、ビルド、書き込み、デバイス出力のモニターを行います。


.. _get-started-set-up-env-linux-macos:

環境を有効にする
================

.. note::

    この節は ESP-IDF v6.0 以降の既定かつ推奨の手順です。:doc:`Linux と macOS のレガシーなインストール方法 <linux-macos-setup-legacy>` を使う場合は、この節を飛ばしてください。

ターミナルで ESP-IDF のツールを使う前に、ESP-IDF の環境を有効にします。GUI と CLI のどちらからでもできます。

- `EIM の GUI で有効にする`_
- `EIM の CLI で有効にする`_

EIM の GUI で有効にする
~~~~~~~~~~~~~~~~~~~~~~~

.. include:: eim-gui-activate-env.rst

EIM の CLI で有効にする
~~~~~~~~~~~~~~~~~~~~~~~

ESP-IDF のインストールに成功すると、EIM の CLI は環境を有効にするコマンドを表示します。例:

.. code-block:: bash
    :emphasize-lines: 6

    You have successfully installed ESP-IDF
    for using the ESP-IDF tools inside the terminal, you will find activation scripts inside the base install folder
    sourcing the activation script will setup environment in the current terminal session
    ============================================
    to activate the environment, run the following command in your terminal:
        source "/Users/username/.espressif/tools/activate_idf_v5.4.2.sh"
    ============================================

強調されたコマンドをターミナルで実行します。

.. code-block:: bash

    source "/Users/username/.espressif/tools/activate_idf_v5.4.2.sh"

これで、そのターミナルでは ESP-IDF の環境が有効です。以降の ESP-IDF コマンドは、このターミナルで実行してください。


プロジェクトを始める
====================

{IDF_TARGET_NAME} 向けのアプリケーションを用意できます。ESP-IDF の :idf:`examples` ディレクトリにある :example:`get-started/hello_world` から始められます。

.. important::

    ESP-IDF のビルドシステムは、ESP-IDF 自身やプロジェクトへのパスに空白を含められません。

:example:`get-started/hello_world` を ``~/esp`` にコピーします。

.. code-block:: bash

    mkdir -p ~/esp
    cd ~/esp
    cp -r $IDF_PATH/examples/get-started/hello_world .

.. note:: ESP-IDF の :idf:`examples` ディレクトリには多数のサンプルがあります。上と同じ方法でコピーして実行できます。コピーせず、その場でビルドすることもできます。

.. _get-started-connect-linux-macos:

デバイスを接続する
==================

{IDF_TARGET_NAME} ボードをコンピューターに接続し、どのシリアルポートとして見えるか確認します。

シリアルポート名の形式は次のとおりです。

- **Linux**: ``/dev/tty`` で始まる
- **macOS**: ``/dev/cu.`` で始まる

ポート名の調べ方が分からない場合は、:doc:`establish-serial-connection` を参照してください。

.. note::

    次の手順で使うので、ポート名を控えておいてください。

.. _get-started-configure-linux-macos:

プロジェクトを設定する
======================

``hello_world`` ディレクトリに移動し、ターゲットを {IDF_TARGET_NAME} にして、プロジェクト設定ツール ``menuconfig`` を実行します。

.. code-block:: bash

    cd ~/esp/hello_world
    idf.py set-target {IDF_TARGET_PATH_NAME}
    idf.py menuconfig

新しいプロジェクトを開いたら、まず ``idf.py set-target {IDF_TARGET_PATH_NAME}`` でターゲットを設定します。この処理では、プロジェクト内の既存のビルドと設定があれば消えて初期化されます。ターゲットを環境変数に保存しておけば、この手順を省略できます。詳細は英語版の `ターゲットの選択 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-py.html#selecting-idf-target>`_ を参照してください。

ここまでの手順が正しければ、次のメニューが表示されます。

.. figure:: ../../_static/project-configuration.png
    :align: center
    :alt: プロジェクト設定 - ホーム画面

    プロジェクト設定 - ホーム画面

このメニューで、Wi-Fi のネットワーク名とパスワード、プロセッサ速度など、プロジェクト固有の値を設定します。"hello_world" は既定の設定で動くため、menuconfig での設定は省略できます。

.. only:: esp32

    .. attention::

        **ESP32-SOLO-1** モジュールの ESP32-DevKitC、または **ESP32-MIN1-1/1U** モジュールの ESP32-DevKitM-1 を使う場合は、サンプルを書き込む前に menuconfig でシングルコアモード（``CONFIG_FREERTOS_UNICORE`` ）を有効にしてください。

.. note::

    メニューの色はターミナルによって異なります。``--style`` オプションで外観を変えられます。詳細は ``idf.py menuconfig --help`` を実行してください。

.. only:: esp32 or esp32s2 or esp32s3

    対応する開発ボードを使う場合は、Board Support Package で開発を早められます。詳細は `補足`_ を参照してください。

.. only:: esp32s2

    コンソール出力の設定
    --------------------

    USB で {IDF_TARGET_NAME} に書き込む場合は、コンソール出力の経路を UART（既定）から USB に変更します。

    1. ``CONFIG_ESP_CONSOLE_UART`` を ``USB CDC`` にします（既定は常に UART です）。

    2. 新しい設定を保存して ``menuconfig`` を終了します。

.. include:: start-project.rst
