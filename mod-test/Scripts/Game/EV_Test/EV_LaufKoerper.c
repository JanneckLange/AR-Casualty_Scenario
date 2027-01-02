//------------------------------------------------------------------------------------------------
//! Nachtrag zu Lauf 2b, ohne dass jemand spielt. Ein Game Master übernimmt am Client einen Pausierten, steht auf und gibt ihn ab (U1).
//! Ohne Variante bekommt danach die eigene Figur des Clients T1_Oberschenkel, und er öffnet das Pausemenü mit den Einstellungen (ICH).
//! Mit --fall=abgeben stattdessen: ein Gesunder zur Kontrolle (UK), dann ein Pausierter, während der Game Master keine eigene Figur hat (U2)
class EV_LaufKoerper : EV_Lauf
{
	protected static const string NUR_ABGEBEN = "abgeben";
	static const float REIHE_Z = 86;
	static const float U1_X = 101;
	static const float UK_X = 107;
	static const float U2_X = 113;
	protected static const float STEHT_HOECHSTENS_S = 10;
	protected static const float LIEGT_HOECHSTENS_S = 2;
	protected static const float NACHSEHEN_S = 6;
	protected static const float BLUT_ALLE_S = 5;
	
	protected float m_fBlutS = 0;
	protected string m_sBesitz;
	protected int m_iSpieler = 0; //!< gemerkt, FindeSpieler findet niemanden ohne Figur
	
	//------------------------------------------------------------------------------------------------
	override protected bool StelleAuf()
	{
		EV_Verwundung fall = Fall("T1_Oberschenkel");
		if (!fall)
			return false;
		
		fall.m_fWeckRadiusM = 0;
		bool gut = Verwunde("U1", U1_X, REIHE_Z, fall);
		if (m_sVariante == NUR_ABGEBEN)
			gut = StelleHin("UK", UK_X, REIHE_Z) != null && Verwunde("U2", U2_X, REIHE_Z, fall.Kopiere()) && gut;
		
		return gut;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Ablauf()
	{
		if (m_iSpieler <= 0)
			m_iSpieler = m_Rahmen.FindeSpieler();
		
		int spieler = m_iSpieler;
		if (!Ist("da") && (spieler <= 0 || m_fJetztS < 9))
			return;
		
		Merke("da");
		if (!Seit("da", 3))
			return;
		
		PruefeAbgabe("U1", spieler);
		if (m_sVariante != NUR_ABGEBEN)
		{
			if (Seit("U1.los", 3))
				PruefeIch(spieler);
			
			m_bFertig = Ist("U1.fertig") && Ist("ICH.fertig");
			return;
		}
		
		if (Seit("U1.fertig", 1))
			PruefeAbgabe("UK", spieler, false);
		
		if (Seit("UK.fertig", 1) && Einmal("eigene_weg"))
		{
			SCR_AutoSpawnLogic.s_EV_bHaeltAn = true;
			SCR_EntityHelper.DeleteEntityAndChildren(GetGame().GetPlayerManager().GetPlayerControlledEntity(spieler));
		}
		
		if (Seit("eigene_weg", 1))
			PruefeAbgabe("U2", spieler);
		
		m_bFertig = Ist("U2.fertig");
	}
	
	//------------------------------------------------------------------------------------------------
	protected void PruefeAbgabe(string name, int spieler, bool verwundet = true)
	{
		SCR_CharacterDamageManagerComponent figur = Hole(name);
		SCR_PlayerController steuerung = SCR_PlayerController.Cast(GetGame().GetPlayerManager().GetPlayerController(spieler));
		if (!figur || !steuerung || Ist(name + ".fertig"))
			return;
		
		if (Einmal(name + ".nehmen"))
		{
			PruefeWahr(name, "eigene_Figur", steuerung.GetControlledEntity() != null, name != "U2");
			PruefeWahr(name, "pausiert_vorher", figur.EV_IstEingefroren(), verwundet);
			steuerung.SetPossessedEntity(figur.GetOwner());
		}
		
		if (!Ist(name + ".los") && figur.EV_IstVonSpielerGesteuert() && GetHaltung(figur) != ECharacterStance.PRONE)
			Merke(name + ".steht");
		
		if ((Seit(name + ".steht", 2) || Seit(name + ".nehmen", STEHT_HOECHSTENS_S)) && Einmal(name + ".los"))
		{
			PruefeWahr(name, "stand_vorher", Ist(name + ".steht") && GetHaltung(figur) != ECharacterStance.PRONE);
			steuerung.SetPossessedEntity(null);
		}
		
		if (Ist(name + ".los"))
			SchreibeBesitz(name, figur, steuerung);
		
		if (Ist(name + ".los") && GetHaltung(figur) == ECharacterStance.PRONE)
			Merke(name + ".liegt");
		
		if (!Seit(name + ".los", NACHSEHEN_S) || !Einmal(name + ".fertig"))
			return;
		
		SchreibeZustand("abgegeben", name, figur);
		// Zählt nur zusammen mit stand_vorher. Beim Gesunden schaltet das Spiel die KI wieder ein, beim Verwundeten muss die Mod das verhindert haben
		PruefeWahr(name, "KI_danach", IstKiAn(figur), !verwundet);
		PruefeWahr(name, "gesteuert_danach", figur.EV_IstVonSpielerGesteuert(), false);
		if (!verwundet)
			return;
		
		Pruefe(name, "liegt_nach_s", Zwischen(name + ".los", name + ".liegt"), LIEGT_HOECHSTENS_S * 0.5, LIEGT_HOECHSTENS_S * 0.5);
		PruefeWahr(name, "liegt_noch", GetHaltung(figur) == ECharacterStance.PRONE);
		PruefeWahr(name, "pausiert_noch", figur.EV_IstEingefroren());
	}
	
	//------------------------------------------------------------------------------------------------
	//! Wer hat die Figur nach dem Abgeben? Nur bei einer Änderung eine Zeile
	protected void SchreibeBesitz(string name, notnull SCR_CharacterDamageManagerComponent figur, notnull SCR_PlayerController steuerung)
	{
		RplComponent besitz = RplComponent.Cast(figur.GetOwner().FindComponent(RplComponent));
		string lage = string.Format("gesteuert=%1 besitz_server=%2 steuert_noch=%3 eigene=%4 haltung=%5 lage=%6", figur.EV_IstVonSpielerGesteuert(), besitz && besitz.IsOwner(),
			steuerung.GetControlledEntity() == figur.GetOwner(), steuerung.GetControlledEntity() != null, GetHaltung(figur), GetLage(figur));
		if (lage == m_sBesitz)
			return;
		
		m_sBesitz = lage;
		EV_Mess.Schreibe(string.Format("BESITZ figur=%1 nach_s=%2 ", name, m_fJetztS - m_mMarken.Get(name + ".los")) + lage);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void PruefeIch(int spieler)
	{
		SCR_CharacterDamageManagerComponent ich = Hole("ICH");
		if (!ich && spieler > 0 && Einmal("ICH.da"))
		{
			IEntity figur = GetGame().GetPlayerManager().GetPlayerControlledEntity(spieler);
			ich = m_Rahmen.NimmAuf("ICH", figur);
			PruefeWahr("ICH", "gesetzt", EV_Verwundete.Setze(figur, Fall("T1_Oberschenkel", EINRECHNEN_KURZ_S, false)));
		}
		
		if (!ich || Ist("ICH.fertig"))
			return;
		
		if (Seit("ICH.da", 1) && ich.EV_GetZeitfaktor() == 1 && Einmal("ICH.los"))
			Pruefe("ICH", "Blut_am_Anfang", ich.EV_GetBlut(), 0.75, 0.01);
		
		if (ich.EV_HatStillstand())
			Merke("ICH.stillstand");
		
		if (m_fJetztS - m_fBlutS >= BLUT_ALLE_S && ich.GetBloodHitZone())
		{
			m_fBlutS = m_fJetztS;
			EV_Mess.Schreibe(string.Format("ICH_BLUT s=%1 blut=%2 blutung=%3 faktor=%4 haltung=%5", m_fJetztS, ich.EV_GetBlut(),
				ich.GetBloodHitZone().GetTotalBleedingAmount(), ich.EV_GetZeitfaktor(), GetHaltung(ich)));
		}
		
		if (!Ist("ICH.tot") && !Seit("ICH.da", 200))
			return;
		
		Merke("ICH.fertig");
		Pruefe("ICH", "stillstand_s", Zwischen("ICH.los", "ICH.stillstand"), 83, 5);
		Pruefe("ICH", "tod_s", Zwischen("ICH.los", "ICH.tot"), 123, 10);
	}
}

//------------------------------------------------------------------------------------------------
//! Auf dem Client: steht auf, solange er eine der Figuren steuert. Blutet die eigene Figur, öffnet er für eine halbe Minute Pausemenü und Einstellungen
class EV_Aufsteher
{
	protected static const float NAHE_M = 2.5;
	protected static const int ALLE_MS = 1000;
	protected static const float MENUE_AB_BLUT = 0.7;
	protected static const int EINSTELLUNGEN_NACH_MS = 2000;
	protected static const int MENUE_MS = 32000;
	
	protected int m_iZuletztMs = 0;
	protected int m_iMenueSeitMs = 0;
	protected int m_iStufe = 0;
	protected ref array<int> m_aGestanden = {};
	
	//------------------------------------------------------------------------------------------------
	void Takte()
	{
		TakteMenue();
		ChimeraCharacter figur = ChimeraCharacter.Cast(SCR_PlayerController.GetLocalControlledEntity());
		if (!figur || !figur.GetCharacterController() || System.GetTickCount(m_iZuletztMs) < ALLE_MS)
			return;
		
		vector ort = figur.GetOrigin();
		int nummer = -1;
		array<float> orte = {EV_LaufKoerper.U1_X, EV_LaufKoerper.UK_X, EV_LaufKoerper.U2_X};
		foreach (int i, float x : orte)
		{
			if (Math.AbsFloat(ort[0] - x) <= NAHE_M && Math.AbsFloat(ort[2] - EV_LaufKoerper.REIHE_Z) <= NAHE_M)
				nummer = i;
		}
		
		if (nummer < 0)
		{
			BeginneMenue(figur);
			return;
		}
		
		m_iZuletztMs = System.GetTickCount();
		if (m_aGestanden.Contains(nummer))
			return;
		
		if (figur.GetCharacterController().GetStance() == ECharacterStance.STAND)
			m_aGestanden.Insert(nummer);
		else
			figur.GetCharacterController().SetStanceChange(ECharacterStanceChange.STANCECHANGE_TOERECTED);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BeginneMenue(notnull ChimeraCharacter figur)
	{
		SCR_CharacterDamageManagerComponent verwaltung = SCR_CharacterDamageManagerComponent.Cast(figur.GetDamageManager());
		if (m_iStufe > 0 || !verwaltung || verwaltung.EV_GetBlut() > MENUE_AB_BLUT)
			return;
		
		m_iStufe = 1;
		m_iMenueSeitMs = System.GetTickCount();
		MenuBase menue = GetGame().GetMenuManager().OpenMenu(ChimeraMenuPreset.PauseMenu, 0, true);
		EV_Mess.Schreibe("MENUE wann=auf da=" + (menue != null));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void TakteMenue()
	{
		if (m_iStufe == 1 && System.GetTickCount(m_iMenueSeitMs) > EINSTELLUNGEN_NACH_MS)
		{
			m_iStufe = 2;
			MenuBase einstellungen = GetGame().GetMenuManager().OpenMenu(ChimeraMenuPreset.SettingsSuperMenu);
			EV_Mess.Schreibe("MENUE wann=einstellungen da=" + (einstellungen != null));
		}
		
		if (m_iStufe == 2 && System.GetTickCount(m_iMenueSeitMs) > MENUE_MS)
		{
			m_iStufe = 3;
			EV_Mess.Schreibe("MENUE wann=zu noch_offen=" + GetGame().GetMenuManager().IsAnyMenuOpen());
			GetGame().GetMenuManager().CloseMenuByPreset(ChimeraMenuPreset.SettingsSuperMenu);
			GetGame().GetMenuManager().CloseMenuByPreset(ChimeraMenuPreset.PauseMenu);
		}
	}
}

//------------------------------------------------------------------------------------------------
//! Sonst bekommt der Spieler während der Übernahme eine neue Figur, und das Spiel gibt die übernommene nie an den Server zurück
[BaseContainerProps(category: "Respawn")]
modded class SCR_AutoSpawnLogic
{
	static bool s_EV_bHaeltAn = false;
	
	//------------------------------------------------------------------------------------------------
	override protected void DoSpawn_S(int playerId)
	{
		if (!s_EV_bHaeltAn)
			super.DoSpawn_S(playerId);
	}
}
