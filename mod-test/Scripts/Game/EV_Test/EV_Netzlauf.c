[EntityEditorProps(category: "EV/Test", description: "Läufe aus Schritt 5: Server und Client schreiben, was sie von denselben Figuren sehen. Start mit ev netz")]
class EV_NetzlaufClass : GenericEntityClass
{
}

//------------------------------------------------------------------------------------------------
class EV_Netzfigur
{
	string m_sName;
	SCR_CharacterDamageManagerComponent m_Verwaltung;
	bool m_bTot = false; //!< schon gemeldet
	
	//------------------------------------------------------------------------------------------------
	void EV_Netzfigur(string name, SCR_CharacterDamageManagerComponent verwaltung)
	{
		m_sName = name;
		m_Verwaltung = verwaltung;
	}
}

//------------------------------------------------------------------------------------------------
//! Steht in der Netzwelt und läuft auf jedem Rechner für sich. Getaktet wird mit der echten Uhr: Ob die Weltzeit
//! auf einem Server ohne Spieler läuft, soll die Probe erst zeigen.
//! Zeilen: NETZ je Figur, NETZ_BEREIT, NETZ_ENDE und FEHLER liest werkzeug/netz.mjs
class EV_Netzlauf : GenericEntity
{
	protected static const ResourceName FIGUR = "{26A9756790131354}Prefabs/Characters/Factions/BLUFOR/US_Army/Character_US_Rifleman.et";
	protected static const string VORLAGE = "T1_Oberschenkel";
	protected static const string SPIELSTAND = "EV Probe";
	protected static const vector MITTE = "105 1 100";
	protected static const float UMKREIS_M = 100;
	protected static const float HERAN_M = 4.5;
	protected static const int FIGUREN = 3;
	protected static const int TAKT_SERVER_MS = 1000;
	protected static const int TAKT_CLIENT_MS = 250; //!< feiner, damit ein Wechsel höchstens so lange unbemerkt bleibt
	protected static const int VORLAUF_MS = 5000;
	protected static const int UHR_MS = 10000;
	protected static const int RUHE_MS = 10000;      //!< so lange sehen beide Seiten die Pause, bevor der Spieler herankommt
	protected static const int WECKEN_MS = 20000;    //!< kommt das Wecken bis dahin nicht, endet der Lauf mit dem gemessenen Abstand
	protected static const int NACHLAUF_MS = 20000;
	protected static const int GELADEN_MS = 40000;   //!< so lange sehen beide Seiten die geladenen Figuren
	protected static const int HOECHSTENS_MS = 420000;
	protected static const int WIEDERHOLE_MS = 1000; //!< so oft schreibt der Client eine Figur, an der sich nichts ändert
	
	protected ref array<ref EV_Netzfigur> m_aFiguren = {};
	protected ref array<ref EV_Lauf> m_aLaeufe = {}; //!< leer bei der Probe, sie steht hier im Rahmen
	protected ref EV_Bildzaehler m_Bilder;            //!< nur wenn Bildzeiten gemessen werden. Dann gibt es keine NETZ-Zeilen, sie würden mitgemessen
	protected ref EV_Handtester m_Handtester;         //!< nur auf dem Client im Lauf "griff"
	protected ref EV_Aufsteher m_Aufsteher;           //!< beim Client oder Gastgeber im Lauf "koerper"
	protected ref EV_Handschilder m_Schilder;         //!< nur auf dem Client und nur in Läufen, die der Nutzer spielt
	protected ref map<string, string> m_mZuletzt = new map<string, string>(); //!< was der Client je Figur zuletzt schrieb
	protected ref map<string, int> m_mZuletztMs = new map<string, int>();
	protected int m_iLaufMs = 0;
	protected ref SaveGameOperationCallback m_Antwort;
	protected string m_sLauf;
	protected bool m_bBegonnen = false;
	protected bool m_bFertig = false;
	protected bool m_bGeladen = false;   //!< aus einem Spielstand gestartet (ev netz start probe --laden)
	protected bool m_bSpeichert = false;
	protected ref array<IEntity> m_aFremde = {}; //!< nach dem Laden gefunden, aber nicht von uns
	protected int m_iClients = 1;        //!< auf so viele Spieler mit Figur wird gewartet
	protected bool m_bGastgeberSpielt = false; //!< ohne Clients ist der Gastgeber selbst der Spieler
	protected int m_iBeginnMs = 0;
	protected int m_iTaktMs = 0;
	protected int m_iUhrMs = 0;
	protected int m_iSpielerMs = 0;      //!< seit wann alle erwarteten Spieler eine Figur haben, 0 = noch nicht
	protected int m_iRuheMs = 0;         //!< seit wann Spieler und Pause beide da sind, 0 = noch nicht
	protected int m_iHeranMs = 0;
	protected int m_iGewecktMs = 0;
	protected vector m_aKamera[4];
	protected int m_iFiguren = 0;
	protected int m_iImBlick = 0;
	
	//------------------------------------------------------------------------------------------------
	void EV_Netzlauf(IEntitySource src, IEntity parent)
	{
		SetEventMask(EntityEvent.FRAME);
		SetFlags(EntityFlags.ACTIVE, true);
	}
	
	//------------------------------------------------------------------------------------------------
	void ~EV_Netzlauf()
	{
		if (!m_bBegonnen || !EV_VerwundeteSystem.GetInstance())
			return;
		
		if (EV_Verwundete.GetOnGeweckt())
			EV_Verwundete.GetOnGeweckt().Remove(BeiGeweckt);
		
		if (EV_Verwundete.GetOnGestorben())
			EV_Verwundete.GetOnGestorben().Remove(BeiGestorben);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void EOnFrame(IEntity owner, float timeSlice)
	{
		if (m_bFertig || !GetGame().InPlayMode())
			return;
		
		int jetztMs = System.GetTickCount();
		if (m_iBeginnMs == 0)
		{
			m_iBeginnMs = jetztMs;
			LiesStart();
		}
		
		if (m_Bilder)
			m_Bilder.Zaehle(jetztMs, timeSlice);
		
		if (!m_aLaeufe.IsEmpty() && jetztMs - m_iLaufMs >= TAKT_CLIENT_MS)
		{
			m_iLaufMs = jetztMs;
			TakteLaeufe(jetztMs);
			if (m_bFertig)
				return;
		}
		
		int taktMs = TAKT_CLIENT_MS;
		if (Replication.IsServer())
			taktMs = TAKT_SERVER_MS;
		
		if (jetztMs - m_iTaktMs < taktMs)
			return;
		
		m_iTaktMs = jetztMs;
		if (m_Aufsteher)
			m_Aufsteher.Takte();
		
		if (Replication.IsServer())
			TaktServer(jetztMs);
		else
			TaktClient();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Auf jedem Rechner: welcher Lauf, wie viele Clients
	protected void LiesStart()
	{
		if (!System.GetCLIParam("evLauf", m_sLauf) || m_sLauf.IsEmpty())
			m_sLauf = "probe";
		
		string clients;
		if (System.GetCLIParam("evClients", clients))
		{
			m_bGastgeberSpielt = clients == "0";
			m_iClients = Math.Max(1, clients.ToInt());
		}
		
		// Ein reiner Server ohne Clients wartet auf niemanden
		if (m_bGastgeberSpielt && RplSession.Mode() == RplMode.Dedicated)
			m_iClients = 0;
		
		string rolle = "client";
		if (Replication.IsServer())
			rolle = "server";
		
		if (m_sLauf == "leistung" || m_sLauf == "erste" || m_sLauf == "lage" || m_sLauf == "meister")
			m_Bilder = new EV_Bildzaehler(rolle);
		
		if (!Replication.IsServer() && (m_sLauf == "hand" || m_sLauf == "meister"))
			m_Schilder = new EV_Handschilder(m_sLauf);
		
		if (!Replication.IsServer() && m_sLauf == "griff")
			m_Handtester = new EV_Handtester(m_sLauf);
		
		if (!System.IsConsoleApp() && m_sLauf == "koerper")
			m_Aufsteher = new EV_Aufsteher();
		
		// Sonst misst der Client den Takt des Bildschirms
		if (m_Bilder && !Replication.IsServer())
			LoeseVomBildschirmtakt();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Gilt nur für diesen Start im eigenen Testprofil, gespeichert wird nichts
	protected void LoeseVomBildschirmtakt()
	{
		UserSettings einstellungen = GetGame().GetEngineUserSettings();
		UserSettings bild;
		if (einstellungen)
			bild = einstellungen.GetModule("VideoUserSettings");
		
		if (!bild)
			return;
		
		bool warAn;
		bild.Get("Vsync", warAn);
		bild.Set("Vsync", false);
		GetGame().UserSettingsChanged();
		EV_Mess.Schreibe("BILDSCHIRMTAKT war_an=" + warAn.ToString());
	}
	
	//------------------------------------------------------------------------------------------------
	protected void TakteLaeufe(int jetztMs)
	{
		foreach (EV_Netzfigur figur : m_aFiguren)
		{
			if (!figur.m_bTot && figur.m_Verwaltung && figur.m_Verwaltung.GetState() == EDamageState.DESTROYED)
			{
				figur.m_bTot = true;
				EV_Mess.Schreibe("NETZ_TOT figur=" + figur.m_sName);
				Melde(figur.m_sName + ".tot");
			}
		}
		
		bool fertig = true;
		foreach (EV_Lauf lauf : m_aLaeufe)
		{
			lauf.Takte(jetztMs);
			fertig = fertig && lauf.IstFertig();
		}
		
		if (fertig && !m_bSpeichert && !m_bFertig)
			Beende();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Melde(string marke)
	{
		foreach (EV_Lauf lauf : m_aLaeufe)
		{
			lauf.Merke(marke);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected bool BeginneLaeufe()
	{
		EV_Lauf.Erzeuge(m_sLauf, m_aLaeufe);
		if (m_aLaeufe.IsEmpty())
		{
			BrichAb("diesen Lauf gibt es nicht: " + m_sLauf);
			return false;
		}
		
		string variante;
		System.GetCLIParam("evFall", variante);
		foreach (EV_Lauf lauf : m_aLaeufe)
		{
			if (!lauf.Beginne(this, variante))
			{
				BrichAb(string.Format("der Aufbau ist misslungen: %1 %2", lauf.Type().ToString(), variante));
				return false;
			}
		}
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	protected int GetHoechstensMs()
	{
		int hoechstens = HOECHSTENS_MS;
		foreach (EV_Lauf lauf : m_aLaeufe)
		{
			hoechstens = Math.Max(hoechstens, lauf.GetHoechstensS() * 1000);
		}
		
		return hoechstens;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Darauf wartet werkzeug/netz.mjs mit dem Start der Clients
	void RufeClient()
	{
		EV_Mess.Schreibe("NETZ_KOMM");
	}
	
	//------------------------------------------------------------------------------------------------
	bool IstGeladen()
	{
		return m_bGeladen;
	}
	
	//------------------------------------------------------------------------------------------------
	int GetClients()
	{
		return m_iClients;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void TaktServer(int jetztMs)
	{
		if (jetztMs - m_iUhrMs >= UHR_MS)
		{
			m_iUhrMs = jetztMs;
			EV_Mess.Schreibe(string.Format("NETZ_UHR welt=%1 echt=%2 spieler=%3", GetWorld().GetWorldTime() / 1000, (jetztMs - m_iBeginnMs) / 1000, GetGame().GetPlayerManager().GetPlayerCount()));
		}
		
		if (!m_bBegonnen)
		{
			if (jetztMs - m_iBeginnMs >= VORLAUF_MS)
				Beginne();
			
			return;
		}
		
		if (m_bGeladen && m_aLaeufe.IsEmpty())
			SucheGeladene();
		
		foreach (EV_Netzfigur figur : m_aFiguren)
		{
			if (!m_Bilder)
				SchreibeFigur("server", figur.m_sName, figur.m_Verwaltung);
		}
		
		if (jetztMs - m_iBeginnMs > GetHoechstensMs())
		{
			BrichAb(string.Format("nicht fertig geworden: spieler=%1/%2 pause=%3 geweckt=%4 speichert=%5", ZaehleSpieler(), m_iClients, m_iRuheMs != 0, m_iGewecktMs != 0, m_bSpeichert));
			return;
		}
		
		// Die Antwort auf das Speichern beendet den Lauf
		if (m_bSpeichert || !m_aLaeufe.IsEmpty())
			return;
		
		if (m_iSpielerMs == 0)
		{
			if (ZaehleSpieler() < m_iClients)
				return;
			
			m_iSpielerMs = jetztMs;
			EV_Mess.Schreibe("NETZ_SPIELER anzahl=" + m_iClients.ToString());
		}
		
		if (m_bGeladen)
			WarteNachLaden(jetztMs);
		else
			Probe(jetztMs, FindeSpieler());
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Beginne()
	{
		m_bBegonnen = true;
		EV_VerwundeteSystem system = EV_VerwundeteSystem.GetInstance();
		if (!system)
		{
			BrichAb("das System der Mod fehlt");
			return;
		}
		
		string kopf = "keiner";
		SCR_MissionHeader mission = SCR_MissionHeader.Cast(GetGame().GetMissionHeader());
		if (mission)
			kopf = mission.m_sName;
		
		// N0: Ohne Figuren soll das System der Mod aus sein
		kopf.Replace(" ", "_");
		bool einstellungenGut = EV_TestEinstellungen.Pruefe();
		EV_Mess.Schreibe(string.Format("NETZ_RUHE system_an=%1 einstellungen_gut=%2 kopf=%3", system.IsEnabled(), einstellungenGut, kopf));
		EV_Verwundete.GetOnGeweckt().Insert(BeiGeweckt);
		EV_Verwundete.GetOnGestorben().Insert(BeiGestorben);
		
		if (!einstellungenGut)
		{
			BrichAb("ACE hat nicht die Einstellungen der Missionen, Kopf: " + kopf);
			return;
		}
		
		SchreibeVorlagen();
		SCR_PersistenceSystem spielstand = SCR_PersistenceSystem.GetByEntityWorld(this);
		m_bGeladen = spielstand && spielstand.WasDataLoaded();
		if (System.IsCLIParam("loadSessionSave") != m_bGeladen)
		{
			BrichAb(string.Format("Spielstand verlangt=%1 geladen=%2", !m_bGeladen, m_bGeladen));
			return;
		}
		
		if (m_sLauf != "probe")
		{
			if (!BeginneLaeufe())
				return;
		}
		else if (!m_bGeladen)
		{
			EV_Verwundung fern = EV_Verwundung.AusVorlage(VORLAGE);
			if (fern)
				fern.m_fWeckRadiusM = 0;
			
			if (!Erzeuge("NAH", 0, EV_Verwundung.AusVorlage(VORLAGE)) || !Erzeuge("FERN", 10, fern) || !ErzeugeFigur("K", 20))
			{
				BrichAb("nicht alle Figuren stehen");
				return;
			}
		}
		
		EV_Mess.Schreibe(string.Format("NETZ_BEREIT lauf=%1 geladen=%2 speichern_erlaubt=%3 modus=%4", m_sLauf, m_bGeladen, GetGame().GetSaveGameManager().IsSavingAllowed(), typename.EnumToString(RplMode, RplSession.Mode())));
		bool sofort = true;
		foreach (EV_Lauf lauf : m_aLaeufe)
		{
			sofort = sofort && lauf.BrauchtClientSofort();
		}
		
		if (sofort)
			RufeClient();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Für E8: Gilt die Liste der Mod oder eine überschriebene?
	protected void SchreibeVorlagen()
	{
		array<EV_Vorlage> vorlagen = {};
		EV_VorlagenListe.GetInstance().GetVorlagen(vorlagen);
		string namen;
		foreach (EV_Vorlage vorlage : vorlagen)
		{
			if (!namen.IsEmpty())
				namen += ",";
			
			namen += vorlage.m_sKennung;
		}
		
		EV_Mess.Schreibe(string.Format("VORLAGEN anzahl=%1 namen=%2", vorlagen.Count(), namen));
	}
	
	//------------------------------------------------------------------------------------------------
	protected bool Erzeuge(string name, float versatz, EV_Verwundung fall)
	{
		if (!fall)
			return false;
		
		SCR_CharacterDamageManagerComponent verwaltung = ErzeugeFigur(name, versatz);
		return verwaltung && EV_Verwundete.Setze(verwaltung.GetOwner(), fall);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ohne Zutun der Mod
	//! \return null, wenn keine Figur entstanden ist
	protected SCR_CharacterDamageManagerComponent ErzeugeFigur(string name, float versatz)
	{
		return StelleHin(name, MITTE + Vector(versatz - 10, 0, 0));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ohne Gruppe und ohne laufende KI, wie in den Messläufen der früheren Schritte. Die Höhe kommt vom Boden
	//! \return null, wenn keine Figur entstanden ist
	SCR_CharacterDamageManagerComponent StelleHin(string name, vector ort)
	{
		ort[1] = GetWorld().GetSurfaceY(ort[0], ort[2]);
		
		EntitySpawnParams angaben = new EntitySpawnParams();
		angaben.TransformMode = ETransformMode.WORLD;
		Math3D.MatrixIdentity4(angaben.Transform);
		angaben.Transform[3] = ort;
		
		SCR_ChimeraCharacter figur = SCR_ChimeraCharacter.Cast(GetGame().SpawnEntityPrefab(Resource.Load(FIGUR), GetGame().GetWorld(), angaben));
		if (!figur)
			return null;
		
		return NimmAuf(name, figur);
	}
	
	//------------------------------------------------------------------------------------------------
	SCR_CharacterDamageManagerComponent NimmAuf(string name, IEntity wer)
	{
		SCR_ChimeraCharacter figur = SCR_ChimeraCharacter.Cast(wer);
		if (!figur)
			return null;
		
		SCR_CharacterDamageManagerComponent verwaltung = SCR_CharacterDamageManagerComponent.Cast(figur.GetDamageManager());
		if (verwaltung)
			m_aFiguren.Insert(new EV_Netzfigur(name, verwaltung));
		
		return verwaltung;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Dieselben Wunden wie NAH, aber nur mit Aufrufen von Spiel und ACE. Erst kurz vor dem Heranbringen, sonst ist K beim Speichern schon tot
	protected bool SetzeKontrolle()
	{
		if (!EV_Lauf.VerwundeOhneMod(GetVerwaltung("K"), VORLAGE))
			return false;
		
		EV_Mess.Schreibe("NETZ_KONTROLLE figur=K");
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Wartet auf die Pause, bringt den Spieler heran, sieht nach dem Wecken noch eine Weile zu und speichert
	protected void Probe(int jetztMs, int spieler)
	{
		if (m_iGewecktMs != 0)
		{
			if (jetztMs - m_iGewecktMs >= NACHLAUF_MS)
				Speichere();
			
			return;
		}
		
		SCR_CharacterDamageManagerComponent nah = GetVerwaltung("NAH");
		if (!nah)
		{
			BrichAb("NAH ist verschwunden");
			return;
		}
		
		if (m_iHeranMs != 0)
		{
			if (jetztMs - m_iHeranMs >= WECKEN_MS)
				BrichAb(string.Format("NAH nicht geweckt, Spieler steht auf %1 m", GetAbstand(spieler, nah)));
			
			return;
		}
		
		if (!nah.EV_IstEingefroren() || spieler <= 0)
			return;
		
		if (m_iRuheMs == 0)
		{
			m_iRuheMs = jetztMs;
			if (!SetzeKontrolle())
			{
				BrichAb("die Kontrollfigur ließ sich nicht verwunden");
				return;
			}
		}
		
		if (jetztMs - m_iRuheMs >= RUHE_MS)
			BringeHeran(jetztMs, spieler, nah);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Die Figur gehört dem Client, auch der Server darf sie nicht versetzen. Deshalb über den Weg, den das Spiel dafür hat
	protected void BringeHeran(int jetztMs, int spieler, notnull SCR_CharacterDamageManagerComponent nah)
	{
		m_iHeranMs = jetztMs;
		EV_Mess.Schreibe(string.Format("NETZ_HERAN vorher=%1 soll=%2", GetAbstand(spieler, nah), HERAN_M));
		BringeSpieler(spieler, nah.GetOwner().GetOrigin() - Vector(0, 0, HERAN_M));
	}
	
	//------------------------------------------------------------------------------------------------
	void BringeSpieler(int spieler, vector ziel)
	{
		SCR_SpawnerRequestComponent bote;
		PlayerController steuerung = GetGame().GetPlayerManager().GetPlayerController(spieler);
		if (steuerung)
			bote = SCR_SpawnerRequestComponent.Cast(steuerung.FindComponent(SCR_SpawnerRequestComponent));
		
		if (!bote)
		{
			BrichAb("der Spieler lässt sich nicht versetzen");
			return;
		}
		
		ziel[1] = GetWorld().GetSurfaceY(ziel[0], ziel[2]);
		bote.RequestPlayerTeleport(ziel);
	}
	
	//------------------------------------------------------------------------------------------------
	protected float GetAbstand(int spieler, notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		IEntity figur = GetGame().GetPlayerManager().GetPlayerControlledEntity(spieler);
		if (!figur)
			return -1;
		
		return vector.Distance(figur.GetOrigin(), verwaltung.GetOwner().GetOrigin());
	}
	
	//------------------------------------------------------------------------------------------------
	//! Jeden Takt, die Figuren können auch nach und nach kommen. Die eines neuen Spielers gehört im ersten Moment noch niemandem
	protected void SucheGeladene()
	{
		GetWorld().QueryEntitiesBySphere(MITTE, UMKREIS_M, NimmGeladene, null, EQueryEntitiesFlags.DYNAMIC);
		for (int i = m_aFiguren.Count() - 1; i >= 0; i--)
		{
			SCR_CharacterDamageManagerComponent verwaltung = m_aFiguren[i].m_Verwaltung;
			if (verwaltung && verwaltung.EV_IstVonSpielerGesteuert())
				m_aFiguren.Remove(i);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void WarteNachLaden(int jetztMs)
	{
		if (jetztMs - m_iSpielerMs < GELADEN_MS)
			return;
		
		int anzahl = m_aFiguren.Count();
		EV_Mess.Schreibe("NETZ_GELADEN figuren=" + anzahl.ToString());
		if (anzahl != FIGUREN)
			BrichAb(string.Format("nach dem Laden %1 statt %2 Figuren", anzahl, FIGUREN));
		else if (ZaehleSpieler() < m_iClients)
			BrichAb("ein Spieler ist vorher gegangen");
		else
			Beende();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nach dem Laden kennt niemand mehr die Namen, unterschieden wird am Ort: NAH x=95, FERN x=105, K x=115
	//! \return immer true, damit die Suche weitergeht
	protected bool NimmGeladene(IEntity gefunden)
	{
		SCR_ChimeraCharacter figur = SCR_ChimeraCharacter.Cast(gefunden);
		if (!figur || GetName(figur) != "unbekannt" || GetGame().GetPlayerManager().GetPlayerIdFromControlledEntity(figur) > 0)
			return true;
		
		// Unsere stehen alle auf einer Linie. Abseits davon liegt der Körper, den ein Spieler beim Speichern hatte
		if (Math.AbsFloat(figur.GetOrigin()[2] - MITTE[2]) > 2)
		{
			if (!m_aFremde.Contains(figur))
			{
				m_aFremde.Insert(figur);
				EV_Mess.Schreibe(string.Format("NETZ_FREMDE_FIGUR x=%1 z=%2", figur.GetOrigin()[0], figur.GetOrigin()[2]));
			}
			
			return true;
		}
		
		SCR_CharacterDamageManagerComponent verwaltung = SCR_CharacterDamageManagerComponent.Cast(figur.GetDamageManager());
		if (verwaltung)
			m_aFiguren.Insert(new EV_Netzfigur("GELADEN_x" + Math.Round(figur.GetOrigin()[0]).ToString(), verwaltung));
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	void Speichere()
	{
		m_bSpeichert = true;
		SaveGameManager verwalter = GetGame().GetSaveGameManager();
		if (!verwalter.IsSavingAllowed())
		{
			BrichAb("Speichern ist nicht erlaubt");
			return;
		}
		
		m_Antwort = new SaveGameOperationCallback(BeiGespeichert);
		verwalter.RequestSavePoint(ESaveGameType.MANUAL, SPIELSTAND, ESaveGameRequestFlags.BLOCKING, m_Antwort);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BeiGespeichert(bool success)
	{
		if (m_bFertig)
			return;
		
		if (!success)
		{
			BrichAb("Speichern ist misslungen");
			return;
		}
		
		EV_Mess.Schreibe("NETZ_GESPEICHERT");
		Beende();
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Nummer des ersten Spielers mit lebender Figur oder 0
	int FindeSpieler()
	{
		PlayerManager verzeichnis = GetGame().GetPlayerManager();
		array<int> nummern = {};
		verzeichnis.GetPlayers(nummern);
		foreach (int nummer : nummern)
		{
			if (LebtFigurVon(nummer))
				return nummer;
		}
		
		return 0;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nur wer verbunden ist und eine lebende Figur hat
	int ZaehleSpieler()
	{
		PlayerManager verzeichnis = GetGame().GetPlayerManager();
		array<int> nummern = {};
		verzeichnis.GetPlayers(nummern);
		int anzahl = 0;
		foreach (int nummer : nummern)
		{
			if (LebtFigurVon(nummer))
				anzahl++;
		}
		
		return anzahl;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Die Figur eines Gastgebers zählt nicht: Gemessen wird, was ein Spieler an einem anderen Rechner sieht
	protected bool LebtFigurVon(int nummer)
	{
		if (!m_bGastgeberSpielt && nummer == SCR_PlayerController.GetLocalPlayerId())
			return false;
		
		SCR_ChimeraCharacter figur = SCR_ChimeraCharacter.Cast(GetGame().GetPlayerManager().GetPlayerControlledEntity(nummer));
		return figur && figur.GetCharacterController() && figur.GetCharacterController().GetLifeState() == ECharacterLifeState.ALIVE;
	}
	
	//------------------------------------------------------------------------------------------------
	SCR_CharacterDamageManagerComponent GetVerwaltung(string name)
	{
		foreach (EV_Netzfigur figur : m_aFiguren)
		{
			if (figur.m_sName == name)
				return figur.m_Verwaltung;
		}
		
		return null;
	}
	
	//------------------------------------------------------------------------------------------------
	string GetName(IEntity figur)
	{
		foreach (EV_Netzfigur eintrag : m_aFiguren)
		{
			if (eintrag.m_Verwaltung && eintrag.m_Verwaltung.GetOwner() == figur)
				return eintrag.m_sName;
		}
		
		return "unbekannt";
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BeiGeweckt(IEntity figur, IEntity wecker)
	{
		string name = GetName(figur);
		float abstand = -1;
		if (figur && wecker)
			abstand = vector.Distance(figur.GetOrigin(), wecker.GetOrigin());
		
		EV_Mess.Schreibe(string.Format("NETZ_GEWECKT figur=%1 abstand=%2", name, abstand));
		Melde(name + ".geweckt");
		if (m_bFertig || m_bGeladen || !m_aLaeufe.IsEmpty())
			return;
		
		if (name == "FERN")
			BrichAb("FERN ist trotz Abstand 0 aufgewacht");
		else if (name == "NAH" && m_iHeranMs == 0)
			BrichAb("NAH ist aufgewacht, bevor der Spieler kam");
		else if (name == "NAH")
			m_iGewecktMs = System.GetTickCount();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BeiGestorben(IEntity figur)
	{
		EV_Mess.Schreibe("NETZ_GESTORBEN figur=" + GetName(figur));
	}
	
	//------------------------------------------------------------------------------------------------
	void BrichAb(string grund)
	{
		EV_Mess.Schreibe("FEHLER " + grund, LogLevel.ERROR);
		Beende();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Beende()
	{
		m_bFertig = true;
		EV_Mess.Schreibe("NETZ_ENDE");
	}
	
	//------------------------------------------------------------------------------------------------
	protected void TaktClient()
	{
		if (!m_bBegonnen)
		{
			m_bBegonnen = true;
			EV_Mess.Schreibe("NETZ_DA");
		}
		
		if (m_iSpielerMs == 0 && SCR_PlayerController.GetLocalControlledEntity())
		{
			m_iSpielerMs = m_iTaktMs;
			EV_Mess.Schreibe("NETZ_EIGENE_FIGUR");
		}
		
		if (m_Schilder)
			m_Schilder.Takte();
		
		if (m_Handtester)
			m_Handtester.Takte();
		
		if (m_Bilder)
		{
			SchreibeBlick();
			return;
		}
		
		// Im Lauf "fern" ist der Spieler auch weit weg von der Mitte
		GetWorld().QueryEntitiesBySphere(GetOrigin(), UMKREIS_M, SchreibeGefundene, null, EQueryEntitiesFlags.DYNAMIC);
		IEntity eigene = SCR_PlayerController.GetLocalControlledEntity();
		if (eigene && vector.Distance(eigene.GetOrigin(), GetOrigin()) > UMKREIS_M * 2)
			GetWorld().QueryEntitiesBySphere(eigene.GetOrigin(), UMKREIS_M, SchreibeGefundene, null, EQueryEntitiesFlags.DYNAMIC);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Alle 5 s: Wie viele Figuren hat der Client vor Augen? Sonst hieße eine gute Bildzeit vielleicht nur, dass er wegschaut
	protected void SchreibeBlick()
	{
		if (m_iTaktMs - m_iUhrMs < UHR_MS / 2)
			return;
		
		m_iUhrMs = m_iTaktMs;
		m_iFiguren = 0;
		m_iImBlick = 0;
		GetWorld().GetCurrentCamera(m_aKamera);
		GetWorld().QueryEntitiesBySphere(GetOrigin(), UMKREIS_M, ZaehleImBlick, null, EQueryEntitiesFlags.DYNAMIC);
		EV_Mess.Schreibe(string.Format("BLICK figuren=%1 im_blick=%2 x=%3 z=%4", m_iFiguren, m_iImBlick, m_aKamera[3][0], m_aKamera[3][2]));
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return immer true, damit die Suche weitergeht
	protected bool ZaehleImBlick(IEntity gefunden)
	{
		if (!SCR_ChimeraCharacter.Cast(gefunden))
			return true;
		
		m_iFiguren++;
		vector richtung = gefunden.GetOrigin() - m_aKamera[3];
		richtung.Normalize();
		if (vector.Dot(richtung, m_aKamera[2]) > 0.75)
			m_iImBlick++;
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Der Client kennt die Namen nicht, zugeordnet wird über die Netzkennung
	//! \return immer true, damit die Suche weitergeht
	protected bool SchreibeGefundene(IEntity gefunden)
	{
		SCR_ChimeraCharacter figur = SCR_ChimeraCharacter.Cast(gefunden);
		if (figur && GetGame().GetPlayerManager().GetPlayerIdFromControlledEntity(figur) <= 0)
			SchreibeFigur("client", "?", SCR_CharacterDamageManagerComponent.Cast(figur.GetDamageManager()));
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchreibeFigur(string rolle, string name, SCR_CharacterDamageManagerComponent verwaltung)
	{
		if (!verwaltung)
			return;
		
		SCR_ChimeraCharacter figur = SCR_ChimeraCharacter.Cast(verwaltung.GetOwner());
		if (!figur || !figur.GetCharacterController())
			return;
		
		RplComponent netz = RplComponent.Cast(figur.FindComponent(RplComponent));
		if (!netz)
			return;
		
		string kennung = netz.Id().AsString();
		kennung.Replace(" ", "_");
		int lage = figur.GetCharacterController().GetLifeState();
		vector ort = figur.GetOrigin();
		string text = string.Format("NETZ rolle=%1 figur=%2 id=%3 faktor=%4 eingefroren=%5 lage=%6 blut=%7", rolle, name, kennung, verwaltung.EV_GetZeitfaktor(), verwaltung.EV_IstEingefroren(), lage, verwaltung.EV_GetBlut());
		int blutend = 0;
		array<HitZone> blutende = verwaltung.GetBleedingHitZones();
		if (blutende)
			blutend = blutende.Count();
		
		int verletzt = 0;
		array<HitZone> zonen = {};
		verwaltung.GetPhysicalHitZones(zonen);
		foreach (HitZone zone : zonen)
		{
			if (zone && zone.GetHealthScaled() < 1)
				verletzt++;
		}
		
		// Gleiches nicht viermal je Sekunde, sonst schreibt der Client bei 40 Figuren mehr, als er zeigt
		string stand = text + string.Format(" blutend=%1 verletzt=%2", blutend, verletzt);
		if (rolle == "client" && m_mZuletzt.Get(kennung) == stand && m_iTaktMs - m_mZuletztMs.Get(kennung) < WIEDERHOLE_MS)
			return;
		
		m_mZuletzt.Set(kennung, stand);
		m_mZuletztMs.Set(kennung, m_iTaktMs);
		EV_Mess.Schreibe(stand + string.Format(" x=%1 y=%2 z=%3", ort[0], ort[1], ort[2]));
	}
}
