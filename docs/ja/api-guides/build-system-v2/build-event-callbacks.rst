.. _cmakev2-build-event-callbacks:

ビルドイベントコールバックの使い方
**********************************

:link_to_translation:`en:[English]`

コンポーネントは、ビルドの特定の時点でビルドシステムが呼び出すコールバックを登録できます。これは、内部のビルドターゲットやプロパティに頼らずに、リンク済みのアプリケーションへ独自の処理を行う v2 の方法です。たとえば、実行ファイルに対してツールを実行できます。

コールバックの登録
==================

コンポーネントは、``project_include.cmake`` で ``idf_component_register_build_event_callback`` を使ってコールバックを登録します。コールバックは、同じファイルで定義した CMake 関数でなければなりません。指定したイベントで、ビルドシステムはコールバックを呼び出し、関係する CMake ターゲットを第 1 引数として渡します。

.. code-block:: cmake
    :caption: project_include.cmake

    function(my_post_elf_hook target)
        add_custom_command(TARGET ${target} POST_BUILD
            COMMAND my_tool "$<TARGET_FILE:${target}>"
            COMMENT "Running my_tool on the executable")
    endfunction()

    idf_component_register_build_event_callback(EVENT POST_ELF CALLBACK my_post_elf_hook)

対応しているイベント
====================

``POST_ELF``
    実行ファイルのターゲットが作成されてリンクされたあと、バイナリ（``.bin`` ）イメージが生成される前に発生します。コールバックは実行ファイルのターゲット名を受け取ります。ELF に対する処理、たとえば ``add_custom_command(TARGET ... POST_BUILD ...)`` で実行ファイルへ ``POST_BUILD`` コマンドを付ける処理や、実行ファイルに依存するカスタムターゲットの追加に使います。

``POST_ELF`` は、現在対応している唯一のイベントです。必要になれば、今後イベントが追加されることがあります。

v1 では、この種のリンク後の処理に ``idf_build_add_post_elf_dependency`` を使っていました。v2 では使えません。:ref:`cmakev2-post-elf-unavailable` を参照してください。
