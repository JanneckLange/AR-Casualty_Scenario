# Messung Schritt 1: Kern

**Ergebnis: Alle Figuren mit Sollwert (31 von 32) liegen innerhalb der erlaubten Abweichung.** Bei K3 wurde nur die Zeit notiert. Pause und Verlangsamung wirken wie geplant.

| | |
|---|---|
| Datum | 31.12.2026, 21:51 bis 22:14 Uhr, Spielmodus der Workbench |
| Spiel, ACE | 1.9.0.42, ACE Medical Dev 1.5.44, Core 1.5.45 |
| Code | Commit `1c90e3f` |
| Aufbau | 32 KI-Figuren, KI aus, Pause 15 min, Werte jede Sekunde mitgeschrieben |
| Einstellungen | 71 von 71 Werten der Missionen im Spiel zurückgelesen und richtig |
| Fehlerzeilen | 0 neue, 18 bekannte des Spiels |
| Rohdaten | `.wz/messung1/lauf_21-51-36.txt` (nicht im Git), Log `logs_2026-12-31_21-51-36` |

Die erwarteten Werte und erlaubten Abweichungen standen vor dem Lauf fest (`plan.md`, Abschnitt 5). Sie waren nach der Probe neu gerechnet worden (`plan.md`, Abschnitt 10).

## Kern (entscheidet über "Fertig")

Oberschenkel schwer, Blut 75 %.

| Figur | Erwartet | Gemessen | Abweichung | Urteil |
|---|---|---|---|---|
| K1 Kontrolle ohne unseren Code | tot bei 1:22 | 1:22,5 | +0,5 s | gut |
| N1 normal | tot bei 1:22 | 1:22,8 | +0,8 s, zu K1 +0,2 s | gut |
| V1 zehnfach verlangsamt | Blut 64,0 / 56,7 / 49,4 % bei 3, 5, 7 min | 64,0 / 56,6 / 49,3 % | höchstens 0,1 Punkte | gut |
| V1 | tot bei 13:19 | 13:18,6 | -0,4 s | gut |
| P1 in der Pause, 15 min | Blut 75 %, Puls 80, 9,33 kPa, unverändert | kein Wert hat sich geändert | 0 | gut |
| P1 nach dem Wecken | tot nach 1:22 | 1:22,3 | +0,3 s | gut |

## Pause hält alles an (15 min)

| Figur | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| P2 neue Wunde in der Pause | Blut steht, nach dem Wecken tot nach 0:59 | Blut steht, tot nach 0:59,2 | gut |
| P3 Blut 35 % | bewusstlos, Puls 177, 9,65 kPa, unverändert | 177,3, 9,653 kPa, unverändert | gut |
| P4a bis c bewusstlos | wacht nicht auf, erbricht nicht, Atemweg frei | alle drei unverändert | gut |
| P5 Pneumothorax | bleibt 22 % | 22 %, unverändert | gut |
| P6 Atemweg verlegt | SpO2 bleibt 97,1 % | 97,1 %, unverändert | gut |
| P7 Herzstillstand statt Tod | Gehirn 100 %, danach 10 s Vorlauf, dann 0,1665 je Sekunde | 100 %; 60 s nach dem Wecken 91,7 %, nach 120 s 81,7 % | gut |
| P8 Kochsalz | Blut bleibt 60 %, nach dem Wecken in 60 s auf 80 % | 60 %, dann 80,0 % | gut |

## Zweites Setzen, ohne zu heilen

| Figur | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| S1 Wunde kommt dazu | Atemweg bleibt verlegt, Blutung über 0 | verlegt, Blutung 7,5 | gut |
| S2 Atemweg wird frei | Atemfrequenz über 0, Sättigung nicht gefallen | 14,6, SpO2 97,1 % | gut |
| S3 Wunde wird geheilt | Blutung 0, Blut steht auch nach dem Wecken | 0, bleibt bei 75 % | gut |

## Verlangsamung

| Figur | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| V2a bis e Pneumothorax | erster Schritt nicht vor 9:00, höchstens einer bis 18:00 | drei Figuren ein Schritt bei 10:00, zwei keiner | gut |
| V3 Atemweg verlegt | SpO2 95,2 % bei 5:00, 89,4 % bei 10:00 | 95,2 / 89,4 % | gut |
| V3 frei gemacht bei 12:00 | 91,6 % nach 30 s, 95,2 % nach 60 s | 91,6 / 95,2 % | gut |
| V4 Herzstillstand statt Tod | Gehirn 91,7 % bei 10:00, 86,7 % bei 15:00 | 91,7 / 86,7 % | gut |
| V5 Kochsalz bei 3:00 | in 60 s von 64,0 auf rund 80 % | 80,2 % | gut |

## Vergleich ohne Pause

| Figur | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| K2 Blut 35 % | bewusstlos, lebt weiter | bis zum Ende (19 min) unverändert, lebt | gut |
| K3 nur bewusstlos | Zeit bis zum Aufwachen notieren | wach nach 2:15 min | notiert |
| K4a bis c Pneumothorax | tot zwischen 2:00 und 10:00, im Mittel rund 3:50 | 8:01, 2:01, 2:01, Mittel 4:01 | gut |
| K5 Atemweg verlegt | SpO2 89,4 / 73,5 / 68,6 % bei 1, 3, 5 min, lebt | 89,5 / 73,5 / 68,6 %, lebt | gut |
| K6 Herzstillstand ohne Feld | sofort tot | nach 0,8 s | gut |
| N2 Herzstillstand statt Tod | tot bei 10:11 | 10:10,6 | gut |

## Was die Messung geklärt hat

- **Halber Gehirnschaden:** Die Gehirnzone nimmt die Schadensart Hypoxie nur mit dem Faktor 0,5 an (im Spiel ausgelesen). In den Prefabs von ACE steht der Faktor nicht.
- **Pneumothorax:** ACE würfelt für alle Betroffenen im selben Minutentakt. Deshalb kamen die drei Schritte bei V2 im selben Moment.
- **Herzstillstand durch Bluten:** kam bei 24 bis 26 % Blut (K1, N1, V1, P1, P2).
- **SpO2-Schwellen:** Sie stehen mit den Einstellungen der Missionen auf 0. K5 bleibt auch unter 65 % "stabil".

## Nicht geprüft

- Die Aufrufe `Pausiere`, `SetzeZeitfaktor` und `IstPausiert` (benutzt wurden nur `Setze` und `Wecke`), dazu die Felder `m_bVorherHeilen`, `m_fSchmerz`, `m_bSpannungspneumothorax` und `m_bErbrochenes`. Nachgetragen beim Dokumentieren, nach der Freigabe von Stopp 2
- Andere Trefferzonen als Oberschenkel und Unterarm, echte Treffer und Behandlung von Hand in der Pause
- NPC mit eingeschalteter KI, eine Wiederbelebung bei "Herzstillstand statt Tod", `Wecke` während des Einrechnens, ein zweiter Fall ohne Pause
- V4 und V2 bis zum Tod (über 1 h 40 und rund 40 min), bewusst nicht gemessen
- Spieler, Clients, später Beitretende und Dedicated Server: gemessen wurden nur KI-Figuren in der Workbench
- Ob die Schadenseffekte auch auf Clients rechnen (Schritt 5)
- Pausen über 15 min, Speichern und Laden
- Heilen durch den Game Master: Unser Eintrag an der Figur bleibt dabei stehen, das kommt in Schritt 2
- Aussehen und Haltung der Figuren: Das Log sagt darüber nichts
