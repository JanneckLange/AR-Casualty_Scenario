# Vorlagen

Zwölf fertige Fälle. Jeder legt nur Verletzungen fest, wie es weitergeht, rechnet ACE.

Gesetzt werden sie vom [Game Master](game-master.md), über die Marker einer [Mission](mission.md) oder [per Skript](skript.md). Die Kennung in der ersten Spalte ist der Name für Marker und Skripte.

## Was die Helfer vorfinden

| Kennung | Verletzung | Bewusstsein | Puls | Mittlerer Blutdruck | Atmung je min | SpO2 |
|---|---|---|---|---|---|---|
| `T1_Oberschenkel` | linker Oberschenkel schwer, Blut 75 % | wach | 80 | 70 mmHg | 15 | 97 % |
| `T1_BauchArm` | Bauch schwer, linker Oberarm leicht, Blut 80 % | wach | 80 | 75 mmHg | 15 | 97 % |
| `T1_Bauch` | Bauch mittel, Blut 75 % | wach | 80 | 70 mmHg | 15 | 97 % |
| `T1_Huefte` | Hüfte schwer, Blut 75 % | wach | 80 | 70 mmHg | 15 | 97 % |
| `T1_Spannung` | Spannungspneumothorax 22 %, Brust mittel, Blut 85 % | wach | 88 | 40 mmHg | 19 | 93 % |
| `T1_Atemweg` | Atemweg durch die Zunge verlegt, Kopf mittel, Blut 85 % | bewusstlos | 80 | 79 mmHg | 0 | 97 % |
| `T2_Pneumothorax` | Pneumothorax 22 %, Brust leicht, Blut 90 % | wach | 88 | 93 mmHg | 19 | 95 % |
| `T2_BeinArm` | linker Unterschenkel und linker Unterarm mittel, Blut 85 % | wach | 80 | 79 mmHg | 15 | 97 % |
| `T3_Unterarm` | linker Unterarm leicht, Blut 100 % | wach | 80 | 93 mmHg | 15 | 97 % |
| `T3_Hand` | linke Hand leicht, Blut 100 % | wach | 80 | 93 mmHg | 15 | 97 % |
| `T4_Mehrfach` | Brust, Bauch, linker Oberschenkel, linker Oberarm und Kopf leicht, Spannungspneumothorax 44 %, Blut 85 % | bewusstlos | 103 | 46 mmHg | 26 | 89 % |
| `Tot` | Kopf und Brust schwer | tot | - | - | - | - |

"Leicht", "mittel" und "schwer" heißt: Die Trefferzone steht auf 80, 60 oder 30 %. Jede Wunde blutet.

Die Klassen folgen der Sichtung: **T1** sofort, **T2** dringend, **T3** leicht, **T4** kaum zu retten. Das deutsche Spiel zeigt sie als SK I bis SK IV, das englische als T1 bis T4. Sie helfen beim Auswählen und beim [Verteilen](mission.md#verteilung) auf viele Figuren. An der Figur steht keine Klasse, gesichtet wird nach Befund.

Ein Toter bleibt liegen: Das Spiel räumt Leichen sonst nach 10 Minuten weg, diese nicht. Wer erst später stirbt, wird wie üblich weggeräumt.

## Wie lange ohne Hilfe

Zeit ab dem Wecken bis zum Tod, gemessen an NPC. Sie gilt für die Einstellungen unter [Grenzen](grenzen.md#womit-gemessen-wurde).

| Kennung | Normal | Verlangsamt, Faktor 0.1 |
|---|---|---|
| `T1_Oberschenkel` | 1:22 min | 13:18 min |
| `T1_BauchArm` | 0:54 min | 8:35 min |
| `T1_Bauch` | 1:40 min | 16:17 min |
| `T1_Huefte` | 0:58 min | 9:20 min |
| `T1_Spannung` | 1:33 min | 15:07 min |
| `T1_Atemweg` | 6:35 min | nicht gemessen |
| `T2_Pneumothorax` | 2:01 bis 3:23 min | nicht gemessen |
| `T2_BeinArm` | 2:00 min | 19:38 min |
| `T3_Unterarm` | 9:53 min | nicht gemessen |
| `T3_Hand` | 16:27 min | nicht gemessen |
| `T4_Mehrfach` | 0:51 und 0:54 min | 8:12 min |

Beim Pneumothorax würfelt ACE, deshalb streut die Zeit: Die Spanne stammt von fünf NPC, im Mittel waren es 2:43 Minuten. Rechnerisch sind bis zu 4:18 Minuten möglich.

Kein Fall starb ohne Behandlung früher als 45 Sekunden nach dem Wecken. Neue Treffer verkürzen die Zeit natürlich.

## Hinweise für Ausbilder

- **T4 ist zu retten, wenn sofort jemand nur für ihn da ist.** Nötig sind Nadel, Brustpflaster, fünf Verbände und danach Infusionen. Im Test überlebten alle, bei denen die Hilfe spätestens 13 Sekunden nach dem Wecken begann. Bei Beginn nach 40 Sekunden starben beide.
- **Das Brustpflaster gehört bei T4 gleich nach die Nadel.** Solange es fehlt, würfelt ACE jede Minute neu, ob die Lunge weiter zusammenfällt. Das kann auch einen gut versorgten Verwundeten töten.
- **Auch ein geretteter Bewusstloser braucht Aufsicht.** Im Test erbrach einer 3 Minuten nach dem Wecken und lag danach mit verlegtem Atemweg da.
- **Wer einen Bewusstlosen auf den Rücken dreht, kann dabei seinen Atemweg verlegen.** Das macht ACE, im Test bei 14 von 32 Versuchen, und es bleibt auch nach dem Aufwachen so. Danach also die Atmung prüfen und wenn nötig den Kopf überstrecken, solange er bewusstlos ist.
- **Der Koffer (Medical Kit) geht erst, wenn nichts mehr blutet.** Der erste Handgriff an einem Blutenden ist der Verband. Mit den Einstellungen im Test heilt der Koffer außerdem nur bis 50 %, an leichten und mittleren Wunden geht er also nicht.
- **Nur bewusstlos gesetzt heißt nicht für immer bewusstlos.** Ohne weitere Ursache wachte ein NPC nach rund 2:15 Minuten von selbst auf.

## Eigene Fälle

**Per Skript**, ohne Datei: eine neue `EV_Verwundung` oder eine Vorlage mit geänderten Feldern, siehe [Skript-Aufrufe](skript.md).

**Am Marker:** unter `m_EigenerFall`, mit den Feldern aus der Tabelle unten, siehe [Missionen bauen](mission.md).

**In der Liste:** Alle Vorlagen stehen in `Configs/EV/Vorlagen.conf`. Ein eigenes Addon kann die Datei in der Workbench überschreiben (Rechtsklick im Resource Browser, "Override in ..."). Das ist der übliche Weg des Spiels. Auf einem eigenen Server galt im Test eine überschriebene Liste mit einem zusätzlichen Fall und einem geänderten Blutwert. Im Fenster des Game Masters ist das **nicht geprüft**.

| Feld | Bedeutung |
|---|---|
| `m_sKennung` | Name für Marker und Skripte, ohne Leerzeichen, nur einmal vergeben. Nicht nötig bei `m_EigenerFall` |
| `m_sTitel`, `m_eKlasse` | Name und Klasse für die Auswahl des Game Masters. Die Klasse steht dort von selbst davor und bestimmt, zu welchem Anteil der Fall in einer Verteilung zählt. Nicht nötig bei `m_EigenerFall` |
| `m_aWunden` | Trefferzone und Zustand je Wunde |
| `m_fBlut` | Blut, 1 = voll. Nicht unter 0.27: Im Test blieb das Herz bei 24 bis 26 % stehen |
| `m_fPneumothorax`, `m_bSpannungspneumothorax` | Lungenverlust, mit oder ohne Spannung |
| `m_bZungeVerlegt`, `m_bErbrochenes` | Atemweg verlegt |
| `m_bBewusstlos`, `m_fSchmerz` | Bewusstlosigkeit, Schmerz von 0 bis 1 |
| `m_bTot` | tot |

In derselben Datei steht unter `m_Verteilung` die Voreinstellung der [Verteilung](mission.md#verteilung).

Eigene Fälle können ohne Hilfe schneller tödlich sein als 45 Sekunden, eine schwere Wunde am Hals zum Beispiel nach rund 31 Sekunden. Liegt es am Blutverlust, steht eine Warnung mit `[Casualty Scenario]` im Log, und der Game Master sieht einen Hinweis im Fenster.
