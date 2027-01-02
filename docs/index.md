# Casualty Scenario

Mod für Arma Reforger mit ACE Medical: Verletzte für die Massenlage, deren Zustand stehen bleibt, bis die Truppe eintrifft. Die Mod legt nur Verletzungen und diese Pause fest. Wie es ausgeht, entscheiden ACE und die Helfer. Für Spieler ändert sich nichts an Anzeige, Behandlung und Bedienung.

**Version 0.9.0, eine Testversion.** Fertig und in der Workbench gemessen sind zwölf [Vorlagen](vorlagen.md), von der leichten Handwunde bis zum Toten, dazu eigene Fälle, Pause, Verlangsamung und ganze Massenlagen. Bedient wird das vom [Game Master](game-master.md), über Marker in der [Mission](mission.md) oder [per Skript](skript.md).

Die wichtigsten Abläufe sind auch auf einem eigenen Server mit einem Spieler gemessen. Zwei dort gefundene Fehler sind erst nach 0.9.0 behoben: Ein angelegtes Tourniquet weckte nicht, und ein übernommener Verwundeter blieb nach dem Freigeben stehen. Nicht geprüft sind mehrere Spieler zugleich. Wer einen Spielstand lädt, verliert die Pause. Beides steht genauer unter [Grenzen](grenzen.md).

## So läuft es ab

1. Der Game Master, ein Marker in der Mission oder ein Skript gibt einem NPC einen Fall. Er legt sich hin, ACE stellt eine Minute lang Puls, Blutdruck und Sättigung ein.
2. Danach steht sein Zustand still: kein Blutverlust, kein Aufwachen, kein Tod.
3. Kommt ein Spieler auf 5 m heran, behandelt ihn jemand oder wird er getroffen, läuft alles normal weiter.

Ohne Behandlung starb im Test keine Vorlage früher als 45 Sekunden danach.

## Voraussetzung

ACE **Dev** für Arma Reforger: Core, Medical Core, Medical Circulation und Medical Breathing. Medical Hitzones ist keine Voraussetzung. Ohne dieses Addon starben sieben von elf Vorlagen im Test nach denselben Zeiten, die vier langsamsten sind ohne es nicht bis zum Ende gemessen.
Die Release-Ausgabe von ACE hat andere Kennungen und wird nicht unterstützt.

## Handbuch

- [Game Master](game-master.md)
- [Missionen bauen](mission.md)
- [Skript-Aufrufe](skript.md)
- [Vorlagen](vorlagen.md)
- [Grenzen](grenzen.md)
