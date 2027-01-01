//------------------------------------------------------------------------------------------------
//! ACE Dev merkt sich die Vitalwerte der neuen Figur erst nach super. Blutet sie schon, ruft super aber gleich BlackoutEffect und greift auf sie zu:
//! NULL pointer, sobald ein Game Master ohne eigene Figur einen Blutenden übernimmt (wissen/fehlerkatalog.md, V11)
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
