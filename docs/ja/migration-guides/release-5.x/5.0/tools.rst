ツール
========

:link_to_translation:`en:[English]`

ESP-IDF モニター
------------------

ESP-IDF モニターは、ボーレートに関して次の変更を行います。

- ESP-IDF モニターは、115200 の代わりに、カスタムのコンソールボーレート （``CONFIG_ESP_CONSOLE_UART_BAUDRATE``） を既定で使うようになりました。
- menuconfig からカスタムのボーレートを設定することは、サポートされなくなりました。
- カスタムのボーレートは、コマンドラインから ``idf.py monitor -b <baud>`` コマンドで指定するか、環境変数を設定することで指定できます。
- ボーレートの引数は、グローバルなボーレート指定 ``idf.py -b <baud>`` と揃えるため、``-B`` から ``-b`` に改名されたことに注意してください。詳細は、``idf.py monitor --help`` を実行してください。

非推奨のコマンド
------------------

``idf.py`` のサブコマンドと ``cmake`` のターゲット名は、アンダースコア （``_``） の代わりにハイフン （``-``） を使うように統一されました。非推奨のサブコマンドまたはターゲット名を使うと、警告が出ます。新しいサブコマンドとターゲット名を使うように移行してください。変更点は次のとおりです。

.. list-table:: 非推奨のサブコマンドとターゲット名
   :widths: 50 50
   :header-rows: 1

   * - 旧名
     - 新名
   * - efuse_common_table
     - efuse-common-table
   * - efuse_custom_table
     - efuse-custom-table
   * - erase_flash
     - erase-flash
   * - partition_table
     - partition-table
   * - partition_table-flash
     - partition-table-flash
   * - post_debug
     - post-debug
   * - show_efuse_table
     - show-efuse-table
   * - erase_otadata
     - erase-otadata
   * - read_otadata
     - read-otadata

Esptool
---------

``CONFIG_ESPTOOLPY_FLASHSIZE_DETECT`` オプションは、``CONFIG_ESPTOOLPY_HEADER_FLASHSIZE_UPDATE`` に改名され、既定で無効になりました。ESP-IDF v5.0 へ移行した新規および既存のプロジェクトでは、``CONFIG_ESPTOOLPY_FLASHSIZE`` を設定する必要があります。ビルド時にフラッシュサイズが不明なために設定できない場合は、``CONFIG_ESPTOOLPY_HEADER_FLASHSIZE_UPDATE`` を有効にできます。ただし、一度有効にすると、ダイジェストを有効なまま保つため、フラッシュ書き込み中にフラッシュサイズでバイナリヘッダーを更新する際、イメージに SHA256 ダイジェストは付加されなくなります。

Windows 環境
--------------

Msys/Mingw ベースの Windows 環境のサポートは、ESP-IDF v4.0 で非推奨となり、v5.0 で完全に削除されました。互換性のある環境をセットアップするには、Windows Tools Installer （ESP-IDF v6.0 で非推奨） を使ってください。選択肢には、Windows コマンドライン、Power Shell、および Eclipse IDE ベースのグラフィカルユーザーインターフェースが含まれます。さらに、サポートされているプラグインを使って、VS Code ベースの環境をセットアップできます: https://github.com/espressif/vscode-esp-idf-extension
