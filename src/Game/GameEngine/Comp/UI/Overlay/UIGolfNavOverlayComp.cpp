#include "UIGolfNavOverlayComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


namespace ge
{
	void GUIGolfNavOverlayComp::Begin()
	{
		GUIOverlayComp::Begin();

		MoneyTextComp = GAMEWORLD->NewComp<GUIMoneyTextComp>("MoneyTextComp");
		AttachComp(this, MoneyTextComp);
		UIComps.push_back(MoneyTextComp);

		FuelScalarBarComp = GAMEWORLD->NewComp<GUIFuelScalarBarComp>("FuelScalarBarComp");
		AttachComp(this, FuelScalarBarComp);
		UIComps.push_back(FuelScalarBarComp);

		BallInfoComp = GAMEWORLD->NewComp<GUIBallInfoComp>("BallInfoComp");
		AttachComp(this, BallInfoComp);
		UIComps.push_back(BallInfoComp);

		LevelInfoComp = GAMEWORLD->NewComp<GUIGolfLevelInfoComp>("LevelInfoComp");
		AttachComp(this, LevelInfoComp);
		UIComps.push_back(LevelInfoComp);
	}
	void GUIGolfNavOverlayComp::Initialize(AWheatley* Wheatley)
	{
		MoneyTextComp->Initialize(Wheatley);

		FuelScalarBarComp->Initialize(Wheatley);

		BallInfoComp->Initialize(Wheatley);

		LevelInfoComp->Initialize(Wheatley);
	}
}
