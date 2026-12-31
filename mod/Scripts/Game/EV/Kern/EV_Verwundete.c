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
	//! Hält die ACE-Zeit der Figur an, die Werte bleiben stehen
	static bool Pausiere(IEntity figur)
	{
		SCR_CharacterDamageManagerComponent verwaltung = GetVerwaltung(figur);
		if (!verwaltung)
			return false;
		
		verwaltung.EV_Pausiere();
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
