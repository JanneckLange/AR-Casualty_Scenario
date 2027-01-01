//------------------------------------------------------------------------------------------------
//! plan.md, 6.1: was ein Client sieht, der erst nach vier Minuten kommt. Der Spieler steht am Anfang bei 105 75
class EV_LaufNetz : EV_Lauf
{
	protected static const float RUF_S = 210;          //!< der Client braucht rund 30 s, ist also nach 4 min da
	protected static const float BLICK_S = 180;
	protected static const float VERLUST_S = 120;
	protected static const float HERAN_M = 4.5;
	
	protected ref EV_Massenlage m_Lage;
	protected int m_iSpieler = 0;
	protected float m_fBlutN4 = 0;
	protected float m_fBlutK4 = 0;
	protected float m_fVerlustN4 = 0;
	protected vector m_vOrtN10;
	
	//------------------------------------------------------------------------------------------------
	override float GetHoechstensS()
	{
		return 780;
	}
	
	//------------------------------------------------------------------------------------------------
	override bool BrauchtClientSofort()
	{
		return false;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected bool StelleAuf()
	{
		bool gut = Verwunde("N1", 95, 100, Fall("T1_Oberschenkel", 60));
		gut = Verwunde("N3", 105, 100, Fall("T1_Oberschenkel", 60)) && gut;
		gut = Verwunde("N10", 85, 100, Fall("T4_Mehrfach", 60)) && gut;
		
		m_Lage = EV_Verwundete.SpawneMassenlage("105 1 140", 15, 25);
		return gut && m_Lage != null;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Ablauf()
	{
		BeobachteLage();
		if (m_fJetztS >= RUF_S && Einmal("ruf"))
		{
			if (!Verwunde("N9", 75, 100, Fall("T1_Oberschenkel", 120)))
				EV_Mess.Schreibe("FEHLER N9 steht nicht", LogLevel.ERROR);
			
			m_Rahmen.RufeClient();
		}
		
		SCR_CharacterDamageManagerComponent n9 = Hole("N9");
		if (n9 && n9.EV_IstEingefroren())
			Merke("n9.fertig");
		
		m_iSpieler = m_Rahmen.FindeSpieler();
		if (m_iSpieler <= 0)
			return;
		
		if (Einmal("client"))
			BeiClient();
		
		BeobachteN4();
		BeobachteN3();
		if (Seit("client", BLICK_S) && Ist("N3.tot") && Ist("K5.tot") && Einmal("blick.ende"))
			NachBlick();
	}
	
	//------------------------------------------------------------------------------------------------
	//! N8: fertig, lange bevor jemand beitritt
	protected void BeobachteLage()
	{
		array<IEntity> figuren = {};
		m_Lage.GetFiguren(figuren);
		if (m_Lage.IstVollstaendig() && Einmal("n8.voll"))
		{
			Pruefe("N8", "dauer_s", m_fJetztS, 26.25, 2.25);
			Pruefe("N8", "anzahl", figuren.Count(), 25, 0);
			foreach (int i, IEntity figur : figuren)
			{
				m_Rahmen.NimmAuf("N8_" + (i + 1).ToString(2), figur);
			}
		}
		
		if (Seit("n8.voll", 3) && Einmal("n8.klassen"))
			PruefeKlassen("N8", figuren, "4/6/10/2/3");
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BeiClient()
	{
		Pruefe("N2", "spaeter_beitritt_s", m_fJetztS, 240, 30);
		PruefeWahr("N9", "rechnet_noch_ein", Hole("N9").EV_IstBeimEinrechnen());
		m_vOrtN10 = HoleFigur("N10").GetOrigin();
		
		EV_Verwundung langsam = Fall("T3_Unterarm", EINRECHNEN_KURZ_S, false);
		if (langsam)
			langsam.m_fZeitfaktor = 0.1;
		
		bool gut = Verwunde("N4", 115, 100, langsam);
		if (!StelleHin("K4", 120, 100) || !StelleHin("K5", 125, 100) || !gut)
			EV_Mess.Schreibe("FEHLER N4, K4 oder K5 steht nicht", LogLevel.ERROR);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BeobachteN4()
	{
		if (Seit("client", 2) && Einmal("k.los"))
		{
			if (!VerwundeOhneMod(Hole("K4"), "T3_Unterarm") || !VerwundeOhneMod(Hole("K5"), "T1_Oberschenkel"))
				EV_Mess.Schreibe("FEHLER K4 oder K5 ließ sich nicht verwunden", LogLevel.ERROR);
			else
				m_fBlutK4 = Hole("K4").EV_GetBlut();
		}
		
		SCR_CharacterDamageManagerComponent n4 = Hole("N4");
		if (Ist("client") && n4 && !n4.EV_IstBeimEinrechnen() && Einmal("n4.los"))
		{
			m_fBlutN4 = n4.EV_GetBlut();
			Pruefe("N4", "faktor", n4.EV_GetZeitfaktor(), 0.1, 0.0001);
		}
		
		if (Seit("n4.los", VERLUST_S) && Einmal("n4.ende"))
			m_fVerlustN4 = m_fBlutN4 - n4.EV_GetBlut();
		
		// Beide Strecken sind 120 s lang, sie beginnen nur nicht zugleich
		if (Seit("k.los", VERLUST_S) && Ist("n4.ende") && Einmal("k4.ende"))
		{
			float verlust = (m_fBlutK4 - Hole("K4").EV_GetBlut()) * VERLUST_S / (m_fJetztS - m_mMarken.Get("k.los"));
			EV_Mess.Schreibe(string.Format("VERLUST n4=%1 k4=%2", m_fVerlustN4, verlust));
			if (verlust > 0)
				Pruefe("N4", "anteil_am_verlust_von_K", m_fVerlustN4 / verlust, 0.1, 0.01);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BeobachteN3()
	{
		IEntity spieler = GetGame().GetPlayerManager().GetPlayerControlledEntity(m_iSpieler);
		IEntity n3 = HoleFigur("N3");
		if (!spieler || !n3)
			return;
		
		if (Seit("client", 15) && Einmal("heran"))
		{
			PruefeWahr("N3", "pausiert_vorher", EV_Verwundete.IstPausiert(n3));
			m_Rahmen.BringeSpieler(m_iSpieler, n3.GetOrigin() - Vector(0, 0, HERAN_M));
		}
		
		if (Ist("heran") && vector.Distance(spieler.GetOrigin(), n3.GetOrigin()) < 5)
			Merke("n3.da");
		
		if (Ist("N3.geweckt") && Ist("n3.da") && Einmal("n3.pruefen"))
			Pruefe("N3", "wecken_s", Zwischen("n3.da", "N3.geweckt"), 0, 1);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void NachBlick()
	{
		Pruefe("N3", "tod_s", Zwischen("N3.geweckt", "N3.tot"), TOD_OBERSCHENKEL_S, 5);
		Pruefe("N5", "tod_s", Zwischen("k.los", "K5.tot"), TOD_OBERSCHENKEL_S, 5);
		Pruefe("N9", "eingerechnet_s", Zwischen("ruf", "n9.fertig"), 121, 1); // ACE rechnet jede Figur nur einmal je Sekunde, zu früh endet es nie
		
		SCR_CharacterDamageManagerComponent n1 = Hole("N1");
		PruefeWahr("N1", "pausiert", n1.EV_IstEingefroren());
		Pruefe("N1", "blut", n1.EV_GetBlut(), 0.75, 0.001);
		
		SCR_CharacterDamageManagerComponent n10 = Hole("N10");
		PruefeWahr("N10", "bewusstlos", n10.EV_IstBewusstlos());
		Pruefe("N10", "verschoben_m", vector.Distance(m_vOrtN10, n10.GetOwner().GetOrigin()), 0, 0.5);
		
		m_bFertig = true;
	}
}
