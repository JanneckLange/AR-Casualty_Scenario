//------------------------------------------------------------------------------------------------
enum EV_EMerkmal
{
	TOT = 1,
	STILLSTAND = 2,
	WIRD_GEDRUECKT = 4,
	BEWUSSTLOS = 8,
	ZUNGE = 16,
	ERBROCHENES = 32,
	SPANNUNG = 64,
	EINRECHNEN = 128,
	PAUSE = 256,
	KOCHSALZ = 512,
	TUBUS = 1024,
	MASKE = 2048
}

//------------------------------------------------------------------------------------------------
enum EV_EBlutung
{
	KEINE,
	LEICHT,
	MITTEL,
	STARK
}

//------------------------------------------------------------------------------------------------
//! Was der medizinische Überblick von einer Figur zeigt, ohne ihren Verlauf. Gelesen auf dem Server, als Zahlen zum Game Master geschickt
class EV_Lage
{
	// Ab so vielen Blutpunkten je Sekunde, wie in der Körperansicht des Spiels
	protected static const float BLUTUNG_MITTEL = 10;
	protected static const float BLUTUNG_STARK = 20;
	
	protected static const int ABGEBUNDEN = 16; //!< in der Zahl einer Wunde: Stufe, Blutung mal 4, abgebunden
	protected static const int KOPFZAHLEN = 10; //!< So viele Zahlen stehen vor dem Stand
	
	//! So, wie verbunden und abgebunden wird
	static const ref array<ECharacterHitZoneGroup> REGIONEN = {ECharacterHitZoneGroup.HEAD, ECharacterHitZoneGroup.UPPERTORSO, ECharacterHitZoneGroup.LOWERTORSO, ECharacterHitZoneGroup.LEFTARM, ECharacterHitZoneGroup.RIGHTARM, ECharacterHitZoneGroup.LEFTLEG, ECharacterHitZoneGroup.RIGHTLEG};
	
	ref EV_Stand m_Stand;
	int m_iMerkmale;           //!< EV_EMerkmal
	int m_iGehirn;             //!< Prozent
	int m_iSchmerz;
	int m_iPneumothorax;
	int m_iWeckAbstandM;       //!< 0: nur von Hand
	int m_iFaktor;             //!< 10 heißt zehnmal langsamer
	int m_iTotSeitS;           //!< -1: lebt oder unbekannt
	int m_iAufgenommen;        //!< Stände im Verlauf, 0: es gibt keinen
	int m_iStandAlterMS;
	int m_iWeggefallen;        //!< Behandlungen, die es gab und die nicht mehr in der Liste stehen
	ref array<ref EV_Massnahme> m_aMassnahmen = {}; //!< die älteste zuerst
	protected ref array<int> m_aWunden = {};   //!< in der Reihenfolge von EV_Fensterwerte.ZONEN
	protected ref array<int> m_aRegionen = {}; //!< in der Reihenfolge von REGIONEN. Wie eine Wunde, dazu ihre Anzahl mal 32
	
	//------------------------------------------------------------------------------------------------
	static EV_Lage Lies(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		EV_Lage lage = new EV_Lage();
		lage.m_Stand = EV_Stand.Lies(verwaltung);
		lage.m_iMerkmale = LiesMerkmale(verwaltung);
		lage.m_iGehirn = Math.Round(verwaltung.EV_GetGehirn() * 100);
		lage.m_iSchmerz = Math.Round(verwaltung.EV_GetSchmerz() * 100);
		lage.m_iPneumothorax = Math.Round(verwaltung.EV_GetPneumothorax() * 100);
		lage.m_iWeckAbstandM = Math.Ceil(verwaltung.EV_GetWeckRadius());
		lage.m_iFaktor = Math.Round(1 / Math.Max(verwaltung.EV_GetZeitfaktorWach(), 0.001));
		lage.m_iTotSeitS = -1;
		
		EV_Verlauf verlauf = verwaltung.EV_GetVerlauf();
		if (verlauf)
		{
			lage.m_iTotSeitS = verlauf.GetTotSeitS();
			lage.m_iAufgenommen = verlauf.GetAufgenommen();
			lage.m_iStandAlterMS = verlauf.GetSeitStandS() * 1000;
			lage.m_iWeggefallen = verlauf.GetWeggefallen();
			lage.m_aMassnahmen = verlauf.GetMassnahmen();
		}
		
		foreach (string zone : EV_Fensterwerte.ZONEN)
		{
			lage.m_aWunden.Insert(LiesWunde(verwaltung, zone));
		}
		
		foreach (ECharacterHitZoneGroup region : REGIONEN)
		{
			lage.m_aRegionen.Insert(LiesRegion(verwaltung, region, lage.m_aWunden));
		}
		
		return lage;
	}
	
	//------------------------------------------------------------------------------------------------
	array<int> Packe()
	{
		array<int> zahlen = {m_iMerkmale, m_iGehirn, m_iSchmerz, m_iPneumothorax, m_iWeckAbstandM, m_iFaktor, m_iTotSeitS, m_iAufgenommen, m_iStandAlterMS, m_iWeggefallen};
		m_Stand.Packe(zahlen);
		zahlen.InsertAll(m_aRegionen);
		zahlen.InsertAll(m_aWunden);
		foreach (EV_Massnahme massnahme : m_aMassnahmen)
		{
			zahlen.Insert(massnahme.Packe());
		}
		
		return zahlen;
	}
	
	//------------------------------------------------------------------------------------------------
	static EV_Lage Entpacke(notnull array<int> zahlen)
	{
		EV_Lage lage = new EV_Lage();
		lage.m_iMerkmale = zahlen[0];
		lage.m_iGehirn = zahlen[1];
		lage.m_iSchmerz = zahlen[2];
		lage.m_iPneumothorax = zahlen[3];
		lage.m_iWeckAbstandM = zahlen[4];
		lage.m_iFaktor = zahlen[5];
		lage.m_iTotSeitS = zahlen[6];
		lage.m_iAufgenommen = zahlen[7];
		lage.m_iStandAlterMS = zahlen[8];
		lage.m_iWeggefallen = zahlen[9];
		lage.m_Stand = EV_Stand.Entpacke(zahlen, KOPFZAHLEN);
		
		int ersteRegion = KOPFZAHLEN + EV_Stand.ZAHLEN;
		int ersteWunde = ersteRegion + REGIONEN.Count();
		int ersteMassnahme = ersteWunde + EV_Fensterwerte.ZONEN.Count();
		for (int i = ersteRegion; i < zahlen.Count(); i++)
		{
			if (i < ersteWunde)
				lage.m_aRegionen.Insert(zahlen[i]);
			else if (i < ersteMassnahme)
				lage.m_aWunden.Insert(zahlen[i]);
			else
				lage.m_aMassnahmen.Insert(EV_Massnahme.Entpacke(zahlen[i]));
		}
		
		return lage;
	}
	
	//------------------------------------------------------------------------------------------------
	bool Hat(EV_EMerkmal merkmal)
	{
		return (m_iMerkmale & merkmal) != 0;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] nr Stelle in EV_Fensterwerte.ZONEN
	EV_EWundstufe GetWundstufe(int nr)
	{
		return m_aWunden[nr] & 3;
	}
	
	//------------------------------------------------------------------------------------------------
	EV_EBlutung GetBlutung(int nr)
	{
		return (m_aWunden[nr] >> 2) & 3;
	}
	
	//------------------------------------------------------------------------------------------------
	bool IstAbgebunden(int nr)
	{
		return (m_aWunden[nr] & ABGEBUNDEN) != 0;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] nr Stelle in REGIONEN
	//! \return die schwerste Wunde der Region
	EV_EWundstufe GetRegionStufe(int nr)
	{
		return m_aRegionen[nr] & 3;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return was die Region zusammen verliert
	EV_EBlutung GetRegionBlutung(int nr)
	{
		return (m_aRegionen[nr] >> 2) & 3;
	}
	
	//------------------------------------------------------------------------------------------------
	bool IstRegionAbgebunden(int nr)
	{
		return (m_aRegionen[nr] & ABGEBUNDEN) != 0;
	}
	
	//------------------------------------------------------------------------------------------------
	int GetRegionWunden(int nr)
	{
		return m_aRegionen[nr] >> 5;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ohne Wunde und Befund. Schmerz klingt in ACE bis zu 15 min nach und zählt nicht
	bool IstUnverletzt()
	{
		if (m_iMerkmale != 0 || m_iFaktor > 1)
			return false;
		
		if (m_Stand.m_iBlut < 100 || m_iPneumothorax > 0 || m_iGehirn < 100)
			return false;
		
		foreach (int wunde : m_aWunden)
		{
			if (wunde != 0)
				return false;
		}
		
		// Ein Tourniquet kann an einem heilen Bein geblieben sein
		foreach (int region : m_aRegionen)
		{
			if (region != 0)
				return false;
		}
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Mindestens ein Medikament wirkt noch
	bool HatWirksames()
	{
		if (Hat(EV_EMerkmal.TOT))
			return false;
		
		foreach (EV_Massnahme massnahme : m_aMassnahmen)
		{
			if (massnahme.IstWirksam())
				return true;
		}
		
		return false;
	}
	
	//------------------------------------------------------------------------------------------------
	protected static int LiesMerkmale(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		int merkmale = LiesAngelegtes(verwaltung);
		if (verwaltung.GetState() == EDamageState.DESTROYED)
			merkmale |= EV_EMerkmal.TOT;
		
		if (verwaltung.EV_IstBewusstlos())
			merkmale |= EV_EMerkmal.BEWUSSTLOS;
		
		if (verwaltung.EV_IstZungeVerlegt())
			merkmale |= EV_EMerkmal.ZUNGE;
		
		if (verwaltung.EV_HatErbrochen())
			merkmale |= EV_EMerkmal.ERBROCHENES;
		
		if (verwaltung.EV_HatSpannungspneumothorax())
			merkmale |= EV_EMerkmal.SPANNUNG;
		
		if (verwaltung.EV_IstBeimEinrechnen())
			merkmale |= EV_EMerkmal.EINRECHNEN;
		
		if (verwaltung.EV_BleibtPausiert())
			merkmale |= EV_EMerkmal.PAUSE;
		
		if (verwaltung.EV_HatStillstand())
			merkmale |= EV_EMerkmal.STILLSTAND;
		
		ACE_Medical_VitalsComponent werte = verwaltung.EV_GetVitalwerte();
		if (werte && werte.IsCPRPerformed())
			merkmale |= EV_EMerkmal.WIRD_GEDRUECKT;
		
		return merkmale;
	}
	
	//------------------------------------------------------------------------------------------------
	protected static int LiesAngelegtes(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		int merkmale = 0;
		if (verwaltung.EV_HatKochsalz())
			merkmale |= EV_EMerkmal.KOCHSALZ;
		
		ACE_EquipmentStorageComponent ausruestung = ACE_EquipmentStorageComponent.Cast(verwaltung.GetOwner().FindComponent(ACE_EquipmentStorageComponent));
		if (!ausruestung)
			return merkmale;
		
		if (ausruestung.IsSlotOccupied(ACE_EEquipementSlot.LARYNGEAL_TUBE))
			merkmale |= EV_EMerkmal.TUBUS;
		
		if (ausruestung.IsSlotOccupied(ACE_EEquipementSlot.OXYGEN_MASK))
			merkmale |= EV_EMerkmal.MASKE;
		
		return merkmale;
	}
	
	//------------------------------------------------------------------------------------------------
	protected static int LiesWunde(notnull SCR_CharacterDamageManagerComponent verwaltung, string zone)
	{
		// Auch ein Kratzer gehört in die Liste. Im Fenster stünde er noch auf "keine".
		// Die Leistenschlagader blutet in ACE über die Hüfte, auch wenn die selbst heil ist
		float zustand = verwaltung.EV_GetZonenzustand(zone);
		float rate = verwaltung.EV_GetBlutung(zone);
		int stufe = EV_Fensterwerte.StufeVon(zustand);
		if (stufe == EV_EWundstufe.KEINE && (zustand < 1 || rate > 0))
			stufe = EV_EWundstufe.LEICHT;
		
		int blutung = GetBlutungsstufe(rate);
		int wunde = stufe | (blutung << 2);
		if (stufe != EV_EWundstufe.KEINE && verwaltung.EV_IstAbgebunden(zone))
			wunde |= ABGEBUNDEN;
		
		return wunde;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] wunden in der Reihenfolge von EV_Fensterwerte.ZONEN
	protected static int LiesRegion(notnull SCR_CharacterDamageManagerComponent verwaltung, ECharacterHitZoneGroup region, notnull array<int> wunden)
	{
		int schwerste = EV_EWundstufe.KEINE;
		int anzahl = 0;
		float rate = 0;
		
		foreach (int i, string zone : EV_Fensterwerte.ZONEN)
		{
			int stufe = wunden[i] & 3;
			if (stufe == EV_EWundstufe.KEINE || verwaltung.EV_GetRegion(zone) != region)
				continue;
			
			anzahl++;
			schwerste = Math.Max(schwerste, stufe);
			rate += verwaltung.EV_GetBlutung(zone);
		}
		
		int abgebunden = 0;
		if (verwaltung.GetGroupTourniquetted(region))
			abgebunden = ABGEBUNDEN;
		
		int blutung = GetBlutungsstufe(rate);
		return schwerste | (blutung << 2) | abgebunden | (anzahl << 5);
	}
	
	//------------------------------------------------------------------------------------------------
	protected static EV_EBlutung GetBlutungsstufe(float rate)
	{
		if (rate >= BLUTUNG_STARK)
			return EV_EBlutung.STARK;
		
		if (rate >= BLUTUNG_MITTEL)
			return EV_EBlutung.MITTEL;
		
		if (rate > 0)
			return EV_EBlutung.LEICHT;
		
		return EV_EBlutung.KEINE;
	}
}
