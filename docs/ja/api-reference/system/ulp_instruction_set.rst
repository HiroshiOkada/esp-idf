{IDF_TARGET_NAME} ULP コプロセッサ命令セット
=================================================

:link_to_translation:`en:[English]`

{IDF_TARGET_NAME} ULP FSM コプロセッサ・アセンブラが使用する命令について詳しく説明します。

ULP FSM コプロセッサには R0、R1、R2、R3 とラベル付けされた 4 本の 16 ビット汎用レジスタがあります。またループ実装に使える 8 ビットのカウンタ・レジスタ （``stage_cnt``） があります。ステージ・カウント・レジスタは専用命令でアクセスします。

ULP コプロセッサは RTC_SLOW_MEM メモリ領域 8 KB にアクセスできます。メモリは 32 ビット・ワード単位でアドレス指定されます。``RTC_CNTL``、``RTC_IO``、``SENS`` 周辺機器のレジスタにもアクセスできます。

すべての命令は 32 ビットです。命令の実行時間とフェッチ時間は命令により異なります。:ref:`ulp-fsm-instruction-execution-time` および以下の各命令のサイクル数を参照してください。

命令の構文は大文字・小文字を区別しません。レジスタ名・命令名ともに、大文字と小文字を任意に混在させて使えます。

.. _ulp-fsm-addressing:

アドレス指定に関する注意
------------------------

{IDF_TARGET_NAME} ULP FSM コプロセッサの ``JUMP``、``ST``、``LD`` 系命令では、使用するアドレス引数の種類に応じて、次のようにアドレス引数を指定する必要があります。

- アドレス引数がラベルとして渡される場合、命令はアドレスを 32 ビット・ワード単位で表すことを期待します。

  次のサンプル・プログラムを考えます::

    entry:
            NOP
            NOP
            NOP
            NOP
    loop:
            MOVE R1, loop
            JUMP R1

  このプログラムをアセンブルしてリンクすると、ラベル ``loop`` のアドレスは 16 （バイト単位） になります。一方 ``JUMP`` 命令は、レジスタ ``R1`` に格納されたアドレスが 32 ビット・ワード単位であることを期待します。この一般的なケースに対応するため、アセンブラは ``MOVE`` 命令を生成するときにラベル ``loop`` のアドレスをバイトからワードへ変換します。したがって、生成されるコードは次と同等になります::

    0000    NOP
    0004    NOP
    0008    NOP
    000c    NOP
    0010    MOVE R1, 4
    0014    JUMP R1

- 別のケースは、``MOVE`` 命令の引数がラベルではなく定数のときです。この場合、アセンブラは **変換せず値をそのまま使います**::

            .set        val, 0x10
            MOVE        R1, val

  この場合、``R1`` にロードされる値は ``0x10`` です。

  ただし、``LD`` および ``ST`` 命令で即値をオフセットとして使う場合、アセンブラはアドレス引数をバイト単位とみなし、命令実行前に 32 ビット・ワードへ変換します::

            ST R1, R2, 4        // offset = 4 bytes; Mem[R2 + 4 / 4] = R1

  この場合、R1 の値は [R2 + offset / 4] が指すメモリ位置に格納されます。

  次のコードを考えます::

            .global array
    array:  .long 0
            .long 0
            .long 0
            .long 0

            MOVE R1, array
            MOVE R2, 0x1234
            ST R2, R1, 0      // R2 の値を配列の最初の要素へ書き込み、
                              // すなわち array[0]

            ST R2, R1, 4      // R2 の値を配列の 2 番目の要素へ書き込み、
                              // （4 バイト・オフセット）、すなわち array[1]

            ADD R1, R1, 2     // R1 が 32 ビット・ワード単位のアドレスを保持するため、アドレスを 2 ワード （8 バイト） 増分
            ST R2, R1, 0      // R2 の値を配列の 3 番目の要素へ書き込み、
                              // すなわち array[2]

.. _ulp-fsm-instruction-execution-time:

命令実行時間に関する注意
-------------------------------------

ULP コプロセッサは ``RTC_FAST_CLK`` でクロック供給され、通常は内部 8 MHz 発振器に由来します。正確な ULP クロック周波数が必要なアプリケーションは、メイン XTAL クロックに対して較正できます::

    #include "soc/rtc.h"

    // calibrate 8M/256 clock against XTAL, get 8M/256 clock period
    uint32_t rtc_8md256_period = rtc_clk_cal(CLK_CAL_RC_FAST_D256, 100);
    uint32_t rtc_fast_freq_hz = 1000000ULL * (1 << RTC_CLK_CAL_FRACT) * 256 / rtc_8md256_period;

ULP コプロセッサは各命令のフェッチに一定のクロック・サイクル、実行にも命令に応じたサイクル数を要します。実行時間の詳細は以下の各命令の説明を参照してください。

命令フェッチ時間は次のとおりです。

- 2 クロック・サイクル — ALU 命令および分岐命令の直後の命令
- 4 クロック・サイクル — その他の場合

RTC メモリおよび RTC レジスタへアクセスするとき、ULP コプロセッサの優先度はメイン CPU より低くなります。メイン CPU が ULP と同じメモリ領域にアクセスしている間、ULP コプロセッサの実行が一時停止されることがあります。

.. only:: esp32s2 or esp32s3

    ESP32 ULP と {IDF_TARGET_NAME} ULP 命令セットの違い
    -------------------------------------------------------------------------

    ESP32 ULP FSM コプロセッサと比べ、{IDF_TARGET_NAME} ULP FSM コプロセッサは拡張された命令セットを持ちます。{IDF_TARGET_NAME} ULP FSM は ESP32 ULP FSM とバイナリ互換ではありませんが、ESP32 ULP FSM 向けにアセンブルしたプログラムは再ビルド後に {IDF_TARGET_NAME} ULP FSM で動作することが期待されます。

    {IDF_TARGET_NAME} ULP FSM に追加された新しい命令は次のとおりです: ``LDL``、``LDH``、``STL``、``STH``、``ST32``、``STO``、``STI``、``STI32``。


以下にすべての命令の詳細を示します。

.. _NOP - No Operation:

**NOP** - No Operation
----------------------

**構文**

  **NOP**

**オペランド**

  なし

**サイクル**

  実行 2 サイクル、次命令のフェッチ 4 サイクル

**説明**

  操作は行われません。PC のみがインクリメントされます。

**例**::

  1:    NOP


.. _ADD - Add to Register:

**ADD** - Add to Register
-------------------------

**構文**

    **ADD**      **Rdst, Rsrc1, Rsrc2**

    **ADD**      **Rdst, Rsrc1, imm**


**オペランド**

  - **Rdst** - レジスタ R[0..3]
  - **Rsrc1** - レジスタ R[0..3]
  - **Rsrc2** - レジスタ R[0..3]
  - **Imm** - 16 ビット符号付き値

**サイクル**

  実行 2 サイクル、次命令のフェッチ 4 サイクル

**説明**

  この命令は、あるソース・レジスタを別のソース・レジスタまたは 16 ビット符号付き値に加算し、結果をデスティネーション・レジスタに格納します。

  この命令は自動スケーリングのない即値スカラー演算を行います （:math:`R_{dst} = R_{src1} + imm`）。メモリ・アドレス指定に使うレジスタは 32 ビット・ワード単位のアドレスを保持するため、即値 ``N`` を直接加算するとメモリ・ポインタは ``N`` ワード （``N × 4`` バイト） 進みます。

**例**::

  1:    ADD R1, R2, R3        // R1 = R2 + R3

  2:    Add R1, R2, 0x1234    // R1 = R2 + 0x1234

  3:    .set value1, 0x03     // 定数 value1=0x03
        Add R1, R2, value1    // R1 = R2 + value1

  4:    .global label         // 変数ラベルの宣言
        add R1, R2, label     // R1 = R2 + label
          ...
        label: nop            // 変数ラベルの定義


.. _SUB - Subtract from Register:

**SUB** - Subtract from Register
--------------------------------

**構文**

  **SUB** **Rdst, Rsrc1, Rsrc2**

  **SUB** **Rdst, Rsrc1, imm**

**オペランド**

  - **Rdst**  - レジスタ R[0..3]
  - **Rsrc1** - レジスタ R[0..3]
  - **Rsrc2** - レジスタ R[0..3]
  - **Imm**   - 16 ビット符号付き値

**サイクル**

  実行 2 サイクル、次命令のフェッチ 4 サイクル

**説明**

  この命令は、あるソース・レジスタから別のソース・レジスタを減算するか、ソース・レジスタから 16 ビット符号付き値を減算し、結果をデスティネーション・レジスタに格納します。

**例**::

  1:         SUB R1, R2, R3             // R1 = R2 - R3

  2:         sub R1, R2, 0x1234         // R1 = R2 - 0x1234

  3:         .set value1, 0x03          // 定数 value1=0x03
             SUB R1, R2, value1         // R1 = R2 - value1
  4:         .global label              // 変数ラベルの宣言
             SUB R1, R2, label          // R1 = R2 - label
               ....
    label:   nop                        // 変数ラベルの定義


.. _AND - Bitwise Logical AND of Two Operands:

**AND** - Bitwise Logical AND of Two Operands
---------------------------------------------

**構文**

    **AND** **Rdst, Rsrc1, Rsrc2**

    **AND** **Rdst, Rsrc1, imm**

**オペランド**

  - **Rdst** - レジスタ R[0..3]
  - **Rsrc1** - レジスタ R[0..3]
  - **Rsrc2** - レジスタ R[0..3]
  - **Imm** - 16 ビット符号付き値

**サイクル**

  実行 2 サイクル、次命令のフェッチ 4 サイクル

**説明**

  この命令は、ソース・レジスタと別のソース・レジスタまたは 16 ビット符号付き値のビット単位論理 AND を行い、結果をデスティネーション・レジスタに格納します。

**例**::

  1:        AND R1, R2, R3          // R1 = R2 & R3

  2:        AND R1, R2, 0x1234      // R1 = R2 & 0x1234

  3:        .set value1, 0x03       // 定数 value1=0x03
            AND R1, R2, value1      // R1 = R2 & value1

  4:        .global label           // 変数ラベルの宣言
            AND R1, R2, label       // R1 = R2 & label
                ...
    label:  nop                     // 変数ラベルの定義


.. _OR - Bitwise Logical OR of Two Operands:

**OR** - Bitwise Logical OR of Two Operands
-------------------------------------------

**構文**

  **OR** **Rdst, Rsrc1, Rsrc2**

  **OR** **Rdst, Rsrc1, imm**

**オペランド**

  - **Rdst** - レジスタ R[0..3]
  - **Rsrc1** - レジスタ R[0..3]
  - **Rsrc2** - レジスタ R[0..3]
  - **Imm** - 16 ビット符号付き値

**サイクル**

  実行 2 サイクル、次命令のフェッチ 4 サイクル

**説明**

  この命令は、ソース・レジスタと別のソース・レジスタまたは 16 ビット符号付き値のビット単位論理 OR を行い、結果をデスティネーション・レジスタに格納します。

**例**::

  1:       OR R1, R2, R3           // R1 = R2 || R3

  2:       OR R1, R2, 0x1234       // R1 = R2 || 0x1234

  3:       .set value1, 0x03       // 定数 value1=0x03
           OR R1, R2, value1       // R1 = R2 || value1

  4:       .global label           // 変数ラベルの宣言
           OR R1, R2, label        // R1 = R2 || label
           ...
    label: nop                     // 変数ラベルの定義


.. _LSH - Logical Shift Left:

**LSH** - Logical Shift Left
----------------------------

**構文**

  **LSH** **Rdst, Rsrc1, Rsrc2**

  **LSH** **Rdst, Rsrc1, imm**

**オペランド**

  - **Rdst** - レジスタ R[0..3]
  - **Rsrc1** - レジスタ R[0..3]
  - **Rsrc2** - レジスタ R[0..3]
  - **Imm** - 16 ビット符号付き値

**サイクル**

  実行 2 サイクル、次命令のフェッチ 4 サイクル

**説明**

  この命令は、別のソース・レジスタまたは 16 ビット符号付き値で指定したビット数だけソース・レジスタを論理左シフトし、結果をデスティネーション・レジスタに格納します。

.. note::

  15 ビットを超えるシフト操作の結果は未定義です。

**例**::

  1:       LSH R1, R2, R3            // R1 = R2 << R3

  2:       LSH R1, R2, 0x03          // R1 = R2 << 0x03

  3:       .set value1, 0x03         // 定数 value1=0x03
           LSH R1, R2, value1        // R1 = R2 << value1

  4:       .global label             // 変数ラベルの宣言
           LSH R1, R2, label         // R1 = R2 << label
           ...
    label:  nop                      // 変数ラベルの定義


.. _RSH - Logical Shift Right:

**RSH** - Logical Shift Right
-----------------------------

**構文**

   **RSH** **Rdst, Rsrc1, Rsrc2**

   **RSH** **Rdst, Rsrc1, imm**

**オペランド**

  - **Rdst** - レジスタ R[0..3]
  - **Rsrc1** - レジスタ R[0..3]
  - **Rsrc2** - レジスタ R[0..3]
  - **Imm** - 16 ビット符号付き値

**サイクル**

  実行 2 サイクル、次命令のフェッチ 4 サイクル

**説明**

  この命令は、別のソース・レジスタまたは 16 ビット符号付き値で指定したビット数だけソース・レジスタを論理右シフトし、結果をデスティネーション・レジスタに格納します。

.. note::

   15 ビットを超えるシフト操作の結果は未定義です。

**例**::

  1:        RSH R1, R2, R3              // R1 = R2 >> R3

  2:        RSH R1, R2, 0x03            // R1 = R2 >> 0x03

  3:        .set value1, 0x03           // 定数 value1=0x03
            RSH R1, R2, value1          // R1 = R2 >> value1

  4:        .global label               // 変数ラベルの宣言
            RSH R1, R2, label           // R1 = R2 >> label
    label:  nop                         // 変数ラベルの定義


.. _MOVE – Move to Register:

**MOVE** – Move to Register
---------------------------

**構文**

  **MOVE**     **Rdst, Rsrc**

  **MOVE**     **Rdst, imm**

**オペランド**

  - **Rdst** – レジスタ R[0..3]
  - **Rsrc** – レジスタ R[0..3]
  - **Imm**  – 16-bit signed value

**サイクル**

  実行 2 サイクル、次命令のフェッチ 4 サイクル

**説明**

   この命令は、ソース・レジスタまたは 16 ビット符号付き値をデスティネーション・レジスタへ移動します。

.. note::

    即値としてラベルを使う場合、ラベルのアドレスはバイトからワードへ変換されます。``LD``、``ST``、``JUMP`` 命令はアドレス・レジスタの値をバイトではなくワード単位で表すことを期待するためです。詳細は :ref:`ulp-fsm-addressing` を参照してください。


**例**::

  1:        MOVE       R1, R2            // R1 = R2

  2:        MOVE       R1, 0x03          // R1 = 0x03

  3:        .set       value1, 0x03      // 定数 value1=0x03
            MOVE       R1, value1        // R1 = value1

  4:        .global     label            // ラベルの宣言
            MOVE        R1, label        // R1 = address_of(label) / 4
            ...
    label:  nop                          // ラベルの定義


.. _ST – Store Data to the Memory:

**ST** – Store Data to the Memory
---------------------------------

**構文**

  **ST**     **Rsrc, Rdst, offset**

**オペランド**

  - **Rsrc** – レジスタ R[0..3]。格納する 16 ビット値を保持
  - **Rdst** – レジスタ R[0..3]。デスティネーションのアドレス （32 ビット・ワード単位）
  - **Offset** – 13 ビット符号付き値。オフセット （バイト単位）

**サイクル**

  実行 4 サイクル、次命令のフェッチ 4 サイクル

**説明**

  この命令は Rsrc の 16 ビット値を、アドレス Rdst + offset のメモリの下位ハーフワードに格納します。上位ハーフワードには現在のプログラム・カウンタ （PC） （ワード単位、左に 5 ビットシフト） と Rdst （0..3） の OR が書き込まれます::

    Mem[Rdst + offset / 4]{31:0} = {PC[10:0], 3'b0, Rdst, Rsrc[15:0]}

  アプリケーションは上位 16 ビットを使い、ULP プログラムのどの命令が特定のワードをメモリに書き込んだかを判定できます。

.. note::

    バイトで指定されたオフセットは、実行前に 32 ビット・ワード・オフセットへ変換されます。詳細は :ref:`ulp-fsm-addressing` を参照してください。

**例**::

  1:        ST  R1, R2, 0x12        // MEM[R2 + 0x12 / 4] = R1

  2:        .data                   // データ・セクション定義
    Addr1:  .word     123           // ラベル Addr1 を 16 ビットで定義
            .set      offs, 0x00    // 定数 offs を定義
            .text                   // テキスト・セクション定義
            MOVE      R1, 1         // R1 = 1
            MOVE      R2, Addr1     // R2 = Addr1
            ST        R1, R2, offs  // MEM[R2 +  0 / 4] = R1
                                    // MEM[Addr1 + 0] will be 32'h600001

.. only:: esp32s2 or esp32s3

    **STL** – Store Data to the Lower 16 Bits of 32-bit Memory
    ----------------------------------------------------------

    **構文**

      **STL**    **Rsrc, Rdst, offset, Label**

    **オペランド**

      - **Rsrc** – レジスタ R[0..3]。格納する 16 ビット値を保持
      - **Rdst** – レジスタ R[0..3]。デスティネーションのアドレス （32 ビット・ワード単位）
      - **Offset** – 11 ビット符号付き値。オフセット （バイト単位）
      - **Label** – 2 ビットのユーザー定義符号なし値

    **サイクル**

      実行 4 サイクル、次命令のフェッチ 4 サイクル

    **説明**

      この命令は Rsrc の 16 ビット値を、アドレス [Rdst + offset / 4] のメモリの下位ハーフワードに格納します::

        Mem[Rdst + offset / 4]{15:0} = {Rsrc[15:0]}
        Mem[Rdst + offset / 4]{15:0} = {Label[1:0],Rsrc[13:0]}

      ``ST`` と ``STL`` 命令は互換的に使え、以前の ULP コア・バージョンとの後方互換性のために提供されています。

    .. note::

        バイトで指定されたオフセットは、実行前に 32 ビット・ワード・オフセットへ変換されます。詳細は :ref:`ulp-fsm-addressing` を参照してください。

    **例**::

      1:        STL  R1, R2, 0x12           // MEM[R2 + 0x12 / 4] = R1

      2:        .data                       // データ・セクション定義
        Addr1:  .word     123               // ラベル Addr1 を 16 ビットで定義
                .set      offs, 0x00        // 定数 offs を定義
                .text                       // テキスト・セクション定義
                MOVE      R1, 1             // R1 = 1
                MOVE      R2, Addr1         // R2 = Addr1
                STL       R1, R2, offs      // MEM[R2 +  0 / 4] = R1
                                            // MEM[Addr1 + 0] will be 32'hxxxx0001
      3:
                MOVE      R1, 1             // R1 = 1
                STL       R1, R2, 0x12, 1   // MEM[R2 + 0x12 / 4] = 0xxxxx4001


    **STH** – Store data to the higher 16 bits of 32-bit memory
    -----------------------------------------------------------

    **構文**

      **STH**     **Rsrc, Rdst, offset, Label**

    **オペランド**

      - **Rsrc** – レジスタ R[0..3]。格納する 16 ビット値を保持
      - **Rdst** – レジスタ R[0..3]。デスティネーションのアドレス （32 ビット・ワード単位）
      - **Offset** – 11 ビット符号付き値。オフセット （バイト単位）
      - **Label** – 2 ビットのユーザー定義符号なし値

    **サイクル**

      実行 4 サイクル、次命令のフェッチ 4 サイクル

    **説明**

      この命令は Rsrc の 16 ビット値を、アドレス [Rdst + offset / 4] のメモリの上位ハーフワードに格納します::

        Mem[Rdst + offset / 4]{31:16} = {Rsrc[15:0]}
        Mem[Rdst + offset / 4]{31:16} = {Label[1:0],Rsrc[13:0]}

    .. note::

        バイトで指定されたオフセットは、実行前に 32 ビット・ワード・オフセットへ変換されます。詳細は :ref:`ulp-fsm-addressing` を参照してください。

    **例**::

      1:        STH  R1, R2, 0x12           // MEM[R2 + 0x12 / 4][31:16] = R1

      2:        .data                       // データ・セクション定義
        Addr1:  .word     123               // ラベル Addr1 を 16 ビットで定義
                .set      offs, 0x00        // 定数 offs を定義
                .text                       // テキスト・セクション定義
                MOVE      R1, 1             // R1 = 1
                MOVE      R2, Addr1         // R2 = Addr1
                STH       R1, R2, offs      // MEM[R2 +  0 / 4] = R1
                                            // MEM[Addr1 + 0] will be 32'h0001xxxx
      3:
                MOVE      R1, 1             // R1 = 1
                STH       R1, R2, 0x12, 1   // MEM[R2 + 0x12 / 4] 0x4001xxxx


    **ST32** – Store 32-bits data to the 32-bits memory
    ---------------------------------------------------

    **構文**

      **ST32**     **Rsrc, Rdst, offset, Label**

    **オペランド**

      - **Rsrc** – レジスタ R[0..3]。格納する 16 ビット値を保持
      - **Rdst** – レジスタ R[0..3]。デスティネーションのアドレス （32 ビット・ワード単位）
      - **Offset** – 11 ビット符号付き値。オフセット （バイト単位）
      - **Label** – 2 ビットのユーザー定義符号なし値

    **サイクル**

      実行 4 サイクル、次命令のフェッチ 4 サイクル

    **説明**

      この命令は PC 値の 11 ビット、ラベル値、および Rsrc の 16 ビット値を、アドレス [Rdst + offset / 4] の 32 ビット・メモリに格納します::

        Mem[Rdst + offset / 4]{31:0} = {PC[10:0],0[2:0],Label[1:0],Rsrc[15:0]}

    .. note::

        バイトで指定されたオフセットは、実行前に 32 ビット・ワード・オフセットへ変換されます。詳細は :ref:`ulp-fsm-addressing` を参照してください。

    **例**::

      1:        ST32  R1, R2, 0x12, 0       // MEM[R2 + 0x12 / 4][31:0] = {PC[10:0],0[2:0],Label[1:0],Rsrc[15:0]}

      2:        .data                       // データ・セクション定義
        Addr1:  .word     123               // ラベル Addr1 を 16 ビットで定義
                .set      offs, 0x00        // 定数 offs を定義
                .text                       // テキスト・セクション定義
                MOVE      R1, 1             // R1 = 1
                MOVE      R2, Addr1         // R2 = Addr1
                ST32      R1, R2, offs, 1   // MEM[R2 +  0] = {PC[10:0],0[2:0],Label[1:0],Rsrc[15:0]}
                                            // MEM[Addr1 + 0] will be 32'h00010001


    **STO** – Set offset value for auto increment operation
    -------------------------------------------------------

    **構文**

      **STO**     **offset**

    **オペランド**

      - **Offset** – 11 ビット符号付き値。オフセット （バイト単位）

    **サイクル**

      実行 4 サイクル、次命令のフェッチ 4 サイクル

    **説明**

      この命令はオフセット・レジスタに 16 ビット値を設定します::

        offset = value / 4

    .. note::

        バイトで指定されたオフセットは、実行前に 32 ビット・ワード・オフセットへ変換されます。詳細は :ref:`ulp-fsm-addressing` を参照してください。

    **例**::

      1:        STO  0x12               // Offset = 0x12 / 4

      2:        .data                   // データ・セクション定義
        Addr1:  .word     123           // ラベル Addr1 を 16 ビットで定義
                .set      offs, 0x00    // 定数 offs を定義
                .text                   // テキスト・セクション定義
                STO       offs          // Offset = 0x00


    **STI** – Store data to the 32-bits memory with auto increment of predefined offset address
    -----------------------------------------------------------------------------------------------

    **構文**

      **STI**     **Rsrc, Rdst, Label**

    **オペランド**

      - **Rsrc** – レジスタ R[0..3]。格納する 16 ビット値を保持
      - **Rdst** – レジスタ R[0..3]。デスティネーションのアドレス （32 ビット・ワード単位）
      - **Label** – 2 ビットのユーザー定義符号なし値

    **サイクル**

      実行 4 サイクル、次命令のフェッチ 4 サイクル

    **説明**

      この命令は Rsrc の 16 ビット値を、アドレス [Rdst + offset / 4] のメモリの下位および上位ハーフワードに格納します。

      STI 命令を 2 回呼ぶとオフセット値は自動インクリメントされます。STI 実行前に ``STO`` 命令でオフセット値を設定してください::

        Mem[Rdst + offset / 4]{15:0/31:16} = {Rsrc[15:0]}
        Mem[Rdst + offset / 4]{15:0/31:16} = {Label[1:0],Rsrc[13:0]}

    **例**::

      1:        STO  4                  // オフセットを 4 に設定
                STI  R1, R2             // MEM[R2 + 4 / 4][15:0] = R1
                STI  R1, R2             // MEM[R2 + 4 / 4][31:16] = R1
                                        // offset += (1 * 4) // オフセットは 1 ワード増分
                STI  R1, R2             // MEM[R2 + 8 / 4][15:0] = R1
                STI  R1, R2             // MEM[R2 + 8 / 4][31:16] = R1


    **STI32** – Store 32-bits data to the 32-bits memory with auto increment of address offset
    ----------------------------------------------------------------------------------------------

    **構文**

      **STI32**     **Rsrc, Rdst, Label**

    **オペランド**

      - **Rsrc** – レジスタ R[0..3]。格納する 16 ビット値を保持
      - **Rdst** – レジスタ R[0..3]。デスティネーションのアドレス （32 ビット・ワード単位）
      - **Label** – 2 ビットのユーザー定義符号なし値

    **サイクル**

      実行 4 サイクル、次命令のフェッチ 4 サイクル

    **説明**

      この命令は PC 値の 11 ビット、ラベル値、および Rsrc の 16 ビット値を、アドレス [Rdst + offset / 4] の 32 ビット・メモリに格納します。

      STI32 命令を呼ぶたびにオフセット値は自動インクリメントされます。STI32 実行前に ``STO`` 命令でオフセット値を設定してください::

        Mem[Rdst + offset / 4]{31:0} = {PC[10:0],0[2:0],Label[1:0],Rsrc[15:0]}

    **例**::

      1:        STO    0x12
                STI32  R1, R2, 0    // MEM[R2 + 0x12 / 4][31:0] = {PC[10:0],0[2:0],Label[1:0],Rsrc[15:0]}
                                    // offset += (1 * 4) // オフセットは 1 ワード増分
                STI32  R1, R2, 0    // MEM[R2 + 0x16 / 4][31:0] = {PC[10:0],0[2:0],Label[1:0],Rsrc[15:0]}


.. _LD – Load Data from the Memory:

**LD** – Load Data from the Memory
----------------------------------

**構文**

   **LD**      **Rdst, Rsrc, offset**

**オペランド**

   - **Rdst** – レジスタ R[0..3]。デスティネーション
   - **Rsrc** – レジスタ R[0..3]。デスティネーションのアドレス （32 ビット・ワード単位）を保持
   - **Offset** – 13 ビット符号付き値。オフセット （バイト単位）

**サイクル**

  実行 4 サイクル、次命令のフェッチ 4 サイクル

**説明**

   この命令はアドレス [Rsrc + offset / 4] のメモリから下位 16 ビット・ハーフワードを読み出し、デスティネーション・レジスタ Rdst にロードします::

     Rdst[15:0] = Mem[Rsrc + offset / 4][15:0]

.. note::

    バイトで指定されたオフセットは、実行前に 32 ビット・ワード・オフセットへ変換されます。詳細は :ref:`ulp-fsm-addressing` を参照してください。

**例**::

  1:        LD  R1, R2, 0x12            // R1 = MEM[R2 + 0x12 / 4]

  2:        .data                       // データ・セクション定義
    Addr1:  .word     123               // ラベル Addr1 を 16 ビットで定義
            .set      offs, 0x00        // 定数 offs を定義
            .text                       // テキスト・セクション定義
            MOVE      R1, 1             // R1 = 1
            MOVE      R2, Addr1         // R2 = Addr1 / 4 (address of label is converted into words)
            LD        R1, R2, offs      // R1 = MEM[R2 +  0]
                                        // R1 は 123 になる

.. only:: esp32s2 or esp32s3

    **LDL** – Load Data from the Lower Half-Word of the 32-bit Memory
    ------------------------------------------------------------------

    **構文**

       **LDL**     **Rdst, Rsrc, offset**

    **オペランド**

       - **Rdst** – レジスタ R[0..3]。デスティネーション
       - **Rsrc** – レジスタ R[0..3]。デスティネーションのアドレス （32 ビット・ワード単位）を保持
       - **Offset** – 13 ビット符号付き値。オフセット （バイト単位）

    **サイクル**

      実行 4 サイクル、次命令のフェッチ 4 サイクル

    **説明**

       この命令はアドレス [Rsrc + offset / 4] のメモリから下位 16 ビット・ハーフワードを読み出し、デスティネーション・レジスタ Rdst にロードします::

         Rdst[15:0] = Mem[Rsrc + offset / 4][15:0]

       ``LD`` と ``LDL`` 命令は互換的に使え、以前の ULP コア・バージョンとの後方互換性のために提供されています。

    .. note::

        バイトで指定されたオフセットは、実行前に 32 ビット・ワード・オフセットへ変換されます。詳細は :ref:`ulp-fsm-addressing` を参照してください。

    **例**::

      1:        LDL  R1, R2, 0x12           // R1 = MEM[R2 + 0x12 / 4]

      2:        .data                       // データ・セクション定義
        Addr1:  .word     123               // ラベル Addr1 を 16 ビットで定義
                .set      offs, 0x00        // 定数 offs を定義
                .text                       // テキスト・セクション定義
                MOVE      R1, 1             // R1 = 1
                MOVE      R2, Addr1         // R2 = Addr1 / 4 (address of label is converted into words)
                LDL       R1, R2, offs      // R1 = MEM[R2 +  0]
                                            // R1 は 123 になる


    **LDH** – Load data from upper half-word of the 32-bit memory
    --------------------------------------------------------------

    **構文**

       **LDH**     **Rdst, Rsrc, offset**

    **オペランド**

       - **Rdst**  – レジスタ R[0..3]。デスティネーション
       - **Rsrc** – レジスタ R[0..3]。デスティネーションのアドレス （32 ビット・ワード単位）を保持
       - **Offset** – 13 ビット符号付き値。オフセット （バイト単位）

    **サイクル**

      実行 4 サイクル、次命令のフェッチ 4 サイクル

    **説明**

       この命令はアドレス [Rsrc + offset / 4] のメモリから上位 16 ビット・ハーフワードを読み出し、デスティネーション・レジスタ Rdst にロードします::

         Rdst[15:0] = Mem[Rsrc + offset / 4][15:0]

    .. note::

        バイトで指定されたオフセットは、実行前に 32 ビット・ワード・オフセットへ変換されます。詳細は :ref:`ulp-fsm-addressing` を参照してください。

    **例**::

      1:        LDH  R1, R2, 0x12           // R1 = MEM[R2 + 0x12 / 4]

      2:        .data                       // データ・セクション定義
        Addr1:  .word     0x12345678        // ラベル Addr1 を 16 ビットで定義
                .set      offs, 0x00        // 定数 offs を定義
                .text                       // テキスト・セクション定義
                MOVE      R1, 1             // R1 = 1
                MOVE      R2, Addr1         // R2 = Addr1 / 4 (address of label is converted into words)
                LDH       R1, R2, offs      // R1 = MEM[R2 +  0]
                                            // R1 は 0x1234 になる


.. _JUMP – Jump to an Absolute Address:

**JUMP** – Jump to an Absolute Address
--------------------------------------

**構文**

  **JUMP**        **Rdst**

  **JUMP**        **ImmAddr**

  **JUMP**        **Rdst, Condition**

  **JUMP**        **ImmAddr, Condition**


**オペランド**

  - **Rdst** – ジャンプ先アドレスを含むレジスタ R[0..3] （32 ビット・ワード単位）
  - **ImmAddr** – 13 ビットのアドレス （バイト単位）。4 バイト境界にアライン
  - **Condition**:
    - EQ – 直前の ALU 演算結果がゼロならジャンプ
    - OV – 直前の ALU がオーバーフロー・フラグを立てた場合にジャンプ

**サイクル**

  実行 2 サイクル、次命令のフェッチ 2 サイクル。

**説明**

  この命令は指定アドレスへジャンプします。ジャンプは無条件か、ALU フラグに基づきます。

**例**::

  1:        JUMP       R1            // R1 のアドレスへジャンプ （R1 内のアドレスは 32 ビット・ワード単位）

  2:        JUMP       0x120, EQ     // ALU 結果がゼロならアドレス 0x120 （バイト単位） へジャンプ

  3:        JUMP       label         // ラベルへジャンプ
            ...
    label:  nop                      // ラベルの定義

  4:        .global    label         // グローバル・ラベルの宣言

            MOVE       R1, label     // R1 = label (value loaded into R1 is in words)
            JUMP       R1            // ラベルへジャンプ
            ...
    label:  nop                      // ラベルの定義


.. _JUMPR – Jump to a Relative Offset (Condition Based on R0):

**JUMPR** – Jump to a Relative Offset (Condition Based on R0)
-------------------------------------------------------------

**構文**

   **JUMPR**        **Step, Threshold, Condition**

**オペランド**

   - **Step**          – 現在位置からの相対シフト （バイト単位）
   - **Threshold**     – 分岐条件のしきい値
   - **Condition**:
      - **EQ** （equal） – R0 の値 == threshold ならジャンプ
      - **LT** （less than） – R0 の値 < threshold ならジャンプ
      - **LE** （less or equal） – R0 の値 <= threshold ならジャンプ
      - **GT** （greater than） – R0 の値 > threshold ならジャンプ
      - **GE** （greater or equal） – R0 の値 >= threshold ならジャンプ

**サイクル**

.. only:: esp32

    条件 **LT** 、**GE** 、**LE** 、**GT**: 実行 2 サイクル、次命令のフェッチ 2 サイクル。

    条件 **LE** と **GT** はアセンブラで 1 つの **JUMPR** 命令として実装されます::

      // JUMPR target, threshold, GT is implemented as:

               JUMPR target, threshold+1, GE

      // JUMPR target, threshold, LE is implemented as:

               JUMPR target, threshold + 1, LT

    条件 **EQ** はアセンブラで 2 つの **JUMPR** 命令として実装されます::

      // JUMPR target, threshold, EQ is implemented as:

               JUMPR next, threshold + 1, GE
               JUMPR target, threshold, GE
      next:


.. only:: esp32s2 or esp32s3

    条件 **EQ** 、**GT** 、**LT**: 実行 2 サイクル、次命令のフェッチ 2 サイクル。

    条件 **LE** と **GE** はアセンブラで 2 つの **JUMPR** 命令として実装されます::

      // JUMPR target, threshold, LE is implemented as:

               JUMPR target, threshold, EQ
               JUMPR target, threshold, LT

      // JUMPR target, threshold, GE is implemented as:

               JUMPR target, threshold, EQ
               JUMPR target, threshold, GT

    したがって実行時間は取る分岐に依存し、実行 2 + フェッチ 2、または実行 4 + フェッチ 4 のいずれかになります。


**説明**

   条件が真のとき、この命令は相対アドレスへジャンプします。条件は R0 レジスタ値としきい値の比較結果です。

**例**::

  1:pos:    JUMPR       16, 20, GE   // R0 の値 >= 20 なら （現在位置 + 16 バイト） へジャンプ

  2:        // R0 レジスタを使ったダウンカウント・ループ
            MOVE        R0, 16       // R0 に 16 をロード
    label:  SUB         R0, R0, 1    // R0--
            NOP                      // 何らかの処理
            JUMPR       label, 1, GE // R0 >= 1 ならラベルへジャンプ


.. _JUMPS – Jump to a Relative Address (Condition Based on Stage Count):

**JUMPS** – Jump to a Relative Address (Condition Based on Stage Count)
-----------------------------------------------------------------------

**構文**

   **JUMPS**        **Step, Threshold, Condition**

**オペランド**

   - **Step** – 現在位置からの相対シフト （バイト単位）
   - **Threshold**  – 分岐条件のしきい値
   - **Condition**:
       - **EQ** （equal） – stage_cnt の値 == threshold ならジャンプ
       - **LT** （less than） – stage_cnt の値 < threshold ならジャンプ
       - **LE** （less or equal） - stage_cnt の値 <= threshold ならジャンプ
       - **GT** （greater than） – stage_cnt の値 > threshold ならジャンプ
       - **GE** （greater or equal） — stage_cnt の値 >= threshold ならジャンプ

**サイクル**

.. only:: esp32

    条件 **LE** 、**LT** 、**GE**: 実行 2 サイクル、次命令のフェッチ 2 サイクル。

    条件 **EQ** 、**GT** はアセンブラで 2 つの **JUMPS** 命令として実装されます::

      // JUMPS target, threshold, EQ is implemented as:

               JUMPS next, threshold, LT
               JUMPS target, threshold, LE
      next:

      // JUMPS target, threshold, GT is implemented as:

               JUMPS next, threshold, LE
               JUMPS target, threshold, GE
      next:

    したがって実行時間は取る分岐に依存し、実行 2 + フェッチ 2、または実行 4 + フェッチ 4 のいずれかになります。


.. only:: esp32s2 or esp32s3

    実行 2 サイクル、次命令のフェッチ 2 サイクル。


**説明**

    条件が真のとき、この命令は相対アドレスへジャンプします。条件はカウント・レジスタ値としきい値の比較結果です。

**例**::

   1:pos:    JUMPS     16, 20, EQ     // stage_cnt == 20 なら （現在位置 + 16 バイト） へジャンプ

   2:        // ステージ・カウント・レジスタを使ったアップカウント・ループ
             STAGE_RST                  // stage_cnt を 0 に設定
     label:  STAGE_INC  1               // stage_cnt++
             NOP                        // 何らかの処理
             JUMPS       label, 16, LT  // stage_cnt < 16 ならラベルへジャンプ


.. _STAGE_RST – Reset Stage Count Register:

**STAGE_RST** – Reset Stage Count Register
------------------------------------------

**構文**

     **STAGE_RST**

**オペランド**

   オペランドなし

**説明**

   この命令はステージ・カウント・レジスタを 0 に設定します

**サイクル**

  実行 2 サイクル、次命令のフェッチ 4 サイクル

**例**::

   1:       STAGE_RST      // ステージ・カウント・レジスタをリセット


.. _STAGE_INC – Increment Stage Count Register:

**STAGE_INC** – Increment Stage Count Register
----------------------------------------------

**構文**

  **STAGE_INC**      **Value**

**オペランド**

   - **Value** – 8 ビット値

**サイクル**

  実行 2 サイクル、次命令のフェッチ 4 サイクル

**説明**

   この命令はステージ・カウント・レジスタを指定値だけインクリメントします

**例**::

  1:        STAGE_INC      10          // stage_cnt += 10

  2:        // アップカウント・ループの例:
            STAGE_RST                  // stage_cnt を 0 に設定
    label:  STAGE_INC  1               // stage_cnt++
            NOP                        // 何らかの処理
            JUMPS      label, 16, LT   // stage_cnt < 16 ならラベルへジャンプ


.. _STAGE_DEC – Decrement Stage Count Register:

**STAGE_DEC** – Decrement Stage Count Register
----------------------------------------------

**構文**

  **STAGE_DEC**      **Value**

**オペランド**

   - **Value** – 8 ビット値

**サイクル**

  実行 2 サイクル、次命令のフェッチ 4 サイクル

**説明**

  この命令はステージ・カウント・レジスタを指定値だけデクリメントします

**例**::

  1:        STAGE_DEC      10        // stage_cnt -= 10;

  2:        // ダウンカウント・ループの例
            STAGE_RST                // stage_cnt を 0 に設定
            STAGE_INC  16            // stage_cnt を 16 にインクリメント
    label:  STAGE_DEC  1             // stage_cnt--;
            NOP                      // 何らかの処理
            JUMPS      label, 0, GT  // stage_cnt > 0 ならラベルへジャンプ


.. _HALT – End the Program:

**HALT** – End the Program
--------------------------

**構文**

  **HALT**

**オペランド**

  オペランドなし

**サイクル**

  実行 2 サイクル

**説明**

    この命令は ULP コプロセッサを停止し、有効な場合は ULP ウェイクアップ・タイマーを再開します

**例**::

    1:       HALT      // コプロセッサを停止


.. _WAKE – Wake up the Chip:

**WAKE** – Wake up the Chip
---------------------------

**構文**

   **WAKE**

**オペランド**

  オペランドなし

**サイクル**

  実行 2 サイクル、次命令のフェッチ 4 サイクル

**説明**

  この命令は ULP コプロセッサから RTC コントローラへ割り込みを送ります。

  - SoC がディープスリープ・モードで ULP ウェイクアップが有効な場合、SoC がウェイクアップします。

  - SoC がディープスリープ・モードでなく、RTC_CNTL_INT_ENA_REG レジスタで ULP 割り込みビット （RTC_CNTL_ULP_CP_INT_ENA） がセットされている場合、RTC 割り込みが発生します。

.. note::

  WAKE 命令を使う前に、ULP プログラムは RTC コントローラがメイン CPU をウェイクアップできる状態になるまで待つ必要がある場合があります。これは RTC_CNTL_LOW_POWER_ST_REG レジスタの RTC_CNTL_RDY_FOR_WAKEUP ビットで示されます。RTC_CNTL_RDY_FOR_WAKEUP が 0 のときに WAKE を実行しても効果はありません （ウェイクアップは起きません）。メイン CPU がスリープ・モードでないときに WAKE を使う場合は、RTC_CNTL_LOW_POWER_ST_REG の RTC_CNTL_MAIN_STATE_IN_IDLE （ビット 27） でメイン CPU が通常モードかスリープ・モードかを確認できます。

**例**::

  1: is_rdy_for_wakeup:                   // RTC_CNTL_RDY_FOR_WAKEUP ビットを読み出し
            READ_RTC_FIELD(RTC_CNTL_LOW_POWER_ST_REG, RTC_CNTL_RDY_FOR_WAKEUP)
            AND r0, r0, 1
            JUMP is_rdy_for_wakeup, eq    // ビットがセットされるまでリトライ
            WAKE                          // ウェイクアップをトリガ
            REG_WR 0x006, 24, 24, 0       // ULP タイマーを停止 （RTC_CNTL_ULP_CP_SLP_TIMER_EN をクリア）
            HALT                          // ULP プログラムを停止
            // これらの命令の後、SoC はウェイクアップし、
            // メインプログラムが開始するまで ULP は再実行されません。

  1: check_wakeup:                        // RTC_CNTL_RDY_FOR_WAKEUP と RTC_CNTL_MAIN_STATE_IN_IDLE ビットを読み出し
            READ_RTC_REG(RTC_CNTL_LOW_POWER_ST_REG, 27, 1)
            MOVE r1, r0                   // 結果を r1 にコピー
            READ_RTC_FIELD(RTC_CNTL_LOW_POWER_ST_REG, RTC_CNTL_RDY_FOR_WAKEUP)
            OR r0, r0, r1
            JUMP check_wakeup, eq         // いずれかのビットがセットされるまでリトライ
            WAKE                          // ウェイクアップをトリガ
            HALT                          // ULP プログラムを停止


.. only:: esp32

    **SLEEP** – Set ULP Wakeup Timer Period
    ---------------------------------------

    **構文**

      **SLEEP**   **sleep_reg**

    **オペランド**

       - **sleep_reg** – 0..4。``SENS_ULP_CP_SLEEP_CYCx_REG`` レジスタのいずれかを選択

    **サイクル**

      実行 2 サイクル、次命令のフェッチ 4 サイクル

    **説明**

       この命令は ULP ウェイクアップ・タイマーのウェイクアップ周期として、``SENS_ULP_CP_SLEEP_CYCx_REG`` （x = 0..4） のどのレジスタ値を使うかを選択します。既定では ``SENS_ULP_CP_SLEEP_CYC0_REG`` の値が使われます

    **例**::

      1:        SLEEP     1         // SENS_ULP_CP_SLEEP_CYC1_REG で設定した周期を使用

      2:        .set sleep_reg, 4   // 定数を設定
                SLEEP  sleep_reg    // SENS_ULP_CP_SLEEP_CYC4_REG で設定した周期を使用


.. _WAIT – Wait Some Number of Cycles:

**WAIT** – Wait Some Number of Cycles
-------------------------------------

**構文**

  **WAIT**   ** サイクル**

**オペランド**

  - **サイクル** – number of cycles for wait

**サイクル**

  (2 + **サイクル**) cycles to execute, 4 cycles to fetch next instruction

**説明**

  この命令は指定サイクル数だけ遅延します。

**例**::

  1:        WAIT     10         // 10 サイクル何もしない

  2:        .set  wait_cnt, 10  // Set a constant
            WAIT  wait_cnt      // 10 サイクル待機

.. only:: not esp32

    **TSENS** – Do Measurement with Temperature Sensor
    --------------------------------------------------

    **構文**

      - **TSENS**   **Rdst, Wait_Delay**

    **オペランド**

      - **Rdst** – デスティネーション・レジスタ R[0..3]。結果をこのレジスタに格納
      - **Wait_Delay** – 計測に使うサイクル数

    **サイクル**

      実行 （2 + **Wait_Delay** + 3 * TSENS_CLK） サイクル、次命令のフェッチ 4 サイクル

    **説明**

      この命令は TSENS で計測を行い、結果を汎用レジスタに格納します

    **例**::

      1:        TSENS     R1, 1000     // 1000 サイクル温度センサーを計測し、
                                      // 結果を R1 に格納


.. _ADC – Do Measurement with ADC:

**ADC** – Do Measurement with ADC
---------------------------------

**構文**

  - **ADC**   **Rdst, Sar_sel, Mux**

  - **ADC**   **Rdst, Sar_sel, Mux, 0** — deprecated form

**オペランド**

  - **Rdst** – デスティネーション・レジスタ R[0..3]。結果をこのレジスタに格納
  - **Sar_sel** – ADC の選択: 0 = SARADC1、1 = SARADC2

.. only:: esp32

  - **Mux**  - Enable ADC channel. Channel number is [Mux-1]. If the user passes Mux value 1, then ADC channel 0 gets used.

.. only:: esp32s2 or esp32s3

  - **Mux**  - 選択 PAD。SARADC Pad[Mux-1] が有効化されます。Mux に 1 を渡すと ADC pad 0 が使われます。

**サイクル**

  ``23 + max(1, SAR_AMP_WAIT1) + max(1, SAR_AMP_WAIT2) + max(1, SAR_AMP_WAIT3) + SARx_SAMPLE_CYCLE + SARx_SAMPLE_BIT`` cycles to execute, 4 cycles to fetch next instruction

**説明**

  この命令は ADC で計測を行います

.. only:: esp32

    **例**::

        1:        ADC      R1, 0, 1      // Measure value using ADC1 channel 0 and store result into R1

.. only:: esp32s2 or esp32s3

    **例**::

        1:        ADC      R1, 0, 1      // ADC1 pad 2 で値を計測し結果を R1 に格納

.. only:: esp32

    **I2C_RD** - Read Single Byte from I2C Slave
    ----------------------------------------------

    **構文**

      - **I2C_RD**   **Sub_addr, High, Low, Slave_sel**

    **オペランド**

      - **Sub_addr** – 読み出す I2C スレーブ内アドレス
      - **High*, *Low** — 読み出すビット範囲。[High, Low] の外側のビットはマスクされます
      - **Slave_sel**  -  使用する I2C スレーブ・アドレスのインデックス

    **サイクル**

      実行時間は主に I2C 通信時間に依存します。次命令のフェッチ 4 サイクル

    **説明**

      ``I2C_RD`` 命令はインデックス ``Slave_sel`` の I2C スレーブから 1 バイト読み出します。スレーブ・アドレス （7 ビット形式）は事前に ``SENS_I2C_SLAVE_ADDRx`` レジスタ・フィールドに設定する必要があります （``x == Slave_sel``）。読み出し結果 8 ビットは ``R0`` レジスタに格納されます。

    **例**::

       1:        I2C_RD      0x10, 7, 0, 0      // SENS_I2C_SLAVE_ADDR0 に設定したアドレスのスレーブのサブアドレス 0x10 からバイト読み出し


    **I2C_WR** - write single byte to I2C slave
    ----------------------------------------------

    **構文**

      - **I2C_WR**   **Sub_addr, Value, High, Low, Slave_sel**

    **オペランド**

      - **Sub_addr** – Address within the I2C slave to write
      - **Value** – 書き込む 8 ビット値
      - **High**, **Low** — 書き込むビット範囲。[High, Low] の外側のビットはマスクされます
      - **Slave_sel** - 使用する I2C スレーブ・アドレスのインデックス

    **サイクル**

      実行時間は主に I2C 通信時間に依存します。次命令のフェッチ 4 サイクル

    **説明**

      ``I2C_WR`` 命令はインデックス ``Slave_sel`` の I2C スレーブ・アドレスへ 1 バイト書き込みます。スレーブ・アドレス （7 ビット形式）は事前に ``SENS_I2C_SLAVE_ADDRx`` レジスタ・フィールドに設定する必要があります （``x == Slave_sel``）。

    **例**::

        1:        I2C_WR      0x20, 0x33, 7, 0, 1      // SENS_I2C_SLAVE_ADDR1 に設定したアドレスのスレーブのサブアドレス 0x20 へバイト 0x33 を書き込み


.. _REG_RD – Read from Peripheral Register:

**REG_RD** – Read from Peripheral Register
------------------------------------------

**構文**

   **REG_RD**   **Addr, High, Low**

**オペランド**

  - **Addr** – レジスタ・アドレス （32 ビット・ワード単位）
  - **High** – レジスタ終端ビット番号
  - **Low** – レジスタ開始ビット番号

**サイクル**

  実行 4 サイクル、次命令のフェッチ 4 サイクル

**説明**

  この命令は周辺機器レジスタから最大 16 ビットを読み出し汎用レジスタへ格納します: ``R0 = REG[Addr][High:Low]``。

.. only:: esp32

  この命令は RTC_CNTL、RTC_IO、SENS、RTC_I2C 周辺機器のレジスタにアクセスできます。ULP から見たレジスタ・アドレスは、DPORT バス上の同じレジスタのアドレスから次のように計算できます::

    addr_ulp = (addr_dport - DR_REG_RTCCNTL_BASE) / 4

.. only:: esp32s2 or esp32s3

  この命令は RTC_CNTL、RTC_IO、SENS、RTC_I2C 周辺機器のレジスタにアクセスできます。ULP から見たレジスタ・アドレスは、PeriBUS1 上の同じレジスタのアドレスから次のように計算できます::

    addr_ulp = (addr_peribus1 - DR_REG_RTCCNTL_BASE) / 4

**例**::

  1:        REG_RD      0x120, 7, 4     // 4 ビットをロード: R0 = {12'b0, REG[0x120][7:4]}


.. _REG_WR – Write to Peripheral Register:

**REG_WR** – Write to Peripheral Register
-----------------------------------------

**構文**

  **REG_WR**   **Addr, High, Low, Data**

**オペランド**

  - **Addr** – レジスタ・アドレス （32 ビット・ワード単位）
  - **High** – レジスタ終端ビット番号
  - **Low** – レジスタ開始ビット番号
  - **Data** – 書き込む値、8 ビット

**サイクル**

  実行 8 サイクル、次命令のフェッチ 4 サイクル

**説明**

  この命令は即値データから最大 8 ビットを周辺機器レジスタへ書き込みます: ``REG[Addr][High:Low] = data``。

  .. only:: esp32

    この命令は RTC_CNTL、RTC_IO、SENS、RTC_I2C 周辺機器のレジスタにアクセスできます。ULP から見たレジスタ・アドレスは、DPORT バス上の同じレジスタのアドレスから次のように計算できます::

      addr_ulp = (addr_dport - DR_REG_RTCCNTL_BASE) / 4

  .. only:: esp32s2 or esp32s3

    この命令は RTC_CNTL、RTC_IO、SENS、RTC_I2C 周辺機器のレジスタにアクセスできます。ULP から見たレジスタ・アドレスは、PeriBUS1 上の同じレジスタのアドレスから次のように計算できます::

      addr_ulp = (addr_peribus1 - DR_REG_RTCCNTL_BASE) / 4

**例**::

    1:        REG_WR      0x120, 7, 0, 0x10   // 8 ビットを設定: REG[0x120][7:0] = 0x10


周辺機器レジスタ・アクセス用の便利マクロ
--------------------------------------------------

ULP ソース・ファイルはアセンブラの前に C プリプロセッサを通します。これにより、周辺機器レジスタへのアクセスを容易にする特定のマクロを使えます。

既存のマクロの一部は ``soc/soc_ulp.h`` ヘッダーで定義されています。これらのマクロは名前で周辺機器レジスタのフィールドにアクセスできます。マクロと共に使える周辺機器レジスタ名は、``soc/rtc_cntl_reg.h``、``soc/rtc_io_reg.h``、``soc/sens_reg.h``、``soc/rtc_i2c_reg.h`` で定義されたものです。

READ_RTC_REG(rtc_reg, low_bit, bit_width)
  rtc_reg[low_bit + bit_width - 1 : low_bit] から最大 16 ビットを R0 に読み出します。例::

    #include "soc/soc_ulp.h"
    #include "soc/rtc_cntl_reg.h"

    /* Read 16 lower bits of RTC_CNTL_TIME0_REG into R0 */
    READ_RTC_REG(RTC_CNTL_TIME0_REG, 0, 16)

READ_RTC_FIELD(rtc_reg, field)
  rtc_reg のフィールドから最大 16 ビットを R0 に読み出します。例::

    #include "soc/soc_ulp.h"
    #include "soc/sens_reg.h"

    /* Read 8-bit SENS_TSENS_OUT field of SENS_SAR_SLAVE_ADDR3_REG into R0 */
    READ_RTC_FIELD(SENS_SAR_SLAVE_ADDR3_REG, SENS_TSENS_OUT)

WRITE_RTC_REG(rtc_reg, low_bit, bit_width, value)
  即値を rtc_reg[low_bit + bit_width - 1 : low_bit] に書き込みます （bit_width <= 8）。例::

    #include "soc/soc_ulp.h"
    #include "soc/rtc_io_reg.h"

    /* Set BIT(2) of RTC_GPIO_OUT_DATA_W1TS field in RTC_GPIO_OUT_W1TS_REG */
    WRITE_RTC_REG(RTC_GPIO_OUT_W1TS_REG, RTC_GPIO_OUT_DATA_W1TS_S + 2, 1, 1)

WRITE_RTC_FIELD(rtc_reg, field, value)
  即値を rtc_reg のフィールドに書き込みます （最大 8 ビット）。例::

    #include "soc/soc_ulp.h"
    #include "soc/rtc_cntl_reg.h"

    /* Set RTC_CNTL_ULP_CP_SLP_TIMER_EN field of RTC_CNTL_STATE0_REG to 0 */
    WRITE_RTC_FIELD(RTC_CNTL_STATE0_REG, RTC_CNTL_ULP_CP_SLP_TIMER_EN, 0)
