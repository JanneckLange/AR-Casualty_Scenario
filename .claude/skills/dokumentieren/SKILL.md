---
name: dokumentieren
description: Phase 4 eines Schritts der Mod Casualty Scenario - bringt Doku-Website, README, Änderungsliste und Mod-Plan auf den getesteten Stand und sichert ihn im Repo. Verwenden, sobald Stopp 2 freigegeben ist, und bei Fragen nach Doku, Handbuch, README, Website oder Änderungsliste.
---

# Phase 4: Dokumentieren

Beschrieben wird nur, was in der Mod ist und gemessen wurde. Nichts über Künftiges.

| Datei | für wen | Inhalt |
|---|---|---|
| `docs/index.md` | alle | wozu die Mod da ist, Voraussetzungen, Versionsnummer |
| `docs/game-master.md` | Game Master | Menü, Pause, Verlangsamung, Panel |
| `docs/mission.md` | Missionsbauer | Marker, Massenlage, Szenario-Aktionen |
| `docs/skript.md` | Skripter | Aufrufe mit Beispiel |
| `docs/vorlagen.md` | alle | Fälle mit **gemessenen** Zeiten, eigene Vorlagen anlegen |
| `docs/grenzen.md` | alle | was nicht geprüft ist, Verträglichkeit mit anderen Mods |
| `README.md` | GitHub | englisch, kurz, deutscher Absatz |
| `CHANGELOG.md` | alle | unter "## Unveröffentlicht", aus Sicht dessen, der die Mod benutzt |

1. Betroffene Seiten schreiben. Jede Zahl, jeden Feldnamen und jeden Aufruf aus dem Code oder aus `messung.md` nehmen, nicht aus dem Mod-Plan: Der eilt voraus.
2. "Folgt mit Schritt n" entfernen, sobald die Seite stimmt: `ev release pruefen` meldet jede Seite, auf der es noch steht. `grenzen.md` wächst ab Schritt 1 mit. Neue Seiten in `zensical.toml` unter `nav` eintragen.
3. Agent `doku-pruefer` mit den geänderten Seiten. Befunde beheben.
4. `plan/mod-plan.md` nachführen: gemessene Werte in Abschnitt 7, Erledigtes aus Abschnitt 15 heraus.
5. In Doku, README, Änderungsliste und Workshop-Text nichts Privates: keine Pfade dieses Rechners, keine Adressen, keine Namen von Mitspielern, keine fremden Texte.
6. `stand.md`: "Phase: fertig", nächster Schritt "-". Beim folgenden Schritt "Nächster Schritt" auf "Skill `planen`" setzen. Stand in `CLAUDE.md` nachführen.
7. `ev test`, Commit und Push auf `main`. Dem Nutzer in einem Satz sagen, was hochging, und den nächsten Schritt nennen.

Die Website ändert sich dadurch noch nicht: Sie wird nur mit einer Version gebaut (Skill `veroeffentlichen`).
