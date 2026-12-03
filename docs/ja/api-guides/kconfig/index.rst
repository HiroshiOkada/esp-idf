.. _configuration-overview:

プロジェクト構成
================

:link_to_translation:`en:[English]`

小規模なプロジェクト（例として ``grep`` コマンドのようなコマンドライン向けユーティリティ）では、コマンドライン引数などで設定するだけで十分なことが多いです。プロジェクトが大きくなると、コードの動作を変えるパラメータを持つ専用の設定ファイル（C/C++ ヘッダーファイル、YAML、JSON など）を使うこともよくあります。しかし、設定オプションの数が増えると、管理がますます難しくなります。さらに、プロジェクトの異なる部分（IDE プラグインなどを想像してください）では、設定方法が異なる場合があります。

ESP-IDF プロジェクトでは、プロジェクト、ビルドシステム、ESP-IDF フレームワーク本体、外部コンポーネントの設定方法を統一しています。この設定ツールは Kconfig と呼ばれます。

Kconfig ツールは、同名の設定ファイルの分散構造（``Kconfig`` と ``Kconfig.projbuild``。これら 2 つの違いについては :ref:`kconfig-files` を参照）を使用します。これらのファイルには、設定オプションの**定義** （名前、型など）が含まれ、**既定値** を含む場合もあります。各プロジェクトは独自の ``Kconfig`` または ``Kconfig.projbuild`` ファイルを持てます。``Kconfig`` および ``Kconfig.projbuild`` ファイルの探索は設定ツールが自動で行います。コンポーネント向けに設定ファイルを記述する方法の詳細は :ref:`component-configuration-guide` を参照してください。

設定オプションに**現在割り当てられている値**は、プロジェクトのルートフォルダにある 1 つの :ref:`sdkconfig ファイル <sdkconfig-file>` に保存されます。このファイルは特定のプロジェクト専用であり、ユーザーがいずれかの設定オプションの値を変更するたびに更新されます。設定を編集するには、:ref:`menuconfig ツール <project-configuration-menu>` を使います。設定オプションの値は ``sdkconfig.h`` および ``sdkconfig.cmake`` ファイルを経由して CMake スクリプトと C コードにも伝播されます。

設定オプションの**ユーザー定義の既定値**を設定するには、:ref:`sdkconfig.defaults ファイル <sdkconfig-defaults-file>` を使えます。プロジェクトがバージョン管理下にある場合、この方法も推奨されます。このファイルは、プロジェクトを初めて構成して ``sdkconfig`` が存在しないときに ``Kconfig`` ファイルで設定された既定値を置き換えるために使われますが、ユーザーは設定ツール（例: ``idf.py menuconfig``）からこれらの値を変更できます。

.. toctree::
    :maxdepth: 2

    ESP-IDF プロジェクト構成ガイド <project-configuration-guide>
    構成ファイルと構造 <configuration_structure>
    コンポーネントの構成オプション定義 <component-configuration-guide>


.. note::

    Kconfig 言語または ESP-IDF 構成用ツール群である ``esp-idf-kconfig`` の詳細については、より低レイヤーで実装寄りの `esp-idf-kconfig ドキュメント <https://docs.espressif.com/projects/esp-idf-kconfig/en/latest/>`_ を参照してください。

.. note::

    構成オプションの完全な一覧については、 `構成オプションリファレンス（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/kconfig-reference.html#configuration-options-reference>`_ を参照し、左上でチップと ESP-IDF のバージョンの組み合わせを選択してください。
