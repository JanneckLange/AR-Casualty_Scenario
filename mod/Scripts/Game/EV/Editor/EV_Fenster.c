//------------------------------------------------------------------------------------------------
//! "Eigenschaften bearbeiten": Sammelt auf dem Server, was unsere Felder schreiben, und setzt es nach dem letzten Feld je Figur auf einmal.
//! Dazu die Abfragen des medizinischen Überblicks, denn diese Komponente gehört dem Game Master und gibt es auf beiden Seiten
modded class SCR_AttributesManagerEditorComponent
{
	protected ref array<ref EV_Fensterauftrag> m_EV_aAuftraege = {};
	protected bool m_EV_bAngemeldet = false;
	protected EV_Ueberblick m_EV_Ueberblick; //!< wer auf die Antwort wartet
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] item Figur oder Stellvertreter aus der Spielerliste
	//! \return null, wenn dahinter keine lebende Figur steht
	EV_Fensterauftrag EV_GetAuftrag(Managed item)
	{
		SCR_CharacterDamageManagerComponent verwaltung = EV_Fensterwerte.GetVerwaltung(item);
		if (!verwaltung)
			return null;
		
		foreach (EV_Fensterauftrag vorhandener : m_EV_aAuftraege)
		{
			if (vorhandener.GetVerwaltung() == verwaltung)
				return vorhandener;
		}
		
		if (!m_EV_bAngemeldet)
		{
			GetOnAttributesConfirm().Insert(EV_WendeAuftraegeAn);
			m_EV_bAngemeldet = true;
		}
		
		bool ohneBlutregler = SCR_EditablePlayerDelegateComponent.Cast(item) != null;
		EV_Fensterauftrag auftrag = new EV_Fensterauftrag(verwaltung, ohneBlutregler);
		m_EV_aAuftraege.Insert(auftrag);
		return auftrag;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ohne Server und beim Gastgeber meldet das Spiel dasselbe Bestätigen zweimal. Beim zweiten Mal ist die Liste schon leer
	protected void EV_WendeAuftraegeAn(array<SCR_BaseEditorAttribute> felder)
	{
		array<ref EV_Fensterauftrag> auftraege = m_EV_aAuftraege;
		m_EV_aAuftraege = {};
		
		if (!Replication.IsServer() || !EV_DarfBearbeiten())
			return;
		
		array<EV_Fensterauftrag> gemischte = {};
		foreach (EV_Fensterauftrag auftrag : auftraege)
		{
			if (!auftrag.IstGemischt())
				auftrag.WendeAn();
			else if (auftrag.NimmtVerteilungAn())
				gemischte.Insert(auftrag);
		}
		
		if (!gemischte.IsEmpty())
			EV_VerteileGemischt(gemischte);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void EV_VerteileGemischt(notnull array<EV_Fensterauftrag> auftraege)
	{
		array<EV_Vorlage> faelle = {};
		EV_Verteilung.Standard().Verteile(auftraege.Count(), faelle);
		foreach (int i, EV_Vorlage fall : faelle)
		{
			auftraege[i].WendeFallAn(fall);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] bekannt so viele Stände des Verlaufs hat der Überblick schon
	void EV_FrageLage(notnull SCR_EditableEntityComponent figur, int bekannt, EV_Ueberblick ueberblick)
	{
		m_EV_Ueberblick = ueberblick;
		Rpc(EV_RpcFrageLage, Replication.FindItemId(figur), bekannt);
	}
	
	//------------------------------------------------------------------------------------------------
	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void EV_RpcFrageLage(int figur, int bekannt)
	{
		if (!EV_DarfBearbeiten())
			return;
		
		SCR_CharacterDamageManagerComponent verwaltung = EV_Fensterwerte.GetVerwaltung(Replication.FindItem(figur), true);
		if (!verwaltung)
			return;
		
		array<int> staende = {};
		EV_Verlauf verlauf = verwaltung.EV_GetVerlauf();
		if (verlauf)
			staende = verlauf.GetStaendeSeit(bekannt);
		
		Rpc(EV_RpcLage, figur, EV_Lage.Lies(verwaltung).Packe(), staende);
	}
	
	//------------------------------------------------------------------------------------------------
	[RplRpc(RplChannel.Reliable, RplRcver.Owner)]
	protected void EV_RpcLage(int figur, notnull array<int> lage, notnull array<int> staende)
	{
		if (m_EV_Ueberblick)
			m_EV_Ueberblick.Empfange(figur, EV_Lage.Entpacke(lage), staende);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Nur ein Game Master mit vollen Rechten, nicht der Fotomodus
	protected bool EV_DarfBearbeiten()
	{
		SCR_EditorManagerEntity editor = GetManager();
		return editor && !editor.IsLimited();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Die Felder gehören dem Spiel und bleiben über das Schließen hinaus bestehen. Was die Vorlage an ihnen umgestellt hat, muss zurück
	override protected void Clean()
	{
		// Nicht GetAttributeRef: Das Spiel ruft Clean auch ohne offenes Fenster, und dort fehlt die Prüfung auf eine leere Liste
		array<SCR_BaseEditorAttribute> vorlagen = {};
		GetActiveAttributesOfType(EV_VorlageAttribut, vorlagen, true);
		foreach (SCR_BaseEditorAttribute eintrag : vorlagen)
		{
			EV_VorlageAttribut.Cast(eintrag).EV_Entsperre(this);
		}
		
		array<SCR_BaseEditorAttribute> felder = {};
		GetActiveAttributesOfType(EV_BasisAttribut, felder);
		foreach (SCR_BaseEditorAttribute feld : felder)
		{
			feld.ResetAttribute();
		}
		
		GetActiveAttributesOfType(SCR_BloodEditorAttribute, felder);
		foreach (SCR_BaseEditorAttribute blut : felder)
		{
			blut.ResetAttribute();
		}
		
		super.Clean();
	}
}
