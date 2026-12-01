# Server setup

## Option A: every bear is Harambe (no file edits)

Load both mods:

```
-mod=@Harambe;@Harambe_AllBears
```

Copy `harambe.bikey` from either mod's `keys/` folder into your server's `keys/` folder. That's it.

## Option B: keep stock bears and mix Harambe in

Load only the main mod (`-mod=@Harambe`) and edit the `AnimalBear` event in your mission's `db/events.xml`. Bears spawn from that event on Chernarus, Livonia and Sakhal.

**Everyone is Harambe, but he's a separate animal** (useful if other mods touch the vanilla bear): change the child's `type`:

```xml
<child lootmax="0" lootmin="0" max="1" min="1" type="Animal_Harambe"/>
```

**A mix of bears and Harambes:** list both children. See [`events.AnimalBear.mixed.xml`](events.AnimalBear.mixed.xml) for the full event.

```xml
<children>
    <child lootmax="0" lootmin="0" max="1" min="1" type="Animal_UrsusArctos"/>
    <child lootmax="0" lootmin="0" max="1" min="1" type="Animal_Harambe"/>
</children>
```

> **Not yet verified:** how the Central Economy splits spawns between children of a `limit="custom"` event. Vanilla infected events use the child `min` value as a relative weight, which suggests `min="7"` / `min="3"` gives roughly 70/30. We'll confirm this in testing and update these snippets.

Also add Harambe to `db/types.xml` (copy the vanilla bear entry) so the economy tracks him:

```xml
<type name="Animal_Harambe">
    <nominal>0</nominal>
    <lifetime>1800</lifetime>
    <restock>0</restock>
    <min>0</min>
    <quantmin>-1</quantmin>
    <quantmax>-1</quantmax>
    <cost>100</cost>
    <flags count_in_cargo="0" count_in_hoarder="0" count_in_map="1" count_in_player="0" crafted="0" deloot="0"/>
</type>
```

## Settings

On first start the mod writes `<server profile>/Harambe/settings.json`. Edit it and restart. Unknown or missing fields fall back to defaults and are written back on the next start.

| Setting | Default | What it does |
|---|---|---|
| `healthMultiplier` | `1.0` | Tougher (>1) or weaker (<1). Approximate: damage is refunded after each hit, so one huge hit can still kill him. |
| `damageMultiplier` | `1.0` | Scales the Health and Blood damage he deals to players. |
| `deathMessage.enabled` | `true` | Notify every player when Harambe dies. |
| `deathMessage.showKillerName` | `true` | Include the killer's name. |
| `deathMessage.showKillCount` | `true` | "(their 3rd Harambe kill)". |
| `deathMessage.displaySeconds` | `10` | How long the notification stays up. |
| `discord.webhookUrl` | `""` | Discord webhook URL. Empty = off. |
| `discord.postDeaths` | `true` | Post deaths to Discord. |
| `discord.postSightings` | `false` | Post sightings to Discord. |
| `discord.postPlayerKills` | `true` | Post when Harambe kills a player. |
| `killTally.enabled` | `true` | Keep per-player kill counts in `Harambe/kills.json`. |
| `sightings.enabled` | `true` | Periodically announce the town nearest a living Harambe. |
| `sightings.cooldownMinutes` | `30` | Time between sightings (min 1). |
| `sightings.displaySeconds` | `8` | Notification duration. |
| `sightings.useMapLanguageNames` | `false` | `false`: Latin town names ("Chernogorsk"). `true`: the map's own labels ("Черногорск"). |
| `chestBeat.enabled` | `true` | Warning sound when a player gets close. |
| `chestBeat.triggerDistanceMeters` | `40` | Trigger range (5 to 200). |
| `chestBeat.cooldownSeconds` | `20` | Minimum time between warnings per Harambe. |
| `chestBeat.showMessage` | `true` | Also show an on-screen warning to the players in range. |
| `chestBeat.displaySeconds` | `4` | How long that warning stays up. |
| `mauled.enabled` | `true` | Announce it when Harambe kills a player ("Tester has joined Harambe in the enclosure. That's 7 survivors and counting."). |
| `mauled.displaySeconds` | `10` | How long that message stays up. |
| `mauled.creditWindowSeconds` | `180` | A player who bleeds out within this long after his last hit still counts as his kill, unless someone or something else killed them. |
| `memes.enabled` | `true` | Random meme lines in the death, sighting and chest-beat messages ("Harambe did nothing wrong", "Harambe lives"). Off gives plain messages. |
| `memes.allowCrude` | `true` | Includes "Dicks out for Harambe". Turn off for family-friendly servers. |
