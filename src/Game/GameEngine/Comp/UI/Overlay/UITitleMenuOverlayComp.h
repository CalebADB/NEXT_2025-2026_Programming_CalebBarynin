#ifndef _GUITITLEMENUOVERLAYCOMP_H
#define _GUITITLEMENUOVERLAYCOMP_H

#include "GameEngine/Comp/UI/Overlay/UIOverlayComp.h"

#include "GameEngine/Comp/UI/Elements/UIButtonComp.h"
#include "GameEngine/Comp/UI/Elements/UIBoxComp.h"
#include "GameEngine/Comp/UI/Elements/UITextComp.h"
#include "GameEngine/Comp/UI/Globals/UIMoneyTextComp.h"
#include "GameEngine/Comp/UI/Globals/UIFuelScalarBarComp.h"
#include "GameEngine/Comp/UI/Level/UIStoreMenuSelectButtonComp.h"
#include "GameEngine/Comp/UI/Level/UIGolfCourseSelectButtonComp.h"
#include "GameEngine/Actor/Player/Wheatley.h"
#include "GameEngine/Comp/UI/Level/UILevelSelectButtonComp.h"

namespace ge
{
	class GUITitleMenuOverlayComp : public GUIOverlayComp
	{
	private:
		GUIBoxComp* BackgroundBoxComp = nullptr;
		GUIBoxComp* BackgroundTitleBoxComp = nullptr;
		GUIBoxComp* BackgroundGolfCourseBoxComp = nullptr;
		GUIBoxComp* BackgroundUnlockBoxComp = nullptr;
		GUIBoxComp* BackgroundTutorialBoxComp = nullptr;

		GUITextComp* TitleTextComp = nullptr;

		GUIMoneyTextComp* MoneyTextComp = nullptr;
		GUIFuelScalarBarComp* FuelScalarBarComp = nullptr;
		
		GUIStoreMenuSelectButtonComp* StoreMenuLevelSelectButtonComp = nullptr;
		GUIGolfCourseSelectButtonComp* GolfCourse1LevelSelectButtonComp = nullptr;
		GUIGolfCourseSelectButtonComp* GolfCourse2LevelSelectButtonComp = nullptr;
		GUIGolfCourseSelectButtonComp* GolfCourse3LevelSelectButtonComp = nullptr;
		GUIGolfCourseSelectButtonComp* GolfCourse4LevelSelectButtonComp = nullptr;
		GUIGolfCourseSelectButtonComp* GolfCourse5LevelSelectButtonComp = nullptr;
		GUIGolfCourseSelectButtonComp* GolfCourse6LevelSelectButtonComp = nullptr;


	public:
		GUITitleMenuOverlayComp(const std::string& Name)
			:
			GUIOverlayComp(Name)
		{
		}

		virtual void Begin();

		void Initialize(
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
		);
	private:
		void InitializeLabels();
		void InitializeBackground();
	};
};

#endif //_GUITITLEMENUOVERLAYCOMP_H