//------------------------------------------------------------------------------------------------
//! Weckt pausierte Verwundete, sobald ein Spieler nahe genug ist, und hält die Ereignisse bereit. Läuft nur auf dem Server
//! und nur, solange jemand mit Weckradius pausiert.
class EV_VerwundeteSystem : GameSystem
{
	protected static const float TAKT_S = 0.25;
	
	protected ref array<SCR_CharacterDamageManagerComponent> m_aPausierte = {};
	protected ref ScriptInvokerEntity2 m_OnGeweckt = new ScriptInvokerEntity2();
	protected ref ScriptInvokerEntity m_OnGestorben = new ScriptInvokerEntity();
	protected float m_fSeitTaktS = 0;
	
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
		Enable(!m_aPausierte.IsEmpty());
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
		
		m_fSeitTaktS = 0;
		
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
		
		if (m_aPausierte.IsEmpty())
			Enable(false);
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
