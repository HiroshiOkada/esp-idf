.. _idf-docker-image:

*******************
IDF Docker イメージ
*******************

:link_to_translation:`en:[English]`

..
    When changing this page, please keep tools/docker/README.md in sync.

.. highlight:: bash

IDF Docker イメージ（``espressif/idf``）は、自動ビルドで特定バージョンの ESP-IDF を用いてアプリケーションとライブラリをビルドするためのものです。

イメージには次が含まれます。

- ``git``、``wget``、``curl``、``zip`` などの一般的なユーティリティ。
- Python 3.11 以降。
- 特定バージョンの ESP-IDF のコピー。バージョン情報は後述します。``IDF_PATH`` 環境変数が設定され、コンテナ内の ESP-IDF の場所を指します。
- 当該 ESP-IDF バージョンに必要なすべてのビルドツール：CMake、Ninja、クロスコンパイラツールチェーンなど。
- ESP-IDF が必要とするすべての Python パッケージが仮想環境にインストールされています。

イメージの ``ENTRYPOINT`` は ``PATH`` 環境変数を正しいツールバージョンを指すよう設定し、Python 仮想環境を有効化します。その結果、ESP-IDF ビルドシステムをすぐに利用できる環境になります。

追加のユーティリティが必要な場合は、カスタムイメージのベースとしても使用できます。

タグ
====

このイメージには複数のタグが維持されています。

- ``latest``: ESP-IDF の ``master`` ブランチを追跡
- ``vX.Y``: ESP-IDF リリース ``vX.Y`` に対応
- ``release-vX.Y``: ESP-IDF の ``release/vX.Y`` ブランチを追跡

.. note::

    本機能導入以前にリリースされた ESP-IDF バージョンには、対応する Docker イメージバージョンがありません。利用可能なタグの最新一覧は https://hub.docker.com/r/espressif/idf/tags で確認できます。

使用方法
========

Docker のセットアップ
~~~~~~~~~~~~~~~~~~~~~

ローカルで ``espressif/idf`` Docker イメージを使う前に、Docker がインストールされていることを確認してください。未インストールの場合は https://docs.docker.com/install/ の手順に従ってください。

CI 環境でイメージを使う場合は、ビルドプロセスで使用するイメージの指定方法について、利用する CI サービスのドキュメントを参照してください。

CMake でプロジェクトをビルド
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

プロジェクトディレクトリで次を実行します。

.. code-block:: bash

    docker run --rm -v $PWD:/project -w /project -u $UID -e HOME=/tmp espressif/idf idf.py build

上記コマンドの説明：

- ``docker run``: Docker イメージを実行します。``docker container run`` の短い形式です。
- ``--rm``: ビルド完了時にコンテナを削除します。
- ``-v $PWD:/project``: ホストのカレントディレクトリ（``$PWD``）をコンテナ内の ``/project`` にマウントします。
- ``-w /project``: ``/project`` をコマンドの作業ディレクトリにします。
- ``-u $UID``: コマンドをユーザーの UID で実行し、ファイルが root ではなくユーザーとして作成されるようにします。
- ``-e HOME=/tmp``: ``idf.py`` が ``~/.cache`` に作成する一時ファイル用にホームディレクトリを与えます。
- ``espressif/idf``: タグ ``latest`` の Docker イメージ ``espressif/idf`` を使用します。タグ未指定時 Docker は暗黙的に ``latest`` を付けます。
- ``idf.py build``: コンテナ内でこのコマンドを実行します。

.. note::

   マウントした ``/project`` に、Docker コンテナを実行するユーザー（``UID``）とは異なる所有者の git リポジトリが含まれる場合、``/project`` 内で実行する git コマンドが失敗し、``fatal: detected dubious ownership in repository at '/project'`` というエラーが表示されることがあります。これを解消するには、Docker コンテナ起動時に IDF_GIT_SAFE_DIR 環境変数で ``/project`` を安全なディレクトリとして指定します。例えば ``-e IDF_GIT_SAFE_DIR='/project'`` をパラメータに含めます。``:`` 区切りで複数ディレクトリも指定できます。この git セキュリティチェックを完全に無効にするには ``*`` を使用できます。

特定の Docker イメージタグでビルドするには ``espressif/idf:TAG`` のように指定します。例：

.. code-block:: bash

    docker run --rm -v $PWD:/project -w /project -u $UID -e HOME=/tmp espressif/idf:release-v4.4 idf.py build

利用可能なタグの最新一覧は https://hub.docker.com/r/espressif/idf/tags で確認できます。

イメージの対話的利用
~~~~~~~~~~~~~~~~~~~~~

ビルド問題のデバッグや自動ビルドスクリプトの試験のため、対話的にビルドすることもできます。``-i -t`` フラグでコンテナを起動します。

.. code-block:: bash

    docker run --rm -v $PWD:/project -w /project -u $UID -e HOME=/tmp -it espressif/idf

コンテナ内では通常どおり ``idf.py`` を使用します。

.. code-block:: bash

    idf.py menuconfig
    idf.py build

.. note::

    開発ボードと通信する ``idf.py flash`` や ``idf.py monitor`` などのコマンドは、シリアルポートをコンテナに渡さない限りコンテナ内では動作しません。Linux の Docker では `device option`_ で可能です。現時点では Docker for Windows（https://github.com/docker/for-win/issues/1018）や Docker for Mac（https://github.com/docker/for-mac/issues/900）ではできません。この制限は `remote serial ports`_ を使うことで回避できる場合があります。方法の例は次の `using remote serial port`_ セクションを参照してください。

.. note::

    Linux で ``--device`` や ``--privileged`` などでホストのシリアルポートデバイスをコンテナに追加し、``-u $UID`` で特定ユーザーとしてコンテナを起動する場合、そのユーザーがデバイスへの読み書き権限を持っていることを確認してください。``--group-add`` でコンテナユーザーをホスト上でデバイスに割り当てられたグループ ID に追加できます。例えばホストデバイスに ``dialout`` グループが割り当てられている場合、``--group-add $(getent group dialout | cut -d':' -f3)`` でコンテナユーザーをホストの ``dialout`` グループに追加できます。


.. _using remote serial port:

リモートシリアルポートの利用
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

`RFC2217`_ （Telnet）プロトコルでシリアルポートにリモート接続できます。詳細は ESP ツールプロジェクトの `remote serial ports`_ ドキュメントを参照してください。直接アクセスできない場合、Docker コンテナ内のシリアルポートにこの方法も使えます。以下は Docker コンテナ内からフラッシュコマンドを使う例です。

ホストで ``esp_rfc2217_server`` をインストールして起動します。

* Windows では ``pyinstaller`` で作成した単一実行ファイルの ZIP が `esptool releases`_ ページから他の ESP ツールと一緒にダウンロードできます。

.. code-block:: bash

    esp_rfc2217_server -v -p 4000 COM3

* Linux または macOS では ``esptool`` の一部として利用でき、ESP-IDF 環境にあるか ``pip`` でインストールできます。

.. code-block:: bash

    pip install esptool

起動は次のとおりです。

.. code-block:: bash

    esp_rfc2217_server -v -p 4000 /dev/ttyUSB0

ホストに接続したデバイスは、コンテナ内から次でフラッシュできます。

.. code-block:: bash

    docker run --rm -v <host_path>:/<container_path> -w /<container_path> espressif/idf idf.py --port 'rfc2217://host.docker.internal:4000?ign_set_control' flash

``<host_path>`` をホスト上のプロジェクトパスに、``<container_path>`` を ``-w`` でコンテナ内の作業ディレクトリに正しく設定してください。``host.docker.internal`` はホストへアクセスするための Docker 専用 DNS 名です。必要に応じてホスト IP に置き換えられます。


カスタムイメージのビルド
==========================

ESP-IDF リポジトリの Dockerfile には、イメージをカスタマイズするビルド引数が用意されています。

- ``IDF_CLONE_URL``: ESP-IDF をクローンするリポジトリ URL。ESP-IDF のフォークを使う場合はカスタム URL に設定できます。既定は ``https://github.com/espressif/esp-idf.git``。
- ``IDF_CLONE_BRANCH_OR_TAG``: ESP-IDF クローン時に使う git ブランチまたはタグ名。``git clone`` の ``--branch`` に渡されます。既定は ``master``。
- ``IDF_CHECKOUT_REF``: 空でない値にすると、クローン後に ``git checkout $IDF_CHECKOUT_REF`` が実行されます。特定コミットの SHA など、チェックアウトしたい参照に設定できます。
- ``IDF_CLONE_SHALLOW``: 空でない値にすると、``git clone`` 時に ``--depth=1 --shallow-submodules`` が使われます。深さは ``IDF_CLONE_SHALLOW_DEPTH`` で調整できます。シャロークローンはダウンロード量とイメージサイズを大きく減らしますが、「シャロー」リポジトリで別ブランチに切り替える場合は先に ``git fetch origin <branch>`` が必要です。
- ``IDF_CLONE_SHALLOW_DEPTH``: シャロークローンの depth 値。未設定時は ``--depth=1``。``IDF_CLONE_SHALLOW`` 使用時のみ有効。ブランチ用イメージをビルドし、そのブランチの最新タグを含める必要がある場合に使用します。必要な depth は当該ブランチで ``git describe`` を実行し、オフセットに 1 を足した値をこの引数に指定します。結果のイメージにはブランチ上の最新タグが含まれ、コンテナ内の ``git describe`` が期待どおり動作します。
- ``IDF_INSTALL_TARGETS``: ツールチェーンをインストールする ESP-IDF ターゲットのカンマ区切りリスト、または ``all`` で全ターゲット。特定ターゲットのみにするとダウンロード量とイメージサイズが減ります。既定は ``all``。
- ``IDF_GITHUB_ASSETS``: ``github.com`` からではなくミラーサーバーから ESP-IDF ツールをダウンロードするホスト名。ネットワークから ``github.com`` にアクセスできない場合に有用です。既定は空です。

これらの引数は ``--build-arg`` で渡します。例えば次のコマンドは ESP-IDF v4.4.1 のシャロークローンと ESP32-C3 向けツールのみの Docker イメージをビルドします。

.. code-block:: bash

    docker build -t idf-custom:v4.4.1-esp32c3 \
        --build-arg IDF_CLONE_BRANCH_OR_TAG=v4.4.1 \
        --build-arg IDF_CLONE_SHALLOW=1 \
        --build-arg IDF_INSTALL_TARGETS=esp32c3 \
        tools/docker

.. _remote serial ports: https://docs.espressif.com/projects/esptool/en/latest/remote-serial-ports.html
.. _RFC2217: http://www.ietf.org/rfc/rfc2217.txt
.. _esptool releases: https://github.com/espressif/esptool/releases
.. _device option: https://docs.docker.com/engine/reference/run/#runtime-privilege-and-linux-capabilities


関連ドキュメント
======================

- `Using Docker Container <https://docs.espressif.com/projects/vscode-esp-idf-extension/en/latest/additionalfeatures/docker-container.html>`_
