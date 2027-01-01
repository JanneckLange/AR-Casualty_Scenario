# Schritt 2: Handprobe

Kommt erst nach Probe 1, Probe 2 und dem Messlauf. Dauer rund 15 min. Zeiten musst du nicht stoppen, der Lauf schreibt jede Sekunde mit.
Vorher stellt Claude in der Testwelt `m_eLauf HANDPROBE` ein und startet die Workbench neu.

## Beginn

1. `Worlds/EV/EV_Messwelt.ent` öffnen, Spielmodus starten, rund eine Minute warten, bis alle liegen.
2. Als Game Master den stehenden Sanitäter vor der ersten Reihe rechts anklicken, "Take control". Er hat Verbände, Nadeln, Brustpflaster, Kochsalz, Tourniquets und Morphin.
   Lässt er sich nicht übernehmen, brich ab und schreib mir: Dann stelle ich den Lauf um.

Alle Verwundeten sind pausiert und wachen durch Näherkommen **nicht** auf, nur durch Behandlung. Einzige Ausnahme: der rechte in der zweiten Reihe, bleib ihm bis Teil 2 mindestens 6 m fern.

## 1. Vorderste Reihe, von links: Weckt jeder Handgriff?

| Figur | Handgriff | Lief er normal? | Anmerkung |
|---|---|---|---|
| 1 | Verband am linken Oberschenkel | ja | im Log: geweckt, Blutung aus |
| 2 | Kochsalz | ja | im Log: geweckt, Blut lief nach. Ohne Verband nach 2:30 min verblutet, das ist richtig so |
| 3 | Medical Kit | nein, falsche Figur | Der Koffer heilt in den Missionen nur bis 50 % (`m_fMedicalKitMaxHealScaled`), die Wunden hier stehen bei 60 %. Mit zwei Verbänden geweckt, Blutung aus. Der Koffer ist **noch nicht geprüft**, nachholen an einer schweren Wunde |
| 4 | Kopf überstrecken | ja | im Log: geweckt, Atemweg frei |
| 5 | Erbrochenes entfernen | ja | im Log: geweckt, Atemweg frei |

## 2. Zweite Reihe: zwei Schwerstverletzte retten

Beide haben dieselben Verletzungen. Beim linken läuft die Zeit ab deinem ersten Handgriff: Behandle ihn so schnell du kannst und so, wie du es für richtig hältst.
Der rechte liegt 16 m weiter und wacht auf, sobald du näher als 5 m bist, wie im Einsatz. Lauf zügig hin. Bei ihm setz das Brustpflaster gleich nach der Nadel und verbinde erst danach: Laut Rechnung ist das bei schnellem Beginn der sicherste Weg.

"Überlebt" heißt hier: Er blutet nicht mehr und hat kein Loch in der Lunge mehr. Bewusstlos bleibt er vermutlich, und nach einigen Minuten kann er erbrechen. Das ist ACE.

| Figur | Überlebt? | Kam es dir zu leicht, richtig oder unmöglich vor? |
|---|---|---|
| links | ja, wurde wach | im Log: Verbände zuerst, Nadel nach 50 s, Pflaster nach 58 s, tiefstes Blut 66,8 %, wach nach 3:07 |
| rechts | ja, wurde wach | im Log: erster Verband 13 s nach dem Wecken, Nadel nach 30 s, Pflaster nach 37 s, tiefstes Blut 50,7 %, wach nach 4:09 |

## 3. Dritte Reihe: sichten, nur anschauen und untersuchen

Nicht behandeln. Welche Klasse würdest du geben? Die Auflösung nennt Claude danach.

| Figur von links | T1, T2, T3, T4 oder tot | Woran erkannt? |
|---|---|---|
| 1 | "t1 nur leicht" | |
| 2 | "t4" | "heavy bleeding und spannungspneumo" |
| 3 | "tot" | |
| 4 | "t3 oder 2" | "heavy bleeding" |
| 5 | "t3" | "pneumo offen" |

Auflösung: T3 Unterarm, T4, tot, T1 Hüfte, T2 Pneumothorax. Der Nutzer hat nach Schwere gezählt (T1 leicht bis T4 schwerst), er kannte die Reihenfolge nicht. So gelesen hat er jeden Befund richtig erkannt: leicht, schwerst, tot, schwere Blutung, offener Pneumothorax.

## 4. Letzte Reihe: als Game Master heilen

Sanitäter verlassen, die Figur anklicken und heilen. Steht sie auf und verhält sich wie ein gesunder Soldat?

Antwort: ja.

## 5. Ansehen

- Liegen die wachen Verwundeten glaubhaft? **Ja.**
- Ist Blut auf der Kleidung? Auch beim Toten? **Ja.**
- Auf eine pausierte Figur schießen: Wirkt der Treffer, und bleibt sie danach in der Pause? **Nicht getestet** (Abbruch). Neue Vorgabe: Jeder Schaden soll die Pause beenden.
- Unsere Verwundeten haben in ACE keinen Schmerz, weil die Vorlagen keinen setzen. Fehlt dir das beim Untersuchen, oder ist es dir recht? **Recht**, Schmerz ist nur bei Spielern in der Anzeige wichtig.

Mit Esc beenden und kurz schreiben, was auffiel.
