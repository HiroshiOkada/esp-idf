貢献ガイド
==========

:link_to_translation:`en:[English]`

ESP-IDF プロジェクトへの貢献を歓迎します。

貢献の方法
----------

バグ修正、機能追加、ドキュメント追加など、ESP-IDF への貢献を歓迎します。貢献は `GitHub のプルリクエスト <https://docs.github.com/en/pull-requests/collaborating-with-pull-requests/proposing-changes-to-your-work-with-pull-requests/about-pull-requests>`_ で受け付けます。

貢献する前に
------------

プルリクエストを送る前に、次の点を確認してください。

* 貢献はすべて自分の成果物か、Apache License 2.0 と互換のオープンソースライセンスで既に提供されているものですか。そうでない場合、残念ながら受け付けられません。詳細は :doc:`著作権ヘッダーガイド <copyright-guide>` を確認してください。

* 新しいコードは :doc:`Espressif IoT Development Framework スタイルガイド <style-guide>` に従っていますか。

* 貢献が Python ツールを追加または変更する場合、:ref:`Python のコードスタイル <python-code-style>` に従い、該当すれば ``esp-pylib`` の共有ヘルパーを再利用していますか。

* ESP-IDF プロジェクト用の :doc:`pre-commit フック <install-pre-commit-hook>` をインストールしましたか。

* コードのドキュメントは :doc:`documenting-code` の要件に従っていますか。

* コードの構造が分かるよう、十分にコメントされていますか。

* コードの貢献に対応するドキュメントやサンプルがありますか。良いサンプルの書き方は :idf:`examples` の readme にもあります。

* コメントとドキュメントは、綴りや文法の誤りがない、分かりやすい英語で書かれていますか。

* サンプルの貢献も歓迎します。こちらは :doc:`creating-examples` ガイドを確認してください。

* 貢献に複数のコミットがある場合、論理的な変更にまとまっていますか（プルリクエスト 1 件につき大きな変更は 1 つ）。「fixed typo」のような名前のコミットは、`前のコミットへまとめて <https://eli.thegreenplace.net/2014/02/19/squashing-github-pull-requests-into-a-single-commit/>`_ ありますか。

* これらの点に不安がある場合でも、まずプルリクエストを開き、フィードバックを求めてください。

プルリクエストの流れ
--------------------

プルリクエストを開くと、そのリクエストのコメント欄で議論が行われることが多いです。

プルリクエストをマージできる状態になると、まず社内の自動テストのために内部の git システムへマージされます。

この過程を通過すると、公開の GitHub リポジトリへマージされます。

法的な手続き
------------

貢献を受け入れる前に、:doc:`contributor-agreement` への署名が必要です。プルリクエストの過程で、自動的に案内されます。

関連文書
--------

.. toctree::
    :maxdepth: 1

    style-guide
    install-pre-commit-hook
    documenting-code
    creating-examples
    ../api-reference/template
    contributor-agreement
    copyright-guide
    esp-idf-tests-with-pytest
