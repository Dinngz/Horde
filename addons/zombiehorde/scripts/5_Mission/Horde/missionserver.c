modded class MissionServer
{
	protected ref ZH_HordeManager m_ZH_HordeManager;

	override void OnInit()
	{
		super.OnInit();
		m_ZH_HordeManager = new ZH_HordeManager();
		Print("[ZombieHorde] Horde manager initialized.");
	}

	override void OnUpdate(float timeslice)
	{
		super.OnUpdate(timeslice);

		if (m_ZH_HordeManager)
		{
			m_ZH_HordeManager.Tick();
		}
	}
};
