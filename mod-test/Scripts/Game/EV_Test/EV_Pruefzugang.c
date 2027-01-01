//------------------------------------------------------------------------------------------------
//! Zugänge für den Messlauf 3: Was die Maus sonst auslöst, lässt sich damit aus dem Skript auslösen und ablesen
modded class SCR_TooltipManagerEditorUIComponent
{
	protected static SCR_TooltipManagerEditorUIComponent s_EV_Letzter;
	
	//------------------------------------------------------------------------------------------------
	static SCR_TooltipManagerEditorUIComponent EV_GetLetzten()
	{
		return s_EV_Letzter;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void OnMenuUpdate(float tDelta)
	{
		super.OnMenuUpdate(tDelta);
		s_EV_Letzter = this;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Wie ein Überfahren mit der Maus
	void EV_Zeige(SCR_EditableEntityComponent eintrag)
	{
		ResetInfo();
		ShowEntityTooltip(eintrag);
	}
	
	//------------------------------------------------------------------------------------------------
	EV_Ueberblick EV_GetUeberblick()
	{
		return m_EV_Ueberblick;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Wo Panel und Überblick stehen, in Pixeln. Das Panel ist ohne Skalierung 276 breit, beide gehören ganz ins Bild
	string EV_GetAnordnung()
	{
		if (!m_Tooltip || !m_EV_Ueberblick)
			return "fehlt";
		
		WorkspaceWidget arbeitsflaeche = m_Tooltip.GetWidget().GetWorkspace();
		float breite, hoehe;
		m_Tooltip.GetWidget().GetScreenSize(breite, hoehe);
		
		string text = string.Format("panel=%1 bild=%2x%3", Math.Round(arbeitsflaeche.DPIUnscale(breite)), arbeitsflaeche.GetWidth(), arbeitsflaeche.GetHeight());
		return text + " panel_" + EV_Rechteck(m_Tooltip.GetWidget()) + " ueberblick_" + EV_Rechteck(m_EV_Ueberblick.EV_GetWurzel());
	}
	
	//------------------------------------------------------------------------------------------------
	protected string EV_Rechteck(notnull Widget widget)
	{
		WorkspaceWidget arbeitsflaeche = widget.GetWorkspace();
		float x, y, breite, hoehe;
		widget.GetScreenPos(x, y);
		widget.GetScreenSize(breite, hoehe);
		
		// Der Bereich des Spiels beginnt selbst 2 bis 3 Pixel außerhalb
		bool imBild = x >= -3 && y >= -3 && x + breite <= arbeitsflaeche.GetWidth() + 3 && y + hoehe <= arbeitsflaeche.GetHeight() + 3;
		return string.Format("x=%1..%2 y=%3..%4 imBild=%5", Math.Round(x), Math.Round(x + breite), Math.Round(y), Math.Round(y + hoehe), imBild);
	}
}

//------------------------------------------------------------------------------------------------
modded class EV_Ueberblick
{
	protected ref map<string, float> m_mEV_Feldbreiten = new map<string, float>();
	protected static ref array<string> s_aEV_Gemeldet = {};
	
	//------------------------------------------------------------------------------------------------
	//! GetTextSize zählt bei mehrfarbigem Text die Farbangaben mit (gemessen), deshalb anteilig umgerechnet
	protected float EV_GetTextbreite(notnull TextWidget text)
	{
		float breite, hoehe;
		text.GetTextSize(breite, hoehe);
		
		string inhalt = text.GetText();
		int vorher = inhalt.Length();
		int von = inhalt.IndexOf("<");
		int bis = inhalt.IndexOf(">");
		while (von >= 0 && bis > von)
		{
			inhalt.Replace(inhalt.Substring(von, bis - von + 1), "");
			von = inhalt.IndexOf("<");
			bis = inhalt.IndexOf(">");
		}
		
		if (inhalt.Length() == vorher)
			return breite;
		
		return breite * inhalt.Length() / vorher;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Jedes Feld, dessen Text nicht hineinpasst, wird einmal gemeldet
	override void Empfange(int figur, notnull EV_Lage lage, notnull array<int> staende)
	{
		foreach (string name, TextWidget text : m_mTexte)
		{
			float breite = EV_GetTextbreite(text);
			if (!m_Benutzt.Contains(name) || breite <= m_mEV_Feldbreiten.Get(name) || s_aEV_Gemeldet.Contains(name))
				continue;
			
			s_aEV_Gemeldet.Insert(name);
			EV_Mess.Schreibe(string.Format("ZU_BREIT %1 %2>%3 text=%4", name, Math.Round(breite), m_mEV_Feldbreiten.Get(name), text.GetText()));
		}
		
		super.Empfange(figur, lage, staende);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Text(string name, float x, float y, float breite, string text, int farbe, int groesse, float ausrichtung = 0, bool fett = false, bool mehrfarbig = false)
	{
		super.Text(name, x, y, breite, text, farbe, groesse, ausrichtung, fett, mehrfarbig);
		m_mEV_Feldbreiten.Set(name, breite);
	}
	
	//------------------------------------------------------------------------------------------------
	Widget EV_GetWurzel()
	{
		return m_wWurzel;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Texte, die breiter sind als ihr Feld und damit in den Nachbarn laufen
	string EV_GetZuBreite()
	{
		string liste;
		foreach (string name, TextWidget text : m_mTexte)
		{
			float breite = EV_GetTextbreite(text);
			if (m_Benutzt.Contains(name) && breite > m_mEV_Feldbreiten.Get(name))
				liste += string.Format("%1(%2>%3) ", name, Math.Round(breite), m_mEV_Feldbreiten.Get(name));
		}
		
		if (liste.IsEmpty())
			return "keine";
		
		return liste;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Was zu lesen ist, damit Marken und Zeilen ohne Bild zu prüfen sind
	string EV_GetTexte()
	{
		string liste;
		foreach (string name, TextWidget text : m_mTexte)
		{
			if (m_Benutzt.Contains(name))
				liste += text.GetText() + " | ";
		}
		
		return liste;
	}
	
	//------------------------------------------------------------------------------------------------
	static string EV_GetStufe(notnull EV_Massnahme massnahme)
	{
		return GetWirkstufe(massnahme);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return null bis zur ersten Antwort des Servers
	EV_Lage EV_GetLage()
	{
		return m_Lage;
	}
	
	//------------------------------------------------------------------------------------------------
	int EV_GetStaende()
	{
		return m_aVerlauf.Count();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Größe auf dem Bildschirm in Pixeln. Die kurze Fassung ist schmaler
	string EV_GetGroesse()
	{
		float breite, hoehe;
		m_wWurzel.GetScreenSize(breite, hoehe);
		return string.Format("%1x%2 sichtbar=%3", Math.Round(breite), Math.Round(hoehe), m_wWurzel.IsVisibleInHierarchy());
	}
}

//------------------------------------------------------------------------------------------------
//! Meldet, welche Zeilen das Panel nach dem Aufräumen der Mod noch hat
[BaseContainerProps(), SCR_BaseContainerCustomTitleEnum(EEditableEntityType, "m_EntityType")]
modded class SCR_EntityTooltipDetailType
{
	static bool s_EV_bMelde = false;
	
	//------------------------------------------------------------------------------------------------
	override bool CreateDetailType(EEditableEntityType type, Widget parent, SCR_EditableEntityComponent entity, out bool showImage = true)
	{
		bool gut = super.CreateDetailType(type, parent, entity, showImage);
		if (!s_EV_bMelde || type != m_EntityType || !m_aDetails)
			return gut;
		
		string zeilen;
		foreach (SCR_EntityTooltipDetail zeile : m_aDetails)
		{
			zeilen += " " + zeile.Type().ToString();
		}
		
		EV_Mess.Schreibe(string.Format("PANEL art=%1 gezeigt=%2 anzahl=%3 zeilen=%4", typename.EnumToString(EEditableEntityType, type), gut, m_aDetails.Count(), zeilen));
		return gut;
	}
}

//------------------------------------------------------------------------------------------------
modded class SCR_AttributesEditorUIComponent
{
	protected static SCR_AttributesEditorUIComponent s_EV_Letzter;
	
	//------------------------------------------------------------------------------------------------
	//! \return null, wenn kein Fenster offen ist
	static SCR_AttributesEditorUIComponent EV_GetLetzten()
	{
		return s_EV_Letzter;
	}
	
	//------------------------------------------------------------------------------------------------
	override void InitWidget(array<ResourceName> categoryConfigs, array<ref SCR_EditorAttributeCategory> categories)
	{
		s_EV_Letzter = this;
		super.InitWidget(categoryConfigs, categories);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] datei Name der Kategorie, zum Beispiel EV_Wunden.conf
	//! \return -1, wenn es den Reiter nicht gibt
	int EV_FindeReiter(string datei)
	{
		if (!m_CategoryConfigs)
			return -1;
		
		foreach (int i, ResourceName kategorie : m_CategoryConfigs)
		{
			if (FilePath.StripPath(kategorie) == datei)
				return i;
		}
		
		return -1;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Öffnet den Reiter, als hätte ihn jemand angeklickt
	//! \return Zahl der Reiter
	int EV_OeffneReiter(int nr)
	{
		if (!m_TabViewComponent || !m_CategoryConfigs)
			return 0;
		
		if (nr < m_CategoryConfigs.Count())
			m_TabViewComponent.ShowTab(nr, true, false);
		
		return m_CategoryConfigs.Count();
	}
}

//------------------------------------------------------------------------------------------------
//! Findet das Bedienelement zu einem Feld. Nur darüber läuft der Haken so wie mit der Maus
modded class SCR_BaseEditorAttributeUIComponent
{
	protected static ref array<SCR_BaseEditorAttributeUIComponent> s_EV_aGezeigte = {};
	
	//------------------------------------------------------------------------------------------------
	override void Init(Widget w, SCR_BaseEditorAttribute attribute)
	{
		super.Init(w, attribute);
		s_EV_aGezeigte.Insert(this);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return false, wenn das Feld gerade nicht angezeigt wird oder keinen Haken hat
	static bool EV_Hake(notnull SCR_BaseEditorAttribute feld)
	{
		for (int i = s_EV_aGezeigte.Count() - 1; i >= 0; i--)
		{
			SCR_BaseEditorAttributeUIComponent element = s_EV_aGezeigte[i];
			if (!element || element.GetAttribute() != feld || !feld.GetHasConflictingValues())
				continue;
			
			element.ToggleEnableAttributeTickbox();
			return true;
		}
		
		return false;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] datei Kategorie, deren Felder gemeint sind
	//! \return je angezeigtem Feld der Mod: Wert, verschieden, Haken, bedienbar
	static string EV_GetAnzeige(string datei)
	{
		string text;
		array<SCR_BaseEditorAttribute> fertig = {};
		
		// Das zuletzt aufgebaute Bedienelement eines Felds gilt
		for (int i = s_EV_aGezeigte.Count() - 1; i >= 0; i--)
		{
			SCR_BaseEditorAttributeUIComponent element = s_EV_aGezeigte[i];
			if (!element)
				continue;
			
			SCR_BaseEditorAttribute feld = element.GetAttribute();
			if (!EV_BasisAttribut.Cast(feld) || fertig.Contains(feld) || FilePath.StripPath(feld.GetCategoryConfig()) != datei)
				continue;
			
			fertig.Insert(feld);
			text += " " + element.EV_GetZustand();
		}
		
		return text;
	}
	
	//------------------------------------------------------------------------------------------------
	protected string EV_GetZustand()
	{
		vector wert = vector.Zero;
		SCR_BaseEditorAttributeVar var = GetAttribute().GetVariableOrCopy();
		if (var)
			wert = var.GetVector();
		
		bool gehakt = m_TickBoxAttribute && m_TickBoxAttribute.GetToggled();
		bool bedienbar = m_bEnabledByAttribute && m_bEnabledByTickbox;
		return string.Format("%1:%2/%3/%4/%5", GetAttribute().Type().ToString(), wert[0], GetAttribute().GetHasConflictingValues(), gehakt, bedienbar);
	}
}
