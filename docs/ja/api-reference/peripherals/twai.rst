ツーワイヤー自動車インターフェース（TWAI）
==========================================

:link_to_translation:`en:[English]`

本ドキュメントでは ESP-IDF の Two-Wire Automotive Interface（TWAI）コントローラドライバの機能を説明します。章構成は次のとおりです。

.. contents::
    :local:
    :depth: 2

概要
====

TWAI は自動車および産業用途向けに設計された ISO 11898-1 互換の CAN プロトコルです。11 ビット ID の標準フレームと 29 ビット ID の拡張フレームの両方をサポートします。メッセージ優先度付け、非損失仲裁、自動再送信、フォルト封じ込め機構を備えます。

.. only:: SOC_TWAI_FD_SUPPORTED

    {IDF_TARGET_NAME} には {IDF_TARGET_CONFIG_SOC_TWAI_CONTROLLER_NUM} 個の CAN FD コントローラ（CAN FD プロトコル互換。ESP-IDF では対応ドライバ名 TWAI）が統合されています。各コントローラはクラシック形式と ISO 11898-1 FD（CAN FD）形式フレームの送受信ができます。

.. only:: not SOC_TWAI_FD_SUPPORTED

    {IDF_TARGET_NAME} には CAN 2.0（Classic）互換の TWAI コントローラが {IDF_TARGET_CONFIG_SOC_TWAI_CONTROLLER_NUM} 個統合されています。FD 形式フレームは **サポートされず、エラーとして解釈されます。**

ハードウェアベースのフォルト耐性とマルチマスター構成により、TWAI ドライバは次のような用途に適しています。

- 電気ノイズの大きい環境での堅牢な通信バス
- 単一ノード故障に耐性を持つ、複数センサー／アクチュエータ間の長距離通信
- シングルマスター設計の不確実性を避ける分散型ローカルネットワーク
- 他通信プロトコルと併用するブリッジノード

はじめに
========

本節では TWAI ドライバの使い方を簡潔に説明します。単純な例で TWAI ノードインスタンスの作成、バス上の送受信、ドライバの安全な停止とアンインストールを示します。一般的な利用フローは次のとおりです。

.. image:: ../../../_static/diagrams/twai/base_flow.drawio.svg
    :align: center

ハードウェア接続
----------------

{IDF_TARGET_NAME} には内部 TWAI トランシーバは統合されていません。TWAI バスに接続するには外部トランシーバが必要です。外部トランシーバの型番はアプリケーションで使う物理層標準によります。例として ISO 11898-2 準拠には TJA105x トランシーバが使えます。

.. image:: ../../../_static/diagrams/twai/hw_connection.svg
    :alt: ESP32 to Transceiver Wiring
    :align: center

具体的には次のとおりです。

- 単一ノードテストでは、トランシーバを省略するため TX と RX ピンを直接短絡できます。
- BUS_OFF（任意）: TWAI コントローラが bus-off 状態になると低論理（0 V）を出力します。それ以外は高論理（3.3 V）のままです。
- CLK_OUT（任意）: コントローラのタイムクアンタクロック（ソースクロックの分周）を出力します。

TWAI ノードの作成と開始
-----------------------

まず TWAI インスタンスを作成します。次のコードはボーレート 200 kHz の TWAI ノード作成例です。

.. code:: c

    #include "esp_twai.h"
    #include "esp_twai_onchip.h"

    twai_node_handle_t node_hdl = NULL;
    twai_onchip_node_config_t node_config = {
        .io_cfg.tx = 4,             // TWAI TX GPIO pin
        .io_cfg.rx = 5,             // TWAI RX GPIO pin
        .bit_timing.bitrate = 200000,  // 200 kbps bitrate
        .tx_queue_depth = 5,        // Transmit queue depth set to 5
    };
    // Create a new TWAI controller driver instance
    ESP_ERROR_CHECK(twai_new_node_onchip(&node_config, &node_hdl));
    // Start the TWAI controller
    ESP_ERROR_CHECK(twai_node_enable(node_hdl));

TWAI インスタンス作成時は :cpp:type:`twai_onchip_node_config_t` で GPIO ピンやボーレートなどを設定する必要があります。これらがノードの動作を決めます。その後 :cpp:func:`twai_new_node_onchip` で新規インスタンスを作成します。戻り値は新規インスタンスのハンドルです。TWAI ハンドルは本質的に :cpp:type:`twai_node_handle_t` 型の内部 TWAI メモリオブジェクトへのポインタです。

:cpp:type:`twai_onchip_node_config_t` の追加設定フィールドと説明は次のとおりです。

- :cpp:member:`twai_onchip_node_config_t::clk_src`: コントローラが使うクロック源。サポート一覧は :cpp:type:`twai_clock_source_t` にあります。
- :cpp:member:`twai_onchip_node_config_t::bit_timing::sp_permill`: サンプルポイント位置。ssp_permill は二次サンプルポイント位置で、低 SNR 時のタイミング微調整に使えます。
- :cpp:member:`twai_onchip_node_config_t::data_timing`: FD フレームのデータフェーズのボーレートとサンプルポイント。FD 非対応コントローラでは無視されます。
- :cpp:member:`twai_onchip_node_config_t::fail_retry_cnt`: 送信失敗時の再試行回数。-1 は成功または bus-off まで無限再試行、0 は再試行なし（単発）、1 は 1 回再試行、以下同様。
- :cpp:member:`twai_onchip_node_config_t::intr_priority`: 割り込み優先度 [0:3]。大きいほど高優先度。
- :cpp:member:`twai_onchip_node_config_t::flags`: ドライバ動作を微調整するフラグ群。主なオプション:

    - :cpp:member:`twai_onchip_node_config_t::flags::enable_self_test`: セルフテストモード。送信時 ACK を確認せず、単一ノードテストに有用。
    - :cpp:member:`twai_onchip_node_config_t::flags::enable_loopback`: ループバック。自ノード送信メッセージを（フィルタ設定次第で）受信しつつバスへも送信。
    - :cpp:member:`twai_onchip_node_config_t::flags::enable_listen_only`: リッスンのみ。受信のみで、ACK やエラーフレームを含むドミナントビットは一切送信しません。
    - :cpp:member:`twai_onchip_node_config_t::flags::no_receive_rtr`: フィルタ使用時、ID パターン一致のリモートフレームを除外するか。
    - :cpp:member:`twai_onchip_node_config_t::flags::enable_scheduled_tx`: スケジュール送信。:cpp:member:`twai_onchip_node_config_t::timestamp_resolution_hz` が非ゼロである必要があります。

:cpp:func:`twai_node_enable` で TWAI コントローラを開始します。有効化後はバスに接続されメッセージ送信が可能になり、他ノードからの受信やバスエラー検出時にイベントを生成します。

対応する :cpp:func:`twai_node_disable` は即座にノードを停止しバスから切り離します。進行中の送信は中止されます。再び有効化したとき、キューに未送信があればドライバはすぐ新しい送信を試みます。

メッセージ送信
--------------

TWAI メッセージには複数種類があり、ヘッダで指定されます。典型的なデータフレームは主にヘッダとデータペイロードで、構造は次のイメージに近いです。

.. image:: ../../../_static/diagrams/twai/frame_struct.svg
    :align: center

メモリコピーによるオーバーヘッドを減らすため、TWAI ドライバはポインタでメッセージを渡します。非同期動作のため、:cpp:type:`twai_frame_t` と :cpp:member:`twai_frame_t::buffer` が指すメモリは送信が実際に完了するまで有効である必要があります。送信完了の確認方法は次のとおりです。

- :cpp:func:`twai_node_transmit_wait_all_done` ですべての送信完了を待つ。
- :cpp:member:`twai_event_callbacks_t::on_tx_done` コールバックを登録し、完了通知を受ける。

典型的なデータフレーム送信のコード例です。

.. code:: c

    uint8_t send_buff[8] = {0};
    twai_frame_t tx_msg = {
        .header.id = 0x1,           // Message ID
        .header.ide = true,         // Use 29-bit extended ID format
        .buffer = send_buff,        // Pointer to data to transmit
        .buffer_len = sizeof(send_buff),  // Length of data to transmit
    };
    ESP_ERROR_CHECK(twai_node_transmit(node_hdl, &tx_msg, 0));  // Timeout = 0: returns immediately if queue is full
    ESP_ERROR_CHECK(twai_node_transmit_wait_all_done(node_hdl, -1));  // Wait for transmission to finish

本例では :cpp:member:`twai_frame_t::header::id` でメッセージ ID を 0x01 に指定しています。メッセージ ID はアプリでメッセージ種別を示すほか、送信時のバス仲裁でも使われ、値が小さいほどバス上の優先度が高くなります。:cpp:member:`twai_frame_t::buffer` は送信データの格納アドレス、:cpp:member:`twai_frame_t::buffer_len` はその長さです。:cpp:func:`twai_node_transmit` はスレッドセーフで ISR からも呼べます。ISR から呼ぶと ``timeout`` は無視されブロックしません。

:cpp:member:`twai_frame_t::header::dlc` でもフレーム内データ長を指定できます。DLC（Data Length Code）は ISO 11898-1 定義に従い実データ長へマップされます。:cpp:func:`twaifd_dlc2len` または :cpp:func:`twaifd_len2dlc` で変換できます。dlc と buffer_len がともに非ゼロなら同じ長さを表す必要があります。

:cpp:type:`twai_frame_t` のその他の設定フィールドは次のとおりです。

- :cpp:member:`twai_frame_t::dlc`: Data Length Code。クラシックでは [0:8] が長さ [0:8]、FD では [0:15] が最大 64 バイト。
- :cpp:member:`twai_frame_t::header::ide`: 29 ビット拡張 ID 形式を使用。
- :cpp:member:`twai_frame_t::header::rtr`: データペイロードのないリモートフレーム。
- :cpp:member:`twai_frame_t::header::fdf`: FD 形式（最大 64 バイトデータ）。
- :cpp:member:`twai_frame_t::header::brs`: 送信時にデータフェーズ用の別ボーレートを使用。
- :cpp:member:`twai_frame_t::header::esi`: 受信フレームで送信ノードのエラー状態を示す。
- :cpp:member:`twai_frame_t::tx_queue_priority`: ローカル送信キュー優先度。詳細は `Transmit Queue Priority`_ を参照。

メッセージ受信
--------------

受信は受信イベントコールバック内で行う必要があります。コントローラ開始前に :cpp:member:`twai_event_callbacks_t::on_rx_done` で受信コールバックを登録してください。イベント発生時にコールバック経由で受信メッセージが届きます。受信コールバックの登録とコールバック内処理の例は次のとおりです。

受信イベントコールバックの登録（コントローラ開始前）:

.. code:: c

    twai_event_callbacks_t user_cbs = {
        .on_rx_done = twai_rx_cb,
    };
    ESP_ERROR_CHECK(twai_node_register_event_callbacks(node_hdl, &user_cbs, NULL));

コールバック内での受信:

.. code:: c

    static bool twai_rx_cb(twai_node_handle_t handle, const twai_rx_done_event_data_t *edata, void *user_ctx)
    {
        uint8_t recv_buff[8];
        twai_frame_t rx_frame = {
            .buffer = recv_buff,
            .buffer_len = sizeof(recv_buff),
        };
        if (ESP_OK == twai_node_receive_from_isr(handle, &rx_frame)) {
            // receive ok, do something here
        }
        return false;
    }

同様に、ドライバはポインタ渡しのため、受信前に :cpp:member:`twai_frame_t::buffer` と :cpp:member:`twai_frame_t::buffer_len` を設定する必要があります。

フレームタイムスタンプ
----------------------

TWAI ドライバは受信成功フレームごとに 64 ビットタイムスタンプを生成できます。ノード作成時に :cpp:member:`twai_onchip_node_config_t::timestamp_resolution_hz` を設定して有効化します。タイムスタンプは受信フレームの :cpp:member:`twai_frame_t::header::timestamp` に格納されます。:cpp:member:`twai_event_callbacks_t::on_tx_done` または :cpp:member:`twai_event_callbacks_t::on_state_change` のコールバックが登録されていると、ドライバはそれらのイベントを処理するときに同じ時間基準を採取し、:cpp:member:`twai_tx_done_event_data_t::timestamp` と :cpp:member:`twai_state_change_event_data_t::timestamp` で報告します。送信完了の場合、その採取値は送信したフレームには書き込まれません。送信フレームでは、:cpp:member:`twai_frame_t::header::timestamp` は :cpp:member:`twai_frame_t::header::trigger_time` と同じ格納場所です。

ノード時間はシステム時間を継承し、チップの電源投入から始まり、ノード存続中の停止／再開／BUS_OFF 状態の影響を受けません。

.. only:: SOC_TWAI_FD_SUPPORTED

    スケジュール送信
    --------------------

    {IDF_TARGET_NAME} の TWAI はトリガ時刻で送信フレームをスケジュールできます。ノード作成時に :cpp:member:`twai_onchip_node_config_t::flags::enable_scheduled_tx` を有効にし :cpp:member:`twai_onchip_node_config_t::timestamp_resolution_hz` を設定し、:cpp:func:`twai_node_transmit` 前に :cpp:member:`twai_frame_t::header::trigger_time` を設定します。トリガ時刻は受信フレームタイムスタンプと同じ時間基準です。

    .. code:: c

        twai_onchip_node_config_t node_config = {
            .io_cfg.tx = 4,
            .io_cfg.rx = 5,
            .bit_timing.bitrate = 500000,
            .timestamp_resolution_hz = 1000,  // 1 tick = 1 ms
            .tx_queue_depth = 4,
            .flags.enable_scheduled_tx = true,
        };

        twai_frame_t tx_msg = {
            .header.id = 0x10,
            .header.trigger_time = 2000,  // transmit when node timestamp reaches 2000 ticks
        };
        ESP_ERROR_CHECK(twai_node_transmit(node_hdl, &tx_msg, 0));

    .. note::

        送信準備完了時点でトリガ時刻を過ぎていれば、ドライバは直ちに送信を開始します。複数のスケジュールフレームがキューにある場合、ドライバはソフトウェア投入順で処理します。:cpp:member:`twai_frame_t::header::trigger_time` による並べ替えは行わないため、後から投入され早期トリガ時刻のフレームが先に投入されたフレームを追い越すことはできません。

ノードの停止と削除
------------------

TWAI ノードが不要になったら :cpp:func:`twai_node_delete` でソフトウェアとハードウェアリソースを解放してください。削除前に TWAI コントローラを停止していることを確認してください。

注意: ドライバ設計上、FreeRTOS タイマータスク内から削除関数を呼ばないでください。

高度な機能
==========

基本操作を理解したら、TWAI ドライバの高度な機能をさらに使えます。詳細なコントローラ設定とエラーフィードバックをサポートします。ドライバ機能の全体図は次のとおりです。

.. image:: ../../../_static/diagrams/twai/full_flow.drawio.svg
    :align: center

ISR からの送信
--------------

TWAI ドライバは割り込みサービスルーチン（ISR）からのメッセージ送信をサポートします。低レイテンシ応答やハードウェアタイマ起動の周期送信に有用です。例として ISR コンテキストで実行される ``on_tx_done`` コールバック内から新規送信を起動できます。

.. code:: c

    static bool twai_tx_done_cb(twai_node_handle_t handle, const twai_tx_done_event_data_t *edata, void *user_ctx)
    {
        // A frame has been successfully transmitted. Queue another one.
        // The frame and its data buffer must be valid until transmission is complete.
        static const uint8_t data_buffer[] = {1, 2, 3, 4};
        static const twai_frame_t tx_frame = {
            .header.id = 0x2,
            .buffer = (uint8_t *)data_buffer,
            .buffer_len = sizeof(data_buffer),
        };

        // The `twai_node_transmit` is safe to be called in an ISR context
        twai_node_transmit(handle, &tx_frame, 0);
        return false;
    }

.. note::
    ISR から :cpp:func:`twai_node_transmit` を呼ぶと ``timeout`` は無視されブロックしません。送信キューが満杯ならエラーで即戻ります。満杯時の処理はアプリの責任です。同様に ``twai_frame_t`` と ``buffer`` が指すメモリは送信完了まで有効である必要があります。完了フレームは :cpp:member:`twai_tx_done_event_data_t::done_tx_frame` ポインタで取得できます。

.. _Transmit Queue Priority:

送信キュー優先度
----------------

TWAI ドライバは :cpp:member:`twai_frame_t::tx_queue_priority` でローカル送信キューの優先度付けをサポートします。送信キューに複数フレームがある場合、``tx_queue_priority`` が大きいフレームが先にデキューされ送信開始されます。同じ優先度は投入順を維持します。

この優先度はドライバのローカル送信キューのみに作用し、TWAI バス上には送信されず、バス仲裁の代わりにはなりません。コントローラに複数のハードウェア送信バッファ（例: esp32c5 で 4 個）がある場合、既にキャッシュされたフレームは、後から投入された高優先度フレームで先取りされません。フレームがバスに到達した後の仲裁は依然としてフレーム ID により、ID が小さいほどバス優先度が高くなります。

ビットタイミングのカスタマイズ
------------------------------

他の非同期通信と異なり、TWAI コントローラは 1 ビット時間内で **Time Quanta（Tq）** 単位でカウントとサンプリングを行います。1 ビットあたりの Tq 数が最終ボーレートとサンプルポイント位置を決めます。信号品質が悪い場合は、要件に合わせて各タイミングセグメントを手動調整できます。1 ビット時間内の Tq は次図のように複数セグメントに分かれます。

.. image:: ../../../_static/diagrams/twai/bit_timing.svg
    :alt: Bit timing configuration
    :align: center

同期セグメント（sync）は 1 Tq 固定です。サンプルポイントは tseg1 と tseg2 の間にあります。Synchronization Jump Width（SJW）は同期のためビット時間を伸縮できる最大 Tq 数で、[1 : tseg2] の範囲です。クロック源をボーレートプリスケーラ（BRP）で割った値が 1 Tq です。全セグメントの合計が 1 ビット時間です。したがって次の式が成り立ちます。

- ボーレート（bitrate）:

.. math::

   \text{bitrate} = \frac{f_{\text{src}}}{\text{brp} \cdot (1 + \text{prop_seg} + \text{tseg}_1 + \text{tseg}_2)}

- サンプルポイント:

.. math::

   \text{sample_point} = \frac{1 + \text{prop_seg} + \text{tseg}_1}{1 + \text{prop_seg} + \text{tseg}_1 + \text{tseg}_2}

80 MHz クロック源でボーレート 500 Kbit/s、サンプルポイント 75% を設定するコード例です。

.. code:: c

    twai_timing_advanced_config_t timing_cfg = {
        .brp = 8,       // Prescaler set to 8, time quantum = 80M / 8 = 10 MHz (10M Tq)
        .prop_seg = 10, // Propagation segment
        .tseg_1 = 4,    // Phase segment 1
        .tseg_2 = 5,    // Phase segment 2
        .sjw = 3,       // Synchronization Jump Width
    };
    ESP_ERROR_CHECK(twai_node_reconfig_timing(node_hdl, &timing_cfg, NULL)); // Configure arbitration phase timing; NULL means FD data phase timing is not configured

タイミングセグメントを手動設定する際は、ハードウェアごとの各セグメントのサポート範囲に注意してください。:cpp:func:`twai_node_reconfig_timing` は仲裁フェーズと FD データフェーズのタイミングを同時または個別に設定できます。FD 非対応コントローラではデータフェーズ設定は無視されます。:cpp:type:`twai_timing_advanced_config_t` の追加フィールドは次のとおりです。

- :cpp:member:`twai_timing_advanced_config_t::clk_src` — クロック源。
- :cpp:member:`twai_timing_advanced_config_t::ssp_offset` — 二次サンプルポイント（SSP）が同期セグメントからオフセットされる Tq 数。

.. note::

    ``brp``、``prop_seg``、``tseg_1``、``tseg_2``、``sjw`` の組み合わせによって同じボーレートを実現できます。**伝播遅延、ノード処理時間、位相誤差** などを考慮し、バスの物理特性に基づいてタイミングパラメータを調整してください。

フィルタ設定
-------------

マスクフィルタ
^^^^^^^^^^^^^^

TWAI コントローラハードウェアは ID に基づきメッセージをフィルタし、ソフトウェアとハードウェアのオーバーヘッドを減らしてノード効率を高めます。特定メッセージをフィルタしたノードは **それらを受信しませんが、ACK は送信します**。

{IDF_TARGET_NAME} には {IDF_TARGET_CONFIG_SOC_TWAI_MASK_FILTER_NUM} 個のマスクフィルタがあります。いずれかのフィルタを通過したメッセージはノードが受信します。典型的な TWAI マスクフィルタは ID と MASK で設定します。

- ID: 期待するメッセージ ID（標準 11 ビットまたは拡張 29 ビット）。
- MASK: ID の各ビットのフィルタ規則:

    - '0' は対応ビットを無視（任意の値で通過）。
    - '1' は対応ビットが完全一致でなければ通過しない。
    - ID と MASK がともに `0` なら全ビットを無視し全フレームを受け入れる。
    - ID と MASK がともに最大値 `0xFFFFFFFF` ならフレームを受け入れない。

MASK の計算とフィルタ設定のコード例です。

.. code:: c

    twai_mask_filter_config_t mfilter_cfg = {
        .id = 0x10,         // 0b 000 0001 0000
        .mask = 0x7f0,      // 0b 111 1111 0000 — the upper 7 bits must match strictly, the lower 4 bits are ignored, accepts IDs of the form
                            // 0b 000 0001 xxxx (hex 0x01x)
        .is_ext = false,    // Accept only standard IDs, not extended IDs
    };
    ESP_ERROR_CHECK(twai_node_config_mask_filter(node_hdl, 0, &mfilter_cfg));   // Configure on filter 0

.. only:: not SOC_TWAI_FD_SUPPORTED

    デュアルフィルタモード
    ^^^^^^^^^^^^^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} はデュアルフィルタモードをサポートし、ハードウェアを 2 本の並列独立 16 ビットマスクフィルタとして設定できます。より多くの ID を受信できます。デュアルフィルタで 29 ビット拡張 ID をフィルタする場合、各フィルタは ID の上位 16 ビットのみフィルタし、下位 13 ビットはフィルタされません。:cpp:func:`twai_make_dual_filter` でデュアルフィルタを設定するコード例です。

    .. code:: c

        // filter 1 id/mask 0x020, 0x7f0, receive only std id 0x02x
        // filter 2 id/mask 0x013, 0x7f8, receive only std id 0x010~0x017
        twai_mask_filter_config_t dual_config = twai_make_dual_filter(0x020, 0x7f0, 0x013, 0x7f8, false); // id1, mask1, id2, mask2, no extend ID
        ESP_ERROR_CHECK(twai_node_config_mask_filter(node_hdl, 0, &dual_config));

.. only:: SOC_TWAI_FD_SUPPORTED

    レンジフィルタ
    ^^^^^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} にはマスクフィルタに加え 1 個のレンジフィルタがあります。:cpp:func:`twai_node_config_range_filter` で受信 ID 範囲を直接設定できます。詳細は次のとおりです。

    - :cpp:member:twai_range_filter_config_t::range_low を最小値 0、:cpp:member:twai_range_filter_config_t::range_high を最大値 0xFFFFFFFF にすると全メッセージを受信します。
    - 無効な範囲を設定するとメッセージは受信されません。

バスエラーと回復
----------------

TWAI コントローラは、バス干渉やフレーム形式に合わない破損フレームによるエラーを検出できます。送信・受信エラーカウンタ（TEC と REC）によるフォルト隔離機構を実装しています。カウンタ値がノードのエラー状態（Error Active、Error Warning、Error Passive、Bus Off）を決めます。継続的エラーのノードは最終的にバスから切り離されます。

- **Error Active**: TEC と REC がともに 96 未満ならアクティブエラー状態で通常動作します。バス通信に参加し、エラー検出時に **アクティブエラーフラグ** を送って積極的に報告します。
- **Error Warning**: TEC または REC のいずれかが 96 以上で両方 128 未満なら警告エラー状態です。エラーはあるかもしれませんが挙動は変わりません。
- **Error Passive**: TEC または REC のいずれかが 128 以上ならパッシブエラー状態です。バス通信は継続できますが、エラー検出時は **パッシブエラーフラグ** を 1 つだけ送ります。
- **Bus Off**: **TEC** が 256 以上なら bus off（オフライン）状態です。実質的に切断されバスに影響しません。ソフトウェアが回復を起動するまでオフラインのままです。

タスクから :cpp:func:`twai_node_get_info` でノード状態を取得できます。コントローラがエラーを検出すると :cpp:member:`twai_event_callbacks_t::on_error` が呼ばれ、エラーデータに詳細があります。

ノードのエラー状態が変わると :cpp:member:`twai_event_callbacks_t::on_state_change` が呼ばれ、アプリは遷移に応答できます。オフラインで回復が必要ならタスクコンテキストから :cpp:func:`twai_node_recover` を呼びます。**回復は即時ではありません。129 個の連続レセッシブビット（各 11 ビット）を検出した後にのみバスへ自動再接続します。**

回復完了時に再び :cpp:member:`twai_event_callbacks_t::on_state_change` が呼ばれ、状態は :cpp:enumerator:`TWAI_ERROR_BUS_OFF` から :cpp:enumerator:`TWAI_ERROR_ACTIVE` に変わります。回復したノードはすぐ送信を再開でき、送信キューに保留があればドライバは直ちに送信を開始します。

電源管理
--------

電源管理有効化（``CONFIG_PM_ENABLE``）時、スリープ前にクロック源が調整または無効化され、TWAI が誤動作する可能性があります。これを防ぐため、ドライバは内部で電源管理ロックを管理します。:cpp:func:`twai_node_enable` 時にロックを取得し、システムがスリープに入らず TWAI が動作し続けます。低消費電力状態を許すには :cpp:func:`twai_node_disable` でロックを解放します。スリープ中 TWAI コントローラも停止します。

.. only:: SOC_TWAI_SUPPORT_SLEEP_RETENTION

    スリープリテンションについて
    ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    {IDF_TARGET_NAME} は **ライトスリープ** 中に TWAI コントローラの電源を切って消費電力をさらに下げ、復帰後に自動復元できます。**ライトスリープ** 復帰後にアプリが TWAI を再設定する必要はありません。

    ライトスリープ中の周辺機器電源オフ（``CONFIG_PM_POWER_DOWN_PERIPHERAL_IN_LIGHT_SLEEP``）を有効にし、TWAI ノード初期化時に :cpp:member:`twai_onchip_node_config_t::flags::sleep_allow_pd` を ``true`` にするとこの機能が有効になります。そうでなければ **ライトスリープ** 中も TWAI コントローラは通電したままです。ライトスリープ時の消費電力削減に役立ちますが、レジスタ設定保存用の追加ストレージが必要です。

キャッシュ安全性
----------------

Flash 書き込み中、システムは Flash からの命令・データフェッチエラーを防ぐため一時的にキャッシュを無効にします。Flash 上の割り込みハンドラが応答しなくなることがあります。キャッシュ無効期間中も割り込みルーチンを動作させたい場合は TWAI ISR キャッシュ安全（``CONFIG_TWAI_ISR_CACHE_SAFE``）を有効にしてください。

.. note::

    このオプション有効時、**すべての割り込みコールバックとそのコンテキストデータは内部メモリに置く必要があります**。キャッシュ無効中は Flash から命令やデータをフェッチできないためです。

スレッド安全性
--------------

ドライバは公開 TWAI API すべてのスレッド安全性を保証します。追加の同期やロックなしに異なる RTOS タスクから安全に呼び出せます。

パフォーマンス
--------------

割り込み処理のリアルタイム性向上のため、TWAI ISR を IRAM に配置（``CONFIG_TWAI_ISR_IN_IRAM``）オプションがあります。有効時、TWAI ISR と受信処理は内部 RAM に置かれ、Flash からの命令フェッチによるレイテンシが減ります。

高性能送信が必要なアプリ向けに、送信関数を IRAM に配置（``CONFIG_TWAI_IO_FUNC_IN_IRAM``）オプションがあります。ユーザタスクから :cpp:func:`twai_node_transmit` を頻繁に呼ぶ時間クリティカルな用途に特に有効です。

.. note::

    ただし ISR が呼ぶユーザ定義コールバックとコンテキストデータは Flash に残る場合があります。Flash レイテンシを完全に排除するには、関数に :c:macro:`IRAM_ATTR`、データに :c:macro:`DRAM_ATTR` などで内部 RAM に配置してください。

リソース使用量
--------------

`idf-size <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-guides/tools/idf-size.html>`_ ツールで TWAI ドライバの Flash とメモリ使用量を確認できます。以下はテスト条件の例（ESP32-C6 ベース）です。

- コンパイラ最適化レベルはコードサイズ最小の ``-Os``。
- 既定ログレベルは ``ESP_LOG_INFO`` でデバッグ情報と性能のバランス。
- 次のドライバ最適化オプションは無効:

    - TWAI ISR を IRAM に配置（``CONFIG_TWAI_ISR_IN_IRAM``）— ISR は IRAM に配置されない。
    - TWAI ISR キャッシュ安全（``CONFIG_TWAI_ISR_CACHE_SAFE``）— キャッシュ安全オプション無効。

**以下のリソース使用量データは参考のみです。実際の値はターゲットチップにより異なります。**

+-----------------+------------+-------+------+-------+-------+-------+---------+-------+
| Component Layer | Total Size | DIRAM | .bss | .data | .text | Flash | .rodata | .text |
+=================+============+=======+======+=======+=======+=======+=========+=======+
| driver          | 7262       | 12    | 12   | 0     | 0     | 7250  | 506     | 6744  |
+-----------------+------------+-------+------+-------+-------+-------+---------+-------+
| hal             | 1952       | 0     | 0    | 0     | 0     | 0     | 0       | 1952  |
+-----------------+------------+-------+------+-------+-------+-------+---------+-------+
| soc             | 64         | 0     | 0    | 0     | 0     | 64    | 64      | 0     |
+-----------------+------------+-------+------+-------+-------+-------+---------+-------+

TWAI ISR を IRAM に配置（``CONFIG_TWAI_ISR_IN_IRAM``）有効時のリソース使用量:

+-----------------+------------+-------+------+-------+-------+-------+---------+-------+
| Component Layer | Total Size | DIRAM | .bss | .data | .text | Flash | .rodata | .text |
+=================+============+=======+======+=======+=======+=======+=========+=======+
| driver          | 7248       | 692   | 12   | 0     | 680   | 6556  | 506     | 6050  |
+-----------------+------------+-------+------+-------+-------+-------+---------+-------+
| hal             | 1952       | 1030  | 0    | 0     | 1030  | 922   | 0       | 922   |
+-----------------+------------+-------+------+-------+-------+-------+---------+-------+
| soc             | 64         | 0     | 0    | 0     | 0     | 0     | 64      | 0     |
+-----------------+------------+-------+------+-------+-------+-------+---------+-------+

各 TWAI ハンドルはヒープからおおよそ ``168`` + 4 * :cpp:member:`twai_onchip_node_config_t::tx_queue_depth` バイトを動的割り当てします。

その他の Kconfig オプション
---------------------------

- TWAI デバッグログの強制有効化（``CONFIG_TWAI_ENABLE_DEBUG_LOG``）: グローバルログレベルに関係なく TWAI ドライバのすべてのデバッグログを有効にします。デバッグ時により詳細なログを得られ、問題の特定と解決が容易になります。

アプリケーション例
==================

.. list::

    - :example:`peripherals/twai/twai_utils` は TWAI API でコマンドラインインターフェースを作り、フレーム送受信、フィルタ、監視、クラシック／FD 形式をサポートして TWAI ネットワークのテストとデバッグを行う方法を示します。
    - :example:`peripherals/twai/twai_error_recovery` は bus-off 状態からのノード回復と通信再開、バスエラー報告、ノード状態変化などのイベント情報を示します。
    - :example:`peripherals/twai/twai_network` は送信用とリッスン用の 2 ノードで、単発・一括データ送信とフィルタ設定による受信の使い方を示します。
    - :example:`peripherals/twai/cybergear` は TWAI 経由で XiaoMi CyberGear モータを制御する方法を示します。
    - :example:`peripherals/twai/usb_twai_adapter` は USB-CAN アダプタの作り方を示します。SocketCAN デバイスとして列挙されるか WebUSB デバイスとして列挙されるかは、menuconfig で設定した USB VID/PID によります。

API リファレンス
================

オンチップ TWAI API
-------------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/twai.html>`_

TWAI ドライバ API
-----------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/twai.html>`_

TWAI ドライバ型
---------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/twai.html>`_

TWAI HAL 型
-----------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/twai.html>`_
