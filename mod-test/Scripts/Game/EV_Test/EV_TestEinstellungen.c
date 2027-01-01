//------------------------------------------------------------------------------------------------
//! Die Welt startet in der Workbench ohne Mission. Hier bekommt ACE den Missionskopf auf demselben Weg wie in einer echten Mission.
//! Auf einem eigenen Server nicht: Dort gilt der Kopf aus -MissionHeader, und ACE nimmt nur den ersten
#ifdef WORKBENCH
modded class ArmaReforgerScripted
{
	//------------------------------------------------------------------------------------------------
	override void OnAfterInit(BaseWorld world)
	{
		super.OnAfterInit(world);
		
		if (!Replication.IsServer() || s_bACE_WasMissionHeaderApplied || !ACE_GetSettingsConfig())
			return;
		
		SCR_MissionHeader kopf = SCR_MissionHeader.Cast(MissionHeader.ReadMissionHeader("{EAE97585554AEBF9}Missions/EV_Messwelt.conf"));
		if (!kopf)
		{
			EV_Mess.Schreibe("FEHLER Missionskopf nicht lesbar", LogLevel.ERROR);
			return;
		}
		
		kopf.ACE_ApplyToSettingsConfig(ACE_GetSettingsConfig());
		s_bACE_WasMissionHeaderApplied = true;
	}
}
#endif

//------------------------------------------------------------------------------------------------
//! Beide Werte sind in ACE geschützt, hier nur lesbar gemacht
modded class ACE_Medical_CardiacArrestDamageEffect
{
	//------------------------------------------------------------------------------------------------
	float EV_GetSchadenJeS()
	{
		return m_fBrainDamageRate;
	}
	
	//------------------------------------------------------------------------------------------------
	float EV_GetVorlaufS()
	{
		return m_fEffectStartDelayS;
	}
}

//------------------------------------------------------------------------------------------------
//! Liest jeden Wert aus plan/ace_einstellungen.txt im Spiel zurück. Erzeugt von .wz/kopf_erzeugen.mjs
class EV_TestEinstellungen
{
	protected static int s_iFalsch;
	protected static int s_iGeprueft;
	
	//------------------------------------------------------------------------------------------------
	//! \return true, wenn alle Werte stimmen
	static bool Pruefe()
	{
		s_iFalsch = 0;
		s_iGeprueft = 0;
		ACE_Medical_Core_Settings kern = ACE_SettingsHelperT<ACE_Medical_Core_Settings>.GetModSettings();
		ACE_Medical_Hitzones_Settings zonen = ACE_SettingsHelperT<ACE_Medical_Hitzones_Settings>.GetModSettings();
		ACE_Medical_Circulation_Settings kreislauf = ACE_SettingsHelperT<ACE_Medical_Circulation_Settings>.GetModSettings();
		ACE_Medical_Breathing_Settings atmung = ACE_SettingsHelperT<ACE_Medical_Breathing_Settings>.GetModSettings();
		if (!kern || !zonen || !kreislauf || !atmung)
		{
			EV_Mess.Schreibe("FEHLER ACE-Einstellungen fehlen", LogLevel.ERROR);
			return false;
		}
		
		Vergleiche("kern.m_fDefaultResilienceRegenScale", kern.m_fDefaultResilienceRegenScale, 0.15);
		Vergleiche("kern.m_fResilienceDamageScale", kern.m_fResilienceDamageScale, 1.15);
		Vergleiche("kern.m_fMinHealthScaledForEpinephrine", kern.m_fMinHealthScaledForEpinephrine, 0.33);
		Vergleiche("kern.m_bPlayerCannotDie", kern.m_bPlayerCannotDie, 0);
		Vergleiche("kern.m_bLitterEnabled", kern.m_bLitterEnabled, 1);
		Vergleiche("kern.m_fLitterCleanUpTime", kern.m_fLitterCleanUpTime, 900);
		Vergleiche("kern.m_bBleedOutForPlayersEnabled", kern.m_bBleedOutForPlayersEnabled, 1);
		Vergleiche("kern.m_fBleedingRateScale", kern.m_fBleedingRateScale, 1.15);
		Vergleiche("kern.m_fMaxTotalBleedingRate", kern.m_fMaxTotalBleedingRate, -1);
		Vergleiche("kern.m_fBloodRegenScale", kern.m_fBloodRegenScale, 0);
		Vergleiche("kern.m_fMedicalKitMaxHealScaled", kern.m_fMedicalKitMaxHealScaled, 0.5);
		Vergleiche("kern.m_fMedicalKitHealingPerExecution", kern.m_fMedicalKitHealingPerExecution, 2.5);
		Vergleiche("kern.m_ePainScreenEffectType", kern.m_ePainScreenEffectType, 4);
		Vergleiche("kern.m_fSecondChanceResilienceRegenScale", kern.m_fSecondChanceResilienceRegenScale, 0);
		Vergleiche("kern.m_fDefaultSecondChance", kern.m_fDefaultSecondChance, 0.5);
		Vergleiche("kern.m_fSecondChanceOnHead", kern.m_fSecondChanceOnHead, 0);
		Vergleiche("kern.m_fSecondChanceOnChest", kern.m_fSecondChanceOnChest, 0.45);
		Vergleiche("kern.m_fSecondChanceOnAbdomen", kern.m_fSecondChanceOnAbdomen, 0.65);
		Vergleiche("kern.m_bSecondChanceForFallDamageEnabled", kern.m_bSecondChanceForFallDamageEnabled, 0);
		Vergleiche("kern.m_bSecondChanceForAIEnabled", kern.m_bSecondChanceForAIEnabled, 0);
		Vergleiche("zonen.m_bOrganHitZonesEnabled", zonen.m_bOrganHitZonesEnabled, 1);
		Vergleiche("zonen.m_fSecondChanceOnHeart", zonen.m_fSecondChanceOnHeart, 0);
		Vergleiche("zonen.m_bInstantUnconOnMassiveBleeding", zonen.m_bInstantUnconOnMassiveBleeding, 1);
		Vergleiche("kreislauf.m_fDefaultHeartRateBPM", kreislauf.m_fDefaultHeartRateBPM, 80);
		Vergleiche("kreislauf.m_fDefaultStrokeVolumeML", kreislauf.m_fDefaultStrokeVolumeML, 95);
		Vergleiche("kreislauf.m_fDefaultMeanArterialPressureKPA", kreislauf.m_fDefaultMeanArterialPressureKPA, 12.443);
		Vergleiche("kreislauf.m_fDefaultPulsePressureKPA", kreislauf.m_fDefaultPulsePressureKPA, 5.3329);
		Vergleiche("kreislauf.m_UnstableThresholds.m_fHeartRateLowBPM", kreislauf.m_UnstableThresholds.m_fHeartRateLowBPM, 40);
		Vergleiche("kreislauf.m_UnstableThresholds.m_fHeartRateHighBPM", kreislauf.m_UnstableThresholds.m_fHeartRateHighBPM, 220);
		Vergleiche("kreislauf.m_UnstableThresholds.m_fMeanArterialPressureLowKPA", kreislauf.m_UnstableThresholds.m_fMeanArterialPressureLowKPA, 7.11);
		Vergleiche("kreislauf.m_UnstableThresholds.m_fMeanArterialPressureHighKPA", kreislauf.m_UnstableThresholds.m_fMeanArterialPressureHighKPA, 29.5);
		Vergleiche("kreislauf.m_UnstableThresholds.m_fMaxHeartForMeanArterialPressureLowBPM", kreislauf.m_UnstableThresholds.m_fMaxHeartForMeanArterialPressureLowBPM, 80);
		Vergleiche("kreislauf.m_UnstableThresholds.m_eBloodState", kreislauf.m_UnstableThresholds.m_eBloodState, 3);
		Vergleiche("kreislauf.m_CriticalThresholds.m_fHeartRateLowBPM", kreislauf.m_CriticalThresholds.m_fHeartRateLowBPM, 30);
		Vergleiche("kreislauf.m_CriticalThresholds.m_fHeartRateHighBPM", kreislauf.m_CriticalThresholds.m_fHeartRateHighBPM, 220);
		Vergleiche("kreislauf.m_CriticalThresholds.m_fMeanArterialPressureLowKPA", kreislauf.m_CriticalThresholds.m_fMeanArterialPressureLowKPA, 5.21);
		Vergleiche("kreislauf.m_CriticalThresholds.m_fMeanArterialPressureHighKPA", kreislauf.m_CriticalThresholds.m_fMeanArterialPressureHighKPA, 29.5);
		Vergleiche("kreislauf.m_CriticalThresholds.m_fMaxHeartForMeanArterialPressureLowBPM", kreislauf.m_CriticalThresholds.m_fMaxHeartForMeanArterialPressureLowBPM, 40);
		Vergleiche("kreislauf.m_CriticalThresholds.m_eBloodState", kreislauf.m_CriticalThresholds.m_eBloodState, 4);
		Vergleiche("kreislauf.m_CardiacArrestThresholds.m_fHeartRateLowBPM", kreislauf.m_CardiacArrestThresholds.m_fHeartRateLowBPM, 20);
		Vergleiche("kreislauf.m_CardiacArrestThresholds.m_fHeartRateHighBPM", kreislauf.m_CardiacArrestThresholds.m_fHeartRateHighBPM, 220);
		Vergleiche("kreislauf.m_CardiacArrestThresholds.m_fMeanArterialPressureLowKPA", kreislauf.m_CardiacArrestThresholds.m_fMeanArterialPressureLowKPA, 5.21);
		Vergleiche("kreislauf.m_CardiacArrestThresholds.m_fMeanArterialPressureHighKPA", kreislauf.m_CardiacArrestThresholds.m_fMeanArterialPressureHighKPA, 29.5);
		Vergleiche("kreislauf.m_CardiacArrestThresholds.m_fMaxHeartForMeanArterialPressureLowBPM", kreislauf.m_CardiacArrestThresholds.m_fMaxHeartForMeanArterialPressureLowBPM, 30);
		Vergleiche("kreislauf.m_CardiacArrestThresholds.m_eBloodState", kreislauf.m_CardiacArrestThresholds.m_eBloodState, 5);
		Vergleiche("kreislauf.m_CardiacArrestDamageEffect.m_fBrainDamageRate", kreislauf.m_CardiacArrestDamageEffect.EV_GetSchadenJeS(), 0.333);
		Vergleiche("kreislauf.m_CardiacArrestDamageEffect.m_fEffectStartDelayS", kreislauf.m_CardiacArrestDamageEffect.EV_GetVorlaufS(), 10);
		Vergleiche("kreislauf.m_bCardiacArrestForAIEnabled", kreislauf.m_bCardiacArrestForAIEnabled, GetHerzstillstandFuerKi());
		Vergleiche("kreislauf.m_fCPRStrokeVolumeScale", kreislauf.m_fCPRStrokeVolumeScale, 0.23);
		Vergleiche("kreislauf.m_fCPRSuccessCheckTimeoutS", kreislauf.m_fCPRSuccessCheckTimeoutS, 30);
		Vergleiche("kreislauf.m_fCPRSuccessChanceMin", kreislauf.m_fCPRSuccessChanceMin, 0);
		Vergleiche("kreislauf.m_fCPRSuccessChanceMax", kreislauf.m_fCPRSuccessChanceMax, 0.2);
		Vergleiche("kreislauf.m_fAmmoniumCarbonateSuccessChanceMin", kreislauf.m_fAmmoniumCarbonateSuccessChanceMin, 0.1);
		Vergleiche("kreislauf.m_fAmmoniumCarbonateSuccessChanceMax", kreislauf.m_fAmmoniumCarbonateSuccessChanceMax, 0.75);
		Vergleiche("kreislauf.m_fMaxRevivalResilienceRecoveryScale", kreislauf.m_fMaxRevivalResilienceRecoveryScale, 0.15);
		Vergleiche("kreislauf.m_fCardiacArrestMaxTotalBleedingRate", kreislauf.m_fCardiacArrestMaxTotalBleedingRate, 20);
		Vergleiche("atmung.m_fAirwayObstructionChance", atmung.m_fAirwayObstructionChance, 0.3);
		Vergleiche("atmung.m_fVomitChancePerMinute", atmung.m_fVomitChancePerMinute, 0.2);
		Vergleiche("atmung.m_fVomitCooldown", atmung.m_fVomitCooldown, 4);
		Vergleiche("atmung.m_fPneumothoraxChance", atmung.m_fPneumothoraxChance, 0.7);
		Vergleiche("atmung.m_fPneumothoraxDeteriorationChancePerMinute", atmung.m_fPneumothoraxDeteriorationChancePerMinute, 0.7);
		Vergleiche("atmung.m_fMaxPneumothoraxScale", atmung.m_fMaxPneumothoraxScale, 0.85);
		Vergleiche("atmung.m_fPneumothoraxScaleDeteriorationStep", atmung.m_fPneumothoraxScaleDeteriorationStep, 0.22);
		Vergleiche("atmung.m_fPneumothoraxArrestEnabled", atmung.m_fPneumothoraxArrestEnabled, 1);
		Vergleiche("atmung.m_fTensionPneumothoraxChance", atmung.m_fTensionPneumothoraxChance, 0.3);
		Vergleiche("atmung.m_fDeteriorateToTensionPneumothoraxChancePerMinute", atmung.m_fDeteriorateToTensionPneumothoraxChancePerMinute, 0.1);
		Vergleiche("atmung.m_fDefaultRespiratoryRateBPM", atmung.m_fDefaultRespiratoryRateBPM, 14.573);
		Vergleiche("atmung.m_fMaxRespiratoryRateBPM", atmung.m_fMaxRespiratoryRateBPM, 40);
		Vergleiche("atmung.m_fDefaultSpO2", atmung.m_fDefaultSpO2, 97.149);
		Vergleiche("atmung.m_fDefaultPalvCO2KPA", atmung.m_fDefaultPalvCO2KPA, 5.21);
		Vergleiche("atmung.m_bPaCO2Enabled", atmung.m_bPaCO2Enabled, 1);
		
		EV_Mess.Schreibe(string.Format("EINSTELLUNGEN geprueft=%1 falsch=%2 SpO2_instabil=%3 SpO2_kritisch=%4 SpO2_herzstillstand=%5", s_iGeprueft, s_iFalsch, kreislauf.m_UnstableThresholds.m_fSpO2, kreislauf.m_CriticalThresholds.m_fSpO2, kreislauf.m_CardiacArrestThresholds.m_fSpO2));
		return s_iFalsch == 0;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nur der Kopf EV_Netzwelt_Herz.conf schaltet ihn ein
	protected static int GetHerzstillstandFuerKi()
	{
		SCR_MissionHeader kopf = SCR_MissionHeader.Cast(GetGame().GetMissionHeader());
		if (kopf && kopf.m_sName == "EV Netzwelt Herz")
			return 1;
		
		return 0;
	}
	
	//------------------------------------------------------------------------------------------------
	protected static void Vergleiche(string name, float ist, float soll)
	{
		s_iGeprueft++;
		if (Math.AbsFloat(ist - soll) < 0.0001)
			return;
		
		s_iFalsch++;
		EV_Mess.Schreibe(string.Format("FALSCH %1 ist=%2 soll=%3", name, ist, soll), LogLevel.WARNING);
	}
}
