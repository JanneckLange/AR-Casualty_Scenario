//------------------------------------------------------------------------------------------------
//! Ein Fall: was an einer Figur gesetzt werden soll. Was hier nicht gesetzt ist, bleibt an der Figur unverändert.
class EV_Verwundung
{
	static const float UNVERAENDERT = -1;
	static const float WECKRADIUS_VORLAGE_M = 5;
	static const float WUNDE_LEICHT = 0.8;
	static const float WUNDE_MITTEL = 0.6;
	static const float WUNDE_SCHWER = 0.3;
	static const float EINRECHNEN_OHNE_PAUSE_S = 5; //!< So lange fällt die Figur um. Länger still zu stehen passt nur zum Auffinden
	static const float WUNDE_MINDESTENS = 0.1; //!< Eine zerstörte Zone an Kopf, Brust oder Bauch tötet den NPC
	
	// Ein neues Feld gehört auch in Kopiere
	protected ref map<string, float> m_mWunden = new map<string, float>();
	
	bool m_bVorherHeilen = false;
	float m_fBlut = UNVERAENDERT;           //!< 0 bis 1
	float m_fPneumothorax = UNVERAENDERT;   //!< 0 bis 1
	bool m_bSpannungspneumothorax = false;  //!< wirkt nur zusammen mit m_fPneumothorax über 0
	float m_fSchmerz = UNVERAENDERT;        //!< 0 = keiner, ab 0,2 spürbar, ab 0,67 am stärksten
	bool m_bBewusstlos = false;
	
	bool m_bAtemwegSetzen = false;          //!< sonst gelten die Werte, die die Figur vorher hatte
	bool m_bZungeVerlegt = false;
	bool m_bErbrochenes = false;
	
	bool m_bTot = false;                    //!< Bekommt nur Wunden und Blutverlust und ist dann tot. Keine Pause, die Figur wird nicht aufgeräumt
	
	bool m_bPause = false;
	bool m_bPauseNurNpc = false;            //!< so bei Vorlagen: Spieler werden nicht pausiert
	float m_fWeckRadiusM = 0;               //!< So nah muss ein Spieler kommen, damit die Pause endet. 0 = nur Skript, Behandlung oder zugefügter Schaden wecken
	float m_fZeitfaktor = 1;                //!< gilt, sobald die Figur nicht pausiert: 1 = normal, 0.1 = zehnmal langsamer
	float m_fEinrechnenS = 60;              //!< so lange stellt ACE Puls, Druck und Sättigung ein, während alles andere steht. Mindestens 5
	
	//------------------------------------------------------------------------------------------------
	//! Ein fertiger Fall: heilt zuerst alles, setzt dann seine Werte und pausiert, bis ein Spieler auf 5 m herankommt.
	//! Spieler werden nicht pausiert. Alle Felder lassen sich danach noch ändern.
	//! \param[in] kennung zum Beispiel "T1_Oberschenkel", siehe Configs/EV/Vorlagen.conf
	//! \return null, wenn es die Vorlage nicht gibt
	static EV_Verwundung AusVorlage(string kennung)
	{
		EV_VorlagenListe liste = EV_VorlagenListe.GetInstance();
		if (!liste)
			return null;
		
		EV_Vorlage vorlage = liste.Finde(kennung);
		if (!vorlage)
		{
			EV_Log.Warne(string.Format("Vorlage '%1' gibt es nicht", kennung));
			return null;
		}
		
		return AusFall(vorlage);
	}
	
	//------------------------------------------------------------------------------------------------
	EV_Verwundung Kopiere()
	{
		EV_Verwundung kopie = new EV_Verwundung();
		foreach (string zone, float zustand : m_mWunden)
		{
			kopie.m_mWunden.Set(zone, zustand);
		}
		
		kopie.m_bVorherHeilen = m_bVorherHeilen;
		kopie.m_fBlut = m_fBlut;
		kopie.m_fPneumothorax = m_fPneumothorax;
		kopie.m_bSpannungspneumothorax = m_bSpannungspneumothorax;
		kopie.m_fSchmerz = m_fSchmerz;
		kopie.m_bBewusstlos = m_bBewusstlos;
		kopie.m_bAtemwegSetzen = m_bAtemwegSetzen;
		kopie.m_bZungeVerlegt = m_bZungeVerlegt;
		kopie.m_bErbrochenes = m_bErbrochenes;
		kopie.m_bTot = m_bTot;
		kopie.m_bPause = m_bPause;
		kopie.m_bPauseNurNpc = m_bPauseNurNpc;
		kopie.m_fWeckRadiusM = m_fWeckRadiusM;
		kopie.m_fZeitfaktor = m_fZeitfaktor;
		kopie.m_fEinrechnenS = m_fEinrechnenS;
		return kopie;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Wie AusVorlage, nur mit einem eigenen Fall, der nicht in Vorlagen.conf steht
	static EV_Verwundung AusFall(notnull EV_Vorlage vorlage)
	{
		EV_Verwundung verwundung = new EV_Verwundung();
		verwundung.m_bVorherHeilen = true;
		verwundung.m_bPause = true;
		verwundung.m_bPauseNurNpc = true;
		verwundung.m_fWeckRadiusM = WECKRADIUS_VORLAGE_M;
		
		if (vorlage.m_aWunden)
		{
			foreach (EV_VorlagenWunde wunde : vorlage.m_aWunden)
			{
				verwundung.SetzeWunde(wunde.m_sZone, wunde.m_fZustand);
			}
		}
		
		verwundung.m_fBlut = vorlage.m_fBlut;
		verwundung.m_fPneumothorax = vorlage.m_fPneumothorax;
		verwundung.m_bSpannungspneumothorax = vorlage.m_bSpannungspneumothorax;
		verwundung.m_fSchmerz = vorlage.m_fSchmerz;
		verwundung.m_bBewusstlos = vorlage.m_bBewusstlos;
		verwundung.m_bAtemwegSetzen = true;
		verwundung.m_bZungeVerlegt = vorlage.m_bZungeVerlegt;
		verwundung.m_bErbrochenes = vorlage.m_bErbrochenes;
		verwundung.m_bTot = vorlage.m_bTot;
		return verwundung;
	}
	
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
