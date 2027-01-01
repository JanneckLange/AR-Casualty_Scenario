//------------------------------------------------------------------------------------------------
//! Medikamente wirken und klingen in der Pause nicht weiter ab
modded class ACE_Medical_Medication_SimulationJob
{
	//------------------------------------------------------------------------------------------------
	override void OnUpdate(float timeSlice)
	{
		if (m_pContext && m_pContext.m_pDamageManager && m_pContext.m_pDamageManager.EV_GetZeitfaktor() == 0)
			return;
		
		super.OnUpdate(timeSlice);
	}
}

//------------------------------------------------------------------------------------------------
modded class ACE_Medical_Dose
{
	//------------------------------------------------------------------------------------------------
	//! Verschiebt die Gabe nach hinten, höchstens bis "gerade eben". ACE misst ihr Alter in echter Zeit
	void EV_Verschiebe(int dauerMS)
	{
		int alterMS = System.GetTickCount(m_iAdministrationTimeMS);
		if (dauerMS > alterMS)
			dauerMS = alterMS;
		
		m_iAdministrationTimeMS += dauerMS;
	}
}

//------------------------------------------------------------------------------------------------
modded class ACE_Medical_MedicationComponent
{
	//------------------------------------------------------------------------------------------------
	override void AddMedication(ACE_Medical_Dose dose)
	{
		super.AddMedication(dose);
		EV_Verwundete.Merke(GetOwner(), EV_EMassnahme.MEDIKAMENT + dose.GetDrugType());
	}
}
