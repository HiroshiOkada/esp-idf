NVS パーティション生成ユーティリティ
====================================

:link_to_translation:`en:[English]`

導入
----

ユーティリティ :component_file:`nvs_flash/nvs_partition_generator/nvs_partition_gen.py` は、CSV ファイルで指定したキーと値のペアに基づき、:doc:`nvs_flash` で定義された NVS アーキテクチャと互換性のあるバイナリファイルを作成します。

本ユーティリティは、ODM／OEM 固有のデータを含むバイナリ blob を生成するのに適しており、デバイス製造時に外部からフラッシュできます。これにより、シリアル番号などデバイスごとにカスタマイズしたパラメータを持つ同一アプリケーションファームウェアを多数生成できます。

前提条件
--------

暗号化モードで本ユーティリティを使うには、次のパッケージをインストールしてください:

    - ``cryptography``

必要なパッケージはすべて ESP-IDF ルートディレクトリの `requirements.txt` に含まれています。

.. _nvs-csv-file-format:

CSV ファイル形式
~~~~~~~~~~~~~~~~

CSV ファイルの各行はカンマ区切りで 4 パラメータを含める必要があります。下表は各パラメータの説明です。

.. list-table::
    :widths: 10 20 35 35
    :header-rows: 1

    * - No.
      - Parameter
      - Description
      - Notes
    * - 1
      - Key
      - データのキー。アプリケーションからこのキーで後からデータにアクセスできます。
      -
    * - 2
      - Type
      - サポートされる値は ``file``、``data``、``namespace`` です。
      -
    * - 3
      - Encoding
      - サポートされる値: ``u8``、``i8``、``u16``、``i16``、``u32``、``i32``、``u64``、``i64``、``float``、``double``、``string``、``hex2bin``、``base64``、``binary``。結果のバイナリファイルでの実データのエンコード方法を指定します。``string`` と ``binary`` の違いは、``string`` データは NULL 文字で終端されるのに対し ``binary`` データは終端されないことです。``float`` と ``double`` は IEEE 754 値を保存し NaN を拒否します。
      - 現時点では ``file`` 型では ``hex2bin``、``base64``、``string``、``binary`` エンコーディングのみサポートされています。
    * - 4
      - Value
      - データ値
      - ``namespace`` フィールド型では ``Encoding`` と ``Value`` セルは空にしてください。``namespace`` の ``Encoding`` と ``Value`` は固定で設定できません。これらのセルに値があっても無視されます。

.. note:: CSV ファイルの最初の行は常に列ヘッダーであり、設定変更できません。

以下はそのような CSV ファイルのダンプ例です::

    key,type,encoding,value     <-- column header
    namespace_name,namespace,,  <-- First entry should be of type "namespace"
    key1,data,u8,1
    key2,file,string,/path/to/file

.. note::

    CSV ファイルでは **スペースを入れない** ようにしてください:
        - ',' の前後
        - CSV ファイルの各行の末尾


NVS エントリと名前空間の関連付け
--------------------------------

CSV ファイルで名前空間エントリに遭遇すると、次の名前空間エントリが見つかるまで、その後の各エントリはその名前空間の一部として扱われます。その時点以降のすべてのエントリは新しい名前空間の一部として扱われます。

.. note:: CSV ファイルの最初のエントリは常に ``namespace`` エントリである必要があります。


マルチページ blob サポート
--------------------------

既定ではバイナリ blob は複数ページにまたがることが許可され、:ref:`structure_of_entry` 節で述べる形式で書き込まれます。旧形式を使う場合、本ユーティリティはこの機能を無効にするオプションを提供します。


暗号化・復号サポート
--------------------

NVS パーティション生成ユーティリティは、暗号化バイナリファイルの作成と暗号化ファイルの復号も可能です。ユーティリティは XTS-AES 暗号化を使用します。詳細は :ref:`nvs_encryption` を参照してください。


ユーティリティの実行
--------------------

** 使い方**::

    python nvs_partition_gen.py [-h] {generate,generate-key,encrypt,decrypt} ...

** オプション引数**:

.. list-table::
    :widths: 20 40 40
    :header-rows: 1

    * - No.
      - Parameter
      - Description
    * - 1
      - ``-h`` / ``--help``
      - ヘルプメッセージを表示して終了

**コマンド**:

    ``nvs_partition_gen.py {command} -h`` を実行すると追加のヘルプが表示されます

.. list-table::
    :widths: 20 40 40
    :header-rows: 1

    * - No.
      - Parameter
      - Description
    * - 1
      - ``generate``
      - NVS パーティションを生成
    * - 2
      - ``generate-key``
      - 暗号化用の鍵を生成
    * - 3
      - ``encrypt``
      - 暗号化 NVS パーティションを生成
    * - 4
      - ``decrypt``
      - 暗号化 NVS パーティションを復号

NVS パーティションの生成 （既定）
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

**使い方**::

    python nvs_partition_gen.py generate [-h] [--version {1,2}] [--outdir OUTDIR] input output size

** 位置引数**:

.. list-table::
    :widths: 30 70
    :header-rows: 1

    * - Parameter
      - Description
    * - ``input``
      - 解析する CSV ファイルへのパス
    * - ``output``
      - 出力 NVS バイナリファイルへのパス
    * - ``size``
      - NVS パーティションサイズ （バイト、4096 の倍数であること）

**オプション引数**:

+------------------------+----------------------------------------------------------------------+
| Parameter              | Description                                                          |
+========================+======================================================================+
| ``-h`` / ``--help``    | ヘルプメッセージを表示して終了                                       |
+------------------------+----------------------------------------------------------------------+
| ``--version {1,2}``    | マルチページ blob バージョンを設定 （既定: バージョン 2）            |
|                        |                                                                      |
|                        | バージョン 1 - マルチページ blob サポート無効                        |
|                        |                                                                      |
|                        | バージョン 2 - マルチページ blob サポート有効                        |
+------------------------+----------------------------------------------------------------------+
| ``--outdir OUTDIR``    | 作成ファイルの出力ディレクトリ （既定: カレントディレクトリ）        |
+------------------------+----------------------------------------------------------------------+

以下のコマンドで NVS パーティションを生成できます。サンプル CSV ファイルがユーティリティに付属しています::

    python nvs_partition_gen.py generate sample_singlepage_blob.csv sample.bin 0x3000


暗号化鍵パーティションの生成
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. only:: SOC_HMAC_SUPPORTED

    ** 使い方**::

        python nvs_partition_gen.py generate-key [-h] [--key_protect_hmac] [--kp_hmac_keygen]
                                                    [--kp_hmac_keyfile KP_HMAC_KEYFILE] [--kp_hmac_inputkey KP_HMAC_INPUTKEY]
                                                    [--keyfile KEYFILE] [--outdir OUTDIR]

.. only:: not SOC_HMAC_SUPPORTED

    ** 使い方**::

        python nvs_partition_gen.py generate-key [-h] [--keyfile KEYFILE] [--outdir OUTDIR]

** オプション引数**:

.. list-table::
    :widths: 30 70
    :header-rows: 1

    * - Parameter
      - Description
    * - ``-h`` / ``--help``
      - ヘルプメッセージを表示して終了
    * - ``--keyfile KEYFILE``
      - 暗号化鍵ファイルの出力パス
    * - ``--outdir OUTDIR``
      - 作成ファイルの出力ディレクトリ （既定: カレントディレクトリ）

.. only:: SOC_HMAC_SUPPORTED

    **オプション引数 （HMAC 方式固有）**:

    .. list-table::
        :widths: 30 70
        :header-rows: 1

        * - Parameter
          - Description
        * - ``--key_protect_hmac``
          - 指定時は HMAC ペリフェラルベースの NVS 暗号化鍵保護方式を使用し、それ以外はフラッシュ暗号化ベースの既定方式を使用
        * - ``--kp_hmac_keygen``
          - HMAC ベース暗号化方式用の HMAC 鍵を生成
        * - ``--kp_hmac_keyfile KP_HMAC_KEYFILE``
          - HMAC 鍵ファイルの出力パス
        * - ``--kp_hmac_inputkey KP_HMAC_INPUTKEY``
          - NVS 暗号化鍵生成用の HMAC 鍵を含むファイル

以下のコマンドで暗号化鍵パーティションのみを生成できます::

    python nvs_partition_gen.py generate-key

.. only:: SOC_HMAC_SUPPORTED

    HMAC ベース方式の暗号化鍵生成には、次のコマンドを使用できます:

    - HMAC 鍵と NVS 暗号化鍵を生成::

        python nvs_partition_gen.py generate-key --key_protect_hmac --kp_hmac_keygen

    .. note:: ``<outdir>/keys/keys-<timestamp>.bin`` 形式の暗号化鍵と ``<outdir>/keys/hmac-keys-<timestamp>.bin`` 形式の HMAC 鍵が作成されます。

    - HMAC 鍵を指定して NVS 暗号化鍵を生成::

        python nvs_partition_gen.py generate-key --key_protect_hmac --kp_hmac_inputkey testdata/sample_hmac_key.bin

    .. note:: HMAC 鍵および暗号化鍵のカスタムファイル名をパラメータで指定できます。

.. _generate-encrypted-nvs-partition:

暗号化 NVS パーティションの生成
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. only:: SOC_HMAC_SUPPORTED

    **使い方**::

            python nvs_partition_gen.py encrypt [-h] [--version {1,2}] [--keygen]
                                                [--keyfile KEYFILE] [--inputkey INPUTKEY] [--outdir OUTDIR]
                                                [--key_protect_hmac] [--kp_hmac_keygen]
                                                [--kp_hmac_keyfile KP_HMAC_KEYFILE] [--kp_hmac_inputkey KP_HMAC_INPUTKEY]
                                                input output size

.. only:: not SOC_HMAC_SUPPORTED

    ** 使い方**::

            python nvs_partition_gen.py encrypt [-h] [--version {1,2}] [--keygen]
                                                [--keyfile KEYFILE] [--inputkey INPUTKEY] [--outdir OUTDIR]
                                                input output size


** 位置引数**:

.. list-table::
    :widths: 30 70
    :header-rows: 1

    * - Parameter
      - Description
    * - ``input``
      - 解析する CSV ファイルへのパス
    * - ``output``
      - 出力 NVS バイナリファイルへのパス
    * - ``size``
      - NVS パーティションサイズ （バイト、4096 の倍数であること）

**オプション引数**:

+---------------------------------------------+-------------------------------------------------------------------------------+
| Parameter                                   | Description                                                                   |
+=============================================+===============================================================================+
| ``-h`` / ``--help``                         | ヘルプメッセージを表示して終了                                                |
+---------------------------------------------+-------------------------------------------------------------------------------+
| ``--version {1,2}``                         | マルチページ blob バージョンを設定 （既定: バージョン 2）                     |
|                                             |                                                                               |
|                                             | バージョン 1 - マルチページ blob サポート無効                                 |
|                                             |                                                                               |
|                                             | バージョン 2 - マルチページ blob サポート有効                                 |
+---------------------------------------------+-------------------------------------------------------------------------------+
| ``--keygen``                                | NVS パーティション暗号化用の鍵を生成                                          |
+---------------------------------------------+-------------------------------------------------------------------------------+
| ``--keyfile KEYFILE``                       | 暗号化鍵ファイルの出力パス                                                    |
+---------------------------------------------+-------------------------------------------------------------------------------+
| ``--inputkey INPUTKEY``                     | NVS パーティション暗号化用の鍵を含むファイル                                  |
+---------------------------------------------+-------------------------------------------------------------------------------+
| ``--outdir OUTDIR``                         | 作成ファイルの出力ディレクトリ （既定: カレントディレクトリ）                 |
+---------------------------------------------+-------------------------------------------------------------------------------+

.. only:: SOC_HMAC_SUPPORTED

    ** オプション引数 （HMAC 方式固有）**:

    .. list-table::
        :widths: 30 70
        :header-rows: 1

        * - Parameter
          - Description
        * - ``--key_protect_hmac``
          - 指定時は HMAC ペリフェラルベースの NVS 暗号化鍵保護方式を使用し、それ以外はフラッシュ暗号化ベースの既定方式を使用
        * - ``--kp_hmac_keygen``
          - HMAC ベース暗号化方式用の HMAC 鍵を生成
        * - ``--kp_hmac_keyfile KP_HMAC_KEYFILE``
          - HMAC 鍵ファイルの出力パス
        * - ``--kp_hmac_inputkey KP_HMAC_INPUTKEY``
          - NVS 暗号化鍵生成用の HMAC 鍵を含むファイル

以下のコマンドで NVS パーティションを暗号化できます。サンプル CSV ファイルがユーティリティに付属しています:

- ユーティリティに暗号化鍵の生成を任せて暗号化::

    python nvs_partition_gen.py encrypt sample_singlepage_blob.csv sample_encr.bin 0x3000 --keygen

  .. note:: ``<outdir>/keys/keys-<timestamp>.bin`` 形式の暗号化鍵が作成されます。

.. only:: SOC_HMAC_SUPPORTED

  - HMAC ベース方式で暗号化パーティションを生成するには、上記コマンドに追加パラメータを付けて使用できます。

    - ユーティリティに暗号化鍵と HMAC 鍵の生成を任せて暗号化::

        python nvs_partition_gen.py encrypt sample_singlepage_blob.csv sample_encr.bin 0x3000 --keygen --key_protect_hmac --kp_hmac_keygen

    .. note:: ``<outdir>/keys/keys-<timestamp>.bin`` 形式の暗号化鍵と ``<outdir>/keys/hmac-keys-<timestamp>.bin`` 形式の HMAC 鍵が作成されます。

    - ユーザー提供の HMAC 鍵でユーティリティに暗号化鍵を生成させて暗号化::

        python nvs_partition_gen.py encrypt sample_singlepage_blob.csv sample_encr.bin 0x3000 --keygen --key_protect_hmac --kp_hmac_inputkey testdata/sample_hmac_key.bin

  .. note:: HMAC 鍵および暗号化鍵のカスタムファイル名をパラメータで指定できます。

- ユーティリティに暗号化鍵を生成させ、指定したカスタムファイル名に保存して暗号化::

    python nvs_partition_gen.py encrypt sample_singlepage_blob.csv sample_encr.bin 0x3000 --keygen --keyfile sample_keys.bin

.. note::

    - ``<outdir>/keys/sample_keys.bin`` 形式の暗号化鍵が作成されます。

    - ``keys/`` ディレクトリに作成されるこの暗号化鍵ファイルは NVS キーパーティション構造と互換性があります。詳細は :ref:`nvs_encr_key_partition` を参照してください。

- 暗号化鍵を入力バイナリファイルとして指定して暗号化::

    python nvs_partition_gen.py encrypt sample_singlepage_blob.csv sample_encr.bin 0x3000 --inputkey sample_keys.bin

暗号化 NVS パーティションの復号
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

**使い方**::

    python nvs_partition_gen.py decrypt [-h] [--outdir OUTDIR] input key output

** 位置引数**:

.. list-table::
    :widths: 30 70
    :header-rows: 1

    * - Parameter
      - Description
    * - ``input``
      - 解析する暗号化 NVS パーティションファイルへのパス
    * - ``key``
      - 復号用の鍵を含むファイルへのパス
    * - ``output``
      - 出力復号バイナリファイルへのパス

**オプション引数**:

.. list-table::
    :widths: 30 70
    :header-rows: 1

    * - Parameter
      - Description
    * - ``-h`` / ``--help``
      - ヘルプメッセージを表示して終了
    * - ``--outdir OUTDIR``
      - 作成ファイルの出力ディレクトリ （既定: カレントディレクトリ）

以下のコマンドで暗号化 NVS パーティションを復号できます::

    python nvs_partition_gen.py decrypt sample_encr.bin sample_keys.bin sample_decr.bin

フォーマットバージョン番号を指定することもできます:

    - マルチページ blob サポート無効 （バージョン 1）
    - マルチページ blob サポート有効 （バージョン 2）


マルチページ blob サポート無効 （バージョン 1）
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

以下のようにバージョンパラメータを 1 に設定して本形式でユーティリティを実行できます。同様のサンプル CSV ファイルがユーティリティに付属しています::

   python nvs_partition_gen.py generate sample_singlepage_blob.csv sample.bin 0x3000 --version 1


マルチページ blob サポート有効 （バージョン 2）
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

以下のようにバージョンパラメータを 2 に設定して本形式でユーティリティを実行できます。同様のサンプル CSV ファイルがユーティリティに付属しています::

   python nvs_partition_gen.py generate sample_multipage_blob.csv sample.bin 0x4000 --version 2

.. note::

    - 必要な NVS パーティションの最小サイズは 0x3000 バイトです。

    - デバイスへバイナリをフラッシュする際は、アプリケーションの sdkconfig と一致していることを確認してください。


注意事項
--------

- ユーティリティは重複キーをチェックせず、両方のキーに関するデータを書き込みます。キーが一意であることを確認する必要があります。
- 新しいページが作成されると、前のページに残った領域にはデータは書き込まれません。CSV ファイルのフィールドはメモリを最適化する順序で並べる必要があります。
- 64 ビットデータ型はまだサポートされていません。
