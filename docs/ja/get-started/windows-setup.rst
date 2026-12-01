**************************************************
Windows への ESP-IDF とツールのインストール
**************************************************

:link_to_translation:`en:[English]`

この節では、Espressif Installation Manager（EIM）を使って Windows に ESP-IDF と必要なツールを入れる方法を説明します。

.. note::

    このドキュメントは、ESP-IDF v6.0 以降の既定かつ推奨のインストール方法です。:doc:`Windows で ESP-IDF ツールを更新するレガシーな方法 <windows-setup-update-legacy>` も使えます。


手順 1: 前提パッケージを入れる（省略可）
========================================

ESP-IDF のインストール中、EIM は必要な前提を確認し、足りないものを入れるよう案内します。

自動インストールに失敗した場合は、次を手動で入れてください。

- `Git <https://git-scm.com/install/windows>`_
- `Python <https://www.python.org/downloads/windows/>`_

  .. note::

    ESP-IDF が対応する Python の最小バージョンは 3.11 です。

    EIM が必要とする Python のバージョンは `EIM のドキュメント <https://docs.espressif.com/projects/idf-im-ui/en/latest/prerequisites.html#python-version>`_ を参照してください。


手順 2: EIM をインストールする
==============================

EIM は次のいずれかで入れられます。

- EIM をダウンロードする

  .. figure:: ../../_static/get-started-eim-download.drawio.png
     :alt: EIM のダウンロードページ
     :align: left
     :width: 35%
     :target: https://dl.espressif.com/dl/eim/

  オンラインインストーラーとオフラインインストーラーがあり、それぞれグラフィカルユーザーインターフェース（GUI）版とコマンドラインインターフェース（CLI）版があります。

- パッケージマネージャー `WinGet <https://learn.microsoft.com/en-us/windows/package-manager/winget/>`__ で EIM を入れる

  - グラフィカルユーザーインターフェース（GUI）またはコマンドラインインターフェース（CLI）を入れます。

    - GUI:

      .. code-block:: bash

          winget install Espressif.EIM
    - CLI:

      .. code-block:: bash

          winget install Espressif.EIM-CLI

  - この方法なら、一つのコマンドで EIM を新しい版に保てます。


手順 3: EIM で ESP-IDF をインストールする
==========================================

.. include:: eim-install-idf.rst

.. toctree::
    :hidden:
    :maxdepth: 1
    :caption: レガシーなインストール

    windows-setup-update-legacy
