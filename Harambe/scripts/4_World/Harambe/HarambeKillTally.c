// Per-player Harambe kill counts, stored at $profile:Harambe/kills.json.

class HarambeKillRecord
{
	string steamId;
	string name;
	int kills;
}

class HarambeKillTally
{
	// Harambes killed by players.
	int totalKills;
	// Players killed by Harambe.
	int playersKilled;
	ref array<ref HarambeKillRecord> players = new array<ref HarambeKillRecord>();

	static const string PATH = "$profile:Harambe/kills.json";

	static HarambeKillTally Load()
	{
		HarambeKillTally tally = new HarambeKillTally();
		if (FileExist(PATH))
		{
			string error;
			if (!JsonFileLoader<HarambeKillTally>.LoadFile(PATH, tally, error))
			{
				// Don't overwrite a file we couldn't read; the admin may want it back.
				Print("[Harambe] Failed to load kill tally, kills will not be saved this session: " + error);
				return null;
			}
		}
		if (!tally.players)
			tally.players = new array<ref HarambeKillRecord>();
		return tally;
	}

	// Returns the player's new kill count.
	int AddKill(string steamId, string name)
	{
		totalKills++;

		HarambeKillRecord record = Find(steamId);
		if (!record)
		{
			record = new HarambeKillRecord();
			record.steamId = steamId;
			players.Insert(record);
		}
		record.name = name;
		record.kills++;

		Save();
		return record.kills;
	}

	// Returns Harambe's new victim count.
	int AddHarambeVictim()
	{
		playersKilled++;
		Save();
		return playersKilled;
	}

	HarambeKillRecord Find(string steamId)
	{
		foreach (HarambeKillRecord record : players)
		{
			if (record.steamId == steamId)
				return record;
		}
		return null;
	}

	void Save()
	{
		string error;
		if (!JsonFileLoader<HarambeKillTally>.SaveFile(PATH, this, error))
			Print("[Harambe] Failed to save kill tally: " + error);
	}
}
