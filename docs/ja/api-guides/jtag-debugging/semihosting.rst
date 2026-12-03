セミホスティング機能
--------------------

:link_to_translation:`en:[English]`

セミホスティングは、ターゲット上で動くプログラムが、デバッガーが動いているホストマシンの入出力機能を使えるようにする仕組みです。ターゲット側にハードウェア固有の入出力を実装しなくても、組み込みアプリケーションのデバッグやテストに役立ちます。

OpenOCD は、標準の ARM セミホスティング仕様を超える Espressif ターゲット向けの拡張セミホスティングプロトコルを実装しています。これにより、組み込みアプリケーションがホストシステムとファイル操作、ディレクトリ管理、その他のシステムコールでやり取りできます。

.. warning::

    各セミホスティング呼び出しは、ソフトウェアブレークポイント命令を含む一連の処理として実装されています。セミホスティング呼び出しを含むビルドを、デバッガーを接続せずに実行すると、例外が発生します。

.. note::

    各セミホスティング呼び出しは、ホストが結果を返すまで CPU を停止するため、レイテンシに敏感なコードやリアルタイム向けのコードパスには適しません。


.. _jtag-debugging-semihosting-available-operations:

利用可能な操作
^^^^^^^^^^^^^^

ヘッダ :idf_file:`components/vfs/openocd_semihosting.h` には、利用可能なセミホスティング操作の一式が宣言されています。一般的なものは次のとおりです。

* **ファイル操作**：``open``、``close``、``read``、``write``、``lseek``、``fsync``、``link``、``unlink``
* **ディレクトリ操作**：``opendir``、``readdir``、``seekdir``、``telldir``、``closedir``、``mkdir``、``rmdir``
* **ファイル属性操作**：``rename``、``truncate``、``fstat``、``stat``、``utime``、``access``

また、ターゲットはデバッグ用フックを使い、OpenOCD が直接処理するイベントを起こせます。

* ``panic_reason``：デバッガーコンソールに詳細なパニック情報を直接通知します。

.. only:: CONFIG_IDF_TARGET_ARCH_RISCV

   * ``breakpoint_set``、``watchpoint_set``：ユーザー操作なしで、ターゲット側からブレークポイントとウォッチポイントを設定できます。


.. _jtag-debugging-semihosting-using-from-app:

アプリケーションからセミホスティングを使う
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

アプリケーションコードからセミホスティングを使ういちばん簡単な方法は、仮想ファイルシステム（VFS）ドライバー経由です。:cpp:func:`esp_vfs_semihost_register` を呼び出すと、ホストのディレクトリを通常の VFS パスとしてマウントでき、``fopen``、``read``、``write`` などの標準呼び出しが透過的に動作します。

.. code-block:: c

    #include "esp_vfs_semihost.h"

    esp_vfs_semihost_register("/host");
    FILE *f = fopen("/host/log.txt", "w");

全体の流れは、 `仮想ファイルシステムのコンポーネント API リファレンス（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/vfs.html>`_ と :example:`storage/semihost_vfs` の例を参照してください。

また `OpenOCD セミホスティングのテストアプリケーション <https://github.com/espressif/openocd-esp32/blob/master/testing/esp/test_apps/gen_ut_app/main/semihost_tests.c>`_ も参照してください。

.. _jtag-debugging-semihosting-configuration:

設定
^^^^

既定では、セミホスティングのファイル操作は、OpenOCD を起動したカレントディレクトリをベースディレクトリとして使います。別のベースディレクトリを指定するには、OpenOCD コマンドラインの先頭に ``-c 'set ESP_SEMIHOST_BASEDIR /path/to/semihost/root'`` を追加します。:ref:`jtag-debugging-tip-openocd-config-vars` を参照してください。

.. _jtag-debugging-semihosting-gdb-semihosting:

GDB のセミホスティング
^^^^^^^^^^^^^^^^^^^^^^

GDB にもセミホスティングの組み込みサポートがあり、OpenOCD の実装を補完します。GDB が OpenOCD にリモート接続され、別のマシンで動いているときに特に有用です。その場合、セミホスティングのファイル操作は OpenOCD のホストではなく GDB のホストを基準に解決されます。

セミホスティング要求を GDB に転送するには、GDB で ``mon arm semihosting_fileio enable`` と入力します。マルチコアターゲットでは、現在のコアにだけセミホスティングが有効になります。必要に応じてコアごとに ``mon <target name> arm semihosting_fileio enable`` を使います（``mon targets`` でターゲット一覧を表示できます）。

ファイル入出力を有効にすると、OpenOCD はセミホスティング呼び出しを傍受したあと、自分でシステム操作を処理しません。代わりに GDB へファイル I/O 要求パケットを送り、GDB が結果を返すまでターゲットを停止したままにします。この処理はターゲット上のコードからは完全に透過的です。
