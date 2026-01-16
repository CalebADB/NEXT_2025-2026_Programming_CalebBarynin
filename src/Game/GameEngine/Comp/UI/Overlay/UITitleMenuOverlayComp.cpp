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

		BackgroundGolfCourseBoxComp = GAMEWORLD->NewComp<GUIBoxComp>("BackgroundGolfCourseBoxComp");;
		AttachComp(this, BackgroundGolfCourseBoxComp);
		UIComps.push_back(BackgroundGolfCourseBoxComp);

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

		GolfCourse1LevelSelectButtonComp = GAMEWORLD->NewComp<GUIGolfCourseSelectButtonComp>("GolfCourse1LevelSelectButtonComp");
		AttachComp(this, GolfCourse1LevelSelectButtonComp);
		UIComps.push_back(GolfCourse1LevelSelectButtonComp);

		GolfCourse2LevelSelectButtonComp = GAMEWORLD->NewComp<GUIGolfCourseSelectButtonComp>("GolfCourse2LevelSelectButtonComp");
		AttachComp(this, GolfCourse2LevelSelectButtonComp);
		UIComps.push_back(GolfCourse2LevelSelectButtonComp);

		GolfCourse3LevelSelectButtonComp = GAMEWORLD->NewComp<GUIGolfCourseSelectButtonComp>("GolfCourse3LevelSelectButtonComp");
		AttachComp(this, GolfCourse3LevelSelectButtonComp);
		UIComps.push_back(GolfCourse3LevelSelectButtonComp);

		GolfCourse4LevelSelectButtonComp = GAMEWORLD->NewComp<GUIGolfCourseSelectButtonComp>("GolfCourse4LevelSelectButtonComp");
		AttachComp(this, GolfCourse4LevelSelectButtonComp);
		UIComps.push_back(GolfCourse4LevelSelectButtonComp);

		GolfCourse5LevelSelectButtonComp = GAMEWORLD->NewComp<GUIGolfCourseSelectButtonComp>("GolfCourse5LevelSelectButtonComp");
		AttachComp(this, GolfCourse5LevelSelectButtonComp);
		UIComps.push_back(GolfCourse5LevelSelectButtonComp);

		GolfCourse6LevelSelectButtonComp = GAMEWORLD->NewComp<GUIGolfCourseSelectButtonComp>("GolfCourse6LevelSelectButtonComp");;
		AttachComp(this, GolfCourse6LevelSelectButtonComp);
		UIComps.push_back(GolfCourse6LevelSelectButtonComp);
	}

	void GUITitleMenuOverlayComp::Initialize(
		AWheatley* Wheatley,
		GUILevelSelectButtonComp*& StoreMenuLevelSelectButtonCompPtr,  
		GUILevelSelectButtonComp*& GolfCourse1LevelSelectButtonCompPtr,
		GUILevelSelectButtonComp*& GolfCourse2LevelSelectButtonCompPtr,
		GUILevelSelectButtonComp*& GolfCourse3LevelSelectButtonCompPtr,
		GUILevelSelectButtonComp*& GolfCourse4LevelSelectButtonCompPtr,
		GUILevelSelectButtonComp*& GolfCourse5LevelSelectButtonCompPtr,
		GUILevelSelectButtonComp*& GolfCourse6LevelSelectButtonCompPtr,
		float Course1Reward,
		float Course2Reward,
		float Course3Reward,
		float Course4Reward,
		float Course5Reward,
		float Course6Reward,
		int CourseUnlockedCount
		)
	{
		DebugLogComp->Initialize();

		MoneyTextComp->Initialize(Wheatley);
		FuelScalarBarComp->Initialize(Wheatley);

		StoreMenuLevelSelectButtonComp->Initialize(math::MVector2(100.0f, 60.0f), CursorComp);
		GolfCourse1LevelSelectButtonComp->Initialize(math::MVector2(55.0f, 450.0f), CursorComp, 1, Course1Reward);
		GolfCourse2LevelSelectButtonComp->Initialize(math::MVector2(240.0f, 425.0f), CursorComp, 2, Course2Reward);
		GolfCourse3LevelSelectButtonComp->Initialize(math::MVector2(424.0f, 400.0f), CursorComp, 3, Course3Reward);
		GolfCourse4LevelSelectButtonComp->Initialize(math::MVector2(55.0f, 300.0f), CursorComp, 4, Course4Reward);
		GolfCourse5LevelSelectButtonComp->Initialize(math::MVector2(240.0f, 275.0f), CursorComp, 5, Course5Reward);
		GolfCourse6LevelSelectButtonComp->Initialize(math::MVector2(424.0f, 250.0f), CursorComp, 6, Course6Reward);

		StoreMenuLevelSelectButtonCompPtr = StoreMenuLevelSelectButtonComp;
		GolfCourse1LevelSelectButtonCompPtr = GolfCourse1LevelSelectButtonComp;
		GolfCourse2LevelSelectButtonCompPtr = GolfCourse2LevelSelectButtonComp;
		GolfCourse3LevelSelectButtonCompPtr = GolfCourse3LevelSelectButtonComp;
		GolfCourse4LevelSelectButtonCompPtr = GolfCourse4LevelSelectButtonComp;
		GolfCourse5LevelSelectButtonCompPtr = GolfCourse5LevelSelectButtonComp;
		GolfCourse6LevelSelectButtonCompPtr = GolfCourse6LevelSelectButtonComp;

		switch (CourseUnlockedCount)
		{
		case 1:
			GolfCourse2LevelSelectButtonComp->SetButtonActiveState(false); 
		case 2:
			GolfCourse3LevelSelectButtonComp->SetButtonActiveState(false); 
		case 3:
			GolfCourse4LevelSelectButtonComp->SetButtonActiveState(false); 
		case 4:
			GolfCourse5LevelSelectButtonComp->SetButtonActiveState(false); 
		case 5:
			GolfCourse6LevelSelectButtonComp->SetButtonActiveState(false); 
		}

		InitializeBackground();
		InitializeLabels();
	}

	void GUITitleMenuOverlayComp::InitializeLabels()
	{
		TitleTextComp->Initialize(
			math::MVector2(60, APP_INIT_WINDOW_HEIGHT - 110), // Position
			math::MVector2(200, 60), // Size
			GLUT_BITMAP_HELVETICA_18, 7, 15, 3, // Text
			5, math::MVector3(0.2f, 0.2f, 1.0f), true, math::MVector3(0.5f, 0.5f, 1.0f) // Box
		);

		TitleTextComp->SetBaseText({ {"Wheatley Plays Golf!"} });
		TitleTextComp->SetParamText({ {""} });
	}

	void GUITitleMenuOverlayComp::InitializeBackground()
	{
		float FrameBorder = 20.0f;

		float LeftComponentsLength = 650.0f;

		float UnlockBoxHeight = 180.0f;
		float GolfCourseBoxHeight = 400.0f;
		float TitleBoxHeight = APP_INIT_WINDOW_HEIGHT - GolfCourseBoxHeight - UnlockBoxHeight;

		BackgroundBoxComp->Initialize(
			math::MVector2(0.0f, 0.0f), // Position
			math::MVector2(APP_INIT_WINDOW_WIDTH, APP_INIT_WINDOW_HEIGHT), // Size GetColorBackground
			false, 5, math::MVector3::GetColorBackgroundBorder(), true, math::MVector3::GetColorBackground()// Box
		);

		BackgroundTitleBoxComp->Initialize(
			math::MVector2(FrameBorder, UnlockBoxHeight + GolfCourseBoxHeight + FrameBorder), // Position
			math::MVector2(LeftComponentsLength - (2 * FrameBorder), TitleBoxHeight - (2 * FrameBorder)), // Size
			false, 1, math::MVector3::GetColorFrameBackgroundBorder(), true, math::MVector3::GetColorFrameBackground()// Box
		);
		
		BackgroundGolfCourseBoxComp->Initialize(
			math::MVector2(FrameBorder, UnlockBoxHeight + FrameBorder), // Position
			math::MVector2(LeftComponentsLength - (2 * FrameBorder), GolfCourseBoxHeight - (2 * FrameBorder)), // Size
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
