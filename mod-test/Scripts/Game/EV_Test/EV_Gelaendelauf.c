[EntityEditorProps(category: "EV/Test", description: "Messlauf Schritt 4, ML9: je 25 Verwundete am Hang, im Dorf und am Ufer")]
class EV_GelaendelaufClass : GenericEntityClass
{
}

//------------------------------------------------------------------------------------------------
//! Sucht die drei Stellen selbst und prüft jede Figur: Wasser, Dach, Neigung, Höhe über dem Gelände
class EV_Gelaendelauf : GenericEntity
{
	protected static const int RASTER = 48;
	protected static const float RADIUS_M = 25;
	protected static const int ANZAHL = 25;
	protected static const int SUCHEN = 40;
	
	protected ref map<string, ref EV_Massenlage> m_mLagen = new map<string, ref EV_Massenlage>();
	protected ref map<IEntity, vector> m_mOrte = new map<IEntity, vector>();
	protected string m_sSteilsteAn;      //!< woran GetNeigungRingsum die steilste Stelle fand
	protected IEntity m_Getroffen;       //!< vom letzten GetBoden
	protected int m_iGebaeude;
	protected bool m_bBegonnen = false;
	protected bool m_bFertig = false;
	protected float m_fNaechster = 3;
	protected int m_iLetztesBildMs = 0;
	protected int m_iLaengstesMs = 0;
	
	//------------------------------------------------------------------------------------------------
	void EV_Gelaendelauf(IEntitySource src, IEntity parent)
	{
		SetEventMask(EntityEvent.FRAME);
		SetFlags(EntityFlags.ACTIVE, true);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void EOnFrame(IEntity owner, float timeSlice)
	{
		int jetztMs = System.GetTickCount();
		if (m_bBegonnen && !m_bFertig && m_iLetztesBildMs > 0 && jetztMs - m_iLetztesBildMs > m_iLaengstesMs)
		{
			m_iLaengstesMs = jetztMs - m_iLetztesBildMs;
			EV_Mess.Schreibe(string.Format("RUCKLER ms=%1 zeit=%2", m_iLaengstesMs, GetWorld().GetWorldTime() / 1000));
		}
		
		// Jedes lange Bild, und ob darin gerade eine Figur entstand
		if (m_bBegonnen && !m_bFertig && m_iLetztesBildMs > 0 && jetztMs - m_iLetztesBildMs > 50)
			EV_Mess.Schreibe(string.Format("BILD ms=%1 zeit=%2 figuren=%3 neu=%4", jetztMs - m_iLetztesBildMs, GetWorld().GetWorldTime() / 1000, ZaehleFiguren(), ZaehleFiguren() - m_mOrte.Count()));
		
		m_iLetztesBildMs = jetztMs;
		float jetzt = GetWorld().GetWorldTime() / 1000;
		if (m_bFertig || jetzt < m_fNaechster || !GetGame().InPlayMode() || !Replication.IsServer())
			return;
		
		m_fNaechster = jetzt + 0.5;
		if (!m_bBegonnen)
		{
			m_bBegonnen = true;
			Beginne();
			m_iLetztesBildMs = System.GetTickCount();
			return;
		}
		
		MerkeOrte();
		foreach (string name, EV_Massenlage lage : m_mLagen)
		{
			if (!lage.IstVollstaendig())
				return;
		}
		
		// Bis auch die letzte liegt
		m_bFertig = true;
		GetGame().GetCallqueue().CallLater(Pruefe, 8000);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Beginne()
	{
		vector von, bis;
		GetWorld().GetBoundBox(von, bis);
		
		vector hang, dorf, ufer;
		float besterHang = 0;
		int meisteGebaeude = 0;
		float besteUferhoehe = 1000;
		for (int i = 1; i < RASTER; i++)
		{
			for (int k = 1; k < RASTER; k++)
			{
				vector ort = Vector(von[0] + (bis[0] - von[0]) * i / RASTER, 0, von[2] + (bis[2] - von[2]) * k / RASTER);
				ort[1] = GetWorld().GetSurfaceY(ort[0], ort[2]);
				float ueberMeer = ort[1] - GetWorld().GetOceanBaseHeight();
				if (ueberMeer < 0.2)
					continue;
				
				// Um 25 Grad: ein Teil der Fläche ist zu steil
				float neigung = GetNeigung(ort);
				if (ueberMeer > 5 && neigung < 30 && neigung > besterHang)
				{
					besterHang = neigung;
					hang = ort;
				}
				
				if (ueberMeer < besteUferhoehe)
				{
					besteUferhoehe = ueberMeer;
					ufer = ort;
				}
				
				m_iGebaeude = 0;
				GetWorld().QueryEntitiesBySphere(ort, 40, ZaehleGebaeude, null, EQueryEntitiesFlags.STATIC);
				if (m_iGebaeude > meisteGebaeude)
				{
					meisteGebaeude = m_iGebaeude;
					dorf = ort;
				}
			}
		}
		
		EV_Mess.Schreibe(string.Format("GELAENDE hang=%1 grad=%2 dorf=%3 gebaeude=%4 ufer=%5 hoehe=%6", hang, besterHang, dorf, meisteGebaeude, ufer, besteUferhoehe));
		SucheOft("hang", hang);
		SucheOft("dorf", dorf);
		SucheOft("ufer", ufer);
		m_mLagen.Set("hang", EV_Verwundete.SpawneMassenlage(hang, RADIUS_M, ANZAHL));
		m_mLagen.Set("dorf", EV_Verwundete.SpawneMassenlage(dorf, RADIUS_M, ANZAHL));
		m_mLagen.Set("ufer", EV_Verwundete.SpawneMassenlage(ufer, RADIUS_M, ANZAHL));
		SCR_HintManagerComponent.ShowCustomHint("75 Figuren entstehen, das dauert rund eineinhalb Minuten. Fenster offen lassen.", "EV Geländelauf", 60);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nur suchen, nichts erzeugen: 25 Figuren allein finden eine seltene Kante nicht sicher
	protected void SucheOft(string name, vector mitte)
	{
		int anzahl, zuSteil, nass, zuHoch, verdeckt, laengsteMs;
		float steilste = 0;
		array<vector> belegte = {};
		for (int i = 0; i < SUCHEN; i++)
		{
			array<vector> plaetze = {};
			int beginnMs = System.GetTickCount();
			EV_Platzsuche.Finde(mitte, RADIUS_M, ANZAHL, belegte, plaetze);
			laengsteMs = Math.Max(laengsteMs, System.GetTickCount() - beginnMs);
			foreach (vector ort : plaetze)
			{
				anzahl++;
				float neigung = GetNeigungRingsum(ort, null);
				steilste = Math.Max(steilste, neigung);
				if (neigung > 30)
				{
					zuSteil++;
					EV_Mess.Schreibe(string.Format("STEIL %1 neigung=%2 an=%3 ort=%4", name, neigung, m_sSteilsteAn, ort));
				}
				
				if (IstNass(ort))
					nass++;
				
				if (ort[1] - GetWorld().GetSurfaceY(ort[0], ort[2]) > 0.8)
					zuHoch++;
				
				if (GetDarueber(ort, null) != "-")
					verdeckt++;
			}
		}
		
		EV_Mess.Schreibe(string.Format("SUCHE %1 suchen=%2 plaetze=%3 zuSteil=%4 nass=%5 zuHoch=%6 verdeckt=%7 steilste=%8 laengsteMs=%9", name, SUCHEN, anzahl, zuSteil, nass, zuHoch, verdeckt, steilste, laengsteMs));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Mit Absicht andere Richtungen als die Mod, sonst prüft sie sich selbst
	//! \return Grad, die steilste von 24 Richtungen auf 1 m, auch über Mauern, Felsen und Stege
	protected float GetNeigungRingsum(vector ort, IEntity ausser)
	{
		float mitte = GetBoden(ort, ort[1], ausser);
		float groesste = 0;
		m_sSteilsteAn = "-";
		for (int i = 0; i < 24; i++)
		{
			float winkel = (i + 0.5) * Math.PI2 / 24;
			float boden = GetBoden(ort + Vector(Math.Sin(winkel), 0, Math.Cos(winkel)), ort[1], ausser);
			if (Math.AbsFloat(boden - mitte) <= groesste)
				continue;
			
			groesste = Math.AbsFloat(boden - mitte);
			m_sSteilsteAn = "nichts";
			if (m_Getroffen)
				m_sSteilsteAn = m_Getroffen.Type().ToString();
			
			if (m_Getroffen && m_Getroffen.GetPrefabData())
				m_sSteilsteAn += ":" + FilePath.StripPath(m_Getroffen.GetPrefabData().GetPrefabName());
		}
		
		return Math.Atan2(groesste, 1) * Math.RAD2DEG;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Höhe des Bodens, 3 m tiefer, wenn dort keiner ist
	protected float GetBoden(vector ort, float hoehe, IEntity ausser)
	{
		TraceParam strahl = new TraceParam();
		strahl.Flags = TraceFlags.ENTS | TraceFlags.WORLD;
		strahl.Start = Vector(ort[0], hoehe + 1.2, ort[2]);
		strahl.End = Vector(ort[0], hoehe - 3, ort[2]);
		strahl.Exclude = ausser;
		float anteil = GetWorld().TraceMove(strahl, null);
		m_Getroffen = strahl.TraceEnt;
		return hoehe + 1.2 - anteil * 4.2;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Am Platz selbst und einen Meter ringsum
	protected bool IstNass(vector ort)
	{
		if (ChimeraWorldUtils.TryGetWaterSurfaceSimple(GetWorld(), ort))
			return true;
		
		for (int i = 0; i < 24; i++)
		{
			float winkel = (i + 0.5) * Math.PI2 / 24;
			vector rand = ort + Vector(Math.Sin(winkel), 0, Math.Cos(winkel));
			rand[1] = GetBoden(rand, ort[1], null);
			if (ChimeraWorldUtils.TryGetWaterSurfaceSimple(GetWorld(), rand))
				return true;
		}
		
		return false;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Von oben: Trifft der Strahl vorher etwas, liegt der Platz unter einem Dach oder einem Baum
	protected string GetDarueber(vector ort, IEntity ausser)
	{
		TraceParam strahl = new TraceParam();
		strahl.Flags = TraceFlags.ENTS | TraceFlags.WORLD;
		strahl.Start = ort + vector.Up * 30;
		strahl.End = ort + vector.Up * 1.5;
		strahl.Exclude = ausser;
		if (GetWorld().TraceMove(strahl, null) >= 1)
			return "-";
		
		if (strahl.TraceEnt)
			return strahl.TraceEnt.Type().ToString();
		
		return "Gelaende";
	}
	
	//------------------------------------------------------------------------------------------------
	protected bool ZaehleGebaeude(IEntity gefunden)
	{
		if (gefunden.FindComponent(SCR_DestructibleBuildingComponent))
			m_iGebaeude++;
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Grad, aus drei Höhen im Abstand von 1 m
	protected float GetNeigung(vector ort)
	{
		float hoehe = GetWorld().GetSurfaceY(ort[0], ort[2]);
		float dx = GetWorld().GetSurfaceY(ort[0] + 1, ort[2]) - hoehe;
		float dz = GetWorld().GetSurfaceY(ort[0], ort[2] + 1) - hoehe;
		return Math.Atan2(Math.Sqrt(dx * dx + dz * dz), 1) * Math.RAD2DEG;
	}
	
	//------------------------------------------------------------------------------------------------
	protected int ZaehleFiguren()
	{
		int anzahl = 0;
		foreach (string name, EV_Massenlage lage : m_mLagen)
		{
			array<IEntity> figuren = {};
			lage.GetFiguren(figuren);
			anzahl += figuren.Count();
		}
		
		return anzahl;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Wo jede Figur entstanden ist. Liegt sie am Ende woanders, ist sie gerutscht
	protected void MerkeOrte()
	{
		foreach (string name, EV_Massenlage lage : m_mLagen)
		{
			array<IEntity> figuren = {};
			lage.GetFiguren(figuren);
			foreach (IEntity figur : figuren)
			{
				if (!m_mOrte.Contains(figur))
					m_mOrte.Set(figur, figur.GetOrigin());
			}
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Pruefe()
	{
		foreach (string name, EV_Massenlage lage : m_mLagen)
		{
			array<IEntity> figuren = {};
			lage.GetFiguren(figuren);
			foreach (int i, IEntity figur : figuren)
			{
				vector ort = figur.GetOrigin();
				float ueber = ort[1] - GetWorld().GetSurfaceY(ort[0], ort[2]);
				float weg = vector.DistanceXZ(ort, m_mOrte.Get(figur));
				EV_Mess.Schreibe(string.Format("PLATZ %1 nr=%2 wasser=%3 neigung=%4 ueberGelaende=%5 darueber=%6 ort=%7 weg=%8", name, i + 1, IstNass(ort), GetNeigungRingsum(ort, figur).ToString(-1, 1), ueber.ToString(-1, 2), GetDarueber(ort, figur), ort, weg.ToString(-1, 2)));
			}
			
			EV_Mess.Schreibe(string.Format("PLAETZE %1 anzahl=%2", name, figuren.Count()));
		}
		
		EV_Mess.Schreibe("ENDE Gelaende");
		SCR_HintManagerComponent.ShowCustomHint("Fertig. Du kannst mit Esc beenden.", "EV Geländelauf", 600);
	}
}
