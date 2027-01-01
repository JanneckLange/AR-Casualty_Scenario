//------------------------------------------------------------------------------------------------
//! Alle Zeilen der Testwelt im Log. EV_MESS bleibt davor stehen, danach sucht "ev log"
class EV_Mess
{
	protected static const string NAME = "[Casualty Scenario Test] EV_MESS ";
	
	//------------------------------------------------------------------------------------------------
	static void Schreibe(string text, LogLevel stufe = LogLevel.NORMAL)
	{
		Print(NAME + text, stufe);
	}
}
