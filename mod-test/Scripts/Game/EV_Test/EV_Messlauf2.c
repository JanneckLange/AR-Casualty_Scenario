//------------------------------------------------------------------------------------------------
//! Welche Figuren erzeugt werden, siehe schritte/2_faelle/plan.md, Abschnitt 6 und 7
enum EV_ELauf
{
	PROBE_1,    //!< Haltung, KI, Abstand, Pause der Medikamente
	PROBE_2,    //!< alles aus 6.2 bis 6.6
	MESSLAUF,   //!< dazu jede Vorlage bis zum Tod
	HANDPROBE,  //!< Figuren für den Nutzer
	LANGLAUF,   //!< die vier Vorlagen über 20 min
	NACHTRAG    //!< Schaden beendet die Pause, dazu der Teil von Hand (Abschnitt 11)
}

//------------------------------------------------------------------------------------------------
//! Findet den Auftrag einer Figur wieder. Nur so ist die Sperrzeit nach dem Erbrechen von außen zu lesen und zu setzen
modded class ACE_Medical_VomitJob
{
	protected static ref map<IEntity, ACE_Medical_VomitJob> s_EV_mAuftraege = new map<IEntity, ACE_Medical_VomitJob>();
	
	//------------------------------------------------------------------------------------------------
	override void SetContext(ACE_Medical_CharacterContext context)
	{
		super.SetContext(context);
		
		if (context && context.m_pObject)
			s_EV_mAuftraege.Set(context.m_pObject, this);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return null, solange die Figur wach ist
	static ACE_Medical_CharacterContext EV_FindeKontext(IEntity figur)
	{
		ACE_Medical_VomitJob auftrag = s_EV_mAuftraege.Get(figur);
		if (!auftrag)
			return null;
		
		return auftrag.GetContext();
	}
}

//------------------------------------------------------------------------------------------------
//! Meldet jeden Wechsel der Lage: Dabei würfelt ACE den Atemweg neu
modded class SCR_CharacterControllerComponent
{
	//------------------------------------------------------------------------------------------------
	override void ACE_Medical_Reposition(ACE_Medical_EUnconsciousPose pose)
	{
		super.ACE_Medical_Reposition(pose);
		EV_Messlauf2.MeldeLage(GetOwner(), this, pose);
	}
}

[EntityEditorProps(category: "EV/Test", description: "Messlauf Schritt 2: Vorlagen, Wecken, KI, Haltung, Heilen")]
class EV_Messlauf2Class : EV_MesslaufClass
{
}

//------------------------------------------------------------------------------------------------
//! T zählt wie im ersten Lauf ab dem Ende des Einrechnens. Eine Vorlage wird bei T = 60 geweckt, "nachWecken" ist ihre Zeit bis zum Tod.
class EV_Messlauf2 : EV_Messlauf
{
	protected static const ResourceName SANITAETER = "{C9E4FEAF5AAC8D8C}Prefabs/Characters/Factions/BLUFOR/US_Army/Character_US_Medic.et";
	protected static const ResourceName GRUPPE = "{000CD338713F2B5A}Prefabs/AI/Groups/Group_Base.et";
	protected static const ResourceName VERBAND = "{A81F501D3EF6F38E}Prefabs/Items/Medicine/FieldDressing_01/FieldDressing_US_01.et";
	protected static const ResourceName TOURNIQUET = "{D70216B1B2889129}Prefabs/Items/Medicine/Tourniquet_01/Tourniquet_US_01.et";
	protected static const ResourceName KOCHSALZ = "{00E36F41CA310E2A}Prefabs/Items/Medicine/SalineBag_01/SalineBag_US_01.et";
	protected static const ResourceName MORPHIN = "{0D9A5DCF89AE7AA9}Prefabs/Items/Medicine/MorphineInjection_01/MorphineInjection_01.et";
	protected static const ResourceName NADEL = "{661744F5F88B401C}Prefabs/Items/Medicine/NCDKit/ACE_Medical_NCDKit.et";
	protected static const ResourceName PFLASTER = "{79379D4E43B29B88}Prefabs/Items/Medicine/ChestSeal/ACE_Medical_ChestSeal.et";
	
	protected static const float PAUSE_VORLAGE_S = 60;
	protected static const float HANDGRIFF_S = 8;
	protected static const float MESSTEIL_S = 430;       //!< NACHTRAG: danach nur noch der Teil von Hand
	
	[Attribute("0", UIWidgets.ComboBox, "Welche Figuren erzeugt werden", enums: ParamEnumArray.FromEnum(EV_ELauf))]
	protected EV_ELauf m_eLauf;
	
	protected EV_Messfigur m_Spieler;
	protected EV_Messfigur m_Helfer;
	protected int m_iSpielerNummer = 0;
	protected bool m_bMessteilGemeldet = false;
	protected static EV_Messlauf2 s_MeldetLage;         //!< nur im Nachtrag gesetzt
	
	//------------------------------------------------------------------------------------------------
	override protected float GetDauerS()
	{
		switch (m_eLauf)
		{
			case EV_ELauf.PROBE_1: return 450;
			case EV_ELauf.PROBE_2: return 620;
			case EV_ELauf.MESSLAUF: return 1360;
			case EV_ELauf.HANDPROBE: return 3600;
			case EV_ELauf.NACHTRAG: return 1800;
		}
		
		return 10300;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected float GetWartezeitS()
	{
		if (m_eLauf == EV_ELauf.NACHTRAG)
			return MESSTEIL_S;
		
		return super.GetWartezeitS();
	}
	
	//------------------------------------------------------------------------------------------------
	override protected float GetTaktS()
	{
		if (m_eLauf == EV_ELauf.LANGLAUF)
			return 10;
		
		return 1;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected vector GetPlatz(EV_Messfigur figur, int nr)
	{
		if (figur.m_bEigenerPlatz)
			return super.GetPlatz(figur, nr);
		
		// Acht je Reihe, sonst reicht das Feld bei über 60 Figuren zu weit
		int reihe = nr / 8;
		int spalte = nr - reihe * 8;
		vector ort = GetOrigin();
		ort[0] = ort[0] + spalte * ABSTAND_M;
		ort[2] = ort[2] + reihe * ABSTAND_M;
		return ort;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Figur ohne Fall. Die KI bleibt an, bis die Mod sie abschaltet
	protected EV_Messfigur Gesund(string name)
	{
		EV_Messfigur figur = Neu(name);
		figur.m_bKiAn = true;
		return figur;
	}
	
	//------------------------------------------------------------------------------------------------
	protected EV_Messfigur MitFall(string name, notnull EV_Verwundung fall)
	{
		EV_Messfigur figur = Neu(name, fall);
		figur.m_bWecken = false; // geweckt wird nur nach Zeitplan
		return figur;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Eine Vorlage, aber ohne Weckradius: Die Spielerfigur soll niemanden ungeplant wecken
	protected EV_Verwundung Vorlage(string kennung, bool pause = true)
	{
		EV_Verwundung fall = EV_Verwundung.AusVorlage(kennung);
		if (!fall)
		{
			EV_Mess.Schreibe("FEHLER Vorlage fehlt: " + kennung, LogLevel.ERROR);
			fall = new EV_Verwundung();
		}
		
		fall.m_fWeckRadiusM = 0;
		fall.m_bPause = pause;
		return fall;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void BaueListe()
	{
		EV_Verwundete.GetOnGeweckt().Insert(BeiGeweckt);
		EV_Verwundete.GetOnGestorben().Insert(BeiGestorben);
		
		switch (m_eLauf)
		{
			case EV_ELauf.PROBE_1:
			{
				BaueRolle();
				BaueProbe1();
				BaueHaltungsKontrolle();
				break;
			}
			
			case EV_ELauf.PROBE_2:
			{
				BaueRolle();
				BaueProbe1();
				BaueRest();
				break;
			}
			
			case EV_ELauf.MESSLAUF:
			{
				BaueRolle();
				BaueProbe1();
				BaueRest();
				BaueVorlagen();
				break;
			}
			
			case EV_ELauf.HANDPROBE:
			{
				BaueHandprobe();
				break;
			}
			
			case EV_ELauf.LANGLAUF:
			{
				BaueLanglauf();
				break;
			}
			
			case EV_ELauf.NACHTRAG:
			{
				BaueNachtrag();
				BaueAufwachen();
				BaueHandteil();
				break;
			}
		}
		
		EV_Mess.Schreibe(string.Format("FIGUREN %1 lauf=%2", m_aFiguren.Count(), typename.EnumToString(EV_ELauf, m_eLauf)));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Spielerfigur und Helfer
	protected void BaueRolle()
	{
		m_Spieler = Gesund("SP");
		m_Spieler.SetzePlatz(-50, 30);
		m_Spieler.m_bZusatz = true;
		
		m_Helfer = Neu("HE");
		m_Helfer.m_sPrefab = SANITAETER;
		m_Helfer.SetzePlatz(-10, -20);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BaueProbe1()
	{
		EV_Messfigur figur = MitFall("A1", Vorlage("T1_Oberschenkel"));
		figur.m_bZusatz = true;
		figur.Dann(300, EV_EBefehl.WECKEN);
		
		EV_Verwundung fall = new EV_Verwundung();
		fall.m_bBewusstlos = true;
		figur = MitFall("A2", fall);
		figur.m_bZusatz = true;
		figur.m_bAtemwegFreihalten = true; // sonst würfelt ACE ihm vor dem Aufwachen vielleicht Erbrochenes
		
		// Spieler auf 6 m, dann auf 4 m
		fall = Vorlage("T1_Bauch");
		fall.m_fWeckRadiusM = 5;
		figur = MitFall("W1", fall);
		figur.m_bZusatz = true;
		figur.SetzePlatz(-30, 0);
		figur.Dann(10, EV_EBefehl.SPIELER_HIN, 6);
		figur.Dann(20, EV_EBefehl.SPIELER_HIN, 4);
		figur.Dann(25, EV_EBefehl.SPIELER_WEG);
		
		// Morphin, eine Minute später fünf Minuten Pause
		figur = Gesund("M1");
		figur.m_bZusatz = true;
		figur.Dann(5, EV_EBefehl.GEGENSTAND, 0, MORPHIN, "LArm");
		figur.Dann(65, EV_EBefehl.PAUSIEREN);
		figur.Dann(365, EV_EBefehl.WECKEN);
		
		figur = Neu("M1k");
		figur.m_bZusatz = true;
		figur.Dann(5, EV_EBefehl.GEGENSTAND, 0, MORPHIN, "LArm");
	}
	
	//------------------------------------------------------------------------------------------------
	//! Kontrolle zu A1: hingelegt wie von der Mod, aber die KI läuft weiter. Bleibt auch sie liegen, sagt A1 über die KI nichts aus
	protected void BaueHaltungsKontrolle()
	{
		EV_Messfigur figur = Gesund("HK");
		figur.m_bZusatz = true;
		figur.Dann(5, EV_EBefehl.HINLEGEN);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Plan 6.2 bis 6.6, ohne die Figuren aus Probe 1
	protected void BaueRest()
	{
		BaueHaltungsKontrolle();
		BaueRetten();
		BaueWecken();
		BaueEingefroren();
		BaueGruppen();
		BaueHeilen();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BaueRetten()
	{
		EV_Messfigur figur = MitFall("H1", Vorlage("T4_Mehrfach"));
		figur.m_bAtemwegFreihalten = true; // Bewusstlose erbrechen nach einigen Minuten, hier geht es um Blutung und Lunge
		figur.Dann(PAUSE_VORLAGE_S, EV_EBefehl.WECKEN);
		BehandleT4(figur, PAUSE_VORLAGE_S + 10);
		
		// Geweckt kurz vor dem Minutenwurf von ACE: So fallen zwei Würfe in die Behandlung. Darum das Pflaster gleich nach der Nadel
		figur = MitFall("H1b", Vorlage("T4_Mehrfach"));
		figur.m_bAtemwegFreihalten = true;
		figur.Dann(PAUSE_VORLAGE_S - 5, EV_EBefehl.WECKEN);
		BehandleT4(figur, PAUSE_VORLAGE_S + 5, true);
		
		figur = MitFall("H2", Vorlage("T4_Mehrfach"));
		figur.Dann(PAUSE_VORLAGE_S, EV_EBefehl.WECKEN);
		BehandleT4(figur, PAUSE_VORLAGE_S + 40);
		
		figur = MitFall("H3", Vorlage("T1_Huefte"));
		figur.Dann(PAUSE_VORLAGE_S, EV_EBefehl.WECKEN);
		figur.Dann(PAUSE_VORLAGE_S + 30, EV_EBefehl.GEGENSTAND, 0, VERBAND, "Hips");
	}
	
	//------------------------------------------------------------------------------------------------
	//! Wie gerechnet: Jeder Handgriff wirkt nach 8 s
	protected void BehandleT4(EV_Messfigur figur, float beginn, bool pflasterZuerst = false)
	{
		float verbaende = beginn + 2 * HANDGRIFF_S;
		float pflaster = beginn + 7 * HANDGRIFF_S;
		if (pflasterZuerst)
		{
			pflaster = beginn + 2 * HANDGRIFF_S;
			verbaende = beginn + 3 * HANDGRIFF_S;
		}
		
		figur.Dann(beginn + HANDGRIFF_S, EV_EBefehl.GEGENSTAND, 0, NADEL, "Chest");
		figur.Dann(pflaster, EV_EBefehl.GEGENSTAND, 0, PFLASTER, "Chest");
		
		array<string> zonen = {"Chest", "Abdomen", "LThigh", "LArm", "Head"};
		foreach (int i, string zone : zonen)
		{
			figur.Dann(verbaende + i * HANDGRIFF_S, EV_EBefehl.GEGENSTAND, 0, VERBAND, zone);
		}
		
		figur.Dann(beginn + 7 * HANDGRIFF_S + 10, EV_EBefehl.GEGENSTAND, 0, KOCHSALZ, "RArm");
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BaueWecken()
	{
		// Radius 0, Spieler steht daneben
		EV_Messfigur figur = MitFall("W2", Vorlage("T1_Bauch"));
		figur.SetzePlatz(-30, 20);
		figur.Dann(30, EV_EBefehl.SPIELER_HIN, 1);
		figur.Dann(60, EV_EBefehl.SPIELER_WEG);
		
		// Ein anderer NPC steht daneben
		EV_Verwundung fall = Vorlage("T1_Bauch");
		fall.m_fWeckRadiusM = 5;
		figur = MitFall("W3", fall);
		figur.SetzePlatz(-30, 40);
		figur = Neu("W3n");
		figur.SetzePlatz(-29, 40);
		
		// Der Spieler daneben ist bewusstlos. Er fällt um, bevor die Pause mit Radius beginnt
		figur = Gesund("W4");
		figur.m_bZusatz = true;
		figur.SetzePlatz(-50, 0);
		figur.Dann(130, EV_EBefehl.SPIELER_HIN, 1);
		figur.Dann(132, EV_EBefehl.SPIELER_BEWUSSTLOS);
		figur.Dann(136, EV_EBefehl.PAUSIEREN, 5);
		figur.Dann(196, EV_EBefehl.WECKEN);
		
		// Behandlung weckt
		figur = MitFall("W5a", Vorlage("T1_Oberschenkel"));
		figur.Dann(30, EV_EBefehl.GEGENSTAND, 0, VERBAND, "LThigh");
		figur = MitFall("W5b", Vorlage("T1_Oberschenkel"));
		figur.Dann(30, EV_EBefehl.GEGENSTAND, 0, TOURNIQUET, "LThigh");
		
		fall = new EV_Verwundung();
		fall.m_fBlut = 0.6;
		fall.m_bPause = true;
		figur = MitFall("W5c", fall);
		figur.Dann(30, EV_EBefehl.GEGENSTAND, 0, KOCHSALZ, "LArm");
		
		fall = new EV_Verwundung();
		fall.m_fSchmerz = 0.5;
		fall.m_bPause = true;
		figur = MitFall("W5d", fall);
		figur.m_bZusatz = true;
		figur.Dann(30, EV_EBefehl.GEGENSTAND, 0, MORPHIN, "LArm");
		
		fall = new EV_Verwundung();
		fall.m_bBewusstlos = true;
		fall.m_bPause = true;
		figur = MitFall("W6", fall);
		figur.Dann(30, EV_EBefehl.CPR, 1);
		figur.Dann(40, EV_EBefehl.CPR, 0);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BaueEingefroren()
	{
		// Blut 35 % hält bewusstlos, sonst meldet ACE den Auftrag beim Aufwachen ab.
		// Gesetzt wird erst nach dem ersten Takt von einer Minute: Er rechnet die Zeit des Einrechnens an
		EV_Verwundung fall = new EV_Verwundung();
		fall.m_fBlut = 0.35;
		fall.m_bBewusstlos = true;
		EV_Messfigur figur = MitFall("E1", fall);
		figur.m_bZusatz = true;
		figur.Dann(65, EV_EBefehl.SPERRZEIT, 600);
		figur.Dann(70, EV_EBefehl.PAUSIEREN);
		figur.Dann(370, EV_EBefehl.WECKEN);
		
		figur = MitFall("C1", Vorlage("T1_Oberschenkel"));
		figur.m_bZusatz = true;
		figur.Dann(300, EV_EBefehl.WECKEN);
		
		figur = MitFall("R1", Vorlage("T1_Oberschenkel", false));
		figur.m_bZusatz = true;
		figur.Dann(30, EV_EBefehl.PAUSIEREN);
		figur.Dann(210, EV_EBefehl.WECKEN);
		
		figur = MitFall("R6", Vorlage("T1_Oberschenkel"));
		figur.Dann(30, EV_EBefehl.TREFFER, 40, "", "RThigh");
		figur.Dann(210, EV_EBefehl.TREFFER, 1000, "", "Head");
	}
	
	//------------------------------------------------------------------------------------------------
	//! Beide Verwundete sind bewusstlos, sonst verbinden sie sich vielleicht selbst
	protected void BaueGruppen()
	{
		EV_Verwundung fall = Vorlage("T2_BeinArm");
		fall.m_bBewusstlos = true;
		EV_Messfigur figur = MitFall("A3", fall);
		figur.m_bZusatz = true;
		figur.SetzePlatz(0, -25);
		figur.Dann(300, EV_EBefehl.WECKEN);
		
		figur = Gesund("A3s");
		figur.m_sPrefab = SANITAETER;
		figur.m_bZusatz = true;
		figur.SetzePlatz(6, -25);
		
		figur = Gesund("A3k");
		figur.m_bZusatz = true;
		figur.SetzePlatz(25, -25);
		
		figur = Gesund("A3ks");
		figur.m_sPrefab = SANITAETER;
		figur.m_bZusatz = true;
		figur.SetzePlatz(31, -25);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BaueHeilen()
	{
		EV_Messfigur figur = MitFall("F1", Vorlage("T1_Bauch"));
		figur.m_bZusatz = true;
		figur.Dann(30, EV_EBefehl.HEILEN);
		
		// Mitten im Einrechnen
		figur = MitFall("F2", Vorlage("T1_Atemweg"));
		EV_Befehl befehl = figur.Dann(20, EV_EBefehl.HEILEN);
		befehl.m_bAbBeginn = true;
		
		EV_Verwundung fall = new EV_Verwundung();
		fall.SetzeWunde("Neck", EV_Verwundung.WUNDE_SCHWER);
		fall.m_bPause = true;
		figur = MitFall("X1", fall);
		figur.Dann(PAUSE_VORLAGE_S, EV_EBefehl.WECKEN);
		
		figur = MitFall("R2", Vorlage("T1_Oberschenkel", false));
		figur.Dann(30, EV_EBefehl.FAKTOR, 0.1);
		figur.Dann(180, EV_EBefehl.FAKTOR, 1);
		
		figur = MitFall("R3", Vorlage("T4_Mehrfach"));
		figur.m_ZweiterFall = Vorlage("T3_Unterarm");
		figur.m_fZweiterNachS = 75;
		
		// Dieselbe Zone zweimal: Hält die neue Blutung, obwohl die alte gerade beendet wurde?
		figur = MitFall("R3b", Vorlage("T4_Mehrfach"));
		figur.m_ZweiterFall = Vorlage("T1_Oberschenkel");
		figur.m_fZweiterNachS = 75;
		figur.Dann(140, EV_EBefehl.WECKEN);
		
		fall = new EV_Verwundung();
		fall.m_fSchmerz = 0.5;
		MitFall("R4", fall);
		
		fall = new EV_Verwundung();
		fall.m_bErbrochenes = true;
		fall.m_bPause = true;
		figur = MitFall("R5", fall);
		figur.Dann(PAUSE_VORLAGE_S, EV_EBefehl.WECKEN);
		
		array<string> namen = {"R7a", "R7b", "R7c"};
		foreach (string name : namen)
		{
			fall = new EV_Verwundung();
			fall.m_fBlut = 0.35;
			fall.m_bBewusstlos = true;
			fall.m_fZeitfaktor = 0.1;
			MitFall(name, fall);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! Plan 6.1: eine Minute Pause, dann bis zum Tod
	protected void BaueVorlagen()
	{
		BaueVorlage("T1_Oberschenkel", 1);
		BaueVorlage("T1_BauchArm", 1);
		BaueVorlage("T1_Bauch", 1);
		BaueVorlage("T1_Huefte", 1);
		BaueVorlage("T1_Spannung", 1);
		BaueVorlage("T1_Atemweg", 1);
		BaueVorlage("T2_BeinArm", 1);
		BaueVorlage("T3_Unterarm", 1);
		BaueVorlage("T3_Hand", 1);
		
		for (int i = 0; i < 5; i++)
		{
			// Gestaffelt geweckt: ACE würfelt für alle im selben Minutentakt
			BaueVorlage("T2_Pneumothorax", 1, i + 1, PAUSE_VORLAGE_S + 12 * i);
		}
		
		BaueVorlage("T4_Mehrfach", 1, 1);
		BaueVorlage("T4_Mehrfach", 1, 2);
		
		BaueVorlage("T1_Oberschenkel", 0.1);
		BaueVorlage("T1_BauchArm", 0.1);
		BaueVorlage("T1_Bauch", 0.1);
		BaueVorlage("T1_Huefte", 0.1);
		BaueVorlage("T1_Spannung", 0.1);
		BaueVorlage("T2_BeinArm", 0.1);
		BaueVorlage("T4_Mehrfach", 0.1);
		
		MitFall("Tot", Vorlage("Tot"));
		
		// Kontrollen nur mit Aufrufen von Spiel und ACE
		Neu("KB");
		Neu("KH");
		Neu("KT");
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BaueVorlage(string kennung, float faktor, int nr = 0, float weckenS = PAUSE_VORLAGE_S)
	{
		EV_Verwundung fall = Vorlage(kennung);
		fall.m_fZeitfaktor = faktor;
		
		string name = kennung;
		if (faktor < 1)
			name += "_x10";
		
		if (nr > 0)
			name += "_" + nr.ToString();
		
		EV_Messfigur figur = MitFall(name, fall);
		figur.Dann(weckenS, EV_EBefehl.WECKEN);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BaueLanglauf()
	{
		BaueVorlage("T1_Atemweg", 0.1);
		BaueVorlage("T3_Unterarm", 0.1);
		BaueVorlage("T3_Hand", 0.1);
		BaueVorlage("T2_Pneumothorax", 0.1, 1);
		BaueVorlage("T2_Pneumothorax", 0.1, 2);
		BaueVorlage("T2_Pneumothorax", 0.1, 3);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Plan, Abschnitt 11: Was die Pause beendet und was nicht
	protected void BaueNachtrag()
	{
		s_MeldetLage = this;
		
		m_Helfer = Neu("HE");
		m_Helfer.m_sPrefab = SANITAETER;
		m_Helfer.SetzePlatz(-10, -20);
		
		MitFall("S1", Vorlage("T1_Oberschenkel")).Dann(30, EV_EBefehl.TREFFER, 40, "KINETIC", "RThigh");
		MitFall("S2", Vorlage("T1_Oberschenkel")).Dann(30, EV_EBefehl.TREFFER, 5, "COLLISION", "RThigh");
		MitFall("S3", Vorlage("T1_Oberschenkel")).Dann(30, EV_EBefehl.TREFFER, 5, "FIRE", "RThigh");
		EV_Messfigur figur = MitFall("S3b", Vorlage("T1_Oberschenkel"));
		figur.Dann(30, EV_EBefehl.BRAND, 5, "", "RThigh");
		figur.Dann(37, EV_EBefehl.ZONE, 0, "", "RThigh");
		MitFall("S9", Vorlage("T1_Oberschenkel")).Dann(30, EV_EBefehl.WESTE, 5);
		
		// Mitten im Einrechnen und noch beim Umfallen
		EV_Befehl befehl = MitFall("S4", Vorlage("T1_Atemweg")).Dann(20, EV_EBefehl.TREFFER, 5, "KINETIC", "LForearm");
		befehl.m_bAbBeginn = true;
		befehl = MitFall("S4b", Vorlage("T1_Atemweg")).Dann(2, EV_EBefehl.TREFFER, 5, "KINETIC", "LForearm");
		befehl.m_bAbBeginn = true;
		
		// Aufprall beim Umfallen: wirkt, weckt aber nicht. Gegenprobe ist S2
		befehl = MitFall("S4c", Vorlage("T1_Atemweg")).Dann(2, EV_EBefehl.TREFFER, 5, "COLLISION", "RThigh");
		befehl.m_bAbBeginn = true;
		
		// Niemand rührt sie an: Das Umfallen darf nicht wecken
		MitFall("S5a", Vorlage("T4_Mehrfach"));
		MitFall("S5b", Vorlage("T1_Atemweg"));
		EV_Verwundung fall = new EV_Verwundung();
		fall.m_bBewusstlos = true;
		fall.m_bPause = true;
		MitFall("S5c", fall);
		
		MitFall("S6", Vorlage("T1_Oberschenkel")).Dann(30, EV_EBefehl.BEWUSSTLOS);
		MitFall("S6b", Vorlage("T1_Oberschenkel")).Dann(30, EV_EBefehl.TREFFER, 1000, "TRUE", "Resilience");
		
		fall = Vorlage("T1_Oberschenkel");
		fall.m_fZeitfaktor = 0.1;
		figur = MitFall("S7", fall);
		figur.Dann(30, EV_EBefehl.WECKEN);
		figur.Dann(60, EV_EBefehl.TREFFER, 5, "KINETIC", "LForearm");
		
		fall = Vorlage("T1_Oberschenkel");
		fall.m_fZeitfaktor = 0.1;
		MitFall("S7b", fall).Dann(30, EV_EBefehl.TREFFER, 5, "KINETIC", "LForearm");
		
		MitFall("S8", Vorlage("T1_Oberschenkel")).Dann(30, EV_EBefehl.TREFFER, 1000, "KINETIC", "Head");
		MitFall("SK", Vorlage("T1_Oberschenkel")).Dann(PAUSE_VORLAGE_S, EV_EBefehl.WECKEN);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Verlegt das Aufwachen den Atemweg? L mit der Mod, LK nur mit Aufrufen von Spiel und ACE
	protected void BaueAufwachen()
	{
		for (int i = 1; i <= 8; i++)
		{
			EV_Verwundung fall = new EV_Verwundung();
			fall.m_bBewusstlos = true;
			WeckeZweimal(MitFall("L" + i.ToString(), fall), 2);
			
			// Fällt erst bei T = 0 um, weil nichts eingerechnet wird
			WeckeZweimal(Neu("LK" + i.ToString()), 12);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void WeckeZweimal(EV_Messfigur figur, float beginn)
	{
		DreheUndWecke(figur, beginn);
		figur.Dann(beginn + 68, EV_EBefehl.BEWUSSTLOS);
		DreheUndWecke(figur, beginn + 80);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Der Atemweg ist vor dem Aufwachen sicher frei. Ist er danach verlegt, kam es vom Aufwachen
	protected void DreheUndWecke(EV_Messfigur figur, float beginn)
	{
		figur.Dann(beginn, EV_EBefehl.RUECKEN);
		figur.Dann(beginn + 6, EV_EBefehl.ATEMWEG_FREI);
		figur.Dann(beginn + 8, EV_EBefehl.AUFWACHEN);
	}
	
	//------------------------------------------------------------------------------------------------
	//! 60 m neben den gemessenen Figuren. Beschreibung: handprobe2.md
	protected void BaueHandteil()
	{
		Neu("Schuetze").SetzePlatz(-56, -12);
		EV_Messfigur sanitaeter = Neu("SAN");
		sanitaeter.m_sPrefab = SANITAETER;
		sanitaeter.SetzePlatz(-44, -12);
		
		MitFall("Schuss1", Vorlage("T1_Bauch")).SetzePlatz(-60, 0);
		MitFall("Schuss2", Vorlage("T3_Unterarm")).SetzePlatz(-56, 0);
		MitFall("Koffer1", Vorlage("T1_Huefte")).SetzePlatz(-46, -6);
		MitFall("Koffer2", Vorlage("T1_Oberschenkel")).SetzePlatz(-42, -6);
		MitFall("Granate1", Vorlage("T3_Hand")).SetzePlatz(-75, 20);
		MitFall("Granate2", Vorlage("T3_Hand")).SetzePlatz(-72, 20);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Plan 6.7. Welche Figur was ist, steht nur im Log und in handprobe.md
	protected void BaueHandprobe()
	{
		m_Helfer = Neu("SAN");
		m_Helfer.m_sPrefab = SANITAETER;
		m_Helfer.SetzePlatz(10, -8);
		
		// Vorderste Reihe: Jeder Handgriff weckt
		MitFall("Verband", Vorlage("T1_Oberschenkel")).SetzePlatz(0, 0);
		MitFall("Infusion", Vorlage("T1_Bauch")).SetzePlatz(4, 0);
		MitFall("MedicalKit", Vorlage("T2_BeinArm")).SetzePlatz(8, 0);
		
		EV_Verwundung fall = new EV_Verwundung();
		fall.m_bBewusstlos = true;
		fall.m_fBlut = 0.38;
		fall.m_bZungeVerlegt = true;
		fall.m_bPause = true;
		MitFall("Kopf", fall).SetzePlatz(12, 0);
		
		fall = new EV_Verwundung();
		fall.m_bBewusstlos = true;
		fall.m_fBlut = 0.38;
		fall.m_bErbrochenes = true;
		fall.m_bPause = true;
		MitFall("Erbrochenes", fall).SetzePlatz(16, 0);
		
		// Zweite Reihe: T4 retten, zwei Versuche
		MitFall("Retten1", Vorlage("T4_Mehrfach")).SetzePlatz(4, 12);
		fall = Vorlage("T4_Mehrfach");
		fall.m_fWeckRadiusM = 5; // wie im Einsatz: Die Zeit läuft, sobald jemand näher kommt
		MitFall("Retten2", fall).SetzePlatz(20, 12);
		
		// Dritte Reihe: sichten, durcheinander
		MitFall("Sichten1", Vorlage("T3_Unterarm")).SetzePlatz(0, 24);
		MitFall("Sichten2", Vorlage("T4_Mehrfach")).SetzePlatz(4, 24);
		MitFall("Sichten3", Vorlage("Tot")).SetzePlatz(8, 24);
		MitFall("Sichten4", Vorlage("T1_Huefte")).SetzePlatz(12, 24);
		MitFall("Sichten5", Vorlage("T2_Pneumothorax")).SetzePlatz(16, 24);
		
		// Vierte Reihe: als Game Master heilen
		MitFall("Heilen", Vorlage("T1_Bauch")).SetzePlatz(8, 36);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void NachErzeugen()
	{
		foreach (EV_Messfigur figur : m_aFiguren)
		{
			if (figur.m_Figur)
				figur.m_vStartOrt = figur.m_Figur.GetOrigin();
		}
		
		if (m_Spieler)
			UebernimmSpieler();
		
		BildeGruppe("A3", "A3s");
		BildeGruppe("A3k", "A3ks");
		BildeGruppe("A1");
		BildeGruppe("A2");
		BildeGruppe("HK");
		SchalteKiEin();
		
		EV_Messfigur sanitaeter = FindeFigur("SAN");
		if (sanitaeter && sanitaeter.m_Figur)
			GibMaterial(sanitaeter.m_Figur);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Einzeln erzeugte Figuren haben keine laufende KI. Dann bewiese der Lauf nicht, dass die Mod sie abschaltet
	protected void SchalteKiEin()
	{
		int soll = 0;
		int an = 0;
		foreach (EV_Messfigur figur : m_aFiguren)
		{
			if (!figur.m_Figur || figur == m_Spieler || (!figur.m_Fall && !figur.m_bKiAn))
				continue;
			
			soll++;
			AIControlComponent ki = AIControlComponent.Cast(figur.m_Figur.FindComponent(AIControlComponent));
			if (!ki)
				continue;
			
			if (!ki.IsAIActivated())
				ki.ActivateAI();
			
			if (ki.IsAIActivated())
				an++;
		}
		
		EV_Mess.Schreibe(string.Format("KI_EIN an=%1 von=%2", an, soll));
	}
	
	//------------------------------------------------------------------------------------------------
	protected EV_Messfigur FindeFigur(string name)
	{
		foreach (EV_Messfigur figur : m_aFiguren)
		{
			if (figur.m_sName == name)
				return figur;
		}
		
		return null;
	}
	
	//------------------------------------------------------------------------------------------------
	protected string FindeName(IEntity wer)
	{
		if (!wer)
			return "niemand";
		
		foreach (EV_Messfigur figur : m_aFiguren)
		{
			if (figur.m_Figur == wer)
				return figur.m_sName;
		}
		
		return "unbekannt";
	}
	
	//------------------------------------------------------------------------------------------------
	protected void UebernimmSpieler()
	{
		SCR_PlayerController steuerung = SCR_PlayerController.Cast(GetGame().GetPlayerController());
		if (!steuerung || !m_Spieler.m_Figur)
		{
			EV_Mess.Schreibe("FEHLER kein Spieler, W1, W2 und W4 sagen nichts aus", LogLevel.ERROR);
			return;
		}
		
		m_iSpielerNummer = steuerung.GetPlayerId();
		steuerung.SetPossessedEntity(m_Spieler.m_Figur);
		
		bool gut = GetGame().GetPlayerManager().GetPlayerControlledEntity(m_iSpielerNummer) == m_Spieler.m_Figur;
		EV_Mess.Schreibe(string.Format("SPIELER nummer=%1 uebernommen=%2", m_iSpielerNummer, gut));
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] zweiter leer: Gruppe mit nur einer Figur
	protected void BildeGruppe(string erster, string zweiter = "")
	{
		EV_Messfigur a = FindeFigur(erster);
		EV_Messfigur b = FindeFigur(zweiter);
		if (!a || !a.m_Figur)
			return;
		
		if (!zweiter.IsEmpty() && (!b || !b.m_Figur))
			return;
		
		EntitySpawnParams angaben = new EntitySpawnParams();
		angaben.TransformMode = ETransformMode.WORLD;
		Math3D.MatrixIdentity4(angaben.Transform);
		angaben.Transform[3] = a.m_Figur.GetOrigin();
		
		SCR_AIGroup gruppe = SCR_AIGroup.Cast(GetGame().SpawnEntityPrefab(Resource.Load(GRUPPE), GetGame().GetWorld(), angaben));
		if (!gruppe)
		{
			EV_Mess.Schreibe("FEHLER Gruppe nicht erzeugt: " + erster, LogLevel.ERROR);
			return;
		}
		
		gruppe.InitFactionKey("US");
		bool gut = true;
		if (b)
			gut = gruppe.AddAIEntityToGroup(b.m_Figur);
		
		gut = gruppe.AddAIEntityToGroup(a.m_Figur) && gut;
		EV_Mess.Schreibe(string.Format("GRUPPE %1 mit %2 gut=%3 mitglieder=%4", erster, zweiter, gut, gruppe.GetAgentsCount()));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void GibMaterial(IEntity figur)
	{
		SCR_InventoryStorageManagerComponent inventar = SCR_InventoryStorageManagerComponent.Cast(figur.FindComponent(SCR_InventoryStorageManagerComponent));
		if (!inventar)
			return;
		
		array<ResourceName> sachen = {NADEL, NADEL, NADEL, PFLASTER, PFLASTER, PFLASTER, KOCHSALZ, KOCHSALZ, KOCHSALZ, KOCHSALZ, TOURNIQUET, TOURNIQUET, MORPHIN, MORPHIN};
		for (int i = 0; i < 16; i++)
		{
			sachen.Insert(VERBAND);
		}
		
		int passte = 0;
		foreach (ResourceName sache : sachen)
		{
			if (inventar.TrySpawnPrefabToStorage(sache))
				passte++;
		}
		
		EV_Mess.Schreibe(string.Format("MATERIAL %1 von %2", passte, sachen.Count()));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Bei den übrigen Figuren muss die Mod die KI selbst abschalten
	override protected void SchalteKiAus(EV_Messfigur figur)
	{
		if (!figur.m_Fall && !figur.m_bKiAn)
			super.SchalteKiAus(figur);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nur Aufrufe von Spiel und ACE, nichts von uns
	override protected void SetzeVergleich(EV_Messfigur figur)
	{
		if (figur.m_sName.StartsWith("LK"))
		{
			figur.m_Verwaltung.ForceUnconsciousness();
			return;
		}
		
		switch (figur.m_sName)
		{
			case "KB":
			{
				VerwundeOhneMod(figur, "Abdomen", 0.6);
				figur.m_Verwaltung.GetBloodHitZone().SetHealthScaled(0.75);
				break;
			}
			
			case "KH":
			{
				VerwundeOhneMod(figur, "Hips", 0.3);
				figur.m_Verwaltung.GetBloodHitZone().SetHealthScaled(0.75);
				break;
			}
			
			case "KT":
			{
				figur.m_Verwaltung.Kill(figur.m_Verwaltung.GetInstigator());
				break;
			}
			
			case "A3k":
			{
				figur.m_Verwaltung.GetResilienceHitZone().SetHealthScaled(0);
				figur.m_Verwaltung.UpdateConsciousness();
				VerwundeOhneMod(figur, "LCalf", 0.8);
				break;
			}
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void VerwundeOhneMod(EV_Messfigur figur, string name, float zustand)
	{
		SCR_CharacterHitZone zone = SCR_CharacterHitZone.Cast(figur.m_Verwaltung.GetHitZoneByName(name));
		zone.SetHealthScaled(zustand);
		figur.m_Verwaltung.AddBleedingEffectOnHitZone(zone);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Messe(float jetzt)
	{
		foreach (EV_Messfigur figur : m_aFiguren)
		{
			if (figur.m_bTot && !figur.m_Figur && !figur.m_bVerschwunden)
			{
				figur.m_bVerschwunden = true;
				EV_Mess.Schreibe(string.Format("VERSCHWUNDEN %1 nachBeginn=%2", figur.m_sName, jetzt - m_fBeginn));
			}
			
			FuehreFaelligeAus(figur, jetzt - m_fBeginn, jetzt, true);
		}
		
		super.Messe(jetzt);
		
		if (m_eLauf == EV_ELauf.NACHTRAG && !m_bMessteilGemeldet && jetzt - m_fBeginn >= MESSTEIL_S)
		{
			m_bMessteilGemeldet = true;
			EV_Mess.Schreibe(string.Format("MESSTEIL_FERTIG zeit=%1", jetzt));
			SCR_HintManagerComponent.ShowCustomHint("Die Messung ist fertig. Bist du mit dem Teil von Hand auch fertig, kannst du mit Esc beenden.", "EV Messlauf", 600);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void FolgeZeitplan(EV_Messfigur figur, float seitStart, float jetzt)
	{
		super.FolgeZeitplan(figur, seitStart, jetzt);
		FuehreFaelligeAus(figur, seitStart, jetzt, false);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void FuehreFaelligeAus(EV_Messfigur figur, float zeitS, float jetzt, bool abBeginn)
	{
		if (figur.m_bTot || !figur.m_Figur || !figur.m_Verwaltung)
			return;
		
		// Erst sammeln, dann ausführen: in der Reihenfolge des Plans, jeder genau einmal
		array<ref EV_Befehl> faellige = {};
		foreach (EV_Befehl befehl : figur.m_aBefehle)
		{
			if (befehl.m_bAbBeginn == abBeginn && zeitS >= befehl.m_fNachS)
				faellige.Insert(befehl);
		}
		
		foreach (EV_Befehl befehl2 : faellige)
		{
			figur.m_aBefehle.RemoveItemOrdered(befehl2);
			EV_Mess.Schreibe(string.Format("BEFEHL %1 T=%2 zeit=%3 art=%4 wert=%5 zone=%6", figur.m_sName, zeitS, jetzt, typename.EnumToString(EV_EBefehl, befehl2.m_eArt), befehl2.m_fWert, befehl2.m_sZone));
			FuehreAus(figur, befehl2);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void FuehreAus(EV_Messfigur figur, EV_Befehl befehl)
	{
		switch (befehl.m_eArt)
		{
			case EV_EBefehl.WECKEN: EV_Verwundete.Wecke(figur.m_Figur); break;
			case EV_EBefehl.PAUSIEREN: EV_Verwundete.Pausiere(figur.m_Figur, befehl.m_fWert); break;
			case EV_EBefehl.FAKTOR: EV_Verwundete.SetzeZeitfaktor(figur.m_Figur, befehl.m_fWert); break;
			case EV_EBefehl.HEILEN: figur.m_Verwaltung.FullHeal(); break;
			case EV_EBefehl.GEGENSTAND: Benutze(figur, befehl.m_sText, befehl.m_sZone); break;
			case EV_EBefehl.TREFFER: Treffe(figur, befehl.m_sZone, befehl.m_fWert, befehl.m_sText); break;
			case EV_EBefehl.BRAND: Zuende(figur, befehl.m_sZone, befehl.m_fWert); break;
			case EV_EBefehl.WESTE: figur.m_Verwaltung.ArmorHitEventDamage(EDamageType.KINETIC, befehl.m_fWert, m_Helfer.m_Figur); break;
			case EV_EBefehl.ZONE: EV_Mess.Schreibe(string.Format("ZONE %1 %2=%3", figur.m_sName, befehl.m_sZone, figur.m_Verwaltung.GetHitZoneByName(befehl.m_sZone).GetHealthScaled())); break;
			case EV_EBefehl.BEWUSSTLOS: figur.m_Verwaltung.ForceUnconsciousness(); break;
			case EV_EBefehl.RUECKEN: figur.m_Steuerung.ACE_Medical_Reposition(ACE_Medical_EUnconsciousPose.BACK); break;
			case EV_EBefehl.ATEMWEG_FREI: figur.m_Werte.SetIsAirwayObstructed(false); break;
			
			case EV_EBefehl.AUFWACHEN:
			{
				figur.m_Verwaltung.GetResilienceHitZone().SetHealthScaled(1);
				figur.m_Verwaltung.UpdateConsciousness();
				break;
			}
			
			case EV_EBefehl.CPR: figur.m_Werte.SetIsCPRPerformed(befehl.m_fWert > 0); break;
			case EV_EBefehl.SPERRZEIT: SetzeSperrzeit(figur, befehl.m_fWert); break;
			case EV_EBefehl.SPIELER_HIN: BringeSpieler(figur.m_Figur.GetOrigin() + Vector(befehl.m_fWert, 0, 0)); break;
			case EV_EBefehl.SPIELER_WEG: BringeSpieler(m_Spieler.m_vStartOrt); break;
			case EV_EBefehl.SPIELER_BEWUSSTLOS: SchlageSpielerNieder(); break;
			case EV_EBefehl.HINLEGEN: figur.m_Steuerung.SetStanceChange(ECharacterStanceChange.STANCECHANGE_TOPRONE); break;
			case EV_EBefehl.HALTUNG_ZWANG: figur.m_Steuerung.ForceStance(ECharacterStance.PRONE); break;
			
			case EV_EBefehl.KI_AUS:
			{
				AIControlComponent ki = AIControlComponent.Cast(figur.m_Figur.FindComponent(AIControlComponent));
				if (ki)
					ki.DeactivateAI();
				
				break;
			}
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! Derselbe Aufruf wie am Ende der Animation eines Spielers
	protected void Benutze(EV_Messfigur figur, ResourceName prefab, string zonenname)
	{
		if (!m_Helfer || !m_Helfer.m_Figur)
			return;
		
		EntitySpawnParams angaben = new EntitySpawnParams();
		angaben.TransformMode = ETransformMode.WORLD;
		Math3D.MatrixIdentity4(angaben.Transform);
		angaben.Transform[3] = figur.m_Figur.GetOrigin() + "0 1 0";
		
		IEntity gegenstand = GetGame().SpawnEntityPrefab(Resource.Load(prefab), GetGame().GetWorld(), angaben);
		SCR_CharacterHitZone zone = SCR_CharacterHitZone.Cast(figur.m_Verwaltung.GetHitZoneByName(zonenname));
		SCR_ConsumableItemComponent wirkung;
		if (gegenstand)
			wirkung = SCR_ConsumableItemComponent.Cast(gegenstand.FindComponent(SCR_ConsumableItemComponent));
		
		if (!wirkung || !wirkung.GetConsumableEffect() || !zone)
		{
			EV_Mess.Schreibe("FEHLER Gegenstand ohne Wirkung: " + prefab, LogLevel.ERROR);
			return;
		}
		
		ItemUseParameters nutzung = new ItemUseParameters();
		nutzung.SetEntity(gegenstand);
		nutzung.SetIntParam(figur.m_Verwaltung.FindAssociatedBandagingBodyPart(zone.GetHitZoneGroup()));
		
		float blutungVorher = figur.m_Verwaltung.GetBloodHitZone().GetTotalBleedingAmount();
		float faktorVorher = figur.m_Verwaltung.EV_GetZeitfaktor();
		wirkung.ApplyItemEffect(figur.m_Figur, m_Helfer.m_Figur, nutzung, gegenstand, wirkung.GetConsumableEffect().GetDeleteOnUse());
		
		EV_Mess.Schreibe(string.Format("BEHANDELT %1 blutung=%2 -> %3 f=%4 -> %5 mit=%6", figur.m_sName, blutungVorher, figur.m_Verwaltung.GetBloodHitZone().GetTotalBleedingAmount(),
			faktorVorher, figur.m_Verwaltung.EV_GetZeitfaktor(), prefab));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Treffe(EV_Messfigur figur, string zonenname, float schaden, string artname)
	{
		HitZone zone = figur.m_Verwaltung.GetHitZoneByName(zonenname);
		if (!zone)
		{
			EV_Mess.Schreibe("FEHLER Zone fehlt: " + zonenname, LogLevel.ERROR);
			return;
		}
		
		vector lage[3];
		lage[0] = figur.m_Figur.GetOrigin();
		lage[1] = "0 -1 0";
		lage[2] = "0 1 0";
		
		EDamageType art = EDamageType.KINETIC;
		if (!artname.IsEmpty())
			art = typename.StringToEnum(EDamageType, artname);
		
		float vorher = zone.GetHealthScaled();
		float faktorVorher = figur.m_Verwaltung.EV_GetZeitfaktor();
		SCR_DamageContext treffer = new SCR_DamageContext(art, schaden, lage, figur.m_Figur, zone, Instigator.CreateInstigator(m_Helfer.m_Figur), null, -1, -1);
		figur.m_Verwaltung.HandleDamage(treffer);
		EV_Mess.Schreibe(string.Format("TREFFER %1 zone=%2 zustand=%3 -> %4 f=%5 -> %6 art=%7", figur.m_sName, zonenname, vorher, zone.GetHealthScaled(), faktorVorher, figur.m_Verwaltung.EV_GetZeitfaktor(), typename.EnumToString(EDamageType, art)));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Feuer als anhaltender Schaden
	protected void Zuende(EV_Messfigur figur, string zonenname, float schadenJeS)
	{
		HitZone zone = figur.m_Verwaltung.GetHitZoneByName(zonenname);
		if (!zone)
		{
			EV_Mess.Schreibe("FEHLER Zone fehlt: " + zonenname, LogLevel.ERROR);
			return;
		}
		
		SCR_DotDamageEffect brand = new SCR_DotDamageEffect();
		brand.SetAffectedHitZone(zone);
		brand.SetDamageType(EDamageType.FIRE);
		brand.SetInstigator(Instigator.CreateInstigator(m_Helfer.m_Figur));
		brand.SetDPS(schadenJeS);
		brand.SetMaxDuration(5);
		
		float vorher = figur.m_Verwaltung.EV_GetZeitfaktor();
		figur.m_Verwaltung.AddDamageEffect(brand);
		EV_Mess.Schreibe(string.Format("BRAND %1 f=%2 -> %3 %4=%5", figur.m_sName, vorher, figur.m_Verwaltung.EV_GetZeitfaktor(), zonenname, zone.GetHealthScaled()));
	}
	
	//------------------------------------------------------------------------------------------------
	static void MeldeLage(IEntity wer, notnull SCR_CharacterControllerComponent steuerung, ACE_Medical_EUnconsciousPose lage)
	{
		if (!s_MeldetLage || !Replication.IsServer())
			return;
		
		ACE_Medical_VitalsComponent werte = ACE_Medical_VitalsComponent.Cast(wer.FindComponent(ACE_Medical_VitalsComponent));
		if (werte)
			EV_Mess.Schreibe(string.Format("LAGE %1 lage=%2 leben=%3 zunge=%4 zeit=%5", s_MeldetLage.FindeName(wer), lage, steuerung.GetLifeState(), werte.IsAirwayObstructed(), s_MeldetLage.GetZeit()));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SetzeSperrzeit(EV_Messfigur figur, float restS)
	{
		ACE_Medical_CharacterContext kontext = ACE_Medical_VomitJob.EV_FindeKontext(figur.m_Figur);
		if (!kontext)
		{
			EV_Mess.Schreibe("FEHLER kein Auftrag zum Erbrechen: " + figur.m_sName, LogLevel.ERROR);
			return;
		}
		
		kontext.m_fNextVomitUpdateTime = GetGame().GetWorld().GetWorldTime() + restS * 1000;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BringeSpieler(vector ort)
	{
		bool gut = SCR_Global.TeleportPlayer(m_iSpielerNummer, ort);
		EV_Mess.Schreibe(string.Format("SPIELER_ORT gut=%1 ort=%2 zeit=%3", gut, ort, GetZeit()));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchlageSpielerNieder()
	{
		if (!m_Spieler || !m_Spieler.m_Verwaltung)
			return;
		
		m_Spieler.m_Verwaltung.GetResilienceHitZone().SetHealthScaled(0);
		m_Spieler.m_Verwaltung.UpdateConsciousness();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BeiGeweckt(IEntity verwundeter, IEntity wecker)
	{
		EV_Mess.Schreibe(string.Format("EREIGNIS_GEWECKT %1 durch=%2 zeit=%3", FindeName(verwundeter), FindeName(wecker), GetZeit()));
		
		foreach (EV_Messfigur figur : m_aFiguren)
		{
			if (figur.m_Figur == verwundeter)
				figur.m_fGeweckt = GetZeit();
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BeiGestorben(IEntity verwundeter)
	{
		EV_Mess.Schreibe(string.Format("EREIGNIS_GESTORBEN %1 zeit=%2", FindeName(verwundeter), GetZeit()));
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Schreibe(EV_Messfigur figur, float jetzt)
	{
		super.Schreibe(figur, jetzt);
		
		vector weg = figur.m_Figur.GetOrigin() - figur.m_vStartOrt;
		weg[1] = 0;
		figur.m_fWegMaxM = Math.Max(figur.m_fWegMaxM, weg.Length());
		
		if (figur.m_bZusatz)
			SchreibeZusatz(figur, "X", jetzt);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchreibeZusatz(EV_Messfigur figur, string art, float jetzt)
	{
		float seitStart = -1;
		if (figur.m_fStart >= 0)
			seitStart = jetzt - figur.m_fStart;
		
		AIControlComponent ki = AIControlComponent.Cast(figur.m_Figur.FindComponent(AIControlComponent));
		bool kiAn = ki && ki.IsAIActivated();
		
		string werte = string.Format("haltung=%1 ki=%2 leben=%3 wegMax=%4 ort=%5", figur.m_Steuerung.GetStance(), kiAn,
			figur.m_Steuerung.GetLifeState(), figur.m_fWegMaxM.ToString(-1, 2), figur.m_Figur.GetOrigin());
		
		werte += string.Format(" eintrag=%1 gabe=%2 kleidung=%3 sperrzeit=%4 schmerz=%5 gelindert=%6 lage=%7", figur.m_Verwaltung.EV_IstVerwundeter(), GetAlterDerGabe(figur), GetBlutAufKleidung(figur), GetSperrzeit(figur).ToString(-1, 1),
			figur.m_Verwaltung.ACE_Medical_GetPainIntensity().ToString(-1, 3), figur.m_Verwaltung.ACE_Medical_GetPainSuppression().ToString(-1, 3), figur.m_Steuerung.ACE_Medical_GetUnconsciousPose());
		if (figur.IstNeu(art, werte, jetzt))
			EV_Mess.Schreibe(string.Format("%1 %2 T=%3 %4", art, figur.m_sName, seitStart.ToString(-1, 2), werte));
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Alter der ersten Gabe in s, -1 ohne Medikament
	protected float GetAlterDerGabe(EV_Messfigur figur)
	{
		ACE_Medical_MedicationComponent medikamente = ACE_Medical_MedicationComponent.Cast(figur.m_Figur.FindComponent(ACE_Medical_MedicationComponent));
		if (!medikamente)
			return -1;
		
		array<ACE_Medical_EDrugType> arten;
		array<ref array<ref ACE_Medical_Dose>> gaben;
		medikamente.GetMedications(arten, gaben);
		
		foreach (array<ref ACE_Medical_Dose> gabenJeArt : gaben)
		{
			if (!gabenJeArt.IsEmpty())
				return gabenJeArt[0].GetElapsedTime();
		}
		
		return -1;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Blut auf der Kleidung über dem Oberschenkel, 0 bis 255 je Stück, -1 ohne Kleidung
	protected int GetBlutAufKleidung(EV_Messfigur figur)
	{
		EquipedLoadoutStorageComponent kleidung = EquipedLoadoutStorageComponent.Cast(figur.m_Figur.FindComponent(EquipedLoadoutStorageComponent));
		SCR_CharacterHitZone zone = SCR_CharacterHitZone.Cast(figur.m_Verwaltung.GetHitZoneByName("LThigh"));
		if (!kleidung || !zone)
			return -1;
		
		int summe = 0;
		array<ref LoadoutAreaType> bereiche = zone.GetBleedingAreas();
		foreach (LoadoutAreaType bereich : bereiche)
		{
			IEntity stueck = kleidung.GetClothFromArea(bereich.Type());
			if (!stueck)
				continue;
			
			ParametricMaterialInstanceComponent stoff = ParametricMaterialInstanceComponent.Cast(stueck.FindComponent(ParametricMaterialInstanceComponent));
			if (stoff)
				summe += stoff.GetUserParam2();
		}
		
		return summe;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Rest in s, negativ ohne Sperre, -1 ohne Auftrag
	protected float GetSperrzeit(EV_Messfigur figur)
	{
		ACE_Medical_CharacterContext kontext = ACE_Medical_VomitJob.EV_FindeKontext(figur.m_Figur);
		if (!kontext)
			return -1;
		
		return (kontext.m_fNextVomitUpdateTime - GetGame().GetWorld().GetWorldTime()) / 1000;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Eine Zeile je Figur: Haltung, KI und Weg am Ende
	override protected void Abschluss()
	{
		foreach (EV_Messfigur figur : m_aFiguren)
		{
			if (figur.m_Figur && figur.m_Steuerung && figur.m_Verwaltung)
				SchreibeZusatz(figur, "SCHLUSS", GetZeit());
			else
				EV_Mess.Schreibe("SCHLUSS " + figur.m_sName + " verschwunden");
		}
	}
}
