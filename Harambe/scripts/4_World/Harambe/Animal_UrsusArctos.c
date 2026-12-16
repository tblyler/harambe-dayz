// Hooks the vanilla bear. Behaviour only switches on for classes whose config
// sets harambe_isHarambe = 1: Animal_Harambe always, and the vanilla bear
// when the Harambe_AllBears add-on is loaded. Stock bears are untouched.

const int HARAMBE_RPC_CHEST_BEAT = 18640528;

modded class Animal_UrsusArctos
{
	protected bool m_Harambe_IsHarambe;
	protected float m_Harambe_NextChestBeatTime;
	// Last thing that hit him, so a kill finished by the health multiplier's
	// script damage (which has no source) still credits the right player.
	protected EntityAI m_Harambe_LastAttacker;
	protected int m_Harambe_LastHitTime;

	void Animal_UrsusArctos()
	{
		m_Harambe_IsHarambe = g_Game.ConfigGetInt("CfgVehicles " + GetType() + " harambe_isHarambe") == 1;
	}

	bool IsHarambe()
	{
		return m_Harambe_IsHarambe;
	}

	override void EEInit()
	{
		super.EEInit();

		if (m_Harambe_IsHarambe && g_Game.IsServer() && IsAlive())
			HarambeManager.Get().Register(this);
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);

		if (m_Harambe_IsHarambe && g_Game.IsServer())
		{
			HarambeManager manager = HarambeManager.GetIfExists();
			if (manager)
				manager.Unregister(this);
		}
	}

	override void EEKilled(Object killer)
	{
		super.EEKilled(killer);

		if (!m_Harambe_IsHarambe || !g_Game.IsServer())
			return;

		Object credit = killer;
		if ((!credit || credit == this) && m_Harambe_LastAttacker && g_Game.GetTime() - m_Harambe_LastHitTime < 5000)
			credit = m_Harambe_LastAttacker;

		HarambeManager.Get().OnHarambeKilled(this, credit);
	}

	override void EEHitBy(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		super.EEHitBy(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);

		if (!m_Harambe_IsHarambe || !g_Game.IsServer())
			return;

		// Record before the AddHealth below, which can kill him (and run EEKilled) on the spot.
		if (source && source != this)
		{
			m_Harambe_LastAttacker = source;
			m_Harambe_LastHitTime = g_Game.GetTime();
		}

		if (!IsAlive() || !damageResult)
			return;

		// Approximate health multiplier: give back (or take extra) health after each hit.
		// A single hit larger than his remaining health still kills him.
		float multiplier = HarambeManager.Get().GetSettings().healthMultiplier;
		if (multiplier == 1.0)
			return;

		float keep = 1.0 - 1.0 / multiplier;

		float damage = damageResult.GetDamage("", "Health");
		if (damage > 0)
			AddHealth("", "Health", damage * keep);

		// Zones too: the bear's Zone_Head has fatalInjuryCoef 0.1, so headshots would
		// otherwise kill him at the vanilla rate no matter how much global health he has.
		if (dmgZone != "")
		{
			float zoneDamage = damageResult.GetDamage(dmgZone, "Health");
			if (zoneDamage > 0)
				AddHealth(dmgZone, "Health", zoneDamage * keep);
		}
	}

	// ---------------------------------------------------------------- chest-beat

	float Harambe_GetNextChestBeatTime()
	{
		return m_Harambe_NextChestBeatTime;
	}

	// Server: trigger the warning on every client that can see him.
	void Harambe_ChestBeat(float nextAllowedTime)
	{
		m_Harambe_NextChestBeatTime = nextAllowedTime;

		if (g_Game.IsMultiplayer())
			g_Game.RPCSingleParam(this, HARAMBE_RPC_CHEST_BEAT, new Param1<int>(0), true, null);

		// Listen server / offline mode has no remote client to receive the RPC.
		if (!g_Game.IsDedicatedServer())
			Harambe_PlayChestBeat();
	}

	override void OnRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
	{
		super.OnRPC(sender, rpc_type, ctx);

		if (rpc_type == HARAMBE_RPC_CHEST_BEAT && !g_Game.IsDedicatedServer())
			Harambe_PlayChestBeat();
	}

	protected void Harambe_PlayChestBeat()
	{
		string soundSet;
		g_Game.ConfigGetText("CfgVehicles " + GetType() + " harambe_chestBeatSoundSet", soundSet);
		if (soundSet == "")
			return;

		EffectSound sound = SEffectManager.PlaySoundOnObject(soundSet, this);
		if (sound)
			sound.SetAutodestroy(true);
	}
}
