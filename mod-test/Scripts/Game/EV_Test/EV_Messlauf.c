//------------------------------------------------------------------------------------------------
//! Eine Figur des Messlaufs mit ihrem Fall und ihrem Zeitplan
class EV_Messfigur
{
	string m_sName;
	ref EV_Verwundung m_Fall;           //!< leer = Vergleichsfigur, gesetzt nur mit Aufrufen von Spiel und ACE
	bool m_bWecken = false;             //!< am Ende der Pause
	bool m_bNeueWunde = false;          //!< nach einem Drittel der Pause
	bool m_bInfusionSofort = false;
	bool m_bInfusionSpaeter = false;    //!< nach einem Fünftel der Pausendauer
	bool m_bAtemwegFreimachen = false;  //!< nach vier Fünfteln der Pausendauer
	bool m_bAtemwegFreihalten = false;
	ref EV_Verwundung m_ZweiterFall;    //!< wird später auf dieselbe Figur gesetzt
	float m_fZweiterNachS;              //!< ab dem ersten Setzen
	
	IEntity m_Figur;
	SCR_CharacterDamageManagerComponent m_Verwaltung;
	SCR_CharacterControllerComponent m_Steuerung;
	ACE_Medical_VitalsComponent m_Werte;
	float m_fStart = -1;                //!< Spielzeit in s, ab hier zählt T
	float m_fGeweckt = -1;
	bool m_bTot = false;
	
	//------------------------------------------------------------------------------------------------
	void EV_Messfigur(string name, EV_Verwundung fall = null)
	{
		m_sName = name;
		m_Fall = fall;
	}
}

[EntityEditorProps(category: "EV/Test", description: "Messlauf Schritt 1: erzeugt die Figuren, setzt die Fälle, schreibt Messzeilen")]
class EV_MesslaufClass : GenericEntityClass
{
}

//------------------------------------------------------------------------------------------------
//! Beginnt mit dem Spielmodus von selbst. Alle Zeilen im Log beginnen mit EV_MESS.
class EV_Messlauf : GenericEntity
{
	protected static const ResourceName FIGUR = "{26A9756790131354}Prefabs/Characters/Factions/BLUFOR/US_Army/Character_US_Rifleman.et";
	protected static const float ABSTAND_M = 5;
	protected static const int JE_REIHE = 6;
	protected static const float NACHLAUF_S = 180;
	
	[Attribute("900", UIWidgets.EditBox, "Dauer der Pause in Sekunden. 900 = Messlauf, kürzer = Probe")]
	protected float m_fPauseS;
	
	protected ref array<ref EV_Messfigur> m_aFiguren = {};
	protected int m_iSchritt = 0;       //!< 0 warten, 1 erzeugen, 2 setzen, 3 messen, 4 fertig
	protected int m_iErzeugt = 0;
	protected float m_fNaechster = 2;
	protected float m_fBeginn;
	
	//------------------------------------------------------------------------------------------------
	void EV_Messlauf(IEntitySource src, IEntity parent)
	{
		SetEventMask(EntityEvent.FRAME);
		SetFlags(EntityFlags.ACTIVE, true);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void EOnFrame(IEntity owner, float timeSlice)
	{
		if (m_iSchritt == 4 || !GetGame().InPlayMode() || !Replication.IsServer())
			return;
		
		float jetzt = GetZeit();
		
		if (m_iSchritt == 3)
		{
			foreach (EV_Messfigur figur : m_aFiguren)
			{
				PruefeTod(figur, jetzt);
			}
		}
		
		if (jetzt < m_fNaechster)
			return;
		
		switch (m_iSchritt)
		{
			case 0: Vorpruefung(jetzt); break;
			case 1: Erzeuge(jetzt); break;
			case 2: SetzeAlle(jetzt); break;
			case 3: Messe(jetzt); break;
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected float GetZeit()
	{
		return GetGame().GetWorld().GetWorldTime() / 1000;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ohne die Einstellungen der Missionen oder ohne die ACE-Systeme wird nicht gemessen
	protected void Vorpruefung(float jetzt)
	{
		bool gut = EV_TestEinstellungen.Pruefe();
		
		ChimeraWorld welt = GetGame().GetWorld();
		bool automat = ACE_Medical_VitalStatesSystem.GetInstance(welt) != null;
		bool pneu = ACE_Medical_PneumothoraxSystem.GetInstance(welt) != null;
		bool erbrechen = ACE_Medical_VomitSystem.GetInstance(welt) != null;
		bool takt = ACE_FrameJobSystem.GetInstance() != null;
		
		float blutung = -1;
		SCR_BaseGameMode modus = SCR_BaseGameMode.Cast(GetGame().GetGameMode());
		if (modus && modus.GetGameModeHealthSettings())
			blutung = modus.GetGameModeHealthSettings().GetBleedingScale();
		
		Print(string.Format("EV_MESS SYSTEME automat=%1 pneumothorax=%2 erbrechen=%3 takt=%4 blutungsfaktor=%5 pause=%6", automat, pneu, erbrechen, takt, blutung, m_fPauseS));
		Print(string.Format("EV_MESS SPRACHE Pow(0.5,2/3)=%1", Math.Pow(0.5, 2/3)));
		
		if (!gut || !automat || !pneu || !erbrechen || !takt || Math.AbsFloat(blutung - 1.15) > 0.001)
		{
			Print("EV_MESS FEHLER Vorprüfung nicht bestanden, es wird nicht gemessen", LogLevel.ERROR);
			SCR_HintManagerComponent.ShowCustomHint("Vorprüfung nicht bestanden. Du kannst mit Esc beenden.", "EV Messlauf", 60);
			m_iSchritt = 4;
			return;
		}
		
		BaueListe();
		m_iSchritt = 1;
	}
	
	//------------------------------------------------------------------------------------------------
	protected EV_Verwundung Oberschenkel()
	{
		EV_Verwundung fall = new EV_Verwundung();
		fall.SetzeWunde("LThigh", EV_Verwundung.WUNDE_SCHWER);
		fall.m_fBlut = 0.75;
		return fall;
	}
	
	//------------------------------------------------------------------------------------------------
	protected EV_Messfigur Neu(string name, EV_Verwundung fall = null)
	{
		EV_Messfigur figur = new EV_Messfigur(name, fall);
		
		if (fall)
		{
			figur.m_bWecken = fall.m_bPause;
			
			// Ohne ausdrücklichen Wert bliebe der Atemweg, wie er vorher war: hier immer festlegen
			fall.m_bAtemwegSetzen = true;
		}
		
		m_aFiguren.Insert(figur);
		return figur;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Die Fälle aus schritte/1_kern/plan.md, Abschnitt 5
	protected void BaueListe()
	{
		EV_Messfigur figur;
		EV_Verwundung fall;
		
		// Kern
		Neu("K1");
		Neu("N1", Oberschenkel());
		
		fall = Oberschenkel();
		fall.m_fZeitfaktor = 0.1;
		Neu("V1", fall);
		
		fall = Oberschenkel();
		fall.m_bPause = true;
		Neu("P1", fall);
		
		// Pause
		fall = Oberschenkel();
		fall.m_bPause = true;
		figur = Neu("P2", fall);
		figur.m_bNeueWunde = true;
		
		fall = new EV_Verwundung();
		fall.m_fBlut = 0.35;
		fall.m_bPause = true;
		Neu("P3", fall);
		
		array<string> namen = {"P4a", "P4b", "P4c"};
		foreach (string name : namen)
		{
			fall = new EV_Verwundung();
			fall.m_bBewusstlos = true;
			fall.m_bPause = true;
			Neu(name, fall);
		}
		
		fall = new EV_Verwundung();
		fall.m_fPneumothorax = 0.22;
		fall.m_bPause = true;
		Neu("P5", fall);
		
		fall = new EV_Verwundung();
		fall.m_bZungeVerlegt = true;
		fall.m_bPause = true;
		Neu("P6", fall);
		
		fall = new EV_Verwundung();
		fall.m_bHerzstillstand = true;
		fall.m_bHerzstillstandStattTod = true;
		fall.m_bPause = true;
		Neu("P7", fall);
		
		fall = new EV_Verwundung();
		fall.m_fBlut = 0.6;
		fall.m_bPause = true;
		figur = Neu("P8", fall);
		figur.m_bInfusionSofort = true;
		
		// Zweites Setzen, ohne zu heilen
		fall = new EV_Verwundung();
		fall.m_bZungeVerlegt = true;
		fall.m_bPause = true;
		figur = Neu("S1", fall);
		fall = new EV_Verwundung();
		fall.SetzeWunde("LForearm", EV_Verwundung.WUNDE_MITTEL);
		fall.m_bPause = true;
		figur.m_ZweiterFall = fall;
		figur.m_fZweiterNachS = 10; // mitten im Einrechnen des ersten
		
		fall = new EV_Verwundung();
		fall.m_bZungeVerlegt = true;
		fall.m_bPause = true;
		figur = Neu("S2", fall);
		fall = new EV_Verwundung();
		fall.m_bAtemwegSetzen = true; // jetzt frei
		fall.m_bPause = true;
		figur.m_ZweiterFall = fall;
		figur.m_fZweiterNachS = 60 + m_fPauseS / 6;
		
		fall = Oberschenkel();
		fall.m_bPause = true;
		figur = Neu("S3", fall);
		fall = new EV_Verwundung();
		fall.SetzeWunde("LThigh", 1);
		fall.m_bPause = true;
		figur.m_ZweiterFall = fall;
		figur.m_fZweiterNachS = 60 + m_fPauseS / 6;
		
		// Verlangsamung
		namen = {"V2a", "V2b", "V2c", "V2d", "V2e"};
		foreach (string name2 : namen)
		{
			fall = new EV_Verwundung();
			fall.m_fPneumothorax = 0.22;
			fall.m_fZeitfaktor = 0.1;
			Neu(name2, fall);
		}
		
		fall = new EV_Verwundung();
		fall.m_bZungeVerlegt = true;
		fall.m_fZeitfaktor = 0.1;
		figur = Neu("V3", fall);
		figur.m_bAtemwegFreimachen = true;
		
		fall = new EV_Verwundung();
		fall.m_bHerzstillstand = true;
		fall.m_bHerzstillstandStattTod = true;
		fall.m_fZeitfaktor = 0.1;
		Neu("V4", fall);
		
		fall = Oberschenkel();
		fall.m_fZeitfaktor = 0.1;
		figur = Neu("V5", fall);
		figur.m_bInfusionSpaeter = true;
		
		// Vergleich ohne Pause
		figur = Neu("K2");
		figur.m_bAtemwegFreihalten = true;
		figur = Neu("K3");
		figur.m_bAtemwegFreihalten = true;
		Neu("K4a");
		Neu("K4b");
		Neu("K4c");
		Neu("K5");
		Neu("K6");
		
		fall = new EV_Verwundung();
		fall.m_bHerzstillstand = true;
		fall.m_bHerzstillstandStattTod = true;
		Neu("N2", fall);
		
		Print(string.Format("EV_MESS FIGUREN %1", m_aFiguren.Count()));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Erzeuge(float jetzt)
	{
		if (m_iErzeugt >= m_aFiguren.Count())
		{
			m_iSchritt = 2;
			m_fNaechster = jetzt + 3;
			return;
		}
		
		EV_Messfigur figur = m_aFiguren[m_iErzeugt];
		vector ort = GetOrigin();
		int reihe = m_iErzeugt / JE_REIHE;
		int spalte = m_iErzeugt - reihe * JE_REIHE;
		ort[0] = ort[0] + spalte * ABSTAND_M;
		ort[2] = ort[2] + reihe * ABSTAND_M;
		m_iErzeugt++;
		m_fNaechster = jetzt + 0.1;
		
		EntitySpawnParams angaben = new EntitySpawnParams();
		angaben.TransformMode = ETransformMode.WORLD;
		Math3D.MatrixIdentity4(angaben.Transform);
		angaben.Transform[3] = ort;
		
		figur.m_Figur = GetGame().SpawnEntityPrefab(Resource.Load(FIGUR), GetGame().GetWorld(), angaben);
		SCR_ChimeraCharacter charakter = SCR_ChimeraCharacter.Cast(figur.m_Figur);
		if (!charakter)
		{
			Print("EV_MESS FEHLER Figur nicht erzeugt: " + figur.m_sName, LogLevel.ERROR);
			return;
		}
		
		figur.m_Verwaltung = SCR_CharacterDamageManagerComponent.Cast(charakter.GetDamageManager());
		figur.m_Steuerung = SCR_CharacterControllerComponent.Cast(charakter.GetCharacterController());
		figur.m_Werte = ACE_Medical_VitalsComponent.Cast(charakter.FindComponent(ACE_Medical_VitalsComponent));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SetzeAlle(float jetzt)
	{
		foreach (EV_Messfigur figur : m_aFiguren)
		{
			if (!figur.m_Verwaltung || !figur.m_Werte || !figur.m_Steuerung)
			{
				Print("EV_MESS FEHLER Figur ohne ACE-Werte: " + figur.m_sName, LogLevel.ERROR);
				continue;
			}
			
			SchalteKiAus(figur);
			
			if (!figur.m_Fall)
			{
				SetzeVergleich(figur);
				figur.m_fStart = jetzt;
				continue;
			}
			
			if (!EV_Verwundete.Setze(figur.m_Figur, figur.m_Fall))
				Print("EV_MESS FEHLER Setze abgelehnt: " + figur.m_sName, LogLevel.ERROR);
			
			if (figur.m_bInfusionSofort)
				GibInfusion(figur);
		}
		
		SchreibeMultiplikatoren();
		
		m_fBeginn = jetzt;
		m_iSchritt = 3;
		m_fNaechster = jetzt;
		Print(string.Format("EV_MESS GESETZT zeit=%1", jetzt));
		SCR_HintManagerComponent.ShowCustomHint(string.Format("Messung läuft, noch rund %1 min. Fenster offen lassen.", Math.Ceil((60 + m_fPauseS + NACHLAUF_S) / 60)), "EV Messlauf", 30);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Gehirnschaden wirkt nur zur Hälfte: Steckt der Faktor in der Zone?
	protected void SchreibeMultiplikatoren()
	{
		foreach (EV_Messfigur figur : m_aFiguren)
		{
			if (figur.m_sName != "N2" || !figur.m_Verwaltung)
				continue;
			
			HitZone hirn = figur.m_Verwaltung.ACE_Medical_GetBrainHitZone();
			if (!hirn)
				return;
			
			Print(string.Format("EV_MESS HIRN hoechstwert=%1 grundfaktor=%2 hypoxie=%3 bluten=%4 abzug=%5", hirn.GetMaxHealth(), hirn.GetBaseDamageMultiplier(),
				hirn.GetDamageMultiplier(EDamageType.ACE_MEDICAL_HYPOXIA), hirn.GetDamageMultiplier(EDamageType.BLEEDING), hirn.GetDamageReduction()));
			return;
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nur Aufrufe von Spiel und ACE, nichts von uns
	protected void SetzeVergleich(EV_Messfigur figur)
	{
		switch (figur.m_sName)
		{
			case "K1":
			{
				SCR_CharacterHitZone zone = SCR_CharacterHitZone.Cast(figur.m_Verwaltung.GetHitZoneByName("LThigh"));
				zone.SetHealthScaled(0.3);
				figur.m_Verwaltung.AddBleedingEffectOnHitZone(zone);
				figur.m_Verwaltung.GetBloodHitZone().SetHealthScaled(0.75);
				break;
			}
			
			case "K2":
			{
				figur.m_Verwaltung.GetBloodHitZone().SetHealthScaled(0.35);
				figur.m_Verwaltung.UpdateConsciousness();
				break;
			}
			
			case "K3":
			{
				figur.m_Verwaltung.GetResilienceHitZone().SetHealthScaled(0);
				figur.m_Verwaltung.UpdateConsciousness();
				break;
			}
			
			case "K5":
			{
				figur.m_Werte.SetIsAirwayObstructed(true);
				break;
			}
			
			case "K6":
			{
				figur.m_Werte.SetVitalStateID(ACE_Medical_EVitalStateID.CARDIAC_ARREST);
				break;
			}
			
			default: // K4a bis c
			{
				figur.m_Werte.SetPneumothoraxScale(0.22);
			}
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! Kochsalz: 10 Blutpunkte je Sekunde, 60 s lang, zusammen 600 von 3000
	protected void GibInfusion(EV_Messfigur figur)
	{
		SCR_SalineDamageEffect infusion = new SCR_SalineDamageEffect();
		infusion.SetAffectedHitZone(figur.m_Verwaltung.GetBloodHitZone());
		infusion.SetDamageType(infusion.GetDefaultDamageType());
		infusion.SetInstigator(figur.m_Verwaltung.GetInstigator());
		infusion.SetDPS(-10);
		infusion.SetMaxDuration(60);
		figur.m_Verwaltung.AddDamageEffect(infusion);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SchalteKiAus(EV_Messfigur figur)
	{
		AIControlComponent ki = AIControlComponent.Cast(figur.m_Figur.FindComponent(AIControlComponent));
		if (ki && ki.IsAIActivated())
			ki.DeactivateAI();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void PruefeTod(EV_Messfigur figur, float jetzt)
	{
		if (figur.m_bTot || !figur.m_Verwaltung)
			return;
		
		if (figur.m_fStart < 0 && !figur.m_Verwaltung.EV_IstBeimEinrechnen())
		{
			figur.m_fStart = jetzt;
			Print(string.Format("EV_MESS LOS %1 zeit=%2 f=%3", figur.m_sName, jetzt, figur.m_Verwaltung.EV_GetZeitfaktor()));
		}
		
		if (figur.m_Verwaltung.GetState() != EDamageState.DESTROYED)
			return;
		
		figur.m_bTot = true;
		float nachStart = -1;
		if (figur.m_fStart >= 0)
			nachStart = jetzt - figur.m_fStart;
		
		float nachWecken = -1;
		if (figur.m_fGeweckt >= 0)
			nachWecken = jetzt - figur.m_fGeweckt;
		
		Print(string.Format("EV_MESS TOD %1 T=%2 nachWecken=%3 blut=%4", figur.m_sName, nachStart, nachWecken, figur.m_Verwaltung.GetBloodHitZone().GetHealthScaled()));
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Messe(float jetzt)
	{
		m_fNaechster = m_fNaechster + 1;
		
		foreach (EV_Messfigur figur : m_aFiguren)
		{
			if (figur.m_bTot || !figur.m_Verwaltung || !figur.m_Werte || !figur.m_Steuerung)
				continue;
			
			SchalteKiAus(figur);
			
			if (figur.m_bAtemwegFreihalten && !figur.m_Werte.CanBreath())
			{
				figur.m_Werte.SetIsAirwayObstructed(false);
				figur.m_Werte.SetIsAirwayOccluded(false);
			}
			
			Schreibe(figur, jetzt);
			
			if (figur.m_ZweiterFall && jetzt - m_fBeginn >= figur.m_fZweiterNachS)
			{
				Print(string.Format("EV_MESS ZWEITER_FALL %1 zeit=%2 gut=%3", figur.m_sName, jetzt, EV_Verwundete.Setze(figur.m_Figur, figur.m_ZweiterFall)));
				figur.m_ZweiterFall = null;
			}
			
			if (figur.m_fStart >= 0)
				FolgeZeitplan(figur, jetzt - figur.m_fStart, jetzt);
		}
		
		if (jetzt - m_fBeginn < 60 + m_fPauseS + NACHLAUF_S)
			return;
		
		m_iSchritt = 4;
		Print(string.Format("EV_MESS ENDE zeit=%1", jetzt));
		SCR_HintManagerComponent.ShowCustomHint("Fertig. Du kannst mit Esc beenden.", "EV Messlauf", 600);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void FolgeZeitplan(EV_Messfigur figur, float seitStart, float jetzt)
	{
		if (figur.m_bNeueWunde && seitStart >= m_fPauseS / 3)
		{
			figur.m_bNeueWunde = false;
			SCR_CharacterHitZone zone = SCR_CharacterHitZone.Cast(figur.m_Verwaltung.GetHitZoneByName("LForearm"));
			zone.SetHealthScaled(EV_Verwundung.WUNDE_MITTEL);
			figur.m_Verwaltung.AddBleedingEffectOnHitZone(zone);
			Print(string.Format("EV_MESS NEUE_WUNDE %1 T=%2", figur.m_sName, seitStart));
		}
		
		if (figur.m_bInfusionSpaeter && seitStart >= m_fPauseS / 5)
		{
			figur.m_bInfusionSpaeter = false;
			GibInfusion(figur);
			Print(string.Format("EV_MESS INFUSION %1 T=%2", figur.m_sName, seitStart));
		}
		
		if (figur.m_bAtemwegFreimachen && seitStart >= m_fPauseS * 0.8)
		{
			figur.m_bAtemwegFreimachen = false;
			figur.m_Werte.SetIsAirwayObstructed(false);
			Print(string.Format("EV_MESS ATEMWEG_FREI %1 T=%2", figur.m_sName, seitStart));
		}
		
		if (figur.m_bWecken && seitStart >= m_fPauseS)
		{
			figur.m_bWecken = false;
			figur.m_fGeweckt = jetzt;
			EV_Verwundete.Wecke(figur.m_Figur);
			Print(string.Format("EV_MESS GEWECKT %1 T=%2", figur.m_sName, seitStart));
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Schreibe(EV_Messfigur figur, float jetzt)
	{
		float seitStart = -1;
		if (figur.m_fStart >= 0)
			seitStart = jetzt - figur.m_fStart;
		
		float hirn = -1;
		HitZone hirnZone = figur.m_Verwaltung.ACE_Medical_GetBrainHitZone();
		if (hirnZone)
			hirn = hirnZone.GetHealthScaled();
		
		string zeile = string.Format("EV_MESS Z %1 T=%2 blut=%3 res=%4 hirn=%5 hf=%6 mad=%7 af=%8 spo2=%9", figur.m_sName, seitStart.ToString(-1, 2),
			figur.m_Verwaltung.GetBloodHitZone().GetHealthScaled().ToString(-1, 5), figur.m_Verwaltung.GetResilienceHitZone().GetHealthScaled().ToString(-1, 4), hirn.ToString(-1, 5),
			figur.m_Werte.GetHeartRate().ToString(-1, 1), figur.m_Werte.GetMeanArterialPressure().ToString(-1, 3), figur.m_Werte.GetRespiratoryRate().ToString(-1, 1), figur.m_Werte.GetSpO2().ToString(-1, 3));
		
		zeile += string.Format(" ptx=%1 span=%2 zunge=%3 erbr=%4 zustand=%5 blutung=%6 leben=%7 f=%8", figur.m_Werte.GetPneumothoraxScale().ToString(-1, 3), figur.m_Werte.HasTensionPneumothorax(),
			figur.m_Werte.IsAirwayObstructed(), figur.m_Werte.IsAirwayOccluded(), figur.m_Werte.GetVitalStateID(), figur.m_Verwaltung.GetBloodHitZone().GetTotalBleedingAmount().ToString(-1, 3),
			figur.m_Steuerung.GetLifeState(), figur.m_Verwaltung.EV_GetZeitfaktor().ToString(-1, 3));
		
		Print(zeile);
	}
}
