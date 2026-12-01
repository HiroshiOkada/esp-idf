************************************************
macOS への ESP-IDF とツールのインストール
************************************************

:link_to_translation:`en:[English]`

この節では、Espressif Installation Manager（EIM）を使って macOS に ESP-IDF と必要なツールを入れる方法を説明します。

.. note::

    このドキュメントは、ESP-IDF v6.0 以降の既定かつ推奨のインストール方法です。v6.0 より前の既定だった :doc:`macOS のレガシーなインストール方法 <linux-macos-setup-legacy>` も使えます。


手順 1: 前提パッケージを入れる
==============================

`Homebrew <https://brew.sh/>`_ で必要なパッケージを入れます。

.. code-block:: bash

    brew install libgcrypt glib pixman sdl2 libslirp dfu-util cmake python

.. note::

    ESP-IDF が対応する Python の最小バージョンは 3.11 です。

    EIM が必要とする Python のバージョンは `EIM のドキュメント <https://docs.espressif.com/projects/idf-im-ui/en/latest/prerequisites.html#python-version>`_ を参照してください。


手順 2: EIM をインストールする
==============================

EIM は次のいずれかで入れられます。

- `EIM をダウンロードする`_
- `パッケージマネージャー Homebrew で EIM を入れる`_

Homebrew なら、一つのコマンドで EIM を新しい版に保てます。


EIM をダウンロードする
~~~~~~~~~~~~~~~~~~~~~~

.. figure:: ../../_static/get-started-eim-download.drawio.png
   :alt: EIM のダウンロードページ
   :align: left
   :width: 35%
   :target: https://dl.espressif.com/dl/eim/

オンラインインストーラーとオフラインインストーラーがあり、それぞれグラフィカルユーザーインターフェース（GUI）版とコマンドラインインターフェース（CLI）版があります。


パッケージマネージャー Homebrew で EIM を入れる
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

`Homebrew <https://brew.sh/>`__ に EIM のリポジトリを追加します。

.. code-block:: bash

    brew tap espressif/eim

Homebrew から GUI または CLI を入れます。

- GUI:
    .. code-block:: bash

        brew install --cask eim-gui

- CLI:
    .. code-block:: bash

        brew install eim


手順 3: EIM で ESP-IDF をインストールする
==========================================

.. include:: eim-install-idf.rst

.. toctree::
    :hidden:
    :maxdepth: 1
    :caption: レガシーなインストール

    linux-macos-setup-legacy
