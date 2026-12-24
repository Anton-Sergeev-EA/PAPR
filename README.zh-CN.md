# PAPR — Peer-to-Peer Attestation of Proven Results

[English](README.md) · [Русский](README.ru.md) · [Deutsch](README.de.md) · [Español](README.es.md) · [Français](README.fr.md) · [Português](README.pt-BR.md) · **简体中文** · [日本語](README.ja.md) · [한국어](README.ko.md) · [العربية](README.ar.md) · [हिन्दी](README.hi.md)

PAPR 是一项协议提案，旨在让互不信任的双方交换工作成果和报酬。其目标是让作弊在经济上得不偿失，无需第三方裁决。

**C++20 原型，支持本地模拟资金托管，不涉及真实支付。**

[`commit()` · `reveal()`](include/papr/papr.hpp) · [`bond()` · `settle()`](docs/escrow.md) · [`Receipt::issue()` · `verify_chain()`](docs/receipts.md) · CMake ≥ 3.20 · Ninja · OpenSSL 3 (libcrypto)

```sh
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

## 交易流程

以委托渲染视频为例。双方事先约定输入数据、渲染参数、验收标准、价格、保证金和期限。

1. 结果证明。执行方发送针对结果的密码学承诺和简短证明。委托方在下载完整视频之前验证约定的属性。
2. 两阶段结算。双方在外部支付通道中锁定保证金。委托方核对收到的视频与承诺是否一致。通道必须能在一致、不一致或超时的情况下执行相应的结算条款。
3. 私密收据。交易无争议结算后，双方各自获得一份与结果哈希值关联的签名收据，无需公开的信誉登记系统。

哈希值一致只能确认交付的字节与承诺相符，无法证明渲染的是指定场景。规范必须说明验证范围以及可能漏检的作弊行为。

## 参考实现计划

计划使用 CMake 和 Ninja 构建独立的 C++20 静态库 `papr-core`。应用自行选择传输方式和支付通道。PAPR 没有自己的网络、账本或代币。可选的 Python 演示将通过 pybind11 调用同一套 C++ 代码。

| 函数 | 用途 |
| --- | --- |
| `bond()` | 核对保证金和通道条件。 |
| `commit()` | 将结果与交易绑定并生成证明凭据。 |
| `open()` | 验证凭据中的证明。 |
| `reveal()` | 核对公开给委托方的结果与承诺。 |
| `settle()` | 根据证据和期限确定允许的结算方式。 |
| `verify_chain()` | 验证私密收据的签名及其关联。 |

## 待解决的问题

- 考虑验证成本、发现作弊的概率和资金占用成本后，两倍于价格的保证金在什么条件下足以阻止作弊？
- 双方对交付有争议或一方停止回应时，支付通道能核验哪些证据？
- 如何在隐藏交易对方和价格的同时证明履约历史？如何识别转让或伪造的记录？

## 作者与联系方式

**Anton Sergeev** · [GitHub](https://github.com/Anton-Sergeev-EA) · [Apollonian](https://apollonian.ru/) · [avsergeev1981@gmail.com](mailto:avsergeev1981@gmail.com)

## 许可证

[MIT License](LICENSE) © 2026 Anton Sergeev
