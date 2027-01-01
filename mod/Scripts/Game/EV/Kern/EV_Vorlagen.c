//------------------------------------------------------------------------------------------------
//! Sichtungsklasse nach NATO. Nur eine Auswahlhilfe: An der Figur steht sie nicht, gesichtet wird nach Befund
enum EV_ESichtungsklasse
{
	T1,
	T2,
	T3,
	T4,
	TOT
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseContainerCustomTitleField("m_sZone")]
class EV_VorlagenWunde
{
	[Attribute("LThigh", UIWidgets.EditBox, "Trefferzone: Head Neck Chest Abdomen Hips LArm RArm LForearm RForearm LHand RHand LThigh RThigh LCalf RCalf LFoot RFoot")]
	string m_sZone;
	
	[Attribute("0.8", UIWidgets.Slider, "Zustand der Zone: 0.8 leicht, 0.6 mittel, 0.3 schwer. Je kleiner, desto stärker die Blutung", "0.1 1 0.05")]
	float m_fZustand;
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseContainerCustomTitleField("m_sKennung")]
class EV_Vorlage
{
	[Attribute("", UIWidgets.EditBox, "Name für Skripte und Missionen, ohne Leerzeichen, darf nur einmal vorkommen")]
	string m_sKennung;
	
	[Attribute("", UIWidgets.EditBox, "Name in der Auswahl")]
	string m_sTitel;
	
	[Attribute("0", UIWidgets.ComboBox, "Sichtungsklasse, nur als Auswahlhilfe", enums: ParamEnumArray.FromEnum(EV_ESichtungsklasse))]
	EV_ESichtungsklasse m_eKlasse;
	
	[Attribute(desc: "Wunden, jede blutet")]
	ref array<ref EV_VorlagenWunde> m_aWunden;
	
	[Attribute("1", UIWidgets.Slider, "Blut: 1 = voll, 0.75 = ein Viertel verloren. Unter 0.27 stirbt der Verwundete sofort", "0.27 1 0.01")]
	float m_fBlut;
	
	[Attribute("0", UIWidgets.Slider, "Pneumothorax: 0 = keiner, 0.22 = beginnend, 0.85 = Endstadium", "0 0.85 0.01")]
	float m_fPneumothorax;
	
	[Attribute("0", UIWidgets.CheckBox, "Spannungspneumothorax, wirkt nur zusammen mit einem Pneumothorax über 0")]
	bool m_bSpannungspneumothorax;
	
	[Attribute("0", UIWidgets.CheckBox, "Atemweg durch die Zunge verlegt")]
	bool m_bZungeVerlegt;
	
	[Attribute("0", UIWidgets.CheckBox, "Atemweg durch Erbrochenes verlegt")]
	bool m_bErbrochenes;
	
	[Attribute("0", UIWidgets.CheckBox, "Bewusstlos. ACE lässt ihn später selbst aufwachen, wenn sein Zustand es zulässt")]
	bool m_bBewusstlos;
	
	[Attribute("0", UIWidgets.Slider, "Schmerz: 0 = keiner, ab 0,2 spürbar, ab 0,67 am stärksten", "0 1 0.05")]
	float m_fSchmerz;
	
	[Attribute("0", UIWidgets.CheckBox, "Tot. Die Figur hat die Wunden, bleibt liegen und wird nicht aufgeräumt")]
	bool m_bTot;
}

//------------------------------------------------------------------------------------------------
//! Die Fälle aus Configs/EV/Vorlagen.conf. Eigene Fälle: dort ergänzen oder die Datei in einer Mission überschreiben.
[BaseContainerProps(configRoot: true)]
class EV_VorlagenListe
{
	static const ResourceName DATEI = "{A33B1571160A50FD}Configs/EV/Vorlagen.conf";
	
	[Attribute(desc: "Fälle")]
	protected ref array<ref EV_Vorlage> m_aVorlagen;
	
	[Attribute(desc: "Voreinstellung der Verteilung: gilt für Massenlagen ohne eigene und für den Eintrag Gemischt beim Game Master")]
	protected ref EV_Verteilung m_Verteilung;
	
	protected static ref EV_VorlagenListe s_Liste;
	
	//------------------------------------------------------------------------------------------------
	//! \return null, wenn die Datei fehlt oder nicht lesbar ist
	static EV_VorlagenListe GetInstance()
	{
		if (!s_Liste)
			s_Liste = SCR_ConfigHelperT<EV_VorlagenListe>.GetConfigObject(DATEI);
		
		if (!s_Liste)
			EV_Log.MeldeFehler("Vorlagen nicht lesbar: " + DATEI);
		
		return s_Liste;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return null, wenn es die Vorlage nicht gibt
	EV_Vorlage Finde(string kennung)
	{
		foreach (EV_Vorlage vorlage : m_aVorlagen)
		{
			if (vorlage.m_sKennung == kennung)
				return vorlage;
		}
		
		return null;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Zum Lesen. Wer sie ändern will, nimmt EV_Verteilung.Standard()
	//! \return null, wenn in der Datei keine steht
	EV_Verteilung GetVerteilung()
	{
		return m_Verteilung;
	}
	
	//------------------------------------------------------------------------------------------------
	void GetVorlagen(notnull out array<EV_Vorlage> vorlagen)
	{
		vorlagen.Clear();
		foreach (EV_Vorlage vorlage : m_aVorlagen)
		{
			vorlagen.Insert(vorlage);
		}
	}
}
