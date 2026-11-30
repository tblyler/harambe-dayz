// Nearest named settlement lookup, read from the current map's CfgWorlds config.
// Works on any map that defines CfgWorlds <world> Names (all official maps do).
//
// Chernarus stores display names in Cyrillic (name="Черногорск") but the class
// names are Latin (Settlement_Chernogorsk), so by default we derive the name from
// the class name and fall back to the config name.

class HarambeTowns
{
	protected static ref array<string> s_Names;
	protected static ref array<vector> s_Positions;

	protected static bool s_UseMapLanguageNames;

	static void SetUseMapLanguageNames(bool useMapLanguage)
	{
		if (s_UseMapLanguageNames != useMapLanguage)
			s_Names = null; // force reload
		s_UseMapLanguageNames = useMapLanguage;
	}

	protected static void Init()
	{
		s_Names = new array<string>();
		s_Positions = new array<vector>();

		string root = "CfgWorlds " + g_Game.GetWorldName() + " Names";
		if (!g_Game.ConfigIsExisting(root))
		{
			Print("[Harambe] No town names found at " + root);
			return;
		}

		// First pass: settlements only. If the map labels them differently, take every named place.
		LoadEntries(root, true);
		if (s_Names.Count() == 0)
			LoadEntries(root, false);

		Print("[Harambe] Loaded " + s_Names.Count() + " town names for " + g_Game.GetWorldName());
	}

	protected static void LoadEntries(string root, bool settlementsOnly)
	{
		int count = g_Game.ConfigGetChildrenCount(root);
		for (int i = 0; i < count; i++)
		{
			string child;
			g_Game.ConfigGetChildName(root, i, child);
			string path = root + " " + child;

			string mapName;
			g_Game.ConfigGetText(path + " name", mapName);
			if (mapName == "")
				continue;

			string name = mapName;
			if (!s_UseMapLanguageNames)
			{
				string latinName = NameFromClass(child);
				if (latinName != "")
					name = latinName;
			}

			if (settlementsOnly)
			{
				string type;
				g_Game.ConfigGetText(path + " type", type);
				if (!IsSettlementType(type))
					continue;
			}

			TFloatArray pos = new TFloatArray();
			g_Game.ConfigGetFloatArray(path + " position", pos);
			if (pos.Count() < 2)
				continue;

			s_Names.Insert(name);
			s_Positions.Insert(Vector(pos[0], 0, pos[1]));
		}
	}

	// "Settlement_Stary_Sobor" -> "Stary Sobor". Returns "" if the class isn't named that way.
	protected static string NameFromClass(string className)
	{
		string prefix = "Settlement_";
		if (className.IndexOf(prefix) != 0)
			return "";

		string name = className.Substring(prefix.Length(), className.Length() - prefix.Length());
		name.Replace("_", " ");
		return name;
	}

	protected static bool IsSettlementType(string type)
	{
		type.ToLower();
		return type.Contains("capital") || type.Contains("city") || type.Contains("village");
	}

	// Returns "" if the map has no names.
	static string GetNearest(vector position)
	{
		if (!s_Names)
			Init();

		string best = "";
		float bestDistSq = float.MAX;
		vector flat = Vector(position[0], 0, position[2]);

		for (int i = 0; i < s_Names.Count(); i++)
		{
			float distSq = vector.DistanceSq(flat, s_Positions[i]);
			if (distSq < bestDistSq)
			{
				bestDistSq = distSq;
				best = s_Names[i];
			}
		}
		return best;
	}
}
