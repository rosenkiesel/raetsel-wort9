# raetsel-wort9

Wort-Rätsel mit 9-Buchstaben-Wörtern auf einem 3x3-Raster.

## Spielidee

Ein Wort mit 9 Buchstaben wird so in ein 3x3-Raster eingetragen, dass
aufeinanderfolgende Buchstaben in **benachbarten Feldern** stehen
(**4er-Nachbarschaft**: nur orthogonal, keine Diagonalen).

Eine Rätsel-Session stellt **8 zufällig gewählte Wörter** und die
**8 Blöcke**, in denen die Wörter liegen. Der Nutzer muss herausfinden,
welches Wort in welchem Block ist und wie es dort hinein gelegt wurde.

## Daten

- `german-sorted.txt` – deutsche 9-Buchstaben-Wörter (mit Umlauten)
- `english-gb-sorted.txt` – englische (britische) 9-Buchstaben-Wörter

## Steuerung (Konsolen-App, Linux, Pfeiltasten)

- Die 8 3x3-Blöcke sind in einem größeren 3x3-Metablock angeordnet,
  das Feld **oben Mitte** bleibt frei.
- **Pfeiltasten** bewegen den Cursor über das Metablock.
- Im Grid werden alle Buchstaben **groß** dargestellt (on the fly beim Rendern).
- Der Cursor kann auch durch den freien Block (oben Mitte) laufen.
- **Ziffer 1–8** wählt jederzeit ein Wort, dessen Anfang man gefunden glaubt;
  ein ggf. laufendes anderes Wort wird dadurch abgebrochen.
  Vom aktiven Wort werden nur die **bereits abgelaufenen Buchstaben gelb** dargestellt.
- Danach wird das Wort mit den **Pfeiltasten abgelaufen**; jeder Schritt
  muss auf einen orthogonal benachbarten Buchstaben führen.
- Erreicht man den **9. Buchstaben**, wechselt das Wort von **gelb zu grün**.
- Ein **Fehltritt** (kein benachbarter nächster Buchstabe) verwirft die
  Auswahl und man landet wieder in der reinen Navigation ohne selektiertes Wort.

## Umsetzung

Zuerst als **C**-Konsolen-App (Linux), später ggf. weitere Frontends.

### Build & Start

```sh
make            # baut tools/gen_paths, src/02_paths.h und das Binary wort9
./wort9                     # mit german-sorted.txt
./wort9 english-gb-sorted.txt
```

Modul-Aufteilung siehe `ARCHITECTURE.md`.

### Web-Version (statisches HTML + clientseitiges JS)

```sh
make webdata    # generiert web/words.js und web/paths.js
# dann web/index.html über einen beliebigen statischen Server öffnen, z. B.:
python3 -m http.server 8000    # → http://localhost:8000/web/
```

Gleiche Regeln wie die Konsolen-App: Pfeiltasten **oder Mausklick/Tap** – im Navigationsmodus
springt der Klick beliebig, während eines aktiven Wortes nur auf Nachbarfelder (vergrößerte
Klickfläche); Wort-Start per Ziffer 1–8 **oder Klick auf den Listeneintrag**. Nur 4er-Nachbarschaft,
Großanzeige im Grid, grau/gelb/grün (nur abgelaufene Buchstaben gelb).
Sprachwahl de/en oben rechts, `q` startet ein neues Spiel.
