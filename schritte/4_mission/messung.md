# Messung Schritt 4: Mission

Maßgeblich sind die Nachmessung in `EV_Messwelt4` und, nur für den Stillstand über 5 min, der Messlauf davor. Der Geländelauf (ML9) muss nach einer Korrektur wiederholt werden.

## Läufe

| | Messlauf | Nachmessung |
|---|---|---|
| Datum | 01.01.2027, 18:22 Uhr | 01.01.2027, 18:32 Uhr |
| Code | Commit `64ae52f` | Commit `7fac29f` |
| Stillstand | 300 s | 60 s |
| Ergebnis | 118 von 120 gut | 121 von 121 gut |
| Rohdaten in `.wz/` (nicht im Git) | `s4_messlauf1.log` | `s4_nachmessung.log` |

Die Geländeläufe stehen bei ML9, Rohdaten in `.wz/s4_gelaende1.log` und `s4_gelaende2.log`.

Spiel 1.9.0.42, ACE Medical Dev 1.5.44, Core 1.5.45, Spielmodus der Workbench. Einstellungen: 71 von 71 Werten im Spiel zurückgelesen und richtig.
Zwischen Messlauf und Nachmessung hat sich an der Mod nur die Auswahl der Pause geändert (`NONE`, `DISTANCE`, `TREATMENT`). Auswertung: `.wz/s4_auswerten.mjs`, `.wz/s4_gelaende.mjs`.

## Massenlage (6.1)

| Fall | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| ML1 | 25 Figuren, 4 / 6 / 10 / 2 / 3 | 25, 4 / 6 / 10 / 2 / 3 | gut |
| ML1 | eine Figur je Sekunde | die letzte 24,0 s nach der ersten | gut |
| ML1 | Abstand ab 2 m, im Kreis von 20 m, am Boden ± 0,2 m | ab 2,03 m, bis 20,0 m, 0,05 m | gut |
| ML2 | Verteilung für 1 bis 40, eigene Anteile, alle Anteile 0 | 43 von 43 gleich dem Modell | gut |
| ML3 | vier verschiedene T1, T2 je 3, T3 je 5, T4 2, Tote 3 | genau so | gut |
| ML4 | 5 min ohne Spieler: kein Wert ändert sich, genau 3 tot | 300 s kein Wert geändert, 3 tot, keiner verschwunden (Messlauf) | gut |
| ML5 | 22 Lebende liegen, KI aus, jeder in eigener Gruppe | genau so | gut |
| ML6 | nur innerhalb von 5 m wach, tot nach 82 ± 5 s | nur dort, 81,9 s | gut |
| ML7 | Radius 3 m: weniger Figuren, eine Warnung, Verteilung passt | 8 von 25, 1 / 2 / 3 / 1 / 1, eine Warnung | gut |
| ML8 | kein Bild über 100 ms durch das Erzeugen | 96 ms und 28 ms. Im Messlauf 112 ms, in dem Bild legte auch der Messhelfer Figuren an | gut |

### Geländewelt auf Arland (ML9)

Erwartet: niemand im Wasser, in oder auf einem Haus, auf mehr als 30 Grad, höchstens 0,8 m über dem Gelände.

| Ort | Lauf 1, 18:36 Uhr, `7fac29f` | Lauf 2, 18:43 Uhr, `afa08c1` |
|---|---|---|
| Hang, 25 Figuren | **einer auf 38,5 Grad**, bis 0,73 m | bis 25,9 Grad, bis 0,05 m, gut |
| Dorf, 25 Figuren | bis 8,0 Grad, bis 0,17 m | bis 8,3 Grad, bis 0,05 m, gut |
| Ufer, 25 Figuren | bis 4,6 Grad, bis 0,70 m | bis 21,0 Grad, bis 0,40 m, gut |
| Nur gesucht, je 1000 Plätze | - | **zu steil: Hang 4, Dorf 4. Wasser im Umkreis von 1 m: Ufer 71** |
| Längstes Bild | 90 ms | 220 ms, einmal, Ursache offen |

Keine Figur war gerutscht (Lauf 2). Eine Suche nach 25 Plätzen dauert höchstens 2 ms. Urteil: **noch nicht gut**, Lauf 3 steht aus.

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
| MV5 | Blutverlust ein Zehntel ± 5 % | 0,000498 je s, ungebremst wären es 0,004985 | gut |

## Szenario-Aktionen (6.3)

| Fall | Erwartet | Gemessen | Urteil |
|---|---|---|---|
| MS1, MS2, MS6 | jedes Mitglied hat den Fall, bleibt liegen, KI aus | genau so, 0,00 m Weg | gut |
| MS3 | Gruppe von 4: 1 / 1 / 2 / 0 / 0 | genau so | gut |
| MS4 | alle wach, keine Fehlerzeile | alle wach. Fehlerzeile siehe unten | gut |
| MS5 | erst beim Betreten, Verband bleibt, kein zweiter Fall | Blutung 3,74 → 0,00 → 0,00 | gut |
| MS7 | eine Warnung, sonst nichts | genau so | gut |

**Fehlerzeile beim Verlassen eines Auslösers** (`got 'void' (method 'OnActivate')`): kommt vom Spiel. Sie erscheint auch am Kontroll-Auslöser, an dem nur eine Aktion des Spiels hängt (Fehlerkatalog V31).

**Gesunde Figuren aus einem Slot laufen weg:** MS5 und MS7 liefen quer über die Testkarte, auch MS7, das die Mod nie anfasst. MS5 war in der Nachmessung eine Gruppe von 2, es betrifft also auch Gruppen. Das Spiel gibt ihnen ohne eigenen Wegpunkt einen "Verteidigen". Warum sie dabei weglaufen, ist nicht geklärt (V32).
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
| SK5 | zwei Lagen: zusammen eine Figur je Sekunde | im Mittel 1,00 s, kleinste Lücke 0,73 s | gut |
| Kontrolle | Figur ohne unsere Klassen bleibt unverändert, KI an | genau so | gut |

## Nicht geprüft

- ML9 mit der zum zweiten Mal verbesserten Platzsuche, dazu ML1, ML7 und ML8, die dieselbe Suche benutzen
- Beispielwelt `EV_Beispielwelt` und das Aussehen der Marker in der Workbench (Handprobe, `handprobe.md`)
- Auslöser mit gesunden Figuren, die an ihrem Slot stehen geblieben sind
- neue Texte auf Englisch im Spiel
- echter Client, Dedicated Server, Speichern und Laden (Schritt 5)
