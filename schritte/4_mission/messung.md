# Messung Schritt 4: Mission

Maßgeblich sind Nachmessung 2 in `EV_Messwelt4` und Geländelauf 3, beide mit dem endgültigen Code. Nur der Stillstand über 5 min stammt aus dem Messlauf. Die Handprobe steht am Ende.

## Läufe

| | Messlauf | Nachmessung 1 | Nachmessung 2 |
|---|---|---|---|
| Datum | 01.01.2027, 18:22 Uhr | 01.01.2027, 18:32 Uhr | 01.01.2027, 18:50 Uhr |
| Code | Commit `64ae52f` | Commit `7fac29f` | Commit `91b49ba` |
| Stillstand | 300 s | 60 s | 60 s |
| Ergebnis | 118 von 120 gut | 121 von 121 gut | 121 von 121 gut |
| Rohdaten in `.wz/` (nicht im Git) | `s4_messlauf1.log` | `s4_nachmessung.log` | `s4_nachmessung2.log` |

Die Geländeläufe stehen bei ML9, Rohdaten in `.wz/s4_gelaende1.log` bis `s4_gelaende3.log`.

Spiel 1.9.0.42, ACE Medical Dev 1.5.44, Core 1.5.45, Spielmodus der Workbench. Einstellungen: 71 von 71 Werten im Spiel zurückgelesen und richtig.
An der Mod geändert: nach dem Messlauf die Auswahl der Pause (`NONE`, `DISTANCE`, `TREATMENT`), nach Nachmessung 1 die Platzsuche. Auswertung: `.wz/s4_auswerten.mjs`, `.wz/s4_gelaende.mjs`.

## Massenlage (6.1)

| Fall | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| ML1 | 25 Figuren, 4 / 6 / 10 / 2 / 3 | 25, 4 / 6 / 10 / 2 / 3 | gut |
| ML1 | eine Figur je Sekunde | die letzte 24,0 s nach der ersten | gut |
| ML1 | Abstand ab 2 m, im Kreis von 20 m, am Boden ± 0,2 m | ab 2,50 m, bis 19,7 m, 0,05 m | gut |
| ML2 | Verteilung für 1 bis 40, eigene Anteile, alle Anteile 0 | 43 von 43 gleich dem Modell | gut |
| ML3 | vier verschiedene T1, T2 je 3, T3 je 5, T4 2, Tote 3 | genau so | gut |
| ML4 | 5 min ohne Spieler: kein Wert ändert sich, genau 3 tot | 300 s kein Wert geändert, 3 tot, keiner verschwunden (Messlauf) | gut |
| ML5 | 22 Lebende liegen, KI aus, jeder in eigener Gruppe | genau so | gut |
| ML6 | nur innerhalb von 5 m wach, tot nach 82 ± 5 s | nur dort, 81,9 s | gut |
| ML7 | Radius 3 m: weniger Figuren, eine Warnung, Verteilung passt | 6 von 25, 1 / 1 / 2 / 1 / 1, eine Warnung | gut |
| ML8 | kein Bild über 100 ms durch das Erzeugen | 92 ms und 22 ms. Im Messlauf 112 ms, in dem Bild legte auch der Messhelfer Figuren an | gut |

### Geländewelt auf Arland (ML9)

Erwartet: niemand im Wasser, in oder auf einem Haus, auf mehr als 30 Grad, höchstens 0,8 m über dem Gelände.

| Ort | Lauf 1, 18:36 Uhr, `7fac29f` | Lauf 2, 18:43 Uhr, `afa08c1` | Lauf 3, 18:48 Uhr, `91b49ba` |
|---|---|---|---|
| Hang, 25 Figuren | **einer auf 38,5 Grad**, bis 0,73 m | bis 25,9 Grad, bis 0,05 m, gut | bis 22,9 Grad, bis 0,05 m, gut |
| Dorf, 25 Figuren | bis 8,0 Grad, bis 0,17 m | bis 8,3 Grad, bis 0,05 m, gut | bis 5,1 Grad, bis 0,05 m, gut |
| Ufer, 25 Figuren | bis 4,6 Grad, bis 0,70 m | bis 21,0 Grad, bis 0,40 m, gut | bis 13,9 Grad, bis 0,05 m, gut |
| Nur gesucht, je 1000 Plätze | - | **zu steil: Hang 4, Dorf 4. Wasser im Umkreis von 1 m: Ufer 71** | 0 von 3000, steilste 26,5 Grad, gut |
| Längstes Bild | 90 ms | 220 ms, einmal, Ursache offen | 103 ms, bei der ersten Figur |

Keine Figur war gerutscht (Lauf 2 und 3). Eine Suche nach 25 Plätzen dauert höchstens 3 ms. Urteil nach Lauf 3: **gut**.
Das lange Bild bei der ersten Figur gab es in allen drei Läufen (90 bis 103 ms), danach in Lauf 3 keines über 50 ms. Die 220 ms aus Lauf 2 kamen nicht wieder.

**Ursache Lauf 1:** Die Suche prüfte die Neigung nur in einem Punkt. An einer Kante ist der flach, einen Meter weiter beginnt der Steilhang. Jetzt zählen Boden und Wasser auch einen Meter um den Platz, samt Mauern, Felsen und Stegen.

**Ursache Lauf 2:** Der Strahl rings um den Platz endete an der Wasseroberfläche und meldete trockenen Boden (V34). Zu steil waren einzelne Stellen zwischen zwei Strahlen, vermutlich schmale Hindernisse. Jetzt geht der Strahl bis auf den Grund, und ein Kasten von 2 m Breite über dem Platz muss frei sein.

Ob die Figur in Lauf 1 dort entstand oder hinrutschte, ist nicht festgehalten. Der Messhelfer misst die Neigung jetzt ringsum statt nur nach zwei Seiten, die Werte von Lauf 1 sind damit nicht vergleichbar.

## Marker (6.2)

| Fall | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| MV1 | neue Figur, `T2_Pneumothorax`, am Marker, pausiert bis 5 m | genau so, 0,00 m daneben | gut |
| MV2 | vorhandene Figur, `T3_Hand`, keine neue | genau so | gut |
| MV3 | falscher Name: eine Warnung, sonst nichts | genau so | gut |
| MV4 | eigener Fall, Blut 90 %, Spieler weckt nicht, `Wecke` schon | genau so. Im Messlauf kam die Pause nicht an (Fehlerkatalog V30), deshalb die neuen Namen | gut |
| MV5 | Blutverlust ein Zehntel ± 5 % | 0,000498 je s, ungebremst wären es 0,004983 | gut |

## Szenario-Aktionen (6.3)

| Fall | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| MS1, MS2, MS6 | jedes Mitglied hat den Fall, bleibt liegen, KI aus | genau so, 0,00 m Weg | gut |
| MS3 | Gruppe von 4: 1 / 1 / 2 / 0 / 0 | genau so | gut |
| MS4 | alle wach, keine Fehlerzeile | alle wach. Fehlerzeile siehe unten | gut |
| MS5 | erst beim Betreten, Verband bleibt, kein zweiter Fall | Blutung 3,74 → 0,00 → 0,00 | gut |
| MS7 | eine Warnung, sonst nichts | genau so | gut |

**Fehlerzeile beim Verlassen eines Auslösers** (`got 'void' (method 'OnActivate')`): kommt vom Spiel. Sie erscheint auch am Kontroll-Auslöser, an dem nur eine Aktion des Spiels hängt (Fehlerkatalog V31).

**Gesunde Figuren aus einem Slot laufen weg:** MS5 und MS7 liefen quer über die Testkarte, auch MS7, das die Mod nie anfasst. MS5 war in beiden Nachmessungen eine Gruppe von 2, es betrifft also auch Gruppen. Das Spiel gibt ihnen ohne eigenen Wegpunkt einen "Verteidigen". Warum sie dabei weglaufen, ist nicht geklärt (V32).
Die beiden Figuren von MS5 lagen deshalb rund 70 m neben ihrem Slot, als der Auslöser sie verwundete. Der Fall selbst stimmte.

## Game Master (6.4) und Skript (6.5)

| Fall | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| MG1 | 12 NPC 2 / 3 / 5 / 1 / 1, Abstand 8 m, Spielerfigur unverändert | genau so, Felder des Falls grau, Hinweis wie im Entwurf | gut |
| MG2 | "Gemischt" fehlt bei einem NPC | 12 Vorlagen ohne "Gemischt", bei mehreren mit | gut |
| MG3 | zurück auf "keine": nichts geändert | genau so | gut |
| MG4 | danach `T2_BeinArm` für alle 12 | 11 damit, der eine Tote aus MG1 bleibt tot | gut |
| MG5 | ändern, wecken, pausieren, heilen | genau so, geheilt steht die Figur, KI an | gut |
| SK1 | Figur sofort, Fall nach 1 s | genau so | gut |
| SK2 | `null`, eine Warnung, nichts bleibt | genau so | gut |
| SK3 | 2 / 3 / 4 / 1 / 0, alle US | genau so | gut |
| SK4 | alle wach | 10 von 10 | gut |
| SK5 | zwei Lagen: zusammen eine Figur je Sekunde | im Mittel 1,00 s, kleinste Lücke 0,75 s | gut |
| Kontrolle | Figur ohne unsere Klassen bleibt unverändert, KI an | genau so | gut |

## Handprobe

01.01.2027, 18:59 bis 19:11 Uhr, Commit `91b49ba`, durch den Nutzer nach `handprobe.md`: Beispielwelt ohne Game Master mit Trupp am Auslöser, eigene Verteilung, "Gemischt", Englisch. Rückmeldung: "Alles passt", ohne Angaben zu den einzelnen Fragen.
Log (`.wz/s4_handprobe.log`): keine Fehlerzeile unserer Skripte. Eine Ausnahme kam aus dem Script Editor der Workbench (V35), fünfmal das bekannte Kartensymbol (V27).

## Nicht geprüft

- Stillstand über 5 min mit dem endgültigen Code, dort nur 60 s. An der Pause selbst hat sich seit dem Messlauf nichts geändert
- Ursache des einen Bildes von 220 ms im Geländelauf 2, es kam nicht wieder
- echter Client, Dedicated Server, Speichern und Laden (Schritt 5)
