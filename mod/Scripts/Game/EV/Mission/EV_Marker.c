//------------------------------------------------------------------------------------------------
class EV_MarkerClass : GenericEntityClass
{
}

//------------------------------------------------------------------------------------------------
//! Gemeinsames der beiden Marker. Zu sehen sind sie nur in der Workbench
class EV_Marker : GenericEntity
{
	protected static const float LAUFZEIT_AB_MS = 1000;
	
	[Attribute(desc: "Pause und Tempo", category: "Ablauf")]
	protected ref EV_Ablauf m_Ablauf;
	
	protected ref EV_Massenlage m_Lage; //!< was aus diesem Marker entstanden ist
	protected bool m_bGeweckt = false;
	protected bool m_bZurLaufzeit;      //!< erst im laufenden Spiel erzeugt, steht also in keinem Spielstand
	
	//------------------------------------------------------------------------------------------------
	//! \return null, solange das Spiel nicht läuft, und auf Clients
	EV_Massenlage GetLage()
	{
		return m_Lage;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Beendet die Pause bei allen, die aus diesem Marker entstanden sind oder noch entstehen
	void Wecke()
	{
		m_bGeweckt = true;
		if (m_Lage)
			m_Lage.Wecke();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Vom System gerufen, sobald das Spiel läuft
	void Beginne(notnull EV_VerwundeteSystem system)
	{
		SCR_PersistenceSystem spielstand = SCR_PersistenceSystem.GetByEntityWorld(this);
		if (!m_bZurLaufzeit && spielstand && spielstand.WasDataLoaded())
		{
			EV_Log.Warne("Spielstand geladen: Die Marker legen keine neuen Verwundeten an, das Spiel bringt die gespeicherten Figuren selbst zurück");
			return;
		}
		
		Erzeuge(system);
		if (m_bGeweckt)
			Wecke();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Erzeuge(notnull EV_VerwundeteSystem system)
	{
	}
	
	//------------------------------------------------------------------------------------------------
	protected EV_Ablauf GetAblauf()
	{
		if (m_Ablauf)
			return m_Ablauf;
		
		return EV_Ablauf.Standard();
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void EOnInit(IEntity owner)
	{
		super.EOnInit(owner);
		
		if (SCR_Global.IsEditMode(this) || !Replication.IsServer())
			return;
		
		m_bZurLaufzeit = GetWorld().GetWorldTime() > LAUFZEIT_AB_MS;
		
		EV_VerwundeteSystem system = EV_VerwundeteSystem.GetInstance();
		if (system)
			system.MeldeMarker(this);
		else
			EV_Log.Warne("Marker ohne Wirkung: Das System der Mod läuft nicht");
	}
	
	//------------------------------------------------------------------------------------------------
	void EV_Marker(IEntitySource src, IEntity parent)
	{
		SetEventMask(EntityEvent.INIT);
		SetFlags(EntityFlags.STATIC, true);
	}
	
#ifdef WORKBENCH
	//------------------------------------------------------------------------------------------------
	override int _WB_GetAfterWorldUpdateSpecs(IEntitySource src)
	{
		return EEntityFrameUpdateSpecs.CALL_WHEN_ENTITY_VISIBLE;
	}
	
	//------------------------------------------------------------------------------------------------
	override void _WB_AfterWorldUpdate(float timeSlice)
	{
		vector lage[4];
		GetWorldTransform(lage);
		Zeichne(lage);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Zeichne(vector lage[4])
	{
	}
	
	//------------------------------------------------------------------------------------------------
	protected void ZeichneText(vector ort, string text, int farbe)
	{
		DebugTextWorldSpace.Create(GetWorld(), text, DebugTextFlags.ONCE | DebugTextFlags.CENTER | DebugTextFlags.FACE_CAMERA, ort[0], ort[1], ort[2], 18, farbe);
	}
#endif
}

//------------------------------------------------------------------------------------------------
[EntityEditorProps(category: "GameScripted/Casualty Scenario", description: "Ein Verwundeter an dieser Stelle", color: "224 53 43 255")]
class EV_VerwundeterMarkerClass : EV_MarkerClass
{
}

//------------------------------------------------------------------------------------------------
//! Ein Verwundeter genau hier, als neue Figur oder als eine, die schon in der Welt steht
class EV_VerwundeterMarker : EV_Marker
{
	[Attribute("", UIWidgets.ResourcePickerThumbnail, "Figur, die entsteht. Leer: ein zufälliger Zivilist", "et", category: "Figur")]
	protected ResourceName m_sFigur;
	
	[Attribute("", UIWidgets.EditBox, "Name einer Figur, die schon in der Welt steht. Dann entsteht keine neue", category: "Figur")]
	protected string m_sVorhandeneFigur;
	
	[Attribute("T1_Oberschenkel", UIWidgets.EditComboBox, "Fertiger Fall aus Vorlagen.conf", category: "Fall")]
	protected string m_sVorlage;
	
	[Attribute(desc: "Eigener Fall. Ist er angelegt, gilt er statt der Vorlage", category: "Fall")]
	protected ref EV_Vorlage m_EigenerFall;
	
	//------------------------------------------------------------------------------------------------
	override protected void Erzeuge(notnull EV_VerwundeteSystem system)
	{
		EV_Verwundung verwundung;
		if (m_EigenerFall)
			verwundung = EV_Verwundung.AusFall(m_EigenerFall);
		else
			verwundung = EV_Verwundung.AusVorlage(m_sVorlage);
		
		if (!verwundung)
			return;
		
		GetAblauf().WendeAn(verwundung);
		m_Lage = new EV_Massenlage(GetOrigin(), 1, 1);
		
		if (!m_sVorhandeneFigur.IsEmpty())
		{
			VerwundeVorhandene(verwundung);
			return;
		}
		
		EV_Neuling neuling = new EV_Neuling(m_sFigur, GetOrigin(), verwundung, m_Lage);
		vector winkel = GetYawPitchRoll();
		neuling.m_fRichtung = winkel[0];
		system.ErzeugeSpaeter(neuling);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void VerwundeVorhandene(notnull EV_Verwundung verwundung)
	{
		IEntity figur = GetWorld().FindEntityByName(m_sVorhandeneFigur);
		if (!EV_Verwundete.Setze(figur, verwundung))
		{
			EV_Log.Warne(string.Format("Marker bei %1: Eine lebende Figur mit dem Namen '%2' gibt es nicht", GetOrigin(), m_sVorhandeneFigur));
			figur = null;
		}
		
		m_Lage.NimmAuf(figur);
	}
	
#ifdef WORKBENCH
	//------------------------------------------------------------------------------------------------
	override protected void Zeichne(vector lage[4])
	{
		int farbe = ARGB(255, 224, 53, 43);
		Shape.CreateSphere(farbe, ShapeFlags.ONCE | ShapeFlags.NOOUTLINE, lage[3], 0.25);
		Shape.CreateArrow(lage[3], lage[3] + lage[2], 0.25, farbe, ShapeFlags.ONCE);
		
		string fall = m_sVorlage;
		if (m_EigenerFall)
			fall = "Eigener Fall";
		
		if (!m_sVorhandeneFigur.IsEmpty())
			fall = m_sVorhandeneFigur + ": " + fall;
		
		ZeichneText(lage[3] + vector.Up * 0.6, fall, farbe);
	}
	
	//------------------------------------------------------------------------------------------------
	override array<ref ParamEnum> _WB_GetUserEnums(string varName, IEntitySource src)
	{
		EV_VorlagenListe liste;
		if (varName == "m_sVorlage")
			liste = EV_VorlagenListe.GetInstance();
		
		if (!liste)
			return null;
		
		array<EV_Vorlage> vorlagen = {};
		liste.GetVorlagen(vorlagen);
		array<ref ParamEnum> auswahl = {};
		foreach (EV_Vorlage vorlage : vorlagen)
		{
			auswahl.Insert(new ParamEnum(vorlage.m_sKennung, vorlage.m_sKennung, ""));
		}
		
		return auswahl;
	}
#endif
}

//------------------------------------------------------------------------------------------------
[EntityEditorProps(category: "GameScripted/Casualty Scenario", description: "Viele Verwundete im Umkreis, mit einstellbarer Verteilung", color: "224 53 43 255")]
class EV_MassenlageMarkerClass : EV_MarkerClass
{
}

//------------------------------------------------------------------------------------------------
//! Viele Verwundete im Umkreis. Wer wo liegt, ist bei jedem Start anders
class EV_MassenlageMarker : EV_Marker
{
	[Attribute("20", UIWidgets.Slider, "Radius der Fläche in Metern", "1 200 1", category: "Fläche")]
	protected float m_fRadius;
	
	[Attribute("25", UIWidgets.Slider, "So viele Figuren, Tote mitgezählt", "1 100 1", category: "Fläche")]
	protected int m_iAnzahl;
	
	[Attribute("", UIWidgets.ResourceAssignArray, "Figuren, je Verwundetem wird eine gewürfelt. Leer: zufällige Zivilisten", "et", category: "Figuren")]
	protected ref array<ResourceName> m_aFiguren;
	
	[Attribute(desc: "Eigene Verteilung. Leer: Voreinstellung aus Vorlagen.conf, 4 / 6 / 10 / 2 und 3 Tote", category: "Verteilung")]
	protected ref EV_Verteilung m_EigeneVerteilung;
	
	//------------------------------------------------------------------------------------------------
	override protected void Erzeuge(notnull EV_VerwundeteSystem system)
	{
		m_Lage = new EV_Massenlage(GetOrigin(), m_fRadius, m_iAnzahl, m_EigeneVerteilung, GetAblauf(), m_aFiguren);
		system.BeginneSpaeter(m_Lage);
	}
	
#ifdef WORKBENCH
	//------------------------------------------------------------------------------------------------
	override protected void Zeichne(vector lage[4])
	{
		int farbe = ARGB(255, 255, 255, 255);
		Shape.CreateCircle(farbe, ShapeFlags.ONCE | ShapeFlags.NOZBUFFER, lage[3], m_fRadius, 64);
		Shape.CreateSphere(ARGB(255, 224, 53, 43), ShapeFlags.ONCE | ShapeFlags.NOOUTLINE, lage[3], 0.25);
		ZeichneText(lage[3] + vector.Up * 0.6, string.Format("%1 Verwundete, Radius %2 m", m_iAnzahl, Math.Round(m_fRadius)), farbe);
	}
#endif
}
