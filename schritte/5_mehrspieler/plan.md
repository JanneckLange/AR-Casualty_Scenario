# Plan Schritt 5: Mehrspieler

Stand 01.01.2027. Alles hier ist in den Skripten des Spiels 1.9.0.42, von ACE Dev 1.5.44 und im eigenen Code nachgelesen. **Im Spiel ist davon nichts erprobt.** Was das Skript nicht zeigt, weil es die Engine entscheidet, steht als "offen" da.

Kürzel der Fundstellen: `SV` = unsere `EV_Schadensverwaltung.c`, `VS` = `EV_VerwundeteSystem.c`, `FE` = `EV_Fenster.c`, `ÜB` = `EV_Ueberblick.c`, `MA` = `EV_Marker.c`, `EZ` = `EV_Erzeugung.c`, `DM` = `SCR_CharacterDamageManagerComponent.c`, `AMC` = `SCR_AttributesManagerEditorComponent.c`, `GS` = `SCR_AIGroupSerializer.c`, `PT` = `PeerTool.c`, `DS` = `SCR_DedicatedServerPlugin.c`, `ACE C` und `ACE B` = ACE Medical Circulation und Breathing. Zeilen wie in `ev lies`.

## 1. Ziel

Nachgewiesen ist, dass die Mod auch auf einem eigenen Server, für Spieler auf einem anderen Rechner, für später Beitretende und nach dem Laden eines Spielstands tut, was in der Doku steht. Und dass sie nicht ruckelt: gemessen auf Server und Client gegen gleich viele Figuren ohne unsere Werte.

**Fertig, wenn:** jede Zeile aus Abschnitt 6 hat einen Messwert oder steht mit Grund in 6.7 oder 6.8, und `docs/grenzen.md` nennt nur noch, was wirklich offen ist.

**Nicht in diesem Schritt:**
- Der Test mit Mitspielern und der ganzen Mod-Liste. Nutzer, 01.01.2027: "Abend teste ich an anderer stelle, wenn die mission so weit ist. Die Mod ist nur ein teil davon". Was dafür offen bleibt, steht in 6.7.
- Die Pause im Spielstand mitspeichern. Das wäre eine neue Funktion (Abschnitt 3, K6).

## 2. Was im Code steht

| Frage | Antwort | Fundstelle | Offen, geklärt in |
|---|---|---|---|
| Was kommt von uns beim Client an? | Nur der Zeitfaktor und "eingefroren", beide als `RplProp`. Alles andere (Weckradius, Verlauf, Tempo nach der Pause) bleibt auf dem Server | `SV`:10-29 | dass beides auch bei spätem Beitritt ankommt: N2 |
| Rechnet der Client den Blutverlust mit? | Laut Wiki ("Damage Effects") nein, `EOnFrame` läuft nur auf dem Server. Die Skripte selbst prüfen es nicht | `SCR_BleedingDamageEffect.c`:73 | N1 |
| Was sieht ein Sanitäter? | Zustand, Atemweg, Pneumothorax und Wiederbelebung schickt ACE als `RplProp`. Puls, Druck und Sättigung fragt ACE beim Server ab. Die Werte stammen also immer vom Server, auch in der Pause | ACE C `ACE_Medical_VitalsComponent.c`:11-15, B :13-20, C `ACE_Medical_NetworkComponent.c`:61-66 | N1 |
| Weckt eine Behandlung durch einen fremden Rechner? | Ja, alle Wege enden auf dem Server: Gegenstand, Heilstation, Wiederbelebung, Kopf überstrecken, Umlagern, Erbrochenes entfernen | `EV_Behandlung.c`, ACE C `ACE_Medical_CPRUserAction.c`:136-153 | dass die Engine die Meldung auf dem Server auslöst: H1 bis H15 |
| Und das **Abnehmen** eines Tourniquets? | **Nein.** Es geht an allen Weckstellen vorbei. Zu merken ist das nur bei Abstand 0, sonst weckt schon die Nähe | `SCR_TourniquetStorageComponent.c`:233-248, `SV`:321 | Fehler, K1 |
| Weckt jeder Mitspieler durch Nähe? | Ja, gefragt werden alle verbundenen Spieler, nur auf dem Server | `VS`:292-345 | ob ihre Position dort aktuell ist: N3 |
| Darf jeder Client fremde Werte abfragen oder setzen? | Nein. Server prüft bei Abfrage und Bestätigen auf Game Master mit vollen Rechten | `FE`:45, 83, 110-114 | G6 |
| Arbeitet das Fenster bei einem Game Master auf einem anderen Rechner? | Ja. Gelesen und geschrieben wird auf dem Server, er meldet das Bestätigen dort genau einmal | AMC:185, 395-406 | G1, G2 |
| Und der Überblick? | Fragt jede Sekunde, der Server antwortet nur diesem Game Master. Höchstens 52 Zahlen Lage und beim ersten Mal 242 Zahlen Verlauf, rund 1,2 KB, danach nur das Neue | `ÜB`:174-195, `EV_Verlauf.c`:87 | G3 |
| Zwei Game Master gleichzeitig? | Auf einem eigenen Server kein Problem zu sehen. **Spielt einer selbst als Gastgeber**, räumt das Bestätigen des Gasts womöglich das offene Fenster des Gastgebers mit auf. Schon das Spiel tut das, unser Zusatz setzt dabei auch unsere Felder zurück | AMC:2-43, 510-522, `FE`:118-139 | G7 |
| Marker und Massenlage auf einem eigenen Server? | Sie beginnen nur auf dem Server. Der Spielstart hängt nicht an der Zahl der Spieler | `MA`:69-79, `VS`:166-173, `SCR_BaseGameMode.c`:353-356, 539-546 | ob die Zeit ohne Spieler weiterläuft: N8 |
| Was sieht, wer weit weg war oder später kommt? | Partikel und Blutungen legt das Spiel beim Empfangen neu an. Blut auf der Kleidung rechnet jeder Rechner selbst, in der Pause kommt nichts dazu. **Wer während der Pause dazukommt, sieht vermutlich saubere Kleidung** | `SCR_BleedingDamageEffect.c`:29-33, `SV`:857-863 | N6, N7. Nur Optik |
| Was bleibt nach Speichern und Laden? | Die Figur ja, **unser Zustand nein**: keine Pause, kein Abstand, kein Tempo, kein Verlauf, und die KI wird eingeschaltet. ACE speichert Pneumothorax, Atemweg, Medikamente und Schmerz auch nicht | `SV`:16-29 (nirgends gesichert), `GS`:194, 410; in den vier ACE-Medical-Mods kein Serializer | was Wunden, Blut und Blutung angeht: S1 bis S7 |
| Legen Marker nach dem Laden doppelt an? | Nein, solange das Spiel "Daten geladen" meldet. Ob das nach 2 s schon feststeht, prüfen wir nicht | `MA`:36-44, `PersistenceSystem.c`:27, 99 | S5, K3 |
| Andere Mods | Von den rund 283 installierten ändern 17 dieselbe Schadensverwaltung. Die vier, bei denen ich dieselben Methoden wie bei uns gelesen habe, rufen `super` auf, darunter Advanced Medical Interface. Dann wirken beide. Nicht alle 17 sind darauf gelesen, zum Beispiel MASCASTrainer-Plus nicht. GameMasterEnhanced ersetzt das Bestätigen im Fenster, schickt es aber weiter an den Server | `ev mods` über alle installierten Mods | E9, der Rest im Missionstest |

## 3. Korrekturen für Phase 2

Nichts davon ist gebaut. Fest vorgesehen ist nur K1, der Rest hängt an einer Messung.

| Nr | Was | Wann |
|---|---|---|
| K1 | **Tourniquet abnehmen weckt.** Mod-Plan, Abschnitt 4: "Eine Behandlung weckt immer." In unserem vorhandenen `SetTourniquettedGroup(ECharacterHitZoneGroup, bool)` (`SV`:316): War eines dran und wird es auf dem Server abgenommen, endet die Pause, außer die Mod heilt die Figur gerade selbst. Kein neuer Eingriff | immer |
| K2 | **Entfällt, L5 zeigt keine Besserung (01.01.2027).** Ruckler bei der ersten Figur. Gemessen in Schritt 4: 90 bis 112 ms. Zivilist und Gruppe beim Start laden und festhalten statt je Figur neu (`EZ`:50, 68). Ob das hilft, ist eine Vermutung, einen offiziellen Weg zum Vorladen gibt es nicht | nur wenn L5 eine Besserung zeigt |
| K3 | **Marker wartet auf den Spielstand:** erst beginnen, wenn `GetState()` mindestens `ACTIVE` ist | nur wenn S5 doppelte Figuren zeigt |
| K4 | **Zwei Game Master beim Gastgeber:** unser Zurücksetzen in `Clean()` nur, wenn das eigene Fenster zu ist | nur wenn G7 es zeigt |
| K5 | **Entfällt, L4 liegt unter der Grenze (01.01.2027).** Abstandssuche billiger: je Takt nur ein Viertel der Pausierten | nur wenn L4 über der Grenze liegt |
| K6 | **Pause mitspeichern:** ein eigener Eintrag im Spielstand je Figur, angewendet, nachdem die Gruppe ihre KI eingeschaltet hat. Neue Funktion mit eigenem Plan, nach ACE und dem Spiel machbar, aber nicht klein | entscheidet der Nutzer zu Stopp 2, wenn S1 bis S7 zeigen, was das Spiel selbst zurückbringt |
| K7 | **Tourniquet anlegen weckt auch vom Client aus.** Gefunden in Lauf 2 (H2): Der Server erfährt davon nur über `SetTourniquettedGroup`, dort weckt jetzt auch das Anlegen. Kein neuer Eingriff | immer |
| K8 | **Nach dem Freigeben hinlegen, auch auf einem eigenen Server.** Gefunden in Lauf 2b (G4): Der Befehl gleich beim Freigeben wirkt dort nicht, die Figur kommt erst vom Rechner des Game Masters zurück. Er wird alle 0,5 s wiederholt, bis sie liegt, höchstens 5 s. Kein neuer Eingriff | immer |

Dazu der Kommentar `FE`:38: Er nennt nur "ohne Server", es gilt auch für den Gastgeber.

## 4. Was allein geht und was nicht

**Erprobt am 01.01.2027:** Die Diag-Ausgabe des Spiels startet mit `-server {GUID}Missions/...conf`, aber nur als **Gastgeber mit eigener Figur** (`RplMode.Listen`). Ein Client mit demselben Steam-Konto fliegt beim Beitreten hinaus ("Another connected player with the same identity found"). Für Server und Client auf einem PC braucht es deshalb das kostenlose "Arma Reforger Server" (Steam, 1874900): Darin liegt `ArmaReforgerServerDiag.exe`, ein reiner Server ohne Figur. Seit der Nutzer es installiert hat, läuft er mit Mods von der Platte, und ein Client bleibt drin (Probe, `messung.md`). `-MissionHeader` und `-bindIP` wirken nicht, der Server ist während eines Laufs im eigenen Netz erreichbar. Ein zweites Fenster tritt mit `-client 127.0.0.1` bei. Beide laden `mod/`, `mod-test/` und ACE direkt von der Platte, ohne Workshop und ohne Workbench. Ein Server braucht keinen Klick auf "Spielen": **Die meisten Läufe laufen damit ohne den Nutzer.**

| Aufbau | Spricht dafür | Unsicher | Ausweg |
|---|---|---|---|
| A: Server und ein Client auf diesem PC | Parameter belegt (Wiki "Startup Parameters", DS:85-153) | nichts mehr, erprobt mit "Arma Reforger Server" | - |
| B: dazu ein zweiter Client | dieselben Parameter | geht nicht: Der Server weist das zweite Fenster ab (erprobt) | die Fälle mit zwei Clients nacheinander mit einem, was dann noch fehlt, bleibt offen (6.7) |
| C: Workbench als Gastgeber, ein Client über das "Peer Tool" | dafür gemacht, lädt dieselben Mods (PT:18-61, 76-111) | dasselbe Konto wie oben | entfällt, G7 bleibt dann als "nicht geprüft" in der Doku |

Diag und normale Ausgabe verbinden sich nicht. Mitspieler können also nie Teil von A bis C sein.

## 5. Dateien und Eingriffe

| Datei | Aufgabe |
|---|---|
| `mod/Scripts/Game/EV/Ace/EV_Schadensverwaltung.c` | K1, K7, K8 |
| `mod/Scripts/Game/EV/Spiel/EV_Uebernahme.c` | K8 |
| `mod/Scripts/Game/EV/Editor/EV_Fenster.c` | nur der Kommentar |
| `mod-test/Scripts/Game/EV_Test/EV_Netzlauf.c` | Rahmen aller Läufe und die Probe: Uhr, Figuren, Anfang und Ende. Der Server schreibt die Werte der Figuren, jeder Client, was er von denselben Figuren sieht |
| `.../EV_Lauf.c` | Grundlage eines Laufs: Zeitmarken, Prüfungen (`PRUEF` im Log), Behandeln, Kontrollfigur, Bildzähler |
| `.../EV_LaufNetz.c` | 6.1. Die Nachholliste läuft daneben mit, sie braucht keinen Spieler |
| `.../EV_LaufFern.c`, Welt `EV_Fernwelt.ent` auf Arland mit Kopf | N6, denn die flache Testkarte ist nur 200 m breit |
| `mod-test/Scripts/Game/EV_Test/EV_TestEinstellungen.c` | Den Ersatzkopf bekommt ACE nur noch in der Workbench. Auf einem Server hätte er den Kopf aus `-MissionHeader` verdrängt und E6 verfälscht |
| `.../EV_Handgriffe.c` (Lauf 2, `ev netz start hand`) | Reihe pausierter Figuren mit Abstand 0 und Schild, die Gegenstände kommen in den Rucksack des Spielers. Schreibt, wer wann wodurch geweckt wurde |
| `.../EV_LaufMeister.c` (Lauf 2, `ev netz start meister`) | Figuren für G1 bis G4 und L7, gibt dem Spieler die Rechte eines Game Masters. Der Client schreibt, wann ein Überblick offen ist |
| `.../EV_LaufGriff.c` (Nachtrag zu Lauf 2, `ev netz start griff`) | Der Client löst die Tourniquet-Aktion des Spiels selbst aus, an Figuren mit und ohne Mod, lebend und tot. Braucht niemanden am Platz |
| `.../EV_LaufKoerper.c` (Nachtrag zu Lauf 2b, `ev netz start koerper`) | Der Client übernimmt einen Pausierten, steht auf und gibt ihn ab. Danach bekommt seine eigene Figur `T1_Oberschenkel`, und er öffnet Pausemenü und Einstellungen. Mit `--fall=abgeben` stattdessen eine gesunde Kontrollfigur und ein Pausierter, während der Game Master keine eigene Figur hat. Braucht niemanden am Platz |
| `.../EV_LaufZonen.c` (E7, `node .wz/s5_e7.mjs`, dann `ev netz start zonen --clients=0 --rein --projekt=.wz/ohne_hitzones`) | Alle elf Vorlagen wach auf einem Server ohne ACE Medical Hitzones, dazu ein Pausierter |
| `.../EV_LaufSpielstand.c`, Welt `EV_Markerwelt.ent` mit Kopf | baut auf, speichert per `SaveGameManager.RequestSavePoint(ESaveGameType type, string displayName, ESaveGameRequestFlags flags, SaveGameOperationCallback callback)` (`SaveGameManager.c`:42), vergleicht nach dem Laden |
| `.../EV_LaufLeistung.c` | Bildzeiten je Abschnitt, Kosten einzelner Aufrufe, erste Figur (L5), Massenlage 100 (L8) |
| `.../EV_LaufNachhol.c` | die Einzelfälle aus 6.6, dazu K1 und der Lauf mit Herzstillstand für KI (E6) |
| `mod-test/Worlds/EV/EV_Netzwelt.ent`, `mod-test/Missions/EV_Netzwelt.conf`, `EV_Netzwelt_Herz.conf` | eine Welt für alle Läufe, welcher läuft, sagt ein eigener Startparameter (`System.GetCLIParam(string param, out string val)`, `System.c`:33). Der zweite Kopf hat `m_bCardiacArrestForAIEnabled 1` |
| `werkzeug/netz.mjs`, `ev netz start / stop / log / vergleich`, Gegenprobe in `werkzeug/test/` | eigenen Server und Clients starten und nur diese beenden, Logs je Programm lesen, Server und Client nebeneinanderstellen. Der Server ist im eigenen Netz erreichbar (`-bindIP` wirkt nicht), `--clients=0` lässt den Gastgeber selbst spielen, die Profile liegen in `.wz/netz/`. Ohne `--ruhig` (Ja des Nutzers) startet nichts, neben einer Workbench nur mit `--daneben` |

Neue Eingriffe in fremde Klassen: **keine**. K1 und K7 ändern einen vorhandenen:

| Klasse | Methode | Was sich ändert | Ohne Eintrag an der Figur |
|---|---|---|---|
| `SCR_CharacterDamageManagerComponent` | `void SetTourniquettedGroup(ECharacterHitZoneGroup hitZoneGroup, bool setTourniquetted)` (`DM`:1268) | nach `super`, nur Server: Anlegen und Abnehmen beenden eine Pause. Auch die Szenario-Aktion des Spiels weckt damit (gelesen: `SCR_ScenarioFrameworkMedicalActionSetTourniquettedGroup.c`:58, nicht gemessen) | nichts, es gibt dann keine Pause |

## 6. Messliste

Auf dem Server und auf dem Client schreibt je ein Messhelfer. Zugeordnet wird über die Netzkennung der Figur, die Uhr ist dieselbe, weil alles auf einem PC läuft. In jedem Lauf steht eine **Kontrollfigur** (`K`): dieselben Wunden, nur mit den Aufrufen von Spiel und ACE gesetzt, ohne `Setze`.

### 6.1 Was der Client sieht (Lauf 1, allein, kein Mitspieler)

| Fall | Aufbau | Messgröße | erwartet, Herkunft | erlaubt | Dauer |
|---|---|---|---|---|---|
| N0 | Server ohne unsere Figuren | System der Mod an oder aus | aus (`VS`:50-53, 160-161) | keine | 10 s |
| N1 | `T1_Oberschenkel` pausiert, Client ist schon da | Faktor, eingefroren, Blut, Zustand auf beiden Seiten | 0 / ja / 75 % / wach, auf dem Client wie auf dem Server. Über 3 min unverändert | Blut Server ±0,1 Punkte, Client ±2 Punkte (die Engine sichert Trefferzonen dort nicht zu, `HitZone.c`:50-53) | 3 min |
| N2 | dieselbe Figur, der Client tritt erst nach 4 min bei (ein zweiter geht auf einem PC nicht, dasselbe Steam-Konto) | wie N1, 10 s nach dem Beitritt | wie N1 (`RplProp`) | wie N1 | läuft mit |
| N3 | Spielerfigur des Clients wird auf 4,5 m gestellt | wann der Server weckt, wann der Client Faktor 1 meldet, Tod | sofort geweckt (Takt 0,25 s, `VS`:8), tot nach 1:22 (Schritt 2) | wecken ≤ 1 s, Client ≤ 1 s später, Tod ±5 s | 2 min |
| N4 | `T3_Unterarm` verlangsamt | Faktor auf dem Client, Blutverlust in 2 min | 0,1, ein Zehntel von `K` (Schritt 1) | ±10 % | 2 min |
| N5 | `K` mit den Wunden von `T1_Oberschenkel` | Faktor, Tod | überall 1, tot wie in Schritt 2 gemessen | ±5 s | 2 min |
| N6 | `T1_Bauch` pausiert, 2,8 km entfernt (Arland, eigener Lauf `fern`). Client wird danach auf 50 m gebracht | sieht der Client die Figur vorher, und was danach | vorher nicht da, danach wie N1. Entfernen und Neuanlegen macht die Engine, nur vermutet | wie N1 | 1 min |
| N7 | Blick auf N1 mit Client 1 und Client 2 | Blut auf Kleidung, Blutpartikel, Lage | Client 2 sieht weniger oder kein Blut auf der Kleidung (`SV`:857-863), sonst gleich | nur Optik, Bild je Client | Blick des Nutzers, 1 min |
| N8 | Massenlage 25, **bevor** jemand beitritt | Zahl und Klassen | 25 nach 25 bis 28 s, 4 / 6 / 10 / 2 / 3 (Schritt 4) | keine | 30 s |
| N9 | Client tritt bei, während eine Figur noch einrechnet | Faktor, eingefroren | 0 / nein, nach dem Ende 0 / ja (`SV`:667-675) | ≤ 1 s | 1 min |
| N10 | bewusstloser NPC `T4_Mehrfach`, liegend | Haltung und Ort auf beiden Seiten | liegt, selber Ort | 0,5 m | läuft mit |

### 6.2 Jeder Handgriff als erster an einem Pausierten (Lauf 2, allein, kein Mitspieler)

Der Nutzer spielt am **Client** den Sanitäter. Alle Figuren mit Abstand 0, damit nur die Behandlung wecken kann. Erwartet ist jedes Mal: geweckt, höchstens 1 s nach dem Ende des Handgriffs, und der Handgriff steht im Überblick, wenn er dort geführt wird. Herkunft: `EV_Behandlung.c`, Mod-Plan, Abschnitt 4. Je Figur rund 20 s.

| Fall | Handgriff | Fall | Handgriff | Fall | Handgriff |
|---|---|---|---|---|---|
| H1 | Verband | H6 | Brustpflaster | H11 | Kopf überstrecken |
| H2 | Tourniquet anlegen | H7 | Nadel | H12 | Umlagern |
| H3 | **Tourniquet abnehmen** (K1) | H8 | Riechsalz | H13 | Erbrochenes entfernen |
| H4 | Kochsalz | H9 | Larynxtubus | H14 | Wiederbelebung |
| H5 | Morphin | H10 | Maske | H15 | Koffer, an einem ohne Blutung |

H16: Heilstation (Sanitätsfahrzeug). H17, Kontrolle: danebenstehen und nur die Untersuchung öffnen, 30 s. Erwartet: weckt nicht.

### 6.3 Game Master auf einem anderen Rechner (Lauf 2, allein, kein Mitspieler)

| Fall | Aufbau | Messgröße | erwartet, Herkunft | erlaubt | Dauer |
|---|---|---|---|---|---|
| G1 | Fenster am NPC öffnen, `T1_Oberschenkel`, schließen | Werte im Fenster, Fall auf dem Server | wie in der Workbench (Schritt 3) | keine | 2 min |
| G2 | dasselbe am eigenen Eintrag der Spielerliste | Fall auf dem Server, keine Pause | Herzstillstand 1:23, tot 2:03 nach Beginn des Blutverlusts (Schritt 3, P1) | ±5 s / ±10 s | 3 min |
| G3 | Überblick über einer Figur mit 10 min Verlauf | Zahl der Stände, letzter Stand | 121, gleich dem Server (`EV_Verlauf.c`:87) | 1 s alt | 1 min |
| G4 | Verwundeten übernehmen, loslassen | liegt, KI aus | beides (`EV_Uebernahme.c`:13-20). Ob das Hinlegen sofort wirkt, entscheidet die Engine | ≤ 2 s | 2 min |
| G5 | "Gemischt" auf drei NPC und einen fremden Spieler | wer bekommt einen Fall | drei NPC, der Spieler nicht (`EV_Fensterauftrag.c`:62-65) | keine | 1 min, braucht Aufbau B, sonst offen |
| G6 | Game-Master-Rechte entziehen, während das Fenster offen ist | kommt noch etwas an | nein (`FE`:45) | keine | 1 min, braucht Aufbau B, sonst offen |
| G7 | Gastgeber und Gast haben je ein Fenster offen, der Gast bestätigt | Felder beim Gastgeber | bleiben stehen. Kann scheitern, siehe Abschnitt 2 | keine | 3 min, Aufbau C |
| G8 | Überblick mit Controller | erscheint beim Zielen | wie mit der Maus, nicht nachgelesen | - | 1 min, nur wenn einer da ist |

### 6.4 Speichern und Laden (Lauf 3, allein, kein Mitspieler)

Aufbau 2 min, speichern, Server beenden, mit dem Spielstand neu starten, 12 min messen. `-loadSessionSave` geht mit dem Gastgeber von der Platte (gemessen 01.01.2027, `messung.md`), der Lauf braucht also weder Client noch Nutzer.

| Fall | Figur beim Speichern | erwartet nach dem Laden, Herkunft | Messgröße | erlaubt |
|---|---|---|---|---|
| S1 | `T1_Oberschenkel` pausiert | **Pause weg, Faktor 1, KI an** (Abschnitt 2). **Die Blutung ist weg, das Blut bleibt stehen**, auch bei K (Probe, zweimal gemessen). Haltung offen | Faktor, Blut, Blutung, KI, Haltung, Tod | nur festhalten |
| S2 | `T3_Unterarm` wach, verlangsamt | Faktor 1, Blut wie beim Speichern | dieselben | nur festhalten |
| S3 | Toter | liegt noch da. Ob er nach 10 min aufgeräumt wird, ist offen | vorhanden nach 11 min | nur festhalten |
| S4 | `K` | zeigt, was Spiel und ACE ohne uns zurückbringen | dieselben | Maßstab für S1, S2, S7 |
| S5 | Massenlage 6 aus einem Marker | 6 Figuren, **nicht 12**, eine Hinweiszeile im Log (`MA`:39-42) | Anzahl | keine |
| S6 | einzelner Marker, danach `Wecke()` | keine zweite Figur, `Wecke()` wirkt nicht, weil der Marker seine Figur nicht mehr kennt (`MA`:39-43) | Anzahl, Faktor | keine |
| S7 | behandelt: Tourniquet, Kochsalz, `T2_Pneumothorax` mit Pflaster | Pneumothorax weg (ACE speichert ihn nicht), Rest offen | dieselben | nur festhalten |

Dauer zusammen rund 16 min.

### 6.5 Leistung (Lauf 4, allein, kein Mitspieler)

Vorgabe des Nutzers, 01.01.2027: "Es sollte zu keinen laggs kommen." Verglichen wird immer mit **gleich vielen Figuren ohne unsere Werte**, denn 75 NPC kosten auch ohne die Mod etwas.

**Was die Mod laufend tut** (gelesen):

| Stelle | Seite | Wie oft | Wächst mit |
|---|---|---|---|
| Takt des Systems | Server | 4 mal je Sekunde, ohne Verwundete aus (`VS`:8, 50-53, 144-162) | Pausierte mal Spieler |
| Verlauf | Server | je Figur alle 5 s ein Eintrag, höchstens 242 Zahlen (`EV_Verlauf.c`:87) | wache Verwundete |
| Blutverlust | Server | je Bild eine Abfrage mehr (`EV_Blutverlust.c`:6), in der Pause gar nicht, der Effekt ist angehalten | Verwundete |
| Zustand und Medikamente | Server | je Figur eine Abfrage mehr je Sekunde, ACE verteilt das selbst auf die Bilder | NPC |
| Überblick | Client und Server | 1 Anfrage je Sekunde, nur solange der Game Master auf jemanden zeigt | offene Überblicke |
| Übrige Clients | Client | nichts je Bild | - |

Ein Pausierter müsste billiger sein als ein gesunder NPC, weil seine KI aus ist. Das ist die Vermutung, L2 misst sie.

| Fall | Aufbau | Messgröße | erwartet | Grenze (Vorschlag) |
|---|---|---|---|---|
| L1 | 25 und 75 gesunde NPC, am Anfang und am Ende | mittlere Bildzeit und die längsten 1 % auf dem Server | Grundlast, beide Male gleich | Unterschied Anfang zu Ende sagt, wie genau die Messung ist |
| L2 | dieselben, erst pausiert, dann geweckt (`T3_Unterarm`, lebt 9:53), dann geheilt | dieselben | pausiert ≤ gesund, wach ≤ `K` | wach höchstens 0,5 ms je Bild über `K`, längste 1 % höchstens 2 ms darüber |
| L3 | dieselben mit den Wunden als `K` | dieselben | Maßstab für L2 | - |
| L4 | 100 000 Aufrufe der Abfrage je Figur und der Abstandssuche, geteilt | Kosten eines Aufrufs, hochgerechnet auf 75 Pausierte und 60 Spieler | ein Takt unter 1 ms | 1 ms je Takt, sonst K5 |
| L5 | je eine erste und zweite Figur: normal, mit festgehaltenen Dateien, und nur mit den Aufrufen des Spiels. Jedes Mal ein frischer Start, denn eine erste Figur gibt es je Start nur einmal | längstes Bild | erste 90 bis 112 ms, zweite unter 50 ms (Schritt 4), mit den Aufrufen des Spiels gleich viel | höchstens 10 % mehr als mit den Aufrufen des Spiels |
| L6 | 25 und 75 im Blick des Clients, wieder gesund / pausiert / wach / `K` | Bildzeit auf dem Client | wach wie `K` | höchstens 3 % mehr als `K` |
| L7 | Überblick offen, dann mit der Maus über 25 Figuren schwenken. Läuft in Lauf 2 mit, dafür braucht es den Nutzer | Bildzeit auf Client und Server | keine Spitze beim Zeichnen | höchstens 2 ms mehr im Mittel, kein Bild über 50 ms |
| L8 | Massenlage 100 entsteht, Client schaut hin | längstes Bild auf dem Client, Anzahl, Klassen | 100 nach 100 bis 105 s, eine je Sekunde, 16 / 24 / 40 / 8 / 12 (Anteile 4 / 6 / 10 / 2 / 3) | wie L5 |
| L9 | eine Figur bleibt die ganze Zeit pausiert, abseits | Blut, Speicher des Servers (`-logStats`) | unverändert nach 30 min, Speicher wächst nicht weiter | ±0,1 Punkte |

Jeder Abschnitt dauert 20 s und kommt viermal, im Wechsel gesund, pausiert, wach und `K` (geplant waren 60 s zweimal): Kurz und oft zeigt besser, ob der Rechner zwischendurch langsamer wird, und ist eher fertig. Server und Client werden in einem Lauf gemessen, L1 bis L3 und L6 also zugleich. `K` liegt dabei wie die Verwundeten und hat wie sie keine KI, sonst vergliche man die KI mit. Uhr ist `System.GetTickCount()`, denn die Zeitscheibe des Spiels endet bei 0,1 s (Fehlerkatalog V29). Server und Client laufen dabei ohne Bildgrenze, sonst sähe man die Last nicht. Zusammen rund 30 min ohne den Nutzer, der PC muss dabei in Ruhe gelassen werden.
Absolut gelten die Zahlen nur für diesen PC, auf dem Server und Client zugleich laufen. Der Vergleich gilt auch anderswo. Eine Zahl für die Netzlast gibt das Spiel nicht her, sie ist oben nur gerechnet.

### 6.6 Nachholliste (Lauf 5, allein, kein Mitspieler)

Alles, was in `docs/grenzen.md` unter "Nicht geprüft" steht und kein Netz braucht. Läuft auf dem eigenen Server von selbst.

| Fall | Aufbau | erwartet, Herkunft | erlaubt | Dauer |
|---|---|---|---|---|
| E1 | `IstPausiert`, `IstVerwundeter`, `IstGeweckt` vor dem Setzen, im Einrechnen, in der Pause, wach, geheilt, tot | wie in `docs/skript.md`, Tabelle der Aufrufe | keine | 2 min |
| E2 | `Wecke` und Verband 20 s nach `Setze` | bricht das Einrechnen ab, tot 1:22 nach dem Wecken (`docs/skript.md`, "Was nach Setze geschieht") | ±10 s | 2 min |
| E3 | Pausierter bekommt einen zweiten Fall mit `m_bPause` aus | läuft nach 5 s ohne Pause | ±1 s | 1 min |
| E4 | Szenario-Aktion auf einen Layer mit drei Slots und auf eine Liste | alle drei verwundet, im Skript so gelesen | keine | 1 min |
| E5 | `m_fEinrechnenS` 20 und 120, Tempo 0,25 | Ende nach 20 und 120 s, ein Viertel des Blutverlusts von `K` | 0 bis +2 s (ACE rechnet jede Figur nur einmal je Sekunde), ±10 % | 3 min |
| E6 | Kopf `EV_Netzwelt_Herz.conf`: NPC mit Herzstillstand für KI, `T1_Oberschenkel` | wie ein Spieler: Herzstillstand 1:23, tot 2:03 (übertragen von P1). Mit Tourniquet, Kochsalz und Wiederbelebung (sechs Figuren, ACE würfelt) überlebt ein Teil | ±5 s / ±10 s | 4 min |
| E7 | Server ohne ACE Medical Hitzones (Kopie von `mod-test/` ohne diese Abhängigkeit), alle Vorlagen wach | keine Fehlerzeile. Die Zeit ist nicht gerechnet, sie muss über 45 s liegen | - | 3 min |
| E8 | kleine Mod in `.wz/`, die `Vorlagen.conf` überschreibt | Liste im Fenster und am Marker ist die neue | keine | 3 min |
| E9 | Server startet zusätzlich mit GameMasterEnhanced, NIRE Advanced GM und Advanced Medical Interface, ein Fall wird gesetzt und geweckt | keine Fehlerzeile mit `EV_`, Werte wie ohne diese Mods (Abschnitt 2, "Andere Mods") | wie N3 | 3 min |
| E10 | Figur mit Tourniquet bekommt einen neuen Fall, der alles heilt | vermutlich bleibt das Tourniquet dran und die Region blutet nicht: volles Heilen nimmt es im Skript nicht ab (`SCR_CharacterDamageManagerComponent.c`:684-702). War schon vor Schritt 5 so | - | 1 min |

**Freiwillig, Nachtlauf, rund 2:50 h ohne den Nutzer:** die x10-Zeiten von `T1_Atemweg` (rund 66 min), `T2_Pneumothorax` (20 bis 43 min), `T3_Unterarm` (rund 99 min) und `T3_Hand` (rund 165 min).

### 6.7 Bleibt für den Missionstest des Nutzers

Nicht Teil dieses Schritts. Bis der Nutzer davon berichtet, steht es in der Doku als "nicht geprüft". Wer mag, nimmt `abend.md` als Merkzettel mit.

| Fall | Was | erwartet, Herkunft |
|---|---|---|
| M1 | ganze Mod-Liste | keine Fehlerzeile mit `EV_` im Log |
| M2 | Mitspieler bekommt `T1_Oberschenkel` über die Spielerliste und wird versorgt | wird verletzt, pausiert nicht (Schritt 3, P1), überlebt |
| M3 | derselbe Fall ohne Hilfe | tot rund 2:08 nach dem Schließen des Fensters (Schritt 3: 4,6 s + 123 s) |
| M4 | mehrere Sanitäter zugleich an einer Massenlage | geweckt wird nur, wem jemand auf 5 m nahe kommt |
| M5 | Behandeln über das Menü einer anderen Mod | weckt wie ohne dieses Menü |
| M6 | Ruckeln über eine echte Leitung, mit allen Mods und Spielern | nein |
| M7 | Defibrillator, falls in der Liste | belebt Spieler wie ohne die Mod. Nicht gelesen, die Mod ist hier nicht installiert |

### 6.8 Weggelassen

| Punkt | Grund |
|---|---|
| Brücken, Schiffe, weitere Karten | Platzsuche ist auf Arland an 3000 Plätzen gemessen. Der Rest bleibt als Hinweis in der Doku |
| künstliche Verzögerung und Paketverlust | das Spiel hat dafür keinen gefundenen Schalter, das zeigt erst der Missionstest |
| jede der 283 installierten Mods einzeln | drei mit Berührung zu unserer Mod in E9, die gespielte Liste im Missionstest |
| weglaufende Figuren aus dem Scenario Framework | nicht unsere Mod (Fehlerkatalog V32) |

## 7. Läufe

| Lauf | Inhalt | Dauer | Nutzer | Mitspieler |
|---|---|---|---|---|
| Probe | das Unsicherste: startet ein Server, kommen ein und zwei Clients hinein, laden Spielstand und Messhelfer | 15 min | 10 min, Meldung der Windows-Firewall bestätigen | 0 |
| 1 Netz | 6.1 | 12 min | 1 min für N7 | 0 |
| 2 Hand | zwei Starts: `hand` für 6.2, `meister` für 6.3 und L7, der Verlauf für G3 entsteht nebenher | 15 + 15 min | 30 min am Client | 0 |
| 3 Spielstand | 6.4 | 14 min, gemessen | - | 0 |
| 4 Leistung | 6.5 | 2 mal 17 min, L5 und L8 11 min, L9 30 min, gemessen | -, PC in Ruhe lassen | 0 |
| 5 Nachholliste | 6.6 | 23 min | 5 min für E7 | 0 |
| Nachtlauf | x10-Zeiten | 2:50 h | - | 0 |

Zusammen für den Nutzer rund 50 min, Mitspieler braucht es keine. Alle Dauern sind geschätzt. Geht Aufbau A nicht, startet er die Läufe wieder selbst in der Workbench, und die Zahlen für den eigenen Server kommen erst mit dem Ausweg aus Abschnitt 4.

In den Workshop kommt dabei nichts. Will der Nutzer die Korrekturen in seiner Mission haben, braucht es eine neue Version mit Stopp 3, sonst läuft dort 0.9.0 ohne K1.

## 8. Offen und Risiken

Das Unsicherste zuerst.

| Unsicher | Ausweg |
|---|---|
| Zwei Clients mit einem Steam-Konto: geht nicht (erprobt) | N2, N7, G5, G6 mit dem ersten Client nacheinander (beitreten, trennen, beitreten), was so nicht geht, bleibt offen |
| Speichern und Laden auf einem Server von der Platte | einmal von Hand über das Menü der Diag-Ausgabe. Erlaubt ist Speichern nur mit Missionskopf: Die Arten stehen dort in `m_eSaveTypes`, Voreinstellung alle (`SCR_MissionHeader.c`:33). **Dazu muss der Kopf eine Systemliste mit Speichersystem nennen** (`SystemsConfig`, zum Beispiel `GameMasterSystems.conf`), sonst bleibt Speichern verboten (gemessen). Die Netzwelt hat beides |
| Bekommt der Client auf dem eigenen Server Game-Master-Rechte? | Der Lauf `meister` gibt sie ihm auf dem Weg einer gewonnenen Abstimmung (`SCR_VotingEditor.c`:64-72). Ein Passwort braucht es nicht |
| Kommt ein Client ohne Klick in eine Figur (Lauf 1 und 4)? | Die Netzwelt lässt ihn von selbst einsteigen (`SCR_AutoSpawnLogic` mit Fraktion US, `SCR_AutoSpawnLogic.c`:15-87). Erprobt, geht |
| Läuft die Zeit auf einem Server ohne Spieler? Die Spielmodus-Zeit steht dann, unsere Mod nutzt die Weltzeit (`VS`:168) | steht sie auch, beginnen Marker erst mit dem ersten Spieler. Das wäre kein Fehler und kommt in die Doku |
| Messgenauigkeit: Server und Client teilen sich einen PC | Grundlast am Anfang und am Ende, zweimal messen. Ist die Streuung größer als die Grenze, gilt der Fall als nicht entschieden |
| Nach dem Laden ist die Pause weg und **niemand blutet mehr**, auch ohne unsere Mod (Probe) | Hinweis in die Doku. Für K6 heißt das: Nur die Pause zu speichern reicht nicht, die Blutung müsste neu gesetzt werden |
| Ruckler beim ersten Zivilisten trifft auch das Spiel selbst | dann bleibt es so und steht in der Doku, sofern L5 das bestätigt |

## 9. Reihenfolge

1. `ev netz`, Netzwelt, Messhelfer der Probe und K1 schreiben, gegenlesen.
2. In der Workbench übersetzen, dafür muss sie frei sein. Sie nimmt dabei auch die neue Welt in `mod-test/resourceDatabase.rdb` auf, ohne den Eintrag findet der Server sie vermutlich nicht. Dann die Probe: `ev netz start probe --ruhig`, danach `--laden` für den Spielstand.
3. Die übrigen Messhelfer, dann Lauf 1, 3, 4 und 5 ohne den Nutzer.
4. Lauf 2 mit dem Nutzer. Was sich als nötig zeigt (K2 bis K5), bauen und nur die betroffenen Fälle wiederholen.
5. `messung.md`, Stopp 2, dort auch die Entscheidung zu K6.
