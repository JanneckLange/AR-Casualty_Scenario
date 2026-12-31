//------------------------------------------------------------------------------------------------
//! Blutverlust: steht in der Pause, läuft verlangsamt mit kürzerer Zeit. Die Blutungsstärke, die Sanitäter sehen, bleibt gleich.
modded class ACE_Medical_BloodLossDamageEffect
{
	//------------------------------------------------------------------------------------------------
	protected override void EOnFrame(float timeSlice, SCR_ExtendedDamageManagerComponent dmgManager)
	{
		float faktor = 1;
		SCR_CharacterDamageManagerComponent verwaltung = SCR_CharacterDamageManagerComponent.Cast(dmgManager);
		if (verwaltung)
			faktor = verwaltung.EV_GetZeitfaktor();
		
		if (faktor == 1)
		{
			super.EOnFrame(timeSlice, dmgManager);
			return;
		}
		
		if (faktor == 0)
			return;
		
		super.EOnFrame(timeSlice * faktor, dmgManager);
	}
}
