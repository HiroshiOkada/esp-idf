ピクセル処理アクセラレータ（PPA）
==================================

:link_to_translation:`en:[English]`

{IDF_TARGET_SOC_MEMSPI_ENCRYPTION_ALIGNMENT:default="16"}

はじめに
--------

{IDF_TARGET_NAME} には、画像の回転、スケーリング、ミラーリング、ブレンドなどの画像アルゴリズムをハードウェアレベルで高速化するピクセル処理アクセラレータ（PPA）モジュールが搭載されています。

用語
----

PPA ドライバーで使われる用語を、下表と図に示します。

.. list-table::
    :widths: 25 75
    :header-rows: 1

    * - 用語
      - 定義
    * - ピクチャ（pic）
      - システムメモリに格納された完全な画像。
    * - ブロック
      - ピクチャから一定サイズで切り出した領域で、最大サイズはピクチャ全体と同じです。
    * - ピクセル
      - PPA の文脈で扱う単位です。
    * - PPA オペレーション
      - 画像アルゴリズムの高速化の種類で、スケール・回転・ミラー（SRM）、ブレンド、フィルを含みます。
    * - PPA クライアント
      - PPA オペレーションを実行したい主体です。通常、各 PPA クライアントは特定のタスクが保持します。
    * - PPA トランザクション
      - PPA クライアントからの PPA オペレーション要求 1 回が、1 つの PPA トランザクションです。

.. figure:: ../../../_static/diagrams/ppa/pic_blk_concept.png
    :align: center
    :alt: PPA のピクチャ／ブロック用語

    PPA のピクチャ／ブロック用語

機能の概要
----------

次の各節で PPA ドライバーの設計を詳しく説明します。

- :ref:`ppa-client-registration` - PPA オペレーションを実行するために PPA クライアントを登録する方法を説明します。
- :ref:`ppa-register-callback` - PPA ドライバーのイベントコールバック関数にユーザー固有のコードをフックする方法を説明します。
- :ref:`ppa-perform-operation` - PPA オペレーションを実行する方法を説明します。
- :ref:`ppa-buffer-alignment` - PPA の入出力バッファに必要なアライメント要件を説明します。
- :ref:`ppa-thread-safety` - スレッドセーフの観点から PPA オペレーション API の使い方を説明します。
- :ref:`ppa-performance-overview` - PPA オペレーションの性能を説明します。

.. _ppa-client-registration:

PPA クライアントの登録
^^^^^^^^^^^^^^^^^^^^^^

PPA オペレーションの要求は PPA クライアントから行われます。したがって、PPA オペレーションを行う前に、まず PPA クライアントを登録する必要があります。新しいクライアントを登録するには :cpp:func:`ppa_register_client` を呼び出します。クライアントの属性は :cpp:type:`ppa_client_config_t` 構造体で指定します。

- :cpp:member:`ppa_client_config_t::oper_type` - 各 PPA オペレーション種別に対応する PPA クライアント種別が 1 つあり、登録済みの PPA クライアントは特定の 1 種類の PPA オペレーションだけを要求できます。
- :cpp:member:`ppa_client_config_t::max_pending_trans_num` - クライアントが保持できるペンディング PPA トランザクションの最大数を決めます。

各タスクが独自の PPA クライアントを登録することを推奨します。例えば、アプリケーションにタスク A とタスク B があるとします。タスク A が PPA SRM と PPA フィルの両方を必要とする場合、タスク A で PPA SRM クライアントと PPA フィルクライアントをそれぞれ 1 つずつ登録します。タスク B も PPA SRM を必要とする場合は、タスク B で別の PPA SRM クライアントを登録します。

タスクが PPA オペレーションをもう必要としない場合は、:cpp:func:`ppa_unregister_client` で対応する PPA クライアントの登録を解除できます。

.. _ppa-register-callback:

PPA イベントコールバックの登録
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

イベント（例：PPA トランザクションの完了）が発生すると、割り込みにより CPU に通知されます。特定のイベント発生時に特定の関数を呼び出したい場合は、:cpp:func:`ppa_client_register_event_callbacks` を呼び出してそのイベント用のコールバックを登録できます。PPA オペレーションを ``PPA_TRANS_MODE_NON_BLOCKING`` モードで実行する場合に特に有用です。イベントコールバックは PPA クライアントに紐づきますが、ユーザーコンテキストは PPA オペレーション API の呼び出しごとにトランザクション単位で渡されます。これにより、イベントコールバックを最大限柔軟に利用できます。

登録されたコールバック関数は割り込みコンテキストで呼ばれるため、一般的な ISR（割り込みサービスルーチン）のルールに従う必要があります。

.. _ppa-perform-operation:

PPA オペレーションの実行
^^^^^^^^^^^^^^^^^^^^^^^^

PPA クライアントを登録したら、返された :cpp:type:`ppa_client_handle_t` を使って PPA オペレーションを要求できます。

PPA オペレーションには次があります。

スケール、回転、ミラー（SRM）
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

:cpp:func:`ppa_do_scale_rotate_mirror` を呼び出し、ピクチャ内の対象ブロックに対してスケーリング、回転、ミラーリングのうち 1 つ以上を適用します。

:cpp:type:`ppa_srm_oper_config_t` の設定で混乱しないための注意点をいくつか示します。

.. list::

    - SRM オペレーションでは、:cpp:member:`ppa_in_pic_blk_config_t::buffer` と :cpp:member:`ppa_out_pic_blk_config_t::buffer` は、互いに異なるピクチャバッファへのポインタである必要があります。
    - :cpp:member:`ppa_srm_oper_config_t::scale_x` と :cpp:member:`ppa_srm_oper_config_t::scale_y` の精度は 1/16 ステップに切り捨てられます。
    - 出力ブロックの幅／高さは、入力ブロックの幅／高さ、スケール係数、回転角によって完全に決まるため、出力ブロックの幅／高さを設定する必要はありません。ただし、出力ブロックが出力ピクチャ内のオフセット位置に収まることを確認してください。
    - 入力または出力ピクチャのカラーモードが ``PPA_SRM_COLOR_MODE_YUV420`` の場合、``pic_w``、``pic_h``、``block_w``、``block_h``、``block_offset_x``、``block_offset_y`` はすべて偶数である必要があります。

.. note::

    PPA SRM は内部でバイリニアスケーリングアルゴリズムを使用します。そのため、スケール後の画像の端で色収差やコントラストの低下が生じることがあります。

ブレンド
~~~~~~~~

:cpp:func:`ppa_do_blend` を呼び出し、前景（FG）ピクチャと背景（BG）ピクチャの 2 つの対象ブロックをブレンドします。

ブレンドは通常のアルファブレンド式に従います。

:math:`A_{out} = A_b + A_f - A_b \times A_f`

:math:`C_{out} = (C_b \times A_b \times (1 - A_f) + C_f \times A_f) / (A_b + A_f - A_b \times A_f)`

ここで :math:`A_b` は背景レイヤーのアルファチャネル、:math:`A_f` は前景レイヤーのアルファチャネル、:math:`C_b` は背景レイヤーの R、G、B 成分、:math:`C_f` は前景レイヤーの R、G、B 成分に対応します。

この式は FG と BG に対して対称ではありません。:math:`A_f = 1` のとき、:math:`C_{out} = C_f`、:math:`A_{out} = 1` を計算します。つまり、FG ピクチャのカラーモードが ``PPA_BLEND_COLOR_MODE_RGB565`` または ``PPA_BLEND_COLOR_MODE_RGB888`` の場合、PPA ハードウェアがアルファ値 255 を埋める（すなわち :math:`A_f = 1`）ため、ブレンド結果は FG ブロックと同一になります。

:cpp:member:`ppa_blend_oper_config_t::bg_ck_en` または :cpp:member:`ppa_blend_oper_config_t::fg_ck_en` が ``true`` に設定されている場合、カラーキー（クロマキーとも呼ばれます）の範囲に入るピクセルはアルファブレンド処理に従いません。詳細なルールは **{IDF_TARGET_NAME} テクニカルリファレンスマニュアル**> ** Pixel-Processing Accelerator (PPA)**> ** Functional Description**> ** Layer Blending (BLEND)** [`PDF <{IDF_TARGET_TRM_EN_URL}#ppa>`__] を参照してください。

同様に、:cpp:type:`ppa_blend_oper_config_t` の設定で混乱しないための注意点です。

.. list::

    - ブレンドオペレーションでは、:cpp:member:`ppa_out_pic_blk_config_t::buffer` を、入力のいずれかの :cpp:member:`ppa_in_pic_blk_config_t::buffer` と同じポインタにできます。
    - FG と BG のブロックの幅／高さは同一である必要があり、それが出力ブロックの幅／高さになります。
    - 入力ピクチャのカラーモードが ``PPA_BLEND_COLOR_MODE_A4`` または ``PPA_BLEND_COLOR_MODE_L4`` の場合、``block_w`` と ``block_offset_x`` は偶数である必要があります。

フィル
~~~~~~

:cpp:func:`ppa_do_fill` を呼び出し、ピクチャ内の対象ブロックを塗りつぶします。

:cpp:type:`ppa_trans_mode_t` はすべての PPA オペレーション API で設定できるフィールドで、PPA オペレーション API の呼び出しがトランザクション完了までブロックするか、トランザクションが内部キューに投入された直後に戻るかを決めます。

カラールックアップテーブル（CLUT）
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

PPA はインデックス付き（パレット化とも呼ばれます）ピクチャに対応しており、ピクセルは色値ではなくカラールックアップテーブル（CLUT）へのインデックスです。:cpp:func:`ppa_set_color_lookup_table` で CLUT を設定し、:cpp:type:`ppa_clut_id_t` でどれを選ぶか指定します。

このようなピクチャを使うには、オペレーションのインデックス付きカラーモードのいずれかを選びます。ピクセルあたり 8 ビットインデックスの L8、4 ビットインデックスの L4 です。インデックス付きピクチャは入力ピクチャにだけ使えます。

.. _ppa-buffer-alignment:

バッファアライメント
^^^^^^^^^^^^^^^^^^^^

PPA はメモリアクセスの正しさを保証するため、一定のバッファアライメントルールを要求します。

- キャッシュラインアライメント（出力バッファのみ）:

    - バッファがキャッシュ可能なメモリ領域にある場合、``out.buffer`` のアドレスと ``out.buffer_size`` はキャッシュラインサイズにアライメントされている必要があります。

- フラッシュ暗号化アライメント（フラッシュ暗号化が有効で、バッファが外部メモリにある場合）:

    - ブロックのバイト幅は {IDF_TARGET_SOC_MEMSPI_ENCRYPTION_ALIGNMENT} バイトにアライメントされている必要があります。
    - ブロックの各行の開始アドレスは {IDF_TARGET_SOC_MEMSPI_ENCRYPTION_ALIGNMENT} バイトにアライメントされている必要があります。

    さらに、暗号化された外部メモリにアクセスする場合、PPA の DMA データバースト長は {IDF_TARGET_SOC_MEMSPI_ENCRYPTION_ALIGNMENT} バイト以上である必要があります。より小さいバースト長が設定されている場合、ドライバーはこの要件を満たすよう自動的に増やします。

    .. warning::

        SRM エンジンはマクロブロック単位でピクチャを処理するため、マクロブロックのアライメントは制御できません。バッファが外部メモリにある場合、SRM オペレーションはフラッシュ暗号化と併用できません。

.. _ppa-thread-safety:

スレッドセーフ
^^^^^^^^^^^^^^

PPA ドライバーは、次のすべての状況で PPA オペレーション API 呼び出しのスレッドセーフを保証しています。

.. list::

    - 1 つのタスク内で、異なる種類のクライアント間
    - 異なるタスク間で、同じ種類のクライアント間
    - 異なるタスク間で、異なる種類のクライアント間

.. _ppa-performance-overview:

性能の概要
^^^^^^^^^^

PPA オペレーションは入力ピクチャの対象ブロックに対して実行されます。したがって、PPA トランザクションの完了時間はブロック内のデータ量に比例します。ピクチャ全体のサイズは性能に影響しません。さらに重要なのは、ピクチャが PSRAM 領域にある場合、PPA の性能は PSRAM 帯域幅に大きく依存することです。多くのペリフェラルが同時に PSRAM を読み書きしていると、PPA オペレーションの性能は大きく低下します。

アプリケーション例
^^^^^^^^^^^^^^^^^^

* :example:`peripherals/ppa/ppa_transform` - PPA による画像変換の例です。組み込み RGB565 画像を SRM で変換し、フィルで枠を付け、base64 で出力してホスト側で PPM 再構成とゴールデン画像比較を行います。
* :example:`peripherals/ppa/ppa_color_key` - PPA ブレンドのカラーキー例です。ソフトウェアで中央寄せの RGB888 グロー前景を生成し、組み込み RGB565 画像上で 2 種類のブレンド効果を示します。キー指定の赤い ``ESP32`` テキストをグローで置き換える効果と、キー指定テキストを保持しつつ非キー領域にグローをブレンドする効果です。両結果を base64 で出力し、ホスト側で PPM 再構成とゴールデン画像比較を行います。
* :example:`peripherals/ppa/ppa_palette` - PPA カラールックアップテーブルの例です。ピクセルに色ではなく UI 役割のインデックスを格納する L8 インデックスピクチャに小さなダッシュボード UI を描画し、各ブレンド前に CLUT だけを再設定することで、昼・夜・高コントラストの 3 テーマに画面全体を切り替えます。3 つの結果を base64 で出力し、ホスト側で PPM 再構成とゴールデン画像比較を行います。
* :example:`peripherals/ppa/ppa_freetype` - PPA と FreeType によるアイコン合成の例です。``espressif/freetype`` コンポーネントで Font Awesome アイコンのコードポイント（2 行×3 列）を小さなグリフ単位の A8 アルファマスクにラスタライズし、PPA ブレンドエンジンで固定アイコン色のソフトウェア生成グラデーション上に各グリフを合成します。最終的な RGB565 フレームを base64 で出力し、ホスト側で PPM 再構成とゴールデン画像比較を行います。

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/ppa.html>`_
