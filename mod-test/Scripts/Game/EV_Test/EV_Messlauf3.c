[EntityEditorProps(category: "EV/Test", description: "Messlauf Schritt 3: bedient Eigenschaften bearbeiten und den Überblick von selbst")]
class EV_Messlauf3Class : EV_Messlauf2Class
{
}

//------------------------------------------------------------------------------------------------
//! schritte/3_oberflaeche/plan.md, Abschnitt 6 und 7. Die Zeiten im Plan hier zählen ab dem Erzeugen der letzten Figur, gesetzt wird 3 s später.
//! Jedes Fenster läuft gleich ab: öffnen, eine Sekunde später Felder stellen, noch eine später bestätigen oder abbrechen
class EV_Messlauf3 : EV_Messlauf2
{
	protected static const ResourceName FAHRZEUG = "{F649585ABB3706C4}Prefabs/Vehicles/Wheeled/M151A2/M151A2.et";
	protected static const ResourceName TUBUS = "{498EBFCE4936F47B}Prefabs/Items/Medicine/KingLT/ACE_Medical_KingLT.et";
	protected static const ResourceName MASKE = "{FDFA3EAC0D60C65F}Prefabs/Items/Medicine/OxygenMask/ACE_Medical_OxygenMask.et";
	protected static const ResourceName RIECHSALZ = "{58CF3AB87C441295}Prefabs/Items/Medicine/AmmoniumCarbonatePackage/ACE_Medical_AmmoniumCarbonatePackage.et";
	protected static const ResourceName EPINEPHRIN = "{5B2FD067D70C1E8F}Prefabs/Items/Medicine/EpinephrineInjection/ACE_Medical_EpinephrineInjection.et";
	protected static const ResourceName PHENYLEPHRIN = "{9BBA766CD869002C}Prefabs/Items/Medicine/PhenylephrineInjection/ACE_Medical_PhenylephrineInjection.et";
	
	[Attribute("0", UIWidgets.CheckBox, "An: Messlauf, Fenster und Überblick gehen von selbst auf. Aus: Figuren zum Ausprobieren von Hand")]
	protected bool m_bVonSelbst;
	
	[Attribute("", UIWidgets.EditBox, "Sprache der Texte, zum Beispiel de_de. Leer: Englisch wie in der Workbench üblich")]
	protected string m_sSprache;
	
	protected IEntity m_Fahrzeug;
	protected SCR_AIGroup m_Gruppe;
	protected bool m_bProbeGemeldet = false;
	
	//------------------------------------------------------------------------------------------------
	//! Danach bleibt Zeit, die Maus über die Figuren zu halten
	override protected float GetDauerS()
	{
		return 1800;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected float GetWartezeitS()
	{
		return GetMessungS();
	}
	
	//------------------------------------------------------------------------------------------------
	//! So lange bedient der Lauf sich selbst
	protected float GetMessungS()
	{
		return 305;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected float GetTaktS()
	{
		return 1;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void BaueListe()
	{
		if (!m_bVonSelbst)
		{
			BaueVonHand();
			return;
		}
		
		EV_Verwundete.GetOnGeweckt().Insert(BeiGeweckt);
		EV_Verwundete.GetOnGestorben().Insert(BeiGestorben);
		
		array<string> gesunde = {"K1", "K2", "F1", "F3", "F5", "F18a", "F18b", "F18c", "F19", "M2a", "M2b", "M2c", "F7"};
		foreach (string name : gesunde)
		{
			Gesund(name).m_bZusatz = true;
		}
		
		// Ohne Fenster, zum Vergleich mit F1
		EV_Messfigur figur = MitFall("K3", Vorlage("T1_Oberschenkel"));
		figur.Dann(30, EV_EBefehl.WECKEN);
		
		figur = MitFall("U3", Vorlage("T1_Oberschenkel"));
		figur.m_bZusatz = true;
		figur.SetzePlatz(-20, 20);
		
		// Alles verschieden. Wer das Fenster nur ansieht und schließt, darf nichts ändern
		EV_Verwundung fall = Vorlage("T1_Oberschenkel");
		fall.m_fWeckRadiusM = 3;
		fall.m_fZeitfaktor = 0.1;
		MitFall("M1a", fall).SetzePlatz(20, 30);
		fall = Vorlage("T2_Pneumothorax");
		fall.m_fWeckRadiusM = 6;
		fall.m_fPneumothorax = 0.333;
		fall.m_bSpannungspneumothorax = true;
		fall.m_fSchmerz = 0.37;
		fall.m_fZeitfaktor = 0.2;
		MitFall("M1b", fall).SetzePlatz(25, 30);
		fall = Vorlage("T3_Hand");
		MitFall("M1c", fall).SetzePlatz(30, 30);
		MitFall("F7b", Vorlage("T1_Oberschenkel")).SetzePlatz(-30, 30);
		
		figur = Gesund("P1");
		figur.m_bZusatz = true;
		figur.SetzePlatz(-40, 0);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Acht je Reihe, in der Ansicht des Game Masters von links nach rechts
	protected void BaueVonHand()
	{
		Gesund("Gesund");
		NeuVonHand("Wartet", EV_Verwundung.AusVorlage("T1_Oberschenkel"));
		NeuVonHand("Brust", EV_Verwundung.AusVorlage("T2_Pneumothorax"));
		
		EV_Verwundung fall = new EV_Verwundung();
		array<float> stufen = {EV_Verwundung.WUNDE_LEICHT, EV_Verwundung.WUNDE_MITTEL, EV_Verwundung.WUNDE_SCHWER};
		foreach (int i, string zone : EV_Fensterwerte.ZONEN)
		{
			int stufe = i % 3;
			fall.SetzeWunde(zone, stufen[stufe]);
		}
		
		fall.m_bPause = true;
		NeuVonHand("Ueberall", fall);
		
		fall = EV_Verwundung.AusVorlage("T1_BauchArm");
		fall.m_bPause = false;
		fall.m_fZeitfaktor = 0.1;
		NeuVonHand("Langsam", fall);
		
		NeuVonHand("Mehrfach", EV_Verwundung.AusVorlage("T4_Mehrfach"));
		NeuVonHand("Tot", EV_Verwundung.AusVorlage("Tot"));
		
		NeuVonHand("Schmerz", Kurz(NurSchmerz()));
		
		// Zweite Reihe: einer wird von selbst versorgt, einer stirbt ohne Hilfe
		NeuVonHand("Versorgt", DreiWunden());
		NeuVonHand("Stirbt", Kurz(Vorlage("T1_Oberschenkel", false)));
		
		// Zum Beispiel für die Mehrfachauswahl. Der erste bekommt Morphin, K2 kommt in eine Gruppe
		Gesund("Gesund2");
		Gesund("Gesund3");
		Gesund("K2");
		
		NeuVonHand("Liste", Kurz(KleineWunde()));
		NimmHelfer();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void NimmHelfer()
	{
		m_Helfer = Neu("Helfer");
		m_Helfer.m_sPrefab = SANITAETER;
		m_Helfer.SetzePlatz(-10, -20);
	}
	
	//------------------------------------------------------------------------------------------------
	protected EV_Verwundung NurSchmerz()
	{
		EV_Verwundung fall = new EV_Verwundung();
		fall.m_fSchmerz = 0.4;
		return fall;
	}
	
	//------------------------------------------------------------------------------------------------
	protected EV_Verwundung DreiWunden()
	{
		EV_Verwundung fall = new EV_Verwundung();
		fall.SetzeWunde("LThigh", EV_Verwundung.WUNDE_SCHWER);
		fall.SetzeWunde("RForearm", EV_Verwundung.WUNDE_MITTEL);
		fall.SetzeWunde("LForearm", EV_Verwundung.WUNDE_MITTEL);
		fall.m_bBewusstlos = true;
		return fall;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nur eine kleine Wunde, damit er alle 20 Behandlungen erlebt
	protected EV_Verwundung KleineWunde()
	{
		EV_Verwundung fall = new EV_Verwundung();
		fall.SetzeWunde("LForearm", EV_Verwundung.WUNDE_LEICHT);
		return fall;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Das kürzeste Einrechnen
	protected EV_Verwundung Kurz(notnull EV_Verwundung fall)
	{
		fall.m_fEinrechnenS = 5;
		return fall;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Tourniquet und Kochsalz am selben Arm, damit beides übereinander zu sehen ist
	protected void PlaneVersorgung()
	{
		VersorgeNach("Versorgt", 20, TOURNIQUET, "LThigh");
		VersorgeNach("Versorgt", 30, TOURNIQUET, "RForearm");
		VersorgeNach("Versorgt", 40, VERBAND, "LForearm");
		VersorgeNach("Versorgt", 50, KOCHSALZ, "RForearm");
		VersorgeNach("Versorgt", 60, TUBUS, "Head");
		VersorgeNach("Versorgt", 65, MASKE, "Head");
		VersorgeNach("Versorgt", 75, MORPHIN, "LThigh");
		VersorgeNach("Versorgt", 80, EPINEPHRIN, "LThigh");
		VersorgeNach("Versorgt", 85, RIECHSALZ, "Head");
		
		GetGame().GetCallqueue().CallLater(Druecke, 55000, false, "Versorgt", true);
		GetGame().GetCallqueue().CallLater(Druecke, 72000, false, "Versorgt", false);
		
		// Kurz vor dem Tod, ACE verwirft es bei instabilen Werten
		VersorgeNach("Stirbt", 70, RIECHSALZ, "Head");
		
		VersorgeNach("Gesund2", 15, MORPHIN, "LThigh");
		VersorgeNach("Schmerz", 20, EPINEPHRIN, "LThigh");
		PlaneListe();
		
		for (int nachS = 20; nachS <= 200; nachS += 10)
		{
			GetGame().GetCallqueue().CallLater(SchreibeListen, nachS * 1000, false, nachS);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Druecke(string name, bool an)
	{
		EV_Messfigur figur = FindeFigur(name);
		if (figur && figur.m_Werte)
			figur.m_Werte.SetIsCPRPerformed(an);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Was am Server in den Listen steht
	protected void SchreibeListen(int nachS)
	{
		array<string> namen = {"Versorgt", "Stirbt", "Liste", "Gesund2", "Schmerz"};
		foreach (string name : namen)
		{
			EV_Messfigur figur = FindeFigur(name);
			if (figur && figur.m_Figur && figur.m_Verwaltung)
				EV_Mess.Schreibe(string.Format("LISTE bei=%1 %2 %3", nachS, name, ListeAlsText(EV_Lage.Lies(figur.m_Verwaltung))));
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! 20 Behandlungen, vier mehr als der Überblick zeigt. Wegfallen müssen beide Riechsalz und die Verbände an Brust und Kopf
	protected void PlaneListe()
	{
		array<ResourceName> gegenstaende = {RIECHSALZ, TOURNIQUET, VERBAND, EPINEPHRIN, VERBAND, TOURNIQUET, VERBAND, PHENYLEPHRIN, VERBAND, RIECHSALZ, VERBAND, TOURNIQUET, MORPHIN, VERBAND, TOURNIQUET, VERBAND, VERBAND, VERBAND, VERBAND, VERBAND};
		array<string> zonen = {"Head", "LThigh", "Chest", "RThigh", "Head", "RThigh", "LForearm", "RThigh", "RForearm", "Head", "Abdomen", "LForearm", "RThigh", "Hips", "RForearm", "LThigh", "RThigh", "LCalf", "RCalf", "Abdomen"};
		foreach (int i, ResourceName gegenstand : gegenstaende)
		{
			VersorgeNach("Liste", 20 + i * 4, gegenstand, zonen[i]);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void VersorgeNach(string name, float nachS, ResourceName gegenstand, string zone)
	{
		GetGame().GetCallqueue().CallLater(Versorge, nachS * 1000, false, name, gegenstand, zone);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Versorge(string name, ResourceName gegenstand, string zone)
	{
		EV_Messfigur figur = FindeFigur(name);
		if (figur && figur.m_Figur)
			Benutze(figur, gegenstand, zone);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void NeuVonHand(string name, EV_Verwundung fall)
	{
		if (fall)
			Neu(name, fall);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Danach greift der Lauf nicht mehr ein, die Mod schaltet die KI selbst
	override protected void SetzeAlle(float jetzt)
	{
		if (m_bVonSelbst)
		{
			super.SetzeAlle(jetzt);
			return;
		}
		
		foreach (EV_Messfigur figur : m_aFiguren)
		{
			if (figur.m_Fall && !EV_Verwundete.Setze(figur.m_Figur, figur.m_Fall))
				EV_Mess.Schreibe("FEHLER Setze abgelehnt: " + figur.m_sName, LogLevel.ERROR);
		}
		
		m_iSchritt = 4;
		PlaneVersorgung();
		EV_Mess.Schreibe(string.Format("VON_HAND figuren=%1 zeit=%2", m_aFiguren.Count(), jetzt));
		SCR_HintManagerComponent.ShowCustomHint("Nichts bedient sich von selbst. Vordere Reihe von links: gesund, wartet (SK I), Pneumothorax, überall verletzt, verlangsamt, mehrfach (SK IV), tot, Schmerz mit Epinephrin. Dahinter: wird in den ersten 85 s versorgt, stirbt nach rund 90 s, gesund mit Morphin, zwei Gesunde, 20 Behandlungen in 100 s.", "EV Testwelt", 60);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void NachErzeugen()
	{
		super.NachErzeugen();
		
		EntitySpawnParams angaben = new EntitySpawnParams();
		angaben.TransformMode = ETransformMode.WORLD;
		Math3D.MatrixIdentity4(angaben.Transform);
		angaben.Transform[3] = GetOrigin() + Vector(-10, 0, -15);
		m_Fahrzeug = GetGame().SpawnEntityPrefab(Resource.Load(FAHRZEUG), GetGame().GetWorld(), angaben);
		
		EV_Messfigur mitglied = FindeFigur("K2");
		angaben.Transform[3] = mitglied.m_Figur.GetOrigin();
		m_Gruppe = SCR_AIGroup.Cast(GetGame().SpawnEntityPrefab(Resource.Load(GRUPPE), GetGame().GetWorld(), angaben));
		if (m_Gruppe)
		{
			m_Gruppe.InitFactionKey("US");
			m_Gruppe.AddAIEntityToGroup(mitglied.m_Figur);
		}
		
		SCR_PlayerController steuerung = SCR_PlayerController.Cast(GetGame().GetPlayerController());
		if (steuerung)
			m_iSpielerNummer = steuerung.GetPlayerId();
		
		SCR_EditorManagerEntity editor = SCR_EditorManagerEntity.GetInstance();
		if (editor && !editor.IsOpened())
			editor.Open();
		
		EV_Mess.Schreibe(string.Format("EDITOR da=%1 offen=%2 eingeschraenkt=%3 spieler=%4", editor != null, editor && editor.IsOpened(), editor && editor.IsLimited(), m_iSpielerNummer));
		if (!m_sSprache.IsEmpty())
			WidgetManager.SetLanguage(m_sSprache);
		
		SchreibeTexte();
		if (!m_bVonSelbst)
			return;
		
		// F3, F18 und M2 haben vorher schon andere Wunden
		Verwunde("F3", "LArm", 0.6);
		Verwunde("F18b", "Chest", 0.8);
		Verwunde("F18c", "RForearm", 0.6);
		Verwunde("M2b", "LArm", 0.8);
		Verwunde("M2c", "Chest", 0.6);
		
		SchreibeBlutschwellen();
		Plane();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Plane()
	{
		PlaneProbe1();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Übersetzung und Farbpunkte der Liste. Ein Text, der mit #EV beginnt, fehlt in der Sprachtabelle
	protected void SchreibeTexte()
	{
		string sprache;
		WidgetManager.GetLanguage(sprache);
		EV_Mess.Schreibe("TEXTSPRACHE " + sprache);
		EV_Mess.Schreibe("TEXT keine=" + WidgetManager.Translate("#EV-Vorlage_Keine"));
		
		array<EV_Vorlage> vorlagen = {};
		EV_VorlagenListe.GetInstance().GetVorlagen(vorlagen);
		foreach (int i, EV_Vorlage vorlage : vorlagen)
		{
			EV_Mess.Schreibe(string.Format("TEXT %1 %2 %3", i + 1, vorlage.m_sKennung, EV_VorlageAttribut.GetText(vorlage)));
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! Der Blutregler des Spiels und unser Hinweis zählen ab DESTROYED
	protected void SchreibeBlutschwellen()
	{
		HitZone blut = FindeFigur("K1").m_Verwaltung.GetBloodHitZone();
		EV_Mess.Schreibe(string.Format("BLUTSCHWELLEN tot=%1 bewusstlos=%2 stark=%3", blut.GetDamageStateThreshold(ECharacterBloodState.DESTROYED), blut.GetDamageStateThreshold(ECharacterBloodState.UNCONSCIOUS), blut.GetDamageStateThreshold(ECharacterBloodState.STRONG)));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Verwunde(string name, string zone, float zustand)
	{
		VerwundeOhneMod(FindeFigur(name), zone, zustand);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void PlaneProbe1()
	{
		ScriptCallQueue spaeter = GetGame().GetCallqueue();
		
		// Gesetzt wird 3 s nach dem Erzeugen, davor soll kein Fenster aufgehen
		Fenster(8, "K1", "K1");
		Fenster(12, "K2", "K2");
		Fenster(16, "K2Fahrzeug", "");
		Fenster(20, "K2Gruppe", "");
		Fenster(24, "K2Szenario", "");
		Fenster(28, "F1", "F1");
		Fenster(32, "F3", "F3");
		Fenster(36, "F5", "F5");
		Fenster(40, "F18", "F18a F18b F18c", 6);
		Fenster(50, "F19Hals", "F19", 3, false);
		Fenster(54, "F19Oberschenkel", "F19", 3, false);
		Fenster(58, "F19Huefte", "F19", 3, false);
		Fenster(62, "F19Langsam", "F19", 3, false);
		Fenster(66, "F19Alle", "F19", 3, false);
		
		Fenster(72, "M1", "M1a M1b M1c", 6);
		
		// Ein Haken muss den Wechsel in einen anderen Reiter überstehen, und nur dieses eine Feld wird gesetzt
		Fenster(80, "M2", "M2a M2b M2c", 6);
		
		// Vorlage gewählt, dann der Knopf zum Zurücksetzen
		Fenster(88, "M3", "F19");
		
		// Krumme Werte, alle Reiter nur angesehen
		Fenster(93, "M4", "M1b", 6);
		
		// Zeigt, ab wo der Blutregler zählt
		Fenster(100, "F7", "F7");
		
		// U3 ist ab rund 63 s fertig eingerechnet. Der Game Master hat hier noch keine eigene Figur
		spaeter.CallLater(Uebernimm, 106000, false, "U3");
		spaeter.CallLater(GibFrei, 126000, false, "U3");
		
		// F1 ist bei rund 91 s eingerechnet, der Verlauf beginnt mit dem Wecken
		Zeige(130, "F1");
		Zeige(134, "F5");
		Zeige(138, "K1");
		Zeige(142, "Fahrzeug");
		Fenster(146, "F1Wecken", "F1");
		
		spaeter.CallLater(MachZumSpieler, 150000, false, "P1");
		Fenster(152, "P1", "");
		
		// Nur das Blut geändert: Die Pause bleibt
		Fenster(158, "F7b", "F7b");
		
		// Verschiedene Figuren, Vorlage gewählt und wieder "keine": Haken und Werte wie vorher
		Fenster(166, "M3b", "M1a M1b M1c", 6);
		
		Zeige(184, "F1");
		Zeige(192, "F18a");
		Zeige(200, "P1");
		
		// F1 ist seit rund 15 s tot
		Zeige(250, "F1");
		
		spaeter.CallLater(SchreibeAlle, 104500);
		spaeter.CallLater(SchreibeAlle, 140000);
		spaeter.CallLater(SchreibeAlle, 164000);
		spaeter.CallLater(SchreibeAlle, 300000);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] figuren mit Leerzeichen getrennt, leer: kein NPC, siehe GetGegenstand
	//! \param[in] offenS so lange bleibt das Fenster offen
	protected void Fenster(float nachS, string name, string figuren, float offenS = 3, bool bestaetigen = true)
	{
		ScriptCallQueue spaeter = GetGame().GetCallqueue();
		spaeter.CallLater(OeffneFenster, nachS * 1000, false, name, figuren);
		spaeter.CallLater(StelleFelder, nachS * 1000 + 1000, false, name);
		spaeter.CallLater(SchliesseFenster, (nachS + offenS) * 1000, false, name, bestaetigen);
	}
	
	//------------------------------------------------------------------------------------------------
	protected SCR_AttributesManagerEditorComponent GetFenster()
	{
		return SCR_AttributesManagerEditorComponent.Cast(SCR_AttributesManagerEditorComponent.GetInstance(SCR_AttributesManagerEditorComponent, true));
	}
	
	//------------------------------------------------------------------------------------------------
	protected SCR_EditableEntityComponent GetEintrag(string name)
	{
		if (name == "Fahrzeug")
			return SCR_EditableEntityComponent.GetEditableEntity(m_Fahrzeug);
		
		EV_Messfigur figur = FindeFigur(name);
		if (!figur)
			return null;
		
		return SCR_EditableEntityComponent.GetEditableEntity(figur.m_Figur);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Was kein NPC ist
	protected Managed GetGegenstand(string name)
	{
		switch (name)
		{
			case "K2Fahrzeug":
				return SCR_EditableEntityComponent.GetEditableEntity(m_Fahrzeug);
			
			case "K2Gruppe":
				return SCR_EditableEntityComponent.GetEditableEntity(m_Gruppe);
			
			case "K2Szenario":
				return GetGame().GetGameMode();
			
			case "P1":
				return GetStellvertreter();
		}
		
		return null;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Der Eintrag in der Spielerliste
	protected SCR_EditablePlayerDelegateComponent GetStellvertreter()
	{
		SCR_PlayerDelegateEditorComponent spieler = SCR_PlayerDelegateEditorComponent.Cast(SCR_PlayerDelegateEditorComponent.GetInstance(SCR_PlayerDelegateEditorComponent));
		if (!spieler)
			return null;
		
		return SCR_EditablePlayerDelegateComponent.Cast(spieler.GetDelegate(m_iSpielerNummer));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void OeffneFenster(string name, string namen)
	{
		array<string> figuren = {};
		namen.Split(" ", figuren, true);
		
		SCR_AttributesManagerEditorComponent fenster = GetFenster();
		if (!fenster)
		{
			EV_Mess.Schreibe("FEHLER kein Fenster: " + name, LogLevel.ERROR);
			return;
		}
		
		array<Managed> eintraege = {};
		if (GetGegenstand(name))
			eintraege.Insert(GetGegenstand(name));
		
		foreach (string figur : figuren)
		{
			if (GetEintrag(figur))
				eintraege.Insert(GetEintrag(figur));
		}
		
		if (eintraege.IsEmpty())
		{
			EV_Mess.Schreibe("FEHLER nichts zu bearbeiten: " + name, LogLevel.ERROR);
			return;
		}
		
		SchreibeWerte(name, figuren, "VORHER");
		EV_Mess.Schreibe(string.Format("FENSTER_AUF %1 eintraege=%2 zeit=%3", name, eintraege.Count(), GetZeit()));
		fenster.StartEditing(eintraege);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void StelleFelder(string name)
	{
		SCR_AttributesManagerEditorComponent fenster = GetFenster();
		array<SCR_BaseEditorAttribute> felder = {};
		if (!fenster || fenster.GetEditedAttributes(felder) == 0)
		{
			EV_Mess.Schreibe("FEHLER Fenster ohne Felder: " + name, LogLevel.ERROR);
			return;
		}
		
		SchreibeFelder(name, felder);
		
		switch (name)
		{
			case "F1":
			case "P1":
			{
				Waehle(fenster, EV_VorlageAttribut, GetNummer("T1_Oberschenkel"));
				break;
			}
			
			case "F3":
			{
				Waehle(fenster, EV_VorlageAttribut, GetNummer("T1_Oberschenkel"));
				Waehle(fenster, SCR_BloodEditorAttribute, 100);
				break;
			}
			
			case "F5":
			{
				array<SCR_BaseEditorAttribute> wunden = {};
				fenster.GetActiveAttributesOfType(EV_WundenAttribut, wunden);
				foreach (int i, SCR_BaseEditorAttribute wunde : wunden)
				{
					int rest = i % 3;
					Stelle(fenster, wunde, rest + 1);
				}
				
				Waehle(fenster, EV_PauseAttribut, EV_EPausenwahl.TREATMENT);
				break;
			}
			
			case "F18":
			{
				Waehle(fenster, EV_VorlageAttribut, GetNummer("T2_BeinArm"));
				OeffneAlleReiter();
				break;
			}
			
			case "M1":
			case "M4":
			{
				OeffneAlleReiter();
				break;
			}
			
			case "M2":
			{
				ScriptCallQueue spaeter = GetGame().GetCallqueue();
				int wunden = FindeReiter("EV_Wunden.conf");
				OeffneReiter(wunden);
				spaeter.CallLater(HakeLinkenArm, 500);
				spaeter.CallLater(OeffneReiter, 1500, false, 0);
				spaeter.CallLater(OeffneReiter, 2500, false, wunden);
				break;
			}
			
			case "M3":
			{
				Waehle(fenster, EV_VorlageAttribut, GetNummer("T4_Mehrfach"));
				fenster.Reset(true);
				break;
			}
			
			case "M3b":
			{
				PlaneZuruecknehmen();
				break;
			}
			
			case "F7":
			case "F7b":
			{
				Waehle(fenster, SCR_BloodEditorAttribute, 50);
				break;
			}
			
			case "F19Hals":
			{
				Waehle(fenster, EV_WundeNeckAttribut, EV_EWundstufe.SCHWER);
				break;
			}
			
			case "F19Oberschenkel":
			{
				Waehle(fenster, EV_WundeLThighAttribut, EV_EWundstufe.SCHWER);
				Waehle(fenster, SCR_BloodEditorAttribute, 38);
				break;
			}
			
			case "F19Huefte":
			{
				Waehle(fenster, EV_VorlageAttribut, GetNummer("T1_Huefte"));
				break;
			}
			
			case "F19Langsam":
			{
				Waehle(fenster, EV_WundeNeckAttribut, EV_EWundstufe.SCHWER);
				Waehle(fenster, EV_VerlangsamungAttribut, 1);
				break;
			}
			
			case "F19Alle":
			{
				SchreibeHinweiseAllerVorlagen(fenster);
				break;
			}
			
			case "F1Wecken":
			{
				Waehle(fenster, EV_PauseAttribut, EV_EPausenwahl.NONE);
				break;
			}
		}
		
		if (fenster.GetAttributeRef(EV_VorlageAttribut))
			SchreibeHinweis(name, fenster);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchliesseFenster(string name, bool bestaetigen)
	{
		SCR_AttributesManagerEditorComponent fenster = GetFenster();
		if (!fenster)
			return;
		
		if (bestaetigen)
			fenster.ConfirmEditing();
		else
			fenster.CancelEditing();
		
		EV_Mess.Schreibe(string.Format("FENSTER_ZU %1 bestaetigt=%2 zeit=%3", name, bestaetigen, GetZeit()));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void HakeLinkenArm()
	{
		SCR_AttributesManagerEditorComponent fenster = GetFenster();
		SCR_BaseEditorAttribute feld = fenster.GetAttributeRef(EV_WundeLArmAttribut);
		if (!feld)
			return;
		
		bool gehakt = SCR_BaseEditorAttributeUIComponent.EV_Hake(feld);
		EV_Mess.Schreibe(string.Format("HAKEN verschieden=%1 gehakt=%2 gilt=%3", feld.GetHasConflictingValues(), gehakt, feld.GetIsOverridingValues()));
		Stelle(fenster, feld, EV_EWundstufe.SCHWER);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Dieselben Aufrufe wie das Bedienelement des Spiels nach einer Eingabe (SCR_BaseEditorAttributeUIComponent.AttributeValueChanged)
	protected void Stelle(notnull SCR_AttributesManagerEditorComponent fenster, notnull SCR_BaseEditorAttribute feld, float wert)
	{
		// Mit der Maus ließe es sich auch nicht bedienen
		if (!feld.IsEnabled() || (feld.GetHasConflictingValues() && !feld.GetIsOverridingValues()))
		{
			EV_Mess.Schreibe("FEHLER Feld gesperrt: " + feld.Type().ToString(), LogLevel.ERROR);
			return;
		}
		
		SCR_BaseEditorAttributeVar var = feld.GetVariable(true);
		vector zahlen = var.GetVector();
		zahlen[0] = wert;
		var.SetVector(zahlen);
		
		feld.UpdateInterlinkedVariables(var, fenster);
		feld.PreviewVariable(true, fenster);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Waehle(notnull SCR_AttributesManagerEditorComponent fenster, typename art, float wert)
	{
		SCR_BaseEditorAttribute feld = fenster.GetAttributeRef(art);
		if (feld)
			Stelle(fenster, feld, wert);
		else
			EV_Mess.Schreibe("FEHLER Feld fehlt: " + art.ToString(), LogLevel.ERROR);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Stelle in der Auswahlliste, 0 ist "keine"
	protected int GetNummer(string kennung)
	{
		array<EV_Vorlage> vorlagen = {};
		EV_VorlagenListe.GetInstance().GetVorlagen(vorlagen);
		foreach (int i, EV_Vorlage vorlage : vorlagen)
		{
			if (vorlage.m_sKennung == kennung)
				return i + 1;
		}
		
		EV_Mess.Schreibe("FEHLER Vorlage fehlt: " + kennung, LogLevel.ERROR);
		return 0;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Jeder einmal, die ersten beiden danach noch einmal: Beim Anzeigen könnte das Spiel unsere Werte zurückstellen
	protected void OeffneAlleReiter()
	{
		ScriptCallQueue spaeter = GetGame().GetCallqueue();
		int reiter = OeffneReiter(0);
		for (int nr = 1; nr < reiter; nr++)
		{
			spaeter.CallLater(OeffneReiter, nr * 500, false, nr);
		}
		
		spaeter.CallLater(OeffneReiter, reiter * 500, false, 0);
		spaeter.CallLater(OeffneReiter, (reiter + 1) * 500, false, 1);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void PlaneZuruecknehmen()
	{
		ScriptCallQueue spaeter = GetGame().GetCallqueue();
		OeffneReiter(FindeReiter("EV_Verwundung.conf"));
		spaeter.CallLater(SchreibeAnzeige, 500, false, "vorher");
		spaeter.CallLater(WaehleVorlage, 1000, false, "T1_Huefte");
		spaeter.CallLater(SchreibeAnzeige, 1500, false, "vorlage");
		spaeter.CallLater(WaehleVorlage, 2000, false, "");
		spaeter.CallLater(SchreibeAnzeige, 2500, false, "zurueck");
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] kennung leer für "keine"
	protected void WaehleVorlage(string kennung)
	{
		int nummer = 0;
		if (!kennung.IsEmpty())
			nummer = GetNummer(kennung);
		
		Waehle(GetFenster(), EV_VorlageAttribut, nummer);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Je Feld: Wert, verschieden, Haken, bedienbar
	protected void SchreibeAnzeige(string anlass)
	{
		EV_Mess.Schreibe("ANZEIGE " + anlass + SCR_BaseEditorAttributeUIComponent.EV_GetAnzeige("EV_Verwundung.conf"));
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return -1, wenn es den Reiter nicht gibt
	protected int FindeReiter(string datei)
	{
		SCR_AttributesEditorUIComponent reiter = SCR_AttributesEditorUIComponent.EV_GetLetzten();
		if (!reiter)
			return -1;
		
		return reiter.EV_FindeReiter(datei);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Zahl der Reiter
	protected int OeffneReiter(int nr)
	{
		SCR_AttributesEditorUIComponent reiter = SCR_AttributesEditorUIComponent.EV_GetLetzten();
		if (!reiter || nr < 0)
		{
			EV_Mess.Schreibe(string.Format("FEHLER Reiter nr=%1 nicht da", nr), LogLevel.ERROR);
			return 0;
		}
		
		int anzahl = reiter.EV_OeffneReiter(nr);
		EV_Mess.Schreibe(string.Format("REITER nr=%1 von=%2", nr, anzahl));
		return anzahl;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchreibeFelder(string name, notnull array<SCR_BaseEditorAttribute> felder)
	{
		int eigene = 0;
		string vorher;
		string reihenfolge;
		foreach (SCR_BaseEditorAttribute feld : felder)
		{
			if (EV_BasisAttribut.Cast(feld))
				eigene++;
			
			string reiter = FilePath.StripPath(feld.GetCategoryConfig());
			if (reiter != vorher)
				reihenfolge += " " + reiter;
			
			vorher = reiter;
		}
		
		EV_Mess.Schreibe(string.Format("FELDER %1 anzahl=%2 eigene=%3 reiter=%4", name, felder.Count(), eigene, reihenfolge));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchreibeHinweis(string name, notnull SCR_AttributesManagerEditorComponent fenster)
	{
		float dauer = EV_FruehHinweis.GetDauer(fenster);
		EV_Mess.Schreibe(string.Format("HINWEIS %1 dauer=%2 unterMindestzeit=%3", name, dauer, EV_Abschaetzung.IstZuFrueh(dauer)));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchreibeHinweiseAllerVorlagen(notnull SCR_AttributesManagerEditorComponent fenster)
	{
		array<EV_Vorlage> vorlagen = {};
		EV_VorlagenListe.GetInstance().GetVorlagen(vorlagen);
		foreach (int i, EV_Vorlage vorlage : vorlagen)
		{
			Waehle(fenster, EV_VorlageAttribut, i + 1);
			SchreibeHinweis(vorlage.m_sKennung, fenster);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Uebernimm(string name)
	{
		SCR_PlayerController steuerung = SCR_PlayerController.Cast(GetGame().GetPlayerController());
		EV_Messfigur figur = FindeFigur(name);
		if (!steuerung || !figur.m_Figur)
			return;
		
		EV_Mess.Schreibe(string.Format("UEBERNEHMEN %1 eigeneFigur=%2 zeit=%3", name, steuerung.GetMainEntity() != null, GetZeit()));
		steuerung.SetPossessedEntity(figur.m_Figur);
		SchreibeZusatz(figur, "UEBERNOMMEN", GetZeit());
	}
	
	//------------------------------------------------------------------------------------------------
	protected void GibFrei(string name)
	{
		SCR_PlayerController steuerung = SCR_PlayerController.Cast(GetGame().GetPlayerController());
		EV_Messfigur figur = FindeFigur(name);
		if (!steuerung || !figur.m_Figur)
			return;
		
		SchreibeZusatz(figur, "VOR_FREIGABE", GetZeit());
		steuerung.SetPossessedEntity(null);
		EV_Mess.Schreibe(string.Format("FREIGEGEBEN %1 haengtNoch=%2 zeit=%3", name, steuerung.GetControlledEntity() == figur.m_Figur, GetZeit()));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void MachZumSpieler(string name)
	{
		SCR_PlayerController steuerung = SCR_PlayerController.Cast(GetGame().GetPlayerController());
		IEntity figur = FindeFigur(name).m_Figur;
		if (!steuerung || !figur)
			return;
		
		steuerung.SetInitialMainEntity(figur);
		
		// Nach einem echten Einstieg erfährt der Stellvertreter es über OnSpawnServer, hier nicht
		SCR_EditablePlayerDelegateComponent stellvertreter = GetStellvertreter();
		if (stellvertreter)
			stellvertreter.SetControlledEntity(figur);
		
		EV_Mess.Schreibe(string.Format("SPIELERFIGUR %1 ace=%2 gesteuert=%3 zeit=%4", name, ACE_EntityUtils.IsPlayer(figur), steuerung.GetControlledEntity() == figur, GetZeit()));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Panel und Überblick wie beim Überfahren mit der Maus, drei Sekunden lang
	protected void Zeige(float nachS, string name)
	{
		ScriptCallQueue spaeter = GetGame().GetCallqueue();
		spaeter.CallLater(ZeigePanel, nachS * 1000, false, name);
		spaeter.CallLater(LiesPanel, (nachS + 3) * 1000, false, name);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void ZeigePanel(string name)
	{
		SCR_TooltipManagerEditorUIComponent panel = SCR_TooltipManagerEditorUIComponent.EV_GetLetzten();
		if (!panel || !GetEintrag(name))
		{
			EV_Mess.Schreibe("FEHLER kein Panel: " + name, LogLevel.ERROR);
			return;
		}
		
		EV_Mess.Schreibe("PANEL_AUF " + name);
		SCR_EntityTooltipDetailType.s_EV_bMelde = true;
		panel.EV_Zeige(GetEintrag(name));
		SCR_EntityTooltipDetailType.s_EV_bMelde = false;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Was beim Game Master angekommen ist, daneben was am Server gilt
	protected void LiesPanel(string name)
	{
		SCR_TooltipManagerEditorUIComponent panel = SCR_TooltipManagerEditorUIComponent.EV_GetLetzten();
		if (!panel)
			return;
		
		EV_Ueberblick ueberblick = panel.EV_GetUeberblick();
		EV_Messfigur figur = FindeFigur(name);
		if (!ueberblick || !ueberblick.EV_GetLage() || !figur)
		{
			EV_Mess.Schreibe(string.Format("UEBERBLICK %1 da=%2 antwort=%3", name, ueberblick != null, ueberblick && ueberblick.EV_GetLage()));
			panel.ResetInfo();
			return;
		}
		
		EV_Lage lage = ueberblick.EV_GetLage();
		EV_Lage soll = EV_Lage.Lies(figur.m_Verwaltung);
		EV_Mess.Schreibe(string.Format("UEBERBLICK %1 groesse=%2 kurz=%3 staende=%4", name, ueberblick.EV_GetGroesse(), ueberblick.IstKurz(), ueberblick.EV_GetStaende()));
		EV_Mess.Schreibe(string.Format("ANORDNUNG %1 %2 zuBreit=%3", name, panel.EV_GetAnordnung(), ueberblick.EV_GetZuBreite()));
		EV_Mess.Schreibe(string.Format("UEBERBLICK_IST %1 %2", name, LageAlsText(lage)));
		EV_Mess.Schreibe(string.Format("UEBERBLICK_SOLL %1 %2", name, LageAlsText(soll)));
		EV_Mess.Schreibe(string.Format("TEXTE %1 %2", name, ueberblick.EV_GetTexte()));
		panel.ResetInfo();
	}
	
	//------------------------------------------------------------------------------------------------
	protected string LageAlsText(notnull EV_Lage lage)
	{
		string text = string.Format("blut=%1 puls=%2 druck=%3/%4 spo2=%5 af=%6", lage.m_Stand.m_iBlut, lage.m_Stand.m_iPuls, lage.m_Stand.m_iSystolisch, lage.m_Stand.m_iDiastolisch, lage.m_Stand.m_iSaettigung, lage.m_Stand.m_iAtmung);
		text += string.Format(" merkmale=%1 abstand=%2 faktor=%3 aufgenommen=%4 wunden=", lage.m_iMerkmale, lage.m_iWeckAbstandM, lage.m_iFaktor, lage.m_iAufgenommen);
		
		foreach (int i, string zone : EV_Fensterwerte.ZONEN)
		{
			text += string.Format("%1%2%3 ", lage.GetWundstufe(i), lage.GetBlutung(i), lage.IstAbgebunden(i));
		}
		
		// Stufe, Blutung, abgebunden und Anzahl je Region
		text += " regionen=";
		foreach (int i, ECharacterHitZoneGroup region : EV_Lage.REGIONEN)
		{
			text += string.Format("%1%2%3x%4 ", lage.GetRegionStufe(i), lage.GetRegionBlutung(i), lage.IstRegionAbgebunden(i), lage.GetRegionWunden(i));
		}
		
		return text + string.Format(" schmerz=%1 %2", lage.m_iSchmerz, ListeAlsText(lage));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Je Behandlung Art, Stelle in REGIONEN, Alter, Wirkung in Prozent und ob sie noch steigt
	protected string ListeAlsText(notnull EV_Lage lage)
	{
		string text = string.Format("tot=%1 kochsalz=%2 cpr=%3 wirksam=%4 weggefallen=%5 anzahl=%6 massnahmen=", lage.Hat(EV_EMerkmal.TOT), lage.Hat(EV_EMerkmal.KOCHSALZ), lage.Hat(EV_EMerkmal.WIRD_GEDRUECKT), lage.HatWirksames(), lage.m_iWeggefallen, lage.m_aMassnahmen.Count());
		foreach (EV_Massnahme massnahme : lage.m_aMassnahmen)
		{
			text += string.Format("%1/%2/%3/%4/%5 ", massnahme.m_iArt, massnahme.m_iRegion, massnahme.m_iAlterS, massnahme.m_iWirkung, massnahme.m_bSteigt);
		}
		
		return text;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchreibeWerte(string anlass, notnull array<string> figuren, string art)
	{
		foreach (string name : figuren)
		{
			SCR_CharacterDamageManagerComponent verwaltung = FindeFigur(name).m_Verwaltung;
			if (!verwaltung)
				continue;
			
			string zeile = string.Format("WERTE_%1 %2 figur=%3 eintrag=%4 pause=%5 abstand=%6 faktor=%7 blut=%8", art, anlass, name, verwaltung.EV_IstVerwundeter(), verwaltung.EV_BleibtPausiert(), verwaltung.EV_GetWeckRadius(),
				verwaltung.EV_GetZeitfaktorWach(), verwaltung.GetBloodHitZone().GetHealthScaled().ToString(-1, 4));
			zeile += string.Format(" ptx=%1 span=%2 zunge=%3 erbr=%4 bewusstlos=%5 schmerz=%6", verwaltung.EV_GetPneumothorax(), verwaltung.EV_HatSpannungspneumothorax(), verwaltung.EV_IstZungeVerlegt(), verwaltung.EV_HatErbrochen(),
				verwaltung.EV_IstBewusstlos(), verwaltung.EV_GetSchmerz().ToString(-1, 3));
			zeile += string.Format(" blutung=%1 tot=%2 zonen=", verwaltung.GetBloodHitZone().GetTotalBleedingAmount().ToString(-1, 2), verwaltung.GetState() == EDamageState.DESTROYED);
			
			foreach (string zone : EV_Fensterwerte.ZONEN)
			{
				float zustand = verwaltung.EV_GetZonenzustand(zone);
				if (zustand < 1)
					zeile += string.Format("%1:%2 ", zone, zustand.ToString(-1, 2));
			}
			
			EV_Mess.Schreibe(zeile);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchreibeAlle()
	{
		array<string> namen = {};
		foreach (EV_Messfigur figur : m_aFiguren)
		{
			if (figur.m_Figur)
				namen.Insert(figur.m_sName);
		}
		
		SchreibeWerte("ALLE", namen, "STAND");
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Messe(float jetzt)
	{
		super.Messe(jetzt);
		
		if (m_bProbeGemeldet || jetzt - m_fBeginn < GetMessungS())
			return;
		
		m_bProbeGemeldet = true;
		EV_Mess.Schreibe(string.Format("MESSTEIL_FERTIG zeit=%1", jetzt));
		SCR_HintManagerComponent.ShowCustomHint("Die Messung ist fertig. Sieh dir jetzt das Fenster und den Überblick an, danach kannst du mit Esc beenden.", "EV Messlauf", 600);
	}
}
