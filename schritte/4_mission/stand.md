# Schritt 4: Mission

Phase: fertig
Nächster Schritt: -

- Stopp 1 Plan des Schritts: **freigegeben** 01.01.2027 (Nutzer: "Ja, freigegeben", für Plan und Entwurf)
- Stopp 2 Test: **freigegeben** 01.01.2027 (Nutzer: "Ja, freigegeben", nach Messung und Handprobe)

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
- 01.01.2027: Probe 1 (`.wz/s4_probe1.log`, 18:13 Uhr): 101 von 119 Prüfungen stimmen. Massenlage, Verteilung, Stillstand, Wecken auf 5 m und "Gemischt" passen. Die 18 Abweichungen kamen aus Messhelfer, Testwelt und Auswertung (falsche Liste am Auslöser, überschriebene Figuren, kein Sanitäter), an der Mod nur der Name in einer Warnung. Alles behoben, MV1, MV2, MV4, ML7, MS4 und MS5 sind damit noch ungemessen.
- 01.01.2027: Messlauf 1 (`.wz/s4_messlauf1.log`, 18:22 Uhr, Commit 64ae52f): 118 von 120 Prüfungen stimmen, auch 5 min Stillstand, Auslöser und Verband. Offen nur MV4: Die Pause kam nicht an, weil die Workbench den Text der Auswahl speichert. Namen jetzt `NONE`, `DISTANCE`, `TREATMENT` (Vorschlag des Nutzers). Noch zu klären: Fehlerzeile `got 'void' (method 'OnActivate')` beim Verlassen eines Auslösers, und einzelne gesunde Slot-Figuren laufen ohne unser Zutun zum Kartenrand (MS5, MS7).
- 01.01.2027: Nachmessung (`.wz/s4_nachmessung.log`, 18:32 Uhr, Commit 7fac29f): 121 von 121 Prüfungen stimmen. Geländelauf 1 (`.wz/s4_gelaende1.log`, 18:36 Uhr): Dorf und Ufer stimmen, am Hang lag einer von 25 auf 38,5 Grad. Platzsuche verbessert, Geländelauf muss wiederholt werden.
- 01.01.2027: Geländelauf 2 (`.wz/s4_gelaende2.log`, 18:43 Uhr, Commit afa08c1): alle 75 Figuren liegen richtig. Die Suche über je 1000 Plätze fand noch 8 zu steile und 71 mit Wasser im Umkreis von 1 m. Beides korrigiert, Lauf 3 steht aus.
- 01.01.2027: Geländelauf 3 (`.wz/s4_gelaende3.log`, 18:48 Uhr, Commit 91b49ba): alle 75 Figuren und alle 3000 gesuchten Plätze stimmen, ML9 ist gut.
- 01.01.2027: Nachmessung 2 mit dem endgültigen Code (`.wz/s4_nachmessung2.log`, 18:50 Uhr, Commit 91b49ba): 121 von 121 Prüfungen stimmen. Es fehlen die Handprobe und Stopp 2.
- 01.01.2027: Handprobe durch den Nutzer: "Alles passt". Liegt zu Stopp 2 vor.
- 01.01.2027: Stopp 2 freigegeben, dokumentiert (`docs/mission.md` neu, übrige Seiten ergänzt). Die Beispiele aus `docs/skript.md` sind in der Workbench ohne Fehlerzeile übersetzt.
