QEMU エミュレータ
=================

{IDF_TARGET_CRYPT_CNT:default="SPI_BOOT_CRYPT_CNT",esp32="FLASH_CRYPT_CNT"}

:link_to_translation:`en:[English]`

Espressif は {IDF_TARGET_NAME} をサポートする QEMU エミュレータの `フォーク <https://github.com/espressif/qemu>`_ をメンテナンスしています。このフォークは {IDF_TARGET_NAME} の CPU、メモリ、および複数の周辺機器をエミュレートします。{IDF_TARGET_NAME} 向け QEMU の詳細は `QEMU README documentation <https://github.com/espressif/esp-toolchain-docs/blob/main/qemu/README.md>`_ を参照してください。

:doc:`idf.py <idf-py>` では QEMU 上でアプリケーションの実行とデバッグができます。実機にフラッシュせずに試験する便利な方法です。

前提条件
-------------

``idf.py`` で QEMU を使うには、前述の QEMU フォークをインストールする必要があります。ESP-IDF は x86_64 および arm64 の Linux と macOS、ならびに x86_64 Windows 向けにビルド済みバイナリを提供しています。Linux と macOS でビルド済みバイナリを使う前に、システム依存パッケージをインストールしてください。

- Ubuntu および Debian:

.. code-block:: console

    sudo apt-get install -y libgcrypt20 libglib2.0-0 libpixman-1-0 libsdl2-2.0-0 libslirp0

- CentOS:

.. code-block:: console

    sudo yum install -y --enablerepo=powertools libgcrypt glib2 pixman SDL2 libslirp

- Arch:

.. code-block:: console

    sudo pacman -S --needed libgcrypt glib2 pixman sdl2 libslirp

- macOS:

.. code-block:: console

    brew install libgcrypt glib pixman sdl2 libslirp

次のコマンドでビルド済みバイナリをインストールします。

.. code-block:: console

    python $IDF_PATH/tools/idf_tools.py install qemu-xtensa qemu-riscv32

QEMU インストール後、IDF ディレクトリで ``. ./export.sh`` を実行し PATH に追加されていることを確認してください。

別のプラットフォームを使う場合は QEMU をソースからビルドする必要があります。手順は公式 QEMU ドキュメントを参照してください。

使用方法
--------

アプリケーションの実行
~~~~~~~~~~~~~~~~~~~~~~

IDF アプリケーションを QEMU で実行するには次を使用します。

.. code-block:: console

    idf.py qemu monitor

このコマンドはアプリケーションをビルドし、QEMU を起動して :doc:`IDF monitor <idf-monitor>` を開き、IDF Monitor をエミュレート UART ポートに接続します。コンソール出力の確認と対話ができます。IDF Monitor はパニックバックトレースと UART コアダンプの自動デコードも提供します。

デバッグ
~~~~~~~~~

QEMU でアプリケーションをデバッグするには次を使用します。

.. code-block:: console

    idf.py qemu gdb

このコマンドはアプリケーションをビルドし、GDB サーバーを有効にして QEMU を起動し、対話型 GDB セッションを開きます。実機と同様に GDB でデバッグできます。

QEMU デバッグ中にコンソール出力を見るには、2 つのターミナルを使います。

* 1 つ目のターミナルで次を実行します。

  .. code-block:: console

    idf.py qemu --gdb monitor

  このコマンドは QEMU と IDF Monitor を起動し、QEMU に GDB 接続を待機させます。

* 2 つ目のターミナルで次を実行します。

  .. code-block:: console

    idf.py gdb

  このコマンドは対話型 GDB セッションを開始し QEMU に接続します。アプリケーションをデバッグでき、コンソール出力は 1 つ目のターミナルに表示されます。

IDF Monitor を使わずに QEMU を実行することもできます。

.. code-block:: console

    idf.py qemu

この場合 IDF Monitor は使われず、QEMU プロセスと直接対話します。エミュレート UART コンソールと QEMU コンソール（「QEMU monitor」）の切り替えには Ctrl-A を使用します。例えば QEMU を終了するには Ctrl-A を押し、``q`` と入力して Enter を押します。QEMU コンソールでレジスタやメモリの検査などのコマンドを入力できます。

グラフィックスサポート
~~~~~~~~~~~~~~~~~~~~~~

QEMU は仮想フレームバッファデバイスをサポートします。実機の {IDF_TARGET_NAME} には存在しませんが、QEMU でグラフィックスアプリケーションを試験できます。

仮想フレームバッファを有効にして QEMU を起動するには次を使用します。

.. code-block:: console

    idf.py qemu --graphics monitor

``--graphics`` 使用時、QEMU はフレームバッファ内容を表示する追加ウィンドウを開きます。

アプリケーションで仮想フレームバッファを使うには、`espressif/esp_lcd_qemu_rgb <https://components.espressif.com/components/espressif/esp_lcd_qemu_rgb>`_ コンポーネントをプロジェクトに追加できます。このコンポーネントは仮想フレームバッファ向け esp_lcd 互換ドライバを提供します。

eFuse エミュレーション
~~~~~~~~~~~~~~~~~~~~~~

QEMU は eFuse のエミュレーションをサポートします。セキュアブートやフラッシュ暗号化など、実機で不可逆な操作を行わずにセキュリティ関連機能を試験する便利な方法です。詳細は `QEMU documentation <https://github.com/espressif/esp-toolchain-docs/blob/main/qemu/esp32/README.md#specifying-efuse-storage>`_ を参照してください。

:doc:`idf.py<idf-py>` の eFuse 関連コマンドで eFuse をプログラムできます。これらのコマンドを ``qemu`` と一緒に実行すると、eFuse は QEMU 上でプログラムされ、``qemu_efuse.bin`` が更新されます。例：

.. only:: not SOC_FLASH_ENCRYPTION_XTS_AES

    .. code-block:: console

        idf.py qemu efuse-burn {IDF_TARGET_CRYPT_CNT} 1
        idf.py qemu efuse-burn-key flash_encryption my_flash_encryption_key.bin

.. only:: SOC_FLASH_ENCRYPTION_XTS_AES

    .. code-block:: console

        idf.py qemu efuse-burn {IDF_TARGET_CRYPT_CNT} 1
        idf.py qemu efuse-burn-key BLOCK my_flash_encryption_key.bin KEYPURPOSE

    ``BLOCK`` と ``KEYPURPOSE`` の詳細は、英語版の `フラッシュ暗号化 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/security/flash-encryption.html>`_ ガイドを参照してください。

eFuse サマリをダンプするには次を使用します。

.. code-block:: console

    idf.py qemu efuse-summary

既定では eFuse の値はビルドディレクトリの ``qemu_efuse.bin`` から読み書きされます。``--efuse-file`` で別ファイルを指定できます。例：

.. code-block:: console

    idf.py qemu --efuse-file my_efuse.bin efuse-burn {IDF_TARGET_CRYPT_CNT} 1
    idf.py qemu --efuse-file my_efuse.bin monitor

フラッシュイメージの指定
~~~~~~~~~~~~~~~~~~~~~~~~

既定では QEMU はビルドディレクトリの ``qemu_flash.bin`` をフラッシュイメージとして使用します。このファイルはビルドディレクトリの ``flash_args`` から得たプロジェクト情報に基づいて生成されます。別のフラッシュイメージを使う場合は ``--flash-file`` で指定できます。例：

.. code-block:: console

    idf.py qemu --flash-file my_flash.bin monitor


提供するフラッシュイメージは、正しくエミュレートするために次の要件を満たす必要があります。

- フラッシュファイルサイズが、プロジェクト設定のフラッシュサイズ（``CONFIG_ESPTOOLPY_FLASHSIZE``）で指定した値と一致すること。
- フラッシュファイルにブートローダー、パーティションテーブル、アプリケーションファームウェアなど必要なバイナリが、それぞれのメモリオフセットに配置されていること。


QEMU への追加引数の渡し
~~~~~~~~~~~~~~~~~~~~~~~~

``--qemu-extra-args`` で QEMU に追加引数を直接渡せます。高度な QEMU 機能やデバッグオプションの有効化に便利です。例：

.. code-block:: console

    idf.py qemu --qemu-extra-args="-d in_asm,cpu" monitor

このコマンドは指定した追加引数で QEMU を起動します。デバッグ出力の有効化やデバイス設定など、有効な QEMU コマンドライン引数を渡せます。

利用可能な QEMU オプションは `official QEMU documentation <https://www.qemu.org/docs/master/>`_ を参照するか、``idf.py qemu --help`` を実行してください。


セキュアブートのエミュレーション
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

QEMU はセキュアブート v2 方式のエミュレーションをサポートします。署名済みブートローダイメージを QEMU イメージ成果物に含めるため、既定で署名付きブートローダをフラッシュに含める設定（``CONFIG_SECURE_BOOT_FLASH_BOOTLOADER_DEFAULT``）を有効のままにしてください。
