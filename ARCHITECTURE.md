# ARCHITECTURE

Konsolen-App in C (Linux). Aufteilung in kleine Module, jeweils ein `.c` mit
zugehörigem `.h`. Datenfluss: `words` lädt die Liste → `puzzle` wählt 8 Wörter
und generiert je eine gültige Platzierung in einem 3x3-Block → `session`
steuert den Ablauf → `input` liest die Tastatur → `render` zeichnet.

## Dateien und Verantwortung

| Datei | Verantwortung |
|---|---|
| `src/08_main.c` | Einstiegspunkt: Session initialisieren, Hauptschleife (Eingabe → State-Update → Rendern), sauberes Beenden |
| `src/00_custom_error.h` | `MY_ASSERT(cnd, msg)`: bei Verletzung `fprintf` von Datei, Zeilennummer, msg und `#cnd` auf stderr, dann `exit(EXIT_FAILURE)` |
| `src/01_words.c/.h` | Kapselt Wortdaten und UTF-8-Wissen: lädt die Liste in das interne `static words_data[1024][9][5]` (Implementation detail), filtert auf 9 Buchstaben (per `MY_ASSERT`); Zugriff nur über Funktionen (`words_load`, `words_count`, `words_char`, `words_pick`, `words_cmp`, `words_char_same`); normalisiert beim Laden auf Großbuchstaben (UTF-8, inkl. ä→Ä, ö→Ö, ü→Ü, ß→ẞ) |
| `src/03_grid.c/.h` | Ein 3x3-Block an Position (baseRow, baseCol) mit `wordIdx` + `chosenPath` (Index in `PATHS`); Buchstaben werden virtuell über `words_char`/`PATHS` aufgelöst (`grid_char_at`, `grid_char_matches`), 4er-Nachbarschaft via `grid_cells_adjacent` |
| `src/04_puzzle.c/.h` | Eine Rätsel-Session zusammenstellen: 8 zufällige Wörter, alphabetisch sortiert (die Nummern 1–8 der Liste); die Zuordnung Wort ↔ Block ist zufällig gemischt – Teil des Rätsels. 8 Blöcke im 3x3-Metablock (oben Mitte frei), Lösungszustand (grau/gelb/grün) |
| `src/05_session.c/.h` | Zustandsautomat der Interaktion: reine Navigation (Cursor mit Pfeiltasten) ↔ aktives Wort (Ziffer 1–8 gewählt, Pfad wird abgelaufen); Fehltritt verwirft die Auswahl; 9. Buchstabe markiert das Wort als gelöst |
| `src/06_input.c/.h` | Tastatur im Raw-Modus (termios): Pfeiltasten (Escape-Sequenzen) und Ziffern 1–8 als abstrakte Key-Events |
| `src/07_render.c/.h` | Zeichnen des Metablocks auf der Konsole: 8 Blöcke mit je 3x3 Feldern, Cursor, aktiver Pfad, Wortfarben (grau = ungelöst, gelb = aktives Wort, grün = gelöst), Wortliste am Rand |
| `Makefile` | Build (`cc -std=c11 -Wall -Wextra`), ausführbares Binary `wort9`, Generierung von `src/02_paths.h` |

## Generierte Daten und Tools

| Datei | Verantwortung |
|---|---|
| `tools/gen_paths.c` | Hilfsprogramm: erzeugt per DFS alle gültigen Faltungen eines 3x3-Blocks (Pfade über alle 9 Felder, nur 4er-Nachbarschaft) – 40 gerichtete Pfade (20 bis auf Umkehrung) |
| `src/02_paths.h` | generierter Header (`make`), nicht von Hand editieren. Enthält `PATH_COUNT` (40), `PATHS[PATH_COUNT][9]` (`PATHS[i][k]` = Zellindex `row*3+col` des k-ten Buchstabens) und `PATHS_INV[PATH_COUNT][9]` (invers: `PATHS_INV[i][cell]` = Position der Zelle im Pfad, O(1)-Lookup). Die Pfade sind in Äquivalenzklassen gruppiert (Drehungen, Spiegelungen, `backwards`): der lexikographisch kleinste Vertreter ist das „original #k", abgeleitete tragen einen Kommentar mit Original-Nummer und Variation. `grid.c` wählt daraus zufällig eine Platzierung |

## Spielzustand (Kurzfassung)

- `session` hält: Metablock mit 8 `grid`s, die 8 Wörter, gelöste Maske, Cursor-Position, ggf. aktives Wort + bisheriger Pfad.
- Pfeiltaste im Navigationsmodus: Cursor springt auf benachbarten Block/Zelle.
- Ziffer während Navigation: beginnt Wort-Tracing an der Cursor-Position (Wort wird gelb); jeder weitere Pfeildruck muss auf den nächsten Buchstaben des gewählten Wortes in einem orthogonal benachbarten Feld führen.
- 9. Buchstabe erreicht → Wort wird grün, Tracing endet.
- Falscher nächster Schritt → Tracing wird verworfen, zurück zur reinen Navigation.
