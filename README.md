# Casualty Scenario (ACE Medical)

Arma Reforger mod for mass casualty training with ACE Medical. The goal: Game Masters and mission makers prepare casualties of different triage categories, and their condition is held until the responders arrive.

> **Status: version 0.9.0, a test version.** The features under "What works" have been measured in the Workbench. The main ones have also been measured on a dedicated server with one player. Two bugs found there are fixed in this repository, but not in 0.9.0, see [CHANGELOG.md](CHANGELOG.md) (German). Several players at once have not been tested. What is untested is listed in [docs/grenzen.md](docs/grenzen.md) (German). The full design is in [plan/mod-plan.md](plan/mod-plan.md) (German).

## What works

- **Game Master:** three extra tabs in "Edit properties" set wounds, breathing, consciousness, pain, freeze and slow deterioration, for NPCs and players, for one character or several at once. One entry spreads a mix of cases across all selected NPCs. See [docs/game-master.md](docs/game-master.md) (German).
- **Medical overview** for the Game Master: hover over a character to see wounds, vital signs with their history of the last 10 minutes, and treatments.
- **Mission makers** place markers in the Workbench, for a single casualty or a whole mass casualty scene with an adjustable mix of severities and dead. It works without a Game Master. Two Scenario Framework actions injure or wake characters during the mission: [docs/mission.md](docs/mission.md) (German).
- **Scripts** can do the same, except for the overview: [docs/skript.md](docs/skript.md) (German).
- **Twelve ready-made casualties**, from a minor hand wound to a dead body, plus your own combinations. Measured survival times are in [docs/vorlagen.md](docs/vorlagen.md) (German).
- **Freeze:** the condition of a casualty is held until a player comes close (5 m for the ready-made casualties), someone treats them, they take damage, or a script wakes them. The freeze only starts on command and never comes back by itself.
- **Slow deterioration**, off by default. It ends with the first bandage or tourniquet. Treatment and recovery keep their normal speed.
- The mod only sets injuries. ACE calculates the rest. Apart from those placed as dead, no casualty has a scripted outcome. Left untreated, none of the ready-made casualties died earlier than 45 seconds after the freeze ended.
- **Performance:** on a dedicated server with one player, 25 and 75 casualties cost as much frame time as the same number of equally wounded characters without the mod. Frozen ones cost the server less.

**Do not load a save game with waiting casualties in it.** The freeze is lost, nobody bleeds any more, and those who were awake get up. A normal mission start is not affected.

## Requirements

ACE **Dev** for Arma Reforger. The release edition of ACE uses different IDs and is not supported.

| Addon | ID |
|---|---|
| ACE Core Dev | `65AD7D0D9941A380` |
| ACE Medical Core Dev | `6586079789278413` |
| ACE Medical Circulation Dev | `65AD7D4F994EA327` |
| ACE Medical Breathing Dev | `671F73D99978B4F2` |

ACE Medical Hitzones is not required. Without it, the seven ready-made casualties measured until death had the same survival times.

## Optional: cardiac arrest for AI

In ACE, a player whose heart stops goes into cardiac arrest and can be resuscitated. An NPC dies on the spot by default, so an NPC casualty can only be saved before that point. ACE can treat both alike. This is a setting of your mission, the mod does not change it. In the mission header:

```json
"missionHeader": {
    "m_ACE_Settings": {
        "m_ACE_Medical_Circulation": { "m_bCardiacArrestForAIEnabled": 1 }
    }
}
```

What changes:

- **It applies to every NPC in the mission, including enemies.** Someone who bleeds out in a firefight lies unconscious for a while instead of dying at once.
- **Without help the casualty still dies, only later:** between about 35 seconds and 6 minutes after the heart stops, depending on the injuries (calculated). Measured with the thigh wound `T1_Oberschenkel`: the heart stopped after 82 seconds, death followed 41 seconds later, with and without this mod.
- **Once the bleeding is stopped,** about 10 minutes remain until brain death (measured on single NPCs without a bleeding wound, with an earlier test build instead of this setting). With this setting and only a tourniquet, the casualty was still alive after 200 seconds.
- **CPR needs blood.** At 20 % blood or less it never succeeds (unless you raise `m_fCPRSuccessChanceMin` above its default of 0), the full chance starts at 70 %. Someone who has bled out is at about 26 %, so stop the bleeding and give saline first. The full chance is `m_fCPRSuccessChanceMax`, rolled every `m_fCPRSuccessCheckTimeoutS` seconds. With tourniquet, saline and CPR, all six hearts in the test started again, after 61 to 275 seconds. A script applied the CPR there. CPR by a player on such an NPC has not been tested.

The times apply to the ACE settings in [plan/ace_einstellungen.txt](plan/ace_einstellungen.txt).

`m_bSecondChanceForAIEnabled` in `m_ACE_Medical_Core` is the second difference between AI and players: with 1, NPCs may survive hits that would otherwise kill them. Casualties prepared with this mod do not need it.

## Repository

| Folder | Content |
|---|---|
| `mod/` | The mod itself |
| `mod-test/` | Test world and measurement scripts, never part of the package |
| `plan/` | Design document and the ACE settings it was calculated with |
| `schritte/` | Work steps with plan, measurements and status |
| `docs/` | Documentation website (German) |
| `werkzeug/` | `node werkzeug/ev.mjs`, helper for building, testing and releasing |
| `.claude/`, `CLAUDE.md` | Workflow for Claude Code: plan, build, test, document, publish |

The tools expect Windows, Node 18 and the Arma Reforger Tools. Paths are defined in `werkzeug/pfade.mjs`.

## Deutsch

Mod für Arma Reforger mit ACE Medical. Das Ziel: Game Master und Missionen stellen Verletzte verschiedener Klassen bereit, deren Zustand stehen bleibt, bis die Truppe eintrifft. Fertig und gemessen sind zwölf [Vorlagen](docs/vorlagen.md), eigene Fälle, Pause und Verlangsamung, bedienbar vom [Game Master](docs/game-master.md), über Marker in der [Mission](docs/mission.md) und [per Skript](docs/skript.md). Ganze Massenlagen mit einstellbarer Verteilung gehen auch ohne Game Master. Ein medizinischer Überblick zeigt dem Game Master Wunden, Werte und Behandlungen jeder Figur. Die Mod legt nur Verletzungen fest, den Rest rechnet ACE. Version 0.9.0 ist eine Testversion, gemessen in der Workbench und in den wichtigsten Abläufen auf einem eigenen Server mit einem Spieler. Zwei dort gefundene Fehler sind hier im Repo behoben, in 0.9.0 noch nicht, siehe [Änderungen](CHANGELOG.md). Mehrere Spieler zugleich sind nicht geprüft. Ein geladener Spielstand verliert die Pause, siehe [Grenzen](docs/grenzen.md).

**Herzstillstand bei KI:** Ein NPC stirbt in ACE sofort, wenn sein Herz stehen bleibt. Mit `"m_bCardiacArrestForAIEnabled": 1` unter `m_ACE_Medical_Circulation` im Missionskopf geht er wie ein Spieler in den Herzstillstand und kann wiederbelebt werden (gemessen mit `T1_Oberschenkel`, die Herzdruckmassage setzte ein Skript). Das gilt für alle NPC der Mission, auch für Gegner. Ohne Hilfe stirbt er trotzdem, nur später. Eine Wiederbelebung gelingt erst mit mehr als 20 % Blut, also zuerst die Blutung stillen und Infusionen geben. Einzelheiten stehen oben im englischen Abschnitt.

## License

[GPL-2.0](LICENSE), like [ACE Anvil](https://github.com/acemod/ACE-Anvil), which this mod builds on.
