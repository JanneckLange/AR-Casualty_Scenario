//------------------------------------------------------------------------------------------------
//! Eine Figur, die noch entsteht oder auf ihren Fall wartet. Steht sie schon in der Welt, ist m_Figur gesetzt
class EV_Neuling
{
	ResourceName m_sPrefab;
	vector m_vOrt;
	float m_fRichtung;              //!< Grad
	ref EV_Verwundung m_Verwundung;
	ref EV_Massenlage m_Lage;       //!< darf leer sein
	
	IEntity m_Figur;                //!< leer, bis sie in der Welt steht
	float m_fBisFallS = EV_Erzeugung.BIS_FALL_S;
	
	//------------------------------------------------------------------------------------------------
	void EV_Neuling(ResourceName prefab, vector ort, EV_Verwundung verwundung, EV_Massenlage lage = null)
	{
		m_sPrefab = prefab;
		m_vOrt = ort;
		m_fRichtung = Math.RandomFloat(0, 360);
		m_Verwundung = verwundung;
		m_Lage = lage;
	}
}

//------------------------------------------------------------------------------------------------
//! Stellt eine Figur in die Welt, so wie der Game Master: stehend und in einer eigenen Gruppe.
//! Ohne Gruppe bliebe ihre KI nach dem Heilen aus. Liegend gesetzte Figuren hängen lange in der Physik
class EV_Erzeugung
{
	static const float BIS_FALL_S = 1; //!< So lange braucht die neue Figur, bis ACE und KI bereit sind
	
	protected static const ResourceName ZIVILIST = "{22E43956740A6794}Prefabs/Characters/Factions/CIV/GenericCivilians/Character_CIV_Randomized.et";
	protected static const ResourceName GRUPPE = "{000CD338713F2B5A}Prefabs/AI/Groups/Group_Base.et";
	protected static const float UEBER_BODEN_M = 0.05;
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] prefab leer = ein zufälliger Zivilist
	//! \return null, wenn das Prefab keine Figur ist
	static IEntity Erzeuge(ResourceName prefab, vector ort, float richtung)
	{
		if (prefab.IsEmpty())
			prefab = ZIVILIST;
		
		vector winkel = Vector(richtung, 0, 0);
		EntitySpawnParams angaben = new EntitySpawnParams();
		angaben.TransformMode = ETransformMode.WORLD;
		Math3D.AnglesToMatrix(winkel, angaben.Transform);
		angaben.Transform[3] = ort + vector.Up * UEBER_BODEN_M;
		
		IEntity figur = GetGame().SpawnEntityPrefabEx(prefab, true, GetGame().GetWorld(), angaben);
		if (!SCR_ChimeraCharacter.Cast(figur))
		{
			if (figur)
				SCR_EntityHelper.DeleteEntityAndChildren(figur);
			
			EV_Log.Warne("Das ist keine Figur, es entsteht kein Verwundeter: " + prefab);
			return null;
		}
		
		NimmInGruppeAuf(figur, angaben);
		return figur;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Immer vor dem Fall: Die Aufnahme schaltet die KI ein, und der Fall schaltet sie wieder aus
	protected static void NimmInGruppeAuf(notnull IEntity figur, notnull EntitySpawnParams angaben)
	{
		SCR_AIGroup gruppe = SCR_AIGroup.Cast(GetGame().SpawnEntityPrefab(Resource.Load(GRUPPE), GetGame().GetWorld(), angaben));
		if (!gruppe)
		{
			EV_Log.Warne("Gruppe nicht erzeugt: Die KI des Verwundeten bleibt nach dem Heilen aus");
			return;
		}
		
		// Sind zu viele KI aktiv, löscht das Spiel Figuren aus weniger wichtigen Gruppen
		gruppe.SetImportance(SCR_EAISpawnImportance.CRITICAL);
		
		FactionAffiliationComponent zugehoerigkeit = FactionAffiliationComponent.Cast(figur.FindComponent(FactionAffiliationComponent));
		if (zugehoerigkeit)
			gruppe.SetFaction(zugehoerigkeit.GetAffiliatedFaction());
		
		if (gruppe.AddAIEntityToGroup(figur))
			return;
		
		SCR_EntityHelper.DeleteEntityAndChildren(gruppe);
		EV_Log.Warne("Figur ohne KI: " + figur.GetPrefabData().GetPrefabName());
	}
}
