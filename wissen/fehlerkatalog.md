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
| V11 | `NULL pointer to instance`, Variable `m_eVitalStateID`, `SCR_BleedingScreenEffect.BlackoutEffect` | Fehler in ACE Dev 1.5.44: `DisplayControlledEntityChanged` ruft erst `super` und merkt sich danach die Vitalwerte. Übernimmt ein Game Master ohne eigene Figur jemanden, der schon blutet, sind sie noch leer | `mod/.../Ace/EV_AceSchutz.c` setzt sie vor `super` (Nutzer, 01.01.2027: in die Mod). Messliste U3 (Schritt 3) prüft es. Bei einer neuen Version von ACE nachsehen, ob der Schutz noch nötig ist |
| V12 | "Reiter nr=0 nicht da", oder Haken und Graustellung ändern sich nach der Wahl einer Vorlage nicht | `MenuManager.GetTopMenu()` kennt nur Menüs. "Eigenschaften bearbeiten" ist ein Dialog (`OpenDialog`) | `FindMenuByPreset(ChimeraMenuPreset.EditorAttributesDialog)`. `ev test` lässt `GetTopMenu` in `mod/` und `mod-test/` nicht zu |
| V13 | `Index out of bounds`, Function `Get`, in einer Zeile wie `liste = {liste[a], liste[b]}` | Enforce legt erst die neue Liste an und liest dann aus ihr, sie ist da schon leer | Werte vorher in eigene Variablen. `ev test` findet das Muster in `mod/` und `mod-test/` |
| V14 | Blutregler, Überblick und Hinweis weichen von der Rechnung ab | Die drei Schwellen in `DamageManager_Character_Base.ct` (0,7, 0,4, 0,2) gehören zu den Zwischenstufen. `DESTROYED` selbst ist 0 | Schwellen messen, nicht aus der Reihenfolge im Prefab ablesen. `EV_Messlauf3` schreibt `BLUTSCHWELLEN` |
| V15 | Panel des Spiels läuft als Balken über die ganze Bildbreite, das eigene Widget daneben ist am Rand abgeschnitten | Rückkopplung: Das Panel ist mit `Anchor 0 0 1 1` auf seinen Bereich gestreckt, der Bereich wächst mit seinem Inhalt (`SizeToContent`), und das eigene Widget steht hinter der gemessenen Breite des Panels | Wer sich im selben Bereich an ein fremdes Widget hängt, löst dessen Streckung: `FrameSlot.SetAnchor(widget, 0, 0)`. `EV_Messlauf3` schreibt `ANORDNUNG` (Panel 276 breit, beide im Bild, kein Text zu breit) |
| V16 | In der Auswahlliste ist beim Überfahren nur ein kleines Stück hinter dem Text hinterlegt | Ein geerbtes Widget im Layout hat einen leeren `Slot` mit eigener Kennung. Er ersetzt den der Vorlage samt Ausrichtung, statt ihn zu erben | Kennung des Slots aus der Vorlage übernehmen. `ev test` lässt leere Slots mit eigener Kennung nicht zu |
| V17 | `ScriptInvoker::Invoke: Incompatible parameter '1', expected 'bool', got 'void' (method 'OnValueChanged')`, sobald man einen Regler zieht | Fehler im Spiel: `SCR_EventHandlerComponent.OnChange` ruft mit einem Wert auf, `SCR_SliderComponent.OnValueChanged` erwartet zwei. Der Wert kommt trotzdem an, über `SCR_BaseEditorAttributeUIComponent.OnChange`. Es fehlt nur der Ton | nichts tun. Belegt aus dem Code, der Gegenversuch ohne unsere Mod steht aus, deshalb noch nicht in `log_bekannt.txt` |
| V18 | Per Skript angelegter Text steht mittig in seinem Feld statt links | `CreateWidget` mit `TextWidgetTypeID` und fester Größe. Ein Layout hätte "links" als Vorgabe | wie `SCR_BaseAnalogGauge.c`: `FrameSlot.SetSizeToContent` und `SetAlignment` (0 links, 0.5 mittig, 1 rechts) |
| V19 | Text im Überblick läuft auf Englisch in die Spalte daneben | Spaltenbreite an den deutschen Wörtern bemessen | Platz nach dem längeren der beiden Texte wählen. `EV_Messlauf3` schreibt `zuBreit=` mit Feld und Breite, Messliste A4 |
| V20 | Etwas aus dem angenommenen Entwurf fehlt im Spiel oder in der nächsten Runde des Entwurfs | weggelassen oder ersetzt und nicht gemeldet (leere Zeile bei Toten, Streifen für das Tourniquet) | Was der Nutzer nicht anspricht, bleibt, wie er es angenommen hat. Alte und neue Fassung vergleichen und jeden Beispielfall des Entwurfs neben das Bild aus dem Spiel legen, bevor der Lauf vorgelegt wird. Was fehlt, steht unter "Abweichungen" in `plan.md` |
| V21 | Aus "bei Toten fehlen Werte" wird eine Ermittlung der Todesursache mit eigener Liste, die niemand wollte | die Frage "warum, wie kam es dazu" als neue Funktion verstanden, statt zuerst die fehlenden Werte zu zeigen | Fehlt etwas in der Anzeige, zuerst zeigen, was ACE und der Verlauf schon hergeben. Was neu berechnet oder gespeichert werden müsste, dem Nutzer als eigene Frage mit Aufwand vorlegen, nicht im Entwurf mitliefern |
| V22 | Medikament ist nach dem Wecken verschwunden (beim Schreiben bemerkt, nicht aufgetreten) | `ACE_Medical_Bolus.ComputeConcentration` merkt sich dabei `m_bIsExpired`. In der Pause läuft das Alter der Gabe weiter, und die Marke bleibt nach dem Zurückstellen stehen | in der Pause nie danach fragen, auch nicht für die Anzeige: `EV_GetMedikamentenwirkung` nimmt dann den letzten Stand |
| V23 | Eine Behandlung fehlt im Überblick (Riechsalz ganz, Morphin an einem Gesunden ohne Verlauf) | erfasst war nur, was ACE als Medikament führt, und nur nach Wecken oder Blutung. Riechsalz ist in ACE ein Effekt auf die Resilienz | Behandlungen an `ApplyItemEffect` erfassen, dort kommt jeder Gegenstand vorbei. Messliste V3, V5 und V6: jeden Gegenstand einmal, auch an einem Gesunden |
| V24 | Das Log ist unlesbar, und Zeilen lassen sich keiner Mod zuordnen (Nutzer, 01.01.2027: "nicht zu voll ballert", "Präfix mit dem Namen") | Vier von fünf Zeilen waren Messwerte der Testwelt, jede Sekunde auch ohne Änderung. Die Mod schrieb "EV:" und je Figur oder Aufruf dieselbe Meldung noch einmal | Nur `EV_Log` und `EV_Mess` schreiben, mit dem Namen davor; gleicher Satz einmal je Welt, Zahlen im Text nur in groben Stufen. `ev test` findet jedes andere `Print` |
| V25 | Texte gelten als zu breit, obwohl sie passen | `GetTextSize` zählt bei einem `RichTextWidget` die Farbangaben (`<color ...>`) als Zeichen mit | nie danach ausrichten; in der Testwelt rechnet `EV_GetTextbreite` sie heraus |
| V26 | Ein Hinweis im Fenster nennt eine Vorgabe der Mod statt nur der Folge (Nutzer, 01.01.2027: "nur vorgesehen nach mindestens 45s text entfernen") | der Text stammte aus der Warnung für Missionsbauer im Log | Texte für den Game Master sagen nur, was mit der Figur passiert. Vorgaben und Grenzwerte gehören in die Doku und ins Log |
| V27 | `Trying to use managed texture as widget's image`, oder `Wrong GUID/name ... material/metal.gamemat` mit `UTM_KingLT` und `Failed to open` | nicht von uns: Kartensymbol der Werkzeugleiste des Spiels (`ToolbarAction_Map.edds`), und der Larynxtubus von ACE Dev verweist auf ein Material, das es nicht gibt | nichts tun, im Spiel ist nichts davon zu sehen |
| V28 | Aktion an einem Auslöser des Scenario Framework wirkt schon beim Laden der Welt | `m_aActivationActions` gehört zum Slot und läuft, sobald er da ist (`SCR_ScenarioFrameworkLayerBase.c`:1319-1326). Beim Betreten läuft nur `m_aTriggerActions` (`SCR_ScenarioFrameworkSlotTrigger.c`:8-9) | Aktion am Auslöser in "Trigger Actions". Steht auch in der Feldbeschreibung unserer Aktionen |
| V29 | Gemessene Bilddauer ist nie länger als 100 ms | `timeSlice` in `EOnFrame` endet bei 0,1 s | mit `System.GetTickCount()` messen |
| F12 | Zustand gilt nur auf einem Rechner | `RplComponent` oder `RplProp` fehlt | Server setzt, Clients lesen; Agent `skript-pruefer` |

## C. Veröffentlichen

| Nr | Symptom | Ursache | Lösung, verhindert durch |
|---|---|---|---|
| F80 | Lizenz fehlt im Paket | `.txt` wird nicht gepackt | Lizenzhinweis als Kommentar in einer `.c`; `ev packen` meldet es |
| F111 | "The 'Summary' is too long" | der Dialog erlaubt 200 Zeichen, das Wiki nennt 1024 | `ev release pruefen` prüft gegen 200 |
| F113 | Workshop zeigt noch die alte Version, Workbench meldet "Asset processing took too long" | alter Zwischenspeicher, und der Server braucht länger als die 30 Minuten der Workbench | `ev release` umgeht den Zwischenspeicher; nach der Meldung warten statt neu hochladen |
