構成オプションリファレンス
============================

:link_to_translation:`en:[English]`

.. _configuration-options-reference:

以降の各節では、Kconfig ファイルから自動生成された利用可能な ESP-IDF オプションの一覧を示します。オプション間の依存関係により、ここに列挙されている一部のオプションは、``menuconfig`` で既定では表示されない場合があります。

規約として、すべてのオプション名は大文字とアンダースコアです。Kconfig が ``sdkconfig`` および ``sdkconfig.h`` を生成するとき、オプション名には ``CONFIG_`` プレフィックスが付きます。Kconfig ファイルで ``ENABLE_FOO`` が定義され ``menuconfig`` で選択された場合、``sdkconfig`` と ``sdkconfig.h`` には ``CONFIG_ENABLE_FOO`` が定義されます。以下の各節でもソースコードと同様に、オプション名の前に ``CONFIG_`` を付けて記載します。

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/kconfig-reference.html>`_
