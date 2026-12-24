# PAPR — Peer-to-Peer Attestation of Proven Results

[English](README.md) · [Русский](README.ru.md) · [Deutsch](README.de.md) · [Español](README.es.md) · [Français](README.fr.md) · [Português](README.pt-BR.md) · [简体中文](README.zh-CN.md) · [日本語](README.ja.md) · **한국어** · [العربية](README.ar.md) · [हिन्दी](README.hi.md)

PAPR은 서로 신뢰하지 않는 두 당사자가 작업 결과와 대금을 교환하기 위한 프로토콜 제안입니다. 제삼자의 판정 없이도 부정행위로 이익을 얻기 어렵게 만드는 것이 목표입니다.

**C++20 시제품으로 에스크로를 로컬에서 모의 실행합니다. 실제 결제는 지원하지 않습니다.**

[`commit()` · `reveal()`](include/papr/papr.hpp) · [`bond()` · `settle()`](docs/escrow.md) · [`Receipt::issue()` · `verify_chain()`](docs/receipts.md) · CMake ≥ 3.20 · Ninja · OpenSSL 3 (libcrypto)

```sh
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

## 거래 절차

영상 렌더링을 의뢰할 때 양측은 입력 데이터, 렌더링 설정, 검수 기준, 가격, 보증금과 기한을 미리 정합니다.

1. 결과 증명. 작업자는 결과에 대한 암호학적 커미트먼트와 짧은 증명을 보냅니다. 의뢰인은 전체 영상을 내려받기 전에 합의한 속성을 검증합니다.
2. 2단계 정산. 양측은 외부 결제 채널에 보증금을 예치합니다. 의뢰인은 전달받은 영상과 커미트먼트를 대조합니다. 채널은 일치, 불일치, 기한 만료에 따라 합의한 정산 조건을 집행할 수 있어야 합니다.
3. 비공개 영수증. 분쟁 없이 정산하면 양측은 결과 해시와 연결된 서명된 영수증을 받습니다. 공개 평판 원장은 필요하지 않습니다.

해시가 일치하면 약속한 바이트열이 전달됐음을 확인할 수 있습니다. 요청한 장면을 렌더링했는지는 별도로 검증해야 합니다. 명세에는 검증 범위와 탐지하지 못할 수 있는 부정행위를 밝혀야 합니다.

## 참조 구현 계획

독립적인 C++20 정적 라이브러리 `papr-core`를 CMake와 Ninja로 빌드할 계획입니다. 전송 방식과 결제 채널은 애플리케이션이 선택합니다. PAPR에는 자체 네트워크, 원장, 토큰이 없습니다. 선택 사항인 Python 데모는 pybind11로 같은 C++ 코드를 호출합니다.

| 함수 | 역할 |
| --- | --- |
| `bond()` | 보증금과 채널 조건 확인 |
| `commit()` | 결과를 거래에 연결하고 증명서 발급 |
| `open()` | 증명서에 포함된 증거 검증 |
| `reveal()` | 공개된 결과와 커미트먼트 대조 |
| `settle()` | 증거와 기한에 따라 허용되는 정산 방식 판단 |
| `verify_chain()` | 비공개 영수증의 서명과 연결 관계 검증 |

## 미해결 과제

- 검증 비용, 적발 확률, 자금 동결 비용을 고려할 때 대금의 두 배인 보증금이 언제 부정행위를 억제할 수 있을까요?
- 납품 분쟁이 발생하거나 한쪽이 응답을 멈추면 채널은 어떤 증거를 검증할 수 있을까요?
- 거래 상대와 가격을 숨기면서 실적을 어떻게 증명할까요? 양도되거나 조작된 이력은 어떻게 판별할까요?

## 작성자 및 연락처

**Anton Sergeev** · [GitHub](https://github.com/Anton-Sergeev-EA) · [Apollonian](https://apollonian.ru/) · [avsergeev1981@gmail.com](mailto:avsergeev1981@gmail.com)

## 라이선스

[MIT License](LICENSE) © 2026 Anton Sergeev
