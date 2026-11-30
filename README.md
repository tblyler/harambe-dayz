<img src="assets/icon.svg" width="64" height="64" alt="">

# Harambe for DayZ

A server mod that adds **Harambe**, a western lowland silverback gorilla, to DayZ. By default he replaces every bear. Server owners can instead mix him in with stock bears.

**Status:** Phase 1 (scripts and config, still using the vanilla bear model). See [PLAN.md](PLAN.md).

## Features
- `Animal_Harambe`: a new animal that can be added to spawn files. The **Harambe: All Bears** add-on turns every vanilla bear into him.
- Server-wide death message with the killer's name and kill count.
- Optional Discord webhook alerts.
- Per-player kill tally that persists across restarts.
- Bananas when you skin him.
- "Harambe has been sighted near <town>" alerts.
- Chest-beat warning when players get close.
- Health and damage multipliers.

No Community Framework or other dependencies.

## Repo layout
| Path | |
|---|---|
| `Harambe/` | Main mod: config, scripts, assets (packs to `harambe.pbo`) |
| `Harambe_AllBears/` | Add-on that converts vanilla bears |
| `server-snippets/` | Server owner guide, `events.xml` examples, settings reference |
| `tools/BUILD.md` | How to build, sign and test on Windows |
| `CREDITS.md` | Asset attributions (CC BY) |

## Server owners
See [server-snippets/README.md](server-snippets/README.md).
