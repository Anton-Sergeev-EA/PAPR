# PAPR — Peer-to-Peer Attestation of Proven Results

[English](README.md) · [Русский](README.ru.md) · [Deutsch](README.de.md) · **Español** · [Français](README.fr.md) · [Português](README.pt-BR.md) · [简体中文](README.zh-CN.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [العربية](README.ar.md) · [हिन्दी](README.hi.md)

PAPR es una propuesta de protocolo para intercambiar el resultado de un trabajo por un pago entre dos partes que desconfían entre sí. Busca que el fraude deje de ser rentable sin recurrir a un árbitro.

**Prototipo en C++20 con simulación local de depósito en garantía. Sin pagos reales.**

[`commit()` · `reveal()`](include/papr/papr.hpp) · [`bond()` · `settle()`](docs/escrow.md) · [`Receipt::issue()` · `verify_chain()`](docs/receipts.md) · CMake ≥ 3.20 · Ninja · OpenSSL 3 (libcrypto)

```sh
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

## Cómo funcionaría un encargo

Un cliente encarga la renderización de un vídeo. Ambas partes acuerdan los datos de entrada, los parámetros, las pruebas de aceptación, el precio, las garantías y el plazo.

1. Prueba del resultado. El proveedor envía un compromiso criptográfico y una prueba compacta. El cliente verifica la propiedad acordada antes de descargar el vídeo completo.
2. Liquidación en dos fases. Ambas partes bloquean garantías en un canal de pago externo. El cliente compara el vídeo entregado con el compromiso. El canal debe ejecutar lo pactado en caso de coincidencia, discrepancia o vencimiento.
3. Recibos privados. Tras una liquidación sin disputas, cada parte recibe un comprobante firmado vinculado al hash del resultado. No se requiere un registro público de reputación.

Un hash coincidente confirma los bytes comprometidos. Por sí solo no demuestra que se haya renderizado la escena solicitada. La especificación debe indicar qué se comprueba y qué fraudes podrían pasar inadvertidos.

## Implementación de referencia prevista

Se prevé una biblioteca estática independiente en C++20, `papr-core`, compilada con CMake y Ninja. Cada aplicación elige el transporte y el canal de pago. PAPR carece de red, registro y token propios. Una demostración opcional en Python usaría pybind11 para ejecutar el mismo código C++.

| Función | Objetivo |
| --- | --- |
| `bond()` | Verificar las garantías y condiciones del canal. |
| `commit()` | Vincular el resultado al encargo y emitir una certificación. |
| `open()` | Validar la prueba incluida en la certificación. |
| `reveal()` | Comparar el resultado revelado con el compromiso. |
| `settle()` | Determinar la liquidación admisible según las pruebas y los plazos. |
| `verify_chain()` | Verificar las firmas y los vínculos entre recibos privados. |

## Preguntas abiertas

- ¿Cuándo disuade del fraude una garantía del doble del precio, considerando el coste de verificar, la probabilidad de detección y el capital inmovilizado?
- ¿Qué pruebas puede evaluar el canal si se discute la entrega o una parte deja de responder?
- ¿Cómo acreditar trabajos sin revelar clientes ni precios? ¿Cómo detectar historiales transferidos o inventados?

## Autor y contacto

**Anton Sergeev** · [GitHub](https://github.com/Anton-Sergeev-EA) · [Apollonian](https://apollonian.ru/) · [avsergeev1981@gmail.com](mailto:avsergeev1981@gmail.com)

## Licencia

[MIT License](LICENSE) © 2026 Anton Sergeev
