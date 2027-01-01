//------------------------------------------------------------------------------------------------
//! Die Figur im medizinischen Überblick. Farbe je Region nach der schwersten Wunde, Tropfen nach der Blutung, dazu was angelegt ist.
//! Maße wie im Entwurf: 164 breit und 252 hoch, die Mitte der Figur liegt bei x = 60. Links und rechts gelten für die Figur
class EV_Figurbild
{
	static const float HOEHE = 261;
	static const float FAKTOR = 1.0366;
	protected static const float LINKS_VON_NULL = 22;
	protected static const float BREITE_MASSE = 120;
	
	protected static const int RUHIG = ARGB(255, 72, 82, 90);
	protected static const int DUNKEL = ARGB(255, 18, 22, 26);
	protected static const int RAHMEN = ARGB(255, 58, 66, 72);
	protected static const int WEISS = ARGB(255, 255, 255, 255);
	protected static const int BLUT = ARGB(255, 255, 90, 80);
	protected static const int HELLBLAU = ARGB(255, 143, 211, 238);
	protected static const int MASKENBLAU = ARGB(217, 143, 211, 238);
	protected static const int TIEFBLAU = ARGB(255, 63, 134, 168);
	
	// Stellen in EV_Lage.REGIONEN
	protected static const int KOPF_REGION = 0;
	protected static const int OBERKOERPER = 1;
	protected static const int UNTERKOERPER = 2;
	protected static const int LINKER_ARM = 3;
	protected static const int RECHTER_ARM = 4;
	protected static const int LINKES_BEIN = 5;
	protected static const int RECHTES_BEIN = 6;
	
	// Umrisse, x und y abwechselnd. Arme und Beine nur links, rechts werden sie gespiegelt
	protected static const ref array<float> KOPF = {60.0, 5.0, 64.8, 5.8, 68.4, 8.0, 70.8, 11.3, 72.0, 15.4, 72.0, 20.0, 70.9, 25.0, 69.1, 29.2, 66.5, 32.3, 63.5, 34.3, 60.0, 35.0, 56.5, 34.3, 53.5, 32.3, 50.9, 29.2, 49.1, 25.0, 48.0, 20.0, 48.0, 15.4, 49.2, 11.3, 51.6, 8.0, 55.2, 5.8};
	protected static const ref array<float> HALS = {54.0, 36.5, 66.0, 36.5, 66.0, 44.0, 54.0, 44.0};
	protected static const ref array<float> BRUST = {37.0, 47.0, 46.2, 45.1, 55.4, 44.1, 64.6, 44.1, 73.8, 45.1, 83.0, 47.0, 80.0, 80.0, 72.0, 81.9, 64.0, 82.9, 56.0, 82.9, 48.0, 81.9, 40.0, 80.0};
	protected static const ref array<float> BAUCH_OBEN = {40.5, 82.5, 47.0, 84.2, 53.5, 85.2, 60.0, 85.5, 66.5, 85.2, 73.0, 84.2, 79.5, 82.5};
	protected static const ref array<float> BAUCH_UNTEN = {43.0, 107.0, 48.7, 107.0, 54.3, 107.0, 60.0, 107.0, 65.7, 107.0, 71.3, 107.0, 77.0, 107.0};
	protected static const ref array<float> HUEFTE = {42.5, 109.5, 77.5, 109.5, 82.5, 131.0, 62.0, 135.0, 58.0, 135.0, 37.5, 131.0};
	protected static const ref array<float> OBERARM = {85.5, 48.5, 89.0, 49.5, 91.9, 51.2, 94.2, 53.7, 95.9, 57.0, 97.0, 61.0, 100.0, 88.0, 91.0, 90.0, 84.0, 61.0};
	protected static const ref array<float> UNTERARM = {91.5, 92.5, 100.5, 90.5, 106.0, 122.0, 98.5, 124.0};
	protected static const ref array<float> HAND = {98.5, 126.5, 106.5, 124.5, 108.3, 128.3, 109.2, 132.0, 109.3, 135.7, 108.6, 139.4, 107.0, 143.0, 101.0, 142.0, 99.6, 138.8, 98.7, 135.7, 98.2, 132.6, 98.1, 129.5};
	protected static const ref array<float> OBERSCHENKEL = {62.0, 137.5, 83.0, 133.5, 80.5, 181.0, 66.5, 181.0};
	protected static const ref array<float> UNTERSCHENKEL = {66.5, 183.5, 80.5, 183.5, 78.0, 232.0, 69.0, 232.0};
	protected static const ref array<float> FUSS = {69.0, 234.5, 78.0, 234.5, 86.0, 245.0, 85.8, 246.1, 85.4, 246.9, 84.6, 247.5, 83.4, 247.9, 82.0, 248.0, 68.5, 248.0};
	
	protected static const ref array<float> SCHILDER = {88.0, 20.0, 60.0, 64.0, 60.0, 110.0, 117.0, 70.0, 3.0, 70.0, 101.0, 192.0, 19.0, 192.0}; //!< Mitte der Blutung je Region
	protected static const ref array<float> STREIFEN_ARM = {83.0, 67.5, 100.0, 65.5};
	protected static const ref array<float> STREIFEN_BEIN = {60.5, 146.0, 85.0, 146.0};
	protected static const ref array<float> TROPFEN = {0.0, -5.5, 3.3, 0.5, 3.7, 2.1, 3.4, 3.7, 2.3, 5.1, 0.8, 5.8, -0.8, 5.8, -2.3, 5.1, -3.4, 3.7, -3.7, 2.1, -3.3, 0.5};
	
	// Kochsalz auf dem rechten Oberarm
	protected static const ref array<float> BEUTELHALS_RAND = {25.9, 65.5, 32.6, 66.3, 32.0, 71.3, 25.3, 70.4};
	protected static const ref array<float> BEUTEL_RAND = {22.0, 67.8, 35.8, 69.5, 33.4, 89.6, 29.3, 92.7, 22.6, 91.9, 19.5, 87.9};
	protected static const ref array<float> BEUTELHALS = {26.5, 66.3, 31.8, 66.9, 31.4, 70.5, 26.0, 69.8};
	protected static const ref array<float> BEUTEL = {22.6, 68.5, 35.1, 70.0, 32.8, 88.8, 28.8, 91.9, 23.4, 91.3, 20.3, 87.3};
	protected static const ref array<float> BEUTELINHALT = {23.8, 76.8, 31.8, 77.8, 30.8, 86.7, 27.7, 89.1, 25.1, 88.8, 22.7, 85.8};
	
	protected static const ref array<float> MASKE = {60.0, 14.5, 63.0, 16.8, 65.8, 19.8, 67.7, 23.3, 68.5, 27.0, 67.9, 29.6, 66.1, 31.5, 63.4, 32.6, 60.0, 33.0, 56.6, 32.6, 53.9, 31.5, 52.1, 29.6, 51.5, 27.0, 52.3, 23.3, 54.3, 19.8, 57.0, 16.8};
	protected static const ref array<float> SCHLAUCH = {54.0, 31.0, 51.0, 33.6, 47.9, 35.4, 44.8, 36.6, 41.4, 37.2, 37.8, 37.3, 34.0, 37.0};
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] x linker Rand
	static void Zeichne(notnull EV_Zeichner zeichner, notnull EV_Lage lage, float x, float y)
	{
		zeichner.SetzeUrsprung(x + LINKS_VON_NULL * FAKTOR, y, FAKTOR);
		
		ZeichneRumpf(zeichner, lage);
		ZeichneArme(zeichner, lage, OBERARM);
		ZeichneArme(zeichner, lage, UNTERARM);
		ZeichneArme(zeichner, lage, HAND);
		ZeichneBeine(zeichner, lage, OBERSCHENKEL);
		ZeichneBeine(zeichner, lage, UNTERSCHENKEL);
		ZeichneBeine(zeichner, lage, FUSS);
		
		if (lage.Hat(EV_EMerkmal.TUBUS))
			ZeichneTubus(zeichner);
		
		if (lage.Hat(EV_EMerkmal.MASKE))
			ZeichneMaske(zeichner);
		
		ZeichneTourniquet(zeichner, lage, LINKER_ARM, STREIFEN_ARM);
		ZeichneTourniquet(zeichner, lage, RECHTER_ARM, Spiegele(STREIFEN_ARM));
		ZeichneTourniquet(zeichner, lage, LINKES_BEIN, STREIFEN_BEIN);
		ZeichneTourniquet(zeichner, lage, RECHTES_BEIN, Spiegele(STREIFEN_BEIN));
		
		for (int nr = 0; nr < EV_Lage.REGIONEN.Count(); nr++)
		{
			ZeichneBlutung(zeichner, lage, nr);
		}
		
		// Zuletzt, denn am selben Arm kann auch ein Tourniquet sitzen
		if (lage.Hat(EV_EMerkmal.KOCHSALZ))
			ZeichneBeutel(zeichner);
		
		zeichner.SetzeUrsprung();
	}
	
	//------------------------------------------------------------------------------------------------
	protected static void ZeichneTropfen(notnull EV_Zeichner zeichner, float x, float y)
	{
		zeichner.Vieleck(Verschiebe(TROPFEN, x, y), BLUT);
	}
	
	//------------------------------------------------------------------------------------------------
	protected static void ZeichneBeutel(notnull EV_Zeichner zeichner)
	{
		zeichner.Vieleck(BEUTELHALS_RAND, DUNKEL);
		zeichner.Vieleck(BEUTEL_RAND, DUNKEL);
		zeichner.Vieleck(BEUTELHALS, HELLBLAU);
		zeichner.Vieleck(BEUTEL, HELLBLAU);
		zeichner.Vieleck(BEUTELINHALT, TIEFBLAU);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Schräg aus dem Mund, damit vom Gesicht noch etwas zu sehen ist
	protected static void ZeichneTubus(notnull EV_Zeichner zeichner)
	{
		zeichner.Linie({61.0, 28.0, 42.0, 12.5}, DUNKEL, 7.5);
		zeichner.Linie({60.5, 27.5, 43.0, 13.3}, WEISS, 4.5);
		zeichner.Linie({39.5, 16.2, 45.8, 8.5}, DUNKEL, 6.5);
		zeichner.Linie({40.2, 15.4, 45.1, 9.3}, TIEFBLAU, 4);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Mit Bändern und Schlauch
	protected static void ZeichneMaske(notnull EV_Zeichner zeichner)
	{
		zeichner.Linie({49.0, 19.0, 52.0, 21.0}, HELLBLAU, 1.8);
		zeichner.Linie({71.0, 19.0, 68.0, 21.0}, HELLBLAU, 1.8);
		zeichner.Linie(SCHLAUCH, DUNKEL, 4.5);
		zeichner.Linie(SCHLAUCH, HELLBLAU, 2);
		
		zeichner.Vieleck(MASKE, MASKENBLAU);
		
		array<float> rand = {};
		rand.InsertAll(MASKE);
		rand.Insert(MASKE[0]);
		rand.Insert(MASKE[1]);
		zeichner.Linie(rand, DUNKEL, 1.5);
	}
	
	//------------------------------------------------------------------------------------------------
	protected static int GetWundfarbe(EV_EWundstufe stufe)
	{
		switch (stufe)
		{
			case EV_EWundstufe.LEICHT:
				return ARGB(255, 236, 208, 111);
			
			case EV_EWundstufe.MITTEL:
				return ARGB(255, 238, 143, 53);
			
			case EV_EWundstufe.SCHWER:
				return ARGB(255, 229, 72, 63);
		}
		
		return RUHIG;
	}
	
	//------------------------------------------------------------------------------------------------
	protected static int GetFarbe(notnull EV_Lage lage, int region)
	{
		return GetWundfarbe(lage.GetRegionStufe(region));
	}
	
	//------------------------------------------------------------------------------------------------
	protected static void ZeichneRumpf(notnull EV_Zeichner zeichner, notnull EV_Lage lage)
	{
		zeichner.Vieleck(KOPF, GetFarbe(lage, KOPF_REGION));
		zeichner.Vieleck(HALS, GetFarbe(lage, KOPF_REGION));
		zeichner.Vieleck(BRUST, GetFarbe(lage, OBERKOERPER));
		zeichner.Band(BAUCH_OBEN, BAUCH_UNTEN, GetFarbe(lage, UNTERKOERPER));
		zeichner.Vieleck(HUEFTE, GetFarbe(lage, UNTERKOERPER));
	}
	
	//------------------------------------------------------------------------------------------------
	protected static void ZeichneArme(notnull EV_Zeichner zeichner, notnull EV_Lage lage, notnull array<float> umriss)
	{
		zeichner.Vieleck(umriss, GetFarbe(lage, LINKER_ARM));
		zeichner.Vieleck(Spiegele(umriss), GetFarbe(lage, RECHTER_ARM));
	}
	
	//------------------------------------------------------------------------------------------------
	protected static void ZeichneBeine(notnull EV_Zeichner zeichner, notnull EV_Lage lage, notnull array<float> umriss)
	{
		zeichner.Vieleck(umriss, GetFarbe(lage, LINKES_BEIN));
		zeichner.Vieleck(Spiegele(umriss), GetFarbe(lage, RECHTES_BEIN));
	}
	
	//------------------------------------------------------------------------------------------------
	protected static void ZeichneTourniquet(notnull EV_Zeichner zeichner, notnull EV_Lage lage, int region, notnull array<float> streifen)
	{
		if (!lage.IstRegionAbgebunden(region))
			return;
		
		zeichner.Linie(streifen, DUNKEL, 8.5);
		zeichner.Linie(streifen, WEISS, 5);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Ein bis drei Tropfen auf dunklem Grund, sonst wären sie auf einer roten Region nicht zu sehen
	protected static void ZeichneBlutung(notnull EV_Zeichner zeichner, notnull EV_Lage lage, int region)
	{
		int anzahl = lage.GetRegionBlutung(region);
		if (anzahl == EV_EBlutung.KEINE)
			return;
		
		float x = SCHILDER[region * 2];
		float y = SCHILDER[region * 2 + 1];
		float breite = anzahl * 9.5 + 7;
		zeichner.Rechteck(x - breite * 0.5 - 0.5, y - 9, breite + 1, 18, RAHMEN);
		zeichner.Rechteck(x - breite * 0.5 + 0.5, y - 8, breite - 1, 16, DUNKEL);
		
		for (int i = 0; i < anzahl; i++)
		{
			ZeichneTropfen(zeichner, x + (i - (anzahl - 1) * 0.5) * 9.5, y + 1);
		}
	}
	
	//------------------------------------------------------------------------------------------------
	protected static array<float> Spiegele(notnull array<float> punkte)
	{
		array<float> gespiegelt = {};
		for (int i = 0; i < punkte.Count(); i += 2)
		{
			gespiegelt.Insert(BREITE_MASSE - punkte[i]);
			gespiegelt.Insert(punkte[i + 1]);
		}
		
		return gespiegelt;
	}
	
	//------------------------------------------------------------------------------------------------
	protected static array<float> Verschiebe(notnull array<float> punkte, float x, float y)
	{
		array<float> verschoben = {};
		for (int i = 0; i < punkte.Count(); i += 2)
		{
			verschoben.Insert(x + punkte[i]);
			verschoben.Insert(y + punkte[i + 1]);
		}
		
		return verschoben;
	}
}
