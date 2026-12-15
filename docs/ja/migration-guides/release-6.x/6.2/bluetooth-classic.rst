:orphan:

クラシック Bluetooth
========================

:link_to_translation:`en:[English]`

Bluedroid
-------------

    次の Bluedroid API が変わりました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_hf_defs.h`

        - 型 ``esp_hf_wbs_config_t`` は ``esp_hf_codec_mode_t`` に置き換わりました。新しい型は、ネゴシエートされたコーデック （CVSD、mSBC、または LC3-SWB） を表し、ワイドバンド音声のオン/オフを示すフラグではありません。``esp_hf_wbs_config_t`` は、``esp_hf_codec_mode_t`` の非推奨エイリアスとして残っています。

        - 列挙子の名前が変わりました。数値 0 / 1 / 2 は変わっていません。古い ``ESP_HF_WBS_*`` の名前は、新しい列挙子のエイリアスとなるマクロとして残っています。

            .. list-table::
               :header-rows: 1
               :widths: 40 40 20

               * - 旧列挙子
                 - 新列挙子
                 - 値
               * - ``ESP_HF_WBS_NONE``
                 - ``ESP_HF_CODEC_NONE``
                 - 0
               * - ``ESP_HF_WBS_NO``
                 - ``ESP_HF_CODEC_CVSD``
                 - 1
               * - ``ESP_HF_WBS_YES``
                 - ``ESP_HF_CODEC_MSBC``
                 - 2
               * - —
                 - ``ESP_HF_CODEC_LC3``
                 - 3

        - ``ESP_HF_WBS_NO`` または ``ESP_HF_WBS_YES`` を使う既存の ``switch`` 文と比較は、引き続きコンパイルできます。新しいコードでは、新しい名前を使ってください。

        - ``ESP_HF_CODEC_NONE`` は、コーデックがまだネゴシエートされていないこと、または優先設定がスタックの既定へ戻されたことを意味します。CVSD が使えないという意味ではありません。``ESP_HF_CODEC_CVSD`` は選択されたナローバンドコーデックであり、ワイドバンド音声が非対応である場合、無効である場合、またはリンクが mSBC / LC3 からフォールバックした場合のいずれでも、この値になります。

        - ``ESP_HF_CODEC_LC3`` は新しい値です。コーデック値で 3 要素のテーブルをインデックスするコードは、LC3 の要素か ``default`` 分岐を追加する必要があります。

        - ``esp_hf_codec_mode_t`` をケーパビリティのビットマップとして使わないでください。相手のコーデック能力は、``ESP_HF_BAC_RESPONSE_EVT`` の中で ``ESP_HF_CODEC_CAP_CVSD`` / ``ESP_HF_CODEC_CAP_MSBC`` / ``ESP_HF_CODEC_CAP_LC3`` として別に報告されます。

        - 確立した LC3-SWB リンクのために、オーディオ接続状態 ``ESP_HF_AUDIO_STATE_CONNECTED_LC3`` が追加されました。既存の ``ESP_HF_AUDIO_STATE_CONNECTED`` （CVSD） および ``ESP_HF_AUDIO_STATE_CONNECTED_MSBC`` と並びます。

        - ``ESP_HF_IND_TYPE_MAX`` と ``ESP_HF_AT_RESPONSE_CODE_MAX`` は、最後に定義された列挙子のあとに追加されます。既存の値は変わっていません。どちらかの列挙を ``switch`` し、``default`` 分岐がない場合、``-Werror=switch`` を有効にするとコンパイルに失敗します。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_hf_ag_api.h`

        - ``esp_hf_ag_set_codec()`` は ``esp_hf_codec_mode_t`` を取るようになりました。``ESP_HF_CODEC_CVSD``、``ESP_HF_CODEC_MSBC``、``ESP_HF_CODEC_LC3``、またはスタックの既定へ戻す ``ESP_HF_CODEC_NONE`` を渡してください。

        - ``ESP_HF_WBS_RESPONSE_EVT`` （``wbs_rep``）: フィールド ``codec`` は ``esp_hf_codec_mode_t`` になりました。フィールド名 ``codec`` は変わっていません。要求が成功したかを報告する ``status`` フィールド （``esp_bt_status_t``） が追加されました。

        - ``ESP_HF_BCS_RESPONSE_EVT`` （``bcs_rep``）: フィールド ``mode`` は ``esp_hf_codec_mode_t`` になりました。フィールド名 ``mode`` は変わっていません。

        - ``esp_hf_ag_init()`` は非推奨です。``esp_hf_ag_init_with_cfg()`` を使ってください。古い関数は引き続き HFP と HSP の両方を登録し、これは ``ESP_HF_AG_INIT_CONFIG_DEFAULT()`` と同じです。

        - HSP だけを登録するには ``service_mask`` を ``ESP_HF_AG_SERVICE_HSP`` に、HFP だけを登録するには ``ESP_HF_AG_SERVICE_HFP`` に設定してください。マスクが 0、または未知のビットがあると、``ESP_ERR_INVALID_ARG`` を返します。HSP だけの AG は、Headset Audio Gateway （ヘッドセットのオーディオゲートウェイ、UUID ``0x1112``） を公開します。相手は HSP ヘッドセットである必要があります。Bluedroid の HF クライアントと ``hfp_hf`` の例は、Hands-Free AG （ハンズフリー AG、UUID ``0x111F``） だけを検索するため、接続しません。

        - ``ESP_HF_CONNECTION_STATE_EVT`` （``conn_stat``） に ``peer_service`` が追加されました。開いたサービスについては ``ESP_HF_AG_SERVICE_HFP`` または ``ESP_HF_AG_SERVICE_HSP`` であり、SLC の接続時と切断時にも再び報告されます。オープンに失敗したときは 0 です。両方のサービスが登録されているとき、発信接続は HFP から HSP へフォールバックできるため、初期化したマスクでは接続したサービスを特定できません。

        - 発信、応答、拒否、終話、音量制御、およびオーディオの接続または切断は、HSP リンクでも引き続き使えます。これらの通話を処理している間も、スタックはインジケータ報告のような HFP 専用の結果を送ることがあります。それらの結果は破棄され、警告がログに残ります。呼び出し音と SCO 接続は変わっていません。

        - 次の呼び出しは HFP リンクだけに適用されます。HSP リンクでは要求は無視され、警告がログに残ります。対象は ``esp_hf_ag_ciev_report()``、``esp_hf_ag_cind_response()``、``esp_hf_ag_cops_response()``、``esp_hf_ag_clcc_response()``、``esp_hf_ag_cnum_response()`` です。``esp_hf_ag_set_codec()`` も HFP 専用です。HSP では ``ESP_HF_WBS_RESPONSE_EVT`` が失敗を報告します。``esp_hf_ag_vra_control()`` は、HSP リンクのとき、または相手が音声認識に対応していないとき、``+BVRA`` を送らず、警告がログに残ります。オーディオは、要求された状態に従って、引き続き接続または切断されます。

        - ``callback`` が NULL のとき、``esp_hf_ag_register_callback()`` は ``ESP_ERR_INVALID_ARG`` を返します。以前は ``ESP_FAIL`` を返していました。

        - ``value`` が ``ESP_HF_VR_STATE_ENABLED`` または ``ESP_HF_VR_STATE_DISABLED`` でない限り、``esp_hf_ag_vra_control()`` は ``ESP_ERR_INVALID_ARG`` を返します。

        - ``type`` が ``ESP_HF_VOLUME_CONTROL_TARGET_SPK`` または ``ESP_HF_VOLUME_CONTROL_TARGET_MIC`` でない限り、``esp_hf_ag_volume_control()`` は ``ESP_ERR_INVALID_ARG`` を返します。音量の範囲 0–15 は変わっていません。

        - ``response_code`` が ``[ESP_HF_AT_RESPONSE_CODE_OK, ESP_HF_AT_RESPONSE_CODE_MAX)`` の範囲外のとき、``esp_hf_ag_cmee_send()`` は ``ESP_ERR_INVALID_ARG`` を返します。定義済みの ``esp_hf_cme_err_t`` の値を渡してください。この列挙は疎です。

        - ``esp_hf_ag_unknown_at_send()`` は、NULL の ``unat`` を引き続き受け付け、既定の ERROR 結果を送ります。

        - ``ind_type`` が ``ESP_HF_IND_TYPE_CALL`` より小さい、または ``ESP_HF_IND_TYPE_MAX`` 以上のとき、``esp_hf_ag_ciev_report()`` は ``ESP_ERR_INVALID_ARG`` を返します。

        - 通話、コールセットアップ、ネットワーク、ローミング、または通話保留の引数が、それぞれの列挙の範囲外であるとき、``esp_hf_ag_cind_response()`` は ``ESP_ERR_INVALID_ARG`` を返します。信号とバッテリー残量は、0–5 の範囲外が以前から拒否されていました。

        - NULL のコールバックを除き、上記の引数は以前は転送され、呼び出しは ``ESP_OK`` を返していました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_a2dp_api.h`

        - ``ESP_A2D_MEDIA_CTRL_ACK_EVT`` （``media_ctrl_stat``） に ``conn_hdl`` が含まれるようになりました。確認応答の対象であるコマンドの A2DP 接続ハンドルです。

        - 切断とメディア制御は、ハンドルで接続を指定できます。ハンドルは、``ESP_A2D_CONNECTION_STATE_EVT`` で報告される ``conn_hdl`` です。以前の、アドレス指定の API とハンドルなしの API は残り、非推奨です。

            .. list-table::
               :header-rows: 1
               :widths: 50 50

               * - 非推奨 API
                 - 代替
               * - ``esp_a2d_sink_disconnect()``
                 - ``esp_a2d_sink_disconnect_by_handle()``
               * - ``esp_a2d_source_disconnect()``
                 - ``esp_a2d_source_disconnect_by_handle()``
               * - ``esp_a2d_media_ctrl()``
                 - ``esp_a2d_media_ctrl_by_handle()``

        - 接続中の A2DP 相手と一致しないハンドルは適用されません。メディア制御は ``ESP_A2D_MEDIA_CTRL_ACK_FAILURE`` を報告します。切断は無視されます。

        - ``callback`` が NULL のとき、``esp_a2d_register_callback()`` は ``ESP_ERR_INVALID_ARG`` を返します。以前は ``ESP_FAIL`` を返していました。

        - ``remote_bda`` が NULL のとき、``esp_a2d_sink_disconnect()`` と ``esp_a2d_source_disconnect()`` は ``ESP_ERR_INVALID_ARG`` を返します。以前は ``ESP_FAIL`` を返していました。

        - ``remote_bda`` が NULL のとき、``esp_a2d_sink_connect()`` と ``esp_a2d_source_connect()`` は ``ESP_ERR_INVALID_ARG`` を返します。以前は NULL のアドレスが ``memcpy`` に渡されていました。

        - ``esp_a2d_sink_set_active_device()`` は、``conn_hdl`` より前にスタックの状態を確認します。スタックが無効なとき、または非初期化の途中に不正なハンドルを渡すと、``ESP_ERR_INVALID_STATE`` を返します。以前は ``ESP_ERR_INVALID_ARG`` を返していました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_avrc_api.h`

        - ``*_by_handle`` の AVRCP コントローラ送信 API は、トランザクションラベル ``0`` から ``ESP_USER_AVRC_TRANS_LABEL_MAX`` （13） を受け付けます。ラベル ``14`` と ``15`` は、スタック用に予約されています （A2DP シンクのアクティブデバイスに対する再生と一時停止、Play/Pause）。これらの API に 14 または 15 を渡すと、``ESP_ERR_INVALID_ARG`` を返します。非推奨の送信 API は、引き続き ``0`` から ``ESP_AVRC_TRANS_LABEL_MAX`` （15） を受け付けます。

        - AVRCP の CT と TG のコールバックにある ``conn_hdl`` は、``esp_avrc_conn_hdl_t`` になりました。無効値は ``ESP_AVRC_INVALID_CONN_HDL`` です。以前は ``esp_a2d_conn_hdl_t`` であり、同じ相手の A2DP 接続から埋められていました。AVRCP が A2DP より先に接続したとき、``ESP_AVRC_CT_CONNECTION_STATE_EVT`` は ``conn_hdl`` として 0 を報告することがよくありました。相手に一致する A2DP リンクがないとき、応答イベントも 0 を報告していました。

        - ハンドルは、``ESP_AVRC_CT_CONNECTION_STATE_EVT`` または ``ESP_AVRC_TG_CONNECTION_STATE_EVT`` で報告される ``conn_hdl`` になりました。A2DP には依存しません。セッションスロット （通常は ``1`` から ``N``） について、そのスロットの切断と再接続をまたいでも同じ値のままです。``remote_bda`` と組にして使ってください。切断のあと、別の相手が同じスロットと同じハンドルを再利用できます。カバーアート （Cover Art） のコールバックは ``conn_hdl`` を持たず、変わっていません。

        - ``esp_avrc_ct_send_*_by_handle()`` と ``esp_avrc_tg_send_rn_rsp_by_handle()`` は、このハンドルを取ります。``ESP_AVRC_INVALID_CONN_HDL`` を渡すと ``ESP_ERR_INVALID_ARG`` を返します。A2DP の ``conn_hdl`` は有効な引数ではありません。ハンドルなしの非推奨の送信 API は変わっていません。アクティブな A2DP 相手の AVRCP セッションに作用し、アクティブな相手がいないときは、最初に接続した AVRCP セッションに作用します。それらの API だけを使い、``conn_hdl`` を読まないコードは、変更する必要はありません。

        - :example:`bluetooth/bluedroid/classic_bt/a2dp_source` と :example:`bluetooth/bluedroid/classic_bt/a2dp_source_aac` は、AVRCP のハンドルを A2DP のハンドルとは別に保存します。

          .. code-block:: c

              // Before: the A2DP handle was passed to AVRCP. It was often 0 until A2DP connected.
              esp_avrc_ct_send_get_rn_capabilities_cmd_by_handle(s_a2d_conn_hdl, tl);

              // After: keep the handle from the AVRCP connection callback.
              case ESP_AVRC_CT_CONNECTION_STATE_EVT:
                  s_avrc_conn_hdl = rc->conn_stat.connected ?
                      rc->conn_stat.conn_hdl : ESP_AVRC_INVALID_CONN_HDL;
                  if (rc->conn_stat.connected) {
                      esp_avrc_ct_send_get_rn_capabilities_cmd_by_handle(s_avrc_conn_hdl, tl);
                  }
                  break;

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_spp_api.h`

        - ``ESP_SPP_MODE_CB`` の ``esp_spp_write()`` は、バッファ全体を送信バッファへコピーし、すぐに戻ります。``ESP_OK`` は、データがキューに入ったことを意味し、送信済みという意味ではありません。``len`` が TX バッファに決して収まらない場合、呼び出しは ``ESP_ERR_INVALID_SIZE`` を返し、何もキューに入れません。``ESP_ERR_INVALID_SIZE`` については、バッファが縮まないため、``ESP_SPP_CONG_EVT`` を待っても役に立ちません。``len`` は収まるが空きが小さい場合、呼び出しは ``ESP_ERR_NO_MEM`` を返し、何もキューに入れません。そのバッファを再試行するのは、``cong`` が ``false`` の ``ESP_SPP_CONG_EVT`` のあとだけにしてください。``ESP_OK`` のあと、同じバッファを再び渡さないでください。スタック内部でその後に失敗しても、キューに入ったデータは保持され、再送の理由にはなりません。

        - ``ESP_SPP_CONG_EVT`` は、TX バッファの輻輳が解けたときだけを表します。``cong`` は常に ``false`` です。輻輳に入ったことは、``esp_spp_write()`` が返す ``ESP_ERR_NO_MEM`` で分かります。``cong == true`` を待つコードや、すべての ``ESP_SPP_CONG_EVT`` を書き込み停止の合図として扱うコードは、更新してください。

        - ``ESP_SPP_WRITE_EVT`` は、相手の MTU 以下の 1 チャンクが RFCOMM へ渡されたことを報告します。``status`` は ``ESP_SPP_SUCCESS`` です。渡しに失敗したことは、このイベントでは報告されません。``write.cong`` は、次のパケットを送るかどうかの判断に引き続き使えます。このイベントから同じバッファを再送しないでください。

        - ``esp_spp_cb_param_t.write.cong`` は、TX バッファの輻輳を報告します。RFCOMM の輻輳は報告しなくなりました。``cong`` が ``false`` の ``ESP_SPP_WRITE_EVT`` のあとだけ次のパケットを送る方法は、引き続き動作しますが、推奨しません。``esp_spp_write()`` の戻り値と ``ESP_SPP_CONG_EVT`` を優先してください。

        - ``esp_spp_cfg_t::tx_buffer_size`` は、``ESP_SPP_MIN_TX_BUFFER_SIZE`` （100） から ``ESP_SPP_MAX_TX_BUFFER_SIZE`` （``ESP_SPP_MAX_MTU * 10``） までである必要があります。0 は両方のモードで受け付けられます。``esp_spp_enhanced_init()`` は ``ESP_SPP_DEFAULT_TX_BUFFER_SIZE`` を使い、警告をログに残します。この範囲外の、0 以外のサイズは ``ESP_ERR_INVALID_ARG`` を返します。``BT_SPP_DEFAULT_CONFIG()`` は VFS モード、``BT_SPP_CB_MODE_DEFAULT_CONFIG()`` はコールバックモードです。どちらも ``ESP_SPP_DEFAULT_TX_BUFFER_SIZE`` を使い、現在これは最大値と同じです。

        - 開いている各 SPP 接続は、Bluedroid 内部に ``tx_buffer_size`` バイトの送信バッファを割り当てます。``ESP_SPP_DEFAULT_TX_BUFFER_SIZE`` は現在 9900 バイトです。接続が最大 8 本のとき、コールバックモードのアプリケーションで使える内部 RAM は、このバッファが割り当てられていなかった以前より少なくなります。

        - ``ESP_SPP_MODE_VFS`` の ``write()`` は、データがキューに入るまで引き続きブロックします。VFS のアプリケーションは、``ESP_SPP_CONG_EVT`` も ``ESP_SPP_WRITE_EVT`` も処理しません。``tx_buffer_size`` が 0 のときは既定値を使い、それ以外の値は上記の範囲内である必要があります。

        - :example:`bluetooth/bluedroid/classic_bt/bt_spp_initiator` は、``ESP_SPP_OPEN_EVT`` でタスクを作り、``esp_spp_write()`` をループします。``ESP_ERR_NO_MEM`` のときは、``cong == false`` の ``ESP_SPP_CONG_EVT`` までそのタスクがブロックします。``ESP_SPP_CLOSE_EVT`` でタスクが停止し、タスクは自分自身を削除します。

          .. code-block:: c

              // Before: the next write was started from ESP_SPP_WRITE_EVT,
              // and ESP_SPP_CONG_EVT reported both congested and uncongested.
              case ESP_SPP_WRITE_EVT:
                  esp_spp_write(param->write.handle, len, data);
                  break;
              case ESP_SPP_CONG_EVT:
                  if (!param->cong.cong) {
                      esp_spp_write(param->cong.handle, len, data);
                  }
                  break;

              // After: write from the application task. ESP_OK means queued.
              // ESP_ERR_NO_MEM waits for the uncongest event, then retries this buffer.
              esp_err_t err = esp_spp_write(handle, len, data);
              if (err == ESP_ERR_NO_MEM) {
                  // block until ESP_SPP_CONG_EVT with cong == false
              }
              // ESP_SPP_WRITE_EVT only reports that a chunk was submitted to RFCOMM.

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_hf_client_api.h`

        - ``callback`` が NULL のとき、``esp_hf_client_register_callback()`` は ``ESP_ERR_INVALID_ARG`` を返します。以前は ``ESP_FAIL`` を返していました。

        - ``type`` が ``ESP_HF_VOLUME_CONTROL_TARGET_SPK`` または ``ESP_HF_VOLUME_CONTROL_TARGET_MIC`` でない限り、``esp_hf_client_volume_update()`` は ``ESP_ERR_INVALID_ARG`` を返します。音量の範囲 0–15 は変わっていません。

        - ``location`` が 1 未満のとき、``esp_hf_client_dial_memory()`` は ``ESP_ERR_INVALID_ARG`` を返します。

        - ``chld`` が ``ESP_HF_CHLD_TYPE_REL`` から ``ESP_HF_CHLD_TYPE_PRIV_X`` の範囲外であるとき、または ``ESP_HF_CHLD_TYPE_REL_X`` か ``ESP_HF_CHLD_TYPE_PRIV_X`` で ``idx`` が 1 未満のとき、``esp_hf_client_send_chld_cmd()`` は ``ESP_ERR_INVALID_ARG`` を返します。

        - ``btrh`` が ``ESP_HF_BTRH_CMD_HOLD`` から ``ESP_HF_BTRH_CMD_REJECT`` の範囲外のとき、``esp_hf_client_send_btrh_cmd()`` は ``ESP_ERR_INVALID_ARG`` を返します。

        - 不正な音量の対象、メモリダイヤルの位置、CHLD コマンド、または BTRH コマンドは、以前は ``ESP_OK`` で受け付けられたあと、スタック内で破棄されていました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_l2cap_bt_api.h`

        - ``callback`` が NULL のとき、``esp_bt_l2cap_register_callback()`` は ``ESP_ERR_INVALID_ARG`` を返します。以前は ``ESP_FAIL`` を返していました。

        - ``(psm & 0x0101) != 0x0001`` のとき （PSM が偶数であるか、ビット 8 が立っているとき）、``esp_bt_l2cap_connect()`` と ``esp_bt_l2cap_start_srv()`` は ``ESP_ERR_INVALID_ARG`` を返します。``esp_bt_l2cap_connect()`` は、相手アドレスが NULL のときも、引き続き ``ESP_ERR_INVALID_ARG`` を返します。``esp_bt_l2cap_stop_srv()`` は PSM を引き続き転送し、``0`` は ``esp_bt_l2cap_stop_all_srv()`` と同じく、すべてのサーバを停止します。接続またはサーバ開始に渡した不正な PSM は、以前は転送され、呼び出しは ``ESP_OK`` を返していました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_spp_api.h`

        - ``remote_scn`` が 0、または ``ESP_SPP_MAX_SCN`` （31） 以上のとき、あるいは ``role`` が ``ESP_SPP_ROLE_MASTER`` でも ``ESP_SPP_ROLE_SLAVE`` でもないとき、``esp_spp_connect()`` は ``ESP_ERR_INVALID_ARG`` を返します。NULL の相手アドレスは、以前から拒否されていました。

        - ``local_scn`` が ``ESP_SPP_MAX_SCN`` 以上のとき、または ``role`` がマスターでもスレーブでもないとき、``esp_spp_start_srv()`` と ``esp_spp_start_srv_with_cfg()`` は ``ESP_ERR_INVALID_ARG`` を返します。``local_scn`` が 0 のときは、引き続きスタックにサーバチャネルの割り当てを求めます。これらの値は以前は転送され、呼び出しは ``ESP_OK`` を返していました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_sdp_api.h`

        - ``callback`` が NULL のとき、``esp_sdp_register_callback()`` は ``ESP_ERR_INVALID_ARG`` を返します。以前は ``ESP_FAIL`` を返していました。

        - ``bd_addr`` が NULL のとき、または ``uuid.len`` が ``ESP_UUID_LEN_16``、``ESP_UUID_LEN_32``、``ESP_UUID_LEN_128`` のいずれでもないとき、``esp_sdp_search_record()`` は ``ESP_ERR_INVALID_ARG`` を返します。以前は NULL のアドレスで ``memcpy`` がフォルトしていました。サポートされない長さは転送され、呼び出しは ``ESP_OK`` を返していました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_pbac_api.h`

        - ``callback`` が NULL のとき、``esp_pbac_register_callback()`` は ``ESP_ERR_INVALID_ARG`` を返します。以前は ``ESP_FAIL`` を返していました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_gap_bt_api.h`

        - ``remote_addr`` が NULL のとき、``esp_bt_gap_read_rssi_delta()`` と ``esp_bt_gap_read_acl_real_rssi()`` は ``ESP_ERR_INVALID_ARG`` を返します。以前は NULL のアドレスが ``memcpy`` に渡されていました。

        - ``esp_bt_gap_get_profile_status()`` は、``profile_status`` より前にスタックの状態を確認します。スタックが無効で ``profile_status`` が NULL のとき、``ESP_ERR_INVALID_STATE`` を返します。以前は ``ESP_ERR_INVALID_ARG`` を返していました。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_bt_device.h`

        - ``ESP_BT_DEV_COEX_TYPE_MAX`` が末尾に追加されました。``ESP_BT_DEV_COEX_TYPE_BLE`` と ``ESP_BT_DEV_COEX_TYPE_BT`` の値はそのままです。``default`` 分岐のない ``switch`` は、新しい HFP の列挙子と同じ対応が必要です。

        - ``type`` が ``ESP_BT_DEV_COEX_TYPE_BLE`` より小さい、または ``ESP_BT_DEV_COEX_TYPE_MAX`` 以上のとき、``esp_bt_dev_coex_status_config()`` は ``ESP_ERR_INVALID_ARG`` を返します。これらの値は以前は転送されていました。

        - ``file_path`` が NULL のとき、``esp_bt_config_file_path_get()`` と ``esp_bt_config_file_path_update()`` は ``ESP_ERR_INVALID_ARG`` を返します。以前は ``ESP_FAIL`` を返していました。パス長が ``NVS_NS_NAME_MAX_SIZE`` 以上のとき、``esp_bt_config_file_path_update()`` は引き続き ``ESP_FAIL`` を返します。

    - :component_file:`/bt/host/bluedroid/api/include/api/esp_pan_api.h`

        - ``ESP_PAN_OPENING_EVT`` と、``esp_pan_cb_param_t`` の ``opening`` メンバーは削除されました。``case ESP_PAN_OPENING_EVT:`` というラベルは、コンパイルできなくなりました。その分岐を削除してください。以前 ``param->opening`` から読んでいた相手アドレスと接続ハンドルは、``ESP_PAN_OPEN_EVT`` の ``param->open.remote_bda`` と ``param->open.handle`` として報告されます。

        - ESP-IDF v6.2 では、``ESP_PAN_OPENING_EVT`` は 3、``ESP_PAN_OPEN_EVT`` は 4 です。削除のあと、``ESP_PAN_OPEN_EVT`` は 3 になり、それ以降の各列挙子は 1 小さくなります。数値 3 で ``switch`` するコードは、いま ``ESP_PAN_OPEN_EVT`` を処理します。列挙子名で ``switch`` してください。同じずれは、``ESP_PAN_CLOSE_EVT`` とその後のすべてのイベントに当てはまります。

        - まだ接続を開いている途中であることは、単独のイベントでは報告されなくなりました。完了しないオープンは、``status`` が ``ESP_PAN_FAILURE`` である ``ESP_PAN_OPEN_EVT`` としてだけ報告されます。接続が完了したときは、``ESP_PAN_SUCCESS`` の ``ESP_PAN_OPEN_EVT`` が引き続き報告されます。

    関数シグネチャは変わっていません。もともと有効だった引数は、要求が送られたとき、引き続き ``ESP_OK`` を返します。結果が ``ESP_OK`` かどうかだけを調べるコードは、変更する必要はありません。NULL ポインタの失敗を ``ESP_FAIL`` として扱うコードは、``ESP_ERR_INVALID_ARG`` も受け付ける必要があります。

    置き換えの例:

    .. code-block:: c

        // Before
        esp_hf_ag_set_codec(bda, ESP_HF_WBS_YES);
        if (param->bcs_rep.mode == ESP_HF_WBS_NO) { /* CVSD */ }

        // After
        esp_hf_ag_set_codec(bda, ESP_HF_CODEC_MSBC);
        if (param->bcs_rep.mode == ESP_HF_CODEC_CVSD) { /* CVSD */ }
        else if (param->bcs_rep.mode == ESP_HF_CODEC_LC3) { /* LC3-SWB */ }

        // Before
        esp_hf_ag_init();

        // After: both services, same as the deprecated function
        esp_hf_ag_cfg_t cfg = ESP_HF_AG_INIT_CONFIG_DEFAULT();
        esp_hf_ag_init_with_cfg(&cfg);

        // After: HSP only
        cfg.service_mask = ESP_HF_AG_SERVICE_HSP;
        esp_hf_ag_init_with_cfg(&cfg);
