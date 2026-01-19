#ifndef _GUITITLEMENUOVERLAYCOMP_H
#define _GUITITLEMENUOVERLAYCOMP_H

#include "GameEngine/Comp/UI/Overlay/UIOverlayComp.h"

#include "GameEngine/Comp/UI/Elements/UIButtonComp.h"
#include "GameEngine/Comp/UI/Elements/UIBoxComp.h"
#include "GameEngine/Comp/UI/Elements/UITextComp.h"
#include "GameEngine/Comp/UI/Globals/UIMoneyTextComp.h"
#include "GameEngine/Comp/UI/Globals/UIFuelScalarBarComp.h"
#include "GameEngine/Comp/UI/Level/UIStoreMenuSelectButtonComp.h"
#include "GameEngine/Comp/UI/Level/UIDefenseForceLevelSelectButtonComp.h"
#include "GameEngine/Actor/Player/MrBluey.h"
#include "GameEngine/Comp/UI/Level/UILevelSelectButtonComp.h"

namespace ge
{
	class GUITitleMenuOverlayComp : public GUIOverlayComp
	{
	private:
		GUIBoxComp* BackgroundBoxComp = nullptr;
		GUIBoxComp* BackgroundTitleBoxComp = nullptr;
		GUIBoxComp* BackgroundDefenseForceLevelBoxComp = nullptr;
		GUIBoxComp* BackgroundUnlockBoxComp = nullptr;
		GUIBoxComp* BackgroundTutorialBoxComp = nullptr;

		GUITextComp* TitleTextComp = nullptr;

		GUIMoneyTextComp* MoneyTextComp = nullptr;
		GUIFuelScalarBarComp* FuelScalarBarComp = nullptr;
		
		GUIStoreMenuSelectButtonComp* StoreMenuLevelSelectButtonComp = nullptr;
		GUIDefenseForceLevelSelectButtonComp* DefenseForceLevel1LevelSelectButtonComp = nullptr;
		GUIDefenseForceLevelSelectButtonComp* DefenseForceLevel2LevelSelectButtonComp = nullptr;
		GUIDefenseForceLevelSelectButtonComp* DefenseForceLevel3LevelSelectButtonComp = nullptr;
		GUIDefenseForceLevelSelectButtonComp* DefenseForceLevel4LevelSelectButtonComp = nullptr;
		GUIDefenseForceLevelSelectButtonComp* DefenseForceLevel5LevelSelectButtonComp = nullptr;
		GUIDefenseForceLevelSelectButtonComp* DefenseForceLevel6LevelSelectButtonComp = nullptr;


	public:
		GUITitleMenuOverlayComp(const std::string& Name)
			:
			GUIOverlayComp(Name)
		{
		}

		virtual void Begin();

		void Initialize(
			AMrBluey* MrBluey,
			GUILevelSelectButtonComp*& StoreMenuLevelSelectButtonCompPtr,
			GUILevelSelectButtonComp*& DefenseForceLevel1LevelSelectButtonCompPtr,
			GUILevelSelectButtonComp*& DefenseForceLevel2LevelSelectButtonCompPtr,
			GUILevelSelectButtonComp*& DefenseForceLevel3LevelSelectButtonCompPtr,
			GUILevelSelectButtonComp*& DefenseForceLevel4LevelSelectButtonCompPtr,
			GUILevelSelectButtonComp*& DefenseForceLevel5LevelSelectButtonCompPtr,
			GUILevelSelectButtonComp*& DefenseForceLevel6LevelSelectButtonCompPtr,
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