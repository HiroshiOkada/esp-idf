ストレージ
==============

:link_to_translation:`en:[English]`

FATFS
-----

FatFs API の直接呼び出し: 呼び出し側が管理するバッファ
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

可能な限り、VFS の FatFs API （``esp_vfs_fat_*`` ） を使ってください。これらの API は、バッファを自動で管理します。

アプリケーションが FatFs API を直接呼び出す場合は、``FATFS`` と ``FIL`` のセットアップを更新してください。

- ``CONFIG_FATFS_USE_DYN_BUFFERS`` が有効な場合 （既定）、FatFs は ``FATFS.win`` も ``FIL.buf`` も割り当てず、解放もしなくなりました。``NULL`` を渡すと、いまは ``FR_NOT_ENOUGH_CORE`` で失敗します。``fs.win`` と、``!FF_FS_TINY`` のときの ``file.buf`` に、少なくともボリュームのセクタサイズ （最大 ``FF_MAX_SS`` ） の、呼び出し側が管理するバッファを用意し、アンマウントまたはクローズのあとに解放してください。あるいは ``CONFIG_FATFS_USE_DYN_BUFFERS`` を無効にして、静的バッファを使ってください。
- ``CONFIG_FATFS_LFN_HEAP`` が有効な場合 （既定）、``FATFS`` に ``lfnwork`` ポインタが追加されます。呼び出しごとのヒープ割り当てを保つには、``FATFS`` をゼロ初期化してください （``FATFS fs = {0};`` ）。または、``FF_LFN_WORK_SIZE`` バイトのバッファを ``fs.lfnwork`` に代入してください。

.. code-block:: c

    FATFS fs = {0};
    #if FF_USE_DYN_BUFFER
    static BYTE win[FF_MAX_SS];
    fs.win = win;
    #endif

    FIL file = {0};
    #if !FF_FS_TINY && FF_USE_DYN_BUFFER
    static BYTE file_buf[FF_MAX_SS];
    file.buf = file_buf;
    #endif
