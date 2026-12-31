//------------------------------------------------------------------------------------------------
//! "Herzstillstand statt Tod": Der Schalter der Mission gilt für diese eine Figur nur während des Übergangs anders
modded class ACE_Medical_CardiacArrestState
{
	//------------------------------------------------------------------------------------------------
	override void OnEnter(ACE_Medical_CharacterContext context)
	{
		if (s_pCirculationSettings.m_bCardiacArrestForAIEnabled || !context.m_pDamageManager || !context.m_pDamageManager.EV_IstHerzstillstandStattTod())
		{
			super.OnEnter(context);
			return;
		}
		
		s_pCirculationSettings.m_bCardiacArrestForAIEnabled = true;
		super.OnEnter(context);
		s_pCirculationSettings.m_bCardiacArrestForAIEnabled = false;
	}
}
