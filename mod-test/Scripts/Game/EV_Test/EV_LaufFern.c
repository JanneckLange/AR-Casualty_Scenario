//------------------------------------------------------------------------------------------------
//! plan.md, N6, auf Arland: Der Spieler steht im Dorf, die Figur liegt 2,8 km entfernt am Ufer. Er kommt hin, weckt sie, geht weg und kommt wieder.
//! Auf der flachen Testkarte geht das nicht, sie ist nur 200 m breit
class EV_LaufFern : EV_Lauf
{
	protected static const vector UFER = "352 0 2231";
	protected static const float DANEBEN_M = 50;
	protected static const float HERAN_M = 4.5;
	
	protected vector m_vHeim;
	
	//------------------------------------------------------------------------------------------------
	override protected bool StelleAuf()
	{
		vector mitte = m_Rahmen.GetOrigin();
		bool gut = Verwunde("N6", UFER[0], UFER[2], Fall("T1_Bauch"));
		return Verwunde("NAH", mitte[0] + 15, mitte[2], Fall("T1_Oberschenkel")) && gut;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Ablauf()
	{
		int spieler = m_Rahmen.FindeSpieler();
		IEntity figur = GetGame().GetPlayerManager().GetPlayerControlledEntity(spieler);
		if (spieler <= 0 || !figur)
			return;
		
		if (Einmal("client"))
			m_vHeim = figur.GetOrigin();
		
		if (!HoleFigur("N6"))
			return;
		
		vector ziel = HoleFigur("N6").GetOrigin();
		if (Seit("client", 20) && Einmal("hin"))
		{
			EV_Mess.Schreibe(string.Format("FERN was=vorher abstand=%1", vector.Distance(figur.GetOrigin(), ziel)));
			m_Rahmen.BringeSpieler(spieler, ziel + Vector(DANEBEN_M, 0, 0));
		}
		
		if (Seit("hin", 30) && Einmal("heran"))
		{
			Pruefe("N6", "abstand_m", vector.Distance(figur.GetOrigin(), ziel), DANEBEN_M, 5);
			PruefeWahr("N6", "pausiert", Hole("N6").EV_IstEingefroren());
			m_Rahmen.BringeSpieler(spieler, ziel + Vector(HERAN_M, 0, 0));
		}
		
		if (Seit("heran", 10) && Einmal("weg"))
		{
			PruefeWahr("N6", "geweckt", Ist("N6.geweckt"));
			m_Rahmen.BringeSpieler(spieler, m_vHeim);
		}
		
		if (Seit("weg", 20) && Einmal("wieder"))
		{
			EV_Mess.Schreibe(string.Format("FERN was=weg abstand=%1", vector.Distance(figur.GetOrigin(), ziel)));
			m_Rahmen.BringeSpieler(spieler, ziel + Vector(DANEBEN_M, 0, 0));
		}
		
		if (!Seit("wieder", 20))
			return;
		
		SchreibeZustand("ende", "N6", Hole("N6"));
		m_bFertig = true;
	}
}
