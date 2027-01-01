//------------------------------------------------------------------------------------------------
//! Gemeinsames der Szenario-Aktionen: sucht das Ziel. Erlaubt sind Figuren, Gruppen, Slots, Layer, unsere Marker und Listen davon.
//! Die Sanitätsaktion des Spiels nimmt nur genau eine Figur, deshalb stehen unsere Aktionen daneben
[BaseContainerProps(), SCR_ContainerActionTitle()]
class EV_SzenarioAktion : SCR_ScenarioFrameworkActionBase
{
	protected static const int TIEFE_MAX = 6; //!< Area, Layer, Layer, Slot, Gruppe, Figur
	
	[Attribute(desc: "Ziel: Figur, Gruppe, Slot, Layer, einer unserer Marker oder eine Liste davon. Leer: der Slot oder Layer, an dem die Aktion hängt. An einem Auslöser muss es ausgefüllt sein, und die Aktion gehört dort in Trigger Actions: Activation Actions laufen schon beim Laden")]
	ref SCR_ScenarioFrameworkGet m_Ziel;
	
	//------------------------------------------------------------------------------------------------
	protected void Wirke(notnull array<IEntity> figuren, notnull array<EV_Marker> marker)
	{
	}
	
	//------------------------------------------------------------------------------------------------
	override void OnActivate(IEntity object)
	{
		if (!CanActivate() || !Replication.IsServer())
			return;
		
		array<IEntity> figuren = {};
		array<EV_Marker> marker = {};
		if (m_Ziel)
			SammleAusGetter(figuren, marker);
		else if (!SCR_BaseTriggerEntity.Cast(m_Entity) && !IstSpieler(object))
			Sammle(object, figuren, marker, 0);
		
		if (figuren.IsEmpty() && marker.IsEmpty())
		{
			EV_Log.Warne(string.Format("Szenario-Aktion %1 an %2: kein Ziel gefunden", Type().ToString(), GetName(object)));
			return;
		}
		
		Wirke(figuren, marker);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void SammleAusGetter(notnull array<IEntity> figuren, notnull array<EV_Marker> marker)
	{
		SCR_ScenarioFrameworkParamBase ergebnis = m_Ziel.Get();
		SCR_ScenarioFrameworkParam<IEntity> einzelnes = SCR_ScenarioFrameworkParam<IEntity>.Cast(ergebnis);
		if (einzelnes)
		{
			Sammle(einzelnes.GetValue(), figuren, marker, 0);
			return;
		}
		
		SCR_ScenarioFrameworkParam<array<IEntity>> mehrere = SCR_ScenarioFrameworkParam<array<IEntity>>.Cast(ergebnis);
		if (!mehrere || !mehrere.GetValue())
			return;
		
		array<IEntity> ziele = mehrere.GetValue();
		foreach (IEntity ziel : ziele)
		{
			Sammle(ziel, figuren, marker, 0);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Sammle(IEntity ziel, notnull array<IEntity> figuren, notnull array<EV_Marker> marker, int tiefe)
	{
		if (!ziel || tiefe > TIEFE_MAX)
			return;
		
		if (SCR_ChimeraCharacter.Cast(ziel))
		{
			if (!figuren.Contains(ziel))
				figuren.Insert(ziel);
			
			return;
		}
		
		EV_Marker unserer = EV_Marker.Cast(ziel);
		if (unserer)
		{
			if (!marker.Contains(unserer))
				marker.Insert(unserer);
			
			return;
		}
		
		AIGroup gruppe = AIGroup.Cast(ziel);
		if (gruppe)
		{
			array<AIAgent> mitglieder = {};
			gruppe.GetAgents(mitglieder);
			foreach (AIAgent mitglied : mitglieder)
			{
				Sammle(mitglied.GetControlledEntity(), figuren, marker, tiefe + 1);
			}
			
			return;
		}
		
		SCR_ScenarioFrameworkLayerBase ebene = SCR_ScenarioFrameworkLayerBase.Cast(ziel.FindComponent(SCR_ScenarioFrameworkLayerBase));
		if (!ebene)
			return;
		
		array<IEntity> entstandene = {};
		if (ebene.GetSpawnedEntities())
			entstandene.Copy(ebene.GetSpawnedEntities());
		
		if (ebene.GetSpawnedEntity() && !entstandene.Contains(ebene.GetSpawnedEntity()))
			entstandene.Insert(ebene.GetSpawnedEntity());
		
		// Nur Slots erzeugen selbst, Layer und Areas haben Kinder
		array<SCR_ScenarioFrameworkLayerBase> kinder = ebene.GetChildrenEntities();
		foreach (SCR_ScenarioFrameworkLayerBase kind : kinder)
		{
			if (kind && !entstandene.Contains(kind.GetOwner()))
				entstandene.Insert(kind.GetOwner());
		}
		
		foreach (IEntity entstandenes : entstandene)
		{
			if (entstandenes != ziel)
				Sammle(entstandenes, figuren, marker, tiefe + 1);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ohne Ziel übergibt ein Auslöser den, der ihn betritt. Das soll keinen Spieler und keine Patrouille treffen
	protected bool IstSpieler(IEntity figur)
	{
		return figur && GetGame().GetPlayerManager().GetPlayerIdFromControlledEntity(figur) > 0;
	}
	
	//------------------------------------------------------------------------------------------------
	protected string GetName(IEntity object)
	{
		if (!object)
			return "-";
		
		return object.GetName();
	}
}

//------------------------------------------------------------------------------------------------
//! "Verwundung setzen". Wer schon Verwundeter ist, bleibt, wie er ist: Auslöser melden sich auch beim Verlassen, und wer gerade versorgt wird, wäre sonst wieder frisch verwundet
[BaseContainerProps(), SCR_ContainerActionTitle()]
class EV_SzenarioVerwunde : EV_SzenarioAktion
{
	[Attribute("T1_Oberschenkel", UIWidgets.EditBox, "Kennung des Falls aus Configs/EV/Vorlagen.conf")]
	string m_sVorlage;
	
	[Attribute(desc: "Eigener Fall. Ist er angelegt, gilt er statt der Vorlage")]
	ref EV_Vorlage m_EigenerFall;
	
	[Attribute(desc: "Verteilung auf alle Figuren des Ziels. Ist sie angelegt, gilt sie statt Vorlage und eigenem Fall")]
	ref EV_Verteilung m_Verteilung;
	
	[Attribute(desc: "Pause und Tempo. Leer: Pause, bis ein Spieler auf 5 m herankommt")]
	ref EV_Ablauf m_Ablauf;
	
	//------------------------------------------------------------------------------------------------
	override protected void Wirke(notnull array<IEntity> figuren, notnull array<EV_Marker> marker)
	{
		foreach (EV_Marker unserer : marker)
		{
			array<IEntity> seine = {};
			if (unserer.GetLage())
				unserer.GetLage().GetFiguren(seine);
			
			figuren.InsertAll(seine);
		}
		
		EV_VerwundeteSystem system = EV_VerwundeteSystem.GetInstance();
		if (!system)
			return;
		
		array<IEntity> gesunde = {};
		foreach (IEntity figur : figuren)
		{
			if (EV_Verwundete.IstAmLeben(figur) && !EV_Verwundete.IstVerwundeter(figur))
				gesunde.Insert(figur);
		}
		
		array<EV_Vorlage> faelle = {};
		if (m_Verteilung)
			m_Verteilung.Verteile(gesunde.Count(), faelle);
		
		EV_Ablauf ablauf = m_Ablauf;
		if (!ablauf)
			ablauf = EV_Ablauf.Standard();
		
		foreach (int i, IEntity gesunder : gesunde)
		{
			EV_Verwundung verwundung;
			if (m_Verteilung && !faelle.IsIndexValid(i))
				return;
			else if (m_Verteilung)
				verwundung = EV_Verwundung.AusFall(faelle[i]);
			else if (m_EigenerFall)
				verwundung = EV_Verwundung.AusFall(m_EigenerFall);
			else
				verwundung = EV_Verwundung.AusVorlage(m_sVorlage);
			
			if (!verwundung)
				return;
			
			ablauf.WendeAn(verwundung);
			
			// Spieler werden nie pausiert, sie fallen gleich um
			if (IstSpieler(gesunder))
				verwundung.m_fEinrechnenS = EV_Verwundung.EINRECHNEN_OHNE_PAUSE_S;
			
			// Ein Slot ruft seine Aktionen im selben Bild, in dem die Figur entsteht. Da legt sie sich noch nicht hin
			EV_Neuling neuling = new EV_Neuling(string.Empty, gesunder.GetOrigin(), verwundung);
			neuling.m_Figur = gesunder;
			system.VerwundeSpaeter(neuling);
		}
	}
}

//------------------------------------------------------------------------------------------------
//! "Wecken": beendet die Pause. Bei einem Marker auch für die, die erst noch entstehen
[BaseContainerProps(), SCR_ContainerActionTitle()]
class EV_SzenarioWecke : EV_SzenarioAktion
{
	//------------------------------------------------------------------------------------------------
	override protected void Wirke(notnull array<IEntity> figuren, notnull array<EV_Marker> marker)
	{
		foreach (IEntity figur : figuren)
		{
			EV_Verwundete.Wecke(figur);
		}
		
		foreach (EV_Marker unserer : marker)
		{
			unserer.Wecke();
		}
	}
}
