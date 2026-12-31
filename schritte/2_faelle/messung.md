# Messung Schritt 2: Fälle

Bisher sind die beiden Proben gelaufen. Der Messlauf steht noch aus.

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
