# ARCHITECTURE

Konsolen-App in C (Linux). Aufteilung in kleine Module, jeweils ein `.c` mit
zugehörigem `.h`. Datenfluss: `words` lädt die Liste → `puzzle` wählt 8 Wörter
und generiert je eine gültige Platzierung in einem 3x3-Block → `session`
steuert den Ablauf → `input` liest die Tastatur → `render` zeichnet.

## Dateien und Verantwortung

| Datei | Verantwortung |
|---|---|
| `src/main.c` | Einstiegspunkt: Session initialisieren, Hauptschleife (Eingabe → State-Update → Rendern), sauberes Beenden |
| `src/words.c/.h` | Wortlisten laden (`german-sorted.txt`, `english-gb-sorted.txt`), filtern auf exakt 9 Buchstaben, zufällige Auswahl ohne Dopplung |
| `src/grid.c/.h` | Ein 3x3-Block: Buchstaben-Belegung, Prüfung der 4er-Nachbarschaft (nur orthogonal), Generierung eines gültigen Pfads für ein 9-Buchstaben-Wort (zufälliger Start, random walk über benachbarte Felder) |
| `src/puzzle.c/.h` | Eine Rätsel-Session zusammenstellen: 8 zufällige Wörter, 8 Blöcke im 3x3-Metablock (oben Mitte frei), Zuordnung Wort ↔ Block, Lösungszustand (grau/grün) |
| `src/session.c/.h` | Zustandsautomat der Interaktion: reine Navigation (Cursor mit Pfeiltasten) ↔ aktives Wort (Ziffer 1–8 gewählt, Pfad wird abgelaufen); Fehltritt verwirft die Auswahl; 9. Buchstabe markiert das Wort als gelöst |
| `src/input.c/.h` | Tastatur im Raw-Modus (termios): Pfeiltasten (Escape-Sequenzen) und Ziffern 1–8 als abstrakte Key-Events |
| `src/render.c/.h` | Zeichnen des Metablocks auf der Konsole: 8 Blöcke mit je 3x3 Feldern, Cursor, aktiver Pfad, Wortfarben (grau = ungelöst, gelb = aktives Wort, grün = gelöst), Wortliste am Rand |
| `Makefile` | Build (`cc -std=c11 -Wall -Wextra`), ausführbares Binary `wort9` |

## Spielzustand (Kurzfassung)

- `session` hält: Metablock mit 8 `grid`s, die 8 Wörter, gelöste Maske, Cursor-Position, ggf. aktives Wort + bisheriger Pfad.
- Pfeiltaste im Navigationsmodus: Cursor springt auf benachbarten Block/Zelle.
- Ziffer während Navigation: beginnt Wort-Tracing an der Cursor-Position (Wort wird gelb); jeder weitere Pfeildruck muss auf den nächsten Buchstaben des gewählten Wortes in einem orthogonal benachbarten Feld führen.
- 9. Buchstabe erreicht → Wort wird grün, Tracing endet.
- Falscher nächster Schritt → Tracing wird verworfen, zurück zur reinen Navigation.
