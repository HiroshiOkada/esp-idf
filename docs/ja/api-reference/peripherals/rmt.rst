リモートコントロール送受信機（RMT）
===================================

:link_to_translation:`en:[English]`

はじめに
--------

RMT（Remote Control Transceiver、リモートコントロール送受信機）ペリフェラルは、赤外線の送受信機として動作するように設計されました。ただし、データ形式が柔軟なため、RMT はほかの多くの種類の信号を送受信する、汎用の送受信機へも拡張できます。ネットワークの階層から見ると、RMT のハードウェアは物理層とデータリンク層の両方を含みます。物理層は、通信媒体とビット信号の表現を定義します。データリンク層は、RMT フレームの形式を定義します。フレーム内の最小データ単位は **RMT シンボル** と呼ばれ、ドライバーでは :cpp:type:`rmt_symbol_word_t` で表します。

{IDF_TARGET_NAME} の RMT ペリフェラルには、複数のチャネルがあります [1]_。各チャネルは、送信側または受信側として独立に設定できます。

通常、RMT ペリフェラルは次の用途に使えます。

- 任意の IR プロトコル（たとえば NEC）で、赤外線信号を送信または受信する
- 汎用のシーケンス生成器として使う
- 有限回または無限回の、ハードウェア制御ループで信号を送信する
- 複数チャネルで同時に送信する
- キャリアを出力信号へ変調する、または入力信号からキャリアを復調する

RMT シンボルの構成
^^^^^^^^^^^^^^^^^^

RMT のハードウェアは、独自のパターン、すなわち **RMT シンボル** でデータを定義します。下の図は、RMT シンボルのビットフィールドを示します。各シンボルは、2 つの値の組を 2 つ持ちます。組の 1 つ目の値は 15 ビットで、RMT の tick 単位での信号の持続時間を表します。組の 2 つ目の値は 1 ビットで、信号の論理レベル、つまり High または Low を表します。

.. packetdiag:: /../_static/diagrams/rmt/rmt_symbols.diag
    :caption: RMT シンボルの構造（L は信号レベル）
    :align: center

RMT トランスミッターの概要
^^^^^^^^^^^^^^^^^^^^^^^^^^

RMT の TX チャネルのデータ経路と制御経路を、下の図に示します。

.. blockdiag:: /../_static/diagrams/rmt/rmt_tx.diag
    :caption: RMT トランスミッターの概要
    :align: center

ドライバーはユーザーのデータを RMT のデータ形式へエンコードし、RMT トランスミッターはそのエンコード結果に従って波形を生成できます。高周波のキャリア信号を変調してから、GPIO パッドへ配線することもできます。

RMT レシーバーの概要
^^^^^^^^^^^^^^^^^^^^

RMT の RX チャネルのデータ経路と制御経路を、下の図に示します。

.. blockdiag:: /../_static/diagrams/rmt/rmt_rx.diag
    :caption: RMT レシーバーの概要
    :align: center

RMT レシーバーは、入力信号をサンプリングして RMT のデータ形式にし、メモリへ保存できます。入力信号の基本的な特性をレシーバーへ伝え、信号の停止条件を認識し、信号のグリッチとノイズを除去することもできます。RMT ペリフェラルは、ベース信号から高周波キャリアを復調することにも対応しています。

機能の概要
----------

RMT の機能は、次の節で説明します。

- :ref:`rmt-resource-allocation` - RMT チャネルを割り当て、適切に設定する方法を説明します。使わなくなったチャネルとそのほかのリソースを解放する方法も含みます。
- :ref:`rmt-carrier-modulation-and demodulation` - TX チャネルと RX チャネルについて、それぞれキャリア信号を変調および復調する方法を説明します。
- :ref:`rmt-register-event-callbacks` - RMT チャネルのイベントを受け取る、ユーザー提供のイベントコールバックを登録する方法を説明します。
- :ref:`rmt-enable-and-disable-channel` - RMT チャネルを有効または無効にする方法を示します。
- :ref:`rmt-initiate-tx-transaction` - TX チャネルのトランザクションを開始する手順を説明します。
- :ref:`rmt-initiate-rx-transaction` - RX チャネルのトランザクションを開始する手順を説明します。
- :ref:`rmt-multiple-channels-simultaneous-transmission` - 複数のチャネルを同期グループにまとめ、送信を同時に開始する方法を説明します。
- :ref:`rmt-rmt-encoder` - ドライバーが提供する複数の基本エンコーダーを組み合わせ、カスタムエンコーダーを書く方法に焦点を当てます。
- :ref:`rmt-power-management` - クロック源の違いが消費電力にどう影響するかを説明します。
- :ref:`rmt-cache-safe` - キャッシュを無効にすると RMT ドライバーにどう影響するかと、その緩和策を説明します。
- :ref:`rmt-thread-safety` - ドライバーがスレッドセーフであることを保証する API を列挙します。
- :ref:`rmt-kconfig-options` - RMT ドライバーが対応している、さまざまな Kconfig オプションを説明します。

.. _rmt-resource-allocation:

リソースの割り当て
^^^^^^^^^^^^^^^^^^

RMT の TX チャネルと RX チャネルは、どちらもドライバー内で :cpp:type:`rmt_channel_handle_t` により表されます。ドライバーは内部で、どのチャネルが空いているかを管理し、要求に応じて空いているチャネルを渡します。

RMT の TX チャネルをインストールする
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

RMT の TX チャネルをインストールするには、事前に設定構造体 :cpp:type:`rmt_tx_channel_config_t` を渡します。次の一覧は、設定構造体の各メンバを説明します。

- :cpp:member:`rmt_tx_channel_config_t::gpio_num` は、トランスミッターが使う GPIO 番号を設定します。
- :cpp:member:`rmt_tx_channel_config_t::clk_src` は、RMT チャネルのクロック源を選びます。使えるクロックは :cpp:type:`rmt_clock_source_t` に列挙されています。選んだクロックはほかのチャネルでも使われるため、TX か RX かにかかわらず、ほかのチャネルを割り当てるときはこの設定を同じにしてください。クロック源の違いが消費電力に与える影響は、:ref:`rmt-power-management` の節を参照してください。
- :cpp:member:`rmt_tx_channel_config_t::resolution_hz` は、内部の tick カウンタの分解能を設定します。RMT 信号のタイミングパラメータは、この **tick** に基づいて計算されます。
- :cpp:member:`rmt_tx_channel_config_t::mem_block_symbols` は、DMA バックエンドが有効かどうかで、意味が少し異なります。

    - :cpp:member:`rmt_tx_channel_config_t::with_dma` で DMA を有効にした場合、このフィールドは内部 DMA バッファのサイズを制御します。スループットを上げ、CPU のオーバーヘッドを小さくするには、より大きい値（たとえば ``1024``）を設定できます。
    - DMA を使わない場合、このフィールドはチャネルが専有する専用メモリブロックのサイズを制御します。サイズは少なくとも {IDF_TARGET_SOC_RMT_MEM_WORDS_PER_CHANNEL} にしてください。

- :cpp:member:`rmt_tx_channel_config_t::trans_queue_depth` は、内部のトランザクションキューの深さを設定します。キューが深いほど、バックログに準備できるトランザクションは増えます。
- :cpp:member:`rmt_tx_channel_config_t::invert_out` は、RMT 信号を GPIO パッドへ送る前に反転するかどうかを決めます。
- :cpp:member:`rmt_tx_channel_config_t::with_dma` は、チャネルの DMA バックエンドを有効にします。DMA を使うと、チャネルの作業負荷のかなりの部分を CPU からオフロードできます。ただし、DMA バックエンドはすべての ESP チップで使えるわけではありません。このオプションを有効にする前に [`TRM <{IDF_TARGET_TRM_EN_URL}#rmt>`__] を参照してください。対応していないチップで有効にすると、:c:macro:`ESP_ERR_NOT_SUPPORTED` エラーになります。
- :cpp:member:`rmt_tx_channel_config_t::intr_priority` は、割り込みの優先度を設定します。``0`` にすると、ドライバーは優先度が低または中の割り込み（優先度は 1、2、3 のいずれか）を使います。それ以外の場合は、:cpp:member:`rmt_tx_channel_config_t::intr_priority` が示す優先度を使います。ビットマスク形式（(1<<1)、(1<<2)、(1<<3)）ではなく、数値形式（1、2、3）を使ってください。割り込み優先度は一度設定すると、:cpp:func:`rmt_del_channel` を呼ぶまで変更できません。
- :cpp:member:`rmt_tx_channel_config_t::allow_pd` は、ライトスリープモードでドライバーがペリフェラルの電源を落とすことを許すかどうかを設定します。スリープに入る前に、システムは RMT のレジスタコンテキストを退避し、スリープモードを抜けるときに復元します。ペリフェラルの電源を落とすと、より多くの電力を節約できますが、レジスタコンテキストの保存に使うメモリは増えます。消費電力とメモリ使用量のトレードオフです。この設定は特定のハードウェア機能に依存します。対応していないチップで有効にすると、``not able to power down in light sleep`` のようなエラーメッセージが表示されます。

必須パラメータを :cpp:type:`rmt_tx_channel_config_t` 構造体へ設定したら、:cpp:func:`rmt_new_tx_channel` を呼んで TX チャネルを割り当て、初期化できます。この関数は、正常に動作すると RMT チャネルのハンドルを返します。特に、RMT のリソースプールに空きチャネルが残っていないときは、:c:macro:`ESP_ERR_NOT_FOUND` エラーを返します。ハードウェアが一部の機能（たとえば DMA バックエンド）に対応していない場合は、:c:macro:`ESP_ERR_NOT_SUPPORTED` エラーを返します。

.. code-block:: c

    rmt_channel_handle_t tx_chan = NULL;
    rmt_tx_channel_config_t tx_chan_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,   // select source clock
        .gpio_num = 0,                    // GPIO number
        .mem_block_symbols = 64,          // memory block size, 64 * 4 = 256 Bytes
        .resolution_hz = 1 * 1000 * 1000, // 1 MHz tick resolution, i.e., 1 tick = 1 µs
        .trans_queue_depth = 4,           // set the number of transactions that can pend in the background
        .flags.invert_out = false,        // do not invert output signal
        .flags.with_dma = false,          // do not need DMA backend
    };
    ESP_ERROR_CHECK(rmt_new_tx_channel(&tx_chan_config, &tx_chan));

RMT の RX チャネルをインストールする
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

RMT の RX チャネルをインストールするには、事前に設定構造体 :cpp:type:`rmt_rx_channel_config_t` を渡します。次の一覧は、設定構造体の各メンバを説明します。

- :cpp:member:`rmt_rx_channel_config_t::gpio_num` は、レシーバーが使う GPIO 番号を設定します。
- :cpp:member:`rmt_rx_channel_config_t::clk_src` は、RMT チャネルのクロック源を選びます。使えるクロックは :cpp:type:`rmt_clock_source_t` に列挙されています。選んだクロックはほかのチャネルでも使われるため、TX か RX かにかかわらず、ほかのチャネルを割り当てるときはこの設定を同じにしてください。クロック源の違いが消費電力に与える影響は、:ref:`rmt-power-management` の節を参照してください。
- :cpp:member:`rmt_rx_channel_config_t::resolution_hz` は、内部の tick カウンタの分解能を設定します。RMT 信号のタイミングパラメータは、この **tick** に基づいて計算されます。
- :cpp:member:`rmt_rx_channel_config_t::mem_block_symbols` は、DMA バックエンドが有効かどうかで、意味が少し異なります。

    - :cpp:member:`rmt_rx_channel_config_t::with_dma` で DMA を有効にした場合、このフィールドは DMA バッファの最大サイズを制御します。
    - DMA を使わない場合、このフィールドはチャネルが専有する専用メモリブロックのサイズを制御します。サイズは少なくとも {IDF_TARGET_SOC_RMT_MEM_WORDS_PER_CHANNEL} にしてください。

- :cpp:member:`rmt_rx_channel_config_t::invert_in` は、入力信号を RMT レシーバーへ渡す前に反転します。反転は RMT ペリフェラルではなく、GPIO マトリクスが行います。
- :cpp:member:`rmt_rx_channel_config_t::with_dma` は、チャネルの DMA バックエンドを有効にします。DMA を使うと、チャネルの作業負荷のかなりの部分を CPU からオフロードできます。ただし、DMA バックエンドはすべての ESP チップで使えるわけではありません。このオプションを有効にする前に [`TRM <{IDF_TARGET_TRM_EN_URL}#rmt>`__] を参照してください。対応していないチップで有効にすると、:c:macro:`ESP_ERR_NOT_SUPPORTED` エラーになります。
- :cpp:member:`rmt_rx_channel_config_t::intr_priority` は、割り込みの優先度を設定します。``0`` にすると、ドライバーは優先度が低または中の割り込み（優先度は 1、2、3 のいずれか）を使います。それ以外の場合は、:cpp:member:`rmt_rx_channel_config_t::intr_priority` が示す優先度を使います。ビットマスク形式（(1<<1)、(1<<2)、(1<<3)）ではなく、数値形式（1、2、3）を使ってください。割り込み優先度は一度設定すると、:cpp:func:`rmt_del_channel` を呼ぶまで変更できません。
- :cpp:member:`rmt_rx_channel_config_t::allow_pd` は、ライトスリープモードでドライバーがペリフェラルの電源を落とすことを許すかどうかを設定します。スリープに入る前に、システムは RMT のレジスタコンテキストを退避し、スリープモードを抜けるときに復元します。ペリフェラルの電源を落とすと、より多くの電力を節約できますが、レジスタコンテキストの保存に使うメモリは増えます。消費電力とメモリ使用量のトレードオフです。この設定は特定のハードウェア機能に依存します。対応していないチップで有効にすると、``not able to power down in light sleep`` のようなエラーメッセージが表示されます。

必須パラメータを :cpp:type:`rmt_rx_channel_config_t` 構造体へ設定したら、:cpp:func:`rmt_new_rx_channel` を呼んで RX チャネルを割り当て、初期化できます。この関数は、正常に動作すると RMT チャネルのハンドルを返します。特に、RMT のリソースプールに空きチャネルが残っていないときは、:c:macro:`ESP_ERR_NOT_FOUND` エラーを返します。ハードウェアが一部の機能（たとえば DMA バックエンド）に対応していない場合は、:c:macro:`ESP_ERR_NOT_SUPPORTED` エラーを返します。

.. code-block:: c

    rmt_channel_handle_t rx_chan = NULL;
    rmt_rx_channel_config_t rx_chan_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,   // select source clock
        .resolution_hz = 1 * 1000 * 1000, // 1 MHz tick resolution, i.e., 1 tick = 1 µs
        .mem_block_symbols = 64,          // memory block size, 64 * 4 = 256 Bytes
        .gpio_num = 2,                    // GPIO number
        .flags.invert_in = false,         // do not invert input signal
        .flags.with_dma = false,          // do not need DMA backend
    };
    ESP_ERROR_CHECK(rmt_new_rx_channel(&rx_chan_config, &rx_chan));

.. note::

    複数の RMT チャネルを同時に割り当てると、グループのプリスケーラは、最初のチャネルの分解能に基づいて決まります。ドライバーは、そのあと低い値から高い値の順に、適切なプリスケーラを選びます。複数のチャネルを割り当てるときにプリスケーラの衝突を避けるには、目標分解能の高い順、または低い順にチャネルを割り当ててください。

.. note::

    チャネルの実際の分解能は、設定した ``resolution_hz`` と異なることがあります。tick 数を時間へ変換する前に、:cpp:func:`rmt_get_channel_resolution` でチャネルの実際のクロック分解能を問い合わせてください。

.. only:: SOC_HP_CPU_HAS_MULTIPLE_CORES

    .. note::

        グループ内のすべての RMT チャネルは 1 つの割り込みを共有し、その割り込みは最初のチャネルをインストールした CPU コアに留まります。別のコアから後で :cpp:func:`rmt_new_tx_channel` や :cpp:func:`rmt_new_rx_channel` を呼んでも成功します。ISR は移動せず、それらの呼び出しはそのグループに加わります。RMT の割り込みを特定のコアで実行するには、そのコアに固定したタスクから最初のチャネルを作成してください。

RMT チャネルをアンインストールする
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

以前にインストールした RMT チャネルが不要になった場合は、:cpp:func:`rmt_del_channel` を呼んでリソースを解放することを推奨します。これにより、基盤のソフトウェアとハードウェアのリソースを、ほかの目的に再利用できます。

.. _rmt-carrier-modulation-and demodulation:

キャリアの変調と復調
^^^^^^^^^^^^^^^^^^^^

RMT トランスミッターはキャリア波を生成し、メッセージ信号へ変調できます。メッセージ信号と比べると、キャリア信号の周波数はかなり高くなります。また、ユーザーが設定できるのは、キャリア信号の周波数とデューティ比だけです。RMT レシーバーは、入力信号からキャリア信号を復調できます。キャリアの変調と復調は、すべての ESP チップで対応しているわけではありません。キャリアを設定する前に [`TRM <{IDF_TARGET_TRM_EN_URL}#rmt>`__] を参照してください。対応していないチップで設定すると、:c:macro:`ESP_ERR_NOT_SUPPORTED` エラーになります。

キャリア関連の設定は、:cpp:type:`rmt_carrier_config_t` にあります。

- :cpp:member:`rmt_carrier_config_t::frequency_hz` は、キャリア周波数を Hz 単位で設定します。
- :cpp:member:`rmt_carrier_config_t::duty_cycle` は、キャリアのデューティ比を設定します。
- :cpp:member:`rmt_carrier_config_t::extra_rmt_carrier_config_flags::polarity_active_low` は、キャリアの極性、つまりどのレベルにキャリアを乗せるかを設定します。
- :cpp:member:`rmt_carrier_config_t::extra_rmt_carrier_config_flags::always_on` は、データ送信が終わったあともキャリアを出力するかどうかを設定します。この設定は TX チャネルでのみ有効です。

.. note::

    RX チャネルでは、キャリア周波数を理論値ちょうどに設定しないでください。キャリア周波数には許容誤差を残すことを推奨します。たとえば下のコード片では、TX 側で設定した 38 kHz ではなく、周波数を 25 kHz にしています。信号が空気中を伝わるときに反射と屈折が起き、受信側で歪むためです。

.. code-block:: c

    rmt_carrier_config_t tx_carrier_cfg = {
        .duty_cycle = 0.33,                 // duty cycle 33%
        .frequency_hz = 38000,              // 38 KHz
        .flags.polarity_active_low = false, // carrier should be modulated to high level
    };
    // modulate carrier to TX channel
    ESP_ERROR_CHECK(rmt_apply_carrier(tx_chan, &tx_carrier_cfg));

    rmt_carrier_config_t rx_carrier_cfg = {
        .duty_cycle = 0.33,                 // duty cycle 33%
        .frequency_hz = 25000,              // 25 KHz carrier, should be smaller than the transmitter's carrier frequency
        .flags.polarity_active_low = false, // the carrier is modulated to high level
    };
    // demodulate carrier from RX channel
    ESP_ERROR_CHECK(rmt_apply_carrier(rx_chan, &rx_carrier_cfg));

.. _rmt-register-event-callbacks:

イベントコールバックの登録
^^^^^^^^^^^^^^^^^^^^^^^^^^

RMT チャネルでイベントが起きると（たとえば送信または受信が完了すると）、割り込みによって CPU へそのイベントが通知されます。特定のイベントが起きたときに呼びたい関数がある場合は、TX チャネルでは :cpp:func:`rmt_tx_register_event_callbacks`、RX チャネルでは :cpp:func:`rmt_rx_register_event_callbacks` を呼んで、そのイベントのコールバックを RMT ドライバーの ISR（Interrupt Service Routine、割り込みサービスルーチン）へ登録できます。登録したコールバック関数は割り込みコンテキストで呼ばれるため、コールバック関数がブロックしないようにしてください。たとえば、関数内からは ``FromISR`` 接尾辞の付いた FreeRTOS API だけを呼ぶようにします。コールバック関数の戻り値はブール値で、コールバックによって、より優先度の高いタスクのブロックが解除されたかどうかを示します。

TX チャネルが対応するイベントコールバックは、:cpp:type:`rmt_tx_event_callbacks_t` に列挙されています。

- :cpp:member:`rmt_tx_event_callbacks_t::on_trans_done` は、「転送完了」イベント用のコールバック関数を設定します。関数のプロトタイプは :cpp:type:`rmt_tx_done_callback_t` で宣言されています。

RX チャネルが対応するイベントコールバックは、:cpp:type:`rmt_rx_event_callbacks_t` に列挙されています。

- :cpp:member:`rmt_rx_event_callbacks_t::on_recv_done` は、「受信完了」イベント用のコールバック関数を設定します。関数のプロトタイプは :cpp:type:`rmt_rx_done_callback_t` で宣言されています。

.. note::

    「受信完了」は「受信終了」と同じではありません。1 回の受信トランザクションの途中で、「部分受信完了」の時点でも、このコールバックは何度も呼ばれることがあります。

:cpp:func:`rmt_tx_register_event_callbacks` と :cpp:func:`rmt_rx_register_event_callbacks` では、パラメータ ``user_data`` を通して、独自のコンテキストも保存できます。ユーザーデータは、各コールバック関数へ直接渡されます。

コールバック関数の中では、ドライバーが ``edata`` へ格納した、イベント固有のデータを取得できます。``edata`` ポインタが有効なのは、コールバックの間 **だけ** です。このポインタを保存して、コールバック関数の外で使わないでください。

TX 完了イベントのデータは、:cpp:type:`rmt_tx_done_event_data_t` で定義されています。

- :cpp:member:`rmt_tx_done_event_data_t::num_symbols` は、送信した RMT シンボルの数を示します。エンコード結果のサイズも反映します。この値には、1 回のトランザクションの終わりを示すためにドライバーが付加する ``EOF`` シンボルも含まれます。

RX 完了イベントのデータは、:cpp:type:`rmt_rx_done_event_data_t` で定義されています。

- :cpp:member:`rmt_rx_done_event_data_t::received_symbols` は、受信した RMT シンボルを指します。これらのシンボルは、:cpp:func:`rmt_receive` 関数の ``buffer`` パラメータに保存されます。コールバックが戻る前に、この受信バッファを解放しないでください。部分受信機能も有効にした場合、ユーザーバッファは「第 2 レベルのバッファ」として使われ、あとから入るデータで内容が上書きされることがあります。データを残す、またはあとで処理する場合は、受信したデータを別の場所へコピーしてください。
- :cpp:member:`rmt_rx_done_event_data_t::num_symbols` は、受信した RMT シンボルの数を示します。この値は、:cpp:func:`rmt_receive` 関数の ``buffer_size`` パラメータより大きくなりません。``buffer_size`` が受信した RMT シンボルをすべて格納するのに足りない場合、ドライバーはバッファに入る最大数のシンボルだけを保持し、超えたシンボルは破棄または無視されます。
- :cpp:member:`rmt_rx_done_event_data_t::extra_rmt_rx_done_event_flags::is_last` は、現在受信したバッファが、そのトランザクションの最後かどうかを示します。:cpp:member:`rmt_receive_config_t::extra_rmt_receive_flags::en_partial_rx` で部分受信機能を有効にしたときに有用です。

.. _rmt-enable-and-disable-channel:

チャネルの有効化と無効化
^^^^^^^^^^^^^^^^^^^^^^^^

RMT シンボルを送信または受信する前に、:cpp:func:`rmt_enable` を呼ぶ必要があります。TX チャネルでは、チャネルを有効にすると特定の割り込みが有効になり、トランザクションをディスパッチするハードウェアの準備が整います。RX チャネルでは、チャネルを有効にすると割り込みは有効になりますが、この時点ではレシーバーは開始しません。入力信号の特性がまだ指定されていないためです。レシーバーは :cpp:func:`rmt_receive` で開始します。

:cpp:func:`rmt_disable` は逆の処理を行い、割り込みを無効にして、保留中の割り込みをクリアします。トランスミッターとレシーバーも無効になります。

.. code:: c

    ESP_ERROR_CHECK(rmt_enable(tx_chan));
    ESP_ERROR_CHECK(rmt_enable(rx_chan));

.. _rmt-initiate-tx-transaction:

TX トランザクションの開始
^^^^^^^^^^^^^^^^^^^^^^^^^

RMT は特殊な通信ペリフェラルであり、SPI や I2C のように生のバイト列を送信できません。RMT が送れるのは、独自の形式である :cpp:type:`rmt_symbol_word_t` のデータだけです。ただし、ハードウェアはユーザーデータを RMT シンボルへ変換しません。変換できるのは、いわゆる **RMT エンコーダー** によるソフトウェア処理だけです。エンコーダーは、ユーザーデータを RMT シンボルへエンコードし、RMT のメモリブロックまたは DMA バッファへ書き込みます。RMT エンコーダーの作り方は、:ref:`rmt-rmt-encoder` を参照してください。

エンコーダーを作成したら、:cpp:func:`rmt_transmit` を呼んで TX トランザクションを開始できます。この関数は、チャネルハンドル、エンコーダーハンドル、ペイロードバッファなどの位置引数を取ります。さらに、:cpp:type:`rmt_transmit_config_t` で送信固有の設定を渡します。

- :cpp:member:`rmt_transmit_config_t::loop_count` は、送信ループの回数を設定します。トランスミッターが 1 巡の送信を終えたあと、この値がゼロでなければ、同じ送信を再開できます。ループはハードウェアが制御するため、CPU の介入を最小限にして、多くの周期的なシーケンスを生成できます。

    - :cpp:member:`rmt_transmit_config_t::loop_count` を `-1` に設定すると、無限ループ送信になります。この場合、:cpp:func:`rmt_disable` を呼ぶまでチャネルは停止しません。「転送完了」イベントも生成されません。

    .. only:: not esp32

        - :cpp:member:`rmt_transmit_config_t::loop_count` を正の数に設定すると、有限回の繰り返しになります。この場合、「転送完了」イベントは、指定した回数の繰り返しが完了したときに発生します。

- :cpp:member:`rmt_transmit_config_t::eot_level` は、トランスミッターが動作を終えたとき、または :cpp:func:`rmt_disable` を呼んで動作を止めたときの出力レベルを設定します。
- :cpp:member:`rmt_transmit_config_t::queue_nonblocking` は、トランザクションキューがいっぱいのときに、空きスロットを待つかどうかを設定します。この値を ``true`` にすると、キューがいっぱいのとき、関数はエラーコード :c:macro:`ESP_ERR_INVALID_STATE` を返して戻ります。それ以外の場合、関数はキューに空きスロットができるまでブロックします。

.. note::

    :cpp:member:`rmt_transmit_config_t::loop_count` をゼロ以外に設定してループ機能を有効にすると、送信サイズに制限があります。エンコーダーが返すシンボルの総量は、:c:macro:`SOC_RMT_MEM_WORDS_PER_CHANNEL` の容量を超えないようにしてください。超えると、``encoding artifacts can't exceed hw memory block for loop transmission`` のようなエラーメッセージが表示されることがあります。ループで大きなトランザクションを開始する必要がある場合は、次のいずれかを試せます。

    - :cpp:member:`rmt_tx_channel_config_t::mem_block_symbols` を増やします。DMA バックエンドも有効な場合、この方法は使えません。
    - エンコーダーをカスタマイズし、エンコード関数の中に無限ループを作ります。:ref:`rmt-rmt-encoder` も参照してください。

内部では、:cpp:func:`rmt_transmit` がトランザクション記述子を組み立て、ジョブキューへ送ります。ジョブキューは ISR の中でディスパッチされます。そのため、:cpp:func:`rmt_transmit` が戻った時点では、トランザクションがまだ開始していないことがあります。トランザクションが終わるまで、ペイロードバッファを解放したり変更したりしないでください。:cpp:func:`rmt_tx_register_event_callbacks` でコールバック関数を登録すると、トランザクション完了イベントを取得できます。保留中のトランザクションをすべて完了させるには、:cpp:func:`rmt_tx_wait_all_done` も使えます。

.. _rmt-multiple-channels-simultaneous-transmission:

複数チャネルの同時送信
^^^^^^^^^^^^^^^^^^^^^^

一部のリアルタイム制御（たとえば 2 本のロボットアームを同時に動かす場合）では、チャネル間の時間のずれを避けたいことがあります。RMT ドライバーは、いわゆる **同期マネージャー** を作成して、これを管理できます。同期マネージャーは、ドライバー内で :cpp:type:`rmt_sync_manager_handle_t` により表されます。RMT の同期送信の手順は、次のとおりです。

.. figure:: /../_static/rmt_tx_sync.png
    :align: center
    :alt: RMT の TX 同期

    RMT の TX 同期

RMT 同期マネージャーをインストールする
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

同期マネージャーを作成するには、:cpp:type:`rmt_sync_manager_config_t` で、どのチャネルを管理するかを指定します。

- :cpp:member:`rmt_sync_manager_config_t::tx_channel_array` は、管理する TX チャネルの配列を指します。
- :cpp:member:`rmt_sync_manager_config_t::array_size` は、管理するチャネルの数を設定します。

:cpp:func:`rmt_new_sync_manager` は、成功するとマネージャーのハンドルを返します。無効な引数など、さまざまな理由で失敗することもあります。特に、同期マネージャーがすでにインストールされていて、別のマネージャーを作るハードウェア資源がない場合、この関数は :c:macro:`ESP_ERR_NOT_FOUND` エラーを報告します。さらに、ハードウェアが同期マネージャーに対応していない場合は、:c:macro:`ESP_ERR_NOT_SUPPORTED` エラーを報告します。同期マネージャーを使う前に、[`TRM <{IDF_TARGET_TRM_EN_URL}#rmt>`__] を参照してください。

送信を同時に開始する
~~~~~~~~~~~~~~~~~~~~

管理対象の TX チャネルは、:cpp:member:`rmt_sync_manager_config_t::tx_channel_array` 内のすべてのチャネルで :cpp:func:`rmt_transmit` が呼ばれるまで、動作を開始しません。それまでは、チャネルは待機状態に置かれるだけです。TX チャネルはトランザクションの内容が異なるため、通常は異なる時刻に完了し、同期が失われます。同時送信を再開する前に、:cpp:func:`rmt_sync_reset` を呼んで、すべてのチャネルを再び同期させてください。

:cpp:func:`rmt_del_sync_manager` を呼ぶと、同期マネージャーを解放し、そのあと各チャネルが独立してトランザクションを開始できるようになります。

.. code:: c

    rmt_channel_handle_t tx_channels[2] = {NULL}; // declare two channels
    int tx_gpio_number[2] = {0, 2};
    // install channels one by one
    for (int i = 0; i < 2; i++) {
        rmt_tx_channel_config_t tx_chan_config = {
            .clk_src = RMT_CLK_SRC_DEFAULT,       // select source clock
            .gpio_num = tx_gpio_number[i],    // GPIO number
            .mem_block_symbols = 64,          // memory block size, 64 * 4 = 256 Bytes
            .resolution_hz = 1 * 1000 * 1000, // 1 MHz resolution
            .trans_queue_depth = 1,           // set the number of transactions that can pend in the background
        };
        ESP_ERROR_CHECK(rmt_new_tx_channel(&tx_chan_config, &tx_channels[i]));
    }
    // enable the channels
    for (int i = 0; i < 2; i++) {
        ESP_ERROR_CHECK(rmt_enable(tx_channels[i]));
    }
    // install sync manager
    rmt_sync_manager_handle_t synchro = NULL;
    rmt_sync_manager_config_t synchro_config = {
        .tx_channel_array = tx_channels,
        .array_size = sizeof(tx_channels) / sizeof(tx_channels[0]),
    };
    ESP_ERROR_CHECK(rmt_new_sync_manager(&synchro_config, &synchro));

    ESP_ERROR_CHECK(rmt_transmit(tx_channels[0], led_strip_encoders[0], led_data, led_num * 3, &transmit_config));
    // tx_channels[0] does not start transmission until call of `rmt_transmit()` for tx_channels[1] returns
    ESP_ERROR_CHECK(rmt_transmit(tx_channels[1], led_strip_encoders[1], led_data, led_num * 3, &transmit_config));

.. _rmt-initiate-rx-transaction:

RX トランザクションの開始
^^^^^^^^^^^^^^^^^^^^^^^^^

:ref:`rmt-enable-and-disable-channel` でも説明したとおり、:cpp:func:`rmt_enable` を呼んでも、RX が RMT シンボルを受信する準備は整いません。入力信号の基本的な特性を、:cpp:type:`rmt_receive_config_t` で指定します。

- :cpp:member:`rmt_receive_config_t::signal_range_min_ns` は、High または Low のいずれの論理レベルでも有効な、最小のパルス幅を指定します。この値より狭いパルスはグリッチとして扱われ、ハードウェアに無視されます。
- :cpp:member:`rmt_receive_config_t::signal_range_max_ns` は、High または Low のいずれの論理レベルでも有効な、最大のパルス幅を指定します。この値より広いパルスは **停止信号** として扱われ、レシーバーは直ちに受信完了イベントを生成します。
- 入力パケットが長く、ユーザーバッファへ一度に格納できない場合は、:cpp:member:`rmt_receive_config_t::extra_rmt_receive_flags::en_partial_rx` を ``true`` に設定して、部分受信機能を有効にできます。この場合、ユーザーバッファが **ほぼ満杯** になると、ドライバーは 1 回のトランザクションの途中で、:cpp:member:`rmt_rx_event_callbacks_t::on_recv_done` コールバックを複数回呼びます。:cpp:member:`rmt_rx_done_event_data_t::extra_rmt_rx_done_event_flags::is_last` の値を確認すると、トランザクションが終わりそうかどうかわかります。この機能は「ピンポン受信」や「DMA 受信」のようなハードウェア能力に依存するため、すべての ESP シリーズのチップで対応しているわけではありません。

上の設定を渡して :cpp:func:`rmt_receive` を呼ぶと、RMT レシーバーは受信を開始します。この設定はトランザクションごとに指定します。新しい受信を開始するには、:cpp:type:`rmt_receive_config_t` を再び設定してください。レシーバーは、入力信号を内部メモリブロックまたは DMA バッファへ、:cpp:type:`rmt_symbol_word_t` の形式で保存します。

.. note::

    :cpp:func:`rmt_receive` を呼んだあと、実際の受信は、受信信号の最初のレベル変化から始まります。受信の開始時刻が必要な場合は、RMT の RX チャネルの GPIO に GPIO 割り込みを登録できます。詳細は :doc:`GPIO </api-reference/peripherals/gpio>` を参照してください。

.. only:: SOC_RMT_SUPPORT_RX_PINGPONG

    メモリブロックのサイズには限りがあるため、RMT レシーバーはピンポン方式で、蓄積したシンボルをコピーして退避するよう、ドライバーへ通知します。

.. only:: not SOC_RMT_SUPPORT_RX_PINGPONG

    メモリブロックのサイズには限りがあるため、RMT レシーバーが保存できるのは、長さがメモリブロックの容量を超えない短いフレームだけです。長いフレームはハードウェアによって切り詰められ、ドライバーはエラーメッセージ ``hw buffer too small, received symbols truncated`` を報告します。

コピー先は、:cpp:func:`rmt_receive` 関数の ``buffer`` パラメータで指定します。バッファサイズが足りずにこのバッファがあふれた場合、レシーバーは動作を続けられますが、あふれたシンボルは破棄され、次のエラーメッセージが報告されます。``user buffer too small, received symbols truncated``。``buffer`` パラメータの生存期間に注意し、レシーバーが終了または停止する前にバッファを解放しないでください。

レシーバーは、動作を終えるとドライバーによって停止します。つまり、持続時間が :cpp:member:`rmt_receive_config_t::signal_range_max_ns` より大きい信号を受信したときです。必要なら、:cpp:func:`rmt_receive` を再び呼んでレシーバーを再開してください。受信データは、:cpp:member:`rmt_rx_event_callbacks_t::on_recv_done` コールバックで取得できます。詳細は :ref:`rmt-register-event-callbacks` も参照してください。

.. code:: c

    static bool example_rmt_rx_done_callback(rmt_channel_handle_t channel, const rmt_rx_done_event_data_t *edata, void *user_data)
    {
        BaseType_t high_task_wakeup = pdFALSE;
        QueueHandle_t receive_queue = (QueueHandle_t)user_data;
        // send the received RMT symbols to the parser task
        xQueueSendFromISR(receive_queue, edata, &high_task_wakeup);
        // return whether any task is woken up
        return high_task_wakeup == pdTRUE;
    }

    QueueHandle_t receive_queue = xQueueCreate(1, sizeof(rmt_rx_done_event_data_t));
    rmt_rx_event_callbacks_t cbs = {
        .on_recv_done = example_rmt_rx_done_callback,
    };
    ESP_ERROR_CHECK(rmt_rx_register_event_callbacks(rx_channel, &cbs, receive_queue));

    // the following timing requirement is based on NEC protocol
    rmt_receive_config_t receive_config = {
        .signal_range_min_ns = 1250,     // the shortest duration for NEC signal is 560 µs, 1250 ns < 560 µs, valid signal is not treated as noise
        .signal_range_max_ns = 12000000, // the longest duration for NEC signal is 9000 µs, 12000000 ns > 9000 µs, the receive does not stop early
    };

    rmt_symbol_word_t raw_symbols[64]; // 64 symbols should be sufficient for a standard NEC frame
    // ready to receive
    ESP_ERROR_CHECK(rmt_receive(rx_channel, raw_symbols, sizeof(raw_symbols), &receive_config));
    // wait for the RX-done signal
    rmt_rx_done_event_data_t rx_data;
    xQueueReceive(receive_queue, &rx_data, portMAX_DELAY);
    // parse the received symbols
    example_parse_nec_frame(rx_data.received_symbols, rx_data.num_symbols);

.. _rmt-rmt-encoder:

RMT エンコーダー
^^^^^^^^^^^^^^^^

RMT エンコーダーは RMT の TX トランザクションの一部であり、正しい RMT シンボルを生成し、所定のタイミングでハードウェアメモリまたは DMA バッファへ書き込みます。エンコード関数には、いくつかの特別な制約があります。

- 1 回のトランザクションの間に、エンコード関数は複数回呼ばれることがあります。対象の RMT メモリブロックが、エンコード結果を一度にすべて保持できないためです。この制限を越えるため、ドライバーは **ピンポン** 方式を使い、エンコードのセッションを複数の部分に分けます。したがってエンコーダーは、前の部分の続きからエンコードを再開できるよう、**自身の状態を追跡する** 必要があります。
- エンコード関数は ISR コンテキストで動作します。エンコードを速くするため、エンコード関数を IRAM に置くことを強く推奨します。エンコード中のキャッシュミスも避けられます。

RMT ドライバーをより早く使い始められるよう、よく使うエンコーダーが最初から用意されています。単独で使うことも、つなぎ合わせて新しいエンコーダーにすることもできます。背景にある考え方は、`コンポジットパターン <https://en.wikipedia.org/wiki/Composite_pattern>`__ を参照してください。ドライバーはエンコーダーのインターフェースを :cpp:type:`rmt_encoder_t` で定義しており、次の関数を含みます。

- :cpp:member:`rmt_encoder_t::encode` は、エンコーダーの基本となる関数です。ここでエンコードのセッションが行われます。

    - この関数は、1 回のトランザクションの中で複数回呼ばれることがあります。encode 関数は、現在のエンコードセッションの状態を返します。
    - 対応している状態は、:cpp:type:`rmt_encode_state_t` に列挙されています。結果に :cpp:enumerator:`RMT_ENCODING_COMPLETE` が含まれる場合、現在のエンコーダーは作業を終えています。
    - 結果に :cpp:enumerator:`RMT_ENCODING_MEM_FULL` が含まれる場合、エンコード結果をこれ以上保存する空きがないため、現在のセッションから制御を返してください。

- :cpp:member:`rmt_encoder_t::reset` は、エンコーダーの状態を初期状態へ戻します（RMT エンコーダーは状態を持ちます）。

    - 対応するエンコーダーをリセットせずに RMT トランスミッターを手動で停止すると、その後のエンコードが誤ることがあります。
    - この関数は、:cpp:func:`rmt_disable` の中でも暗黙に呼ばれます。

- :cpp:member:`rmt_encoder_t::del` は、エンコーダーが割り当てたリソースを解放します。

コピーエンコーダー
~~~~~~~~~~~~~~~~~~

コピーエンコーダーは、:cpp:func:`rmt_new_copy_encoder` を呼んで作成します。主な機能は、ユーザースペースの RMT シンボルをドライバー層へコピーすることです。通常は ``const`` データ、つまり IR プロトコルのリーディングコードのように、初期化後の実行時に変化しないデータのエンコードに使います。

:cpp:func:`rmt_new_copy_encoder` を呼ぶ前に、設定構造体 :cpp:type:`rmt_copy_encoder_config_t` を渡します。現在、この設定は将来の拡張用に予約されており、特定の用途や設定項目はありません。

バイトエンコーダー
~~~~~~~~~~~~~~~~~~

バイトエンコーダーは、:cpp:func:`rmt_new_bytes_encoder` を呼んで作成します。主な機能は、ユーザースペースのバイト列を、実行時に RMT シンボルへ変換することです。通常は動的なデータ、たとえば IR プロトコルのアドレスやコマンドのエンコードに使います。

:cpp:func:`rmt_new_bytes_encoder` を呼ぶ前に、設定構造体 :cpp:type:`rmt_bytes_encoder_config_t` を渡します。

- :cpp:member:`rmt_bytes_encoder_config_t::bit0` と :cpp:member:`rmt_bytes_encoder_config_t::bit1` は、ビット 0 とビット 1 を :cpp:type:`rmt_symbol_word_t` の形式でどう表すかを、エンコーダーへ指定します。
- :cpp:member:`rmt_bytes_encoder_config_t::msb_first` は、各バイトのビット順を設定します。``true`` にすると、エンコーダーは **最上位ビット** からエンコードします。それ以外の場合は、**最下位ビット** からエンコードします。

ドライバーが提供する基本エンコーダーに加え、既存のエンコーダーをつなぎ合わせて、独自のエンコーダーを実装できます。一般的なエンコーダーの連鎖は、次のとおりです。

.. blockdiag:: /../_static/diagrams/rmt/rmt_encoder_chain.diag
    :caption: RMT エンコーダーの連鎖
    :align: center

シンプルコールバックエンコーダー
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

シンプルコールバックエンコーダーは、:cpp:func:`rmt_new_simple_encoder` を呼んで作成します。ほかのエンコーダーをつなげなくても、ユーザースペースからデータを読み、出力ストリームへシンボルを書き込むコールバックを渡せます。コールバックには、:cpp:func:`rmt_transmit` に渡したデータへのポインタ、この送信でコールバックがすでに書き込んだシンボル数を示すカウンタ、エンコードした RMT シンボルの書き込み先、およびそこにある空き容量が渡されます。何かをエンコードするのに空きが足りない場合、コールバックは 0 を返せます。RMT は以前のシンボルの送信を待ち、空きが増えた状態でコールバックを再び呼びます。RMT シンボルの書き込みに成功した場合は、書き込んだシンボル数を返してください。

:cpp:func:`rmt_new_simple_encoder` を呼ぶ前に、設定構造体 :cpp:type:`rmt_simple_encoder_config_t` を渡します。

- :cpp:member:`rmt_simple_encoder_config_t::callback` と :cpp:member:`rmt_simple_encoder_config_t::arg` は、コールバック関数と、その関数へ渡される不透明な引数を指定します。
- :cpp:member:`rmt_simple_encoder_config_t::min_chunk_size` は、エンコーダーが常に何らかのデータを書き込める、シンボル単位の最小空き容量を指定します。この量の空きが渡されたとき、エンコーダーは 0 を返してはいけません（シンボルのエンコードを終えた場合を除きます）。

シンプルコールバックエンコーダーで行う処理は、通常、ほかのエンコーダーをつなげても実現できます。ただし、シンプルコールバックの方が、エンコーダーの連鎖より理解しやすく、保守しやすいことがあります。

.. only:: SOC_BITSCRAMBLER_SUPPORTED and SOC_RMT_SUPPORT_DMA

    .. _rmt-bitscrambler-encoder:

    BitScrambler エンコーダー
    ~~~~~~~~~~~~~~~~~~~~~~~~~

    RMT の送信チャネルで DMA が有効なとき、DMA 経路上のデータを `BitScrambler <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/bitscrambler.html>`_ のアセンブリコードで制御し、簡単なエンコード処理を実装できます。CPU によるエンコードと比べると、BitScrambler は CPU 資源を消費せず、より高い性能を出します。ただし、BitScrambler の命令メモリには限りがあるため、複雑なエンコード処理は実装できません。また、BitScrambler プログラムの出力データ形式は、:cpp:type:`rmt_symbol_word_t` 構造体に従う必要があります。

    BitScrambler エンコーダーは、:cpp:func:`rmt_new_bitscrambler_encoder` を呼んで作成できます。この関数は :cpp:type:`rmt_bs_encoder_config_t` 型の設定を取り、次の項目を含みます。

        - :cpp:member:`rmt_bs_encoder_config_t::program_bin` は、BitScrambler プログラムのバイナリファイルを指します。このバイナリファイルは BitScrambler アセンブリ言語の仕様に従う必要があり、実行時に BitScrambler の命令メモリへロードされます。BitScrambler プログラムの書き方とコンパイル方法は、`BitScrambler プログラミングガイド <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/bitscrambler.html>`_ を参照してください。

    .. note::

        BitScrambler エンコーダーは、DMA を有効にした RMT チャネルと **一緒に** 使ってください。

NEC プロトコル向けの RMT エンコーダー
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

この節では、NEC エンコーダーの書き方を示します。NEC の IR プロトコルは、メッセージの各ビットをパルス距離で符号化します。各パルスバーストの長さは ``562.5 µs`` です。論理ビットは次のように送信されます。各バイトの最下位ビットが先に送られます。

- 論理 ``0``: ``562.5 µs`` のパルスバーストのあとに ``562.5 µs`` のスペースが続き、合計の送信時間は ``1.125 ms`` です
- 論理 ``1``: ``562.5 µs`` のパルスバーストのあとに ``1.6875 ms`` のスペースが続き、合計の送信時間は ``2.25 ms`` です

リモコンのキーが押されると、送信されるメッセージには、次の要素がこの順序で含まれます。

.. figure:: /../_static/ir_nec.png
    :align: center
    :alt: IR NEC フレーム

    IR NEC フレーム

- ``9 ms`` のリーディングパルスバースト（「AGC パルス」とも呼びます）
- ``4.5 ms`` のスペース
- 受信デバイス向けの 8 ビットアドレス
- アドレスの 8 ビット論理反転
- 8 ビットのコマンド
- コマンドの 8 ビット論理反転
- メッセージ送信の終わりを示す、最後の ``562.5 µs`` のパルスバースト

同じ順序で、NEC の :cpp:member:`rmt_encoder_t::encode` 関数を組み立てられます。例は次のとおりです。

.. code:: c

    // IR NEC scan code representation
    typedef struct {
        uint16_t address;
        uint16_t command;
    } ir_nec_scan_code_t;

    // construct an encoder by combining primitive encoders
    typedef struct {
        rmt_encoder_t base;           // the base "class" declares the standard encoder interface
        rmt_encoder_t *copy_encoder;  // use the copy_encoder to encode the leading and ending pulse
        rmt_encoder_t *bytes_encoder; // use the bytes_encoder to encode the address and command data
        rmt_symbol_word_t nec_leading_symbol; // NEC leading code with RMT representation
        rmt_symbol_word_t nec_ending_symbol;  // NEC ending code with RMT representation
        int state; // record the current encoding state, i.e., we are in which encoding phase
    } rmt_ir_nec_encoder_t;

    static size_t rmt_encode_ir_nec(rmt_encoder_t *encoder, rmt_channel_handle_t channel, const void *primary_data, size_t data_size, rmt_encode_state_t *ret_state)
    {
        rmt_ir_nec_encoder_t *nec_encoder = __containerof(encoder, rmt_ir_nec_encoder_t, base);
        rmt_encode_state_t session_state = RMT_ENCODING_RESET;
        rmt_encode_state_t state = RMT_ENCODING_RESET;
        size_t encoded_symbols = 0;
        ir_nec_scan_code_t *scan_code = (ir_nec_scan_code_t *)primary_data;
        rmt_encoder_handle_t copy_encoder = nec_encoder->copy_encoder;
        rmt_encoder_handle_t bytes_encoder = nec_encoder->bytes_encoder;
        switch (nec_encoder->state) {
        case 0: // send leading code
            encoded_symbols += copy_encoder->encode(copy_encoder, channel, &nec_encoder->nec_leading_symbol,
                                                    sizeof(rmt_symbol_word_t), &session_state);
            if (session_state & RMT_ENCODING_COMPLETE) {
                nec_encoder->state = 1; // we can only switch to the next state when the current encoder finished
            }
            if (session_state & RMT_ENCODING_MEM_FULL) {
                state |= RMT_ENCODING_MEM_FULL;
                goto out; // yield if there is no free space to put other encoding artifacts
            }
        // fall-through
        case 1: // send address
            encoded_symbols += bytes_encoder->encode(bytes_encoder, channel, &scan_code->address, sizeof(uint16_t), &session_state);
            if (session_state & RMT_ENCODING_COMPLETE) {
                nec_encoder->state = 2; // we can only switch to the next state when the current encoder finished
            }
            if (session_state & RMT_ENCODING_MEM_FULL) {
                state |= RMT_ENCODING_MEM_FULL;
                goto out; // yield if there is no free space to put other encoding artifacts
            }
        // fall-through
        case 2: // send command
            encoded_symbols += bytes_encoder->encode(bytes_encoder, channel, &scan_code->command, sizeof(uint16_t), &session_state);
            if (session_state & RMT_ENCODING_COMPLETE) {
                nec_encoder->state = 3; // we can only switch to the next state when the current encoder finished
            }
            if (session_state & RMT_ENCODING_MEM_FULL) {
                state |= RMT_ENCODING_MEM_FULL;
                goto out; // yield if there is no free space to put other encoding artifacts
            }
        // fall-through
        case 3: // send ending code
            encoded_symbols += copy_encoder->encode(copy_encoder, channel, &nec_encoder->nec_ending_symbol,
                                                    sizeof(rmt_symbol_word_t), &session_state);
            if (session_state & RMT_ENCODING_COMPLETE) {
                nec_encoder->state = RMT_ENCODING_RESET; // back to the initial encoding session
                state |= RMT_ENCODING_COMPLETE; // telling the caller the NEC encoding has finished
            }
            if (session_state & RMT_ENCODING_MEM_FULL) {
                state |= RMT_ENCODING_MEM_FULL;
                goto out; // yield if there is no free space to put other encoding artifacts
            }
        }
    out:
        *ret_state = state;
        return encoded_symbols;
    }

完全なサンプルコードは、:example:`peripherals/rmt/ir_nec_transceiver` にあります。上のコード片では、``switch-case`` といくつかの ``goto`` 文で、`有限状態機械 <https://en.wikipedia.org/wiki/Finite-state_machine>`__ を実装しています。この形を使うと、より複雑な IR プロトコルを組み立てられます。

.. _rmt-power-management:

電源管理
^^^^^^^^

電源管理が有効なとき、つまり ``CONFIG_PM_ENABLE`` がオンのとき、システムはスリープに入る前にクロック源を調整または無効にすることがあります。その結果、RMT 内部のタイムベースが期待どおりに動作できなくなります。

ドライバーは、電源管理ロックを作成して、この問題を防げます。ロックの種類は、クロック源に応じて設定されます。ドライバーは :cpp:func:`rmt_enable` でロックを取得し、:cpp:func:`rmt_disable` で解放します。したがって、この 2 つの関数の間にある RMT トランザクションは、正しく安定して動作することが保証されます。

.. only:: SOC_RMT_SUPPORT_SLEEP_RETENTION

    クロック源が変わり得ることに加え、電源管理が有効なときは、スリープ前に RMT ハードウェアの電源が落ちることもあります。電源を落とす機能を有効にするには、:cpp:member:`rmt_tx_channel_config_t::allow_pd` と :cpp:member:`rmt_rx_channel_config_t::allow_pd` を ``true`` に設定します。RMT のレジスタはスリープ前に退避され、ウェイクアップ後に復元されます。このオプションを有効にすると、メモリ使用量が増えます。

.. _rmt-cache-safe:

キャッシュセーフ
^^^^^^^^^^^^^^^^

既定では、メインフラッシュの書き込みや消去などでキャッシュが無効になると、RMT の割り込みは延期されます。そのため、トランザクション完了の割り込みが時間どおりに処理されず、リアルタイムのアプリケーションでは受け入れられません。さらに、RMT トランザクションがシンボルを連続してエンコードまたはコピーするために **ピンポン** 割り込みに依存している場合、割り込みの遅れは予測できない結果につながることがあります。

次の機能を持つ Kconfig オプション、送信 ISR のキャッシュセーフ （``CONFIG_RMT_TX_ISR_CACHE_SAFE``） と受信 ISR のキャッシュセーフ （``CONFIG_RMT_RX_ISR_CACHE_SAFE``） があります。

1. キャッシュが無効なときも、割り込みを処理できるようにします
2. ISR が使うすべての関数を IRAM に配置します [2]_
3. ドライバーオブジェクトが誤って PSRAM へマップされた場合に備え、DRAM に配置します

この Kconfig オプションにより、キャッシュが無効な間も割り込みハンドラーを実行できますが、IRAM の使用量は増えます。

``CONFIG_RMT_TX_ISR_CACHE_SAFE`` を有効にしたときは、エンコーダー関数（主に :cpp:member:`rmt_encoder_t::encode` と :cpp:member:`rmt_encoder_t::reset`）も IRAM に置いてください。エンコーダー関数の修飾には、:c:macro:`RMT_ENCODER_FUNC_ATTR` を使えます。

別の Kconfig オプション、受信関数を IRAM に配置する （``CONFIG_RMT_RECV_FUNC_IN_IRAM``） を使うと、:cpp:func:`rmt_receive` も IRAM に配置できます。フラッシュキャッシュが無効なときも、受信関数を使えます。

.. _rmt-thread-safety:

スレッドセーフ
^^^^^^^^^^^^^^

ファクトリ関数 :cpp:func:`rmt_new_tx_channel`、:cpp:func:`rmt_new_rx_channel`、および :cpp:func:`rmt_new_sync_manager` は、ドライバーによってスレッドセーフであることが保証されています。追加のロックで保護しなくても、異なる RTOS タスクから呼べます。
第 1 引数に :cpp:type:`rmt_channel_handle_t` または :cpp:type:`rmt_sync_manager_handle_t` を取る、そのほかの関数はスレッドセーフではありません。複数のタスクから呼ぶことは避けてください。

次の関数は、ISR コンテキストでも使えます。

- :cpp:func:`rmt_receive`

.. _rmt-kconfig-options:

Kconfig オプション
^^^^^^^^^^^^^^^^^^

- 送信 ISR のキャッシュセーフ （``CONFIG_RMT_TX_ISR_CACHE_SAFE``） と受信 ISR のキャッシュセーフ （``CONFIG_RMT_RX_ISR_CACHE_SAFE``） は、キャッシュが無効なときに既定の ISR ハンドラーが動作できるかを制御します。詳細は :ref:`rmt-cache-safe` も参照してください。
- デバッグログを有効にする （``CONFIG_RMT_ENABLE_DEBUG_LOG``） は、ファームウェアのバイナリサイズが増える代わりに、デバッグログを有効にします。
- 受信関数を IRAM に配置する （``CONFIG_RMT_RECV_FUNC_IN_IRAM``） は、RMT の受信関数を置く場所（IRAM または Flash）を制御します。詳細は :ref:`rmt-cache-safe` を参照してください。

アプリケーション例
------------------

.. list::

    - :example:`peripherals/rmt/led_strip` は、RMT ペリフェラルで WS2812 の LED ストリップを駆動する方法を示します。LED の数と、流れる点灯の効果を変更できます。
    - :example:`peripherals/rmt/led_strip_simple_encoder` は、RGB ピクセルをハードウェアが認識する形式へ変換するコールバックを実装し、RMT ペリフェラルで WS2812 の LED ストリップを駆動する方法を示します。
    - :example:`peripherals/rmt/ir_nec_transceiver` は、RMT ペリフェラルで、リモコンの IR NEC プロトコルをエンコードおよびデコードする方法を示します。
    - :example:`peripherals/rmt/dshot_esc` は、RMT の TX チャネルで無限ループ送信を行う方法を示します。DShot デジタルプロトコル用の RMT エンコーダーを組み立てます。このプロトコルは、主にフライトコントローラーと電子スピードコントローラーの通信に使われ、従来のアナログプロトコルより電気的ノイズへの耐性が高くなります。
    - :example:`peripherals/rmt/onewire` は、``onewire_bus`` ライブラリで 1-wire のハードウェアプロトコルを模擬し、バス上の複数の DS18B20 温度センサーからデータを読む方法を示します。このライブラリは、RMT ペリフェラルの送信チャネルと受信チャネルの組の上に構築されています。
    :SOC_RMT_SUPPORT_TX_LOOP_COUNT: - :example:`peripherals/rmt/musical_buzzer` は、RMT の TX チャネルでパッシブブザーを駆動し、簡単な曲を再生する方法を示します。各音符は、一定の周波数と固定の長さを持つ PWM 信号で表します。
    :SOC_RMT_SUPPORT_TX_LOOP_AUTO_STOP: - :example:`peripherals/rmt/stepper_motor` は、RMT ペリフェラルで STEP/DIR インターフェースのステッピングモーターコントローラー（DRV8825 など）を駆動する方法を示します。RMT エンコーダーをプログラムすると、加速、定速、減速の各区間に S 字カーブを実装でき、ステッピングモーターを滑らかに駆動できます。

よくある質問
------------

* RMT が想定より多くのデータを送信するのはなぜですか？

    RMT 送信のエンコードは、ISR コンテキストの中で行われます。エンコード処理が長引いた場合（たとえば、手順をログに出したりトレースしたりした場合）や、割り込み遅延と優先度の高い割り込みのために遅れた場合、エンコーダーがメモリへ書き込む前に、ハードウェアのトランスミッターがメモリから読み出すことがあります。その結果、トランスミッターは古いデータを送ってしまいます。トランスミッターに一時停止して待つよう指示することはできませんが、次の方法を組み合わせると、この問題を軽減できます。

        - :cpp:member:`rmt_tx_channel_config_t::mem_block_symbols` を、{IDF_TARGET_SOC_RMT_MEM_WORDS_PER_CHANNEL} 刻みで増やします。
        - エンコード関数を、``IRAM_ATTR`` 属性で IRAM に配置します。
        - DMA が使える場合は、:cpp:member:`rmt_tx_channel_config_t::with_dma` を有効にします。
        - 最初の RMT チャネルを、別の CPU コアに固定したタスクからインストールします。共有の RMT 割り込みがそのコアで動作し、割り込みの多いペリフェラル（たとえば Wi-Fi や Bluetooth）と競合しなくなります。あとのチャネルは、別のコアからインストールしても、そのグループに加わります。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/rmt.html>`_


.. [1]
   ESP のチップシリーズによって、RMT チャネルの数は異なることがあります。詳細は [`TRM <{IDF_TARGET_TRM_EN_URL}#rmt>`__] を参照してください。ドライバーは、それ以上の RMT チャネルを要求すること自体は拒みませんが、ハードウェア資源がないときはエラーを返します。:ref:`rmt-resource-allocation` を行うときは、必ず戻り値を確認してください。

.. [2]
   コールバック関数（たとえば :cpp:member:`rmt_tx_event_callbacks_t::on_trans_done`）と、そこから呼ばれる関数も、IRAM に置いてください。これは利用者が自分で対応します。
