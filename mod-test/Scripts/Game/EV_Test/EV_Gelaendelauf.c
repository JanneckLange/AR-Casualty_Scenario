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
	
	protected ref map<string, ref EV_Massenlage> m_mLagen = new map<string, ref EV_Massenlage>();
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
		
		m_iLetztesBildMs = jetztMs;
		float jetzt = GetWorld().GetWorldTime() / 1000;
		if (m_bFertig || jetzt < m_fNaechster || !GetGame().InPlayMode() || !Replication.IsServer())
			return;
		
		m_fNaechster = jetzt + 2;
		if (!m_bBegonnen)
		{
			m_bBegonnen = true;
			Beginne();
			m_iLetztesBildMs = System.GetTickCount();
			return;
		}
		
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
		m_mLagen.Set("hang", EV_Verwundete.SpawneMassenlage(hang, RADIUS_M, ANZAHL));
		m_mLagen.Set("dorf", EV_Verwundete.SpawneMassenlage(dorf, RADIUS_M, ANZAHL));
		m_mLagen.Set("ufer", EV_Verwundete.SpawneMassenlage(ufer, RADIUS_M, ANZAHL));
		SCR_HintManagerComponent.ShowCustomHint("75 Figuren entstehen, das dauert rund eineinhalb Minuten. Fenster offen lassen.", "EV Geländelauf", 60);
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
	protected void Pruefe()
	{
		foreach (string name, EV_Massenlage lage : m_mLagen)
		{
			array<IEntity> figuren = {};
			lage.GetFiguren(figuren);
			foreach (int i, IEntity figur : figuren)
			{
				vector ort = figur.GetOrigin();
				float boden = GetWorld().GetSurfaceY(ort[0], ort[2]);
				
				// Von oben: Trifft der Strahl vor der Figur etwas, liegt sie unter einem Dach oder einem Baum
				TraceParam strahl = new TraceParam();
				strahl.Flags = TraceFlags.ENTS | TraceFlags.WORLD;
				strahl.Start = ort + vector.Up * 30;
				strahl.End = ort + vector.Up * 1.5;
				strahl.Exclude = figur;
				float frei = GetWorld().TraceMove(strahl, null);
				string darueber = "-";
				if (frei < 1 && strahl.TraceEnt)
					darueber = strahl.TraceEnt.Type().ToString();
				
				EV_Mess.Schreibe(string.Format("PLATZ %1 nr=%2 wasser=%3 neigung=%4 ueberGelaende=%5 darueber=%6 ort=%7", name, i + 1, ChimeraWorldUtils.TryGetWaterSurfaceSimple(GetWorld(), ort), GetNeigung(ort).ToString(-1, 1), (ort[1] - boden).ToString(-1, 2), darueber, ort));
			}
			
			EV_Mess.Schreibe(string.Format("PLAETZE %1 anzahl=%2", name, figuren.Count()));
		}
		
		EV_Mess.Schreibe("ENDE Gelaende");
		SCR_HintManagerComponent.ShowCustomHint("Fertig. Du kannst mit Esc beenden.", "EV Geländelauf", 600);
	}
}
