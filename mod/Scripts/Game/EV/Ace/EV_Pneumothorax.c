//------------------------------------------------------------------------------------------------
//! Pneumothorax: ACE würfelt einmal je Minute. In der Pause gar nicht, verlangsamt nur in jedem zehnten Takt (bei Faktor 0,1).
modded class ACE_Medical_PneumothoraxJob
{
	protected float m_EV_fTakt = 0;
	
	//------------------------------------------------------------------------------------------------
	override void OnUpdate(float timeSlice)
	{
		float faktor = 1;
		if (m_pContext && m_pContext.m_pDamageManager)
			faktor = m_pContext.m_pDamageManager.EV_GetZeitfaktor();
		
		if (faktor == 1)
		{
			super.OnUpdate(timeSlice);
			return;
		}
		
		if (faktor == 0)
			return;
		
		m_EV_fTakt += faktor;
		if (m_EV_fTakt < 0.999) // 0,1 zehnmal addiert ergibt nicht genau 1
			return;
		
		m_EV_fTakt -= 1;
		super.OnUpdate(timeSlice);
	}
}
