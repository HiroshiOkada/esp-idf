EIM の GUI で ESP-IDF をアンインストールする
============================================

:link_to_translation:`en:[English]`

ESP-IDF Installation Manager を起動します。``Manage Installations`` の下にある ``Open Dashboard`` をクリックします。

.. figure:: ../../_static/get-started-eim-gui.png
    :align: center
    :alt: EIM の GUI でダッシュボードを開く
    :figclass: align-center

    EIM の GUI でダッシュボードを開く

特定の ESP-IDF バージョンを消すには、そのバージョンの ``Remove`` をクリックします。

すべての ESP-IDF バージョンを消すには、ページ下部の ``Purge All`` をクリックします。

.. figure:: ../../_static/get-started-eim-gui-uninstall.png
    :align: center
    :alt: EIM の GUI で ESP-IDF をアンインストールする
    :figclass: align-center

    EIM の GUI で ESP-IDF をアンインストールする

EIM の CLI で ESP-IDF をアンインストールする
============================================

特定のバージョン（例: v5.4.2）を消すには、ターミナルで次を実行します。

.. code-block:: bash

    eim remove v5.4.2

すべてのバージョンを消すには、ターミナルで次を実行します。

.. code-block:: bash

    eim purge
