// Meme lines for the announcements. Picked at random each time.
// Server owners can switch them off (memes.enabled) or drop the crude ones (memes.allowCrude).
// With memes off, every message falls back to the plain first line of each list.

class HarambeMemes
{
	protected static bool s_Enabled = true;
	protected static bool s_AllowCrude = true;

	static void Configure(HarambeMemeSettings settings)
	{
		s_Enabled = settings.enabled;
		s_AllowCrude = settings.allowCrude;
	}

	// ---------------------------------------------------------------- death

	static string DeathTitle()
	{
		TStringArray lines = {"Harambe has fallen", "RIP Harambe", "Never forget Harambe", "Harambe did nothing wrong", "Harambe died for our sins"};
		TStringArray crude = {"Dicks out for Harambe"};
		return Pick(lines, crude);
	}

	// Appended after "Killed by X." Empty when memes are off.
	static string Epitaph()
	{
		if (!s_Enabled)
			return "";

		TStringArray lines = {"He did nothing wrong.", "1999 - 2016. Gone, not forgotten.", "Rest easy, sweet prince.", "He deserved better.", "Press F to pay respects.", "Never forget."};
		TStringArray crude = {"Dicks out.", "Dicks out for Harambe."};
		return Pick(lines, crude);
	}

	// Comment on a repeat killer, or "" for a first kill.
	static string RepeatKillerJab(int kills)
	{
		if (!s_Enabled || kills < 3)
			return "";

		TStringArray lines = {"Monster.", "Seriously?", "Again?!", "The zoo has been notified."};
		return lines.GetRandomElement();
	}

	static string UnknownKiller()
	{
		TStringArray lines = {"Nobody knows what happened.", "Nobody saw a thing.", "The cameras were off."};
		return Pick(lines, null);
	}

	// ---------------------------------------------------------------- sightings

	static string SightingTitle()
	{
		TStringArray lines = {"Harambe has been sighted", "Harambe lives", "Harambe sighting", "Is that... Harambe?"};
		return Pick(lines, null);
	}

	// %1 = town name.
	static string SightingDetail(string town)
	{
		TStringArray lines = {"Last seen near %1.", "Spotted near %1. Hold your children close.", "Spotted near %1. He did nothing wrong.", "Reports of a 400-pound silverback near %1.", "Spotted near %1. Stay out of the enclosure."};
		TStringArray crude = {"Spotted near %1. Dicks out."};
		return string.Format(Pick(lines, crude), town);
	}

	// ---------------------------------------------------------------- chest-beat

	static string ChestBeatDetail()
	{
		TStringArray lines = {"He knows you're here.", "Back away slowly.", "You are in his enclosure now.", "Do not make eye contact.", "Keep your children close."};
		return Pick(lines, null);
	}

	// ---------------------------------------------------------------- helpers

	// First line when memes are off; otherwise a random line, crude ones included if allowed.
	protected static string Pick(TStringArray lines, TStringArray crude)
	{
		if (!s_Enabled)
			return lines[0];

		TStringArray pool = new TStringArray();
		pool.InsertAll(lines);
		if (s_AllowCrude && crude)
			pool.InsertAll(crude);
		return pool.GetRandomElement();
	}
}
