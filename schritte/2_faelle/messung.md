# Messung Schritt 2: Fälle

Bisher ist nur Probe 1 gelaufen. Der Messlauf steht noch aus.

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
| W1 nach dem Wecken | tot nach 1:40 ± 5 s | 1:40,3 | gut |
| M1 Morphin, 5 min Pause | 300 s jünger als bei M1k, ± 1 s | 145,1 s gegen 445,1 s, also 300,0 s | gut |
| M1 Wirkung | steht in der Pause | Linderung in der Pause fest bei 0,786, bei M1k sinkt sie weiter | gut |
| A1 Kleidung | in der Pause nicht blutiger | 118 von Anfang bis Ende der Pause, danach steigend | gut |

**Was die Probe nicht zeigt:** Einzeln erzeugte Figuren haben im Spiel keine laufende KI, der Messhelfer hat sie nicht eingeschaltet. Ob ein Wacher liegen bleibt, dessen KI vorher lief, ist damit **nicht geprüft**. Ab Probe 2 läuft die KI bei allen Verwundeten vor dem Setzen, A1 und A2 stehen dazu in einer eigenen Gruppe. Die Kontrollfigur `HK` legt sich genauso hin, behält aber ihre KI.

`ForceStance` (Figur HC) hat an der Haltung nichts geändert und ist damit kein Ausweg. `SetStanceChange` (Figur HB) wirkt nach höchstens 1 s.
