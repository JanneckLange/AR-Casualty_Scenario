//------------------------------------------------------------------------------------------------
//! Setzt den medizinischen Überblick neben das Panel, das beim Überfahren einer Figur erscheint
modded class SCR_TooltipManagerEditorUIComponent
{
	protected ref EV_Ueberblick m_EV_Ueberblick;
	
	// Nur mit Controller: der verschobene Bereich und seine Höhe davor
	protected Widget m_EV_wVerschoben;
	protected float m_EV_fHoeheDavor;
	
	//------------------------------------------------------------------------------------------------
	//! Das Panel zeigt je nach Ebene die Gruppe, der Überblick immer die Figur unter der Maus
	override protected void ShowEntityTooltip(SCR_EditableEntityComponent entity)
	{
		super.ShowEntityTooltip(entity);
		
		if (!m_Tooltip || !entity || entity.GetEntityType() != EEditableEntityType.CHARACTER)
			return;
		
		// Das Panel füllt sonst den ganzen Bereich und wüchse in jedem Bild um den Überblick, der hinter ihm steht
		FrameSlot.SetAnchor(m_Tooltip.GetWidget(), 0, 0);
		m_EV_Ueberblick = new EV_Ueberblick(m_TooltipArea.GetAreaWidget(), entity);
	}
	
	//------------------------------------------------------------------------------------------------
	override void ResetInfo(SCR_UIInfo info = null)
	{
		super.ResetInfo(info);
		
		if (m_Tooltip)
			return;
		
		m_EV_Ueberblick = null;
		if (m_EV_wVerschoben)
			FrameSlot.SetPosY(m_EV_wVerschoben, m_EV_fHoeheDavor);
		
		m_EV_wVerschoben = null;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void OnMenuUpdate(float tDelta)
	{
		// Zuerst der Überblick: Das Spiel rechnet seine Breite mit, damit am Bildschirmrand beides auf die andere Seite springt
		if (m_EV_Ueberblick && m_Tooltip)
			m_EV_Ueberblick.Aktualisiere(tDelta, m_Tooltip.GetWidget());
		
		super.OnMenuUpdate(tDelta);
		
		if (!m_EV_Ueberblick || !m_Tooltip)
			return;
		
		if (m_InputManager.IsUsingMouseAndKeyboard())
			EV_HalteImBild(m_TooltipArea.GetAreaWidget());
		else
			EV_HebeAn(m_TooltipArea.GetAreaWidget());
	}
	
	//------------------------------------------------------------------------------------------------
	//! Auf der anderen Seite der Maus reicht der Platz nicht immer, bei vielen Wunden ist der Überblick hoch
	protected void EV_HalteImBild(notnull Widget bereich)
	{
		vector ort = FrameSlot.GetPos(bereich);
		if (ort[0] < 0 || ort[1] < 0)
			FrameSlot.SetPos(bereich, Math.Max(ort[0], 0), Math.Max(ort[1], 0));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Mit Controller steht der Bereich fest unter der Bildmitte, und das Spiel setzt ihn nicht neu
	protected void EV_HebeAn(notnull Widget bereich)
	{
		if (!m_EV_wVerschoben)
		{
			m_EV_wVerschoben = bereich;
			m_EV_fHoeheDavor = FrameSlot.GetPosY(bereich);
		}
		
		// Nach einem Gerätewechsel hängt das Panel noch im alten Bereich
		if (m_EV_wVerschoben != bereich)
			return;
		
		WorkspaceWidget arbeitsflaeche = bereich.GetWorkspace();
		float breite, hoehe;
		bereich.GetScreenSize(breite, hoehe);
		float platz = arbeitsflaeche.DPIUnscale(arbeitsflaeche.GetHeight() * 0.5 - hoehe) - EV_Ueberblick.LUECKE;
		FrameSlot.SetPosY(bereich, Math.Min(m_EV_fHoeheDavor, platz));
	}
}

//------------------------------------------------------------------------------------------------
//! Medizinischer Überblick einer Figur. Fragt jede Sekunde den Server und zeichnet die Antwort neu
class EV_Ueberblick : Managed
{
	protected static const ResourceName SCHRIFT = "{3E7733BAC8C831F6}UI/Fonts/RobotoCondensed/RobotoCondensed_Regular.fnt";
	protected static const ResourceName SCHRIFT_FETT = "{EABA4FE9D014CCEF}UI/Fonts/RobotoCondensed/RobotoCondensed_Bold.fnt";
	
	protected static const float TAKT_S = 1;
	static const float LUECKE = 10;
	protected static const float BREITE = 596;
	protected static const float BREITE_KURZ = 330;
	protected static const float RAND = 14;
	protected static const float KOPF_HOEHE = 34;
	protected static const float VERLAUF_S = 600;
	protected static const int SCHMERZ_AB = 5; //!< Prozent, darunter gilt er als keiner
	
	// Spalten der Kurven
	protected static const float NAME_X = 200;
	protected static const float KURVE_X = 292;
	protected static const float KURVE_BREITE = 198;
	protected static const float KURVE_HOEHE = 39; //!< damit die Kurven zusammen mit der Figur enden
	protected static const float WERT_BREITE = 84;
	protected static const float BAHN_HOEHE = 17;
	protected static const float ABSTAND = 5;
	
	// Liste der Behandlungen
	protected static const float SPALTE_BREITE = 276;
	protected static const float ZEILE_HOEHE = 21;
	protected static const float ZEIT_BREITE = 48;
	
	protected static const int GRUND = ARGB(245, 24, 28, 32);
	protected static const int GRUND_KOPF = ARGB(255, 27, 31, 36);
	protected static const int GRUND_KURVE = ARGB(255, 21, 25, 28);
	protected static const int LINIE = ARGB(255, 42, 48, 53);
	protected static const int TEXT = ARGB(255, 233, 237, 240);
	protected static const int LEISE = ARGB(255, 155, 163, 170);
	protected static const int KURVE = ARGB(255, 201, 209, 216);
	protected static const int WARNUNG = ARGB(255, 232, 163, 61);
	protected static const int KRITISCH = ARGB(255, 240, 87, 79);
	protected static const int BLAU = ARGB(255, 87, 181, 232);
	protected static const int GRUEN = ARGB(255, 95, 179, 106);
	protected static const int BEHANDLUNG = ARGB(255, 127, 166, 192);
	protected static const int KOCHSALZ = ARGB(140, 63, 134, 168);
	protected static const int KOCHSALZ_RAND = ARGB(255, 143, 211, 238);
	protected static const string FARBE_ZUSATZ = "<color rgba='155,163,170,255'>%1</color>"; //!< wie LEISE
	
	protected SCR_EditableEntityComponent m_Figur;
	protected int m_iFigurId;
	protected Widget m_wWurzel;
	protected ImageWidget m_wGrund;
	protected ref EV_Zeichner m_Zeichner;
	protected ref map<string, TextWidget> m_mTexte = new map<string, TextWidget>();
	protected ref set<string> m_Benutzt = new set<string>();
	
	protected ref EV_Lage m_Lage;
	protected ref array<ref EV_Stand> m_aVerlauf = {};
	protected float m_fBisAnfrageS = 0;
	
	//------------------------------------------------------------------------------------------------
	void EV_Ueberblick(notnull Widget bereich, notnull SCR_EditableEntityComponent figur)
	{
		m_Figur = figur;
		m_iFigurId = Replication.FindItemId(figur);
		
		WidgetFlags merkmale = WidgetFlags.VISIBLE | WidgetFlags.IGNORE_CURSOR | WidgetFlags.NOFOCUS | WidgetFlags.INHERIT_COLOR | WidgetFlags.BLEND;
		WorkspaceWidget arbeitsflaeche = bereich.GetWorkspace();
		m_wWurzel = arbeitsflaeche.CreateWidget(WidgetType.FrameWidgetTypeID, merkmale, Color.White, 0, bereich);
		m_wGrund = ImageWidget.Cast(arbeitsflaeche.CreateWidget(WidgetType.ImageWidgetTypeID, merkmale | WidgetFlags.STRETCH, Color.FromIntSRGB(GRUND), 0, m_wWurzel));
		
		CanvasWidget canvas = CanvasWidget.Cast(arbeitsflaeche.CreateWidget(WidgetType.CanvasWidgetTypeID, merkmale, Color.White, 1, m_wWurzel));
		if (canvas)
			m_Zeichner = new EV_Zeichner(canvas);
		
		// Bis zur ersten Antwort gibt es nichts zu zeigen
		m_wWurzel.SetVisible(false);
	}
	
	//------------------------------------------------------------------------------------------------
	void ~EV_Ueberblick()
	{
		if (m_wWurzel)
			m_wWurzel.RemoveFromHierarchy();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Jedes Bild
	void Aktualisiere(float dauerS, notnull Widget panel)
	{
		float breite, hoehe;
		panel.GetScreenSize(breite, hoehe);
		FrameSlot.SetPos(m_wWurzel, panel.GetWorkspace().DPIUnscale(breite) + LUECKE, 0);
		
		m_fBisAnfrageS -= dauerS;
		if (m_fBisAnfrageS > 0 || !m_Figur)
			return;
		
		m_fBisAnfrageS = TAKT_S;
		SCR_AttributesManagerEditorComponent manager = SCR_AttributesManagerEditorComponent.Cast(SCR_AttributesManagerEditorComponent.GetInstance(SCR_AttributesManagerEditorComponent));
		if (!manager)
			return;
		
		int bekannt = 0;
		if (m_Lage)
			bekannt = m_Lage.m_iAufgenommen;
		
		manager.EV_FrageLage(m_Figur, bekannt, this);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Antwort des Servers
	void Empfange(int figur, notnull EV_Lage lage, notnull array<int> staende)
	{
		// Die Maus kann inzwischen auf einer anderen Figur sein
		if (figur != m_iFigurId)
			return;
		
		// Dazwischen geheilt: Der Verlauf fängt neu an
		int neu = lage.m_iAufgenommen;
		if (!m_Lage || lage.m_iAufgenommen < m_Lage.m_iAufgenommen)
			m_aVerlauf.Clear();
		else
			neu -= m_Lage.m_iAufgenommen;
		
		// Braucht eine Antwort länger als den Takt, bringt die nächste dieselben Stände noch einmal
		for (int i = Math.Max(staende.Count() - neu * EV_Stand.ZAHLEN, 0); i < staende.Count(); i += EV_Stand.ZAHLEN)
		{
			m_aVerlauf.Insert(EV_Stand.Entpacke(staende, i));
		}
		
		while (m_aVerlauf.Count() > EV_Verlauf.STAENDE_MAX)
		{
			m_aVerlauf.RemoveOrdered(0);
		}
		
		m_Lage = lage;
		Zeichne();
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Zeichne()
	{
		if (!m_wWurzel || !m_Zeichner)
			return;
		
		m_Benutzt.Clear();
		m_Zeichner.Beginne();
		
		float breite = BREITE;
		float hoehe;
		if (IstKurz())
		{
			breite = BREITE_KURZ;
			ZeichneKopf(breite);
			hoehe = ZeichneKurzfassung();
		}
		else
		{
			ZeichneKopf(breite);
			float oben = ZeichneBefunde();
			hoehe = Math.Max(ZeichneFigur(oben), ZeichneWerte(oben)) + 12;
			
			// Wer noch nie geweckt wurde, hat weder Verlauf noch Behandlung
			if (HatVerlauf() || !m_Lage.m_aMassnahmen.IsEmpty())
				hoehe = ZeichneListe(hoehe);
		}
		
		FrameSlot.SetSize(m_wWurzel, breite, hoehe);
		FrameSlot.SetSize(m_wGrund, breite, hoehe);
		FrameSlot.SetSize(m_Zeichner.GetWidget(), breite, hoehe);
		m_Zeichner.Zeige();
		
		foreach (string name, TextWidget text : m_mTexte)
		{
			text.SetVisible(m_Benutzt.Contains(name));
		}
		
		m_wWurzel.SetVisible(true);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void ZeichneKopf(float breite)
	{
		m_Zeichner.Rechteck(0, 0, breite, KOPF_HOEHE, GRUND_KOPF);
		Text("Titel", RAND, 6, 230, "#EV-Lage_Titel", TEXT, 17, fett: true);
		
		int farbe;
		string marke = GetMarke(farbe);
		m_Zeichner.Kreis(breite - RAND - 4, KOPF_HOEHE * 0.5, 4, farbe);
		Text("Marke", breite - RAND - 14 - 340, 9, 340, marke, TEXT, 13, 1);
	}
	
	//------------------------------------------------------------------------------------------------
	protected string GetMarke(out int farbe)
	{
		farbe = LEISE;
		if (m_Lage.Hat(EV_EMerkmal.TOT))
		{
			if (m_Lage.m_iTotSeitS < 0)
				return "#EV-Lage_Tot";
			
			return WidgetManager.Translate("#EV-Lage_TotSeit", GetDauer(m_Lage.m_iTotSeitS));
		}
		
		farbe = BLAU;
		if (m_Lage.Hat(EV_EMerkmal.EINRECHNEN))
			return "#EV-Lage_Einrechnen";
		
		if (m_Lage.Hat(EV_EMerkmal.PAUSE))
		{
			if (m_Lage.m_iWeckAbstandM > 0)
				return WidgetManager.Translate("#EV-Lage_WartetAbstand", m_Lage.m_iWeckAbstandM);
			
			return "#EV-Lage_WartetHand";
		}
		
		farbe = KRITISCH;
		if (m_Lage.Hat(EV_EMerkmal.STILLSTAND))
		{
			if (m_Lage.Hat(EV_EMerkmal.WIRD_GEDRUECKT))
				return "#EV-Lage_StillstandCpr";
			
			return "#EV-Lage_Stillstand";
		}
		
		farbe = WARNUNG;
		if (m_Lage.m_iFaktor > 1)
			return WidgetManager.Translate("#EV-Lage_Langsam", m_Lage.m_iFaktor);
		
		farbe = GRUEN;
		if (IstKurz() || (m_Lage.IstUnverletzt() && m_Lage.HatWirksames()))
		{
			// Hat er schon geblutet, Schmerzen oder wurde behandelt, war er nicht immer gesund
			if (m_Lage.m_iAufgenommen > 0 || m_Lage.m_iSchmerz >= SCHMERZ_AB || !m_Lage.m_aMassnahmen.IsEmpty())
				return "#EV-KeineWunden";
			
			return "#EV-Lage_Unverletzt";
		}
		
		farbe = LEISE;
		return "#EV-Lage_Normal";
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ohne Wunde und Befund, kein Medikament wirkt, und alle fünf Werte sind unauffällig
	bool IstKurz()
	{
		if (!m_Lage || !m_Lage.IstUnverletzt() || m_Lage.HatWirksames())
			return false;
		
		for (EV_ESpur spur = EV_ESpur.BLUT; spur <= EV_ESpur.ATMUNG; spur++)
		{
			if (GetStufe(spur, m_Lage.m_Stand) != EV_EStufe.GUT)
				return false;
		}
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Unterkante
	protected float ZeichneKurzfassung()
	{
		EV_Stand stand = m_Lage.m_Stand;
		float oben = KOPF_HOEHE + 9;
		Befund("Blut", RAND, oben, 100, string.Format("%1 %%", stand.m_iBlut));
		Befund("Puls", RAND + 100, oben, 100, stand.m_iPuls.ToString());
		Befund("Druck", RAND + 200, oben, 110, string.Format("%1/%2", stand.m_iSystolisch, stand.m_iDiastolisch));
		Befund("SpO2", RAND, oben + 40, 100, string.Format("%1 %%", stand.m_iSaettigung));
		Befund("Atmung", RAND + 100, oben + 40, 100, stand.m_iAtmung.ToString());
		Befund("Gehirn", RAND + 200, oben + 40, 110, string.Format("%1 %%", m_Lage.m_iGehirn));
		
		if (m_Lage.m_iSchmerz < SCHMERZ_AB)
			return oben + 86;
		
		Befund("Schmerz", RAND, oben + 80, 100, GetSchmerz());
		return oben + 126;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Zeile unter dem Kopf
	//! \return Unterkante
	protected float ZeichneBefunde()
	{
		float oben = KOPF_HOEHE + 7;
		float unten = oben + 42;
		m_Zeichner.Linie({0, unten, BREITE, unten}, LINIE, 1);
		
		if (m_Lage.Hat(EV_EMerkmal.TOT))
			Befund("Bewusstsein", RAND, oben, 90, "#EV-Lage_Tot");
		else if (m_Lage.Hat(EV_EMerkmal.BEWUSSTLOS))
			Befund("Bewusstsein", RAND, oben, 90, "#EV-Bewusstlos", KRITISCH);
		else
			Befund("Bewusstsein", RAND, oben, 90, "#EV-Wach");
		
		if (m_Lage.Hat(EV_EMerkmal.ZUNGE) && m_Lage.Hat(EV_EMerkmal.ERBROCHENES))
			Befund("Atemweg", 108, oben, 130, "#EV-ZungeErbrochenes", KRITISCH);
		else if (m_Lage.Hat(EV_EMerkmal.ZUNGE))
			Befund("Atemweg", 108, oben, 130, "#EV-ZungeVerlegt", WARNUNG);
		else if (m_Lage.Hat(EV_EMerkmal.ERBROCHENES))
			Befund("Atemweg", 108, oben, 130, "#EV-Erbrochenes", KRITISCH);
		else if (m_Lage.Hat(EV_EMerkmal.TUBUS))
			Befund("Atemweg", 108, oben, 130, "#EV-Larynxtubus");
		else
			Befund("Atemweg", 108, oben, 130, "#EV-Frei");
		
		if (m_Lage.Hat(EV_EMerkmal.MASKE))
			Befund("Sauerstoff", 242, oben, 58, "#EV-Maske");
		
		if (m_Lage.Hat(EV_EMerkmal.SPANNUNG))
			Befund("Lunge", 304, oben, 130, WidgetManager.Translate("#EV-SpannungProzent", m_Lage.m_iPneumothorax), KRITISCH);
		else if (m_Lage.m_iPneumothorax > 0)
			Befund("Lunge", 304, oben, 130, WidgetManager.Translate("#EV-PneumothoraxProzent", m_Lage.m_iPneumothorax), WARNUNG);
		else
			Befund("Lunge", 304, oben, 130, "#EV-Frei");
		
		Befund("Schmerz", 440, oben, 64, GetSchmerz());
		
		int farbe = 0;
		if (m_Lage.m_iGehirn < 50)
			farbe = KRITISCH;
		else if (m_Lage.m_iGehirn < 100)
			farbe = WARNUNG;
		
		Befund("Gehirn", 508, oben, 74, string.Format("%1 %%", m_Lage.m_iGehirn), farbe);
		return unten + 12;
	}
	
	//------------------------------------------------------------------------------------------------
	protected string GetSchmerz()
	{
		if (m_Lage.m_iSchmerz < SCHMERZ_AB)
			return "#EV-Schmerz_Keiner";
		
		if (m_Lage.m_iSchmerz < 35)
			return "#EV-Schmerz_Leicht";
		
		if (m_Lage.m_iSchmerz < 70)
			return "#EV-Schmerz_Mittel";
		
		return "#EV-Schmerz_Stark";
	}
	
	//------------------------------------------------------------------------------------------------
	//! Name klein, Befund darunter. Was nicht stimmt, bekommt einen Punkt davor
	protected void Befund(string name, float x, float y, float breite, string befund, int farbe = 0)
	{
		Text(name + ".Name", x, y, breite, "#EV-Wert_" + name, LEISE, 12);
		
		float einzug = 0;
		if (farbe != 0)
		{
			m_Zeichner.Kreis(x + 4, y + 25, 4, farbe);
			einzug = 12;
		}
		
		Text(name + ".Befund", x + einzug, y + 15, breite - einzug, befund, TEXT, 14);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Die Figur mit ihren Wunden und allem, was angelegt ist
	//! \return Unterkante
	protected float ZeichneFigur(float oben)
	{
		EV_Figurbild.Zeichne(m_Zeichner, m_Lage, RAND + 1, oben);
		
		float y = oben + EV_Figurbild.HOEHE + 2;
		Text("Rechts", RAND + 27, y, 50, "#EV-Rechts", LEISE, 12);
		Text("Links", RAND + 95, y, 50, "#EV-Links", LEISE, 12, 1);
		return y + 15;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Die fünf Werte, mit Kurve, sobald es einen Verlauf gibt
	//! \return Unterkante
	protected float ZeichneWerte(float oben)
	{
		array<ref EV_Stand> reihe = {};
		array<float> orte = {};
		SammleKurve(reihe, orte);
		
		bool kochsalz = false;
		bool tot = m_Lage.Hat(EV_EMerkmal.TOT);
		float y = oben;
		for (EV_ESpur spur = EV_ESpur.BLUT; spur <= EV_ESpur.ATMUNG; spur++)
		{
			Text(spur.ToString() + ".Spur", NAME_X, y + 11, KURVE_X - NAME_X - 8, GetSpurname(spur), LEISE, 14);
			
			if (reihe.IsEmpty())
				m_Zeichner.Linie({KURVE_X, y + KURVE_HOEHE * 0.5, KURVE_X + KURVE_BREITE, y + KURVE_HOEHE * 0.5}, LINIE, 1);
			else if (ZeichneKurve(spur, y, reihe, orte))
				kochsalz = true;
			
			ZeichneWert(spur, y, m_Lage.m_Stand);
			y += KURVE_HOEHE + ABSTAND;
		}
		
		if (reihe.IsEmpty())
		{
			string grund = "#EV-VerlaufFolgt";
			if (tot)
				grund = "#EV-KeinVerlauf";
			
			y += ABSTAND;
			m_Zeichner.GestrichelterRahmen(NAME_X, y, BREITE - RAND - NAME_X, 48, LINIE);
			Text("OhneVerlauf", NAME_X, y + 15, BREITE - RAND - NAME_X, grund, LEISE, 14, 0.5);
			return y + 48;
		}
		
		ZeichneCpr(y, reihe, orte);
		y += BAHN_HOEHE + 2;
		ZeichneAchse(y, tot);
		
		y += 22;
		string erklaerung;
		if (IstBeginnZuSehen(orte))
			erklaerung = WidgetManager.Translate("#EV-Erklaerung_Beginn") + " ";
		
		if (kochsalz)
			erklaerung += WidgetManager.Translate("#EV-Erklaerung_Kochsalz");
		
		Text("Erklaerung", NAME_X, y, BREITE - RAND - NAME_X, erklaerung, LEISE, 12);
		return y + 15;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Unter den Kurven und mit derselben Zeitachse
	protected void ZeichneCpr(float y, notnull array<ref EV_Stand> reihe, notnull array<float> orte)
	{
		array<bool> cpr = {};
		foreach (EV_Stand stand : reihe)
		{
			cpr.Insert(stand.m_bCpr);
		}
		
		m_Zeichner.Rechteck(KURVE_X, y, KURVE_BREITE, BAHN_HOEHE, GRUND_KURVE);
		array<float> abschnitte = SammleAbschnitte(cpr, orte);
		for (int i = 0; i < abschnitte.Count(); i += 2)
		{
			m_Zeichner.Rechteck(abschnitte[i], y + 3, abschnitte[i + 1] - abschnitte[i], BAHN_HOEHE - 6, BEHANDLUNG);
		}
		
		ZeichneBeginn(y, BAHN_HOEHE, orte);
		
		string wert = "#EV-Keine";
		if (m_Lage.Hat(EV_EMerkmal.WIRD_GEDRUECKT) && !m_Lage.Hat(EV_EMerkmal.TOT))
			wert = "#EV-Laeuft";
		else if (!abschnitte.IsEmpty())
			wert = WidgetManager.Translate("#EV-Anzahl_Mal", abschnitte.Count() / 2);
		
		Text("CPR.Bahn", NAME_X, y + 1, KURVE_X - NAME_X - 8, "#EV-Wert_CPR", LEISE, 14);
		Text("CPR.Bahnwert", BREITE - RAND - WERT_BREITE, y + 2, WERT_BREITE, wert, LEISE, 12, 1);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Blaue Fläche hinter der Kurve, so lange ein Beutel lief
	//! \return ob überhaupt einer lief
	protected bool ZeichneKochsalz(float y, notnull array<ref EV_Stand> reihe, notnull array<float> orte)
	{
		array<bool> kochsalz = {};
		foreach (EV_Stand stand : reihe)
		{
			kochsalz.Insert(stand.m_bKochsalz);
		}
		
		array<float> abschnitte = SammleAbschnitte(kochsalz, orte);
		for (int i = 0; i < abschnitte.Count(); i += 2)
		{
			float breite = abschnitte[i + 1] - abschnitte[i];
			m_Zeichner.Rechteck(abschnitte[i], y, breite, KURVE_HOEHE, KOCHSALZ);
			m_Zeichner.Rechteck(abschnitte[i], y, breite, 2, KOCHSALZ_RAND);
		}
		
		return !abschnitte.IsEmpty();
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Anfang und Ende abwechselnd, auf der Zeitachse
	protected array<float> SammleAbschnitte(notnull array<bool> laeuft, notnull array<float> orte)
	{
		array<float> abschnitte = {};
		float beginn = 0;
		bool war = false;
		foreach (int i, bool ist : laeuft)
		{
			if (ist && !war)
				beginn = Math.Min(orte[i], KURVE_X + KURVE_BREITE - 2);
			
			bool letzter = i == laeuft.Count() - 1;
			if ((war && !ist) || (ist && letzter))
			{
				abschnitte.Insert(beginn);
				abschnitte.Insert(Math.Max(orte[i], beginn + 2));
			}
			
			war = ist;
		}
		
		return abschnitte;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Was getan wurde, das Neueste oben links. Beide Spalten sind gleich lang, bei ungerader Zahl hat die linke eine Zeile mehr
	//! \return Unterkante
	protected float ZeichneListe(float oben)
	{
		m_Zeichner.Linie({0, oben, BREITE, oben}, LINIE, 1);
		float y = oben + 9;
		Text("Behandlung", RAND, y, SPALTE_BREITE, "#EV-Behandlung", LEISE, 14);
		if (m_Lage.m_iWeggefallen > 0)
			Text("Weggefallen", RAND + SPALTE_BREITE, y + 1, BREITE - 2 * RAND - SPALTE_BREITE, WidgetManager.Translate("#EV-NichtGezeigt", m_Lage.m_iWeggefallen), LEISE, 12, 1);
		
		y += 23;
		int anzahl = m_Lage.m_aMassnahmen.Count();
		if (anzahl == 0)
		{
			Text("OhneBehandlung", RAND, y, SPALTE_BREITE, "#EV-Keine", LEISE, 14);
			return y + ZEILE_HOEHE + 7;
		}
		
		int zeilen = (anzahl + 1) / 2;
		for (int i = 0; i < anzahl; i++)
		{
			int spalte = i / zeilen;
			int zeile = i - spalte * zeilen;
			ZeichneMassnahme(i, m_Lage.m_aMassnahmen[anzahl - 1 - i], RAND + spalte * (BREITE - 2 * RAND - SPALTE_BREITE), y + zeile * ZEILE_HOEHE);
		}
		
		return y + zeilen * ZEILE_HOEHE + 7;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void ZeichneMassnahme(int nr, notnull EV_Massnahme massnahme, float x, float y)
	{
		string text = WidgetManager.Translate(GetMassnahmenname(massnahme));
		string zusatz = GetZusatz(massnahme);
		if (!zusatz.IsEmpty())
			text = text + "  " + string.Format(FARBE_ZUSATZ, zusatz);
		
		string name = "Massnahme." + nr.ToString();
		Text(name + ".Zeit", x, y, ZEIT_BREITE, "-" + GetDauer(massnahme.m_iAlterS), LEISE, 14);
		Text(name, x + ZEIT_BREITE, y, SPALTE_BREITE - ZEIT_BREITE, text, TEXT, 14, mehrfarbig: true);
	}
	
	//------------------------------------------------------------------------------------------------
	protected static string GetMassnahmenname(notnull EV_Massnahme massnahme)
	{
		switch (massnahme.m_iArt)
		{
			case EV_EMassnahme.VERBAND:
				return "#EV-Verband";
			
			case EV_EMassnahme.TOURNIQUET:
				return "#EV-Tourniquet";
			
			case EV_EMassnahme.RIECHSALZ:
				return "#EV-Riechsalz";
		}
		
		return "#EV-Medikament_" + typename.EnumToString(ACE_Medical_EDrugType, massnahme.m_iArt - EV_EMassnahme.MEDIKAMENT);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Wo, oder bei einem Medikament wie stark es noch wirkt
	protected string GetZusatz(notnull EV_Massnahme massnahme)
	{
		if (massnahme.m_iRegion >= 0)
			return WidgetManager.Translate("#EV-Region_" + typename.EnumToString(ECharacterHitZoneGroup, EV_Lage.REGIONEN[massnahme.m_iRegion]));
		
		if (!massnahme.IstMedikament() || m_Lage.Hat(EV_EMerkmal.TOT))
			return string.Empty;
		
		string stufe = WidgetManager.Translate(GetWirkstufe(massnahme));
		if (massnahme.m_iWirkung < EV_Massnahme.WIRKT_AB)
			return stufe;
		
		return string.Format("%1, %2 %%", stufe, massnahme.m_iWirkung);
	}
	
	//------------------------------------------------------------------------------------------------
	protected static string GetWirkstufe(notnull EV_Massnahme massnahme)
	{
		if (massnahme.m_iWirkung >= EV_Massnahme.HOEHEPUNKT_AB)
			return "#EV-Wirkung_Hoehepunkt";
		
		if (massnahme.m_bSteigt)
			return "#EV-Wirkung_Steigt";
		
		if (massnahme.m_iWirkung >= EV_Massnahme.DEUTLICH_AB)
			return "#EV-Wirkung_LaesstNach";
		
		if (massnahme.m_iWirkung >= EV_Massnahme.WIRKT_AB)
			return "#EV-Wirkung_KlingtAus";
		
		return "#EV-Wirkung_Keine";
	}
	
	//------------------------------------------------------------------------------------------------
	//! Solange der Verlauf noch keine 10 min lang ist
	protected bool IstBeginnZuSehen(notnull array<float> orte)
	{
		return orte[0] > KURVE_X + 1;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void ZeichneBeginn(float y, float hoehe, notnull array<float> orte)
	{
		if (IstBeginnZuSehen(orte))
			m_Zeichner.Gestrichelt(orte[0], y, orte[0], y + hoehe, BLAU, 1.5);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Wer als Toter gesetzt wird oder sofort stirbt, hat nur den Stand aus dem Augenblick des Todes
	protected bool HatVerlauf()
	{
		if (m_Lage.Hat(EV_EMerkmal.TOT))
			return m_aVerlauf.Count() > 1;
		
		return !m_aVerlauf.IsEmpty();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Stände und wo sie auf der Zeitachse liegen. Ganz rechts steht, was gerade gilt
	protected void SammleKurve(notnull array<ref EV_Stand> reihe, notnull array<float> orte)
	{
		if (!HatVerlauf())
			return;
		
		int anzahl = m_aVerlauf.Count();
		foreach (int i, EV_Stand stand : m_aVerlauf)
		{
			float alterS = m_Lage.m_iStandAlterMS * 0.001 + (anzahl - 1 - i) * EV_Verlauf.ABSTAND_S;
			if (alterS > VERLAUF_S)
				continue;
			
			reihe.Insert(stand);
			orte.Insert(KURVE_X + KURVE_BREITE * (1 - alterS / VERLAUF_S));
		}
		
		if (reihe.IsEmpty())
			return;
		
		// Bei Toten fällt die Kurve hier auf 0, wie ACE es setzt
		reihe.Insert(m_Lage.m_Stand);
		orte.Insert(KURVE_X + KURVE_BREITE);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return ob in dieser Kurve Kochsalz zu sehen ist
	protected bool ZeichneKurve(EV_ESpur spur, float y, notnull array<ref EV_Stand> reihe, notnull array<float> orte)
	{
		m_Zeichner.Rechteck(KURVE_X, y, KURVE_BREITE, KURVE_HOEHE, GRUND_KURVE);
		for (int minute = 2; minute < 10; minute += 2)
		{
			float x = KURVE_X + KURVE_BREITE * (1 - minute * 60 / VERLAUF_S);
			m_Zeichner.Linie({x, y, x, y + KURVE_HOEHE}, LINIE, 1);
		}
		
		bool kochsalz = spur == EV_ESpur.BLUT && ZeichneKochsalz(y, reihe, orte);
		
		if (spur == EV_ESpur.DRUCK)
		{
			array<float> oben = {};
			array<float> unten = {};
			foreach (int i, EV_Stand stand : reihe)
			{
				oben.Insert(orte[i]);
				oben.Insert(y + GetHoehe(spur, stand.m_iSystolisch));
				unten.Insert(orte[i]);
				unten.Insert(y + GetHoehe(spur, stand.m_iDiastolisch));
			}
			
			m_Zeichner.Band(oben, unten, ARGB(56, 201, 209, 216));
			ZeichneLinie(spur, y, reihe, orte, true);
		}
		
		ZeichneLinie(spur, y, reihe, orte, false);
		ZeichneBeginn(y, KURVE_HOEHE, orte);
		return kochsalz;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ein Linienzug je Abschnitt mit gleicher Einstufung
	//! \param[in] untererDruck die zweite Linie beim Blutdruck
	protected void ZeichneLinie(EV_ESpur spur, float y, notnull array<ref EV_Stand> reihe, notnull array<float> orte, bool untererDruck)
	{
		array<float> punkte = {};
		EV_EStufe stufe = EV_EStufe.GUT;
		
		foreach (int i, EV_Stand stand : reihe)
		{
			float hoehe = y + GetHoehe(spur, GetWert(spur, stand, untererDruck));
			EV_EStufe neueStufe = GetStufe(spur, stand);
			if (i > 1 && neueStufe != stufe)
			{
				m_Zeichner.Linie(punkte, GetStufenfarbe(stufe), 2);
				
				// Der neue Abschnitt beginnt am letzten Punkt des alten
				int letzter = punkte.Count() - 2;
				float letztesX = punkte[letzter];
				float letztesY = punkte[letzter + 1];
				punkte = {letztesX, letztesY};
			}
			
			punkte.Insert(orte[i]);
			punkte.Insert(hoehe);
			stufe = neueStufe;
		}
		
		m_Zeichner.Linie(punkte, GetStufenfarbe(stufe), 2);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void ZeichneWert(EV_ESpur spur, float y, notnull EV_Stand stand)
	{
		float rechts = BREITE - RAND;
		string name = spur.ToString();
		string wert = GetWert(spur, stand, false).ToString();
		if (spur == EV_ESpur.DRUCK)
			wert = string.Format("%1/%2", stand.m_iSystolisch, stand.m_iDiastolisch);
		
		string einheit = GetEinheit(spur);
		float platz = 0;
		if (!einheit.IsEmpty())
		{
			platz = 28;
			Text(name + ".Einheit", rechts - platz + 4, y + 7, platz - 4, einheit, LEISE, 12);
		}
		
		Text(name + ".Wert", rechts - WERT_BREITE, y + 2, WERT_BREITE - platz, wert, TEXT, 18, 1);
		
		EV_EStufe stufe = GetStufe(spur, stand);
		if (stufe == EV_EStufe.GUT)
			return;
		
		string wort = "#EV-Stufe_Kritisch";
		if (stufe == EV_EStufe.AUFFAELLIG)
			wort = "#EV-Stufe_Niedrig";
		
		if (stufe == EV_EStufe.AUFFAELLIG && IstHoch(spur, stand))
			wort = "#EV-Stufe_Hoch";
		
		m_Zeichner.Kreis(rechts - 4, y + 32, 3.5, GetStufenfarbe(stufe));
		Text(name + ".Stufe", rechts - WERT_BREITE, y + 24, WERT_BREITE - 12, wort, LEISE, 12, 1);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void ZeichneAchse(float y, bool tot)
	{
		Text("Achse.10", KURVE_X, y, 50, WidgetManager.Translate("#EV-Achse_Minuten", -10), LEISE, 12);
		for (int minute = 2; minute < 10; minute += 2)
		{
			float x = KURVE_X + KURVE_BREITE * (1 - minute * 60 / VERLAUF_S);
			if (minute < 8)
				Text("Achse." + minute.ToString(), x - 10, y, 20, (-minute).ToString(), LEISE, 12, 0.5);
		}
		
		string ende = "#EV-Achse_Jetzt";
		if (tot)
			ende = "#EV-Achse_Tod";
		
		Text("Achse.0", KURVE_X + KURVE_BREITE - 50, y, 50, ende, LEISE, 12, 1);
	}
	
	//------------------------------------------------------------------------------------------------
	protected static string GetSpurname(EV_ESpur spur)
	{
		switch (spur)
		{
			case EV_ESpur.BLUT:
				return "#EV-Wert_Blut";
			
			case EV_ESpur.PULS:
				return "#EV-Wert_Puls";
			
			case EV_ESpur.DRUCK:
				return "#EV-Wert_Druck";
			
			case EV_ESpur.SAETTIGUNG:
				return "#EV-Wert_SpO2";
		}
		
		return "#EV-Wert_Atmung";
	}
	
	//------------------------------------------------------------------------------------------------
	protected static string GetEinheit(EV_ESpur spur)
	{
		switch (spur)
		{
			case EV_ESpur.BLUT:
			case EV_ESpur.SAETTIGUNG:
				return "%";
			
			case EV_ESpur.PULS:
			case EV_ESpur.ATMUNG:
				return "/min";
		}
		
		return string.Empty;
	}
	
	//------------------------------------------------------------------------------------------------
	protected static int GetWert(EV_ESpur spur, notnull EV_Stand stand, bool untererDruck)
	{
		switch (spur)
		{
			case EV_ESpur.BLUT:
				return stand.m_iBlut;
			
			case EV_ESpur.PULS:
				return stand.m_iPuls;
			
			case EV_ESpur.SAETTIGUNG:
				return stand.m_iSaettigung;
			
			case EV_ESpur.ATMUNG:
				return stand.m_iAtmung;
		}
		
		if (untererDruck)
			return stand.m_iDiastolisch;
		
		return stand.m_iSystolisch;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Abstand von der Oberkante der Kurve
	protected static float GetHoehe(EV_ESpur spur, int wert)
	{
		float von = 0;
		float bis = 100;
		switch (spur)
		{
			case EV_ESpur.PULS:
				bis = 180;
				break;
			
			case EV_ESpur.DRUCK:
				bis = 160;
				break;
			
			case EV_ESpur.SAETTIGUNG:
				von = 50;
				break;
			
			case EV_ESpur.ATMUNG:
				bis = 40;
				break;
		}
		
		return KURVE_HOEHE - 2 - (Math.Clamp(wert, von, bis) - von) / (bis - von) * (KURVE_HOEHE - 4);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Kritisch heißt: nahe an dem, was ACE tödlich oder bewusstlos rechnet
	protected static EV_EStufe GetStufe(EV_ESpur spur, notnull EV_Stand stand)
	{
		switch (spur)
		{
			case EV_ESpur.BLUT:
				return Stufe(stand.m_iBlut <= 40, stand.m_iBlut <= 70);
			
			case EV_ESpur.PULS:
				return Stufe(stand.m_iPuls < 30 || stand.m_iPuls > 200, stand.m_iPuls < 40 || stand.m_iPuls > 130);
			
			case EV_ESpur.DRUCK:
			{
				float mittel = (stand.m_iSystolisch + 2 * stand.m_iDiastolisch) / 3.0;
				return Stufe(mittel < 39, mittel < 53);
			}
			
			case EV_ESpur.SAETTIGUNG:
				return Stufe(stand.m_iSaettigung < 75, stand.m_iSaettigung < 85);
		}
		
		return Stufe(stand.m_iAtmung < 1, stand.m_iAtmung < 8 || stand.m_iAtmung > 28);
	}
	
	//------------------------------------------------------------------------------------------------
	protected static EV_EStufe Stufe(bool kritisch, bool auffaellig)
	{
		if (kritisch)
			return EV_EStufe.KRITISCH;
		
		if (auffaellig)
			return EV_EStufe.AUFFAELLIG;
		
		return EV_EStufe.GUT;
	}
	
	//------------------------------------------------------------------------------------------------
	protected static bool IstHoch(EV_ESpur spur, notnull EV_Stand stand)
	{
		return (spur == EV_ESpur.PULS && stand.m_iPuls > 130) || (spur == EV_ESpur.ATMUNG && stand.m_iAtmung > 28);
	}
	
	//------------------------------------------------------------------------------------------------
	protected static int GetStufenfarbe(EV_EStufe stufe)
	{
		switch (stufe)
		{
			case EV_EStufe.AUFFAELLIG:
				return WARNUNG;
			
			case EV_EStufe.KRITISCH:
				return KRITISCH;
		}
		
		return KURVE;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Minuten und Sekunden, 4:10
	protected static string GetDauer(int sekunden)
	{
		int minuten = sekunden / 60;
		int rest = sekunden - minuten * 60;
		return string.Format("%1:%2", minuten, rest.ToString(2));
	}
	
	//------------------------------------------------------------------------------------------------
	//! Legt den Text beim ersten Mal an, danach ändert sich nur sein Inhalt. Neu anlegen ließe ihn jede Sekunde flackern
	//! \param[in] name derselbe Name muss immer dieselbe Ausrichtung und Schrift haben
	//! \param[in] ausrichtung 0 links im Feld, 0.5 in der Mitte, 1 rechts
	//! \param[in] mehrfarbig der Text enthält eigene Farben
	protected void Text(string name, float x, float y, float breite, string text, int farbe, int groesse, float ausrichtung = 0, bool fett = false, bool mehrfarbig = false)
	{
		TextWidget widget = m_mTexte.Get(name);
		if (!widget)
		{
			WidgetFlags merkmale = WidgetFlags.VISIBLE | WidgetFlags.IGNORE_CURSOR | WidgetFlags.NOFOCUS | WidgetFlags.INHERIT_COLOR | WidgetFlags.BLEND;
			WidgetType art = WidgetType.TextWidgetTypeID;
			if (mehrfarbig)
				art = WidgetType.RichTextWidgetTypeID;
			
			widget = TextWidget.Cast(m_wWurzel.GetWorkspace().CreateWidget(art, merkmale, Color.White, 2, m_wWurzel));
			if (!widget)
				return;
			
			if (fett)
				widget.SetFont(SCHRIFT_FETT);
			else
				widget.SetFont(SCHRIFT);
			
			widget.SetExactFontSize(groesse);
			
			// So breit wie sein Text und am Feld ausgerichtet: In einem festen Feld stünde er immer in der Mitte
			FrameSlot.SetSizeToContent(widget, true);
			FrameSlot.SetAlignment(widget, ausrichtung, 0.5);
			m_mTexte.Insert(name, widget);
		}
		
		m_Benutzt.Insert(name);
		FrameSlot.SetPos(widget, x + breite * ausrichtung, y + groesse * 0.75);
		widget.SetColor(Color.FromIntSRGB(farbe));
		widget.SetText(text);
	}
}

//------------------------------------------------------------------------------------------------
enum EV_ESpur
{
	BLUT,
	PULS,
	DRUCK,
	SAETTIGUNG,
	ATMUNG
}

//------------------------------------------------------------------------------------------------
enum EV_EStufe
{
	GUT,
	AUFFAELLIG,
	KRITISCH
}
