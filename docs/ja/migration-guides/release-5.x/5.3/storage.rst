ストレージ
============

:link_to_translation:`en:[English]`

VFS
-----

UART 向けの VFS 操作関数の実装は、`vfs` コンポーネントから `esp_driver_uart` コンポーネントへ移動しました。

`esp_vfs_dev_uart_` プレフィックスの API はすべて非推奨になり、`uart_vfs.h` にある `uart_vfs_dev_` プレフィックスで始まる新しい API に置き換えられました。具体的には、
- ``esp_vfs_dev_uart_register`` は ``uart_vfs_dev_register`` に改名されました。
- ``esp_vfs_dev_uart_port_set_rx_line_endings`` は ``uart_vfs_dev_port_set_rx_line_endings`` に改名されました。
- ``esp_vfs_dev_uart_port_set_tx_line_endings`` は ``uart_vfs_dev_port_set_tx_line_endings`` に改名されました。
- ``esp_vfs_dev_uart_use_nonblocking`` は ``uart_vfs_dev_use_nonblocking`` に改名されました。
- ``esp_vfs_dev_uart_use_driver`` は ``uart_vfs_dev_use_driver`` に改名されました。

互換性のため、`vfs` コンポーネントは、引き続き `esp_driver_uart` を非公開依存関係として登録しています。つまり、既存プロジェクトの CMake ファイルを変更する必要はありません。
