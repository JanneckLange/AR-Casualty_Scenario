# Schritt 1: Kern messen

Phase: 1 Planen
Nächster Schritt: Freigabe Stopp 1 durch den Nutzer (`plan.md` liegt vor), danach Skill `bauen`

- Stopp 1 Plan des Schritts: offen
- Stopp 2 Test: offen

**Inhalt:** Setzen, Pause, Verlangsamung nur per Skript, ohne Menü (Mod-Plan, Abschnitte 9 bis 11).
**Fertig, wenn:** drei NPC mit Oberschenkel schwer und Blut 75 %: normal tot nach rund 1 min, x10 nach rund 9 bis 10 min, pausiert nach 15 min unverändert und danach wie normal.

## Hinweise

- Die Testwelt bekommt die Werte aus `plan/ace_einstellungen.txt` über einen eigenen Missionskopf (`plan.md`, Abschnitt 4).
- Als Erstes beim Bauen, sonst steht alles andere: Lädt die Workbench `mod/`, `mod-test/` und ACE Dev zusammen? `ev wb start` gibt die Ordner mit `-addonsDir` an, das ist noch nie gelaufen (V01).
- Den Spielmodus startet und beendet der Nutzer. `wb_play` ist gesperrt, und Helfer über die Net API wären derselbe Eingriff auf einem Umweg. `mod-test/` kommt deshalb ohne sie aus: Welt als Textdatei, die Messung beginnt mit dem Spielmodus von selbst.
- Mitmessen: Erholung der Resilienz in der Pause, und ob die Schadenseffekte auch auf Clients rechnen (Mod-Plan, Abschnitt 15).
- Stimmt die Messung nicht mit der Rechnung überein, zuerst den Mod-Plan ändern.

## Verlauf

- 31.12.2026: angelegt, nichts gebaut.
- 31.12.2026: `plan.md` geschrieben, alle Klassen in den Skripten belegt. Mod-Plan dabei berichtigt: Pause über `SetActive`, Reihenfolge beim Setzen, wach halten, SpO2-Schwellen der Missionen.
