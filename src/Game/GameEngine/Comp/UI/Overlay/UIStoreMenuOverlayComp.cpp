#include "UIStoreMenuOverlayComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GUIStoreMenuOverlayComp::Begin()
	{
		GUIOverlayComp::Begin();

		CursorComp = GAMEWORLD->NewComp<GUICursorComp>("CursorComp");
		AttachComp(this, CursorComp);

		// Background Elements
		BackgroundBoxComp = GAMEWORLD->NewComp<GUIBoxComp>("StoreBackgroundBoxComp");;
		AttachComp(this, BackgroundBoxComp);
		UIComps.push_back(BackgroundBoxComp);

		BackgroundTitleBoxComp = GAMEWORLD->NewComp<GUIBoxComp>("BackgroundTitleBoxComp");;
		AttachComp(this, BackgroundTitleBoxComp);
		UIComps.push_back(BackgroundTitleBoxComp);

		BackgroundBuyBoxComp = GAMEWORLD->NewComp<GUIBoxComp>("BackgroundGolfCourseBoxComp");;
		AttachComp(this, BackgroundBuyBoxComp);
		UIComps.push_back(BackgroundBuyBoxComp);

		BackgroundUpgradeBoxComp = GAMEWORLD->NewComp<GUIBoxComp>("BackgroundFrameUnlockBoxComp");;
		AttachComp(this, BackgroundUpgradeBoxComp);
		UIComps.push_back(BackgroundUpgradeBoxComp);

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

		// Store Menu Elements
		TitleMenuLevelSelectButtonComp = GAMEWORLD->NewComp<GUITitleMenuSelectButtonComp>("TitleMenuLevelSelectButtonComp");
		AttachComp(this, TitleMenuLevelSelectButtonComp);
		UIComps.push_back(TitleMenuLevelSelectButtonComp);

		FillFuelButtonComp = GAMEWORLD->NewComp<GUIFillFuelButtonComp>("FillFuelButtonComp");
		AttachComp(this, FillFuelButtonComp);
		UIComps.push_back(FillFuelButtonComp);
		
		AddFuelButtonComp = GAMEWORLD->NewComp<GUIAddFuelButtonComp>("AddFuelButtonComp");
		AttachComp(this, AddFuelButtonComp);
		UIComps.push_back(AddFuelButtonComp);

		UpgradeFuelTankButtonComp = GAMEWORLD->NewComp<GUIUpgradeFuelTankButtonComp>("UpgradeFuelTankButtonComp");
		AttachComp(this, UpgradeFuelTankButtonComp);
		UIComps.push_back(UpgradeFuelTankButtonComp);

		UpgradeFuelEfficiencyButtonComp = GAMEWORLD->NewComp<GUIUpgradeFuelEfficiencyButtonComp>("UpgradeFuelEfficiencyButtonComp");
		AttachComp(this, UpgradeFuelEfficiencyButtonComp);
		UIComps.push_back(UpgradeFuelEfficiencyButtonComp);

		UpgradeJetpackThrustButtonComp = GAMEWORLD->NewComp<GUIUpgradeJetpackThrustButtonComp>("UpgradeJetpackThrustButtonComp");
		AttachComp(this, UpgradeJetpackThrustButtonComp);
		UIComps.push_back(UpgradeJetpackThrustButtonComp);

		UpgradeJumpThrustButtonComp = GAMEWORLD->NewComp<GUIUpgradeJumpThrustButtonComp>("UpgradeJumpThrustButtonComp");
		AttachComp(this, UpgradeJumpThrustButtonComp);
		UIComps.push_back(UpgradeJumpThrustButtonComp);
		
		UpgradeArmThrustButtonComp = GAMEWORLD->NewComp<GUIUpgradeArmThrustButtonComp>("UpgradeArmThrustButtonComp");
		AttachComp(this, UpgradeArmThrustButtonComp);
		UIComps.push_back(UpgradeArmThrustButtonComp);

		UpgradeArmWindUpSpeedButtonComp = GAMEWORLD->NewComp<GUIUpgradeArmWindUpSpeedButtonComp>("UpgradeArmWindUpSpeedButtonComp");
		AttachComp(this, UpgradeArmWindUpSpeedButtonComp);
		UIComps.push_back(UpgradeArmWindUpSpeedButtonComp);


	}
	void GUIStoreMenuOverlayComp::Initialize(AWheatley* Wheatley, GUILevelSelectButtonComp*& TitleMenuLevelSelectButtonCompPtr, GGameData* GameData)
	{
		DebugLogComp->Initialize();

		MoneyTextComp->Initialize(Wheatley);
		FuelScalarBarComp->Initialize(Wheatley);
		TitleMenuLevelSelectButtonComp->Initialize(math::MVector2(60.0f, APP_INIT_WINDOW_HEIGHT - 100.0f), CursorComp);
		FillFuelButtonComp->Initialize(Wheatley, CursorComp, GameData->FuelPrice);
		AddFuelButtonComp->Initialize(Wheatley, CursorComp, GameData->FuelPrice);

		UpgradeFuelTankButtonComp->Initialize(Wheatley, GameData, CursorComp); 
		UpgradeFuelEfficiencyButtonComp->Initialize(Wheatley, GameData, CursorComp);
		UpgradeJetpackThrustButtonComp->Initialize(Wheatley, GameData, CursorComp);
		UpgradeJumpThrustButtonComp->Initialize(Wheatley, GameData, CursorComp);
		UpgradeArmThrustButtonComp->Initialize(Wheatley, GameData, CursorComp);
		UpgradeArmWindUpSpeedButtonComp->Initialize(Wheatley, GameData, CursorComp);


		TitleMenuLevelSelectButtonCompPtr = TitleMenuLevelSelectButtonComp;

		InitializeBackground();
	}

	void GUIStoreMenuOverlayComp::InitializeBackground()
	{
		float FrameBorder = 20.0f;

		float BottomSpaceHeight = 100.0f;
		float UpgradeBoxHeight = 300.0f;
		float BuyBoxHeight = 200.0f;
		float TitleBoxHeight = APP_INIT_WINDOW_HEIGHT - BuyBoxHeight - UpgradeBoxHeight - BottomSpaceHeight;

		BackgroundBoxComp->Initialize(
			math::MVector2(0.0f, 0.0f), // Position
			math::MVector2(APP_INIT_WINDOW_WIDTH, APP_INIT_WINDOW_HEIGHT), // Size
			false, 5, math::MVector3::GetColorBackground(), true, math::MVector3::GetColorBackgroundBorder()// Box
		);

		BackgroundTitleBoxComp->Initialize(
			math::MVector2(FrameBorder, BottomSpaceHeight + UpgradeBoxHeight + BuyBoxHeight + FrameBorder), // Position
			math::MVector2(APP_INIT_WINDOW_WIDTH - (2 * FrameBorder) - 300, TitleBoxHeight - (2 * FrameBorder)), // Size
			false, 5, math::MVector3::GetColorFrameBackground(), true, math::MVector3::GetColorFrameBackgroundBorder()// Box
		);

		BackgroundBuyBoxComp->Initialize(
			math::MVector2(FrameBorder, BottomSpaceHeight + UpgradeBoxHeight + FrameBorder), // Position
			math::MVector2(APP_INIT_WINDOW_WIDTH - (2 * FrameBorder), BuyBoxHeight - (2 * FrameBorder)), // Size
			false, 5, math::MVector3::GetColorFrameBackground(), true, math::MVector3::GetColorFrameBackgroundBorder()// Box
		);

		BackgroundUpgradeBoxComp->Initialize(
			math::MVector2(FrameBorder, BottomSpaceHeight + FrameBorder), // Position
			math::MVector2(APP_INIT_WINDOW_WIDTH - (2 * FrameBorder), UpgradeBoxHeight - (2 * FrameBorder)), // Size
			false, 5, math::MVector3::GetColorFrameBackground(), true, math::MVector3::GetColorFrameBackgroundBorder()// Box
		);
	}
}
