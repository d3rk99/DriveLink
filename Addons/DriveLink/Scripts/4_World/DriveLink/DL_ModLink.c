// Other mods' progress that travels with a player: Terje skills, Expansion (Hardline) reputation.
// Both mods stay optional: every line that names their classes is inside their own #ifdef, and the links are found by
// name, so neither mod is needed and the -mod= order doesn't matter. Only their public functions are called.
//   leaving   Capture -> DL_PlayerData.mods (DL_Snapshot)
//   arriving  Arrived + Apply, right after InvokeOnConnect (DL_MissionServer.DL_LandMods)
//   a death away from the starting server: Capture -> hub (/api/died) -> Apply on his next login there
class DL_ModLink
{
	string Mod() { return ""; }
	bool Ready(PlayerBase p) { return true; }                // the mod has set him up: Apply can write now
	bool Capture(PlayerBase p, DL_ModState s) { return false; } // false = nothing to take along
	void Apply(PlayerBase p, DL_ModState s) {}
	void Arrived(PlayerBase p, DL_PlayerData d) {}           // every arrival, whatever travelled with him
}

class DL_ModLinks
{
	static const string TERJE_SKILLS = "terje_skills";
	static const string EXPANSION_REPUTATION = "expansion_reputation";
	protected static ref array<ref DL_ModLink> s_All;
	protected static ref map<string, bool> s_Off;

	// Loop over a local variable, never "foreach (... : All())": the engine frees the entries of a returned array
	// while it walks it (test 2026-12-21: the second link was gone after the first loop).
	static array<ref DL_ModLink> All()
	{
		if (!s_All)
		{
			s_All = new array<ref DL_ModLink>;
			array<string> names = {"DL_TerjeLink", "DL_ExpansionLink"};
			foreach (string n : names)
			{
				typename t = n.ToType();
				if (!t)
					continue;
				DL_ModLink l = DL_ModLink.Cast(t.Spawn());
				if (l)
					s_All.Insert(l);
			}
		}
		return s_All;
	}

	// config.json: this server neither sends nor takes this mod's progress
	static void SetOff(string mod, bool off)
	{
		if (!s_Off)
			s_Off = new map<string, bool>;
		s_Off.Set(mod, off);
	}

	static bool IsOff(string mod)
	{
		return s_Off && s_Off.Get(mod);
	}

	static string Names()
	{
		string text = "";
		array<ref DL_ModLink> all = All();
		foreach (DL_ModLink l : all)
		{
			if (IsOff(l.Mod()))
				continue;
			if (text != "")
				text += ", ";
			text += l.Mod();
		}
		if (text == "")
			return "nothing";
		return text;
	}

	static void Capture(PlayerBase p, array<ref DL_ModState> into)
	{
		array<ref DL_ModLink> all = All();
		foreach (DL_ModLink l : all)
		{
			if (IsOff(l.Mod()))
				continue;
			DL_ModState s = new DL_ModState();
			s.mod = l.Mod();
			if (l.Capture(p, s))
				into.Insert(s);
		}
	}

	static void Arrived(PlayerBase p, DL_PlayerData d)
	{
		array<ref DL_ModLink> all = All();
		foreach (DL_ModLink l : all)
			l.Arrived(p, d);
	}

	// this server's link for a travelled state; null = that mod isn't here, or it is switched off
	protected static DL_ModLink Find(DL_ModState s)
	{
		if (!s || IsOff(s.mod))
			return null;
		array<ref DL_ModLink> all = All();
		for (int i = 0; i < all.Count(); i++)
		{
			if (all[i].Mod() == s.mod)
				return all[i];
		}
		return null;
	}

	// Takes what it could apply (or what has no use here) off the list; returns how many still wait for their mod.
	static int Apply(string sid, PlayerBase p, array<ref DL_ModState> list)
	{
		if (!list)
			return 0;
		for (int i = list.Count() - 1; i >= 0; i--)
		{
			DL_ModState s = list[i];
			DL_ModLink link = Find(s);
			if (link)
			{
				if (!link.Ready(p))
					continue;
				link.Apply(p, s);
				DL_Log.Info(sid + ": " + s.mod + " came along (" + s.v.Count().ToString() + " values)");
			}
			else if (s)
				DL_Log.Detail(sid + ": " + s.mod + " has no use on this server");
			list.Remove(i);
		}
		return list.Count();
	}
}

#ifdef TERJE_CORE_MOD
class DL_TerjeLink : DL_ModLink
{
	override string Mod()
	{
		return DL_ModLinks.TERJE_SKILLS;
	}

	override bool Ready(PlayerBase p)
	{
		return p.GetTerjeProfile() != null;
	}

	// An arrival is a character that goes on living, not a respawn: Terje would reset his skills (when the server
	// resets them on death) and open its start screen, which strips him.
	override void Arrived(PlayerBase p, DL_PlayerData d)
	{
		p.SetTerjePlayerSpawnState(2);
		// a server that keeps blood types would put its own back on him
		if (p.GetTerjeProfile() && p.GetTerjeProfile().GetBloodType() != -1 && d.bloodType >= 0)
			p.GetTerjeProfile().SetBloodType(d.bloodType);
	}

#ifdef TERJE_SKILLS_MOD
	override bool Capture(PlayerBase p, DL_ModState s)
	{
		TerjePlayerProfile f = p.GetTerjeProfile();
		// just died: Terje has already taken the profile off the body (penalty included), its database still has it
		if (!f && (!GetTerjeDatabase() || !GetTerjeDatabase().GetPlayerProfile(p.GetCachedID(), f) || !f))
			return false;
		map<string, int> books;
		EnScript.GetClassVar(f, "m_TerjeSkills_KnownBooks", 0, books); // Terje only answers "does he know book X"
		array<ref TerjeSkillCfg> skills = new array<ref TerjeSkillCfg>;
		GetTerjeSkillsRegistry().GetSkills(skills);
		foreach (TerjeSkillCfg skill : skills)
		{
			string id = skill.GetId();
			s.Put("exp." + id, f.GetSkillExperience(id));
			s.Put("points." + id, f.GetSkillPerkPoints(id));
			s.Put("max." + id, f.GetSkillHighRangeLevel(id));
			int rec;
			if (books && books.Find(id, rec) && f.GetStringValue(rec) != "")
				s.PutText("books." + id, f.GetStringValue(rec));
			array<ref TerjePerkCfg> perks = new array<ref TerjePerkCfg>;
			skill.GetPerks(perks);
			foreach (TerjePerkCfg perk : perks)
			{
				int level = f.GetSkillPerk(id, perk.GetId());
				if (level > 0)
					s.Put("perk." + id + "." + perk.GetId(), level);
			}
		}
		return s.v.Count() > 0;
	}

	// Every skill he had where he came from replaces this server's; a skill only this server has stays as it is.
	override void Apply(PlayerBase p, DL_ModState s)
	{
		TerjePlayerProfile f = p.GetTerjeProfile();
		array<ref TerjeSkillCfg> skills = new array<ref TerjeSkillCfg>;
		GetTerjeSkillsRegistry().GetSkills(skills);
		foreach (TerjeSkillCfg skill : skills)
		{
			string id = skill.GetId();
			if (!s.Find("exp." + id))
				continue;
			f.SetSkillExperience(id, s.Num("exp." + id));
			f.SetSkillPerkPoints(id, s.Num("points." + id));
			f.SetSkillHighRangeLevel(id, s.Num("max." + id));
			f.ResetKnownSkillBooks(id);
			array<string> books = new array<string>;
			s.Text("books." + id).Split(">", books);
			foreach (string b : books)
			{
				b.Replace("<", "");
				if (b != "")
					f.AddKnownSkillBook(id, b);
			}
			array<ref TerjePerkCfg> perks = new array<ref TerjePerkCfg>;
			skill.GetPerks(perks);
			foreach (TerjePerkCfg perk : perks)
				f.SetSkillPerk(id, perk.GetId(), Math.Min(s.Num("perk." + id + "." + perk.GetId()), perk.GetStagesCount()));
		}
		GetTerjeDatabase().SaveProfileByPlayer(p);
	}
#endif
}
#endif

#ifdef EXPANSIONMODHARDLINE
// Reputation, and with Expansion AI each faction's. Not the personal storage level: that belongs to the storage on
// the server it was bought on.
class DL_ExpansionLink : DL_ModLink
{
	override string Mod()
	{
		return DL_ModLinks.EXPANSION_REPUTATION;
	}

	protected bool Used()
	{
		return GetExpansionSettings().GetHardline().UseReputation;
	}

	override bool Ready(PlayerBase p)
	{
		return !Used() || (p.m_Expansion_HardlineData && p.GetIdentity());
	}

	override bool Capture(PlayerBase p, DL_ModState s)
	{
		if (!Used() || !p.m_Expansion_HardlineData)
			return false;
		s.Put("reputation", p.Expansion_GetReputation());
#ifdef EXPANSIONMODAI
		int now = p.m_Expansion_HardlineData.FactionID;
		s.PutText("faction", FactionName(now));
		s.Put("factions", 1);
		foreach (int id, int rep : p.m_Expansion_HardlineData.FactionReputation)
		{
			// the faction he is in now: its reputation is the number above. Names, because ids may differ per server
			if (id != now && FactionName(id) != "")
				s.Put("faction." + FactionName(id), rep);
		}
#endif
		return true;
	}

	override void Apply(PlayerBase p, DL_ModState s)
	{
		if (!Used())
			return;
		int rep = s.Num("reputation");
#ifdef EXPANSIONMODAI
		string was = s.Text("faction");
		string now = FactionName(p.m_Expansion_HardlineData.FactionID);
		if (s.Find("factions"))
		{
			array<int> old = new array<int>;
			foreach (int oid, int orep : p.m_Expansion_HardlineData.FactionReputation)
				old.Insert(oid);
			foreach (int o : old)
				p.m_Expansion_HardlineData.SetFactionReputation(o, 0);
			foreach (DL_ModValue v : s.v)
			{
				if (v.k.IndexOf("faction.") == 0)
					SetFaction(p, v.k.Substring(8, v.k.Length() - 8), v.n);
			}
			if (was != "")
				SetFaction(p, was, rep);
			// he belongs to another faction here: that one's reputation counts, not the one he left with
			if (now != "" && was != "" && now != was)
				rep = s.Num("faction." + now);
		}
#endif
		p.Expansion_SetReputation(rep, true);
	}

#ifdef EXPANSIONMODAI
	protected string FactionName(int id)
	{
		typename t = eAIFaction.GetTypeByID(id);
		if (!t)
			return "";
		return t.ToString();
	}

	protected void SetFaction(PlayerBase p, string name, int rep)
	{
		typename t = name.ToType();
		if (t && eAIRegisterFaction.s_FactionIDs.Contains(t))
			p.Expansion_SetFactionReputation(rep, eAIRegisterFaction.s_FactionIDs.Get(t));
	}
#endif
}
#endif
