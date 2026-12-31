//------------------------------------------------------------------------------------------------
//! Merkt sich nur, ob gerade der Takt des Systems läuft. Daran unterscheidet die Schadensverwaltung ihn von einem Treffer
modded class SCR_BloodOnClothesSystem
{
	protected static bool s_EV_bImTakt = false;
	
	//------------------------------------------------------------------------------------------------
	override void OnUpdatePoint(WorldUpdatePointArgs args)
	{
		s_EV_bImTakt = true;
		super.OnUpdatePoint(args);
		s_EV_bImTakt = false;
	}
	
	//------------------------------------------------------------------------------------------------
	static bool EV_IstImTakt()
	{
		return s_EV_bImTakt;
	}
}
