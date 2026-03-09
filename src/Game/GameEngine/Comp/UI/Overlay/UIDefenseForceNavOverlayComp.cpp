#include "UIDefenseForceNavOverlayComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GUIDefenseForceNavOverlayComp::Begin()
	{
		GUIOverlayComp::Begin();

		// Debug
		DebugLogComp = GAMEWORLD->NewComp<GUIDebugLogComp>("DebugLogComp");
		AttachComp(this, DebugLogComp);
		UIComps.push_back(DebugLogComp);

		// Global Elements
		MoneyTextComp = GAMEWORLD->NewComp<GUIMoneyTextComp>("MoneyTextComp");
		AttachComp(this, MoneyTextComp);
		UIComps.push_back(MoneyTextComp);

		FuelScalarBarComp = GAMEWORLD->NewComp<GUIFuelScalarBarComp>("FuelScalarBarComp");
		AttachComp(this, FuelScalarBarComp);
		UIComps.push_back(FuelScalarBarComp);

		DefenseForceInfoComp = GAMEWORLD->NewComp<GUIDefenseForceInfoComp>("DefenseForceInfoComp");
		AttachComp(this, DefenseForceInfoComp);
		UIComps.push_back(DefenseForceInfoComp);

		LevelInfoComp = GAMEWORLD->NewComp<GUIDefenseForceLevelInfoComp>("LevelInfoComp");
		AttachComp(this, LevelInfoComp);
		UIComps.push_back(LevelInfoComp);
	}

	void GUIDefenseForceNavOverlayComp::Initialize(AMrBluey* MrBluey, GGameLevel* GameLevel)
	{
		DebugLogComp->Initialize();

		MoneyTextComp->Initialize(MrBluey);
		FuelScalarBarComp->Initialize(MrBluey);

		DefenseForceInfoComp->Initialize(MrBluey, GameLevel);

		LevelInfoComp->Initialize(MrBluey, GameLevel);
	}

	void GUIDefenseForceNavOverlayComp::AddPlanetInfoComp(ADefenseForcePlanet* DefenseForcePlanet)
	{
		DefenseForceInfoComp->AddPlanetInfoComp(DefenseForcePlanet);
	}
}
