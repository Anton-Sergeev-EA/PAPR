# PAPR — Peer-to-Peer Attestation of Proven Results

[English](README.md) · [Русский](README.ru.md) · **Deutsch** · [Español](README.es.md) · [Français](README.fr.md) · [Português](README.pt-BR.md) · [简体中文](README.zh-CN.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [العربية](README.ar.md) · [हिन्दी](README.hi.md)

PAPR ist ein Protokollentwurf für den Austausch von Arbeitsergebnissen gegen Bezahlung zwischen zwei Parteien, die einander nicht vertrauen. Betrug soll sich auch ohne Schiedsinstanz wirtschaftlich nicht lohnen.

**C++20-Prototyp mit lokaler Treuhandsimulation. Keine echten Zahlungen.**

[`commit()` · `reveal()`](include/papr/papr.hpp) · [`bond()` · `settle()`](docs/escrow.md) · [`Receipt::issue()` · `verify_chain()`](docs/receipts.md) · CMake ≥ 3.20 · Ninja · OpenSSL 3 (libcrypto)

```sh
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

## Ablauf eines Auftrags

Ein Auftraggeber lässt ein Video rendern. Beide Seiten vereinbaren vorab Eingabedaten, Renderparameter, Abnahmekriterien, Preis, Sicherheiten und Frist.

1. Ergebnisnachweis. Der Auftragnehmer übermittelt ein kryptografisches Commitment und einen kompakten Nachweis. Der Auftraggeber prüft die vereinbarte Eigenschaft, bevor er das gesamte Video herunterlädt.
2. Zweistufige Abwicklung. Beide Seiten hinterlegen Sicherheiten in einem externen Zahlungskanal. Der Auftraggeber gleicht das gelieferte Video mit dem Commitment ab. Der Kanal muss die Vereinbarung bei Übereinstimmung, Abweichung oder Fristablauf durchsetzen können.
3. Private Belege. Nach einem unstrittigen Abschluss erhalten beide Seiten einen signierten Beleg mit dem Hashwert des Ergebnisses. Ein öffentliches Reputationsregister entfällt.

Ein passender Hashwert bestätigt die zugesagte Bytefolge. Ob tatsächlich die bestellte Szene gerendert wurde, bleibt offen. Die Spezifikation muss den Prüfumfang und mögliche unentdeckte Verstöße benennen.

## Geplante Referenzimplementierung

Geplant ist eine eigenständige statische C++20-Bibliothek `papr-core`, gebaut mit CMake und Ninja. Anwendungen wählen Transport und Zahlungskanal. PAPR hat weder ein eigenes Netz noch ein eigenes Register oder Token. Eine optionale Python-Demo soll denselben C++-Code über pybind11 aufrufen.

| Funktion | Aufgabe |
| --- | --- |
| `bond()` | Sicherheiten und Kanalbedingungen prüfen. |
| `commit()` | Ergebnis an den Auftrag binden und eine Bescheinigung erstellen. |
| `open()` | Nachweis in der Bescheinigung prüfen. |
| `reveal()` | Offengelegtes Ergebnis mit dem Commitment abgleichen. |
| `settle()` | Zulässige Abrechnung anhand von Nachweisen und Fristen bestimmen. |
| `verify_chain()` | Signaturen und Verknüpfungen privater Belege prüfen. |

## Offene Fragen

- Wann schreckt eine Sicherheit in doppelter Höhe des Preises von Betrug ab? Wie wirken sich Prüfkosten, Entdeckungswahrscheinlichkeit und Kapitalbindung aus?
- Welche Nachweise kann der Kanal bei strittiger Lieferung oder ausbleibender Antwort auswerten?
- Wie lässt sich die Auftragshistorie ohne Offenlegung von Preisen oder Geschäftspartnern belegen? Wie erkennt man übertragene oder erfundene Einträge?

## Autor und Kontakt

**Anton Sergeev** · [GitHub](https://github.com/Anton-Sergeev-EA) · [Apollonian](https://apollonian.ru/) · [avsergeev1981@gmail.com](mailto:avsergeev1981@gmail.com)

## Lizenz

[MIT License](LICENSE) © 2026 Anton Sergeev
