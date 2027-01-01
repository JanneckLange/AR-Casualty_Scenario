//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseContainerCustomTitleField("m_sKennung")]
class EV_Fallanteil
{
	[Attribute("", UIWidgets.EditBox, "Kennung des Falls aus Vorlagen.conf, zum Beispiel T1_Oberschenkel")]
	string m_sKennung;
	
	[Attribute("1", UIWidgets.EditBox, "Anteil, zählt in dieselbe Summe wie die Klassen", "0 1000 1")]
	int m_iAnteil;
}

//------------------------------------------------------------------------------------------------
//! Wie sich die Fälle auf mehrere Figuren verteilen. Die Anteile werden genau eingehalten, gewürfelt wird nur, wer was bekommt.
//! In Skripten mit Standard() beginnen, ein leeres Objekt hat keine Anteile
[BaseContainerProps()]
class EV_Verteilung
{
	protected static const int ANTEIL_MAX = 1000;
	protected static const ref array<int> ANTEILE_STANDARD = {4, 6, 10, 2, 3}; //!< Reihenfolge wie EV_ESichtungsklasse
	
	[Attribute("4", UIWidgets.EditBox, "Anteil SK I, sofort behandeln (T1)", "0 1000 1")]
	int m_iT1;
	
	[Attribute("6", UIWidgets.EditBox, "Anteil SK II, dringend (T2)", "0 1000 1")]
	int m_iT2;
	
	[Attribute("10", UIWidgets.EditBox, "Anteil SK III, kann warten (T3)", "0 1000 1")]
	int m_iT3;
	
	[Attribute("2", UIWidgets.EditBox, "Anteil SK IV, abwartend (T4)", "0 1000 1")]
	int m_iT4;
	
	[Attribute("3", UIWidgets.EditBox, "Anteil Tote", "0 1000 1")]
	int m_iTote;
	
	[Attribute(desc: "Bestimmte Fälle zusätzlich zu den Klassen")]
	ref array<ref EV_Fallanteil> m_aEinzelne;
	
	//------------------------------------------------------------------------------------------------
	//! Die Voreinstellung aus Configs/EV/Vorlagen.conf, als eigene Kopie zum Ändern
	static EV_Verteilung Standard()
	{
		EV_VorlagenListe liste = EV_VorlagenListe.GetInstance();
		if (liste && liste.GetVerteilung())
			return liste.GetVerteilung().Kopiere();
		
		EV_Verteilung ersatz = new EV_Verteilung();
		ersatz.m_aEinzelne = {};
		ersatz.SetzeAnteile(ANTEILE_STANDARD);
		return ersatz;
	}
	
	//------------------------------------------------------------------------------------------------
	EV_Verteilung Kopiere()
	{
		EV_Verteilung kopie = new EV_Verteilung();
		kopie.m_aEinzelne = {};
		kopie.SetzeAnteile(GetAnteile());
		if (!m_aEinzelne)
			return kopie;
		
		foreach (EV_Fallanteil einzelner : m_aEinzelne)
		{
			EV_Fallanteil neuer = new EV_Fallanteil();
			neuer.m_sKennung = einzelner.m_sKennung;
			neuer.m_iAnteil = einzelner.m_iAnteil;
			kopie.m_aEinzelne.Insert(neuer);
		}
		
		return kopie;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[out] faelle ein Fall je Figur, schon gemischt. Leer, wenn nichts zu verteilen ist
	void Verteile(int anzahl, notnull out array<EV_Vorlage> faelle)
	{
		faelle.Clear();
		
		array<ref array<EV_Vorlage>> toepfe = {};
		array<int> zahlen = {};
		if (!Rechne(anzahl, toepfe, zahlen))
			return;
		
		foreach (int i, int zahl : zahlen)
		{
			array<EV_Vorlage> topf = toepfe[i];
			Mische(topf);
			
			for (int nr = 0; nr < zahl; nr++)
			{
				int stelle = nr % topf.Count();
				faelle.Insert(topf[stelle]);
			}
		}
		
		Mische(faelle);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[out] jeKlasse wie viele Figuren welche Klasse bekommen, Reihenfolge wie EV_ESichtungsklasse
	void Zaehle(int anzahl, notnull out array<int> jeKlasse)
	{
		jeKlasse.Clear();
		for (int klasse = 0; klasse <= EV_ESichtungsklasse.TOT; klasse++)
		{
			jeKlasse.Insert(0);
		}
		
		array<ref array<EV_Vorlage>> toepfe = {};
		array<int> zahlen = {};
		if (!Rechne(anzahl, toepfe, zahlen))
			return;
		
		foreach (int i, int zahl : zahlen)
		{
			if (zahl < 1)
				continue;
			
			array<EV_Vorlage> topf = toepfe[i];
			int stelle = topf[0].m_eKlasse;
			jeKlasse[stelle] = jeKlasse[stelle] + zahl;
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! Teilt genau auf: abrunden, was fehlt bekommen die mit dem größten Rest, bei Gleichstand der vordere.
	//! Nachgerechnet in werkzeug/modell/verteilung.mjs
	//! \return false, wenn alle Anteile 0 sind
	static bool Teile(int anzahl, notnull array<int> anteile, notnull out array<int> zahlen)
	{
		zahlen.Clear();
		array<int> gueltige = {};
		int summe = 0;
		foreach (int anteil : anteile)
		{
			int gueltiger = Math.ClampInt(anteil, 0, ANTEIL_MAX);
			gueltige.Insert(gueltiger);
			summe += gueltiger;
		}
		
		if (summe < 1)
			return false;
		
		array<int> reste = {};
		int offen = anzahl;
		foreach (int faktor : gueltige)
		{
			int produkt = faktor * anzahl;
			int rest = produkt % summe;
			int zahl = (produkt - rest) / summe;
			zahlen.Insert(zahl);
			reste.Insert(rest);
			offen -= zahl;
		}
		
		for (; offen > 0; offen--)
		{
			int groesster = 0;
			for (int stelle = 1; stelle < reste.Count(); stelle++)
			{
				if (reste[stelle] > reste[groesster])
					groesster = stelle;
			}
			
			zahlen[groesster] = zahlen[groesster] + 1;
			reste[groesster] = -1;
		}
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Je Klasse und je einzelnem Fall ein Topf mit Vorlagen und die Zahl, wie oft daraus gezogen wird
	protected bool Rechne(int anzahl, notnull array<ref array<EV_Vorlage>> toepfe, notnull array<int> zahlen)
	{
		EV_VorlagenListe liste = EV_VorlagenListe.GetInstance();
		if (!liste || anzahl < 1)
			return false;
		
		array<EV_Vorlage> vorlagen = {};
		liste.GetVorlagen(vorlagen);
		array<int> anteile = GetAnteile();
		
		for (int klasse = 0; klasse <= EV_ESichtungsklasse.TOT; klasse++)
		{
			array<EV_Vorlage> topf = {};
			foreach (EV_Vorlage vorlage : vorlagen)
			{
				if (vorlage.m_eKlasse == klasse)
					topf.Insert(vorlage);
			}
			
			if (topf.IsEmpty() && anteile[klasse] > 0)
			{
				EV_Log.Warne(string.Format("Verteilung: keine Vorlage mit Klasse %1, der Anteil entfällt", typename.EnumToString(EV_ESichtungsklasse, klasse)));
				anteile[klasse] = 0;
			}
			
			toepfe.Insert(topf);
		}
		
		if (m_aEinzelne)
		{
			foreach (EV_Fallanteil einzelner : m_aEinzelne)
			{
				EV_Vorlage fall = liste.Finde(einzelner.m_sKennung);
				if (!fall)
				{
					EV_Log.Warne(string.Format("Verteilung: Vorlage '%1' gibt es nicht, der Anteil entfällt", einzelner.m_sKennung));
					continue;
				}
				
				array<EV_Vorlage> eigener = {fall};
				toepfe.Insert(eigener);
				anteile.Insert(einzelner.m_iAnteil);
			}
		}
		
		if (Teile(anzahl, anteile, zahlen))
			return true;
		
		EV_Log.Warne("Verteilung: alle Anteile sind 0, niemand wird verwundet");
		return false;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Neue Liste, Reihenfolge wie EV_ESichtungsklasse
	protected array<int> GetAnteile()
	{
		array<int> anteile = {m_iT1, m_iT2, m_iT3, m_iT4, m_iTote};
		return anteile;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SetzeAnteile(notnull array<int> anteile)
	{
		m_iT1 = anteile[0];
		m_iT2 = anteile[1];
		m_iT3 = anteile[2];
		m_iT4 = anteile[3];
		m_iTote = anteile[4];
	}
	
	//------------------------------------------------------------------------------------------------
	protected static void Mische(notnull array<EV_Vorlage> liste)
	{
		for (int i = liste.Count() - 1; i > 0; i--)
		{
			int anderer = Math.RandomInt(0, i + 1);
			EV_Vorlage gemerkt = liste[i];
			liste[i] = liste[anderer];
			liste[anderer] = gemerkt;
		}
	}
}
