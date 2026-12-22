// DriveLink starting server (hub Servers page): who died on this server. The hub is told (/api/died); when this is
// not the starting server, the hub hands his next life to the starting server and his respawn here is sent there.
// 4_World can't call the mission (5_Mission): queued here, MissionServer.OnUpdate takes it (DL_TakeDeaths).
class DL_Deaths
{
	protected static ref array<string> s_Queue;
	protected static ref map<string, PlayerBase> s_Bodies;

	static array<string> Queue()
	{
		if (!s_Queue)
			s_Queue = new array<string>;
		return s_Queue;
	}

	// who the queued deaths were: their mods' data is read a moment later, once every mod has taken its death penalty
	static map<string, PlayerBase> Bodies()
	{
		if (!s_Bodies)
			s_Bodies = new map<string, PlayerBase>;
		return s_Bodies;
	}
}

modded class PlayerBase
{
	override void EEKilled(Object killer)
	{
		super.EEKilled(killer);
		if (g_Game.IsServer() && GetIdentity())
		{
			DL_Deaths.Queue().Insert(GetIdentity().GetPlainId());
			DL_Deaths.Bodies().Set(GetIdentity().GetPlainId(), this);
		}
	}
}
