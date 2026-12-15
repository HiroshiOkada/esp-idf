量産用ユーティリティ
====================

:link_to_translation:`en:[English]`

導入
----

本ユーティリティは、量産用途でデバイスごとにファクトリ NVS パーティションイメージのインスタンスを作成するために設計されています。NVS パーティションイメージは、ユーザーが指定した設定と値を含む CSV ファイルから生成されます。

本ユーティリティが作成するのは製造用バイナリイメージのみであり、次のいずれかでデバイスへフラッシュする必要があることに注意してください:

- `esptool`_
- `Flash Download tool <https://www.espressif.com/en/support/download/other-tools?keys=flash+download+tools>`_ （Windows のみ）
    - ダウンロードして展開し、*doc* フォルダ内の手順に従ってください。
- カスタム量産ツールによる直接フラッシュプログラミング。


前提条件
--------

**本ユーティリティは ESP-IDF の NVS パーティション生成ユーティリティに依存しています。**

* 対応オペレーティングシステム:
    - Linux / macOS / Windows （一般的なディストリビューション）

* 本ユーティリティの使用に必要なパッケージ:
    - `Python <https://www.python.org/downloads/>`_

.. note::

    本ユーティリティを使用する前に、次を確認してください:
        - Python のパスが PATH 環境変数に追加されていること。
        - ESP-IDF ルートディレクトリの `requirement.txt` に記載のパッケージをインストールしていること。


ワークフロー
------------

.. blockdiag::

    blockdiag {
    A [label = "CSV 設定ファイル"];
    B [label = "マスター値 CSV ファイル"];
    C [label = "バイナリファイル", stacked];

    A -- B -> C
    }


CSV 設定ファイル
----------------

本ファイルにはフラッシュ対象デバイスの設定が含まれます。

設定ファイル内のデータは次の形式です （`REPEAT` タグは任意）::

       name1,namespace,       <-- 最初のエントリは type "namespace" であること
       key1,type1,encoding1
       key2,type2,encoding2,REPEAT
       name2,namespace,
       key3,type3,encoding3
       key4,type4,encoding4

.. note:: 本ファイルの最初の行は常に ``namespace`` エントリである必要があります。

各行は ``key,type,encoding`` の 3 パラメータをカンマで区切って指定します。
``REPEAT`` タグがある場合、マスター値 CSV ファイル内のこのキーに対応する値はすべてのデバイスで同じになります。

各パラメータの詳細は :doc:`NVS パーティション生成ユーティリティ </api-reference/storage/nvs_partition_gen>` を参照してください。

以下は設定ファイルのサンプル例です::

    app,namespace,
    firmware_key,data,hex2bin
    serial_no,data,string,REPEAT
    device_no,data,i32


.. note::

    CSV ファイルでは **スペースを入れない** ようにしてください:
        - ',' の前後
        - CSV ファイルの各行の末尾


マスター値 CSV ファイル
-----------------------

本ファイルにはフラッシュ対象デバイスの詳細が含まれます。本ファイルの各行は 1 デバイスインスタンスに対応します。

マスター値 CSV ファイル内のデータは次の形式です::

    key1,key2,key3,.....
    value1,value2,value3,....

.. note:: ファイルの最初の行は常に ``key`` 名を含める必要があります。設定ファイルのすべてのキーを ** 同じ順序で** ここに含める必要があります。本ファイルには追加の列 （キー） を含められます。追加キーはメタデータとして扱われ、最終的なバイナリファイルには含まれません。

各行は対応するキーの ``value`` をカンマで区切って記述します。キーに ``REPEAT`` タグがある場合、対応する値は ** 2 行目のみ** に入力する必要があります。以降の行ではこの値のエントリは空にしてください。

このパラメータの説明は次のとおりです:

``value``
    データ値

データ値はキーに対応するデータの値です。

以下はマスター値 CSV ファイルのサンプル例です::

    id,firmware_key,serial_no,device_no
    1,1a2b3c4d5e6faabb,A1,101
    2,1a2b3c4d5e6fccdd,,102
    3,1a2b3c4d5e6feeff,,103

.. note:: *'REPEAT' タグがある場合、入力マスター CSV ファイルと同じフォルダに、'REPEAT' タグのキーに値を各行へ挿入した新しいマスター値 CSV ファイルが作成されます*。

本ユーティリティは中間 CSV ファイルを作成し、NVS パーティションユーティリティへの入力としてバイナリファイル生成に使います。

この中間 CSV ファイルの形式は次のとおりです::

    key,type,encoding,value
    key,namespace, ,
    key1,type1,encoding1,value1
    key2,type2,encoding2,value2

中間 CSV ファイルのインスタンスはデバイスごとに個別に作成されます。


ユーティリティの実行
--------------------

**使い方**::

        python mfg_gen.py [OPTIONS] COMMAND [ARGS]...

** オプション引数**:

    .. list-table::
       :header-rows: 1
       :widths: 30 30 30

       * - No.
         - Parameter
         - Description
       * - 1
         - ``-h`` / ``--help``
         - ヘルプメッセージを表示して終了

**コマンド**:

            追加のヘルプは mfg_gen.py {command} -h を実行してください

    .. list-table::
       :header-rows: 1
       :widths: 30 30 30

       * - No.
         - Parameter
         - Description
       * - 1
         - ``generate``
         - NVS パーティションを生成
       * - 2
         - ``generate-key``
         - 暗号化用の鍵を生成

**デバイスごとのファクトリイメージを生成する （既定）:**

** 使い方**::

    python mfg_gen.py generate [OPTIONS] CONF VALUES PREFIX SIZE

** 位置引数**:

    .. list-table::
       :header-rows: 1
       :widths: 30 30

       * - Parameter
         - Description
       * - ``conf``
         - 解析する設定 csv ファイルへのパス
       * - ``values``
         - 解析する値 csv ファイルへのパス
       * - ``prefix``
         - 各出力ファイル名のユニークなプレフィックス
       * - ``size``
         - NVS パーティションサイズ （バイト、4096 の倍数であること）

**オプション引数**:

    .. list-table::
       :header-rows: 1
       :widths: 30 30

       * - Parameter
         - Description
       * - ``-h`` / ``--help``
         - ヘルプメッセージを表示して終了
       * - ``--prefix_num start length``
         - 各出力ファイル名に付与するプレフィックス番号の開始と桁数 （数字）。番号は単調増加カウンタとして使われ、ファイルごとに異なります。
       * - ``--fileid FILEID``
         - 各ファイル名サフィックスのユニークなファイル識別子 （値ファイル内の任意のキー） （既定: 数値 1,2,3...）
       * - ``--version {1,2}``
         - マルチページ blob のバージョンを設定 （既定: バージョン 2） バージョン 1 - マルチページ blob サポート無効 バージョン 2 - マルチページ blob サポート有効
       * - ``--keygen``
         - NVS パーティション暗号化用の鍵を生成
       * - ``--inputkey INPUTKEY``
         - NVS パーティション暗号化用の鍵を含むファイル
       * - ``--outdir OUTDIR``
         - 作成ファイルの出力ディレクトリ （既定: カレントディレクトリ）
       * - ``--key_protect_hmac``
         - 指定時は HMAC ペリフェラルベースの NVS 暗号化鍵保護方式を使用 し、それ以外はフラッシュ暗号化ベースの既定方式を使用
       * - ``--kp_hmac_keygen``
         - HMAC ベース暗号化方式用の HMAC 鍵を生成
       * - ``--kp_hmac_keyfile KP_HMAC_KEYFILE``
         - HMAC 鍵ファイルの出力パス
       * - ``--kp_hmac_inputkey KP_HMAC_INPUTKEY``
         - NVS 暗号化鍵生成用の HMAC 鍵を含むファイル

以下のコマンドでデバイスごとのファクトリイメージを生成できます。サンプル CSV ファイルがユーティリティに付属しています::

    python mfg_gen.py generate samples/sample_config.csv samples/sample_values_singlepage_blob.csv Sample 0x3000

マスター値 CSV ファイルでは ``file`` 型のパスは、ユーティリティを実行するディレクトリからの相対パスにしてください。

**デバイスごとの暗号化ファクトリイメージを生成する:**

以下のコマンドでデバイスごとの暗号化ファクトリイメージを生成できます。サンプル CSV ファイルがユーティリティに付属しています:

- ユーティリティに暗号化鍵の生成を任せて暗号化::

    python mfg_gen.py generate samples/sample_config.csv samples/sample_values_singlepage_blob.csv Sample 0x3000 --keygen

.. note:: ``<outdir>/keys/keys-<prefix>-<fileid>.bin`` 形式の暗号化鍵が作成されます。``keys/`` ディレクトリに作成されるこの暗号化鍵ファイルは NVS キーパーティション構造と互換性があります。詳細は :ref:`nvs_encr_key_partition` を参照してください。

- HMAC ベース方式で暗号化イメージを生成するには、上記コマンドに追加パラメータを付けて使用できます。

    - ユーティリティに暗号化鍵と HMAC 鍵の生成を任せて暗号化::

        python mfg_gen.py generate samples/sample_config.csv samples/sample_values_singlepage_blob.csv Sample 0x3000 --keygen --key_protect_hmac --kp_hmac_keygen

    .. note:: ``<outdir>/keys/keys-<timestamp>.bin`` 形式の暗号化鍵と ``<outdir>/keys/hmac-keys-<timestamp>.bin`` 形式の HMAC 鍵が作成されます。

- ユーザー提供の HMAC 鍵でユーティリティに暗号化鍵を生成させて暗号化::

    python mfg_gen.py generate samples/sample_config.csv samples/sample_values_singlepage_blob.csv Sample 0x3000 --keygen --key_protect_hmac --kp_hmac_inputkey testdata/sample_hmac_key.bin

.. note:: HMAC 鍵および暗号化鍵のカスタムファイル名をパラメータで指定できます。

- 暗号化鍵を入力バイナリファイルとして指定して暗号化::

    python mfg_gen.py generate samples/sample_config.csv samples/sample_values_singlepage_blob.csv Sample 0x3000 --inputkey keys/sample_keys.bin

** 暗号化鍵のみを生成する:**

** 使い方**::
    python mfg_gen.py generate-key [OPTIONS]

** オプション引数**:
    .. list-table::
       :header-rows: 1
       :widths: 30 30

       * - Parameter
         - Description
       * - ``-h`` / ``--help``
         - ヘルプメッセージを表示して終了
       * - ``--keyfile KEYFILE``
         - 暗号化鍵ファイルの出力パス
       * - ``--outdir OUTDIR``
         - 作成ファイルの出力ディレクトリ （既定: カレントディレクトリ）
       * - ``--key_protect_hmac``
         - 指定時は HMAC ペリフェラルベースの NVS 暗号化鍵保護方式を使用 し、それ以外はフラッシュ暗号化ベースの既定方式を使用
       * - ``--kp_hmac_keygen``
         - HMAC ベース暗号化方式用の HMAC 鍵を生成
       * - ``--kp_hmac_keyfile KP_HMAC_KEYFILE``
         - HMAC 鍵ファイルの出力パス
       * - ``--kp_hmac_inputkey KP_HMAC_INPUTKEY``
         - NVS 暗号化鍵生成用の HMAC 鍵を含むファイル

以下のコマンドで暗号化鍵のみを生成できます::

    python mfg_gen.py generate-key

.. note:: ``<outdir>/keys/keys-<timestamp>.bin`` 形式の暗号化鍵が作成されます。タイムスタンプ形式は ``%m-%d_%H-%M`` です。出力先ファイル名を指定するには --keyfile 引数を使用してください。

HMAC ベース方式の暗号化鍵生成には、次のコマンドを使用できます:

- HMAC 鍵と NVS 暗号化鍵を生成::

    python mfg_gen.py generate-key --key_protect_hmac --kp_hmac_keygen

.. note:: ``<outdir>/keys/keys-<timestamp>.bin`` 形式の暗号化鍵と ``<outdir>/keys/hmac-keys-<timestamp>.bin`` 形式の HMAC 鍵が作成されます。

- HMAC 鍵を指定して NVS 暗号化鍵を生成::

    python mfg_gen.py generate-key --key_protect_hmac --kp_hmac_inputkey testdata/sample_hmac_key.bin

.. note:: HMAC 鍵および暗号化鍵のカスタムファイル名をパラメータで指定できます。

生成された暗号化鍵バイナリファイルは、デバイスごとに作成したファクトリイメージの暗号化にさらに使用できます。

``fileid`` 引数の既定の数値 1,2,3... は、マスター値 CSV ファイル内のデバイスインスタンス値を含む各行に対応します。

製造ユーティリティの実行中、指定した ``outdir`` ディレクトリに次のフォルダが作成されます:

- 生成されたバイナリファイル用 ``bin/``
- 生成された中間 CSV ファイル用 ``csv/``
- 暗号化ファクトリイメージ生成時の暗号化鍵用 ``keys/``

.. _esptool: https://github.com/espressif/esptool/#readme
