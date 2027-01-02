//------------------------------------------------------------------------------------------------
//! plan.md, 6.3 und L7: Game Master am Client, der Server ist ein anderes Programm. Der Nutzer arbeitet die Schilder ab und schließt am Ende das Spiel.
//! Die Rechte gibt der Lauf auf demselben Weg wie eine gewonnene Abstimmung (SCR_VotingEditor.c:64-72)
class EV_LaufMeister : EV_Lauf
{
	protected static const int SCHWENK_REIHEN = 5;
	protected static const float SCHWENK_ABSTAND_M = 2;
	protected static const float SCHWENK_X = 97;
	protected static const float SCHWENK_Z = 94;
	protected static const int STAENDE_VOLL = 121;
	protected static const float VERLAUF_S = 615;
	protected static const float FORT_S = 20;     //!< so lange nach der Trennung endet der Lauf
	protected static const float RECHTE_S = 20;
	protected static const float NACH_LOSLASSEN_S = 2;
	
	protected float m_fSpielerDaS = 0;
	
	//------------------------------------------------------------------------------------------------
	static void GetFiguren(notnull out array<ref EV_Handgriff> liste)
	{
		liste.Insert(new EV_Handgriff("G1", "Fenster, T1 Oberschenkel, OK", 93, 86));
		liste.Insert(new EV_Handgriff("G4", "Steuerung uebernehmen, aufstehen, abgeben", 101, 86));
		liste.Insert(new EV_Handgriff("G3", "Zuletzt, wenn gruen: Ueberblick", 109, 86));
		liste.Insert(new EV_Handgriff("L7", "60 s mit der Maus ueber alle, dann 60 s daneben", SCHWENK_X + 4, SCHWENK_Z + 10));
	}
	
	//------------------------------------------------------------------------------------------------
	override float GetHoechstensS()
	{
		return 2400;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected bool StelleAuf()
	{
		bool gut = StelleHin("G1", 93, 86) != null;
		gut = Verwunde("G4", 101, 86, OhneAbstand("T1_Oberschenkel")) && gut;
		
		// Zehnmal langsamer, damit er seinen Verlauf von zehn Minuten erlebt
		EV_Verwundung lang = Fall("T3_Hand", EINRECHNEN_KURZ_S, false);
		if (lang)
			lang.m_fZeitfaktor = 0.1;
		
		gut = Verwunde("G3", 109, 86, lang) && gut;
		for (int reihe = 0; reihe < SCHWENK_REIHEN; reihe++)
		{
			for (int spalte = 0; spalte < SCHWENK_REIHEN; spalte++)
			{
				gut = Verwunde(string.Format("L7_%1%2", reihe, spalte), SCHWENK_X + spalte * SCHWENK_ABSTAND_M, SCHWENK_Z + reihe * SCHWENK_ABSTAND_M, OhneAbstand("T1_Oberschenkel")) && gut;
			}
		}
		
		return gut;
	}
	
	//------------------------------------------------------------------------------------------------
	protected EV_Verwundung OhneAbstand(string vorlage)
	{
		EV_Verwundung fall = Fall(vorlage);
		if (fall)
			fall.m_fWeckRadiusM = 0;
		
		return fall;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Ablauf()
	{
		int spieler = m_Rahmen.FindeSpieler();
		if (spieler > 0)
			Merke("spieler");
		
		if (GetGame().GetPlayerManager().GetPlayerCount() > 0)
			m_fSpielerDaS = m_fJetztS;
		
		if (spieler > 0 && Seit("spieler", 2))
			GibRechte(spieler);
		
		if (Seit("spieler", RECHTE_S) && !Ist("rechte"))
		{
			m_bFertig = true;
			m_Rahmen.BrichAb("für den Spieler gibt es keinen Editor");
			return;
		}
		
		PruefeG1();
		PruefeG2(spieler);
		PruefeG3();
		PruefeG4();
		
		if (m_sVariante == "vorpruefung")
			m_bFertig = Seit("rechte", 15);
		else
			m_bFertig = Ist("spieler") && m_fJetztS - m_fSpielerDaS > FORT_S;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void GibRechte(int spieler)
	{
		SCR_EditorManagerCore kern = SCR_EditorManagerCore.Cast(SCR_EditorManagerCore.GetInstance(SCR_EditorManagerCore));
		SCR_EditorManagerEntity verwalter;
		if (kern)
			verwalter = kern.GetEditorManager(spieler);
		
		if (!verwalter)
			return;
		
		if (Einmal("rechte"))
		{
			EV_Mess.Schreibe("RECHTE wann=vorher eingeschraenkt=" + verwalter.IsLimited().ToString());
			if (verwalter.IsLimited())
				verwalter.AddEditorModes(EEditorModeAccess.BASE, EEditorMode.EDIT, false);
		}
		
		if (Seit("rechte", 3) && Einmal("rechte.da"))
			PruefeWahr("G0", "ist_Game_Master", !verwalter.IsLimited());
	}
	
	//------------------------------------------------------------------------------------------------
	protected void PruefeG1()
	{
		SCR_CharacterDamageManagerComponent g1 = Hole("G1");
		if (!g1 || !g1.EV_IstVerwundeter())
			return;
		
		Merke("G1.gesetzt");
		if (!Seit("G1.gesetzt", 2) || !Einmal("G1.fertig"))
			return;
		
		EV_Vorlage vorlage = FindeVorlage(g1);
		SchreibeZustand("G1", "G1", g1);
		PruefeWahr("G1", "ist_T1_Oberschenkel", vorlage && vorlage.m_sKennung == "T1_Oberschenkel");
		PruefeWahr("G1", "steht_still", g1.EV_GetZeitfaktor() == 0);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Die eigene Figur des Nutzers. Spieler werden nie pausiert
	protected void PruefeG2(int spieler)
	{
		SCR_CharacterDamageManagerComponent ich = Hole("ICH");
		if (!ich && !Ist("ICH.da") && spieler > 0)
		{
			SCR_ChimeraCharacter figur = SCR_ChimeraCharacter.Cast(GetGame().GetPlayerManager().GetPlayerControlledEntity(spieler));
			SCR_CharacterDamageManagerComponent verwaltung;
			if (figur)
				verwaltung = SCR_CharacterDamageManagerComponent.Cast(figur.GetDamageManager());
			
			// Ein übernommener Verwundeter ist nicht die eigene Figur
			if (!verwaltung || !verwaltung.EV_IstVerwundeter() || m_Rahmen.GetName(figur) != "unbekannt")
				return;
			
			Merke("ICH.da");
			ich = m_Rahmen.NimmAuf("ICH", figur);
		}
		
		// Setzt der Game Master den Fall noch einmal, beginnt alles von vorn
		if (ich && ich.EV_IstBeimEinrechnen())
		{
			Vergiss("ICH.los");
			Vergiss("ICH.stillstand");
		}
		
		if (ich && Seit("ICH.da", 1) && ich.EV_GetZeitfaktor() == 1 && Einmal("ICH.los"))
			SchreibeZustand("los", "ICH", ich);
		
		if (ich && ich.EV_IstEingefroren())
			Merke("ICH.pausiert");
		
		if (ich && ich.EV_HatStillstand())
			Merke("ICH.stillstand");
		
		if (!Ist("ICH.tot") || !Einmal("ICH.fertig"))
			return;
		
		PruefeWahr("G2", "pausiert", Ist("ICH.pausiert"), false);
		Pruefe("G2", "stillstand_s", Zwischen("ICH.los", "ICH.stillstand"), 83, 5);
		Pruefe("G2", "tod_s", Zwischen("ICH.los", "ICH.tot"), 123, 10);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Was der Client davon bekommt, schreibt dort EV_Ueberblick
	protected void PruefeG3()
	{
		SCR_CharacterDamageManagerComponent g3 = Hole("G3");
		if (!g3 || !g3.EV_GetVerlauf())
			return;
		
		Merke("G3.verlauf");
		if (!Seit("G3.verlauf", VERLAUF_S) || !Einmal("G3.fertig"))
			return;
		
		int aufgenommen = g3.EV_GetVerlauf().GetAufgenommen();
		EV_Mess.Schreibe(string.Format("G3_VOLL aufgenommen=%1 blut=%2", aufgenommen, g3.EV_GetBlut()));
		PruefeWahr("G3", "Verlauf_voll", aufgenommen >= STAENDE_VOLL);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void PruefeG4()
	{
		SCR_CharacterDamageManagerComponent g4 = Hole("G4");
		if (!g4)
			return;
		
		bool gesteuert = g4.EV_IstVonSpielerGesteuert();
		if (gesteuert && Einmal("G4.uebernommen"))
			SchreibeZustand("uebernommen", "G4", g4);
		
		if (gesteuert && GetHaltung(g4) != ECharacterStance.PRONE && GetLage(g4) == ECharacterLifeState.ALIVE)
			Merke("G4.stand");
		
		if (!gesteuert && Ist("G4.uebernommen") && Einmal("G4.los"))
			SchreibeZustand("losgelassen", "G4", g4);
		
		if (!Seit("G4.los", NACH_LOSLASSEN_S) || !Einmal("G4.fertig"))
			return;
		
		SchreibeZustand("nach_2_s", "G4", g4);
		PruefeWahr("G4", "stand_vorher", Ist("G4.stand"));
		PruefeWahr("G4", "liegt", GetHaltung(g4) == ECharacterStance.PRONE || GetLage(g4) != ECharacterLifeState.ALIVE);
		PruefeWahr("G4", "KI_aus", !IstKiAn(g4));
	}
}

//------------------------------------------------------------------------------------------------
//! Auf dem Client des Game Masters: wann ein Überblick offen ist, wie viele Stände er hat und wie lange das Zeichnen dauert
modded class EV_Ueberblick
{
	//------------------------------------------------------------------------------------------------
	override protected void Zeichne()
	{
		int beginnMs = System.GetTickCount();
		super.Zeichne();
		EV_Mess.Schreibe(string.Format("UEBERBLICK figur=%1 staende=%2 aufgenommen=%3 ms=%4", m_iFigurId, m_aVerlauf.Count(), m_Lage.m_iAufgenommen, System.GetTickCount(beginnMs)));
	}
}
