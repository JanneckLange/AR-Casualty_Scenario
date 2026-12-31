//------------------------------------------------------------------------------------------------
//! Wacht ein Verwundeter auf, schaltet das Spiel seine KI wieder ein: Er würde aufstehen und weiterkämpfen
modded class SCR_ChimeraAIAgent
{
	//------------------------------------------------------------------------------------------------
	override void OnLifeStateChanged(ECharacterLifeState previousLifeState, ECharacterLifeState newLifeState)
	{
		super.OnLifeStateChanged(previousLifeState, newLifeState);
		
		if (newLifeState != ECharacterLifeState.ALIVE || !Replication.IsServer())
			return;
		
		SCR_ChimeraCharacter figur = SCR_ChimeraCharacter.Cast(GetControlledEntity());
		if (!figur)
			return;
		
		SCR_CharacterDamageManagerComponent verwaltung = SCR_CharacterDamageManagerComponent.Cast(figur.GetDamageManager());
		if (verwaltung && verwaltung.EV_IstVerwundeter())
			verwaltung.EV_LegeHin();
	}
}

//------------------------------------------------------------------------------------------------
//! Kameraden kommen nicht von selbst zu unseren Verwundeten, sonst weckt ein NPC sie. Ein Befehl des Gruppenführers geht weiter
[BaseContainerProps()]
modded class SCR_AIInfoReaction_Wounded
{
	//------------------------------------------------------------------------------------------------
	override void PerformReaction(notnull SCR_AIGroupUtilityComponent utility, SCR_AIMessageBase message)
	{
		SCR_AIMessage_Wounded meldung = SCR_AIMessage_Wounded.Cast(message);
		if (meldung && EV_Verwundete.IstVerwundeter(meldung.m_WoundedEntity))
			return;
		
		super.PerformReaction(utility, message);
	}
}
