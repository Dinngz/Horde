class CfgPatches
{
	class ZombieHorde
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = {"DZ_Data", "DZ_Scripts"};
	};
};

class CfgMods
{
	class ZombieHorde
	{
		dir = "ZombieHorde";
		name = "ZombieHorde";
		type = "mod";
		author = "Codex";
		version = "1.0";
		dependencies[] = {"Game", "World", "Mission"};

		class defs
		{
			class gameScriptModule
			{
				value = "";
				files[] = {"ZombieHorde/scripts/3_Game"};
			};
			class worldScriptModule
			{
				value = "";
				files[] = {"ZombieHorde/scripts/4_World"};
			};
			class missionScriptModule
			{
				value = "";
				files[] = {"ZombieHorde/scripts/5_Mission"};
			};
		};
	};
};
