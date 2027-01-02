//------------------------------------------------------------------------------------------------
//! Zeitfaktor je Figur: 1 = ACE läuft unverändert, zwischen 0 und 1 verlangsamt, 0 = Pause.
//! Ausgewertet wird er in den übrigen Klassen dieses Ordners. Gesetzt wird nur auf dem Server.
modded class SCR_CharacterDamageManagerComponent
{
	//! So lange braucht eine Figur mindestens zum Umfallen. ACE würfelt den Atemweg dabei neu, danach erst darf er gesetzt werden.
	//! Der Aufprall in dieser Zeit ist kein zugefügter Schaden
	protected static const float EV_EINRECHNEN_MINDESTENS_S = 5;
	protected static const int EV_HINLEGEN_ALLE_MS = 500;
	protected static const int EV_HINLEGEN_MAL = 10;
	
	[RplProp()]
	protected float m_EV_fZeitfaktor = 1;
	
	[RplProp()]
	protected bool m_EV_bEingefroren = false;  //!< Pause nach dem Einrechnen. Auf Clients für das Blut auf der Kleidung
	
	protected bool m_EV_bEintrag = false;      //!< Fall gesetzt oder pausiert, gilt bis zum Heilen oder bis zum Tod
	protected float m_EV_fWeckRadiusM = 0;
	protected int m_EV_iPauseSeitMS = 0;       //!< echte Zeit, wie bei den Medikamenten in ACE
	protected bool m_EV_bKiAbgeschaltet = false;
	protected bool m_EV_bEigenesHeilen = false;
	protected float m_EV_fZeitfaktorWach = 1;  //!< gilt nach dem Wecken
	protected float m_EV_fEinrechnenRestS = 0; //!< über 0: nur der Zustandsautomat läuft
	protected float m_EV_fEingerechnetS = 0;   //!< Zeit seit Beginn des Einrechnens
	protected bool m_EV_bDanachPause = false;
	protected bool m_EV_bZungeVerlegt = false;
	protected bool m_EV_bErbrochenes = false;
	protected bool m_EV_bLageGeprueft = false;
	protected ref EV_Verlauf m_EV_Verlauf;     //!< null, solange nichts aufzuzeichnen ist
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
	bool EV_IstVerwundeter()
	{
		return m_EV_bEintrag;
	}
	
	//------------------------------------------------------------------------------------------------
	bool EV_IstEingefroren()
	{
		return m_EV_bEingefroren;
	}
	
	//------------------------------------------------------------------------------------------------
	float EV_GetWeckRadius()
	{
		return m_EV_fWeckRadiusM;
	}
	
	//------------------------------------------------------------------------------------------------
	bool EV_WartetAufSpieler()
	{
		return m_EV_bDanachPause && m_EV_fWeckRadiusM > 0;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Pausiert oder wird es, sobald der Fall fertig eingerechnet ist
	bool EV_BleibtPausiert()
	{
		return m_EV_bDanachPause;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Auch ein NPC, den ein Game Master gerade übernommen hat
	bool EV_IstVonSpielerGesteuert()
	{
		return GetGame().GetPlayerManager().GetPlayerIdFromControlledEntity(GetOwner()) > 0;
	}
	
	//------------------------------------------------------------------------------------------------
	bool EV_IstBewusstlos()
	{
		CharacterControllerComponent steuerung = EV_GetSteuerung();
		return steuerung && steuerung.GetLifeState() == ECharacterLifeState.INCAPACITATED;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Füllstand 0 bis 1
	float EV_GetBlut()
	{
		if (!m_pBloodHitZone)
			return 1;
		
		return m_pBloodHitZone.GetHealthScaled();
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return 1 = unverletzt, auch wenn es die Zone nicht gibt
	float EV_GetZonenzustand(string name)
	{
		HitZone zone = GetHitZoneByName(name);
		if (!zone)
			return 1;
		
		return zone.GetHealthScaled();
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Blutpunkte je Sekunde, wenn die Zone ganz zerstört wäre. Auf Clients ohne den Faktor der Mission
	float EV_GetHoechsteBlutung(string name)
	{
		SCR_CharacterHitZone zone = SCR_CharacterHitZone.Cast(GetHitZoneByName(name));
		if (!zone)
			return 0;
		
		return zone.GetMaxBleedingRate();
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Blutpunkte je Sekunde, die diese Zone gerade verliert. In der Pause, was sie danach wieder verliert
	float EV_GetBlutung(string name)
	{
		SCR_CharacterHitZone zone = SCR_CharacterHitZone.Cast(GetHitZoneByName(name));
		if (!zone || EV_IstAbgebunden(name))
			return 0;
		
		array<ref SCR_PersistentDamageEffect> blutungen = {};
		FindAllDamageEffectsOfTypeOnHitZone(SCR_BleedingDamageEffect, zone, blutungen);
		if (blutungen.IsEmpty())
			return 0;
		
		return zone.ACE_Medical_CalculateBleedingRate();
	}
	
	//------------------------------------------------------------------------------------------------
	bool EV_IstAbgebunden(string name)
	{
		SCR_CharacterHitZone zone = SCR_CharacterHitZone.Cast(GetHitZoneByName(name));
		return zone && GetGroupTourniquetted(zone.GetHitZoneGroup());
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Region, für die es einen Verband gibt. 0, wenn es die Zone nicht gibt
	ECharacterHitZoneGroup EV_GetRegion(string name)
	{
		SCR_CharacterHitZone zone = SCR_CharacterHitZone.Cast(GetHitZoneByName(name));
		if (!zone)
			return 0;
		
		return zone.GetHitZoneGroup();
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return 0 bis 1
	float EV_GetGehirn()
	{
		HitZone gehirn = ACE_Medical_GetBrainHitZone();
		if (!gehirn)
			return 1;
		
		return gehirn.GetHealthScaled();
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Stärke 0 bis 1
	float EV_GetSchmerz()
	{
		HitZone schmerz = ACE_Medical_GetPainHitZone();
		if (!schmerz)
			return 0;
		
		return 1 - schmerz.GetHealthScaled();
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return 0 bis 1
	float EV_GetPneumothorax()
	{
		if (!m_ACE_Medical_Vitals)
			return 0;
		
		return m_ACE_Medical_Vitals.GetPneumothoraxScale();
	}
	
	//------------------------------------------------------------------------------------------------
	bool EV_HatSpannungspneumothorax()
	{
		return m_ACE_Medical_Vitals && m_ACE_Medical_Vitals.HasTensionPneumothorax();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Auch während der Wiederbelebung
	bool EV_HatStillstand()
	{
		if (!m_ACE_Medical_Vitals)
			return false;
		
		ACE_Medical_EVitalStateID zustand = m_ACE_Medical_Vitals.GetVitalStateID();
		return zustand == ACE_Medical_EVitalStateID.CARDIAC_ARREST || zustand == ACE_Medical_EVitalStateID.RESUSCITATION;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Das Spiel hat dafür nur einen Platz, am rechten Oberarm
	bool EV_HatKochsalz()
	{
		return GetGroupSalineBagged(ECharacterHitZoneGroup.RIGHTARM);
	}
	
	//------------------------------------------------------------------------------------------------
	ACE_Medical_VitalsComponent EV_GetVitalwerte()
	{
		return m_ACE_Medical_Vitals;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return null auf Clients und solange die Figur weder geweckt noch behandelt wurde und nicht geblutet hat
	EV_Verlauf EV_GetVerlauf()
	{
		return m_EV_Verlauf;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Für die Liste der Behandlungen. Auch bei einem Gesunden beginnt damit der Verlauf
	//! \param[in] art EV_EMassnahme
	//! \param[in] region ECharacterHitZoneGroup, -1 ohne
	void EV_Merke(int art, int region = -1)
	{
		EV_BeginneVerlauf();
		if (m_EV_Verlauf)
			m_EV_Verlauf.Merke(art, EV_Lage.REGIONEN.Find(region));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Beim Einrechnen ist der Atemweg noch frei, dann gilt der gemerkte Wunsch
	bool EV_IstZungeVerlegt()
	{
		if (EV_IstBeimEinrechnen())
			return m_EV_bZungeVerlegt;
		
		return m_ACE_Medical_Vitals && m_ACE_Medical_Vitals.IsAirwayObstructed();
	}
	
	//------------------------------------------------------------------------------------------------
	bool EV_HatErbrochen()
	{
		if (EV_IstBeimEinrechnen())
			return m_EV_bErbrochenes;
		
		return m_ACE_Medical_Vitals && m_ACE_Medical_Vitals.IsAirwayOccluded();
	}
	
	//------------------------------------------------------------------------------------------------
	void EV_Pausiere(float weckRadiusM = 0)
	{
		m_EV_bEintrag = true;
		m_EV_bDanachPause = true;
		EV_SetzeWeckRadius(weckRadiusM);
		EV_WendeZeitfaktorAn(0);
		EV_LegeHin();
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] wecker Spieler in der Nähe, Helfer oder Verursacher eines Schadens, null bei einem Skript
	void EV_Wecke(IEntity wecker = null)
	{
		if (m_EV_fZeitfaktor > 0)
			return;
		
		bool warPausiert = m_EV_bDanachPause;
		m_EV_bDanachPause = false;
		m_EV_fWeckRadiusM = 0;
		
		if (EV_IstBeimEinrechnen())
		{
			// Den Fall fertig setzen, das weckt dann auch. Liegt die Figur noch nicht, so lange warten
			m_EV_fEinrechnenRestS = Math.Min(m_EV_fEinrechnenRestS, EV_EINRECHNEN_MINDESTENS_S - m_EV_fEingerechnetS);
			if (m_EV_fEinrechnenRestS <= 0)
				EV_BeendeEinrechnen();
		}
		else
		{
			EV_WendeZeitfaktorAn(m_EV_fZeitfaktorWach);
		}
		
		EV_VerwundeteSystem system = EV_VerwundeteSystem.GetInstance();
		if (warPausiert && system)
			system.GetOnGeweckt().Invoke(GetOwner(), wecker);
	}
	
	//------------------------------------------------------------------------------------------------
	void EV_SetzeZeitfaktorWach(float faktor)
	{
		m_EV_fZeitfaktorWach = faktor;
		
		if (m_EV_fZeitfaktor > 0)
			EV_WendeZeitfaktorAn(faktor);
	}
	
	//------------------------------------------------------------------------------------------------
	float EV_GetZeitfaktorWach()
	{
		return m_EV_fZeitfaktorWach;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Pausiert die Figur noch, gilt das ab dem Wecken
	void EV_BeendeVerlangsamung()
	{
		if (m_EV_fZeitfaktorWach != 1)
			EV_SetzeZeitfaktorWach(1);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Die erste Blutstillung beendet die Verlangsamung, auch wenn das Tourniquet über das Inventar angelegt wird.
	//! Anlegen und Abnehmen wecken wie jede Behandlung. Legt es ein Spieler auf einem anderen Rechner an, kommt auf dem Server nur das hier an.
	//! Wer es war, meldet das Spiel hier nicht
	override void SetTourniquettedGroup(ECharacterHitZoneGroup hitZoneGroup, bool setTourniquetted)
	{
		bool vorher = GetGroupTourniquetted(hitZoneGroup);
		super.SetTourniquettedGroup(hitZoneGroup, setTourniquetted);
		
		if (!Replication.IsServer())
			return;
		
		if (!setTourniquetted)
		{
			// Nicht beim Heilen vor einem neuen Fall und nicht, wenn die Figur gerade gelöscht wird
			if (vorher && !m_EV_bEigenesHeilen && !GetOwner().IsDeleted())
				EV_Wecke();
			
			return;
		}
		
		EV_BeendeVerlangsamung();
		if (vorher)
			return;
		
		if (!m_EV_bEigenesHeilen)
			EV_Wecke();
		
		EV_Merke(EV_EMassnahme.TOURNIQUET, hitZoneGroup);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Setzt einen Fall mit den vorhandenen Aufrufen von Spiel und ACE
	bool EV_Setze(notnull EV_Verwundung verwundung)
	{
		if (!m_ACE_Medical_Vitals || !m_pBloodHitZone)
			return false;
		
		if (verwundung.m_bTot)
			return EV_SetzeTot(verwundung);
		
		m_EV_bEintrag = true;
		bool warBeimEinrechnen = EV_IstBeimEinrechnen();
		m_EV_fEinrechnenRestS = Math.Max(verwundung.m_fEinrechnenS, EV_EINRECHNEN_MINDESTENS_S);
		m_EV_fEingerechnetS = 0;
		m_EV_bLageGeprueft = false;
		
		// Zuerst anhalten: ACE würfelt bei Pneumothorax und Erbrechen sofort nach dem Anmelden
		EV_WendeZeitfaktorAn(0);
		EV_AktualisiereEingefroren();
		
		m_EV_fZeitfaktorWach = Math.Clamp(verwundung.m_fZeitfaktor, 0.001, 1);
		m_EV_bDanachPause = verwundung.m_bPause && !(verwundung.m_bPauseNurNpc && EV_IstVonSpielerGesteuert());
		
		float radius = 0;
		if (m_EV_bDanachPause)
			radius = verwundung.m_fWeckRadiusM;
		
		EV_SetzeWeckRadius(radius);
		
		if (verwundung.m_bVorherHeilen)
			EV_HeileVorher();
		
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
		EV_SetzeWundenUndBlut(verwundung);
		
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
		EV_LegeHin();
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ein Toter hat Wunden wie jeder andere, aber kein Einrechnen und keine Pause. Er bleibt liegen, statt nach 10 min aufgeräumt zu werden
	protected bool EV_SetzeTot(notnull EV_Verwundung verwundung)
	{
		EV_LoescheEintrag();
		
		if (verwundung.m_bVorherHeilen)
			EV_HeileVorher();
		
		EV_SetzeWundenUndBlut(verwundung);
		
		SCR_GarbageSystem aufraeumen = SCR_GarbageSystem.GetByEntityWorld(GetOwner());
		if (aufraeumen)
			aufraeumen.UpdateBlacklist(GetOwner(), true);
		
		Kill(GetInstigator());
		
		if (GetState() == EDamageState.DESTROYED)
			return true;
		
		// Eine Mission kann Spieler unsterblich machen. Dann soll das Spiel die Figur später auch aufräumen
		if (aufraeumen)
			aufraeumen.UpdateBlacklist(GetOwner(), false);
		
		return false;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void EV_SetzeWundenUndBlut(notnull EV_Verwundung verwundung)
	{
		foreach (string name, float zustand : verwundung.GetWunden())
		{
			EV_SetzeWunde(name, zustand);
		}
		
		if (verwundung.m_fBlut != EV_Verwundung.UNVERAENDERT)
			m_pBloodHitZone.SetHealthScaled(Math.Clamp(verwundung.m_fBlut, 0, 1));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Mit false endet auch eine laufende Infusion, sonst füllte sie das Blut des neuen Falls auf
	protected void EV_HeileVorher()
	{
		m_EV_bEigenesHeilen = true;
		FullHeal(false);
		m_EV_bEigenesHeilen = false;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nach dem Heilen und nach dem Tod gehört die Figur wieder ganz dem Spiel
	protected void EV_LoescheEintrag()
	{
		m_EV_bEintrag = false;
		m_EV_bDanachPause = false;
		m_EV_fWeckRadiusM = 0;
		m_EV_fEinrechnenRestS = 0;
		m_EV_fZeitfaktorWach = 1;
		EV_WendeZeitfaktorAn(1);
		EV_AktualisiereEingefroren();
		
		if (!m_EV_bKiAbgeschaltet)
			return;
		
		m_EV_bKiAbgeschaltet = false;
		if (GetState() == EDamageState.DESTROYED)
			return;
		
		// Bewusstlosen schaltet das Spiel die KI beim Aufwachen selbst ein
		CharacterControllerComponent steuerung = EV_GetSteuerung();
		AIControlComponent ki = AIControlComponent.Cast(GetOwner().FindComponent(AIControlComponent));
		if (ki && steuerung && steuerung.GetLifeState() == ECharacterLifeState.ALIVE && !EV_IstVonSpielerGesteuert())
			ki.ActivateAI();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nur NPC: hinlegen und liegen lassen
	//! \param[in] erzwungen gleich nach dem Freigeben durch den Game Master, das Spiel nennt ihn da noch als Spieler
	void EV_LegeHin(bool erzwungen = false)
	{
		if (!erzwungen && EV_IstVonSpielerGesteuert())
			return;
		
		CharacterControllerComponent steuerung = EV_GetSteuerung();
		if (steuerung && steuerung.GetLifeState() == ECharacterLifeState.ALIVE && steuerung.GetStance() != ECharacterStance.PRONE)
			steuerung.SetStanceChange(ECharacterStanceChange.STANCECHANGE_TOPRONE);
		
		AIControlComponent ki = AIControlComponent.Cast(GetOwner().FindComponent(AIControlComponent));
		if (!ki || !ki.IsAIActivated())
			return;
		
		ki.DeactivateAI();
		m_EV_bKiAbgeschaltet = true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Auf einem eigenen Server wirkt der erste Befehl noch nicht, die Figur kommt erst vom Rechner des Game Masters zurück.
	//! Deshalb wird er wiederholt, bis sie liegt. Übernimmt sie gleich wieder jemand, geschieht nichts
	void EV_LegeNachFreigabeHin()
	{
		if (!EV_IstVerwundeter() || GetState() == EDamageState.DESTROYED)
			return;
		
		EV_LegeHin(true);
		GetGame().GetCallqueue().CallLater(EV_LegeNochmalHin, EV_HINLEGEN_ALLE_MS, false, EV_HINLEGEN_MAL);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void EV_LegeNochmalHin(int nochMal)
	{
		CharacterControllerComponent steuerung = EV_GetSteuerung();
		if (!steuerung || GetOwner().IsDeleted() || !EV_IstVerwundeter() || GetState() == EDamageState.DESTROYED)
			return;
		
		if (!EV_IstVonSpielerGesteuert() && steuerung.GetStance() == ECharacterStance.PRONE)
			return;
		
		EV_LegeHin();
		if (nochMal > 1)
			GetGame().GetCallqueue().CallLater(EV_LegeNochmalHin, EV_HINLEGEN_ALLE_MS, false, nochMal - 1);
	}
	
	//------------------------------------------------------------------------------------------------
	protected CharacterControllerComponent EV_GetSteuerung()
	{
		ChimeraCharacter figur = ChimeraCharacter.Cast(GetOwner());
		if (!figur)
			return null;
		
		return figur.GetCharacterController();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void EV_SetzeWeckRadius(float radiusM)
	{
		m_EV_fWeckRadiusM = Math.Max(radiusM, 0);
		if (!EV_WartetAufSpieler())
			return;
		
		EV_VerwundeteSystem system = EV_VerwundeteSystem.GetInstance();
		if (system)
			system.MeldeAn(this);
		else
			EV_Log.MeldeFehler("EV_VerwundeteSystem fehlt in dieser Welt, Spieler in der Nähe wecken nicht");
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
		// In diesem Takt gestorben: Der Eintrag ist schon gelöscht
		if (!EV_IstBeimEinrechnen())
			return;
		
		m_EV_fEinrechnenRestS -= timeSlice;
		m_EV_fEingerechnetS += timeSlice;
		
		if (!m_EV_bLageGeprueft && m_EV_fEingerechnetS >= EV_EINRECHNEN_MINDESTENS_S)
			EV_LegeAufRuecken();
		
		if (m_EV_fEinrechnenRestS <= 0)
			EV_BeendeEinrechnen();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Die Zunge verlegt den Atemweg in ACE nur auf dem Rücken, und nur dort gibt es den Handgriff dagegen.
	//! So früh wie möglich, denn beim Umlagern würfelt ACE den Atemweg neu
	protected void EV_LegeAufRuecken()
	{
		m_EV_bLageGeprueft = true;
		if (!m_EV_bZungeVerlegt)
			return;
		
		SCR_CharacterControllerComponent steuerung = SCR_CharacterControllerComponent.Cast(EV_GetSteuerung());
		if (!steuerung || steuerung.GetLifeState() != ECharacterLifeState.INCAPACITATED)
			return;
		
		if (steuerung.ACE_Medical_GetUnconsciousPose() != ACE_Medical_EUnconsciousPose.BACK)
			steuerung.ACE_Medical_Reposition(ACE_Medical_EUnconsciousPose.BACK);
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
		
		EV_WarneVorFruehemTod();
		
		if (!m_EV_bDanachPause)
			EV_WendeZeitfaktorAn(m_EV_fZeitfaktorWach);
		
		EV_AktualisiereEingefroren();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Es wird nur gewarnt, an der Figur ändert sich nichts
	protected void EV_WarneVorFruehemTod()
	{
		if (!m_pBloodHitZone || !m_ACE_Medical_Vitals)
			return;
		
		float dauerS = EV_Abschaetzung.SekundenBisTod(m_pBloodHitZone.GetHealthScaled(), m_pBloodHitZone.GetMaxHealth(), m_pBloodHitZone.GetTotalBleedingAmount(), m_ACE_Medical_Vitals.HasTensionPneumothorax(), m_EV_fZeitfaktorWach);
		if (!EV_Abschaetzung.IstZuFrueh(dauerS))
			return;
		
		// In Stufen von 5 s, damit viele ähnliche Fälle das Log nicht füllen
		float hoechstensS = Math.Floor(dauerS / 5) * 5 + 5;
		EV_Log.Warne(string.Format("Ein Verwundeter stirbt ohne Behandlung schon in weniger als %1 s, vorgesehen sind mindestens %2 s", hoechstensS, EV_Abschaetzung.MINDESTZEIT_S));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void EV_SetzeWunde(string name, float zustand)
	{
		SCR_CharacterHitZone zone = SCR_CharacterHitZone.Cast(GetHitZoneByName(name));
		if (!zone)
		{
			EV_Log.Warne(string.Format("Trefferzone '%1' gibt es an dieser Figur nicht", name));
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
		
		if (m_EV_fZeitfaktor == 0)
			EV_VerschiebeMedikamente();
		
		m_EV_fZeitfaktor = faktor;
		Replication.BumpMe();
		EV_AktualisiereEingefroren();
		
		if (faktor != 0)
		{
			EV_StarteEffekte();
			
			if (m_EV_bEintrag)
				EV_BeginneVerlauf();
			
			return;
		}
		
		m_EV_iPauseSeitMS = System.GetTickCount();
		EV_HalteEffekteAn();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void EV_BeginneVerlauf()
	{
		if (m_EV_Verlauf || GetState() == EDamageState.DESTROYED)
			return;
		
		EV_VerwundeteSystem system = EV_VerwundeteSystem.GetInstance();
		if (!system)
			return;
		
		m_EV_Verlauf = new EV_Verlauf();
		system.ZeichneAuf(this);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void EV_AktualisiereEingefroren()
	{
		bool eingefroren = m_EV_fZeitfaktor == 0 && !EV_IstBeimEinrechnen();
		if (eingefroren == m_EV_bEingefroren)
			return;
		
		m_EV_bEingefroren = eingefroren;
		Replication.BumpMe();
	}
	
	//------------------------------------------------------------------------------------------------
	//! In der Pause sind die Medikamente nicht gealtert
	protected void EV_VerschiebeMedikamente()
	{
		ACE_Medical_MedicationComponent medikamente = ACE_Medical_MedicationComponent.Cast(GetOwner().FindComponent(ACE_Medical_MedicationComponent));
		if (!medikamente)
			return;
		
		int dauerMS = System.GetTickCount(m_EV_iPauseSeitMS);
		array<ACE_Medical_EDrugType> arten;
		array<ref array<ref ACE_Medical_Dose>> gaben;
		medikamente.GetMedications(arten, gaben);
		
		foreach (array<ref ACE_Medical_Dose> gabenJeArt : gaben)
		{
			foreach (ACE_Medical_Dose gabe : gabenJeArt)
			{
				gabe.EV_Verschiebe(dauerMS);
			}
		}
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
	//! Neue Effekte in der Pause (Infusion, Blutung) warten bis zum Wecken. Anhaltender Schaden wie Feuer oder Gift weckt selbst, er käme sonst nie an
	override void OnDamageEffectAdded(notnull SCR_DamageEffect dmgEffect)
	{
		super.OnDamageEffectAdded(dmgEffect);
		
		if (!Replication.IsServer())
			return;
		
		if (m_EV_fZeitfaktor != 0)
		{
			if (SCR_BleedingDamageEffect.Cast(dmgEffect))
				EV_BeginneVerlauf();
			
			return;
		}
		
		SCR_PersistentDamageEffect effekt = SCR_PersistentDamageEffect.Cast(dmgEffect);
		if (!effekt)
			return;
		
		DotDamageEffect anhaltend = DotDamageEffect.Cast(effekt);
		if (anhaltend && anhaltend.GetDPS() > 0 && !EV_IstEigenerZustand(anhaltend.GetDamageType()))
			EV_Wecke(anhaltend.GetInstigator().GetInstigatorEntity());
		
		// Fällt die Figur gerade noch um, steht ihre Zeit auch nach dem Wecken kurz
		if (m_EV_fZeitfaktor == 0)
			EV_HalteEffektAn(effekt);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Jeder zugefügte Schaden beendet die Pause, auch ohne Spieler in der Nähe
	override protected void OnDamage(notnull BaseDamageContext damageContext)
	{
		super.OnDamage(damageContext);
		
		if (m_EV_fZeitfaktor != 0 || !Replication.IsServer() || !EV_IstZugefuegt(damageContext))
			return;
		
		IEntity verursacher;
		if (damageContext.instigator)
			verursacher = damageContext.instigator.GetInstigatorEntity();
		
		EV_Wecke(verursacher);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Was Weste oder Helm abfangen, belastet nur das Bewusstsein. Das Spiel meldet es nicht über OnDamage
	override void ArmorHitEventDamage(EDamageType type, float damage, IEntity instigator)
	{
		super.ArmorHitEventDamage(type, damage, instigator);
		
		if (m_EV_fZeitfaktor == 0 && damage > 0 && Replication.IsServer())
			EV_Wecke(instigator);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Alles, was der Figur jemand oder etwas antut. Was aus ihrem eigenen Zustand kommt, zählt nicht
	protected bool EV_IstZugefuegt(notnull BaseDamageContext schaden)
	{
		if (schaden.damageValue <= 0 || EV_IstEigenerZustand(schaden.damageType))
			return false;
		
		// So macht ein Skript jemanden bewusstlos, ohne ihn zu verletzen
		if (schaden.damageType == EDamageType.TRUE && schaden.struckHitZone == m_pResilienceHitZone)
			return false;
		
		return schaden.damageType != EDamageType.COLLISION || !EV_FaelltNochUm();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Blutung, Behandlung, Erholung und der Sauerstoffmangel, mit dem ACE beim Herzstillstand das Gehirn schädigt
	protected bool EV_IstEigenerZustand(EDamageType art)
	{
		return art == EDamageType.BLEEDING || art == EDamageType.HEALING || art == EDamageType.REGENERATION || art == EDamageType.ACE_MEDICAL_HYPOXIA;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Kurz nach dem Setzen und kurz nach dem Beginn der Pause
	protected bool EV_FaelltNochUm()
	{
		if (EV_IstBeimEinrechnen() && m_EV_fEingerechnetS < EV_EINRECHNEN_MINDESTENS_S)
			return true;
		
		return System.GetTickCount(m_EV_iPauseSeitMS) < EV_EINRECHNEN_MINDESTENS_S * 1000;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Heilt jemand anderes die Figur (Game Master, Mission), endet auch ihr Eintrag. Sonst stünde ihre Zeit weiter
	override void FullHeal(bool ignoreHealingDOT = true)
	{
		if (!m_EV_bEigenesHeilen && (m_EV_bEintrag || m_EV_fZeitfaktorWach != 1) && Replication.IsServer())
			EV_LoescheEintrag();
		
		super.FullHeal(ignoreHealingDOT);
		m_EV_Verlauf = null;
	}
	
	//------------------------------------------------------------------------------------------------
	override void ACE_Medical_OnKilled()
	{
		// Davor, denn ACE setzt Puls, Druck, Sättigung und Atmung hier auf 0
		if (m_EV_Verlauf)
			m_EV_Verlauf.Beende(this);
		
		super.ACE_Medical_OnKilled();
		
		if (!m_EV_bEintrag)
			return;
		
		EV_LoescheEintrag();
		
		EV_VerwundeteSystem system = EV_VerwundeteSystem.GetInstance();
		if (system)
			system.GetOnGestorben().Invoke(GetOwner());
	}
	
	//------------------------------------------------------------------------------------------------
	//! In der Pause wird die Kleidung nicht weiter blutig. Ein Treffer färbt sie trotzdem
	override void AddBloodToClothes(notnull SCR_CharacterHitZone hitZone, float immediateBloodEffect)
	{
		if (m_EV_bEingefroren && SCR_BloodOnClothesSystem.EV_IstImTakt())
			return;
		
		super.AddBloodToClothes(hitZone, immediateBloodEffect);
	}
}
