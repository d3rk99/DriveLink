// DriveLink: player-facing text in the player's language (client only).
// Servers and the hub keep sending English; the client translates at the moment text is shown
// (DL_Lang.T at each SetText / notification / dialog). Keys are the English text as shown:
//   exact:     "Travel cancelled."
//   template:  "Welcome from {from}"  ({name} matches any text, which is itself translated, then put into the
//              translation at the same {name}). Text with line breaks is also tried line by line.
// Setting: client profile string DL_Language = "auto" (follow DayZ's language) or a code from CODES.
// Picked in the travel guide (pause menu > DriveLink travel guide > Language). DayZ's own languages
// (languagecore/stringtable.csv columns; Hungarian has no entry in DayZ's language menu).
// GetProfileString/SetProfileString/SaveProfile: 3_game/global/game.c:287; Widget.TranslateString: 1_core/proto/enwidgets.c:112.

class DL_LangTemplate
{
	ref array<string> lits = new array<string>;     // lits.Count() == names.Count() + 1
	ref array<string> names = new array<string>;
	string value;
	int litLen;                                     // total literal length: the more, the more specific
}

class DL_Lang
{
	static const string PROFILE_KEY = "DL_Language";
	static const string MODE_AUTO = "auto";
	static const string MODE_EN = "en";
	// the languages, in the picker's order, and each one's own name
	static const ref array<string> CODES = {"en", "cs", "de", "es", "fr", "it", "pl", "pt", "ru", "ja", "zhs", "zht"};
	static const ref array<string> NAMES = {"English", "Čeština", "Deutsch", "Español", "Français", "Italiano", "Polski", "Português do Brasil", "Русский", "日本語", "简体中文", "繁體中文"};
	// DayZ's "ON" (#layout_xbox_options_hud_on) in each of those languages: tells which one the game shows
	static const ref array<string> GAME_ON = {"ON", "ZAP", "AN", "SÍ", "OUI", "SÌ", "WŁ.", "SIM", "ВКЛ", "オン", "开", "開"};

	protected static ref DL_Lang s_Inst;

	protected string m_Mode = "";                   // the setting: "auto" or a code
	protected string m_Lang = "";                   // the language in use: a code
	protected ref map<string, string> m_Exact = new map<string, string>;
	protected ref array<ref DL_LangTemplate> m_Templates = new array<ref DL_LangTemplate>;
	protected ref map<string, string> m_Cache = new map<string, string>;

	static DL_Lang Get()
	{
		if (!s_Inst)
		{
			s_Inst = new DL_Lang();
			s_Inst.Init();
		}
		return s_Inst;
	}

	// the translation of a text about to be shown ("" and English pass through)
	static string T(string text)
	{
		if (text == "" || GetGame().IsDedicatedServer())
			return text;
		DL_Lang l = Get();
		if (l.m_Lang == MODE_EN)
			return text;
		return l.Translate(text, 0);
	}

	// the setting: "auto" or a code
	static string Mode()
	{
		return Get().m_Mode;
	}

	// the language in use: a code
	static string Current()
	{
		return Get().m_Lang;
	}

	static void SetMode(string mode)
	{
		if (CODES.Find(mode) < 0)
			mode = MODE_AUTO;
		GetGame().SetProfileString(PROFILE_KEY, mode);
		GetGame().SaveProfile();
		Get().Apply(mode);
	}

	// what to show for a setting: a language by its own name, "auto" in the language in use
	static string ModeName(string mode)
	{
		int i = CODES.Find(mode);
		if (i >= 0)
			return NAMES[i];
		return T("Auto (game language)");
	}

	protected void Init()
	{
		string mode;
		if (!GetGame().GetProfileString(PROFILE_KEY, mode))
			mode = MODE_AUTO;
#ifdef DL_DEV
		// dev tests: -dlLang=ru starts in that language whatever the profile says (not saved)
		string cli;
		if (GetGame().CommandlineGetParam("dlLang", cli) && cli != "")
			mode = cli;
#endif
		Apply(mode);
	}

	// re-read DayZ's language (auto follows it when the player changes it in DayZ's options)
	static void Refresh()
	{
		DL_Lang l = Get();
		l.Apply(l.m_Mode);
	}

	protected void Apply(string mode)
	{
		m_Mode = mode;
		if (CODES.Find(m_Mode) < 0)
			m_Mode = MODE_AUTO;
		string lang = m_Mode;
		if (lang == MODE_AUTO || !Usable(lang))
			lang = GameLanguage();
		if (lang == m_Lang)
			return;
		m_Lang = lang;
		m_Exact.Clear();
		m_Templates.Clear();
		m_Cache.Clear();
		switch (m_Lang)
		{
			case "ru":
				DL_LangRu_Client.Fill(this);
				DL_LangRu_Trail.Fill(this);
				DL_LangRu_Server.Fill(this);
				break;
			case "cs": DL_Lang_Cs.Fill(this); break;
			case "de": DL_Lang_De.Fill(this); break;
			case "es": DL_Lang_Es.Fill(this); break;
			case "fr": DL_Lang_Fr.Fill(this); break;
			case "it": DL_Lang_It.Fill(this); break;
			case "pl": DL_Lang_Pl.Fill(this); break;
			case "pt": DL_Lang_Pt.Fill(this); break;
			case "ja": DL_Lang_Ja.Fill(this); break;
			case "zhs": DL_Lang_Zhs.Fill(this); break;
			case "zht": DL_Lang_Zht.Fill(this); break;
		}
		DL_Log.Info("language " + m_Lang + " (setting " + m_Mode + "): " + m_Exact.Count().ToString() + " texts, " + m_Templates.Count().ToString() + " templates; test: " + Translate("Page 2 of 12", 0));
	}

	// how many letters of the language in use fit where "chars" English letters do: Cyrillic and accented
	// letters run wider than the English estimate, CJK ones about twice as wide (seen in game 2026-12-21)
	static int LineChars(int chars)
	{
		string lang = Current();
		if (lang == MODE_EN)
			return chars;
		if (IsCjk(lang))
			return Math.Max(8, Math.Floor(chars * 0.5));
		return Math.Max(10, Math.Floor(chars * 0.85));
	}

	// Chinese and Japanese have no spaces: their text is cut every "chars" letters instead of at words
	static array<string> CutCjk(string text, int chars)
	{
		array<string> res = new array<string>;
		int n = text.LengthUtf8();
		for (int at = 0; at < n; at += chars)
			res.Insert(text.SubstringUtf8(at, Math.Min(chars, n - at)));
		return res;
	}

	// a text widget for translated text. A bare TextWidget gets the engine's default font, which has no Cyrillic
	// (seen in game 2026-12-21: the Russian arrival screen and film caption came out blank), so outside English
	// it is made from our Metron layouts instead; English keeps the look it always had.
	static TextWidget NewText(Widget parent, float x, float y, float w, float h, int flags, int color, int sort)
	{
		if (Current() == MODE_EN)
			return TextWidget.Cast(GetGame().GetWorkspace().CreateWidget(TextWidgetTypeID, x, y, w, h, flags, color, sort, parent));
		string lay = "DriveLink/gui/layouts/dl_trail_text_left.layout";
		if (flags & WidgetFlags.CENTER)
			lay = "DriveLink/gui/layouts/dl_trail_text_center.layout";
		TextWidget t = TextWidget.Cast(GetGame().GetWorkspace().CreateWidgets(lay, parent));
		if (!t)
			return null;
		t.SetPos(x, y);
		t.SetSize(w, h);
		t.SetColor(color);
		t.SetSort(sort);
		t.Show(flags & WidgetFlags.VISIBLE);
		t.SetTextExactSize(Math.Round(h * 0.75));   // Metron fills its box; the default font about 3/4 of it
		return t;
	}

	// translate and show text on one line of a NewText widget, smaller when it would not fit the width
	static void SetFitted(TextWidget t, string text)
	{
		if (!t)
			return;
		string shown = T(text);
		t.SetText(shown);
		if (Current() == MODE_EN || shown == "")
			return;
		float w;
		float h;
		t.GetSize(w, h);
		float perLetter = 0.55;
		if (IsCjk(Current()))
			perLetter = 1.0;
		float size = Math.Min(h * 0.75, w * 0.95 / (shown.LengthUtf8() * perLetter));
		t.SetTextExactSize(Math.Max(8, Math.Round(size)));
	}

	// DayZ picks its font by its own language (tested 2026-12-21): with DayZ in Chinese or Japanese it has the CJK
	// letters but no Cyrillic or Czech/Polish ones; in any other language it has no CJK letters. So a language is
	// only offered (and used) when DayZ's current font can draw it; otherwise DriveLink follows DayZ's language.
	static bool IsCjk(string code)
	{
		return code == "ja" || code == "zhs" || code == "zht";
	}

	static bool Usable(string code)
	{
		bool gameCjk = IsCjk(GameLanguage());
		if (IsCjk(code))
			return gameCjk;
		if (gameCjk && (code == "cs" || code == "pl" || code == "ru"))
			return false;
		return true;
	}

	// DayZ's own display language: one of CODES ("en" when it is none of them)
	static string GameLanguage()
	{
		string on = Widget.TranslateString("#layout_xbox_options_hud_on");
		int i = GAME_ON.Find(on);
		if (i >= 0)
			return CODES[i];
		return MODE_EN;
	}

	void Add(string en, string tr)
	{
		if (en == "" || tr == "")
			return;
		if (en.IndexOf("{") < 0)
		{
			m_Exact.Set(en, tr);
			return;
		}
		DL_LangTemplate t = new DL_LangTemplate();
		t.value = tr;
		int pos = 0;
		while (true)
		{
			int open = en.IndexOfFrom(pos, "{");
			int close = -1;
			if (open >= 0)
				close = en.IndexOfFrom(open, "}");
			if (open < 0 || close < 0)
			{
				t.lits.Insert(en.Substring(pos, en.Length() - pos));
				break;
			}
			t.lits.Insert(en.Substring(pos, open - pos));
			t.names.Insert(en.Substring(open, close - open + 1));   // with braces: "{from}"
			pos = close + 1;
		}
		// two placeholders with nothing between them can't be told apart
		for (int i = 1; i < t.names.Count(); i++)
		{
			if (t.lits[i] == "")
				return;
		}
		t.litLen = 0;
		foreach (string lit : t.lits)
			t.litLen += lit.Length();
		m_Templates.Insert(t);
	}

	protected string Translate(string text, int depth)
	{
		string done;
		if (m_Cache.Find(text, done))
			return done;
		done = TranslateOne(text, depth);
		if (done == text && text.IndexOf("\n") >= 0)
		{
			array<string> lines = new array<string>;
			text.Split("\n", lines);
			done = "";
			for (int i = 0; i < lines.Count(); i++)
			{
				if (i > 0)
					done += "\n";
				done += TranslateOne(lines[i], depth);
			}
		}
		if (m_Cache.Count() > 4000)
			m_Cache.Clear();
		m_Cache.Set(text, done);
		return done;
	}

	// one piece of text: exact, then exact without surrounding spaces, then the best template
	protected string TranslateOne(string text, int depth)
	{
		if (text == "")
			return text;
		string tr;
		if (m_Exact.Find(text, tr))
			return tr;
		string trimmed = text.Trim();
		if (trimmed != text && trimmed != "")
		{
			if (m_Exact.Find(trimmed, tr))
			{
				int lead = text.IndexOf(trimmed);
				return text.Substring(0, lead) + tr + text.Substring(lead + trimmed.Length(), text.Length() - lead - trimmed.Length());
			}
		}
		if (depth > 3)
			return text;
		DL_LangTemplate best = null;
		ref array<string> bestCaps = null;
		foreach (DL_LangTemplate t : m_Templates)
		{
			if (best && t.litLen <= best.litLen)
				continue;
			array<string> caps = Match(t, text);
			if (caps)
			{
				best = t;
				bestCaps = caps;
			}
		}
		if (!best)
			return text;
		array<string> fills = new array<string>;
		for (int i = 0; i < best.names.Count(); i++)
			fills.Insert(Translate(bestCaps[i], depth + 1));
		return Fill(best.value, best.names, fills);
	}

	// "value" with each {name} put in (string.Replace is not used: it left the translated texts untouched in game)
	protected static string Fill(string value, array<string> names, array<string> fills)
	{
		string res = "";
		int pos = 0;
		int len = value.Length();
		while (pos < len)
		{
			int open = value.IndexOfFrom(pos, "{");
			if (open < 0)
				break;
			int close = value.IndexOfFrom(open, "}");
			if (close < 0)
				break;
			res += value.Substring(pos, open - pos);
			string name = value.Substring(open, close - open + 1);
			int k = names.Find(name);
			if (k >= 0)
				res += fills[k];
			else
				res += name;
			pos = close + 1;
		}
		if (pos < len)
			res += value.Substring(pos, len - pos);
		return res;
	}

	// the captured texts if "text" fits the template, else null
	protected array<string> Match(DL_LangTemplate t, string text)
	{
		int n = t.names.Count();
		int len = text.Length();
		string pre = t.lits[0];
		string suf = t.lits[n];
		if (len < t.litLen + n)
			return null;
		if (pre != "" && text.Substring(0, pre.Length()) != pre)
			return null;
		if (suf != "" && text.Substring(len - suf.Length(), suf.Length()) != suf)
			return null;
		array<string> caps = new array<string>;
		int pos = pre.Length();
		int end = len - suf.Length();
		for (int i = 0; i < n; i++)
		{
			int stop;
			if (i == n - 1)
			{
				stop = end;
			}
			else
			{
				stop = text.IndexOfFrom(pos + 1, t.lits[i + 1]);
				if (stop < 0 || stop + t.lits[i + 1].Length() > end)
					return null;
			}
			if (stop <= pos)
				return null;
			caps.Insert(text.Substring(pos, stop - pos));
			pos = stop + t.lits[i + 1].Length();
		}
		return caps;
	}
}

// vanilla notifications: DriveLink's (title "DriveLink..."), also the ones the server sends, shown translated.
// NotificationRuntimeData: 3_game/client/notifications/notificationsystem.c:15; read by notificationui.c:57-64
modded class NotificationRuntimeData
{
	override string GetTitleText()
	{
		string t = super.GetTitleText();
		if (t.IndexOf("DriveLink") == 0)
			return DL_Lang.T(t);
		return t;
	}

	override string GetDetailText()
	{
		string d = super.GetDetailText();
		if (m_StaticData && m_StaticData.m_TitleText.IndexOf("DriveLink") == 0)
			return DL_Lang.T(d);
		return d;
	}
}
