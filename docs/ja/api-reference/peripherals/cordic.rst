=============================================
座標回転デジタルコンピュータ（CORDIC）
=============================================

:link_to_translation:`en:[English]`

.. contents::
   :local:
   :depth: 2

概要
========

CORDIC（Coordinate Rotation Digital Computer）は、三角関数、双曲線関数、アークタンジェントを計算する反復的手法です。反復的な回転とスケーリングにより、これらの演算を単純な加算とシフトへ変換し、効率的なハードウェア計算を可能にします。

CORDIC は主にハードウェアで実装され、次の特徴があります。

- 高い計算速度
- 高精度
- 低いリソース使用量

下表は、乱数値の余弦を CORDIC ドライバーとソフトウェア IQmath ライブラリで計算した場合の CPU サイクル数を比較したものです。

.. list-table::
   :header-rows: 1
   :widths: 20 20 20

   * - 関数
     - IQmath
     - CORDIC
   * - cos
     - 29640
     - 8080

ドライバー入門
===================

CORDIC ドライバーを使う前に、計算方法とパラメータの意味を理解してください。

計算方法
-------------------

CORDIC 関数は :cpp:member:`cordic_calculate_config_t::function` で選択します。サポートされる関数は下表のとおりです。2 引数の関数と 1 引数の関数があり、2 結果と 1 結果の関数があります。

入力スケーリング係数は :cpp:member:`cordic_calculate_config_t::scale_exp` で設定できます（実効スケールは :math:`2^n`）。下表の :math:`n` はこのパラメータを表します。

:math:`arg_{1}` と :math:`arg_{2}` は入力で、:cpp:member:`cordic_input_buffer_desc_t::p_data_arg1` および :cpp:member:`cordic_input_buffer_desc_t::p_data_arg2` に対応します。:math:`res_{1}` と :math:`res_{2}` は出力で、:cpp:member:`cordic_output_buffer_desc_t::p_data_res1` および :cpp:member:`cordic_output_buffer_desc_t::p_data_res2` に対応します。対応関係は下表にまとめています。

.. list-table:: CORDIC サポート関数と式
   :header-rows: 1
   :widths: 18 22 32 11 24
   :stub-columns: 0

   * - 関数
     - 入力
     - 出力
     - スケール指数 :math:`n`
     - 入出力範囲（スケール = 1）
   * - :cpp:enumerator:`ESP_CORDIC_FUNC_COS` 余弦
     - :math:`\frac{\theta}{\pi}, \quad \theta \text{ in radians}`
     - :math:`res_1 = \cos(\theta)`, :math:`res_2 = \sin(\theta)`
     - 0
     - :math:`arg_1, res_1, res_2 \in \left[-1, 1\right)`
   * - :cpp:enumerator:`ESP_CORDIC_FUNC_SIN` 正弦
     - :math:`\frac{\theta}{\pi}, \quad \theta \text{ in radians}`
     - :math:`res_1 = \sin(\theta)`, :math:`res_2 = \cos(\theta)`
     - 0
     - :math:`arg_1, res_1, res_2 \in \left[-1, 1\right)`
   * - :cpp:enumerator:`ESP_CORDIC_FUNC_PHASE` 位相
     - :math:`arg_1 = x \cdot 2^{-n}`, :math:`arg_2 = y \cdot 2^{-n}`
     - :math:`res_1 = \arctan(y/x) \cdot 2^{-n}/\pi`, :math:`res_2 = \sqrt{x^2+y^2} \cdot 2^{-n}`
     - [0, 15]
     - :math:`arg_{1,2} \in \left[-1, 1\right)`, :math:`res_1 \in \left[-1, 1\right)`, :math:`res_2 \in \left[0, 1\right)`
   * - :cpp:enumerator:`ESP_CORDIC_FUNC_MODULUS` 絶対値
     - :math:`arg_1 = x \cdot 2^{-n}`, :math:`arg_2 = y \cdot 2^{-n}`
     - :math:`res_1 = \sqrt{x^2+y^2} \cdot 2^{-n}`, :math:`res_2 = \arctan(y/x) \cdot 2^{-n}/\pi`
     - [0, 15]
     - :math:`arg_{1,2} \in \left[-1, 1\right)`, :math:`res_1 \in \left[0, 1\right)`, :math:`res_2 \in \left[-1, 1\right)`
   * - :cpp:enumerator:`ESP_CORDIC_FUNC_ARCTAN` アークタンジェント
     - :math:`arg_1 = x \cdot 2^{-n}`
     - :math:`res_1 = \arctan(x) \cdot 2^{-n}/\pi`
     - [0, 15]
     - :math:`arg_1, res_1 \in \left[-1, 1\right)`
   * - :cpp:enumerator:`ESP_CORDIC_FUNC_COSH` 双曲線余弦
     - :math:`arg_1 = x \cdot 2^{-n}`
     - :math:`res_1 = \cosh(x) \cdot 2^{-n}`, :math:`res_2 = \sinh(x) \cdot 2^{-n}`
     - 1
     - :math:`arg_1 \in \left[-0.559, 0.559\right]`, :math:`res_1 \in \left[0.5, 0.846\right]`, :math:`res_2 \in \left[-0.683, 0.683\right]`
   * - :cpp:enumerator:`ESP_CORDIC_FUNC_SINH` 双曲線正弦
     - :math:`arg_1 = x \cdot 2^{-n}`
     - :math:`res_1 = \sinh(x) \cdot 2^{-n}`, :math:`res_2 = \cosh(x) \cdot 2^{-n}`
     - 1
     - :math:`arg_1 \in \left[-0.559, 0.559\right]`, :math:`res_1 \in \left[-0.683, 0.683\right]`, :math:`res_2 \in \left[0.5, 0.846\right]`
   * - :cpp:enumerator:`ESP_CORDIC_FUNC_ARCHTANH` 逆双曲線正接
     - :math:`arg_1 = x \cdot 2^{-n}`
     - :math:`res_1 = \mathrm{arctanh}(x) \cdot 2^{-n}`
     - 1
     - :math:`arg_1 \in \left[-0.403, 0.403\right]`, :math:`res_1 \in \left[-0.559, 0.559\right]`
   * - :cpp:enumerator:`ESP_CORDIC_FUNC_LOGE` 自然対数
     - :math:`arg_1 = (x-1)/(x+1) \cdot 2^{-1}`
     - :math:`res_1 = \ln(x) \cdot 2^{-2}`
     - 1
     - :math:`arg_1 \in \left[-0.403, 0.403\right]`, :math:`res_1 \in \left[-0.559, 0.559\right]`
   * - :cpp:enumerator:`ESP_CORDIC_FUNC_SQUARE_ROOT` 平方根
     - :math:`arg_1 = x \cdot 2^{-n}`
     - :math:`res_1 = \sqrt{x} \cdot 2^{-n}`
     - [0, 4]
     - :math:`arg_1 \in \left[0.1069, 1\right)`, :math:`res_1 \in \left[0.177, 1\right)`

データ形式
-----------

入出力データ形式は :cpp:member:`cordic_calculate_config_t::iq_format` で選択します。サポートされる形式:

- :cpp:enumerator:`ESP_CORDIC_FORMAT_Q15` Q15 形式

  Q15 形式では、符号ビット 1 ビットと小数ビット 15 ビットがあります。範囲: [-1 (0x8000), 1 - 2^-15 (0x7FFF)]。

.. figure:: ../../../_static/diagrams/cordic/cordic_q15.svg
   :align: center
   :alt: Q15 形式

   Q15 形式

.. math::

   value = \sum_{i=0}^{14} \frac{1}{2^{(15-i)}} \times B_i

- :cpp:enumerator:`ESP_CORDIC_FORMAT_Q31` Q31 形式

  Q31 形式では、符号ビット 1 ビットと小数ビット 31 ビットがあります。範囲: [-1 (0x80000000), 1 - 2^-31 (0x7FFFFFFF)]。

.. figure:: ../../../_static/diagrams/cordic/cordic_q31.svg
   :align: center
   :alt: Q31 形式

   Q31 形式

.. math::

   value = \sum_{i=0}^{30} \frac{1}{2^{(31-i)}} \times B_i

精度
---------

反復回数（精度）は :cpp:member:`cordic_calculate_config_t::iteration_count` で設定します。有効値は 4、8、12、16、20、24 です。平方根は 4、8、12 のみ受け付けます。それ以外の値では計算は ``ESP_ERR_INVALID_ARG`` を返します。サポート値と残差は以下に示します。

**位相、絶対値、アークタンジェント関数**

.. list-table::
   :header-rows: 1
   :widths: 28 12 12 18 18

   * - 関数
     - 反復回数
     - サイクル
     - 最大残差 (q1.31)
     - 最大残差 (q1.15)
   * - 位相、絶対値、アークタンジェント
     - 4
     - 1
     - :math:`2^{-4}`
     - :math:`2^{-4}`
   * - 位相、絶対値、アークタンジェント
     - 8
     - 2
     - :math:`2^{-8}`
     - :math:`2^{-8}`
   * - 位相、絶対値、アークタンジェント
     - 12
     - 3
     - :math:`2^{-12}`
     - :math:`2^{-12}`
   * - 位相、絶対値、アークタンジェント
     - 16
     - 4
     - :math:`2^{-16}`
     - :math:`2^{-15}`
   * - 位相、絶対値、アークタンジェント
     - 20
     - 5
     - :math:`2^{-20}`
     - :math:`2^{-15}`
   * - 位相、絶対値、アークタンジェント
     - 24
     - 6
     - :math:`2^{-24}`
     - :math:`2^{-15}`

**Sin、Cos、Sinh、Cosh、Arctanh、Ln 関数**

.. list-table::
   :header-rows: 1
   :widths: 28 12 12 18 18

   * - 関数
     - 反復回数
     - サイクル
     - 最大残差 (q1.31)
     - 最大残差 (q1.15)
   * - Sin、Cos、Sinh、Cosh、Arctanh、Ln
     - 4
     - 1
     - :math:`2^{-3}`
     - :math:`2^{-3}`
   * - Sin、Cos、Sinh、Cosh、Arctanh、Ln
     - 8
     - 2
     - :math:`2^{-7}`
     - :math:`2^{-7}`
   * - Sin、Cos、Sinh、Cosh、Arctanh、Ln
     - 12
     - 3
     - :math:`2^{-11}`
     - :math:`2^{-11}`
   * - Sin、Cos、Sinh、Cosh、Arctanh、Ln
     - 16
     - 4
     - :math:`2^{-14}`
     - :math:`2^{-14}`
   * - Sin、Cos、Sinh、Cosh、Arctanh、Ln
     - 20
     - 5
     - :math:`2^{-18}`
     - :math:`2^{-15}`
   * - Sin、Cos、Sinh、Cosh、Arctanh、Ln
     - 24
     - 6
     - :math:`2^{-22}`
     - :math:`2^{-15}`

**平方根関数**

.. list-table::
   :header-rows: 1
   :widths: 16 12 12 18 18

   * - 関数
     - 反復回数
     - サイクル
     - 最大残差 (q1.31)
     - 最大残差 (q1.15)
   * - 平方根
     - 4
     - 1
     - :math:`2^{-7}`
     - :math:`2^{-7}`
   * - 平方根
     - 8
     - 2
     - :math:`2^{-14}`
     - :math:`2^{-14}`
   * - 平方根
     - 12
     - 3
     - :math:`2^{-22}`
     - :math:`2^{-15}`

.. note::

    反復を増やすと精度は上がりますが計算時間も長くなります。精度がデータ形式の限界に達した後は、さらに反復を増やしても結果は改善せず、レイテンシだけが増えます。

クイックスタート
================

本節では CORDIC エンジンの取得と計算の実行方法を示します。典型的な利用の流れ:

CORDIC エンジンの取得
---------------------

チップには CORDIC ハードウェアモジュールが 1 つあり、三角関数や双曲線演算を必要とするミドルウェアはすべて共有します。:cpp:func:`cordic_acquire_engine` は単純なコンストラクタではありません。最初の呼び出しがハードウェアを初期化し、その後の呼び出しは同じエンジンへの参照を 1 つずつ増やします。

.. code:: c

   cordic_engine_handle_t engine = NULL;
   cordic_engine_config_t config = {
       .clock_source = CORDIC_CLK_SRC_DEFAULT,  // Select clock source
       .instance_id = 0,                        // Hardware instance, see CORDIC_LL_INST_NUM
   };
   ESP_ERROR_CHECK(cordic_acquire_engine(&config, &engine));

.. note::

    クロック源は最初の取得者が決定し、最後の参照が解放されるまで有効です。後から渡す ``clock_source`` は無視されます。

CORDIC 計算の実行
-----------------------

エンジンで計算を実行します。

.. code:: c

   cordic_calculate_config_t calc_config = {
       .function = ESP_CORDIC_FUNC_COS,           // Select function
       .iq_format = ESP_CORDIC_FORMAT_Q15,        // Input/output data format
       .iteration_count = 4,                     // 4, 8, 12, 16, 20 or 24 iterations
       .scale_exp = 0,                            // Input scale exponent n (effective scale 2^n)
   };

   size_t buffer_depth = 60;

   uint32_t data_x[buffer_depth] = {};  // Input 1, length 60
   uint32_t data_y[buffer_depth] = {};  // Input 2, length 60

   uint32_t res1[buffer_depth] = {};  // Output 1, length 60
   uint32_t res2[buffer_depth] = {};  // Output 2, length 60

   // Configure input
   cordic_input_buffer_desc_t input_buffer = {
       .p_data_arg1 = data_x,   // Input 1
       .p_data_arg2 = data_y,   // Input 2
   };

   // Configure output
   cordic_output_buffer_desc_t output_buffer = {
       .p_data_res1 = res1,   // Output 1
       .p_data_res2 = res2,   // Output 2
   };

   // Run calculation
   ESP_ERROR_CHECK(cordic_calculate_polling(engine, &calc_config, &input_buffer, &output_buffer, buffer_depth));

形式変換
-----------------

ドライバーは :cpp:func:`cordic_convert_fixed_to_float` と :cpp:func:`cordic_convert_float_to_fixed` で固定小数点と浮動小数点の変換を提供します。

.. code:: c

   // Fixed-point to float
   // res1[0], res2[0] are CORDIC fixed-point outputs
   float res1_float = cordic_convert_fixed_to_float(res1[0], ESP_CORDIC_FORMAT_Q15);
   float res2_float = cordic_convert_fixed_to_float(res2[0], ESP_CORDIC_FORMAT_Q15);

   // Float to fixed-point
   uint32_t res1_fixed = cordic_convert_float_to_fixed(res1_float, ESP_CORDIC_FORMAT_Q15);
   uint32_t res2_fixed = cordic_convert_float_to_fixed(res2_float, ESP_CORDIC_FORMAT_Q15);

リソースのクリーンアップ
------------------------

CORDIC エンジンが不要になったら :cpp:func:`cordic_release_engine` で参照を返します。最後の参照が解放されたときだけハードウェアが非初期化されるため、利用者の開始・停止の順序は問いません。

.. code:: c

   ESP_ERROR_CHECK(cordic_release_engine(engine));

高度な用法
==========

共有と直列化
-------------------------

CORDIC ハードウェアはエンジンを取得したすべての利用者で共有され、同時に 1 つの計算だけがレジスタを占有できます。ドライバーは短いクリティカルセクションでアクセスを直列化するため、呼び出し側は競合を扱う必要がありません。

- :cpp:func:`cordic_calculate_polling` はハードウェアが使えるまで待ち、バッチを計算してから戻ります。タスク、ISR、両コアから追加のロックなしで呼び出せます。1 回の呼び出しの点数は少なく保ってください。呼び出しコアではバッチ実行中、割り込みがマスクされます。
- :cpp:func:`cordic_acquire_engine` と :cpp:func:`cordic_release_engine` は参照カウントされ、ミューテックスで保護されます。異なる RTOS タスクから呼び出せますがブロックし得るため、ISR からは呼び出せません。成功した各 acquire は参照を 1 つ所有し、正確に 1 回 release する必要があります。

キャッシュ安全性
----------------

:cpp:func:`cordic_calculate_polling` は ISR から安全に使えます。キャッシュ無効時（例: キャッシュ安全 ISR）に正しく動作させるには、Kconfig オプション ``CONFIG_CORDIC_ONESHOT_CTRL_FUNC_IN_IRAM`` を有効にし、制御関数を IRAM に配置してください。

Kconfig オプション
------------------

次の Kconfig オプションが CORDIC ドライバーを設定します。

- ``CONFIG_CORDIC_ONESHOT_CTRL_FUNC_IN_IRAM`` — 計算制御関数を IRAM に配置します。

API リファレンス
================

CORDIC ドライバー API
---------------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/cordic.html>`_

CORDIC HAL API
--------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/cordic.html>`_

CORDIC 型
------------

.. note::

    このビルドには、Doxygen が生成する関数一覧は含まれません。関数シグネチャは英語版を参照してください。

    `英語版の関数一覧 <https://docs.espressif.com/projects/esp-idf/en/stable/{IDF_TARGET_PATH_NAME}/api-reference/peripherals/cordic.html>`_
