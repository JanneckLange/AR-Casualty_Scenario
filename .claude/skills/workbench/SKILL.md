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
`ev wb start --neu` -> `ev log` (0 Fehlerzeilen, Abhängigkeiten geladen) -> Testwelt -> Spielmodus -> messen -> Spielmodus aus -> `ev wb stop`.
Nach jedem Teil das Ergebnis lesen, bevor der nächste kommt.

## Steuern
`netz(funktion, daten)` in `werkzeug/pak.mjs` ruft Helfer in der laufenden Workbench auf. Sie müssen als Skripte in `mod-test/Scripts/WorkbenchGame/` liegen; das entsteht in Schritt 1, ein eigener `ev`-Befehl dafür auch. Vorlagen (nur lesen):
`C:/Users/lange/Documents/Claude_Blender/NDS_Schilder/dev/Scripts/WorkbenchGame/` und die Befehle in `.../NDS_Schilder/wb.sh`. Was sich bewährt, hier eintragen.

## Wenn etwas hängt
1. `ev log`. 2. `wissen/fehlerkatalog.md`, Abschnitt A. 3. Fenster ansehen (computer-use: `app_list_windows`, `app_screenshot`). 4. Eigene Instanz neu starten.

## Für den Nutzer am Bildschirm
Esc beendet den Spielmodus, F10 öffnet das Pausemenü. Hochladen: `Workbench > Publish Project`.
