//------------------------------------------------------------------------------------------------
//! Zeitfaktor je Figur: 1 = ACE läuft unverändert, zwischen 0 und 1 verlangsamt, 0 = Pause.
//! Ausgewertet wird er in den übrigen Klassen dieses Ordners. Gesetzt wird nur auf dem Server.
modded class SCR_CharacterDamageManagerComponent
{
	//! So lange braucht eine Figur mindestens zum Umfallen. ACE würfelt den Atemweg dabei neu, danach erst darf er gesetzt werden
	protected static const float EV_EINRECHNEN_MINDESTENS_S = 5;
	
	[RplProp()]
	protected float m_EV_fZeitfaktor = 1;
	
	protected float m_EV_fZeitfaktorWach = 1;  //!< gilt nach dem Wecken
	protected float m_EV_fEinrechnenRestS = 0; //!< über 0: nur der Zustandsautomat läuft
	protected float m_EV_fEingerechnetS = 0;   //!< Zeit seit Beginn des Einrechnens
	protected bool m_EV_bDanachPause = false;
	protected bool m_EV_bZungeVerlegt = false;
	protected bool m_EV_bErbrochenes = false;
	protected bool m_EV_bHerzstillstandStattTod = false;
	protected ref array<SCR_PersistentDamageEffect> m_EV_aAngehalten = {};
	
	//------------------------------------------------------------------------------------------------
	float EV_GetZeitfaktor()
	{
		return m_EV_fZeitfaktor;
	}
	
	//------------------------------------------------------------------------------------------------
	bool EV_IstBeimEinrechnen()
	{
		return m_EV_fEinrechnenRestS > 0;
	}
	
	//------------------------------------------------------------------------------------------------
	bool EV_IstHerzstillstandStattTod()
	{
		return m_EV_bHerzstillstandStattTod;
	}
	
	//------------------------------------------------------------------------------------------------
	void EV_Pausiere()
	{
		m_EV_bDanachPause = true;
		EV_WendeZeitfaktorAn(0);
	}
	
	//------------------------------------------------------------------------------------------------
	void EV_Wecke()
	{
		m_EV_bDanachPause = false;
		
		if (!EV_IstBeimEinrechnen())
		{
			EV_WendeZeitfaktorAn(m_EV_fZeitfaktorWach);
			return;
		}
		
		// Mitten im Einrechnen: den Fall fertig setzen, das weckt dann auch. Liegt die Figur noch nicht, so lange warten
		m_EV_fEinrechnenRestS = Math.Min(m_EV_fEinrechnenRestS, EV_EINRECHNEN_MINDESTENS_S - m_EV_fEingerechnetS);
		if (m_EV_fEinrechnenRestS <= 0)
			EV_BeendeEinrechnen();
	}
	
	//------------------------------------------------------------------------------------------------
	void EV_SetzeZeitfaktorWach(float faktor)
	{
		m_EV_fZeitfaktorWach = faktor;
		
		if (m_EV_fZeitfaktor > 0)
			EV_WendeZeitfaktorAn(faktor);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Setzt einen Fall mit den vorhandenen Aufrufen von Spiel und ACE
	bool EV_Setze(notnull EV_Verwundung verwundung)
	{
		if (!m_ACE_Medical_Vitals || !m_pBloodHitZone)
			return false;
		
		// Zuerst anhalten: ACE würfelt bei Pneumothorax und Erbrechen sofort nach dem Anmelden
		EV_WendeZeitfaktorAn(0);
		bool warBeimEinrechnen = EV_IstBeimEinrechnen();
		m_EV_fEinrechnenRestS = Math.Max(verwundung.m_fEinrechnenS, EV_EINRECHNEN_MINDESTENS_S);
		m_EV_fEingerechnetS = 0;
		m_EV_fZeitfaktorWach = Math.Clamp(verwundung.m_fZeitfaktor, 0.001, 1);
		m_EV_bDanachPause = verwundung.m_bPause;
		m_EV_bHerzstillstandStattTod = verwundung.m_bHerzstillstandStattTod;
		
		if (verwundung.m_bVorherHeilen)
			FullHeal();
		
		// Der Atemweg wird erst am Ende gesetzt: Beim Umfallen würfelt ACE ihn neu, und verlegt würde die Sättigung schon sinken.
		// Folgt ein zweiter Fall, bevor der erste fertig ist, bleibt der gemerkte Wunsch des ersten gültig.
		if (verwundung.m_bAtemwegSetzen)
		{
			m_EV_bZungeVerlegt = verwundung.m_bZungeVerlegt;
			m_EV_bErbrochenes = verwundung.m_bErbrochenes;
		}
		else if (!warBeimEinrechnen || verwundung.m_bVorherHeilen)
		{
			m_EV_bZungeVerlegt = m_ACE_Medical_Vitals.IsAirwayObstructed();
			m_EV_bErbrochenes = m_ACE_Medical_Vitals.IsAirwayOccluded();
		}
		
		EV_HalteAtemwegFrei();
		
		foreach (string name, float zustand : verwundung.GetWunden())
		{
			EV_SetzeWunde(name, zustand);
		}
		
		if (verwundung.m_fBlut != EV_Verwundung.UNVERAENDERT)
			m_pBloodHitZone.SetHealthScaled(Math.Clamp(verwundung.m_fBlut, 0, 1));
		
		if (verwundung.m_fPneumothorax != EV_Verwundung.UNVERAENDERT)
		{
			m_ACE_Medical_Vitals.SetPneumothoraxScale(Math.Clamp(verwundung.m_fPneumothorax, 0, 1));
			m_ACE_Medical_Vitals.SetHasTensionPneumothorax(verwundung.m_bSpannungspneumothorax && verwundung.m_fPneumothorax > 0);
		}
		
		HitZone schmerz = ACE_Medical_GetPainHitZone();
		if (schmerz && verwundung.m_fSchmerz != EV_Verwundung.UNVERAENDERT)
			schmerz.SetHealthScaled(1 - Math.Clamp(verwundung.m_fSchmerz, 0, 1));
		
		if (verwundung.m_bBewusstlos && m_pResilienceHitZone)
			m_pResilienceHitZone.SetHealthScaled(0);
		
		UpdateConsciousness();
		
		if (verwundung.m_bHerzstillstand)
			m_ACE_Medical_Vitals.SetVitalStateID(ACE_Medical_EVitalStateID.CARDIAC_ARREST);
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Während des Einrechnens vor jedem Takt des Zustandsautomaten
	void EV_HalteAtemwegFrei()
	{
		if (!m_ACE_Medical_Vitals || m_ACE_Medical_Vitals.CanBreath())
			return;
		
		m_ACE_Medical_Vitals.SetIsAirwayObstructed(false);
		m_ACE_Medical_Vitals.SetIsAirwayOccluded(false);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Der Zustandsautomat meldet jeden Takt, den er während des Einrechnens gelaufen ist
	void EV_ZaehleEinrechnen(float timeSlice)
	{
		m_EV_fEinrechnenRestS -= timeSlice;
		m_EV_fEingerechnetS += timeSlice;
		
		if (m_EV_fEinrechnenRestS <= 0)
			EV_BeendeEinrechnen();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void EV_BeendeEinrechnen()
	{
		m_EV_fEinrechnenRestS = 0;
		
		if (m_ACE_Medical_Vitals)
		{
			m_ACE_Medical_Vitals.SetIsAirwayObstructed(m_EV_bZungeVerlegt);
			m_ACE_Medical_Vitals.SetIsAirwayOccluded(m_EV_bErbrochenes);
			
			// Sonst zeigt die Figur in der Pause noch die Atemfrequenz von vorher
			if (!m_ACE_Medical_Vitals.CanBreath())
				m_ACE_Medical_Vitals.SetRespiratoryRate(0);
		}
		
		if (!m_EV_bDanachPause)
			EV_WendeZeitfaktorAn(m_EV_fZeitfaktorWach);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void EV_SetzeWunde(string name, float zustand)
	{
		SCR_CharacterHitZone zone = SCR_CharacterHitZone.Cast(GetHitZoneByName(name));
		if (!zone)
		{
			Print(string.Format("EV: Trefferzone '%1' gibt es an dieser Figur nicht", name), LogLevel.WARNING);
			return;
		}
		
		zone.SetHealthScaled(zustand);
		
		if (zustand < 1)
		{
			AddBleedingEffectOnHitZone(zone);
			return;
		}
		
		// Heil heißt auch: blutet nicht mehr. Von selbst rechnet ACE eine vorhandene Blutung nicht neu
		array<ref SCR_PersistentDamageEffect> blutungen = {};
		FindAllDamageEffectsOfTypeOnHitZone(SCR_BleedingDamageEffect, zone, blutungen);
		foreach (SCR_PersistentDamageEffect blutung : blutungen)
		{
			TerminateDamageEffect(blutung);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void EV_WendeZeitfaktorAn(float faktor)
	{
		if (faktor == m_EV_fZeitfaktor)
			return;
		
		m_EV_fZeitfaktor = faktor;
		Replication.BumpMe();
		
		if (faktor == 0)
			EV_HalteEffekteAn();
		else
			EV_StarteEffekte();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void EV_HalteEffekteAn()
	{
		array<ref SCR_PersistentDamageEffect> effekte = {};
		GetPersistentEffects(effekte);
		
		foreach (SCR_PersistentDamageEffect effekt : effekte)
		{
			EV_HalteEffektAn(effekt);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! Merkt sich nur, was hier angehalten wurde. Ein Tourniquet-Effekt steht im Spiel von sich aus still und bleibt so.
	protected void EV_HalteEffektAn(SCR_PersistentDamageEffect effekt)
	{
		if (!effekt || !effekt.IsActive())
			return;
		
		effekt.SetActive(false);
		m_EV_aAngehalten.Insert(effekt);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void EV_StarteEffekte()
	{
		// Nur was noch an der Figur ist: In der Pause kann ein Effekt geendet haben
		array<ref SCR_PersistentDamageEffect> effekte = {};
		GetPersistentEffects(effekte);
		
		foreach (SCR_PersistentDamageEffect effekt : effekte)
		{
			if (effekt && m_EV_aAngehalten.Contains(effekt))
				effekt.SetActive(true);
		}
		
		m_EV_aAngehalten.Clear();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Neue Effekte in der Pause (Treffer, Infusion) warten ebenfalls bis zum Wecken
	override void OnDamageEffectAdded(notnull SCR_DamageEffect dmgEffect)
	{
		super.OnDamageEffectAdded(dmgEffect);
		
		if (m_EV_fZeitfaktor == 0 && Replication.IsServer())
			EV_HalteEffektAn(SCR_PersistentDamageEffect.Cast(dmgEffect));
	}
}
