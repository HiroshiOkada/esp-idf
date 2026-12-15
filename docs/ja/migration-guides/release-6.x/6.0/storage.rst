ストレージ
==============

:link_to_translation:`en:[English]`

破壊的変更
--------------

非推奨の関数 ``esp_vfs_fat_sdmmc_unmount`` は削除されました。代わりに ``esp_vfs_fat_sdcard_unmount`` を使ってください。

``esp_vfs_fat_register`` の関数プロトタイプは、関数 ``esp_vfs_fat_register_cfg`` に合わせて変更されました。``esp_vfs_fat_register_cfg`` は非推奨になりました。


VFS
-------

- ``vfs`` コンポーネントにあった、非推奨の UART-VFS 関数 （``esp_vfs_dev_uart_*``） は削除されました。代わりに、UART ドライバーの API ``uart_vfs_dev_*`` を使ってください。
- ``vfs`` コンポーネントにあった、非推奨の USB-Serial-JTAG-VFS 関数 （``esp_vfs_dev_usb_serial_jtag_*``） は削除されました。代わりに、USB-Serial-JTAG ドライバーの API ``usb_serial_jtag_vfs_*`` を使ってください。
- ``esp_vfs_register_fd_range`` はプライベートと見なされるようになり、シグネチャは新しい VFS API のスタイルに合わせて変更されました。この内部ヘルパーにまだ依存するプロジェクトは ``esp_private/socket.h`` をインクルードする必要があり、この API は予告なく変更されることがある点に注意してください。
- ``esp_vfs_fs_ops_t`` ではなく ``esp_vfs_t`` を操作するレガシー VFS API （``esp_vfs_register`` など） は非推奨であり、次のメジャーリリースで削除されます。新しい ``esp_vfs_fs_ops_t`` ベースの API へ切り替えてください。
- TERMIOS のサポートは、既定で無効になりました。アプリケーションが、UART の設定のために ``tcsetattr`` / ``tcgetattr`` のような POSIX の ``termios`` API を呼び出す場合は、menuconfig で ``CONFIG_VFS_SUPPORT_TERMIOS`` を再び有効にしてください。
- コンテキストのない VFS の関数ポインタは非推奨です。コンテキスト対応の ``*_p`` コールバックへ切り替え、``ESP_VFS_FLAG_CONTEXT_PTR`` を付けて VFS を登録し、ドライバーがインスタンスごとの状態を必要としない場合は、コンテキストポインタとして ``NULL`` を渡してください。この変更により API が単純になり、VFS の呼び出し経路での実行時オーバーヘッドが減ります。

``esp_vfs_console``
-----------------------

``esp_vfs_console`` コンポーネントは ``esp_stdio`` に名前が変更されました。このコンポーネントには公開関数がなかったため、通常はコードを更新する必要はありません。何らかの理由でこのコンポーネントへの依存を宣言していた場合は、その依存を削除できます。新しい ``esp_stdio`` は共通コンポーネントであり、既定ですべてのコンポーネントに追加されるためです。

FATFS
---------

- 動的バッファ （``CONFIG_FATFS_USE_DYN_BUFFERS``） は、複数のボリュームをマウントするときの静的メモリ使用量を抑えるため、既定で有効になりました。静的割り当てを使う場合は、menuconfig で無効にしてください。
- 長いファイル名のサポートでは、8.3 形式より長いファイル名をそのまま使えるよう、ヒープ上のバッファ （``CONFIG_FATFS_LFN_HEAP=y``） が既定になりました。ヒープを節約する必要がある場合は、menuconfig （``CONFIG_FATFS_LONG_FILENAMES``） で無効にできます。
