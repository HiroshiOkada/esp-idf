C マクロによる ULP FSM コプロセッサのプログラミング（レガシー）
================================================================

:link_to_translation:`en:[English]`

既存の {IDF_TARGET_NAME} ULP コプロセッサ向け binutils ポートに加え、アセンブリに似たマクロを {IDF_TARGET_NAME} アプリケーションに埋め込むことで、ULP FSM コプロセッサ向けプログラムを生成できます。次に例を示します。

::

    const ulp_insn_t program[] = {
        I_MOVI(R3, 16),         // R3 <- 16
        I_LD(R0, R3, 0),        // R0 <- RTC_SLOW_MEM[R3 + 0]
        I_LD(R1, R3, 1),        // R1 <- RTC_SLOW_MEM[R3 + 1]
        I_ADDR(R2, R0, R1),     // R2 <- R0 + R1
        I_ST(R2, R3, 2),        // R2 -> RTC_SLOW_MEM[R2 + 2]
        I_HALT()
    };
    size_t load_addr = 0;
    size_t size = sizeof(program)/sizeof(ulp_insn_t);
    ulp_process_macros_and_load(load_addr, program, &size);
    ulp_run(load_addr);

``program`` 配列は ``ulp_insn_t``、すなわち ULP コプロセッサ命令の配列です。各 ``I_XXX`` プリプロセッサ定義は 1 本の 32 ビット命令に展開されます。これらのプリプロセッサ定義の引数には、レジスタ番号 （``R0 — R3``） とリテラル定数を指定できます。命令と引数の説明は、本ガイド末尾の API リファレンスを参照してください。

.. note::

    一部の命令マクロはインライン関数呼び出しに展開されるため、グローバルスコープでこのような配列を定義すると、コンパイラが "initializer element is not constant" エラーを出します。このエラーを解消するには、命令配列の定義をローカルスコープに移してください。

.. note::

    ロード、ストア、ムーブ命令では **アドレスは 32 ビットワード単位** で表します。アドレス 0 は ``RTC_SLOW_MEM`` の最初のワードに対応します。これは、同じ命令のアセンブリコードにおけるアドレス引数の扱いとは異なります。詳細は `ULP FSM のアドレッシング（英語） <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ulp_instruction_set.html#ulp-fsm-addressing>`_ を参照してください。

分岐命令を生成するには、専用の ``M_`` プリプロセッサ定義を使います。``M_LABEL`` で分岐先を定義できます。ラベル識別子は 16 ビット整数です。``M_Bxxx`` で、特定のラベルをターゲットとする分岐命令を生成できます。

実装上の注意：これらの ``M_`` プリプロセッサ定義は 2 つの ``ulp_insn_t`` 値に展開されます。1 つはラベル番号を含むトークン値、もう 1 つが実際の命令です。``ulp_process_macros_and_load`` 関数はラベル番号をアドレスに解決し、分岐命令を正しいアドレスを使うよう書き換え、ラベル番号を含む余分な ``ulp_insn_t`` トークンを削除します。

ラベルと分岐の使用例は次のとおりです。

::

    const ulp_insn_t program[] = {
        I_MOVI(R0, 34),         // R0 <- 34
        M_LABEL(1),             // label_1
        I_MOVI(R1, 32),         // R1 <- 32
        I_LD(R1, R1, 0),        // R1 <- RTC_SLOW_MEM[R1]
        I_MOVI(R2, 33),         // R2 <- 33
        I_LD(R2, R2, 0),        // R2 <- RTC_SLOW_MEM[R2]
        I_SUBR(R3, R1, R2),     // R3 <- R1 - R2
        I_ST(R3, R0, 0),        // R3 -> RTC_SLOW_MEM[R0 + 0]
        I_ADDI(R0, R0, 1),      // R0++
        M_BL(1, 64),            // if (R0 < 64) goto label_1
        I_HALT(),
    };
    RTC_SLOW_MEM[32] = 42;
    RTC_SLOW_MEM[33] = 18;
    size_t load_addr = 0;
    size_t size = sizeof(program)/sizeof(ulp_insn_t);
    ulp_process_macros_and_load(load_addr, program, &size);
    ulp_run(load_addr);

API リファレンス
----------------

このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

`英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/system/ulp_macros.html>`_
