---
name: veroeffentlichen
description: Phase 5 der Mod Casualty Scenario - Vorprüfung, Versionsnummer, Git-Tag, Doku-Website und Workshop-Upload, nur mit dem Ja des Nutzers für genau diese Version. Verwenden bei "Release", "neue Version", "x.y.z", "veröffentlichen", "hochladen", "Workshop", "publish" oder der Frage, ob alles bereit ist.
---

# Phase 5: Veröffentlichen

Reihenfolge: erst prüfen, dann schreiben, dann das Ja des Nutzers, dann GitHub, zuletzt der Workshop. Fertig ist es erst, wenn alle drei dieselbe Nummer zeigen.
Alle `release`-Befehle enden mit 0 = bereit, 1 = etwas fehlt, 2 = nur offene Punkte. 1 und 2 sind Ergebnisse, kein Absturz.

1. **Stand:** `ev release stand`. Nummer vorschlagen: neue Funktion = mittlere Stelle, Korrektur = letzte, Vorlagen oder Skript-Aufrufe heißen anders (Missionen anderer gehen kaputt) = erste.
2. **Schreiben:**
   - `CHANGELOG.md`: "Unveröffentlicht" leeren, Inhalt unter `## x.y.z`.
   - `workshop/TEXTE.md`: Version, `## Changelog x.y.z` (englisch, kurz), Summary (höchstens 200 Zeichen), Description mit ACE Dev, GPL-2.0 und Adresse der Website. Bilder nach `workshop/`.
   - `docs/index.md`: "Version x.y.z". `version.json`: `{ "version": "x.y.z", "datum": "JJJJ-MM-TT" }`. Beim ersten Mal anlegen, ihre Änderung löst den Bau der Website aus.
   - Kommt die Version vor Schritt 5: Seiten zu Funktionen, die es noch nicht gibt, aus `docs/`, `zensical.toml` und den Verweisen in `docs/index.md` nehmen.
3. Agent `doku-pruefer` über `docs/`, README, Änderungsliste und Workshop-Text. Commit und Push, dann `ev packen` und `ev release pruefen x.y.z`: kein `FEHLT` mehr.
4. **STOPP 3.** Vorlegen: Nummer, Änderungen in Sätzen, jeder offene Punkt, was nicht geprüft ist, was damit öffentlich wird, wer in den Workshop hochlädt. Nach GitHub **und** Workshop zusammen fragen, dann warten.
   Ein Ja zu einer früheren Version oder zu etwas anderem zählt nicht.
5. **GitHub:** `git tag vx.y.z`, `git push origin main vx.y.z`.
   Bei der **ersten** Version vorher der Nutzer: Verlauf auf Privates durchsehen (Pfade dieses Rechners stehen in `CLAUDE.md`, Skills und `werkzeug/`, das ihm sagen), Repo auf öffentlich stellen, `Settings > Pages > Source: GitHub Actions`. Danach den Lauf "Doku" von Hand starten, falls er schon ohne Pages lief.
6. **Workshop:** `ev release workshop x.y.z` legt Texte und Bilder nach `.wz/workshop/x.y.z/`.
   - *Erste Version, Summary oder Description neu:* der Nutzer, in der Workbench unter `Workbench > Publish Project`. Ihm Schritte und Ordner nennen, Lizenz GPL-2.0.
   - *Sonst:* du, als Hintergrundaufgabe: `ev release hochladen x.y.z --freigabe="<Wortlaut des Nutzers>"`. Den Wortlaut nie erfinden. `GESPERRT` beheben, nicht umgehen. Anmeldung und Skript-Freigabe macht der Nutzer.
7. **Nachprüfen:** `ev release nachher x.y.z`. Erst wenn alles `ok` ist, als veröffentlicht melden. Der Workshop kann Stunden brauchen: warten, nicht neu hochladen (F113).
8. Stand in `CLAUDE.md`, Commit, Push. Dem Nutzer sagen, was er im echten Spiel noch ansehen sollte.
