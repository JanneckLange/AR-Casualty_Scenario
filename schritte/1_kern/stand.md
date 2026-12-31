# Schritt 1: Kern messen

Phase: 3 Testen
Nächster Schritt: Probe im Spielmodus, rund 6 min. Der Nutzer startet sie, danach `ev log --suche=EV_MESS`

- Stopp 1 Plan des Schritts: **freigegeben** 31.12.2026 (auf die Frage nach der Freigabe zum Bauen: "workbench ist frei. rechte sind angepasst")
- Stopp 2 Test: offen

**Inhalt:** Setzen, Pause, Verlangsamung nur per Skript, ohne Menü (Mod-Plan, Abschnitte 9 bis 11).
**Fertig, wenn:** drei NPC mit Oberschenkel schwer und Blut 75 %: normal tot nach rund 1 min, x10 nach rund 9 bis 10 min, pausiert nach 15 min unverändert und danach wie normal.

## Hinweise

- Die Testwelt bekommt die Werte aus `plan/ace_einstellungen.txt` über einen eigenen Missionskopf (`plan.md`, Abschnitt 4).
- Pausendauer des Messlaufs: `m_fPauseS` in `mod-test/Worlds/EV/EV_Messwelt_Layers/default.layer`, 120 für die Probe, 900 für die Messung. Danach `ev wb start --neu`.
- Den Spielmodus startet und beendet der Nutzer. `wb_play` ist gesperrt, und Helfer über die Net API wären derselbe Eingriff auf einem Umweg. `mod-test/` kommt deshalb ohne sie aus: Welt als Textdatei, die Messung beginnt mit dem Spielmodus von selbst.
- Mitmessen: Erholung der Resilienz in der Pause, und ob die Schadenseffekte auch auf Clients rechnen (Mod-Plan, Abschnitt 15).
- Stimmt die Messung nicht mit der Rechnung überein, zuerst den Mod-Plan ändern.

## Verlauf

- 31.12.2026: angelegt, nichts gebaut.
- 31.12.2026: `plan.md` geschrieben, alle Klassen in den Skripten belegt. Mod-Plan dabei berichtigt: Pause über `SetActive`, Reihenfolge beim Setzen, wach halten, SpO2-Schwellen der Missionen.
- 31.12.2026: gebaut, gegengelesen, in der Workbench ohne neue Fehlerzeile übersetzt. ACE Dev, `mod/` und `mod-test/` laden zusammen. Im Spiel noch nichts gelaufen.
