# Messung Schritt 2: Fälle

Gelaufen sind beide Proben, der Messlauf, die Handprobe und der Lauf zum Nachtrag (Schaden beendet die Pause). Maßgeblich sind die letzten drei am Ende dieser Datei.

## Probe 1

| | |
|---|---|
| Datum | 31.12.2026, 23:58 bis 01.01.2027, 0:06 Uhr, Spielmodus der Workbench |
| Spiel, ACE | 1.9.0.42, ACE Medical Dev 1.5.44, Core 1.5.45 |
| Code | Commit `6ef5241` |
| Einstellungen | 71 von 71 Werten der Missionen im Spiel zurückgelesen und richtig |
| Systeme | alle von ACE vorhanden, `EV_VerwundeteSystem` läuft |
| Fehlerzeilen | 0 neue, 18 bekannte des Spiels |
| Rohdaten | `.wz/roh_logs_2026-12-31_23-56-59.txt` (nicht im Git) |

| Figur | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| A1 wach, 5 min Pause | liegt, bewegt sich höchstens 0,5 m | liegt nach höchstens 1 s, 0,00 m in der Pause | gut, **aber ohne laufende KI** |
| A1 nach dem Wecken | tot nach 1:22 ± 5 s | 1:22,3 | gut |
| A2 bewusstlos | wacht nach rund 2:15 auf, bleibt liegen, KI bleibt aus | 2:15, liegt bis zum Ende (weitere 4:15), KI aus | gut |
| W1 Spieler auf 6 m, dann 4 m | erst Pause, dann geweckt nach höchstens 0,5 s, Ereignis nennt den Spieler | 10 s Pause, dann nach 0,18 s, nennt den Spieler | gut |
| W1, der Spieler geht nach 5 s wieder weg | die Pause setzt nicht wieder ein | Zeit läuft bis zum Tod normal weiter | gut |
| W1 nach dem Wecken | tot nach 1:40 ± 5 s | 1:40,3 | gut |
| M1 Morphin, 5 min Pause | 300 s jünger als bei M1k, ± 1 s | 145,1 s gegen 445,1 s, also 300,0 s | gut |
| M1 Wirkung | steht in der Pause | in 5 min Pause ändert sich kein Wert: Linderung 0,786, Puls 68,3, 10,15 kPa. Bei M1k sinkt die Linderung auf 0,745 | gut |
| M1 nach dem Wecken | macht da weiter, wo es stand | 2 s später Puls 68,1 und 10,13 kPa, wie M1k im selben Alter der Gabe | gut |
| A1 Kleidung | in der Pause nicht blutiger | 118 von Anfang bis Ende der Pause, danach steigend | gut |

**Was Probe 1 nicht zeigt:** Einzeln erzeugte Figuren haben im Spiel keine laufende KI, der Messhelfer hat sie nicht eingeschaltet. Ob ein Wacher liegen bleibt, dessen KI vorher lief, ist damit **nicht geprüft**. Ab Probe 2 läuft die KI bei allen Verwundeten vor dem Setzen, A1 und A2 stehen dazu in einer eigenen Gruppe. Die Kontrollfigur `HK` legt sich genauso hin, behält aber ihre KI.

`ForceStance` (Figur HC) hat an der Haltung nichts geändert und ist damit kein Ausweg. `SetStanceChange` (Figur HB) wirkt nach höchstens 1 s.

## Probe 2

| | |
|---|---|
| Datum | 01.01.2027, 0:11 bis 0:22 Uhr, Spielmodus der Workbench |
| Code | Commit `1ca1b5a` |
| Aufbau | 40 Figuren, bei 36 von 36 lief die KI vor dem Setzen |
| Einstellungen | 71 von 71 richtig |
| Fehlerzeilen | 0 neue, 18 bekannte des Spiels |
| Rohdaten | `.wz/roh_logs_2027-01-01_00-06-55.txt` (nicht im Git) |

| Figur | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| HK Kontrolle, KI läuft weiter | - | liegt nach 1 s, steht nach weiteren 2 s wieder auf | zeigt: Ohne Abschalten der KI bleibt niemand liegen |
| A1 KI lief vorher | liegt, höchstens 0,5 m, KI aus | liegt nach höchstens 1 s, 0,00 m in 5 min, KI aus | gut |
| A1 nach dem Wecken | tot nach 1:22 ± 5 s | 1:22,6 | gut |
| A2 bewusstlos | wacht nach rund 2:15 auf, bleibt liegen, KI bleibt aus | 2:15, liegt weitere 7 min, KI aus | gut |
| A3 Sanitäter in der Gruppe | niemand behandelt | 5 min Pause ohne eine Änderung, Sanitäter bleibt stehen | gut |
| A3k ohne unsere Klassen | der Sanitäter kommt | da nach 4 s, Blutung aus nach höchstens 10 s | gut, A3 zählt also |
| W1 6 m, dann 4 m | Pause, dann nach höchstens 0,5 s geweckt | 0,17 s, tot nach 1:40,7 | gut |
| W2 Radius 0, Spieler auf 1 m | bleibt in der Pause | keine Änderung in 9 min | gut |
| W3 NPC auf 1 m | bleibt in der Pause | keine Änderung in 9 min | gut |
| W4 Spieler daneben bewusstlos | bleibt in der Pause | keine Änderung in 1 min, dann per Skript geweckt | gut |
| W5a Verband | weckt, Blutung 0 | sofort, 18,3 auf 0 | gut |
| W5b Tourniquet | weckt, Blutung 0 | sofort, 18,3 auf 0,02 (Rest ist von ACE so gewollt) | gut |
| W5c Kochsalz | weckt, Blut steigt | sofort, 60 auf 85 % | gut |
| W5d Morphin | weckt, Schmerz sinkt | sofort, Stärke 0,75 auf 0 nach höchstens 30 s, Puls 117 auf 67 | gut |
| W6 Wiederbelebung | weckt | sofort | gut |
| M1 gegen M1k | 300 s jünger, ± 1 s | 300,0 s | gut |
| E1 Sperrzeit nach dem Erbrechen | bleibt stehen, ± 1 min | am Ende 406 s, gerechnet 406 s | gut |
| C1 Kleidung | in der Pause nicht blutiger | 121 über die ganze Pause, danach steigend | gut |
| R1 `Pausiere`, `Wecke` | 56,7 %, tot bei 4:22 ± 5 s | 56,5 %, 4:22,7 | gut |
| R2 `SetzeZeitfaktor` | 47,5 % (± 1), tot bei 3:37 ± 5 s | 47,4 %, 3:37,2 | gut |
| R3 vorher heilen | nur eine Blutung, 3,7 | 3,74 | gut |
| R3b dieselbe Zone zweimal | tot nach 1:22 ± 5 s | 1:21,9 | gut |
| R4 Schmerz 50 % | Puls 105 | Puls 117,5, 18,3 kPa, bleibt | **Erwartung war falsch**, siehe unten |
| R5 Erbrochenes | Atemfrequenz 0, SpO2 steht | wie erwartet, sinkt erst nach dem Wecken | gut |
| R6 Treffer in der Pause | Blut steht, zweiter Treffer tötet | wie erwartet | gut |
| R7a bis c | erstes Erbrechen nicht vor 9:00 | keines bis 9:19 | gut |
| F1 `FullHeal` in der Pause | gesund, KI an | steht auf, KI an, 8 min unverändert | gut |
| F2 `FullHeal` beim Einrechnen | Atemweg bleibt frei | frei bis zum Ende | gut |
| X1 Hals schwer | Warnung im Log | Warnung "nach rund 22 s", tot nach 0:30,6 | gut |
| H1 T4, Beginn 0:10 | überlebt, tiefstes Blut rund 50 %, am Ende 75 % | 49,7 und 74,7 %, Pneumothorax 0 | gut |
| H1b T4 mit zwei Würfen, Pflaster früh | überlebt, tiefstes Blut 42 % (± 3) | 42,3 % | gut |
| H2 T4, Beginn 0:40 | tot bei 1:10 ± 5 s | 1:00,9 | **Erwartung war unvollständig**, siehe unten |
| H3 T1, ein Verband | überlebt, 48,8 % | 48,8 % | gut |

**R4:** ACE rechnet die Schmerzstärke mit zwei Schwellen, die in der Rechnung fehlten. Mit ihnen ergeben sich genau 0,75 und Puls 117,5. Modell und Beschreibung des Felds sind berichtigt, der Wert, den die Mod setzt, bleibt.

**H2:** ACE würfelte 60 s nach dem Wecken eine neue Spannung (10 %). Für diesen Ausgang ergibt die Rechnung 1:01. Für den Messlauf stehen beide Ausgänge in `plan.md`.

H1 erbrach 3 min nach dem Wecken und lag am Ende noch bewusstlos mit verlegtem Atemweg da (SpO2 67 %). Das ist ACE, nicht die Mod: Auch ein geretteter T4 braucht weiter Aufsicht.

## Messlauf

| | |
|---|---|
| Datum | 01.01.2027, 0:45 bis 1:08 Uhr, Spielmodus der Workbench |
| Spiel, ACE | 1.9.0.42, ACE Medical Dev 1.5.44, Core 1.5.45 |
| Code | Commit `e1b3270` |
| Aufbau | 67 Figuren, bei 60 von 60 lief die KI vor dem Setzen |
| Einstellungen | 71 von 71 richtig |
| Fehlerzeilen | 0 neue, 18 bekannte des Spiels |
| Rohdaten | `.wz/roh_logs_2027-01-01_00-25-28.txt` (nicht im Git), Auswertung `.wz/messlauf_auswerten.mjs` |

### Vorlagen

Beim Auffinden stimmen bei allen Puls, Blutdruck, SpO2 und Bewusstsein, und in der Pause (1 min, beim Pneumothorax bis 1:48) ändert sich kein Wert. Zeiten ab dem Wecken, ohne Hilfe:

| Vorlage | Tot, erwartet | Gemessen | Tot x10, erwartet | Gemessen | Urteil |
|---|---|---|---|---|---|
| `T1_Oberschenkel` | 1:22 | 1:22,6 | 13:19 | 13:18 | gut |
| `T1_BauchArm` | 0:54 | 0:54,3 | 8:35 | 8:35 | gut |
| `T1_Bauch` | 1:40 | 1:39,8 | 16:18 | 16:17 | gut |
| `T1_Huefte` | 0:58 | 0:58,3 | 9:20 | 9:20 | gut |
| `T1_Spannung` | 1:34 | 1:32,7 | 15:07 | 15:07 | gut |
| `T1_Atemweg` | 6:35 | 6:34,9 | 65:22 | nicht gemessen | gut |
| `T2_Pneumothorax` | 2:01 bis 4:18 | 2:01, 2:13, 2:37, 3:23, 3:23 | 29:01 bis 42:35 | nicht gemessen | gut |
| `T2_BeinArm` | 2:00 | 2:00,0 | 19:38 | 19:38 | gut |
| `T3_Unterarm` | 9:53 | 9:53,1 | 98:29 | nicht gemessen | gut |
| `T3_Hand` | 16:27 | 16:27,4 | 164:07 | nicht gemessen | gut |
| `T4_Mehrfach` | 0:52 | 0:51,2 und 0:54,3 | 8:12 | 8:12 | gut |
| `Tot` | liegt nach 16 min noch da | liegt nach 22:40 min noch da | - | - | gut |

Gemessene Werte beim Auffinden, in der Pause:

| Vorlage | Puls | Mittlerer Blutdruck | Atmung je min | SpO2 | Bewusstsein |
|---|---|---|---|---|---|
| `T1_Oberschenkel` | 80 | 9,33 kPa (70 mmHg) | 14,6 | 97,1 % | wach |
| `T1_BauchArm` | 80 | 9,95 kPa (75 mmHg) | 14,6 | 97,1 % | wach |
| `T1_Bauch` | 80 | 9,33 kPa (70 mmHg) | 14,6 | 97,1 % | wach |
| `T1_Huefte` | 80 | 9,33 kPa (70 mmHg) | 14,6 | 97,1 % | wach |
| `T1_Spannung` | 88 | 5,31 kPa (40 mmHg) | 18,7 | 92,6 % | wach |
| `T1_Atemweg` | 80 | 10,58 kPa (79 mmHg) | 0,0 | 97,1 % | bewusstlos |
| `T2_Pneumothorax` | 88 | 12,35 kPa (93 mmHg) | 18,7 | 94,7 % | wach |
| `T2_BeinArm` | 80 | 10,58 kPa (79 mmHg) | 14,6 | 97,1 % | wach |
| `T3_Unterarm` | 80 | 12,44 kPa (93 mmHg) | 14,6 | 97,1 % | wach |
| `T3_Hand` | 80 | 12,44 kPa (93 mmHg) | 14,6 | 97,1 % | wach |
| `T4_Mehrfach` | 103 | 6,19 kPa (46 mmHg) | 26,0 | 88,7 % | bewusstlos |

**Der früheste Tod einer Vorlage liegt bei 0:51,2, also über den 45 s.**
Beim Pneumothorax liegt das Mittel der fünf bei 2:43, gerechnet waren rund 3:12. Mit fünf Figuren ist das noch Zufall: In rund 10 % solcher Fünfergruppen fällt es so niedrig aus (`.wz/ptx_mittel.mjs`).

Kontrollen ohne unsere Klassen: `KB` 1:40,4 (erwartet 1:40), `KH` 0:58,9 (0:58), `KT` nach 10:01 min weggeräumt (10 min).

### Alles Übrige

| Figur | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| A1 | liegt, höchstens 0,5 m, KI aus; tot nach 1:22 | 0,00 m in der Pause, KI aus, 1:22,1 | gut |
| A2 | wacht nach rund 2:15 auf, bleibt liegen | 2:16, liegt bis zum Ende (weitere 19 min), KI aus | gut |
| A3, A3k | niemand behandelt; ohne uns kommt der Sanitäter | 5 min keine Änderung, tot nach 2:00,5; ohne uns verbunden | gut |
| HK | - | steht trotz Hinlegen wieder auf, weil die KI läuft | Kontrolle |
| W1 | bei 4 m nach höchstens 0,5 s geweckt, tot nach 1:40 | 0,22 s, 1:40,1 | gut |
| W2, W3 | bleiben in der Pause | 21 min keine Änderung | gut |
| W4 | bleibt neben dem Bewusstlosen in der Pause | keine Änderung in 1 min | gut |
| W5a bis d, W6 | Behandlung weckt und wirkt | sofort; Blutung 0 und 0,02, Blut auf 85 %, Puls 117 auf 67 | gut |
| M1 gegen M1k | 300 s jünger, ± 1 s | 300,0 s, Puls und Blutdruck in der Pause fest | gut |
| E1 | Sperrzeit bleibt stehen | nach dem nächsten Minutentakt 535 s, gerechnet 535 s | gut |
| C1 | Kleidung in der Pause nicht blutiger | 118 über die ganze Pause, danach steigend | gut |
| R1, R2 | tot bei 4:22 und 3:37 | 4:21,9 und 3:37,5 | gut |
| R3, R3b | nur noch die neue Blutung; tot nach 1:22 | 3,74; 1:22,4 | gut |
| R4 | Puls 117,5, 18,3 kPa | 117,5, 18,27 kPa | gut |
| R5, R6 | Atmung 0; Blut steht trotz Treffer | wie erwartet | gut |
| R7a bis c | erstes Erbrechen nicht vor 9:00 | 19:01, die anderen nie in 21:40 | gut |
| F1, F2 | gesund, KI an; Atemweg frei | beides bis zum Ende | gut |
| X1 | Warnung im Log | Warnung "rund 22 s", bei keiner Vorlage eine | gut |
| H1 | überlebt, tiefstes Blut 50 %, am Ende 75 % | 49,6 und 74,6 % | gut, mit Glück (siehe unten) |
| H1b | überlebt, tiefstes Blut 42 % | 42,3 % | gut |
| H2 | tot bei 1:10, oder 1 s nach neuer Spannung | 1:00,3 | **Erwartung war unvollständig** |
| H3 | überlebt, 48,8 % | 48,8 % | gut |

**H2:** Die Figur wachte 0,2 s vor einem Wurf von ACE auf. Der hob den Pneumothorax auf 66 %, der nächste nach einer Minute auf den Höchstwert, und das ist in ACE sofort Herzstillstand. Dass es so war, ist aus Zeitpunkt und Skript geschlossen (`ACE_Medical_PneumothoraxJob.c`:33 bis 43), der letzte Messwert davor lag bei 66 %.
H2 zeigt weiter, was sie zeigen soll: Bei Beginn nach 40 s stirbt T4. Den Ausgang "am Blutverlust bei 1:10" hat kein Lauf gezeigt, er ist **nicht gemessen**.

**H1** lag genauso und hatte beim zweiten Wurf Glück (27 %). Daraus folgt für die Spieler: Bei T4 gehört das Brustpflaster gleich nach die Nadel. Die Zahlen dazu stehen berichtigt im Mod-Plan, Abschnitt 7.

### Nicht geprüft

- x10-Zeiten von Atemweg, Pneumothorax, Unterarm und Hand (freiwilliger Langlauf)
- Koffer (Medical Kit) als erster Handgriff an einem Pausierten, siehe Nachtrag
- Mehrspieler mit getrenntem Server

## Handprobe

01.01.2027, 1:15 bis 1:26 Uhr, Commit `43f5aa0`, durch den Nutzer. Seine Antworten stehen in `handprobe.md`, die Zeiten aus `.wz/roh_logs_2027-01-01_01-11-46.txt` (`.wz/handprobe_auswerten.mjs`).

| Frage | Ergebnis | Urteil |
|---|---|---|
| Weckt jeder Handgriff? | Verband, Kochsalz, Kopf überstrecken, Erbrochenes entfernen: geweckt, Wirkung tritt ein | gut |
| Medical Kit | nicht benutzbar: Der Koffer heilt in den Missionen nur bis 50 %, die Wunden der Figur standen bei 60 % | **nicht geprüft**, falsche Figur gewählt |
| T4 retten | beide gerettet und wach geworden, tiefstes Blut 66,8 und 50,7 % | gut |
| Dauer der Handgriffe | im Mittel 9,6 und 8,5 s (angenommen waren 8 s) | Annahme passt |
| Sichten | alle fünf Befunde richtig erkannt. Die Nummern T1 bis T4 waren nicht bekannt, gezählt wurde nach Schwere | gut |
| Heilen als Game Master | steht auf, KI an, Werte normal | gut |
| Aussehen | liegt glaubhaft, Blut auf der Kleidung, auch beim Toten | gut |
| Auf Pausierte schießen | nicht getestet | **nicht geprüft** |

Die linke T4-Figur war in der Pause mit Radius 0, ihre Zeit begann mit dem ersten Verband. Die rechte wachte durch Näherkommen auf und zeigt den Fall im Einsatz.

**Abbruch am Ende:** `NULL pointer` in `SCR_RoleSelectionMenu.InitMapPlain`, einer Klasse des Spiels. Der Testwelt fehlt eine Karte. Unsere Klassen kommen in der Aufrufkette nicht vor.

Die rechte T4-Figur hatte nach dem Aufwachen einen verlegten Atemweg. Die Ursache steht unten im Nachtrag: Sie wurde kurz davor gedreht.

## Nachtrag: Schaden beendet die Pause

| | |
|---|---|
| Datum | 01.01.2027, 1:52 bis 1:59 Uhr, Spielmodus der Workbench |
| Spiel, ACE | 1.9.0.42, ACE Medical Dev 1.5.44, Core 1.5.45 |
| Code | Commit `c14d01a` |
| Einstellungen | 71 von 71 richtig, KI vor dem Setzen an bei 31 von 31 |
| Rohdaten | `.wz/roh_logs_2027-01-01_01-50-30.txt`, Auswertung `.wz/nachtrag_auswerten.mjs` |

| Figur | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| S1 Schuss | geweckt im selben Moment, tot nach 0:35 ± 5 s | geweckt, Ereignis nennt den Verursacher, tot nach 0:35,9 | gut |
| S2 Aufprall, S3 Feuer | geweckt im selben Moment | beide geweckt, tot nach 1:22,4 | gut |
| S3b anhaltendes Feuer | geweckt, Zone wird schlechter | geweckt, Zone nach 7 s von 100 auf 64 % | gut |
| S9 Treffer in die Weste | geweckt | geweckt | gut |
| S4, S4b Treffer beim Einrechnen | läuft sofort und nach 5 s, Atemweg verlegt | nach 20 und 5 s, Atemweg verlegt | gut |
| S4c Aufprall beim Umfallen | bleibt in der Pause | bleibt, Zone sinkt auf 94 % | gut |
| S5a bis c Umfallen | bleiben 5 min in der Pause | über 6 min alle Werte gleich | gut |
| S6, S6b bewusstlos gemacht | bleiben in der Pause | bleiben, bewusstlos | gut |
| S7, S7b verlangsamt | laufen mit 0,1 weiter | 0,1 | gut |
| S8 tödlicher Treffer | tot | sofort tot | gut |
| SK ohne Treffer | tot nach 1:22 ± 5 s | 1:22,7 | gut |

S4c, S5 und S6 zeigen nur, dass nichts falsch weckt. Dass die Regel beim Aufprall gebraucht wird, zeigt der Vergleich von S4c mit S2.

**Von Hand, durch den Nutzer:**

| Handgriff | Ergebnis |
|---|---|
| Schuss ins Bein | geweckt, tot nach 54 s (Bauchwunde und Schuss zusammen) |
| Schuss in die Weste | geweckt, lebt |
| Granate neben zwei Pausierte | beide im selben Moment geweckt, tot nach 3 und 42 s. Die erste Granate flog zu weit und weckte niemanden |
| Koffer | erst nach dem Verbinden möglich, dann ging er. Geweckt hat in beiden Fällen schon der Verband |

**Nicht geprüft:** ob der Koffer als erster Handgriff weckt. Das Spiel lässt ihn nur zu, wenn nichts blutet, bei unseren Vorlagen mit Wunden kommt das nicht vor.

**Atemweg nach dem Aufwachen:** 16-mal mit und 16-mal ohne unsere Klassen aufgeweckt, auf dem Rücken liegend: kein einziges Mal danach verlegt, und das Aufwachen selbst ändert die Lage nicht. Die Vermutung aus der Handprobe stimmt so also nicht. Aus dem Skript: Verlegen kann ACE den Atemweg nur beim Umlagern (`ACE_Medical_Reposition`), unsere Klassen tun es nur beim Setzen eines Falls. **Geklärt:** Der Nutzer hatte `Retten2` kurz vor dem Aufwachen gedreht (Antwort vom 01.01.2027). ACE würfelt dabei den Atemweg neu und räumt ihn beim Aufwachen nicht wieder frei. Im Lauf zum Nachtrag verlegte das Drehen auf den Rücken den Atemweg mit unseren Klassen 8-mal von 16, ohne sie 6-mal von 16. Es liegt also an ACE, an der Mod ist nichts zu ändern.

**Drei Fehlerzeilen vor Beginn** (`SCR_MapMarkerManagerComponent`, Klasse des Spiels): In der Testwelt stand die Karte hinter dem Spielmodus. Reihenfolge getauscht, noch nicht wieder gelaufen.
