//------------------------------------------------------------------------------------------------
//! Wer behandelt, weckt. Hier: Verband, Tourniquet, Infusion, Injektoren, Riechsalz, Pflaster, Nadel, Tubus und Maske
modded class SCR_ConsumableItemComponent
{
	//------------------------------------------------------------------------------------------------
	override void ApplyItemEffect(IEntity target, IEntity user, ItemUseParameters animParams, IEntity item, bool deleteItem = true)
	{
		// Zuerst das Tempo: Wer noch pausiert, wacht dann gleich mit normaler Zeit auf
		bool verband = SCR_ConsumableBandage.Cast(m_ConsumableEffect) != null;
		if (verband)
			EV_Verwundete.BeendeVerlangsamung(target);
		
		if (SCR_ConsumableEffectHealthItems.Cast(m_ConsumableEffect))
			EV_Verwundete.WeckeDurchBehandlung(target, user);
		
		if (verband)
			EV_Verwundete.MerkeVerband(target, animParams);
		else if (ACE_Medical_ConsumableAmmoniumCarbonate.Cast(m_ConsumableEffect))
			EV_Verwundete.Merke(target, EV_EMassnahme.RIECHSALZ);
		
		super.ApplyItemEffect(target, user, animParams, item, deleteItem);
	}
}

//------------------------------------------------------------------------------------------------
//! Medical Kit und Heilstationen
modded class SCR_HealSupportStationComponent
{
	//------------------------------------------------------------------------------------------------
	override void OnExecutedServer(notnull IEntity actionOwner, notnull IEntity actionUser, notnull SCR_BaseUseSupportStationAction action)
	{
		SCR_BaseDamageHealSupportStationAction heilen = SCR_BaseDamageHealSupportStationAction.Cast(action);
		if (heilen && heilen.GetActionDamageManager())
			EV_Verwundete.WeckeDurchBehandlung(heilen.GetActionDamageManager().GetOwner(), actionUser);
		
		super.OnExecutedServer(actionOwner, actionUser, action);
	}
}

//------------------------------------------------------------------------------------------------
//! Wiederbelebung. Wer drückt, meldet ACE hier nicht
modded class ACE_Medical_VitalsComponent
{
	//------------------------------------------------------------------------------------------------
	override void SetIsCPRPerformed(bool isPerformed)
	{
		if (isPerformed)
			EV_Verwundete.WeckeDurchBehandlung(GetOwner());
		
		super.SetIsCPRPerformed(isPerformed);
	}
}

//------------------------------------------------------------------------------------------------
modded class ACE_Medical_ClearVomitAction
{
	//------------------------------------------------------------------------------------------------
	override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
	{
		EV_Verwundete.WeckeDurchBehandlung(pOwnerEntity, pUserEntity);
		super.PerformAction(pOwnerEntity, pUserEntity);
	}
}

//------------------------------------------------------------------------------------------------
modded class ACE_Medical_TiltHeadUserAction
{
	//------------------------------------------------------------------------------------------------
	override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
	{
		EV_Verwundete.WeckeDurchBehandlung(pOwnerEntity, pUserEntity);
		super.PerformAction(pOwnerEntity, pUserEntity);
	}
}

//------------------------------------------------------------------------------------------------
modded class ACE_Medical_RepositionUserAction
{
	//------------------------------------------------------------------------------------------------
	override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
	{
		EV_Verwundete.WeckeDurchBehandlung(pOwnerEntity, pUserEntity);
		super.PerformAction(pOwnerEntity, pUserEntity);
	}
}
