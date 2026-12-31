# Casualty Scenario (ACE Medical)

Arma Reforger mod for mass casualty training with ACE Medical. The goal: Game Masters and mission makers prepare casualties of different triage categories, and their condition is held until the responders arrive.

> **Status: in development, no release yet.** The core works and has been measured in the Workbench: setting injuries, freezing a casualty and slowing down deterioration, [by script only](docs/skript.md) (German). There is no Game Master interface yet. The full design is in [plan/mod-plan.md](plan/mod-plan.md) (German).

## Requirements

ACE **Dev** for Arma Reforger. The release edition of ACE uses different IDs and is not supported.

| Addon | ID |
|---|---|
| ACE Core Dev | `65AD7D0D9941A380` |
| ACE Medical Core Dev | `6586079789278413` |
| ACE Medical Circulation Dev | `65AD7D4F994EA327` |
| ACE Medical Breathing Dev | `671F73D99978B4F2` |
| ACE Medical Hitzones Dev (optional) | `65B343F799FB521B` |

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
- **Without help the casualty still dies, only later:** between about 35 seconds and 6 minutes after the heart stops, depending on the injuries (calculated, not measured).
- **Once the bleeding is stopped,** about 10 minutes remain until brain death (measured on single NPCs without a bleeding wound).
- **CPR needs blood.** At 20 % blood or less it never succeeds (unless you raise `m_fCPRSuccessChanceMin` above its default of 0), the full chance starts at 70 %. Someone who has bled out is at about 26 %, so stop the bleeding and give saline first. The full chance is `m_fCPRSuccessChanceMax`, rolled every `m_fCPRSuccessCheckTimeoutS` seconds. CPR on NPCs has not been tested yet.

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

Mod für Arma Reforger mit ACE Medical. Das Ziel: Game Master und Missionen stellen Verletzte verschiedener Klassen bereit, deren Zustand stehen bleibt, bis die Truppe eintrifft. Der Kern ist fertig und gemessen, bisher nur [per Skript](docs/skript.md) bedienbar. Eine Version gibt es noch nicht.

**Herzstillstand bei KI:** Ein NPC stirbt in ACE sofort, wenn sein Herz stehen bleibt. Mit `"m_bCardiacArrestForAIEnabled": 1` unter `m_ACE_Medical_Circulation` im Missionskopf geht er wie ein Spieler in den Herzstillstand und kann wiederbelebt werden. Das gilt für alle NPC der Mission, auch für Gegner. Ohne Hilfe stirbt er trotzdem, nur später. Eine Wiederbelebung gelingt erst mit mehr als 20 % Blut, also zuerst die Blutung stillen und Infusionen geben. Einzelheiten stehen oben im englischen Abschnitt.

## License

[GPL-2.0](LICENSE), like [ACE Anvil](https://github.com/acemod/ACE-Anvil), which this mod builds on.
