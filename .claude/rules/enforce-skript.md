---
paths:
  - "**/*.c"
---
# Regeln für Enforce-Skripte

**Sprache**
- Kein Operator `?:` (F14). `%` nur mit Ganzzahlen und in eigener `int`-Variable (V04). Klassen und Signaturen vor dem Gebrauch nachschlagen (`ace-leser`, `ev suche`, `api_search`), nicht raten.
- Kein `System.MakeScreenshot` (öffnet den Freigabe-Dialog, F15).
- Eigene Klassen, Dateien und Felder in fremden Klassen heißen `EV_...` beziehungsweise `m_EV_...`. Bezeichner und Kommentare deutsch.

**Eingriff in ACE und Spiel**
- Nur `modded class`, keine geänderten Figuren-Prefabs. In jeder überschriebenen Methode `super` aufrufen, außer der Mod-Plan verlangt ausdrücklich das Auslassen (Pause).
- Ohne Eintrag an der Figur ist der Zeitfaktor 1 und der ACE-Code läuft unverändert: Diese Abfrage steht als Erstes.
- Zustand nur auf dem Server setzen. Was Clients brauchen, über `RplProp`; Anfragen vom Client prüft der Server auf Game-Master-Rechte.
- `Unregister`/`Register` an den ACE-Systemen nie benutzen: Das legt den Zustand neu an.
- Schalter der Mission nur für die Dauer eines `super`-Aufrufs umstellen und sofort zurücksetzen.

**Zonen**
- Namen aus Abschnitt 10 des Mod-Plans (`LThigh`, nicht `LeftLeg`). Schlagadern über den Zonennamen suchen, nie über die Klasse: Hitzones ist nicht zwingend.
- Körperzonen nie auf 0 setzen, sonst stirbt der NPC. Ausnahme ist die Resilienz: 0 heißt dort bewusstlos (Abschnitt 10). Jede Zone auf `null` prüfen.

**Ablage**
- `mod/Scripts/Game/EV/` nach Abschnitt 9 des Mod-Plans. Test- und Messhelfer nur in `mod-test/`, Workbench-Helfer dort unter `Scripts/WorkbenchGame/`.
- Messzeilen beginnen mit `EV_MESS`, damit `ev log --suche=EV_MESS` sie findet. In `mod/` bleiben keine Messzeilen.
- Nach einer Änderung die eigene Workbench neu starten (F46), dann `ev log`.
