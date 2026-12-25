ESP x509 証明書バンドル
=======================

:link_to_translation:`en:[English]`

概要
----

ESP x509 証明書バンドル API は、TLS サーバー検証用のカスタム x509 ルート証明書バンドルを組み込む簡単な方法を提供します。

バンドルには、Mozilla の NSS ルート証明書ストアのルート証明書がすべて含まれます。gen_crt_bundle.py の Python ユーティリティを使い、証明書のサブジェクト名と公開鍵をファイルに格納し、{IDF_TARGET_NAME} のバイナリへ埋め込みます。

バンドル生成時には、次のいずれかを選べます。

 * Mozilla の完全なルート証明書バンドル（130 以上の証明書を含む）。現在のバンドルは Thu Dec  3 04:12:02 2026 GMT に更新されています。
 * 最もよく使われるルート証明書名の事前選定フィルタリスト。証明書数は約 35 に減りますが、SSL 認証局の統計によると、絶対利用率は約 94%、市場シェアカバレッジは約 99% です。

さらに、証明書ファイルへのパス、または証明書を含むディレクトリを指定し、生成されるバンドルへ追加することもできます。

.. note::

    すべてのルート証明書を信頼するということは、いずれかの証明書が取り下げられた場合にリストを更新する必要があることを意味します。``cacrt_all.pem`` からの削除も含みます。

設定
----

設定の多くは menuconfig で行います。CMake が設定に従ってバンドルを生成し、埋め込みます。

 * ``CONFIG_MBEDTLS_CERTIFICATE_BUNDLE``：バンドルを自動的にビルドして付加します。
 * ``CONFIG_MBEDTLS_DEFAULT_CERTIFICATE_BUNDLE``：完全なルート証明書リストから、どの証明書を含めるかを決めます。
 * ``CONFIG_MBEDTLS_CUSTOM_CERTIFICATE_BUNDLE_PATH``：バンドルへ追加で埋め込む証明書のパスを指定します。

.. note::

    拡張子 ``.pem`` の PEM エンコード証明書と、拡張子 ``.der`` の DER エンコード証明書だけが解析されます。拡張子はファイルのエンコードと一致している必要があります。たとえば PEM エンコード証明書を ``.crt`` として保存したものは受け付けられません。``CONFIG_MBEDTLS_CUSTOM_CERTIFICATE_BUNDLE_PATH`` がほかの拡張子のファイルを直接指している場合、ビルドは失敗します。証明書ディレクトリ内にそのようなファイルがある場合はスキップされ、警告が出力されます。

ESP-TLS 使用時にバンドルを有効にするには、バンドル attach 関数への関数ポインタを渡します。

.. code-block:: c

    esp_tls_cfg_t cfg = {
         .crt_bundle_attach = esp_crt_bundle_attach,
    };

これは、ユーザーが有効化するまで証明書バンドルを埋め込まないようにするためです。

mbedTLS を直接使う場合は、セットアップ中に attach 関数を直接呼び出してバンドルを有効にできます。

.. code-block:: c

    mbedtls_ssl_config conf;
    mbedtls_ssl_config_init(&conf);

    esp_crt_bundle_attach(&conf);


.. _updating_bundle:

ルート証明書リストの生成
------------------------

ルート証明書リストは Mozilla の NSS ルート証明書ストアに由来し、`こちら <https://wiki.mozilla.org/CA/Included_Certificates>`_ で確認できます。

リストは、``mk-ca-bundle.pl`` スクリプトを実行してダウンロードおよび作成できます。このスクリプトは `curl <https://github.com/curl/curl>`_ の一部として配布されています。

別の方法として、curl の Web サイトから完成したリストを直接ダウンロードできます。`CA certificates extracted from Mozilla <https://curl.se/docs/caextract.html>`_

共通証明書バンドルは、w3techs の `SSL Survey <https://w3techs.com/technologies/overview/ssl_certificate>`_ から市場シェア 1% 超の認証局を選び、Mozilla の `Included CA Certificate List <https://ccadb.my.salesforce-sites.com/mozilla/IncludedRootCertificateReportCSVFormat>`_ からフィルタリスト ``cmn_crt_authorities.csv`` 用の証明書名を選んで作成しました。

証明書バンドルの更新
--------------------

バンドルはアプリへ埋め込まれ、OTA 更新とともに更新できます。ESP-IDF に同梱のバンドルより新しいバンドルを含めたい場合は、:ref:`crt_bundle_managed_component` で説明するとおり ``esp_crt_bundle_data`` コンポーネントを使うか、:ref:`updating_bundle` で説明したとおり Mozilla から証明書リストをダウンロードできます。

.. _crt_bundle_managed_component:

コンポーネントレジストリから最新の証明書バンドルを使う
------------------------------------------------------

ESP-IDF に同梱される証明書データは、ESP-IDF のリリースとともにだけ更新されます。ESP-IDF とは独立に最新のルート証明書リストを得るには、:example:`protocols/https_request` と同様に、プロジェクトのマニフェスト ``main/idf_component.yml`` へ `esp_crt_bundle_data <https://components.espressif.com/components/espressif/esp_crt_bundle_data>`_ コンポーネントを追加します。

.. code-block:: yaml

    dependencies:
      espressif/esp_crt_bundle_data: "^1.0.0"

このコンポーネントがビルドに含まれると、バンドルは ESP-IDF 内のデータではなく、その証明書データから生成され、設定手順はデータの取得元ディレクトリを表示します。上記のバンドルオプションは、共通証明書リストと ``CONFIG_MBEDTLS_CERTIFICATE_BUNDLE_DEPRECATED_LIST`` を含め、変わらず適用されます。

このコンポーネントはセマンティックバージョニングに従います。リストへ証明書が追加されたとき、共通証明書リストへ認証局が追加されたとき、または証明書が非推奨リストへ移されたときは、新しいマイナーバージョンになります。たとえば認証局の侵害のあとなど、セキュリティ上の理由で証明書が削除される場合は、非推奨リストへ移さずに削除され、これも新しいマイナーバージョンになります。非推奨リストから証明書が削除されたとき、または共通証明書リストから認証局が削除されたときは、新しいメジャーバージョンになります。そのため ``^1.0.0`` のようなキャレット範囲は、``idf.py update-dependencies`` で新しい証明書とセキュリティ上の削除を取り込み、ほかの信頼済み証明書は落としません。再現可能なビルドには、たとえば ``"=1.2.0"`` のように正確なバージョンを固定してください。

このコンポーネントは IDF Component Manager が取得します。たとえばコンポーネントマネージャーが無効なときなど、ビルドに含まれない場合は、ESP-IDF に同梱の証明書データが使われます。

バージョン方針、変更履歴、証明書データの入手元は、`esp_crt_bundle_data のリポジトリ <https://github.com/espressif/esp_crt_bundle_data>`_ を参照してください。

定期的な同期
------------

バンドルは、Mozilla の NSS ルート証明書ストアとの定期的な同期によって更新を維持します。上流バンドルで非推奨となった証明書は、互換性の理由で非推奨リストへ追加されます（ESP-IDF のマイナーまたはパッチリリース）。必要であれば、``CONFIG_MBEDTLS_CERTIFICATE_BUNDLE_DEPRECATED_LIST`` を有効にして非推奨証明書を既定のバンドルへ追加できます。非推奨証明書は、次の ESP-IDF メジャーリリースで削除（リセット）されます。

相互署名証明書のサポート
------------------------

概要
^^^^

設定オプション ``CONFIG_MBEDTLS_CERTIFICATE_BUNDLE_CROSS_SIGNED_VERIFY`` を有効にすると、ESP x509 証明書バンドル API は、相互署名ルート証明書を含む証明書チェーンの検証をサポートします。

この機能により、証明書チェーンに相互署名ルートが含まれる場合でも、バンドルから候補認証局 （CA） を動的に選べ、より広い範囲のサーバー証明書との相互運用性が向上します。

この機能を有効にすると、証明書検証は mbedTLS の既定動作と同等の方法で行われ、相互署名チェーンでも互換性のある堅牢な検証が可能です。

.. note::

    相互署名証明書のサポートを有効にすると、TLS ハンドシェイク中のピーク時ランタイムヒープ使用量が約 1 KB 増加します。これは一時的な割り当て（証明書検証中に構築される候補 CA 証明書）であり、ハンドシェイク完了後に解放されます。正確な量はサポートする最大 RSA 鍵サイズに比例します。一方でバンドルサイズが小さくなり、フラッシュ使用量は減ります。

要点:

- バンドルは動的 CA ストアとして動作し、ハンドシェイク中に候補ルート証明書を提供できます。
- 検証コールバックは証明書チェーンの発行者情報を使い、バンドルから一致するルート証明書を見つけて提供します。
- ルート CA 移行期など、相互署名が一般的な環境で特に有用です。

使い方
^^^^^^

プロジェクト設定で ``CONFIG_MBEDTLS_CERTIFICATE_BUNDLE_CROSS_SIGNED_VERIFY`` を有効にする以外に、アプリケーション側の追加変更は不要です。バンドルが TLS ハンドシェイク中に自動的に候補 CA を提供します。

.. note::

    ``CONFIG_MBEDTLS_CERTIFICATE_BUNDLE_CROSS_SIGNED_VERIFY`` を有効にすると、内部で ``MBEDTLS_X509_TRUSTED_CERT_CALLBACK`` を使用します。この場合、証明書バンドルが自動で管理するため、ユーザーが独自の信頼済み証明書コールバックを提供してはいけません。

アプリケーション例
------------------

- :example:`protocols/https_x509_bundle` は、検証用に 2 つのカスタム証明書を追加した証明書バンドルで、ESP-TLS を使いセキュアソケット接続を確立する方法を示します。

- :example:`protocols/https_request` は、ESP-TLS と既定のバンドルを使う HTTPS の例を示します。

- :example:`protocols/https_mbedtls` は、Mbed TLS と既定のバンドルを使う HTTPS の例を示します。

API リファレンス
----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/protocols/esp_crt_bundle.html>`_
