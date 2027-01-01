//------------------------------------------------------------------------------------------------
//! plan.md, 6.6: E1 bis E3, E5, E10 und K1. Braucht keinen Spieler. Die Figuren stehen bei x 20 bis 70, weit weg vom Einstieg
class EV_LaufNachhol : EV_Lauf
{
	protected static const float VERLUST_S = 120;
	
	protected ref EV_Massenlage m_Lage;
	protected float m_fBlutE5 = 0;
	protected float m_fBlutK = 0;
	protected float m_fVerlustE5 = 0;
	
	//------------------------------------------------------------------------------------------------
	override protected bool StelleAuf()
	{
		bool gut = StelleHin("SAN", 20, 110) && StelleHin("E1", 25, 100) && StelleHin("E5k", 70, 100);
		PruefeAufrufe("E1", "gesund", false, false, true);
		gut = gut && EV_Verwundete.Setze(HoleFigur("E1"), Fall("T1_Oberschenkel"));
		PruefeAufrufe("E1", "einrechnen", true, true, true);
		gut = Verwunde("E1T", 30, 100, Fall("Tot")) && gut;
		
		array<ResourceName> schuetzen = {SCHUETZE};
		m_Lage = EV_Verwundete.SpawneMassenlage("35 1 112", 4, 2, null, null, schuetzen);
		
		gut = Verwunde("E2W", 40, 100, Fall("T1_Oberschenkel", 60)) && gut;
		gut = Verwunde("E2V", 45, 100, Fall("T1_Oberschenkel", 60)) && gut;
		gut = Verwunde("E3", 50, 100, Fall("T1_Oberschenkel")) && gut;
		gut = Verwunde("E5a", 55, 100, Fall("T3_Hand", 20)) && gut;
		gut = Verwunde("E5b", 60, 100, Fall("T3_Hand", 120)) && gut;
		
		EV_Verwundung viertel = Fall("T3_Unterarm", EINRECHNEN_KURZ_S, false);
		if (viertel)
			viertel.m_fZeitfaktor = 0.25;
		
		gut = Verwunde("E5c", 65, 100, viertel) && gut;
		gut = Verwunde("E10", 25, 106, Fall("T1_Oberschenkel", EINRECHNEN_KURZ_S, false)) && gut;
		
		EV_Verwundung nurBehandlung = Fall("T1_Oberschenkel");
		if (nurBehandlung)
			nurBehandlung.m_fWeckRadiusM = 0;
		
		gut = Verwunde("K1", 30, 106, nurBehandlung) && gut;
		if (nurBehandlung)
			gut = Verwunde("K7", 35, 106, nurBehandlung.Kopiere()) && gut;
		
		Merke("los");
		return gut && m_Lage != null;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Ablauf()
	{
		PruefeE1();
		PruefeE2();
		PruefeE3();
		PruefeE5();
		PruefeE10();
		PruefeK1();
		PruefeK7();
		
		if (m_fJetztS >= 132 && Ist("E2W.tot") && Ist("e1.lage"))
		{
			PruefeAufrufe("E1", "gestorben", false, false, false, "E2W");
			m_bFertig = true;
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] name leer = die Figur heißt wie der Fall
	protected void PruefeAufrufe(string fall, string wann, bool pausiert, bool verwundet, bool lebt, string name = "")
	{
		if (name.IsEmpty())
			name = fall;
		
		IEntity figur = HoleFigur(name);
		PruefeWahr(fall, wann + "_IstPausiert", EV_Verwundete.IstPausiert(figur), pausiert);
		PruefeWahr(fall, wann + "_IstVerwundeter", EV_Verwundete.IstVerwundeter(figur), verwundet);
		PruefeWahr(fall, wann + "_IstAmLeben", EV_Verwundete.IstAmLeben(figur), lebt);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void PruefeE1()
	{
		if (m_fJetztS >= 3 && Einmal("e1.toter"))
			PruefeAufrufe("E1", "als_Toter_gesetzt", false, false, false, "E1T");
		
		if (m_fJetztS >= 8 && Einmal("e1.pause"))
		{
			PruefeAufrufe("E1", "pause", true, true, true);
			EV_Verwundete.Wecke(HoleFigur("E1"));
			PruefeAufrufe("E1", "wach", false, true, true);
		}
		
		if (m_fJetztS >= 11 && Einmal("e1.heil"))
		{
			Hole("E1").FullHeal();
			PruefeAufrufe("E1", "geheilt", false, false, true);
		}
		
		// Im Lauf "netz" stehen erst die 25 Figuren von N8 in der Schlange
		if (m_Lage.IstVollstaendig())
			Merke("e1.voll");
		
		// Wer einzeln aufwacht, zählt bei IstGeweckt nicht
		if (!Seit("e1.voll", 8) || !Einmal("e1.lage"))
			return;
		
		array<IEntity> figuren = {};
		m_Lage.GetFiguren(figuren);
		if (figuren.Count() != 2)
		{
			Pruefe("E1", "lage_anzahl", figuren.Count(), 2, 0);
			return;
		}
		
		PruefeWahr("E1", "lage_pausiert_IstGeweckt", m_Lage.IstGeweckt(), false);
		EV_Verwundete.Wecke(figuren[0]);
		PruefeWahr("E1", "lage_einer_wach_IstGeweckt", m_Lage.IstGeweckt(), false);
		m_Lage.Wecke();
		PruefeWahr("E1", "lage_geweckt_IstGeweckt", m_Lage.IstGeweckt());
		PruefeWahr("E1", "lage_keiner_pausiert", !EV_Verwundete.IstPausiert(figuren[0]) && !EV_Verwundete.IstPausiert(figuren[1]));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Wecke und Verband mitten im Einrechnen
	protected void PruefeE2()
	{
		if (m_fJetztS >= 20 && Einmal("e2.los"))
		{
			PruefeWahr("E2", "rechnet_noch_ein", Hole("E2W").EV_IstBeimEinrechnen() && Hole("E2V").EV_IstBeimEinrechnen());
			EV_Verwundete.Wecke(HoleFigur("E2W"));
			Benutze("E2V", "SAN", VERBAND, "LThigh");
		}
		
		if (Seit("e2.los", 1) && Einmal("e2.wach"))
		{
			PruefeWahr("E2", "Wecke_bricht_ab", !Hole("E2W").EV_IstBeimEinrechnen() && Hole("E2W").EV_GetZeitfaktor() == 1);
			PruefeWahr("E2", "Verband_bricht_ab", !Hole("E2V").EV_IstBeimEinrechnen() && Hole("E2V").EV_GetZeitfaktor() == 1);
			PruefeWahr("E2", "Ereignis_bei_beiden", Ist("E2W.geweckt") && Ist("E2V.geweckt"));
		}
		
		if (Ist("E2W.tot") && Einmal("e2.ende"))
			Pruefe("E2", "tod_s", Zwischen("e2.los", "E2W.tot"), TOD_OBERSCHENKEL_S, 10);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ein zweiter Fall ohne Pause hebt die Pause auf
	protected void PruefeE3()
	{
		if (m_fJetztS >= 15 && Einmal("e3.neu"))
		{
			PruefeWahr("E3", "pausiert_vorher", Hole("E3").EV_IstEingefroren());
			EV_Verwundete.Setze(HoleFigur("E3"), Fall("T1_Oberschenkel", EINRECHNEN_KURZ_S, false));
		}
		
		if (Seit("e3.neu", 0.5) && Hole("E3").EV_GetZeitfaktor() == 1 && Einmal("e3.wach"))
			Pruefe("E3", "laeuft_nach_s", Zwischen("e3.neu", "e3.wach"), 5, 1);
		
		if (Seit("e3.wach", 10) && Einmal("e3.blut"))
			PruefeWahr("E3", "verliert_Blut", Hole("E3").EV_GetBlut() < 0.74);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void PruefeE5()
	{
		if (Hole("E5a").EV_IstEingefroren() && Einmal("e5a"))
			Pruefe("E5", "einrechnen_20", Zwischen("los", "e5a"), 21, 1); // ACE rechnet jede Figur nur einmal je Sekunde, zu früh endet es nie
		
		if (Hole("E5b").EV_IstEingefroren() && Einmal("e5b"))
			Pruefe("E5", "einrechnen_120", Zwischen("los", "e5b"), 121, 1);
		
		if (Hole("E5c").EV_GetZeitfaktor() > 0 && Einmal("e5c.los"))
		{
			Pruefe("E5", "faktor", Hole("E5c").EV_GetZeitfaktor(), 0.25, 0.0001);
			if (!VerwundeOhneMod(Hole("E5k"), "T3_Unterarm"))
				EV_Mess.Schreibe("FEHLER E5k ließ sich nicht verwunden", LogLevel.ERROR);
			
			m_fBlutE5 = Hole("E5c").EV_GetBlut();
			m_fBlutK = Hole("E5k").EV_GetBlut();
		}
		
		if (!Seit("e5c.los", VERLUST_S) || !Einmal("e5c.ende"))
			return;
		
		float verlust = m_fBlutE5 - Hole("E5c").EV_GetBlut();
		float verlustK = m_fBlutK - Hole("E5k").EV_GetBlut();
		EV_Mess.Schreibe(string.Format("VERLUST e5c=%1 e5k=%2", verlust, verlustK));
		if (verlustK > 0)
			Pruefe("E5", "anteil_am_verlust_von_K", verlust / verlustK, 0.25, 0.025);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Was macht ein neuer Fall mit einem Tourniquet, das schon dran ist?
	protected void PruefeE10()
	{
		if (m_fJetztS >= 10 && Einmal("e10.tourniquet"))
			Benutze("E10", "SAN", TOURNIQUET, "LThigh");
		
		if (Seit("e10.tourniquet", 2) && Einmal("e10.neu"))
		{
			SchreibeZustand("vor_neuem_Fall", "E10", Hole("E10"));
			EV_Verwundete.Setze(HoleFigur("E10"), Fall("T1_Oberschenkel", EINRECHNEN_KURZ_S, false));
		}
		
		if (Seit("e10.neu", 10) && Einmal("e10.ende"))
			SchreibeZustand("nach_neuem_Fall", "E10", Hole("E10"));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Lauf 2, H2: Mehr als diese Bewegung im Inventar kommt auf dem Server nicht an. Mit echtem Client prüft es der Lauf "griff"
	protected void PruefeK7()
	{
		SCR_CharacterDamageManagerComponent k7 = Hole("K7");
		if (!k7)
			return;
		
		if (m_fJetztS >= 12 && Einmal("k7.anlegen"))
		{
			PruefeWahr("K7", "pausiert_vorher", k7.EV_IstEingefroren() && !k7.EV_IstAbgebunden("LThigh"));
			PruefeWahr("K7", "liess_sich_anlegen", LegeTourniquetUeberInventar("K7", "SAN", "LThigh"));
		}
		
		if (Seit("k7.anlegen", 2) && Einmal("k7.ende"))
		{
			PruefeWahr("K7", "ist_dran", k7.EV_IstAbgebunden("LThigh"));
			PruefeWahr("K7", "Bewegung_im_Inventar_weckt", k7.EV_GetZeitfaktor() == 1);
			int gezaehlt = 0;
			if (k7.EV_GetVerlauf())
				gezaehlt = k7.EV_GetVerlauf().GetMassnahmen().Count();
			
			Pruefe("K7", "im_Ueberblick", gezaehlt, 1, 0);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! Abstand 0: Nur die Behandlung kann wecken. Erst anlegen, dann wieder pausieren, dann abnehmen
	protected void PruefeK1()
	{
		SCR_CharacterDamageManagerComponent k1 = Hole("K1");
		if (m_fJetztS >= 9 && Einmal("k1.anlegen"))
		{
			PruefeWahr("K1", "pausiert_vorher", k1.EV_IstEingefroren());
			Benutze("K1", "SAN", TOURNIQUET, "LThigh");
		}
		
		if (Seit("k1.anlegen", 1) && Einmal("k1.pause"))
		{
			PruefeWahr("K1", "Anlegen_weckt", k1.EV_GetZeitfaktor() == 1 && k1.EV_IstAbgebunden("LThigh"));
			EV_Verwundete.Pausiere(HoleFigur("K1"), 0);
		}
		
		if (Seit("k1.pause", 3) && Einmal("k1.abnehmen"))
		{
			PruefeWahr("K1", "wieder_pausiert", k1.EV_IstEingefroren() && k1.EV_IstAbgebunden("LThigh"));
			PruefeWahr("K1", "liess_sich_abnehmen", NimmTourniquetAb("K1"));
		}
		
		if (Seit("k1.abnehmen", 1) && Einmal("k1.ende"))
		{
			PruefeWahr("K1", "ist_ab", !k1.EV_IstAbgebunden("LThigh"));
			PruefeWahr("K1", "Abnehmen_weckt", k1.EV_GetZeitfaktor() == 1);
		}
	}
}

//------------------------------------------------------------------------------------------------
//! plan.md, E6: Missionskopf mit Herzstillstand für KI (ev netz start herz --ruhig --rein --clients=0).
//! E6T und die Kontrollfigur E6KT bekommen nach dem Stillstand nur ein Tourniquet: Sie leben weiter, das Gehirn nimmt langsam Schaden.
//! Ohne Tourniquet stirbt die Figur, weil das Blut bei 0 ankommt. E6W1 bis E6W6 dazu Kochsalz und eine Herzdruckmassage: ACE würfelt alle 30 s,
//! und die Chance wächst mit dem Blutstand bis höchstens 20 %. Eine Figur allein sagt also nichts
class EV_LaufHerz : EV_Lauf
{
	protected static const int BELEBTE = 6;
	protected static const float STILLSTAND_S = 83;
	protected static const float TOD_S = 123;
	protected static const float TOURNIQUET_NACH_S = 5;
	protected static const float MASSAGE_NACH_S = 8;
	protected static const float MASSAGE_S = 330;
	protected static const int BEUTEL = 3;
	protected static const float GEHIRN_NACH_S = 200;
	
	protected ref array<string> m_aNamen = {"E6", "E6T"};
	protected float m_fBeutelS = 0;
	protected float m_fGehirnT = -1;
	protected float m_fGehirnKT = -1;
	
	//------------------------------------------------------------------------------------------------
	override float GetHoechstensS()
	{
		return 600;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected bool StelleAuf()
	{
		for (int i = 1; i <= BELEBTE; i++)
		{
			m_aNamen.Insert("E6W" + i.ToString());
		}
		
		bool gut = StelleHin("SAN", 85, 100) != null;
		foreach (int nummer, string name : m_aNamen)
		{
			gut = Verwunde(name, 90 + nummer * 3, 100, Fall("T1_Oberschenkel", EINRECHNEN_KURZ_S, false)) && gut;
		}
		
		return StelleHin("E6K", 118, 100) != null && StelleHin("E6KT", 121, 100) != null && gut;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Ablauf()
	{
		if (m_fJetztS >= 5 && Einmal("E6K.los"))
		{
			bool gut = VerwundeOhneMod(Hole("E6K"), "T1_Oberschenkel");
			gut = VerwundeOhneMod(Hole("E6KT"), "T1_Oberschenkel") && gut;
			if (!gut)
				EV_Mess.Schreibe("FEHLER E6K oder E6KT ließ sich nicht verwunden", LogLevel.ERROR);
		}
		
		bool massiert = false;
		foreach (string name : m_aNamen)
		{
			SCR_CharacterDamageManagerComponent figur = Hole(name);
			if (figur && m_fJetztS >= 2 && figur.EV_GetZeitfaktor() == 1)
				Merke(name + ".los");
			
			if (figur && figur.EV_HatStillstand())
				Merke(name + ".stillstand");
			
			if (name != "E6" && Seit(name + ".stillstand", TOURNIQUET_NACH_S) && Einmal(name + ".tourniquet"))
				Benutze(name, "SAN", TOURNIQUET, "LThigh");
			
			if (name.StartsWith("E6W") && !Massiere(name, figur))
				massiert = true;
		}
		
		array<string> kontrollen = {"E6K", "E6KT"};
		foreach (string kontrolle : kontrollen)
		{
			SCR_CharacterDamageManagerComponent k = Hole(kontrolle);
			if (k && k.EV_HatStillstand())
				Merke(kontrolle + ".stillstand");
		}
		
		if (Seit("E6KT.stillstand", TOURNIQUET_NACH_S) && Einmal("E6KT.tourniquet"))
			Benutze("E6KT", "SAN", TOURNIQUET, "LThigh");
		
		if (Seit("E6T.stillstand", GEHIRN_NACH_S) && Einmal("E6T.gehirn"))
			m_fGehirnT = HoleGehirn("E6T");
		
		if (Seit("E6KT.stillstand", GEHIRN_NACH_S) && Einmal("E6KT.gehirn"))
			m_fGehirnKT = HoleGehirn("E6KT");
		
		if (massiert || !Ist("E6.tot") || !Ist("E6K.tot") || !Ist("E6T.gehirn") || !Ist("E6KT.gehirn"))
			return;
		
		Pruefe("E6", "stillstand_s", Zwischen("E6.los", "E6.stillstand"), STILLSTAND_S, 5);
		Pruefe("E6", "tod_s", Zwischen("E6.los", "E6.tot"), TOD_S, 10);
		Pruefe("E6K", "stillstand_s", Zwischen("E6K.los", "E6K.stillstand"), STILLSTAND_S, 5);
		Pruefe("E6K", "tod_s", Zwischen("E6K.los", "E6K.tot"), TOD_S, 10);
		EV_Mess.Schreibe(string.Format("NUR_TOURNIQUET gehirn=%1 gehirn_k=%2 tot=%3 tot_k=%4", m_fGehirnT, m_fGehirnKT, Ist("E6T.tot"), Ist("E6KT.tot")));
		Pruefe("E6T", "gehirn_wie_K", m_fGehirnT, m_fGehirnKT, 0.02);
		m_bFertig = true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return -1, wenn die Figur weg ist
	protected float HoleGehirn(string name)
	{
		SCR_CharacterDamageManagerComponent figur = Hole(name);
		if (!figur)
			return -1;
		
		return figur.EV_GetGehirn();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Das Spiel hat je Figur nur einen Platz für Kochsalz: den nächsten erst, wenn der letzte leer ist. Der Helfer hängt einen je Sekunde auf
	protected void HaengeBeutelAn(string name, notnull SCR_CharacterDamageManagerComponent figur)
	{
		if (figur.EV_HatKochsalz() || m_fJetztS - m_fBeutelS < 1)
			return;
		
		for (int i = 1; i <= BEUTEL; i++)
		{
			if (!Einmal(name + ".beutel" + i.ToString()))
				continue;
			
			m_fBeutelS = m_fJetztS;
			Benutze(name, "SAN", KOCHSALZ, "RArm");
			return;
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! Bis das Herz wieder schlägt, die Figur stirbt oder die Zeit um ist
	//! \return true, wenn es nichts mehr zu tun gibt
	protected bool Massiere(string name, SCR_CharacterDamageManagerComponent figur)
	{
		if (Ist(name + ".aus"))
			return true;
		
		if (!figur || !Seit(name + ".stillstand", MASSAGE_NACH_S))
			return false;
		
		ACE_Medical_VitalsComponent werte = ACE_Medical_VitalsComponent.Cast(figur.GetOwner().FindComponent(ACE_Medical_VitalsComponent));
		if (!werte)
			return false;
		
		if (Einmal(name + ".massage"))
		{
			werte.SetIsCPRPerformed(true);
			return false;
		}
		
		HaengeBeutelAn(name, figur);
		bool lebt = !Ist(name + ".tot");
		bool schlaegt = lebt && !figur.EV_HatStillstand();
		if (lebt && !schlaegt && !Seit(name + ".massage", MASSAGE_S))
			return false;
		
		werte.SetIsCPRPerformed(false);
		Merke(name + ".aus");
		EV_Mess.Schreibe(string.Format("MASSAGE figur=%1 lebt=%2 herz_schlaegt=%3 nach_s=%4 blut=%5 gehirn=%6", name, lebt, schlaegt, Zwischen(name + ".massage", name + ".aus"), figur.EV_GetBlut(), figur.EV_GetGehirn()));
		return true;
	}
}
