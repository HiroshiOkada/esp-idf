再現可能ビルド
==============

:link_to_translation:`en:[English]`

はじめに
--------

ESP-IDF のビルドシステムは `再現可能ビルド <https://reproducible-builds.org/docs/definition/>`_ をサポートしています。

再現可能ビルドを有効にすると、ESP-IDF でビルドしたアプリケーションはビルド環境に依存しません。次の変数が変わっても、アプリケーションの ``.elf`` ファイルと ``.bin`` ファイルはまったく同じままです。

- プロジェクトが置かれているディレクトリ
- ESP-IDF が置かれているディレクトリ（``IDF_PATH``）
- ビルド時刻
- ツールチェーンのインストールパス

再現不可能なビルドの理由
------------------------

同じソースコードとツールのバージョンを使っても、アプリケーションがビルド環境に依存する理由はいくつかあります。

- C コードでは、``__FILE__`` プリプロセッサマクロがソースファイルのフルパスに展開されます。
- ``__DATE__`` と ``__TIME__`` プリプロセッサマクロはコンパイル日時に展開されます。
- コンパイラがオブジェクトファイルを生成するとき、デバッグ情報用のセクションを追加します。GDB などのデバッガが機械語の位置に対応するソースコードを見つけるのに役立ちます。これらのセクションには関連ソースファイルのパスが含まれ、絶対パスになり ESP-IDF やプロジェクトへのパスを含むことがあります。

入力の不安定な順序やビルドシステムの非決定性など、他にも理由があります。

ESP-IDF で再現可能ビルドを有効にする
------------------------------------

ESP-IDF では ``CONFIG_APP_REPRODUCIBLE_BUILD`` オプションで再現可能ビルドを有効にできます。

本オプションは既定で無効です。``menuconfig`` で有効にできます。

``sdkconfig.defaults`` にオプションを追加することもできます。``sdkconfig.defaults`` に追加する場合は ``sdkconfig`` ファイルを削除してから再度ビルドしてください。詳細は :ref:`custom-sdkconfig-defaults` を参照してください。

再現可能ビルドの実現方法
------------------------

ESP-IDF は次の手段で再現可能ビルドを実現します。

- ESP-IDF のソースコードでは、再現可能ビルドが有効なとき ``__DATE__`` と ``__TIME__`` マクロは使いません。アプリケーションのソースコードがこれらのマクロを使う場合、ビルドは再現可能になりません。
- ESP-IDF ビルドシステムは ``-fmacro-prefix-map`` と ``-fdebug-prefix-map`` フラグの組を渡し、ベースパスをプレースホルダに置き換えます。

    - ESP-IDF へのパスは ``/IDF`` に置換されます。
    - プロジェクトへのパスは ``/IDF_PROJECT`` に置換されます。
    - ビルドディレクトリへのパスは ``/IDF_BUILD`` に置換されます。
    - コンポーネントへのパスは ``/COMPONENT_NAME_DIR`` に置換されます（``NAME`` はコンポーネント名）。
    - ツールチェーンへのパスは ``/TOOLCHAIN`` に置換されます。

- ``CONFIG_APP_REPRODUCIBLE_BUILD`` が有効なとき、ビルド日時は :ref:`アプリケーションメタデータ構造 <app-image-format-application-description>` および :ref:`ブートローダーメタデータ構造 <image-format-bootloader-description>` に含まれません。
- ESP-IDF ビルドシステムは、ソースファイル一覧、コンポーネント一覧、その他のシーケンスを CMake に渡す前にソートし、環境に関係なく同じ出力が得られるようにします。リンカスクリプトジェネレータなどビルドシステムの他の部分もソートを行います。

.. _reproducible-builds-and-debugging:

再現可能ビルドとデバッグ
------------------------

再現可能ビルドが有効なとき、デバッグ情報セクションに含まれるファイル名は前節のとおり変更されます。このため、デバッガ（GDB）は指定されたコード位置のソースファイルを見つけられません。

この問題は GDB の ``set substitute-path`` コマンドで解決できます。例として、GDB 初期化スクリプトに次を追加すると、変更されたパスを元に戻せます。

.. code-block:: none

    set substitute-path /COMPONENT_FREERTOS_DIR /home/user/esp/esp-idf/components/freertos

ESP-IDF ビルドシステムはビルド中に、このような ``set substitute-path`` コマンド一覧を含むファイルを自動生成します。ファイル名は ``prefix_map`` で、プロジェクトの ``build/gdbinit`` ディレクトリにあります。

デバッグ開始に :ref:`idf.py gdb <jtag-debugging-with-idf-py>` を使うと、この追加の ``gdbinit`` ファイルが自動的に GDB に渡されます。手動または IDE から GDB を起動する場合は ``-x build/gdbinit/prefix_map`` 引数でこの追加 ``gdbinit`` スクリプトを GDB に渡してください。

依然として再現可能ビルドに影響する要因
--------------------------------------

ビルドしたアプリケーションは依然として次に依存します。

- ESP-IDF のバージョン
- ビルドツール（CMake、Ninja）とクロスコンパイラのバージョン

これらの要因がビルドに影響しないようにするには、 `IDF Docker イメージ（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-docker-image.html>`_ を使えます。
