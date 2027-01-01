//------------------------------------------------------------------------------------------------
enum EV_EBefehl
{
	WECKEN,
	PAUSIEREN,          //!< Wert: Weckradius in m
	FAKTOR,             //!< Wert: Zeitfaktor
	HEILEN,             //!< FullHeal von außen, wie ein Game Master
	GEGENSTAND,         //!< Text: Prefab, Zone: wo
	TREFFER,            //!< Wert: Schaden, Zone: wo, Text: Art (leer = KINETIC)
	BRAND,              //!< Wert: Schaden je s, 5 s lang, Zone: wo
	WESTE,              //!< Wert: Schaden, wie ein Treffer in die Weste
	ZONE,               //!< nur ausgeben, Zone: wo
	BEWUSSTLOS,         //!< ForceUnconsciousness, wie das Spiel bei einem Zusammenstoß
	AUFWACHEN,
	RUECKEN,            //!< auf den Rücken drehen, wie der Handgriff von ACE
	ATEMWEG_FREI,
	CPR,                //!< Wert: 1 = beginnen, 0 = aufhören
	SPERRZEIT,          //!< Wert: restliche Sperrzeit nach dem Erbrechen in s
	SPIELER_HIN,        //!< Wert: Abstand zur Figur in m
	SPIELER_WEG,
	SPIELER_BEWUSSTLOS,
	HINLEGEN,           //!< Vergleich zur Mod: nur SetStanceChange
	HALTUNG_ZWANG,      //!< Vergleich zur Mod: ForceStance
	KI_AUS
}

//------------------------------------------------------------------------------------------------
//! Ein Eintrag im Zeitplan einer Figur
class EV_Befehl
{
	EV_EBefehl m_eArt;
	float m_fNachS;
	float m_fWert;
	string m_sText;
	string m_sZone;
	bool m_bAbBeginn = false;           //!< Zeit ab dem Setzen, sonst ab dem Ende des Einrechnens
	
	//------------------------------------------------------------------------------------------------
	void EV_Befehl(float nachS, EV_EBefehl art, float wert = 0, string text = "", string zone = "")
	{
		m_fNachS = nachS;
		m_eArt = art;
		m_fWert = wert;
		m_sText = text;
		m_sZone = zone;
	}
}

//------------------------------------------------------------------------------------------------
//! Eine Figur des Messlaufs mit ihrem Fall und ihrem Zeitplan
class EV_Messfigur
{
	string m_sName;
	ref EV_Verwundung m_Fall;           //!< leer = Vergleichsfigur, gesetzt nur mit Aufrufen von Spiel und ACE
	bool m_bWecken = false;             //!< am Ende der Pause
	bool m_bNeueWunde = false;          //!< nach einem Drittel der Pause
	bool m_bInfusionSofort = false;
	bool m_bInfusionSpaeter = false;    //!< nach einem Fünftel der Pausendauer
	bool m_bAtemwegFreimachen = false;  //!< nach vier Fünfteln der Pausendauer
	bool m_bAtemwegFreihalten = false;
	ref EV_Verwundung m_ZweiterFall;    //!< wird später auf dieselbe Figur gesetzt
	float m_fZweiterNachS;              //!< ab dem ersten Setzen
	
	// Ab Schritt 2
	ref array<ref EV_Befehl> m_aBefehle = {};
	ResourceName m_sPrefab;             //!< leer = Schütze
	bool m_bEigenerPlatz = false;
	vector m_vPlatz;                    //!< relativ zum Messlauf
	bool m_bKiAn = false;               //!< Vergleichsfigur mit laufender KI
	bool m_bZusatz = false;             //!< zweite Messzeile: Haltung, KI, Weg, Medikament, Kleidung, Sperrzeit
	vector m_vStartOrt;
	float m_fWegMaxM = 0;
	bool m_bVerschwunden = false;
	
	IEntity m_Figur;
	SCR_CharacterDamageManagerComponent m_Verwaltung;
	SCR_CharacterControllerComponent m_Steuerung;
	ACE_Medical_VitalsComponent m_Werte;
	float m_fStart = -1;                //!< Spielzeit in s, ab hier zählt T
	float m_fGeweckt = -1;
	bool m_bTot = false;
	
	protected static const float SPAETESTENS_S = 30;
	protected ref map<string, string> m_mZuletzt = new map<string, string>();
	protected ref map<string, float> m_mZuletztUm = new map<string, float>();
	
	//------------------------------------------------------------------------------------------------
	void EV_Messfigur(string name, EV_Verwundung fall = null)
	{
		m_sName = name;
		m_Fall = fall;
	}
	
	//------------------------------------------------------------------------------------------------
	EV_Befehl Dann(float nachS, EV_EBefehl art, float wert = 0, string text = "", string zone = "")
	{
		EV_Befehl befehl = new EV_Befehl(nachS, art, wert, text, zone);
		m_aBefehle.Insert(befehl);
		return befehl;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Hält das Log lesbar: Messwerte, die stehen bleiben, kommen nur alle 30 s
	//! \param[in] art der Messzeile
	bool IstNeu(string art, string werte, float jetzt)
	{
		if (m_mZuletzt.Contains(art) && m_mZuletzt.Get(art) == werte && jetzt - m_mZuletztUm.Get(art) < SPAETESTENS_S)
			return false;
		
		m_mZuletzt.Set(art, werte);
		m_mZuletztUm.Set(art, jetzt);
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	void SetzePlatz(float x, float z)
	{
		m_bEigenerPlatz = true;
		m_vPlatz = Vector(x, 0, z);
	}
}
