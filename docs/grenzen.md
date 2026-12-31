# Grenzen

## Womit gemessen wurde

Alle Zeiten in diesem Handbuch stammen aus einem Test am 31.12.2026: Arma Reforger 1.9.0.42, ACE Medical Dev 1.5.44, 32 NPC mit abgeschalteter KI in der Workbench. Mit anderen ACE-Einstellungen ergeben sich andere Zeiten. Diese Werte haben den größten Einfluss:

| Einstellung | Wert im Test |
|---|---|
| `m_fBleedingRateScale` | 1,15 |
| Pneumothorax: Wahrscheinlichkeit einer Verschlechterung je Minute | 70 % |
| Pneumothorax: Lungenverlust je Verschlechterung | 22 % |
| `m_fBrainDamageRate` | 0,333 je Sekunde |
| `m_bCardiacArrestForAIEnabled` | 0 |
| Schwellen `m_fSpO2` | nicht angegeben, gelten damit als 0 |

## Nicht geprüft

- Spielerfiguren, Clients, später Beitretende und Dedicated Server
- NPC mit eingeschalteter KI
- Wiederbelebung bei "Herzstillstand statt Tod"
- Pausen über 15 Minuten
- Speichern und Laden
- Verträglichkeit mit anderen Mods, die in die Verletzungen eingreifen
- die Aufrufe `Pausiere`, `SetzeZeitfaktor` und `IstPausiert`
- die Felder `m_bVorherHeilen`, `m_fSchmerz`, `m_bSpannungspneumothorax` und `m_bErbrochenes`
- `Wecke` in der ersten Minute nach `Setze`
- ein erster Fall ohne `m_bAtemwegSetzen` und ein zweiter Fall ohne `m_bPause`
- andere Werte als 60 für `m_fEinrechnenS` und als 0.1 für das Tempo
- verlangsamtes Erbrechen
- andere Trefferzonen als Oberschenkel und Unterarm
- echte Treffer und Behandlung von Hand während der Pause. Die Infusion im Test kam per Skript

## Bekannte Einschränkungen

- **Heilen durch den Game Master** hebt Pause und Verlangsamung nicht auf (im Skript gelesen, nicht gemessen).
- **Medikamente klingen in der Pause weiter ab** (im Skript gelesen, nicht gemessen).
- **Blut auf der Kleidung wird in der Pause weiter mehr** (im Skript gelesen, nicht gemessen).
- **Der Pneumothorax ist Zufall.** ACE würfelt einmal je Minute, für alle Betroffenen im selben Takt. Drei NPC mit demselben Fall starben im Test nach 2:01, 2:01 und 8:01 Minuten.
- **Sinkende Sättigung tötet nicht**, solange die Schwellen `m_fSpO2` in der Mission fehlen. Ein verlegter Atemweg verhindert dann nur das Aufwachen.
- **Das Gehirn nimmt nur halb so schnell Schaden wie eingestellt.** Das liegt am Spiel und ACE, nicht an dieser Mod.
