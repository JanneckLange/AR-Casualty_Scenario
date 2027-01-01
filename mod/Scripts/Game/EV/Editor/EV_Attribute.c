//------------------------------------------------------------------------------------------------
//! Gemeinsames aller Felder in "Eigenschaften bearbeiten". Gelesen und gesammelt wird auf dem Server, die Abhängigkeiten laufen beim Game Master.
//! Regler nehmen ihre Grenzen aus Edit.conf, die übrigen Felder überschreiben GetEntries
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_BasisAttribut : SCR_BaseValueListEditorAttribute
{
	protected static const float GEFUELLT = -1;     //!< in [2]: Von einer Vorlage gefüllt. So gilt das Feld immer als geändert und wird gesendet
	protected static bool s_bVorlageFuellt = false; //!< Dann ist eine Änderung nicht von Hand
	protected vector m_vAnfang;                     //!< Wert beim Öffnen
	
	//------------------------------------------------------------------------------------------------
	//! Wert an der Figur
	protected vector Lies(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		return vector.Zero;
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Sammle(notnull EV_Fensterauftrag auftrag, vector wert)
	{
	}
	
	//------------------------------------------------------------------------------------------------
	//! Wert, den eine Vorlage hier einträgt
	protected vector AusVorlage(notnull EV_Vorlage vorlage)
	{
		return vector.Zero;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Macht abhängige Felder grau oder wieder wählbar. Das Spiel behält diesen Zustand sonst bis zum nächsten Öffnen
	protected void AktualisiereAbhaengige(float wert, notnull SCR_AttributesManagerEditorComponent manager)
	{
	}
	
	//------------------------------------------------------------------------------------------------
	protected void BeimOeffnen(notnull SCR_AttributesManagerEditorComponent manager)
	{
	}
	
	//------------------------------------------------------------------------------------------------
	protected void VonHandGeaendert(notnull SCR_BaseEditorAttributeVar var, notnull SCR_AttributesManagerEditorComponent manager)
	{
	}
	
	//------------------------------------------------------------------------------------------------
	//! Sonst landeten die Felder in gespeicherten Sitzungen und würden beim Laden gesetzt
	override bool IsSerializable()
	{
		return false;
	}
	
	//------------------------------------------------------------------------------------------------
	override SCR_BaseEditorAttributeVar ReadVariable(Managed item, SCR_AttributesManagerEditorComponent manager)
	{
		SCR_CharacterDamageManagerComponent verwaltung = EV_Fensterwerte.GetVerwaltung(item);
		if (!verwaltung)
			return null;
		
		return SCR_BaseEditorAttributeVar.CreateVector(Lies(verwaltung));
	}
	
	//------------------------------------------------------------------------------------------------
	override void WriteVariable(Managed item, SCR_BaseEditorAttributeVar var, SCR_AttributesManagerEditorComponent manager, int playerID)
	{
		if (!var || !manager)
			return;
		
		EV_Fensterauftrag auftrag = manager.EV_GetAuftrag(item);
		if (auftrag)
			Sammle(auftrag, var.GetVector());
	}
	
	//------------------------------------------------------------------------------------------------
	override void UpdateInterlinkedVariables(SCR_BaseEditorAttributeVar var, SCR_AttributesManagerEditorComponent manager, bool isInit = false)
	{
		if (!manager)
			return;
		
		// Ein übergeordnetes Feld kann dieses beim Öffnen schon abgelegt haben
		if (isInit)
			var = GetVariableOrCopy();
		
		vector wert;
		if (var)
			wert = var.GetVector();
		
		if (isInit)
		{
			m_vAnfang = wert;
			BeimOeffnen(manager);
		}
		else if (var && !s_bVorlageFuellt)
		{
			// Sonst stellt das Spiel ein angehaktes Feld beim nächsten Anzeigen wieder auf seinen Standard
			if (GetHasConflictingValues())
				SetInitCalled(true);
			
			VonHandGeaendert(var, manager);
		}
		
		AktualisiereAbhaengige(wert[0], manager);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Von der Vorlage gerufen
	void EV_Fuelle(notnull EV_Vorlage vorlage, notnull SCR_AttributesManagerEditorComponent manager)
	{
		vector wert = AusVorlage(vorlage);
		wert[2] = GEFUELLT;
		SetzeFeld(this, wert, true);
		AktualisiereAbhaengige(wert[0], manager);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Vorlage zurück auf "keine"
	void EV_StelleAnfangHer(notnull SCR_AttributesManagerEditorComponent manager)
	{
		SetzeFeld(this, m_vAnfang, false);
		AktualisiereAbhaengige(m_vAnfang[0], manager);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Was zum Fall gehört, ist bei "Gemischt" grau: Jede Figur bekommt dort einen anderen
	bool EV_GehoertZumFall()
	{
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	void EV_Schalte(bool waehlbar)
	{
		Enable(waehlbar);
		LegeAb(this);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Haben die ausgewählten Figuren hier verschiedene Werte, schickt das Spiel das Feld nur, wenn es als überschrieben gilt.
	//! Ohne InitCalled stellte es ein solches Feld beim ersten Anzeigen auf seinen Standard zurück
	protected static void SetzeFeld(notnull SCR_BaseEditorAttribute feld, vector wert, bool ueberschreibt)
	{
		feld.SetVariable(SCR_BaseEditorAttributeVar.CreateVector(wert));
		feld.ClearCopyVar();
		
		if (!feld.GetHasConflictingValues())
			return;
		
		feld.SetInitCalled(true);
		feld.SetIsOverridingValues(ueberschreibt);
		LegeAb(feld);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ein Feld mit verschiedenen Werten und ohne Haken darf keine Variable haben, sonst sendet das Spiel sie. Es legt sie selbst genauso ab.
	//! Ohne InitCalled verwürfe es das Abgelegte beim ersten Anzeigen
	protected static void LegeAb(notnull SCR_BaseEditorAttribute feld)
	{
		if (!feld.GetHasConflictingValues() || feld.GetIsOverridingValues() || !feld.GetVariable())
			return;
		
		feld.CreateCopyVariable();
		feld.ClearVar();
		feld.SetInitCalled(true);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Macht ein Feld grau oder wählbar. Das Spiel holt dabei auch abgelegte Werte zurück
	protected static void Schalte(notnull SCR_AttributesManagerEditorComponent manager, typename art, bool waehlbar)
	{
		SCR_BaseEditorAttribute feld = manager.GetAttributeRef(art);
		if (!feld)
			return;
		
		feld.Enable(waehlbar);
		LegeAb(feld);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Rückt ein Feld ein. Bei verschiedenen Werten nicht: Ein eingerücktes Feld legt das Spiel dann nicht ab und sendet seinen Standard
	protected static void RueckeEin(notnull SCR_AttributesManagerEditorComponent manager, typename art)
	{
		SCR_BaseEditorAttribute feld = manager.GetAttributeRef(art);
		if (feld && !feld.GetHasConflictingValues())
			feld.SetAsSubAttribute();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Das Spiel merkt sich das Einrücken über das Schließen hinaus
	override bool GetIsSubAttribute()
	{
		return super.GetIsSubAttribute() && !GetHasConflictingValues();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Die Figuren haben hier verschiedene Werte und niemand hat einen gewählt
	protected bool IstOffen()
	{
		return GetHasConflictingValues() && !GetIsOverridingValues();
	}
}

//------------------------------------------------------------------------------------------------
//! Feld mit einem einzelnen Wert der Figur
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_EinzelAttribut : EV_BasisAttribut
{
	//------------------------------------------------------------------------------------------------
	protected EV_EFeld GetFeld();
	
	//------------------------------------------------------------------------------------------------
	override protected vector Lies(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		return EV_Fensterwerte.Lies(verwaltung, GetFeld());
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Sammle(notnull EV_Fensterauftrag auftrag, vector wert)
	{
		auftrag.Merke(GetFeld(), wert);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected vector AusVorlage(notnull EV_Vorlage vorlage)
	{
		return EV_Fensterwerte.AusVorlage(vorlage, GetFeld());
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_JaNeinAttribut : EV_EinzelAttribut
{
	//------------------------------------------------------------------------------------------------
	override int GetEntries(notnull array<ref SCR_BaseEditorAttributeEntry> outEntries)
	{
		outEntries.Insert(new SCR_BaseEditorAttributeEntryText("#EV-Nein"));
		outEntries.Insert(new SCR_BaseEditorAttributeEntryText("#EV-Ja"));
		return outEntries.Count();
	}
}

//------------------------------------------------------------------------------------------------
//! Füllt beim Auswählen alle übrigen Felder aus, auch den Blutregler des Spiels und Felder in Reitern, die noch nie offen waren
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_VorlageAttribut : EV_EinzelAttribut
{
	protected vector m_vAnfangBlut;
	protected bool m_bGemischt = false;      //!< Die Felder des Falls sind gerade grau
	protected bool m_bBlutWaehlbar = true;   //!< war der Blutregler des Spiels vorher
	
	//------------------------------------------------------------------------------------------------
	override protected EV_EFeld GetFeld()
	{
		return EV_EFeld.VORLAGE;
	}
	
	//------------------------------------------------------------------------------------------------
	override int GetEntries(notnull array<ref SCR_BaseEditorAttributeEntry> outEntries)
	{
		outEntries.Insert(new SCR_BaseEditorAttributeEntryText("#EV-Vorlage_Keine"));
		
		EV_VorlagenListe liste = EV_VorlagenListe.GetInstance();
		if (!liste)
			return outEntries.Count();
		
		array<EV_Vorlage> vorlagen = {};
		liste.GetVorlagen(vorlagen);
		foreach (EV_Vorlage vorlage : vorlagen)
		{
			outEntries.Insert(new SCR_BaseEditorAttributeEntryText(GetText(vorlage)));
		}
		
		// Eine Verteilung auf einen Einzigen wäre immer derselbe Fall. Ist sie schon gewählt, bleibt der Eintrag, auch wenn inzwischen jemand gestorben ist
		SCR_AttributesManagerEditorComponent manager = SCR_AttributesManagerEditorComponent.Cast(SCR_AttributesManagerEditorComponent.GetInstance(SCR_AttributesManagerEditorComponent));
		if (manager && !vorlagen.IsEmpty() && (m_bGemischt || EV_Fensterwerte.ZaehleNpc(manager) > 1))
			outEntries.Insert(new SCR_BaseEditorAttributeEntryText(GetTextGemischt()));
		
		return outEntries.Count();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Farbpunkt, Sichtungskategorie und Verletzung. Übersetzt wird hier, denn mitten in einem Text erkennt das Spiel Schlüssel nicht
	static string GetText(notnull EV_Vorlage vorlage)
	{
		string punkt = string.Format("<color rgba='%1'><image set='%2' name='circle' scale='1'/></color>", GetFarbe(vorlage.m_eKlasse), UIConstants.ICONS_IMAGE_SET);
		string klasse = WidgetManager.Translate("#EV-Klasse_" + typename.EnumToString(EV_ESichtungsklasse, vorlage.m_eKlasse));
		return string.Format("%1  %2: %3", punkt, klasse, WidgetManager.Translate(vorlage.m_sTitel));
	}
	
	//------------------------------------------------------------------------------------------------
	static string GetTextGemischt()
	{
		string punkte;
		for (int klasse = 0; klasse <= EV_ESichtungsklasse.TOT; klasse++)
		{
			punkte += string.Format("<color rgba='%1'><image set='%2' name='circle' scale='0.6'/></color>", GetFarbe(klasse), UIConstants.ICONS_IMAGE_SET);
		}
		
		return string.Format("%1  %2", punkte, WidgetManager.Translate("#EV-Vorlage_Gemischt"));
	}
	
	//------------------------------------------------------------------------------------------------
	protected static string GetFarbe(EV_ESichtungsklasse klasse)
	{
		switch (klasse)
		{
			case EV_ESichtungsklasse.T1:
				return "224, 53, 43, 255";
			
			case EV_ESichtungsklasse.T2:
				return "255, 223, 58, 255";
			
			case EV_ESichtungsklasse.T3:
				return "63, 176, 75, 255";
			
			case EV_ESichtungsklasse.T4:
				return "61, 134, 245, 255";
		}
		
		return "72, 76, 80, 255"; // Schwarz wäre auf der dunklen Liste nicht zu sehen
	}
	
	//------------------------------------------------------------------------------------------------
	//! Gelesen wird immer "keine". Verschieden wären höchstens Blutmenge und Todesgrenze
	override bool GetHasConflictingValues()
	{
		return false;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void BeimOeffnen(notnull SCR_AttributesManagerEditorComponent manager)
	{
		s_bVorlageFuellt = false;
		m_bGemischt = false;
		
		SCR_BaseEditorAttribute blut = manager.GetAttributeRef(SCR_BloodEditorAttribute);
		if (blut && blut.GetVariableOrCopy())
			m_vAnfangBlut = blut.GetVariableOrCopy().GetVector();
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void VonHandGeaendert(notnull SCR_BaseEditorAttributeVar var, notnull SCR_AttributesManagerEditorComponent manager)
	{
		EV_Vorlage vorlage = EV_Fensterwerte.GetVorlage(var.GetInt());
		bool gemischt = EV_Fensterwerte.IstGemischt(var.GetInt());
		
		// Pause und Tempo füllt "Gemischt" wie jede Vorlage. Was sonst in ihr steht, liest dann niemand
		EV_Vorlage fuerAlle = vorlage;
		if (gemischt)
			fuerAlle = new EV_Vorlage();
		
		EV_Entsperre(manager);
		array<SCR_BaseEditorAttribute> felder = {};
		manager.GetActiveAttributesOfType(EV_BasisAttribut, felder, true, this);
		
		s_bVorlageFuellt = true;
		bool verschieden = false;
		foreach (SCR_BaseEditorAttribute eintrag : felder)
		{
			EV_BasisAttribut feld = EV_BasisAttribut.Cast(eintrag);
			bool grau = gemischt && feld.EV_GehoertZumFall();
			if (fuerAlle && !grau)
				feld.EV_Fuelle(fuerAlle, manager);
			else
				feld.EV_StelleAnfangHer(manager);
			
			if (grau)
				feld.EV_Schalte(false);
			
			verschieden = verschieden || feld.GetHasConflictingValues();
		}
		
		SCR_BaseEditorAttribute blut = manager.GetAttributeRef(SCR_BloodEditorAttribute);
		if (blut)
			SetzeBlut(blut, vorlage, var);
		
		if (gemischt)
			Sperre(blut);
		
		s_bVorlageFuellt = false;
		
		// Den Haken eines schon angezeigten Felds stellt das Spiel nur beim Aufbauen des Reiters
		if (verschieden)
			GetGame().GetCallqueue().CallLater(BaueReiterNeu);
	}
	
	//------------------------------------------------------------------------------------------------
	protected void Sperre(SCR_BaseEditorAttribute blut)
	{
		m_bGemischt = true;
		if (!blut)
			return;
		
		m_bBlutWaehlbar = blut.IsEnabled();
		blut.Enable(false);
		LegeAb(blut);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Auch beim Schließen gerufen: Das Spiel behielte graue Felder bis ins nächste Fenster
	void EV_Entsperre(notnull SCR_AttributesManagerEditorComponent manager)
	{
		if (!m_bGemischt)
			return;
		
		m_bGemischt = false;
		array<SCR_BaseEditorAttribute> felder = {};
		manager.GetActiveAttributesOfType(EV_BasisAttribut, felder, true, this);
		foreach (SCR_BaseEditorAttribute eintrag : felder)
		{
			EV_BasisAttribut feld = EV_BasisAttribut.Cast(eintrag);
			if (feld.EV_GehoertZumFall())
				feld.EV_Schalte(true);
		}
		
		SCR_BaseEditorAttribute blut = manager.GetAttributeRef(SCR_BloodEditorAttribute);
		if (!blut)
			return;
		
		blut.Enable(m_bBlutWaehlbar);
		LegeAb(blut);
	}
	
	//------------------------------------------------------------------------------------------------
	//! [1] und [2] des Reglers braucht das Spiel selbst, sie bleiben stehen
	protected void SetzeBlut(notnull SCR_BaseEditorAttribute blut, EV_Vorlage vorlage, notnull SCR_BaseEditorAttributeVar var)
	{
		vector wert = m_vAnfangBlut;
		vector grenzen = var.GetVector();
		if (vorlage)
			wert[0] = EV_Fensterwerte.BlutProzent(vorlage.m_fBlut, grenzen[2]);
		
		SetzeFeld(blut, wert, vorlage != null);
	}
	
	//------------------------------------------------------------------------------------------------
	protected static void BaueReiterNeu()
	{
		// Das Fenster ist ein Dialog, GetTopMenu kennt nur Menüs
		EditorAttributesDialogUI fenster = EditorAttributesDialogUI.Cast(GetGame().GetMenuManager().FindMenuByPreset(ChimeraMenuPreset.EditorAttributesDialog));
		if (!fenster || !fenster.GetRootWidget())
			return;
		
		SCR_AttributesEditorUIComponent reiter = SCR_AttributesEditorUIComponent.Cast(fenster.GetRootWidget().FindHandler(SCR_AttributesEditorUIComponent));
		if (reiter)
			reiter.SetWidgetVisible(true);
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_TotAttribut : EV_JaNeinAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected EV_EFeld GetFeld()
	{
		return EV_EFeld.TOT;
	}
}

//------------------------------------------------------------------------------------------------
//! [1] ist 1, solange der Wert von einer Vorlage kommt. Dann gilt die Pause nur für NPC
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_PauseAttribut : EV_EinzelAttribut
{
	protected bool m_bNurSpieler = false;
	protected float m_fAusVorlage = -1; //!< was die Vorlage eingetragen hat
	
	//------------------------------------------------------------------------------------------------
	override protected EV_EFeld GetFeld()
	{
		return EV_EFeld.PAUSE;
	}
	
	//------------------------------------------------------------------------------------------------
	override bool EV_GehoertZumFall()
	{
		return false;
	}
	
	//------------------------------------------------------------------------------------------------
	override int GetEntries(notnull array<ref SCR_BaseEditorAttributeEntry> outEntries)
	{
		outEntries.Insert(new SCR_BaseEditorAttributeEntryText("#EV-Nein"));
		outEntries.Insert(new SCR_BaseEditorAttributeEntryText("#EV-Pause_Spieler"));
		outEntries.Insert(new SCR_BaseEditorAttributeEntryText("#EV-Pause_Hand"));
		return outEntries.Count();
	}
	
	//------------------------------------------------------------------------------------------------
	override protected vector AusVorlage(notnull EV_Vorlage vorlage)
	{
		m_fAusVorlage = -1;
		if (m_bNurSpieler)
			return vector.Zero;
		
		vector wert = super.AusVorlage(vorlage);
		m_fAusVorlage = wert[0];
		wert[1] = 1;
		return wert;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void BeimOeffnen(notnull SCR_AttributesManagerEditorComponent manager)
	{
		m_fAusVorlage = -1;
		RueckeEin(manager, EV_AbstandAttribut);
		
		m_bNurSpieler = EV_Fensterwerte.ZaehleNpc(manager) == 0;
	}
	
	//------------------------------------------------------------------------------------------------
	//! Das Spiel ruft auch hierher, wenn es den Reiter nur neu aufbaut. Dann steht noch der Wert der Vorlage da
	override protected void VonHandGeaendert(notnull SCR_BaseEditorAttributeVar var, notnull SCR_AttributesManagerEditorComponent manager)
	{
		vector wert = var.GetVector();
		if (wert[0] == m_fAusVorlage)
			return;
		
		wert[1] = 0;
		var.SetVector(wert);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void AktualisiereAbhaengige(float wert, notnull SCR_AttributesManagerEditorComponent manager)
	{
		Schalte(manager, EV_AbstandAttribut, IstOffen() || wert == EV_EPausenwahl.BIS_SPIELER);
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_AbstandAttribut : EV_EinzelAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected EV_EFeld GetFeld()
	{
		return EV_EFeld.ABSTAND;
	}
	
	//------------------------------------------------------------------------------------------------
	override bool EV_GehoertZumFall()
	{
		return false;
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_VerlangsamungAttribut : EV_JaNeinAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected EV_EFeld GetFeld()
	{
		return EV_EFeld.VERLANGSAMUNG;
	}
	
	//------------------------------------------------------------------------------------------------
	override bool EV_GehoertZumFall()
	{
		return false;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void BeimOeffnen(notnull SCR_AttributesManagerEditorComponent manager)
	{
		RueckeEin(manager, EV_FaktorAttribut);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void AktualisiereAbhaengige(float wert, notnull SCR_AttributesManagerEditorComponent manager)
	{
		Schalte(manager, EV_FaktorAttribut, IstOffen() || wert != 0);
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_FaktorAttribut : EV_EinzelAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected EV_EFeld GetFeld()
	{
		return EV_EFeld.FAKTOR;
	}
	
	//------------------------------------------------------------------------------------------------
	override bool EV_GehoertZumFall()
	{
		return false;
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_PneumothoraxAttribut : EV_EinzelAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected EV_EFeld GetFeld()
	{
		return EV_EFeld.PNEUMOTHORAX;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void BeimOeffnen(notnull SCR_AttributesManagerEditorComponent manager)
	{
		RueckeEin(manager, EV_SpannungAttribut);
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_SpannungAttribut : EV_JaNeinAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected EV_EFeld GetFeld()
	{
		return EV_EFeld.SPANNUNG;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void VonHandGeaendert(notnull SCR_BaseEditorAttributeVar var, notnull SCR_AttributesManagerEditorComponent manager)
	{
		SCR_BaseEditorAttribute pneumothorax = manager.GetAttributeRef(EV_PneumothoraxAttribut);
		if (!var.GetBool() || !pneumothorax)
			return;
		
		SCR_BaseEditorAttributeVar anteil = pneumothorax.GetVariableOrCopy();
		if (!anteil || anteil.GetFloat() <= 0)
			SetzeFeld(pneumothorax, EV_Fensterwerte.Wert(EV_Fensterwerte.SPANNUNG_PNEUMOTHORAX), true);
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_ZungeAttribut : EV_JaNeinAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected EV_EFeld GetFeld()
	{
		return EV_EFeld.ZUNGE;
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_ErbrochenesAttribut : EV_JaNeinAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected EV_EFeld GetFeld()
	{
		return EV_EFeld.ERBROCHENES;
	}
}

//------------------------------------------------------------------------------------------------
//! Aufwachen lässt die Figur nur ACE. Ist sie schon bewusstlos, ist das Feld grau. Mit einer Vorlage wird zuerst geheilt, dann ist es frei
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_BewusstlosAttribut : EV_JaNeinAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected EV_EFeld GetFeld()
	{
		return EV_EFeld.BEWUSSTLOS;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void BeimOeffnen(notnull SCR_AttributesManagerEditorComponent manager)
	{
		SperreWennBewusstlos();
	}
	
	//------------------------------------------------------------------------------------------------
	override void EV_Fuelle(notnull EV_Vorlage vorlage, notnull SCR_AttributesManagerEditorComponent manager)
	{
		Enable(true);
		super.EV_Fuelle(vorlage, manager);
	}
	
	//------------------------------------------------------------------------------------------------
	override void EV_StelleAnfangHer(notnull SCR_AttributesManagerEditorComponent manager)
	{
		super.EV_StelleAnfangHer(manager);
		SperreWennBewusstlos();
	}
	
	//------------------------------------------------------------------------------------------------
	//! Sind nur manche der Figuren bewusstlos, lassen sich die anderen noch bewusstlos machen
	protected void SperreWennBewusstlos()
	{
		Enable(m_vAnfang[0] == 0 || GetHasConflictingValues());
		LegeAb(this);
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_SchmerzAttribut : EV_EinzelAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected EV_EFeld GetFeld()
	{
		return EV_EFeld.SCHMERZ;
	}
}

//------------------------------------------------------------------------------------------------
//! Je Körperteil eine eigene Klasse: Das Spiel lässt jede Klasse im Fenster nur einmal zu.
//! [1] trägt die höchste Blutung der Zone vom Server, nur dort kennt ACE den Faktor der Mission. [2] ist 1, wenn eine Wunde verbunden oder abgebunden ist
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundenAttribut : EV_BasisAttribut
{
	//------------------------------------------------------------------------------------------------
	protected string GetZone();
	
	//------------------------------------------------------------------------------------------------
	override protected vector Lies(notnull SCR_CharacterDamageManagerComponent verwaltung)
	{
		EV_EWundstufe stufe = EV_Fensterwerte.StufeVon(verwaltung.EV_GetZonenzustand(GetZone()));
		bool versorgt = stufe != EV_EWundstufe.KEINE && verwaltung.EV_GetBlutung(GetZone()) <= 0;
		return Vector(stufe, verwaltung.EV_GetHoechsteBlutung(GetZone()), versorgt);
	}
	
	//------------------------------------------------------------------------------------------------
	//! \return Blutpunkte je Sekunde mit dem Wert im Fenster. Eine versorgte Wunde blutet erst wieder, wenn sie neu gesetzt wird
	float EV_SchaetzeBlutung()
	{
		SCR_BaseEditorAttributeVar var = GetVariableOrCopy();
		if (!var)
			return 0;
		
		vector wert = var.GetVector();
		if (wert[0] == m_vAnfang[0] && wert[2] == 1)
			return 0;
		
		return (1 - EV_Fensterwerte.ZustandVon(wert[0])) * wert[1];
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void Sammle(notnull EV_Fensterauftrag auftrag, vector wert)
	{
		auftrag.MerkeWunde(GetZone(), wert[0]);
	}
	
	//------------------------------------------------------------------------------------------------
	override protected vector AusVorlage(notnull EV_Vorlage vorlage)
	{
		return Vector(EV_Fensterwerte.StufeVon(EV_Fensterwerte.ZoneAusVorlage(vorlage, GetZone())), m_vAnfang[1], 0);
	}
	
	//------------------------------------------------------------------------------------------------
	override int GetEntries(notnull array<ref SCR_BaseEditorAttributeEntry> outEntries)
	{
		outEntries.Insert(new SCR_BaseEditorAttributeEntryText("#EV-Wunde_Keine"));
		outEntries.Insert(new SCR_BaseEditorAttributeEntryText("#EV-Wunde_Leicht"));
		outEntries.Insert(new SCR_BaseEditorAttributeEntryText("#EV-Wunde_Mittel"));
		outEntries.Insert(new SCR_BaseEditorAttributeEntryText("#EV-Wunde_Schwer"));
		return outEntries.Count();
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeHeadAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "Head";
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeNeckAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "Neck";
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeChestAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "Chest";
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeAbdomenAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "Abdomen";
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeHipsAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "Hips";
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeLArmAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "LArm";
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeRArmAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "RArm";
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeLForearmAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "LForearm";
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeRForearmAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "RForearm";
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeLHandAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "LHand";
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeRHandAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "RHand";
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeLThighAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "LThigh";
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeRThighAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "RThigh";
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeLCalfAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "LCalf";
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeRCalfAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "RCalf";
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeLFootAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "LFoot";
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), SCR_BaseEditorAttributeCustomTitle()]
class EV_WundeRFootAttribut : EV_WundenAttribut
{
	//------------------------------------------------------------------------------------------------
	override protected string GetZone()
	{
		return "RFoot";
	}
}
