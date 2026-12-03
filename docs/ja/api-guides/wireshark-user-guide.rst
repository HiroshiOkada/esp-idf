*************************************
Espressif Wireshark ユーザーガイド
*************************************

:link_to_translation:`en:[English]`

===========
1. 概要
===========

1.1 Wireshark とは
==================

`Wireshark <https://www.wireshark.org>`_ （旧称 "Ethereal"）はネットワークパケットアナライザで、パケットを捕獲し可能な限り詳細に表示します。Linux やその他の Unix 系では libpcap、Windows では Npcap を使い、ネットワークインターフェースコントローラ（NIC）を通過するトラフィックを直接捕獲します。

ネットワークパケットアナライザは、電気ケーブル内部の状態を調べる電気技師のテスタのように、ネットワークケーブル内部で何が起きているかを調べる測定機器と考えられます。

かつてこの種のツールは非常に高価で、独自仕様であることが多かったです。Wireshark の登場で状況は変わりました。

Wireshark は GNU General Public License の下で公開されており、ソフトウェアとソースコードを無料で使えます。ソースの改変とカスタマイズも可能です。

Wireshark は、おそらく現在最良のオープンソースパケットアナライザのひとつです。


1.2 主な利用目的
==========================

Wireshark の典型的な使い方の例です。

* ネットワーク管理者が障害調査に使う。

* セキュリティエンジニアがセキュリティ問題の調査に使う。

* 開発者がプロトコル実装のデバッグに使う。

* ネットワークプロトコルの内部を学ぶために使う。

これら以外にも多くの用途があります。


1.3 機能
============

Wireshark の主な機能は次のとおりです。

* Linux、macOS、Windows で利用可能

* ネットワークインターフェースからのライブパケット捕獲

* 詳細なプロトコル情報付きでパケットを表示

* 捕獲パケットデータの開く／保存

* 他の捕獲プログラムがサポートする多数の形式へのインポート／エクスポート

* 高度なパケットフィルタ

* 複数条件でのパケット検索

* 表示フィルタに応じたパケットの色分け

* 統計の計算

* … その他多数


1.4 Wireshark ができること／できないこと
==========================================

* **異なるネットワークメディアからのライブ捕獲**。

  Wireshark は無線 LAN を含む異なるメディアからトラフィックを捕獲できます（ハードウェアでモニターモードが必要です）。

* **他の捕獲プログラムからのファイルインポート**。

  Wireshark は他プログラムがサポートする多数の形式からデータをインポートできます。

* **他の捕獲プログラム向けのファイルエクスポート**。

  同様に多数の形式へエクスポートできます。

* **多数のプロトコルディセクタ**。

  Wireshark は多数のプロトコルをディセクト（デコード）できます。

* **Wireshark は侵入検知システムではありません**。

  ネットワーク上の疑わしい活動を警告しません。ただし異常が起きたとき、Wireshark が実際に何が起きているかの手がかりになることがあります。

* **Wireshark はネットワーク上のプロセスを操作せず、内部で「測定」のみ行います**。

  パケットを送信したりネットワークに影響を与えたりはしません（数値アドレスを人間が読める形式に変換する名前解決を除き、それも無効化可能です）。


==========================
2. Wireshark の入手
==========================

公式サイトから入手できます: https://www.wireshark.org/download.html

Linux、macOS、Windows で動作します。お使いの OS に合った版をダウンロードしてください。Windows インストーラには Npcap が含まれます。Linux では libpcap のインストールを確認してください。


=============================
3. ステップバイステップガイド
=============================

**このデモは Linux 上の Wireshark を使います。** UI はバージョンで多少異なります。最新ドキュメントは `Wireshark User's Guide <https://www.wireshark.org/docs/wsug_html/>`_ を参照してください。


**a) Wireshark を起動**

無線 NIC 名（例: ``wlan0``）は ``ip link show`` または ``iw dev`` で一覧できます。

Linux では次のシェルスクリプトを実行できます。Wireshark を起動し、NIC をモニターモードで捕獲用に設定します。これらのコマンドは root 権限が必要です。``sudo`` または root で実行してください。

::

  ip link set $1 down
  iw dev $1 set type monitor
  ip link set $1 up
  wireshark &

.. note::
  特定チャネル（例: ``iw dev $1 set channel 6``）を設定すると、そのチャネルのみ捕獲します。上記スクリプトはそのコマンドを省略するため、インターフェースの現在チャネルで捕獲します。特定チャネルで捕獲するには、``set type monitor`` と ``ip link set $1 up`` の間に ``iw dev $1 set channel 6`` （または別チャネル）を追加してください。

上記ではパラメータ ``$1`` が NIC（例: ``wlan0``）です。例として ``./xxx.sh wlan0`` で無線インターフェースの捕獲を開始します。


**b) シェルスクリプトを実行して Wireshark を開き、捕獲インターフェースを表示**

.. figure:: ../../_static/ws-capture-interface.jpeg
    :align: center
    :alt: Wireshark Capture Interface
    :figclass: align-center
    :width: 60%

    Wireshark 捕獲インターフェース

**c) インターフェースを選んでパケット捕獲を開始**

上図の赤い印のように、多くのインターフェースが利用可能です。1 つ目はローカル NIC、2 つ目は無線 NIC です。

要件に応じて NIC を選んでください。本ドキュメントでは無線 NIC で捕獲をデモします。

*wlan0* をダブルクリックして捕獲を開始します。


**d) フィルタの設定**

チャネル上の全パケットが捕獲されるため、不要なものが多く、必要なパケットだけ得るにはフィルタが必要です。

無線捕獲でよく使う表示フィルタの例:

* ``wlan.ssid == "MyNetwork"`` — SSID（ネットワーク名）でフィルタ
* ``wlan.addr == aa:bb:cc:dd:ee:ff`` — MAC アドレス（送信元、宛先、または BSSID）でフィルタ
* ``wlan.bssid == aa:bb:cc:dd:ee:ff`` — AP の BSSID でフィルタ
* ``wlan.fc.type_subtype == 0x08`` — ビーコンフレームでフィルタ
* ``eapol`` — EAPOL ハンドシェイクパケット（WPA 復号に必要）

フィルタを設定する場所は下図の赤い印を参照してください。

.. figure:: ../../_static/ws-setup-filters.png
    :align: center
    :alt: Setting up Filters in Wireshark
    :figclass: align-center

    Wireshark でのフィルタ設定

*Filter*（下図左上の青いボタン）をクリックすると、*display filter* ダイアログが開きます。

.. figure:: ../../_static/ws-display-filter-dialogue-box.png
    :align: center
    :alt: *Display Filter* Dialogue Box
    :figclass: align-center
    :width: 60%

    *Display Filter* ダイアログ

*Expression* ボタンで *Filter Expression* ダイアログを開き、要件に応じてフィルタを設定します。

.. figure:: ../../_static/ws-filter-expression.png
    :align: center
    :alt: *Filter Expression* Dialogue Box
    :figclass: align-center
    :width: 80%

    *Filter Expression* ダイアログ

**最も速い方法**: ツールバーに直接フィルタを入力します。

.. figure:: ../../_static/ws-filter-toolbar.png
    :align: center
    :alt: Filter Toolbar
    :figclass: align-center

    フィルタツールバー

この領域をクリックしてフィルタを入力または変更します。誤ったまたは未完成のフィルタでは組み込み構文チェックが背景を赤にします。正しい式を入力すると背景は緑になります。

以前入力したフィルタは自動保存され、ドロップダウンからいつでも選べます。

例として下図のように 2 つの MAC アドレスをフィルタに入力し、*Apply* （青い矢印）をクリックすると、この 2 つの MAC 間で送受信されたパケットのみが表示されます。

.. figure:: ../../_static/ws-filter-toolbar_green.png
    :align: center
    :alt: Example of MAC Addresses applied in the Filter Toolbar
    :figclass: align-center

    フィルタツールバーに MAC アドレスを適用した例

**暗号化 Wi-Fi トラフィックの復号キー**

Wi-Fi 接続成功後に復号済みトラフィックを見るには（WPA/WPA2-Personal）、Wireshark で復号キーを設定します。

1. *Edit* → *Preferences* → *Protocols* → *IEEE 802.11* へ移動
2. *Decryption Keys* の横の *Edit* をクリック
3. 下記形式でキーを追加（*Enable decryption* がオンであることを確認）

よく使う復号キー形式:

============  ============================================
Key type      Key format / example
============  ============================================
wpa-pwd       ``password:ssid``
              例: ``mypassword:MyNetwork``
wep           16 進キー、例: ``a1:b2:c3:d4:e5``
============  ============================================

.. note::
  WPA/WPA2-Personal では、デバイスがネットワークに参加するときの 4-way EAPOL ハンドシェイクが捕獲に含まれている必要があります。``eapol`` 表示フィルタでハンドシェイクパケットがあるか確認してください。詳細は `Wireshark 802.11 documentation <https://www.wireshark.org/docs/wsug_html_chunked/Ch80211Keys.html>`_ を参照してください。

**e) パケットリスト**

パケットリストの任意のパケットをクリックすると、下のボックスに詳細が表示されます。例として最初のパケットをクリックすると、その詳細が表示されます。

.. figure:: ../../_static/ws-packet-list.png
    :align: center
    :alt: Example of Packet List Details
    :figclass: align-center

    パケットリスト詳細の例

**f) 捕獲の停止／再開**

下図の赤いボタンで現在の捕獲を停止します。

.. figure:: ../../_static/ws-stop-packet-capture.png
    :align: center
    :alt: Stopping Packets Capture
    :figclass: align-center

    パケット捕獲の停止

左上の青いボタンで捕獲を開始または再開します。

.. figure:: ../../_static/ws-start-resume-packet-capture.png
    :align: center
    :alt: Starting or Resuming Packets Capture
    :figclass: align-center
    :width: 60%

    パケット捕獲の開始または再開

**g) 現在のパケットを保存**

Linux では *File* → *Export Packet Dissections* → *as Plain Text* でパケットを保存します。

.. figure:: ../../_static/ws-save-packets.png
    :align: center
    :alt: Saving Captured Packets
    :figclass: align-center
    :width: 60%

    捕獲パケットの保存

*All packets*、*Displayed*、*All expanded* を必ず選択してください。

既定では Wireshark は libpcap 形式で保存します。txt など他形式でも保存でき、別ツールで解析できます。
