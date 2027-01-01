//------------------------------------------------------------------------------------------------
//! plan.md, 6.4 und E4: aufbauen, speichern, beenden. Mit --laden: dieselben Figuren wiederfinden und elf Minuten zusehen.
//! Läuft in der Markerwelt, dort stehen die Marker von S5 und S6 und die Slots von E4
class EV_LaufSpielstand : EV_Lauf
{
	protected static const float SPEICHERN_S = 80;       //!< dann stehen auch die Figuren der Marker still
	protected static const float TOTER_S = 690;          //!< nach 10 min räumt das Spiel Tote auf
	protected static const int S5_ANZAHL = 6;
	protected static const float UMKREIS_S5_M = 12;
	
	protected ref array<IEntity> m_aGesehen = {};
	protected ref array<string> m_aNamen = {"S1", "S2", "S3", "S4", "S7a", "S7b", "SAN", "E4a", "E4b", "E4c", "E4d", "E4e"};
	protected ref array<vector> m_aOrte = {"85 0 100", "90 0 100", "95 0 100", "100 0 100", "105 0 100", "110 0 100", "115 0 100", "130 0 100", "134 0 100", "138 0 100", "130 0 110", "134 0 110"};
	
	//------------------------------------------------------------------------------------------------
	override float GetHoechstensS()
	{
		return 780;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected bool StelleAuf()
	{
		if (!GetMarker("EV_S5") || !GetMarker("EV_S6"))
			return false;
		
		if (m_Rahmen.IstGeladen())
			return true;
		
		bool gut = Verwunde("S1", 85, 100, Fall("T1_Oberschenkel"));
		EV_Verwundung langsam = Fall("T3_Unterarm", EINRECHNEN_KURZ_S, false);
		if (langsam)
			langsam.m_fZeitfaktor = 0.1;
		
		gut = Verwunde("S2", 90, 100, langsam) && gut;
		gut = Verwunde("S3", 95, 100, Fall("Tot")) && gut;
		gut = Verwunde("S7a", 105, 100, Fall("T1_Oberschenkel")) && gut;
		gut = Verwunde("S7b", 110, 100, Fall("T2_Pneumothorax")) && gut;
		gut = StelleHin("S4", 100, 100) != null && gut;
		return StelleHin("SAN", 115, 100) != null && gut;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Ablauf()
	{
		if (m_Rahmen.IstGeladen())
			NachLaden();
		else
			VorSpeichern();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void VorSpeichern()
	{
		if (m_fJetztS >= 10 && Einmal("e4.los"))
			WirkeAufEbeneUndListe();
		
		if (Seit("e4.los", 2) && Einmal("e4.ende"))
		{
			Zaehle();
			array<string> namen = {"E4a", "E4b", "E4c", "E4d", "E4e"};
			foreach (string name : namen)
			{
				PruefeWahr("E4", name + "_verwundet", EV_Verwundete.IstVerwundeter(FindeGesehenen(name)));
			}
		}
		
		if (m_fJetztS >= 12 && Einmal("s7.behandeln"))
		{
			Benutze("S7a", "SAN", TOURNIQUET, "LThigh");
			Benutze("S7a", "SAN", KOCHSALZ, "LThigh");
			Benutze("S7b", "SAN", PFLASTER, "Chest");
		}
		
		// Erst kurz vorher, sonst ist K beim Speichern schon tot
		if (m_fJetztS >= SPEICHERN_S - 20 && Einmal("s4.los") && !VerwundeOhneMod(Hole("S4"), "T1_Oberschenkel"))
			EV_Mess.Schreibe("FEHLER S4 ließ sich nicht verwunden", LogLevel.ERROR);
		
		if (m_fJetztS < SPEICHERN_S || !Einmal("speichern"))
			return;
		
		SchreibeAlle("vorher");
		Pruefe("S5", "anzahl_vorher", ZaehleBei("EV_S5", UMKREIS_S5_M), S5_ANZAHL, 0);
		Pruefe("S6", "anzahl_vorher", ZaehleBei("EV_S6", 2), 1, 0);
		m_Rahmen.Speichere();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void NachLaden()
	{
		array<float> zeiten = {5, 40, 120, 300, TOTER_S};
		foreach (float zeit : zeiten)
		{
			string name = "nach_" + Math.Round(zeit).ToString();
			if (m_fJetztS >= zeit && Einmal(name))
				SchreibeAlle(name);
		}
		
		if (m_fJetztS >= 45 && Einmal("s6.wecke"))
		{
			Pruefe("S5", "anzahl_nachher", ZaehleBei("EV_S5", UMKREIS_S5_M), S5_ANZAHL, 0);
			Pruefe("S6", "anzahl_nachher", ZaehleBei("EV_S6", 2), 1, 0);
			PruefeWahr("S6", "Marker_kennt_seine_Figur", GetMarker("EV_S6").GetLage() != null, false);
			GetMarker("EV_S6").Wecke();
		}
		
		if (Seit("s6.wecke", 1) && Einmal("s6.danach"))
			PruefeWahr("S6", "nach_Wecke_pausiert", EV_Verwundete.IstPausiert(FindeGesehenen("S6")), false);
		
		if (m_fJetztS < TOTER_S + 2)
			return;
		
		EV_Mess.Schreibe(string.Format("TOTER nach_s=%1 da=%2", m_fJetztS, FindeGesehenen("S3") != null));
		m_bFertig = true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Die Ebene hat drei Slots, die Liste nennt zwei weitere
	protected void WirkeAufEbeneUndListe()
	{
		SCR_ScenarioFrameworkGetLayerBase ebene = new SCR_ScenarioFrameworkGetLayerBase();
		ebene.m_sLayerBaseName = "EV_Ebene3";
		EV_SzenarioVerwunde aufEbene = new EV_SzenarioVerwunde();
		aufEbene.m_Ziel = ebene;
		aufEbene.m_sVorlage = "T3_Hand";
		aufEbene.m_iMaxNumberOfActivations = -1; // mit new gelten die Vorgaben der Felder nicht
		aufEbene.OnActivate(null);
		
		SCR_ScenarioFrameworkGetLayerBase erster = new SCR_ScenarioFrameworkGetLayerBase();
		erster.m_sLayerBaseName = "EV_E4d";
		SCR_ScenarioFrameworkGetLayerBase zweiter = new SCR_ScenarioFrameworkGetLayerBase();
		zweiter.m_sLayerBaseName = "EV_E4e";
		SCR_ScenarioFrameworkGetArrayOfEntities liste = new SCR_ScenarioFrameworkGetArrayOfEntities();
		liste.m_aGetters = {};
		liste.m_aGetters.Insert(erster);
		liste.m_aGetters.Insert(zweiter);
		EV_SzenarioVerwunde aufListe = new EV_SzenarioVerwunde();
		aufListe.m_Ziel = liste;
		aufListe.m_sVorlage = "T3_Hand";
		aufListe.m_iMaxNumberOfActivations = -1;
		aufListe.OnActivate(null);
	}
	
	//------------------------------------------------------------------------------------------------
	protected EV_Marker GetMarker(string name)
	{
		return EV_Marker.Cast(m_Rahmen.GetWorld().FindEntityByName(name));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Zaehle()
	{
		m_aGesehen.Clear();
		m_Rahmen.GetWorld().QueryEntitiesBySphere("105 1 110", 70, Nimm, null, EQueryEntitiesFlags.DYNAMIC);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return immer true, damit die Suche weitergeht
	protected bool Nimm(IEntity gefunden)
	{
		if (SCR_ChimeraCharacter.Cast(gefunden))
			m_aGesehen.Insert(gefunden);
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nach dem Laden kennt niemand mehr Namen, nur noch Orte
	protected string GetNameAmOrt(vector ort)
	{
		foreach (int i, vector platz : m_aOrte)
		{
			if (vector.DistanceXZ(ort, platz) < 1.9)
				return m_aNamen[i];
		}
		
		if (vector.DistanceXZ(ort, GetMarker("EV_S6").GetOrigin()) < 2)
			return "S6";
		
		if (vector.DistanceXZ(ort, GetMarker("EV_S5").GetOrigin()) < UMKREIS_S5_M)
			return "S5";
		
		return "fremd";
	}
	
	//------------------------------------------------------------------------------------------------
	protected IEntity FindeGesehenen(string name)
	{
		Zaehle();
		foreach (IEntity figur : m_aGesehen)
		{
			if (GetNameAmOrt(figur.GetOrigin()) == name)
				return figur;
		}
		
		return null;
	}
	
	//------------------------------------------------------------------------------------------------
	protected int ZaehleBei(string marker, float umkreisM)
	{
		Zaehle();
		int anzahl = 0;
		foreach (IEntity figur : m_aGesehen)
		{
			if (vector.DistanceXZ(figur.GetOrigin(), GetMarker(marker).GetOrigin()) < umkreisM)
				anzahl++;
		}
		
		return anzahl;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchreibeAlle(string wann)
	{
		Zaehle();
		EV_Mess.Schreibe(string.Format("FIGUREN wann=%1 anzahl=%2", wann, m_aGesehen.Count()));
		foreach (IEntity figur : m_aGesehen)
		{
			SCR_ChimeraCharacter charakter = SCR_ChimeraCharacter.Cast(figur);
			SchreibeZustand(wann, GetNameAmOrt(figur.GetOrigin()), SCR_CharacterDamageManagerComponent.Cast(charakter.GetDamageManager()));
		}
	}
}
