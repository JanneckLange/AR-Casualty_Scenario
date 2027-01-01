//------------------------------------------------------------------------------------------------
//! Ein Verwundeter, den ein Game Master übernommen hatte, legt sich nach dem Freigeben wieder hin
modded class SCR_PlayerController
{
	//------------------------------------------------------------------------------------------------
	//! Wechselt der Game Master direkt zur nächsten Figur, ruft sich das Spiel hier selbst zuerst mit null auf
	override void SetPossessedEntity(IEntity entity)
	{
		SCR_ChimeraCharacter freigegeben;
		if (m_bIsPossessing && !entity)
			freigegeben = SCR_ChimeraCharacter.Cast(GetControlledEntity());
		
		super.SetPossessedEntity(entity);
		
		if (!freigegeben || !Replication.IsServer())
			return;
		
		SCR_CharacterDamageManagerComponent verwaltung = SCR_CharacterDamageManagerComponent.Cast(freigegeben.GetDamageManager());
		if (verwaltung && verwaltung.EV_IstVerwundeter() && verwaltung.GetState() != EDamageState.DESTROYED)
			verwaltung.EV_LegeHin(true);
	}
}
