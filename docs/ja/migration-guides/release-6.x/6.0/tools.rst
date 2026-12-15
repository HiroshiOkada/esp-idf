ツール
==========

:link_to_translation:`en:[English]`

gdbgui のインストール
-------------------------

インストールスクリプトから ``--enable-gdbgui`` 引数のサポートが削除され、この方法では `gdbgui <https://www.gdbgui.com>`_ をインストールできなくなりました。このツールをセットアップするには、`gdbgui のインストールガイド <https://www.gdbgui.com/installation/>`_ にある ``pipx`` の方法を使ってください。

オペレーティングシステムと Python のバージョンによっては、`既知の問題の一覧 <https://github.com/cs01/gdbgui/issues>`_ を確認する必要があります。

たとえば、現時点ではどのオペレーティングシステムでも `Python 3.13 はサポートされていません <https://github.com/cs01/gdbgui/issues/494>`_。

Windows オペレーティングシステムは、gdbgui バージョン 0.14 以降ではサポートされていません。ほかの問題もあるため、依存関係の特定のバージョンとあわせて Python 3.10 が必要です。最後に動作が確認されている gdbgui と依存関係のバージョンは、次のコマンドでインストールできます。

.. code-block:: bash

    pipx install "gdbgui==0.13.2.0" "pygdbmi<=0.9.0.2" "python-socketio<5" "jinja2<3.1" "itsdangerous<2.1"

Linux または macOS では、Python 3.11 または 3.12 と、gdbgui バージョン 0.15.2.0 を使えます。

これらの推奨は、時間とともに変わることがあります。最新の問題の一覧は、`公式の課題トラッカー <https://github.com/cs01/gdbgui/issues>`_ を参照してください。

インストールで問題が起きた場合は、``idf.py gdbgui`` の代わりに ``idf.py gdb`` を使うか、Eclipse または VSCode でデバッグすることを推奨します。

``idf.py efuse*`` コマンドにはポートの指定が必要です
--------------------------------------------------------

eFuse 機能を持つコマンドはすべて、シリアルポートの指定が必要になりました。これらの操作は不可逆であるため、誤ったポートをうっかり使うことを防ぐための変更です。

すべての ``idf.py efuse*`` コマンドでは、``--port`` 引数 （または環境変数 ``ESPPORT``） でシリアルポートを指定する必要があります。ポートが指定されていない場合、コマンドはエラーメッセージを出して失敗します。

Python 3.9 の非推奨
-----------------------

Python 3.9 はサポートされなくなりました。必要な Python の最小バージョンは 3.10 です。Python のインストールをバージョン 3.10 以降へアップグレードしてください。あるいは、提供されている Docker イメージを使うこともできます。詳細は :ref:`idf-docker-image` を参照してください。

お使いのオペレーティングシステムで Python をアップグレードする手順は、公式の `Python のドキュメント <https://docs.python.org/3/using/index.html>`_ を参照してください。

Linux のユーザーには、サポートされている Python のバージョンを含む、より新しいディストリビューションへアップグレードすることを推奨します。

設定ファイルの構文の変更
----------------------------

ESP-IDF v6 は esp-idf-kconfig v3 を使います。これにより、設定 （``Kconfig``） ファイルにいくつかの変更が入ります。変更の完全な一覧は、`esp-idf-kconfig の v2.x から v3.x への移行ガイド <https://docs.espressif.com/projects/esp-idf-kconfig/en/latest/developer-guide/migration-guide.html>`_ を参照してください。

CMake のバージョンアップ
----------------------------

サポートされる CMake の最小バージョンは 3.22.1 に引き上げられました。この変更に伴うビルドの問題が起きた場合は、CMake 3.22 以降を含むオペレーティングシステムのバージョンへ更新することを推奨します。

オペレーティングシステムを更新できない場合は、次のコマンドで、推奨される CMake のバージョンをインストールできます。``./tools/idf_tools.py install cmake``。

この変更は、システムが提供する CMake と、カスタムの CMake を使う ESP-IDF のユーザーに影響します。

Unit-Test-App
-----------------

従来の unit-test-app は、どの ESP-IDF コンポーネントもテストの実行に使わなくなったため、ESP-IDF リポジトリの外へ移されました。現在は `ESP コンポーネントレジストリ <https://components.espressif.com/components/espressif/unit-test-app>`__ で入手でき、``idf.py create-project-from-example`` コマンドでテストアプリを作成できます。

.. code-block:: bash

    idf.py create-project-from-example espressif/unit-test-app:unit-test-app

Catch
---------

以前 tools/catch ディレクトリにあった、Catch2 ユニットテストライブラリのヘッダーのみのコピーは削除されました。プロジェクトで Catch2 を引き続き使うには、`ESP コンポーネントレジストリ <https://components.espressif.com/components/espressif/catch2>`__ で入手できる Catch2 3.x へ移行してください。Catch2 2.x から Catch2 3.x への移行例は、コミット 79a2c15477dc327550ff46a64ee0f8b4679cc417 を参照してください。

``idf.py size --legacy`` オプションの削除
---------------------------------------------

レガシー実装がサポートされなくなったため、``idf.py size`` の ``--legacy`` 引数は削除されました。環境変数 ``ESP_IDF_SIZE_LEGACY`` も、効果がなくなりました。レガシーオプションを引き続き使うには、ESP-IDF バージョン 5.5 以前を使ってください。ESP-IDF v6.0 以降では、``idf.py size --legacy`` を ``idf.py size`` に置き換えるだけで済みます。esp-idf-size のバージョンの問題が起きた場合は、正しいバージョンへ更新するため、インストールスクリプトを実行してください。

``idf.py size --format json`` から ``--format json2`` への変更
------------------------------------------------------------------

``--format json`` オプションは ``--format json2`` に置き換えられました。``json2`` 形式は、各メモリ領域について明示的な ``total``、``used``、``free`` フィールドを持ち、``parts`` セクションに詳細な内訳がある、より良い構造を提供します。移行するには、``idf.py size --format json`` を ``idf.py size --format json2`` に置き換えてください。

- **旧形式 （json）**: ``"dram_data": 9192, "iram_text": 43295`` のように、メモリ種別のフィールドを直接持つフラットな構造です。
- **新形式 （json2）**: メモリ領域を含む ``layout`` 配列を持つ階層構造です。

    .. code-block:: json

        {
            "version": "1.1",
            "layout": [
                {
                    "name": "DRAM",
                    "total": 180736,
                    "used": 11344,
                    "free": 169392,
                    "parts": {
                        ".data": {"size": 9192},
                        ".bss": {"size": 2152}
                    }
                }
            ]
        }
