# Casualty Scenario

Mod für Arma Reforger mit ACE Medical: Verletzte für die Massenlage, deren Zustand stehen bleibt, bis die Truppe eintrifft. Die Mod legt nur Verletzungen und diese Pause fest. Wie es ausgeht, entscheiden ACE und die Helfer. Für Spieler ändert sich nichts an Anzeige, Behandlung und Bedienung.

**Es gibt noch keine Version.** Fertig und gemessen sind zwölf [Vorlagen](vorlagen.md), von der leichten Handwunde bis zum Toten, dazu eigene Fälle, Pause und Verlangsamung. Bedient wird das vom [Game Master](game-master.md) oder [per Skript](skript.md).

## So läuft es ab

1. Der Game Master oder ein Skript gibt einem NPC einen Fall. Er legt sich hin, ACE stellt eine Minute lang Puls, Blutdruck und Sättigung ein.
2. Danach steht sein Zustand still: kein Blutverlust, kein Aufwachen, kein Tod.
3. Kommt ein Spieler auf 5 m heran, behandelt ihn jemand oder wird er getroffen, läuft alles normal weiter.

Ohne Behandlung starb im Test keine Vorlage früher als 45 Sekunden danach.

## Voraussetzung

ACE **Dev** für Arma Reforger: Core, Medical Core, Medical Circulation und Medical Breathing. Medical Hitzones ist keine Voraussetzung, war in allen Tests aber geladen.
Die Release-Ausgabe von ACE hat andere Kennungen und wird nicht unterstützt.

## Handbuch

- [Game Master](game-master.md)
- [Skript-Aufrufe](skript.md)
- [Vorlagen](vorlagen.md)
- [Grenzen](grenzen.md)

Die Seite [Missionen bauen](mission.md) ist noch leer.
