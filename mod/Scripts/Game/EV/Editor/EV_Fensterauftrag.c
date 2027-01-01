//------------------------------------------------------------------------------------------------
//! Was der Game Master im Fenster an einer Figur geändert hat. Das Spiel schreibt Feld für Feld, gesetzt wird erst danach und auf einmal.
//! Nur auf dem Server
class EV_Fensterauftrag
{
	protected SCR_CharacterDamageManagerComponent m_Verwaltung;
	protected bool m_bOhneBlutregler;
	protected ref map<EV_EFeld, vector> m_mWerte = new map<EV_EFeld, vector>();
	protected ref map<string, int> m_mWunden = new map<string, int>(); //!< Zone, EV_EWundstufe
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] ohneBlutregler Spieler aus der Spielerliste: Dort fehlt der Regler des Spiels, das Blut kommt dann aus der Vorlage
	void EV_Fensterauftrag(SCR_CharacterDamageManagerComponent verwaltung, bool ohneBlutregler)
	{
		m_Verwaltung = verwaltung;
		m_bOhneBlutregler = ohneBlutregler;
	}
	
	//------------------------------------------------------------------------------------------------
	SCR_CharacterDamageManagerComponent GetVerwaltung()
	{
		return m_Verwaltung;
	}
	
	//------------------------------------------------------------------------------------------------
	void Merke(EV_EFeld feld, vector wert)
	{
		m_mWerte.Set(feld, wert);
	}
	
	//------------------------------------------------------------------------------------------------
	void MerkeWunde(string zone, EV_EWundstufe stufe)
	{
		m_mWunden.Set(zone, stufe);
	}
	
	//------------------------------------------------------------------------------------------------
	void WendeAn()
	{
		// Der Blutregler auf 0 kann die Figur gerade getötet haben
		if (!m_Verwaltung || m_Verwaltung.GetState() == EDamageState.DESTROYED)
			return;
		
		EV_Vorlage vorlage = EV_Fensterwerte.GetVorlage(GetWert(EV_EFeld.VORLAGE));
		if (vorlage)
			m_Verwaltung.EV_Setze(BaueAusVorlage(vorlage));
		else if (IstZustandGeaendert())
			m_Verwaltung.EV_Setze(BaueAusAenderungen());
		else
			SetzeTempoUndPause();
	}
	
	//------------------------------------------------------------------------------------------------
	//! "Gemischt" ist gewählt: Den Fall bestimmt die Verteilung über alle ausgewählten NPC
	bool IstGemischt()
	{
		return m_Verwaltung && EV_Fensterwerte.IstGemischt(GetWert(EV_EFeld.VORLAGE));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Spieler in der Auswahl bleiben bei "Gemischt" ganz unverändert
	bool NimmtVerteilungAn()
	{
		return m_Verwaltung && m_Verwaltung.GetState() != EDamageState.DESTROYED && !m_Verwaltung.EV_IstVonSpielerGesteuert();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Pause und Tempo gelten für alle, wie sie im Fenster stehen. Die übrigen Felder sind grau und zählen nicht
	void WendeFallAn(notnull EV_Vorlage fall)
	{
		EV_Verwundung verwundung = EV_Verwundung.AusFall(fall);
		SetzeZeit(verwundung);
		m_Verwaltung.EV_Setze(verwundung);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Gesetzt wird genau, was im Fenster steht. Die Vorlage hat alle Felder gefüllt, sie kommen also alle an.
	//! Nur der Blutregler des Spiels fehlt, wenn er schon beim Öffnen so stand. Dann gilt das Blut der Figur.
	//! Zeigt ein Feld den Wert der Vorlage, gilt deren genauer Wert und nicht der gerundete
	protected EV_Verwundung BaueAusVorlage(notnull EV_Vorlage vorlage)
	{
		EV_Verwundung verwundung = new EV_Verwundung();
		verwundung.m_bVorherHeilen = true;
		verwundung.m_bTot = GetWert(EV_EFeld.TOT) != 0;
		verwundung.m_bBewusstlos = GetWert(EV_EFeld.BEWUSSTLOS) != 0;
		verwundung.m_bAtemwegSetzen = true;
		verwundung.m_bZungeVerlegt = GetWert(EV_EFeld.ZUNGE) != 0;
		verwundung.m_bErbrochenes = GetWert(EV_EFeld.ERBROCHENES) != 0;
		verwundung.m_bSpannungspneumothorax = GetWert(EV_EFeld.SPANNUNG) != 0;
		verwundung.m_fBlut = GetBlut(vorlage);
		
		verwundung.m_fPneumothorax = GetAnteil(EV_EFeld.PNEUMOTHORAX, m_Verwaltung.EV_GetPneumothorax());
		if (ZeigtVorlage(vorlage, EV_EFeld.PNEUMOTHORAX))
			verwundung.m_fPneumothorax = vorlage.m_fPneumothorax;
		
		verwundung.m_fSchmerz = GetAnteil(EV_EFeld.SCHMERZ, m_Verwaltung.EV_GetSchmerz());
		if (ZeigtVorlage(vorlage, EV_EFeld.SCHMERZ))
			verwundung.m_fSchmerz = vorlage.m_fSchmerz;
		
		foreach (string zone : EV_Fensterwerte.ZONEN)
		{
			float zustand = GetZone(vorlage, zone);
			if (zustand < 1)
				verwundung.SetzeWunde(zone, zustand);
		}
		
		SetzeZeit(verwundung);
		return verwundung;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nur was geändert wurde. Pause, Abstand und Tempo bleiben, wie sie sind
	protected EV_Verwundung BaueAusAenderungen()
	{
		EV_Verwundung verwundung = new EV_Verwundung();
		verwundung.m_bTot = GetWert(EV_EFeld.TOT) != 0;
		verwundung.m_bBewusstlos = m_mWerte.Contains(EV_EFeld.BEWUSSTLOS) && GetWert(EV_EFeld.BEWUSSTLOS) != 0;
		
		if (m_mWerte.Contains(EV_EFeld.ZUNGE) || m_mWerte.Contains(EV_EFeld.ERBROCHENES))
		{
			verwundung.m_bAtemwegSetzen = true;
			verwundung.m_bZungeVerlegt = GetWert(EV_EFeld.ZUNGE) != 0;
			verwundung.m_bErbrochenes = GetWert(EV_EFeld.ERBROCHENES) != 0;
		}
		
		if (m_mWerte.Contains(EV_EFeld.PNEUMOTHORAX) || m_mWerte.Contains(EV_EFeld.SPANNUNG))
		{
			verwundung.m_fPneumothorax = GetAnteil(EV_EFeld.PNEUMOTHORAX, m_Verwaltung.EV_GetPneumothorax());
			verwundung.m_bSpannungspneumothorax = GetWert(EV_EFeld.SPANNUNG) != 0;
			
			if (verwundung.m_bSpannungspneumothorax && verwundung.m_fPneumothorax <= 0 && !m_mWerte.Contains(EV_EFeld.PNEUMOTHORAX))
				verwundung.m_fPneumothorax = EV_Fensterwerte.SPANNUNG_PNEUMOTHORAX * 0.01;
		}
		
		if (m_mWerte.Contains(EV_EFeld.SCHMERZ))
			verwundung.m_fSchmerz = GetAnteil(EV_EFeld.SCHMERZ, m_Verwaltung.EV_GetSchmerz());
		
		foreach (string zone, int stufe : m_mWunden)
		{
			verwundung.SetzeWunde(zone, EV_Fensterwerte.ZustandVon(stufe));
		}
		
		SetzeZeit(verwundung);
		return verwundung;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ohne neuen Fall: EV_Setze rechnet neu ein und hielte dafür alles an
	protected void SetzeTempoUndPause()
	{
		// Zuerst das Tempo: Wer geweckt wird, läuft dann gleich damit los
		if (m_mWerte.Contains(EV_EFeld.VERLANGSAMUNG) || m_mWerte.Contains(EV_EFeld.FAKTOR))
			m_Verwaltung.EV_SetzeZeitfaktorWach(GetZeitfaktor());
		
		if (!m_mWerte.Contains(EV_EFeld.PAUSE) && !m_mWerte.Contains(EV_EFeld.ABSTAND))
			return;
		
		if (GetWert(EV_EFeld.PAUSE) == EV_EPausenwahl.KEINE)
			m_Verwaltung.EV_Wecke();
		else
			m_Verwaltung.EV_Pausiere(GetWeckradius());
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SetzeZeit(notnull EV_Verwundung verwundung)
	{
		verwundung.m_bPause = GetWert(EV_EFeld.PAUSE) != EV_EPausenwahl.KEINE;
		verwundung.m_bPauseNurNpc = IstPauseNurFuerNpc();
		verwundung.m_fWeckRadiusM = GetWeckradius();
		verwundung.m_fZeitfaktor = GetZeitfaktor();
		
		if (!verwundung.m_bPause || (verwundung.m_bPauseNurNpc && m_Verwaltung.EV_IstVonSpielerGesteuert()))
			verwundung.m_fEinrechnenS = EV_Verwundung.EINRECHNEN_OHNE_PAUSE_S;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Gesendet, sonst was an der Figur gilt
	protected float GetWert(EV_EFeld feld)
	{
		vector wert;
		if (!m_mWerte.Find(feld, wert))
			wert = EV_Fensterwerte.Lies(m_Verwaltung, feld);
		
		return wert[0];
	}
	
	//------------------------------------------------------------------------------------------------
	protected bool ZeigtVorlage(notnull EV_Vorlage vorlage, EV_EFeld feld)
	{
		vector wert = EV_Fensterwerte.AusVorlage(vorlage, feld);
		return GetWert(feld) == wert[0];
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] anDerFigur ungerundet, gilt für ein nicht gesendetes Feld
	protected float GetAnteil(EV_EFeld feld, float anDerFigur)
	{
		if (!m_mWerte.Contains(feld))
			return anDerFigur;
		
		return GetWert(feld) * 0.01;
	}
	
	//------------------------------------------------------------------------------------------------
	protected float GetZone(notnull EV_Vorlage vorlage, string zone)
	{
		float anDerFigur = m_Verwaltung.EV_GetZonenzustand(zone);
		int stufe = EV_Fensterwerte.StufeVon(anDerFigur);
		bool gesendet = m_mWunden.Contains(zone);
		if (gesendet)
			stufe = m_mWunden.Get(zone);
		
		float ausVorlage = EV_Fensterwerte.ZoneAusVorlage(vorlage, zone);
		if (stufe == EV_Fensterwerte.StufeVon(ausVorlage))
			return ausVorlage;
		
		if (gesendet)
			return EV_Fensterwerte.ZustandVon(stufe);
		
		return anDerFigur;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Den Blutregler hat das Spiel vor den Aufträgen schon in die Figur geschrieben
	protected float GetBlut(notnull EV_Vorlage vorlage)
	{
		HitZone zone = m_Verwaltung.GetBloodHitZone();
		if (!zone || m_bOhneBlutregler)
			return vorlage.m_fBlut;
		
		float grenze = zone.GetDamageStateThreshold(ECharacterBloodState.DESTROYED);
		if (EV_Fensterwerte.BlutProzent(zone.GetHealthScaled(), grenze) == EV_Fensterwerte.BlutProzent(vorlage.m_fBlut, grenze))
			return vorlage.m_fBlut;
		
		return zone.GetHealthScaled();
	}
	
	//------------------------------------------------------------------------------------------------
	protected float GetZeitfaktor()
	{
		if (!m_mWerte.Contains(EV_EFeld.VERLANGSAMUNG) && !m_mWerte.Contains(EV_EFeld.FAKTOR))
			return m_Verwaltung.EV_GetZeitfaktorWach();
		
		if (GetWert(EV_EFeld.VERLANGSAMUNG) == 0)
			return 1;
		
		return 1 / Math.Max(GetWert(EV_EFeld.FAKTOR), 1);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return 0, wenn kein Spieler wecken soll
	protected float GetWeckradius()
	{
		if (GetWert(EV_EFeld.PAUSE) != EV_EPausenwahl.BIS_SPIELER)
			return 0;
		
		// Ein krummer Abstand aus einem Skript bleibt, solange ihn hier niemand ändert
		if (!m_mWerte.Contains(EV_EFeld.ABSTAND) && m_Verwaltung.EV_GetWeckRadius() > 0)
			return m_Verwaltung.EV_GetWeckRadius();
		
		return GetWert(EV_EFeld.ABSTAND);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Die Pause einer Vorlage gilt nicht für Spieler, eine von Hand eingeschaltete schon
	protected bool IstPauseNurFuerNpc()
	{
		vector wert;
		return m_mWerte.Find(EV_EFeld.PAUSE, wert) && wert[1] != 0;
	}
	
	//------------------------------------------------------------------------------------------------
	protected bool IstZustandGeaendert()
	{
		if (!m_mWunden.IsEmpty())
			return true;
		
		foreach (EV_EFeld feld, vector wert : m_mWerte)
		{
			switch (feld)
			{
				case EV_EFeld.PNEUMOTHORAX:
				case EV_EFeld.SPANNUNG:
				case EV_EFeld.ZUNGE:
				case EV_EFeld.ERBROCHENES:
				case EV_EFeld.SCHMERZ:
					return true;
				
				// Beides lässt sich nur einschalten
				case EV_EFeld.TOT:
				case EV_EFeld.BEWUSSTLOS:
				{
					if (wert[0] != 0)
						return true;
					
					break;
				}
			}
		}
		
		return false;
	}
}
