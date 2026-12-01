************************************************
Linux への ESP-IDF とツールのインストール
************************************************

:link_to_translation:`en:[English]`

この節では、ESP-IDF Installation Manager（EIM）を使って Linux ディストリビューション（Ubuntu など）に ESP-IDF と必要なツールを入れる方法を説明します。

.. note::

    このドキュメントは、ESP-IDF v6.0 以降の既定かつ推奨のインストール方法です。v6.0 より前の既定だった :doc:`Linux のレガシーなインストール方法 <linux-macos-setup-legacy>` も使えます。


手順 1: 前提パッケージを入れる（省略可）
========================================

EIM を :ref:`APT <install-eim-linux-apt>` で入れる場合、この手順は飛ばしてください。

それ以外の方法では、`必要な前提パッケージ <https://docs.espressif.com/projects/idf-im-ui/en/latest/prerequisites.html#linux>`_ を入れます。パッケージはディストリビューションによって異なります。

.. note::

    ESP-IDF が対応する Python の最小バージョンは 3.11 です。

    EIM が必要とする Python のバージョンは `EIM のドキュメント <https://docs.espressif.com/projects/idf-im-ui/en/latest/prerequisites.html#python-version>`_ を参照してください。


手順 2: EIM をインストールする
==============================

EIM は次のいずれかで入れられます。

- `EIM をダウンロードする`_
- `APT による Debian 系 Linux へのインストール`_
- `DNF による RPM 系 Linux へのインストール`_
- `Homebrew による Linux へのインストール`_

APT または DNF なら、一つのコマンドで EIM を新しい版に保てます。


EIM をダウンロードする
~~~~~~~~~~~~~~~~~~~~~~

.. figure:: ../../_static/get-started-eim-download.drawio.png
   :alt: EIM のダウンロードページ
   :align: left
   :width: 35%
   :target: https://dl.espressif.com/dl/eim/

オンラインインストーラーとオフラインインストーラーがあり、それぞれグラフィカルユーザーインターフェース（GUI）版とコマンドラインインターフェース（CLI）版があります。


.. _install-eim-linux-apt:

APT による Debian 系 Linux へのインストール
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

EIM のリポジトリを APT のソースに追加します。

.. code-block:: bash

    echo "deb [trusted=yes] https://dl.espressif.com/dl/eim/apt/ stable main" | sudo tee /etc/apt/sources.list.d/espressif.list

    sudo apt update

そのあと、CLI だけ、または GUI と CLI を APT で入れます。

- GUI と CLI:
    .. code-block:: bash

        sudo apt install eim

- CLI のみ:
    .. code-block:: bash

        sudo apt install eim-cli


DNF による RPM 系 Linux へのインストール
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

EIM のリポジトリを DNF のソースに追加します。

.. code-block:: bash

    sudo tee /etc/yum.repos.d/espressif-eim.repo << 'EOF'
    [eim]
    name=ESP-IDF Installation Manager
    baseurl=https://dl.espressif.com/dl/eim/rpm/$basearch
    enabled=1
    gpgcheck=0
    EOF

そのあと、CLI だけ、または GUI と CLI を DNF で入れます。

- GUI と CLI:
    .. code-block:: bash

        sudo dnf install eim

- CLI のみ:
    .. code-block:: bash

        sudo dnf install eim-cli


Homebrew による Linux へのインストール
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

EIM は `Homebrew <https://brew.sh/>`_ でも入れられます。多くの Linux ディストリビューションで使え、システムのパッケージマネージャーの代わりに Homebrew を使う場合に向いています。

Homebrew がまだない場合は、先に入れます。

.. code-block:: bash

    /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

Espressif の tap を追加して EIM を入れます。

.. code-block:: bash

    # Espressif の tap を追加する
    brew tap espressif/eim

    # CLI のみを入れる
    brew install eim

    # または GUI（CLI を含む）を入れる
    brew install --cask eim-gui

あとから EIM を更新するには:

.. code-block:: bash

    brew upgrade eim
    # または
    brew upgrade --cask eim-gui

.. note::

    GUI 版はグラフィカルな環境が必要で、ディストリビューションによって追加の依存関係があります。


手順 3: EIM で ESP-IDF をインストールする
==========================================

.. include:: eim-install-idf.rst
