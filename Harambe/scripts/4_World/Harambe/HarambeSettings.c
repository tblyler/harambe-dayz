// Server settings, stored at $profile:Harambe/settings.json.
// The file is created on first run and re-saved on every start, so new options
// appear automatically after a mod update without losing existing values.

class HarambeDeathMessageSettings
{
	bool enabled = true;
	bool showKillerName = true;
	bool showKillCount = true;
	float displaySeconds = 10;
}

class HarambeDiscordSettings
{
	// Leave empty to disable. Format: https://discord.com/api/webhooks/<id>/<token>
	string webhookUrl = "";
	bool postDeaths = true;
	bool postSightings = false;
	bool postPlayerKills = true;
}

class HarambeKillTallySettings
{
	bool enabled = true;
}

class HarambeSightingSettings
{
	bool enabled = true;
	float cooldownMinutes = 30;
	float displaySeconds = 8;
	// false: Latin names from class names ("Chernogorsk"). true: the map's own labels ("Черногорск").
	bool useMapLanguageNames = false;
}

class HarambeChestBeatSettings
{
	bool enabled = true;
	float triggerDistanceMeters = 40;
	float cooldownSeconds = 20;
	// Also show "Harambe is beating his chest" to the players in range.
	bool showMessage = true;
	float displaySeconds = 4;
}

class HarambeMauledSettings
{
	// Announce it when Harambe kills a player.
	bool enabled = true;
	float displaySeconds = 10;
	// A player who bleeds out after a Harambe attack still counts as his kill
	// if they die within this many seconds of his last hit (and nobody else killed them).
	float creditWindowSeconds = 180;
}

class HarambeMemeSettings
{
	// Random meme lines in the death, sighting and chest-beat messages.
	bool enabled = true;
	// Includes "Dicks out for Harambe". Turn off for family-friendly servers.
	bool allowCrude = true;
}

class HarambeSettings
{
	int version = 1;

	// > 1 makes Harambe tougher, < 1 makes him weaker. Approximate (see README).
	float healthMultiplier = 1.0;
	// Scales the Health and Blood damage Harambe deals to players.
	float damageMultiplier = 1.0;

	ref HarambeDeathMessageSettings deathMessage = new HarambeDeathMessageSettings();
	ref HarambeDiscordSettings discord = new HarambeDiscordSettings();
	ref HarambeKillTallySettings killTally = new HarambeKillTallySettings();
	ref HarambeSightingSettings sightings = new HarambeSightingSettings();
	ref HarambeChestBeatSettings chestBeat = new HarambeChestBeatSettings();
	ref HarambeMauledSettings mauled = new HarambeMauledSettings();
	ref HarambeMemeSettings memes = new HarambeMemeSettings();

	static const string DIR = "$profile:Harambe";
	static const string PATH = "$profile:Harambe/settings.json";

	static HarambeSettings Load()
	{
		HarambeSettings settings = new HarambeSettings();

		if (!FileExist(DIR))
			MakeDirectory(DIR);

		if (FileExist(PATH))
		{
			string error;
			if (!JsonFileLoader<HarambeSettings>.LoadFile(PATH, settings, error))
			{
				// Keep the broken file untouched so the admin can fix it; run on defaults,
				// with crude memes off since we can't tell whether the admin wanted them.
				HarambeSettings fallback = new HarambeSettings();
				fallback.memes.allowCrude = false;
				Print("[Harambe] ==================================================================");
				Print("[Harambe] settings.json could not be read: " + error);
				Print("[Harambe] Running on DEFAULTS (crude memes off, multipliers 1, no Discord) until it is fixed.");
				Print("[Harambe] ==================================================================");
				return fallback;
			}
		}

		settings.Sanitize();
		settings.Save();
		return settings;
	}

	void Save()
	{
		string error;
		if (!JsonFileLoader<HarambeSettings>.SaveFile(PATH, this, error))
			Print("[Harambe] Failed to save settings: " + error);
	}

	protected void Sanitize()
	{
		if (!deathMessage) deathMessage = new HarambeDeathMessageSettings();
		if (!discord) discord = new HarambeDiscordSettings();
		if (!killTally) killTally = new HarambeKillTallySettings();
		if (!sightings) sightings = new HarambeSightingSettings();
		if (!chestBeat) chestBeat = new HarambeChestBeatSettings();
		if (!mauled) mauled = new HarambeMauledSettings();
		if (!memes) memes = new HarambeMemeSettings();

		healthMultiplier = Math.Clamp(healthMultiplier, 0.1, 100);
		damageMultiplier = Math.Clamp(damageMultiplier, 0, 100);
		sightings.cooldownMinutes = Math.Max(sightings.cooldownMinutes, 1);
		chestBeat.triggerDistanceMeters = Math.Clamp(chestBeat.triggerDistanceMeters, 5, 200);
		chestBeat.cooldownSeconds = Math.Max(chestBeat.cooldownSeconds, 5);
		mauled.creditWindowSeconds = Math.Max(mauled.creditWindowSeconds, 0);
	}
}
