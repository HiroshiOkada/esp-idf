セキュリティ概要
================

{IDF_TARGET_CIPHER_SCHEME:default="RSA", esp32h2="RSA or ECDSA", esp32p4="RSA or ECDSA", esp32c5="RSA or ECDSA", esp32c61="ECDSA", esp32h21="RSA or ECDSA"}

{IDF_TARGET_SIG_PERI:default="RSA_DS", esp32h2="RSA_DS or ECDSA_DS", esp32p4="RSA_DS or ECDSA_DS", esp32c5="RSA_DS or ECDSA_DS", esp32c61="ECDSA_DS"}

:link_to_translation:`en:[English]`

本ガイドでは、各種 Espressif ソリューションで利用できるセキュリティ機能の全体像を説明します。Espressif プラットフォームと ESP-IDF ソフトウェアスタックを使った製品設計では、**セキュリティ** の観点から本ガイドを参照することを強く推奨します。

.. note::

    本ガイドでよく使うコマンドは ``idf.py secure-<command>`` 形式であり、対応する ``espsecure <command>`` のラッパーです。``idf.py`` ベースのコマンドはより使いやすい一方、``espsecure`` ベースのコマンドが持つ一部の高度な機能は使えない場合があります。

.. only:: TARGET_SUPPORT_QEMU

   .. important::

      :doc:`../api-guides/tools/qemu` 上で、{IDF_TARGET_NAME} ターゲット SoC のセキュリティ機能を仮想的に試すことができます。セキュリティのワークフローが確立したら、実機に進んでください。

目標
----

セキュリティの高レベルな目標は次のとおりです。

#. 信頼できないコードの実行を防ぐ
#. オフチップのフラッシュメモリに保存されたコードの同一性と完全性を保護する
#. デバイス ID を保護する
#. 機密データの安全な保存
#. デバイスからの認証付きかつ暗号化された通信

プラットフォームセキュリティ
----------------------------

.. _secure_boot-guide:

セキュアブート
~~~~~~~~~~~~~~

セキュアブート機能により、認証済みのソフトウェアだけがデバイス上で実行されます。セキュアブートのプロセスは、:doc:`../api-guides/startup` に関わるすべての **可変** ソフトウェアエンティティを検証することで信頼の連鎖を形成します。署名検証は起動時と OTA 更新の両方で行われます。

この機能の詳細は :doc:`secure-boot-v2` を参照してください。

.. only:: esp32

    ECO3 より前の ESP32 については :doc:`secure-boot-v1` を参照してください。

.. important::

    すべての量産デバイスでセキュアブートを有効にすることを強く推奨します。

セキュアブートのベストプラクティス
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* 十分な品質のエントロピー源を持つシステム上で署名鍵を生成します。
* 署名鍵は常に秘密に保ちます。この鍵の漏洩はセキュアブートシステムを危険にさらします。
* 第三者に ``idf.py secure-`` または ``espsecure`` コマンドを使った鍵生成や署名プロセスのいかなる側面も観察させないでください。どちらのプロセスもタイミング攻撃などのサイドチャネル攻撃に弱いです。
* デバッグインターフェースの無効化や不要な起動媒体 （UART DL モードなど） を含め、すべてのセキュリティ関連 eFuse が正しくプログラムされていることを確認します。


.. _flash_enc-guide:

フラッシュ暗号化
~~~~~~~~~~~~~~~~

フラッシュ暗号化機能はオフチップのフラッシュメモリ上の内容を暗号化するのに役立ち、フラッシュに保存されるソフトウェアやデータの **機密性** を提供します。

この機能の詳細は :doc:`flash-encryption` を参照してください。

.. only:: SOC_SPIRAM_SUPPORTED and not esp32

    {IDF_TARGET_NAME} が外部 SPI RAM に接続されている場合、SPI RAM への書き込みまたは SPI RAM からの読み出しもそれぞれ暗号化および復号されます （フラッシュ暗号化が有効であれば、MMU のフラッシュキャッシュ経由）。これにより SPI RAM に保存されたデータに追加の安全層が得られるため、この場合 ``CONFIG_MBEDTLS_EXTERNAL_MEM_ALLOC`` などの設定を安全に有効にできます。

フラッシュ暗号化のベストプラクティス
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* 量産用途では :ref:`flash-enc-release-mode` の利用を推奨します。
* デバイスごとに一意のフラッシュ暗号化鍵を持つことを推奨します。
* :ref:`secure_boot-guide` を追加の保護層として有効にし、起動前に攻撃者がフラッシュの一部を選択的に破壊するのを防ぎます。


.. only:: SOC_DIG_SIGN_SUPPORTED

    デバイス ID
    ~~~~~~~~~~~

    {IDF_TARGET_NAME} の RSA デジタル署名ペリフェラル （RSA_DS）は、RSA 秘密鍵がソフトウェアからアクセスできない状態で、HMAC の支援を受けながらハードウェア加速の RSA デジタル署名を生成します。これにより、デバイスハードウェア以外が鍵にアクセスできない形で、デバイス上に秘密鍵を安全に保持できます。

    .. only:: SOC_ECDSA_SUPPORTED

        {IDF_TARGET_NAME} は、ハードウェア加速の ECDSA デジタル署名を生成する ECDSA デジタル署名ペリフェラル （ECDSA_DS）もサポートしています。ECDSA 秘密鍵は eFuse ブロックに直接プログラムでき、ソフトウェアからは読み取り保護としてマークできます。

    {IDF_TARGET_SIG_PERI} ペリフェラルは、たとえば {IDF_TARGET_CIPHER_SCHEME} 暗号方式に基づく TLS 相互認証の場合など、リモートエンドポイントへの **セキュアなデバイス ID** の確立に役立ちます。

    .. only:: not SOC_ECDSA_SUPPORTED

        詳細は :doc:`RSA デジタル署名ペリフェラル （RSA_DS） <../api-reference/peripherals/ds>` を参照してください。

    .. only:: SOC_ECDSA_SUPPORTED

        詳細は :doc:`ECDSA デジタル署名ペリフェラル （ECDSA_DS） <../api-reference/peripherals/ecdsa>` および :doc:`RSA デジタル署名ペリフェラル （RSA_DS） <../api-reference/peripherals/ds>` のガイドを参照してください。

.. only:: SOC_KEY_MANAGER_SUPPORTED

    Key Manager
    ~~~~~~~~~~~

    {IDF_TARGET_NAME} の Key Manager ペリフェラルは、暗号鍵の **鍵の配備と復元** をハードウェア支援で提供します。鍵はチップごとに一意の Hardware Unique Key （HUK）に暗号的に結合され、鍵素材がソフトウェアからアクセス可能なメモリに露出しないようにします。

    .. only:: SOC_DIG_SIGN_SUPPORTED

        Key Manager は次の暗号ペリフェラルの鍵管理をサポートします: :doc:`ECDSA <../api-reference/peripherals/ecdsa>`、:doc:`HMAC <../api-reference/peripherals/hmac>`、:doc:`デジタル署名 （DS） <../api-reference/peripherals/ds>`、およびフラッシュ暗号化。

    .. only:: not SOC_DIG_SIGN_SUPPORTED

        Key Manager は次の暗号ペリフェラルの鍵管理をサポートします: :doc:`ECDSA <../api-reference/peripherals/ecdsa>`、:doc:`HMAC <../api-reference/peripherals/hmac>`、およびフラッシュ暗号化。

    詳細は :doc:`../api-reference/peripherals/key_manager` を参照してください。

    Key Manager のベストプラクティス
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    * Key Manager で配備した鍵の ``key_recovery_info`` を不正な改ざんや紛失から保護します。
    * 鍵の配備が成功したら、同じ種類の鍵の再配備を防ぐため Key Manager のセキュリティ関連 eFuse をロックします。
    * 明示的な意図がない限り、フラッシュ暗号化がすでに有効なときに新しい XTS-AES 鍵を配備しないでください。

.. only:: SOC_MEMPROT_SUPPORTED or SOC_CPU_IDRAM_SPLIT_USING_PMP

    メモリ保護
    ~~~~~~~~~~

    {IDF_TARGET_NAME} は、アーキテクチャまたは PMS などの専用ペリフェラルを通じた **メモリ保護** 方式をサポートし、メモリおよび場合によってはペリフェラルに対する権限属性の強制と監視が可能です。ESP-IDF のアプリケーション起動コードは、関連ペリフェラルを使ってデータメモリへの読み取り/書き込みアクセスや命令メモリへの読み取り/実行アクセスなどの権限属性を構成します。これらの権限属性に違反する試み （命令メモリ領域への書き込みなど） があると、違反割り込みが発生しシステムパニックになります。

    この機能は設定オプション ``CONFIG_ESP_SYSTEM_MEMPROT`` に依存し、既定で有効です。この機能の API は **非公開** で、ESP-IDF のコード専用であることに注意してください。

    .. note::

        この機能は、ソフトウェアの既存の脆弱性によるリモートコード注入の可能性を防ぐのに役立ちます。

.. only:: SOC_CRYPTO_DPA_PROTECTION_SUPPORTED or SOC_AES_SUPPORT_PSEUDO_ROUND_FUNCTION

    サイドチャネル攻撃への保護
    ~~~~~~~~~~~~~~~~~~~~~~~~~~

    .. only:: SOC_CRYPTO_DPA_PROTECTION_SUPPORTED

        DPA （差分電力解析） 保護
        ^^^^^^^^^^^^^^^^^^^^^^^^

        {IDF_TARGET_NAME} は、差分電力解析に関連するセキュリティ攻撃に対する保護機構をサポートしています。DPA 保護は暗号ペリフェラルのクロック周波数を動的に調整し、動作中の消費電力の軌跡をぼかします。設定した DPA セキュリティレベルに応じて、クロックの変動幅が変わります。詳細は **{IDF_TARGET_NAME} Technical Reference Manual** [`PDF <{IDF_TARGET_TRM_EN_URL}>`__] を参照してください。

        ``CONFIG_ESP_CRYPTO_DPA_PROTECTION_LEVEL`` で DPA レベルを選択できます。レベルが高いほどセキュリティは向上しますが、パフォーマンスへの影響も伴う場合があります。既定では最低の DPA レベルが有効ですが、セキュリティ要件に応じて変更できます。

        .. note::

            DPA 保護が正しく動作するには、ハードウェア :doc:`RNG <../api-reference/system/random>` を有効にする必要があります。

    .. only:: SOC_AES_SUPPORT_PSEUDO_ROUND_FUNCTION

        AES ペリフェラルの疑似ラウンド関数
        ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

        {IDF_TARGET_NAME} は AES ペリフェラルに疑似ラウンド関数を組み込み、元の演算ラウンドの前後に疑似ラウンドをランダムに挿入し、これらのダミー演算用の疑似鍵も生成できます。
        これらの演算は元の結果を変えませんが、電力プロファイルをランダム化することでサイドチャネル解析攻撃の難易度を高めます。

        ``CONFIG_MBEDTLS_AES_USE_PSEUDO_ROUND_FUNC_STRENGTH`` で疑似ラウンド関数の強度を選択できます。強度を上げるとセキュリティは向上しますが、暗号化/復号の処理は遅くなります。


        .. list-table:: 強度レベルごとの AES 演算へのパフォーマンス影響
            :widths: 10 10
            :header-rows: 1
            :align: center

            * - **強度**
              - **パフォーマンスへの影響** [#]_
            * - Low
              - 20.9 %
            * - Medium
              - 47.6 %
            * - High
              - 72.4 %

        .. [#] 上記のパフォーマンス数値は、mbedtls テストアプリケーションの AES パフォーマンステスト :component_file:`test_psa_aes_perf.c <mbedtls/test_apps/mbedtls_ut/main/test_psa_aes_perf.c>` を用いて算出しています。

        上記のパフォーマンスへの影響を踏まえ、ESP-IDF は既定ではパフォーマンス低下を避けるため疑似ラウンド関数を有効にしません。より高いセキュリティのため、疑似ラウンド関数の有効化を推奨します。


デバッグインターフェース
~~~~~~~~~~~~~~~~~~~~~~~~

JTAG
^^^^

.. list::

    - いずれかのセキュリティ機能が有効な場合、JTAG インターフェースは無効のままです。詳細は :ref:`jtag-debugging-security-features` を参照してください。
    - 他のセキュリティ機能がない場合でも、:ref:`efuse_API` を使って JTAG インターフェースを無効にできます。
    :SOC_HMAC_SUPPORTED: - {IDF_TARGET_NAME} は JTAG インターフェースのソフト無効化をサポートし、HMAC 経由で秘密鍵をプログラムすると再有効化できます。（:ref:`JTAG 有効化のための HMAC <hmac_for_enabling_jtag>`）

UART ダウンロードモード
^^^^^^^^^^^^^^^^^^^^^^^

.. only:: esp32

    ESP32 の ECO3 の場合、リリース構成でセキュリティ機能が有効であれば UART ダウンロードモードは無効のままです。別途、実行時に :cpp:func:`esp_efuse_disable_rom_download_mode` を呼び出して無効にすることもできます。

    .. important::

        UART ダウンロードモードが無効だと、デバイス上で ``esptool`` は動作しません。

.. only:: SOC_SUPPORTS_SECURE_DL_MODE

    {IDF_TARGET_NAME} では、いずれかのセキュリティ機能が有効になるとセキュア UART ダウンロードモードが有効になります。

    * セキュア UART ダウンロードモードは :cpp:func:`esp_efuse_enable_rom_secure_download_mode` を呼び出して有効にすることもできます。
    * このモードでは、UART ダウンロードモード経由でダウンロードされても任意のコードを実行できません。
    * ダウンロードモードで利用可能なコマンドも、SPI 設定の更新 （ボーレート変更、基本的なフラッシュ書き込み、現在有効なセキュリティ機能の概要を返すコマンド （``get-security-info``） など） に限定されます。
    * ダウンロードモードを完全に無効にするには、``CONFIG_SECURE_UART_ROM_DL_MODE`` で推奨オプション ``Permanently disable ROM Download Mode`` を選ぶか、実行時に :cpp:func:`esp_efuse_disable_rom_download_mode` を呼び出します。

    .. important::

        セキュア UART ダウンロードモードでは、``esptool`` は引数 ``--no-stub`` 付きでのみ動作します。

.. only:: SOC_WIFI_SUPPORTED

    ネットワークセキュリティ
    ------------------------

    Wi-Fi
    ~~~~~

    従来のセキュリティ方式 （WEP/WPA-TKIP/WPA2-CCMP） に加え、ESP-IDF の Wi-Fi ドライバーは最新のセキュリティプロトコルもサポートしています。詳細は :doc:`../api-guides/wifi-security` を参照してください。

    TLS （Transport Layer Security）
    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    ESP デバイスからのすべての外部通信 （クラウド通信、OTA 更新など） で TLS （Transport Layer Security） の利用を推奨します。ESP-IDF は公式 TLS スタックとして :doc:`../api-reference/protocols/mbedtls` をサポートしています。

    TLS は :doc:`../api-reference/protocols/esp_http_client`、:doc:`../api-reference/protocols/esp_https_server`、および ESP-IDF に同梱される他の複数コンポーネントに既定で統合されています。

    .. note::

        セキュリティが確保された既定構成で ESP-IDF のプロトコルコンポーネントを使うことを推奨します。HTTPS などセキュリティ上重要な設定の無効化は避けてください。

    ESP-TLS 抽象化
    ^^^^^^^^^^^^^^

    ESP-IDF はよく使う TLS 機能の抽象化レイヤーを提供しています。そのため、アプリケーションは :doc:`../api-reference/protocols/esp_tls` が公開する API を使うことを推奨します。

    :ref:`esp_tls_server_verification` セクションでは、デバイス側でサーバーの ID を確立するさまざまな方法を説明しています。

    ESP 証明書バンドル
    ^^^^^^^^^^^^^^^^^^

    :doc:`../api-reference/protocols/esp_crt_bundle` API は、TLS サーバー検証用のカスタム x509 ルート証明書バンドルを含める簡単な方法を提供します。証明書バンドルは、ほぼすべての標準 TLS サーバーの ID を検証する最も簡単な方法です。

    .. important::

        **偽** のサーバーとの通信を避けるため、X.509 証明書に基づいてサーバーの ID を検証することを強く推奨します。


    ルート証明書の管理
    ^^^^^^^^^^^^^^^^^^

    アプリケーション内に埋め込まれたルート証明書は慎重に管理する必要があります。ルート証明書リストや :doc:`../api-reference/protocols/esp_crt_bundle` の更新は、リモートエンドポイントとの TLS 接続に影響し得ます。これには OTA 更新サーバーへの接続も含まれます。場合によっては次の OTA 更新で問題が表面化し、デバイスが永久に OTA 更新できなくなることがあります。

    ルート証明書リストを更新する理由は次のとおりです。

    - 新しいファームウェアが異なるリモートエンドポイントのセットを持つ。
    - 既存の証明書が期限切れになった。
    - 上流の証明書バンドルから証明書が追加または削除された。
    - 市場シェア統計により証明書リストが変わった （``CONFIG_MBEDTLS_CERTIFICATE_BUNDLE_DEFAULT_CMN`` の場合）。

    このトピックで考慮すべきガイドライン:

    - :ref:`OTA ロールバック <ota_rollback>` の有効化を検討し、OTA 更新サーバーへの接続が成功した時点をロールバック中止のチェックポイントにしてください。これにより、更新後のファームウェアが OTA 更新サーバーに到達できることを保証し、そうでなければロールバックでデバイスは以前のファームウェアに戻ります。
    - ``CONFIG_MBEDTLS_HAVE_TIME_DATE`` オプションを有効にする予定なら、時刻同期機構 （SNTP） と十分な数の信頼できる証明書を用意してください。

製品セキュリティ
----------------

.. only:: SOC_WIFI_SUPPORTED

    セキュアプロビジョニング
    ~~~~~~~~~~~~~~~~~~~~~~~~

    セキュアプロビジョニングとは、ESP デバイスを Wi-Fi ネットワークに安全にオンボードするプロセスを指します。この機構は、初期プロビジョニング段階でプロビジョニング主体 （スマートフォンなど） から追加のカスタム設定データを提供することも可能にします。

    ESP-IDF は ESP とプロビジョニング主体の間にセキュアセッションを確立するさまざまなセキュリティ方式を提供し、:ref:`provisioning_security_schemes` で説明しています。

    この機能の詳細とサンプルコードは `network_provisioning <https://github.com/espressif/idf-extra-components/tree/master/network_provisioning>`_ を参照してください。

    .. note::

        Espressif は Android および iOS のスマートフォンアプリとそのソースを提供しており、製品要件に応じてカスタマイズしやすくなっています。

セキュア OTA （Over-the-air） 更新
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- OTA 更新は HTTPS などのセキュアなトランスポート経由で行う必要があります。
- ESP-IDF はこれ用の簡略化された抽象化レイヤー :doc:`../api-reference/system/esp_https_ota` を提供します。
- :ref:`secure_boot-guide` が有効な場合、サーバーは署名済みアプリケーションイメージをホストする必要があります。
- :ref:`flash_enc-guide` が有効な場合、サーバー側の追加手順は不要で、フラッシュ書き込み時にデバイス側で暗号化が処理されます。
- OTA 更新の :ref:`ota_rollback` は、機能が検証された後にのみアプリケーションを ``active`` に切り替えるのに役立ちます。


アンチロールバック保護
^^^^^^^^^^^^^^^^^^^^^^

アンチロールバック保護機能は、デバイスが eFuse に保存されたセキュリティバージョン基準を満たすアプリケーションだけを実行することを保証します。アプリケーションが信頼され正当な鍵で署名されていても、失効したセキュリティ機能や資格情報を含む場合があります。そのため、デバイスはそのようなアプリケーションを拒否する必要があります。

ESP-IDF ではこの機能はアプリケーションのみで利用でき、第 2 段階ブートローダー経由で管理されます。セキュリティバージョンはデバイスの eFuse に保存され、起動時と OTA の両方でアプリケーションイメージヘッダーと比較されます。

この機能の有効化の詳細は :ref:`anti-rollback` ガイドを参照してください。

暗号化ファームウェア配布
^^^^^^^^^^^^^^^^^^^^^^^^

OTA 更新時の暗号化ファームウェア配布により、サーバーからデバイスへの転送中もアプリケーションが暗号化されたまま **in transit** であることを保証します。これは OTA 更新時の TLS 通信の上に追加の保護層となり、アプリケーションの ID を保護できます。

動作例は :ref:`ota_updates_pre-encrypted-firmware` セクションに記載されています。

セキュアストレージ
~~~~~~~~~~~~~~~~~~

セキュアストレージとは、デバイス上 （オフチップのフラッシュメモリ） に安全な方法で保存できるアプリケーション固有のデータを指します。通常は読み書き可能なフラッシュパーティションで、Wi-Fi 資格情報などデバイス固有の設定データを保持します。

ESP-IDF は暗号化データパーティションを可能にする **NVS （Non-volatile Storage）** 管理コンポーネントを提供します。この機能は先に述べたプラットフォームの :ref:`flash_enc-guide` 機能と連動します。

動作と有効化手順の詳細は :ref:`nvs_encryption` を参照してください。

.. important::

    既定では ESP-IDF コンポーネントは Wi-Fi 資格情報を含むデバイス固有データを既定の NVS パーティションに書き込みます。**NVS 暗号化** 機能でこのデータを保護することを推奨します。

セキュアデバイス制御
~~~~~~~~~~~~~~~~~~~~

ESP-IDF は ESP Local Control コンポーネントを使い、``Wi-Fi/Ethernet + HTTP`` または ``BLE`` 経由で ESP デバイスを安全に制御する機能を提供します。

この機能の詳細は :doc:`../api-reference/protocols/esp_local_ctrl` を参照してください。

セキュリティポリシー
--------------------

ESP-IDF の GitHub リポジトリには `Security Policy Brief`_ が添付されています。

アドバイザリ
~~~~~~~~~~~~

- Espressif はハードウェアとソフトウェアの両方に関する重要な `Security Advisories`_ を公開しています。
- ESP-IDF ソフトウェアコンポーネント固有のアドバイザリは `GitHub repository`_ 経由で公開されます。

ソフトウェア更新
~~~~~~~~~~~~~~~~

ESP-IDF コンポーネントおよびサードパーティライブラリの重大なセキュリティ問題は、発見時または報告時に修正されます。修正は順次、ESP-IDF の該当するすべてのリリースブランチで利用可能になります。

ESP-IDF コンポーネントおよびサードパーティライブラリに該当するセキュリティ問題と CVE は ESP-IDF のリリースノートに記載されています。

.. important::

    すべての重大なセキュリティ修正を入手するため、ESP-IDF リリースの最新バグ修正版へ定期的に更新することを推奨します。


.. _`Security Policy Brief`: https://github.com/espressif/esp-idf/blob/master/SECURITY.md
.. _`Security Advisories`: https://www.espressif.com/en/support/documents/advisories
.. _`GitHub repository`: https://github.com/espressif/esp-idf/security/advisories
