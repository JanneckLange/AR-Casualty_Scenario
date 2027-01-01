# Schritt 4: Mission

Phase: 3 Testen
Nächster Schritt: Skill `testen`, Probe in der Welt `EV_Messwelt4`

- Stopp 1 Plan des Schritts: **freigegeben** 01.01.2027 (Nutzer: "Ja, freigegeben", für Plan und Entwurf)
- Stopp 2 Test: offen

**Inhalt:** Marker, Szenario-Aktionen, Beispielwelt mit 25 Verletzten (Mod-Plan, Abschnitte 8 und 13).
**Fertig, wenn:** Welt läuft ohne Game Master, Eingriff geht.

## Hinweise

- **Verteilung einstellbar** (Nutzer 31.12.2026: "Es soll einstellbar sein wie die verteilung der unterschiedlichen verwundungen und tot ist"): Anteil je Fall, je Klasse und für Tote, am Marker "Massenlage" und per Skript (Mod-Plan, Abschnitt 8).
- **Game Master:** Im Feld "Vorlage" kommt "Gemischt" dazu und verteilt Fälle und Tote auf die ausgewählten NPC, ohne neue Figuren (Nutzer 01.01.2027, Auswahl "Auf Auswahl verteilen").
- Erst die Figur in die Gruppe, dann `Setze`: Andersherum schaltet das Spiel ihre KI wieder ein (`SCR_AIGroup.c`:1941, nur gelesen).
- **Die Beispielwelt bleibt in `mod-test/`** (Nutzer 01.01.2027, Auswahl "Nur in die Testwelt"). Die Mod bringt kein eigenes Szenario mit.

## Verlauf

- 31.12.2026: angelegt, nichts gebaut.
- 01.01.2027: Planen begonnen, zwei Fragen vom Nutzer entschieden (siehe Hinweise).
- 01.01.2027: `plan.md` und `entwurf.html` liegen zu Stopp 1 vor. Mod-Plan berichtigt: Ablauf beim Spawnen und Basis der Szenario-Aktionen stimmten nicht.
- 01.01.2027: gebaut, von zwei Prüfern gegengelesen, 18 Befunde behoben oder entschieden (`plan.md`, Abschnitt 10), in der Workbench ohne Fehlerzeile übersetzt. Im Spiel noch nichts geprüft.
