//------------------------------------------------------------------------------------------------
//! Nimmt Gesundheit, Blut, Resilienz, Gehirn und Vitalwerte aus dem Panel über einer Figur. Dafür gibt es den medizinischen Überblick.
//! Ablehnen in der Zeile selbst reicht nicht, das Spiel aktualisiert auch abgelehnte. Fahrzeuge haben eine eigene Liste und bleiben, wie sie sind
[BaseContainerProps(), SCR_BaseContainerCustomTitleEnum(EEditableEntityType, "m_EntityType")]
modded class SCR_EntityTooltipDetailType
{
	//------------------------------------------------------------------------------------------------
	override bool CreateDetailType(EEditableEntityType type, Widget parent, SCR_EditableEntityComponent entity, out bool showImage = true)
	{
		if (type == EEditableEntityType.CHARACTER && m_EntityType == type && m_aDetails)
			EV_EntferneMedizin();
		
		return super.CreateDetailType(type, parent, entity, showImage);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void EV_EntferneMedizin()
	{
		for (int i = m_aDetails.Count() - 1; i >= 0; i--)
		{
			if (EV_IstErsetzt(m_aDetails[i]))
				m_aDetails.RemoveOrdered(i);
		}
		
		// Der Strich zwischen Werten und Person stünde sonst am Ende für sich allein
		int letzte = m_aDetails.Count() - 1;
		if (letzte >= 0 && SCR_IdentityDividerTooltipDetail.Cast(m_aDetails[letzte]))
			m_aDetails.RemoveOrdered(letzte);
	}
	
	//------------------------------------------------------------------------------------------------
	protected bool EV_IstErsetzt(SCR_EntityTooltipDetail zeile)
	{
		return ACE_Medical_HealthTooltipDetail.Cast(zeile) || SCR_BloodTooltipDetail.Cast(zeile) || ACE_Medical_ResilienceTooltipDetail.Cast(zeile) || ACE_Medical_BrainTooltipDetail.Cast(zeile) || ACE_Medical_VitalSignsTooltipDetail.Cast(zeile);
	}
}
