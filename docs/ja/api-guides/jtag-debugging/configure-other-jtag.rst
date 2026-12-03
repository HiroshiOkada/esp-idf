その他の JTAG インターフェースの設定
====================================

:link_to_translation:`en:[English]`

{IDF_TARGET_JTAG_SEL_EFUSE:default="Not Updated!", esp32s3="STRAP_JTAG_SEL", esp32c6="JTAG_SEL_ENABLE", esp32h2="JTAG_SEL_ENABLE", esp32p4="JTAG_SEL_ENABLE", esp32c5="JTAG_SEL_ENABLE", esp32c61="JTAG_SEL_ENABLE", esp32h4="JTAG_SEL_ENABLE", esp32h21="JTAG_SEL_ENABLE", esp32s31="JTAG_SEL_ENABLE"}

{IDF_TARGET_NAME} で OpenOCD を使うときにどの JTAG インターフェースを選ぶかは、:ref:`jtag-debugging-selecting-jtag-adapter` の節を参照してください。続いて、以下の設定手順に従って動作させます。

.. only:: SOC_USB_SERIAL_JTAG_SUPPORTED

    eFuse の設定
    ^^^^^^^^^^^^^

    既定では、{IDF_TARGET_NAME} の JTAG インターフェースは :doc:`内蔵 USB_SERIAL_JTAG ペリフェラル <configure-builtin-jtag>` に接続されています。外付け JTAG アダプタを使う場合は、JTAG インターフェースを GPIO ピンへ切り替える必要があります。``idf.py`` ツールで eFuse を書き込むことで行えます。

    .. only:: esp32c3

        ``DIS_USB_JTAG`` eFuse を書き込むと、USB_SERIAL_JTAG と {IDF_TARGET_NAME} の JTAG ポートとの接続が恒久的に無効になります。JTAG インターフェースは |jtag-gpio-list| に接続できます。USB_SERIAL_JTAG の USB CDC 機能は引き続き利用でき、USB CDC 経由の書き込みとモニターは動作します。

    .. only:: not esp32c3

        - ``DIS_USB_JTAG`` eFuse を書き込むと、USB_SERIAL_JTAG と {IDF_TARGET_NAME} の JTAG ポートとの接続が恒久的に無効になります。JTAG インターフェースは |jtag-gpio-list| に接続できます。USB_SERIAL_JTAG の USB CDC 機能は引き続き利用でき、USB CDC 経由の書き込みとモニターは動作します。
        - ``{IDF_TARGET_JTAG_SEL_EFUSE}`` eFuse を書き込むと、ストラップピン |jtag-sel-gpio| により JTAG インターフェースを選択できます。{IDF_TARGET_NAME} のリセット時にストラップピンが Low のとき、JTAG インターフェースは |jtag-gpio-list| を使います。High のときは、USB_SERIAL_JTAG が JTAG インターフェースとして使われます。

    .. warning::
        eFuse の書き込みは取り消せない操作です。作業を始める前に、上記の選択肢を十分検討してください。

ハードウェアの設定
^^^^^^^^^^^^^^^^^^

1.  JTAG インターフェースと {IDF_TARGET_NAME} ボードの間で接続して通信を確立するピン／信号をすべて特定します。

    .. include:: {IDF_TARGET_PATH_NAME}.inc
        :start-after: jtag-pins
        :end-before: ---

2.  JTAG 通信に使う {IDF_TARGET_NAME} のピンが、JTAG の動作を妨げるほかのハードウェアにつながっていないことを確認します。

3.  特定した {IDF_TARGET_NAME} と JTAG インターフェースのピン／信号を接続します。


ドライバーの設定
^^^^^^^^^^^^^^^^

JTAG をコンピューターで使うには、ドライバーソフトウェアのインストールが必要な場合があります。詳細はお使いの JTAG アダプタのドキュメントを参照してください。

Linux では、OpenOCD 用の udev ルールを追加する必要があります。`udev ルールファイル <https://github.com/espressif/openocd-esp32/blob/master/contrib/60-openocd.rules>`_ を ``/etc/udev/rules.d`` ディレクトリにコピーしてください。

接続
^^^^

JTAG インターフェースをコンピューターに接続します。{IDF_TARGET_NAME} と JTAG インターフェースのボードの電源を入れ、コンピューターから JTAG インターフェースが見えるか確認します。


デバッグ環境のセットアップを続けるには、:ref:`jtag-debugging-run-openocd` の節へ進んでください。
