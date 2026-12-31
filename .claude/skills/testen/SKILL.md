---
name: testen
description: Phase 3 eines Schritts der Mod Casualty Scenario - misst im Spielmodus der Workbench gegen die Messliste, schreibt messung.md und legt zu Stopp 2 vor. Verwenden nach dem Bauen, bei "teste", "miss nach", "stimmt das", "funktioniert das im Spiel" und wenn ein gemessener Wert der Tabelle im Mod-Plan in Frage steht.
---

# Phase 3: Testen

Hier zählt eines: **Jede Zahl ist gemessen, und was nicht geprüft ist, steht als "nicht geprüft" da.**

1. **Aufbau:** Alle Fälle der Messliste stehen in einem Lauf nebeneinander in der Testwelt, weit genug auseinander, dass keiner den anderen weckt. So dauert der Lauf so lange wie der längste Fall, nicht wie die Summe.
   Immer dabei: eine **Kontrollfigur**, die ihre Verletzung ohne unsere Klassen hat. Weicht sie von der Rechnung ab, liegt es am Modell oder an den Einstellungen, nicht an der Mod.
2. **Einstellungen:** Die Testwelt lädt die Werte aus `plan/ace_einstellungen.txt`. Zu Beginn im Log ausgeben und vergleichen, sonst misst man ACE-Standard. Geladen werden sie über den Missionskopf `mod-test/Missions/EV_Messwelt.conf`, `EV_TestEinstellungen.c` liest sie im Spiel zurück: Im Log muss `EINSTELLUNGEN geprueft=71 falsch=0` stehen.
3. **Messen:** Der Messhelfer schreibt Zeilen mit `EV_MESS`, Spielzeit, Figur, Blut, Puls, Blutdruck, SpO2, Zustand. Lesen mit `ev log --suche=EV_MESS`. Lange Läufe als Hintergrundaufgabe. Zeiten nie kürzen,
   indem Werte hochgerechnet werden: Wer 15 Minuten Pause prüfen soll, misst 15 Minuten.
4. **Zufall** (Pneumothorax, Fristen): mehrere Figuren je Fall, Mittelwert und Spanne angeben.
5. **`messung.md`:** Datum, ACE-Version, Commit, Tabelle Fall / erwartet / gemessen / Abweichung / Urteil, dazu "nicht geprüft". Rohzeilen nach `.wz/`.
6. **Abweichung größer als erlaubt:** zuerst die Ursache finden (Kontrollfigur ansehen), dann den Mod-Plan ändern, dann den Code. Danach die betroffenen Fälle neu messen. Nie die erlaubte Abweichung nachträglich vergrößern.
7. `ev log`: keine neuen Fehlerzeilen. Eigene Workbench beenden.
8. **STOPP 2.** Gilt auch für kleine Korrekturen, dann nur mit den betroffenen Fällen. Dem Nutzer vorlegen: Tabelle, was abweicht, was nicht geprüft ist, was er selbst im Spiel ansehen sollte. Dann warten.

Nach dem Ja: Freigabe eintragen, Phase auf "4 Dokumentieren", Commit und Push, Skill `dokumentieren`.
Scheitert der Test, zurück auf "2 Bauen" und den Grund im Verlauf von `stand.md` festhalten.
