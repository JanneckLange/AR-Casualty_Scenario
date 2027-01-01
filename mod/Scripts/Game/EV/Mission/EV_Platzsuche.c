//------------------------------------------------------------------------------------------------
//! Sucht freie Plätze für eine Massenlage: nicht im Wasser, nicht in oder auf Gebäuden und Fahrzeugen, nicht am Steilhang
class EV_Platzsuche
{
	protected static const float ABSTAND_M = 2;
	protected static const int VERSUCHE_JE_PLATZ = 40;
	protected static const float TRACE_M = 30;             //!< höher als Häuser, sonst beginnt die Suche unter dem Dach
	protected static const float UEBER_GELAENDE_MAX_M = 0.8;
	protected static const float HANG_MIN = 0.866;         //!< Kosinus von 30 Grad
	protected static const float KOERPER_RADIUS_M = 0.8;   //!< die Figur liegt später
	protected static const float KOERPER_HOEHE_M = 2;
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] belegte Orte, an denen noch jemand entsteht. Wer schon dasteht, fällt beim Abtasten auf
	//! \param[out] plaetze höchstens so viele wie verlangt, weniger, wenn kein Platz mehr ist
	static void Finde(vector mitte, float radiusM, int anzahl, notnull array<vector> belegte, notnull out array<vector> plaetze)
	{
		plaetze.Clear();
		BaseWorld welt = GetGame().GetWorld();
		
		int versuche = anzahl * VERSUCHE_JE_PLATZ;
		for (int i = 0; i < versuche; i++)
		{
			if (plaetze.Count() >= anzahl)
				return;
			
			vector ort = SCR_Math2D.GenerateRandomPointInRadius(0, radiusM, mitte);
			if (HatAbstand(ort, plaetze) && HatAbstand(ort, belegte) && StelleAufBoden(welt, ort))
				plaetze.Insert(ort);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected static bool HatAbstand(vector ort, notnull array<vector> plaetze)
	{
		foreach (vector platz : plaetze)
		{
			if (vector.DistanceSqXZ(ort, platz) < ABSTAND_M * ABSTAND_M)
				return false;
		}
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[inout] ort bekommt die Höhe des Bodens
	//! \return false, wenn dort niemand liegen kann
	protected static bool StelleAufBoden(notnull BaseWorld welt, inout vector ort)
	{
		float gelaende = welt.GetSurfaceY(ort[0], ort[2]);
		ort[1] = gelaende;
		if (ChimeraWorldUtils.TryGetWaterSurfaceSimple(welt, ort))
			return false;
		
		TraceParam strahl = new TraceParam();
		strahl.Flags = TraceFlags.ENTS | TraceFlags.OCEAN | TraceFlags.WORLD;
		strahl.Start = ort + vector.Up * TRACE_M;
		strahl.End = ort - vector.Up * TRACE_M;
		float anteil = welt.TraceMove(strahl, null);
		if (anteil >= 1)
			return false;
		
		float boden = strahl.Start[1] - anteil * 2 * TRACE_M;
		if (boden - gelaende > UEBER_GELAENDE_MAX_M || strahl.TraceNorm[1] < HANG_MIN)
			return false;
		
		ort[1] = Math.Max(boden, gelaende);
		vector mitte = ort + vector.Up * (KOERPER_HOEHE_M * 0.5 + 0.05);
		return SCR_WorldTools.TraceCilinderUtil(mitte, KOERPER_RADIUS_M, KOERPER_HOEHE_M, TraceFlags.ENTS | TraceFlags.OCEAN, welt);
	}
}
