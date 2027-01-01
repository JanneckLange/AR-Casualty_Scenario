# Grenzen

## Womit gemessen wurde

Alle Zeiten in diesem Handbuch stammen aus Tests am 31.12.2026 und 01.01.2027: Arma Reforger 1.9.0.42, ACE Medical Dev 1.5.44, NPC im Spielmodus der Workbench. Behandeln, Schießen, eine Granate und das Heilen als Game Master wurden zusätzlich von Hand ausprobiert.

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

- Clients, später Beitretende und Dedicated Server
- Fälle an Spielerfiguren, also auch `m_bPauseNurNpc`
- Missionen mit Herzstillstand für KI (`m_bCardiacArrestForAIEnabled` 1) und die Wiederbelebung von NPC
- der Betrieb ohne ACE Medical Hitzones: Die Mod verlangt es nicht, in allen Tests war es aber geladen
- verlangsamte Zeiten bis zum Tod bei `T1_Atemweg`, `T2_Pneumothorax`, `T3_Unterarm` und `T3_Hand`
- Pausen über 21 Minuten
- Speichern und Laden
- Verträglichkeit mit anderen Mods, die in die Verletzungen eingreifen
- eine eigene oder überschriebene Liste der Vorlagen
- Nadel, Brustpflaster, Riechsalz, Tubus, Maske, Koffer, Heilstation oder Umlagern als erster Handgriff an einem Pausierten. Gemessen sind Verband, Tourniquet, Infusion, Morphin, Wiederbelebung, Kopf überstrecken und Erbrochenes entfernen
- die Aufrufe `IstPausiert` und `IstVerwundeter`
- `Wecke` oder eine Behandlung in der ersten Minute nach `Setze`. Gemessen sind dort Schaden und Heilen
- ein erster Fall ohne `m_bAtemwegSetzen` und ein zweiter Fall ohne `m_bPause`
- andere Werte als 60 für `m_fEinrechnenS` und als 0.1 für das Tempo
- Wunden an der rechten Körperseite und an den Füßen

## Bekannte Einschränkungen

**An der Mod**

- **Ein versorgter NPC bleibt liegen**, bis er vollständig geheilt wird. Seine KI bleibt so lange aus.
- **Erst in die Gruppe, dann `Setze`:** Wird ein Verwundeter danach in eine Gruppe aufgenommen, schaltet das Spiel seine KI wieder ein (im Skript gelesen, nicht gemessen).
- **Übernimmt ein Game Master einen Verwundeten** und gibt ihn wieder frei, schaltet das Spiel ebenfalls dessen KI ein (im Skript gelesen, nicht gemessen).
- **Wer den Atemweg in den ersten 5 Sekunden nach `Setze` frei macht**, findet ihn danach wieder verlegt (im Skript gelesen, nicht gemessen).
- **Brennt eine Figur schon, wenn ihre Pause beginnt**, steht das Feuer mit still (im Skript gelesen, nicht gemessen). Neues Feuer weckt.

**An ACE**

- **Der Pneumothorax ist Zufall.** ACE würfelt einmal je Minute, für alle Betroffenen im selben Takt. Fünf NPC mit demselben Fall starben im Test nach 2:01 bis 3:23 Minuten.
- **Umlagern auf den Rücken kann den Atemweg verlegen**, auch ohne diese Mod. Aufwachen macht ihn nicht wieder frei.
- **Sinkende Sättigung tötet nicht**, solange die Schwellen `m_fSpO2` in der Mission fehlen. Ein verlegter Atemweg verhindert dann nur das Aufwachen.
- **Das Gehirn nimmt nur halb so schnell Schaden wie eingestellt.** Das liegt am Spiel und ACE, nicht an dieser Mod.
