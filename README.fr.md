# PAPR — Peer-to-Peer Attestation of Proven Results

[English](README.md) · [Русский](README.ru.md) · [Deutsch](README.de.md) · [Español](README.es.md) · **Français** · [Português](README.pt-BR.md) · [简体中文](README.zh-CN.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [العربية](README.ar.md) · [हिन्दी](README.hi.md)

PAPR est une proposition de protocole permettant à deux parties qui ne se font pas confiance d’échanger le résultat d’un travail contre paiement. L’objectif est de rendre la fraude non rentable sans faire appel à un arbitre.

**Prototype C++20 avec simulation locale du séquestre. Aucun paiement réel.**

[`commit()` · `reveal()`](include/papr/papr.hpp) · [`bond()` · `settle()`](docs/escrow.md) · [`Receipt::issue()` · `verify_chain()`](docs/receipts.md) · CMake ≥ 3.20 · Ninja · OpenSSL 3 (libcrypto)

```sh
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

## Déroulement d’une commande

Un client commande le rendu d’une vidéo. Les deux parties conviennent des données sources, des paramètres de rendu, des critères de réception, du prix, des garanties et du délai.

1. Preuve du résultat. Le prestataire transmet un engagement cryptographique et une preuve compacte. Le client vérifie la propriété convenue avant de télécharger la vidéo entière.
2. Règlement en deux phases. Les parties bloquent leurs garanties dans un canal de paiement externe. Le client compare la vidéo livrée à l’engagement. Le canal doit appliquer les modalités convenues en cas de conformité, d’écart ou d’expiration du délai.
3. Reçus privés. Après un règlement sans litige, chaque partie reçoit un reçu signé lié à l’empreinte du résultat. Aucun registre public de réputation n’est nécessaire.

Une empreinte identique confirme la suite d’octets annoncée. Elle ne suffit pas à établir que la scène demandée a été rendue. La spécification doit préciser la portée du contrôle et les fraudes susceptibles de passer inaperçues.

## Implémentation de référence envisagée

La bibliothèque statique autonome `papr-core` en C++20 serait compilée avec CMake et Ninja. Chaque application choisit son transport et son canal de paiement. PAPR ne possède ni réseau, ni registre, ni jeton propres. Une démonstration facultative en Python appellerait le même code C++ via pybind11.

| Fonction | Rôle |
| --- | --- |
| `bond()` | Vérifier les garanties et les conditions du canal. |
| `commit()` | Lier le résultat à la commande et produire une attestation. |
| `open()` | Vérifier la preuve contenue dans l’attestation. |
| `reveal()` | Comparer le résultat révélé à l’engagement. |
| `settle()` | Déterminer le règlement autorisé selon les preuves et les délais. |
| `verify_chain()` | Vérifier les signatures et les liens entre reçus privés. |

## Questions ouvertes

- Quand une garantie du double du prix décourage-t-elle la fraude compte tenu des frais de vérification, de la probabilité de détection et du coût d’immobilisation des fonds ?
- Quelles preuves le canal peut-il examiner si la livraison est contestée ou si une partie cesse de répondre ?
- Comment prouver son historique sans divulguer les prix ni les partenaires ? Comment détecter un historique cédé ou fictif ?

## Auteur et contact

**Anton Sergeev** · [GitHub](https://github.com/Anton-Sergeev-EA) · [Apollonian](https://apollonian.ru/) · [avsergeev1981@gmail.com](mailto:avsergeev1981@gmail.com)

## Licence

[MIT License](LICENSE) © 2026 Anton Sergeev
