********
IDF Diag
********

:link_to_translation:`en:[English]`

IDF Diag は、ESP-IDF 環境およびプロジェクトに関連する問題のトラブルシューティングを迅速化し支援するツールです。esp-idf-diag_ Python パッケージを :ref:`idf.py` に統合します。IDF Diag はインストール済み IDF ツール、Python 環境、プロジェクト成果物、ログなど関連データを収集し、レポートディレクトリに保存します。レポートディレクトリは容易に確認でき、自動収集されなかったが報告した問題に関連すると考えるファイルを追加できます。レポートディレクトリが完成したら ZIP に圧縮して共有できます（GitHub issue への添付など）。

レポートディレクトリの作成
^^^^^^^^^^^^^^^^^^^^^^^^^^

既定設定で診断情報を含むレポートディレクトリを生成するには次を実行します。

.. code-block:: bash

    $ idf.py diag

レポートディレクトリはカレントディレクトリに作成され、``idf-diag-UUID`` と名付けられます（``UUID`` はランダムな Universally Unique Identifier）。例： ``idf-diag-5aaa949b-40dc-4d53-96f1-1280c801585a``。``--output`` で別の出力パスを指定できます。指定した出力ディレクトリが既に存在する場合、``--force`` を付けない限り ``idf.py diag`` は続行しません。

診断データは ``recipes`` と呼ばれる設定ファイルを使って収集されます。これらはレポートに含めるコマンド出力やコピーするファイルを定義する YAML です。利用可能なレシピは ``idf.py --list`` で確認できます。既定ではすべての ``builtin`` レシピが使われますが、``--recipe`` または ``--tag`` で特定タグのレシピを選ぶことで変更できます。詳細は ``idf.py diag --help`` および recipes_ の説明を参照してください。

既定ではレポート内の診断データは、URL 内のパスワードやトークンなど機密になり得る情報を除去するよう編集（redact）されます。編集には ``purge`` 設定ファイル（正規表現と置換文字列からなる YAML）を使用します。``--purge`` で独自の purge ファイルを使用できます。詳細は purge_ の説明を参照してください。

.. note::

    共有前にレポートディレクトリを十分確認し、共有したくない機密情報やファイルを削除してください。自動追加されなかったが関連すると思われるファイルがあれば追加してください。

ZIP アーカイブの作成
^^^^^^^^^^^^^^^^^^^^

レポートディレクトリの確認が終わったら、次で ZIP にアーカイブできます。

.. code-block:: bash

    $ idf.py diag --zip <REPORT_DIRECTORY>

``REPORT_DIRECTORY`` は ``idf.py diag`` で作成したディレクトリです。既定では ZIP は ``REPORT_DIRECTORY`` に ``.zip`` を付けた名前になります。例： ``idf-diag-5aaa949b-40dc-4d53-96f1-1280c801585a.zip``。``--output`` で別のファイル名を指定できます。

レポートアーカイブは GitHub issue への添付などで共有でき、プロジェクト環境の把握に役立ちます。

追加情報
^^^^^^^^

詳細は esp-idf-diag_ プロジェクトおよび ``idf.py diag --help`` を参照してください。

.. _esp-idf-diag: https://github.com/espressif/esp-idf-diag
.. _recipes: https://github.com/espressif/esp-idf-diag/blob/master/esp_idf_diag/data/recipes/README.md
.. _purge: https://github.com/espressif/esp-idf-diag/tree/master/esp_idf_diag/data/purge
