# Messung Schritt 3: Oberfläche

Maßgeblich ist der Messlauf. Die Proben davor stehen in `stand.md`, die Handprobe am Ende dieser Datei.

## Messlauf

| | |
|---|---|
| Datum | 01.01.2027, 16:39 bis 16:51 Uhr, Spielmodus der Workbench, Texte auf Deutsch |
| Spiel, ACE | 1.9.0.42, ACE Medical Dev 1.5.44, Core 1.5.45 |
| Code | `mod/` wie in Commit `6ca1cf0`, `mod-test/` wie im Commit dieser Datei |
| Aufbau | bei 66 von 66 Figuren lief die KI vor dem Setzen |
| Einstellungen | 71 von 71 Werten der Missionen im Spiel zurückgelesen und richtig |
| Ergebnis | 157 Prüfungen, 157 gut, 0 nicht |
| Fehlerzeilen | 0 von unseren Skripten. 3 andere: das Kartensymbol in der Werkzeugleiste des Spiels, zwei vom Larynxtubus aus ACE |
| Zeilen der Mod im Log | 2, beides berechtigte Warnungen vor frühem Tod (M2 und F5) |
| Rohdaten | `.wz/roh_logs_2027-01-01_16-38-45.txt` (nicht im Git), Auswertung `.wz/probe2_auswerten.mjs` |

**Nach dem Lauf geändert, nur die Auswertung:** U4 stand zuerst als Abweichung da (liegt nach 31 s). Im Log stand er bis zur Freigabe um 16:46:40,979 und lag 0,035 s später. Die Auswertung rechnete mit der geplanten Zeit und übersah diese Zeile um Hundertstelsekunden. Sie misst jetzt ab der Freigabezeile, erlaubt sind weiter 2 s. Mit Probe 2 gegengerechnet: dort 1,01 s.

### Kontrollen (6.1)

| Fall | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| K1 | nie ein Eintrag, nichts geändert | 7 Zeilen, KI zuletzt 1 | gut |
| K1 | KI bleibt an | 1 | gut |
| K2 | K1: 29 Felder von uns | K1 anzahl=34 eigene=29 reiter= Character.conf EV_Verwundung.conf EV_Wunden.conf EV_Zustand.conf | gut |
| K2 | K2: 29 Felder von uns | K2 anzahl=34 eigene=29 reiter= Character.conf EV_Verwundung.conf EV_Wunden.conf EV_Zustand.conf | gut |
| K2 | K2Fahrzeug: 0 Felder von uns | K2Fahrzeug anzahl=3 eigene=0 reiter= Vehicle.conf Entity.conf | gut |
| K2 | K2Gruppe: 0 Felder von uns | K2Gruppe anzahl=2 eigene=0 reiter= Group.conf | gut |
| K2 | K2Szenario: 0 Felder von uns | K2Szenario anzahl=40 eigene=0 reiter= Time.conf Weather.conf PlayableFactions.conf GameSettings.conf GlobalEntitySettings.conf GameSettings.conf GlobalEntitySettings.conf | gut |
| K3 | tot 82 ± 5 s nach dem Wecken | 82.2 | gut |
| K4 | nach dem Freigeben KI an, kein Eintrag | ki=1 eintrag=0 haltung=0 | gut |

### Fenster am NPC (6.2)

| Fall | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| F1 | Puls 80, 9,33 kPa, 97,1 % | 80.0; 9.332; 97.149 | gut |
| F1 | pausiert bis 5 m | pause=1 abstand=5 | gut |
| F1 | tot 82 ± 5 s nach dem Wecken | 81.9 | gut |
| F2 | 13 Prüfungen, zum Beispiel: T1_Oberschenkel | alles wie Vorlagen.conf | alle 13 gut |
| F3 | Blut 100 %, nur Oberschenkel | 1.0000 LThigh:0.3 | gut |
| F4 | nichts geändert | eintrag=0 blut=1.0000 keine | gut |
| F5 | 17 Zonen reihum, Pause von Hand | Head:0.8 Neck:0.6 Chest:0.3 Abdomen:0.8 Hips:0.6 LArm:0.3 RArm:0.8 LForearm:0.6 RForearm:0.3 LHand:0.8 RHand:0.6 LThigh:0.3 RThigh:0.8 LCalf:0.6 RCalf:0.3 LFoot:0.8 RFoot:0.6 | gut |
| F6 | nur der linke Unterarm heil, sonst nichts | Blut 1.0000 → 1.0000, Blutung 209.99 → 202.51, pause=1 | gut |
| F7 | gesund 50 %, kein Eintrag | 0.5000 eintrag=0 | gut |
| F7 | pausiert 50 %, Pause bleibt | 0.5000 pause=1 | gut |
| F8 | 30 % ohne, dann der Stand davor mit Spannung | 0.3/0 → 0.3/1 (dazwischen würfelt ACE) | gut |
| F9 | erst Zunge, dann beides | 10 → 11, verlegt 5.0 s nach dem Bestätigen | gut |
| F10 | bewusstlos | 1 | gut |
| F10 | Feld steht auf Ja und ist grau | 1/0/0/0 | gut |
| F11 | Stärke 0,75, Puls 117,5 ± 1 | 0.750; 117.5 | gut |
| F12 | 2 min fest bei 56,1 ± 1 % | 56.1 %, 1 Stand in 3 Zeilen, Pause 31.0 s nach dem Wecken | gut |
| F13 | geweckt höchstens 0,5 s nach 9 m, vorher nicht | 0.15 s durch S | gut |
| F13 | Abstand vorher rund 12 m | 11.95 m | gut |
| F14 | F14 nach 180 s: 64 ± 1 % | 64.0 | gut |
| F15 | F15a nach 60 s: 56.4 ± 1 % | 56.9 | gut |
| F15 | F15b nach 60 s: 74.3 ± 0.5 % | 74.3 | gut |
| F16 | Infusion läuft weiter, am Ende 85 ± 1 % | vor dem Fenster 63.1, 12 s danach 65.4, am Ende 85.0 | gut |
| F17 | F17a 50 %, Wunde bleibt | 0.4978 LHand:0.8 | gut |
| F17 | F17b 50 %, Wunde bleibt | 0.4963 RForearm:0.8 | gut |
| F17 | F17c 50 %, Wunde bleibt | 0.4978 LFoot:0.8 | gut |
| F18 | T2_BeinArm | alles wie Vorlagen.conf | gut |
| F18 | T2_BeinArm | alles wie Vorlagen.conf | gut |
| F18 | T2_BeinArm | alles wie Vorlagen.conf | gut |
| F19 | 16 Prüfungen, zum Beispiel: F19Hals: 22 ± 1 s | 21.8 unter=1 | alle 16 gut |
| F20 | nichts gesetzt | eintrag=0 blut=1.0000 keine | gut |
| F20 | Überblick ohne Antwort | UEBERBLICK F20 da=1 antwort=0 | gut |
| M1 | M1a unverändert | true true | gut |
| M1 | M1b unverändert | true true | gut |
| M1 | M1c unverändert | true true | gut |
| M2 | M2a | LArm:0.3 | gut |
| M2 | M2b | LArm:0.3 | gut |
| M2 | M2c | Chest:0.6 LArm:0.3 | gut |
| M3 | nichts geändert | eintrag=0 | gut |
| M3b | Haken mit der Vorlage gesetzt, nach dem Zurücknehmen wie vorher | EV_FaktorAttribut:x/1/0/0 EV_VerlangsamungAttribut:x/1/0/0 EV_AbstandAttribut:x/1/0/0 EV_PauseAttribut:x/1/0/0 EV_TotAttribut:0/0/1/1 EV_VorlageAttribut:0/0/1/1 | gut |

### Spielerfigur (6.3)

| Fall | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| P1 | ist für ACE ein Spieler | SPIELERFIGUR P1 ace=1 gesteuert=1 zeit=158.885 | gut |
| P1 | Herzstillstand 82 ± 5 s | 83.5 | gut |
| P1 | tot 122 ± 10 s | 123.3 | gut |
| P1 | Blut 75 %, keine Pause | 0.75 pause=0 | gut |
| P2 | 2 min keine Änderung | 1 Stand in 3 Zeilen, Blut 0.75 | gut |
| P2 | Herzstillstand 82 ± 5 s nach dem Wecken | 83.0 | gut |
| P3 | aus dem Herzstillstand gesund, kein Eintrag | vorher Puls 0.0, danach eintrag=0 blut=0.9999 bewusstlos=0 keine | gut |
| P4 | je Feld wie am NPC | 0.7998 ptx=0.3/1 zunge=1 bew=1 schmerz=0.500 faktor=0.1 pause=0 LForearm:0.8 | gut |
| P5 | tot, Leiche da | tot=1, TOD bei 628.0, noch da bei 676 s | gut |
| P6 | NPC pausiert, Spieler nicht | NPC 1, Spieler 0, LForearm:0.6 LCalf:0.6 | gut |
| P6 | beide 85 % Blut | NPC 0.8500, Spieler 0.8396, blutet schon | gut |
| P7 | nur festhalten | blut=0.9999 LForearm:0.6 eintrag=1 blutung=7.47 | gut |

### Übernahme (6.4)

| Fall | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| U1 | Werte stehen, danach KI aus, liegt, Pause bleibt | 1 Stand in 2 Zeilen, ki=0 haltung=2 leben=0 pause=1 | gut |
| U2 | Werte stehen, danach KI aus, liegt, Pause bleibt | 1 Stand in 2 Zeilen, ki=0 haltung=2 leben=1 pause=1 | gut |
| U3 | Werte stehen, danach KI aus, liegt, Pause bleibt | 1 Stand in 2 Zeilen, ki=0 haltung=2 leben=0 pause=1 | gut |
| U4 | im Stehen freigegeben, liegt nach höchstens 2 s | stand, liegt 0.04 s danach (Messpunkt je 1 s), ki=0 | gut |

### Anzeige, Verlangsamung, Verlauf (6.5)

| Fall | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| A1 | gestoppt, Pause bleibt | Blutung 18.31 → 0.00, pause=1 | gut |
| A1 | neue Blutung steht | Blutung 14.95, Blut 0.7500 → 0.7500, pause=1 | gut |
| A1 | geheilt, kein Eintrag | eintrag=0 blut=0.9999 | gut |
| A2 | bei Figuren keine der fünf Zeilen | 19 Figuren, 15 Zeilen | gut |
| A2 | beim Fahrzeug 16 Zeilen, Gesundheit dabei (wie in Probe 1) | 16 | gut |
| A3 | 18 Prüfungen, zum Beispiel: F1 bei 133 s wie am Server | größter Abstand 0 | alle 18 gut |
| A3b | K1: kurze Ansicht | K1 groesse=270x105 sichtbar=1 kurz=1 staende=0 | gut |
| A3b | A3b: kurze Ansicht | A3b groesse=270x138 sichtbar=1 kurz=1 staende=6 | gut |
| A3b | Schmerz: kurze Ansicht | Schmerz groesse=270x138 sichtbar=1 kurz=1 staende=41 | gut |
| A3b | Schmerz: große Ansicht | Schmerz groesse=487x363 sichtbar=1 kurz=0 staende=47 | gut |
| A3b | Gesund2: große Ansicht | Gesund2 groesse=487x363 sichtbar=1 kurz=0 staende=40 | gut |
| A3b | F14: große Ansicht | F14 groesse=487x363 sichtbar=1 kurz=0 staende=39 | gut |
| A4 | 18 Prüfungen, zum Beispiel: F1 bei 133 s | F1 panel=276 bild=1643x882 panel_x=151..376 y=143..625 imBild=1 ueberblick_x=384..871 y=143..457 imBild=1 zuBreit=keine | alle 18 gut |
| L1 | nach dem Tourniquet Tempo 1, Blut sinkt ≥ 0,2 %/s | vorher 0.1, danach 1, 2 min später 1, 0.25 %/s | gut |
| L2 | Verband weckt, gleich Tempo 1 | geweckt bei 68.0, Tempo 1 | gut |
| L3 | bleibt 1/10 nach Morphin und Kochsalz | 0.1 0.1 0.1 0.1 | gut |
| V1 | bei 0:30 56 ± 1 %, in der Pause kein Stand | 7 → 7 → 12 Stände, Blut 75 72 69 66 63 60 57 54 51 47 45 41 | gut |
| V2 | 121 Stände nach 11 min | 121 von 133 | gut |
| V3 | jede Behandlung einmal, am richtigen Ort | 0@3 1@4 1@5 2@-1 3@-1 5@-1 | gut |
| V3 | Zeitpunkt ± 5 s | 1@5 vor 89 s, 1@4 vor 79 s, 0@3 vor 69 s, 5@-1 vor 35 s, 3@-1 vor 29 s, 2@-1 vor 24 s | gut |
| V3 | Kochsalz und CPR | 70 s: 1/1, 90 s cpr 0 | gut |
| V4 | Verlauf ab der Blutung, kein Eintrag, nach dem Heilen gelöscht | Tempo immer 1: true; V4 da=1 zeit=68.8844 aufgenommen=9 staende=9 eintrag=0 blut=100 99 98 97 97 97 97 97 97  / V4 da=0 zeit=78.8852 | gut |
| V5 | Hoehepunkt ab 15 ± 5 s | 15 | gut |
| V5 | LaesstNach ab 36 ± 5 s | 37 | gut |
| V5 | KlingtAus ab 88 ± 5 s | 90 | gut |
| V5 | Keine ab 118 ± 5 s | 120 | gut |
| V5 | Verlauf beginnt mit dem Ende des Einrechnens (bei 8 s) | 10 Stände bei 54 s | gut |
| V5 | Gesunder: Verlauf beginnt mit der Gabe (bei 18 s) | 40 Stände bei 217 s | gut |
| V6 | Riechsalz steht nach dem Tod in der Liste | tot=1 2 | gut |
| V7 | 16 Einträge, 4 weggefallen, kein Riechsalz, kein Verband an Brust oder Kopf | 16, 4 | gut |

### Sonstiges

| Fall | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| S | ist für ACE ein Spieler | SPIELERFIGUR S ace=1 gesteuert=1 zeit=293.884 | gut |
| Texte | kein Schlüssel unübersetzt, Sprache de_de | 31 Zeilen | gut |

### Nicht geprüft

- Mehrspieler: echter Client, Dedicated Server
- P7 über den Lauf hinaus: ob die Wunde blutet, wenn der Schaden wieder an ist

## Handprobe

01.01.2027, 16:55 bis 17:02 Uhr, auf Deutsch, durch den Nutzer. Fragen und Antworten stehen in `handprobe.md`. Hier zählt sein Urteil, gemessen wurde dabei nichts.

| Was | Ergebnis | Urteil |
|---|---|---|
| Drei Reiter an einem und an mehreren NPC, Vorlagen, Wunden | "gut alleine und mehree" | gut |
| Hinweis bei zu frühem Tod | erscheint, der Satz mit den 45 s soll weg | **geändert**, siehe unten |
| Überblick, auch an den Rändern | "passt" | gut |
| Verlangsamten verbinden | läuft danach normal | gut |
| Verwundeten übernehmen, aufstehen, zurück | legt sich wieder hin | gut |
| Reiter aus der Spielerliste | da | gut |
| Texte auf Deutsch und Englisch | "alles gut" | gut |
| Log | keine Fehlerzeile unserer Skripte, Karte ohne Fehler (V09). Neunmal das Kartensymbol des Spiels | gut |

**Danach geändert:** Der Hinweis lautet jetzt nur noch "Stirbt ohne Hilfe voraussichtlich nach rund 22 s." ("Will probably die after about 22 s without help."). Gerechnet wird unverändert. Geprüft im Nachtrag.

## Nachtrag: gekürzter Hinweis und Schutz vor dem ACE-Absturz

01.01.2027, 17:07 bis 17:10 Uhr (`logs_2027-01-01_17-07-06`), durch den Nutzer. `EV_AceSchutz.c` liegt jetzt in der Mod statt in der Testwelt (V11), der Code ist derselbe wie im Messlauf.

| Was | Ergebnis | Urteil |
|---|---|---|
| Ohne eigene Figur einen wartenden, blutenden Verwundeten übernehmen | "Sieht gut aus", im Log kein `NULL pointer` | gut |
| Hinweis bei Hals "schwer" | "Sieht gut aus" | gut |
| Log | keine Fehlerzeile unserer Skripte. Der Nutzer hat zwei fremde gemeldet: Kartensymbol des Spiels, fehlendes Material am Larynxtubus von ACE (V27) | gut |

Dass wirklich ohne eigene Figur übernommen wurde, steht nicht im Log, es beruht auf der Anleitung. Gemessen ist dieser Fall im Messlauf (U3, `eigeneFigur=0`).
