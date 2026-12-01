// Harambe main mod.
// Adds Animal_Harambe, a new animal built on the vanilla brown bear, plus the
// server-side scripts (death message, Discord, kill tally, sightings, chest-beat).
// Vanilla bears are left alone; the Harambe_AllBears add-on converts them.

class CfgPatches
{
	class Harambe
	{
		units[] = {"Animal_Harambe"};
		weapons[] = {};
		requiredVersion = 0.1;
		// DZ_Animals_ursus_arctos = P:\DZ\animals_bliss\ursus_arctos\config.cpp
		requiredAddons[] = {"DZ_Data", "DZ_Scripts", "DZ_Animals_ursus_arctos"};
	};
};

class CfgMods
{
	class Harambe
	{
		dir = "Harambe";
		name = "Harambe";
		author = "Harambe mod team";
		type = "mod";
		dependencies[] = {"World"};
		class defs
		{
			class worldScriptModule
			{
				value = "";
				files[] = {"Harambe/scripts/4_World"};
			};
		};
	};
};

class CfgVehicles
{
	class AnimalBase;
	class Animal_UrsusArctos: AnimalBase
	{
		class Skinning;
	};

	class Animal_Harambe: Animal_UrsusArctos
	{
		scope = 2;
		displayName = "Harambe";
		descriptionShort = "A western lowland silverback gorilla. Approach with respect.";

		// Read by scripts/4_World/Harambe/Animal_UrsusArctos.c
		harambe_isHarambe = 1;
		// Played on clients for the chest-beat warning.
		// Placeholder until the gorilla sounds land.
		harambe_chestBeatSoundSet = "BearRoarShort_SoundSet";

		// Placeholder coat until the real model lands (Phase 2: model = "\Harambe\data\harambe.p3d").
		// The vanilla bear p3d has two hidden selections: body_injury = the body, flags = the fur cards.
		// Flat near-black body; the fur cards get a fully transparent texture so they disappear.
		hiddenSelections[] = {"body_injury", "flags"};
		hiddenSelectionsTextures[] = {"#(argb,8,8,3)color(0.04,0.04,0.04,1,co)", "#(argb,8,8,3)color(0,0,0,0,co)"};

		class Skinning: Skinning
		{
			// Bananas. Obviously.
			class ObtainedBananas
			{
				item = "Banana";
				count = 6;
				quantityMinMaxCoef[] = {0.6, 1};
				transferToolDamageCoef = 1;
			};
		};
	};
};
