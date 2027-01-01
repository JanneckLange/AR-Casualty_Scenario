[EntityEditorProps(category: "EV/Test", description: "Messlauf Schritt 4: Marker, Massenlage, Szenario-Aktionen, Gemischt, Skript")]
class EV_Messlauf4Class : EV_Messlauf3Class
{
}

//------------------------------------------------------------------------------------------------
//! schritte/4_mission/plan.md, Abschnitt 6.1 bis 6.5 ohne ML9. Alles läuft nebeneinander, am längsten dauert der Stillstand der ersten Massenlage (ML4).
//! Die Zeiten im Plan hier zählen ab dem Setzen. Was aus Markern und Slots entsteht, steht in der Welt EV_Messwelt4
class EV_Messlauf4 : EV_Messlauf3
{
	protected static const int NPC_GEMISCHT = 12;
	protected static const float MESSUNG_MIN_S = 210;
	protected static const float EINGERECHNET_S = 95;      //!< dann steht auch die letzte Figur von ML1 still
	
	[Attribute("300", UIWidgets.EditBox, "So lange wird ML1 im Stillstand beobachtet, in Sekunden. 60 = Probe")]
	protected float m_fStillstandS;
	
	protected ref map<string, ref EV_Massenlage> m_mLagen = new map<string, ref EV_Massenlage>();
	protected ref map<string, int> m_mGezaehlt = new map<string, int>();
	protected ref array<string> m_aZeitreihe = {"MV5_01", "V"};
	
	protected ref array<ref EV_Messfigur> m_aFruehe = {}; //!< von Markern erzeugt, bevor der Lauf seine eigenen Figuren aufgestellt hat
	protected bool m_bAufgestellt = false;
	
	protected int m_iLetztesBildMs = 0;
	protected int m_iBilder = 0;
	protected float m_fBildMaxS = 0;
	protected float m_fBilderAb = 0;
	protected int m_iFahrzeuge = 0;
	protected vector m_vFalschesPrefab;
	
	//------------------------------------------------------------------------------------------------
	override protected float GetDauerS()
	{
		return Math.Max(MESSUNG_MIN_S, EINGERECHNET_S + m_fStillstandS + 5);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected float GetMessungS()
	{
		return GetDauerS() - 1;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void BaueListe()
	{
		m_Spieler = Neu("SP");
		m_Spieler.SetzePlatz(0, 0);
		m_Helfer = m_Spieler;
		Neu("K").SetzePlatz(4, -6);
		for (int i = 1; i <= NPC_GEMISCHT; i++)
		{
			int spalte = (i - 1) % 6;
			int reihe = (i - 1) / 6;
			Neu("MG" + i.ToString(2)).SetzePlatz(-15 + spalte * 3, -12 - reihe * 3);
		}
		
		EV_Verwundete.GetOnGeweckt().Insert(MeldeGeweckt);
		EV_Verwundete.GetOnGestorben().Insert(MeldeGestorben);
		SchreibeVerteilungen();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void MeldeGeweckt(IEntity figur, IEntity durch)
	{
		EV_Mess.Schreibe(string.Format("EREIGNIS_GEWECKT %1 durch=%2 T=%3", FindeName(figur), FindeName(durch), GetZeit() - m_fBeginn));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void MeldeGestorben(IEntity figur)
	{
		EV_Mess.Schreibe(string.Format("EREIGNIS_GESTORBEN %1 T=%2", FindeName(figur), GetZeit() - m_fBeginn));
	}
	
	//------------------------------------------------------------------------------------------------
	//! ML2: nur gerechnet, zum Vergleich mit werkzeug/modell/verteilung.mjs
	protected void SchreibeVerteilungen()
	{
		for (int n = 1; n <= 40; n++)
		{
			SchreibeVerteilung("standard", EV_Verteilung.Standard(), n);
		}
		
		EV_Verteilung ohneTote = EV_Verteilung.Standard();
		ohneTote.m_iTote = 0;
		SchreibeVerteilung("ohneTote", ohneTote, 10);
		SchreibeVerteilung("nurOberschenkel", NurOberschenkel(), 10);
		
		EV_Verteilung leer = NurOberschenkel();
		leer.m_aEinzelne = null;
		SchreibeVerteilung("leer", leer, 10);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchreibeVerteilung(string name, notnull EV_Verteilung verteilung, int n)
	{
		array<int> jeKlasse = {};
		verteilung.Zaehle(n, jeKlasse);
		array<EV_Vorlage> faelle = {};
		verteilung.Verteile(n, faelle);
		EV_Mess.Schreibe(string.Format("VERTEILUNG %1 n=%2 klassen=%3 faelle=%4", name, n, SCR_StringHelper.Join("/", jeKlasse), faelle.Count()));
	}
	
	//------------------------------------------------------------------------------------------------
	protected EV_Verteilung NurOberschenkel()
	{
		EV_Fallanteil anteil = new EV_Fallanteil();
		anteil.m_sKennung = "T1_Oberschenkel";
		anteil.m_iAnteil = 1;
		
		EV_Verteilung verteilung = EV_Verteilung.Standard();
		verteilung.m_iT1 = 0;
		verteilung.m_iT2 = 0;
		verteilung.m_iT3 = 0;
		verteilung.m_iT4 = 0;
		verteilung.m_iTote = 0;
		verteilung.m_aEinzelne = {anteil};
		return verteilung;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void NachErzeugen()
	{
		foreach (EV_Messfigur figur : m_aFiguren)
		{
			if (figur.m_Figur)
				figur.m_vStartOrt = figur.m_Figur.GetOrigin();
			
			AIControlComponent ki = AIControlComponent.Cast(figur.m_Figur.FindComponent(AIControlComponent));
			if (ki && figur != m_Spieler)
				ki.ActivateAI();
		}
		
		m_bAufgestellt = true;
		foreach (EV_Messfigur fruehe : m_aFruehe)
		{
			m_aFiguren.Insert(fruehe);
		}
		
		UebernimmSpieler();
		SCR_EditorManagerEntity editor = SCR_EditorManagerEntity.GetInstance();
		if (editor && !editor.IsOpened())
			editor.Open();
		
		if (!m_sSprache.IsEmpty())
			WidgetManager.SetLanguage(m_sSprache);
		
		vector von, bis;
		GetGame().GetWorld().GetBoundBox(von, bis);
		EV_Mess.Schreibe(string.Format("WELT von=%1 bis=%2 editor=%3", von, bis, editor && editor.IsOpened()));
		SchreibeTexte();
		EV_Mess.Schreibe("TEXT gemischt=" + EV_VorlageAttribut.GetTextGemischt());
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void SetzeAlle(float jetzt)
	{
		m_fBeginn = jetzt;
		m_iSchritt = 3;
		m_fNaechster = jetzt;
		EV_Mess.Schreibe(string.Format("GESETZT zeit=%1", jetzt));
		SCR_HintManagerComponent.ShowCustomHint(string.Format("Messung läuft, noch rund %1 min. Nichts anklicken, Fenster offen lassen.", Math.Ceil(GetDauerS() / 60)), "EV Messlauf 4", 30);
		Plane();
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Plane()
	{
		ScriptCallQueue spaeter = GetGame().GetCallqueue();
		
		// Skript
		StarteSkriptfaelle();
		spaeter.CallLater(PruefeFalschesPrefab, 1000);
		spaeter.CallLater(StarteLagen, 1000);
		spaeter.CallLater(SammleSlots, 25000);
		
		// Game Master
		Fenster(3, "MG2", "MG01");
		Fenster(7, "MG3", GetNamenGemischt());
		spaeter.CallLater(Halte, 10500, false, "MG3");
		Fenster(11, "MG1", GetNamenGemischt() + " SP");
		spaeter.CallLater(Halte, 76000, false, "MG1");
		Fenster(77, "MG4", GetNamenGemischt());
		spaeter.CallLater(Halte, 142000, false, "MG4");
		Fenster(143, "MG4danach", "MG01 MG02", 3, false);
		
		// Marker mit eigenem Fall: Der Spieler daneben weckt ihn nicht, der Aufruf schon
		spaeter.CallLater(StelleSpielerZu, 66000, false, "MV4_01", 2);
		spaeter.CallLater(Halte, 69000, false, "MV4daneben");
		spaeter.CallLater(WeckeMarker, 70000, false, "MV4");
		spaeter.CallLater(Halte, 72000, false, "MV4geweckt");
		
		// Auslöser: hinein, Verband, hinaus, noch einmal hinein und hinaus
		spaeter.CallLater(Halte, 73500, false, "MS5vorher");
		spaeter.CallLater(StelleSpielerAn, 74000, false, "MS5Ausloeser");
		spaeter.CallLater(Halte, 80000, false, "MS5gesetzt");
		spaeter.CallLater(Versorge, 81000, false, "MS5_01", VERBAND, "LForearm");
		spaeter.CallLater(Halte, 92000, false, "MS5verbunden");
		spaeter.CallLater(SpielerZurueck, 93000);
		spaeter.CallLater(StelleSpielerAn, 97000, false, "MS5Ausloeser");
		spaeter.CallLater(SpielerZurueck, 101000);
		spaeter.CallLater(Halte, 104000, false, "MS5danach");
		
		spaeter.CallLater(Halte, 105000, false, "MS4vorher");
		spaeter.CallLater(StelleSpielerAn, 106000, false, "MS4Ausloeser");
		spaeter.CallLater(Halte, 112000, false, "MS4danach");
		spaeter.CallLater(SpielerZurueck, 113000);
		
		// Der Spieler geht in eine Lage, in der alle denselben Fall haben
		spaeter.CallLater(StelleSpielerZu, 120000, false, "ML6_01", 1);
		spaeter.CallLater(Halte, 122000, false, "ML6");
		spaeter.CallLater(SpielerZurueck, 122500);
		
		spaeter.CallLater(Halte, 123000, false, "SK4vorher");
		spaeter.CallLater(WeckeLage, 123500, false, "SK3");
		spaeter.CallLater(Halte, 126000, false, "SK4danach");
		
		// Kontrolle: An diesem Auslöser hängt nur eine Aktion des Spiels. Kommt die Fehlerzeile beim Verlassen auch hier?
		spaeter.CallLater(StelleSpielerAn, 131000, false, "KAusloeser");
		spaeter.CallLater(SpielerZurueck, 136000);
		
		// Eine Figur aus einer Lage ist für den Game Master wie jede andere
		Fenster(127, "MG5", "MG5");
		spaeter.CallLater(Halte, 192000, false, "MG5vorlage");
		spaeter.CallLater(BehandleMg5, 193000, false, 1);
		spaeter.CallLater(Halte, 195000, false, "MG5geweckt");
		spaeter.CallLater(BehandleMg5, 196000, false, 2);
		spaeter.CallLater(Halte, 198000, false, "MG5pausiert");
		spaeter.CallLater(BehandleMg5, 199000, false, 3);
		spaeter.CallLater(Halte, 207000, false, "MG5geheilt");
		
		// Jede Figur, sobald auch die letzte eingerechnet ist, danach der Stillstand
		spaeter.CallLater(Halte, 65000, false, "ALLE");
		spaeter.CallLater(Halte, 118000, false, "ALLE2");
		for (float t = EINGERECHNET_S; t <= EINGERECHNET_S + m_fStillstandS; t += 30)
		{
			spaeter.CallLater(Halte, t * 1000, false, "ML4");
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected string GetNamenGemischt()
	{
		string namen;
		for (int i = 1; i <= NPC_GEMISCHT; i++)
		{
			namen += " MG" + i.ToString(2);
		}
		
		return namen;
	}
	
	//------------------------------------------------------------------------------------------------
	protected vector GetOrt(float x, float z)
	{
		vector ort = GetOrigin() + Vector(x, 0, z);
		ort[1] = GetWorld().GetSurfaceY(ort[0], ort[2]);
		return ort;
	}
	
	//------------------------------------------------------------------------------------------------
	//! SK1 und SK2, dazu T1_Bauch im normalen Tempo als Vergleich für MV5
	protected void StarteSkriptfaelle()
	{
		IEntity figur = EV_Verwundete.Spawne(string.Empty, GetOrt(10, -6), EV_Verwundung.AusVorlage("T3_Unterarm"));
		NimmAuf("SK1", figur);
		EV_Mess.Schreibe(string.Format("SPAWNE SK1 da=%1 verwundet=%2", figur != null, EV_Verwundete.IstVerwundeter(figur)));
		
		EV_Verwundung fall = EV_Verwundung.AusVorlage("T1_Bauch");
		fall.m_bPause = false;
		fall.m_fEinrechnenS = EV_Verwundung.EINRECHNEN_OHNE_PAUSE_S;
		NimmAuf("V", EV_Verwundete.Spawne(string.Empty, GetOrt(14, -6), fall));
		
		m_vFalschesPrefab = GetOrt(20, -25);
		IEntity falsch = EV_Verwundete.Spawne(FAHRZEUG, m_vFalschesPrefab, EV_Verwundung.AusVorlage("T3_Unterarm"));
		EV_Mess.Schreibe(string.Format("SPAWNE SK2 null=%1", falsch == null));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void PruefeFalschesPrefab()
	{
		GetWorld().QueryEntitiesBySphere(m_vFalschesPrefab, 5, ZaehleFahrzeug);
		EV_Mess.Schreibe(string.Format("SPAWNE SK2danach fahrzeuge=%1", m_iFahrzeuge));
	}
	
	//------------------------------------------------------------------------------------------------
	protected bool ZaehleFahrzeug(IEntity gefunden)
	{
		if (Vehicle.Cast(gefunden))
			m_iFahrzeuge++;
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! SK3 und ML6 zugleich: Zusammen entsteht eine Figur je Sekunde (SK5)
	protected void StarteLagen()
	{
		EV_Verteilung ohneTote = EV_Verteilung.Standard();
		ohneTote.m_iTote = 0;
		array<ResourceName> schuetzen = {FIGUR};
		m_mLagen.Set("SK3", EV_Verwundete.SpawneMassenlage(GetOrt(-35, 10), 10, 10, ohneTote, null, schuetzen));
		m_mLagen.Set("ML6", EV_Verwundete.SpawneMassenlage(GetOrt(-35, 40), 10, 10, NurOberschenkel()));
		EV_Mess.Schreibe(string.Format("LAGEN_BEGONNEN zeit=%1", GetZeit()));
	}
	
	//------------------------------------------------------------------------------------------------
	protected EV_Messfigur NimmAuf(string name, IEntity wer)
	{
		SCR_ChimeraCharacter charakter = SCR_ChimeraCharacter.Cast(wer);
		if (!charakter)
			return null;
		
		EV_Messfigur figur = new EV_Messfigur(name);
		figur.m_Figur = charakter;
		figur.m_vStartOrt = charakter.GetOrigin();
		figur.m_Verwaltung = SCR_CharacterDamageManagerComponent.Cast(charakter.GetDamageManager());
		figur.m_Steuerung = SCR_CharacterControllerComponent.Cast(charakter.GetCharacterController());
		figur.m_Werte = ACE_Medical_VitalsComponent.Cast(charakter.FindComponent(ACE_Medical_VitalsComponent));
		// Der Lauf erzeugt zu jedem Eintrag in m_aFiguren eine Figur, deshalb erst danach
		if (m_bAufgestellt)
			m_aFiguren.Insert(figur);
		else
			m_aFruehe.Insert(figur);
		
		vector ort = figur.m_vStartOrt;
		EV_Mess.Schreibe(string.Format("NEU %1 x=%2 y=%3 z=%4 boden=%5 zeit=%6 prefab=%7", name, ort[0], ort[1], ort[2], GetWorld().GetSurfaceY(ort[0], ort[2]), GetZeit(), FilePath.StripPath(charakter.GetPrefabData().GetPrefabName())));
		return figur;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Jede Figur einer Lage bekommt den Namen der Lage und ihre Nummer, sobald sie dasteht
	protected void BeobachteLagen()
	{
		array<string> marker = {"MV1", "MV2", "MV3", "MV4", "MV5", "ML1", "ML7"};
		foreach (string name : marker)
		{
			if (m_mLagen.Contains(name))
				continue;
			
			EV_Marker einer = EV_Marker.Cast(GetWorld().FindEntityByName(name));
			if (!einer || !einer.GetLage())
				continue;
			
			m_mLagen.Set(name, einer.GetLage());
			EV_Mess.Schreibe(string.Format("MARKER %1 zeit=%2 x=%3 z=%4", name, GetZeit(), einer.GetOrigin()[0], einer.GetOrigin()[2]));
		}
		
		foreach (string lagenname, EV_Massenlage lage : m_mLagen)
		{
			array<IEntity> figuren = {};
			lage.GetFiguren(figuren);
			for (int i = m_mGezaehlt.Get(lagenname); i < figuren.Count(); i++)
			{
				int nummer = i + 1;
				NimmAuf(lagenname + "_" + nummer.ToString(2), figuren[i]);
				m_mGezaehlt.Set(lagenname, nummer);
			}
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! Was die Slots des Scenario Framework erzeugt haben
	protected void SammleSlots()
	{
		array<string> slots = {"MS1", "MS2", "MS3", "MS5", "MS6", "MS7"};
		foreach (string name : slots)
		{
			IEntity slot = GetWorld().FindEntityByName(name);
			SCR_ScenarioFrameworkLayerBase ebene;
			if (slot)
				ebene = SCR_ScenarioFrameworkLayerBase.Cast(slot.FindComponent(SCR_ScenarioFrameworkLayerBase));
			
			if (!ebene || !ebene.GetSpawnedEntity())
			{
				EV_Mess.Schreibe("FEHLER Slot leer: " + name, LogLevel.ERROR);
				continue;
			}
			
			AIGroup gruppe = AIGroup.Cast(ebene.GetSpawnedEntity());
			if (!gruppe)
			{
				NimmAuf(name + "_01", ebene.GetSpawnedEntity());
				continue;
			}
			
			array<AIAgent> mitglieder = {};
			gruppe.GetAgents(mitglieder);
			foreach (int i, AIAgent mitglied : mitglieder)
			{
				int nummer = i + 1;
				NimmAuf(name + "_" + nummer.ToString(2), mitglied.GetControlledEntity());
			}
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void StelleSpielerZu(string name, float abstandM)
	{
		EV_Messfigur figur = FindeFigur(name);
		if (figur && figur.m_Figur)
			BringeSpieler(figur.m_Figur.GetOrigin() + Vector(abstandM, 0, 0));
		else
			EV_Mess.Schreibe("FEHLER Figur fehlt: " + name, LogLevel.ERROR);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void StelleSpielerAn(string name)
	{
		IEntity ziel = GetWorld().FindEntityByName(name);
		if (ziel)
			BringeSpieler(ziel.GetOrigin());
		else
			EV_Mess.Schreibe("FEHLER Ort fehlt: " + name, LogLevel.ERROR);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SpielerZurueck()
	{
		BringeSpieler(m_Spieler.m_vStartOrt);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void WeckeMarker(string name)
	{
		EV_Marker marker = EV_Marker.Cast(GetWorld().FindEntityByName(name));
		if (marker)
			marker.Wecke();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void WeckeLage(string name)
	{
		EV_Massenlage lage = m_mLagen.Get(name);
		if (lage)
			lage.Wecke();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Die Figur aus ML6, die am weitesten vom Spieler weg lag und deshalb noch wartet
	protected EV_Messfigur GetFigurMg5()
	{
		EV_Messfigur mitte = FindeFigur("ML6_01");
		if (!mitte)
			return null;
		
		EV_Messfigur fernste;
		float weiteste = -1;
		foreach (EV_Messfigur figur : m_aFiguren)
		{
			if (!figur.m_sName.StartsWith("ML6_"))
				continue;
			
			float abstand = vector.DistanceSqXZ(figur.m_vStartOrt, mitte.m_vStartOrt);
			if (abstand <= weiteste)
				continue;
			
			weiteste = abstand;
			fernste = figur;
		}
		
		return fernste;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BehandleMg5(int schritt)
	{
		EV_Messfigur figur = GetFigurMg5();
		if (!figur || !figur.m_Figur)
			return;
		
		switch (schritt)
		{
			case 1: EV_Verwundete.Wecke(figur.m_Figur); break;
			case 2: EV_Verwundete.Pausiere(figur.m_Figur, 5); break;
			case 3: figur.m_Verwaltung.FullHeal(); break;
		}
	}
	
	//------------------------------------------------------------------------------------------------
	override protected SCR_EditableEntityComponent GetEintrag(string name)
	{
		if (name == "MG5" && GetFigurMg5())
			return SCR_EditableEntityComponent.GetEditableEntity(GetFigurMg5().m_Figur);
		
		return super.GetEintrag(name);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void OeffneFenster(string name, string namen)
	{
		// Die Werte schreibt hier Halte, der Name MG5 steht für wechselnde Figuren
		array<string> figuren = {};
		namen.Split(" ", figuren, true);
		array<Managed> eintraege = {};
		foreach (string figur : figuren)
		{
			SCR_EditableEntityComponent eintrag = GetEintrag(figur);
			if (eintrag)
				eintraege.Insert(eintrag);
		}
		
		EV_Mess.Schreibe(string.Format("FENSTER_AUF %1 eintraege=%2 von=%3", name, eintraege.Count(), figuren.Count()));
		if (GetFenster() && !eintraege.IsEmpty())
			GetFenster().StartEditing(eintraege);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void StelleFelder(string name)
	{
		super.StelleFelder(name);
		
		SCR_AttributesManagerEditorComponent fenster = GetFenster();
		if (!fenster || !fenster.GetAttributeRef(EV_VorlageAttribut))
			return;
		
		array<EV_Vorlage> vorlagen = {};
		EV_VorlagenListe.GetInstance().GetVorlagen(vorlagen);
		int gemischt = vorlagen.Count() + 1;
		
		array<ref SCR_BaseEditorAttributeEntry> eintraege = {};
		fenster.GetAttributeRef(EV_VorlageAttribut).GetEntries(eintraege);
		EV_Mess.Schreibe(string.Format("EINTRAEGE %1 anzahl=%2 vorlagen=%3", name, eintraege.Count(), vorlagen.Count()));
		SchreibeGrau(name + "_offen", fenster);
		
		switch (name)
		{
			case "MG1":
			{
				Waehle(fenster, EV_VorlageAttribut, gemischt);
				Waehle(fenster, EV_AbstandAttribut, 8);
				SchreibeGrau("MG1_gemischt", fenster);
				EV_Mess.Schreibe("TEXT hinweis=" + EV_KategorieHinweis.GetTextGemischt());
				break;
			}
			
			case "MG3":
			{
				Waehle(fenster, EV_VorlageAttribut, gemischt);
				SchreibeGrau("MG3_gemischt", fenster);
				Waehle(fenster, EV_VorlageAttribut, 0);
				SchreibeGrau("MG3_keine", fenster);
				break;
			}
			
			case "MG4":
			{
				Waehle(fenster, EV_VorlageAttribut, gemischt);
				Waehle(fenster, EV_VorlageAttribut, GetNummer("T2_BeinArm"));
				SchreibeGrau("MG4_vorlage", fenster);
				break;
			}
			
			// Abgebrochen, während die Felder grau sind: Das nächste Fenster muss sie wieder freigeben
			case "MG4danach":
			{
				Waehle(fenster, EV_VorlageAttribut, gemischt);
				SchreibeGrau("MG4danach_gemischt", fenster);
				break;
			}
			
			case "MG5":
			{
				Waehle(fenster, EV_VorlageAttribut, GetNummer("T3_Hand"));
				break;
			}
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchreibeGrau(string anlass, notnull SCR_AttributesManagerEditorComponent fenster)
	{
		int waehlbar = 0;
		int grau = 0;
		int falsch = 0;
		string falsche;
		array<SCR_BaseEditorAttribute> felder = {};
		fenster.GetActiveAttributesOfType(EV_BasisAttribut, felder, true);
		foreach (SCR_BaseEditorAttribute eintrag : felder)
		{
			if (eintrag.IsEnabled())
				waehlbar++;
			else
				grau++;
			
			if (eintrag.IsEnabled())
				continue;
			
			falsche += eintrag.Type().ToString() + ",";
			if (!EV_BasisAttribut.Cast(eintrag).EV_GehoertZumFall())
				falsch++;
		}
		
		bool blut = false;
		if (fenster.GetAttributeRef(SCR_BloodEditorAttribute))
			blut = fenster.GetAttributeRef(SCR_BloodEditorAttribute).IsEnabled();
		
		EV_Mess.Schreibe(string.Format("GRAU %1 waehlbar=%2 grau=%3 unabhaengigGrau=%4 blut=%5 felder=%6", anlass, waehlbar, grau, falsch, blut, falsche));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Hält die Figuren fest, um die es gerade geht: Werte, Haltung, Ort, KI, Gruppe
	protected void Halte(string anlass)
	{
		string anfang = anlass.Substring(0, 3);
		if (anlass == "ML4")
			anfang = "ML1";
		else if (anlass.StartsWith("MS4"))
			anfang = "ML7";
		else if (anlass.StartsWith("SK4"))
			anfang = "SK3";
		else if (anlass.StartsWith("MG"))
			anfang = "MG";
		else if (anlass.StartsWith("ALLE"))
			anfang = string.Empty;
		
		array<string> namen = {};
		foreach (EV_Messfigur figur : m_aFiguren)
		{
			if (!figur.m_Figur || !figur.m_Verwaltung)
				continue;
			
			bool dabei = anfang.IsEmpty() || figur.m_sName.StartsWith(anfang) || (anlass == "MG1" && figur == m_Spieler);
			if (anlass.StartsWith("MG5"))
				dabei = figur == GetFigurMg5();
			
			if (!dabei)
				continue;
			
			namen.Insert(figur.m_sName);
			SchreibeHaltung(anlass, figur);
		}
		
		SchreibeWerte(anlass, namen, "STAND");
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchreibeHaltung(string anlass, notnull EV_Messfigur figur)
	{
		string gruppe = "keine";
		int mitglieder = 0;
		bool kiAn = false;
		AIControlComponent ki = AIControlComponent.Cast(figur.m_Figur.FindComponent(AIControlComponent));
		if (ki)
			kiAn = ki.IsAIActivated();
		
		if (ki && ki.GetControlAIAgent())
		{
			SCR_AIGroup seine = SCR_AIGroup.Cast(ki.GetControlAIAgent().GetParentGroup());
			if (seine)
			{
				gruppe = string.Format("%1", seine.GetID());
				mitglieder = seine.GetAgentsCount();
			}
		}
		
		vector ort = figur.m_Figur.GetOrigin();
		string zeile = string.Format("HALTUNG %1 figur=%2 haltung=%3 leben=%4 ki=%5 gruppe=%6 mitglieder=%7", anlass, figur.m_sName, figur.m_Steuerung.GetStance(), figur.m_Steuerung.GetLifeState(), kiAn, gruppe, mitglieder);
		zeile += string.Format(" x=%1 y=%2 z=%3 boden=%4 weg=%5", ort[0], ort[1], ort[2], GetWorld().GetSurfaceY(ort[0], ort[2]), vector.DistanceXZ(ort, figur.m_vStartOrt).ToString(-1, 2));
		
		FactionAffiliationComponent zugehoerigkeit = FactionAffiliationComponent.Cast(figur.m_Figur.FindComponent(FactionAffiliationComponent));
		if (zugehoerigkeit)
			zeile += " fraktion=" + zugehoerigkeit.GetAffiliatedFactionKey();
		
		EV_Mess.Schreibe(zeile);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void EOnFrame(IEntity owner, float timeSlice)
	{
		super.EOnFrame(owner, timeSlice);
		if (m_iSchritt == 4 || !GetGame().InPlayMode() || !Replication.IsServer())
			return;
		
		// timeSlice endet bei 0,1 s, längere Bilder zeigt nur die Uhr
		int jetztMs = System.GetTickCount();
		if (m_iLetztesBildMs > 0)
			m_fBildMaxS = Math.Max(m_fBildMaxS, (jetztMs - m_iLetztesBildMs) / 1000);
		
		m_iLetztesBildMs = jetztMs;
		m_iBilder++;
		BeobachteLagen();
		
		// Ab Ende des Aufbaus reicht ML8
		float jetzt = GetZeit();
		if (jetzt - m_fBilderAb < 1)
			return;
		
		if (jetzt < 90)
			EV_Mess.Schreibe(string.Format("BILDER zeit=%1 anzahl=%2 laengstesMs=%3 figuren=%4", jetzt, m_iBilder, Math.Round(m_fBildMaxS * 1000), m_aFiguren.Count()));
		
		m_fBilderAb = jetzt;
		m_iBilder = 0;
		m_fBildMaxS = 0;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Messe(float jetzt)
	{
		m_fNaechster = m_fNaechster + 1;
		foreach (string name : m_aZeitreihe)
		{
			EV_Messfigur figur = FindeFigur(name);
			if (figur && figur.m_Figur && !figur.m_bTot)
				Schreibe(figur, jetzt);
		}
		
		if (jetzt - m_fBeginn < GetDauerS())
			return;
		
		m_iSchritt = 4;
		EV_Verwundete.GetOnGeweckt().Remove(MeldeGeweckt);
		EV_Verwundete.GetOnGestorben().Remove(MeldeGestorben);
		EV_Mess.Schreibe(string.Format("ENDE zeit=%1", jetzt));
		SCR_HintManagerComponent.ShowCustomHint("Fertig. Du kannst mit Esc beenden.", "EV Messlauf 4", 600);
	}
}
