//------------------------------------------------------------------------------------------------
//! Puls, Blutdruck, Atmung und die Übergänge zwischen den Zuständen
modded class ACE_Medical_VitalStateMachine
{
	//------------------------------------------------------------------------------------------------
	override void OnUpdate(float timeSlice)
	{
		float faktor = 1;
		SCR_CharacterDamageManagerComponent verwaltung = m_pContext.m_pDamageManager;
		if (verwaltung)
			faktor = verwaltung.EV_GetZeitfaktor();
		
		if (faktor == 1)
		{
			super.OnUpdate(timeSlice);
			return;
		}
		
		// Einrechnen: Alles andere steht, nur Puls, Druck und Sättigung stellen sich auf die Verletzung ein
		if (verwaltung.EV_IstBeimEinrechnen())
		{
			verwaltung.EV_HalteAtemwegFrei();
			super.OnUpdate(timeSlice);
			verwaltung.EV_ZaehleEinrechnen(timeSlice);
			return;
		}
		
		if (faktor == 0)
			return;
		
		if (EV_IstZuBremsen())
			timeSlice *= faktor;
		
		super.OnUpdate(timeSlice);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Gebremst wird nur die fallende Sättigung bei verlegtem Atemweg. Ist er frei, erholt sich die Figur normal schnell,
	//! und eine Wiederbelebung läuft immer normal.
	protected bool EV_IstZuBremsen()
	{
		if (m_pContext.m_pVitals.CanBreath())
			return false;
		
		ACE_Medical_EVitalStateID zustand = m_pContext.m_pVitals.GetVitalStateID();
		return zustand != ACE_Medical_EVitalStateID.CARDIAC_ARREST && zustand != ACE_Medical_EVitalStateID.RESUSCITATION;
	}
}
