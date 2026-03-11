#include "UITitleMenuOverlayComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GUITitleMenuOverlayComp::Begin()
	{
		GUIOverlayComp::Begin();

		CursorComp = GAMEWORLD->NewComp<GUICursorComp>("CursorComp");
		AttachComp(this, CursorComp);

		// Background Elements
		BackgroundBoxComp = GAMEWORLD->NewComp<GUIBoxComp>("BackgroundBoxComp");;
		AttachComp(this, BackgroundBoxComp);
		UIComps.push_back(BackgroundBoxComp);

		BackgroundTitleBoxComp = GAMEWORLD->NewComp<GUIBoxComp>("BackgroundTitleBoxComp");;
		AttachComp(this, BackgroundTitleBoxComp);
		UIComps.push_back(BackgroundTitleBoxComp);

		BackgroundDefenseForceLevelBoxComp = GAMEWORLD->NewComp<GUIBoxComp>("BackgroundDefenseForceLevelBoxComp");;
		AttachComp(this, BackgroundDefenseForceLevelBoxComp);
		UIComps.push_back(BackgroundDefenseForceLevelBoxComp);

		BackgroundUnlockBoxComp = GAMEWORLD->NewComp<GUIBoxComp>("BackgroundFrameUnlockBoxComp");;
		AttachComp(this, BackgroundUnlockBoxComp);
		UIComps.push_back(BackgroundUnlockBoxComp);

		BackgroundTutorialBoxComp = GAMEWORLD->NewComp<GUIBoxComp>("BackgroundTutorialBoxComp");;
		AttachComp(this, BackgroundTutorialBoxComp);
		UIComps.push_back(BackgroundTutorialBoxComp);

		// Labels
		TitleTextComp = GAMEWORLD->NewComp<GUITextComp >("TitleTextComp ");;
		AttachComp(this, TitleTextComp);
		UIComps.push_back(TitleTextComp);
		TutorialTextComp = GAMEWORLD->NewComp<GUITextComp >("TutorialTextComp");
		AttachComp(this, TutorialTextComp);
		UIComps.push_back(TutorialTextComp);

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

		// Title Menu Elements
		StoreMenuLevelSelectButtonComp = GAMEWORLD->NewComp<GUIStoreMenuSelectButtonComp>("StoreMenuLevelSelectButtonComp");
		AttachComp(this, StoreMenuLevelSelectButtonComp);
		UIComps.push_back(StoreMenuLevelSelectButtonComp);

		DefenseForceLevel1LevelSelectButtonComp = GAMEWORLD->NewComp<GUIDefenseForceLevelSelectButtonComp>("DefenseForceLevel1LevelSelectButtonComp");
		AttachComp(this, DefenseForceLevel1LevelSelectButtonComp);
		UIComps.push_back(DefenseForceLevel1LevelSelectButtonComp);

		DefenseForceLevel2LevelSelectButtonComp = GAMEWORLD->NewComp<GUIDefenseForceLevelSelectButtonComp>("DefenseForceLevel2LevelSelectButtonComp");
		AttachComp(this, DefenseForceLevel2LevelSelectButtonComp);
		UIComps.push_back(DefenseForceLevel2LevelSelectButtonComp);

		DefenseForceLevel3LevelSelectButtonComp = GAMEWORLD->NewComp<GUIDefenseForceLevelSelectButtonComp>("DefenseForceLevel3LevelSelectButtonComp");
		AttachComp(this, DefenseForceLevel3LevelSelectButtonComp);
		UIComps.push_back(DefenseForceLevel3LevelSelectButtonComp);
	}

	void GUITitleMenuOverlayComp::Initialize(
		AMrBluey* MrBluey,
		GUILevelSelectButtonComp*& StoreMenuLevelSelectButtonCompPtr,  
		GUILevelSelectButtonComp*& DefenseForceLevel1LevelSelectButtonCompPtr,
		GUILevelSelectButtonComp*& DefenseForceLevel2LevelSelectButtonCompPtr,
		GUILevelSelectButtonComp*& DefenseForceLevel3LevelSelectButtonCompPtr,
		float Course1Reward,
		float Course2Reward,
		float Course3Reward,
		int CourseUnlockedCount
		)
	{
		DebugLogComp->Initialize();

		MoneyTextComp->Initialize(MrBluey);
		FuelScalarBarComp->Initialize(MrBluey);

		StoreMenuLevelSelectButtonComp->Initialize(math::MVector2(60.0f, 60.0f), CursorComp);
		DefenseForceLevel1LevelSelectButtonComp->Initialize(math::MVector2(55.0f, 275.0f), CursorComp, 1, Course1Reward);
		DefenseForceLevel2LevelSelectButtonComp->Initialize(math::MVector2(240.0f, 250.0f), CursorComp, 2, Course2Reward);
		DefenseForceLevel3LevelSelectButtonComp->Initialize(math::MVector2(424.0f, 225.0f), CursorComp, 3, Course3Reward);

		StoreMenuLevelSelectButtonCompPtr = StoreMenuLevelSelectButtonComp;
		DefenseForceLevel1LevelSelectButtonCompPtr = DefenseForceLevel1LevelSelectButtonComp;
		DefenseForceLevel2LevelSelectButtonCompPtr = DefenseForceLevel2LevelSelectButtonComp;
		DefenseForceLevel3LevelSelectButtonCompPtr = DefenseForceLevel3LevelSelectButtonComp;

		switch (CourseUnlockedCount)
		{
		case 2:
			DefenseForceLevel3LevelSelectButtonComp->SetButtonActiveState(false);
		case 1:
			DefenseForceLevel2LevelSelectButtonComp->SetButtonActiveState(false); 
		}
		
		InitializeBackground();
		InitializeLabels();
	}

	void GUITitleMenuOverlayComp::InitializeLabels()
	{
		TitleTextComp->Initialize(
			math::MVector2(60, APP_INIT_WINDOW_HEIGHT - 110), // Position
			math::MVector2(250, 60), // Size
			GLUT_BITMAP_HELVETICA_18, 15, 15, 3, // Text
			5, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		TutorialTextComp->Initialize(
			math::MVector2(LeftComponentsLength + FrameBorder, FrameBorder), // Position
			math::MVector2(APP_INIT_WINDOW_WIDTH - (2 * FrameBorder) - LeftComponentsLength, APP_INIT_WINDOW_HEIGHT - (FrameBorder * 2) - 100), // Size
			GLUT_BITMAP_HELVETICA_12, 15, 15, 3, // Text
			5, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		TitleTextComp->SetBaseText({ {"Mr Bluey's Defense Force!"} });
		TitleTextComp->SetParamText({ {""} });

		TutorialTextComp->SetBaseText({ 
			{"Movement:        Left Stick or WASD"} ,
			{"Camera:            Right Stick or Mouse"} ,
			{"Down (Space):   Left Trigger (Q shuts the game down)"} ,
			{"Up (Space):       Right Trigger or E"} ,
			{"Jump (Surface):  A Button or Space "} ,
			{"Toggle Fire:       B Button"} ,
			{"Place Turret:      X Button"} ,
			{"Snap To Rail:     Y Button"} ,
			});
		TutorialTextComp->SetParamText({
			{""} ,
			{""} ,
			{""} ,
			{""} ,
			{""} ,
			{""} ,
			{""} ,
			{""} ,
			});
	}

	void GUITitleMenuOverlayComp::InitializeBackground()
	{
		BackgroundBoxComp->Initialize(
			math::MVector2(0.0f, 0.0f), // Position
			math::MVector2(APP_INIT_WINDOW_WIDTH, APP_INIT_WINDOW_HEIGHT), // Size GetColorBackground
			false, 5, math::MVector3::GetColorBackgroundBorder(), true, math::MVector3::GetColorBackground()// Box
		);

		BackgroundTitleBoxComp->Initialize(
			math::MVector2(FrameBorder, UnlockBoxHeight + DefenseForceLevelBoxHeight + FrameBorder), // Position
			math::MVector2(LeftComponentsLength - (2 * FrameBorder), TitleBoxHeight - (2 * FrameBorder)), // Size
			false, 1, math::MVector3::GetColorFrameBackgroundBorder(), true, math::MVector3::GetColorFrameBackground()// Box
		);
		
		BackgroundDefenseForceLevelBoxComp->Initialize(
			math::MVector2(FrameBorder, UnlockBoxHeight + FrameBorder), // Position
			math::MVector2(LeftComponentsLength - (2 * FrameBorder), DefenseForceLevelBoxHeight - (2 * FrameBorder)), // Size
			false, 5, math::MVector3::GetColorFrameBackgroundBorder(), true, math::MVector3::GetColorFrameBackground()// Box
		);
		
		BackgroundUnlockBoxComp->Initialize(
			math::MVector2(FrameBorder, FrameBorder), // Position
			math::MVector2(LeftComponentsLength - (2 * FrameBorder), UnlockBoxHeight - (2 * FrameBorder)), // Size
			false, 5, math::MVector3::GetColorFrameBackgroundBorder(), true, math::MVector3::GetColorFrameBackground()// Box
		);
		
		BackgroundTutorialBoxComp->Initialize(
			math::MVector2(LeftComponentsLength + FrameBorder, FrameBorder), // Position
			math::MVector2(APP_INIT_WINDOW_WIDTH - (2 * FrameBorder) - LeftComponentsLength, APP_INIT_WINDOW_HEIGHT - (FrameBorder * 2) - 100), // Size
			false, 5, math::MVector3::GetColorFrameBackgroundBorder(), true, math::MVector3::GetColorFrameBackground()// Box
		);
		
	}
}
