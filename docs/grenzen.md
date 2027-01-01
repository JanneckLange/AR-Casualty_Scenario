# Grenzen

## Womit gemessen wurde

Alle Zeiten in diesem Handbuch stammen aus Tests am 31.12.2026 und 01.01.2027: Arma Reforger 1.9.0.42, ACE Medical Dev 1.5.44, NPC im Spielmodus der Workbench. Zeiten an Spielerfiguren sind eigens genannt. Behandeln, Schießen, eine Granate, das Heilen als Game Master, die drei Reiter, "Gemischt", die Marker und der medizinische Überblick wurden zusätzlich von Hand ausprobiert.

Die Platzsuche der Massenlage ist auf Arland gemessen, an einem Hang, in einem Dorf und am Ufer: je 25 Figuren und 1000 gesuchte Plätze, keiner im Wasser, auf oder in einem Haus oder steiler als 30 Grad. Während die Figuren entstanden, dauerte das längste Bild meist bis 112 Millisekunden, in einem von sechs Läufen einmal 220.

Mit anderen ACE-Einstellungen ergeben sich andere Zeiten. Diese Werte haben den größten Einfluss:

| Einstellung | Wert im Test |
|---|---|
| `m_fBleedingRateScale` | 1,15 |
| Pneumothorax: Wahrscheinlichkeit einer Verschlechterung je Minute | 70 % |
| Pneumothorax: Lungenverlust je Verschlechterung | 22 % |
| `m_fBrainDamageRate` | 0,333 je Sekunde |
| `m_bCardiacArrestForAIEnabled` | 0 |
| Schwellen `m_fSpO2` | nicht angegeben, gelten damit als 0 |

## Nicht geprüft

- Clients, später Beitretende und Dedicated Server, auch für die Reiter und den Überblick des Game Masters. In der Workbench ist beides derselbe Rechner
- Fälle an echten Mitspielern. Gemessen ist nur die eigene Spielerfigur in der Workbench
- Missionen mit Herzstillstand für KI (`m_bCardiacArrestForAIEnabled` 1) und die Wiederbelebung von NPC
- der Betrieb ohne ACE Medical Hitzones: Die Mod verlangt es nicht, in allen Tests war es aber geladen
- verlangsamte Zeiten bis zum Tod bei `T1_Atemweg`, `T2_Pneumothorax`, `T3_Unterarm` und `T3_Hand`
- Pausen über 21 Minuten
- Speichern und Laden. In einem geladenen Spielstand legen die Marker keine neuen Verwundeten an, das ist nur im Skript gelesen
- eine einzelne Massenlage mit mehr als 25 Figuren und mehr als 75 Verwundete zugleich
- Massenlagen auf anderen Karten als Arland und der flachen Testkarte, auch auf Brücken und Schiffen
- Verträglichkeit mit anderen Mods, die in die Verletzungen eingreifen
- eine eigene oder überschriebene Liste der Vorlagen
- Nadel, Brustpflaster, Riechsalz, Tubus, Maske, Koffer, Heilstation oder Umlagern als erster Handgriff an einem Pausierten. Gemessen sind Verband, Tourniquet, Infusion, Morphin, Wiederbelebung, Kopf überstrecken und Erbrochenes entfernen
- die Aufrufe `IstPausiert`, `IstVerwundeter` und `IstGeweckt`
- ein Layer oder eine Liste als Ziel einer Szenario-Aktion. Gemessen sind Slot mit Figur, Slot mit Gruppe, einzelne Mitglieder und Marker
- `Wecke` oder eine Behandlung in der ersten Minute nach `Setze`. Gemessen sind dort Schaden und Heilen
- ein zweiter Fall ohne `m_bPause`, der eine Pause aufhebt
- der Überblick mit einem Controller
- andere Werte als 5 und 60 für `m_fEinrechnenS` und als 0.5, 0.1 und 0.02 für das Tempo
- der Überblick bei vielen Verwundeten gleichzeitig

## Bekannte Einschränkungen

**An der Mod**

- **Ein versorgter NPC bleibt liegen**, bis er vollständig geheilt wird. Seine KI bleibt so lange aus.
- **Erst in die Gruppe, dann `Setze`:** Wird ein Verwundeter danach in eine Gruppe aufgenommen, schaltet das Spiel seine KI wieder ein (im Skript gelesen, nicht gemessen).
- **Wer den Atemweg in den ersten 5 Sekunden nach `Setze` frei macht**, findet ihn danach wieder verlegt (im Skript gelesen, nicht gemessen).
- **Brennt eine Figur schon, wenn ihre Pause beginnt**, steht das Feuer mit still (im Skript gelesen, nicht gemessen). Neues Feuer weckt.
- **Wird ein Spieler pausiert**, laufen Herzschlag und Blutungseffekt auf seinem Bildschirm weiter (im Skript gelesen, nicht gemessen). Vorlagen pausieren keine Spieler.
- **Schaltet eine Mission den Schaden an einer Figur ab**, tut der Blutregler nichts, Wunden werden trotzdem gesetzt.

**An Markern und Massenlagen**

- **Der einzelne Marker sucht keinen Platz.** Die Figur entsteht genau dort, auch wenn etwas im Weg ist.
- **Feindliche NPC schießen auf wache Verwundete in Uniform**, auf Zivilisten nicht (im Skript gelesen, nicht gemessen). Deshalb entstehen ohne Angabe Zivilisten.

**Am Fenster des Game Masters**

- **Blutungstempo am Regler des Spiels:** Er ersetzt an dieser Figur die Einstellung der Mission. Die Zeiten in diesem Handbuch gelten dann nicht mehr. Dasselbe gilt für "eigene Medizinwerte" und den Regler für die Erholung.
- **Bewusstlosigkeit abschalten** tötet im Spiel jemanden, der schon bewusstlos ist (im Skript gelesen, nicht gemessen).
- **Mehrere verschiedene Figuren:** Der Hinweis zur Zeit bis zum Tod kann dann Werte verschiedener Figuren mischen. Ist dieselbe Wunde nur bei einer verbunden, gilt das Feld als verschieden und braucht einen Haken. Wer die Pause anhakt, auf "nein" stellt und den Haken wieder entfernt, sieht "Abstand" bis zum nächsten Öffnen grau.
- **Spieler aus der Spielerliste zusammen mit NPC:** Verstellst du nach der Vorlage das Blut, gilt das nur für die NPC.
- **Blutet die Figur, während das Fenster offen ist**, und stand der Blutregler schon vorher genau auf dem Wert der Vorlage, gilt das Blut, das sie beim Schließen hat.

**Am medizinischen Überblick**

- **Ist die Liste der Behandlungen voll**, kann ein neues Riechsalz oder ein neuer Verband sofort wieder herausfallen. Mitgezählt wird er trotzdem.
- **Mods, die ohne Gegenstand behandeln**, zum Beispiel an einem Krankenbett, fehlen mit ihren Verbänden in der Liste.

**Am Scenario Framework**

- **Beim Verlassen eines Auslösers steht eine Fehlerzeile im Log**, auch mit den Aktionen des Spiels. Folgen hatte sie im Test keine.
- **Gesunde Figuren aus einem `SlotAI` können weglaufen**, auch ohne Aktion dieser Mod. Warum, ist nicht geklärt. Was helfen kann, steht unter [Missionen bauen](mission.md#eigenheiten-des-spiels).
- **Patrouillen des Spiels** löschen weit entfernte Mitglieder samt ihrem Zustand (im Skript gelesen, nicht gemessen).

**An ACE**

- **Übernehmen eines Blutenden ohne eigene Figur** brach in ACE Dev mit einem Skriptfehler ab. Die Mod fängt das ab. Offen bleiben zwei seltene Fälle, beide nur im Skript gelesen: Die übernommene Figur wird in diesem Moment gelöscht, oder sie hat gar keine Vitalwerte von ACE.
- **Der Pneumothorax ist Zufall.** ACE würfelt einmal je Minute, für alle Betroffenen im selben Takt. Fünf NPC mit demselben Fall starben im Test nach 2:01 bis 3:23 Minuten.
- **Umlagern auf den Rücken kann den Atemweg verlegen**, auch ohne diese Mod. Aufwachen macht ihn nicht wieder frei.
- **Sinkende Sättigung tötet nicht**, solange die Schwellen `m_fSpO2` in der Mission fehlen. Ein verlegter Atemweg verhindert dann nur das Aufwachen.
- **Das Gehirn nimmt nur halb so schnell Schaden wie eingestellt.** Das liegt am Spiel und ACE, nicht an dieser Mod.
