---
name: workbench
description: Arbeiten mit der Enfusion Workbench für Casualty Scenario - starten, beenden, Log lesen, Spielmodus, Hänger und Dialoge. Immer lesen, bevor die Workbench gestartet oder gesteuert wird, nach einem Hänger oder Skriptfehler und wenn der Nutzer nach der Bedienung fragt.
---

# Workbench

`ev` steht für `node werkzeug/ev.mjs`.

## Regeln
- Starten: `ev wb start` **als Hintergrundaufgabe**, rund eine Minute warten, nichts dahinter verketten (F115). Öffnet `mod-test/`, sonst `mod/`; `--mod` nur die Mod. Für den Nutzer: `--nutzer`, dann beendet sie niemand ohne Rückfrage.
- Beenden: `ev wb stop`. Nie nach Programmname. Ist sie für den Nutzer offen, erst fragen, dann mit `--ja`.
- Läuft eine fremde (Nutzer oder Schilder-Projekt): nicht daneben starten, fragen. Beide brauchen Port 5775.
- "Script Authorization Required" beantwortet nur der Nutzer.
- Skripte geändert: `ev wb start --neu`. Die Workbench lädt im Hintergrund nicht zuverlässig nach.

## Ablauf nach einer Änderung
`ev wb start --neu` -> `ev log` (0 Fehlerzeilen, Abhängigkeiten geladen) -> Nutzer öffnet die Testwelt und startet den Spielmodus -> messen -> Nutzer beendet ihn -> `ev wb stop`.
Nach jedem Teil das Ergebnis lesen, bevor der nächste kommt.

## Steuern
- Welt öffnen und Spielmodus starten oder beenden: macht der Nutzer. Ihm sagen, welche Welt, wie lange, und dass das Fenster offen bleiben soll. Danach `ev log`.
- `wb_play`, `wb_save` und die übrigen `wb_*` sind gesperrt. Dasselbe über die Net API (`netz()` in `werkzeug/pak.mjs`) oder über die EnfusionMCP-Helfer auszulösen, wäre ein Umweg um diese Sperre: nur, wenn der Nutzer es ausdrücklich erlaubt.
- Welten, Ebenen und Einstellungen als Textdateien schreiben, dann `ev wb start --neu`.

## Wenn etwas hängt
1. `ev log`. 2. `wissen/fehlerkatalog.md`, Abschnitt A. 3. Fenster ansehen (computer-use: `app_list_windows`, `app_screenshot`). 4. Eigene Instanz neu starten.

## Für den Nutzer am Bildschirm
Esc beendet den Spielmodus, F10 öffnet das Pausemenü. Hochladen: `Workbench > Publish Project`.
