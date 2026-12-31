# Casualty Scenario (ACE Medical)

Arma Reforger mod for mass casualty training with ACE Medical: Game Masters and mission makers prepare casualties of different triage categories, and their condition is held until the responders arrive.

> **Status: planning.** There is no playable version yet. The full design is in [plan/mod-plan.md](plan/mod-plan.md) (German).

## Requirements

ACE **Dev** for Arma Reforger. The release edition of ACE uses different IDs and is not supported.

| Addon | ID |
|---|---|
| ACE Core Dev | `65AD7D0D9941A380` |
| ACE Medical Core Dev | `6586079789278413` |
| ACE Medical Circulation Dev | `65AD7D4F994EA327` |
| ACE Medical Breathing Dev | `671F73D99978B4F2` |
| ACE Medical Hitzones Dev (optional) | `65B343F799FB521B` |

## Repository

| Folder | Content |
|---|---|
| `plan/` | Design document and the ACE settings it was calculated with |
| `schritte/` | Work steps with plan, measurements and status |
| `docs/` | Documentation website (German) |
| `werkzeug/` | `node werkzeug/ev.mjs`, helper for building, testing and releasing |
| `.claude/`, `CLAUDE.md` | Workflow for Claude Code: plan, build, test, document, publish |

The tools expect Windows, Node 18 and the Arma Reforger Tools. Paths are defined in `werkzeug/pfade.mjs`.

## Deutsch

Mod für Arma Reforger mit ACE Medical: Game Master und Missionen stellen Verletzte verschiedener Klassen bereit, deren Zustand stehen bleibt, bis die Truppe eintrifft. Es gibt noch keine spielbare Version.

## License

[GPL-2.0](LICENSE), like [ACE Anvil](https://github.com/acemod/ACE-Anvil), which this mod builds on.
