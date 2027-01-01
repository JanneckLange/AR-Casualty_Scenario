//------------------------------------------------------------------------------------------------
enum EV_EMassnahme
{
	VERBAND,
	TOURNIQUET,
	RIECHSALZ,
	MEDIKAMENT //!< das erste aus ACE_Medical_EDrugType, die übrigen folgen in derselben Reihenfolge
}

//------------------------------------------------------------------------------------------------
//! Eine Zeile in der Liste der Behandlungen. Eine ganze Zahl, denn die Liste geht jede Sekunde über das Netz
class EV_Massnahme
{
	static const int HOECHSTENS = 16; //!< So viele zeigt der Überblick
	
	// Prozent vom Höhepunkt derselben Gabe
	static const int HOEHEPUNKT_AB = 90;
	static const int DEUTLICH_AB = 25;
	static const int WIRKT_AB = 10;
	
	// So nahe beieinander rechnet sich die Formel von ACE nur noch ungenau
	protected static const float GLEICHE_RATEN = 0.01;
	
	int m_iArt;              //!< EV_EMassnahme
	int m_iRegion = -1;      //!< Stelle in EV_Lage.REGIONEN, -1 ohne
	float m_fBeiS;           //!< wann im Verlauf, nur auf dem Server
	
	int m_iAlterS;
	int m_iWirkung;          //!< Prozent vom Höhepunkt, nur bei Medikamenten
	bool m_bSteigt;          //!< der Höhepunkt kommt noch
	
	//------------------------------------------------------------------------------------------------
	bool IstMedikament()
	{
		return m_iArt >= EV_EMassnahme.MEDIKAMENT;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Gleich nach der Gabe ist noch nichts zu spüren, trotzdem wirkt sie
	bool IstWirksam()
	{
		return IstMedikament() && (m_bSteigt || m_iWirkung >= WIRKT_AB);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nur auf dem Server, dort stehen die Einstellungen von ACE fest
	//! \param[in] jetztS Zeit im Verlauf
	void Berechne(float jetztS)
	{
		float alterS = Math.Max(jetztS - m_fBeiS, 0);
		m_iAlterS = alterS;
		m_iWirkung = 0;
		m_bSteigt = false;
		
		if (!IstMedikament())
			return;
		
		ACE_Medical_Medication_Settings einstellungen = ACE_SettingsHelperT<ACE_Medical_Medication_Settings>.GetModSettings();
		if (!einstellungen)
			return;
		
		ACE_Medical_PharmacokineticsConfig stoff = einstellungen.GetPharmacokineticsConfig(m_iArt - EV_EMassnahme.MEDIKAMENT);
		if (!stoff || stoff.m_fActivationRateConstant <= 0 || stoff.m_fDeactivationRateConstant <= 0)
			return;
		
		m_iWirkung = Math.Round(GetAnteil(alterS, stoff.m_fActivationRateConstant, stoff.m_fDeactivationRateConstant, m_bSteigt) * 100);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Dieselbe Kurve wie in ACE_Medical_Bolus, hier im Verhältnis zu ihrem Höhepunkt. ACE selbst zu fragen ginge in der Pause nicht: Es hielte die Gabe danach für abgelaufen
	//! \param[out] steigt der Höhepunkt kommt noch
	//! \return 1 auf dem Höhepunkt
	protected static float GetAnteil(float alterS, float anflutung, float abbau, out bool steigt)
	{
		if (Math.AbsFloat(anflutung - abbau) < anflutung * GLEICHE_RATEN)
		{
			float anteil = alterS * anflutung;
			steigt = anteil < 1;
			return anteil * ACE_Math.Exp(1 - anteil);
		}
		
		float hoehepunktS = Math.Log2(anflutung / abbau) / Math.Log2(Math.E) / (anflutung - abbau);
		steigt = alterS < hoehepunktS;
		return GetMenge(alterS, anflutung, abbau) / GetMenge(hoehepunktS, anflutung, abbau);
	}
	
	//------------------------------------------------------------------------------------------------
	protected static float GetMenge(float alterS, float anflutung, float abbau)
	{
		return ACE_Math.Exp(-abbau * alterS) - ACE_Math.Exp(-anflutung * alterS);
	}
	
	//------------------------------------------------------------------------------------------------
	int Packe()
	{
		int zahl = Math.ClampInt(m_iAlterS, 0, 65535) | (Math.ClampInt(m_iArt, 0, 15) << 16) | (Math.ClampInt(m_iRegion + 1, 0, 7) << 20) | (Math.ClampInt(m_iWirkung, 0, 127) << 23);
		if (m_bSteigt)
			zahl |= 1 << 30;
		
		return zahl;
	}
	
	//------------------------------------------------------------------------------------------------
	static EV_Massnahme Entpacke(int zahl)
	{
		EV_Massnahme massnahme = new EV_Massnahme();
		massnahme.m_iAlterS = zahl & 65535;
		massnahme.m_iArt = (zahl >> 16) & 15;
		massnahme.m_iRegion = ((zahl >> 20) & 7) - 1;
		massnahme.m_iWirkung = (zahl >> 23) & 127;
		massnahme.m_bSteigt = ((zahl >> 30) & 1) != 0;
		return massnahme;
	}
}
