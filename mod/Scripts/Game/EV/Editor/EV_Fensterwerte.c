//------------------------------------------------------------------------------------------------
//! Die Felder des Fensters außer den Wunden. Blut steht im Regler des Spiels
enum EV_EFeld
{
	VORLAGE,
	TOT,
	PAUSE,
	ABSTAND,
	VERLANGSAMUNG,
	FAKTOR,
	PNEUMOTHORAX,
	SPANNUNG,
	ZUNGE,
	ERBROCHENES,
	BEWUSSTLOS,
	SCHMERZ
}

//------------------------------------------------------------------------------------------------
enum EV_EWundstufe
{
	KEINE,
	LEICHT,
	MITTEL,
	SCHWER
}

//------------------------------------------------------------------------------------------------
//! Übersetzt zwischen Figur, Vorlage und den Zahlen im Fenster.
//! Alles ist auf die Schritte der Felder gerundet: Das Spiel hielte einen krummen Wert schon für geändert
class EV_Fensterwerte
{
	static const ref array<string> ZONEN = {"Head", "Neck", "Chest", "Abdomen", "Hips", "LArm", "RArm", "LForearm", "RForearm", "LHand", "RHand", "LThigh", "RThigh", "LCalf", "RCalf", "LFoot", "RFoot"};
	static const float SPANNUNG_PNEUMOTHORAX = 22; //!< Prozent. Ohne Pneumothorax gibt es keine Spannung
	
	protected static const int ABSTAND_MAX_M = 50;
	protected static const int FAKTOR_STANDARD = 10;
	protected static const int FAKTOR_MAX = 50;
	protected static const int PNEUMOTHORAX_MAX = 85;
	protected static const int SCHMERZ_SCHRITT = 5;
	
	//------------------------------------------------------------------------------------------------
	//! Wird ein Spieler in der Spielerliste ausgewählt, kommt sein Stellvertreter an, nicht seine Figur
	//! \return null, wenn dahinter keine Figur steht
	static SCR_CharacterDamageManagerComponent GetVerwaltung(Managed item, bool auchTote = false)
	{
		SCR_EditableEntityComponent eintrag = SCR_EditableEntityComponent.Cast(item);
		SCR_EditablePlayerDelegateComponent stellvertreter = SCR_EditablePlayerDelegateComponent.Cast(item);
		if (stellvertreter)
			eintrag = stellvertreter.GetControlledEntity();
		
		if (!eintrag)
			return null;
		
		SCR_ChimeraCharacter figur = SCR_ChimeraCharacter.Cast(eintrag.GetOwner());
		if (!figur)
			return null;
		
		SCR_CharacterDamageManagerComponent verwaltung = SCR_CharacterDamageManagerComponent.Cast(figur.GetDamageManager());
		if (!verwaltung || (!auchTote && verwaltung.GetState() == EDamageState.DESTROYED))
			return null;
		
		return verwaltung;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Was an der Figur gerade gilt. [0] ist der Wert des Felds.
	//! Die Vorlage trägt in [1] und [2] die Blutmenge und die Todesgrenze der Figur mit, beides braucht der Hinweis im Fenster
	static vector Lies(notnull SCR_CharacterDamageManagerComponent verwaltung, EV_EFeld feld)
	{
		switch (feld)
		{
			case EV_EFeld.VORLAGE:
				return LiesVorlage(verwaltung);
			
			case EV_EFeld.PAUSE:
				return Wert(LiesPause(verwaltung));
			
			case EV_EFeld.ABSTAND:
			{
				float radius = verwaltung.EV_GetWeckRadius();
				if (radius <= 0)
					radius = EV_Verwundung.WECKRADIUS_VORLAGE_M;
				
				return Wert(Math.Clamp(Math.Round(radius), 1, ABSTAND_MAX_M));
			}
			
			case EV_EFeld.VERLANGSAMUNG:
				return Wert(verwaltung.EV_GetZeitfaktorWach() < 1);
			
			case EV_EFeld.FAKTOR:
			{
				float faktor = verwaltung.EV_GetZeitfaktorWach();
				if (faktor <= 0 || faktor >= 1)
					return Wert(FAKTOR_STANDARD);
				
				return Wert(Math.Clamp(Math.Round(1 / faktor), 2, FAKTOR_MAX));
			}
			
			case EV_EFeld.PNEUMOTHORAX:
				return Wert(PneumothoraxProzent(verwaltung.EV_GetPneumothorax()));
			
			case EV_EFeld.SPANNUNG:
				return Wert(verwaltung.EV_HatSpannungspneumothorax());
			
			case EV_EFeld.ZUNGE:
				return Wert(verwaltung.EV_IstZungeVerlegt());
			
			case EV_EFeld.ERBROCHENES:
				return Wert(verwaltung.EV_HatErbrochen());
			
			case EV_EFeld.BEWUSSTLOS:
				return Wert(verwaltung.EV_IstBewusstlos());
			
			case EV_EFeld.SCHMERZ:
				return Wert(SchmerzProzent(verwaltung.EV_GetSchmerz()));
		}
		
		return vector.Zero; // TOT: Tote haben kein Fenster
	}
	
	//------------------------------------------------------------------------------------------------
	//! Was eine Vorlage in das Feld einträgt
	static vector AusVorlage(notnull EV_Vorlage vorlage, EV_EFeld feld)
	{
		switch (feld)
		{
			case EV_EFeld.TOT:
				return Wert(vorlage.m_bTot);
			
			case EV_EFeld.PAUSE:
			{
				if (vorlage.m_bTot)
					return vector.Zero;
				
				return Wert(EV_EPausenwahl.BIS_SPIELER);
			}
			
			case EV_EFeld.ABSTAND:
				return Wert(EV_Verwundung.WECKRADIUS_VORLAGE_M);
			
			case EV_EFeld.FAKTOR:
				return Wert(FAKTOR_STANDARD);
			
			case EV_EFeld.PNEUMOTHORAX:
				return Wert(PneumothoraxProzent(vorlage.m_fPneumothorax));
			
			case EV_EFeld.SPANNUNG:
				return Wert(vorlage.m_bSpannungspneumothorax);
			
			case EV_EFeld.ZUNGE:
				return Wert(vorlage.m_bZungeVerlegt);
			
			case EV_EFeld.ERBROCHENES:
				return Wert(vorlage.m_bErbrochenes);
			
			case EV_EFeld.BEWUSSTLOS:
				return Wert(vorlage.m_bBewusstlos);
			
			case EV_EFeld.SCHMERZ:
				return Wert(SchmerzProzent(vorlage.m_fSchmerz));
		}
		
		return vector.Zero; // VERLANGSAMUNG: Vorlagen laufen nach dem Wecken normal
	}
	
	//------------------------------------------------------------------------------------------------
	//! Zustand der Zone in der Vorlage, 1 = unverletzt
	static float ZoneAusVorlage(notnull EV_Vorlage vorlage, string zone)
	{
		foreach (EV_VorlagenWunde wunde : vorlage.m_aWunden)
		{
			if (wunde.m_sZone == zone)
				return wunde.m_fZustand;
		}
		
		return 1;
	}
	
	//------------------------------------------------------------------------------------------------
	static EV_EWundstufe StufeVon(float zustand)
	{
		if (zustand > 0.9)
			return EV_EWundstufe.KEINE;
		
		if (zustand > 0.7)
			return EV_EWundstufe.LEICHT;
		
		if (zustand > 0.45)
			return EV_EWundstufe.MITTEL;
		
		return EV_EWundstufe.SCHWER;
	}
	
	//------------------------------------------------------------------------------------------------
	static float ZustandVon(EV_EWundstufe stufe)
	{
		switch (stufe)
		{
			case EV_EWundstufe.LEICHT:
				return EV_Verwundung.WUNDE_LEICHT;
			
			case EV_EWundstufe.MITTEL:
				return EV_Verwundung.WUNDE_MITTEL;
			
			case EV_EWundstufe.SCHWER:
				return EV_Verwundung.WUNDE_SCHWER;
		}
		
		return 1;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Der Blutregler des Spiels zählt ab der Todesgrenze: 0 ist tot
	//! \param[in] blut Füllstand 0 bis 1
	static float BlutProzent(float blut, float todesgrenze)
	{
		return Math.Round(Math.Clamp(Math.InverseLerp(todesgrenze, 1, blut), 0, 1) * 100);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return null bei "keine"
	static EV_Vorlage GetVorlage(int auswahl)
	{
		EV_VorlagenListe liste = EV_VorlagenListe.GetInstance();
		if (!liste || auswahl < 1)
			return null;
		
		array<EV_Vorlage> vorlagen = {};
		liste.GetVorlagen(vorlagen);
		if (!vorlagen.IsIndexValid(auswahl - 1))
			return null;
		
		return vorlagen[auswahl - 1];
	}
	
	//------------------------------------------------------------------------------------------------
	//! "Gemischt" steht in der Liste gleich hinter den Vorlagen
	static bool IstGemischt(int auswahl)
	{
		EV_VorlagenListe liste = EV_VorlagenListe.GetInstance();
		if (!liste)
			return false;
		
		array<EV_Vorlage> vorlagen = {};
		liste.GetVorlagen(vorlagen);
		return !vorlagen.IsEmpty() && auswahl == vorlagen.Count() + 1;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Lebende NPC, die das Fenster gerade bearbeitet
	static int ZaehleNpc(notnull SCR_AttributesManagerEditorComponent manager)
	{
		array<Managed> figuren = {};
		manager.GetEditedItems(figuren);
		
		int anzahl = 0;
		foreach (Managed figur : figuren)
		{
			SCR_CharacterDamageManagerComponent verwaltung = GetVerwaltung(figur);
			if (verwaltung && !verwaltung.EV_IstVonSpielerGesteuert())
				anzahl++;
		}
		
		return anzahl;
	}
	
	//------------------------------------------------------------------------------------------------
	static vector Wert(float wert)
	{
		return Vector(wert, 0, 0);
	}
	
	//------------------------------------------------------------------------------------------------
	protected static vector LiesVorlage(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		HitZone blut = verwaltung.GetBloodHitZone();
		if (!blut)
			return vector.Zero;
		
		return Vector(0, blut.GetMaxHealth(), blut.GetDamageStateThreshold(ECharacterBloodState.DESTROYED));
	}
	
	//------------------------------------------------------------------------------------------------
	protected static EV_EPausenwahl LiesPause(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		if (!verwaltung.EV_BleibtPausiert())
			return EV_EPausenwahl.KEINE;
		
		if (verwaltung.EV_GetWeckRadius() > 0)
			return EV_EPausenwahl.BIS_SPIELER;
		
		return EV_EPausenwahl.BIS_HAND;
	}
	
	//------------------------------------------------------------------------------------------------
	protected static float PneumothoraxProzent(float anteil)
	{
		return Math.Clamp(Math.Round(anteil * 100), 0, PNEUMOTHORAX_MAX);
	}
	
	//------------------------------------------------------------------------------------------------
	protected static float SchmerzProzent(float staerke)
	{
		return Math.Clamp(Math.Round(staerke * 100 / SCHMERZ_SCHRITT) * SCHMERZ_SCHRITT, 0, 100);
	}
}
