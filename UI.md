# Bedienkonzept (UI)

Drei Modi. Intern abgebildet durch `active` (gewähltes Wort, -1 = keines) und
`trace` (bereits gematchte Felder):

| Modus | Zustand |
|---|---|
| **navigating** | `active == -1` |
| **armed for solving** | `active >= 0`, `trace` leer |
| **solving** | `active >= 0`, `trace` nicht leer |

Farben: grau = ungelöst, gelb = aktives/gewähltes Wort (im armed-Modus das ganze
Wort in der Liste gelb, im solving nur die bereits abgelaufenen Buchstaben im
Grid), grün = gelöst.

## 1. navigating

- **Pfeiltasten**: Cursor bewegt sich (auch durch den freien Block oben Mitte).
- **Mouseover**: Cursor folgt der Maus (Web).
- **Ziffer 1–8**: Wählt Wort → geht direkt in **solving** mit der aktuellen
  Cursor-Position als Startfeld (Trace startet, wenn der Buchstabe dort zum
  Wortanfang passt).
- **Klick auf Wort in der Liste** (Ziffer + Wort): Wählt Wort → **armed for solving**.
- **Klick auf Feld**: springt beliebig (Web).

## 2. armed for solving

- Das gewählte Wort ist schon **gelb** (Liste und ggf. erster Buchstabe am Cursor).
- **Alle Felder klickbar** (Web): der nächste Klick geht in **solving** mit der
  geklickten Position als Startfeld.
- **Pfeiltaste**: geht zurück in **navigating** (Wort wird deaktiviert).
- **Ziffer/Klick auf anderes Wort**: wechselt das gewählte Wort (altes deaktiviert).

## 3. solving

- **Pfeiltasten** und **vergrößerte Klickfelder auf den 4-Nachbarn** des Cursor:
  Trace wird erweitert (nur 4er-Nachbarschaft, nächster Buchstabe muss passen,
  Feld darf nicht schon im Trace sein).
- **9. Buchstabe erreicht**: Wort wird **grün**, Modus zurück zu **navigating**.
- **Fehltritt**: Trace wird zurückgesetzt (zurück zu „kein Buchstabe gematcht"),
  das Wort bleibt aber **aktiviert** → Modus **armed for solving** (nur Web-Verhalten;
  in der C-Konsole deaktiviert der Fehltritt das Wort komplett → navigating).
- **Ziffer/Klick auf anderes Wort**: wechselt das Wort (neues armed/solving).

## Übergänge (Web)

```
navigating --Ziffer--> solving (Start = Cursor)
navigating --Klick auf Wort--> armed
armed      --Klick auf Feld--> solving (Start = geklicktes Feld)
armed      --Pfeiltaste--> navigating
solving    --9. Buchstabe--> navigating (grün)
solving    --Fehltritt--> armed (Wort bleibt aktiv)
navigating --Klick auf Feld--> navigating (Cursor springt)
```

## C-Konsole (nur Tastatur)

Kein armed-Modus, kein Mouseover: Pfeiltasten navigieren, Ziffer 1–8 startet
sofort solving am Cursor (bei passendem Anfangsbuchstaben), Fehltritt →
navigating (Wort deaktiviert), `q` beendet.
