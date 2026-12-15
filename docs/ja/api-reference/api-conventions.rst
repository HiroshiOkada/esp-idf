API 規約
========

:link_to_translation:`en:[English]`

.. highlight:: c

本ドキュメントでは、ESP-IDF アプリケーション・プログラミング・インタフェース （API） に共通する規約と前提について説明します。

ESP-IDF には次の種類のプログラミング・インタフェースがあります。

* ESP-IDF コンポーネントのパブリック・ヘッダーファイルで宣言される C 関数、構造体、列挙型、型定義、およびプリプロセッサ・マクロ。プログラミング・ガイドの API リファレンス各ページに、これらの関数・構造体・型の説明があります。
* ビルドシステムの関数、定義済み変数、オプション。これらは :ref:`ESP-IDF CMake ビルドシステム API <cmake_buildsystem_api>` に記載されています。
* :ref:`Kconfig オプション <configs-in-C-Cmake>` は、コードおよびビルドシステム （``CMakeLists.txt``） ファイルで使用できます。
* :doc:`ホストツール <../api-guides/tools/index>` とそのコマンドライン引数も ESP-IDF インタフェースの一部です。

ESP-IDF は複数のコンポーネントで構成され、各コンポーネントは ESP チップ向けに書かれたコード、またはサードパーティ・ライブラリ （サードパーティ・コンポーネント） を含みます。サードパーティ・コンポーネントによっては、ESP-IDF の他機能と統合しやすい、またはより単純なインタフェースを提供する「ESP-IDF 専用」ラッパーを含みます。別の場合は、サードパーティ・コンポーネントが基盤ライブラリの元の API をそのまま公開します。

以下の各節では、ESP-IDF API の側面とその使い方の一部を説明します。

エラー処理
----------

ほとんどの ESP-IDF API は、:cpp:type:`esp_err_t` 型で定義されたエラーコードを返します。エラー処理の考え方の詳細は :doc:`エラー処理 <../api-guides/error-handling>` を参照してください。ESP-IDF コンポーネントが返すエラーコードの一覧は :doc:`エラーコードリファレンス <error-codes>` にあります。

.. _api_reference_config_structures:

設定構造体
----------

.. important:: 設定構造体を正しく初期化することは、アプリケーションを将来の ESP-IDF バージョンと互換に保つうえで重要です。

ESP-IDF の多くの初期化・設定・インストール関数 （通常 ``..._init()``、``..._config()``、``..._install()`` という名前） は、引数として設定構造体へのポインタを取ります。例::

    const esp_timer_create_args_t my_timer_args = {
        .callback = &my_timer_callback,
        .arg = callback_arg,
        .name = "my_timer"
    };
    esp_timer_handle_t my_timer;
    esp_err_t err = esp_timer_create(&my_timer_args, &my_timer);

これらの関数は設定構造体へのポインタを保存しないため、構造体をスタック上に確保しても安全です。

アプリケーションは構造体のすべてのフィールドを初期化する必要があります。次は誤りです::

    esp_timer_create_args_t my_timer_args;
    my_timer_args.callback = &my_timer_callback;
    /* Incorrect! Fields .arg and .name are not initialized */
    esp_timer_create(&my_timer_args, &my_timer);

多くの ESP-IDF 例は、フィールドの一部を簡潔に設定し残りをゼロ初期化できる C99 の `designated initializers`_ で構造体を初期化しています::

    const esp_timer_create_args_t my_timer_args = {
        .callback = &my_timer_callback,
        /* Correct, fields .arg and .name are zero-initialized */
    };

C++ でも designated initializer 構文をサポートしますが、初期化子は宣言順である必要があります。C++ コードで ESP-IDF API を使う場合は、次のパターンを検討してください::

    /* Correct, fields .dispatch_method, .name and .skip_unhandled_events are zero-initialized */
    const esp_timer_create_args_t my_timer_args = {
        .callback = &my_timer_callback,
        .arg = &my_arg,
    };

    ///* Incorrect, .arg is declared after .callback in esp_timer_create_args_t */
    //const esp_timer_create_args_t my_timer_args = {
    //    .arg = &my_arg,
    //    .callback = &my_timer_callback,
    //};

designated initializer の詳細は :ref:`cplusplus_designated_initializers` を参照してください。現在の ESP-IDF の既定ではない、C++20 より前の C++ では designated initializer をサポートしません。C++20 より前の標準でコンパイルする必要がある場合は、GCC 拡張を使って次のパターンにできます::

    esp_timer_create_args_t my_timer_args = {};
    /* All the fields are zero-initialized */
    my_timer_args.callback = &my_timer_callback;

デフォルト初期化子
^^^^^^^^^^^^^^^^^^

一部の設定構造体について、ESP-IDF はフィールドのデフォルト値を設定するマクロを提供しています::

    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    /* HTTPD_DEFAULT_CONFIG expands to a designated initializer. Now all fields are set to the default values, and any field can still be modified: */
    config.server_port = 8081;
    httpd_handle_t server;
    esp_err_t err = httpd_start(&server, &config);

特定の設定構造体にデフォルト初期化マクロがある場合は、可能な限りそれを使うことを推奨します。

.. _api_reference_private_apis:

プライベート API
----------------

ESP-IDF 内の一部のヘッダーファイルには、アプリケーションではなく ESP-IDF ソースコード専用の API が含まれます。そのようなヘッダーファイルの名前やパスには、多くの場合 ``private`` または ``esp_private`` が含まれます。:doc:`hal <../api-guides/hardware-abstraction>` などのコンポーネントにはプライベート API のみが含まれます。

プライベート API は、マイナーまたはパッチ・リリースの間に非互換な形で削除または変更される場合があります。

.. _api_reference_example_components:

サンプル・プロジェクト内のコンポーネント
----------------------------------------

ESP-IDF のサンプルには、ESP-IDF API の使い方を示すさまざまなプロジェクトがあります。サンプル間のコード重複を減らすため、複数のサンプルで使われるコンポーネント内に共通ヘルパーが定義されています。これには :example:`common_components` ディレクトリ内のコンポーネントや、サンプル自身に置かれた一部のコンポーネントが含まれます。これらのコンポーネントは ESP-IDF API の一部とはみなされません。

カスタム・プロジェクトからこれらのコンポーネントを直接参照すること （ビルドシステム変数 ``EXTRA_COMPONENT_DIRS`` 経由）は推奨しません。ESP-IDF のバージョン間で大きく変わる可能性があるためです。ESP-IDF のサンプルを基に新規プロジェクトを始める場合は、プロジェクトと依存する共通コンポーネントの両方を ESP-IDF からコピーし、共通コンポーネントをプロジェクトの一部として扱ってください。共通コンポーネントはサンプル向けに書かれており、本番アプリケーションに必要なエラー処理をすべて含まない場合があります。利用前にコードを読み、ユースケースに適するか確認してください。

API の安定性
------------

ESP-IDF は :ref:`バージョニング方式 <versioning-scheme>` で説明されているとおり、`Semantic Versioning <https://semver.org/>`_ を使用します。

ESP-IDF のマイナーおよびバグ修正リリースは、以前のリリースとの互換性を保証します。以下では、互換性の側面と制限について説明します。

ソース・レベルの互換性
^^^^^^^^^^^^^^^^^^^^^^

ESP-IDF は、ESP-IDF コンポーネントのパブリック・ヘッダーファイルで宣言される C 関数、構造体、列挙型、型定義、プリプロセッサ・マクロについて、ソース・レベルの互換性を保証します。ソース・レベルの互換性とは、アプリケーションのソースを変更せずに新しい ESP-IDF で再コンパイルできることを意味します。

マイナー・バージョン間で許容され、ソース・レベルの互換性を壊さない変更は次のとおりです。

* 関数の非推奨化 （``deprecated`` 属性） およびヘッダーファイルの非推奨化 （プリプロセッサ ``#warning``）。非推奨は ESP-IDF リリースノートに記載されます。非推奨の代替である新しい関数やファイルを使うようソースを更新することが推奨されますが、必須ではありません。非推奨の関数とファイルは ESP-IDF のメジャー・バージョンで削除される場合があります。
* コンポーネントの名前変更、コンポーネント間でのソースおよびヘッダーファイルの移動 — ビルドシステムが正しいファイルを引き続き見つけられる場合。
* Kconfig オプションの名前変更。Kconfig システムの :ref:`後方互換性 <configuration-options-compatibility>` により、元の Kconfig オプション名をアプリケーションが ``sdkconfig`` ファイル、CMake ファイル、ソースコードで引き続き使えます。

バイナリ互換性がないこと
^^^^^^^^^^^^^^^^^^^^^^^^

ESP-IDF はリリース間のバイナリ互換性を保証しません。ある ESP-IDF バージョンでビルドしたプリコンパイル済みライブラリが、次のマイナーまたはバグ修正リリースでも同じように動作するとは限りません。ソース・レベルの互換性は保ちつつバイナリ互換性を保たない変更の例は次のとおりです。

* C 列挙メンバーの数値の変更。
* 構造体メンバーの追加やメンバー順の変更。互換性確保のヒントは :ref:`api_reference_config_structures` を参照してください。
* 同じシグネチャの ``extern`` 関数を ``static inline`` に置き換える、またはその逆。
* 互換性のある C 関数で関数風マクロを置き換える。

互換性のその他の例外
^^^^^^^^^^^^^^^^^^^^

ESP-IDF の新バージョンへの移行を容易にするよう努めていますが、マイナー・バージョン間で非互換に変わる部分もあります。以下のカテゴリに当てはまらない意図しない破壊的変更があれば、報告を歓迎します。

* :ref:`api_reference_private_apis`。
* :ref:`api_reference_example_components`。
* 「beta」「preview」「experimental」と明示されている機能。
* セキュリティ問題への対応、または不安全な既定動作を安全なものに置き換える変更。
* もともと動作しなかった機能。例えば、特定の関数や列挙値が使えなかった場合、修正の一環で名前変更または削除されることがあります。これには、動作しないチップ・ハードウェア機能に依存するソフトウェア機能も含まれます。
* 明示的に文書化されていない予期しない動作や未定義動作は、引数範囲の検証不足などの理由で修正・変更される場合があります。
* menuconfig における :ref:`Kconfig <project-configuration-guide>` オプションの位置。
* サンプル・プロジェクトの位置と名前。

.. _designated initializers: https://en.cppreference.com/w/c/language/struct_initialization
