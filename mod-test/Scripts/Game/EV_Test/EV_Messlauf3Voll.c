[EntityEditorProps(category: "EV/Test", description: "Messlauf Schritt 3: die ganze Messliste, rund 12 Minuten")]
class EV_Messlauf3VollClass : EV_Messlauf3Class
{
}

//------------------------------------------------------------------------------------------------
//! schritte/3_oberflaeche/plan.md, Abschnitt 6.1 bis 6.5. Erst läuft Probe 1, danach der Rest.
//! Fenster und Panel brauchen je einen eigenen Platz in der Zeit, alles andere läuft nebenher. Ausgewertet wird mit .wz/probe2_auswerten.mjs
class EV_Messlauf3Voll : EV_Messlauf3
{
	protected static const float SPIELER_X = -70;
	protected static const float SPIELER_Z = -20;
	
	protected int m_iAusProbe1 = 0;
	protected int m_iPlatz = 0;
	
	//------------------------------------------------------------------------------------------------
	override protected float GetMessungS()
	{
		return 680;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void BaueListe()
	{
		super.BaueListe();
		if (!m_bVonSelbst)
			return;
		
		m_iAusProbe1 = m_aFiguren.Count();
		
		// Werden im Fenster verwundet
		for (int nr = 1; nr <= 12; nr++)
		{
			Gesund("F2_" + nr);
		}
		
		array<string> gesunde = {"F4", "F8", "F9", "F10", "F11", "F14", "F15a", "F15b", "F17a", "F17b", "F17c", "F20", "P6n", "V4", "K4", "Gesund2"};
		foreach (string name : gesunde)
		{
			Gesund(name);
		}
		
		FindeFigur("F11").m_bZusatz = true;
		FindeFigur("K4").m_bZusatz = true;
		FindeFigur("P6n").m_bZusatz = true;
		
		// Übernommen zählt er als Spieler und weckte sonst seine Nachbarn
		FindeFigur("K4").SetzePlatz(-72, 40);
		
		// S wird später zur Spielerfigur, F13 steht 12 m daneben
		EV_Messfigur figur = Gesund("S");
		figur.m_bZusatz = true;
		figur.SetzePlatz(SPIELER_X, SPIELER_Z);
		figur = Gesund("F13");
		figur.m_bZusatz = true;
		figur.SetzePlatz(SPIELER_X + 12, SPIELER_Z);
		
		// Das Fenster setzt 31 s nach dem Wecken die Pause
		MitFall("F12", Vorlage("T1_Oberschenkel")).Dann(385, EV_EBefehl.WECKEN);
		
		EV_Verwundung fall = new EV_Verwundung();
		fall.m_fBlut = 0.6;
		MitFall("F16", Kurz(fall));
		
		MitFall("A1", Vorlage("T1_Oberschenkel"));
		MitFall("A3b", Kurz(Vorlage("T3_Unterarm", false)));
		
		// Ende der Verlangsamung
		figur = MitFall("L1", Langsam("T2_BeinArm", true));
		figur.Dann(5, EV_EBefehl.WECKEN);
		figur.Dann(65, EV_EBefehl.GEGENSTAND, 0, TOURNIQUET, "LCalf");
		
		figur = MitFall("L2", Langsam("T2_BeinArm", true));
		figur.Dann(5, EV_EBefehl.GEGENSTAND, 0, VERBAND, "LCalf");
		
		figur = MitFall("L3", Langsam("T2_BeinArm", true));
		figur.Dann(5, EV_EBefehl.WECKEN);
		figur.Dann(15, EV_EBefehl.GEGENSTAND, 0, MORPHIN, "LThigh");
		figur.Dann(20, EV_EBefehl.GEGENSTAND, 0, KOCHSALZ, "RForearm");
		
		// Verlauf. Pause erst 32 s nach dem Wecken, sonst fehlt je nach Takt der Stand bei 30 s
		figur = MitFall("V1", Vorlage("T1_Oberschenkel"));
		figur.Dann(5, EV_EBefehl.WECKEN);
		figur.Dann(37, EV_EBefehl.PAUSIEREN);
		figur.Dann(157, EV_EBefehl.WECKEN);
		
		MitFall("V2", Kurz(Langsam("T3_Unterarm", false)));
		MitFall("Versorgt", DreiWunden());
		MitFall("Stirbt", Kurz(Vorlage("T1_Oberschenkel", false)));
		MitFall("Schmerz", Kurz(NurSchmerz()));
		MitFall("Liste", Kurz(KleineWunde()));
		
		// Übernahme, jeder weit weg von den anderen Pausierten
		fall = Vorlage("T1_Oberschenkel");
		MitFall("U1", fall).SetzePlatz(-70, 10);
		fall = Vorlage("T1_Oberschenkel");
		fall.m_bBewusstlos = true;
		MitFall("U2", fall).SetzePlatz(-70, 25);
		MitFall("U4", Kurz(Vorlage("T3_Unterarm", false))).SetzePlatz(-55, 35);
		
		array<string> mitZusatz = {"U1", "U2", "U4"};
		foreach (string name2 : mitZusatz)
		{
			FindeFigur(name2).m_bZusatz = true;
		}
		
		NimmHelfer();
	}
	
	//------------------------------------------------------------------------------------------------
	protected EV_Verwundung Langsam(string kennung, bool pause)
	{
		EV_Verwundung fall = Vorlage(kennung, pause);
		fall.m_fZeitfaktor = 0.1;
		return fall;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Wer in Probe 1 dabei ist, behält seinen Platz. Die übrigen stehen in fünf Reihen davor.
	//! Alle Plätze liegen dort, wo in Schritt 2 schon Figuren standen: Wie groß das Gelände ist, war nicht nachzusehen
	override protected vector GetPlatz(EV_Messfigur figur, int nr)
	{
		if (figur.m_bEigenerPlatz || nr < m_iAusProbe1)
			return super.GetPlatz(figur, nr);
		
		int reihe = m_iPlatz / 8;
		int spalte = m_iPlatz - reihe * 8;
		m_iPlatz++;
		return GetOrigin() + Vector(spalte * ABSTAND_M, 0, -25 + reihe * ABSTAND_M);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Plane()
	{
		super.Plane();
		
		// Nach einem abgebrochenen Lauf könnte der Editor noch eingeschränkt sein
		DiagMenu.SetValue(SCR_DebugMenuID.DEBUGUI_EDITOR_FORCE_LIMITED, false);
		
		ScriptCallQueue spaeter = GetGame().GetCallqueue();
		
		// Gesetzt wird nach 3 s, die Zeiten in PlaneVersorgung zählen ab da
		spaeter.CallLater(PlaneVersorgung, 3000);
		
		// Zwischen den Fenstern von Probe 1. F13 ist um 110 s eingerechnet, der Spieler kommt erst bei 296 s
		Fenster(47, "F13", "F13", 2);
		PlaneRechtsklick();
		PlaneWirkung();
		
		Zeige(206, "Stirbt");
		Zeige(210, "Schmerz");
		Zeige(214, "Gesund2");
		Zeige(218, "Liste");
		Zeige(222, "L1");
		Zeige(226, "A3b");
		Zeige(230, "Versorgt");
		
		// Ab hier der Rest. P1 stirbt bei rund 283 s, da ist kein Fenster offen
		for (int nr = 1; nr <= 7; nr++)
		{
			Fenster(251 + nr * 3, "F2_" + nr, "F2_" + nr, 2);
		}
		
		PlaneSpieler();
		PlaneUebernahmen();
		
		for (int nr2 = 8; nr2 <= 12; nr2++)
		{
			Fenster(392 + nr2 * 3, "F2_" + nr2, "F2_" + nr2, 2);
		}
		
		PlaneEinzelne();
		
		spaeter.CallLater(SchreibeAlle, 524000);
		
		// Eingeschränkter Editor: Es darf nichts ankommen und nichts antworten
		spaeter.CallLater(PruefeEditor, 634000);
		spaeter.CallLater(SchraenkeEin, 636000, false, true);
		Fenster(637, "F20", "F20");
		Zeige(642, "F20");
		spaeter.CallLater(SchreibeStand, 647000, false, "F20", "F20");
		spaeter.CallLater(SchraenkeEin, 648000, false, false);
		
		// Elf Minuten nach dem Einrechnen
		spaeter.CallLater(SchreibeVerlauf, 670000, false, "V2");
		Zeige(671, "V2");
		spaeter.CallLater(SchreibeAlle, 676000);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ohne Fenster: die Aktionen des Spiels und der Verlauf
	protected void PlaneRechtsklick()
	{
		ScriptCallQueue spaeter = GetGame().GetCallqueue();
		spaeter.CallLater(Verwunde, 20000, false, "V4", "LForearm", 0.6);
		spaeter.CallLater(SchreibeVerlauf, 60000, false, "V4");
		spaeter.CallLater(Heile, 62000, false, "V4");
		spaeter.CallLater(SchreibeVerlauf, 70000, false, "V4");
		
		spaeter.CallLater(SchreibeStand, 119000, false, "A1", "A1");
		spaeter.CallLater(StoppeBlutung, 120000, false, "A1");
		spaeter.CallLater(SchreibeStand, 124000, false, "A1gestoppt", "A1");
		spaeter.CallLater(LassBluten, 125000, false, "A1");
		spaeter.CallLater(SchreibeStand, 135000, false, "A1blutet", "A1");
		spaeter.CallLater(Heile, 136000, false, "A1");
		spaeter.CallLater(SchreibeStand, 140000, false, "A1geheilt", "A1");
		
		// Vor, am Ende und nach der Pause
		spaeter.CallLater(SchreibeVerlauf, 100000, false, "V1");
		spaeter.CallLater(SchreibeVerlauf, 215000, false, "V1");
		spaeter.CallLater(SchreibeVerlauf, 245000, false, "V1");
	}
	
	//------------------------------------------------------------------------------------------------
	//! Epinephrin bei 23 s, und noch einmal für die große Ansicht. Dazwischen ist es abgeklungen
	protected void PlaneWirkung()
	{
		ScriptCallQueue spaeter = GetGame().GetCallqueue();
		for (int nachS = 24; nachS <= 150; nachS += 2)
		{
			spaeter.CallLater(SchreibeWirkung, nachS * 1000, false, "Schmerz");
		}
		
		spaeter.CallLater(SchreibeVerlauf, 54000, false, "Schmerz");
		spaeter.CallLater(Versorge, 234000, false, "Schmerz", EPINEPHRIN, "LThigh");
		Zeige(236, "Schmerz");
		
		// Geheilt, danach nur noch Schmerz
		spaeter.CallLater(Heile, 190000, false, "A3b");
		spaeter.CallLater(SetzeSchmerz, 195000, false, "A3b");
	}
	
	//------------------------------------------------------------------------------------------------
	//! Eine Spielerfigur nach der anderen, dazwischen geheilt
	protected void PlaneSpieler()
	{
		ScriptCallQueue spaeter = GetGame().GetCallqueue();
		
		// Nach dem Tod von P1 wird S zum Spieler. Er steht 12 m neben F13, dann 9 m
		spaeter.CallLater(PruefeEditor, 284300);
		spaeter.CallLater(MachZumSpieler, 285000, false, "S");
		spaeter.CallLater(PruefeEditor, 285500);
		Fenster(288, "F14", "F14");
		Fenster(292, "F15a", "F15a");
		Fenster(296, "F15b", "F15b");
		spaeter.CallLater(BringeS, 290000, false, 0);
		spaeter.CallLater(BringeS, 296000, false, 3);
		spaeter.CallLater(BringeS, 299000, false, 0);
		
		// Der Blutregler erst, wenn das andere eingerechnet ist
		Fenster(301, "P4", "");
		Fenster(311, "P4Blut", "S");
		spaeter.CallLater(SchreibeStand, 316000, false, "P4", "S");
		spaeter.CallLater(Heile, 317000, false, "S");
		
		Fenster(319, "P6", "P6n");
		spaeter.CallLater(SchreibeStand, 329000, false, "P6", "P6n S");
		spaeter.CallLater(Heile, 330000, false, "S");
		
		spaeter.CallLater(SchalteSchaden, 331000, false, "S", false);
		Fenster(332, "P7", "S");
		spaeter.CallLater(SchreibeStand, 341000, false, "P7", "S");
		spaeter.CallLater(SchalteSchaden, 342000, false, "S", true);
		spaeter.CallLater(Heile, 343000, false, "S");
		
		// 60 s Einrechnen, dann zwei Minuten Pause. Herzstillstand bei rund 612 s, dann heilen, zuletzt tot
		Fenster(345, "P2", "");
		spaeter.CallLater(Wecke, 530000, false, "S");
		spaeter.CallLater(SchreibeStand, 618000, false, "P3vorher", "S");
		spaeter.CallLater(Heile, 619000, false, "S");
		spaeter.CallLater(SchreibeStand, 623000, false, "P3", "S");
		Fenster(625, "P5", "");
		spaeter.CallLater(SchreibeStand, 632000, false, "P5", "S");
	}
	
	//------------------------------------------------------------------------------------------------
	//! Während P2 wartet, hat der Game Master eine eigene Figur, die niemand braucht
	protected void PlaneUebernahmen()
	{
		ScriptCallQueue spaeter = GetGame().GetCallqueue();
		spaeter.CallLater(Uebernimm, 350000, false, "U1");
		spaeter.CallLater(GibFrei, 370000, false, "U1");
		spaeter.CallLater(Uebernimm, 372000, false, "U2");
		spaeter.CallLater(GibFrei, 392000, false, "U2");
		spaeter.CallLater(Uebernimm, 394000, false, "U4");
		spaeter.CallLater(StehAuf, 398000, false, "U4");
		spaeter.CallLater(GibFrei, 405000, false, "U4");
		spaeter.CallLater(Uebernimm, 407000, false, "K4");
		spaeter.CallLater(GibFrei, 411000, false, "K4");
		spaeter.CallLater(PruefeEditor, 412000);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Je Fenster nur ein Feld
	protected void PlaneEinzelne()
	{
		ScriptCallQueue spaeter = GetGame().GetCallqueue();
		Fenster(432, "F4", "F4");
		Fenster(436, "F6", "F5");
		
		// Festgehalten, solange noch eingerechnet wird. Danach würfelt ACE den Pneumothorax weiter
		Fenster(440, "F8", "F8");
		spaeter.CallLater(SchreibeStand, 445000, false, "F8gesetzt", "F8");
		Fenster(444, "F10", "F10");
		Fenster(448, "F9", "F9");
		Fenster(452, "F11", "F11");
		Fenster(456, "F10b", "F10");
		
		// Die Infusion läuft schon, wenn das Fenster aufgeht
		spaeter.CallLater(Versorge, 450000, false, "F16", KOCHSALZ, "RForearm");
		Fenster(460, "F16", "F16");
		
		// Erst jetzt verwundet, sonst verbinden sie sich vorher selbst
		spaeter.CallLater(Verwunde, 461000, false, "F17a", "LHand", 0.8);
		spaeter.CallLater(Verwunde, 461000, false, "F17b", "RForearm", 0.8);
		spaeter.CallLater(Verwunde, 461000, false, "F17c", "LFoot", 0.8);
		Fenster(464, "F17", "F17a F17b F17c");
		spaeter.CallLater(SchreibeStand, 470000, false, "Einzeln", "F9 F10 F11 F17a F17b F17c");
		
		Fenster(472, "F8b", "F8");
		spaeter.CallLater(SchreibeStand, 477000, false, "F8bgesetzt", "F8");
		Fenster(476, "F12", "F12");
		Fenster(480, "F9b", "F9");
		Zeige(486, "F14");
		Zeige(490, "F5");
		spaeter.CallLater(SchreibeStand, 494000, false, "Danach", "F4 F5 F9 F12 F16");
	}
	
	//------------------------------------------------------------------------------------------------
	//! Der Tod des Spielers oder eine Übernahme kann den Editor schließen
	protected void PruefeEditor()
	{
		SCR_EditorManagerEntity editor = SCR_EditorManagerEntity.GetInstance();
		if (!editor)
			return;
		
		EV_Mess.Schreibe(string.Format("EDITOR_NOCH offen=%1 zeit=%2", editor.IsOpened(), GetZeit()));
		if (!editor.IsOpened())
			editor.Open();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nur die zusätzlichen Fenster, die übrigen stellt der Lauf darunter
	override protected void StelleFelder(string name)
	{
		super.StelleFelder(name);
		
		SCR_AttributesManagerEditorComponent fenster = GetFenster();
		array<SCR_BaseEditorAttribute> felder = {};
		if (!fenster || fenster.GetEditedAttributes(felder) == 0)
			return;
		
		if (name.StartsWith("F2_"))
		{
			Waehle(fenster, EV_VorlageAttribut, name.Substring(3, name.Length() - 3).ToInt());
			return;
		}
		
		switch (name)
		{
			case "F4":
			{
				Waehle(fenster, EV_VorlageAttribut, GetNummer("T1_Oberschenkel"));
				Waehle(fenster, EV_VorlageAttribut, 0);
				break;
			}
			
			case "F6":
			{
				Waehle(fenster, EV_WundeLForearmAttribut, EV_EWundstufe.KEINE);
				break;
			}
			
			case "F8":
			{
				Waehle(fenster, EV_PneumothoraxAttribut, 30);
				break;
			}
			
			case "F8b":
			{
				Waehle(fenster, EV_SpannungAttribut, 1);
				break;
			}
			
			case "F9":
			{
				Waehle(fenster, EV_ZungeAttribut, 1);
				break;
			}
			
			case "F9b":
			{
				Waehle(fenster, EV_ErbrochenesAttribut, 1);
				break;
			}
			
			case "F10":
			{
				Waehle(fenster, EV_BewusstlosAttribut, 1);
				break;
			}
			
			case "F10b":
			{
				OeffneReiter(FindeReiter("EV_Zustand.conf"));
				GetGame().GetCallqueue().CallLater(SchreibeZustand, 1000);
				break;
			}
			
			case "F11":
			case "F16":
			{
				Waehle(fenster, EV_SchmerzAttribut, 50);
				break;
			}
			
			case "F12":
			{
				Waehle(fenster, EV_PauseAttribut, EV_EPausenwahl.TREATMENT);
				break;
			}
			
			case "F13":
			{
				Waehle(fenster, EV_VorlageAttribut, GetNummer("T1_Oberschenkel"));
				Waehle(fenster, EV_AbstandAttribut, 10);
				break;
			}
			
			case "F14":
			{
				StelleLangsam(fenster, 10);
				break;
			}
			
			case "F15a":
			{
				StelleLangsam(fenster, 2);
				break;
			}
			
			case "F15b":
			{
				StelleLangsam(fenster, 50);
				break;
			}
			
			case "F17":
			{
				Waehle(fenster, SCR_BloodEditorAttribute, 50);
				break;
			}
			
			case "F20":
			{
				// Ohne Blutverlust: Den Blutregler darf das Spiel auch eingeschränkt schreiben
				Waehle(fenster, EV_VorlageAttribut, GetNummer("T3_Unterarm"));
				break;
			}
			
			case "P2":
			{
				Waehle(fenster, EV_VorlageAttribut, GetNummer("T1_Oberschenkel"));
				Waehle(fenster, EV_PauseAttribut, EV_EPausenwahl.TREATMENT);
				break;
			}
			
			case "P4":
			{
				Waehle(fenster, EV_WundeLForearmAttribut, EV_EWundstufe.LEICHT);
				Waehle(fenster, EV_PneumothoraxAttribut, 30);
				Waehle(fenster, EV_SpannungAttribut, 1);
				Waehle(fenster, EV_ZungeAttribut, 1);
				Waehle(fenster, EV_BewusstlosAttribut, 1);
				Waehle(fenster, EV_SchmerzAttribut, 50);
				Waehle(fenster, EV_VerlangsamungAttribut, 1);
				break;
			}
			
			case "P4Blut":
			{
				Waehle(fenster, SCR_BloodEditorAttribute, 80);
				break;
			}
			
			case "P5":
			{
				Waehle(fenster, EV_TotAttribut, 1);
				break;
			}
			
			case "P6":
			{
				Waehle(fenster, EV_VorlageAttribut, GetNummer("T2_BeinArm"));
				break;
			}
			
			case "P7":
			{
				Waehle(fenster, SCR_BloodEditorAttribute, 50);
				Waehle(fenster, EV_WundeLForearmAttribut, EV_EWundstufe.MITTEL);
				break;
			}
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void StelleLangsam(notnull SCR_AttributesManagerEditorComponent fenster, float faktor)
	{
		Waehle(fenster, EV_VorlageAttribut, GetNummer("T1_Oberschenkel"));
		Waehle(fenster, EV_PauseAttribut, EV_EPausenwahl.NONE);
		Waehle(fenster, EV_VerlangsamungAttribut, 1);
		Waehle(fenster, EV_FaktorAttribut, faktor);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Diese Fenster gehen auf den Eintrag in der Spielerliste
	override protected Managed GetGegenstand(string name)
	{
		if (name == "P2" || name == "P4" || name == "P5" || name == "P6")
			return GetStellvertreter();
		
		return super.GetGegenstand(name);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchreibeZustand()
	{
		EV_Mess.Schreibe("ANZEIGE F10b" + SCR_BaseEditorAttributeUIComponent.EV_GetAnzeige("EV_Zustand.conf"));
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] namen mit Leerzeichen getrennt
	protected void SchreibeStand(string anlass, string namen)
	{
		array<string> figuren = {};
		namen.Split(" ", figuren, true);
		SchreibeWerte(anlass, figuren, "STAND");
	}
	
	//------------------------------------------------------------------------------------------------
	//! Blut und Puls jedes Stands, wie ihn der Server aufgezeichnet hat
	protected void SchreibeVerlauf(string name)
	{
		SCR_CharacterDamageManagerComponent verwaltung = FindeFigur(name).m_Verwaltung;
		if (!verwaltung)
			return;
		
		EV_Verlauf verlauf = verwaltung.EV_GetVerlauf();
		if (!verlauf)
		{
			EV_Mess.Schreibe(string.Format("VERLAUF %1 da=0 zeit=%2", name, GetZeit()));
			return;
		}
		
		string blut;
		array<int> gepackt = verlauf.GetStaendeSeit(0);
		for (int i = 0; i < gepackt.Count(); i += EV_Stand.ZAHLEN)
		{
			EV_Stand stand = EV_Stand.Entpacke(gepackt, i);
			blut += stand.m_iBlut.ToString() + " ";
		}
		
		EV_Mess.Schreibe(string.Format("VERLAUF %1 da=1 zeit=%2 aufgenommen=%3 staende=%4 eintrag=%5 blut=%6", name, GetZeit(), verlauf.GetAufgenommen(), gepackt.Count() / EV_Stand.ZAHLEN, verwaltung.EV_IstVerwundeter(), blut));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Die drei Aktionen des Spiels aus dem Rechtsklick
	protected void Heile(string name)
	{
		if (!GetEintrag(name))
			return;
		
		SCR_HealEntitiesContextAction aktion = new SCR_HealEntitiesContextAction();
		aktion.Perform(GetEintrag(name), vector.Zero);
		EV_Mess.Schreibe(string.Format("RECHTSKLICK heilen %1 zeit=%2", name, GetZeit()));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void StoppeBlutung(string name)
	{
		if (!GetEintrag(name))
			return;
		
		SCR_RemoveBleedCharacterContextAction aktion = new SCR_RemoveBleedCharacterContextAction();
		aktion.Perform(GetEintrag(name), vector.Zero);
		EV_Mess.Schreibe(string.Format("RECHTSKLICK stoppen %1 zeit=%2", name, GetZeit()));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void LassBluten(string name)
	{
		if (!GetEintrag(name))
			return;
		
		SCR_BleedCharacterContextAction aktion = new SCR_BleedCharacterContextAction();
		aktion.Perform(GetEintrag(name), vector.Zero);
		EV_Mess.Schreibe(string.Format("RECHTSKLICK bluten %1 zeit=%2", name, GetZeit()));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Wecke(string name)
	{
		EV_Verwundete.Wecke(FindeFigur(name).m_Figur);
		EV_Mess.Schreibe(string.Format("SKRIPT_WECKEN %1 zeit=%2", name, GetZeit()));
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] naeherM so viel näher an F13 als am Anfang
	protected void BringeS(int naeherM)
	{
		BringeSpieler(GetOrigin() + Vector(SPIELER_X + naeherM, 0, SPIELER_Z));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SetzeSchmerz(string name)
	{
		EV_Mess.Schreibe(string.Format("SCHMERZ_GESETZT %1 gut=%2", name, EV_Verwundete.Setze(FindeFigur(name).m_Figur, Kurz(NurSchmerz()))));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Die Stufe, wie der Überblick sie nennt, mit dem Alter der letzten Gabe
	protected void SchreibeWirkung(string name)
	{
		EV_Messfigur figur = FindeFigur(name);
		if (!figur.m_Verwaltung)
			return;
		
		EV_Lage lage = EV_Lage.Lies(figur.m_Verwaltung);
		if (lage.m_aMassnahmen.IsEmpty())
			return;
		
		EV_Massnahme letzte = lage.m_aMassnahmen[lage.m_aMassnahmen.Count() - 1];
		string stufe = EV_Ueberblick.EV_GetStufe(letzte);
		if (figur.IstNeu("WIRKUNG", stufe, GetZeit()))
			EV_Mess.Schreibe(string.Format("WIRKUNG %1 stufe=%2 alter=%3 wirkung=%4", name, stufe, letzte.m_iAlterS, letzte.m_iWirkung));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void StehAuf(string name)
	{
		if (FindeFigur(name).m_Steuerung)
			FindeFigur(name).m_Steuerung.SetStanceChange(ECharacterStanceChange.STANCECHANGE_TOERECTED);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchalteSchaden(string name, bool an)
	{
		if (!FindeFigur(name).m_Verwaltung)
			return;
		
		FindeFigur(name).m_Verwaltung.EnableDamageHandling(an);
		EV_Mess.Schreibe(string.Format("SCHADEN %1 an=%2 zeit=%3", name, an, GetZeit()));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchraenkeEin(bool an)
	{
		DiagMenu.SetValue(SCR_DebugMenuID.DEBUGUI_EDITOR_FORCE_LIMITED, an);
		EV_Mess.Schreibe(string.Format("EINGESCHRAENKT %1 zeit=%2", SCR_EditorManagerEntity.GetInstance().IsLimited(), GetZeit()));
	}
}
