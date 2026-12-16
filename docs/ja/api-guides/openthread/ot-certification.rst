Thread 認証
===============

:link_to_translation:`en:[English]`

Thread に対応したすべての ESP32 シリーズ SoC と ESP Thread ボーダールーターを含む、Espressif の Thread ソリューションは、Thread Group により Thread 認証コンポーネント（Thread Certified Components）として認証されています。

各認証済みコンポーネントは、特定の ESP-IDF リリースタグに基づいており、製品開発の基礎として使えます。同じ ESP-IDF リリースタグを使い、Thread 関連のソースコードやデフォルト設定を変更せずに製品を開発した場合、継承による認証（Certification by Inheritance）の対象になることがあります。

Thread 関連のソースコードやデフォルト設定を変更した場合は、継承による認証が引き続き適用されるか、認可された試験機関（ATL）による試験が必要かを判断するため、Thread Group にご相談ください。

該当する継承の要件を満たしている場合、製品は Thread Group に継承による認証を申請し、独立した Thread 証明書を取得できます。

認証済みコンポーネントの一覧
--------------------------------

次の表を使い、製品に合った Espressif の認証済みコンポーネントを選んでください。継承の申請では、引用する Espressif のコンポーネントが親製品であり、お使いの製品が子製品です。

CID は認証 ID（Certification ID）の略です。

Thread デバイス
~~~~~~~~~~~~~~~~~~~

.. list-table::
    :width: 100%
    :widths: 20 20 20 20 20
    :header-rows: 1

    * - コンポーネント
      - チップモデル
      - CID
      - ESP-IDF バージョン
      - Thread バージョン
    * - ESP32-H2
      - ESP32-H2
      - 14A204
      - v5.3.2
      - v1.4.0
    * - ESP32-C6
      - ESP32-C6
      - 14A205
      - v5.1.5
      - v1.4.0
    * - ESP32-C5
      - ESP32-C5
      - 14A240
      - v5.3.3
      - v1.4.0
    * - |ESP32 C-Series|
      - ESP32-C5、ESP32-C6
      - 14A416
      - v5.5.4
      - v1.4.0
    * - |ESP32 H-Series|
      - ESP32-H2、ESP32-H4、ESP32-H21
      - 14A446
      - v5.5.4
      - v1.4.0


Thread ボーダールーター
~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
    :width: 100%
    :widths: 20 20 20 20 20 20
    :header-rows: 1

    * - コンポーネント
      - ホストモデル
      - RCP モデル
      - CID
      - ESP-IDF バージョン
      - Thread バージョン
    * - `Espressif TBR <https://documentation.espressif.com/Espressif%20Thread%20Border%20Router%20Thread%20V1.4%20Interoperability%20Certification.pdf>`__
      - ESP32-S3
      - ESP32-H2
      - 13A080
      - v5.3.3
      - v1.4.0
    * - |ESP32 C-Series TBR Assembly|
      - ESP32-C2、ESP32-C3、ESP32-C5、ESP32-C6、ESP32-C61
      - ESP32-H2、ESP32-H4、ESP32-H21、ESP32-C5、ESP32-C6、ESP32-S31
      - 14A468
      - v5.5.4
      - v1.4.0
    * - |ESP32 S-Series TBR Assembly|
      - ESP32-S3、ESP32-S31
      - ESP32-H2、ESP32-H4、ESP32-H21、ESP32-C5、ESP32-C6、ESP32-S31
      - 14A513
      - v5.5.4
      - v1.4.0

これらの証明書は、ESP32 ホストと ESP32 RCP（無線コプロセッサ）が連携して Thread ボーダールーターのソリューションを提供する構成を対象としています。製品で使うチップが、対応する証明書に記載されたチップのいずれかであることを確認してください。上記のどの証明書にも製品で使うチップが含まれていない場合は、Espressif にお問い合わせください。

継承による認証の条件
------------------------

認証済みコンポーネントを基に最終製品を開発する場合、申請は通常、コンポーネント認証の継承シナリオ（Type III）に該当します。このシナリオでは、親製品は上に挙げた Espressif の認証済みコンポーネントであり、それに対応する証明書が親証明書です。

申請の前に、次の条件を確認してください。

- 会社が、該当する認証活動に対応した有効な Thread Group メンバーシップを保有していること。
- 製品が、親コンポーネントに対応するチップと Thread プロトコルスタックを使っており、継承の要件どおり、認証済みの Thread 実装が変更されていないこと。

申請手順
------------

1. **Thread Group のメンバーになる**

   会社がまだ Thread Group に加入していない場合は、|join| から申請してください。認証のシナリオに対応するメンバーシップレベルを選んでください。既存のメンバーは、メンバーシップの状態と認証の権限を確認してください。現在のメンバー特典は、|membership| を参照してください。

2. **親証明書とソフトウェア構成を確認する**

   製品の種類と、想定する Thread デバイスの役割を、上記の認証済みコンポーネントと比較してください。Thread デバイスの場合は、チップモデルと必要な Thread の機能を確認してください。ボーダールーターの場合は、ホストと RCP の組み合わせも確認してください。継承の申請に適した親証明書の CID を選んでください。

3. **申請資料を準備する**

   |portal| にサインインし、現在の継承による認証の申請書を入手して、その指示に従ってください。継承の証拠として、使用した ESP-IDF のバージョンが示された製品ファームウェアのビルドログを提出してください。

4. **継承の申請を提出する**

   メンバーポータルの認証窓口から申請を提出してください。親証明書の CID を入力し、必要な補足資料を提出してください。Thread Group からの通知に従い、該当する認証事務手数料をお支払いください。Thread Group は申請を審査し、情報の追加や修正を求めることがあります。申請が受理された後に割り当てられる製品 CID は、その製品を識別しますが、認証が完了したことを意味しません。

5. **製品証明書を取得する**

   承認後、Thread Group は製品の証明書を発行し、適用される認証マークのライセンス契約とマークの資料を提供します。証明書に記載された製品名、モデル、ハードウェアとソフトウェアのバージョン、および Thread の機能を確認してください。認証が完了した後に限り、Thread Group のブランディングおよびライセンスの要件に従い、Thread 認証を取得した旨を表示し、該当する認証マークを使用できます。認定済みの製品を Thread Group のウェブサイトで公開することもできます。

よくある質問
----------------

Espressif 認証のチップを使うと、製品は自動的に Thread 認証済みになりますか？
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

いいえ。ご自身の製品情報で申請を提出し、その製品の証明書を取得する必要があります。Espressif の親証明書 CID は、申請における参照として使われ、製品認証の代わりにはなりません。

継承による認証では、試験用サンプルの提出が必要ですか？
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

継承の要件を満たし、Thread Group に受理された申請では、ATL による認証試験は不要です。ただし、必要な継承の証拠は提出する必要があります。要件を満たさない場合は、試験と認証の手続きを Thread Group にご確認ください。

ESP-IDF のバージョンが証明書のバージョンと異なる場合はどうすればよいですか？
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

お使いの ESP-IDF のバージョンが、Espressif の証明書に対応するバージョンと異なる場合は、次の点を検討してください。

- **より古いバージョン:** Espressif は、ESP-IDF を証明書に対応するバージョンへアップグレードしてから、その証明書に基づいて申請することを推奨します。
- **より新しいバージョン:** Espressif にお問い合わせください。Espressif は、お使いの ESP-IDF のバージョン向けに更新したコンポーネントを認証し、継承可能な対応する証明書を取得する場合があります。その後、更新された証明書を使って、継承による認証を申請できます。

参考資料
------------

- |certification|
- |portal|

.. |ESP32 C-Series| replace:: `ESP32 C-Series <https://documentation.espressif.com/ESP32-C%20series%20Thread%2014A416.0_2026_06_30.pdf>`__
.. |ESP32 H-Series| replace:: `ESP32 H-Series <https://documentation.espressif.com/ESP32-H%20series%20Thread%2014A446.0_2026_08_09.pdf>`__
.. |ESP32 C-Series TBR Assembly| replace:: `ESP32 C-Series TBR Assembly <https://documentation.espressif.com/ESP32-C%20series%20TBR%2014A468.0_2026_08_10.pdf>`__
.. |ESP32 S-Series TBR Assembly| replace:: `ESP32 S-Series TBR Assembly <https://documentation.espressif.com/esp32_s_series_host_esp32_rcp_thread_br_cert_inheritable_cid_14a513.pdf>`__
.. |certification| replace:: `Thread Group の認証ガイド <https://threadgroup.org/What-is-Thread/Certification>`__
.. |portal| replace:: `Thread Group のメンバーポータル <https://portal.threadgroup.org/>`__
.. |join| replace:: `Thread Group のメンバーシップ申請ページ <https://threadgroup.org/Becomemember>`__
.. |membership| replace:: `Thread Group のメンバーシップ情報 <https://threadgroup.org/thread-group#Membershipbenefits>`__
