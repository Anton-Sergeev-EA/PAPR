# PAPR — Peer-to-Peer Attestation of Proven Results

[English](README.md) · [Русский](README.ru.md) · [Deutsch](README.de.md) · [Español](README.es.md) · [Français](README.fr.md) · **Português** · [简体中文](README.zh-CN.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [العربية](README.ar.md) · [हिन्दी](README.hi.md)

PAPR é uma proposta de protocolo para trocar o resultado de um trabalho por pagamento entre duas partes que não confiam uma na outra. O objetivo é tornar a fraude economicamente desvantajosa sem recorrer a um árbitro.

**Protótipo em C++20 com simulação local de custódia. Sem pagamentos reais.**

[`commit()` · `reveal()`](include/papr/papr.hpp) · [`bond()` · `settle()`](docs/escrow.md) · [`Receipt::issue()` · `verify_chain()`](docs/receipts.md) · CMake ≥ 3.20 · Ninja · OpenSSL 3 (libcrypto)

```sh
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

## Como funcionaria uma contratação

Um cliente contrata a renderização de um vídeo. As partes definem os dados de entrada, os parâmetros de renderização, os critérios de aceitação, o preço, as garantias e o prazo.

1. Prova do resultado. O prestador envia um compromisso criptográfico e uma prova compacta. O cliente verifica a propriedade acordada antes de baixar o vídeo completo.
2. Liquidação em duas fases. As partes bloqueiam garantias em um canal de pagamento externo. O cliente compara o vídeo entregue com o compromisso. O canal deve aplicar o acordo em caso de correspondência, divergência ou fim do prazo.
3. Recibos privados. Após a liquidação sem disputa, cada parte recebe um recibo assinado vinculado ao hash do resultado. Não é necessário um registro público de reputação.

Um hash coincidente confirma a sequência de bytes prometida. Isso não comprova que a cena solicitada foi renderizada. A especificação deve explicar o alcance da verificação e quais fraudes podem passar despercebidas.

## Implementação de referência prevista

A proposta prevê uma biblioteca estática independente em C++20, `papr-core`, compilada com CMake e Ninja. Cada aplicação escolhe o transporte e o canal de pagamento. O PAPR não possui rede, registro ou token próprios. Uma demonstração opcional em Python chamaria o mesmo código C++ via pybind11.

| Função | Finalidade |
| --- | --- |
| `bond()` | Verificar garantias e condições do canal. |
| `commit()` | Vincular o resultado ao contrato e gerar um atestado. |
| `open()` | Verificar a prova incluída no atestado. |
| `reveal()` | Comparar o resultado revelado com o compromisso. |
| `settle()` | Determinar a liquidação permitida com base nas provas e nos prazos. |
| `verify_chain()` | Verificar assinaturas e vínculos entre recibos privados. |

## Questões em aberto

- Quando uma garantia de duas vezes o preço desestimula a fraude, considerando o custo da verificação, a probabilidade de detecção e o custo do capital bloqueado?
- Quais provas o canal pode avaliar se houver disputa sobre a entrega ou se uma parte parar de responder?
- Como comprovar trabalhos anteriores sem divulgar preços ou parceiros? Como detectar históricos transferidos ou inventados?

## Autor e contato

**Anton Sergeev** · [GitHub](https://github.com/Anton-Sergeev-EA) · [Apollonian](https://apollonian.ru/) · [avsergeev1981@gmail.com](mailto:avsergeev1981@gmail.com)

## Licença

[MIT License](LICENSE) © 2026 Anton Sergeev
