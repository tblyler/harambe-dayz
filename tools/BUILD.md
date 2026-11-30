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
1. Copy `@Harambe` and `@Harambe_AllBears` into the DayZ Server folder (DayZ Tools ships a server, or install "DayZ Server" from Steam Tools).
2. Copy `harambe.bikey` into the server's `keys\` folder.
3. Start the server:
   ```
   DayZServer_x64.exe -config=serverDZ.cfg -port=2302 -profiles=profiles -mod=@Harambe;@Harambe_AllBears -dologs -adminlog -scriptDebug=true
   ```
4. Start DayZ with the same `-mod=` list and connect to `127.0.0.1:2302`.
5. Check `profiles\Harambe\settings.json` was created, and look for `[Harambe]` lines and script errors in `profiles\*.RPT` / `script_*.log`.

### Test checklist
- [ ] Server starts with no script compile errors.
- [ ] Spawn one (admin tool or the debug console): `GetGame().CreateObject("Animal_Harambe", GetGame().GetPlayer().GetPosition() + "10 0 10", false, true);`
- [ ] Walk within 40 m and hear the chest-beat placeholder (bear roar), no more than once per 20 s.
- [ ] Kill him: every player sees "Harambe has fallen. Killed by …", and `kills.json` updates.
- [ ] Set `discord.webhookUrl`: the message arrives in Discord.
- [ ] Skin him: bananas drop, along with the usual bear meat and pelt.
- [ ] Set `sightings.cooldownMinutes` to 1: a "sighted near <town>" message appears.
- [ ] Remove `@Harambe_AllBears`: vanilla bears are normal again and `Animal_Harambe` still works.
- [ ] Mixed `events.xml` snippet: check the bear/Harambe ratio over several restarts.
