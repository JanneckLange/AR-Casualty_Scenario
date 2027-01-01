//------------------------------------------------------------------------------------------------
//! "Stirbt ohne Hilfe voraussichtlich nach rund 22 s", sobald die Felder des Fensters zusammen unter der Mindestzeit liegen. Verhindert nichts
[BaseContainerProps(), BaseContainerCustomStringTitleField("Stirbt zu früh")]
class EV_FruehHinweis : SCR_BaseAttributeDynamicDescription
{
	protected float m_fDauerS;
	
	//------------------------------------------------------------------------------------------------
	override bool IsValid(notnull SCR_BaseEditorAttribute attribute, notnull SCR_BaseEditorAttributeUIComponent attributeUi)
	{
		if (!super.IsValid(attribute, attributeUi))
			return false;
		
		SCR_AttributesManagerEditorComponent manager = SCR_AttributesManagerEditorComponent.Cast(SCR_AttributesManagerEditorComponent.GetInstance(SCR_AttributesManagerEditorComponent));
		if (!manager)
			return false;
		
		m_fDauerS = GetDauer(manager);
		return EV_Abschaetzung.IstZuFrueh(m_fDauerS);
	}
	
	//------------------------------------------------------------------------------------------------
	override void GetDescriptionData(notnull SCR_BaseEditorAttribute attribute, notnull SCR_BaseEditorAttributeUIComponent attributeUi, out SCR_EditorAttributeUIInfo uiInfo, out string param1 = string.Empty, out string param2 = string.Empty, out string param3 = string.Empty)
	{
		super.GetDescriptionData(attribute, attributeUi, uiInfo, param1, param2, param3);
		param1 = Math.Round(m_fDauerS).ToString();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Rechnet wie die Warnung im Log, nur aus den Feldern
	static float GetDauer(notnull SCR_AttributesManagerEditorComponent manager)
	{
		if (GetWert(manager, EV_TotAttribut) != 0 || EV_Fensterwerte.IstGemischt(GetWert(manager, EV_VorlageAttribut)))
			return EV_Abschaetzung.UNBEGRENZT;
		
		float blutungJeS = 0;
		array<SCR_BaseEditorAttribute> wunden = {};
		manager.GetActiveAttributesOfType(EV_WundenAttribut, wunden);
		foreach (SCR_BaseEditorAttribute wunde : wunden)
		{
			blutungJeS += EV_WundenAttribut.Cast(wunde).EV_SchaetzeBlutung();
		}
		
		float faktor = 1;
		if (GetWert(manager, EV_VerlangsamungAttribut) != 0)
			faktor = 1 / Math.Max(GetWert(manager, EV_FaktorAttribut), 1);
		
		bool spannung = GetWert(manager, EV_SpannungAttribut) != 0 && GetWert(manager, EV_PneumothoraxAttribut) > 0;
		vector grenzen = GetVector(manager, EV_VorlageAttribut);
		return EV_Abschaetzung.SekundenBisTod(GetBlut(manager, grenzen[2]), grenzen[1], blutungJeS, spannung, faktor);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Füllstand nach dem Regler des Spiels. Er fehlt bei Spielern aus der Spielerliste, dort gilt das Blut der Vorlage
	protected static float GetBlut(notnull SCR_AttributesManagerEditorComponent manager, float todesgrenze)
	{
		if (manager.GetAttributeRef(SCR_BloodEditorAttribute))
			return Math.Lerp(todesgrenze, 1, GetWert(manager, SCR_BloodEditorAttribute) * 0.01);
		
		EV_Vorlage vorlage = EV_Fensterwerte.GetVorlage(GetWert(manager, EV_VorlageAttribut));
		if (vorlage)
			return vorlage.m_fBlut;
		
		return 1;
	}
	
	//------------------------------------------------------------------------------------------------
	protected static float GetWert(notnull SCR_AttributesManagerEditorComponent manager, typename feld)
	{
		vector wert = GetVector(manager, feld);
		return wert[0];
	}
	
	//------------------------------------------------------------------------------------------------
	protected static vector GetVector(notnull SCR_AttributesManagerEditorComponent manager, typename feld)
	{
		SCR_BaseEditorAttribute attribut = manager.GetAttributeRef(feld);
		if (!attribut || !attribut.GetVariableOrCopy())
			return vector.Zero;
		
		return attribut.GetVariableOrCopy().GetVector();
	}
}

//------------------------------------------------------------------------------------------------
//! Was die Sichtungskategorie der gewählten Vorlage bedeutet. Bei "Gemischt", wie viele der ausgewählten NPC was bekommen
[BaseContainerProps(), BaseContainerCustomStringTitleField("Sichtungskategorie")]
class EV_KategorieHinweis : SCR_BaseAttributeDynamicDescription
{
	//------------------------------------------------------------------------------------------------
	override bool IsValid(notnull SCR_BaseEditorAttribute attribute, notnull SCR_BaseEditorAttributeUIComponent attributeUi)
	{
		return super.IsValid(attribute, attributeUi) && (GetVorlage(attribute) || IstGemischt(attribute));
	}
	
	//------------------------------------------------------------------------------------------------
	override void GetDescriptionData(notnull SCR_BaseEditorAttribute attribute, notnull SCR_BaseEditorAttributeUIComponent attributeUi, out SCR_EditorAttributeUIInfo uiInfo, out string param1 = string.Empty, out string param2 = string.Empty, out string param3 = string.Empty)
	{
		super.GetDescriptionData(attribute, attributeUi, uiInfo, param1, param2, param3);
		
		EV_Vorlage vorlage = GetVorlage(attribute);
		if (vorlage)
			param1 = "#EV-Hinweis_" + typename.EnumToString(EV_ESichtungsklasse, vorlage.m_eKlasse);
		else if (IstGemischt(attribute))
			param1 = GetTextGemischt();
	}
	
	//------------------------------------------------------------------------------------------------
	//! "Auf 12 NPC: 2× SK I, 3× SK II, 5× SK III, 1× SK IV, 1 Toter."
	static string GetTextGemischt()
	{
		SCR_AttributesManagerEditorComponent manager = SCR_AttributesManagerEditorComponent.Cast(SCR_AttributesManagerEditorComponent.GetInstance(SCR_AttributesManagerEditorComponent));
		if (!manager)
			return string.Empty;
		
		int npc = EV_Fensterwerte.ZaehleNpc(manager);
		array<int> jeKlasse = {};
		EV_Verteilung.Standard().Zaehle(npc, jeKlasse);
		
		array<string> teile = {};
		foreach (int klasse, int zahl : jeKlasse)
		{
			if (zahl < 1)
				continue;
			
			if (klasse != EV_ESichtungsklasse.TOT)
				teile.Insert(string.Format("%1× %2", zahl, WidgetManager.Translate("#EV-Klasse_" + typename.EnumToString(EV_ESichtungsklasse, klasse))));
			else if (zahl == 1)
				teile.Insert(WidgetManager.Translate("#EV-Gemischt_Toter"));
			else
				teile.Insert(WidgetManager.Translate("#EV-Gemischt_Tote", zahl));
		}
		
		if (teile.IsEmpty())
			return string.Empty;
		
		return WidgetManager.Translate("#EV-Gemischt_Hinweis", npc, SCR_StringHelper.Join(", ", teile));
	}
	
	//------------------------------------------------------------------------------------------------
	protected bool IstGemischt(notnull SCR_BaseEditorAttribute attribute)
	{
		SCR_BaseEditorAttributeVar var = attribute.GetVariableOrCopy();
		return var && EV_Fensterwerte.IstGemischt(var.GetInt());
	}
	
	//------------------------------------------------------------------------------------------------
	protected EV_Vorlage GetVorlage(notnull SCR_BaseEditorAttribute attribute)
	{
		SCR_BaseEditorAttributeVar var = attribute.GetVariableOrCopy();
		if (!var)
			return null;
		
		return EV_Fensterwerte.GetVorlage(var.GetInt());
	}
}
