:orphan:

BR/EDR コントローラの機能設定
=============================

:link_to_translation:`en:[English]`

概要
----

{IDF_TARGET_NAME} は、Bluetooth Classic に **Orca BR/EDR Controller** を使います。機能は、ビルド時に :component_file:`bt/porting_btdm/controller/bredr/Kconfig.in` の Kconfig オプションで選択します。オプションは、次の 2 種類に分かれます。

- **機能オプション**: Link Manager （LM/LMP） の機能と、それを実装する HCI コマンドを有効または無効にします。無効にした機能はコントローラに登録されず、関連する HCI コマンドは **Unknown HCI Command** (``0x01``) を返します。
- **リソースとチューニングのオプション**: 接続数の上限、バッファ数、デフォルトの TX 電力、CCA などのパラメータを設定します。これら自体では、HCI コマンドを登録したり、登録を解除したりしません。

設定のパスは次のとおりです。

``Component config`` > ``Bluetooth`` > ``Controller Options`` > ``BR/EDR Controller Options`` （コンポーネント設定 > Bluetooth > コントローラのオプション > BR/EDR コントローラのオプション）

.. note::

    ESP-Bluedroid の HFP を有効にすると、``CONFIG_BT_CTRL_BR_EDR_MAX_SYNC_CONN`` のデフォルトは ``1`` になり、範囲は ``1`` から ``3`` に制限されます。HFP には、少なくとも 1 本の SCO/eSCO 接続が必要だからです。

BR/EDR を有効にしている場合 （``BR/EDR Only`` または ``Dual Mode``）、inquiry、ACL 接続、ペアリング、暗号化、sniff、ロールスイッチ、scan/page、AFH、EIR、情報取得といった標準コマンドは、下の任意の機能オプションを有効にしなくても使えます。

HCI の名前とオペコードは Bluetooth Core Specification に従います。表では、オペコードを Opcode Group Field （OGF） と Opcode Command Field （OCF） の組で示します。例えば ``0x01/0x0028`` です。Espressif のベンダーコマンドは OGF ``0x3F`` を使います。

機能オプション、LM の機能、HCI コマンド
---------------------------------------

.. list-table::
   :header-rows: 1
   :widths: 30 28 42

   * - Kconfig オプション
     - LM/LMP の機能
     - HCI コマンド （オペコード）
   * - ``CONFIG_BT_CTRL_BR_EDR_MAX_SYNC_CONN`` > 0
     - SCO リンク。eSCO （EV3）
     - | ``HCI_Setup_Synchronous_Connection`` (``0x01/0x0028``)
       | ``HCI_Accept_Synchronous_Connection_Request`` (``0x01/0x0029``)
       | ``HCI_Reject_Synchronous_Connection_Request`` (``0x01/0x002A``)
       | ``HCI_Enhanced_Setup_Synchronous_Connection`` (``0x01/0x003D``)
       | ``HCI_Enhanced_Accept_Synchronous_Connection_Request`` (``0x01/0x003E``)
       | ``HCI_Read_Voice_Setting`` (``0x03/0x0025``)
       | ``HCI_Write_Voice_Setting`` (``0x03/0x0026``)
       | ``HCI_Read_Synchronous_Flow_Control_Enable`` (``0x03/0x002E``)
       | ``HCI_Write_Synchronous_Flow_Control_Enable`` (``0x03/0x002F``)
   * - ``CONFIG_BT_CTRL_BR_EDR_ESCO_EV4_SUPP``
     - eSCO の EV4 パケットタイプ
     - 専用の HCI コマンドはありません。``HCI_Read_Local_Extended_Features`` (``0x04/0x0004``) に影響します。``CONFIG_BT_CTRL_BR_EDR_MAX_SYNC_CONN`` > 0 のときだけ表示されます。
   * - ``CONFIG_BT_CTRL_BR_EDR_ESCO_EV5_SUPP``
     - eSCO の EV5 パケットタイプ
     - 同上です。
   * - ``CONFIG_BT_CTRL_BR_EDR_ESCO_EV3_2_SUPP``
     - eSCO の 2-EV3 パケットタイプ
     - 同上です。
   * - ``CONFIG_BT_CTRL_BR_EDR_ESCO_EV3_3_SUPP``
     - eSCO の 3-EV3 パケットタイプ
     - 同上です。
   * - ``CONFIG_BT_CTRL_BR_EDR_ESCO_3_SLOTS_SUPP``
     - eSCO の 3 スロットパケットタイプ
     - 同上です。
   * - ``CONFIG_BT_CTRL_BR_EDR_HOLD_EN``
     - ホールドモード
     - | ``HCI_Hold_Mode`` (``0x02/0x0001``)
       | ``HCI_Read_Hold_Mode_Activity`` (``0x03/0x002B``)
       | ``HCI_Write_Hold_Mode_Activity`` (``0x03/0x002C``)
   * - ``CONFIG_BT_CTRL_BR_EDR_APB_EN``
     - Active Peripheral Broadcast （APB）。LM での truncated page 対応
     - APB だけの専用 HCI コマンドはありません。Truncated page/CSB 受信の HCI コマンドは、``CONFIG_BT_CTRL_BR_EDR_CPB_RX_EN`` によって登録されます。
   * - | ``CONFIG_BT_CTRL_BR_EDR_APB_EXT_EN``
       | + ``CONFIG_BT_CTRL_BR_EDR_APB_EXT_BCST_ENC_EN``
     - ブロードキャスト暗号化
     - ``HCI_Link_Key_Selection`` (``0x01/0x0017``)。``HCI_Master_Link_Key`` と同じです。
   * - | ``CONFIG_BT_CTRL_BR_EDR_APB_EXT_EN``
       | + ``CONFIG_BT_CTRL_BR_EDR_APB_EXT_PCA_EN``
     - ピコネットクロック調整 （PCA）
     - | ありません。クロック調整は LMP 上で伝送します。
   * - ``CONFIG_BT_CTRL_BR_EDR_CPB_TX_EN``
     - Synchronization Train （master）。Connectionless Peripheral Broadcast の送信
     - | ``HCI_Set_Connectionless_Peripheral_Broadcast`` (``0x01/0x0041``)
       | ``HCI_Start_Synchronization_Train`` (``0x01/0x0043``)
       | ``HCI_Set_Reserved_LT_ADDR`` (``0x03/0x0074``)
       | ``HCI_Delete_Reserved_LT_ADDR`` (``0x03/0x0075``)
       | ``HCI_Set_Connectionless_Peripheral_Broadcast_Data`` (``0x03/0x0076``)
       | ``HCI_Read_Synchronization_Train_Parameters`` (``0x03/0x0077``)
       | ``HCI_Write_Synchronization_Train_Parameters`` (``0x03/0x0078``)
   * - ``CONFIG_BT_CTRL_BR_EDR_CPB_RX_EN``
     - Synchronization scan。Connectionless Peripheral Broadcast の受信
     - | ``HCI_Truncated_Page`` (``0x01/0x003F``)
       | ``HCI_Truncated_Page_Cancel`` (``0x01/0x0040``)
       | ``HCI_Set_Connectionless_Peripheral_Broadcast_Receive`` (``0x01/0x0042``)
       | ``HCI_Receive_Synchronization_Train`` (``0x01/0x0044``)
   * - ``CONFIG_BT_CTRL_BR_EDR_LK_STORE_EN``
     - コントローラのリンクキー保存 （RAM のみ）
     - | ``HCI_Read_Stored_Link_Key`` (``0x03/0x000D``)
       | ``HCI_Write_Stored_Link_Key`` (``0x03/0x0011``)
       | ``HCI_Delete_Stored_Link_Key`` (``0x03/0x0012``)
   * - ``CONFIG_BT_CTRL_BR_EDR_TEST_MODE_EN``
     - テストモード
     - | ``HCI_Read_Loopback_Mode`` (``0x06/0x0001``)
       | ``HCI_Write_Loopback_Mode`` (``0x06/0x0002``)
       | ``HCI_Enable_Device_Under_Test_Mode`` (``0x06/0x0003``)
       | ``HCI_Write_Simple_Pairing_Debug_Mode`` (``0x06/0x0004``)
       | ``HCI_Write_Secure_Connections_Test_Mode`` (``0x06/0x000A``)
   * - ``CONFIG_BT_CTRL_BR_EDR_DTM_EN``
     - Direct Test Mode （DTM）
     - RF テスト用の Espressif 独自ベンダー HCI コマンドを有効にします （Bluetooth Core Spec の機能ではありません）。
   * - | ``CONFIG_BT_CTRL_BR_EDR_SAM_EN``
       | *（必要* ``CONFIG_IDF_EXPERIMENTAL_FEATURES`` *）*
     - Slot Availability Mask （SAM）
     - ありません。SAM は LMP の機能ビットだけでネゴシエートします。一部のみの実装であり、現在は ACL のエアタイムのスケジューリングに使われています。
   * - | ``CONFIG_BT_CTRL_BR_EDR_MWS_EN``
       | *（必要* ``CONFIG_BT_CTRL_BR_EDR_SAM_EN`` *）*
     - Mobile Wireless Standards （MWS） との共存
     - | ``HCI_Set_External_Frame_Configuration`` (``0x03/0x006F``)
       | ``HCI_Set_MWS_PATTERN_Configuration`` (``0x03/0x0073``)
       | 一部のみの実装で、対応しているのは上のコマンドだけです。

リソースとチューニングのオプション
----------------------------------

これらのオプションは、コントローラの容量と RF のデフォルトを設定します。これら自体では、LM の機能ビットや HCI コマンドテーブルを有効にしたり無効にしたりしません。

.. list-table::
   :header-rows: 1
   :widths: 36 64

   * - Kconfig オプション
     - 説明
   * - ``CONFIG_BT_CTRL_BR_EDR_MAX_ACL_CONN``
     - BR/EDR の ACL 接続の最大数です （1–7）。コントローラが維持できる ACL リンクの数を制限します。
   * - | ``CONFIG_BT_CTRL_BR_EDR_ACLU_TX_BUF_NB``
       | ``CONFIG_BT_CTRL_BR_EDR_DYNAMIC_ACLU_TX_BUF_NB``
       | ``CONFIG_BT_CTRL_BR_EDR_ACLU_RX_BUF_NB``
     - | ACL-U の TX/RX バッファ数です。
       | ``ACLU_TX_BUF_NB`` は ACL-U TX バッファの総数であり、``HCI_Read_Buffer_Size`` の応答に反映されます。
       | ``DYNAMIC_ACLU_TX_BUF_NB`` は、その総数から取り分ける数です。0 でない場合、その分のバッファはコントローラの初期化時ではなく、実行時に必要になったときにヒープから割り当てます。使わない動的バッファはメモリを節約しますが、必要になったときの割り当てでコントローラが遅くなることがあります。
       | ``ACLU_RX_BUF_NB`` は ACL-U RX バッファの数です。
   * - | ``CONFIG_BT_CTRL_BR_EDR_STATIC_SYNC_TX_BUF_NB``
       | ``CONFIG_BT_CTRL_BR_EDR_DYNAMIC_SYNC_TX_BUF_NB``
       | ``CONFIG_BT_CTRL_BR_EDR_STATIC_SYNC_RX_BUF_NB``
       | ``CONFIG_BT_CTRL_BR_EDR_SYNC_RX_BUF_NB_PER_LINK``
     - | SCO/eSCO の TX/RX バッファ数です。``CONFIG_BT_CTRL_BR_EDR_MAX_SYNC_CONN`` > 0 のときだけ表示されます。静的バッファ数のデフォルトは、同期接続の最大数に比例します。
       | 静的 TX バッファはコントローラの初期化時に割り当てられ、すべての同期リンクで共有されます。動的 TX バッファは、最初の同期リンクが確立されたときに割り当てられ、最後の同期リンクがバッファを解放したあとに解放されます。
       | ``SYNC_RX_BUF_NB_PER_LINK`` は、1 リンクあたりの平均 RX バッファ数です （静的と動的の合計）。静的 RX バッファが ``SYNC_RX_BUF_NB_PER_LINK`` × アクティブな同期リンク数より少ない場合、リンクの作成や切断に応じて RX プールが増減します。``0`` にすると、動的な同期 RX バッファを無効にします。
   * - ``CONFIG_BT_CTRL_BR_EDR_SCO_DATA_PATH_HCI``
     - SCO/eSCO のデフォルトのデータパスです。対応しているのは HCI だけで、PCM/I2S のルーティングはまだ利用できません。
   * - ``CONFIG_BT_CTRL_BR_EDR_RS_MAX_SLOT_RESTORE_EN``
     - | ロールスイッチ前の値に、TX の max slots と RX の max slots を戻します。デフォルトで有効です。
       | Bluetooth Core Specification は、ロールスイッチのときに max slots をリセットし、その後に再ネゴシエートすることを想定しています。したがって、このコントローラの動作は仕様に定められていません。Bluetooth 認証では、このオプションを無効にしてください。``CONFIG_BT_CLASSIC_BQB_ENABLED`` を有効にすると、デフォルトは無効になります。
   * - | ``CONFIG_BT_CTRL_BR_EDR_TX_CCA_ENABLED``
       | + ``CONFIG_BT_CTRL_BR_EDR_CCA_RSSI_THRESH``
     - TX の Clear Channel Assessment です。有効な場合、測定した信号が CCA のしきい値より強いと、コントローラはその送信を取り消すことがあります （単位: -1 dBm）。専用の HCI コマンドはありません。
   * - | ``CONFIG_BT_CTRL_BR_EDR_TX_PWR_ACL_MIN``
       | ``CONFIG_BT_CTRL_BR_EDR_TX_PWR_ACL_MAX``
       | ``CONFIG_BT_CTRL_BR_EDR_TX_PWR_PAGE``
       | ``CONFIG_BT_CTRL_BR_EDR_TX_PWR_PSCAN``
       | ``CONFIG_BT_CTRL_BR_EDR_TX_PWR_INQ``
       | ``CONFIG_BT_CTRL_BR_EDR_TX_PWR_ISCAN``
     - | ACL、Page、Page Scan、Inquiry、Inquiry Scan のデフォルト TX 電力です （dBm）。
       | チップが実際に対応する TX 電力の範囲は、関数 :cpp:func:`esp_bredr_tx_power_range_get` で取得できます。範囲外の値は拒否されます。
       | ACL リンクの電力は、ピアの LMP 電力制御リクエストに応じて調整できます。ACL の初期電力は ``TX_PWR_PAGE`` （Central） または ``TX_PWR_PSCAN`` （Peripheral） から取ります。可能なら、これらを ACL の最小値と最大値の範囲に収めてください。
   * - ``CONFIG_BT_CTRL_BR_EDR_DYNAMIC_TX_PWR_EN``
     - | :cpp:func:`esp_bredr_acl_dft_tx_power_range_set` と :cpp:func:`esp_bredr_acl_dft_tx_power_range_get` で、デフォルトの ACL TX 電力を動的に変更します。値の単位は dBm です。
       | 対応する範囲は :cpp:func:`esp_bredr_tx_power_range_get` で取得します。範囲外の値は拒否されます。
       | ``CONFIG_BT_CLASSIC_ENABLE_POWER_CTRL_VSC`` とは同時に有効にできません。そちらを有効にすると、このオプションは非表示になります。
       | :cpp:func:`esp_bredr_acl_dft_tx_power_range_set` を呼び出したあと、``HCI_Reset`` では以前のデフォルト ACL TX 電力の範囲に戻りません。この API で設定した範囲が保持されます。
   * - ``CONFIG_BT_CTRL_BR_EDR_TX_PWR_APB``
     - APB のデフォルト TX 電力です。``CONFIG_BT_CTRL_BR_EDR_APB_EN`` が有効なときに利用できます。
   * - | ``CONFIG_BT_CTRL_BR_EDR_TX_PWR_CPB``
       | ``CONFIG_BT_CTRL_BR_EDR_TX_PWR_STRAIN``
     - CPB 送信と Synchronization Train のデフォルト TX 電力です。``CONFIG_BT_CTRL_BR_EDR_CPB_TX_EN`` が有効なときに利用できます。

ベンダーイベント
----------------

.. list-table::
   :header-rows: 1
   :widths: 36 64

   * - Kconfig オプション
     - 関連する HCI ベンダーイベント
   * - ``CONFIG_BT_CTRL_BR_EDR_LEGACY_AUTH_VENDOR_EVT``
     - レガシー認証時の BIAS 攻撃の緩和に役立つ、Legacy Authentication Completed ベンダーイベントを有効にします。デフォルトで有効です。
