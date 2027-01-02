# Grenzen

## Womit gemessen wurde

Alle Zeiten in diesem Handbuch stammen aus Tests vom 31.12.2026 bis 02.01.2027 mit Arma Reforger 1.9.0.42 und ACE Medical Dev 1.5.44. Wo nichts anderes dabeisteht, waren es NPC im Spielmodus der Workbench. Behandeln, Schießen, eine Granate, das Heilen als Game Master, die drei Reiter, "Gemischt", die Marker und der medizinische Überblick wurden zusätzlich von Hand ausprobiert.

**Auf einem eigenen Server** (Dedicated Server) mit einem Spieler, beide auf demselben PC, ist gemessen:

- Wer erst nach Minuten beitritt oder aus der Ferne dazukommt, sieht Pause, Tempo und Wunden richtig, und die Figur liegt bei ihm am selben Ort.
- Näherkommen und die Behandlungen unter [Skript-Aufrufe](skript.md#pause) wecken. Die Behandlungen sind von Hand ausprobiert, nur das Tourniquet hat nach einer Korrektur ein Skript angelegt und abgenommen.
- Der Game Master kann eine Vorlage setzen, den Überblick öffnen, einen Verwundeten übernehmen und ihn wieder freigeben.
- Massenlagen mit 25 und 100 Figuren entstehen mit der voreingestellten Verteilung.
- Ohne ACE Medical Hitzones starben sieben Vorlagen nach denselben Zeiten, die vier langsamen lebten nach gut 2 Minuten noch.

Die Platzsuche der Massenlage ist auf Arland gemessen, an einem Hang, in einem Dorf und am Ufer: je 25 Figuren und 1000 gesuchte Plätze, keiner im Wasser, auf oder in einem Haus oder steiler als 30 Grad. Während die Figuren entstanden, dauerte das längste Bild in der Workbench meist bis 112 Millisekunden, in einem von sechs Läufen einmal 220.

Mit anderen ACE-Einstellungen ergeben sich andere Zeiten. Diese Werte haben den größten Einfluss:

| Einstellung | Wert im Test |
|---|---|
| `m_fBleedingRateScale` | 1,15 |
| Pneumothorax: Wahrscheinlichkeit einer Verschlechterung je Minute | 70 % |
| Pneumothorax: Lungenverlust je Verschlechterung | 22 % |
| `m_fBrainDamageRate` | 0,333 je Sekunde |
| `m_bCardiacArrestForAIEnabled` | 0 |
| Schwellen `m_fSpO2` | nicht angegeben, gelten damit als 0 |

## Leistung

Gemessen auf einem eigenen Server mit einem Spieler, beide auf demselben PC. Verglichen wurde mit gleich vielen Figuren ohne diese Mod.

- **Verwundete kosten so viel wie ohne die Mod.** Bei 25 und 75 Figuren mit derselben Wunde lag der Unterschied beim Spieler unter 2 %, beim Server bei höchstens 0,01 Millisekunden je Bild.
- **Pausierte entlasten den Server**, weil ihre KI ruht.
- **Eine Massenlage mit 100 Figuren** entstand in 99 Sekunden. Das längste Bild dauerte dabei beim Spieler 44 Millisekunden und beim Server 30. Mit 100 gesunden Zivilisten ohne die Mod waren es 48 und 25.
- **Die erste Figur nach dem Start** kostet einmal ein langes Bild von rund 45 Millisekunden, ohne die Mod genauso viel. Gemessen ist das ohne eigenen Server, der Spieler war selbst Gastgeber.
- **Der medizinische Überblick** kostet beim Game Master rund 0,6 Millisekunden je Bild, solange er offen ist. Beim Überfahren von 25 Verwundeten dauerte kein Bild länger als 12.
- **Lange Pausen brauchen keinen zusätzlichen Speicher.** Nach 30 Minuten mit 26 Figuren und ohne Spieler belegte der Server so viel wie am Anfang.

## Nicht geprüft

- mehrere Spieler oder Game Master zugleich, eine echte Internetverbindung und lange Mod-Listen, auch bei der Leistung
- Fälle an echten Mitspielern. Gemessen ist nur die eigene Spielerfigur, in der Workbench und auf einem eigenen Server
- auf einem eigenen Server: die einzelnen Felder der drei Reiter, mehrere Figuren auf einmal, "Gemischt" und Fälle über die Spielerliste. In der Workbench ging alles davon
- das Freigeben eines übernommenen Verwundeten bei schlechter Verbindung oder wenn der Game Master dabei die Verbindung verliert
- Blut auf der Kleidung bei später Beitretenden. Vermutlich sehen sie saubere Kleidung (im Skript gelesen)
- Missionen mit Herzstillstand für KI (`m_bCardiacArrestForAIEnabled` 1) mit anderen Fällen als `T1_Oberschenkel`, und die Wiederbelebung eines solchen NPC von Hand. Im Test setzte ein Skript die Herzdruckmassage
- verlangsamte Zeiten bis zum Tod bei `T1_Atemweg`, `T2_Pneumothorax`, `T3_Unterarm` und `T3_Hand`
- Pausen über 30 Minuten
- mehr als 100 Verwundete zugleich
- Massenlagen auf anderen Karten als Arland und der flachen Testkarte, auch auf Brücken und Schiffen
- andere Mods, die in die Verletzungen eingreifen, auch ein Defibrillator. Mit GameMasterEnhanced, NIRE Advanced GM und Advanced Medical Interface, jeweils einzeln geladen, rechnete ein eigener Server im Test dasselbe wie ohne sie. Ihre Fenster neben denen dieser Mod sind nicht geprüft, ebenso, ob eine Behandlung über das Menü einer anderen Mod weckt
- eine eigene Liste der Vorlagen im Fenster des Game Masters. Auf dem Server gilt sie
- das Abnehmen eines Tourniquets durch einen Spieler ohne eigenen Server. Auf einem eigenen Server [geht es an Lebenden nicht](#auf-eigenen-servern), per Skript weckt es
- der Überblick mit einem Controller
- andere Werte als 5, 20, 60 und 120 für `m_fEinrechnenS` und als 0.5, 0.25, 0.1 und 0.02 für das Tempo

## Bekannte Einschränkungen

### An der Mod

- **Ein versorgter NPC bleibt liegen**, bis er vollständig geheilt wird. Seine KI bleibt so lange aus.
- **Ein Tourniquet bleibt dran**, wenn die Figur einen neuen Fall bekommt, auch wenn er sie vorher heilt. Eine neue Wunde an diesem Bein oder Arm blutet dann nicht.
- **Erst in die Gruppe, dann `Setze`:** Wird ein Verwundeter danach in eine Gruppe aufgenommen, schaltet das Spiel seine KI wieder ein (im Skript gelesen, nicht gemessen).
- **Wer den Atemweg in den ersten 5 Sekunden nach `Setze` frei macht**, findet ihn danach wieder verlegt (im Skript gelesen, nicht gemessen).
- **Brennt eine Figur schon, wenn ihre Pause beginnt**, steht das Feuer mit still (im Skript gelesen, nicht gemessen). Neues Feuer weckt.
- **Wird ein Spieler pausiert**, laufen Herzschlag und Blutungseffekt auf seinem Bildschirm weiter (im Skript gelesen, nicht gemessen). Vorlagen pausieren keine Spieler.
- **Schaltet eine Mission den Schaden an einer Figur ab**, tut der Blutregler nichts, Wunden werden trotzdem gesetzt.

### Beim Laden eines Spielstands

Das betrifft nur Spielstände, die mit Verwundeten gespeichert und wieder geladen werden. Ein normaler Start der Mission, Beitreten und Verlassen gehören nicht dazu.

- **Pause und Verlangsamung sind weg.** Blutmenge und Wunden bleiben, nur Tote liegen ohne Wunden da.
- **Niemand blutet mehr**, auch Figuren nicht, die diese Mod nie berührt hat. Pneumothorax und angelegte Tourniquets sind ebenfalls weg.
- **Wache Verwundete aus Markern stehen auf**, und ihre KI läuft wieder. Bewusstlose und Tote bleiben liegen.
- **Marker legen keine neuen Verwundeten an** und kennen ihre alten nicht mehr. `Wecke()` am Marker wirkt dann nicht.

Starte eine solche Mission deshalb neu, statt einen Spielstand zu laden. Nicht geprüft ist das Laden mit Figuren, die der Game Master oder eine Szenario-Aktion verletzt hat.

### Auf eigenen Servern

- **Ein Tourniquet lässt sich an Lebenden nicht abnehmen.** Das Spiel bietet "Tourniquet entfernen" an, es geschieht aber nichts, auch nicht an NPC, die diese Mod nie berührt hat. An Toten geht es. Gemessen ist das an wachen und an pausierten NPC.
- **Verliert der Game Master seine eigene Figur, während er einen Verwundeten steuert**, und bekommt er sofort eine neue, bleibt der Verwundete nach dem Freigeben stehen. Seine Pause läuft weiter. Im Test wurde die eigene Figur gelöscht, mit einer getöteten ist es nicht gemessen.

### An Markern und Massenlagen

- **Der einzelne Marker sucht keinen Platz.** Die Figur entsteht genau dort, auch wenn etwas im Weg ist.
- **Feindliche NPC schießen auf wache Verwundete in Uniform**, auf Zivilisten nicht (im Skript gelesen, nicht gemessen). Deshalb entstehen ohne Angabe Zivilisten.

### Am Fenster des Game Masters

- **Blutungstempo am Regler des Spiels:** Er ersetzt an dieser Figur die Einstellung der Mission. Die Zeiten in diesem Handbuch gelten dann nicht mehr. Dasselbe gilt für "eigene Medizinwerte" und den Regler für die Erholung.
- **Bewusstlosigkeit abschalten** tötet im Spiel jemanden, der schon bewusstlos ist (im Skript gelesen, nicht gemessen).
- **Mehrere verschiedene Figuren:** Der Hinweis zur Zeit bis zum Tod kann dann Werte verschiedener Figuren mischen. Ist dieselbe Wunde nur bei einer verbunden, gilt das Feld als verschieden und braucht einen Haken. Wer die Pause anhakt, auf "nein" stellt und den Haken wieder entfernt, sieht "Abstand" bis zum nächsten Öffnen grau.
- **Spieler aus der Spielerliste zusammen mit NPC:** Verstellst du nach der Vorlage das Blut, gilt das nur für die NPC.
- **Blutet die Figur, während das Fenster offen ist**, und stand der Blutregler schon vorher genau auf dem Wert der Vorlage, gilt das Blut, das sie beim Schließen hat.

### Am medizinischen Überblick

- **Ist die Liste der Behandlungen voll**, kann ein neues Riechsalz oder ein neuer Verband sofort wieder herausfallen. Mitgezählt wird er trotzdem.
- **Mods, die ohne Gegenstand behandeln**, zum Beispiel an einem Krankenbett, fehlen mit ihren Verbänden in der Liste.

### Am Scenario Framework

- **Beim Verlassen eines Auslösers steht eine Fehlerzeile im Log**, auch mit den Aktionen des Spiels. Folgen hatte sie im Test keine.
- **Gesunde Figuren aus einem `SlotAI` können weglaufen**, auch ohne Aktion dieser Mod. Warum, ist nicht geklärt. Was helfen kann, steht unter [Missionen bauen](mission.md#eigenheiten-des-spiels).
- **Patrouillen des Spiels** löschen weit entfernte Mitglieder samt ihrem Zustand (im Skript gelesen, nicht gemessen).

### An ACE

- **Übernehmen eines Blutenden ohne eigene Figur** brach in ACE Dev mit einem Skriptfehler ab. Die Mod fängt das ab. Offen bleiben zwei seltene Fälle, beide nur im Skript gelesen: Die übernommene Figur wird in diesem Moment gelöscht, oder sie hat gar keine Vitalwerte von ACE.
- **Der Pneumothorax ist Zufall.** ACE würfelt einmal je Minute, für alle Betroffenen im selben Takt. Fünf NPC mit demselben Fall starben im Test nach 2:01 bis 3:23 Minuten.
- **Umlagern auf den Rücken kann den Atemweg verlegen**, auch ohne diese Mod. Aufwachen macht ihn nicht wieder frei.
- **Sinkende Sättigung tötet nicht**, solange die Schwellen `m_fSpO2` in der Mission fehlen. Ein verlegter Atemweg verhindert dann nur das Aufwachen.
- **Das Gehirn nimmt nur halb so schnell Schaden wie eingestellt.** Das liegt am Spiel und ACE, nicht an dieser Mod.
