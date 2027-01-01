//------------------------------------------------------------------------------------------------
//! Aufrufe für Skripte und Missionen. Alle wirken nur auf dem Server und nur auf lebende Figuren.
class EV_Verwundete
{
	//------------------------------------------------------------------------------------------------
	//! Setzt einen Fall. Die Figur steht, bis ACE eingerechnet hat, dann pausiert sie oder läuft los.
	//! \return false, wenn die Figur nicht lebt, keine Figur ist oder der Aufruf nicht vom Server kommt
	static bool Setze(IEntity figur, notnull EV_Verwundung verwundung)
	{
		SCR_CharacterDamageManagerComponent verwaltung = GetVerwaltung(figur);
		if (!verwaltung)
			return false;
		
		return verwaltung.EV_Setze(verwundung);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Hält die ACE-Zeit der Figur an, die Werte bleiben stehen. Ein NPC legt sich dafür hin, seine KI bleibt aus.
	//! \param[in] weckRadiusM so nah muss ein Spieler kommen, damit die Pause endet. 0 = nur Skript, Behandlung oder zugefügter Schaden wecken
	static bool Pausiere(IEntity figur, float weckRadiusM = 0)
	{
		SCR_CharacterDamageManagerComponent verwaltung = GetVerwaltung(figur);
		if (!verwaltung)
			return false;
		
		verwaltung.EV_Pausiere(weckRadiusM);
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Lässt die ACE-Zeit weiterlaufen, normal oder verlangsamt, je nach SetzeZeitfaktor
	static bool Wecke(IEntity figur)
	{
		SCR_CharacterDamageManagerComponent verwaltung = GetVerwaltung(figur);
		if (!verwaltung)
			return false;
		
		verwaltung.EV_Wecke();
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Gilt bis zum ersten Verband oder Tourniquet, danach läuft die Zeit wieder normal.
	//! \param[in] faktor 1 = normal, 0.1 = zehnmal langsamer. Weckt eine pausierte Figur nicht
	static bool SetzeZeitfaktor(IEntity figur, float faktor)
	{
		SCR_CharacterDamageManagerComponent verwaltung = GetVerwaltung(figur);
		if (!verwaltung || faktor <= 0 || faktor > 1)
			return false;
		
		verwaltung.EV_SetzeZeitfaktorWach(faktor);
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	static bool IstPausiert(IEntity figur)
	{
		SCR_CharacterDamageManagerComponent verwaltung = GetVerwaltung(figur);
		return verwaltung && verwaltung.EV_GetZeitfaktor() == 0;
	}
	
	//------------------------------------------------------------------------------------------------
	//! true, sobald ein Fall gesetzt oder die Figur pausiert wurde, bis sie geheilt wird oder stirbt
	static bool IstVerwundeter(IEntity figur)
	{
		SCR_CharacterDamageManagerComponent verwaltung = GetVerwaltung(figur);
		return verwaltung && verwaltung.EV_IstVerwundeter();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ereignis beim Wecken. Parameter: Verwundeter, wer ihn geweckt hat (Spieler in der Nähe, Helfer oder Verursacher eines Schadens, null bei Skript, Wiederbelebung und Schaden ohne Verursacher).
	//! Endet die Pause durch Heilen oder einen neuen Fall ohne Pause, kommt es nicht. Ein tödlicher Treffer kann es noch kurz vor dem Tod auslösen.
	//! Es kann mitten in der Verarbeitung eines Treffers kommen: die Figur darin nicht löschen oder töten, sondern erst danach (CallLater)
	//! \return null auf Clients und solange keine Welt läuft
	static ScriptInvokerEntity2 GetOnGeweckt()
	{
		EV_VerwundeteSystem system = EV_VerwundeteSystem.GetInstance();
		if (!system)
			return null;
		
		return system.GetOnGeweckt();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ereignis, wenn ein Verwundeter stirbt. Parameter: Verwundeter. Als Tote gesetzte Figuren melden sich nicht
	//! \return null auf Clients und solange keine Welt läuft
	static ScriptInvokerEntity GetOnGestorben()
	{
		EV_VerwundeteSystem system = EV_VerwundeteSystem.GetInstance();
		if (!system)
			return null;
		
		return system.GetOnGestorben();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Von den Behandlungen gerufen, immer vor ihrer Wirkung: Sonst hielte die Pause die neue Infusion gleich wieder an
	static void WeckeDurchBehandlung(IEntity figur, IEntity helfer = null)
	{
		SCR_CharacterDamageManagerComponent verwaltung = GetVerwaltung(figur);
		if (verwaltung && verwaltung.EV_GetZeitfaktor() == 0)
			verwaltung.EV_Wecke(helfer);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Von den Behandlungen gerufen, nach dem Wecken: für den Verlauf im medizinischen Überblick
	//! \param[in] art EV_EMassnahme
	static void Merke(IEntity figur, int art)
	{
		SCR_CharacterDamageManagerComponent verwaltung = GetVerwaltung(figur);
		if (verwaltung)
			verwaltung.EV_Merke(art);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Wo er hinkommt, entscheidet das Spiel auf demselben Weg
	static void MerkeVerband(IEntity figur, ItemUseParameters angaben)
	{
		SCR_CharacterDamageManagerComponent verwaltung = GetVerwaltung(figur);
		if (verwaltung && angaben)
			verwaltung.EV_Merke(EV_EMassnahme.VERBAND, verwaltung.FindAssociatedHitZoneGroup(angaben.GetIntParam()));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Beim ersten Verband. Das Tourniquet meldet sich in der Schadensverwaltung selbst
	static void BeendeVerlangsamung(IEntity figur)
	{
		SCR_CharacterDamageManagerComponent verwaltung = GetVerwaltung(figur);
		if (verwaltung)
			verwaltung.EV_BeendeVerlangsamung();
	}
	
	//------------------------------------------------------------------------------------------------
	protected static SCR_CharacterDamageManagerComponent GetVerwaltung(IEntity figur)
	{
		if (!Replication.IsServer())
			return null;
		
		SCR_ChimeraCharacter charakter = SCR_ChimeraCharacter.Cast(figur);
		if (!charakter)
			return null;
		
		SCR_CharacterDamageManagerComponent verwaltung = SCR_CharacterDamageManagerComponent.Cast(charakter.GetDamageManager());
		if (!verwaltung || verwaltung.GetState() == EDamageState.DESTROYED)
			return null;
		
		return verwaltung;
	}
}
