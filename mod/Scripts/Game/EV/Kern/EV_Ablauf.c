//------------------------------------------------------------------------------------------------
enum EV_EPausenwahl
{
	KEINE,
	BIS_SPIELER,
	BIS_HAND
}

//------------------------------------------------------------------------------------------------
//! Wie es mit einem Verwundeten weitergeht, sobald sein Fall gesetzt ist: Pause und Tempo.
//! Für Marker, Szenario-Aktionen und Massenlagen. In Skripten mit Standard() beginnen, ein leeres Objekt hat keine Vorgaben
[BaseContainerProps()]
class EV_Ablauf
{
	protected static const float FAKTOR_STANDARD = 10;
	
	[Attribute("1", UIWidgets.ComboBox, "Pause: Die Werte stehen, der Verwundete liegt. Spieler werden nie pausiert", enums: { ParamEnum("nein", "0"), ParamEnum("bis ein Spieler näher kommt", "1"), ParamEnum("bis von Hand geweckt", "2") })]
	EV_EPausenwahl m_ePause;
	
	[Attribute("5", UIWidgets.Slider, "So nah muss ein Spieler kommen, in Metern. Gilt nur, wenn ein Spieler wecken soll", "1 50 1")]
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
		ablauf.m_ePause = EV_EPausenwahl.BIS_SPIELER;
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
		verwundung.m_bPause = m_ePause != EV_EPausenwahl.KEINE;
		verwundung.m_bPauseNurNpc = true;
		if (!verwundung.m_bPause)
			verwundung.m_fEinrechnenS = EV_Verwundung.EINRECHNEN_OHNE_PAUSE_S;
		
		verwundung.m_fWeckRadiusM = 0;
		if (m_ePause == EV_EPausenwahl.BIS_SPIELER)
			verwundung.m_fWeckRadiusM = Math.Max(m_fAbstandM, 1);
		
		verwundung.m_fZeitfaktor = 1;
		if (m_bVerlangsamung)
			verwundung.m_fZeitfaktor = 1 / Math.Max(m_fFaktor, 1);
	}
}
