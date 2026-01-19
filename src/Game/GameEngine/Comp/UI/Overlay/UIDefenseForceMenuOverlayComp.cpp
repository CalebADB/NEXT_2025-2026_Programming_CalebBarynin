#include "UIDefenseForceMenuOverlayComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GUIDefenseForceMenuOverlayComp::Begin()
	{
		GUIOverlayComp::Begin();

		CursorComp = GAMEWORLD->NewComp<GUICursorComp>("CursorComp");
		AttachComp(this, CursorComp);

		// Background Elements
		BackgroundBoxComp = GAMEWORLD->NewComp<GUIBoxComp>("StoreBackgroundBoxComp");;
		AttachComp(this, BackgroundBoxComp);
		UIComps.push_back(BackgroundBoxComp);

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

		TitleMenuButtonComp = GAMEWORLD->NewComp<GUITitleMenuSelectButtonComp>("TitleMenuButtonComp");
		AttachComp(this, TitleMenuButtonComp);
		UIComps.push_back(TitleMenuButtonComp);

		StoreMenuButtonComp = GAMEWORLD->NewComp<GUIStoreMenuSelectButtonComp>("StoreMenuButtonComp");
		AttachComp(this, StoreMenuButtonComp);
		UIComps.push_back(StoreMenuButtonComp);

		RestartButtonComp = GAMEWORLD->NewComp<GUIRestartDefenseForceLevelButtonComp>("RestartButtonComp");
		AttachComp(this, RestartButtonComp);
		UIComps.push_back(RestartButtonComp);

		WinScreenComp = GAMEWORLD->NewComp<GUIWinScreenComp>("WinScreenComp");
		AttachComp(this, WinScreenComp);
		UIComps.push_back(WinScreenComp);


	}

	void GUIDefenseForceMenuOverlayComp::Initialize(
		AMrBluey* MrBluey, 
		GUILevelSelectButtonComp*& TitleMenuButtonCompPtr,
		GUILevelSelectButtonComp*& StoreMenuButtonCompPtr,
		GUILevelSelectButtonComp*& RestartButtonCompPtr
	)
	{
		DebugLogComp->Initialize();

		MoneyTextComp->Initialize(MrBluey);
		FuelScalarBarComp->Initialize(MrBluey);

		TitleMenuButtonComp->Initialize(math::MVector2(20.0f, APP_INIT_WINDOW_HEIGHT - 20.0f - 50.0f), CursorComp);
		StoreMenuButtonComp->Initialize(math::MVector2(20.0f, APP_INIT_WINDOW_HEIGHT - 20.0f - 50.0f - 10.0f - 50.0f), CursorComp);
		RestartButtonComp->Initialize(math::MVector2(20.0f, APP_INIT_WINDOW_HEIGHT - 20.0f - 50.0f - 10.0f - 50.0f - 10.0f - 50.0f), CursorComp);

		WinScreenComp->Initialize(MrBluey, CursorComp);

		TitleMenuButtonCompPtr = TitleMenuButtonComp;
		StoreMenuButtonCompPtr = StoreMenuButtonComp;
		RestartButtonCompPtr = RestartButtonComp;

		InitializeBackground();

	}
	void GUIDefenseForceMenuOverlayComp::InitializeBackground()
	{
		BackgroundBoxComp->Initialize(
			math::MVector2(0.0f, 0.0f), // Position
			math::MVector2(APP_INIT_WINDOW_WIDTH, APP_INIT_WINDOW_HEIGHT), // Size
			false, 5, math::MVector3::GetColorBackgroundBorder(), false, math::MVector3::GetColorBackground()// Box
		);

	}
}
