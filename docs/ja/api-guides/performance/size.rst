バイナリサイズを最小化する
==========================

:link_to_translation:`en:[English]`

ESP-IDF のビルドシステムは、プロジェクトと ESP-IDF のすべてのソースファイルをコンパイルします。ただし、プログラムが実際に参照する関数と変数だけが、最終バイナリへリンクされます。ファームウェアバイナリの合計サイズを、使えるフラッシュパーティションのサイズに収めるなど、減らす必要がある場合があります。

ファームウェアバイナリの合計サイズを減らす最初の手順は、何がサイズを増やしているかを測定することです。

.. _idf.py-size:

静的なサイズを測定する
----------------------

ファームウェアのバイナリサイズとメモリ使用量の両方を最適化するには、プロジェクト内で静的に割り当てられた RAM（``data``、``bss``）、コード（``text``）、読み取り専用データ（``rodata``）を測定する必要があります。:ref:`idf.py` のサブコマンド ``size``、``size-components``、``size-files`` を使うと、静的に割り当てられた RAM の使用量を、詳細さの異なるレベルで調べられます。詳細は、英語版の `IDF Size <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-size.html>`__ ツールを参照してください。

.. _linker-map-file:

リンカマップファイル
--------------------

.. note::

    これは上級者向けの解析方法ですが、非常に役立つことがあります。先に :ref:`reducing-overall-size` へ進み、必要になったらここに戻っても構いません。

``idf.py size`` の解析ツールは、すべて GNU binutils の ``linker map file`` を解析して動作します。これは、リンカが最終的なファームウェアバイナリファイルを作成（つまりリンク）したときに行ったことすべての要約です。

リンカマップファイル自体はプレーンテキストなので、読んでリンカが正確に何をしたかを調べられます。ただし、非常に複雑で長く、10 万行を超えることもよくあります。

マップファイル自体は部分に分かれており、各部分に見出しがあります。部分は次のとおりです。

- ``Archive member included to satisfy reference by file (symbol)``

    - リンクに含まれた各オブジェクトファイルについて、リンカがそのオブジェクトファイルを含めたときに探していたシンボル（関数または変数）が分かります。
    - 特定のオブジェクトファイルが、なぜバイナリに含まれたのかを知りたいとき、この部分が手がかりになることがあります。ファイル末尾の ``Cross Reference Table`` と組み合わせて使えます。

    .. note::

        この一覧に出るオブジェクトファイルが、すべて最終バイナリに含まれるわけではありません。一部は、代わりに ``Discarded input sections`` の一覧に入ります。

- ``Allocating common symbols``

    - 一部のグローバル変数と、そのサイズの一覧です。コモンシンボルは ELF バイナリファイルで特別な意味を持ちますが、ESP-IDF はこれらをあまり使いません。

- ``Discarded input sections``

    - これらのセクションは、最終バイナリへリンクするオブジェクトファイルの一部としてリンカが読み込みましたが、ほかから参照されなかったため、最終バイナリから破棄されました。
    - ESP-IDF では、この一覧が非常に長くなることがあります。最終バイナリサイズを最小にするため、各関数と静的変数を一意のセクションへコンパイルしているためです。具体的には、ESP-IDF はコンパイラオプション ``-ffunction-sections -fdata-sections`` と、リンカオプション ``--gc-sections`` を使います。
    - この一覧に挙がった項目は、最終バイナリには **含まれません**。

- ``Memory Configuration``、``Linker script and memory map``

    - この 2 つの部分は対になっています。出力の一部は、リンカのコマンドラインとリンカスクリプトから直接来ます。どちらも :doc:`/api-guides/build-system` が提供します。リンカスクリプトの一部は、英語版の `リンカスクリプト生成 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/linker-script-generation.html>`__ 機能を使い、ESP-IDF プロジェクトから生成されます。

    - ``Linker script and memory map`` の部分の出力が進むと、最終バイナリへリンクされた各シンボル（関数または静的変数）が、そのアドレス（16 桁の 16 進数）、長さ（これも 16 進数）、リンク元のライブラリとオブジェクトファイル（コンポーネントとソースファイルの特定に使えます）とともに分かります。

    - 最終的な ``.bin`` ファイルの領域を使う出力セクションのあとに、``memory map`` には、デバッグだけに使う ELF ファイル内のセクションも含まれます。たとえば ELF セクション ``.debug_*`` などです。これらは最終バイナリサイズには寄与しません。これらのシンボルのアドレスは ``0x0000000000000000`` から始まり、非常に小さい数です。

- ``Cross Reference Table``

    - この表は、オブジェクトファイルの一覧が参照するシンボル（関数または静的変数）を示します。特定のものがなぜバイナリに含まれているのかを知りたいとき、何がそれを含めたかを特定するのに役立ちます。

    .. note::

        残念ながら、``Cross Reference Table`` には最終バイナリに入ったシンボルだけが含まれるわけではありません。破棄されたセクションのシンボルも含まれます。そのため、ここに表示されていることだけでは、最終バイナリに含まれたことにはなりません。別に確認する必要があります。


.. note::

    リンカマップファイルを生成するのは、ESP-IDF ではなく GNU binutils のリンカ ``ld`` です。リンカマップファイルの形式について、追加の情報をオンラインで見つけられます。この短い要約は、特に ESP-IDF ビルドシステムの観点で書いています。

.. _reducing-overall-size:

全体のサイズを減らす
--------------------

次の設定オプションは、ほぼすべての ESP-IDF プロジェクトで、最終バイナリサイズを減らします。

.. list::

    - ``CONFIG_COMPILER_OPTIMIZATION`` を ``Optimize for size (-Os)`` に設定します。場合によっては、``Optimize for performance (-O2)`` も、既定と比べてバイナリサイズを減らします。コードに C または C++ の未定義動作が含まれている場合、コンパイラの最適化レベルを上げると、それまでは起きなかった不具合が表面化することがあります。
    - ``CONFIG_COMPILER_LTO_LINKTIME`` を設定してリンク時最適化を有効にし、一部のコンポーネントではコンパイル時の LTO も有効にします（``CONFIG_COMPILER_LTO_COMPILETIME`` を設定するか、特定のコンポーネントへ ``-flto=auto`` コンパイルオプションを追加します）。サイズ優先の最適化と一緒に使うと、このオプションはバイナリサイズを減らせます。``idf.py size``、``idf.py size-components``、``idf.py size-files`` は、LTO を有効にしたビルドでも正確なサイズを報告します。LTO を有効にすることには、いくつかの欠点があります。

        - LTO を有効にすると、ビルド時間が長くなります。
        - LTO を有効にすると、タスクのスタック使用量が増えることがあります。翻訳単位をまたいだインライン化により、複数の小さなスタックフレームが、より少なくより大きなフレームに置き換わるため、呼び出し経路に沿ったスタックのピーク深さが増えることがあります。影響は通常は小さいですが、多くの LTO 最適化コンポーネントにまたがる深い呼び出し連鎖を持つアプリケーションでは、無視できないことがあります。LTO を有効にしたあと、タスクのスタックハイウォーターマーク（たとえば :cpp:func:`uxTaskGetStackHighWaterMark`）を確認し、必要なら影響を受けたタスクのスタックサイズを増やしてください。
        - 独自の `リンカフラグメント <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/linker-script-generation.html>`__ を持つコンポーネントでは、LTO を有効にしてはいけません。LTO は複数のオブジェクトファイルのコードを 1 つにまとめるため、リンカフラグメントが個々の関数と変数の配置を制御できなくなるためです。
        - LTO を有効にすると、コードのデバッグがより難しくなることがあります。
    - アプリの ``CONFIG_LOG_DEFAULT_LEVEL`` を下げて、コンパイルされるログ出力を減らします。``CONFIG_LOG_MAXIMUM_LEVEL`` を既定から変更している場合は、代わりにこの設定がバイナリサイズを決めます。コンパイルされるログを減らすと、バイナリ内の文字列の数が減り、ログ関数の呼び出しのコードサイズも減ります。
    - アプリケーションがログレベルの動的な変更を必要とせず、タグを使ってモジュールごとにログを制御する必要もない場合は、``CONFIG_LOG_DYNAMIC_LEVEL_CONTROL`` を無効にし、``CONFIG_LOG_TAG_LEVEL_IMPL`` を変更することを検討してください。既定のオプションと比べて、IRAM 使用量が約 260 バイト、DRAM 使用量が約 264 バイト、フラッシュ使用量が約 1 KB 減り、ログも速くなります。
    - ``CONFIG_COMPILER_OPTIMIZATION_ASSERTION_LEVEL`` を ``Silent`` に設定します。失敗する可能性のある各アサートについて、専用のアサーション文字列とソースファイル名をコンパイル結果へ含めなくなります。アサーションが失敗したメモリアドレスを見れば、コード内の失敗したアサートをまだ見つけられます。
    - ``CONFIG_COMPILER_OPTIMIZATION_ASSERTION_LEVEL`` とは別に、``CONFIG_HAL_DEFAULT_ASSERTION_LEVEL`` を設定すると、HAL コンポーネントのアサーションを無効にするか、サイレントにできます。ブートローダーでは、``CONFIG_HAL_DEFAULT_ASSERTION_LEVEL`` が完全なアサーションレベルに設定されていても、ESP-IDF は HAL のアサーションレベルをサイレントまで下げます。ブートローダーのサイズを減らすためです。
    - ``CONFIG_COMPILER_OPTIMIZATION_CHECK_LEVEL`` を ``Address only`` または ``Silent`` に設定します。ESP-IDF のエラーチェックマクロのエラーメッセージが取り除かれます。``Address only`` では、失敗したチェックはそのアドレスをまだ表示し、そのアドレスはチェックのファイルと行に対応します。``Silent`` では、ログ出力を読んで一部のエラー状態をデバッグすることが、より難しくなることがあります。
    :esp32: - バイナリを ESP32 の特定のリビジョンだけで動かす必要がある場合、``CONFIG_ESP32_REV_MIN`` をそれに合わせて上げると、バイナリサイズが減ることがあります。ESP32 の最小リビジョンを 3 にし、PSRAM を有効にすると、差は大きくなります。
    :esp32c3: - バイナリを ESP32-C3 の特定のリビジョンだけで動かす必要がある場合、``CONFIG_ESP32C3_REV_MIN`` をそれに合わせて上げると、バイナリサイズが減ることがあります。ESP32-C3 の最小リビジョンを 3 にして Wi-Fi を使う場合は特にそうです。一部の機能が ROM コードへ移されたためです。
    - ``CONFIG_COMPILER_CXX_EXCEPTIONS`` や ``CONFIG_COMPILER_CXX_RTTI`` を有効にしたり、``CONFIG_COMPILER_STACK_CHECK_MODE`` を ``Overall`` に設定したりしないでください。これらのオプションは既定ですべて無効ですが、バイナリサイズへの影響は大きいです。
    - ``CONFIG_ESP_ERR_TO_NAME_LOOKUP`` を無効にすると、エラーログなどでエラー値を分かりやすい名前へ変換する検索テーブル（英語版の `エラー処理 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/error-handling.html>`__ を参照）が取り除かれます。バイナリサイズはいくらか減りますが、エラー値は整数としてだけ表示されます。
    - ``CONFIG_ESP_SYSTEM_PANIC`` を ``Silent reboot`` に設定すると、バイナリサイズが少し減ります。ただし、これは UART 出力を使ってデバイスをデバッグする人がいない場合に **限って** 推奨します。
    :CONFIG_IDF_TARGET_ARCH_RISCV: - ``CONFIG_COMPILER_SAVE_RESTORE_LIBCALLS`` を設定すると、インラインのプロローグとエピローグをライブラリ呼び出しに置き換え、バイナリサイズが減ります。
    - アプリケーションバイナリが protocomm コンポーネントのセキュリティバージョンのうち 1 つだけを使う場合、ほかのバージョンのサポートを無効にして、コードサイズをいくらか節約できます。サポートは、それぞれ ``CONFIG_ESP_PROTOCOMM_SUPPORT_SECURITY_VERSION_0``、``CONFIG_ESP_PROTOCOMM_SUPPORT_SECURITY_VERSION_1``、または ``CONFIG_ESP_PROTOCOMM_SUPPORT_SECURITY_VERSION_2`` で無効にできます。
    :CONFIG_SOC_CPU_ZCMP_WORKAROUND: - ``CONFIG_COMPILER_ENABLE_RISCV_ZCMP`` を有効にすると、圧縮された関数プロローグとエピローグを使い、バイナリサイズが減ります。このオプションを有効にする前に、``CONFIG_COMPILER_ENABLE_RISCV_ZCMP`` の注記を注意深く読んでください。

.. note::

    ここに示した多くの設定項目に加えて、既定から変更するとバイナリサイズが増える設定オプションも多数あります。それらはここには書いてありません。増加が大きい場合は、通常、設定項目のヘルプテキストに書いてあります。

.. _size-targeted-optimizations:

対象を絞った最適化
^^^^^^^^^^^^^^^^^^

次のバイナリサイズの最適化は、特定のコンポーネントまたは関数に適用されます。

.. only:: SOC_WIFI_SUPPORTED

    Wi-Fi
    @@@@@

    - ``CONFIG_ESP_WIFI_ENABLE_WPA3_SAE`` を無効にすると、WPA3 のサポートが不要な場合に、Wi-Fi のバイナリサイズをいくらか節約できます。新しい Wi-Fi 機器の認定では、WPA3 が必須です。
    - ``CONFIG_ESP_WIFI_SOFTAP_SUPPORT`` を無効にすると、SoftAP のサポートが不要な場合に、Wi-Fi のバイナリサイズをいくらか節約できます。
    - ``CONFIG_ESP_WIFI_ENTERPRISE_SUPPORT`` を無効にすると、エンタープライズのサポートが不要な場合に、Wi-Fi のバイナリサイズをいくらか節約できます。
    - ``CONFIG_ESP_WIFI_ENABLE_SAE_H2E`` を無効にすると、WPA3-SAE の hash-to-element 認証方式が不要な場合に、Wi-Fi のバイナリサイズをいくらか節約できます。hash-to-element は、既定の認証方式である hunting-and-pecking より速く、より安全で、サイドチャネル攻撃の影響を受けません。

.. only:: esp32

    ADC
    @@@

    - ADC の較正機能 ``CONFIG_ADC_CALI_EFUSE_TP_ENABLE``、``CONFIG_ADC_CALI_EFUSE_VREF_ENABLE``、``CONFIG_ADC_CALI_LUT_ENABLE`` を無効にすると、ADC ドライバーを使う場合に、精度と引き換えにバイナリサイズを少し節約できます。

.. only:: SOC_BT_SUPPORTED

    Bluetooth NimBLE
    @@@@@@@@@@@@@@@@

    `NimBLE（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/nimble/index.html>`__ を使う場合、次の変更でバイナリサイズを減らせます。

    .. list::

        :esp32: - Bluetooth LE の接続が 1 つだけでよい場合は、``CONFIG_BTDM_CTRL_BLE_MAX_CONN`` を 1 に設定します。
        - Bluetooth LE の接続が 1 つだけでよい場合は、``CONFIG_BT_NIMBLE_MAX_CONNECTIONS`` を 1 に設定します。
        - これらのロールが不要なら、``CONFIG_BT_NIMBLE_ROLE_CENTRAL`` または ``CONFIG_BT_NIMBLE_ROLE_OBSERVER`` のどちらかを無効にします。
        - ``CONFIG_BT_NIMBLE_LOG_LEVEL`` を下げると、バイナリサイズを減らせます。上の :ref:`reducing-overall-size` で説明したように全体のログレベルを下げている場合、NimBLE のログレベルも下がります。

lwIP IPv6
@@@@@@@@@

- ``CONFIG_LWIP_IPV6`` を ``false`` に設定すると、IPv4 だけに対応する代わりに、lwIP TCP/IP スタックのサイズが減ります。

  .. note::

      IPv6 は、英語版の `ASIO ポート <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/protocols/asio.html>`__ のような一部のコンポーネントが必要とします。IPV6 を無効にすると、これらのコンポーネントは使えません。

lwIP IPv4
@@@@@@@@@

- IPv4 接続が不要な場合、``CONFIG_LWIP_IPV4`` を ``false`` に設定すると、IPv6 だけの TCP/IP スタックに対応する形で lwIP のサイズが減ります。

    .. note::

        IPv4 のサポートを無効にする前に、IPv6 だけのネットワーク環境はどこにでもあるわけではなく、ローカルネットワークでサポートされている必要があることに注意してください。たとえば、インターネットサービスプロバイダによるサポートや、制約のあるローカルネットワーク設定が必要です。

.. _picolibc-instead-of-newlib:

Newlib の代わりに Picolibc を使う
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

既定では、ESP-IDF は Picolibc の C ライブラリを使います。Newlib にも対応しており、``CONFIG_LIBC_NEWLIB`` で選べます。

Picolibc の C ライブラリは、より小さい ``printf`` ファミリの関数を提供し、アプリケーションによってはバイナリサイズを最大 30 KB 減らせます。

.. _newlib-nano-formatting:

Newlib の Nano フォーマット
@@@@@@@@@@@@@@@@@@@@@@@@@@@@

既定では、ESP-IDF は I/O 関数（``printf()``、``scanf()`` など）に Newlib の「full」フォーマットを使います。

.. only:: CONFIG_ESP_ROM_HAS_NEWLIB_NANO_FORMAT

    設定オプション ``CONFIG_LIBC_NEWLIB_NANO_FORMAT`` を有効にすると、Newlib は「Nano」フォーマットモードに切り替わります。コードサイズはより小さく、実装の大部分は {IDF_TARGET_NAME} の ROM にコンパイルされているため、バイナリに含める必要がまったくありません。

    バイナリサイズの正確な差は、ファームウェアが使う機能によりますが、典型的には 25 KB ～ 50 KB です。

.. only:: CONFIG_ESP_ROM_HAS_NEWLIB_NORMAL_FORMAT

    設定オプション ``CONFIG_LIBC_NEWLIB_NANO_FORMAT`` を無効にすると、Newlib は「full」フォーマットモードに切り替わります。{IDF_TARGET_NAME} の ROM に関数の full フォーマット版があるため、バイナリに含める必要がまったくなく、バイナリサイズは減ります。

「Nano」フォーマットを有効にすると、``printf()`` やほかの文字列整形関数を呼ぶ各関数のスタック使用量が減ります。:ref:`optimize-stack-sizes` を参照してください。

「Nano」フォーマットは、64 ビット整数や C99 のフォーマット機能に対応しません。制限の完全な一覧は、`Newlib のドキュメント`_ で ``--enable-newlib-nano-formatted-io`` を検索してください。


.. only:: esp32c2

    .. note::

        ``CONFIG_LIBC_NEWLIB_NANO_FORMAT`` は、{IDF_TARGET_NAME} では既定で有効です。


.. _Newlib のドキュメント: https://sourceware.org/newlib/docs.html

libstdc++
@@@@@@@@@

- ``CONFIG_COMPILER_CXX_GLIBCXX_CONSTEXPR_COLD_CONSTEXPR`` または ``CONFIG_COMPILER_CXX_GLIBCXX_CONSTEXPR_COLD`` を有効にして、アプリケーションのバイナリサイズへの影響を確認してください。

.. _minimizing_binary_mbedtls:

MbedTLS の機能
@@@@@@@@@@@@@@

**Component Config** > **mbedTLS** の下には、既定で有効な mbedTLS の機能が複数あります。不要なものを無効にすると、コードサイズを節約できます。

次のものが含まれます。

.. list::

    - ``CONFIG_MBEDTLS_HAVE_TIME``
    - ``CONFIG_MBEDTLS_ECDSA_DETERMINISTIC``
    - ``CONFIG_MBEDTLS_SHA512_C``
    - ``CONFIG_MBEDTLS_CLIENT_SSL_SESSION_TICKETS``
    - ``CONFIG_MBEDTLS_SERVER_SSL_SESSION_TICKETS``
    - ``CONFIG_MBEDTLS_SSL_CONTEXT_SERIALIZATION``
    - ``CONFIG_MBEDTLS_SSL_ALPN``
    - ``CONFIG_MBEDTLS_SSL_RENEGOTIATION``
    - ``CONFIG_MBEDTLS_CCM_C``
    - ``CONFIG_MBEDTLS_GCM_C``
    - ``CONFIG_MBEDTLS_ECP_C`` （別の方法として、このオプションは有効のままにし、サブメニューに並ぶ楕円曲線の一部を無効にします。）
    - ``CONFIG_MBEDTLS_ECP_NIST_OPTIM``
    - ``CONFIG_MBEDTLS_ECP_FIXED_POINT_OPTIM``
    - サーバーとクライアントの両方の機能が不要な場合は、``CONFIG_MBEDTLS_TLS_MODE`` を変更します。
    - ``TLS Key Exchange Methods`` サブメニューに並ぶ暗号スイートの一部（たとえば ``CONFIG_MBEDTLS_KEY_EXCHANGE_RSA``）を無効にすることを検討してください。
    - アプリケーションが :cpp:func:`mbedtls_strerror` の使用を通じて、すでに mbedTLS のエラー文字列を取り込んでいる場合は、``CONFIG_MBEDTLS_ERROR_STRINGS`` を無効にすることを検討してください。
    :esp32h2: - {IDF_TARGET_NAME} v1.2 以降では、ECDSA 署名処理のソフトウェア対策が不要なため、``CONFIG_MBEDTLS_HARDWARE_ECDSA_SIGN_MASKING_CM`` と ``CONFIG_MBEDTLS_HARDWARE_ECDSA_SIGN_CONSTANT_TIME_CM`` を無効にすることを検討してください。
    :SOC_AES_SUPPORT_DMA: - アプリケーションが、小さなデータ長の処理に対する性能最適化を含まない、または必要としない場合は、``CONFIG_MBEDTLS_AES_HW_SMALL_DATA_LEN_OPTIM`` を無効にすることを検討してください。たとえば、小さなデータセグメントに対する NVS の暗号化と復号、または TLS 通信です。

各オプションのヘルプテキストには、参照用の情報がもう少しあります。

.. important::

    これらの mbedTLS オプションを **すべて無効にすることは、強く推奨しません**。機能を理解しており、アプリケーションに不要であることが確かなオプションだけを無効にしてください。特に次の点に注意してください。

    - デバイスが接続する TLS サーバーを、引き続き使えることを確認してください。サーバーを第三者が管理している場合やクラウドサービスの場合は、将来の更新で 1 つが無効になってもよいように、ファームウェアが対応する暗号スイートのうち少なくとも 2 つに対応することを推奨します。
    - デバイスへ接続する TLS クライアントが、対応している、または推奨される暗号スイートで引き続き接続できることを確認してください。クライアントのオペレーティングシステムの将来のバージョンが、一部の機能のサポートを外すことがあるため、冗長性のために、対応する暗号スイートまたはアルゴリズムを複数有効にすることを推奨します。

    第三者のクライアントまたはサーバーに依存する場合は、対応する TLS 機能の将来の変更に関する告知に、常に注意してください。注意しないと、サポートが変わったときに {IDF_TARGET_NAME} デバイスへ到達できなくなることがあります。

.. only:: CONFIG_ESP_ROM_HAS_MBEDTLS_CRYPTO_LIB

    設定オプション ``CONFIG_MBEDTLS_USE_CRYPTO_ROM_IMPL`` を有効にすると、チップの ROM 内にある mbedTLS ライブラリの暗号アルゴリズムを使います。
    このオプションを使えるのは、選択したターゲットと最小チップリビジョンが、ROM の mbedTLS 暗号ライブラリに対応している場合だけです。

    設定オプション ``CONFIG_MBEDTLS_USE_CRYPTO_ROM_IMPL`` を無効にすると、ESP-IDF の mbedtls コンポーネントライブラリの暗号アルゴリズムを使います。バイナリサイズ（フラッシュのフットプリント）が増えます。

.. note::

    mbedTLS のコンパイル時設定の組み合わせが、ESP-IDF ですべてテストされているわけではありません。コンパイルに失敗する組み合わせや、期待どおりに動作しない組み合わせを見つけた場合は、`GitHub <https://github.com/espressif/esp-idf>`_ に詳細を報告してください。

VFS
@@@

ESP-IDF の英語版 `仮想ファイルシステム <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/storage/vfs.html>`__ 機能を使うと、複数のファイルシステムドライバーと、ファイルのように扱える周辺機能ドライバーへ、標準 I/O 関数（``open``、``read``、``write`` など）と C ライブラリ関数（``fopen``、``fread``、``fwrite`` など）でアクセスできます。アプリケーションがファイルシステムや、ファイルのように扱える周辺機能ドライバーの機能を使わない場合、この機能は全体または一部を無効にできます。VFS コンポーネントは、次の設定オプションを提供します。

* ``CONFIG_VFS_SUPPORT_TERMIOS`` — アプリケーションが ``termios`` ファミリの関数を使わない場合は、無効にできます。現在、これらの関数が実装されているのは UART VFS ドライバーだけです。ほとんどのアプリケーションは、このオプションを無効にできます。無効にすると、コードサイズが約 1.8 KB 減ります。
* ``CONFIG_VFS_SUPPORT_SELECT`` — アプリケーションがファイルディスクリプタに対して ``select`` 関数を使わない場合は、無効にできます。現在、``select`` のサポートを実装しているのは UART と eventfd の VFS ドライバーだけです。このオプションを無効にしても、ソケットのファイルディスクリプタに対しては ``select`` をまだ使えます。無効にすると、コードサイズが約 2.7 KB 減ります。
* ``CONFIG_VFS_SUPPORT_DIR`` — アプリケーションが ``readdir`` のようなディレクトリ関連の関数を使わない場合は、無効にできます（完全な一覧はこのオプションの説明を参照してください）。特定のファイルを開いて読み書きするだけで、ディレクトリの列挙や作成が不要なアプリケーションは、このオプションを無効にできます。使用中のファイルシステムドライバーにより、コードサイズが 0.5 KB 以上減ります。
* ``CONFIG_VFS_SUPPORT_IO`` — アプリケーションがファイルシステムや、ファイルのように扱える周辺機能ドライバーを使わない場合は、無効にできます。上に挙げた 3 つのオプションを含め、すべての VFS 機能が無効になります。このオプションを無効にすると、英語版の `コンソール <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/console.html>`__ は使えません。このオプションを無効にしても、アプリケーションはソケットのファイルディスクリプタに対する標準 I/O 関数をまだ使えます。既定の構成と比べて、このオプションを無効にするとコードサイズが約 9.4 KB 減ります。

.. only:: CONFIG_ESP_ROM_HAS_HAL_SYSTIMER or CONFIG_ESP_ROM_HAS_HAL_WDT

    HAL
    @@@

    .. list::

        :CONFIG_ESP_ROM_HAS_HAL_SYSTIMER: * ``CONFIG_HAL_SYSTIMER_USE_ROM_IMPL`` を有効にすると、ROM 実装の systimer HAL ドライバーをリンクし、IRAM 使用量とバイナリサイズを減らせます。
        :CONFIG_ESP_ROM_HAS_HAL_WDT: * ``CONFIG_HAL_WDT_USE_ROM_IMPL`` を有効にすると、ROM 実装のウォッチドッグ HAL ドライバーをリンクし、IRAM 使用量とバイナリサイズを減らせます。

    ヒープ
    @@@@@@

    .. list::

        * ``CONFIG_HEAP_PLACE_FUNCTION_INTO_FLASH`` を有効にすると、ヒープ機能の全体をフラッシュメモリに置き、IRAM 使用量とバイナリサイズを減らせます。
        :CONFIG_ESP_ROM_HAS_HEAP_TLSF: * ``CONFIG_HEAP_TLSF_USE_ROM_IMPL`` を有効にすると、ROM 実装の TLSF ライブラリをリンクし、IRAM 使用量とバイナリサイズを減らせます。


.. only:: SOC_USB_SERIAL_JTAG_SUPPORTED

    コンソール
    @@@@@@@@@@

    USB-Serial-JTAG に対応するターゲットでは、USB-Serial-JTAG と UART の両方のコンソール出力が、既定で有効です。コンソールが 1 つだけでよい場合は、次の手順でバイナリサイズと RAM 使用量を減らせます。

    1. ``CONFIG_ESP_CONSOLE_SECONDARY`` を ``CONFIG_ESP_CONSOLE_SECONDARY_NONE`` に設定し、セカンダリコンソールを無効にします。
    2. ``CONFIG_ESP_CONSOLE_UART`` を、次のいずれか使うように設定します。

        * ``UART`` は、バイナリサイズを約 2.5 KB 減らします。
        * ``USB-Serial-JTAG`` は、バイナリサイズを約 10 KB、DRAM 使用量を約 1.5 KB 減らします。

    これらのサイズ削減は、UART または USB-Serial-JTAG のドライバーコードがアプリに取り込まれていないことを前提にしています。これらのドライバーがほかの目的ですでに使われている場合、節約量はより小さくなります。


ブートローダーのサイズ
----------------------

この文書が扱うのは ESP-IDF アプリのバイナリサイズだけであり、ESP-IDF の英語版 `第 2 ステージブートローダー <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/startup.html#second-stage-bootloader>`__ は扱いません。

ESP-IDF ブートローダーのバイナリサイズについては、:ref:`bootloader-size` を参照してください。

IRAM のバイナリサイズ
---------------------

バイナリの IRAM セクションが大きすぎる場合は、IRAM メモリの使用量を減らすことで解決できます。:ref:`optimize-iram-usage` を参照してください。
