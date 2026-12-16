// Server-side brain: tracks living Harambes and runs announcements,
// the kill tally, sightings and the chest-beat proximity check.

class HarambeManager
{
	protected static ref HarambeManager s_Instance;

	protected ref HarambeSettings m_Settings;
	protected ref HarambeKillTally m_Tally;
	protected ref array<Animal_UrsusArctos> m_Harambes = new array<Animal_UrsusArctos>();
	protected ref array<Man> m_PlayersScratch = new array<Man>();

	protected float m_NextSightingTime;
	protected bool m_Ticking;

	static HarambeManager Get()
	{
		if (!s_Instance)
			s_Instance = new HarambeManager();
		return s_Instance;
	}

	static HarambeManager GetIfExists()
	{
		return s_Instance;
	}

	void HarambeManager()
	{
		m_Settings = HarambeSettings.Load();
		HarambeMemes.Configure(m_Settings.memes);
		if (m_Settings.killTally.enabled)
			m_Tally = HarambeKillTally.Load();

		m_NextSightingTime = NowSeconds() + m_Settings.sightings.cooldownMinutes * 60;
		Print("[Harambe] Manager started");
	}

	HarambeSettings GetSettings()
	{
		return m_Settings;
	}

	void Register(Animal_UrsusArctos harambe)
	{
		if (m_Harambes.Find(harambe) == -1)
			m_Harambes.Insert(harambe);

		if (!m_Ticking)
		{
			m_Ticking = true;
			g_Game.GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(Tick, 1000, true);
		}
	}

	void Unregister(Animal_UrsusArctos harambe)
	{
		m_Harambes.RemoveItem(harambe);
	}

	// ---------------------------------------------------------------- death

	void OnHarambeKilled(Animal_UrsusArctos harambe, Object killer)
	{
		Unregister(harambe);

		string killerName;
		int killerCount;
		PlayerIdentity identity = GetKillerIdentity(killer);
		if (identity)
		{
			killerName = identity.GetName();
			if (m_Tally)
				killerCount = m_Tally.AddKill(identity.GetPlainId(), killerName);
		}

		HarambeDeathMessageSettings cfg = m_Settings.deathMessage;

		// %1 = the killer's name, filled in separately for in-game and (escaped) for Discord.
		string line;
		string name = "";
		if (identity)
		{
			name = killerName;
			if (!cfg.showKillerName)
				name = "another survivor";

			line = "Killed by %1";
			if (cfg.showKillCount && killerCount > 0)
				line += " (their " + Ordinal(killerCount) + " Harambe kill)";
			line += ".";

			// "Killed by X (their 3rd Harambe kill). Monster."
			if (cfg.showKillCount)
			{
				string jab = HarambeMemes.RepeatKillerJab(killerCount);
				if (jab != "")
					line += " " + jab;
			}
		}
		else
		{
			line = HarambeMemes.UnknownKiller();
		}

		string epitaph = HarambeMemes.Epitaph();
		if (epitaph != "")
			line += " " + epitaph;

		string title = HarambeMemes.DeathTitle();

		if (cfg.enabled)
			Broadcast(title, string.Format(line, name), cfg.displaySeconds);

		if (m_Settings.discord.postDeaths)
			PostDiscord(title, line, name);
	}

	// ---------------------------------------------------------------- Harambe kills a player

	void OnPlayerKilledByHarambe(PlayerBase victim)
	{
		// Count every victim, even with both announcements off.
		int victims;
		if (m_Tally)
			victims = m_Tally.AddHarambeVictim();

		HarambeMauledSettings cfg = m_Settings.mauled;
		if (!cfg.enabled && !m_Settings.discord.postPlayerKills)
			return;

		string victimName = "A survivor";
		PlayerIdentity identity = victim.GetIdentity();
		if (identity)
			victimName = identity.GetName();

		string title = HarambeMemes.MauledTitle();
		string line = HarambeMemes.MauledDetail(); // %1 = victim name
		string count = HarambeMemes.VictimCount(victims);
		if (count != "")
			line += " " + count;

		if (cfg.enabled)
			Broadcast(title, string.Format(line, victimName), cfg.displaySeconds);

		if (m_Settings.discord.postPlayerKills)
			PostDiscord(title, line, victimName);
	}

	// Player names are escaped so they can't inject Discord markdown or links.
	protected void PostDiscord(string title, string line, string playerName)
	{
		string detail = string.Format(line, HarambeDiscord.Escape(playerName));
		HarambeDiscord.Post(m_Settings.discord.webhookUrl, ":gorilla: **" + title + ".** " + detail);
	}

	protected PlayerIdentity GetKillerIdentity(Object killer)
	{
		EntityAI killerEntity = EntityAI.Cast(killer);
		if (!killerEntity)
			return null;

		// Melee, or a gun/item held by a player.
		Man killerMan = Man.Cast(killerEntity);
		if (!killerMan)
			killerMan = killerEntity.GetHierarchyRootPlayer();

		// Run over: credit the driver.
		if (!killerMan)
		{
			CarScript vehicle = CarScript.Cast(killerEntity);
			if (vehicle)
			{
				for (int seat = 0; seat < vehicle.CrewSize(); seat++)
				{
					if (vehicle.GetSeatAnimationType(seat) == DayZPlayerConstants.VEHICLESEAT_DRIVER)
						killerMan = vehicle.CrewMember(seat);
				}
			}
		}

		// TODO: grenades and traps need the thrower/placer tracked separately.
		if (!killerMan)
			return null;

		return killerMan.GetIdentity();
	}

	// ---------------------------------------------------------------- tick

	protected void Tick()
	{
		CleanUp();
		if (m_Harambes.Count() == 0)
			return;

		if (m_Settings.chestBeat.enabled)
			TickChestBeat();

		if (m_Settings.sightings.enabled && NowSeconds() >= m_NextSightingTime)
		{
			m_NextSightingTime = NowSeconds() + m_Settings.sightings.cooldownMinutes * 60;
			AnnounceSighting();
		}
	}

	protected void CleanUp()
	{
		for (int i = m_Harambes.Count() - 1; i >= 0; i--)
		{
			Animal_UrsusArctos harambe = m_Harambes[i];
			if (!harambe || !harambe.IsAlive())
				m_Harambes.Remove(i);
		}
	}

	protected void TickChestBeat()
	{
		m_PlayersScratch.Clear();
		g_Game.GetPlayers(m_PlayersScratch);
		if (m_PlayersScratch.Count() == 0)
			return;

		float range = m_Settings.chestBeat.triggerDistanceMeters;
		float rangeSq = range * range;
		float now = NowSeconds();

		HarambeChestBeatSettings cfg = m_Settings.chestBeat;

		foreach (Animal_UrsusArctos harambe : m_Harambes)
		{
			if (now < harambe.Harambe_GetNextChestBeatTime())
				continue;

			vector pos = harambe.GetPosition();
			bool beat = false;
			foreach (Man player : m_PlayersScratch)
			{
				if (!player || !player.IsAlive())
					continue;

				if (vector.DistanceSq(pos, player.GetPosition()) > rangeSq)
					continue;

				if (!beat)
				{
					harambe.Harambe_ChestBeat(now + cfg.cooldownSeconds);
					beat = true;
				}

				if (!cfg.showMessage)
					break;

				PlayerIdentity identity = player.GetIdentity();
				if (identity)
					NotificationSystem.SendNotificationToPlayerIdentityExtended(identity, cfg.displaySeconds, "Harambe is beating his chest", HarambeMemes.ChestBeatDetail());
			}
		}
	}

	protected void AnnounceSighting()
	{
		Animal_UrsusArctos harambe = m_Harambes.GetRandomElement();
		if (!harambe)
			return;

		HarambeTowns.SetUseMapLanguageNames(m_Settings.sightings.useMapLanguageNames);
		string town = HarambeTowns.GetNearest(harambe.GetPosition());
		if (town == "")
			return;

		string title = HarambeMemes.SightingTitle();
		string detail = HarambeMemes.SightingDetail(town);
		Broadcast(title, detail, m_Settings.sightings.displaySeconds);

		if (m_Settings.discord.postSightings)
			HarambeDiscord.Post(m_Settings.discord.webhookUrl, ":gorilla: **" + title + ".** " + detail);
	}

	// ---------------------------------------------------------------- helpers

	protected void Broadcast(string title, string detail, float seconds)
	{
		// A null identity sends to every connected player.
		NotificationSystem.SendNotificationToPlayerIdentityExtended(null, seconds, title, detail);
	}

	protected static float NowSeconds()
	{
		return g_Game.GetTime() / 1000.0;
	}

	static string Ordinal(int n)
	{
		int mod100 = n % 100;
		if (mod100 >= 11 && mod100 <= 13)
			return n.ToString() + "th";

		switch (n % 10)
		{
			case 1: return n.ToString() + "st";
			case 2: return n.ToString() + "nd";
			case 3: return n.ToString() + "rd";
		}
		return n.ToString() + "th";
	}
}
