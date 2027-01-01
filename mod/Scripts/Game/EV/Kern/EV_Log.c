//------------------------------------------------------------------------------------------------
//! Alles, was die Mod ins Log schreibt, läuft hier durch: mit ihrem Namen davor, und derselbe Satz nur einmal je Welt.
//! Was sich je Figur unterscheidet, gehört deshalb nicht in den Text
class EV_Log
{
	protected static const string NAME = "[Casualty Scenario] ";
	
	protected static ref array<string> s_aGeschrieben;
	protected static BaseWorld s_Welt;
	
	//------------------------------------------------------------------------------------------------
	static void Warne(string text)
	{
		if (IstNeu(text))
			Print(NAME + text, LogLevel.WARNING);
	}
	
	//------------------------------------------------------------------------------------------------
	static void MeldeFehler(string text)
	{
		if (IstNeu(text))
			Print(NAME + text, LogLevel.ERROR);
	}
	
	//------------------------------------------------------------------------------------------------
	protected static bool IstNeu(string text)
	{
		BaseWorld welt = GetGame().GetWorld();
		if (!s_aGeschrieben || welt != s_Welt)
		{
			s_aGeschrieben = {};
			s_Welt = welt;
		}
		
		if (s_aGeschrieben.Contains(text))
			return false;
		
		s_aGeschrieben.Insert(text);
		return true;
	}
}
