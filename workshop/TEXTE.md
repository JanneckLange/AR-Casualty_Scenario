# Texte für den Workshop

Quelle für `ev release workshop`. Grenzen: Name 30 Zeichen, Summary 200, Description 5000. Bilder (höchstens 2 MB) liegen in diesem Ordner.
Ist Summary oder Description neu, lädt der Nutzer im Dialog hoch: Die Befehlszeile kann beides nicht ändern.

| Feld | Wert |
|---|---|
| Project Name | Casualty Scenario |
| Version | 0.9.1 |
| License | GPL-2.0, im Dialog als eigene Lizenz (`mod/license.txt`). APL-SA verträgt sich nicht mit der GPL von ACE |
| Category | SYSTEMS, wie ACE Medical |
| Tags | ACE MEDICAL MEDIC MASCAL TRIAGE CASUALTY GAMEMASTER TRAINING |

## Summary

```text
Prepare casualties for mass casualty training with ACE Medical. Their condition is held until the responders arrive.
```

## Description

```text
Casualty Scenario prepares casualties of different triage categories for ACE Medical. Their condition is held until the responders arrive: it continues when a player comes close, treats them or when they take damage.

The mod only sets injuries. ACE calculates the rest. Apart from those placed as dead, no casualty has a scripted outcome.

Game Masters set casualties in "Edit properties": twelve ready-made cases or your own wounds, breathing problems, unconsciousness and pain, for one character or several at once. Hovering over a character shows a medical overview with wounds, vital signs and treatments. Mission makers place markers for single casualties or a whole mass casualty scene with an adjustable mix, no Game Master needed. Scenario Framework actions and scripts can set casualties too. In-game interface in English and German, field descriptions in the Workbench are German only.

Requires ACE Dev (Core, Medical Core, Circulation, Breathing).

Test version: measured in the Workbench, the main features also on a dedicated server with one player. Several players at once have not been tested yet. Do not load a save game with waiting casualties in it: the freeze is lost, nobody bleeds any more, and awake casualties created by markers get up.

Documentation: https://jannecklange.github.io/AR-Casualty_Scenario/
License: GPL-2.0

Deutsch: Verletzte verschiedener Klassen für ACE Medical. Ihr Zustand bleibt stehen, bis die Truppe eintrifft: Er läuft weiter, sobald ein Spieler nahe kommt, sie behandelt oder sie Schaden nehmen. Die Mod legt nur Verletzungen fest, den Rest rechnet ACE. Game Master setzen sie in "Eigenschaften bearbeiten", mit zwölf fertigen Fällen oder eigenen Verletzungen. Beim Überfahren einer Figur zeigt ein medizinischer Überblick Wunden, Werte und Behandlungen. Missionsbauer setzen Marker für einzelne Verletzte oder eine ganze Massenlage mit einstellbarer Verteilung, auch ohne Game Master. Auch Aktionen im Scenario Framework und Skripte können Verletzte setzen. Nötig ist ACE Dev (Core, Medical Core, Circulation, Breathing), nicht die Release-Ausgabe. Testversion: gemessen in der Workbench, die wichtigsten Abläufe auch auf einem eigenen Server mit einem Spieler. Mehrere Spieler zugleich sind noch nicht geprüft. Lade keinen Spielstand, in dem Verwundete warten: Die Pause geht verloren, niemand blutet mehr, und wache Verwundete aus Markern stehen auf.
```

## Changelog 0.9.1

```text
Fixes for dedicated servers. Still a test version.

- Fixed: on a dedicated server, applying a tourniquet did not end the freeze
- Fixed: on a dedicated server, a casualty stayed on their feet after the Game Master had controlled and released them. They lie down again now
- Removing a tourniquet ends the freeze, too. On dedicated servers the game does not let players remove one from a living character, scripts can

Measured on a dedicated server with one player, and without ACE Medical Hitzones.
Not tested yet: several players at once.
```

## Bilder

| Datei | zeigt |
|---|---|
| `game-master-ueberblick.png` | medizinischer Überblick beim Überfahren einer Figur |
| `game-master-verwundung.png` | Reiter Verwundung |
| `game-master-wunden.png` | Reiter Wunden |
| `game-master-zustand.png` | Reiter Zustand |
