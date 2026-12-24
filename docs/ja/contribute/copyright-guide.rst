著作権ヘッダーガイド
====================

:link_to_translation:`en:[English]`

ESP-IDF は :project_file:`Apache License 2.0 <LICENSE>` で公開され、一部の第三者の著作物は各種ライセンスで含まれます。詳細は :doc:`著作権とライセンスの一覧 </copyright>` を参照してください。

このページでは、ソースコードに著作権ヘッダーを正しく付ける方法を説明します。ESP-IDF は `Software Package Data Exchange (SPDX) <https://spdx.dev>`_ 形式を使います。短く、人が読みやすく、著作権チェックの自動ツールでも処理できます。

著作権ヘッダーの確認方法
------------------------

著作権ヘッダーの検査も含む :doc:`pre-commit フック <install-pre-commit-hook>` をインストール済みか確認してください。正しく整形された SPDX ヘッダーを検出できない場合、検査ツールはヘッダーを提案できます。

検査ツールの提案が正しくない場合
--------------------------------

どれほど優れた自動検査でも、人の代わりにはなれません。そのため、提示されたヘッダーを、法律と、作業の元になったコードのライセンス制限に合うよう直すのは開発者の責任です。互いに互換でないライセンスもあります。そのような例外は、以下の例で扱います。

検査ツールは ``tools/ci/check_copyright_config.yaml`` 設定ファイルで設定できます。用意されているオプションを確認し、ヘッダーを正しく照合できるよう更新を検討してください。

著作権ヘッダーのよくある例
--------------------------

最も単純なのは、コードがライセンス付きの先行成果に基づかず、完全に一から書かれた場合です。そのようなコードには、次の著作権ヘッダーを付け、ESP-IDF のライセンスの下に置けます。 ::

    /*
     * SPDX-FileCopyrightText: 2015-2023 Espressif Systems (Shanghai) CO LTD
     *
     * SPDX-License-Identifier: Apache-2.0
     */

ESP-IDF の、より制限の緩い部分
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ESP-IDF の一部は、商用のクローズドソースプロジェクトで再利用しやすくするため、意図的により緩いライセンスにしています。:project:`ESP-IDF のサンプル <examples>` がそれで、パブリックドメインまたは Creative Commons Zero Universal (CC0) ライセンスです。そのようなソースファイルでは、次のヘッダーを使えます。 ::

    /*
     * SPDX-FileCopyrightText: 2015-2023 Espressif Systems (Shanghai) CO LTD
     *
     * SPDX-License-Identifier: Unlicense OR CC0-1.0
     */

上の例のように ``OR`` キーワードで複数のライセンスを結ぶ選択肢は、``tools/ci/check_copyright_config.yaml`` 設定ファイルで許可するライセンスを複数定義することで実現できます。この選択肢は慎重に使い、ESP-IDF の限られた部分にだけ選んで使ってください。

第三者のライセンス
~~~~~~~~~~~~~~~~~~

別のライセンスで提供され、Espressif Systems が改変して ESP-IDF に含めたコードは、検査ツールが提案しても Apache License 2.0 ではライセンスできません。元の著作権ヘッダーを残し、その前に SPDX を追加することを勧めます。

次の例は、John Doe が著作権を持つ「GNU General Public License v2.0 or later」のコードに、Espressif Systems が追加の改変をした場合に適したヘッダーです。 ::

    /*
     * SPDX-FileCopyrightText: 1991 John Doe
     *
     * SPDX-License-Identifier: GPL-2.0-or-later
     *
     * SPDX-FileContributor: 2019-2023 Espressif Systems (Shanghai) CO LTD
     */

ライセンスを特定し、短い SPDX 識別子は公式の `SPDX ライセンス一覧`_ で見つけられます。ほかによくあるライセンスは GPL-2.0-only、BSD-3-Clause、BSD-2-Clause です。

例外的に、ライセンスが `SPDX ライセンス一覧`_ にない場合は、`LicenseRef-[idString]`_ のカスタムライセンス識別子で表せます。たとえば ``LicenseRef-Special-License`` です。ライセンス全文は、``LICENSES`` ディレクトリへ ``Special-License`` というファイル名で追加する必要があります。 ::

    /*
     * SPDX-FileCopyrightText: 2015-2023 Espressif Systems (Shanghai) CO LTD
     *
     * SPDX-License-Identifier: LicenseRef-Special-License
     */

カスタムライセンスがソースファイルに直接含まれている状況は、専用の ``LicenseRef-Included`` カスタムライセンス識別子で表せます。 ::

    /*
     * SPDX-FileCopyrightText: 2015-2023 Espressif Systems (Shanghai) CO LTD
     *
     * SPDX-License-Identifier: LicenseRef-Included
     *
     * <Full custom license text>
     */

``tools/ci/check_copyright_config.yaml`` に保存された設定は、第三者ライセンスに役立つ機能を提供します。

* 第三者ライブラリに属するファイルには、別のライセンスを定義できます。
* 選んだファイル集合の検査を恒久的に無効にできます。この選択肢は慎重に使い、ほかの選択肢がどれも適さない場合にだけ使ってください。

.. _SPDX ライセンス一覧: https://spdx.org/licenses
.. _LicenseRef-[idString]: https://spdx.github.io/spdx-spec/v2.3/other-licensing-information-detected/#101-license-identifier-field
