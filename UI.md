# Bedienkonzept (UI-State-Machine)

Konsistent für alle Oberflächen: **Konsole** (Tastatur), **Web/Desktop** (Maus+Tasten),
**Tablet** (Tap). Es gibt **eine** State-Machine – keys, mouse und taps werden immer
alle akzeptiert. Die Geräte unterscheiden sich nur darin, welche Ereignisse ihre
Input-Schicht tatsächlich produziert (Konsole: nur Keys; Desktop-Browser: evtl.
nie Taps; Tablet: Taps statt Maus). Jedes Subset ist mächtig genug, um ein Rätsel
komplett zu spielen.

## 1. Zustände

| Zustand | Bedeutung | Intern |
|---|---|---|
| `NAVIGATING` | Reine Navigation, kein Wort gewählt | `active == -1` |
| `ARMED` | Wort gewählt, aber noch kein Startfeld gematcht | `active >= 0`, `trace` leer |
| `SOLVING` | Trace läuft, mindestens 1 Buchstabe gematcht | `active >= 0`, `trace` nicht leer |
| `WON` | Alle 8 Wörter gelöst | `done == true` |

Farben: grau = ungelöst, gelb = gewähltes/aktives Wort (in ARMED Liste gelb, in
SOLVING nur die abgelaufenen Buchstaben im Grid), grün = gelöst.

## 2. Ereignisse (kanonisch)

| Ereignis | Bedeutung |
|---|---|
| `ARROW(dir)` | Pfeiltaste / Swipe |
| `DIGIT(n)` | Zifferntaste 1–8 |
| `CLICK_CELL(cell)` | Mausklick / Tap auf ein Feld |
| `HOVER(cell)` | Maus darüber (nur Maus) |
| `CLICK_WORD(n)` | Klick / Tap auf Listeneintrag (Ziffer + Wort) |
| `QUIT` | `q` / Beenden |

## 3. Alle Übergänge pro Zustand (kanonisch)

| Von | Ereignis | Bedingung | Nach | Wirkung |
|---|---|---|---|---|
| NAVIGATING | `ARROW` | – | NAVIGATING | Cursor bewegt (auch durch freien Block) |
| NAVIGATING | `HOVER(c)` | – | NAVIGATING | Cursor = c |
| NAVIGATING | `CLICK_CELL(c)` | – | NAVIGATING | Cursor springt nach c (beliebig) |
| NAVIGATING | `DIGIT(n)` / `CLICK_WORD(n)` | Buchstabe an Cursor passt zu Wort n | SOLVING | Wort n aktiv, Startfeld = Cursor, trace=[Cursor] |
| NAVIGATING | `DIGIT(n)` / `CLICK_WORD(n)` | Buchstabe an Cursor passt nicht | ARMED | Wort n aktiv (gelb), trace leer |
| ARMED | `CLICK_CELL(c)` | Buchstabe in c passt zu Wortanfang | SOLVING | Startfeld = c, trace=[c] |
| ARMED | `CLICK_CELL(c)` | passt nicht | ARMED | nichts |
| ARMED | `ARROW` | – | NAVIGATING | Wort wird deaktiviert |
| ARMED | `CLICK_WORD(m)` / `DIGIT(m)` | m ≠ n | ARMED | Wortwechsel zu m |
| ARMED | `CLICK_WORD(n)` (gleiches Wort) | – | NAVIGATING | Abwahl/Toggle aus |
| SOLVING | `ARROW` / `CLICK_CELL` (Nachbar) | nächster Buchstabe passt, Feld unbesucht | SOLVING | trace wächst; bei 9 Buchstaben: grün → WON (alle gelöst) sonst NAVIGATING |
| SOLVING | `ARROW` / `CLICK_CELL` | **Fehltritt** (Block verlassen, falscher Buchstabe, Feld schon im trace) | NAVIGATING | Wort wird deaktiviert (alle Geräte) |
| SOLVING | `ARROW` / `CLICK_CELL` (kein Nachbar) | – | SOLVING | ignoriert |
| SOLVING | `DIGIT(m)` / `CLICK_WORD(m)` | – | ARMED(m) | Wortwechsel |
| WON | jedes Eingabeereignis außer `QUIT` | – | NAVIGATING | neues Rätsel |
| * | `QUIT` (`q`) | – | Sprachauswahl | danach neues Spiel in gewählter Sprache (Web/Tablet); Konsole: beendet |

## 4. Kanonisches State-Diagramm

```mermaid
stateDiagram-v2
    [*] --> NAVIGATING
    NAVIGATING --> NAVIGATING : ARROW / HOVER / CLICK_CELL
    NAVIGATING --> SOLVING : DIGIT(n)/CLICK_WORD(n), Cursor-Buchstabe passt
    NAVIGATING --> ARMED : DIGIT(n)/CLICK_WORD(n), passt nicht
    ARMED --> SOLVING : CLICK_CELL (Buchstabe passt)
    ARMED --> NAVIGATING : ARROW oder CLICK_WORD(gleiches Wort)
    ARMED --> ARMED : DIGIT(m)/CLICK_WORD(m), m≠n
    SOLVING --> SOLVING : ARROW/CLICK_CELL Nachbar, Buchstabe passt
    SOLVING --> NAVIGATING : Fehltritt (Block verlassen, falscher Buchstabe, Feld schon im trace) / 9. Buchstabe (nicht alle gelöst)
    SOLVING --> WON : 9. Buchstabe, alle 8 gelöst
    WON --> NAVIGATING : nächste Eingabe = neues Rätsel
```

## 5. Pro Gerät: Subset + State-Diagramm

### 5.1 Konsole (nur Tastatur)

Ereignisse: `ARROW`, `DIGIT(n)`, `QUIT`. Kein `ARMED` (Fehltritt deaktiviert das Wort).

```mermaid
stateDiagram-v2
    [*] --> NAVIGATING
    NAVIGATING --> NAVIGATING : ARROW
    NAVIGATING --> SOLVING : DIGIT(n) am passenden Cursor-Buchstaben
    SOLVING --> SOLVING : ARROW, nächster Buchstabe passt
    SOLVING --> NAVIGATING : Fehltritt oder 9. Buchstabe (nicht alle gelöst)
    SOLVING --> WON : alle 8 gelöst
    WON --> NAVIGATING : nächste Taste = neues Rätsel
```

### 5.2 Web/Desktop und 5.3 Tablet – gleiches Diagramm wie Abschnitt 4

Die Machine ist überall dieselbe (Abschnitt 4). Nur die produzierten Ereignisse
unterscheiden sich:

- **Web/Desktop:** typischerweise `ARROW`, `DIGIT`, `CLICK_CELL`, `HOVER`, `CLICK_WORD`, `QUIT`
  (Taps kommen evtl. nie vor – schadet nichts, die Machine nimmt sie an).
- **Tablet:** typischerweise `CLICK_CELL` (= Tap), `CLICK_WORD`, `QUIT`, evtl. `ARROW` (Swipe).
  `HOVER` kommt nicht vor.

### 5.4 Konsole – Tastatur-Subset

Nur `ARROW`, `DIGIT(n)`, `QUIT` werden produziert; kein `ARMED` praktisch erreichbar
(DIGIT geht direkt nach SOLVING).

Ereignisse: `CLICK_CELL`, `CLICK_WORD`, `QUIT` (optional `ARROW` bei Swipe/externer Tastatur).
`HOVER` entfällt. Damit `ARMED` wieder verlassen werden kann: erneutes Tippen auf
das aktive Wort (`CLICK_WORD(n)` mit gleichem n) = Abwahl → NAVIGATING.

```mermaid
stateDiagram-v2
    [*] --> NAVIGATING
    NAVIGATING --> NAVIGATING : CLICK_CELL (Cursor springt)
    NAVIGATING --> ARMED : CLICK_WORD(n)
    ARMED --> SOLVING : CLICK_CELL am passenden Startfeld
    ARMED --> NAVIGATING : CLICK_WORD(n) erneut (Abwahl)
    SOLVING --> SOLVING : CLICK_CELL auf Nachbarfeld, Buchstabe passt
    SOLVING --> NAVIGATING : Fehltritt oder 9. Buchstabe (nicht alle gelöst)
    SOLVING --> WON : alle 8 gelöst
    WON --> NAVIGATING : Tippen = neues Rätsel
```

## 6. Typische Bedienfolgen pro Gerät

Ablauf jeweils: neues Rätsel → navigieren → falscher Lösungsversuch → navigieren →
korrekter Lösungsversuch → gewonnen → Folgespiel.

### 6.1 Konsole

1. `./wort9` startet → NAVIGATING (neues Rätsel)
2. `ARROW` ×k → NAVIGATING (Cursor zum vermeintlichen Anfang bewegen)
3. `DIGIT(3)` → SOLVING; `ARROW`, `ARROW` → falscher Buchstabe → NAVIGATING (Wort 3 deaktiviert)
4. `ARROW` ×k → NAVIGATING (neu positionieren)
5. `DIGIT(3)` → SOLVING; 8× `ARROW` entlang des richtigen Pfads → Wort 3 grün → NAVIGATING (bzw. WON wenn das letzte)
6. WON: eine beliebige Taste → NAVIGATING (Folgespiel)

### 6.2 Web (Maus)

1. Seite laden → NAVIGATING (neues Rätsel)
2. Maus über Felder bewegen (`HOVER`) → NAVIGATING; oder Klick (`CLICK_CELL`) zum Springen
3. Klick auf Wort 3 in der Liste → ARMED (gelb); Klick auf falsches Startfeld → ARMED bleibt; Pfeiltaste → NAVIGATING (Abbruch) – oder: Klick auf richtiges Startfeld → SOLVING
4. Falscher Klick auf Nachbarfeld → NAVIGATING (Wort 3 deaktiviert)
5. Klick auf Wort 3 → ARMED; Klick auf korrektes Startfeld → SOLVING; Nachbarklicks entlang des Pfads; 9. Buchstabe → grün → NAVIGATING / WON
6. WON: Klick/Taste → NAVIGATING (Folgespiel); `q` bzw. „q: Sprache“ → Sprachauswahl → neues Spiel

### 6.3 Tablet (Tap)

1. Seite öffnen → NAVIGATING (neues Rätsel)
2. Tippen auf Felder → NAVIGATING (Cursor springt)
3. Tippen auf Wort 3 in der Liste → ARMED (gelb)
4. Tippen auf falsches Startfeld → ARMED bleibt; Tippen auf Wort 3 erneut → NAVIGATING (Abwahl)
5. Tippen auf Wort 3 → ARMED; Tippen auf richtiges Startfeld → SOLVING; Tippen auf die Nachbarfelder des Pfads; Fehltritt → NAVIGATING; 9. Buchstabe → grün → NAVIGATING / WON
6. WON: Tippen → NAVIGATING (Folgespiel); „q: Sprache“ → Sprachauswahl → neues Spiel
