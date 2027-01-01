//------------------------------------------------------------------------------------------------
//! Tourniquet anlegen und abnehmen vom Client aus, ohne dass jemand spielt (Lauf 2, H2 und H3): Der Server stellt den Spieler neben eine Figur,
//! der Client löst dort dieselbe Aktion aus wie die Taste F. N = abnehmen, was ein NPC angelegt hat, A = anlegen, R = wieder abnehmen, was er selbst
//! angelegt hat. Endet der Name mit 1, ist die Figur pausiert. N3, N4, N5, A2 und R2 hat die Mod nie angefasst
class EV_LaufGriff : EV_Lauf
{
	protected static const string WUNDEN = "T2_BeinArm"; //!< linker Unterschenkel. Ohne Hilfe nach zwei Minuten tot, deshalb wird A2 erst verwundet, wenn es dran ist
	protected static const string ZONE = "LCalf";
	protected static const float DANEBEN_M = 1;
	protected static const float HOECHSTENS_AB_S = 18;
	protected static const float HOECHSTENS_AN_S = 25;
	protected static const float NACHHER_S = 1.5;
	
	protected ref array<ref EV_Handgriff> m_aGriffe = {};
	protected int m_iNummer = -1;
	protected bool m_bPausiert = false;
	
	//------------------------------------------------------------------------------------------------
	static void GetFiguren(notnull out array<ref EV_Handgriff> liste)
	{
		liste.Insert(new EV_Handgriff("N3", "Kontrolle, abnehmen", 90, 90));
		liste.Insert(new EV_Handgriff("N4", "Kontrolle, abnehmen mit Verband in der Hand", 84, 90, EV_Handgriff.VERBAND));
		liste.Insert(new EV_Handgriff("N5", "Kontrolle, tot, abnehmen", 78, 90));
		liste.Insert(new EV_Handgriff("N2", "wach, abnehmen", 96, 90));
		liste.Insert(new EV_Handgriff("N1", "pausiert, abnehmen", 102, 90));
		liste.Insert(new EV_Handgriff("A2", "Kontrolle, anlegen", 108, 90, EV_Handgriff.TOURNIQUET));
		liste.Insert(new EV_Handgriff("R2", "Kontrolle, wieder abnehmen", 108, 90));
		liste.Insert(new EV_Handgriff("A1", "pausiert, anlegen", 114, 90, EV_Handgriff.TOURNIQUET));
		liste.Insert(new EV_Handgriff("R1", "wieder pausiert, wieder abnehmen", 114, 90));
	}
	
	//------------------------------------------------------------------------------------------------
	//! R1 und R2 sind dieselben Figuren wie A1 und A2
	protected SCR_CharacterDamageManagerComponent HoleZu(string name)
	{
		if (name == "R2")
			return Hole("A2");
		
		if (name == "R1")
			return Hole("A1");
		
		return Hole(name);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected bool StelleAuf()
	{
		GetFiguren(m_aGriffe);
		bool gut = StelleHin("SAN", 80, 110) != null;
		foreach (EV_Handgriff griff : m_aGriffe)
		{
			if (griff.m_sName.StartsWith("R"))
				continue;
			
			if (!griff.m_sName.EndsWith("1") && griff.m_sName != "N2")
			{
				gut = StelleHin(griff.m_sName, griff.m_fX, griff.m_fZ) != null && gut;
				continue;
			}
			
			EV_Verwundung fall = Fall(WUNDEN, EINRECHNEN_KURZ_S, griff.m_sName != "N2");
			if (fall)
				fall.m_fWeckRadiusM = 0;
			
			gut = Verwunde(griff.m_sName, griff.m_fX, griff.m_fZ, fall) && gut;
		}
		
		return gut;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Ablauf()
	{
		if (m_fJetztS >= 2 && Einmal("kontrollen"))
			PruefeWahr("Aufbau", "Kontrollen_verwundet", VerwundeOhneMod(Hole("N3"), WUNDEN) && VerwundeOhneMod(Hole("N4"), WUNDEN) && VerwundeOhneMod(Hole("N5"), WUNDEN));
		
		if (m_fJetztS >= 9 && Einmal("anlegen"))
		{
			foreach (EV_Handgriff griff : m_aGriffe)
			{
				if (griff.m_sName.StartsWith("N"))
					Benutze(griff.m_sName, "SAN", TOURNIQUET, ZONE);
			}
		}
		
		if (Seit("anlegen", 1) && Einmal("pause"))
		{
			EV_Verwundete.Pausiere(HoleFigur("N1"), 0);
			SCR_CharacterDamageManagerComponent n5 = Hole("N5");
			if (n5)
				n5.Kill(n5.GetInstigator());
		}
		
		int spieler = m_Rahmen.FindeSpieler();
		if (spieler <= 0 || !Seit("pause", 2))
			return;
		
		// Zwei Tourniquets für A1 und A2, ein Verband für N4
		if (Einmal("gib1"))
			Gib(spieler, TOURNIQUET);
		
		if (Seit("gib1", 1) && Einmal("gib2"))
			Gib(spieler, TOURNIQUET);
		
		if (Seit("gib2", 1) && Einmal("gib3"))
			Gib(spieler, EV_Handgriff.VERBAND);
		
		if (!Seit("gib3", 2))
			return;
		
		if (m_iNummer < 0 || Werte())
			Naechster(spieler);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Gib(int spieler, ResourceName gegenstand)
	{
		ChimeraCharacter figur = ChimeraCharacter.Cast(GetGame().GetPlayerManager().GetPlayerControlledEntity(spieler));
		if (figur && figur.GetCharacterController() && figur.GetCharacterController().GetInventoryStorageManager())
			figur.GetCharacterController().GetInventoryStorageManager().TrySpawnPrefabToStorage(gegenstand);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Naechster(int spieler)
	{
		m_iNummer++;
		if (m_iNummer >= m_aGriffe.Count())
		{
			m_bFertig = true;
			return;
		}
		
		string name = m_aGriffe[m_iNummer].m_sName;
		SCR_CharacterDamageManagerComponent verwaltung = HoleZu(name);
		PruefeWahr(name, "ist_da", verwaltung != null);
		if (!verwaltung)
			return;
		
		if (name == "A2")
			PruefeWahr(name, "verwundet", VerwundeOhneMod(verwaltung, WUNDEN));
		
		if (name == "R1")
			EV_Verwundete.Pausiere(verwaltung.GetOwner(), 0);
		
		m_bPausiert = name.EndsWith("1");
		PruefeWahr(name, "pausiert_vorher", verwaltung.EV_IstEingefroren(), m_bPausiert);
		PruefeWahr(name, "abgebunden_vorher", verwaltung.EV_IstAbgebunden(ZONE), !name.StartsWith("A"));
		Merke(name + ".los");
		m_Rahmen.BringeSpieler(spieler, verwaltung.GetOwner().GetOrigin() - Vector(0, 0, DANEBEN_M));
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return true, wenn der Fall entschieden ist
	protected bool Werte()
	{
		string name = m_aGriffe[m_iNummer].m_sName;
		SCR_CharacterDamageManagerComponent verwaltung = HoleZu(name);
		if (!verwaltung)
			return true;
		
		bool soll = name.StartsWith("A");
		float hoechstensS = HOECHSTENS_AB_S;
		if (soll)
			hoechstensS = HOECHSTENS_AN_S;
		
		if (verwaltung.EV_IstAbgebunden(ZONE) == soll)
			Merke(name + ".gewirkt");
		else if (m_bPausiert && !verwaltung.EV_IstEingefroren())
			Merke(name + ".vorher_wach");
		
		if (!Seit(name + ".gewirkt", NACHHER_S) && !Seit(name + ".los", hoechstensS))
			return false;
		
		PruefeWahr(name, "lebt", verwaltung.GetState() != EDamageState.DESTROYED, name != "N5");
		PruefeWahr(name, "abgebunden", verwaltung.EV_IstAbgebunden(ZONE), soll);
		if (!m_bPausiert)
			return true;
		
		PruefeWahr(name, "bis_dahin_pausiert", !Ist(name + ".vorher_wach"));
		PruefeWahr(name, "geweckt", verwaltung.EV_GetZeitfaktor() == 1);
		if (name == "A1" && verwaltung.EV_GetVerlauf())
			Pruefe(name, "im_Ueberblick", verwaltung.EV_GetVerlauf().GetMassnahmen().Count(), 1, 0);
		
		return true;
	}
}

//------------------------------------------------------------------------------------------------
//! Auf dem Client: wer liegt an dieser Stelle? Die Suche des Spiels meldet auch den Nachbarn, dessen Umriss herüberreicht, deshalb zählt der nächste
class EV_Ortsuche
{
	protected SCR_CharacterDamageManagerComponent m_Gefunden;
	protected vector m_vOrt;
	
	//------------------------------------------------------------------------------------------------
	//! \return null, wenn dort niemand ist. Figuren von Spielern zählen nicht
	SCR_CharacterDamageManagerComponent Finde(vector ort, float umkreisM)
	{
		m_vOrt = ort;
		m_Gefunden = null;
		GetGame().GetWorld().QueryEntitiesBySphere(ort, umkreisM, Nimm, null, EQueryEntitiesFlags.DYNAMIC);
		return m_Gefunden;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return immer true, damit die Suche weitergeht
	protected bool Nimm(IEntity gefunden)
	{
		SCR_ChimeraCharacter figur = SCR_ChimeraCharacter.Cast(gefunden);
		if (!figur || GetGame().GetPlayerManager().GetPlayerIdFromControlledEntity(figur) > 0)
			return true;
		
		if (!m_Gefunden || vector.Distance(figur.GetOrigin(), m_vOrt) < vector.Distance(m_Gefunden.GetOwner().GetOrigin(), m_vOrt))
			m_Gefunden = SCR_CharacterDamageManagerComponent.Cast(figur.GetDamageManager());
		
		return true;
	}
}

//------------------------------------------------------------------------------------------------
//! Auf dem Client: löst an der Figur, neben der er steht, die Tourniquet-Aktion des Spiels aus
class EV_Handtester
{
	protected static const float NAHE_M = 2;
	protected static const float SUCHE_M = 1.5;
	protected static const int STEHT_MS = 2500;
	protected static const int WIEDER_AB_MS = 5000; //!< für R1 und R2: So lange braucht der Server sicher, bis er den Fall davor abgeschlossen hat
	protected static const int HAND_MS = 6000;      //!< so lange darf es dauern, bis die Hand stimmt
	
	protected ref array<ref EV_Handgriff> m_aGriffe = {};
	protected ref EV_Ortsuche m_Suche = new EV_Ortsuche();
	protected EV_Handgriff m_Aktuell;
	protected int m_iSeitMs = 0;     //!< seit wann er an m_Aktuell steht und der bereit ist, danach seit dem Griff zum Gegenstand
	protected bool m_bGenommen = false;
	
	//------------------------------------------------------------------------------------------------
	void EV_Handtester(string lauf)
	{
		EV_Handgriff.GetListe(lauf, m_aGriffe);
	}
	
	//------------------------------------------------------------------------------------------------
	void Takte()
	{
		ChimeraCharacter eigene = ChimeraCharacter.Cast(SCR_PlayerController.GetLocalControlledEntity());
		if (!eigene || !eigene.GetCharacterController())
			return;
		
		SCR_CharacterDamageManagerComponent ziel;
		EV_Handgriff griff = FindeGriff(eigene, ziel);
		if (griff != m_Aktuell)
		{
			m_Aktuell = griff;
			m_bGenommen = false;
			m_iSeitMs = System.GetTickCount();
		}
		
		if (!griff || !ziel)
			return;
		
		// Was der Server dafür vorbereitet, muss beim Client erst angekommen sein
		int wartenMs = STEHT_MS;
		if (griff.m_sName.StartsWith("R"))
			wartenMs = WIEDER_AB_MS;
		
		bool bereit = griff.m_sName.StartsWith("A") || ziel.GetGroupTourniquetted(ECharacterHitZoneGroup.LEFTLEG);
		if (!m_bGenommen && !bereit)
			m_iSeitMs = System.GetTickCount();
		
		if (!m_bGenommen && System.GetTickCount(m_iSeitMs) < wartenMs)
			return;
		
		if (griff.m_sName == "R1" && !ziel.EV_IstEingefroren())
			return;
		
		if (GetInDerHand(eigene) != griff.m_sGegenstand)
		{
			if (!m_bGenommen)
			{
				m_bGenommen = true;
				m_iSeitMs = System.GetTickCount();
				NimmInDieHand(eigene, griff.m_sGegenstand);
			}
			
			if (System.GetTickCount(m_iSeitMs) < HAND_MS)
				return;
			
			EV_Mess.Schreibe(string.Format("GRIFF figur=%1 Hand stimmt nicht, darin=%2", griff.m_sName, FilePath.StripPath(GetInDerHand(eigene))));
		}
		else
		{
			LoeseAus(griff.m_sName, eigene, ziel);
		}
		
		m_aGriffe.RemoveItemOrdered(griff);
		m_Aktuell = null;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return der erste noch offene an der Stelle, an die ihn der Server gebracht hat
	protected EV_Handgriff FindeGriff(notnull ChimeraCharacter eigene, out SCR_CharacterDamageManagerComponent ziel)
	{
		foreach (EV_Handgriff griff : m_aGriffe)
		{
			vector ort = Vector(griff.m_fX, GetGame().GetWorld().GetSurfaceY(griff.m_fX, griff.m_fZ), griff.m_fZ);
			if (vector.Distance(eigene.GetOrigin(), ort) > NAHE_M)
				continue;
			
			ziel = m_Suche.Finde(ort, SUCHE_M);
			return griff;
		}
		
		return null;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return leer, wenn die Hand leer ist
	protected ResourceName GetInDerHand(notnull ChimeraCharacter eigene)
	{
		IEntity gegenstand = eigene.GetCharacterController().GetAttachedGadgetAtLeftHandSlot();
		if (!gegenstand)
			return ResourceName.Empty;
		
		return SCR_ResourceNameUtils.GetPrefabName(gegenstand);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] was leer = weglegen, was er in der Hand hat
	protected void NimmInDieHand(notnull ChimeraCharacter eigene, ResourceName was)
	{
		SCR_GadgetManagerComponent verwalter = SCR_GadgetManagerComponent.GetGadgetManager(eigene);
		if (!verwalter)
			return;
		
		if (was.IsEmpty())
		{
			verwalter.RemoveHeldGadget();
			return;
		}
		
		array<IEntity> dabei = {};
		InventoryStorageManagerComponent inventar = eigene.GetCharacterController().GetInventoryStorageManager();
		if (inventar)
			inventar.GetItems(dabei);
		
		foreach (IEntity gegenstand : dabei)
		{
			if (!gegenstand || SCR_ResourceNameUtils.GetPrefabName(gegenstand) != was)
				continue;
			
			verwalter.SetGadgetMode(gegenstand, EGadgetMode.IN_HAND);
			return;
		}
		
		EV_Mess.Schreibe(string.Format("GRIFF fehlt=%1 gegenstaende=%2", FilePath.StripPath(was), dabei.Count()));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void LoeseAus(string name, notnull ChimeraCharacter eigene, notnull SCR_CharacterDamageManagerComponent ziel)
	{
		ActionsManagerComponent aktionen = ActionsManagerComponent.Cast(ziel.GetOwner().FindComponent(ActionsManagerComponent));
		ActionsPerformerComponent ausfuehrer = ActionsPerformerComponent.Cast(eigene.FindComponent(ActionsPerformerComponent));
		array<BaseUserAction> liste = {};
		if (aktionen)
			aktionen.GetActionsList(liste);
		
		foreach (BaseUserAction aktion : liste)
		{
			SCR_TourniquetUserAction tourniquet = SCR_TourniquetUserAction.Cast(aktion);
			if (!tourniquet || tourniquet.GetUserActionGroup() != ECharacterHitZoneGroup.LEFTLEG || !ausfuehrer)
				continue;
			
			EV_Mess.Schreibe(string.Format("GRIFF figur=%1 erscheint=%2 geht=%3 in_der_hand=%4 eingefroren=%5", name, aktion.CanBeShown(eigene), aktion.CanBePerformed(eigene),
				FilePath.StripPath(GetInDerHand(eigene)), ziel.EV_IstEingefroren()));
			SchreibePlatz(name, eigene, ziel);
			ausfuehrer.PerformAction(aktion);
			return;
		}
		
		EV_Mess.Schreibe(string.Format("GRIFF figur=%1 ohne Aktion, aktionen=%2", name, liste.Count()));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Das Spiel sucht einen Platz beim Spieler und legt das Tourniquet dort unter der Nummer des Steckplatzes vom Körper ab
	//! (SCR_TourniquetStorageComponent.c:167-192). Hier steht, ob es den Platz gibt und ob die Nummer dort frei ist
	protected void SchreibePlatz(string name, notnull ChimeraCharacter eigene, notnull SCR_CharacterDamageManagerComponent ziel)
	{
		InventoryStorageManagerComponent inventar = eigene.GetCharacterController().GetInventoryStorageManager();
		SCR_TourniquetStorageComponent koerper = SCR_TourniquetStorageComponent.Cast(ziel.GetOwner().FindComponent(SCR_TourniquetStorageComponent));
		if (!inventar || !koerper)
			return;
		
		for (int i = 0, anzahl = koerper.GetSlotsCount(); i < anzahl; i++)
		{
			IEntity tourniquet = koerper.Get(i);
			if (!tourniquet)
				continue;
			
			BaseInventoryStorageComponent platz = inventar.FindStorageForItem(tourniquet, EStoragePurpose.PURPOSE_DEPOSIT);
			if (!platz)
			{
				EV_Mess.Schreibe(string.Format("GRIFF_PLATZ figur=%1 nummer=%2 platz=keiner", name, i));
				continue;
			}
			
			EV_Mess.Schreibe(string.Format("GRIFF_PLATZ figur=%1 nummer=%2 platz=%3 plaetze=%4 belegt=%5 geht_irgendwo=%6 geht_unter_nummer=%7", name, i, platz.Type(), platz.GetSlotsCount(),
				i < platz.GetSlotsCount() && platz.Get(i) != null, inventar.CanMoveItemToStorage(tourniquet, platz, -1), inventar.CanMoveItemToStorage(tourniquet, platz, i)));
		}
	}
}
