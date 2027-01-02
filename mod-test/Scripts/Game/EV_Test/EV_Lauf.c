//------------------------------------------------------------------------------------------------
//! Ein Lauf aus schritte/5_mehrspieler/plan.md, Abschnitt 6. Arbeitet nur auf dem Server, EV_Netzlauf ist der Rahmen: Uhr, Figuren, Anfang und Ende.
//! Gerechnet wird in Sekunden seit dem Beginn des Laufs, mit der echten Uhr. Ergebnisse stehen als PRUEF im Log: ist, soll, erlaubt, gut
class EV_Lauf
{
	protected static const ResourceName SCHUETZE = "{26A9756790131354}Prefabs/Characters/Factions/BLUFOR/US_Army/Character_US_Rifleman.et";
	protected static const ResourceName VERBAND = "{A81F501D3EF6F38E}Prefabs/Items/Medicine/FieldDressing_01/FieldDressing_US_01.et";
	protected static const ResourceName TOURNIQUET = "{D70216B1B2889129}Prefabs/Items/Medicine/Tourniquet_01/Tourniquet_US_01.et";
	protected static const ResourceName KOCHSALZ = "{00E36F41CA310E2A}Prefabs/Items/Medicine/SalineBag_01/SalineBag_US_01.et";
	protected static const ResourceName PFLASTER = "{79379D4E43B29B88}Prefabs/Items/Medicine/ChestSeal/ACE_Medical_ChestSeal.et";
	protected static const float TOD_OBERSCHENKEL_S = 82; //!< nach dem Wecken, gemessen in Schritt 2
	protected static const float EINRECHNEN_KURZ_S = 5;
	
	protected EV_Netzlauf m_Rahmen;
	protected string m_sVariante;
	protected int m_iBeginnMs;
	protected float m_fJetztS = 0;
	protected bool m_bFertig = false;
	protected ref map<string, float> m_mMarken = new map<string, float>(); //!< was wann geschah
	
	//------------------------------------------------------------------------------------------------
	//! Alle Läufe eines Starts. Was sich nicht stört, läuft nebeneinander
	//! \return leer, wenn es den Lauf nicht gibt
	static void Erzeuge(string name, notnull out array<ref EV_Lauf> laeufe)
	{
		switch (name)
		{
			case "netz":
			{
				laeufe.Insert(new EV_LaufNetz());
				laeufe.Insert(new EV_LaufNachhol());
				break;
			}
			
			case "nachhol": laeufe.Insert(new EV_LaufNachhol()); break;
			case "herz": laeufe.Insert(new EV_LaufHerz()); break;
			case "spielstand": laeufe.Insert(new EV_LaufSpielstand()); break;
			case "leistung": laeufe.Insert(new EV_LaufLeistung()); break;
			case "erste": laeufe.Insert(new EV_LaufErste()); break;
			case "lage": laeufe.Insert(new EV_LaufLage()); break;
			case "dauer": laeufe.Insert(new EV_LaufDauer()); break;
			case "fern": laeufe.Insert(new EV_LaufFern()); break;
			case "hand": laeufe.Insert(new EV_LaufHand()); break;
			case "meister": laeufe.Insert(new EV_LaufMeister()); break;
			case "griff": laeufe.Insert(new EV_LaufGriff()); break;
			case "koerper": laeufe.Insert(new EV_LaufKoerper()); break;
			case "zonen": laeufe.Insert(new EV_LaufZonen()); break;
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return false, wenn der Aufbau misslingt. Dann endet der Lauf mit FEHLER
	bool Beginne(notnull EV_Netzlauf rahmen, string variante)
	{
		m_Rahmen = rahmen;
		m_sVariante = variante;
		m_iBeginnMs = System.GetTickCount();
		return StelleAuf();
	}
	
	//------------------------------------------------------------------------------------------------
	void Takte(int jetztMs)
	{
		if (m_bFertig)
			return;
		
		m_fJetztS = (jetztMs - m_iBeginnMs) * 0.001;
		Ablauf();
	}
	
	//------------------------------------------------------------------------------------------------
	bool IstFertig()
	{
		return m_bFertig;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Vom Rahmen: N3.geweckt, N3.tot
	void Merke(string marke)
	{
		if (!m_mMarken.Contains(marke))
			m_mMarken.Set(marke, (System.GetTickCount() - m_iBeginnMs) * 0.001);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Für Marken, die schon beim Vorbereiten entstanden sind
	protected void Vergiss(string marke)
	{
		m_mMarken.Remove(marke);
	}
	
	//------------------------------------------------------------------------------------------------
	float GetHoechstensS()
	{
		return 420;
	}
	
	//------------------------------------------------------------------------------------------------
	//! false = der Lauf ruft den Client später selbst
	bool BrauchtClientSofort()
	{
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	protected bool StelleAuf()
	{
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Viermal je Sekunde
	protected void Ablauf()
	{
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return nur beim ersten Aufruf true
	protected bool Einmal(string marke)
	{
		if (m_mMarken.Contains(marke))
			return false;
		
		Merke(marke);
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	protected bool Ist(string marke)
	{
		return m_mMarken.Contains(marke);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return true, sobald die Marke so lange her ist
	protected bool Seit(string marke, float dauerS)
	{
		return m_mMarken.Contains(marke) && m_fJetztS - m_mMarken.Get(marke) >= dauerS;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Sekunden von der ersten bis zur zweiten Marke, -999 wenn eine fehlt
	protected float Zwischen(string von, string bis)
	{
		if (!m_mMarken.Contains(von) || !m_mMarken.Contains(bis))
			return -999;
		
		return m_mMarken.Get(bis) - m_mMarken.Get(von);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Pruefe(string fall, string was, float ist, float soll, float erlaubt)
	{
		bool gut = Math.AbsFloat(ist - soll) <= erlaubt + 0.0001;
		EV_Mess.Schreibe(string.Format("PRUEF fall=%1 was=%2 ist=%3 soll=%4 erlaubt=%5 gut=%6 s=%7", fall, was, ist, soll, erlaubt, gut, m_fJetztS));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void PruefeWahr(string fall, string was, bool ist, bool soll = true)
	{
		EV_Mess.Schreibe(string.Format("PRUEF fall=%1 was=%2 ist=%3 soll=%4 erlaubt=0 gut=%5 s=%6", fall, was, ist, soll, ist == soll, m_fJetztS));
	}
	
	//------------------------------------------------------------------------------------------------
	protected EV_Verwundung Fall(string vorlage, float einrechnenS = EINRECHNEN_KURZ_S, bool pause = true)
	{
		EV_Verwundung fall = EV_Verwundung.AusVorlage(vorlage);
		if (!fall)
			return null;
		
		fall.m_fEinrechnenS = einrechnenS;
		fall.m_bPause = pause;
		return fall;
	}
	
	//------------------------------------------------------------------------------------------------
	protected SCR_CharacterDamageManagerComponent StelleHin(string name, float x, float z)
	{
		return m_Rahmen.StelleHin(name, Vector(x, 0, z));
	}
	
	//------------------------------------------------------------------------------------------------
	protected SCR_CharacterDamageManagerComponent Hole(string name)
	{
		return m_Rahmen.GetVerwaltung(name);
	}
	
	//------------------------------------------------------------------------------------------------
	protected IEntity HoleFigur(string name)
	{
		SCR_CharacterDamageManagerComponent verwaltung = Hole(name);
		if (!verwaltung)
			return null;
		
		return verwaltung.GetOwner();
	}
	
	//------------------------------------------------------------------------------------------------
	protected bool Verwunde(string name, float x, float z, EV_Verwundung fall)
	{
		SCR_CharacterDamageManagerComponent verwaltung = StelleHin(name, x, z);
		return fall && verwaltung && EV_Verwundete.Setze(verwaltung.GetOwner(), fall);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Dieselben Wunden und derselbe Blutstand wie die Vorlage, aber nur mit Aufrufen von Spiel und ACE
	static bool VerwundeOhneMod(SCR_CharacterDamageManagerComponent verwaltung, string vorlage)
	{
		EV_Verwundung fall = EV_Verwundung.AusVorlage(vorlage);
		if (!verwaltung || !fall || !verwaltung.GetBloodHitZone())
			return false;
		
		foreach (string name, float zustand : fall.GetWunden())
		{
			SCR_CharacterHitZone zone = SCR_CharacterHitZone.Cast(verwaltung.GetHitZoneByName(name));
			if (!zone)
				return false;
			
			zone.SetHealthScaled(zustand);
			verwaltung.AddBleedingEffectOnHitZone(zone);
		}
		
		if (fall.m_fBlut != EV_Verwundung.UNVERAENDERT)
			verwaltung.GetBloodHitZone().SetHealthScaled(fall.m_fBlut);
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Derselbe Aufruf wie am Ende der Animation eines Spielers
	protected bool Benutze(string patient, string helfer, ResourceName prefab, string zonenname)
	{
		SCR_CharacterDamageManagerComponent verwaltung = Hole(patient);
		IEntity sanitaeter = HoleFigur(helfer);
		if (!verwaltung || !sanitaeter)
			return false;
		
		EntitySpawnParams angaben = new EntitySpawnParams();
		angaben.TransformMode = ETransformMode.WORLD;
		Math3D.MatrixIdentity4(angaben.Transform);
		angaben.Transform[3] = verwaltung.GetOwner().GetOrigin() + vector.Up;
		
		IEntity gegenstand = GetGame().SpawnEntityPrefab(Resource.Load(prefab), GetGame().GetWorld(), angaben);
		SCR_CharacterHitZone zone = SCR_CharacterHitZone.Cast(verwaltung.GetHitZoneByName(zonenname));
		SCR_ConsumableItemComponent wirkung;
		if (gegenstand)
			wirkung = SCR_ConsumableItemComponent.Cast(gegenstand.FindComponent(SCR_ConsumableItemComponent));
		
		if (!wirkung || !wirkung.GetConsumableEffect() || !zone)
		{
			EV_Mess.Schreibe("FEHLER Gegenstand ohne Wirkung: " + prefab, LogLevel.ERROR);
			return false;
		}
		
		ItemUseParameters nutzung = new ItemUseParameters();
		nutzung.SetEntity(gegenstand);
		nutzung.SetIntParam(verwaltung.FindAssociatedBandagingBodyPart(zone.GetHitZoneGroup()));
		
		float vorher = verwaltung.EV_GetZeitfaktor();
		wirkung.ApplyItemEffect(verwaltung.GetOwner(), sanitaeter, nutzung, gegenstand, wirkung.GetConsumableEffect().GetDeleteOnUse());
		EV_Mess.Schreibe(string.Format("BEHANDELT figur=%1 mit=%2 faktor_vorher=%3 faktor=%4 blutung=%5 abgebunden=%6", patient, FilePath.StripPath(prefab), vorher,
			verwaltung.EV_GetZeitfaktor(), verwaltung.GetBloodHitZone().GetTotalBleedingAmount(), verwaltung.EV_IstAbgebunden(zonenname)));
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nur die Bewegung im Inventar: So kommt es auf dem Server an, wenn ein Spieler an einem anderen Rechner das Tourniquet anlegt
	protected bool LegeTourniquetUeberInventar(string patient, string helfer, string zonenname)
	{
		SCR_CharacterDamageManagerComponent verwaltung = Hole(patient);
		IEntity sanitaeter = HoleFigur(helfer);
		if (!verwaltung || !sanitaeter)
			return false;
		
		SCR_CharacterHitZone zone = SCR_CharacterHitZone.Cast(verwaltung.GetHitZoneByName(zonenname));
		SCR_TourniquetStorageComponent ablage = SCR_TourniquetStorageComponent.Cast(sanitaeter.FindComponent(SCR_TourniquetStorageComponent));
		if (!zone || !ablage)
			return false;
		
		EntitySpawnParams angaben = new EntitySpawnParams();
		angaben.TransformMode = ETransformMode.WORLD;
		Math3D.MatrixIdentity4(angaben.Transform);
		angaben.Transform[3] = verwaltung.GetOwner().GetOrigin() + vector.Up;
		IEntity tourniquet = GetGame().SpawnEntityPrefab(Resource.Load(TOURNIQUET), GetGame().GetWorld(), angaben);
		if (!tourniquet)
			return false;
		
		ablage.AddTourniquetToSlot(verwaltung.GetOwner(), zone.GetHitZoneGroup(), tourniquet);
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Aus dem Steckplatz am Körper, so wie es am Ende des Abnehmens geschieht
	protected bool NimmTourniquetAb(string patient)
	{
		IEntity figur = HoleFigur(patient);
		if (!figur)
			return false;
		
		SCR_TourniquetStorageComponent ablage = SCR_TourniquetStorageComponent.Cast(figur.FindComponent(SCR_TourniquetStorageComponent));
		SCR_InventoryStorageManagerComponent inventar = SCR_InventoryStorageManagerComponent.Cast(figur.FindComponent(SCR_InventoryStorageManagerComponent));
		if (!ablage || !inventar)
			return false;
		
		for (int i = 0; i < ablage.GetSlotsCount(); i++)
		{
			InventoryStorageSlot platz = ablage.GetSlot(i);
			if (platz && platz.GetAttachedEntity())
				return inventar.TryRemoveItemFromStorage(platz.GetAttachedEntity(), ablage);
		}
		
		return false;
	}
	
	//------------------------------------------------------------------------------------------------
	protected static int GetLage(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		ChimeraCharacter figur = ChimeraCharacter.Cast(verwaltung.GetOwner());
		if (!figur || !figur.GetCharacterController())
			return -1;
		
		return figur.GetCharacterController().GetLifeState();
	}
	
	//------------------------------------------------------------------------------------------------
	protected static int GetHaltung(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		ChimeraCharacter figur = ChimeraCharacter.Cast(verwaltung.GetOwner());
		if (!figur || !figur.GetCharacterController())
			return -1;
		
		return figur.GetCharacterController().GetStance();
	}
	
	//------------------------------------------------------------------------------------------------
	protected static bool IstKiAn(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		AIControlComponent ki = AIControlComponent.Cast(verwaltung.GetOwner().FindComponent(AIControlComponent));
		return ki && ki.IsAIActivated();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Zone:Zustand, mit Komma getrennt, - ohne Wunde
	protected static string GetWunden(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		string wunden;
		array<HitZone> zonen = {};
		verwaltung.GetPhysicalHitZones(zonen);
		foreach (HitZone zone : zonen)
		{
			if (!zone || zone.GetHealthScaled() >= 0.995)
				continue;
			
			if (!wunden.IsEmpty())
				wunden += ",";
			
			wunden += zone.GetName() + ":" + zone.GetHealthScaled().ToString(-1, 2);
		}
		
		if (wunden.IsEmpty())
			return "-";
		
		return wunden;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Welche Vorlage trägt die Figur? Von denen, deren Wunden alle da sind, gilt die mit den meisten: Beim Umfallen kann eine dazukommen
	//! \return leer, wenn keine passt
	protected static EV_Vorlage FindeVorlage(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		EV_Vorlage beste;
		array<EV_Vorlage> vorlagen = {};
		EV_VorlagenListe.GetInstance().GetVorlagen(vorlagen);
		foreach (EV_Vorlage vorlage : vorlagen)
		{
			if (!vorlage.m_aWunden || beste && beste.m_aWunden.Count() >= vorlage.m_aWunden.Count())
				continue;
			
			bool passt = true;
			foreach (EV_VorlagenWunde wunde : vorlage.m_aWunden)
			{
				if (Math.AbsFloat(verwaltung.EV_GetZonenzustand(wunde.m_sZone) - wunde.m_fZustand) > 0.02)
					passt = false;
			}
			
			if (passt)
				beste = vorlage;
		}
		
		return beste;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Zahl je Klasse T1, T2, T3, T4, Tote wie "4/6/10/2/3"
	protected void PruefeKlassen(string fall, notnull array<IEntity> figuren, string soll)
	{
		array<int> zahlen = {0, 0, 0, 0, 0};
		array<EV_ESichtungsklasse> klassen = {EV_ESichtungsklasse.T1, EV_ESichtungsklasse.T2, EV_ESichtungsklasse.T3, EV_ESichtungsklasse.T4, EV_ESichtungsklasse.TOT};
		int ohne = 0;
		foreach (IEntity figur : figuren)
		{
			SCR_ChimeraCharacter charakter = SCR_ChimeraCharacter.Cast(figur);
			if (!charakter)
				continue;
			
			EV_Vorlage vorlage = FindeVorlage(SCR_CharacterDamageManagerComponent.Cast(charakter.GetDamageManager()));
			int stelle = -1;
			if (vorlage)
				stelle = klassen.Find(vorlage.m_eKlasse);
			
			if (stelle < 0)
				ohne++;
			else
				zahlen[stelle] = zahlen[stelle] + 1;
		}
		
		string ist = string.Format("%1/%2/%3/%4/%5", zahlen[0], zahlen[1], zahlen[2], zahlen[3], zahlen[4]);
		EV_Mess.Schreibe(string.Format("PRUEF fall=%1 was=klassen ist=%2 soll=%3 erlaubt=0 gut=%4 ohne_vorlage=%5", fall, ist, soll, ist == soll, ohne));
	}
	
	//------------------------------------------------------------------------------------------------
	protected static void SchreibeZustand(string wann, string name, SCR_CharacterDamageManagerComponent verwaltung)
	{
		if (!verwaltung || !verwaltung.GetBloodHitZone())
		{
			EV_Mess.Schreibe(string.Format("ZUSTAND wann=%1 figur=%2 da=0", wann, name));
			return;
		}
		
		vector ort = verwaltung.GetOwner().GetOrigin();
		string text = string.Format("ZUSTAND wann=%1 figur=%2 da=1 faktor=%3 eintrag=%4 lage=%5 haltung=%6 ki=%7 blut=%8 blutung=%9", wann, name, verwaltung.EV_GetZeitfaktor(), verwaltung.EV_IstVerwundeter(),
			GetLage(verwaltung), GetHaltung(verwaltung), IstKiAn(verwaltung), verwaltung.EV_GetBlut(), verwaltung.GetBloodHitZone().GetTotalBleedingAmount());
		text += string.Format(" wunden=%1 bein_abgebunden=%2 salz=%3 pneu=%4 spannung=%5 schmerz=%6 zunge=%7 x=%8 z=%9", GetWunden(verwaltung), verwaltung.EV_IstAbgebunden("LThigh"), verwaltung.EV_HatKochsalz(),
			verwaltung.EV_GetPneumothorax(), verwaltung.EV_HatSpannungspneumothorax(), verwaltung.EV_GetSchmerz(), verwaltung.EV_IstZungeVerlegt(), ort[0], ort[2]);
		EV_Mess.Schreibe(text);
	}
}

//------------------------------------------------------------------------------------------------
//! Zählt die Bilder des eigenen Programms: je Sekunde eine Zeile BILD, dazu LANG für jedes lange Bild.
//! Die Dauer misst die Uhr in ganzen Millisekunden, die Verteilung kommt aus der Zeitscheibe, die feiner ist, aber bei 0,1 s endet (V29)
class EV_Bildzaehler
{
	protected static const int ZEILE_MS = 1000;
	protected static const int LANG_MS = 25;
	protected static const float STUFE_MS = 0.25;
	
	protected string m_sRolle;
	protected int m_iSeitMs = 0;
	protected int m_iLetztesMs = 0;
	protected int m_iAnzahl = 0;
	protected int m_iLaengstesMs = 0;
	protected ref map<int, int> m_mStufen = new map<int, int>();
	
	//------------------------------------------------------------------------------------------------
	void EV_Bildzaehler(string rolle)
	{
		m_sRolle = rolle;
	}
	
	//------------------------------------------------------------------------------------------------
	void Zaehle(int jetztMs, float timeSlice)
	{
		if (m_iSeitMs == 0)
		{
			m_iSeitMs = jetztMs;
			m_iLetztesMs = jetztMs;
			return;
		}
		
		int dauerMs = jetztMs - m_iLetztesMs;
		m_iLetztesMs = jetztMs;
		m_iAnzahl++;
		m_iLaengstesMs = Math.Max(m_iLaengstesMs, dauerMs);
		int stufe = Math.Floor(timeSlice * 1000 / STUFE_MS);
		m_mStufen.Set(stufe, m_mStufen.Get(stufe) + 1);
		if (dauerMs >= LANG_MS)
			EV_Mess.Schreibe(string.Format("LANG rolle=%1 ms=%2", m_sRolle, dauerMs));
		
		if (jetztMs - m_iSeitMs < ZEILE_MS)
			return;
		
		string stufen;
		foreach (int nummer, int anzahl : m_mStufen)
		{
			if (!stufen.IsEmpty())
				stufen += ",";
			
			stufen += string.Format("%1:%2", nummer, anzahl);
		}
		
		EV_Mess.Schreibe(string.Format("BILD rolle=%1 n=%2 ms=%3 max=%4 stufen=%5", m_sRolle, m_iAnzahl, jetztMs - m_iSeitMs, m_iLaengstesMs, stufen));
		m_iSeitMs = jetztMs;
		m_iAnzahl = 0;
		m_iLaengstesMs = 0;
		m_mStufen.Clear();
	}
}
