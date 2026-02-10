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

		BallInfoComp = GAMEWORLD->NewComp<GUIBallInfoComp>("BallInfoComp");
		AttachComp(this, BallInfoComp);
		UIComps.push_back(BallInfoComp);

		LevelInfoComp = GAMEWORLD->NewComp<GUIDefenseForceLevelInfoComp>("LevelInfoComp");
		AttachComp(this, LevelInfoComp);
		UIComps.push_back(LevelInfoComp);
	}
	void GUIDefenseForceNavOverlayComp::Initialize(AMrBluey* MrBluey)
	{
		DebugLogComp->Initialize();

		MoneyTextComp->Initialize(MrBluey);
		FuelScalarBarComp->Initialize(MrBluey);

		BallInfoComp->Initialize(MrBluey);
		LevelInfoComp->Initialize(MrBluey);

	}
}
