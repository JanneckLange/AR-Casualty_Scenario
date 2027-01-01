//------------------------------------------------------------------------------------------------
//! Die Workbench speichert diese Namen in den Missionen: nie umbenennen
enum EV_EPausenwahl
{
	NONE,     //!< keine Pause
	DISTANCE, //!< bis ein Spieler nah genug ist
	TREATMENT //!< bis zur ersten Behandlung, Abstand weckt nicht
}

//------------------------------------------------------------------------------------------------
//! Wie es mit einem Verwundeten weitergeht, sobald sein Fall gesetzt ist: Pause und Tempo.
//! Für Marker, Szenario-Aktionen und Massenlagen. In Skripten mit Standard() beginnen, ein leeres Objekt hat keine Vorgaben
[BaseContainerProps()]
class EV_Ablauf
{
	protected static const float FAKTOR_STANDARD = 10;
	
	[Attribute("1", UIWidgets.ComboBox, "In der Pause liegt der Verwundete, und alle Werte stehen. NONE: keine Pause. DISTANCE: bis ein Spieler nah genug ist. TREATMENT: bis zur ersten Behandlung, egal wie nah jemand ist. Behandlung, neuer Schaden, die Aktion Wecken und Skripte beenden jede Pause. Spieler werden nie pausiert", enums: ParamEnumArray.FromEnum(EV_EPausenwahl))]
	EV_EPausenwahl m_ePause;
	
	[Attribute("5", UIWidgets.Slider, "So nah muss ein Spieler kommen, in Metern. Gilt nur mit DISTANCE", "1 50 1")]
	float m_fAbstandM;
	
	[Attribute("0", UIWidgets.CheckBox, "Nach der Pause verlangsamt, bis zum ersten Verband oder Tourniquet")]
	bool m_bVerlangsamung;
	
	[Attribute("10", UIWidgets.Slider, "So viel langsamer läuft die Zeit. Gilt nur mit Verlangsamung", "2 50 1")]
	float m_fFaktor;
	
	//------------------------------------------------------------------------------------------------
	//! Pause, bis ein Spieler auf 5 m herankommt, danach normal
	static EV_Ablauf Standard()
	{
		EV_Ablauf ablauf = new EV_Ablauf();
		ablauf.m_ePause = EV_EPausenwahl.DISTANCE;
		ablauf.m_fAbstandM = EV_Verwundung.WECKRADIUS_VORLAGE_M;
		ablauf.m_bVerlangsamung = false;
		ablauf.m_fFaktor = FAKTOR_STANDARD;
		return ablauf;
	}
	
	//------------------------------------------------------------------------------------------------
	EV_Ablauf Kopiere()
	{
		EV_Ablauf kopie = new EV_Ablauf();
		kopie.m_ePause = m_ePause;
		kopie.m_fAbstandM = m_fAbstandM;
		kopie.m_bVerlangsamung = m_bVerlangsamung;
		kopie.m_fFaktor = m_fFaktor;
		return kopie;
	}
	
	//------------------------------------------------------------------------------------------------
	void WendeAn(notnull EV_Verwundung verwundung)
	{
		verwundung.m_bPause = m_ePause != EV_EPausenwahl.NONE;
		verwundung.m_bPauseNurNpc = true;
		if (!verwundung.m_bPause)
			verwundung.m_fEinrechnenS = EV_Verwundung.EINRECHNEN_OHNE_PAUSE_S;
		
		verwundung.m_fWeckRadiusM = 0;
		if (m_ePause == EV_EPausenwahl.DISTANCE)
			verwundung.m_fWeckRadiusM = Math.Max(m_fAbstandM, 1);
		
		verwundung.m_fZeitfaktor = 1;
		if (m_bVerlangsamung)
			verwundung.m_fZeitfaktor = 1 / Math.Max(m_fFaktor, 1);
	}
}
