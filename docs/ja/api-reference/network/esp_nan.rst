Wi-Fi Aware\ :sup:`TM` (NAN)
===================================

:link_to_translation:`en:[English]`

Wi-Fi Aware\ :sup:`TM` または NAN （Neighbor Awareness Networking）は、Wi-Fi デバイスが近傍のサービスを発見するためのプロトコルです。通常、位置情報に基づくサービスはサーバーへ環境情報を問い合わせ、位置の把握は GPS やその他の位置推定手法に依存します。一方 NAN はサーバーへのリアルタイム接続、GPS、その他の測位を必要とせず、デバイス間の直接 Wi-Fi で情報を発見・交換します。NAN は Wi-Fi が密集した環境でも効果的にスケールし、近傍の人やサービスに関する情報を提供して Wi-Fi の接続性を補完します。

近傍にいる複数の NAN デバイスは NAN クラスタを形成し、相互に通信できます。NAN クラスタ内のデバイスは NAN サービスディスカバリプロトコルでサービスをアドバタイズ （Publish メソッド） したり、探索 （Subscribe メソッド） したりできます。サービスのマッチングはサービス名で行われ、マッチが見つかるとデバイスはメッセージを送るか、ピアと IPv6 データパスを確立できます。

{IDF_TARGET_NAME} は、サービスディスカバリとデータパスの両方をサポートするスタンドアロンモードで Wi-Fi Aware に対応しています。Wi-Fi Aware はまだ進化中のプロトコルです。詳細は Wi-Fi Alliance の `Wi-Fi Aware <https://www.wi-fi.org/discover-wi-fi/wi-fi-aware>`_ 公式ページを参照してください。Android 8 以降の多くの Android スマートフォンが Wi-Fi Aware に対応しています。Android 開発者向けの Wi-Fi Aware ガイドについては `Wi-Fi Aware <https://www.wi-fi.org/discover-wi-fi/wi-fi-aware>`_ を参照してください。

アプリケーションの例
--------------------

- :example:`wifi/wifi_aware/nan_console` は、NAN プロトコルを使って近傍のサービスを発見し、データパスを確立し、インターネットや AP 接続なしでデバイス間通信する方法を示します。NAN サービスの設定、サービスのパブリッシュ／サブスクライブ、メッセージ送信、データパスの開始／終了のコンソールコマンドを提供します。

- :example:`wifi/wifi_aware/nan_publisher` は、NAN プロトコルでサービスをパブリッシュし近傍の他デバイスへサービスをアドバタイズする方法と、サービスをサブスクライブしたデバイスへ応答する方法を示します。

- :example:`wifi/wifi_aware/nan_subscriber` は、NAN プロトコルで近傍に必要なサービスをパブリッシュしている他デバイスを発見し、メッセージ送信またはデータパス開始によって通信する方法を示します。

- :example:`wifi/wifi_aware/usd_publisher` は、軽量な NAN 非同期サービスディスカバリ （NAN-USD） プロトコルで NAN クラスタを形成せずに近傍デバイスへサービスをアドバタイズする方法を示します。USD の起動、サービスのパブリッシュ、フォローアップメッセージでサブスクライバへ応答し、ディスカバリー完了後にアイドル状態へ戻る流れを説明します。

- :example:`wifi/wifi_aware/usd_subscriber` は、軽量 NAN-USD プロトコルで近傍デバイスがアドバタイズするサービスを発見し、対話する方法を示します。USD ディスカバリーの有効化、サービスのサブスクライブ、フォローアップ交換の処理、セッション終了後のディスカバリー終了を扱います。

NAN セキュリティ
----------------

既定では NAN データパス （NDP） は平文でデータを運びます。NAN Security は NDP ハンドシェイク中にパブリッシャーとサブスクライバー間でペアワイズ鍵 （ND-PMK） を導出して NDP を暗号化します。2 つの方式がサポートされています:

- **パスフレーズ／PMK ベース （NCS-SK-128）**: 両ピアが帯域外でパスフレーズまたは生の 32 バイト PMK を共有します。スタンドアロン ESP-IDF で利用可能で、``CONFIG_ESP_WIFI_NAN_SECURITY`` が必要です。:doc:`/api-guides/wifi-security` を参照してください。
- ** ペアリングベース （NCS-PK-PASN-128）**: ピアは NAN ペアリングプロトコル （PASN） を実行して NPK／NIK を協調し、オプションでブートストラップ方式 （例: PIN コード） で認証します。``CONFIG_ESP_WIFI_NAN_PAIRING`` と **Wi-Fi Aware** 外部コンポーネント （``espressif/wifi_aware``） が必要です。これはスタンドアロン ESP-IDF には同梱されていません。`ESP Component Registry <https://components.espressif.com/components/espressif/wifi_aware/>`__ からプロジェクトに追加してください:

  .. code-block:: yaml

      dependencies:
        espressif/wifi_aware: "*"

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/network/esp_nan.html>`_
