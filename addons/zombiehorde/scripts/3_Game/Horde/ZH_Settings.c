class ZH_Settings
{
	int Enabled = 1;
	int StartHour = 22;
	int EndHour = 5;
	int CheckIntervalSeconds = 300;
	float HordeChancePercent = 25.0;
	int HordeSizeMin = 12;
	int HordeSizeMax = 24;
	float SpawnRadiusMin = 60.0;
	float SpawnRadiusMax = 120.0;
	int PlayerCooldownSeconds = 1800;
	ref array<string> ZombieTypes;

	void ZH_Settings()
	{
		if (!ZombieTypes)
		{
			ZombieTypes = new array<string>;
			ZombieTypes.Insert("ZmbM_CitizenASkinny_Brown");
			ZombieTypes.Insert("ZmbM_CitizenBFat_Blue");
			ZombieTypes.Insert("ZmbM_ConstrWorkerNormal_Beige");
			ZombieTypes.Insert("ZmbF_HikerSkinny_Green");
			ZombieTypes.Insert("ZmbM_FishermanOld_Grey");
			ZombieTypes.Insert("ZmbM_PolicemanFat");
			ZombieTypes.Insert("ZmbM_PrisonerSkinny");
			ZombieTypes.Insert("ZmbF_VillagerOld_Green");
		}
	}
};

class ZH_SettingsLoader
{
	static const string ZH_FOLDER = "$profile:ZombieHorde";
	static const string ZH_SETTINGS_FILE = "$profile:ZombieHorde/Settings.json";

	static ref ZH_Settings Load()
	{
		ref ZH_Settings settings = new ZH_Settings;

		if (!FileExist(ZH_FOLDER))
		{
			MakeDirectory(ZH_FOLDER);
		}

		if (!FileExist(ZH_SETTINGS_FILE))
		{
			JsonFileLoader<ZH_Settings>.JsonSaveFile(ZH_SETTINGS_FILE, settings);
			Print("[ZombieHorde] Created default settings: " + ZH_SETTINGS_FILE);
			return settings;
		}

		JsonFileLoader<ZH_Settings>.JsonLoadFile(ZH_SETTINGS_FILE, settings);
		if (!settings.ZombieTypes || settings.ZombieTypes.Count() == 0)
		{
			settings.ZombieTypes = new array<string>;
			settings.ZombieTypes.Insert("ZmbM_CitizenASkinny_Brown");
		}

		return settings;
	}
};
