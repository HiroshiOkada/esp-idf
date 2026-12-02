ハードウェア抽象化
==================

:link_to_translation:`en:[English]`

ESP-IDF はハードウェア抽象化の API 群を提供します。これらの API により、ESP-IDF ドライバーだけを使う場合よりも柔軟に、異なる抽象化レベルでペリフェラルを制御できます。ESP-IDF のハードウェア抽象化は、高性能なベアメタルドライバーの記述や、ESP チップを別プラットフォームへ移植する試みに有用です。

本ガイドは次の節に分かれています。

    1. :ref:`hw-abstraction-architecture`
    2. :ref:`hw-abstraction-ll-layer`
    3. :ref:`hw-abstraction-hal-layer`

.. warning::

    ハードウェア抽象化 API（ドライバーと ``xxx_types.h`` を除く）は実験的機能とみなされ、公開 API とはみなされません。ハードウェア抽象化 API は ESP-IDF のバージョニング方式における API 名変更の制限に従いません。つまり、メジャーリリース以外のバージョン間でもハードウェア抽象化 API が変更される可能性があります。

.. note::

    本ドキュメントは主にペリフェラルのハードウェア抽象化に焦点を当てていますが、抽象化の特定の層はハードウェアの他の側面、たとえば CPU 機能の一部も部分的に抽象化します。

.. _hw-abstraction-architecture:

アーキテクチャ
--------------

ESP-IDF におけるハードウェア抽象化は、次の層で構成され、低い抽象化レベル（ハードウェアに近い）から高い抽象化レベル（ハードウェアから離れた）へと並びます。

- Low Level（LL）層
- Hardware Abstraction Layer（HAL）
- ドライバー層

各ハードウェアモジュールには独立した ``esp_hal_xxx`` コンポーネントがあり、そのモジュールの LL と HAL の両方を含みます。各層は下の層に依存します。つまりドライバーは HAL に、HAL は LL に、LL はレジスタヘッダーファイルに依存します。

特定のペリフェラル ``xxx`` について、ハードウェア抽象化は一般に下表に示すヘッダーファイルで構成されます。**ターゲット固有** のファイルはターゲットごとに別実装（チップごとに別コピー）がありますが、``#include`` 指令はターゲット非依存のままです。ビルドシステムが正しい版のヘッダーとソースを自動的に含めます。

.. |br| raw:: html

    <br>

.. list-table:: ハードウェア抽象化ヘッダーファイル
    :widths: 25 5 70
    :header-rows: 1

    * - Include |br| 指令
      - ターゲット |br| 固有
      - 説明
    * - ``#include 'soc/xxx_caps.h"``
      - Y
      - このヘッダーには、{IDF_TARGET_NAME} のペリフェラル ``xxx`` の各種能力を示す C マクロの一覧が含まれます。ペリフェラルのハードウェア能力には、チャネル数、DMA サポート、ハードウェア FIFO/バッファ長などがあります。
    * - ``#include "soc/xxx_struct.h"`` |br| ``#include "soc/xxx_reg.h"``
      - Y
      - 2 つのヘッダーには、ペリフェラルのレジスタを C 構造体形式と C マクロ形式で表現したものがあり、いずれかでレジスタレベルの操作が可能です。
    * - ``#include "soc/xxx_pins.h"``
      - Y
      - ペリフェラルの特定信号が {IDF_TARGET_NAME} の特定ピンにマップされる場合、C マクロとしてこのヘッダーに定義されます。
    * - ``#include "soc/xxx_periph.h"``
      - N
      - このヘッダーは主に利便性のため、``xxx_caps.h``、``xxx_struct.h``、``xxx_reg.h`` を自動的にインクルードするヘッダーです。
    * - ``#include "hal/xxx_types.h``
      - N
      - このヘッダーには、LL、HAL、ドライバー層で共有する型定義とマクロが含まれます。さらに公開 API とみなされ、アプリケーションレベルからインクルードできます。共有型と定義は、実装に依存しない概念に関連することが多いです。たとえば次のとおりです。

          - フレーム、モード、共通バス速度など、プロトコル関連の型/マクロ
          - 実装に依存しない、あらゆる実装に存在しそうな ``xxx`` ペリフェラルの特性（チャネル、動作モード、信号増幅や減衰強度など）
    * - ``#include "hal/xxx_ll.h"``
      - Y
      - このヘッダーにはハードウェア抽象化の Low Level（LL）層が含まれます。LL 層 API は主にレジスタ操作を読みやすい関数に抽象化します。
    * - ``#include "hal/xxx_hal.h"``
      - Y
      - Hardware Abstraction Layer（HAL）は、ペリフェラル操作の手順を関数（バッファ読み出し、送信開始、イベント処理など）に抽象化します。HAL は LL 層の上に構築されます。
    * - ``#include "driver/xxx.h"``
      - N
      - ドライバー層は ESP-IDF のハードウェア抽象化の最上位です。ドライバー層 API は ESP-IDF アプリケーションから呼ばれることを想定し、内部で OS プリミティブを利用します。したがってイベント駆動で、マルチスレッド環境で使えます。


.. _hw-abstraction-ll-layer:

LL（Low Level）層
-----------------

LL 層の主目的は、レジスタフィールドへのアクセスを理解しやすい関数に抽象化することです。LL 関数は本質的に各種入出力引数を get/set 関数形式のペリフェラルレジスタフィールドに変換します。レジスタフィールドに必要なビットシフト、マスク、オフセット、エンディアンはすべて LL 関数が処理します。

.. code-block:: c

    //Inside xxx_ll.h

    static inline void xxx_ll_set_baud_rate(xxx_dev_t *hw,
                                            xxx_ll_clk_src_t clock_source,
                                            uint32_t baud_rate) {
        uint32_t src_clk_freq = (source_clk == XXX_SCLK_APB) ? APB_CLK_FREQ : REF_CLK_FREQ;
        uint32_t clock_divider = src_clk_freq / baud;
        // Set clock select field
        hw->clk_div_reg.divider = clock_divider >> 4;
        // Set clock divider field
        hw->config.clk_sel = (source_clk == XXX_SCLK_APB) ? 0 : 1;
    }

    static inline uint32_t xxx_ll_get_rx_byte_count(xxx_dev_t *hw) {
        return hw->status_reg.rx_cnt;
    }

上記のコード片は、ペリフェラル ``xxx`` の典型的な LL 関数を示しています。LL 関数は通常、次の特性を持ちます。

- すべての LL 関数は ``static inline`` と定義され、コンパイラ最適化により呼び出しオーバーヘッドが最小になります。インライン化は保証されないため、キャッシュ無効時（たとえば IRAM ISR コンテキスト）に呼ぶ LL 関数は ``__attribute__((always_inline))`` を付けるべきです。
- 最初の引数は ``xxx_dev_t`` 型へのポインタである必要があります。``xxx_dev_t`` 型はペリフェラルレジスタを表す構造体であり、最初の引数は常にペリフェラルレジスタの先頭アドレスへのポインタです。ペリフェラルに同一レイアウトの複数チャネルがある場合、``xxx_dev_t *hw`` は特定チャネルのレジスタを指すことがあります。
- LL 関数は短く、多くの場合決定的です。最悪でも LL 関数の実行時間はコンパイル時に決定できます。したがって LL 関数内のループは有限に境界づけられる必要がありますが、現状いくつかの例外があります。
- LL 関数はスレッドセーフではありません。レジスタやレジスタフィールドへの同時アクセスは、上位層（ドライバー層）が保証する責任です。


.. _hw-abstraction-hal-layer:

HAL（Hardware Abstraction Layer）
---------------------------------

HAL 層は、ペリフェラルの動作プロセスを一般的手順の集合としてモデル化し、各手順に関連関数を持ちます。各手順では、ペリフェラルのレジスタ実装の詳細（どのレジスタを設定/読むか）が HAL によって隠蔽（抽象化）されます。ペリフェラル動作を機能的な手順の集合としてモデル化することで、ターゲットやチップ版間のペリフェラル実装の細かな差異を HAL が透明に処理できます。つまり、特定ペリフェラルの HAL API は、複数ターゲット/チップ版でほぼ同じままです。

以下の HAL 関数例はウォッチドッグタイマー HAL から選ばれており、各関数が WDT 動作ライフサイクルの 1 手順に対応し、HAL がペリフェラル動作を機能的な手順へ抽象化する様子を示します。

.. code-block:: c

    // Initialize one of the WDTs
    void wdt_hal_init(wdt_hal_context_t *hal, wdt_inst_t wdt_inst, uint32_t prescaler, bool enable_intr);

    // Configure a particular timeout stage of the WDT
    void wdt_hal_config_stage(wdt_hal_context_t *hal, wdt_stage_t stage, uint32_t timeout, wdt_stage_action_t behavior);

    // Start the WDT
    void wdt_hal_enable(wdt_hal_context_t *hal);

    // Feed (i.e., reset) the WDT
    void wdt_hal_feed(wdt_hal_context_t *hal);

    // Handle a WDT timeout
    void wdt_hal_handle_intr(wdt_hal_context_t *hal);

    // Stop the WDT
    void wdt_hal_disable(wdt_hal_context_t *hal);

    // De-initialize the WDT
    void wdt_hal_deinit(wdt_hal_context_t *hal);

.. _hw-abstraction-hal-layer-disable-rtc-wdt:

RTC_WDT を無効にする
^^^^^^^^^^^^^^^^^^^^

.. code-block:: c

    wdt_hal_context_t rtc_wdt_ctx = RWDT_HAL_CONTEXT_DEFAULT();
    wdt_hal_write_protect_disable(&rtc_wdt_ctx);
    wdt_hal_disable(&rtc_wdt_ctx);
    wdt_hal_write_protect_enable(&rtc_wdt_ctx);

.. _hw-abstraction-hal-layer-feed-rtc-wdt:

RTC_WDT カウンタをリセットする
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. code-block:: c

    wdt_hal_context_t rtc_wdt_ctx = RWDT_HAL_CONTEXT_DEFAULT();
    wdt_hal_write_protect_disable(&rtc_wdt_ctx);
    wdt_hal_feed(&rtc_wdt_ctx);
    wdt_hal_write_protect_enable(&rtc_wdt_ctx);

HAL 関数は一般に次の特性を持ちます。

- HAL 関数の最初の引数は ``xxx_hal_context_t *`` 型です。HAL コンテキスト型は、特定のペリフェラルインスタンスに関する情報を保持するために使われます。HAL コンテキストは ``xxx_hal_init()`` で初期化され、次のような情報を格納できます。

    - このインスタンスのチャネル番号
    - ペリフェラル（またはチャネル）のレジスタへのポインタ（``xxx_dev_t *`` 型）
    - 進行中トランザクションに関する情報（たとえば使用中の DMA 記述子リストへのポインタ）
    - インスタンス向けの設定値（たとえばチャネル設定）
    - インスタンスの状態を維持する変数（たとえばトランザクション完了待ちを示すフラグ）

- HAL 関数にキュー、セマフォ、ミューテックスなどの OS プリミティブを含めてはいけません。同期/並行性は上位層（ドライバー）で扱います。
- 一部のペリフェラルでは HAL でさらに抽象化できない手順があり、結果として LL 関数の直接ラッパー（またはマクロ）になります。
- 一部の HAL 関数は IRAM に配置され、``IRAM_ATTR`` を持つか、別の ``xxx_hal_iram.c`` ソースファイルに置かれることがあります。
