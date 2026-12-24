# PAPR — Peer-to-Peer Attestation of Proven Results

[English](README.md) · [Русский](README.ru.md) · [Deutsch](README.de.md) · [Español](README.es.md) · [Français](README.fr.md) · [Português](README.pt-BR.md) · [简体中文](README.zh-CN.md) · **日本語** · [한국어](README.ko.md) · [العربية](README.ar.md) · [हिन्दी](README.hi.md)

PAPR は、互いに信頼関係のない二者が成果物と代金を交換するためのプロトコル案です。第三者の裁定なしに、不正をしても経済的に割に合わない仕組みを目指します。

**C++20 の試作版です。エスクローをローカルでシミュレートします。実際の決済は行いません。**

[`commit()` · `reveal()`](include/papr/papr.hpp) · [`bond()` · `settle()`](docs/escrow.md) · [`Receipt::issue()` · `verify_chain()`](docs/receipts.md) · CMake ≥ 3.20 · Ninja · OpenSSL 3 (libcrypto)

```sh
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

## 取引の流れ

動画のレンダリングを依頼する場合、双方は入力データ、レンダリング設定、検収条件、料金、保証金、期限を事前に決めます。

1. 成果物の証明。受注者は成果物に対する暗号学的コミットメントと短い証明を送ります。発注者は動画全体を取得する前に、合意した条件を検証します。
2. 二段階決済。双方が外部の決済チャネルに保証金を預けます。発注者は納品された動画をコミットメントと照合します。チャネルには一致、不一致、期限切れに応じて合意内容を執行する機能が必要です。
3. 非公開の受領証。異議なく決済が完了すると、双方が成果物のハッシュに紐づく署名付き受領証を受け取ります。公開の評価台帳は不要です。

ハッシュの一致で確認できるのは、約束したバイト列が届いたことです。指定したシーンが描画されたかどうかは別途検証が必要です。仕様には検証範囲と見逃し得る不正を明記します。

## 参照実装の計画

独立した C++20 静的ライブラリ `papr-core` を CMake と Ninja でビルドする予定です。通信手段と決済チャネルはアプリ側が選びます。PAPR 独自のネットワーク、台帳、トークンはありません。任意の Python デモでは pybind11 経由で同じ C++ コードを呼び出します。

| 関数 | 役割 |
| --- | --- |
| `bond()` | 保証金とチャネル条件を確認する。 |
| `commit()` | 成果物を取引に紐づけ、証明書を作成する。 |
| `open()` | 証明書内の証拠を検証する。 |
| `reveal()` | 開示された成果物をコミットメントと照合する。 |
| `settle()` | 証拠と期限から許容される決済方法を判定する。 |
| `verify_chain()` | 非公開の受領証の署名と相互のつながりを検証する。 |

## 未解決の課題

- 検証費用、不正の発覚確率、資金拘束の費用を考慮すると、代金の倍額の保証金が不正を抑止できる条件は何か。
- 納品に関する争いや一方の応答停止が起きた場合、チャネルはどの証拠を検証できるか。
- 取引先や価格を明かさずに実績を証明するにはどうするか。譲渡や捏造された履歴をどう見抜くか。

## 著者・連絡先

**Anton Sergeev** · [GitHub](https://github.com/Anton-Sergeev-EA) · [Apollonian](https://apollonian.ru/) · [avsergeev1981@gmail.com](mailto:avsergeev1981@gmail.com)

## ライセンス

[MIT License](LICENSE) © 2026 Anton Sergeev
