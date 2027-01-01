//------------------------------------------------------------------------------------------------
//! Zeichnet Linien und Flächen auf ein CanvasWidget. Maße und Farben wie bei den übrigen Widgets und im Entwurf, umgerechnet wird hier
class EV_Zeichner
{
	protected static const int KREIS_ECKEN = 16;
	
	protected CanvasWidget m_wCanvas;
	protected ref array<ref CanvasWidgetCommand> m_aBefehle = {}; //!< Das Widget merkt sich nur einen Zeiger darauf
	protected float m_fMassstab = 1;
	
	// Nur für Bilder, die in eigenen Maßen gezeichnet werden
	protected float m_fUrsprungX = 0;
	protected float m_fUrsprungY = 0;
	protected float m_fFaktor = 1;
	
	//------------------------------------------------------------------------------------------------
	void EV_Zeichner(notnull CanvasWidget canvas)
	{
		m_wCanvas = canvas;
	}
	
	//------------------------------------------------------------------------------------------------
	CanvasWidget GetWidget()
	{
		return m_wCanvas;
	}
	
	//------------------------------------------------------------------------------------------------
	void Beginne()
	{
		m_aBefehle.Clear();
		m_fMassstab = m_wCanvas.GetWorkspace().DPIScale(1);
		SetzeUrsprung();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Gilt für alles danach. Ohne Angaben wieder wie am Anfang
	void SetzeUrsprung(float x = 0, float y = 0, float faktor = 1)
	{
		m_fUrsprungX = x;
		m_fUrsprungY = y;
		m_fFaktor = faktor;
	}
	
	//------------------------------------------------------------------------------------------------
	void Zeige()
	{
		m_wCanvas.SetDrawCommands(m_aBefehle);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] punkte x und y abwechselnd
	void Linie(notnull array<float> punkte, int farbe, float breite)
	{
		if (punkte.Count() < 4)
			return;
		
		LineDrawCommand linie = new LineDrawCommand();
		linie.m_iColor = GetLineareFarbe(farbe);
		linie.m_fWidth = breite * m_fFaktor * m_fMassstab;
		linie.m_Vertices = Skaliere(punkte);
		m_aBefehle.Insert(linie);
	}
	
	//------------------------------------------------------------------------------------------------
	void Gestrichelt(float vonX, float vonY, float bisX, float bisY, int farbe, float breite)
	{
		float laenge = Math.Max(Math.AbsFloat(bisX - vonX), Math.AbsFloat(bisY - vonY));
		if (laenge <= 0)
			return;
		
		float schrittX = (bisX - vonX) / laenge;
		float schrittY = (bisY - vonY) / laenge;
		for (float ab = 0; ab < laenge; ab += 5)
		{
			float bis = Math.Min(ab + 3, laenge);
			Linie({vonX + schrittX * ab, vonY + schrittY * ab, vonX + schrittX * bis, vonY + schrittY * bis}, farbe, breite);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nur der Rand
	void GestrichelterRahmen(float x, float y, float breite, float hoehe, int farbe)
	{
		Gestrichelt(x, y, x + breite, y, farbe, 1);
		Gestrichelt(x, y + hoehe, x + breite, y + hoehe, farbe, 1);
		Gestrichelt(x, y, x, y + hoehe, farbe, 1);
		Gestrichelt(x + breite, y, x + breite, y + hoehe, farbe, 1);
	}
	
	//------------------------------------------------------------------------------------------------
	void Rechteck(float x, float y, float breite, float hoehe, int farbe)
	{
		Vieleck({x, y, x + breite, y, x + breite, y + hoehe, x, y + hoehe}, farbe);
	}
	
	//------------------------------------------------------------------------------------------------
	void Kreis(float x, float y, float radius, int farbe)
	{
		array<float> punkte = {};
		for (int i = 0; i < KREIS_ECKEN; i++)
		{
			float winkel = Math.PI2 * i / KREIS_ECKEN;
			punkte.Insert(x + radius * Math.Cos(winkel));
			punkte.Insert(y + radius * Math.Sin(winkel));
		}
		
		Vieleck(punkte, farbe);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nur ohne Einbuchtungen, sonst Band nehmen
	void Vieleck(notnull array<float> punkte, int farbe)
	{
		PolygonDrawCommand vieleck = new PolygonDrawCommand();
		vieleck.m_iColor = GetLineareFarbe(farbe);
		vieleck.m_Vertices = Skaliere(punkte);
		m_aBefehle.Insert(vieleck);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Fläche zwischen zwei Linien mit gleich vielen Punkten
	void Band(notnull array<float> oben, notnull array<float> unten, int farbe)
	{
		// Ein einzelner Stand ergibt noch keine Fläche
		if (oben.Count() < 4)
			return;
		
		TriMeshDrawCommand band = new TriMeshDrawCommand();
		band.m_iColor = GetLineareFarbe(farbe);
		band.m_Vertices = Skaliere(oben);
		band.m_Vertices.InsertAll(Skaliere(unten));
		band.m_Indices = {};
		
		int anzahl = oben.Count() / 2;
		for (int i = 0; i < anzahl - 1; i++)
		{
			band.m_Indices.Insert(i);
			band.m_Indices.Insert(i + 1);
			band.m_Indices.Insert(anzahl + i);
			band.m_Indices.Insert(i + 1);
			band.m_Indices.Insert(anzahl + i + 1);
			band.m_Indices.Insert(anzahl + i);
		}
		
		m_aBefehle.Insert(band);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Das Spiel erwartet lineare Farben, sonst wird alles zu hell
	protected int GetLineareFarbe(int farbe)
	{
		return Color.FromIntSRGB(farbe).PackToInt();
	}
	
	//------------------------------------------------------------------------------------------------
	protected array<float> Skaliere(notnull array<float> punkte)
	{
		array<float> skaliert = {};
		foreach (int i, float wert : punkte)
		{
			float ursprung = m_fUrsprungX;
			if (i & 1)
				ursprung = m_fUrsprungY;
			
			skaliert.Insert((ursprung + wert * m_fFaktor) * m_fMassstab);
		}
		
		return skaliert;
	}
}
