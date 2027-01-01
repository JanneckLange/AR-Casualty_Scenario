//------------------------------------------------------------------------------------------------
//! Weckt pausierte Verwundete, sobald ein Spieler nahe genug ist, zeichnet den Verlauf der übrigen auf und hält die Ereignisse bereit.
//! Dazu die Warteschlange für neue Figuren: erst wenn das Spiel läuft, eine je Sekunde, über alle Marker und Skripte zusammen.
//! Läuft nur auf dem Server und nur, solange eine dieser Listen nicht leer ist.
class EV_VerwundeteSystem : GameSystem
{
	protected static const float TAKT_S = 0.25;
	protected static const float ZWISCHEN_FIGUREN_S = 1;
	protected static const float WELT_BEREIT_MS = 2000; //!< Vorher ist die KI-Welt nicht sicher bereit
	
	protected ref array<SCR_CharacterDamageManagerComponent> m_aPausierte = {};
	protected ref array<SCR_CharacterDamageManagerComponent> m_aAufgezeichnete = {};
	protected ref ScriptInvokerEntity2 m_OnGeweckt = new ScriptInvokerEntity2();
	protected ref ScriptInvokerEntity m_OnGestorben = new ScriptInvokerEntity();
	protected float m_fSeitTaktS = 0;
	
	protected ref array<EV_Marker> m_aMarker = {};             //!< haben noch nicht begonnen
	protected ref array<ref EV_Massenlage> m_aLagen = {};      //!< haben noch nicht begonnen
	protected ref array<ref EV_Neuling> m_aErwartete = {};     //!< entstehen noch
	protected ref array<ref EV_Neuling> m_aNeulinge = {};      //!< stehen in der Welt und warten auf ihren Fall
	protected float m_fBisNaechsterS = 0;
	
	//------------------------------------------------------------------------------------------------
	override static void InitInfo(WorldSystemInfo outInfo)
	{
		super.InitInfo(outInfo);
		outInfo.SetAbstract(false)
			.SetUnique(true)
			.SetLocation(WorldSystemLocation.Server)
			.AddPoint(WorldSystemPoint.Frame);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return null auf Clients und solange keine Welt läuft
	static EV_VerwundeteSystem GetInstance()
	{
		ChimeraWorld welt = GetGame().GetWorld();
		if (!welt)
			return null;
		
		return EV_VerwundeteSystem.Cast(welt.FindSystem(EV_VerwundeteSystem));
	}
	
	//------------------------------------------------------------------------------------------------
	override bool ShouldBePaused()
	{
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void OnInit()
	{
		Enable(IstNoetig());
	}
	
	//------------------------------------------------------------------------------------------------
	protected bool IstNoetig()
	{
		return !m_aPausierte.IsEmpty() || !m_aAufgezeichnete.IsEmpty() || IstNachwuchsOffen();
	}
	
	//------------------------------------------------------------------------------------------------
	protected bool IstNachwuchsOffen()
	{
		return !m_aMarker.IsEmpty() || !m_aLagen.IsEmpty() || !m_aErwartete.IsEmpty() || !m_aNeulinge.IsEmpty();
	}
	
	//------------------------------------------------------------------------------------------------
	void MeldeMarker(notnull EV_Marker marker)
	{
		m_aMarker.Insert(marker);
		Enable(true);
	}
	
	//------------------------------------------------------------------------------------------------
	void BeginneSpaeter(notnull EV_Massenlage lage)
	{
		m_aLagen.Insert(lage);
		Enable(true);
	}
	
	//------------------------------------------------------------------------------------------------
	void ErzeugeSpaeter(notnull EV_Neuling neuling)
	{
		m_aErwartete.Insert(neuling);
		Enable(true);
	}
	
	//------------------------------------------------------------------------------------------------
	void GetErwarteteOrte(notnull out array<vector> orte)
	{
		orte.Clear();
		foreach (EV_Neuling neuling : m_aErwartete)
		{
			orte.Insert(neuling.m_vOrt);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] neuling seine Figur steht schon in der Welt
	void VerwundeSpaeter(notnull EV_Neuling neuling)
	{
		m_aNeulinge.Insert(neuling);
		Enable(true);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Abmelden ist nicht nötig: Wer nicht mehr pausiert, fällt beim nächsten Takt heraus
	void MeldeAn(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		if (!m_aPausierte.Contains(verwaltung))
			m_aPausierte.Insert(verwaltung);
		
		if (!IsEnabled())
			Enable(true);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Auch hier ohne Abmelden: Wer geheilt oder tot ist, fällt beim nächsten Takt heraus
	void ZeichneAuf(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		if (!m_aAufgezeichnete.Contains(verwaltung))
			m_aAufgezeichnete.Insert(verwaltung);
		
		if (!IsEnabled())
			Enable(true);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Parameter: Verwundeter, wer ihn geweckt hat (null, wenn es ein Skript war)
	ScriptInvokerEntity2 GetOnGeweckt()
	{
		return m_OnGeweckt;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Parameter: Verwundeter. Als Tote gesetzte Figuren melden sich nicht
	ScriptInvokerEntity GetOnGestorben()
	{
		return m_OnGestorben;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void OnUpdatePoint(WorldUpdatePointArgs args)
	{
		m_fSeitTaktS += args.GetTimeSliceSeconds();
		if (m_fSeitTaktS < TAKT_S)
			return;
		
		float dauerS = m_fSeitTaktS;
		m_fSeitTaktS = 0;
		
		if (IstNachwuchsOffen() && IstSpielGestartet())
			BearbeiteNachwuchs(dauerS);
		
		NimmVerlaufAuf(dauerS);
		
		if (!m_aPausierte.IsEmpty())
			WeckeNahe();
		
		if (!IstNoetig())
			Enable(false);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Welten ohne Spielmodus haben keinen Start, auf den zu warten wäre
	protected bool IstSpielGestartet()
	{
		if (GetGame().GetWorld().GetWorldTime() < WELT_BEREIT_MS)
			return false;
		
		SCR_BaseGameMode spielmodus = SCR_BaseGameMode.Cast(GetGame().GetGameMode());
		return !spielmodus || spielmodus.IsRunning();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BearbeiteNachwuchs(float dauerS)
	{
		BeginneMarker();
		
		array<ref EV_Massenlage> lagen = m_aLagen;
		m_aLagen = {};
		foreach (EV_Massenlage lage : lagen)
		{
			lage.Beginne(this);
		}
		
		VerwundeNeulinge(dauerS);
		ErzeugeNaechsten(dauerS);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BeginneMarker()
	{
		array<EV_Marker> marker = m_aMarker;
		m_aMarker = {};
		foreach (EV_Marker einer : marker)
		{
			if (einer)
				einer.Beginne(this);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void VerwundeNeulinge(float dauerS)
	{
		for (int i = m_aNeulinge.Count() - 1; i >= 0; i--)
		{
			EV_Neuling neuling = m_aNeulinge[i];
			neuling.m_fBisFallS -= dauerS;
			if (neuling.m_fBisFallS > 0)
				continue;
			
			m_aNeulinge.Remove(i);
			if (neuling.m_Lage && neuling.m_Lage.IstGeweckt())
			{
				neuling.m_Verwundung.m_bPause = false;
				neuling.m_Verwundung.m_fEinrechnenS = EV_Verwundung.EINRECHNEN_OHNE_PAUSE_S;
			}
			
			// Hat inzwischen jemand anderes einen Fall gesetzt, gilt der
			if (!EV_Verwundete.IstVerwundeter(neuling.m_Figur))
				EV_Verwundete.Setze(neuling.m_Figur, neuling.m_Verwundung);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void ErzeugeNaechsten(float dauerS)
	{
		// Nach einer Lücke nichts nachholen, sonst entstünden mehrere kurz hintereinander
		m_fBisNaechsterS = Math.Max(m_fBisNaechsterS - dauerS, -TAKT_S);
		if (m_aErwartete.IsEmpty() || m_fBisNaechsterS > 0)
			return;
		
		m_fBisNaechsterS += ZWISCHEN_FIGUREN_S;
		
		EV_Neuling neuling = m_aErwartete[0];
		m_aErwartete.RemoveOrdered(0);
		neuling.m_Figur = EV_Erzeugung.Erzeuge(neuling.m_sPrefab, neuling.m_vOrt, neuling.m_fRichtung);
		if (neuling.m_Figur)
			m_aNeulinge.Insert(neuling);
		
		if (neuling.m_Lage)
			neuling.m_Lage.NimmAuf(neuling.m_Figur);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void NimmVerlaufAuf(float dauerS)
	{
		for (int i = m_aAufgezeichnete.Count() - 1; i >= 0; i--)
		{
			SCR_CharacterDamageManagerComponent verwaltung = m_aAufgezeichnete[i];
			EV_Verlauf verlauf;
			if (verwaltung)
				verlauf = verwaltung.EV_GetVerlauf();
			
			if (!verlauf || verlauf.IstBeendet())
				m_aAufgezeichnete.Remove(i);
			else if (verwaltung.EV_GetZeitfaktor() > 0)
				verlauf.Zaehle(verwaltung, dauerS);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void WeckeNahe()
	{
		array<IEntity> spieler = {};
		array<vector> orte = {};
		SammleSpieler(spieler, orte);
		
		for (int i = m_aPausierte.Count() - 1; i >= 0; i--)
		{
			SCR_CharacterDamageManagerComponent verwaltung = m_aPausierte[i];
			if (!verwaltung || !verwaltung.EV_WartetAufSpieler())
			{
				m_aPausierte.Remove(i);
				continue;
			}
			
			// Erst fertig einrechnen, sonst stimmen Puls und Druck beim Auffinden nicht
			if (verwaltung.EV_IstBeimEinrechnen())
				continue;
			
			int naher = FindeNahen(verwaltung, orte);
			if (naher >= 0)
				verwaltung.EV_Wecke(spieler[naher]);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nur wer lebt und wach ist. Verwundete Spieler zählen erst wieder, wenn sie versorgt sind: Sonst wecken zwei sich gegenseitig
	protected void SammleSpieler(notnull array<IEntity> spieler, notnull array<vector> orte)
	{
		PlayerManager verzeichnis = GetGame().GetPlayerManager();
		array<int> nummern = {};
		verzeichnis.GetPlayers(nummern);
		
		foreach (int nummer : nummern)
		{
			SCR_ChimeraCharacter figur = SCR_ChimeraCharacter.Cast(verzeichnis.GetPlayerControlledEntity(nummer));
			if (!figur)
				continue;
			
			CharacterControllerComponent steuerung = figur.GetCharacterController();
			if (!steuerung || steuerung.GetLifeState() != ECharacterLifeState.ALIVE)
				continue;
			
			SCR_CharacterDamageManagerComponent verwaltung = SCR_CharacterDamageManagerComponent.Cast(figur.GetDamageManager());
			if (verwaltung && verwaltung.EV_IstVerwundeter() && (verwaltung.EV_GetZeitfaktor() == 0 || verwaltung.IsBleeding()))
				continue;
			
			spieler.Insert(figur);
			orte.Insert(GetOrt(figur));
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Stelle in der Liste oder -1
	protected int FindeNahen(notnull SCR_CharacterDamageManagerComponent verwaltung, notnull array<vector> orte)
	{
		vector ort = GetOrt(verwaltung.GetOwner());
		float radius = verwaltung.EV_GetWeckRadius();
		
		foreach (int i, vector anderer : orte)
		{
			if (vector.DistanceSq(ort, anderer) <= radius * radius)
				return i;
		}
		
		return -1;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Auch in Fahrzeugen der Ort in der Welt
	protected vector GetOrt(notnull IEntity figur)
	{
		vector lage[4];
		figur.GetWorldTransform(lage);
		return lage[3];
	}
}
