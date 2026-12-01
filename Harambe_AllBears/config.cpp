// Harambe: All Bears add-on.
// Requires the main Harambe mod. Turns every vanilla brown bear into Harambe,
// with no mission-file edits. Leave this add-on out to keep stock bears and
// spawn Animal_Harambe from db/events.xml instead (see server-snippets/).

class CfgPatches
{
	class Harambe_AllBears
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = {"Harambe"};
	};
};

class CfgVehicles
{
	class AnimalBase;
	class Animal_UrsusArctos: AnimalBase
	{
		displayName = "Harambe";
		descriptionShort = "A western lowland silverback gorilla. He did nothing wrong.";
		harambe_isHarambe = 1;
		harambe_chestBeatSoundSet = "BearRoarShort_SoundSet";

		// Same placeholder coat as Animal_Harambe (see Harambe/config.cpp).
		hiddenSelections[] = {"body_injury", "flags"};
		hiddenSelectionsTextures[] = {"#(argb,8,8,3)color(0.04,0.04,0.04,1,co)", "#(argb,8,8,3)color(0,0,0,0,co)"};

		class Skinning
		{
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
