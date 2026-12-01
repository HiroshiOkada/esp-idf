***********************************************************
Linux と macOS の標準ツールチェーン設定（レガシー）
***********************************************************

:link_to_translation:`en:[English]`

.. warning::

    このドキュメントは、v6.0 より前の既定だった、Linux と macOS への ESP-IDF のレガシーなインストール方法です。

手順を追ったインストール
========================

インストールの道筋を詳しく説明します。

開発環境を整える
~~~~~~~~~~~~~~~~

{IDF_TARGET_NAME} 向けに ESP-IDF を用意する手順です。

* :ref:`get-started-prerequisites-legacy`
* :ref:`get-started-get-esp-idf-legacy`
* :ref:`get-started-set-up-tools-legacy`
* :ref:`get-started-set-up-env-legacy`

.. _get-started-prerequisites-legacy:

手順 1. 前提パッケージを入れる
==============================

{IDF_TARGET_NAME} で ESP-IDF を使うには、OS に応じたソフトウェアパッケージが必要です。このガイドは Linux と macOS へのインストールを対象にします。

Linux の場合
~~~~~~~~~~~~

ESP-IDF でコンパイルするには、次のパッケージが必要です。実行するコマンドはディストリビューションによって異なります。

- Ubuntu と Debian::

    sudo apt-get install git wget flex bison gperf python3 python3-pip python3-venv cmake ninja-build ccache libffi-dev libssl-dev dfu-util libusb-1.0-0

- CentOS 7 と 8::

    sudo yum -y update && sudo yum install git wget flex bison gperf python3 cmake ninja-build ccache dfu-util libusbx

CentOS 7 も使えますが、使い勝手の点では CentOS 8 を推奨します。

- Arch::

    sudo pacman -S --needed gcc git make flex bison gperf python cmake ninja ccache dfu-util libusb python-pip

.. note::
    - ESP-IDF には CMake 3.22 以降が必要です。OS の版に含まれない場合は "tools/idf_tools.py install cmake" を実行して適切な版を入れてください。
    - 上の一覧に自分のディストリビューションがない場合は、そのドキュメントでパッケージの入れ方を確認してください。

macOS の場合
~~~~~~~~~~~~

ESP-IDF は、macOS に既定で入っている Python を使います。

- CMake と Ninja を入れます。

  - HomeBrew_ がある場合::

      brew install cmake ninja dfu-util

  - MacPorts_ がある場合::

      sudo port install cmake ninja dfu-util

  - それ以外は、macOS 向けの入手方法を CMake_ と Ninja_ のサイトで確認してください。

- ビルドを速くするため、ccache_ も入れることを強く推奨します。HomeBrew_ なら ``brew install ccache``、MacPorts_ なら ``sudo port install ccache`` です。

.. note::
   いずれかの手順で次のようなエラーが出た場合::

     xcrun: error: invalid active developer path (/Library/Developer/CommandLineTools), missing xcrun at: /Library/Developer/CommandLineTools/usr/bin/xcrun

   続けるには Xcode のコマンドラインツールが必要です。``xcode-select --install`` で入れられます。

Apple M1 の場合
~~~~~~~~~~~~~~~

Apple M1 で次のようなエラーが出る場合::

      WARNING: directory for tool xtensa-esp32-elf version esp-2021r2-patch3-8.4.0 is present, but tool was not found
      ERROR: tool xtensa-esp32-elf has no installed versions. Please run 'install.sh' to install it.

または::

      zsh: bad CPU type in executable: ~/.espressif/tools/xtensa-esp32-elf/esp-2021r2-patch3-8.4.0/xtensa-esp32-elf/bin/xtensa-esp32-elf-gcc

Apple Rosetta 2 を次のコマンドで入れます。

.. code-block:: bash

    /usr/sbin/softwareupdate --install-rosetta --agree-to-license


Python 3 を入れる
~~~~~~~~~~~~~~~~~

ESP-IDF が対応する最小バージョンである Python 3.11 以降が入っていることを確認してください。

最近の macOS の多くには、既定で対応外になった Python 3.9（またはそれより古い版）が入っています。Python 3.11 以降を入れる必要があります。

macOS に対応版の Python 3 を入れるには:

- HomeBrew_ の場合::

    brew install python3

- MacPorts_ の場合::

    sudo port install python313

.. note::

    インストール中、インストールスクリプトはシステム上の対応する Python を調べ、最小要件を満たす最も古い版を選びます。

.. _get-started-get-esp-idf-legacy:

手順 2. ESP-IDF を取得する
==========================

{IDF_TARGET_NAME} 向けアプリケーションをビルドするには、`ESP-IDF リポジトリ <https://github.com/espressif/esp-idf>`_ で Espressif が提供するソフトウェアライブラリが必要です。

インストール先のディレクトリに移動し、OS に合わせた次の手順で ``git clone`` します。

ターミナルを開き、次のコマンドを実行します。

.. include-build-file:: inc/git-clone-bash.inc

.. note::

    回線が遅い場合は、``git clone`` に ``--depth 1`` を付けると最新のコミットだけを取得できます。ただし、そのあとの ``git fetch`` は遅くなり、必要以上のデータをダウンロードすることがあります。

ESP-IDF は ``~/esp/esp-idf`` にダウンロードされます。

どの版を使うかは :doc:`/versions` を参照してください。

.. _get-started-set-up-tools-legacy:

手順 3. ツールをセットアップする
================================

ESP-IDF 本体に加え、{IDF_TARGET_NAME} 向けプロジェクトのためのコンパイラー、デバッガー、Python パッケージなどのツールも必要です。

.. code-block:: bash

    cd ~/esp/esp-idf
    ./install.sh {IDF_TARGET_PATH_NAME}

Fish シェルの場合:

.. code-block:: fish

    cd ~/esp/esp-idf
    ./install.fish {IDF_TARGET_PATH_NAME}

上のコマンドは {IDF_TARGET_NAME} 向けのツールだけを入れます。ほかのチップも開発するなら、たとえば次のように並べます。

.. code-block:: bash

    cd ~/esp/esp-idf
    ./install.sh esp32,esp32s2

Fish シェルの場合:

.. code-block:: fish

    cd ~/esp/esp-idf
    ./install.fish esp32,esp32s2

対応するすべてのターゲット向けにツールを入れるには、次を実行します。

.. code-block:: bash

    cd ~/esp/esp-idf
    ./install.sh all

Fish シェルの場合:

.. code-block:: fish

    cd ~/esp/esp-idf
    ./install.fish all

.. note::
   macOS で次のようなエラーが出た場合::

     <urlopen error [SSL: CERTIFICATE_VERIFY_FAILED] certificate verify failed: unable to get local issuer certificate (_ssl.c:xxx)

   コンピューターの Python フォルダーにある ``Install Certificates.command`` を実行して証明書を入れてください。詳細は `Download Error While Installing ESP-IDF Tools <https://github.com/espressif/esp-idf/issues/4775>`_ を参照してください。

別のダウンロード先
~~~~~~~~~~~~~~~~~~

ツールのインストーラーは、GitHub Releases に添付された多数のファイルを取得します。GitHub へのアクセスが遅い場合は、環境変数で GitHub のアセットを Espressif のダウンロードサーバーから優先して取得できます。

.. note:: この設定が変えるのは GitHub Releases から取得する個々のツールだけです。Git リポジトリへアクセスする URL は変わりません。

ツールのインストール時に Espressif のダウンロードサーバーを優先するには、``install.sh`` を次の順で実行します。

.. code-block:: bash

    cd ~/esp/esp-idf
    export IDF_GITHUB_ASSETS="dl.espressif.com/github_assets"
    ./install.sh

.. note::
    中国にいる場合は、中国にあるダウンロードサーバーを使うと速くなります。
    環境変数 ``PIP_INDEX_URL`` を PyPI の中国ミラーに設定することもできます。

    .. code-block:: bash

        cd ~/esp/esp-idf
        export IDF_GITHUB_ASSETS="dl.espressif.cn/github_assets"
        export PIP_INDEX_URL="https://mirrors.tuna.tsinghua.edu.cn/pypi/web/simple"
        ./install.sh

ツールのインストール先を変える
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

この手順のスクリプトは、ESP-IDF が必要とするコンパイル用ツールをユーザーのホームディレクトリ（Linux では ``$HOME/.espressif`` ）に入れます。別のディレクトリに入れるには、**インストールスクリプトを実行する前に環境変数 IDF_TOOLS_PATH を export してください**。そのパスを読み書きできる権限がアカウントにあることを確認してください。

.. code-block:: bash

    export IDF_TOOLS_PATH="$HOME/required_idf_tools_path"
    ./install.sh

    . ./export.sh

``IDF_TOOLS_PATH`` を変えた場合は、ESP-IDF のツールやスクリプトを実行する前に、環境へ export しておいてください。

.. note::
    先に export せず、``IDF_TOOLS_PATH="$HOME/required_idf_tools_path" ./install.sh`` のように代入だけを書くと、多くのシェルでは現在の実行環境に変数が渡らず、うまくいきません。source したスクリプトの中で export や変更をしても同じです。

.. _get-started-set-up-env-legacy:

手順 4. 環境変数を設定する
==========================

インストールしたツールは、まだ PATH に入っていません。コマンドラインから使うには、いくつかの環境変数を設定します。ESP-IDF には、それを行う別のスクリプトがあります。

ESP-IDF を使うターミナルで、次を実行します。

.. code-block:: bash

    . $HOME/esp/esp-idf/export.sh

fish（fish 3.0.0 以降のみ）の場合:

.. code-block:: bash

    . $HOME/esp/esp-idf/export.fish

先頭のドットとパスの間の空白を忘れないでください。

esp-idf をよく使う場合は、``export.sh`` を実行するエイリアスを作れます。

1.  次のコマンドをシェルのプロファイル（``.profile``、``.bashrc``、``.zprofile`` など）に貼り付けます。

    .. code-block:: bash

        alias get_idf='. $HOME/esp/esp-idf/export.sh'

2.  ターミナルを開き直すか、``source [プロファイルのパス]`` （例: ``source ~/.bashrc`` ）を実行して設定を読み込みます。

これで、どのターミナルでも ``get_idf`` を実行すれば esp-idf の環境を設定または更新できます。

技術的には ``export.sh`` をプロファイルへ直接書けますが、推奨しません。IDF が不要なセッションを含め、すべてのターミナルで仮想環境が有効になり、仮想環境の意味が薄れ、ほかのソフトウェアにも影響します。


.. _get-started-update-esp-idf-legacy:

ESP-IDF と、ESP-IDF 環境の Python パッケージを更新する
======================================================

新しい版は不具合を直し、機能を追加するため、ESP-IDF は時々更新してください。ESP-IDF のメジャーおよびマイナーリリースにはサポート期間があり、リリースブランチがサポート終了（EOL）に近づいたら、より新しい ESP-IDF へ上げることが推奨されます。サポート期間は :doc:`ESP-IDF のバージョン <../versions>` を参照してください。

最も簡単な更新は、既存の ``esp-idf`` フォルダーを削除し、:ref:`get-started-get-esp-idf-legacy` の最初のインストールと同じようにクローンし直すことです。

変わった部分だけを更新する方法もあります。具体的な手順は :ref:`ESP-IDF の更新 <updating-master>` を参照してください。

ESP-IDF を更新したあとは、新しい版が別のツールを必要とする場合に備えて、インストールスクリプト（``$IDF_PATH`` の ``./install.sh`` ）を再度実行します。手順は :ref:`get-started-set-up-tools-legacy` です。

新しいツールが入ったら、:ref:`get-started-set-up-env-legacy` のとおりエクスポートスクリプトで ESP-IDF の環境に入ります。

ESP-IDF 自体は更新せず、環境内の Python パッケージだけを更新する
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ESP-IDF の一部の機能はリポジトリに直接含まれず、``esp-idf-monitor`` や ``esptool`` のような Python パッケージとして、インストールスクリプトが ESP-IDF 環境に入れます。これらのパッケージは ESP-IDF とは別に更新できます。更新するにはインストールスクリプト（``$IDF_PATH`` の ``./install.sh`` ）を再実行するだけです。ESP-IDF 環境が既にある場合、スクリプトは ESP-IDF 自体は更新せず、現在の ESP-IDF と互換性のある最新版へ環境内の Python パッケージを更新します。

.. note::

    更新をもっと細かく制御したい上級者は、インストールスクリプトが環境の作成と更新に使う `idf_tools.py <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-tools.html#idf-tools-py>`_ と、その ``install-python-env`` コマンドも参照できます。


.. _AUR: https://wiki.archlinux.org/index.php/Arch_User_Repository
.. _First Steps on ESP-IDF: ../get-started/first-steps.html
.. _cmake: https://cmake.org/
.. _ninja: https://ninja-build.org/
.. _ccache: https://ccache.dev/
.. _homebrew: https://brew.sh/
.. _MacPorts: https://www.macports.org/install.php
.. _Catalina 10.15 release notes: https://developer.apple.com/documentation/macos-release-notes/macos-catalina-10_15-release-notes
