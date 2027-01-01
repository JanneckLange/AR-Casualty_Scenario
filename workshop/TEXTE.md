# Texte für den Workshop

Quelle für `ev release workshop`. Grenzen: Name 30 Zeichen, Summary 200, Description 5000. Bilder (höchstens 2 MB) liegen in diesem Ordner.
Ist Summary oder Description neu, lädt der Nutzer im Dialog hoch: Die Befehlszeile kann beides nicht ändern.

| Feld | Wert |
|---|---|
| Project Name | Casualty Scenario |
| Version | 0.9.0 |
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

Test version: measured in the Workbench with one player. Multiplayer, dedicated servers, and saving and loading have not been tested yet.

Documentation: https://jannecklange.github.io/AR-Casualty_Scenario/
License: GPL-2.0

Deutsch: Verletzte verschiedener Klassen für ACE Medical. Ihr Zustand bleibt stehen, bis die Truppe eintrifft: Er läuft weiter, sobald ein Spieler nahe kommt, sie behandelt oder sie Schaden nehmen. Die Mod legt nur Verletzungen fest, den Rest rechnet ACE. Game Master setzen sie in "Eigenschaften bearbeiten", mit zwölf fertigen Fällen oder eigenen Verletzungen. Beim Überfahren einer Figur zeigt ein medizinischer Überblick Wunden, Werte und Behandlungen. Missionsbauer setzen Marker für einzelne Verletzte oder eine ganze Massenlage mit einstellbarer Verteilung, auch ohne Game Master. Auch Aktionen im Scenario Framework und Skripte können Verletzte setzen. Nötig ist ACE Dev (Core, Medical Core, Circulation, Breathing), nicht die Release-Ausgabe. Testversion: gemessen in der Workbench mit einem Spieler. Mehrspieler, eigene Server sowie Speichern und Laden sind noch nicht geprüft.
```

## Changelog 0.9.0

```text
First test version.

- Game Master: wounds, breathing, consciousness, pain, freeze and slow deterioration in "Edit properties", twelve ready-made cases, and a mix spread across all selected NPCs
- Game Master: medical overview when hovering over a character
- Mission makers: markers for a single casualty and for a mass casualty scene, two Scenario Framework actions
- Scripts: set, freeze, wake and create casualties
- In-game texts in English and German

Not tested yet: multiplayer, dedicated servers, saving and loading.
```

## Bilder

| Datei | zeigt |
|---|---|
| `game-master-ueberblick.png` | medizinischer Überblick beim Überfahren einer Figur |
| `game-master-verwundung.png` | Reiter Verwundung |
| `game-master-wunden.png` | Reiter Wunden |
| `game-master-zustand.png` | Reiter Zustand |
