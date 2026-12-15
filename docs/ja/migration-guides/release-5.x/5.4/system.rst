システム
==========

:link_to_translation:`en:[English]`

ESP-Common
------------

``__VA_NARG__`` と、それに関連するマクロは、名前の衝突を避けるため改名されました。``ESP`` プレフィックスを付けた新しい名前を使ってください。たとえば ``ESP_VA_NARG`` です。

ログ
------

- `esp_log_buffer_hex` は非推奨です。代わりに `ESP_LOG_BUFFER_HEX` を使ってください。
- `esp_log_buffer_char` は非推奨です。代わりに `ESP_LOG_BUFFER_CHAR` を使ってください。
- ``CONFIG_LOG_COLORS`` の既定値は false になりました。色は、既定では IDF Monitor がホスト側で付けます。ほかのコンソールモニターのログ出力で色を有効にするには、プロジェクトの設定で ``CONFIG_LOG_COLORS`` を true にしてください。IDF Monitor の自動的な色付けを無効にするには、次のコマンドを実行してください。``idf.py monitor --disable-auto-color``。

ESP ROM
---------

- ターゲット固有のヘッダーファイルは、すべて `components/esp_rom/include/{target}/` から `/esp_rom/{target}/include/{target}/` へ移動し、`components/esp_rom/CMakeLists.txt` もそれに合わせて変更されました。``fatal error: esp32s3/rom/efuse.h: No such file or directory`` のようにヘッダーファイルが見つからないというエラーが出た場合は、インクルードの記述から先頭の相対パスを削除してみてください。現在および今後の開発で `components/esp_rom` にあるヘッダーファイルをインクルードするときは、チップ固有の相対フォルダパスを付けず、ヘッダーファイル名を直接使ってください。
- ターゲット固有の `rom/miniz.h` ファイルは、非推奨のためすべて削除されました。
