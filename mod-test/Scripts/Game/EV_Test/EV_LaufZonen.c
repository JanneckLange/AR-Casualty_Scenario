//------------------------------------------------------------------------------------------------
//! E7: Jede Vorlage einmal wach, auf einem Server ohne ACE Medical Hitzones. Dafür gibt es keine gerechnete Zeit, niemand darf aber früher als nach 45 s sterben.
//! Mit Hitzones gestartet ist es die Gegenprobe. Start: node .wz/s5_e7.mjs
class EV_LaufZonen : EV_Lauf
{
	protected static const float FRUEHESTENS_S = 45;
	protected static const float DAUER_S = 135;
	protected static const float REIHE_X = 20;
	protected static const float ABSTAND_M = 6;
	protected static const float REIHE_Z = 100;
	
	protected ref array<string> m_aVorlagen = {"T1_Oberschenkel", "T1_BauchArm", "T1_Bauch", "T1_Huefte", "T1_Spannung", "T1_Atemweg", "T2_Pneumothorax", "T2_BeinArm", "T3_Unterarm", "T3_Hand", "T4_Mehrfach"};
	
	//------------------------------------------------------------------------------------------------
	override protected bool StelleAuf()
	{
		bool gut = Verwunde("PAUSE", REIHE_X, REIHE_Z + ABSTAND_M, Fall("T1_Oberschenkel"));
		foreach (int i, string vorlage : m_aVorlagen)
		{
			gut = Verwunde(vorlage, REIHE_X + i * ABSTAND_M, REIHE_Z, Fall(vorlage, EINRECHNEN_KURZ_S, false)) && gut;
		}
		
		return gut;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Ablauf()
	{
		foreach (string vorlage : m_aVorlagen)
		{
			SCR_CharacterDamageManagerComponent figur = Hole(vorlage);
			if (!figur || figur.EV_GetZeitfaktor() != 1 || !figur.EV_IstVerwundeter() || !Einmal(vorlage + ".los"))
				continue;
			
			SchreibeZustand("los", vorlage, figur);
			// Fehlt eine Trefferzone, warnt die Mod nur, und die Figur bliebe heil
			PruefeWahr(vorlage, "blutet", figur.GetBloodHitZone() && figur.GetBloodHitZone().GetTotalBleedingAmount() > 0);
		}
		
		if (m_fJetztS < DAUER_S)
			return;
		
		foreach (string fertige : m_aVorlagen)
		{
			// Ohne Beginn wäre die Prüfung ohne Aussage bestanden
			PruefeWahr(fertige, "lief", Ist(fertige + ".los"));
			bool zuFrueh = Ist(fertige + ".tot") && Zwischen(fertige + ".los", fertige + ".tot") < FRUEHESTENS_S;
			PruefeWahr(fertige, "zu_frueh_tot", zuFrueh, false);
			EV_Mess.Schreibe(string.Format("E7_ZEIT vorlage=%1 tod_s=%2 gemessen_bis_s=%3", fertige, Zwischen(fertige + ".los", fertige + ".tot"), m_fJetztS));
		}
		
		SCR_CharacterDamageManagerComponent pause = Hole("PAUSE");
		PruefeWahr("PAUSE", "pausiert", pause && pause.EV_IstEingefroren());
		if (pause)
			Pruefe("PAUSE", "Blut", pause.EV_GetBlut(), 0.75, 0.001);
		
		m_bFertig = true;
	}
}
