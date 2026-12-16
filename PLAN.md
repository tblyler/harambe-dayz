# Harambe for DayZ: Project Plan

A server mod that adds Harambe, a western lowland silverback gorilla, to DayZ. By default he replaces every bear. Server owners can instead mix him in at any percentage alongside stock bears.

> Class names and paths here are from memory of vanilla DayZ data. Verify them against the extracted P: drive before relying on them.

---

## 1. Distribution: two Workshop items

| Item | Contents | Server setup |
|---|---|---|
| **Harambe** (main mod) | `Animal_Harambe` class, model, textures, sounds, scripts, extras. Vanilla bears are untouched. | Add an `AnimalHarambe` event and `Harambe` territory (snippets shipped) |
| **Harambe: All Bears** (add-on, requires main mod) | Config patch so the vanilla `Animal_UrsusArctos` uses the Harambe model, name, sounds and skinning yields | None |

- **All bears (default):** load both items.
- **A percentage, or keeping stock bears:** load the main mod only and edit the `AnimalBear` event in the mission's `db/events.xml` (that is where bears actually spawn; `cfgenvironment.xml` only defines their territories). Add a separate `AnimalHarambe` event and a matching `Harambe` territory (reusing `bear_territories`), and lower the bear event's count. Snippets are in `server-snippets/`. Two children in one event would spawn a bear and a Harambe together, because child min/max is group size, not a weight.
- The percentage lives in the spawn file rather than the mod's settings file. That keeps the Central Economy's counts correct; a script-based swap risks unbounded respawns.
- Both items need to be on clients as well, because of the model, textures and sounds. Players download them automatically from the Workshop.

## 2. Technical approach

**Reuse the bear skeleton.** Rig the gorilla mesh to the vanilla bear skeleton, so Harambe inherits the bear's animations, animation graph, AI, damage zones and network sync. Gorillas knuckle-walk on all fours and rear up, so the bear's motion set fits well.

- `Animal_Harambe : Animal_UrsusArctos` in `CfgVehicles`, overriding `model`, `displayName`, `hiddenSelections`, sounds and `Skinning`.
- Fire Geometry components are named to match the bear's damage zones.
- Script: `modded class Animal_UrsusArctos` covers both modes (the vanilla bear under the add-on, and `Animal_Harambe` via inheritance). A `IsHarambe()` check gates the behaviour.

**Precedent:** Area of Decay's STALKER "pseudogiant" ships a custom `.p3d` on the unchanged vanilla `ursus_arctos_skeleton.xob`, `Bear_Graph.agr` and `BearSkeleton_AnimInstance.asi`, so this approach is proven. Geb's Animals (`geb_Chimp : Animal_UrsusArctos`) shows the fallback: our own skeleton plus a copied bear `.asi` with retargeted clips, registered through `skeletonDefinitions` in `mod.cpp`. That route would also let us replace the bear's two-legged roar with a real chest-beat animation.

**Biggest risk:** extracting the bear skeleton (bone names and rest pose) from the binarized data into Blender. This gets tested in Phase 0. If it fails, the fallback is a retexture-only release while a custom skeleton and animation set is scoped.

## 3. The model

**No licence-clean, free, game-ready, realistic silverback exists.** Every model has to be re-rigged to the bear skeleton anyway, so an existing rig counts for nothing. What we need is a good **static sculpt** under a permissive licence. We then retopologise it, bake its detail into normal maps, texture it and rig it to the bear.

| Candidate | Licence | Notes |
|---|---|---|
| [Silverback Gorilla Figurine, Tyler Jackson](https://sketchfab.com/3d-models/silverback-gorilla-figurine-926e2a5d9b7a4ff883f8957b3d5b3dc4) ([Zenodo mirror](https://zenodo.org/records/10239947)) | CC BY 4.0 | **Top pick.** Photogrammetry scan of a realistic figurine, about 200k tris, 8K texture. Needs retopo, and the texture repainted (baked lighting, plastic look). Check the pose. |
| [Gorilla, lespe060](https://sketchfab.com/3d-models/gorilla-681ab07bba6e4912a400617062919ef3) | CC BY | ZBrush sculpt, about 151k tris. Realism unverified; good bake source if it holds up. |
| [Silverback Gorilla, MagicMaker](https://sketchfab.com/3d-models/silverback-gorilla-smoothie-3d-upload-4ef34cfc6c0f4679af00e400038147a7) | CC BY | About 13k tris, simple. Placeholder quality. |
| Paid rigged gorillas (TurboSquid, CGTrader, Superhive) | Varies | Many licences forbid redistribution in extractable files, which includes PBOs. Only use one if the licence explicitly allows free game mods. |

**Plan:**
1. Use the figurine scan as the base.
2. Retopologise to a game mesh: LOD0 about 15–20k tris, then LOD1–3.
3. Bake normals from the scan.
4. Hand-paint the colour texture: black coat, silver saddle, dark skin on face, hands and chest.
5. Rig to the bear skeleton.
6. Credit the authors in the Workshop description and the repo, as CC BY requires.

**Who does it:** the retopo, texture and DayZ rigging is the skilled part. Hire a DayZ-experienced 3D artist (DayZ modding Discords, ArtStation) for that piece only. Handing them the base mesh lowers the cost compared with a from-scratch commission.

**Likeness:** model Harambe from public reference photos, used as reference only and never as textures. Don't use Cincinnati Zoo names, logos or anything implying endorsement. Keep the tone a fond tribute.

## 4. Features

### v1.0: first release
- **Animal_Harambe** plus the **All Bears** add-on and spawn snippets.
- **Death message** to all players: "Harambe has fallen. Killed by *Name*." Showing the killer's name is optional.
- **Discord webhook**: same message posted via `RestApi`. Only active if the admin sets a URL.
- **Kill tally**: per-player counts kept in `$profile:Harambe/kills.json`, and optionally included in the death message ("their 3rd").
- **Bananas**: skinning yields vanilla `Banana` items along with the normal bear meat and pelt. Renamed items would force server owners to add `types.xml` entries, so they wait until the gorilla suit needs a Harambe pelt.
- **Tuning**: health and damage multipliers, plus an on/off switch for every feature.

### v1.1
- **Sighting alerts**: on a cooldown, announce a living Harambe's nearest town. Town names come from the `CfgWorlds <map> Names` config, so this works on any map.
- **Chest-beat warning**: when a player comes within range, play a loud chest-beat (synced to clients) before he charges. The sound version comes first; a matching animation is a stretch goal.
- **Golden Harambe**: a rare golden texture variant with more health, better loot and a special death message. The vanilla bear exposes `hiddenSelections[] = {"body_injury","flags"}`, so the variant is a texture swap. Either use an `Animal_Harambe_Golden` subclass (simple, but it needs a spawn-file entry) or roll on spawn with a synced variable (works in All Bears mode too). We decide once the model exists.

### v2: stretch goals
- **Harambe headdress**: the bear already drops `Headdress_Bear` (a wearable bear head) when skinned, so a gorilla-head version is a natural first piece of the suit.
- **Gorilla suit, tier A**: a "Silverback Ghillie" crafted from Harambe's pelt, made by retexturing the vanilla ghillie suit. Cheap.
- **Gorilla suit, tier B**: a proper full-body gorilla suit and mask modelled for the player skeleton. Needs new art.

### Server settings
`$profile:Harambe/settings.json` is generated on first run. The full reference is in `server-snippets/README.md`.
```json
{
  "healthMultiplier": 1.0,
  "damageMultiplier": 1.0,
  "deathMessage": { "enabled": true, "showKillerName": true, "showKillCount": true, "displaySeconds": 10 },
  "discord":      { "webhookUrl": "", "postDeaths": true, "postSightings": false },
  "killTally":    { "enabled": true },
  "sightings":    { "enabled": true, "cooldownMinutes": 30, "displaySeconds": 8 },
  "chestBeat":    { "enabled": true, "triggerDistanceMeters": 40, "cooldownSeconds": 20 }
}
```

## 5. Phases

| # | Phase | Output |
|---|---|---|
| 0 | **Setup and skeleton test.** Install DayZ Tools (Windows), mount the P: drive, extract game data. Confirm the bear config, `Banana` class name and damage zones. Get the bear skeleton into Blender and test a dummy mesh in game. Start sourcing an artist. | Go/no-go on reusing the skeleton |
| 1 | **First version on the bear model.** `Animal_Harambe`, All Bears add-on, spawn snippets, settings loader, death message, webhook, kill tally, bananas, plus early versions of sightings and the chest-beat (placeholder bear roar). **Code written; needs a Windows build and test.** | Playable v0.1 that proves build, sign and server setup |
| 2 | **Model.** Retopo, bake, texture, rig, LODs, collision and hit zones, rvmat. | Real Harambe in game |
| 3 | **v1.0 release.** Sign, write the server owner guide, publish both Workshop items. | Public release |
| 4 | **v1.1.** Sighting alerts, chest-beat, Golden Harambe. | Update |
| 5 | **v2.** Gorilla suit tiers A, then B. | Update |

Phase 1 needs no new art, so it can run in parallel with sourcing the model.

## 6. Repo layout
```
Harambe/                   # main mod -> harambe.pbo
  config.cpp
  data/                    # p3d, textures, rvmat
  sounds/
  scripts/3_Game/...       # settings, Discord, kill tally
  scripts/4_World/...      # modded Animal_UrsusArctos
Harambe_AllBears/          # add-on -> harambe_allbears.pbo
  config.cpp
server-snippets/           # events.xml examples, server owner guide
source/                    # .blend, texture sources (not packed)
tools/                     # build / sign scripts
CREDITS.md                 # CC BY attributions
```

## 7. Testing
- Local DayZ dedicated server (ships with DayZ Tools) with `-mod=@Harambe;@Harambe_AllBears` and `-filePatching` during development.
- Spawn for testing: `GetGame().CreateObject("Animal_Harambe", pos, false, true)`.
- Check: both modes, the percentage split, skinning, death message and webhook, kill tally persisting across restarts, no script errors in the RPT logs.
