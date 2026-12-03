.. _configuration-structure:

構成ファイルの構造と関係
========================

:link_to_translation:`en:[English]`

.. note::

    本記事は主に構成ファイルの構造に焦点を当てます。プロジェクト構成の詳細は :ref:`プロジェクト構成ガイド <project-configuration-guide>` を参照してください。コンポーネント構成については :ref:`コンポーネント構成ガイド <component-configuration-guide>` を参照してください。

ESP-IDF はプロジェクト構成に `Kconfig 言語 <https://docs.espressif.com/projects/esp-idf-kconfig/en/latest/kconfiglib/language.html>`_ を使用します。構成は構成オプション（例: ``CONFIG_IDF_TARGET``）とその値（例: ``esp32``）で構成されます。各構成オプションは ``sdkconfig`` などのファイルに書き出されるとき ``CONFIG_`` プレフィックスを付けられ、他の変数（例: 環境変数）と区別されます。

ESP-IDF の文脈では、構成は次のような複数のファイルで構成されます。特に重要なものは次のとおりです。

- ``Kconfig`` および ``Kconfig.projbuild`` ファイル。構成オプションとその関係、および（存在する場合）既定値を定義します。
- ``sdkconfig`` ファイル。構成オプションに現在使われている値を含みます。
- ``sdkconfig.defaults`` ファイル。構成オプションのユーザー定義既定値を含みます。
- ``sdkconfig.rename`` ファイル。後方互換性のための構成名の ``OLD_NAME NEW_NAME`` ペアを含みます。主にコンポーネントまたは ESP-IDF 開発者が使用します。

構成ファイルは 2 つのグループに分けられます。構成オプションを主に**定義**するファイルと、これらのオプションの**値**を含むファイルです。第 1 グループには ``Kconfig``、``Kconfig.projbuild``、``sdkconfig.rename`` ファイルが含まれ、第 2 グループには ``sdkconfig``、``sdkconfig.defaults``、``sdkconfig.h``、``sdkconfig.cmake`` ファイルが含まれます。以下の各セクションですべてのファイルを説明します。

ESP-IDF の構成システムの詳細は :ref:`構成の概要 <configuration-overview>` を参照してください。

.. _kconfig-files:

``Kconfig`` および ``Kconfig.projbuild`` ファイル
-------------------------------------------------

``Kconfig.*`` ファイルには、構成オプションとそのプロパティおよび関係が格納されます。構成オプションの既定値を含む場合もあります。各プロジェクトは、そのプロジェクトの構成オプションを定義する独自の ``Kconfig`` および／または ``Kconfig.projbuild`` ファイルを持てます。

``Kconfig`` と ``Kconfig.projbuild`` ファイルの唯一の違いは、内容が構成インターフェース（menuconfig）のどこに表示されるかです。

- ``Kconfig``: このファイルの内容は構成インターフェースの ``Component config`` ウィンドウに表示されます。
- ``Kconfig.projbuild``: このファイルの内容は構成インターフェースのルートウィンドウに表示されます。

``Kconfig`` ファイルの例:

.. code-block:: kconfig

    mainmenu "Motors configuration"

        config SUBLIGHT_DRIVE_ENABLED
            bool "Enable sublight drive"
            default y
            help
                This option enables sublight on our spaceship.

Kconfig 言語の詳細は `Kconfig ドキュメント <https://docs.espressif.com/projects/esp-idf-kconfig/en/latest/kconfiglib/language.html>`_ を参照してください。

.. _sdkconfig-file:

sdkconfig および sdkconfig.old
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

``sdkconfig`` ファイルには、構成オプションに**現在割り当てられている値**が格納されます。自動生成され、手動編集すべきではありません。構成オプション同士に関係（依存関係と逆依存関係）があり、手動編集で壊れる可能性があるためです。``sdkconfig`` ファイルにはユーザー設定値と既定値の両方を含み、利用可能な構成オプションの完全な一覧と現在の値を提供します。

各行は次のいずれかのパターンに従います。

- ``CONFIG_NAME=<value>``: 構成名とその値。
- ``# CONFIG_NAME is not set``: ブール構成 ``CONFIG_NAME`` が可視だが ``n`` に設定されている。非ブール構成では代わりに ``CONFIG_NAME=""`` が存在する。
- その他の ``#`` 形式のコメントと空行。

``sdkconfig.old`` ファイルは以前の構成のバックアップです。``sdkconfig`` ファイルが生成されるたびに生成されます。

.. note::

    プロジェクトには ``sdkconfig.h``、``sdkconfig.cmake``、``sdkconfig.json`` など他の sdkconfig.* ファイルもあります。これらは上記の ``sdkconfig`` ファイルと同じ内容ですが形式が異なります。それぞれのツール（C/C++ コード、CMake）で使用されます。詳細は :ref:`configs-in-C-Cmake` を参照してください。

.. _sdkconfig-rename-file:

sdkconfig.rename および sdkconfig.rename.<chip>
-----------------------------------------------

``sdkconfig.rename`` ファイルは、ビルドシステムが後方互換性を確保するために使用します。コンポーネントまたは ESP-IDF 開発者が作成・保守し、アプリケーション開発者が編集する必要はありません。

``sdkconfig.rename`` ファイルの構造は次のとおりです。

* ``#`` で始まる行と空行は無視されます。
* それ以外のすべての行は次のいずれかの形式に従う必要があります。
    * ``CONFIG_DEPRECATED_NAME CONFIG_NEW_NAME``。``CONFIG_DEPRECATED_NAME`` は新しい ESP-IDF バージョンで ``CONFIG_NEW_NAME`` に名前変更された古い構成名です。
    * ``CONFIG_DEPRECATED_NAME !CONFIG_NEW_INVERTED_NAME``。``CONFIG_NEW_INVERTED_NAME`` は新しい ESP-IDF バージョンで ``CONFIG_DEPRECATED_NAME`` の論理値のブール反転として導入されました。

同じ非推奨オプション名に対するマッピングが複数ある（同じ非推奨名が複数回名前変更された）場合、最後の出現が使われます。構成システムは、構成レポートの詳細度が ``verbose`` に設定されている場合（例: ``KCONFIG_REPORT_VERBOSITY`` 環境変数経由）のみこれを報告します。

このファイルの主な用途は、新しい ESP-IDF バージョンで構成名が変更されたときの後方互換性の確保です。

例:

``sdkconfig.rename``:

.. code-block:: kconfig

    # old name            new name
    CONFIG_WARP_DRIVE     CONFIG_HYPERDRIVE
    CONFIG_ENABLE_WARP_DRIVE !CONFIG_DISABLE_HYPERDRIVE

``sdkconfig``:

.. code-block:: kconfig

    (...)
    CONFIG_HYPERDRIVE=y
    CONFIG_DISABLE_HYPERDRIVE=n
    (...)
    # Deprecated options for backward compatibility
    CONFIG_WARP_DRIVE=y
    CONFIG_ENABLE_WARP_DRIVE=y
    # End of deprecated options

.. _sdkconfig-defaults-file:

sdkconfig.defaults および sdkconfig.defaults.<chip>
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Kconfig 言語は構成の既定値を設定する方法を提供します。``Kconfig`` ファイル内の ``default`` オプションです。ただし、入力 ``Kconfig`` ファイルが別プロジェクトにありバージョン管理下にある、または直接編集するのが不便な理由がある場合、``sdkconfig.defaults`` ファイルを使えます。ファイル構造は ``sdkconfig`` ファイルと同じです。各行に完全な構成名（``CONFIG_`` プレフィックスを含む）とその値があります。この値は ``default`` オプションによる Kconfig ファイルの既定値より優先します。

特定のターゲットだけ既定値を上書きすることも可能です。その場合、``<chip>`` がターゲット名（例: ``esp32s2``）である ``sdkconfig.defaults.<chip>`` ファイルを作成できます。この場合、``sdkconfig.defaults`` ファイルも作成することが必須です。さもないと ``sdkconfig.defaults.<chip>`` ファイルは無視されます。ただし ``sdkconfig.defaults`` ファイルは空でも構いません。

``sdkconfig.defaults`` ファイルの生成方法:

1. プロジェクトフォルダに ``cd`` する。
2. ``idf.py menuconfig`` で必要な構成をすべて行う。
3. ``idf.py save-defconfig`` を実行する。既定値と異なるすべての値で ``sdkconfig.defaults`` ファイルが生成されます。

.. note::

    ``sdkconfig`` ファイルのユーザー設定値は ``sdkconfig.defaults`` ファイルより優先します。つまり、ユーザーが ``sdkconfig.defaults`` にも設定されている構成オプションの値を変更した場合、``sdkconfig.defaults`` の値は無視されます。

    ``sdkconfig.defaults``

    .. code-block:: kconfig

        CONFIG_SUBLIGHT_SPEED=42

    ``sdkconfig``

    .. code-block:: kconfig

        # user changed the value (e.g., in menuconfig) -> value from sdkconfig.defaults will be ignored
        CONFIG_SUBLIGHT_SPEED=10

カスタムファイル名の設定や、既定値を持つ複数ファイルが存在する場合の処理順序については、ビルドシステムのドキュメントの :ref:`カスタム Sdkconfig 既定値 <custom-sdkconfig-defaults>` セクションを参照してください。

例:

``Kconfig``:

.. code-block:: kconfig

    (...)
    config SUBLIGHT_SPEED
        int "Sublight speed"
        default 10
    (...)

``sdkconfig.defaults``:

.. code-block:: text

    CONFIG_SUBLIGHT_SPEED=42

``idf.py menuconfig`` などのコマンドを実行すると、``SUBLIGHT_SPEED`` は 42 に設定されます。GUI で値を変更すると、GUI の値が使われ ``sdkconfig`` ファイルに保存されます。

sdkconfig.ci
^^^^^^^^^^^^

一部の IDF サンプルには ``sdkconfig.ci`` ファイルが含まれます。これは継続的インテグレーション（CI）テストフレームワークの一部であり、通常のビルド処理では無視されます。
