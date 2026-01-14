#ifndef _GUIGOLFMENUOVERLAYCOMP_H
#define _GUIGOLFMENUOVERLAYCOMP_H

#include "GameEngine/Comp/UI/Overlay/UIOverlayComp.h"

#include "GameEngine/Comp/UI/Elements/UIBoxComp.h"
#include "GameEngine/Comp/UI/Globals/UIMoneyTextComp.h"
#include "GameEngine/Comp/UI/Globals/UIFuelScalarBarComp.h"
#include "GameEngine/Comp/UI/Level/UITitleMenuSelectButtonComp.h"
#include "GameEngine/Comp/UI/Level/UIStoreMenuSelectButtonComp.h"
#include "GameEngine/Comp/UI/Level/UIRestartGolfCourseButtonComp.h"
#include "GameEngine/Comp/UI/Golf/UIWinScreenComp.h"
#include "GameEngine/Actor/Player/Wheatley.h"
#include "GameEngine/Comp/UI/Level/UILevelSelectButtonComp.h"

namespace ge
{
	class GUIGolfMenuOverlayComp : public GUIOverlayComp
	{
	private:
		GUIBoxComp* BackgroundBoxComp = nullptr;

		GUIMoneyTextComp* MoneyTextComp = nullptr;
		GUIFuelScalarBarComp* FuelScalarBarComp = nullptr;

		GUITitleMenuSelectButtonComp* TitleMenuButtonComp = nullptr;
		GUIStoreMenuSelectButtonComp* StoreMenuButtonComp = nullptr;
		GUIRestartGolfCourseButtonComp* RestartButtonComp = nullptr;

		GUIWinScreenComp* WinScreenComp = nullptr;

	public:
		GUIGolfMenuOverlayComp(const std::string& Name)
			:
			GUIOverlayComp(Name)
		{
		}

		virtual void Begin();

		void Initialize(
			AWheatley* Wheatley,
			GUILevelSelectButtonComp*& TitleMenuButtonCompPtr,
			GUILevelSelectButtonComp*& StoreMenuButtonCompPtr,
			GUILevelSelectButtonComp*& RestartButtonCompPtr
		);

	private:
		void InitializeBackground();

	};
};

#endif //_GUIOVERLAYCOMP_H