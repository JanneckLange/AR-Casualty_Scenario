# Casualty Scenario: Verwundete für die Massenlage (Arma Reforger, ACE)

Deutsch, "du". Der Nutzer ist Softwareentwickler, aber neu in der Workbench.
Ziel: Game Master und Missionen stellen Verletzte verschiedener Klassen bereit, deren Zustand stehen bleibt, bis die Truppe eintrifft. Gerechnet wird alles von ACE.
Was die Mod kann und wie sie gebaut wird, steht vollständig in `plan/mod-plan.md`. Er ist die Quelle, hier steht nur, wie gearbeitet wird.

## So wird gearbeitet

Fünf Schritte (Mod-Plan, Abschnitt 14), einer nach dem anderen. Jeder läuft durch diese Phasen, Stand und Freigaben stehen in `schritte/<nr>_<name>/stand.md`.

| Phase | Skill | Ergebnis | Halt |
|---|---|---|---|
| 1 Planen | `planen` | `plan.md` des Schritts mit nachgeschlagenen Signaturen und Messliste | **STOPP 1: Freigabe des Nutzers.** Vorher entsteht kein Code |
| 2 Bauen | `bauen` | Code in `mod/`, gegengelesen, in der Workbench ohne Fehlerzeile übersetzt | - |
| 3 Testen | `testen` | `messung.md`: erwartet, gemessen, Abweichung | **STOPP 2: Freigabe des Nutzers** |
| 4 Dokumentieren | `dokumentieren` | Doku, Änderungsliste, Mod-Plan berichtigt, Commit und Push | - |
| 5 Veröffentlichen | `veroeffentlichen` | Tag, Website, Workshop | **STOPP 3: Ja des Nutzers für genau diese Version** |

- Sitzung beginnen: `node werkzeug/ev.mjs stand` (läuft von selbst beim Start). Der Pfeil zeigt Schritt, Phase und was als Nächstes kommt.
- Einen Schritt beginnt der Nutzer ("Schritt 1", "weiter"), auch das Planen. Ist einer fertig, den nächsten vorschlagen und warten.
- Freigaben kommen nur vom Nutzer im Chat. Stopp 1 und 2 mit Datum als `**freigegeben**` in `stand.md` eintragen, Stopp 3 gilt je Version und steht beim Upload in `.wz/workshop/<x.y.z>/freigabe.txt`. Nie selbst freigeben.
- Weicht eine Messung von der Rechnung ab, wird zuerst der Mod-Plan geändert, dann der Code.
- Phase 5 nur, wenn der Nutzer eine Version will. Kleine Korrekturen beginnen bei Phase 2, Stopp 2 gilt auch für sie. Klein heißt: ein Fehler wird behoben, die Mod kann danach nichts anderes,
  und es kommt kein neuer Eingriff in eine fremde Klasse dazu.
- Jede Anmerkung des Nutzers und jeder neue Fehler: Skill `erkenntnis`.
- Nach jedem Stopp ist ein guter Zeitpunkt für eine frische Sitzung: `stand.md` und `plan.md` genügen. Dem Nutzer vorschlagen.

## Dauerhafte Vorgaben des Nutzers

- **ACE Dev ist Pflicht und rechnet alles** ("wir nutzen dev", 31.12.2026). Die Mod setzt vorhandene Werte, sie erfindet keine Verletzungen und keine Formeln.
- **Nur Verletzungen und die Pause** (31.12.2026): Die Mod legt nie fest, wie es ausgeht. Kein Feld wie "soll sterben", "wach halten" oder "Herzstillstand statt Tod". Prüffrage und Liste: Mod-Plan, Abschnitt 2, Punkt 6.
- Ohne Behandlung stirbt niemand früher als 45 s nach dem Ende der Pause. Tote sind erlaubt, die Verteilung der Fälle und Toten ist einstellbar.
- Für Spieler ändert sich nichts: keine Anzeige, keine Behandlung, keine Bedienung.
- Einstellungen der Mission bleiben unberührt. An der einzelnen Figur ändert die Mod nur das Tempo (Pause, Verlangsamung).
- Alles geht auch per Skript, eine vorbereitete Mission läuft ohne Game Master.
- Verlangsamung: Standard aus; ist sie an, gilt Faktor 10, bis zum ersten Verband oder Tourniquet.
- Oberflächen zuerst als Entwurf zeigen (`schritte/<nr>_<name>/entwurf.html`). Gebaut wird erst, wenn der Nutzer ihn bewertet hat (01.01.2027).
- Fremde Mods sind nur Vorbild, ihr Code wird nicht übernommen.
- Nur Geprüftes als geprüft melden. Ungeprüftes steht als "nicht geprüft" da.

## Git und Veröffentlichen

- Ein Repo: `JanneckLange/AR-Casualty_Scenario`, öffentlich seit 01.01.2027, samt Verlauf: nie Zugangsdaten, private Adressen oder
  fremden Code einchecken.
- Committen und pushen auf `main` darfst du selbst nach jedem geprüften Stand (Nutzer 31.12.2026). Tag, Version und Workshop nur mit seinem Ja für genau diese Nummer.
- Commits laufen in diesem Repo über die noreply-Adresse von GitHub (`git config user.email`), das bleibt so.
- Lizenz GPL-2.0 wie bei Casualty Inspect Plus, der anderen ACE-Mod des Nutzers (`JanneckLange/AR-Casualty_Inspect_Plus`, öffentlich). Doku-Seite deutsch, README und Workshop-Text englisch mit deutschem Absatz.

## Werkzeug und Tokens sparen

- `node werkzeug/ev.mjs` (ohne Angabe: Hilfe) statt langer Befehle: `stand`, `wb`, `log`, `packen`, `lies`, `ordner`, `suche`, `mods`, `verlauf`, `release`, `test`. Nach Änderungen am Werkzeug: `ev test`.
- ACE und Spiel nachschlagen: Agent `ace-leser`, er liefert Fundstellen statt Dateien. Einzelne Stellen selbst mit Grep in `.wz/ace/` und `.wz/spiel/`; fehlen die Ordner, `ev mods` und `ev suche`.
- **Nachschlagen ohne Rückfrage an den Nutzer** (V07): ein nackter Befehl `node werkzeug/ev.mjs lies|suche|ordner|mods ...`, ohne `cd`, Variablen, Funktionen, Schleifen, Umleitung oder `rm` drumherum.
  Mehreres auf einmal: `lies A.c:70-130 B.c:1-40`, `suche "X" + "Y" "AI"`. Eigene Dateien mit Read und Grep, Skripte nach `.wz/` mit Write statt Heredoc. Alte Zwischenstände überschreiben, nie löschen.
- Vor einer Fehlersuche `wissen/fehlerkatalog.md` durchsuchen.
- Der Mod-Plan ist lang: über die Abschnittsnummern gezielt lesen.

## Grenzen

- Nur die eigene Workbench starten und beenden (`ev wb`). Läuft eine andere (Nutzer oder Schilder-Projekt, beide brauchen Port 5775): nicht daneben starten, sondern fragen.
- `wb_*`-Werkzeuge von enfusion-mcp sind gesperrt, sie können eine laufende Workbench hart beenden (F40). `api_search` und `wiki_search` sind frei. Spieldateien nicht mit `game_read` lesen (F74).
- "Script Authorization Required" beantwortet nur der Nutzer.
- `C:\Users\lange\Documents\Claude_Blender` (Schilder-Projekt) nur lesen. Spieldateien unter `D:\SteamLibrary` nie ändern.
- Eigene Rechte nicht erweitern: Vorschläge stehen in `werkzeug/rechte_vorschlag.json`, eintragen tut sie der Nutzer.
- Hilfsskripte und Zwischenstände nach `.wz/` (nicht im Git) und dort liegen lassen.

## Orte

| Was | Wo |
|---|---|
| Mod-Plan, ACE-Einstellungen der Missionen | `plan/` |
| Schritte: Stand, Plan, Messungen | `schritte/<nr>_<name>/` |
| Die Mod, genau das wird gepackt | `mod/` |
| Testwelt und Messhelfer, nie im Paket | `mod-test/` |
| Doku-Website, Workshop-Text und -Bilder | `docs/`, `workshop/` |
| Fehlerkatalog | `wissen/fehlerkatalog.md` |
| Erwartete Zeiten der Vorlagen | `werkzeug/modell/`, `ev verlauf` |

Spiel und Tools: `D:\SteamLibrary\steamapps\common\`. Installierte Mods: `Documents\My Games\ArmaReforger\addons`. Node 18; in der Bash gibt es kein `python`.

## Stand (02.01.2027)

- **Alle fünf Schritte sind fertig** (`1_kern` bis `5_mehrspieler`): gebaut, gemessen (`messung.md`), Stopp 2 freigegeben, dokumentiert (`docs/`). Mitspieler und die ganze Mod-Liste prüft der Nutzer selbst mit seiner Mission (01.01.2027). Was offen ist: Mod-Plan, Abschnitt 15.
- **Version 0.9.1** ist eine Testversion mit Korrekturen für eigene Server (K1, K7, K8; Nutzer, 02.01.2027: "0.9.1 veröffentlichen"). Auf GitHub liegt sie als `v0.9.1`, die Website zeigt sie. In den Workshop lädt sie der Nutzer im Dialog hoch, das ist noch nicht bestätigt. Es wird dort die erste Version: 0.9.0 hat der Workshop nie fertig verarbeitet (V51).
- Eine neue `version.json` auf `main` baut die Website sofort: den Commit einer Version erst nach Stopp 3 hochladen.
- `ev netz start <lauf> --ruhig` startet einen eigenen Server mit einem Client auf diesem PC, nur wenn der Nutzer den PC freigibt.
- `ev wb start` ist erprobt und lädt ACE Dev, `mod/` und `mod-test/`. `ev packen` ebenso. Nicht geprüft: `ev release hochladen` gegen die echte Workbench.
- Davor: `v0.9.0`, die erste Testversion (Nutzer, 01.01.2027: "auf test v0.9.0 veröffentlichen").
