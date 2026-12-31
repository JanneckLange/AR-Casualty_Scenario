//------------------------------------------------------------------------------------------------
//! Ein Fall: was an einer Figur gesetzt werden soll. Was hier nicht gesetzt ist, bleibt an der Figur unverändert.
class EV_Verwundung
{
	static const float UNVERAENDERT = -1;
	static const float WUNDE_LEICHT = 0.8;
	static const float WUNDE_MITTEL = 0.6;
	static const float WUNDE_SCHWER = 0.3;
	static const float WUNDE_MINDESTENS = 0.1; //!< Eine zerstörte Zone an Kopf, Brust oder Bauch tötet den NPC
	
	protected ref map<string, float> m_mWunden = new map<string, float>();
	
	bool m_bVorherHeilen = false;
	float m_fBlut = UNVERAENDERT;           //!< 0 bis 1
	float m_fPneumothorax = UNVERAENDERT;   //!< 0 bis 1
	bool m_bSpannungspneumothorax = false;  //!< wirkt nur zusammen mit m_fPneumothorax über 0
	float m_fSchmerz = UNVERAENDERT;        //!< 0 = keiner, 1 = stärkster
	bool m_bBewusstlos = false;
	
	bool m_bAtemwegSetzen = false;          //!< sonst gelten die Werte, die die Figur vorher hatte
	bool m_bZungeVerlegt = false;
	bool m_bErbrochenes = false;
	
	bool m_bTot = false;                    //!< Bekommt nur Wunden und Blutverlust und ist dann tot. Keine Pause, die Figur wird nicht aufgeräumt
	
	bool m_bPause = false;
	bool m_bPauseNurNpc = false;            //!< so bei Vorlagen: Spieler werden nicht pausiert
	float m_fWeckRadiusM = 0;               //!< So nah muss ein Spieler kommen, damit die Pause endet. 0 = nur Skript oder Behandlung wecken
	float m_fZeitfaktor = 1;                //!< gilt, sobald die Figur nicht pausiert: 1 = normal, 0.1 = zehnmal langsamer
	float m_fEinrechnenS = 60;              //!< so lange stellt ACE Puls, Druck und Sättigung ein, während alles andere steht. Mindestens 5
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] zone Name der Trefferzone, zum Beispiel "LThigh"
	//! \param[in] zustand 1 = heil, 0.8 leicht, 0.6 mittel, 0.3 schwer
	void SetzeWunde(string zone, float zustand)
	{
		m_mWunden.Set(zone, Math.Clamp(zustand, WUNDE_MINDESTENS, 1));
	}
	
	//------------------------------------------------------------------------------------------------
	map<string, float> GetWunden()
	{
		return m_mWunden;
	}
}
