// Applies damageMultiplier to hits players take from Harambe.

modded class PlayerBase
{
	override void EEHitBy(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		super.EEHitBy(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);

		if (!g_Game.IsServer() || !damageResult || !IsAlive())
			return;

		Animal_UrsusArctos attacker = Animal_UrsusArctos.Cast(source);
		if (!attacker || !attacker.IsHarambe())
			return;

		float multiplier = HarambeManager.Get().GetSettings().damageMultiplier;
		if (multiplier == 1.0)
			return;

		// Positive extra = more damage, negative = refund.
		float extra = multiplier - 1.0;
		AddHealth("", "Health", -damageResult.GetDamage("", "Health") * extra);
		AddHealth("", "Blood", -damageResult.GetDamage("", "Blood") * extra);
	}
}
