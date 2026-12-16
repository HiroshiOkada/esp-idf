SMP
===

:link_to_translation:`en:[English]`

Security Manager Protocol （SMP）は、Bluetooth LE の GAP モジュールの中に実装されています。SMP は、暗号化鍵とアイデンティティ鍵の生成、ペアリングと鍵配布のプロトコルの定義、およびプロトコルスタック内のデバイス間の安全な通信を担います。この処理には、データリンク層で接続が確立されていることと、所定のセキュリティ基準を満たしていることが必要です。

GAP の SMP では、Bluetooth Core Specification の SMP の章で定められているとおり、適切なセキュリティレベルを設定することで、2 台のデバイスがデータリンク層の通信を暗号化できます。GAP SMP の実装を説明する前に、次の概念を先に示します。

- **ペアリング（Pairing）:** 2 台のデバイスが、定められたセキュリティレベルで接続を確立する処理です。

- **ボンディング（Bonding）:** 少なくとも一方のデバイスが、将来の接続のためにセキュリティ関連の情報（Long-Term Key （LTK）、Connection Signature Resolving Key （CSRK）、Identity Resolving Key （IRK）など）を送る処理です。ボンディングを行う場合は、ペアリングの後に鍵の配布が行われます。ただし、ペアリングにボンディングは必須ではありません。ペアリング中、デバイスは情報を交換し、相手がボンディングに対応しているかを判断します。どちらのデバイスもボンディングに対応していない場合、セキュリティ情報は保存されません。

- **認証（Authentication）:** 接続したデバイスの身元を確認し、第三者の攻撃者ではないことを確かめる処理です。認証されていないリンクであっても、それだけで接続が安全でないとは限りません。両方のデバイスがリンク暗号化鍵のセキュリティ属性を確認すると、そのリンクは認証されたものとみなされます。

  ペアリング中、Short-Term Key （STK）の認証によって鍵が生成されます。入出力機能と Out-of-Band （OOB）機能を持つデバイスでは、生成および交換されるすべての鍵が Man-in-the-Middle （MITM）保護の属性を持ちます。この場合、より長い PIN や OOB 鍵によって安全性が高まります。一方、Just Works を使うと、生成および交換される鍵には MITM 保護がありません。

- **認可（Authorization）:** アプリケーション層で、特定の操作を実行する許可を与える処理です。アプリケーションによっては、使う前に明示的な認可が必要です。許可が得られない場合、その操作は失敗します。

Bluetooth LE の暗号化
---------------------

Bluetooth LE の暗号化は、次の 2 通りで行えます。

- **初期暗号化（ボンディングなし）:** 2 台の Bluetooth LE デバイスがボンディングしていない場合、暗号化はペアリングの過程で行われます。ボンディングするかどうかは、ペアリングの設定によって決まります。
- **再接続時の暗号化（ボンディング済み）:** 2 台のデバイスがすでにボンディングしている場合、以前に交換した鍵を使って暗号化を開始します。この場合、一方のデバイスが、ボンディングのときに保存した鍵を再利用して暗号化を起動します。

次のフローチャートは、Just Works モードでマスターデバイスが暗号化要求を開始する流れです（*クリックすると拡大します*）。

.. seqdiag::
    :caption: Just Works モードでの暗号化のフローチャート
    :align: center
    :scale: 200%

    seqdiag just-works-encrypt {
        activation = none;
        edge_length = 160;
        span_height = 20;
        default_shape = roundedbox;
        default_fontsize = 14;

        "Input\n[Master]";
        "API\n[Master]";
        "SMP\n[Master]";
        "SMP\n[Slave]";
        "API\n[Slave]";
        "Output\n[Slave]";

        "Input\n[Master]" -> "API\n[Master]" [label="esp_ble_set_encryption"];
        "API\n[Master]" -> "SMP\n[Master]";
        "SMP\n[Master]" -> "SMP\n[Slave]" [label="smp_pair_req"];
        "SMP\n[Slave]" -> "API\n[Slave]";
        "API\n[Slave]" -> "Output\n[Slave]" [label="esp_gap_ble_sec_req_evt"];
        "API\n[Slave]" <- "Output\n[Slave]" [label="esp_ble_gap_security_rsp"];
        "SMP\n[Slave]" <- "API\n[Slave]";
        "SMP\n[Master]" <- "SMP\n[Slave]" [label="smp_pair_rsq"];
        "SMP\n[Master]" -> "SMP\n[Slave]" [label="[ENCRYPT]", color=blue];
        "SMP\n[Master]" <- "SMP\n[Slave]" [label="[ENCRYPT]", color=blue];
        "API\n[Master]" <- "SMP\n[Master]";
        "SMP\n[Slave]" -> "API\n[Slave]";
        "Input\n[Master]" <- "API\n[Master]" [label="esp_gap_ble_auth_cmpl_evt"];
        "API\n[Slave]" -> "Output\n[Slave]" [label="esp_gap_ble_auth_cmpl_evt"];
    }

次のフローチャートは、Passkey Entry モードでマスターデバイスが暗号化要求を開始する流れです（*クリックすると拡大します*）。

.. seqdiag::
    :caption: Passkey Entry モードでの暗号化のフローチャート
    :align: center
    :scale: 200%

    seqdiag passkey-entry-encrypt {
        activation = none;
        edge_length = 160;
        span_height = 20;
        default_shape = roundedbox;
        default_fontsize = 14;

        "Input\n[Master]";
        "API\n[Master]";
        "SMP\n[Master]";
        "SMP\n[Slave]";
        "API\n[Slave]";
        "Output\n[Slave]";

        "Input\n[Master]" -> "API\n[Master]" [label="esp_ble_set_encryption"];
        "API\n[Master]" -> "SMP\n[Master]";
        "SMP\n[Master]" -> "SMP\n[Slave]" [label="smp_pair_req"];
        "SMP\n[Slave]" -> "API\n[Slave]";
        "API\n[Slave]" -> "Output\n[Slave]" [label="esp_gap_ble_sec_req_evt"];
        "API\n[Slave]" <- "Output\n[Slave]" [label="esp_ble_gap_security_rsp"];
        "SMP\n[Slave]" <- "API\n[Slave]";
        "SMP\n[Master]" <- "SMP\n[Slave]" [label="smp_pair_rsq"];
        "Input\n[Master]" <- "API\n[Master]" [label="esp_gap_ble_passkey_notify_evt はパスキーをユーザーに表示します。ピアデバイスはこの鍵を入力し、SMP スタックへ送ります"];
        "API\n[Slave]" <- "Output\n[Slave]" [label="esp_ble_passkey_reply は、ピアデバイスに表示されたパスキーを SMP スタックへ送ります"];
        "SMP\n[Master]" -> "SMP\n[Slave]" [label="[ENCRYPT]", color=blue];
        "SMP\n[Master]" <- "SMP\n[Slave]" [label="[ENCRYPT]", color=blue];
        "API\n[Master]" <- "SMP\n[Master]";
        "SMP\n[Slave]" -> "API\n[Slave]";
        "Input\n[Master]" <- "API\n[Master]" [label="esp_gap_ble_auth_cmpl_evt"];
        "API\n[Slave]" -> "Output\n[Slave]" [label="esp_gap_ble_auth_cmpl_evt"];
    }

Bluetooth LE のボンディング
---------------------------

2 台の Bluetooth LE デバイスのボンディングは、GAP の API 呼び出しによって行います。Bluetooth Core Specification では、ボンディングの目的は、SMP によって暗号化された 2 台の Bluetooth LE デバイスが、再接続のときに同じ鍵でリンクを暗号化できるようにすることです。これにより、再接続が簡単になります。ペアリング中、デバイスは暗号化鍵を交換し、長期的に使うために保存します。

ボンディングの流れを、次のフローチャートに示します（*クリックすると拡大します*）。

.. seqdiag::
    :caption: Bluetooth LE のボンディング手順のフローチャート
    :align: center
    :scale: 200%

    seqdiag ble_bonding {
        activation = none;
        edge_length = 160;
        span_height = 20;
        default_shape = roundedbox;
        default_fontsize = 14;

        "Input\n[Master]";
        "API\n[Master]";
        "SMP\n[Master]";
        "LLC\n[Master]";
        "LLC\n[Slave]";
        "SMP\n[Slave]";
        "API\n[Slave]";
        "Output\n[Slave]";

        "Input\n[Master]" -> "API\n[Master]" [label="esp_ble_set_encryption"];
        "API\n[Master]" -> "SMP\n[Master]" [label="ピアデバイスとのボンディングが完了していれば続行します"];
        "SMP\n[Master]" -> "LLC\n[Master]" [label="llc_start_enc_cmd"];
        "LLC\n[Master]" -> "LLC\n[Slave]";
        "LLC\n[Slave]"  -> "SMP\n[Slave]" [label="llc_ltk_req_evt"];
        "LLC\n[Slave]"  <- "SMP\n[Slave]" [label="llc_ltk_req_reply_cmd"];
        "LLC\n[Master]" -> "LLC\n[Slave]" [label="[ENCRYPT]", color=blue];
        "LLC\n[Master]" <- "LLC\n[Slave]" [label="[ENCRYPT]", color=blue];
        "SMP\n[Master]" <- "LLC\n[Master]" [label="llc_enc_change_evt"];
        "LLC\n[Slave]"  -> "SMP\n[Slave]" [label="llc_enc_change_evt"];
        "API\n[Master]" <- "SMP\n[Master]";
        "SMP\n[Slave]" -> "API\n[Slave]";
        "Input\n[Master]" <- "API\n[Master]" [label="esp_gap_ble_auth_cmpl_evt"];
        "API\n[Slave]" -> "Output\n[Slave]" [label="esp_gap_ble_auth_cmpl_evt"];
    }

.. note::

   ボンディングは、接続が確立された後、マスターデバイスから開始する必要があります。

SMP の実装
----------

Bluetooth LE の SMP は、Bluetooth LE の GAP にある暗号化 API を呼び出し、Bluetooth LE の GAP コールバックを登録し、イベントの戻り値から現在の暗号化状態を取得します。

プライバシーモード
------------------

Bluetooth LE では、次の 2 つのプライバシーモードが定義されています。

- **ネットワークプライバシーモード（Network Privacy Mode）:** ローカルデバイスは、ピアが配布した Identity Resolving Key （IRK）から生成された解決可能なプライベートアドレス（RPA）だけを受け入れます。ピアが IRK を配布している場合、ピアのアイデンティティアドレスを使うアドバタイズパケット、スキャン要求、接続要求は拒否されます。
- **デバイスプライバシーモード（Device Privacy Mode）:** ローカルデバイスは、自身のプライバシーだけを考慮します。ピアのアイデンティティアドレスと、ピアの IRK から生成された RPA の両方を受け入れます。

.. note::

   Bluetooth Core Specification では、デフォルトとして **ネットワークプライバシーモード** が要求されています。互換性を高めるため、Espressif のコントローラーは、ペアリング済みのデバイスをデフォルトで **デバイスプライバシーモード** に設定します。プライバシーの水準を上げるには、次のいずれかの API を呼び出して、ピアを **ネットワークプライバシーモード** に設定します。

   - NimBLE ホストでは :cpp:func:`ble_gap_set_priv_mode`
   - Bluedroid ホストでは :cpp:func:`esp_ble_gap_set_privacy_mode`
