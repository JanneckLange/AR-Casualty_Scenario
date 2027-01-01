//------------------------------------------------------------------------------------------------
//! Die Werte einer Figur zu einem Zeitpunkt, gerundet wie angezeigt. Zwei ganze Zahlen, denn der ganze Verlauf geht über das Netz
class EV_Stand
{
	static const int ZAHLEN = 2;
	
	int m_iBlut;        //!< Prozent wie im Regler des Spiels, 0 ist tot
	int m_iPuls;
	int m_iSystolisch;  //!< mmHg
	int m_iDiastolisch;
	int m_iSaettigung;
	int m_iAtmung;
	bool m_bKochsalz;
	bool m_bCpr;
	
	//------------------------------------------------------------------------------------------------
	//! Nur auf dem Server, ACE schickt die meisten Werte nicht von sich aus
	static EV_Stand Lies(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		EV_Stand stand = new EV_Stand();
		HitZone blut = verwaltung.GetBloodHitZone();
		if (blut)
			stand.m_iBlut = EV_Fensterwerte.BlutProzent(blut.GetHealthScaled(), blut.GetDamageStateThreshold(ECharacterBloodState.DESTROYED));
		
		stand.m_bKochsalz = verwaltung.EV_HatKochsalz();
		
		ACE_Medical_VitalsComponent werte = verwaltung.EV_GetVitalwerte();
		if (!werte)
			return stand;
		
		Tuple2<float, float> druck = werte.GetBloodPressures();
		stand.m_iPuls = Math.Round(werte.GetHeartRate());
		stand.m_iDiastolisch = Math.Round(druck.param1 * ACE_PhysicalConstants.KPA2MMHG);
		stand.m_iSystolisch = Math.Round(druck.param2 * ACE_PhysicalConstants.KPA2MMHG);
		stand.m_iSaettigung = Math.Round(werte.GetSpO2());
		stand.m_iAtmung = Math.Round(werte.GetRespiratoryRate());
		stand.m_bCpr = werte.IsCPRPerformed();
		return stand;
	}
	
	//------------------------------------------------------------------------------------------------
	void Packe(notnull array<int> ziel)
	{
		ziel.Insert(Begrenze(m_iBlut, 127) | (Begrenze(m_iPuls, 255) << 7) | (Begrenze(m_iSystolisch, 255) << 15) | (Begrenze(m_iDiastolisch, 255) << 23));
		
		int laeuft = 0;
		if (m_bKochsalz)
			laeuft |= 1;
		
		if (m_bCpr)
			laeuft |= 2;
		
		ziel.Insert(Begrenze(m_iSaettigung, 127) | (Begrenze(m_iAtmung, 127) << 7) | (laeuft << 14));
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] ab erste der beiden Zahlen
	static EV_Stand Entpacke(notnull array<int> quelle, int ab)
	{
		int erste = quelle[ab];
		int zweite = quelle[ab + 1];
		
		EV_Stand stand = new EV_Stand();
		stand.m_iBlut = erste & 127;
		stand.m_iPuls = (erste >> 7) & 255;
		stand.m_iSystolisch = (erste >> 15) & 255;
		stand.m_iDiastolisch = (erste >> 23) & 255;
		stand.m_iSaettigung = zweite & 127;
		stand.m_iAtmung = (zweite >> 7) & 127;
		stand.m_bKochsalz = ((zweite >> 14) & 1) != 0;
		stand.m_bCpr = ((zweite >> 15) & 1) != 0;
		return stand;
	}
	
	//------------------------------------------------------------------------------------------------
	protected static int Begrenze(int wert, int hoechstens)
	{
		return Math.ClampInt(wert, 0, hoechstens);
	}
}

//------------------------------------------------------------------------------------------------
//! Die letzten 10 min einer Figur, alle 5 s ein Stand, dazu ihre Behandlungen. Zeit in der Pause zählt nicht. Nur auf dem Server
class EV_Verlauf
{
	static const int ABSTAND_S = 5;
	static const int STAENDE_MAX = 121; //!< 10 min
	
	protected ref array<int> m_aStaende = {};
	protected int m_iAufgenommen = 0;         //!< auch die schon wieder verworfenen
	protected float m_fSeitStandS = ABSTAND_S; //!< der erste Stand kommt mit dem nächsten Takt
	protected ref array<ref EV_Massnahme> m_aMassnahmen = {}; //!< die älteste zuerst
	protected int m_iWeggefallen = 0;
	protected float m_fZeitS = 0;             //!< seit Beginn des Verlaufs, wie ACE bei den Medikamenten ohne Verlangsamung
	protected bool m_bBeendet = false;
	protected int m_iTodMS;                   //!< echte Zeit
	
	//------------------------------------------------------------------------------------------------
	void Zaehle(notnull SCR_CharacterDamageManagerComponent verwaltung, float dauerS)
	{
		m_fZeitS += dauerS;
		m_fSeitStandS += dauerS;
		if (m_fSeitStandS < ABSTAND_S)
			return;
		
		// Der Rest zählt weiter, sonst wären es über 10 min einige Stände zu wenig
		m_fSeitStandS = Math.Min(m_fSeitStandS - ABSTAND_S, ABSTAND_S);
		NimmAuf(verwaltung);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] art EV_EMassnahme
	//! \param[in] region Stelle in EV_Lage.REGIONEN, -1 ohne
	void Merke(int art, int region)
	{
		if (m_bBeendet)
			return;
		
		EV_Massnahme massnahme = new EV_Massnahme();
		massnahme.m_iArt = art;
		massnahme.m_iRegion = region;
		massnahme.m_fBeiS = m_fZeitS;
		m_aMassnahmen.Insert(massnahme);
		
		while (m_aMassnahmen.Count() > EV_Massnahme.HOECHSTENS)
		{
			m_aMassnahmen.RemoveOrdered(FindeEntbehrliche());
			m_iWeggefallen++;
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return die älteste zuerst. Bei Toten zählt ihr Alter bis zum Tod
	array<ref EV_Massnahme> GetMassnahmen()
	{
		foreach (EV_Massnahme massnahme : m_aMassnahmen)
		{
			massnahme.Berechne(m_fZeitS);
		}
		
		return m_aMassnahmen;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Was es gab, aber nicht mehr in der Liste steht
	int GetWeggefallen()
	{
		return m_iWeggefallen;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Zuerst Riechsalz, dann Verbände, dann Medikamente ohne Wirkung. Sonst das Älteste
	protected int FindeEntbehrliche()
	{
		int nr = FindeAelteste(EV_EMassnahme.RIECHSALZ);
		if (nr < 0)
			nr = FindeAelteste(EV_EMassnahme.VERBAND);
		
		if (nr >= 0)
			return nr;
		
		array<ref EV_Massnahme> massnahmen = GetMassnahmen();
		foreach (int i, EV_Massnahme massnahme : massnahmen)
		{
			if (massnahme.IstMedikament() && !massnahme.IstWirksam())
				return i;
		}
		
		return 0;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return -1, wenn es keine dieser Art gibt
	protected int FindeAelteste(EV_EMassnahme art)
	{
		foreach (int i, EV_Massnahme massnahme : m_aMassnahmen)
		{
			if (massnahme.m_iArt == art)
				return i;
		}
		
		return -1;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Die Figur stirbt gerade, ihre Werte stehen noch
	void Beende(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		if (m_bBeendet)
			return;
		
		NimmAuf(verwaltung);
		m_bBeendet = true;
		m_fSeitStandS = 0;
		m_iTodMS = System.GetTickCount();
	}
	
	//------------------------------------------------------------------------------------------------
	bool IstBeendet()
	{
		return m_bBeendet;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return -1, solange die Figur lebt
	int GetTotSeitS()
	{
		if (!m_bBeendet)
			return -1;
		
		return System.GetTickCount(m_iTodMS) / 1000;
	}
	
	//------------------------------------------------------------------------------------------------
	int GetAufgenommen()
	{
		return m_iAufgenommen;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Alter des jüngsten Stands
	float GetSeitStandS()
	{
		return m_fSeitStandS;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] bekannt so viele wurden schon geschickt
	//! \return gepackt, der älteste zuerst
	array<int> GetStaendeSeit(int bekannt)
	{
		// Mehr bekannt als aufgenommen: Die Figur wurde geheilt und hat einen neuen Verlauf
		if (bekannt > m_iAufgenommen)
			bekannt = 0;
		
		int neu = Math.ClampInt(m_iAufgenommen - bekannt, 0, m_aStaende.Count() / EV_Stand.ZAHLEN);
		array<int> staende = {};
		for (int i = m_aStaende.Count() - neu * EV_Stand.ZAHLEN; i < m_aStaende.Count(); i++)
		{
			staende.Insert(m_aStaende[i]);
		}
		
		return staende;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void NimmAuf(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		EV_Stand.Lies(verwaltung).Packe(m_aStaende);
		m_iAufgenommen++;
		
		while (m_aStaende.Count() > STAENDE_MAX * EV_Stand.ZAHLEN)
		{
			m_aStaende.RemoveOrdered(0);
		}
	}
}
