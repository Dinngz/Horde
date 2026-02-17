class ZH_HordeManager
{
	protected ref ZH_Settings m_Settings;
	protected ref map<string, int> m_PlayerLastHordeTimeMs;
	protected int m_NextCheckTimeMs;

	void ZH_HordeManager()
	{
		m_Settings = ZH_SettingsLoader.Load();
		m_PlayerLastHordeTimeMs = new map<string, int>;
		m_NextCheckTimeMs = 0;
	}

	void Tick()
	{
		if (!GetGame().IsServer())
		{
			return;
		}

		if (!m_Settings || m_Settings.Enabled == 0)
		{
			return;
		}

		int nowMs = GetGame().GetTime();
		if (nowMs < m_NextCheckTimeMs)
		{
			return;
		}

		m_NextCheckTimeMs = nowMs + (m_Settings.CheckIntervalSeconds * 1000);

		if (!IsInConfiguredTimeWindow())
		{
			return;
		}

		array<Man> players = new array<Man>;
		GetGame().GetPlayers(players);
		foreach (Man man : players)
		{
			PlayerBase player = PlayerBase.Cast(man);
			if (!player || !player.IsAlive())
			{
				continue;
			}

			if (!CanTriggerForPlayer(player, nowMs))
			{
				continue;
			}

			float roll = Math.RandomFloatInclusive(0.0, 100.0);
			if (roll > m_Settings.HordeChancePercent)
			{
				continue;
			}

			SpawnHordeOnPlayer(player);
			SetPlayerCooldown(player, nowMs);
		}
	}

	protected bool IsInConfiguredTimeWindow()
	{
		int year;
		int month;
		int day;
		int hour;
		int minute;
		GetGame().GetWorld().GetDate(year, month, day, hour, minute);

		if (m_Settings.StartHour == m_Settings.EndHour)
		{
			return true;
		}

		if (m_Settings.StartHour < m_Settings.EndHour)
		{
			return (hour >= m_Settings.StartHour && hour < m_Settings.EndHour);
		}

		return (hour >= m_Settings.StartHour || hour < m_Settings.EndHour);
	}

	protected bool CanTriggerForPlayer(PlayerBase player, int nowMs)
	{
		PlayerIdentity identity = player.GetIdentity();
		if (!identity)
		{
			return false;
		}

		string playerId = identity.GetId();
		if (!m_PlayerLastHordeTimeMs.Contains(playerId))
		{
			return true;
		}

		int lastMs = m_PlayerLastHordeTimeMs.Get(playerId);
		int cooldownMs = m_Settings.PlayerCooldownSeconds * 1000;
		return (nowMs - lastMs) >= cooldownMs;
	}

	protected void SetPlayerCooldown(PlayerBase player, int nowMs)
	{
		PlayerIdentity identity = player.GetIdentity();
		if (!identity)
		{
			return;
		}

		m_PlayerLastHordeTimeMs.Set(identity.GetId(), nowMs);
	}

	protected void SpawnHordeOnPlayer(PlayerBase player)
	{
		int count = Math.RandomIntInclusive(m_Settings.HordeSizeMin, m_Settings.HordeSizeMax);
		vector playerPos = player.GetPosition();

		for (int i = 0; i < count; i++)
		{
			vector spawnPos = GetRandomSpawnPosition(playerPos);
			string infectedType = GetRandomZombieType();
			EntityAI infected = EntityAI.Cast(GetGame().CreateObjectEx(infectedType, spawnPos, ECE_PLACE_ON_SURFACE));
			if (!infected)
			{
				continue;
			}
		}

		Print(string.Format("[ZombieHorde] Spawned horde of %1 near %2", count, player.GetIdentity().GetName()));
	}

	protected vector GetRandomSpawnPosition(vector center)
	{
		float angle = Math.RandomFloatInclusive(0.0, Math.PI2);
		float radius = Math.RandomFloatInclusive(m_Settings.SpawnRadiusMin, m_Settings.SpawnRadiusMax);

		float x = center[0] + Math.Cos(angle) * radius;
		float z = center[2] + Math.Sin(angle) * radius;
		float y = GetGame().SurfaceY(x, z);

		return Vector(x, y, z);
	}

	protected string GetRandomZombieType()
	{
		int idx = Math.RandomInt(0, m_Settings.ZombieTypes.Count());
		return m_Settings.ZombieTypes.Get(idx);
	}
};
