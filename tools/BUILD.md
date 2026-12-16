# Building, signing and testing (Windows)

You need **DayZ** and **DayZ Tools** (free on Steam, under Library → Tools).

## One-time setup
1. Start DayZ Tools → **Settings**: set the **Work Drive** (P:) path, then **Mount Drive** and **Extract Game Data**. This takes a while and needs about 30 GB.
2. Clone or copy this repo so the mod folders sit at `P:\Harambe` and `P:\Harambe_AllBears`. A symlink works: `mklink /J P:\Harambe <repo>\Harambe`.
3. Create a signing key **once**, and keep the private key out of git:
   ```
   "<DayZ Tools>\Bin\DsUtils\DSCreateKey.exe" harambe
   ```
   This makes `harambe.biprivatekey` (secret) and `harambe.bikey` (ships with the mod).

## Phase 0 checks
- [x] Vanilla bear: `P:\DZ\animals_bliss\ursus_arctos\config.cpp`, CfgPatches `DZ_Animals_ursus_arctos`, now in `requiredAddons[]`.
- [x] Parent class is `AnimalBase`; `Skinning` has no parent class.
- [x] Town entries: `P:\DZ\worlds\chernarusplus\world\config.cpp`, classes `Settlement_<Name>` with `type` `Capital` / `City` / … and Cyrillic `name`. Handled.
- [ ] Textures: the bear config declares no `hiddenSelections`, but other mods retexture it with `hiddenSelections[]={"body_injury","flags"}`. List `P:\DZ\animals_bliss\ursus_arctos\data\` to find the source textures for a dark-fur placeholder.

### Bear facts worth knowing (vanilla 1.2x)
- Health 800 global; Blood and Shock 5000. Zones: Head (`fatalInjuryCoef` 0.1), Neck, Belly, Pelvis, Legs.
- Skeleton: `DZ\animals_bliss\ursus_arctos\data\ursus_arctos_skeleton.xob`, graph `...\!graph_files\bear\Bear_Graph.agr`, instance `BearSkeleton_AnimInstance.asi`, start node `MasterBear_SM`.
- AI template: `Predator_UrsusArctos`.
- Skinning gives `Headdress_Bear` (bear-head hat), 2× `BearPelt`, 20× `BearSteakMeat`, lard, guts, bones.
- `AnimEvents > Sounds` maps animation sound events to soundsets (`BearRoar_SoundSet`, `BearAttack_SoundSet` …). Gorilla sounds replace these per event.
- `AnimEvents > Damages` includes "Intimidate" variants (ids 11–13) of the bite and paw attacks: the rear-up threat display, a natural slot for the chest-beat.

## Pack
DayZ Tools → **Addon Builder**:

| Field | Value |
|---|---|
| Source directory | `P:\Harambe` |
| Destination | `<somewhere>\@Harambe\addons` |
| Binarize | on |
| Sign output PBO | on, with `harambe.biprivatekey` |
| Add prefix to packed files | `Harambe` |
| List of files to copy directly | `*.c;*.json;*.ogg;*.wav;*.paa;*.asi;*.anm;*.xml` |

Repeat for `P:\Harambe_AllBears` (prefix `Harambe_AllBears`, destination `@Harambe_AllBears\addons`).

Final layout:
```
@Harambe/
  addons/harambe.pbo
  addons/harambe.pbo.harambe.bisign
  keys/harambe.bikey
  mod.cpp
@Harambe_AllBears/
  addons/harambe_allbears.pbo
  addons/harambe_allbears.pbo.harambe.bisign
  keys/harambe.bikey
  mod.cpp
```

## Test on a local dedicated server
1. Copy `@Harambe` and `@Harambe_AllBears` into the DayZ Server folder (install "DayZ Server" from Steam → Library → Tools).
2. Copy `harambe.bikey` into the server's `keys\` folder.
3. Add a test spawn to `mpmissions\dayzOffline.chernarusplus\init.c`, right after the opening `{` of `StartingEquipSetup` (remove it before going live):
   ```c
   // HARAMBE TEST
   player.SetAllowDamage(false); // god mode
   player.GetHumanInventory().CreateInHands("FirefighterAxe");
   player.GetInventory().CreateInInventory("KitchenKnife");
   vector harambePos = player.GetPosition() + Vector(0, 0, 60); // 60 m north, inland
   harambePos[1] = GetGame().SurfaceY(harambePos[0], harambePos[2]);
   GetGame().CreateObject("Animal_UrsusArctos", harambePos, false, true);
   ```
   It runs for every new character, so a respawn brings a fresh bear.
4. For daylight, set these in `serverDZ.cfg` (the default `serverTime="SystemTime"` follows your PC clock, so evening tests are at night):
   ```
   serverTime="2024/6/15/9/00";
   serverTimePersistent=0;
   serverTimeAcceleration=1;
   ```
5. Start the server. **Quote the arguments in PowerShell**, or it splits `-config=serverDZ.cfg` at the dot:
   ```powershell
   .\DayZServer_x64.exe "-config=serverDZ.cfg" "-port=2302" "-profiles=profiles" "-mod=@Harambe;@Harambe_AllBears" -dologs -adminlog -freezecheck
   ```
6. Connect through the **DayZ Launcher** so BattlEye runs: Mods → Add local mod (both `@` folders), then Servers → Direct connect `127.0.0.1:2302`. Starting `DayZ_x64.exe` directly gets you kicked by BattlEye.
7. Check `profiles\Harambe\settings.json` was created, and look for `[Harambe] Manager started` and script errors in `profiles\script_*.log` / `*.RPT`.
8. For a quick kill test, set `healthMultiplier` to `0.1` in `settings.json` and restart. He then takes 10× damage.

### Test checklist
Messages pick a random meme line by default, so titles vary. Set `memes.enabled` to `false` in `settings.json` to always get the plain first line ("Harambe has fallen", "Harambe has been sighted", "Harambe got his revenge").

- [ ] Server starts with no script compile errors.
- [ ] The bear is solid black with no fur cards (placeholder coat), and its name in the vicinity/inventory reads "Harambe".
- [ ] Walk within 40 m: the bear roar plays and "Harambe is beating his chest" appears, no more than once per 20 s.
- [ ] Kill him: every player sees a death title (such as "Harambe has fallen") with "Killed by <you>", even with `healthMultiplier` 0.1, and `kills.json` updates.
- [ ] Let him kill you (remove `SetAllowDamage(false)` from `init.c` first): everyone sees a revenge title (such as "Harambe got his revenge") naming you, and `kills.json` `playersKilled` goes up.
- [ ] Set `discord.webhookUrl`: the message arrives in Discord.
- [ ] Skin him: bananas drop, along with the usual bear meat and pelt.
- [ ] Set `sightings.cooldownMinutes` to 1: a sighting message naming the nearest town appears.
- [ ] Remove `@Harambe_AllBears` and change the `init.c` spawn to `"Animal_Harambe"`: the spawned animal is the black Harambe with all the features, and wild bears are brown and normal again.
- [ ] Mixed setup (`server-snippets/mixed.*.xml`, main mod only): after a restart, both bears and Harambes exist in the world (check with an admin tool).
