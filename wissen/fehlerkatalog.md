# Fehlerkatalog

Jeder Fehler steht hier einmal: Symptom, Ursache, Lösung und was ihn künftig verhindert. Neue Einträge über den Skill `erkenntnis`.
Reihenfolge der Mittel: **Gegenprobe oder Sperre im Werkzeug** (am besten) > **Checkliste** im Skill > **Regel** in `.claude/rules/` > nur Notiz.
`F`-Nummern stammen aus dem Schilder-Projekt und bleiben gleich, eigene Einträge heißen `V`.

## A. Workbench

| Nr | Symptom | Ursache | Lösung, verhindert durch |
|---|---|---|---|
| V01 | Workbench startet, ACE oder `mod/` fehlt als Abhängigkeit | sie sucht nur im eigenen Addon-Ordner, nicht bei den installierten Mods (im Log unter "Addon dirs" zu sehen) | `-addonsDir` mit absoluten Ordnern, durch Komma getrennt; machen `ev wb start`, `ev packen` und der Upload. Im Spiel noch nicht erprobt |
| V02 | `log` zeigt fremde Fehler | alle Projekte schreiben in denselben Log-Ordner | `ev log` nimmt nur Logs, deren Startzeile dieses Projekt nennt; Gegenprobe vorhanden |
| F40 | Workbench des Nutzers wird hart beendet | `wb_*`-Werkzeuge von enfusion-mcp beenden sie, wenn Helferskripte fehlen | gesperrt in `.claude/settings.json` |
| F41 | Drei Instanzen laufen, oder die falsche wird beendet | Start oder Ende am Werkzeug vorbei | nur `ev wb start` und `stop`; Wächter-Hook |
| F42 | Exe mit `-help` startet eine normale Instanz | kennt den Schalter nicht | Wächter-Hook |
| F43 | "Game addon not found" | Arbeitsordner ist nicht der Spielordner | `ev wb start` setzt ihn |
| F44 | Workbench hängt nach dem Neuladen der Skripte | Skripte neu geladen nach einem Spielmodus ("Resources are leaking") | eigene Instanz neu starten |
| F45, F76, F94 | Weltwechsel antwortet nicht | die Welt ist ungespeichert verändert, die Workbench fragt nach | vorher speichern und Spielmodus beenden, sonst eigene Instanz neu starten |
| F46, F83 | Alte Skriptfassung läuft | Workbench lädt im Hintergrund nicht neu | nach jeder Skriptänderung `ev wb start --neu` |
| F74 | Spieldatei beginnt mitten im Wort | `game_read` von enfusion-mcp liest 56 Bytes versetzt | `ev lies`, `ev suche`, `ev mods` |
| F86 | Geländehöhe ist im Spielmodus nicht abzufragen | geht nur im Bearbeitungsmodus | Höhen vorher holen |
| F88 | Auf einer Spielkarte sind alle Eigenschaften grau | die Ebene der Karte ist gesperrt | eigene Unterszene mit `.ent.meta` und `<Name>_Layers/default.layer` anlegen |
| F97 | Neu gestartete Workbench antwortet nie auf Port 5775 | der `CrashReporter` der abgestürzten hält den Port | `ev wb start` und `stop` beenden den der eigenen Instanz mit |
| F104 | Geändertes Feld im Prefab wirkt im Spielmodus nicht | die Workbench hält ein benutztes Prefab im Speicher | Instanz neu starten |
| F115 | Alles nach dem Start in derselben Befehlskette läuft nie | der Aufruf dauert so lange wie die Workbench | allein als Hintergrundaufgabe starten |

## B. Skripte und Werkzeug

| Nr | Symptom | Ursache | Lösung, verhindert durch |
|---|---|---|---|
| F14 | Skript übersetzt nicht | Enforce kennt keinen Operator `?:` | `if/else`; Regel `enforce-skript` |
| F15 | Alles steht, Freigabe-Dialog offen | `System.MakeScreenshot` | nicht benutzen; Dialog beantwortet nur der Nutzer |
| V04 | "Unknown operator '%'", danach Fehler in fremden Dateien ("Can't find class Tuple2") | `%` in einem Ausdruck, der mit Kommazahlen weiterrechnet. Die Meldungen in Spieldateien sind nur Folgen | Rest vorher einer `int`-Variablen zuweisen; nur die erste Fehlerzeile in `EV/` beheben und neu übersetzen |
| V05 | Figur blutet langsamer als gerechnet | Rate je Zone = `m_fBleedingRateScale` x **`MaxHealth` der Zone**; der Höchstwert steht im Prefab der Zone, nicht im Skript | bei jeder Rate auch die Prefabs von Spiel und ACE lesen; Kontrollfigur ohne unsere Mod in jedem Lauf |
| V03 | `ev`-Befehl endet stumm mit Code 13 | zwei Module laden sich gegenseitig, während `ev.mjs` auf eines wartet | Gemeinsames in ein eigenes Modul; `befehle.test.mjs` ruft jeden Befehl wirklich auf |
| V06 | Ein Fall stirbt früher als 45 s nach der Pause, oder ein Feld legt fest, wie es ausgeht | Vorlage nur nach Schwere gewählt, ohne die Zeit zu rechnen; Wunsch "stirbt sicher" als Schalter statt als Wunden geplant | `ev test` rechnet jede Vorlage und meldet unter 45 s; neue Felder an der Prüffrage messen (Mod-Plan, Abschnitt 2, Punkt 6) |
| V07 | Nutzer muss fast jeden Nachschlage-Befehl bestätigen, obwohl `ev lies` und `ev suche` erlaubt sind | die Erlaubnis gilt für den nackten Befehl. Verpackt in `cd`, Variablen, Funktionen und Umleitungen passt sie nicht, und ein `rm` darin fragt immer | mehrere Fragen in einem Aufruf (`lies A.c:70-130 B.c`, `suche "X" + "Y"`), Gegenprobe vorhanden; Regel in `CLAUDE.md` und im Agent `ace-leser` |
| V08 | Messung "KI ist aus" ist gut, beweist aber nichts | einzeln mit `SpawnEntityPrefab` erzeugte Figuren haben nie eine laufende KI, erst Gruppe oder Editor schalten sie ein | `EV_Messlauf2` schaltet sie vor dem Setzen ein und meldet `EV_MESS KI_EIN an= von=`; dazu eine Kontrollfigur, die ihre KI behält |
| V09 | Testwelt bricht ab: `NULL pointer`, `SCR_RoleSelectionMenu`, `InitMapPlain` oder `SCR_MapMarkerManagerComponent`, `OnMapOpen` | Wer die Ansicht des Game Masters ohne eigene Figur verlässt, bekommt das Rollenmenü, und das öffnet die Karte. Der Testwelt fehlt `SCR_MapEntity`, oder sie steht hinter dem Spielmodus, der sie schon beim Start sucht | jede Testwelt mit Karte anlegen (`{731564B66F91B107}Prefabs/World/Game/MapEntity.et`), **in der Ebene vor dem Spielmodus**, siehe `schritte/2_faelle/plan.md`, Abschnitt 11 |
| V10 | Plan für eine Oberfläche liegt vor, der Nutzer kann sie aber nicht beurteilen und verwirft danach Teile | nur in Worten und Tabellen beschrieben, "ausblenden" ohne Bild festgelegt | vor Stopp 1 einen Entwurf zum Anklicken vorlegen (`entwurf.html` im Ordner des Schritts), Regel in `CLAUDE.md` |
| F12 | Zustand gilt nur auf einem Rechner | `RplComponent` oder `RplProp` fehlt | Server setzt, Clients lesen; Agent `skript-pruefer` |

## C. Veröffentlichen

| Nr | Symptom | Ursache | Lösung, verhindert durch |
|---|---|---|---|
| F80 | Lizenz fehlt im Paket | `.txt` wird nicht gepackt | Lizenzhinweis als Kommentar in einer `.c`; `ev packen` meldet es |
| F111 | "The 'Summary' is too long" | der Dialog erlaubt 200 Zeichen, das Wiki nennt 1024 | `ev release pruefen` prüft gegen 200 |
| F113 | Workshop zeigt noch die alte Version, Workbench meldet "Asset processing took too long" | alter Zwischenspeicher, und der Server braucht länger als die 30 Minuten der Workbench | `ev release` umgeht den Zwischenspeicher; nach der Meldung warten statt neu hochladen |
