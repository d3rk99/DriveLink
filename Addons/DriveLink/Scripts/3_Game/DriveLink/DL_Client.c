// DriveLink - client side: the server tells us where to go, we disconnect and connect there.
// Engine calls used (vanilla 1.29 scripts):
//   CGame.GetHostAddress(out address, out port)  "Gets the server address (from client)"  3_game/global/game.c:232
//   CGame.DisconnectSessionForce()                                                        3_game/global/game.c:265
//   CGame.Connect(UIScriptedMenu parent, string ip, int port, string password)            3_game/global/game.c:251
//   DayZGame.OnRPC(PlayerIdentity sender, Object target, int rpc_type, ParamsReadContext) 3_game/dayzgame.c:3104

class DL_LanMemory
{
	ref array<string> hosts = new array<string>;
}

class DL_Net
{
	// Private / local addresses (RFC 1918 + loopback). A player who joined us on one of these is on our network.
	static bool IsLocalAddress(string a)
	{
		if (a == "" || a == "localhost" || a.IndexOf("127.") == 0 || a.IndexOf("10.") == 0 || a.IndexOf("192.168.") == 0)
			return true;
		if (a.IndexOf("172.") == 0)
		{
			TStringArray parts = new TStringArray;
			a.Split(".", parts);
			if (parts.Count() >= 2)
			{
				int second = parts[1].ToInt();
				return second >= 16 && second <= 31;
			}
		}
		return false;
	}

	// LAN addresses this PC has joined a server on (kept in $profile:DriveLink_lan.json on the client). 2026-10-19:
	// Derk went Chernarus (LAN) -> Livonia on another network -> back: joined via a public address, so he was sent to
	// Chernarus's PUBLIC address, which his own router can't loop back to ("unreachable"). A LAN address this PC has
	// reached before is on its network, whatever way it came in this time.
	static const string LAN_FILE = "$profile:DriveLink_lan.json";
	static ref DL_LanMemory s_Lan;

	static DL_LanMemory Lan()
	{
		if (!s_Lan)
		{
			string err;
			if (!FileExist(LAN_FILE) || !JsonFileLoader<DL_LanMemory>.LoadFile(LAN_FILE, s_Lan, err) || !s_Lan)
				s_Lan = new DL_LanMemory();
		}
		return s_Lan;
	}

	static void RememberLan(string host)
	{
		if (!IsLocalAddress(host) || host == "" || host.IndexOf("127.") == 0 || Lan().hosts.Find(host) >= 0)
			return;
		Lan().hosts.Insert(host);
		string err;
		JsonFileLoader<DL_LanMemory>.SaveFile(LAN_FILE, Lan(), err);
		DL_Log.Detail("remembered " + host + " as a LAN server address of this PC");
	}

	// Which address of the target this client should use, decided by how it reached the current server.
	static string PickHost(DL_ServerInfo t, string joinedVia)
	{
		if (!t)
			return "";
		bool onLan = IsLocalAddress(joinedVia) || (t.lanHost != "" && joinedVia == t.lanHost) || (t.lanHost != "" && Lan().hosts.Find(t.lanHost) >= 0);
		if (onLan && t.lanHost != "")
			return t.lanHost;
		if (t.publicHost != "")
			return t.publicHost;
		return t.lanHost;
	}
}

modded class DayZGame
{
	protected ref DL_ServerInfo m_DL_Next;
	protected ref DL_TransitionFilm m_DL_Transition;
	protected bool m_DL_TransitionKey;
	protected bool m_DL_TransferLogin;
	protected int m_DL_SceneId;                                  // the menu scene being received in parts
	protected ref array<string> m_DL_SceneParts = new array<string>;
	protected int m_DL_SceneGot;
#ifdef DL_DEV
	// -dlFindTest: in the main menu, the three find demos one after another, then the game quits (unattended tests)
	protected ref DL_FilmPlayer m_DL_FindTest;
	protected int m_DL_FindTestN = -1;
	protected float m_DL_FindTestT;
	// -dlTrailTest: the interactive trail with made-up voters, two trips, then the game quits
	protected ref DL_TrailTest m_DL_TrailTest;
	protected int m_DL_TrailTestN = -1;
#endif

	bool DL_IsTransferLogin()
	{
		return m_DL_TransferLogin;
	}

	void DL_ClearTransferLogin()
	{
		m_DL_TransferLogin = false;
	}

	DL_TransitionFilm DL_Transition()
	{
		if (!m_DL_Transition)
			m_DL_Transition = new DL_TransitionFilm();
		return m_DL_Transition;
	}

	void DL_LoginTimerClosed(Widget root)
	{
		if (m_DL_Transition)
			m_DL_Transition.LoginTimerClosed(root);
	}

	override void OnUpdate(bool doSim, float timeslice)
	{
		super.OnUpdate(doSim, timeslice);
#ifdef DL_DEV
		DL_FindTest(timeslice);
#endif
		string prototype;
		if (!IsDedicatedServer() && CommandlineGetParam("dlTransitionDemo", prototype))
		{
			bool pressed = KeyState(KeyCode.KC_F8) != 0;
			if (pressed && !m_DL_TransitionKey)
				DL_Transition().Demo();
			m_DL_TransitionKey = pressed;
		}
	}
#ifdef DL_DEV
	protected void DL_TrailTestTick(float dt)
	{
		m_DL_FindTestT += Math.Min(dt, 0.05);
		if (m_DL_TrailTestN < 0)
		{
			if (m_DL_FindTestT < 20)
				return;
			m_DL_TrailTestN = 0;
			m_DL_TrailTest = new DL_TrailTest();
			m_DL_TrailTest.Start(0);
			return;
		}
		if (!m_DL_TrailTest)
			return;
		if (!m_DL_TrailTest.Done())
		{
			m_DL_TrailTest.Update(Math.Min(dt, 0.05));
			return;
		}
		m_DL_TrailTestN++;
		if (m_DL_TrailTestN < 2)
		{
			m_DL_TrailTest = new DL_TrailTest();
			m_DL_TrailTest.Start(m_DL_TrailTestN);
			return;
		}
		m_DL_TrailTest = null;
		DL_Log.Info("trail test: done, quitting");
		RequestExit(0);
	}

	protected void DL_FindTest(float dt)
	{
		string arg;
		// -dlTrailAuto: back in the main menu after the server (the trip went, or the test server shut down): quit
		// (-dlTrailAutoArrive: it goes on to the destination instead; DL_ClientHud quits after the arrival)
		string arriveArg;
		if (!IsDedicatedServer() && DL_TrailView.s_AutoInGame && CommandlineGetParam("dlTrailAuto", arg) && !CommandlineGetParam("dlTrailAutoArrive", arriveArg) && GetMissionState() == DayZGame.MISSION_STATE_MAINMENU)
		{
			m_DL_FindTestT += Math.Min(dt, 0.05);
			if (m_DL_FindTestT > 12)
			{
				DL_TrailView.s_AutoInGame = false;
				DL_Log.Info("trail auto: back in the main menu, quitting");
				RequestExit(0);
			}
			return;
		}
		if (!IsDedicatedServer() && CommandlineGetParam("dlTrailTest", arg) && GetMissionState() == DayZGame.MISSION_STATE_MAINMENU)
		{
			DL_TrailTestTick(dt);
			return;
		}
		if (IsDedicatedServer() || !CommandlineGetParam("dlFindTest", arg) || GetMissionState() != DayZGame.MISSION_STATE_MAINMENU)
			return;
		m_DL_FindTestT += Math.Min(dt, 0.05);
		if (m_DL_FindTestN < 0)
		{
			if (m_DL_FindTestT < 20)
				return;                      // the menu settles first
			m_DL_FindTestN = 0;
			m_DL_FindTest = new DL_FilmPlayer();
			m_DL_FindTest.Play(DL_FilmPlayer.FindDemo(0));
			DL_Log.Info("find test: film 0 started");
			return;
		}
		if (!m_DL_FindTest)
			return;
		if (m_DL_FindTest.IsPlaying())
		{
			m_DL_FindTest.Update(Math.Min(dt, 0.05));
			return;
		}
		m_DL_FindTestN++;
		if (m_DL_FindTestN < 4)
		{
			m_DL_FindTest.Play(DL_FilmPlayer.FindDemo(m_DL_FindTestN));
			DL_Log.Info("find test: film " + m_DL_FindTestN.ToString() + " started");
			return;
		}
		m_DL_FindTest = null;
		DL_Log.Info("find test: done, quitting");
		RequestExit(0);
	}
#endif

	protected string m_DL_NoticeCaption;
	protected string m_DL_Notice;    // shown as a dialog in the main menu after a RPC_KICK

	bool DL_HasPending()
	{
		return m_DL_Next != null;
	}

	bool DL_HasNotice()
	{
		return m_DL_Notice != "";
	}

	// Called from the main menu (5_Mission DL_MainMenu). UIManager.ShowDialog (3_game/tools/uimanager.c:45),
	// DBT_/DBB_/DMT_ constants are engine-defined (listed in 3_game/gameplay.c:617-633), used with a null handler
	// the same way as ingamemenuxbox.c:306.
	void DL_ShowNotice()
	{
		if (m_DL_Notice == "")
			return;
		GetUIManager().ShowDialog(DL_Lang.T(m_DL_NoticeCaption), DL_Lang.T(m_DL_Notice), 4810, DBT_OK, DBB_OK, DMT_INFO, null);
		m_DL_Notice = "";
	}

	override void OnRPC(PlayerIdentity sender, Object target, int rpc_type, ParamsReadContext ctx)
	{
		if (rpc_type == DL_Const.RPC_TRANSITION && IsClient())
		{
			DL_Transition().Receive(ctx);
			return;
		}
		if (rpc_type == DL_Const.RPC_MENU_SCENE && IsClient())
		{
			DL_TakeScenePart(ctx);
			return;
		}
		if (rpc_type == DL_Const.RPC_KICK && IsClient())
		{
			DL_ClearTransferLogin();
			DL_Transition().Stop("server notice");
			string caption;
			string text;
			if (!ctx.Read(caption) || !ctx.Read(text))
				return;
			DL_Log.Detail("server sends us away: " + text);
			m_DL_NoticeCaption = caption;
			m_DL_Notice = text;
			GetCallQueue(CALL_CATEGORY_SYSTEM).Call(DisconnectSessionForce);
			return;
		}
		if (rpc_type == DL_Const.RPC_REDIRECT && IsClient())
		{
			string json;
			if (!ctx.Read(json))
				return;
			DL_Redirect r;
			string err;
			JsonSerializer js = new JsonSerializer();
			if (!js.ReadFromString(r, json, err) || !r || !r.target)
			{
				DL_Log.Warn("bad redirect: " + err);
				return;
			}
			string joinedVia;
			int joinedPort;
			GetHostAddress(joinedVia, joinedPort);
			DL_Net.RememberLan(joinedVia);
			string host = DL_Net.PickHost(r.target, joinedVia);
			string dlMsg134 = "redirect to " + r.target.name + " (" + r.reason;
			dlMsg134 += "): joined via " + joinedVia + " -> using " + host;
			dlMsg134 += ":" + r.target.port.ToString();
			DL_Log.Detail(dlMsg134);
			if (host == "")
			{
				DL_Transition().Stop("destination has no usable address");
				return;
			}
			m_DL_Next = r.target;
			// a DriveLink arrival next: through a zone, or sent on to where the character is (after the travel time, the
			// first login goes to the last server and is sent on with "owner"); an "owner" login that turns out to be a
			// plain login is cleared by DriveLink_ZenLogin after a while
			m_DL_TransferLogin = r.reason == "zone" || r.reason == "owner";
			m_DL_Next.lanHost = host; // the address we decided on; DL_Reconnect uses it
			if (r.reason == "zone")
				DL_Transition().Start(r.target.name);
			else
				DL_Transition().Stop("redirect without a travel preview");
			GetCallQueue(CALL_CATEGORY_SYSTEM).Call(DisconnectSessionForce);
			return;
		}
		super.OnRPC(sender, target, rpc_type, ctx);
	}

	// RPC_MENU_SCENE: int id, int part, int parts, string chunk; complete = saved for the main menu (DL_MenuScene)
	protected void DL_TakeScenePart(ParamsReadContext ctx)
	{
		int id;
		int part;
		int parts;
		string chunk;
		if (!ctx.Read(id) || !ctx.Read(part) || !ctx.Read(parts) || !ctx.Read(chunk) || parts < 1 || part < 0 || part >= parts)
			return;
		if (id != m_DL_SceneId || m_DL_SceneParts.Count() != parts)
		{
			m_DL_SceneId = id;
			m_DL_SceneParts.Clear();
			for (int i = 0; i < parts; i++)
				m_DL_SceneParts.Insert("");
			m_DL_SceneGot = 0;
		}
		if (m_DL_SceneParts[part] == "")
			m_DL_SceneGot++;
		m_DL_SceneParts[part] = chunk;
		if (m_DL_SceneGot < parts)
			return;
		string json = "";
		foreach (string pc : m_DL_SceneParts)
			json += pc;
		m_DL_SceneParts.Clear();
		m_DL_SceneId = 0;
		DL_MenuScene scene;
		string err;
		JsonSerializer js = new JsonSerializer();
		if (!js.ReadFromString(scene, json, err) || !scene || !scene.members)
		{
			DL_Log.Warn("menu scene unreadable: " + err);
			return;
		}
		scene.until = DL_MenuScene.Now() + scene.seconds;
		scene.Save();
		DL_Log.Detail("menu scene saved: " + scene.vehicles.Count().ToString() + " vehicles, " + scene.members.Count().ToString() + " people, " + scene.seconds.ToString() + " s to " + scene.target);
	}

	// Called from the main menu once we are disconnected (5_Mission DL_MainMenu).
	void DL_Reconnect(UIScriptedMenu parent)
	{
		if (!m_DL_Next)
			return;
		DL_ServerInfo t = m_DL_Next;
		m_DL_Next = null;
		DL_Log.Detail("connecting to " + t.name + " " + t.lanHost + ":" + t.port.ToString());
		Connect(parent, t.lanHost, t.port, t.password);
	}
}
