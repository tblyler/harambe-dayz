// Player side: applies damageMultiplier to hits from Harambe, and announces it
// when Harambe kills a player (directly, or by bleeding out soon after his attack).

modded class PlayerBase
{
	// g_Game.GetTime() of Harambe's last hit on this player, server only. 0 = never.
	protected int m_Harambe_LastHitTime;

	override void EEHitBy(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		super.EEHitBy(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);

		if (!g_Game.IsServer())
			return;

		Animal_UrsusArctos attacker = Animal_UrsusArctos.Cast(source);
		if (!attacker || !attacker.IsHarambe())
			return;

		m_Harambe_LastHitTime = g_Game.GetTime();

		if (!damageResult || !IsAlive())
			return;

		float multiplier = HarambeManager.Get().GetSettings().damageMultiplier;
		if (multiplier == 1.0)
			return;

		// Positive extra = more damage, negative = refund.
		float extra = multiplier - 1.0;
		AddHealth("", "Health", -damageResult.GetDamage("", "Health") * extra);
		AddHealth("", "Blood", -damageResult.GetDamage("", "Blood") * extra);
	}

	override void EEKilled(Object killer)
	{
		// Before super: identity and state are still intact.
		if (g_Game.IsServer() && Harambe_WasKilledByHarambe(killer))
			HarambeManager.Get().OnPlayerKilledByHarambe(this);

		super.EEKilled(killer);
	}

	protected bool Harambe_WasKilledByHarambe(Object killer)
	{
		// Killed outright.
		Animal_UrsusArctos animal = Animal_UrsusArctos.Cast(killer);
		if (animal)
			return animal.IsHarambe();

		if (m_Harambe_LastHitTime == 0)
			return false;

		// Bled out (or similar) after his attack: only if nobody and nothing else gets the credit.
		if (killer && killer != this)
		{
			EntityAI killerEntity = EntityAI.Cast(killer);
			if (!killerEntity || killerEntity.GetHierarchyRootPlayer() != this)
				return false;
		}

		float window = HarambeManager.Get().GetSettings().mauled.creditWindowSeconds;
		return g_Game.GetTime() - m_Harambe_LastHitTime <= window * 1000;
	}
}
