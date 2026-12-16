:orphan:

Bluetooth® A2DP API
===================

:link_to_translation:`en:[English]`

概要
----

A2DP （高度オーディオ配信プロファイル） は、Bluetooth 経由で、一方のデバイスからもう一方のデバイスへ高品質なオーディオをストリーミングできるようにします。主に、スマートフォン、コンピュータ、メディアプレーヤーなどのソースデバイスから、Bluetooth スピーカー、ヘッドホン、カーオーディオなどのシンクデバイスへオーディオをストリーミングする用途で使います。ユーザーは A2DP API を使って、オーディオストリームを送信または受信できます。

アプリケーション例
------------------

- :example:`bluetooth/bluedroid/classic_bt/a2dp_sink_stream` は、高度オーディオ配信プロファイル （A2DP） を使ってオーディオストリームを受信するオーディオシンクデバイスの実装方法を示します。この例では、オーディオストリームの出力に I2S を使う方法も示します。

- :example:`bluetooth/bluedroid/classic_bt/a2dp_source` は、A2DP API を使ってオーディオストリームを送信する方法を示します。

- :example:`bluetooth/bluedroid/classic_bt/a2dp_sink_stream_aac` は、A2DP シンクで AAC コーデックを使う方法を示します。

- :example:`bluetooth/bluedroid/classic_bt/a2dp_source_aac` は、A2DP ソースで AAC コーデックを使う方法を示します。

- :example:`bluetooth/bluedroid/coex/a2dp_gatts_coex` は、ESP-IDF の A2DP-GATTS_COEX デモを使って GATT サービスと A2DP プロファイルを作成する方法を示します。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/bluetooth/esp_a2dp.html>`_
