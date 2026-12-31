---
name: bauen
description: Phase 2 eines Schritts der Mod Casualty Scenario - schreibt den Enforce-Code nach freigegebenem plan.md in mod/ und mod-test/, lässt ihn gegenlesen und übersetzt ihn in der Workbench. Verwenden, sobald Stopp 1 freigegeben ist, und bei jeder Korrektur oder Änderung an vorhandenem Mod-Code ("behebe", "ändere", "baue").
---

# Phase 2: Bauen

**Voraussetzung:** In `stand.md` steht Stopp 1 als `**freigegeben**`. Fehlt das, zurück zu `planen`. Ausnahme: kleine Korrekturen an bereits getestetem Code.

1. **Reihenfolge:** das Unsicherste aus `plan.md` zuerst, in der kleinsten Form, die sich messen lässt. Nicht alles schreiben und dann das erste Mal übersetzen.
2. **Schreiben** nach `.claude/rules/enforce-skript.md`. Ist beim Schreiben eine Signatur unklar: nachschlagen, nicht raten.
   Mod nach `mod/`, Testwelt und Messhelfer nach `mod-test/`. Neue `addon.gproj`: Abhängigkeiten aus Abschnitt 9 des Mod-Plans (ACE **Dev**), Kennung einmal zufällig erzeugen und nie wieder ändern.
3. **Gegenlesen:** Agent `skript-pruefer` mit den geänderten Dateien und `plan.md`. Ihm nicht sagen, was du für richtig hältst. Befunde beheben oder begründet verwerfen.
4. **Übersetzen:** Skill `workbench`. `ev wb start` als Hintergrundaufgabe, danach `ev log`. Fertig ist erst: 0 Fehlerzeilen, und unsere Klassen sind geladen.
5. **Abweichung vom Plan:** `plan.md` nachführen. Ändert sie, was die Mod kann oder was der Nutzer freigegeben hat, neu vorlegen.

Abschluss: `stand.md` auf "Phase: 3 Testen", Commit, weiter mit Skill `testen`. "Übersetzt" ist nicht "geprüft", das auch so sagen.
