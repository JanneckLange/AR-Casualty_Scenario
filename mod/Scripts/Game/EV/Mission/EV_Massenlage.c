//------------------------------------------------------------------------------------------------
//! Mehrere Verwundete an einem Ort. Die Figuren entstehen nacheinander, eine je Sekunde.
//! Aus Skripten: EV_Verwundete.SpawneMassenlage
class EV_Massenlage
{
	protected vector m_vMitte;
	protected float m_fRadiusM;
	protected int m_iAnzahl;
	protected ref EV_Verteilung m_Verteilung;
	protected ref EV_Ablauf m_Ablauf;
	protected ref array<ResourceName> m_aPrefabs = {};
	
	protected ref array<IEntity> m_aFiguren = {};
	protected int m_iOffen;              //!< so viele kommen noch
	protected bool m_bGeweckt = false;
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] verteilung leer = Voreinstellung aus Vorlagen.conf
	//! \param[in] ablauf leer = Pause, bis ein Spieler auf 5 m herankommt
	//! \param[in] prefabs leer = Zivilisten, sonst wird je Figur eines gewürfelt
	void EV_Massenlage(vector mitte, float radiusM, int anzahl, EV_Verteilung verteilung = null, EV_Ablauf ablauf = null, array<ResourceName> prefabs = null)
	{
		m_vMitte = mitte;
		m_fRadiusM = Math.Max(radiusM, 1);
		m_iAnzahl = Math.Max(anzahl, 0);
		m_iOffen = m_iAnzahl;
		
		// Kopien: Gelesen wird erst beim Erzeugen, bis dahin kann der Aufrufer seine Objekte für die nächste Lage ändern
		if (verteilung)
			m_Verteilung = verteilung.Kopiere();
		else
			m_Verteilung = EV_Verteilung.Standard();
		
		if (ablauf)
			m_Ablauf = ablauf.Kopiere();
		else
			m_Ablauf = EV_Ablauf.Standard();
		
		if (prefabs)
			m_aPrefabs.Copy(prefabs);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Was schon in der Welt steht. Die Liste wächst, bis IstVollstaendig true liefert
	void GetFiguren(notnull out array<IEntity> figuren)
	{
		figuren.Clear();
		foreach (IEntity figur : m_aFiguren)
		{
			if (figur)
				figuren.Insert(figur);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	bool IstVollstaendig()
	{
		return m_iOffen < 1;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Beendet die Pause bei allen, auch bei denen, die erst noch entstehen
	void Wecke()
	{
		m_bGeweckt = true;
		foreach (IEntity figur : m_aFiguren)
		{
			EV_Verwundete.Wecke(figur);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	bool IstGeweckt()
	{
		return m_bGeweckt;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Vom System gerufen, sobald das Spiel läuft: Plätze suchen, auf die gefundenen verteilen, einreihen
	void Beginne(notnull EV_VerwundeteSystem system)
	{
		array<vector> plaetze = {};
		array<vector> belegte = {};
		system.GetErwarteteOrte(belegte);
		EV_Platzsuche.Finde(m_vMitte, m_fRadiusM, m_iAnzahl, belegte, plaetze);
		if (plaetze.Count() < m_iAnzahl)
			EV_Log.Warne(string.Format("Massenlage bei %1: nur %2 von %3 Verwundeten haben Platz. Den Radius größer wählen", m_vMitte, plaetze.Count(), m_iAnzahl));
		
		array<EV_Vorlage> faelle = {};
		m_Verteilung.Verteile(plaetze.Count(), faelle);
		m_iOffen = faelle.Count();
		
		foreach (int i, EV_Vorlage fall : faelle)
		{
			EV_Verwundung verwundung = EV_Verwundung.AusFall(fall);
			m_Ablauf.WendeAn(verwundung);
			system.ErzeugeSpaeter(new EV_Neuling(WaehlePrefab(), plaetze[i], verwundung, this));
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] figur leer, wenn sie nicht entstehen konnte
	void NimmAuf(IEntity figur)
	{
		m_iOffen--;
		if (figur)
			m_aFiguren.Insert(figur);
	}
	
	//------------------------------------------------------------------------------------------------
	protected ResourceName WaehlePrefab()
	{
		if (m_aPrefabs.IsEmpty())
			return ResourceName.Empty;
		
		return m_aPrefabs[Math.RandomInt(0, m_aPrefabs.Count())];
	}
}
