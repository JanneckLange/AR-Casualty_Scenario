//------------------------------------------------------------------------------------------------
//! Fängt einen Fehler in ACE Dev ab (1.5.44): ACE merkt sich die Vitalwerte der neuen Figur erst nach super.
//! Blutet sie schon, ruft super aber gleich BlackoutEffect und greift auf sie zu. Übernimmt ein Game Master ohne eigene Figur einen Blutenden, bricht das Skript ab.
//! Hier stehen sie vorher fest, sonst ändert sich nichts
modded class SCR_BleedingScreenEffect
{
	//------------------------------------------------------------------------------------------------
	override void DisplayControlledEntityChanged(IEntity from, IEntity to)
	{
		if (to)
			m_pACE_Medical_VitalsComponent = ACE_Medical_VitalsComponent.Cast(to.FindComponent(ACE_Medical_VitalsComponent));
		
		super.DisplayControlledEntityChanged(from, to);
	}
}
