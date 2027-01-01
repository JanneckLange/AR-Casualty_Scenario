//------------------------------------------------------------------------------------------------
//! Nur zum Messen: ruft die Suche und den Verlauf des Systems oft hintereinander auf
modded class EV_VerwundeteSystem
{
	//------------------------------------------------------------------------------------------------
	//! Die Abstandssuche eines Takts über alle Pausierten, als wären so viele Spieler da. Alle stehen weit weg, das ist der teuerste Fall
	//! \return Millisekunden für alle Wiederholungen
	int EV_MissSuche(int spieler, int wiederholungen)
	{
		array<vector> orte = {};
		for (int s = 0; s < spieler; s++)
		{
			orte.Insert(Vector(5000 + s, 0, 5000));
		}
		
		int vorher = System.GetTickCount();
		for (int i = 0; i < wiederholungen; i++)
		{
			foreach (SCR_CharacterDamageManagerComponent verwaltung : m_aPausierte)
			{
				FindeNahen(verwaltung, orte);
			}
		}
		
		return System.GetTickCount() - vorher;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ein ganzer Takt, so wie er läuft. Die verstrichene Zeit ist 0, damit der Verlauf keine Einträge bekommt
	int EV_MissTakt(int wiederholungen)
	{
		int vorher = System.GetTickCount();
		for (int i = 0; i < wiederholungen; i++)
		{
			NimmVerlaufAuf(0);
			if (!m_aPausierte.IsEmpty())
				WeckeNahe();
		}
		
		return System.GetTickCount() - vorher;
	}
	
	//------------------------------------------------------------------------------------------------
	int EV_ZaehlePausierte()
	{
		return m_aPausierte.Count();
	}
	
	//------------------------------------------------------------------------------------------------
	int EV_ZaehleAufgezeichnete()
	{
		return m_aAufgezeichnete.Count();
	}
}

//------------------------------------------------------------------------------------------------
class EV_Abschnitt
{
	string m_sZustand; //!< GESUND, PAUSE, WACH oder K
	int m_iAnzahl;
	int m_iRunde;
	
	//------------------------------------------------------------------------------------------------
	void EV_Abschnitt(string zustand, int anzahl, int runde)
	{
		m_sZustand = zustand;
		m_iAnzahl = anzahl;
		m_iRunde = runde;
	}
}

//------------------------------------------------------------------------------------------------
//! plan.md, 6.5, L1 bis L4 und L6. Dieselben Figuren wechseln durch vier Zustände, kurz und oft statt lang und selten: So fällt auf, wenn der Rechner zwischendurch langsamer wird.
//! K hat dieselben Wunden, liegt und hat keine KI, genau wie WACH, nur ohne die Mod. Server und Client schreiben je Sekunde ihre Bildzeiten, gerechnet wird danach
class EV_LaufLeistung : EV_Lauf
{
	protected static const string WUNDEN = "T3_Unterarm"; //!< hält knapp zehn Minuten
	protected static const int RUNDEN = 4;
	protected static const int JE_REIHE = 15;
	protected static const float ABSTAND_M = 2;
	protected static const float ERHOLEN_S = 2;          //!< nach dem Heilen schaltet das Spiel die KI ein, erst danach kann K sie verlieren
	
	protected ref array<ref EV_Abschnitt> m_aAbschnitte = {};
	protected ref array<SCR_CharacterDamageManagerComponent> m_aFiguren = {};
	protected float m_fMessenS = 20;
	protected int m_iNummer = 0;
	
	//------------------------------------------------------------------------------------------------
	override float GetHoechstensS()
	{
		return 1800;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected bool StelleAuf()
	{
		int runden = RUNDEN;
		array<int> anzahlen = {25, 75};
		if (m_sVariante == "kurz")
		{
			runden = 1;
			m_fMessenS = 3;
		}
		
		foreach (int anzahl : anzahlen)
		{
			for (int runde = 1; runde <= runden; runde++)
			{
				m_aAbschnitte.Insert(new EV_Abschnitt("GESUND", anzahl, runde));
				int rest = runde % 2;
				if (rest == 0)
					m_aAbschnitte.Insert(new EV_Abschnitt("K", anzahl, runde));
				
				m_aAbschnitte.Insert(new EV_Abschnitt("PAUSE", anzahl, runde));
				m_aAbschnitte.Insert(new EV_Abschnitt("WACH", anzahl, runde));
				if (rest == 1)
					m_aAbschnitte.Insert(new EV_Abschnitt("K", anzahl, runde));
			}
			
			m_aAbschnitte.Insert(new EV_Abschnitt("GESUND", anzahl, runden + 1));
		}
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Ablauf()
	{
		if (m_Rahmen.ZaehleSpieler() < m_Rahmen.GetClients())
			return;
		
		Merke("client");
		if (!Seit("client", 10))
			return;
		
		if (m_iNummer < m_aAbschnitte.Count())
		{
			Miss(m_aAbschnitte[m_iNummer]);
			return;
		}
		
		if (Einmal("kosten.pause"))
		{
			Wechsle("PAUSE");
			return;
		}
		
		// Erst wenn alle stillstehen, suchen alle nach Spielern
		if (Seit("kosten.pause", 10) && Einmal("kosten.wach"))
		{
			SchreibeKosten("pause");
			Wechsle("WACH");
			return;
		}
		
		if (!Seit("kosten.wach", 5))
			return;
		
		SchreibeKosten("wach");
		m_bFertig = true;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Miss(notnull EV_Abschnitt abschnitt)
	{
		if (m_aFiguren.Count() < abschnitt.m_iAnzahl)
		{
			StelleEineHin();
			return;
		}
		
		string marke = "a" + m_iNummer.ToString();
		if (Einmal(marke + ".wechsel"))
			Wechsle(abschnitt.m_sZustand);
		
		if (abschnitt.m_sZustand == "K" && Seit(marke + ".wechsel", ERHOLEN_S) && Einmal(marke + ".wunden"))
			VerwundeAlleOhneMod();
		
		if (Seit(marke + ".wechsel", GetEinschwingenS(abschnitt.m_sZustand)) && Einmal(marke + ".beginn"))
		{
			PruefeZustand(abschnitt);
			EV_Mess.Schreibe(string.Format("ABSCHNITT zustand=%1 anzahl=%2 runde=%3", abschnitt.m_sZustand, abschnitt.m_iAnzahl, abschnitt.m_iRunde));
			return;
		}
		
		if (!Seit(marke + ".beginn", m_fMessenS))
			return;
		
		EV_Mess.Schreibe("ABSCHNITT_ENDE");
		m_iNummer++;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Vor den Augen des Spielers, der bei 105 75 steht und nach Norden schaut. Die vordersten liegen 10 m vor ihm, also außer Weckweite.
	//! In einer Gruppe und mit laufender KI, so wie jede Figur des Game Masters
	protected void StelleEineHin()
	{
		int nummer = m_aFiguren.Count();
		int spalte = nummer % JE_REIHE;
		int reihe = nummer / JE_REIHE;
		vector ort = Vector(105 + (spalte - 7) * ABSTAND_M, 0, 85 + reihe * ABSTAND_M * 1.5);
		ort[1] = m_Rahmen.GetWorld().GetSurfaceY(ort[0], ort[2]);
		SCR_ChimeraCharacter figur = SCR_ChimeraCharacter.Cast(EV_Erzeugung.Erzeuge(SCHUETZE, ort, 0));
		if (figur)
		{
			m_aFiguren.Insert(SCR_CharacterDamageManagerComponent.Cast(figur.GetDamageManager()));
			return;
		}
		
		m_Rahmen.BrichAb("eine Figur ist nicht entstanden");
		m_bFertig = true;
	}
	
	//------------------------------------------------------------------------------------------------
	protected float GetEinschwingenS(string zustand)
	{
		switch (zustand)
		{
			case "PAUSE": return 10;
			case "WACH": return 4;
		}
		
		return 8;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Wechsle(string zustand)
	{
		foreach (SCR_CharacterDamageManagerComponent figur : m_aFiguren)
		{
			if (!figur)
				continue;
			
			if (zustand == "PAUSE")
				EV_Verwundete.Setze(figur.GetOwner(), Fall(WUNDEN));
			else if (zustand == "WACH")
				EV_Verwundete.Wecke(figur.GetOwner());
			else
				Heile(figur);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Heile(notnull SCR_CharacterDamageManagerComponent figur)
	{
		figur.FullHeal(false);
		AIControlComponent ki = AIControlComponent.Cast(figur.GetOwner().FindComponent(AIControlComponent));
		if (ki && !ki.IsAIActivated())
			ki.ActivateAI();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void VerwundeAlleOhneMod()
	{
		foreach (SCR_CharacterDamageManagerComponent figur : m_aFiguren)
		{
			if (!VerwundeOhneMod(figur, WUNDEN))
				EV_Mess.Schreibe("FEHLER K ließ sich nicht verwunden", LogLevel.ERROR);
			
			AIControlComponent ki = AIControlComponent.Cast(figur.GetOwner().FindComponent(AIControlComponent));
			if (ki)
				ki.DeactivateAI();
			
			ChimeraCharacter.Cast(figur.GetOwner()).GetCharacterController().SetStanceChange(ECharacterStanceChange.STANCECHANGE_TOPRONE);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ohne diese Zahlen wüsste niemand, ob wirklich gemessen wurde, was draufsteht
	protected void PruefeZustand(notnull EV_Abschnitt abschnitt)
	{
		int pausiert = 0;
		int eintraege = 0;
		int kiAn = 0;
		int liegend = 0;
		int blutend = 0;
		foreach (SCR_CharacterDamageManagerComponent figur : m_aFiguren)
		{
			if (!figur)
				continue;
			
			if (figur.EV_IstEingefroren())
				pausiert++;
			
			if (figur.EV_IstVerwundeter())
				eintraege++;
			
			if (IstKiAn(figur))
				kiAn++;
			
			if (GetHaltung(figur) == ECharacterStance.PRONE)
				liegend++;
			
			if (figur.IsBleeding())
				blutend++;
		}
		
		int n = m_aFiguren.Count();
		bool mitMod = abschnitt.m_sZustand == "PAUSE" || abschnitt.m_sZustand == "WACH";
		bool verletzt = abschnitt.m_sZustand != "GESUND";
		bool gut = pausiert == WennDann(abschnitt.m_sZustand == "PAUSE", n) && eintraege == WennDann(mitMod, n) && kiAn == WennDann(!verletzt, n);
		gut = gut && (!verletzt || liegend == n) && blutend == WennDann(verletzt, n);
		EV_Mess.Schreibe(string.Format("PRUEF fall=L was=aufbau_%1_%2_%3 ist=%4/%5/%6/%7/%8 soll=- gut=%9", abschnitt.m_sZustand, n, abschnitt.m_iRunde, pausiert, eintraege, kiAn, liegend, blutend, gut));
	}
	
	//------------------------------------------------------------------------------------------------
	protected static int WennDann(bool bedingung, int zahl)
	{
		if (bedingung)
			return zahl;
		
		return 0;
	}
	
	//------------------------------------------------------------------------------------------------
	//! L4. Die leere Schleife läuft zum Vergleich mit
	protected void SchreibeKosten(string zustand)
	{
		EV_VerwundeteSystem system = EV_VerwundeteSystem.GetInstance();
		SCR_CharacterDamageManagerComponent figur = m_aFiguren[0];
		float summe = 0;
		int vorher = System.GetTickCount();
		for (int i = 0; i < 100000; i++)
		{
			summe += 1;
		}
		
		int leerMs = System.GetTickCount() - vorher;
		vorher = System.GetTickCount();
		for (int k = 0; k < 100000; k++)
		{
			summe += figur.EV_GetZeitfaktor();
		}
		
		int abfrageMs = System.GetTickCount() - vorher;
		EV_Mess.Schreibe(string.Format("KOSTEN zustand=%1 pausierte=%2 aufgezeichnete=%3 leer_100000_ms=%4 abfrage_100000_ms=%5 suche_1_spieler_200_ms=%6 suche_60_spieler_200_ms=%7 takt_200_ms=%8",
			zustand, system.EV_ZaehlePausierte(), system.EV_ZaehleAufgezeichnete(), leerMs, abfrageMs, system.EV_MissSuche(1, 200), system.EV_MissSuche(60, 200), system.EV_MissTakt(200)));
	}
}

//------------------------------------------------------------------------------------------------
//! Zivilist und Gruppe nur mit Aufrufen des Spiels, so wie der Game Master sie hinstellt. Ohne Fall
class EV_SpielErzeugung
{
	static const ResourceName ZIVILIST = "{22E43956740A6794}Prefabs/Characters/Factions/CIV/GenericCivilians/Character_CIV_Randomized.et";
	static const ResourceName GRUPPE = "{000CD338713F2B5A}Prefabs/AI/Groups/Group_Base.et";
	
	//------------------------------------------------------------------------------------------------
	static bool Erzeuge(vector ort)
	{
		EntitySpawnParams angaben = new EntitySpawnParams();
		angaben.TransformMode = ETransformMode.WORLD;
		Math3D.MatrixIdentity4(angaben.Transform);
		angaben.Transform[3] = ort;
		
		IEntity figur = GetGame().SpawnEntityPrefabEx(ZIVILIST, true, GetGame().GetWorld(), angaben);
		SCR_AIGroup gruppe = SCR_AIGroup.Cast(GetGame().SpawnEntityPrefab(Resource.Load(GRUPPE), GetGame().GetWorld(), angaben));
		return figur && gruppe && gruppe.AddAIEntityToGroup(figur);
	}
}

//------------------------------------------------------------------------------------------------
//! plan.md, L5: Wie lange ruckelt es bei der ersten, zweiten und dritten Figur? Je Start eine Art: --fall=mod, halten oder spiel
class EV_LaufErste : EV_Lauf
{
	protected static const int FIGUREN = 3;
	protected static const float ABSTAND_S = 5;
	
	protected ref array<ref Resource> m_aGehalten = {};
	protected int m_iNummer = 0;
	
	//------------------------------------------------------------------------------------------------
	override protected bool StelleAuf()
	{
		if (m_sVariante != "mod" && m_sVariante != "halten" && m_sVariante != "spiel")
			return false;
		
		if (m_sVariante == "halten")
		{
			m_aGehalten.Insert(Resource.Load(EV_SpielErzeugung.ZIVILIST));
			m_aGehalten.Insert(Resource.Load(EV_SpielErzeugung.GRUPPE));
		}
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Ablauf()
	{
		if (m_Rahmen.ZaehleSpieler() < m_Rahmen.GetClients())
			return;
		
		Merke("client");
		if (!Seit("client", 15 + m_iNummer * ABSTAND_S))
			return;
		
		if (m_iNummer == FIGUREN)
		{
			m_bFertig = true;
			return;
		}
		
		m_iNummer++;
		vector ort = Vector(100 + m_iNummer * 3, 0, 85);
		ort[1] = m_Rahmen.GetWorld().GetSurfaceY(ort[0], ort[2]);
		EV_Mess.Schreibe(string.Format("FIGUR nr=%1 art=%2", m_iNummer, m_sVariante));
		bool da;
		if (m_sVariante == "spiel")
			da = EV_SpielErzeugung.Erzeuge(ort);
		else
			da = EV_Verwundete.Spawne("", ort, Fall("T1_Oberschenkel")) != null;
		
		if (!da)
			EV_Mess.Schreibe("FEHLER die Figur ist nicht entstanden", LogLevel.ERROR);
	}
}

//------------------------------------------------------------------------------------------------
//! plan.md, L8: hundert Verwundete vor den Augen des Clients. --fall=mod, zum Vergleich --fall=spiel: ebenso viele Zivilisten ohne die Mod
class EV_LaufLage : EV_Lauf
{
	protected static const int ANZAHL = 100;
	protected static const float NACHLAUF_S = 15;
	
	protected ref EV_Massenlage m_Lage;
	protected int m_iNummer = 0;
	
	//------------------------------------------------------------------------------------------------
	override protected bool StelleAuf()
	{
		return m_sVariante == "mod" || m_sVariante == "spiel";
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Ablauf()
	{
		if (m_Rahmen.ZaehleSpieler() < m_Rahmen.GetClients())
			return;
		
		Merke("client");
		if (!Seit("client", 15))
			return;
		
		if (Einmal("los"))
		{
			EV_Mess.Schreibe("LAGE_BEGINNT art=" + m_sVariante);
			if (m_sVariante == "mod")
				m_Lage = EV_Verwundete.SpawneMassenlage("105 1 112", 24, ANZAHL);
		}
		
		if (m_sVariante == "spiel")
			ErzeugeNaechsten();
		else if (m_Lage.IstVollstaendig())
			Merke("voll");
		
		if (!Seit("voll", NACHLAUF_S))
			return;
		
		Pruefe("L8", "dauer_s", Zwischen("los", "voll"), 101.5, 3.5);
		if (m_Lage)
		{
			array<IEntity> figuren = {};
			m_Lage.GetFiguren(figuren);
			Pruefe("L8", "anzahl", figuren.Count(), ANZAHL, 0);
			PruefeKlassen("L8", figuren, "16/24/40/8/12");
		}
		
		m_bFertig = true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Eine je Sekunde im selben Gebiet, wie die Massenlage
	protected void ErzeugeNaechsten()
	{
		if (m_iNummer >= ANZAHL || !Seit("los", m_iNummer))
			return;
		
		int spalte = m_iNummer % 10;
		int reihe = m_iNummer / 10;
		m_iNummer++;
		vector ort = Vector(85 + spalte * 4.4, 0, 90 + reihe * 4.4);
		ort[1] = m_Rahmen.GetWorld().GetSurfaceY(ort[0], ort[2]);
		if (!EV_SpielErzeugung.Erzeuge(ort))
			EV_Mess.Schreibe("FEHLER die Figur ist nicht entstanden", LogLevel.ERROR);
		
		if (m_iNummer == ANZAHL)
			Merke("voll");
	}
}

//------------------------------------------------------------------------------------------------
//! plan.md, L9: eine Figur und eine Massenlage bleiben lange pausiert. Den Speicher schreibt -logStats alle 10 s. --fall= Minuten, sonst 30
class EV_LaufDauer : EV_Lauf
{
	protected float m_fDauerS = 1800;
	protected ref EV_Massenlage m_Lage;
	
	//------------------------------------------------------------------------------------------------
	override float GetHoechstensS()
	{
		return m_fDauerS + 60;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected bool StelleAuf()
	{
		if (!m_sVariante.IsEmpty())
			m_fDauerS = m_sVariante.ToFloat() * 60;
		
		m_Lage = EV_Verwundete.SpawneMassenlage("105 1 140", 15, 25);
		return Verwunde("L9", 95, 100, Fall("T1_Oberschenkel", 60)) && m_Lage != null;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Ablauf()
	{
		if (m_fJetztS >= 100 && Einmal("anfang"))
			SchreibeZustand("anfang", "L9", Hole("L9"));
		
		if (m_fJetztS < m_fDauerS)
			return;
		
		if (!Hole("L9") || !m_Lage)
		{
			m_bFertig = true;
			m_Rahmen.BrichAb("L9 oder die Lage ist verschwunden");
			return;
		}
		
		SchreibeZustand("ende", "L9", Hole("L9"));
		Pruefe("L9", "blut", Hole("L9").EV_GetBlut(), 0.75, 0.001);
		PruefeWahr("L9", "pausiert", Hole("L9").EV_IstEingefroren());
		array<IEntity> figuren = {};
		m_Lage.GetFiguren(figuren);
		int pausiert = 0;
		foreach (IEntity figur : figuren)
		{
			if (EV_Verwundete.IstPausiert(figur))
				pausiert++;
		}
		
		// Drei der 25 sind Tote, die pausieren nicht
		Pruefe("L9", "lage_pausiert", pausiert, 22, 0);
		m_bFertig = true;
	}
}
