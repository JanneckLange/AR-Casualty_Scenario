//------------------------------------------------------------------------------------------------
//! Eine Figur aus Lauf 2 und was der Nutzer an ihr macht. Server und Client lesen dieselbe Liste: Der Client kennt keine Namen, nur Orte.
//! Die Texte stehen ohne Umlaute da, die Schrift für Prüftexte hat sie womöglich nicht
class EV_Handgriff
{
	static const ResourceName VERBAND = "{A81F501D3EF6F38E}Prefabs/Items/Medicine/FieldDressing_01/FieldDressing_US_01.et";
	static const ResourceName TOURNIQUET = "{D70216B1B2889129}Prefabs/Items/Medicine/Tourniquet_01/Tourniquet_US_01.et";
	static const ResourceName KOCHSALZ = "{00E36F41CA310E2A}Prefabs/Items/Medicine/SalineBag_01/SalineBag_US_01.et";
	static const ResourceName MORPHIN = "{0D9A5DCF89AE7AA9}Prefabs/Items/Medicine/MorphineInjection_01/MorphineInjection_01.et";
	static const ResourceName PFLASTER = "{79379D4E43B29B88}Prefabs/Items/Medicine/ChestSeal/ACE_Medical_ChestSeal.et";
	static const ResourceName NADEL = "{661744F5F88B401C}Prefabs/Items/Medicine/NCDKit/ACE_Medical_NCDKit.et";
	static const ResourceName RIECHSALZ = "{58CF3AB87C441295}Prefabs/Items/Medicine/AmmoniumCarbonatePackage/ACE_Medical_AmmoniumCarbonatePackage.et";
	static const ResourceName TUBUS = "{498EBFCE4936F47B}Prefabs/Items/Medicine/KingLT/ACE_Medical_KingLT.et";
	static const ResourceName MASKE = "{FDFA3EAC0D60C65F}Prefabs/Items/Medicine/OxygenMask/ACE_Medical_OxygenMask.et";
	static const ResourceName KOFFER = "{AE578EEA4244D41F}Prefabs/Items/Equipment/Kits/MedicalKit_01/MedicalKit_01_US.et";
	static const int NICHT_IM_VERLAUF = -1;
	
	string m_sName;
	string m_sText;
	float m_fX;
	float m_fZ;
	ResourceName m_sGegenstand; //!< leer, wenn keiner nötig ist
	int m_iImVerlauf;           //!< EV_EMassnahme. MEDIKAMENT steht für jedes
	
	//------------------------------------------------------------------------------------------------
	void EV_Handgriff(string name, string text, float x, float z, ResourceName gegenstand = "", int imVerlauf = NICHT_IM_VERLAUF)
	{
		m_sName = name;
		m_sText = text;
		m_fX = x;
		m_fZ = z;
		m_sGegenstand = gegenstand;
		m_iImVerlauf = imVerlauf;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Leer bei Läufen, die der Nutzer nicht spielt
	static void GetListe(string lauf, notnull out array<ref EV_Handgriff> liste)
	{
		if (lauf == "hand")
			GetHand(liste);
		else if (lauf == "meister")
			EV_LaufMeister.GetFiguren(liste);
	}
	
	//------------------------------------------------------------------------------------------------
	//! H15 steht weiter als 7,5 m vom Krankenwagen weg, sonst heilt dort der Wagen statt des Koffers
	protected static void GetHand(notnull out array<ref EV_Handgriff> liste)
	{
		liste.Insert(new EV_Handgriff("H1", "Verband, linker Oberschenkel", 89, 86, VERBAND, EV_EMassnahme.VERBAND));
		liste.Insert(new EV_Handgriff("H2", "Tourniquet anlegen, linker Oberschenkel", 93, 86, TOURNIQUET, EV_EMassnahme.TOURNIQUET));
		liste.Insert(new EV_Handgriff("H3", "Tourniquet abnehmen, linker Oberschenkel", 97, 86));
		liste.Insert(new EV_Handgriff("H4", "Kochsalz, Arm", 101, 86, KOCHSALZ));
		liste.Insert(new EV_Handgriff("H5", "Morphin", 105, 86, MORPHIN, EV_EMassnahme.MEDIKAMENT));
		liste.Insert(new EV_Handgriff("H6", "Brustpflaster", 109, 86, PFLASTER));
		liste.Insert(new EV_Handgriff("H7", "Nadel, Brust", 113, 86, NADEL));
		liste.Insert(new EV_Handgriff("H8", "Riechsalz", 117, 86, RIECHSALZ, EV_EMassnahme.RIECHSALZ));
		liste.Insert(new EV_Handgriff("H9", "Larynxtubus", 121, 86, TUBUS));
		liste.Insert(new EV_Handgriff("H10", "Sauerstoffmaske", 91, 94, MASKE));
		liste.Insert(new EV_Handgriff("H11", "Kopf nach hinten kippen", 95, 94));
		liste.Insert(new EV_Handgriff("H12", "Umlagern", 99, 94));
		liste.Insert(new EV_Handgriff("H13", "Erbrochenes entfernen", 103, 94));
		liste.Insert(new EV_Handgriff("H14", "Herzdruckmassage", 107, 94));
		liste.Insert(new EV_Handgriff("H15", "Koffer, linker Oberschenkel", 111, 94, KOFFER));
		liste.Insert(new EV_Handgriff("H17", "Nur danebenstehen und untersuchen, bis gruen", 119, 94));
		liste.Insert(new EV_Handgriff("H16", "Koffer am Krankenwagen, linker Oberschenkel", 129, 94, KOFFER));
	}
}

//------------------------------------------------------------------------------------------------
//! plan.md, 6.2: Jeder Handgriff als erster an einem Pausierten, Abstand 0. Nur die Behandlung kann wecken.
//! Der Lauf endet, wenn alle behandelt sind oder der Spieler geht.
//! Mit --fall=vorpruefung prüft er den Aufbau und die eigene Auswertung und braucht keinen Spieler am Platz: Was über einen Gegenstand geht, macht dann
//! ein NPC. H12 bekommt dabei absichtlich den falschen Handgriff, "richtiger_Handgriff" muss dort 0 sein
class EV_LaufHand : EV_Lauf
{
	protected static const ResourceName KRANKENWAGEN = "{00C9BBE426F7D459}Prefabs/Vehicles/Wheeled/M998/M997_maxi_ambulance.et";
	protected static const float WARTE_S = 1.5;   //!< so lange nach dem Handgriff muss geweckt sein
	protected static const float NACHHER_S = 3;   //!< dann steht die Wirkung an der Figur
	protected static const float FORT_S = 20;     //!< so lange nach der Trennung endet der Lauf
	protected static const float BEREIT_S = 60;
	protected static const float VORPRUEFUNG_S = 30;
	protected static const int STUECK = 2;        //!< falls einer danebengeht
	static const float NAHE_M = 3;
	static const float NAHE_S = 30;
	
	protected static EV_LaufHand s_Hand;
	
	protected ref array<ref EV_Handgriff> m_aGriffe = {};
	protected ref map<string, string> m_mStand = new map<string, string>(); //!< in der Pause, vor dem Handgriff
	protected ref map<string, string> m_mMit = new map<string, string>();
	protected ref array<ResourceName> m_aNochGeben = {};
	protected ACE_Medical_EUnconsciousPose m_eLageH12;
	protected float m_fNaheS = 0;
	protected float m_fZuletztS = 0;
	protected float m_fSpielerDaS = 0;
	
	//------------------------------------------------------------------------------------------------
	//! Vom Gegenstand, vor seiner Wirkung und vor dem Wecken
	static void BeiGegenstand(IEntity figur, IEntity gegenstand)
	{
		if (s_Hand)
			s_Hand.MerkeGegenstand(figur, gegenstand);
	}
	
	//------------------------------------------------------------------------------------------------
	override float GetHoechstensS()
	{
		return 2400;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected bool StelleAuf()
	{
		s_Hand = this;
		EV_Handgriff.GetListe("hand", m_aGriffe);
		bool gut = StelleHin("SAN", 80, 110) != null;
		foreach (EV_Handgriff griff : m_aGriffe)
		{
			gut = StelleFall(griff) && gut;
			if (griff.m_sName == "H16")
				gut = Lege(KRANKENWAGEN, griff.m_fX, griff.m_fZ + 6) && gut;
		}
		
		return gut;
	}
	
	//------------------------------------------------------------------------------------------------
	protected bool StelleFall(notnull EV_Handgriff griff)
	{
		SCR_CharacterDamageManagerComponent verwaltung = StelleHin(griff.m_sName, griff.m_fX, griff.m_fZ);
		if (!verwaltung)
			return false;
		
		array<string> bewusstlose = {"H8", "H9", "H10", "H11", "H12", "H13", "H14"};
		array<string> mitZunge = {"H11", "H14"}; //!< Die Mod legt sie dann auf den Rücken, das verlangen beide Handgriffe
		EV_Verwundung fall = new EV_Verwundung();
		fall.m_bPause = true;
		fall.m_fWeckRadiusM = 0;
		fall.m_fEinrechnenS = EINRECHNEN_KURZ_S;
		fall.m_fBlut = 0.85;
		fall.m_bAtemwegSetzen = true;
		fall.m_bBewusstlos = bewusstlose.Contains(griff.m_sName);
		fall.m_bZungeVerlegt = mitZunge.Contains(griff.m_sName);
		fall.m_bErbrochenes = griff.m_sName == "H13";
		
		if (griff.m_sName == "H6" || griff.m_sName == "H7")
		{
			fall.SetzeWunde("Chest", EV_Verwundung.WUNDE_LEICHT);
			fall.m_fPneumothorax = 0.22;
			fall.m_bSpannungspneumothorax = griff.m_sName == "H7";
		}
		else if (griff.m_sName == "H15" || griff.m_sName == "H16")
		{
			// Der Koffer hilft nur, wo nichts blutet
			HitZone zone = verwaltung.GetHitZoneByName("LThigh");
			if (!zone)
				return false;
			
			zone.SetHealthScaled(GetBein(griff.m_sName));
		}
		else
		{
			fall.SetzeWunde("LThigh", EV_Verwundung.WUNDE_MITTEL);
		}
		
		return EV_Verwundete.Setze(verwaltung.GetOwner(), fall);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Der Koffer heilt nach den Einstellungen der Missionen nur bis 50 %, der Krankenwagen bis 100 %
	protected static float GetBein(string name)
	{
		if (name == "H15")
			return EV_Verwundung.WUNDE_SCHWER;
		
		return EV_Verwundung.WUNDE_MITTEL;
	}
	
	//------------------------------------------------------------------------------------------------
	protected bool Lege(ResourceName prefab, float x, float z)
	{
		EntitySpawnParams angaben = new EntitySpawnParams();
		angaben.TransformMode = ETransformMode.WORLD;
		Math3D.MatrixIdentity4(angaben.Transform);
		angaben.Transform[3] = Vector(x, GetGame().GetWorld().GetSurfaceY(x, z) + 0.1, z);
		return GetGame().SpawnEntityPrefab(Resource.Load(prefab), GetGame().GetWorld(), angaben) != null;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Ablauf()
	{
		if (!Ist("bereit"))
		{
			BereiteVor();
			return;
		}
		
		int spieler = m_Rahmen.FindeSpieler();
		if (spieler > 0)
			Merke("spieler");
		
		if (GetGame().GetPlayerManager().GetPlayerCount() > 0)
			m_fSpielerDaS = m_fJetztS;
		
		if (spieler > 0 && Seit("spieler", 2))
			GibGegenstaende(spieler);
		
		if (spieler > 0 && Seit("gegeben", 3) && Einmal("nachgesehen"))
			SiehNach(spieler);
		
		if (m_sVariante == "vorpruefung")
		{
			if (Seit("nachgesehen", VORPRUEFUNG_S) && Einmal("behandelt"))
			{
				PruefePause();
				BehandleSelbst();
			}
			
			if (Ist("behandelt"))
			{
				foreach (EV_Handgriff behandelt : m_aGriffe)
				{
					Beobachte(behandelt);
				}
			}
			
			m_bFertig = Seit("behandelt", 6);
			return;
		}
		
		ZaehleNaehe(spieler);
		bool fertig = true;
		foreach (EV_Handgriff griff : m_aGriffe)
		{
			Beobachte(griff);
			fertig = fertig && Ist(griff.m_sName + ".fertig");
		}
		
		if (!fertig && Ist("spieler") && m_fJetztS - m_fSpielerDaS > FORT_S)
		{
			foreach (EV_Handgriff offen : m_aGriffe)
			{
				if (!Ist(offen.m_sName + ".fertig"))
					PruefeWahr(offen.m_sName, "gemacht", false);
			}
			
			fertig = true;
		}
		
		m_bFertig = fertig;
	}
	
	//------------------------------------------------------------------------------------------------
	//! H3 bekommt sein Tourniquet in der Pause, das weckt ihn. Danach wieder pausieren
	protected void BereiteVor()
	{
		if (m_fJetztS > BEREIT_S)
		{
			string wach;
			foreach (EV_Handgriff offen : m_aGriffe)
			{
				if (!Hole(offen.m_sName) || !Hole(offen.m_sName).EV_IstEingefroren())
					wach += offen.m_sName + " ";
			}
			
			m_bFertig = true;
			m_Rahmen.BrichAb("nicht alle pausieren: " + wach);
			return;
		}
		
		SCR_CharacterDamageManagerComponent h3 = Hole("H3");
		if (!h3)
			return;
		
		if (h3.EV_IstEingefroren() && Einmal("h3.angelegt"))
			Benutze("H3", "SAN", EV_Handgriff.TOURNIQUET, "LThigh");
		
		if (Seit("h3.angelegt", 1) && Einmal("h3.pause"))
			EV_Verwundete.Pausiere(HoleFigur("H3"), 0);
		
		if (!Seit("h3.pause", 2))
			return;
		
		foreach (EV_Handgriff griff : m_aGriffe)
		{
			SCR_CharacterDamageManagerComponent verwaltung = Hole(griff.m_sName);
			if (!verwaltung || !verwaltung.EV_IstEingefroren())
				return;
		}
		
		foreach (EV_Handgriff pausiert : m_aGriffe)
		{
			string stand = GetStand(Hole(pausiert.m_sName));
			m_mStand.Set(pausiert.m_sName, stand);
			EV_Mess.Schreibe(string.Format("HAND figur=%1 wann=pause %2", pausiert.m_sName, stand));
		}
		
		m_eLageH12 = GetLiegt(Hole("H12"));
		Vergiss("H3.geweckt"); // vom Anlegen
		Merke("bereit");
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BehandleSelbst()
	{
		map<string, string> zonen = new map<string, string>();
		zonen.Set("H1", "LThigh");
		zonen.Set("H2", "LThigh");
		zonen.Set("H4", "LArm");
		zonen.Set("H5", "LArm");
		zonen.Set("H6", "Chest");
		zonen.Set("H7", "Chest");
		zonen.Set("H8", "Head");
		zonen.Set("H9", "Head");
		zonen.Set("H10", "Head");
		foreach (EV_Handgriff griff : m_aGriffe)
		{
			if (zonen.Contains(griff.m_sName))
				Benutze(griff.m_sName, "SAN", griff.m_sGegenstand, zonen.Get(griff.m_sName));
		}
		
		NimmTourniquetAb("H3");
		Benutze("H12", "SAN", EV_Handgriff.VERBAND, "LThigh");
	}
	
	//------------------------------------------------------------------------------------------------
	protected void PruefePause()
	{
		foreach (EV_Handgriff griff : m_aGriffe)
		{
			SCR_CharacterDamageManagerComponent verwaltung = Hole(griff.m_sName);
			PruefeWahr(griff.m_sName, "pausiert", verwaltung && verwaltung.EV_IstEingefroren() && GetStand(verwaltung) == m_mStand.Get(griff.m_sName));
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected InventoryStorageManagerComponent GetInventar(int spieler)
	{
		ChimeraCharacter figur = ChimeraCharacter.Cast(GetGame().GetPlayerManager().GetPlayerControlledEntity(spieler));
		if (!figur || !figur.GetCharacterController())
			return null;
		
		return figur.GetCharacterController().GetInventoryStorageManager();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Je Takt einen: Mehrere auf einmal nimmt das Inventar nicht an, nur der erste kommt an
	protected void GibGegenstaende(int spieler)
	{
		InventoryStorageManagerComponent inventar = GetInventar(spieler);
		if (!inventar || Ist("gegeben"))
			return;
		
		if (Einmal("geben"))
		{
			for (int i = 0; i < STUECK; i++)
			{
				foreach (EV_Handgriff griff : m_aGriffe)
				{
					if (!griff.m_sGegenstand.IsEmpty() && griff.m_sGegenstand != EV_Handgriff.KOFFER)
						m_aNochGeben.Insert(griff.m_sGegenstand);
				}
			}
		}
		
		if (m_aNochGeben.IsEmpty())
		{
			Merke("gegeben");
			return;
		}
		
		inventar.TrySpawnPrefabToStorage(m_aNochGeben[0]);
		m_aNochGeben.RemoveOrdered(0);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Was nicht in den Rucksack ging, liegt neben dem Verwundeten. Der Koffer liegt immer dort
	protected void SiehNach(int spieler)
	{
		array<IEntity> dabei = {};
		InventoryStorageManagerComponent inventar = GetInventar(spieler);
		if (inventar)
			inventar.GetItems(dabei);
		
		foreach (EV_Handgriff griff : m_aGriffe)
		{
			if (griff.m_sGegenstand.IsEmpty())
				continue;
			
			bool da = false;
			foreach (IEntity gegenstand : dabei)
			{
				if (gegenstand && SCR_ResourceNameUtils.GetPrefabName(gegenstand) == griff.m_sGegenstand)
					da = true;
			}
			
			bool gelegt = false;
			if (!da)
				gelegt = Lege(griff.m_sGegenstand, griff.m_fX + 1.2, griff.m_fZ);
			
			EV_Mess.Schreibe(string.Format("GEGENSTAND fall=%1 was=%2 rucksack=%3 daneben=%4", griff.m_sName, FilePath.StripPath(griff.m_sGegenstand), da, gelegt));
			PruefeWahr(griff.m_sName, "Gegenstand_da", da || gelegt);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void ZaehleNaehe(int spieler)
	{
		float dauerS = m_fJetztS - m_fZuletztS;
		m_fZuletztS = m_fJetztS;
		IEntity figur = GetGame().GetPlayerManager().GetPlayerControlledEntity(spieler);
		IEntity kontrolle = HoleFigur("H17");
		if (spieler > 0 && figur && kontrolle && vector.Distance(figur.GetOrigin(), kontrolle.GetOrigin()) <= NAHE_M)
			m_fNaheS += dauerS;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void MerkeGegenstand(IEntity figur, IEntity gegenstand)
	{
		string name = m_Rahmen.GetName(figur);
		if (!Ist("bereit") || !m_mStand.Contains(name) || Ist(name + ".handgriff"))
			return;
		
		string mit = "unbekannt";
		if (gegenstand)
			mit = FilePath.StripPath(SCR_ResourceNameUtils.GetPrefabName(gegenstand));
		
		m_mMit.Set(name, mit);
		Merke(name + ".handgriff");
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Beobachte(notnull EV_Handgriff griff)
	{
		string name = griff.m_sName;
		SCR_CharacterDamageManagerComponent verwaltung = Hole(name);
		if (!verwaltung || Ist(name + ".fertig"))
			return;
		
		string stand = GetStand(verwaltung);
		if (!Ist(name + ".geweckt"))
		{
			if (stand != m_mStand.Get(name))
			{
				m_mStand.Set(name, stand);
				EV_Mess.Schreibe(string.Format("HAND figur=%1 wann=pause_geaendert %2", name, stand));
			}
			
			// Gewirkt, aber nicht geweckt
			if (name != "H17" && Passt(griff, verwaltung))
				Merke(name + ".geaendert");
			
			if (name == "H17" && m_fNaheS >= NAHE_S)
				Schliesse(griff, "weckt_nicht", true);
			else if (Seit(name + ".geaendert", WARTE_S) || Seit(name + ".handgriff", WARTE_S))
				Schliesse(griff, "geweckt", false);
			
			return;
		}
		
		if (name == "H14" && IstMassiert(verwaltung))
			Merke("H14.massiert");
		
		if (!Seit(name + ".geweckt", NACHHER_S))
			return;
		
		if (name == "H17")
		{
			Schliesse(griff, "weckt_nicht", false);
			return;
		}
		
		// Ohne Gegenstand weckt die Aktion selbst, dann gibt es keine zweite Uhrzeit
		if (Ist(name + ".handgriff"))
			Pruefe(name, "geweckt_nach_s", Zwischen(name + ".handgriff", name + ".geweckt"), 0, 1);
		
		PruefeWahr(name, "richtiger_Handgriff", Passt(griff, verwaltung));
		if (griff.m_iImVerlauf != EV_Handgriff.NICHT_IM_VERLAUF)
			PruefeWahr(name, "steht_im_Ueberblick", HatMassnahme(verwaltung, griff.m_iImVerlauf));
		
		Schliesse(griff, "geweckt", true);
	}
	
	//------------------------------------------------------------------------------------------------
	//! War es der Handgriff, der auf dem Schild steht? Sonst hat etwas anderes geweckt
	protected bool Passt(notnull EV_Handgriff griff, notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		ACE_Medical_VitalsComponent werte = ACE_Medical_VitalsComponent.Cast(verwaltung.GetOwner().FindComponent(ACE_Medical_VitalsComponent));
		if (!werte)
			return false;
		
		string name = griff.m_sName;
		if (name == "H3")
			return !verwaltung.EV_IstAbgebunden("LThigh");
		
		if (name == "H11")
			return !werte.IsAirwayObstructed();
		
		if (name == "H12")
			return GetLiegt(verwaltung) != m_eLageH12;
		
		if (name == "H13")
			return !werte.IsAirwayOccluded();
		
		if (name == "H14")
			return Ist("H14.massiert") || werte.IsCPRPerformed();
		
		if (griff.m_sGegenstand == EV_Handgriff.KOFFER)
			return verwaltung.EV_GetZonenzustand("LThigh") > GetBein(name) + 0.02;
		
		return m_mMit.Get(name) == FilePath.StripPath(griff.m_sGegenstand);
	}
	
	//------------------------------------------------------------------------------------------------
	protected static bool IstMassiert(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		ACE_Medical_VitalsComponent werte = ACE_Medical_VitalsComponent.Cast(verwaltung.GetOwner().FindComponent(ACE_Medical_VitalsComponent));
		return werte && werte.IsCPRPerformed();
	}
	
	//------------------------------------------------------------------------------------------------
	protected static ACE_Medical_EUnconsciousPose GetLiegt(SCR_CharacterDamageManagerComponent verwaltung)
	{
		ChimeraCharacter figur;
		if (verwaltung)
			figur = ChimeraCharacter.Cast(verwaltung.GetOwner());
		
		SCR_CharacterControllerComponent steuerung;
		if (figur)
			steuerung = SCR_CharacterControllerComponent.Cast(figur.GetCharacterController());
		
		if (!steuerung)
			return ACE_Medical_EUnconsciousPose.NONE;
		
		return steuerung.ACE_Medical_GetUnconsciousPose();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Schliesse(notnull EV_Handgriff griff, string was, bool gut)
	{
		PruefeWahr(griff.m_sName, was, gut);
		EV_Mess.Schreibe(string.Format("HAND figur=%1 wann=danach mit=%2 %3", griff.m_sName, m_mMit.Get(griff.m_sName), GetStand(Hole(griff.m_sName))));
		Merke(griff.m_sName + ".fertig");
	}
	
	//------------------------------------------------------------------------------------------------
	protected static bool HatMassnahme(notnull SCR_CharacterDamageManagerComponent verwaltung, int art)
	{
		if (!verwaltung.EV_GetVerlauf())
			return false;
		
		array<ref EV_Massnahme> massnahmen = verwaltung.EV_GetVerlauf().GetMassnahmen();
		foreach (EV_Massnahme massnahme : massnahmen)
		{
			if (massnahme.m_iArt == art || art == EV_EMassnahme.MEDIKAMENT && massnahme.IstMedikament())
				return true;
		}
		
		return false;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nur was ein Handgriff ändert und was in der Pause steht
	protected static string GetStand(SCR_CharacterDamageManagerComponent verwaltung)
	{
		if (!verwaltung)
			return "weg=1";
		
		ACE_Medical_VitalsComponent werte = ACE_Medical_VitalsComponent.Cast(verwaltung.GetOwner().FindComponent(ACE_Medical_VitalsComponent));
		ChimeraCharacter figur = ChimeraCharacter.Cast(verwaltung.GetOwner());
		SCR_CharacterControllerComponent steuerung;
		if (figur)
			steuerung = SCR_CharacterControllerComponent.Cast(figur.GetCharacterController());
		
		if (!werte || !steuerung)
			return "weg=1";
		
		int blutend = 0;
		array<HitZone> blutende = verwaltung.GetBleedingHitZones();
		if (blutende)
			blutend = blutende.Count();
		
		int massnahmen = 0;
		if (verwaltung.EV_GetVerlauf())
			massnahmen = verwaltung.EV_GetVerlauf().GetMassnahmen().Count();
		
		string text = string.Format("blutend=%1 abgebunden=%2 salz=%3 pneu=%4 spannung=%5 zunge=%6 erbrochen=%7", blutend, verwaltung.EV_IstAbgebunden("LThigh"), verwaltung.EV_HatKochsalz(),
			werte.GetPneumothoraxScale(), werte.HasTensionPneumothorax(), werte.IsAirwayObstructed(), werte.IsAirwayOccluded());
		return text + string.Format(" cpr=%1 lage=%2 liegt=%3 bein=%4 massnahmen=%5", werte.IsCPRPerformed(), steuerung.GetLifeState(), steuerung.ACE_Medical_GetUnconsciousPose(), verwaltung.EV_GetZonenzustand("LThigh"), massnahmen);
	}
}

//------------------------------------------------------------------------------------------------
//! Die Testmod wird nach der Mod geladen, deshalb steht das hier vor dem Wecken
modded class SCR_ConsumableItemComponent
{
	//------------------------------------------------------------------------------------------------
	override void ApplyItemEffect(IEntity target, IEntity user, ItemUseParameters animParams, IEntity item, bool deleteItem = true)
	{
		EV_LaufHand.BeiGegenstand(target, item);
		super.ApplyItemEffect(target, user, animParams, item, deleteItem);
	}
}

//------------------------------------------------------------------------------------------------
//! Auf dem Client: über jeder Figur, was zu tun ist. Weiß = wartet, grün = erledigt, rot = H17 ist aufgewacht, obwohl ihn niemand behandelt hat
class EV_Handschilder
{
	protected static const float HOEHE_M = 1.3;
	protected static const float GROESSE = 18;
	protected static const float SUCHE_M = 1.5;
	protected static const int WEISS = 0xFFFFFFFF;
	protected static const int GRUEN = 0xFF40FF40;
	protected static const int ROT = 0xFFFF4040;
	protected static const int GRUND = 0xA0000000;
	protected static const int VERLAUF_MS = 640000; //!< dann hat G3 auf dem Server zehn Minuten voll, der Client startet später
	
	protected ref array<ref EV_Handgriff> m_aGriffe = {};
	protected ref array<ref DebugTextWorldSpace> m_aTexte = {};
	protected ref array<int> m_aFarben = {};
	protected ref array<bool> m_aPausiert = {};
	protected SCR_CharacterDamageManagerComponent m_Gefunden;
	protected int m_iBeginnMs = System.GetTickCount();
	protected int m_iZuletztMs = System.GetTickCount();
	protected int m_iNaheMs = 0;
	
	//------------------------------------------------------------------------------------------------
	void EV_Handschilder(string lauf)
	{
		EV_Handgriff.GetListe(lauf, m_aGriffe);
		foreach (EV_Handgriff griff : m_aGriffe)
		{
			m_aTexte.Insert(null);
			m_aFarben.Insert(0);
			m_aPausiert.Insert(false);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	void Takte()
	{
		BaseWorld welt = GetGame().GetWorld();
		int seitMs = System.GetTickCount(m_iZuletztMs);
		m_iZuletztMs = System.GetTickCount();
		IEntity eigene = SCR_PlayerController.GetLocalControlledEntity();
		foreach (int nummer, EV_Handgriff griff : m_aGriffe)
		{
			vector ort = Vector(griff.m_fX, welt.GetSurfaceY(griff.m_fX, griff.m_fZ), griff.m_fZ);
			m_Gefunden = null;
			welt.QueryEntitiesBySphere(ort, SUCHE_M, Nimm, null, EQueryEntitiesFlags.DYNAMIC);
			
			bool pausiert = m_Gefunden && m_Gefunden.EV_IstEingefroren();
			if (griff.m_sName == "H17" && pausiert && eigene && vector.Distance(eigene.GetOrigin(), m_Gefunden.GetOwner().GetOrigin()) <= EV_LaufHand.NAHE_M)
				m_iNaheMs += seitMs;
			
			int farbe = WEISS;
			if (pausiert)
				m_aPausiert[nummer] = true;
			else if (m_Gefunden && m_aPausiert[nummer] && griff.m_sName == "H17")
				farbe = ROT;
			else if (m_Gefunden && m_aPausiert[nummer] && griff.m_sName.StartsWith("H"))
				farbe = GRUEN;
			
			if (griff.m_sName == "H17" && farbe == WEISS && m_iNaheMs > EV_LaufHand.NAHE_S * 1000 + 1000)
				farbe = GRUEN;
			
			if (griff.m_sName == "G3" && System.GetTickCount(m_iBeginnMs) > VERLAUF_MS)
				farbe = GRUEN;
			
			if (m_aFarben[nummer] == farbe)
				continue;
			
			m_aFarben[nummer] = farbe;
			m_aTexte[nummer] = DebugTextWorldSpace.Create(welt, griff.m_sName + "  " + griff.m_sText, DebugTextFlags.CENTER | DebugTextFlags.FACE_CAMERA, ort[0], ort[1] + HOEHE_M, ort[2], GROESSE, farbe, GRUND);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return immer true, damit die Suche weitergeht
	protected bool Nimm(IEntity gefunden)
	{
		SCR_ChimeraCharacter figur = SCR_ChimeraCharacter.Cast(gefunden);
		if (figur && GetGame().GetPlayerManager().GetPlayerIdFromControlledEntity(figur) <= 0)
			m_Gefunden = SCR_CharacterDamageManagerComponent.Cast(figur.GetDamageManager());
		
		return true;
	}
}
