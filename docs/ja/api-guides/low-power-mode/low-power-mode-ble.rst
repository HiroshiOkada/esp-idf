Bluetooth\ :sup:`®` Low Energy の低消費電力モード
=================================================

:link_to_translation:`en:[English]`

この節では、Bluetooth Low Energy（Bluetooth LE）の低消費電力モードにおけるクロック源の選択と、関連してよくある問題を説明します。

低消費電力モードでのクロック源の選択
------------------------------------

Bluetooth の仕様では、スリープクロックの精度は 500 PPM 以内でなければなりません。Bluetooth LE の低消費電力モードで選ぶクロック源が、この要件を満たすようにしてください。満たさない場合、Bluetooth LE が正常に動作せず、ACL 接続の確立失敗や ACL 接続のタイムアウトなど、一連の問題が起きることがあります。

メイン XTAL を選ぶ
^^^^^^^^^^^^^^^^^^

メイン XTAL を Bluetooth LE の内部クロック源にするには、次のオプションを設定します。

.. only:: esp32

    ``CONFIG_BTDM_CTRL_LOW_POWER_CLOCK`` = Main crystal (`CONFIG_BTDM_CTRL_LPCLK_SEL_MAIN_XTAL`)

.. only:: esp32c3 or esp32s3

    ``CONFIG_BT_CTRL_LOW_POWER_CLOCK`` = Main crystal (`CONFIG_BT_CTRL_LPCLK_SEL_MAIN_XTAL`)

.. only:: esp32c2 or esp32c6 or esp32h2 or esp32c5 or esp32c61

    ``CONFIG_BT_LE_LP_CLK_SRC`` = Use main XTAL as RTC clock source (`CONFIG_BT_LE_LP_CLK_SRC_MAIN_XTAL`)

.. only:: esp32s31

    ``CONFIG_BT_CTRL_LP_CLK_SRC`` = Use main XTAL as RTC clock source (`CONFIG_BT_CTRL_LP_CLK_SRC_MAIN_XTAL`)

    ``CONFIG_BT_CTRL_LP_CLK_SRC`` は ``CONFIG_BT_CTRL_SLEEP_ENABLE`` に依存します。このオプションを表示するには、先に Bluetooth コントローラのスリープを有効にしてください。

この設定を選ぶと、ライトスリープ中もメイン XTAL の電源が入ったままになり、消費電流が大きくなります。XTAL を使う場合と 32 kHz の外部水晶を使う場合の、ライトスリープにおける代表的な消費電流は、:example_file:`省電力の README <bluetooth/nimble/power_save/README.md>` を参照してください。

32 kHz の外部水晶を選ぶ
^^^^^^^^^^^^^^^^^^^^^^^

32 kHz の外部水晶を Bluetooth LE の内部クロック源にするには、次のオプションを設定します。

**設定パス 1:**

.. only:: esp32

    ``CONFIG_BTDM_CTRL_LOW_POWER_CLOCK`` = External 32 kHz crystal/oscillator (`CONFIG_BTDM_CTRL_LPCLK_SEL_EXT_32K_XTAL`)

.. only:: esp32c3 or esp32s3

    ``CONFIG_BT_CTRL_LOW_POWER_CLOCK`` = External 32 kHz crystal/oscillator (`CONFIG_BT_CTRL_LPCLK_SEL_EXT_32K_XTAL`)

.. only:: esp32c2 or esp32c6 or esp32h2 or esp32c5 or esp32c61

    ``CONFIG_BT_LE_LP_CLK_SRC`` = Use system RTC slow clock source (`CONFIG_BT_LE_LP_CLK_SRC_DEFAULT`)

.. only:: esp32s31

    ``CONFIG_BT_CTRL_LP_CLK_SRC`` = Use system RTC slow clock source (`CONFIG_BT_CTRL_LP_CLK_SRC_DEFAULT`)

    ``CONFIG_BT_CTRL_LP_CLK_SRC`` は ``CONFIG_BT_CTRL_SLEEP_ENABLE`` に依存します。このオプションを表示するには、先に Bluetooth コントローラのスリープを有効にしてください。

**設定パス 2:**

``CONFIG_RTC_CLK_SRC`` = External 32 kHz crystal (`CONFIG_RTC_CLK_SRC_EXT_CRYS`)

**注意:** menuconfig で 32 kHz を選んでいても、Bluetooth LE の初期化時に外部水晶が検出されないと、システムはメイン XTAL へフォールバックします。その結果、ライトスリープモードで想定外の消費電流になることがあります。

136 kHz の RC 発振器を選ぶ
^^^^^^^^^^^^^^^^^^^^^^^^^^

.. only:: esp32c3 or esp32s3

    136 kHz の内部 RC 発振器を Bluetooth LE の内部クロック源にするには、次のオプションを設定します。

    **設定パス 1:**

    ``CONFIG_BT_CTRL_LOW_POWER_CLOCK`` = Internal 136kHz RC oscillator (`CONFIG_BT_CTRL_LPCLK_SEL_RTC_SLOW`)

    一般に、136 kHz の RC 発振器は Bluetooth LE の精度要件を満たせません。レガシーアドバタイズ（ADV）やスキャンなど、クロック精度への要件が低い用途にだけ適しています。セントラルまたはペリフェラルのロールでの接続には対応しません。

.. only:: esp32

    **注意:** ESP32 は、136 kHz の RC 発振器を Bluetooth LE のクロック源として使うことに対応していません。

.. only:: esp32c2 or esp32c6 or esp32h2 or esp32c5 or esp32c61

    136 kHz の内部 RC 発振器を Bluetooth LE の内部クロック源にするには、次のオプションを設定します。

    **設定パス 1:**

    ``CONFIG_BT_LE_LP_CLK_SRC`` = Use system RTC slow clock source (`CONFIG_BT_LE_LP_CLK_SRC_DEFAULT`)

.. only:: esp32s31

    136 kHz の内部 RC 発振器を Bluetooth LE の内部クロック源にするには、次のオプションを設定します。

    ``CONFIG_BT_CTRL_LP_CLK_SRC`` は ``CONFIG_BT_CTRL_SLEEP_ENABLE`` に依存します。このオプションを表示するには、先に Bluetooth コントローラのスリープを有効にしてください。

    **設定パス 1:**

    ``CONFIG_BT_CTRL_LP_CLK_SRC`` = Use system RTC slow clock source (`CONFIG_BT_CTRL_LP_CLK_SRC_DEFAULT`)

    136 kHz の内部 RC クロックの設定は、Bluetooth LE のみのモードにだけ適用されます。Bluetooth Classic を有効にしているときは、この設定は使えません。

.. only:: not esp32

    **設定パス 2:**

    ``CONFIG_RTC_CLK_SRC`` = Internal 136 kHz RC oscillator (`CONFIG_RTC_CLK_SRC_INT_RC`)

.. only:: esp32c2 or esp32c6 or esp32h2 or esp32c5 or esp32c61 or esp32s31

    消費電流を抑えたいが、外部 32 kHz 水晶を使えない場合は、このクロック源を推奨します。ただし、このクロック源のスリープクロック精度は 500 PPM を超えるため、相手デバイスが ESP チップである場合にのみ対応します。ESP 以外の相手デバイスでは、次の Bluetooth LE 機能には対応しません。

    1. 接続のセントラルロール
    2. ペリオディックアドバタイズのアドバタイザ

.. only:: esp32c2 or esp32c6 or esp32h2 or esp32c5 or esp32c61

    相手デバイスも 136 kHz RC をクロック源にしている場合は、次のように設定してください。

    **設定パス:**

      - ``CONFIG_BT_LE_LL_PEER_SCA_SET_ENABLE`` = y
      - ``CONFIG_BT_LE_LL_PEER_SCA`` = 3000

.. only:: esp32c2 or esp32c6 or esp32h2 or esp32c5 or esp32c61 or esp32s31

    **注意:** 136 kHz の RC 発振器を使うと、接続の確立失敗や接続タイムアウトなどの問題が起きることがあります。


Bluetooth LE が使っているクロック源を確認する方法
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

初期化ログから、現在の Bluetooth LE のクロック源を確認できます。

.. list-table:: Bluetooth LE の初期化ログとクロック源
    :widths: 50 50
    :header-rows: 1

    * - ログメッセージ
      - クロック源
    * - Using main XTAL as clock source
      - メイン XTAL
    * - Using 136 kHz RC as clock source
      - 内部 136 kHz RC 発振器
    * - Using external 32.768 kHz crystal as clock source
      - 外部 32 kHz 水晶
    * - Using external 32.768 kHz oscillator at 32K_XP pin as clock source
      - 32K_XP ピンの外部 32 kHz 発振器


よくある質問
------------

1. 低消費電力モードで Bluetooth LE の ACL 接続が失敗する、または切断する
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

上のクロック源の選択で説明したとおり、低消費電力モードで ACL 接続の確立に失敗する、または予期せず切断する場合は、まず現在のクロック源が Bluetooth LE の精度要件を満たしているかを確認してください。


2. 測定したライトスリープの電流が想定より大きい
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

上のクロック源の選択で説明したとおり、メイン XTAL をクロック源にすると、ライトスリープ中も電源が入ったままになり、他のクロック源より消費電流が大きくなります。平均電流は、具体的なアプリケーション、Bluetooth LE の設定、ライトスリープにいる時間によって変わります。送受信している時間の割合が大きいアプリケーションでは、平均電流がさらに大きくなることがあります。

3. ライトスリープモードに入れない
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

自動ライトスリープを有効にしてもデバイスがライトスリープに入らない場合、通常はアイドル時間が足りず、自動で入る条件を満たせないことが原因です。ログが多すぎる場合や、連続スキャンのようにアイドル時間を短くする Bluetooth LE の設定が原因になることがあります。
