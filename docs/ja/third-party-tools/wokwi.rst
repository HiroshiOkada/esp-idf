.. _wokwi:

Wokwi
#####

:link_to_translation:`en:[English]`

Wokwi とは
~~~~~~~~~~

`Wokwi <https://wokwi.com/esp32>`__ はオンラインの電子回路シミュレータです。ほとんどの Espressif チップとサポート対象パーツ・センサーをシミュレートできます。

Wokwi はブラウザベースのインターフェースと IDE 統合を提供し、数秒で次の IoT プロジェクトのコーディングを始められるシンプルで直感的な方法を示します。ESP-IDF プロジェクトをサポートし、Wi-Fi シミュレーション、仮想ロジックアナライザー、GDB による高度なデバッグ、自動テスト向けスクリーンショット取得を備えています。

主な機能
~~~~~~~~

Wokwi は組み込み開発向けに多くの機能を提供します。

- **Wi-Fi シミュレーション**: 物理ハードウェアなしで IoT プロジェクトをテストします。
- **仮想ロジックアナライザー**: デジタル信号とタイミングをデバッグします。
- **高度な GDB デバッグ**: ブレークポイントを設定し変数を検査します。
- ``idf.py`` **統合**: おなじみの ``idf.py`` インターフェースで Wokwi を制御します （:ref:`Set Up a Project with idf-wokwi <idf-wokwi-setup>` を参照）。
- **VS Code 統合**: VS Code から直接開発とシミュレーションができます。
- **CLion プラグイン**: `CLion <https://plugins.jetbrains.com/plugin/23826-wokwi-simulator>`__ でプロフェッショナルな開発ワークフロー。
- **スクリーンショット取得**: CI/CD 向けの自動ビジュアルテスト。
- **Custom Chips API**: メイン MCU に加えて独自の仮想チップを構築できます。

.. note::

   シミュレーション結果は実機と異なる場合があります。デプロイ前に必ず実際のハードウェアでプロジェクトをテストしてください。

インストール
~~~~~~~~~~~~

Wokwi は次の方法で使えます。

**ブラウザベース （オンライン）**
   `wokwi.com <https://wokwi.com/esp32>`__ にアクセスすると、ブラウザですぐにシミュレーションを開始できます。インストールは不要です。

``idf.py`` **経由で** ``idf-wokwi`` ** パッケージを使用**
   `idf-wokwi <https://pypi.org/project/idf-wokwi/>`__ パッケージをインストールすると、Wokwi の制御を ``idf.py`` に直接統合できます。

**VS Code 拡張機能**
   `Wokwi for VS Code extension <https://docs.wokwi.com/vscode/getting-started>`__ をインストールすると、開発環境にシミュレーションを直接統合できます。

**CLion プラグイン**
   CLion 向け `Wokwi Simulator plugin <https://plugins.jetbrains.com/plugin/23826-wokwi-simulator>`__ をインストールすると、プロフェッショナルな IDE 機能と組み込み開発ツールで Wokwi を使えます。

構成
~~~~~

**wokwi-cli でプロジェクトをセットアップ**

ローカル開発と CI/CD 統合では、``wokwi-cli`` を使って ESP-IDF プロジェクトを Wokwi シミュレーション用に構成できます。

``wokwi-cli`` のインストールは、`official Wokwi CLI installation guide <https://docs.wokwi.com/wokwi-ci/cli-installation>`__ を参照してください。

インストール後、ESP-IDF プロジェクトディレクトリで次のコマンドを実行します。

.. code-block:: bash

   wokwi-cli init

``wokwi-cli init`` コマンドはいくつかの質問を表示し、プロジェクトディレクトリに必要な構成ファイルを自動作成します。

Wokwi プロジェクトは主に次の 2 ファイルで構成されます。

- ``wokwi.toml``: ファームウェアパス、デバッグ用 ELF ファイル、シミュレーター設定を指定する構成ファイル。
- ``diagram.json``: ボード、接続コンポーネント、配線を記述する回路図ファイル。

構成ファイルの詳細は、`Wokwi project configuration guide <https://docs.wokwi.com/vscode/project-config>`__ を参照してください。

Wokwi がサポートするボード、言語、機能を理解するには、公式の `ESP32 Simulation guide <https://docs.wokwi.com/guides/esp32>`__ を読むことをおすすめします。

**``idf-wokwi`` でプロジェクトをセットアップ**

.. _idf-wokwi-setup:

``wokwi-cli`` と同様に、``idf-wokwi`` をローカル開発と CI/CD 統合に使えます。``idf-wokwi`` を使う利点は、ワークフローが ``idf.py`` 内に留まることに加え、Wokwi が ESP-IDF から情報を自動取得できることです。これにより ``wokwi.toml`` と ``diagram.json`` が存在する必要がなくなります。Wokwi がこれらのファイルを暗黙的に生成します。

**``wokwi-cli`` と ``idf-wokwi`` の選択**

.. list-table:: Wokwi 統合オプションの比較
   :header-rows: 1
   :widths: 25 38 37

   * - 機能
     - ``wokwi-cli``
     - ``idf-wokwi``
   * - **構成ファイル**
     - 必須 （``wokwi.toml`` と ``diagram.json``）
     - ESP-IDF から自動生成
   * - **ビルド統合**
     - 手動 （先にビルドしてからシミュレート）
     - ``idf.py`` 経由で自動
   * - **ESP-IDF バージョン**
     - 任意のバージョン
     - 6.0 以上のみ
   * - **用途**
     - 非 ESP-IDF プロジェクト、カスタムワークフロー
     - ESP-IDF 6.0 以降のプロジェクト、ネイティブワークフロー

前提条件
~~~~~~~~

``idf-wokwi`` を使う前に、次を満たしていることを確認してください。

- ESP-IDF 6.0 以上 （``idf.py`` モジュール拡張に必要）
- Wokwi API トークン （`Wokwi CI Dashboard <https://wokwi.com/dashboard/ci>`__ で API トークンを作成できます）

はじめに
~~~~~~~~

``idf-wokwi`` をインストールして構成します。

.. code-block:: bash

   # Install the package
   pip install idf-wokwi

   # Set your API token
   export WOKWI_CLI_TOKEN=your_token_here

   # Run simulation
   idf.py wokwi

.. important::

   ``idf.py`` へのモジュール拡張は、ESP-IDF バージョン 6.0 以上でのみサポートされます。

.. tip::

   ``idf.py wokwi`` はシミュレーション前に自動的にプロジェクトをビルドします。ファームウェアが既にある場合は ``idf.py wokwi --no-build`` でビルドをスキップできます。

利用可能な CLI オプション
~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table:: ``idf.py wokwi`` コマンドオプション
   :header-rows: 1
   :widths: 30 70

   * - オプション
     - 説明
   * - ``--diagram-file``
     - ``diagram.json`` へのパス （既定はプロジェクトルート）
   * - ``--timeout``
     - シミュレーションタイムアウト （ミリ秒）（タイムアウト時は終了コード 42）
   * - ``--expect-text``
     - シリアル出力にこのテキストが現れたら正常終了
   * - ``--fail-text``
     - シリアル出力にこのテキストが現れたらエラー終了
   * - ``--expect-regex``
     - シリアル出力の行がこの正規表現にマッチしたら正常終了
   * - ``--fail-regex``
     - シリアル出力の行がこの正規表現にマッチしたらエラー終了

出力例
~~~~~~

``idf.py wokwi`` を実行すると、おおよそ次のような出力になります。

.. code-block:: none

   $ idf.py wokwi
   Running Wokwi simulation...
   Firmware: build/your_project.bin
   ELF: build/your_project.elf
   Simulator ready at: https://wokwi.com/...
   Press Ctrl+C to stop...

   I (123) main: Hello, World!
   I (145) main: System initialized

トラブルシューティング
~~~~~~~~~~~~~~~~~~~~~~

- ``Module not found`` または ``No module named 'idf_wokwi'``

   ``idf-wokwi`` が ESP-IDF と同じ Python 環境にインストールされていることを確認してください。

   .. code-block:: bash

      pip show idf-wokwi
      xtensa-esp32-elf-gdb --version  # Verify ESP-IDF environment

- ``idf.py: error: no such option: wokwi``

   ESP-IDF のバージョンが 6.0 より前で、モジュール拡張をサポートしていません。ESP-IDF をアップグレードするか、代わりに ``wokwi-cli`` を使ってください。

- ``Invalid token`` または ``401 Unauthorized``

   ``WOKWI_CLI_TOKEN`` が正しく設定されていることを確認してください。

   .. code-block:: bash

      echo $WOKWI_CLI_TOKEN  # Should show your token, not empty

   必要なら `Wokwi CI Dashboard <https://wokwi.com/dashboard/ci>`__ で新しいトークンを取得してください。

CI/CD 統合
~~~~~~~~~~~~~~~~~~

CI/CD パイプラインでの自動テストでは、``idf-wokwi`` は GitHub Actions とシームレスに統合できます。

.. code-block:: yaml

   - name: Simulate with Wokwi
     run: |
       export WOKWI_CLI_TOKEN=${{ secrets.WOKWI_CLI_TOKEN }}
       idf.py wokwi --timeout 30000 --expect-text "Tests passed"

.. note::

   ``WOKWI_CLI_TOKEN`` は CI/CD プラットフォーム （GitHub Secrets など） のシークレットとして保存してください。リポジトリにトークンをコミットしないでください。

自動テストフレームワークについては、下記の :ref:`wokwi-pytest-embedded` セクションも参照してください。

追加ドキュメントは公式の `Wokwi ESP-IDF simulation extension usage <https://docs.wokwi.com/wokwi-ci/idf-wokwi-usage>`__ ページにあります。

IDE 統合
~~~~~~~~~~~~~~~

**VS Code**

VS Code で Wokwi を使うには:

1. `Wokwi for VS Code extension <https://marketplace.visualstudio.com/items?itemName=wokwi.wokwi-vscode>`__ をインストールします。
2. プロジェクトに ``wokwi.toml`` と ``diagram.json`` を作成します。
3. ``F1`` を押し ``Wokwi: Start Simulator`` を選んでシミュレーションを開始します。

**CLion**

CLion 向け `Wokwi Simulator plugin for CLion <https://plugins.jetbrains.com/plugin/23826-wokwi-simulator>`__ は次を提供します。

- CLion の組み込み開発ツールとの統合。
- プロフェッショナルなデバッグワークフロー。
- ESP-IDF プロジェクトのサポート。
- IDE からシームレスにシミュレーターへアクセス。

**Espressif IDE**

`Espressif IDE <https://developer.espressif.com/blog/how-to-use-wokwi-simulator-with-espressif-ide/>`__ バージョン 2.9.0 以降には Wokwi 統合が含まれます。

- IDE でアプリケーションをビルド。
- Wokwi シミュレーターへ直接フラッシュ。
- シミュレーターと通信しながら IDE コンソールでシリアルモニター出力を表示。

.. _wokwi-pytest-embedded:

pytest-embedded によるテスト
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Wokwi は `pytest-embedded-wokwi <https://pypi.org/project/pytest-embedded-wokwi/>`__ を通じて ESP-IDF のテストフレームワークと統合されます。これにより次が可能です。

- 自動ユニットテストと統合テスト。
- GitHub Actions との CI/CD パイプライン統合。
- ビジュアルテスト向けスクリーンショット検証。
- 物理ハードウェアなしのリグレッションテスト。

**基本的な使い方**

``wokwi-cli`` でコマンドラインから Wokwi シミュレーションを実行します。

.. code-block:: bash

   # Run simulation and expect specific text in output
   wokwi-cli --timeout 5000 --expect-text "Hello World"

   # Take a screenshot after 4.5 seconds
   wokwi-cli --screenshot-part esp --screenshot-time 4500 --screenshot-file screenshot.png

   # Save serial output to a file
   wokwi-cli --serial-log-file output.log --timeout 10000

CI/CD 設定済みの完全なプロジェクトテンプレートは、`ESP-IDF Project Template with CI and Wokwi <https://github.com/wokwi/wokwi-esp-test-template>`__ を参照してください。

**関連リソース**

- `pytest-embedded-wokwi Documentation <https://pypi.org/project/pytest-embedded-wokwi/>`__
- 英語版の `ESP-IDF Tests with Pytest Guide <https://docs.espressif.com/projects/esp-idf/en/stable/esp32/contribute/esp-idf-tests-with-pytest.html>`__
- `pytest-embedded 2.x Documentation <https://docs.espressif.com/projects/pytest-embedded>`__

高度な機能
~~~~~~~~~~~~~~~~~

**デバッグ**

Wokwi は高度なデバッグ向けに組み込み GDB サーバーサポートを提供します。

1. ``wokwi.toml`` に次を追加します。

   .. code-block:: toml

      [wokwi]
      version = 1
      firmware = 'build/your_app.bin'
      elf = 'build/your_app.elf'
      gdbServerPort = 3333

2. VS Code 起動構成 （``.vscode/launch.json``） を作成します。

   .. code-block:: json

      {
        "version": "0.2.0",
        "configurations": [
          {
            "name": "Wokwi GDB",
            "type": "cppdbg",
            "request": "launch",
            "program": "${workspaceFolder}/build/your_app.elf",
            "cwd": "${workspaceFolder}",
            "MIMode": "gdb",
            "miDebuggerPath": "xtensa-esp32-elf-gdb",
            "miDebuggerServerAddress": "localhost:3333"
          }
        ]
      }

3. ``F1`` → ``Wokwi: Start Simulator and Wait for Debugger`` でシミュレーターを起動します。
4. VS Code で ``F5`` を押してデバッガーをアタッチします。

詳細は `Wokwi debugging guide <https://docs.wokwi.com/guides/debugger>`__ を参照してください。

**Wi-Fi ネットワーク**

Wokwi は IoT プロジェクト向け Wi-Fi シミュレーションをサポートします。`ESP32 Wi-Fi networking guide <https://docs.wokwi.com/guides/esp32-wifi>`__ で次について説明しています。

- Wi-Fi ネットワークへの接続。
- MQTT、HTTP、HTTPS プロトコル。
- WebSocket 通信。
- 物理ハードウェアなしのネットワークテスト。

**CI/CD 統合**

GitHub Actions で Wokwi を使いテストを自動化します。

.. code-block:: yaml

   - name: Simulate & take screenshot
     run: |
       wokwi-cli \
         --screenshot-part "esp" \
         --screenshot-time 5000 \
         --screenshot-file "screenshot-${{ matrix.board }}.png" \
         "boards/${{ matrix.board }}"

   - name: Upload screenshot
     uses: actions/upload-artifact@v4
     with:
       name: screenshot-${{ matrix.board }}
       path: screenshot-${{ matrix.board }}.png

これにより自動ビジュアルリグレッションテストが可能になり、コミット間で一貫した動作を確保できます。

リソース
~~~~~~~~~

**動画**

- `DevCon24 - Flash Less, Do More: The Magic of Virtual Hardware <https://youtu.be/8PTYnNFK1pw>`__: 組み込み開発におけるシミュレーションの力を学べます

**ドキュメント**

- `Wokwi Documentation <https://docs.wokwi.com>`__: すべての Wokwi 機能の包括的リソース
- `ESP32 Simulation Guide <https://docs.wokwi.com/guides/esp32>`__: サポート対象ボード、言語、機能
- `ESP32 Wi-Fi Networking <https://docs.wokwi.com/guides/esp32-wifi>`__: IoT プロジェクト向け Wi-Fi シミュレーション
- `VS Code Integration <https://docs.wokwi.com/vscode/getting-started>`__: セットアップと構成ガイド
- `CLion Plugin <https://plugins.jetbrains.com/plugin/23826-wokwi-simulator>`__: CLion 統合の詳細
- `Wokwi Articles on Developer Portal <https://developer.espressif.com/tags/wokwi/>`__: チュートリアルとユースケースのコレクション

**ヘルプ**

- `Wokwi Community <https://discord.gg/wokwi>`__: Wokwi Discord サーバーに参加してコミュニティからヘルプを得られます
