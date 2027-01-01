//------------------------------------------------------------------------------------------------
//! Wann ein Verwundeter ohne Hilfe verblutet. Grob und eher zu früh: ACE lässt die Blutung mit sinkendem Blutdruck nachlassen.
//! Log und Fenster des Game Masters rechnen damit gleich. Verhindert wird nichts
class EV_Abschaetzung
{
	static const float MINDESTZEIT_S = 45;             //!< Früher soll ohne Behandlung niemand sterben
	static const float UNBEGRENZT = float.MAX;         //!< blutet nicht
	
	protected static const float BLUT_TOD = 0.27;          //!< Hier versagt das Herz
	protected static const float BLUT_TOD_SPANNUNG = 0.4;  //!< Ein Spannungspneumothorax drückt den Blutdruck zusätzlich
	
	//------------------------------------------------------------------------------------------------
	//! \param[in] blut Füllstand 0 bis 1
	//! \param[in] blutMax Blutpunkte bei vollem Füllstand
	//! \param[in] blutungJeS Blutpunkte je Sekunde
	//! \param[in] zeitfaktor Tempo nach dem Wecken, 1 = normal
	//! \return Sekunden, mindestens 0
	static float SekundenBisTod(float blut, float blutMax, float blutungJeS, bool spannung, float zeitfaktor)
	{
		if (blutungJeS <= 0 || zeitfaktor <= 0)
			return UNBEGRENZT;
		
		float grenze = BLUT_TOD;
		if (spannung)
			grenze = BLUT_TOD_SPANNUNG;
		
		return Math.Max((blut - grenze) * blutMax / blutungJeS / zeitfaktor, 0);
	}
	
	//------------------------------------------------------------------------------------------------
	static bool IstZuFrueh(float dauerS)
	{
		return dauerS < MINDESTZEIT_S;
	}
}
