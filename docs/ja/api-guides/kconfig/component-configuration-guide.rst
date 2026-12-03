.. _component-configuration-guide:

コンポーネント構成ガイド
========================

:link_to_translation:`en:[English]`

本ガイドでは、ESP-IDF のコンポーネント向けに構成オプションを定義する方法を説明します。次のトピックを扱います。

- コンポーネント向けの新しい構成オプションの定義方法
- Kconfig 言語の基本構文
- 後方互換性の確保方法
- Kconfig オプションに関する特定の警告の抑制方法

ESP-IDF における構成の仕組み
----------------------------

.. note::

    ESP-IDF における構成システムのより詳しい情報は :ref:`configuration-overview` を参照してください。


ESP-IDF は、プロジェクト、ビルドシステム、ESP-IDF フレームワーク本体、外部コンポーネントの設定方法を統一しています。この設定ツールは `Kconfig <https://docs.espressif.com/projects/esp-idf-kconfig/en/latest/kconfiglib/index.html>`_ と呼ばれます。

構成オプションは ``Kconfig`` ファイルで**定義**されます。ESP-IDF にはフレームワークのルートにトップレベルの ``Kconfig`` ファイルがあります。各コンポーネントは、そのコンポーネント固有の構成オプションおよびオプション間の関係を定義する独自の ``Kconfig`` ファイルを持てます。構成オプション間の関係は、異なるソースの複数の ``Kconfig`` ファイルにまたがることができます。言い換えると、``Component_A`` の構成オプションは ``Component_B`` の構成オプションに依存でき、``Component_B`` が別の開発者によって保守されていても構いません。

構成が保存されると（構成の編集についての詳細は :ref:`project-configuration-guide` などを参照）、``sdkconfig`` ファイルの**値**のほか、``sdkconfig.h``、``sdkconfig.cmake``、``sdkconfig.json`` の値も更新されます。

コンポーネント向けの新しい構成オプションの定義方法
--------------------------------------------------

.. note::

    コンポーネント向けに ``Kconfig`` 設定ファイルを書く予定があるが ``Kconfig language`` に慣れていない場合は、詳細ガイドがある `esp-idf-kconfig ドキュメント <https://docs.espressif.com/projects/esp-idf-kconfig/en/latest/index.html>`_ を参照することを推奨します。

コンポーネント向けに新しい構成オプションを定義するには、次が必要です。

1. コンポーネントのルートフォルダに ``Kconfig`` および／または ``Kconfig.projbuild`` を作成する。
2. ``Kconfig`` および／または ``Kconfig.projbuild`` ファイルで構成オプションを定義する。一般に ``menu-endmenu`` ブロックでラップするのがよい習慣です。最小例を以下に示します。Kconfig 言語の完全なドキュメントは `Kconfig ドキュメント <https://docs.espressif.com/projects/esp-idf-kconfig/en/latest/kconfiglib/language.html>`_ にあります。

コンポーネントがプロジェクトで使われると、``Kconfig`` および／または ``Kconfig.projbuild`` は自動的に検出され、``menuconfig`` ツールに表示されます。

.. note::

    **``Kconfig`` と ``Kconfig.projbuild`` ファイルの違い**:

    - ``Kconfig``: このファイルの構成オプションは ``menuconfig`` ツールの ``Component configuration`` の下に表示されます。
    - ``Kconfig.projbuild``: このファイルの構成オプションは ``menuconfig`` ツールのトップメニューに表示されます。

例:

.. code-block:: kconfig

    menu "Motors configuration"

        config SUBLIGHT_DRIVE_ENABLED
            bool "Enable sublight drive"
            default n
            depends on SPACE_SHIP
            help
                This option enables sublight on our spaceship.

    endmenu

.. note::

    **可視性と依存関係**:

    上の例では、``SUBLIGHT_DRIVE_ENABLED`` 構成オプションは ``SPACE_SHIP`` 構成オプションに依存しています。このオプションは別のコンポーネント由来の場合があります。``SPACE_SHIP`` オプションが設定されていない、または現在の構成で定義されていない（例: このオプションを含むコンポーネントがプロジェクトに含まれていない）場合、依存関係は満たされず、``SUBLIGHT_DRIVE_ENABLED`` オプションは ``menuconfig`` ツールに表示されません。

    可視性と依存関係の詳細は `Kconfig ドキュメント <https://docs.espressif.com/projects/esp-idf-kconfig/en/latest/kconfiglib/language.html>`_ を参照してください。


.. _configuration-options-compatibility:

後方互換性の確保方法
--------------------

一般に、コンポーネントの Kconfig オプションの名前を変更することは、関数の名前変更と同様に API の破壊的変更です。ESP-IDF には、構成オプションの名前変更時に後方互換性を維持できる仕組みがあります。この仕組みは、構成オプション名のペアを含む ``sdkconfig.rename`` ファイルに基づいています。ファイル構造は以下で説明します。

コンポーネントの構成オプションの名前を変更するときは、コンポーネントのルートフォルダに ``sdkconfig.rename`` ファイルを作成します。このファイルの各行には、次のいずれかのペアを 1 つ含める必要があります。

* 新しいオプションが古いオプションの直接の置き換えである場合は ``CONFIG_OLD_NAME CONFIG_NEW_NAME``。
* 新しいオプションが古いオプションの論理値の反転である場合は ``CONFIG_OLD_NAME !CONFIG_NEW_NAME``。

プロジェクト構成ツール（``idf.py menuconfig`` で起動）が自動的に検出し、ユーザーの ``sdkconfig`` に互換性ステートメントを生成します。

``sdkconfig.rename`` ファイルの詳細は、構成構造の :ref:`sdkconfig.rename <sdkconfig-rename-file>` セクションを参照してください。

後方互換性メカニズムの詳細な説明:
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. note::

    本ガイドのこの部分は、ESP-IDF における後方互換性メカニズムの動作をより詳しく説明することを目的としています。このメカニズムは自動で行われるため理解は必須ではありませんが、完全性のためにここで説明します。

ユーザーが古い構成オプションに何らかの値を設定している（例: ``sdkconfig`` または ``sdkconfig.defaults`` で古い構成名が使われている）が ``sdkconfig.rename`` ファイルが提供されていない場合、その値は**黙って無視**されます。この動作は Kconfig システムの既定であり、バグではありません。元のプロジェクト（Linux カーネルの構成）ではこの動作が望まれ、多くのプロジェクトでも今なお望まれています。

この動作は ESP-IDF では構成ツール（``idf.py menuconfig`` で起動）によって抑制されます。このツールは ``sdkconfig`` ファイル内の名前変更されたすべてのオプションについて互換性ステートメントを生成します。より詳しくは、次のアプローチで上述の状況を防ぎます。

1. 構成ツールは ESP-IDF フォルダ全体を検索して ``sdkconfig.rename`` ファイルを探します。プロジェクトターゲット（``<chip>``）がいずれかの ``sdkconfig.rename.<chip>`` ファイルの最後のサフィックスと一致する場合、そのファイルも次のステップで使用されます。

2. 関連するファイルをすべて集めた後、``sdkconfig`` ファイル（および存在する場合は ``sdkconfig.h/json/cmake`` ファイル）が後処理されます。名前変更されたすべてのオプションの互換性ステートメントのブロックが後処理中にファイルの末尾に追加されます。ブロックは ``# Deprecated options for backward compatibility`` で始まり ``# End of deprecated options`` で終わります。

.. _supressing-kconfig-messages:

Kconfig における情報／警告メッセージの抑制
------------------------------------------

状況によっては、構成レポート内の特定の情報または警告メッセージを抑制したい場合があります。``# ignore: <ignore-code>`` プラグマでこれを行えます。``<ignore-code>`` は構成レポート内のメッセージのレポート領域を指します（例: ``Multiple Symbol/Choice Definitions`` 領域用の ``multiple-definition`` 無視コード）。各無視コードには長形式と短形式があります。

.. note::

    レポート領域または構成レポートの詳細は、プロジェクト構成ガイドの :ref:`configuration-report` セクションを参照してください。

現在サポートされている無視コードは次のとおりです。

* ``multiple-definition``/``MD``: ``Multiple Symbol/Choice Definitions`` レポート領域で、特定の構成オプションのすべての出現についてメッセージを抑制します。定義の 1 つだけにプラグマを置けば十分です。

例:

.. code-block:: kconfig

    # Even though the LED_PIN option is defined multiple times, the info message about this will be suppressed
    config LED_PIN # ignore: multiple-definition
        int "Pin for LED"
        default 1

    # (...)

    config LED_PIN # here, the pragma is not needed (but it is allowed)
        int "Pin for LED"
        default 3
